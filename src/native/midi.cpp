// Music (segment 23): the MIDI sequencer and the MPU-401, and the music
// tick (MidiTick, from the timer) for both the MIDI and the AdLib music.
//
// A piece is a Standard MIDI File (type 0) in memory, read byte by byte at
// g_musicPos; g_midiStatus holds the byte just read (the sequencer reads
// ahead one byte). The MIDI bytes go out raw to an MPU-401 in UART mode;
// meta events set the tempo (and with it the timer rate) and the time
// signature, end of track loops the piece.
// The AdLib pieces are an own format: events of three words (code, tick,
// voice) after a 10-byte header, instruments inline.
#include "globals.h"
#include "native.h"
#include "real.h"

namespace native {
namespace {

constexpr uint16_t TRACK_SIZE = 0x109; // g_musicTracks: one record per piece, the data's far pointer first
constexpr uint8_t ADLIB_VOICES = 11;
constexpr uint8_t MUSIC_ADLIB = 1, MUSIC_GM = 2, MUSIC_MT32 = 3, MUSIC_SOUND_CANVAS = 5;
// AdLib event codes (others: a note, 0 note off)
constexpr uint16_t EV_VOLUME = 0xC8, EV_PITCH_BEND = 0xC9, EV_INSTRUMENT = 0xCA;
constexpr uint16_t INSTRUMENT_SIZE = 0x1C;

uint16_t track(uint8_t t) { return (uint16_t)(g_musicTracks + (t - 1) * TRACK_SIZE); }
Ptr trackData(Ctx &c) {
	uint16_t rec = track(c.g8(g_musicTrack));
	return P(c.g16(rec + 2), c.g16(rec));
}

uint8_t status(Ctx &c) { return c.g8(g_midiStatus); }

// 23:0066  function MusicByteAt(off: Word): Byte  the piece's byte at off
uint8_t byteAt(Ctx &c, uint16_t off) {
	Ptr d = trackData(c);
	c.cpu.loadSeg(S_ES, d.sel);
	return c.rb(d, off);
}

// 23:0139  function MusicNextByte: Byte
uint8_t nextByte(Ctx &c) {
	uint8_t b = byteAt(c, c.g16(g_musicPos));
	c.s16(g_musicPos, c.g16(g_musicPos) + 1);
	return b;
}
void readStatus(Ctx &c) { c.s8(g_midiStatus, nextByte(c)); }

// 23:0050  procedure MidiOut(b: Byte): to the MPU-401's data port once it
// takes data (status bit 6 clear)
void midiOut(Ctx &c, uint8_t b) {
	uint16_t port = c.g16(g_midiPort);
	uint8_t st;
	do
		st = c.in8(port + 1);
	while (st & 0x40);
	c.out8(port, b);
	c.cpu.set16(R_AX, (uint16_t)((c.cpu.ax() & 0xFF00) | b));
	c.cpu.set16(R_DX, port);
}

// a command to the MPU-401: true when it acknowledges (0FEh) within 65536
// polls
bool mpuCommand(Ctx &c, uint8_t cmd) {
	uint16_t port = c.g16(g_midiPort);
	while (c.in8(port + 1) & 0x40) {
	}
	c.out8(port + 1, cmd);
	for (int n = 0; n < 0x10000; n++)
		if (!(c.in8(port + 1) & 0x80) && c.in8(port) == 0xFE)
			return true;
	return false;
}

// 23:015D  procedure BeepTwice: a broken MIDI stream (a status byte where
// data belongs); one bell for the meta event 4
void bell(Ctx &c) {
	c.callFar(25, 0x0987, Args().p(c.ds(g_output)).w(7).w(0)); // SYS_WriteChar
	c.callFar(25, 0x090A, Args().p(c.ds(g_output))); // SYS_WriteEnd
}
void beepTwice(Ctx &c) {
	bell(c);
	bell(c);
}

// the byte just read out, the next one read
void pass(Ctx &c) {
	midiOut(c, status(c));
	readStatus(c);
}
// real-time messages (0F8h and up) may come anywhere
void passRealTime(Ctx &c) {
	while (status(c) >= 0xF8)
		pass(c);
}
// a data byte: false (and the beeps) for a status byte
bool passData(Ctx &c) {
	passRealTime(c);
	if (status(c) >= 0x80) {
		beepTwice(c);
		return false;
	}
	pass(c);
	return true;
}

// 23:0188  system exclusive: up to the 0F7h
void sendSysEx(Ctx &c) {
	pass(c);
	passData(c);
	while (status(c) != 0xF7) {
		passRealTime(c);
		while (status(c) < 0x80)
			pass(c);
	}
	pass(c);
}

// 23:0217 / 23:05F7  a message with one data byte (song select, program
// change, channel pressure)
void sendOneDataByte(Ctx &c) {
	pass(c);
	passData(c);
}

// 23:025E  a message with two data bytes (song position)
void sendTwoDataBytesPlain(Ctx &c) {
	pass(c);
	if (passData(c))
		passData(c);
}

// 23:02D8  system common messages
void sendSystemCommon(Ctx &c) {
	switch (status(c)) {
	case 0xF6: // tune request
		pass(c);
		break;
	case 0xF2:
		sendTwoDataBytesPlain(c);
		break;
	case 0xF3:
		sendOneDataByte(c);
		break;
	default:
		beepTwice(c);
	}
}

// skips n bytes of a meta event, reads the next one
void skipMeta(Ctx &c, int n) {
	for (int k = 0; k < n; k++)
		readStatus(c);
	readStatus(c);
}

// the meta event set tempo: the timer rate g_musicTimerRate =
// 1000000 / (microseconds per beat) * ticks per beat, in Hz
void setTempo(Ctx &c) {
	uint32_t tempo = (uint32_t)nextByte(c) << 16;
	tempo += (uint32_t)(int32_t)(int16_t)(nextByte(c) << 8); // the original's sign extension
	tempo += nextByte(c);
	c.s32(g_midiTempo, tempo);
	c.s8(g_midiStatus, (uint8_t)tempo);
	Real48 perBeat = realFromLong(c, c.g16(g_musicTicksPerBeat));
	Real48 rate = realMul(c, realDiv(c, {0x0094, 0x0000, 0x7424}, realFromLong(c, (int32_t)tempo)), perBeat); // 1000000
	c.s16(g_musicTimerRate, rate.lo);
	c.s16(g_musicTimerRate + 2, rate.mid);
	c.s16(g_musicTimerRate + 4, rate.hi);
	c.s8(g_midiTickStep, realCmp(c, rate, {0x0085, 0x0000, 0x1800}) < 0 ? 0x12 : 1); // below 19 Hz
	c.s16(g_musicTickStepW, c.g8(g_midiTickStep));
	c.s8(g_musicPlaying, 1);
	c.callFar(23, 0x2276, Args().d((uint32_t)realRound(c, rate))); // SetTimerRate
	c.s32(g_midiDelta, 0);
	readStatus(c);
}

// 23:0310  the meta events (after 0FFh)
void handleMetaEvent(Ctx &c) {
	readStatus(c);
	switch (status(c)) {
	case 2: // copyright
	case 3: // track name
		skipMeta(c, nextByte(c));
		break;
	case 4: // instrument name
		bell(c);
		break;
	case 0x2F: // end of track
		readStatus(c);
		if (status(c))
			break;
		if (!c.g8(g_musicLoop)) {
			c.s16(g_musicTimerOn, 0);
			c.s8(g_musicEnded, 1);
		} else if (c.g8(g_musicTrack) != 1) {
			c.callFar(23, 0x1D97, Args().w(1).w(1)); // MusicPlay: back to piece 1
		} else if (c.g8(track(2) + 4)) { // piece 2 loaded
			c.callFar(23, 0x1D97, Args().w(2).w(1)); // MusicPlay: on to piece 2
		} else {
			c.s16(g_musicPos, c.g16(g_musicTrackStart));
			readStatus(c);
			c.s8(g_musicEnded, 0);
			c.s8(g_midiVolumeSent, 0);
		}
		break;
	case 0x51: // set tempo
		readStatus(c);
		if (status(c) == 3)
			setTempo(c);
		break;
	case 0x54: // SMPTE offset
		readStatus(c);
		if (status(c) == 5)
			for (int k = 0; k < 6; k++)
				readStatus(c);
		break;
	case 0x58: // time signature: numerator, denominator (as 2^n), clocks, 32nds
		readStatus(c);
		if (status(c) == 4) {
			c.s8(g_midiTimeSig, nextByte(c));
			uint8_t d = nextByte(c);
			c.s8(g_midiTimeSig + 1, d >= 1 && d <= 5 ? (uint8_t)(1 << d) : d);
			c.s8(g_midiTimeSig + 2, nextByte(c));
			c.s8(g_midiTimeSig + 3, nextByte(c));
			readStatus(c);
		}
		break;
	case 0x59: // key signature
		readStatus(c);
		if (status(c) == 2)
			for (int k = 0; k < 3; k++)
				readStatus(c);
		break;
	default: // up to the next status byte
		do
			readStatus(c);
		while (status(c) >= 0x80);
	}
}

// 23:05D0  system messages (0F0h and up)
void sendSystemEvent(Ctx &c) {
	if (status(c) <= 0xF8) {
		if (status(c) == 0xF0)
			sendSysEx(c);
		else
			sendSystemCommon(c);
	} else if (status(c) == 0xFF) {
		handleMetaEvent(c);
	}
}

// 23:063E  a channel message with two data bytes; the first note-on sets
// the volume
void sendTwoDataBytes(Ctx &c) {
	if (!c.g8(g_midiVolumeSent) && status(c) >= 0x90 && status(c) <= 0x9F) {
		c.callFar(23, 0x22F0, Args().w((uint16_t)((c.cpu.ax() & 0xFF00) | c.g8(g_musicVolume)))); // MusicSetVolume
		c.s8(g_midiVolumeSent, 1);
	}
	c.s8(g_midiRunningStatus, status(c));
	sendTwoDataBytesPlain(c);
}

// 23:06E1  channel messages
void sendChannelMsg(Ctx &c) {
	if (status(c) >= 0xC0 && status(c) < 0xE0) // program change, channel pressure
		sendOneDataByte(c);
	else
		sendTwoDataBytes(c);
}

// 23:06FD  one event; a volume change goes to all 16 channels after it
// (controller 7), then the running status again
void sendEvent(Ctx &c) {
	if (status(c) < 0x80) { // data under the running status
		pass(c);
		if (status(c) >= 0x80)
			beepTwice(c);
		else
			pass(c);
	} else if (status(c) < 0xF0) {
		sendChannelMsg(c);
	} else {
		sendSystemEvent(c);
	}
	if (c.g8(g_musicVolumeDirty)) {
		for (uint8_t ch = 0; ch < 16; ch++) {
			midiOut(c, (uint8_t)(0xB0 + ch));
			midiOut(c, 7);
			midiOut(c, c.g8(g_musicVolume));
		}
		midiOut(c, c.g8(g_midiRunningStatus));
		c.s8(g_musicVolumeDirty, 0);
	}
}

// 23:0787  the delta time (a variable-length number) into g_midiDelta
void readDeltaTime(Ctx &c) {
	uint32_t v = status(c);
	if (v & 0x80) {
		v &= 0x7F;
		do {
			readStatus(c);
			v = (v << 7) + (status(c) & 0x7F);
		} while (status(c) & 0x80);
	}
	readStatus(c);
	c.s32(g_midiDelta, v);
}

// 23:0087  function MusicDetectFormat: Byte  0 for the string at DS:0026
// at the start of the piece, 1 for the one at DS:0020, else 0FFh
uint8_t detectFormat(Ctx &c) {
	byteAt(c, 4);
	auto is = [&](uint16_t str) {
		if (c.g8(str) != 4)
			return false;
		for (int k = 0; k < 4; k++)
			if (c.rb(trackData(c), k) != c.g8((uint16_t)(str + 1 + k)))
				return false;
		return true;
	};
	return is(0x26) ? 0 : is(0x20) ? 1 : 0xFF;
}

// 23:00E9  procedure MusicSkipSmfHeader: g_musicPos to the track data
// (behind the header chunk, its length from bytes 4..7, and the track
// chunk's 8 bytes)
void skipSmfHeader(Ctx &c) {
	uint16_t pos = (uint16_t)(byteAt(c, 4) << 16); // the original's longint arithmetic: 0
	pos += (uint16_t)(byteAt(c, 5) << 12);
	uint8_t b7 = byteAt(c, 7);
	pos += (uint16_t)((byteAt(c, 6) << 8) + b7 + 8);
	pos += 8;
	c.s16(g_musicPos, pos);
	c.s16(g_musicTrackStart, pos);
}

// the voice's volume less the attenuation by g_musicVolume (0..128) to
// the AdLib, unless that is negative
void adlibVolume(Ctx &c, uint8_t voice, uint8_t volume) {
	int16_t level = (int16_t)(volume - (int16_t)(0x80 - c.g8(g_musicVolume)) / 3);
	if (level >= 0)
		c.callFar(23, 0x135E, Args().w((uint16_t)((level & 0xFF00) | voice)).w((uint16_t)level)); // AdlibSetChannelVolume
}

// the voices that play: 0..8 in melodic mode, all 11 with percussion
bool adlibVoiceOn(Ctx &c, uint16_t voice) {
	return (!c.g16(g_songPercussive) && voice <= 8) || c.g16(g_songPercussive) == 1;
}

void clearAdlibVoices(Ctx &c) {
	for (uint8_t v = 0; v < ADLIB_VOICES; v++) {
		Ptr p = P(c.g16((uint16_t)(g_adlibVoicePtr + v * 4 + 2)), c.g16((uint16_t)(g_adlibVoicePtr + v * 4)));
		c.wd(p, 0, 0);
	}
}

void readAdlibEvent(Ctx &c) {
	for (uint16_t field : {g_adlibEvCode, g_adlibEvTime, g_adlibEvVoice}) {
		Ptr p = P(c.g16(g_adlibPtr + 2), c.g16(g_adlibPtr));
		c.s16(field, c.rw(p));
		c.s16(g_adlibPtr, c.g16(g_adlibPtr) + 2);
	}
}

// one AdLib step (every other timer tick): the end of the piece (looped
// from its first event), the fade, then the events of this tick
void adlibTick(Ctx &c) {
	int32_t tick = (int32_t)c.g32(g_musicTick);
	if (tick > (int32_t)(uint16_t)(c.g16(g_adlibSongLen) - 4)) {
		if (!c.g8(g_musicLoop)) {
			c.s8(g_musicEnded, 1);
			for (uint8_t v = 0; v < ADLIB_VOICES; v++)
				c.callFar(23, 0x14AF, Args().w(v)); // MusicNoteOff
		} else if (c.g8(g_musicTrack) != 1) {
			c.callFar(23, 0x1D97, Args().w(1).w(1)); // MusicPlay
		} else {
			c.s32(g_musicTick, 1);
			Ptr d = trackData(c);
			c.s16(g_adlibPtr, (uint16_t)(d.off + 0xA));
			c.s16(g_adlibPtr + 2, d.sel);
			clearAdlibVoices(c);
		}
	}
	if (c.g32(g_musicTick) == 1) {
		clearAdlibVoices(c);
		readAdlibEvent(c);
	}
	if (c.g8(g_musicFading)) {
		c.s8(g_musicFadeDone, 1);
		for (uint8_t v = 0; v < ADLIB_VOICES; v++) {
			uint16_t vol = (uint16_t)(g_adlibVoiceVolume + v);
			if (c.g8(vol) <= c.g8(g_musicFadeStep)) {
				c.s8(vol, 0);
			} else {
				c.s8(vol, (uint8_t)(c.g8(vol) - c.g8(g_musicFadeStep)));
				c.s8(g_musicFadeDone, 0);
			}
			if (adlibVoiceOn(c, v))
				adlibVolume(c, v, c.g8(vol));
		}
	}
	if (c.g8(g_musicEnded))
		return;
	if (c.g8(g_musicVolumeDirty))
		for (uint8_t v = 0; v < ADLIB_VOICES; v++)
			adlibVolume(c, v, c.g8((uint16_t)(g_adlibVoiceVolume + v)));
	while (c.g32(g_musicTick) == c.g16(g_adlibEvTime)) {
		uint16_t code = c.g16(g_adlibEvCode);
		uint8_t voice = c.g8(g_adlibEvVoice), value = c.g8(g_adlibEvValue);
		if (code == EV_VOLUME) {
			if (!c.g8(g_musicFading) && adlibVoiceOn(c, voice)) {
				adlibVolume(c, voice, value);
				c.s8((uint16_t)(g_adlibVoiceVolume + voice), value);
			}
		} else if (code == EV_PITCH_BEND) {
			if (adlibVoiceOn(c, voice)) {
				int32_t bend = realRound(c, realMul(c, realFromLong(c, value), {0x7187, 0x0A3D, 0x23D7})); // * 81.92
				c.callFar(23, 0x13D6, Args().w(voice).w((uint16_t)bend)); // AdlibPitchBend
			}
		} else if (code == EV_INSTRUMENT) { // the instrument follows
			c.s32(g_adlibInstrPtr, c.g32(g_adlibPtr));
			if (adlibVoiceOn(c, c.g16(g_adlibEvVoice)))
				c.callFar(23, 0x1503, Args().w(c.g16(g_adlibEvVoice)).d(c.g32(g_adlibInstrPtr))); // MusicSetInstrument
			c.s16(g_adlibPtr, c.g16(g_adlibPtr) + INSTRUMENT_SIZE);
		} else { // a note (0: off)
			c.callFar(23, 0x14AF, Args().w((uint16_t)((code & 0xFF00) | voice))); // MusicNoteOff
			if (code && c.g8(g_musicVolume))
				c.callFar(23, 0x142A, Args().w(voice).w(code)); // MusicNoteOn
		}
		readAdlibEvent(c);
	}
	c.s32(g_musicTick, c.g32(g_musicTick) + 1);
}

// procedure MidiTick   (23:15D6): the music's timer tick
void MidiTick(Ctx &c) {
	uint8_t type = c.g8(g_musicType);
	if (type == MUSIC_ADLIB) {
		c.s16(g_musicTickStepW, c.g8(g_midiTickStep));
		if (c.g8(g_midiTickToggle)) {
			c.s8(g_midiTickToggle, 0);
			adlibTick(c);
		} else {
			c.s8(g_midiTickToggle, 1);
		}
	} else if (type == MUSIC_GM || type == MUSIC_MT32 || type == MUSIC_SOUND_CANVAS) {
		c.s16(g_musicTickStepW, c.g8(g_midiTickStep));
		if (c.g8(g_musicEnded)) {
			c.s16(g_musicTimerOn, 0);
			return;
		}
		if (!c.g32(g_midiDelta))
			readDeltaTime(c);
		if ((int32_t)c.g32(g_midiDelta) > 0)
			c.s32(g_midiDelta, c.g32(g_midiDelta) - 1);
		while (!c.g32(g_midiDelta)) { // the events due
			sendEvent(c);
			readDeltaTime(c);
		}
	}
}

// the entry points (MusicPlay, MusicLoad, MusicInit, MusicStop still call
// them)
void MpuReset(Ctx &c) { c.retB(mpuCommand(c, 0xFF)); }
void MpuEnterUartMode(Ctx &c) { mpuCommand(c, 0x3F); }
void MidiOut(Ctx &c) { midiOut(c, c.argB(6)); }
void MusicByteAt(Ctx &c) {
	c.cpu.set16(R_AX, 0);
	c.retB(byteAt(c, c.argW(4)));
}
void MusicDetectFormat(Ctx &c) {
	c.frame(8);
	uint16_t es = c.cpu.s[S_ES].sel;
	uint8_t f = detectFormat(c);
	c.cpu.loadSeg(S_ES, es);
	c.retB(f);
}
void MusicSkipSmfHeader(Ctx &c) {
	uint16_t es = c.cpu.s[S_ES].sel;
	skipSmfHeader(c);
	c.cpu.loadSeg(S_ES, es);
}
void MusicNextByte(Ctx &c) {
	c.cpu.set16(R_AX, 0);
	c.retB(nextByte(c));
}

Register reg({
	{"MpuReset", 23, 0x0002, 0, NEAR | RET_AL, MpuReset},
	{"MpuEnterUartMode", 23, 0x0032, 0, NEAR, MpuEnterUartMode},
	{"MidiOut", 23, 0x0050, 2, FAR, MidiOut},
	{"MusicByteAt", 23, 0x0066, 2, NEAR | RET_AL, MusicByteAt},
	{"MusicDetectFormat", 23, 0x0087, 0, NEAR | RET_AL, MusicDetectFormat},
	{"MusicSkipSmfHeader", 23, 0x00E9, 0, NEAR, MusicSkipSmfHeader},
	{"MusicNextByte", 23, 0x0139, 0, NEAR | RET_AL, MusicNextByte},
	{"MidiTick", 23, 0x15D6, 0, FAR, MidiTick},
});

} // namespace
} // namespace native

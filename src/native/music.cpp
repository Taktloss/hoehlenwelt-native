// Music (segment 23): loading, playing, stopping and fading the pieces,
// for the music types AdLib (1), MIDI (2, 3, 5) and CD (4), and the
// timer that drives MidiTick.
//
// A piece is loaded into one of 10 slots (g_musicTracks, 1-based): the
// data from HW.nnn (the resource's file number) on the heap, or with CD
// music the CD track that replaces it.
#include <cstdio>

#include "calls.h"
#include "globals.h"
#include "native.h"
#include "real.h"

namespace native {
namespace {

constexpr uint8_t MUSIC_ADLIB = 1, MUSIC_GM = 2, MUSIC_MT32 = 3, MUSIC_CD = 4, MUSIC_SOUND_CANVAS = 5;
constexpr uint8_t SLOTS = 10, ADLIB_VOICES = 11, CD_TRACKS = 20;
// a slot (g_musicTracks)
constexpr uint16_t SLOT_SIZE = 0x109, SLOT_DATA = 0, SLOT_LOADED = 4, SLOT_NAME = 5, SLOT_LENGTH = 0x105;
constexpr uint32_t FILE_UNIT = 10000000; // a resource reference: file number * FILE_UNIT + offset

uint16_t slot(uint8_t s) { return (uint16_t)(g_musicTracks + (s - 1) * SLOT_SIZE); }
bool midi(uint8_t type) { return type == MUSIC_GM || type == MUSIC_MT32 || type == MUSIC_SOUND_CANVAS; }

void memFree(Ctx &c, uint8_t s) { c.callFar(9, 0x3EF6, Args().d(c.g32(slot(s) + SLOT_DATA))); } // MemFree
void waitVSync(Ctx &c) { c.callFar(5, 0x369B); }
void midiOut(Ctx &c, uint8_t b) { c.callFar(23, 0x0050, Args().w(b)); }
void setVolume(Ctx &c, uint8_t v) { c.callFar(23, 0x22F0, Args().w(v)); } // MusicSetVolume
uint8_t byteAt(Ctx &c, uint16_t off) { return (uint8_t)c.callNear(23, 0x0066, Args().w(off)); } // MusicByteAt

// 23:19CC  the timer off; AdLib: the bend step pointers freed
void musicFree(Ctx &c) {
	c.s8(g_musicPlaying, 0);
	c.s16(g_musicTimerOn, 0);
	if (c.g8(g_musicType) != MUSIC_ADLIB)
		return;
	for (uint8_t v = 0; v < ADLIB_VOICES; v++) {
		c.callFar(25, 0x0358, Args().d(c.g32((uint16_t)(g_adlibVoicePtr + v * 4))).w(4)); // SYS_FreeMem
		c.callFar(25, 0x0358, Args().d(c.g32((uint16_t)(g_adlibOldVoicePtr + v * 4))).w(4));
	}
}

// procedure MusicStop   (23:1A24)
// AdLib: after a running fade, all notes off and a pause of 35 frames;
// MIDI: all notes off (controller 7Bh) on the 16 channels.
void MusicStop(Ctx &c) {
	uint8_t type = c.g8(g_musicType);
	if (type == MUSIC_CD) {
		c.s8(g_musicPlaying, 0);
		c.callFar(23, 0x31B0); // CdStop
	} else if (type == MUSIC_ADLIB) {
		if (c.g8(g_musicPlaying)) {
			if (c.g8(g_musicFading))
				while (!c.g8(g_musicFadeDone))
					c.poll();
			for (uint8_t v = 0; v < ADLIB_VOICES; v++)
				c.callFar(23, 0x14AF, Args().w(v)); // MusicNoteOff
			musicFree(c);
			for (int k = 0; k < 35; k++)
				waitVSync(c);
		}
		c.s8(g_musicFading, 0);
	} else if (midi(type)) {
		if (c.g8(g_musicPlaying)) {
			musicFree(c);
			for (uint8_t ch = 0; ch < 16; ch++) {
				midiOut(c, (uint8_t)(0xB0 + ch));
				midiOut(c, 0x7B);
				midiOut(c, 0);
			}
		}
		c.s8(g_musicPlaying, 0);
		musicFree(c);
		c.s8(g_musicFading, 0);
	}
}

// procedure MusicLoad(s: Byte; ref: Longint)   (23:1AE2)
// The piece at the resource ref into slot s (RES_NONE: none), a running
// piece faded out and stopped first. With CD music the CD track for it.
void MusicLoad(Ctx &c) {
	uint16_t bp = c.frame(0x282).off;
	uint8_t s = c.argB(10);
	uint32_t ref = (uint32_t)c.argW(8) << 16 | c.argW(6);
	uint8_t type = c.g8(g_musicType);
	if (!type) {
		c.s8(g_musicEnded, 1);
		return;
	}
	if (c.g8(g_musicPlaying)) {
		c.callFar(23, 0x20D2, Args().w(4)); // MusicFade
		MusicStop(c);
	}
	if (type == MUSIC_CD) {
		uint16_t to = (uint16_t)(g_cdPieceTrack + s - 1);
		if (ref == RES_NONE)
			c.s8(to, 0);
		else // the last track for it (none: the slot keeps its track)
			for (uint8_t t = 1; t <= CD_TRACKS; t++) {
				uint32_t music = c.g32((uint16_t)(g_cdTrackMusic + (t - 1) * 4));
				if (music != RES_NONE && music == ref)
					c.s8(to, t);
			}
		return;
	}
	Ptr name = c.ss((uint16_t)(bp - 0x182)), file = c.ss((uint16_t)(bp - 0x80));
	if (ref != RES_NONE) { // the file: the CD path + "HW." + the number in 3 digits
		char digits[8];
		snprintf(digits, sizeof digits, "%03d", (int)((int32_t)ref / (int32_t)FILE_UNIT));
		Ptr path = c.ds(g_cdPath);
		uint8_t n = c.rb(path);
		for (int k = 1; k <= n; k++)
			c.wb(name, k, c.rb(path, k));
		for (const char *p = "HW."; *p; p++)
			c.wb(name, ++n, (uint8_t)*p);
		for (const char *p = digits; *p; p++)
			c.wb(name, ++n, (uint8_t)*p);
		c.wb(name, 0, n);
		c.callFar(25, 0x0ACA, Args().p(file).p(name)); // SYS_Assign
		c.callFar(25, 0x0B05, Args().p(file).w(1)); // SYS_Reset
		c.callFar(25, 0x0C58, Args().p(file).d((uint32_t)((int32_t)ref % (int32_t)FILE_UNIT))); // SYS_Seek
	}
	uint16_t sl = slot(s);
	if (c.g8(sl + SLOT_LOADED)) {
		memFree(c, s);
		c.s8(sl + SLOT_LOADED, 0);
	}
	if (ref == RES_NONE)
		return;
	// the length, then the data
	c.callFar(25, 0x0BF0, Args().p(file).p(c.ds(sl + SLOT_LENGTH)).w(4).d(0)); // SYS_BlockRead
	uint32_t length = c.g32(sl + SLOT_LENGTH);
	c.s32(sl + SLOT_DATA, c.callFar(9, 0x3E99, Args().w(c.g8(g_allocFlag)).d(length))); // MemAlloc
	c.s8(sl + SLOT_LOADED, 1);
	c.callFar(25, 0x0BF0, Args().p(file).d(c.g32(sl + SLOT_DATA)).w((uint16_t)length).d(0)); // SYS_BlockRead
	c.callFar(25, 0x0DCF, Args().p(name).p(c.ds(sl + SLOT_NAME)).w(0xFF)); // SYS_StrStore
	c.callFar(25, 0x0B86, Args().p(file)); // SYS_Close
}

// procedure MusicFreeSlot(s: Byte)   (23:1D53)
void MusicFreeSlot(Ctx &c) {
	uint8_t s = c.argB(6);
	if (!c.g8(g_musicType))
		return;
	c.cpu.set16(R_AX, s);
	if (c.g8(slot(s) + SLOT_LOADED)) {
		memFree(c, s);
		c.s8(slot(s) + SLOT_LOADED, 0);
	}
}

// the timer rate for a tempo (beats per minute) and the ticks per beat:
// ticks per second; below 19 Hz MidiTick steps 18 times as often
void startTimer(Ctx &c, uint16_t ticksPerMinute) {
	Real48 rate = realDiv(c, realFromLong(c, ticksPerMinute), {0x0086, 0x0000, 0x7000}); // 60
	c.s16(g_musicTimerRate, rate.lo);
	c.s16(g_musicTimerRate + 2, rate.mid);
	c.s16(g_musicTimerRate + 4, rate.hi);
	c.s8(g_midiTickStep, realCmp(c, rate, {0x0085, 0x0000, 0x1800}) < 0 ? 0x12 : 1); // 19
	c.s16(g_musicTickStepW, c.g8(g_midiTickStep));
	c.s8(g_musicPlaying, 1);
	c.s8(g_musicVolume, c.g8(g_musicVolumeCfg));
	c.s8(g_midiVolumeSent, 0);
	setVolume(c, c.g8(g_musicVolume));
	c.callFar(23, 0x2276, Args().d((uint32_t)realRound(c, rate))); // SetTimerRate
}

// a little-endian (format 0, 1: big-endian) word of the piece
uint16_t pieceWord(Ctx &c, bool bigEndian, uint16_t off) {
	uint8_t first = byteAt(c, off), second = byteAt(c, (uint16_t)(off + 1));
	return bigEndian ? (uint16_t)(first << 8 | second) : (uint16_t)(second << 8 | first);
}

// procedure MusicPlay(piece, loop: Byte)   (23:1D97)
void MusicPlay(Ctx &c) {
	if (c.g8(g_quit))
		return;
	uint8_t piece = c.argB(8), loop = c.argB(6);
	uint8_t type = c.g8(g_musicType);
	if (type == MUSIC_CD) {
		c.s8(g_musicTrack, piece);
		c.s8(g_musicEnded, 0);
		c.s8(g_musicPlaying, 1);
		c.callFar(23, 0x3165, Args().w(c.g8((uint16_t)(g_cdPieceTrack + piece - 1)))); // CdPlayTrack
	} else if (type == MUSIC_ADLIB) {
		if (c.g8(g_musicFading))
			while (!c.g8(g_musicFadeDone))
				c.poll();
		if (c.g8(g_musicPlaying))
			MusicStop(c);
		c.s8(g_musicTrack, piece);
		c.s32(g_musicTick, 1);
		c.s8(g_musicFading, 0);
		c.s8(g_musicFadeDone, 0);
		// the header: ticks per beat, a word, percussive, tempo, length;
		// the events from byte 10
		Ptr data = P(c.g16(slot(piece) + 2), c.g16(slot(piece)));
		c.s16(g_adlibPtr, (uint16_t)(data.off + 0xA));
		c.s16(g_adlibPtr + 2, data.sel);
		c.s16(g_musicTicksPerBeat, c.rw(data, 0));
		c.s16(g_adlibSongWord1, c.rw(data, 2));
		c.s16(g_songPercussive, c.rw(data, 4));
		c.s16(g_musicTempo, c.rw(data, 6));
		c.s16(g_adlibSongLen, c.rw(data, 8));
		c.callFar(23, 0x1271); // AdlibInitVoices
		c.s16(g_songPercussive, c.g16(g_songPercussive) ? 0 : 1); // the header's flag is "melodic"
		c.callFar(23, 0x131E, Args().w(c.g8(g_songPercussive))); // AdlibSetRhythmMode
		c.s8(g_musicLoop, loop);
		c.s8(g_musicEnded, 0);
		c.s16(g_musicTempo, (uint16_t)(c.g16(g_musicTempo) << 1));
		startTimer(c, (uint16_t)(c.g16(g_musicTicksPerBeat) * c.g16(g_musicTempo)));
		c.s8(g_midiTickToggle, 1);
		c.s16(g_musicTimerOn, 1);
	} else if (midi(type)) {
		if (c.g8(g_musicPlaying))
			MusicStop(c);
		c.s8(g_musicTrack, piece);
		c.s32(g_musicTick, 1);
		c.s8(g_musicFading, 0);
		c.s8(g_musicFadeDone, 0);
		c.s8(g_musicVolumeDirty, 0);
		c.s8(g_musicLoop, loop);
		c.s8(g_musicEnded, 0);
		c.s16(g_musicFormat, (uint8_t)c.callNear(23, 0x0087)); // MusicDetectFormat
		bool smf = c.g16(g_musicFormat) == 1;
		c.s16(g_musicTicksPerBeat, pieceWord(c, smf, 0xC));
		// until a tempo event: 120 beats per minute (500000 us), 4/4
		c.s16(g_musicTempo, 120);
		c.s8(g_midiTimeSig, 4);
		c.s8(g_midiTimeSig + 1, 4);
		c.s8(g_midiTimeSig + 2, 0x18);
		c.s8(g_midiTimeSig + 3, 8);
		c.s32(g_midiTempo, 200000);
		startTimer(c, (uint16_t)(c.g16(g_musicTicksPerBeat) * c.g16(g_musicTempo)));
		c.s16(g_musicTimerOn, 1);
		c.s32(g_midiDelta, 0);
		if (!smf)
			c.s16(g_musicPos, pieceWord(c, false, 8));
		else
			c.callNear(23, 0x00E9); // MusicSkipSmfHeader
		c.s8(g_midiStatus, (uint8_t)c.callNear(23, 0x0139)); // MusicNextByte
	} else {
		c.s8(g_musicEnded, 1);
	}
}

// procedure MusicFade(step: Byte)   (23:20D2)
// MIDI: the volume down to 0 here (two frames a step); AdLib: MidiTick
// fades by step per tick.
void MusicFade(Ctx &c) {
	uint8_t type = c.g8(g_musicType);
	if (midi(type)) {
		c.s8(g_musicFadeStep, c.argB(6));
		c.s8(g_fadeStartVolume, c.g8(g_musicVolume));
		for (int v = c.g8(g_fadeStartVolume); v >= 0; v--) {
			setVolume(c, (uint8_t)v);
			waitVSync(c);
			waitVSync(c);
		}
		c.s8(g_musicFadeDone, 1);
		c.s8(g_musicFading, 0);
	} else if (type == MUSIC_ADLIB) {
		c.s8(g_musicFading, 1);
		c.s8(g_musicFadeStep, c.argB(6));
		c.s8(g_fadeStartVolume, c.g8(g_musicVolume));
	}
}

// procedure MusicInit   (23:213E)
void MusicInit(Ctx &c) {
	uint8_t type = c.g8(g_musicType);
	if (type != MUSIC_ADLIB && !midi(type)) {
		c.s8(g_musicEnded, 1);
		return;
	}
	c.s8(g_sampleLoop, 0);
	c.s8(g_musicFading, 0);
	c.s8(g_musicFadeStep, 1);
	c.s8(g_musicFadeDone, 1);
	c.s8(g_musicPlaying, 0);
	c.s8(g_musicLoop, 0);
	c.s8(g_musicEnded, 0);
	if (type == MUSIC_ADLIB) {
		c.s32(g_adlibBendCache, 0x7FFFFFFF);
		c.s16(g_adlibBendStep, 0);
		c.s8(g_adlibBendRange, 0);
		c.s8(g_adlibWaveSel, 0);
		c.s8(g_adlibAmDepth, 0);
		c.s8(g_adlibVibDepth, 0);
		c.s8(g_adlibNoteSel, 0);
	}
	c.s16(g_musicTimerOn, 0);
	for (uint8_t s = 1; s <= SLOTS; s++)
		c.s8(slot(s) + SLOT_LOADED, 0);
	if (midi(type)) {
		c.callNear(23, 0x0002); // MpuReset
		c.callNear(23, 0x0032); // MpuEnterUartMode
	}
}

// procedure MusicFreeAll   (23:221A): AdLib only
void MusicFreeAll(Ctx &c) {
	if (c.g8(g_musicType) != MUSIC_ADLIB)
		return;
	if (c.g8(g_musicPlaying))
		MusicStop(c);
	for (uint8_t s = 1; s <= SLOTS; s++)
		if (c.g8(slot(s) + SLOT_LOADED)) {
			memFree(c, s);
			c.s8(slot(s) + SLOT_LOADED, 0);
		}
}

// procedure SetTimerRate(hz: Longint)   (23:2276)
// The PIT's channel 0 at hz; the game's frame clock keeps its pace
// (g_frameTicks timer ticks a frame).
void SetTimerRate(Ctx &c) {
	c.frame(6);
	uint16_t hz = c.argW(6);
	c.s16(g_frameTicks, (uint16_t)(hz / c.g8(g_sayFrames)));
	c.s16(g_timerRate, hz);
	uint16_t divisor = (uint16_t)(0x1234DC / hz); // 1193180 Hz
	c.s16(g_frameTickCount, c.g16(g_frameTicks));
	c.out8(0x43, 0x36);
	c.s16(g_pitStep, divisor);
	c.s16(g_pitStepHigh, divisor ? 0 : 1); // 0: 65536
	c.s16(g_pitAccum, 0);
	c.s8(g_timerBusy, 0);
	c.out8(0x40, (uint8_t)divisor);
	c.out8(0x40, (uint8_t)(divisor >> 8));
	c.cpu.set16(R_AX, (uint16_t)(divisor << 8 | divisor >> 8));
	c.cpu.set16(R_CX, (uint16_t)(0x1234DC % hz)); // the original's division leaves the remainder
}

// procedure MusicSetVolume(v: Byte)   (23:22F0): taken over by the next
// event (MIDI) or tick (AdLib)
void MusicSetVolume(Ctx &c) {
	uint8_t type = c.g8(g_musicType);
	c.cpu.set16(R_AX, (uint16_t)((c.cpu.ax() & 0xFF00) | type));
	if (type == MUSIC_ADLIB || midi(type)) {
		c.cpu.set16(R_AX, (uint16_t)((c.cpu.ax() & 0xFF00) | c.argB(6)));
		c.s8(g_musicVolume, c.argB(6));
		c.s8(g_musicVolumeDirty, 1);
	}
}

void WordHiByte(Ctx &c) {
	c.cpu.set16(R_AX, c.argW(4) >> 8);
	c.retB((uint8_t)(c.argW(4) >> 8));
}
void WordLoByte(Ctx &c) {
	c.cpu.set16(R_AX, c.argW(4) & 0xFF);
	c.retB((uint8_t)c.argW(4));
}

Register reg({
	{"MusicStop", 23, 0x1A24, 0, FAR, MusicStop},
	{"MusicLoad", 23, 0x1AE2, 6, FAR, MusicLoad},
	{"MusicFreeSlot", 23, 0x1D53, 2, FAR, MusicFreeSlot},
	{"MusicPlay", 23, 0x1D97, 4, FAR, MusicPlay},
	{"MusicFade", 23, 0x20D2, 2, FAR, MusicFade},
	{"MusicInit", 23, 0x213E, 0, FAR, MusicInit},
	{"MusicFreeAll", 23, 0x221A, 0, FAR, MusicFreeAll},
	{"SetTimerRate", 23, 0x2276, 4, FAR, SetTimerRate},
	{"MusicSetVolume", 23, 0x22F0, 2, FAR, MusicSetVolume},
	{"WordHiByte", 23, 0x2316, 2, NEAR | RET_AL, WordHiByte},
	{"WordLoByte", 23, 0x232D, 2, NEAR | RET_AL, WordLoByte},
});

} // namespace
} // namespace native

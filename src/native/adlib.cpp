// Music (segment 23): the AdLib driver, Ad Lib Inc.'s sample driver
// (ADLIB.C) in Pascal: 9 melodic voices of two operators, or 6 and 5
// percussion voices (rhythm mode); notes through a table of F-numbers in
// 1/25 half-tone steps for the pitch bend.
#include "globals.h"
#include "native.h"
#include "real.h"

namespace native {
namespace {

constexpr uint8_t MUSIC_ADLIB = 1;
constexpr uint8_t OPERATORS = 18, VOICES = 11, MELODIC_VOICES = 6; // the first percussion voice: 6 (bass drum)
constexpr uint8_t PARAMS = 14; // per operator, g_adlibOpParams
enum Param { KSL, MULTIPLE, FEEDBACK, ATTACK, SUSTAIN, EG, DECAY, RELEASE, LEVEL, AM, VIBRATO, KSR, CONNECTION, WAVE };
constexpr uint8_t BEND_STEPS = 25; // F-number rows per half tone
constexpr int16_t MID_PITCH = 0x2000;
constexpr uint8_t MAX_NOTE = 0x5F;

bool adlib(Ctx &c) { return c.g8(g_musicType) == MUSIC_ADLIB; }
uint8_t param(Ctx &c, uint16_t op, Param p) { return c.g8((uint16_t)(g_adlibOpParams + op * PARAMS + p)); }
uint8_t opReg(Ctx &c, uint16_t op) { return c.g8((uint16_t)(g_adlibOpReg + op)); }
Ptr voicePtr(Ctx &c, uint16_t table, uint16_t voice) {
	return P(c.g16((uint16_t)(table + voice * 4 + 2)), c.g16((uint16_t)(table + voice * 4)));
}
bool rhythm(Ctx &c) { return c.g8(g_adlibRhythm); }

// 23:080D  procedure AdlibWrite(regValue: Word): register (high byte) :=
// value, with the OPL's delays (reads of the status port). Returns the
// original's AX: the last two status reads.
uint16_t write(Ctx &c, uint16_t regValue) {
	c.out8(0x388, (uint8_t)(regValue >> 8));
	uint8_t st = 0;
	for (int k = 0; k < 5; k++)
		st = c.in8(0x388);
	c.out8(0x389, (uint8_t)regValue);
	uint8_t last = 0;
	for (int k = 0; k < 0x18; k++)
		last = c.in8(0x388);
	return (uint16_t)(st << 8 | last);
}
uint16_t write(Ctx &c, uint8_t reg, uint8_t base, uint16_t value) { // the original's word sums
	return write(c, (uint16_t)((reg << 8) + (base << 8) + value));
}

// 23:0925  all operators at full volume
void resetVolumes(Ctx &c) {
	for (uint8_t op = 0; op < OPERATORS; op++)
		c.s8((uint16_t)(g_adlibOpVolume + op), 0x7F);
}

// 23:0946  function AdlibCalcFreqBase(num, den: Longint): Real
// The F-number (times 8) of C at num/den half tones up (ADLIB.C's
// CalcPremFNum): (100 den + 6 num) * 260.44 * 2 / (100 den * 25) * 16384 * 9
// / 111875. The registers as the original's last division leaves them.
Real48 calcFreqBase(Ctx &c, int32_t num, int32_t den) {
	Real48 d100 = realFromLong(c, den * 100);
	Real48 f = realAdd(c, realFromLong(c, num * 6), d100);
	f = realMul(c, f, {0x008F, 0x0000, 0x4B78}); // 26044
	f = realMul(c, f, {0x0082, 0x0000, 0x0000}); // 2
	f = realDiv(c, f, realMul(c, d100, {0x0085, 0x0000, 0x4800})); // 25
	f = realMul(c, f, {0x008F, 0x0000, 0x0000}); // 16384
	f = realMul(c, f, {0x0084, 0x0000, 0x1000}); // 9
	return realDiv(c, f, {0x0091, 0x8000, 0x5A81}); // 111875
}

// 23:0A5C  procedure AdlibBuildFreqRow(var table; row, num, den: Byte):
// the row's 12 F-numbers, a half tone (* 1.06) apart
void buildFreqRow(Ctx &c, Ptr table, uint8_t row, uint8_t num, uint8_t den) {
	int32_t f = realRound(c, calcFreqBase(c, num, den));
	Ptr p = P(table.sel, (uint16_t)(table.off + row * 0x18));
	for (int k = 0; k < 12; k++) {
		if (k)
			f = f * 0x6A / 100;
		c.ww(p, k * 2, (uint16_t)((uint32_t)(f + 4) >> 3));
	}
	c.cpu.loadSeg(S_ES, table.sel);
}

// 23:0B1A  the F-number table (num = 4 * row hundredths of a half tone),
// the half-tone offsets, the note -> octave and note-in-octave tables
void buildFreqTables(Ctx &c) {
	if (!adlib(c))
		return;
	for (uint8_t row = 0; row < BEND_STEPS; row++)
		buildFreqRow(c, c.ds(g_adlibFNums), row, (uint8_t)(row * 4), 100);
	for (uint8_t v = 0; v < VOICES; v++)
		c.s16((uint16_t)(g_adlibHalfTone + v * 2), 0);
	for (int n = 0; n < 96; n++) {
		c.s8((uint16_t)(g_adlibNoteDiv12 + n), (uint8_t)(n / 12));
		c.s8((uint16_t)(g_adlibNoteMod12 + n), (uint8_t)(n % 12));
	}
}

// 23:0BB6  register BDh: AM depth, vibrato depth, rhythm mode, the
// percussion bits
uint16_t updateRhythm(Ctx &c) {
	uint8_t v = (c.g8(g_adlibAmDepth) == 1 ? 0x80 : 0) | (c.g8(g_adlibVibDepth) == 1 ? 0x40 : 0) |
	            (c.g8(g_adlibRhythm) == 1 ? 0x20 : 0);
	return write(c, (uint16_t)((c.g8(g_adlibPercBits) | v) + 0xBD00));
}

// 23:0C22  register 08h: note select. The flag becomes the register bit
// (the next call then writes 0).
void writeNoteSel(Ctx &c) {
	c.s8(g_adlibNoteSel, c.g8(g_adlibNoteSel) == 1 ? 0x40 : 0);
	write(c, (uint16_t)(c.g8(g_adlibNoteSel) + 0x800));
}

// 23:0C46  the voice's frequency and key-on cleared
void keyOff(Ctx &c, uint8_t voice) {
	write(c, voice, 0xA0, 0);
	write(c, voice, 0xB0, 0);
}

// 23:0C6B  procedure AdlibNote(voice: Byte; note: Integer; keyOn: Byte):
// the note (with the voice's half-tone offset) at the voice's bend step
uint16_t note(Ctx &c, uint8_t voice, int16_t n, uint8_t keyOn) {
	c.s8((uint16_t)(g_adlibVoiceKeyOn + voice), keyOn);
	c.s8((uint16_t)(g_adlibVoiceNote + voice), (uint8_t)n);
	n = (int16_t)(n + c.g16((uint16_t)(g_adlibHalfTone + voice * 2)));
	if (n > MAX_NOTE)
		n = MAX_NOTE;
	if (n < 0)
		n = 0;
	uint16_t step = c.rw(voicePtr(c, g_adlibVoicePtr, voice));
	uint16_t fnum = c.g16((uint16_t)(g_adlibFNums + step * 0x18 + c.g8((uint16_t)(g_adlibNoteMod12 + n)) * 2));
	write(c, voice, 0xA0, fnum & 0xFF);
	uint16_t block = (uint16_t)((c.g8((uint16_t)(g_adlibNoteDiv12 + n)) << 2) + (keyOn == 1 ? 0x20 : 0));
	return write(c, voice, 0xB0, (uint16_t)(block + ((fnum >> 8) & 3)));
}

// 23:0D44  register 40h: key scaling and the total level, the
// instrument's level scaled by the operator's volume
void writeLevel(Ctx &c, uint16_t op) {
	uint16_t level = param(c, op, LEVEL) & 0x3F;
	uint16_t v = (uint16_t)(c.g8((uint16_t)(g_adlibOpVolume + op)) * (0x3F - level));
	v = (uint16_t)((uint16_t)(v * 2 + 0x7F) / 0xFE);
	write(c, opReg(c, op), 0x40, (uint16_t)((param(c, op, KSL) << 6) | (uint16_t)(0x3F - v)));
}

// 23:0DBA  register C0h: feedback and connection (modulators only)
void writeFeedback(Ctx &c, uint16_t op) {
	if (c.g8((uint16_t)(g_adlibOpCarrier + op)) == 1)
		return;
	uint16_t v = (uint16_t)((param(c, op, FEEDBACK) << 1) | (param(c, op, CONNECTION) != 1 ? 1 : 0));
	write(c, c.g8((uint16_t)(g_adlibOpChannel + op)), 0xC0, v);
}

// 23:0E13 / 23:0E59  registers 60h (attack, decay), 80h (sustain, release)
void writeAttackDecay(Ctx &c, uint16_t op) {
	write(c, opReg(c, op), 0x60, (uint16_t)((param(c, op, DECAY) & 0xF) | (uint16_t)(param(c, op, ATTACK) << 4)));
}
void writeSustainRelease(Ctx &c, uint16_t op) {
	write(c, opReg(c, op), 0x80, (uint16_t)((param(c, op, RELEASE) & 0xF) | (uint16_t)(param(c, op, SUSTAIN) << 4)));
}

// 23:0E9F  register 20h: AM, vibrato, sustaining (eg), ksr, multiple
void writeAmVibMult(Ctx &c, uint16_t op) {
	uint16_t v = (param(c, op, AM) == 1 ? 0x80 : 0) + (param(c, op, VIBRATO) == 1 ? 0x40 : 0) +
	             (param(c, op, EG) == 1 ? 0x20 : 0) + (param(c, op, KSR) == 1 ? 0x10 : 0);
	write(c, opReg(c, op), 0x20, (uint16_t)((param(c, op, MULTIPLE) & 0xF) + v));
}

// 23:0F52  register E0h: the wave form (with wave select on)
void writeWave(Ctx &c, uint16_t op) {
	write(c, opReg(c, op), 0xE0, c.g8(g_adlibWaveSel) ? param(c, op, WAVE) & 3 : 0);
}

// 23:0F8D  all of the operator's registers
void writeOperator(Ctx &c, uint16_t op) {
	updateRhythm(c);
	writeNoteSel(c);
	writeLevel(c, op);
	writeFeedback(c, op);
	writeAttackDecay(c, op);
	writeSustainRelease(c, op);
	writeAmVibMult(c, op);
	writeWave(c, op);
}

// 23:0FBE  procedure AdlibSetInstrument(op: Word; var params; wave: Word):
// the operator's 13 parameters and its wave form
void setInstrument(Ctx &c, uint16_t op, Ptr params, uint16_t wave) {
	uint16_t to = (uint16_t)(g_adlibOpParams + op * PARAMS);
	for (int k = 0; k < WAVE; k++)
		c.s8((uint16_t)(to + k), c.rb(params, k));
	c.s8((uint16_t)(to + WAVE), (uint8_t)(wave & 3));
	writeOperator(c, op);
}

// 23:1013  procedure AdlibCalcPitchBend(voice, bend: Word)
// The voice's half-tone offset and bend step (in 1/25 half tones) for the
// bend (2000h: none) over g_adlibBendStep; the last result is cached.
// Returns the original's AX.
uint16_t calcPitchBend(Ctx &c, uint16_t voice, uint16_t bend) {
	int32_t t1 = (int32_t)(int16_t)(bend - MID_PITCH) * (int32_t)c.g16(g_adlibBendStep);
	Ptr step = voicePtr(c, g_adlibVoicePtr, voice), old = voicePtr(c, g_adlibOldVoicePtr, voice);
	uint16_t halfTone = (uint16_t)(g_adlibHalfTone + voice * 2);
	if ((int32_t)c.g32(g_adlibBendCache) == t1) {
		c.wd(step, 0, c.rd(old));
		c.s16(halfTone, c.g16(g_adlibOldHalfTone));
		return c.g16(g_adlibOldHalfTone);
	}
	int32_t t2 = t1 / MID_PITCH;
	if (t2 < 0) {
		c.s16(halfTone, (uint16_t)-((BEND_STEPS - 1 - t2) / BEND_STEPS));
		int32_t rest = -t2 % BEND_STEPS;
		c.wd(step, 0, (uint32_t)(rest ? BEND_STEPS - rest : 0));
	} else {
		c.s16(halfTone, (uint16_t)(t2 / BEND_STEPS));
		c.wd(step, 0, (uint32_t)(t2 % BEND_STEPS));
	}
	c.s16(g_adlibOldHalfTone, c.g16(halfTone));
	c.wd(old, 0, c.rd(step));
	c.s32(g_adlibBendCache, (uint32_t)t1);
	return (uint16_t)t1;
}

// the operator that carries a voice's volume
uint8_t carrier(Ctx &c, uint8_t voice) {
	if (voice < MELODIC_VOICES || !rhythm(c))
		return c.g8((uint16_t)(g_adlibVoiceOps + voice * 2 + 1));
	return c.g8((uint16_t)(g_adlibPercOps + (voice - 6) * 2 + (voice == 6 ? 1 : 0)));
}

// procedure AdlibSetDepthFlags(am, vibrato, noteSel: Byte)   (23:11C5)
void AdlibSetDepthFlags(Ctx &c) {
	if (!adlib(c))
		return;
	c.s8(g_adlibAmDepth, c.argB(10));
	c.s8(g_adlibVibDepth, c.argB(8));
	c.s8(g_adlibNoteSel, c.argB(6));
	updateRhythm(c);
	writeNoteSel(c);
}

// procedure AdlibSetPitchBendRange(halfTones: Byte)   (23:11EB): 1..12
void AdlibSetPitchBendRange(Ctx &c) {
	if (!adlib(c))
		return;
	if (c.argB(6) > 12)
		c.setArgB(6, 12);
	if (c.argB(6) < 1)
		c.setArgB(6, 1);
	c.s8(g_adlibBendRange, c.argB(6));
	c.s16(g_adlibBendStep, (uint16_t)(c.g8(g_adlibBendRange) * BEND_STEPS));
}

// procedure AdlibResetWaveforms(on: Word)   (23:121E): all wave forms 0,
// wave select (register 01h) on or off
void AdlibResetWaveforms(Ctx &c) {
	if (!adlib(c))
		return;
	c.s8(g_adlibWaveSel, c.argW(6) == 1 ? 0x20 : 0);
	for (uint8_t op = 0; op < OPERATORS; op++)
		write(c, opReg(c, op), 0xE0, 0);
	c.cpu.set16(R_AX, write(c, (uint16_t)(c.g8(g_adlibWaveSel) + 0x100)));
}

// procedure AdlibSetRhythmMode(on: Byte)   (23:131E)
void AdlibSetRhythmMode(Ctx &c) {
	if (!adlib(c))
		return;
	if (c.argB(6)) { // the percussion voices' frequencies
		keyOff(c, 6);
		keyOff(c, 7);
		keyOff(c, 8);
		note(c, 8, 0x18, 0);
		note(c, 7, 0x1F, 0);
	}
	c.s8(g_adlibRhythm, c.argB(6));
	c.s8(g_adlibPercBits, 0);
}

// procedure AdlibInitVoices   (23:1271): the bend step pointers (from
// the heap), volumes, tables, melodic mode, bend range 1, wave select on
void AdlibInitVoices(Ctx &c) {
	if (!adlib(c))
		return;
	for (uint8_t v = 0; v < VOICES; v++) {
		for (uint16_t table : {g_adlibVoicePtr, g_adlibOldVoicePtr})
			c.s32((uint16_t)(table + v * 4), c.callFar(25, 0x033E, Args().w(4))); // SYS_GetMem
		c.wd(voicePtr(c, g_adlibVoicePtr, v), 0, 0);
		c.wd(voicePtr(c, g_adlibOldVoicePtr, v), 0, 0);
	}
	resetVolumes(c);
	buildFreqTables(c);
	c.callFar(23, 0x131E, Args().w(0)); // AdlibSetRhythmMode
	c.callFar(23, 0x11C5, Args().w(0).w(0).w(0)); // AdlibSetDepthFlags
	c.callFar(23, 0x11EB, Args().w(1)); // AdlibSetPitchBendRange
	c.callFar(23, 0x121E, Args().w(1)); // AdlibResetWaveforms
	c.cpu.loadSeg(S_ES, voicePtr(c, g_adlibOldVoicePtr, VOICES - 1).sel);
}

// procedure AdlibSetChannelVolume(voice, volume: Byte)   (23:135E)
void AdlibSetChannelVolume(Ctx &c) {
	if (!adlib(c))
		return;
	uint8_t op = carrier(c, c.argB(8));
	if (c.argB(6) > 0x7F)
		c.setArgB(6, 0x7F);
	c.s8((uint16_t)(g_adlibOpVolume + op), c.argB(6));
	writeLevel(c, op);
}

// procedure AdlibPitchBend(voice: Byte; bend: Integer)   (23:13D6):
// the voice's note again at the new bend (not the percussion voices 7..10)
void AdlibPitchBend(Ctx &c) {
	if (!adlib(c))
		return;
	uint8_t voice = c.argB(8);
	if (rhythm(c) && voice > 6)
		return;
	if ((int16_t)c.argW(6) > 0x3FFF)
		c.setArgW(6, 0x3FFF);
	calcPitchBend(c, voice, c.argW(6));
	note(c, voice, c.g8((uint16_t)(g_adlibVoiceNote + voice)), c.g8((uint16_t)(g_adlibVoiceKeyOn + voice)));
}

// procedure MusicNoteOn(voice: Byte; note: Integer)   (23:142A)
// An octave down; the percussion voices set their bit (the bass drum and
// the tom-tom with the snare drum a fifth up tuned to the note)
void MusicNoteOn(Ctx &c) {
	if (!adlib(c))
		return;
	uint8_t voice = c.argB(8);
	c.setArgW(6, (uint16_t)(c.argW(6) - 12));
	if ((int16_t)c.argW(6) < 0)
		c.setArgW(6, 0);
	int16_t n = (int16_t)c.argW(6);
	if (voice < MELODIC_VOICES || !rhythm(c)) {
		note(c, voice, n, 1);
		return;
	}
	if (voice == 6) {
		note(c, 6, n, 0);
	} else if (voice == 8) {
		note(c, 8, n, 0);
		note(c, 7, (int16_t)(n + 7), 0);
	}
	c.s8(g_adlibPercBits, c.g8((uint16_t)(g_adlibPercMask + voice - 6)) | c.g8(g_adlibPercBits));
	updateRhythm(c);
}

// procedure MusicNoteOff(voice: Byte)   (23:14AF)
void MusicNoteOff(Ctx &c) {
	if (!adlib(c))
		return;
	uint8_t voice = c.argB(6);
	if (!rhythm(c) || voice < MELODIC_VOICES) {
		c.cpu.set16(R_AX, note(c, voice, c.g8((uint16_t)(g_adlibVoiceNote + voice)), 0));
	} else {
		c.s8(g_adlibPercBits, c.g8(g_adlibPercBits) & ~c.g8((uint16_t)(g_adlibPercMask + voice - 6)));
		c.cpu.set16(R_AX, updateRhythm(c));
	}
}

// procedure MusicSetInstrument(voice: Word; var instrument)   (23:1503)
// An instrument: 13 parameters for each of two operators, then their wave
// forms; a percussion voice other than the bass drum has one operator.
void MusicSetInstrument(Ctx &c) {
	if (!adlib(c))
		return;
	uint16_t voice = c.argW(10);
	Ptr ins = P(c.argW(8), c.argW(6));
	Ptr second = P(ins.sel, (uint16_t)(ins.off + 13));
	uint8_t wave1 = c.rb(ins, 0x1A), wave2 = c.rb(ins, 0x1B);
	if (!rhythm(c) || voice < MELODIC_VOICES) {
		setInstrument(c, c.g8((uint16_t)(g_adlibVoiceOps + voice * 2)), ins, wave1);
		setInstrument(c, c.g8((uint16_t)(g_adlibVoiceOps + voice * 2 + 1)), second, wave2);
	} else if (voice != 6) {
		setInstrument(c, c.g8((uint16_t)(g_adlibPercOps + (voice - 6) * 2)), ins, wave1);
	} else {
		setInstrument(c, c.g8(g_adlibPercOps), ins, wave1);
		setInstrument(c, c.g8(g_adlibPercOps + 1), second, wave2);
	}
}

Register reg({
	{"AdlibSetDepthFlags", 23, 0x11C5, 6, FAR, AdlibSetDepthFlags},
	{"AdlibSetPitchBendRange", 23, 0x11EB, 2, FAR, AdlibSetPitchBendRange},
	{"AdlibResetWaveforms", 23, 0x121E, 2, FAR, AdlibResetWaveforms},
	{"AdlibInitVoices", 23, 0x1271, 0, FAR, AdlibInitVoices},
	{"AdlibSetRhythmMode", 23, 0x131E, 2, FAR, AdlibSetRhythmMode},
	{"AdlibSetChannelVolume", 23, 0x135E, 4, FAR, AdlibSetChannelVolume},
	{"AdlibPitchBend", 23, 0x13D6, 4, FAR, AdlibPitchBend},
	{"MusicNoteOn", 23, 0x142A, 4, FAR, MusicNoteOn},
	{"MusicNoteOff", 23, 0x14AF, 2, FAR, MusicNoteOff},
	{"MusicSetInstrument", 23, 0x1503, 6, FAR, MusicSetInstrument},
});

} // namespace
} // namespace native

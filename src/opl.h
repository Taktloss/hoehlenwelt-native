// A Yamaha YM3812 (OPL2, AdLib) FM synthesizer: the game's AdLib music
// without a CD. Own implementation after the chip's documented behaviour:
// 9 two-operator channels, logarithmic sine and exponent tables, the four
// waveforms, envelopes with key scaling, tremolo and vibrato, feedback and
// the rhythm mode with its 5 percussion instruments.
#pragma once

#include <cstdint>

class Opl2 {
public:
	static constexpr int RATE = 49716; // samples per second (14.318 MHz / 288)

	Opl2();
	void reset();
	void write(uint8_t reg, uint8_t val);
	// the next sample (mono)
	int16_t sample();

private:
	enum EgState : uint8_t { ATTACK, DECAY, SUSTAIN, RELEASE };
	struct Op {
		// registers
		bool am = false, vib = false, egt = false, ksr = false;
		uint8_t mult = 0, ksl = 0, tl = 0, ar = 0, dr = 0, sl = 0, rr = 0, ws = 0;
		// state
		uint32_t phase = 0;
		int env = 511;
		EgState state = RELEASE;
		uint8_t key = 0; // bit 0 normal key on, bit 1 rhythm key on
		int egAcc = 0;
		int out = 0, prevOut = 0; // the last two outputs (feedback)
	};
	struct Channel {
		uint16_t fnum = 0;
		uint8_t block = 0, fb = 0;
		bool cnt = false;
		Op *op[2];
	};

	Op ops_[18];
	Channel ch_[9];
	uint8_t waveEnable_ = 0, nts_ = 0, bd_ = 0;
	uint32_t counter_ = 0, noise_ = 1;
	int trem_ = 0; // tremolo attenuation this sample

	void keyOn(Op &o, uint8_t bit);
	void keyOff(Op &o, uint8_t bit);
	void advance(Channel &c, Op &o, int vibStep);
	int level(const Channel &c, const Op &o) const;
	int wave(const Op &o, int index, int att) const;
	int carrierPhase(const Op &o) const { return (int)(o.phase >> 10); }
};

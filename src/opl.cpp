// The OPL2 synthesizer, see opl.h.
#include "opl.h"

#include <algorithm>
#include <cmath>

namespace {

// -log2(sin) of a quarter sine wave in 1/256 steps, and 2^x for the
// fraction: the chip computes in the logarithmic domain
struct Tables {
	uint16_t logsin[256];
	uint16_t exp[256];
	Tables() {
		const double pi = 3.14159265358979323846;
		for (int i = 0; i < 256; i++) {
			logsin[i] = (uint16_t)std::lround(-std::log2(std::sin((i + 0.5) * pi / 512.0)) * 256.0);
			exp[i] = (uint16_t)std::lround((std::pow(2.0, i / 256.0) - 1.0) * 1024.0);
		}
	}
};
const Tables T;

// frequency multiplier x 2 (0 is 1/2)
const uint8_t MULT2[16] = {1, 2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 20, 24, 24, 30, 30};
// key scale level per octave by the upper 4 bits of the frequency number
const uint8_t KSLROM[16] = {0, 32, 40, 45, 48, 51, 53, 55, 56, 58, 59, 60, 61, 62, 63, 64};
// KSL 1 = 3 dB, 2 = 1.5 dB, 3 = 6 dB per octave
const uint8_t KSLSHIFT[4] = {0, 1, 2, 0};
// register offset -> operator (-1: none)
const int8_t SLOT[32] = {0,  1,  2,  3,  4,  5,  -1, -1, 6,  7,  8,  9,  10, 11, -1, -1,
                         12, 13, 14, 15, 16, 17, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1};

} // namespace

Opl2::Opl2() {
	// operator i: channel (i / 6) * 3 + i % 3, modulator for i % 6 < 3
	for (int i = 0; i < 18; i++)
		ch_[(i / 6) * 3 + i % 3].op[(i % 6) / 3] = &ops_[i];
	reset();
}

void Opl2::reset() {
	for (Op &o : ops_)
		o = Op();
	for (Channel &c : ch_) {
		c.fnum = 0;
		c.block = c.fb = 0;
		c.cnt = false;
	}
	waveEnable_ = nts_ = bd_ = 0;
	counter_ = 0;
	noise_ = 1;
	trem_ = 0;
}

void Opl2::keyOn(Op &o, uint8_t bit) {
	if (!o.key) {
		o.state = ATTACK;
		o.phase = 0;
		o.egAcc = 0;
	}
	o.key |= bit;
}

void Opl2::keyOff(Op &o, uint8_t bit) {
	if (o.key) {
		o.key &= (uint8_t)~bit;
		if (!o.key)
			o.state = RELEASE;
	}
}

void Opl2::write(uint8_t reg, uint8_t val) {
	switch (reg & 0xE0) {
	case 0x00:
		if (reg == 0x01)
			waveEnable_ = val & 0x20;
		else if (reg == 0x08)
			nts_ = (val >> 6) & 1;
		return;
	case 0x20:
	case 0x40:
	case 0x60:
	case 0x80:
	case 0xE0: {
		int s = SLOT[reg & 0x1F];
		if (s < 0)
			return;
		Op &o = ops_[s];
		switch (reg & 0xE0) {
		case 0x20:
			o.am = val & 0x80;
			o.vib = val & 0x40;
			o.egt = val & 0x20;
			o.ksr = val & 0x10;
			o.mult = val & 0x0F;
			break;
		case 0x40:
			o.ksl = val >> 6;
			o.tl = val & 0x3F;
			break;
		case 0x60:
			o.ar = val >> 4;
			o.dr = val & 0x0F;
			break;
		case 0x80:
			o.sl = val >> 4;
			o.rr = val & 0x0F;
			break;
		default:
			o.ws = val & 3;
		}
		return;
	}
	case 0xA0:
		if (reg == 0xBD) {
			bd_ = val;
			bool rh = val & 0x20;
			auto rk = [&](Op &o, bool on) { on ? keyOn(o, 2) : keyOff(o, 2); };
			rk(*ch_[6].op[0], rh && (val & 0x10)); // bass drum: both operators
			rk(*ch_[6].op[1], rh && (val & 0x10));
			rk(*ch_[7].op[1], rh && (val & 0x08)); // snare drum
			rk(*ch_[8].op[0], rh && (val & 0x04)); // tom-tom
			rk(*ch_[8].op[1], rh && (val & 0x02)); // cymbal
			rk(*ch_[7].op[0], rh && (val & 0x01)); // hi-hat
			return;
		}
		if ((reg & 0x0F) > 8)
			return;
		if ((reg & 0xF0) == 0xA0) {
			Channel &c = ch_[reg & 0x0F];
			c.fnum = (uint16_t)((c.fnum & 0x300) | val);
		} else {
			Channel &c = ch_[reg & 0x0F];
			c.fnum = (uint16_t)((c.fnum & 0xFF) | (val & 3) << 8);
			c.block = (val >> 2) & 7;
			for (Op *o : c.op)
				(val & 0x20) ? keyOn(*o, 1) : keyOff(*o, 1);
		}
		return;
	case 0xC0:
		if ((reg & 0xF0) == 0xC0 && (reg & 0x0F) <= 8) {
			Channel &c = ch_[reg & 0x0F];
			c.fb = (val >> 1) & 7;
			c.cnt = val & 1;
		}
		return;
	default:
		return;
	}
}

// one sample further: the phase (with vibrato) and the envelope
void Opl2::advance(Channel &c, Op &o, int vibPos) {
	int f = c.fnum;
	if (o.vib) {
		int r = (f >> 7) & 7;
		if (!(vibPos & 3))
			r = 0;
		else if (vibPos & 1)
			r >>= 1;
		if (!(bd_ & 0x40))
			r >>= 1; // 7 instead of 14 cent
		f += (vibPos & 4) ? -r : r;
	}
	o.phase = (o.phase + (uint32_t)(((f << c.block) * MULT2[o.mult]) >> 1)) & 0xFFFFF;

	int ksrOff = ((c.block << 1) | ((c.fnum >> (nts_ ? 8 : 9)) & 1)) >> (o.ksr ? 0 : 2);
	auto eff = [&](int r) { return r ? std::min(63, r * 4 + ksrOff) : 0; };
	int sustainLevel = (o.sl == 15 ? 31 : o.sl) << 4;
	if (o.state == DECAY && o.env >= sustainLevel)
		o.state = SUSTAIN;
	int rate;
	switch (o.state) {
	case ATTACK: rate = eff(o.ar); break;
	case DECAY: rate = eff(o.dr); break;
	case SUSTAIN: rate = o.egt ? 0 : eff(o.rr); break;
	default: rate = eff(o.rr);
	}
	if (!rate)
		return;
	int hi = rate >> 2, lo = rate & 3, inc4;
	if (hi < 13)
		inc4 = (counter_ & ((1u << (13 - hi)) - 1)) ? 0 : 4 + lo;
	else
		inc4 = (4 + lo) << (hi - 13);
	o.egAcc += inc4;
	int inc = o.egAcc >> 2;
	o.egAcc &= 3;
	if (!inc)
		return;
	if (o.state == ATTACK) {
		o.env = rate >= 60 ? 0 : o.env - (((o.env * inc) >> 3) + 1);
		if (o.env <= 0) {
			o.env = 0;
			o.state = DECAY;
		}
	} else {
		o.env = std::min(511, o.env + inc);
	}
}

// the attenuation in 0.1875 dB steps
int Opl2::level(const Channel &c, const Op &o) const {
	int att = o.env + (o.tl << 2) + (o.am ? trem_ : 0);
	if (o.ksl) {
		int k = (KSLROM[c.fnum >> 6] << 2) - ((8 - c.block) << 5);
		if (k > 0)
			att += k >> KSLSHIFT[o.ksl];
	}
	return std::min(att, 511);
}

// the waveform at the 10-bit phase index, attenuated
int Opl2::wave(const Op &o, int index, int att) const {
	index &= 1023;
	bool neg = index & 512;
	switch (waveEnable_ ? o.ws : 0) {
	case 1: // half sine
		if (neg)
			return 0;
		break;
	case 2: // both halves positive
		neg = false;
		break;
	case 3: // quarter sine pulses
		if (index & 256)
			return 0;
		neg = false;
		break;
	default:
		break;
	}
	int q = index & 255;
	if (index & 256)
		q = 255 - q;
	int l = T.logsin[q] + (att << 3);
	if ((l >> 8) > 12)
		return 0;
	int v = ((T.exp[~l & 0xFF] | 0x400) << 1) >> (l >> 8);
	return neg ? -v : v;
}

int16_t Opl2::sample() {
	counter_++;
	// tremolo 3.7 Hz (4.8 or 1 dB), vibrato 6.1 Hz
	int tpos = (int)((counter_ >> 6) % 210);
	int t = tpos < 105 ? tpos : 210 - tpos;
	trem_ = (bd_ & 0x80) ? t >> 2 : t >> 4;
	int vibPos = (int)((counter_ >> 10) & 7);
	uint32_t bit = ((noise_ >> 14) ^ noise_) & 1;
	noise_ = (noise_ >> 1) | (bit << 22);

	for (Channel &c : ch_)
		for (Op *o : c.op)
			advance(c, *o, vibPos);

	bool rhythm = bd_ & 0x20;
	int sum = 0;
	for (int n = 0; n < 9; n++) {
		Channel &c = ch_[n];
		if (rhythm && n >= 7)
			continue;
		Op &m = *c.op[0], &car = *c.op[1];
		int fb = c.fb ? (m.out + m.prevOut) >> (9 - c.fb) : 0;
		int mo = wave(m, carrierPhase(m) + fb, level(c, m));
		m.prevOut = m.out;
		m.out = mo;
		if (rhythm && n == 6) // bass drum: the carrier only, twice as loud
			sum += 2 * wave(car, carrierPhase(car) + (c.cnt ? 0 : mo), level(c, car));
		else if (c.cnt)
			sum += mo + wave(car, carrierPhase(car), level(c, car));
		else
			sum += wave(car, carrierPhase(car) + mo, level(c, car));
	}
	if (rhythm) {
		// hi-hat, snare and cymbal take their phase from the hi-hat's and
		// the cymbal's phase bits and the noise generator
		Op &hh = *ch_[7].op[0], &sd = *ch_[7].op[1], &tom = *ch_[8].op[0], &cy = *ch_[8].op[1];
		int hp = carrierPhase(hh), cp = carrierPhase(cy);
		int h2 = hp >> 2 & 1, h3 = hp >> 3 & 1, h7 = hp >> 7 & 1, h8 = hp >> 8 & 1;
		int c3 = cp >> 3 & 1, c5 = cp >> 5 & 1;
		int x = (h2 ^ h7) | (h3 ^ c5) | (c3 ^ c5);
		int n = (int)(noise_ & 1);
		int hhIndex = x << 9 | ((x ^ n) ? 0xD0 : 0x34);
		int sdIndex = h8 << 9 | (h8 ^ n) << 8;
		int cyIndex = x << 9 | 0x80;
		sum += 2 * (wave(hh, hhIndex, level(ch_[7], hh)) + wave(sd, sdIndex, level(ch_[7], sd)) +
		            wave(tom, carrierPhase(tom), level(ch_[8], tom)) + wave(cy, cyIndex, level(ch_[8], cy)));
	}
	return (int16_t)std::clamp(sum, -32768, 32767);
}

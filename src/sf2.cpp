// The SoundFont 2 player, see sf2.h.
#include "sf2.h"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <map>
#include <vector>

#include "fileutil.h"

namespace {

// the generators used (SoundFont 2.01, 8.1.2)
enum Gen : int {
	START_OFS = 0,
	END_OFS = 1,
	LOOP_START_OFS = 2,
	LOOP_END_OFS = 3,
	START_COARSE = 4,
	MOD_LFO_TO_PITCH = 5,
	VIB_LFO_TO_PITCH = 6,
	MOD_ENV_TO_PITCH = 7,
	FILTER_FC = 8,
	FILTER_Q = 9,
	MOD_LFO_TO_FILTER = 10,
	MOD_ENV_TO_FILTER = 11,
	END_COARSE = 12,
	MOD_LFO_TO_VOL = 13,
	REVERB_SEND = 16,
	PAN = 17,
	MOD_LFO_DELAY = 21,
	MOD_LFO_FREQ = 22,
	VIB_LFO_DELAY = 23,
	VIB_LFO_FREQ = 24,
	MOD_ENV_DELAY = 25,
	MOD_ENV_ATTACK = 26,
	MOD_ENV_HOLD = 27,
	MOD_ENV_DECAY = 28,
	MOD_ENV_SUSTAIN = 29,
	MOD_ENV_RELEASE = 30,
	KEY_TO_MOD_ENV_HOLD = 31,
	KEY_TO_MOD_ENV_DECAY = 32,
	VOL_ENV_DELAY = 33,
	VOL_ENV_ATTACK = 34,
	VOL_ENV_HOLD = 35,
	VOL_ENV_DECAY = 36,
	VOL_ENV_SUSTAIN = 37,
	VOL_ENV_RELEASE = 38,
	KEY_TO_VOL_ENV_HOLD = 39,
	KEY_TO_VOL_ENV_DECAY = 40,
	INSTRUMENT = 41,
	KEY_RANGE = 43,
	VEL_RANGE = 44,
	LOOP_START_COARSE = 45,
	KEYNUM = 46,
	VELOCITY = 47,
	ATTENUATION = 48,
	LOOP_END_COARSE = 50,
	COARSE_TUNE = 51,
	FINE_TUNE = 52,
	SAMPLE_ID = 53,
	SAMPLE_MODES = 54,
	SCALE_TUNING = 56,
	EXCLUSIVE_CLASS = 57,
	ROOT_KEY = 58,
	GEN_COUNT = 61
};

// the values of generators not given
struct Defaults {
	int16_t v[GEN_COUNT] = {};
	Defaults() {
		v[FILTER_FC] = 13500;
		for (int g : {MOD_LFO_DELAY, VIB_LFO_DELAY, MOD_ENV_DELAY, MOD_ENV_ATTACK, MOD_ENV_HOLD, MOD_ENV_DECAY,
		              MOD_ENV_RELEASE, VOL_ENV_DELAY, VOL_ENV_ATTACK, VOL_ENV_HOLD, VOL_ENV_DECAY, VOL_ENV_RELEASE})
			v[g] = -12000;
		v[KEYNUM] = v[VELOCITY] = v[ROOT_KEY] = -1;
		v[SCALE_TUNING] = 100;
	}
};
const Defaults DEFAULTS;

// preset zone values add to the instrument's, except these
bool additive(int g) {
	switch (g) {
	case START_OFS:
	case END_OFS:
	case LOOP_START_OFS:
	case LOOP_END_OFS:
	case START_COARSE:
	case END_COARSE:
	case LOOP_START_COARSE:
	case LOOP_END_COARSE:
	case INSTRUMENT:
	case KEY_RANGE:
	case VEL_RANGE:
	case KEYNUM:
	case VELOCITY:
	case SAMPLE_ID:
	case SAMPLE_MODES:
	case EXCLUSIVE_CLASS:
	case ROOT_KEY: return false;
	default: return true;
	}
}

struct Zone {
	int16_t gen[GEN_COUNT] = {};
	uint64_t set = 0;
	int link = -1; // preset zone: the instrument, instrument zone: the sample
	bool has(int g) const { return set >> g & 1; }
	int lo(int g) const { return has(g) ? (uint16_t)gen[g] & 0xFF : 0; }
	int hi(int g) const { return has(g) ? (uint16_t)gen[g] >> 8 : 127; }
	bool matches(int key, int vel) const {
		return key >= lo(KEY_RANGE) && key <= hi(KEY_RANGE) && vel >= lo(VEL_RANGE) && vel <= hi(VEL_RANGE);
	}
};

struct Sample {
	uint32_t start, end, loopStart, loopEnd, rate;
	int key, correction;
	uint16_t type;
};

uint16_t rd16(const uint8_t *p) { return (uint16_t)(p[0] | p[1] << 8); }
uint32_t rd32(const uint8_t *p) { return (uint32_t)(p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24); }

float timecents(int tc, int outRate) { // in samples
	if (tc <= -12000)
		return 0;
	return (float)(std::pow(2.0, std::min(tc, 8000) / 1200.0) * outRate);
}
float cbToGain(float cb) { return cb >= 1440 ? 0 : (float)std::pow(10.0, -cb / 200.0); }
float gainToCb(float g) { return g <= 0.0001f ? 960 : -200 * std::log10(g); }
// the default modulators' concave curve for velocity, volume and expression
float concaveCb(int v) { return v <= 0 ? 1440 : (float)(-400 * std::log10(v / 127.0)); }
float lfoHz(int cents) { return (float)(8.176 * std::pow(2.0, cents / 1200.0)); }

// the volume envelope: attenuation in cB (the attack in linear gain)
struct VolEnv {
	enum { DELAY, ATTACK, HOLD, DECAY, SUSTAIN, RELEASE, DONE };
	int stage = DELAY;
	float t = 0, cb = 0;
	float delay = 0, attack = 0, hold = 0, decay = 0, sustain = 0, release = 0;

	float gain() const {
		switch (stage) {
		case DELAY: return 0;
		case ATTACK: return attack > 0 ? t / attack : 1;
		case DONE: return 0;
		default: return cb >= 960 ? 0 : cbToGain(cb);
		}
	}
	void advance(float n) {
		while (n > 0 && stage != SUSTAIN && stage != DONE) {
			if (stage <= HOLD) {
				float len = stage == DELAY ? delay : stage == ATTACK ? attack : hold;
				float use = std::min(n, std::max(0.0f, len - t));
				t += use;
				n -= use;
				if (t >= len) {
					stage++;
					t = 0;
					cb = 0;
				}
			} else if (stage == DECAY) {
				cb = decay > 0 ? cb + n * 1000 / decay : sustain;
				n = 0;
				if (cb >= sustain) {
					cb = sustain;
					stage = SUSTAIN;
				}
			} else { // RELEASE
				cb = release > 0 ? cb + n * 1000 / release : 960;
				n = 0;
				if (cb >= 960)
					stage = DONE;
			}
		}
	}
	void noteOff() {
		if (stage == DONE)
			return;
		if (stage == DELAY)
			cb = 960;
		else if (stage == ATTACK)
			cb = gainToCb(gain());
		stage = RELEASE;
	}
};

// the modulation envelope: 0 .. 1
struct ModEnv {
	enum { DELAY, ATTACK, HOLD, DECAY, SUSTAIN, RELEASE };
	int stage = DELAY;
	float t = 0, value = 0;
	float delay = 0, attack = 0, hold = 0, decay = 0, sustain = 1, release = 0;

	void advance(float n) {
		while (n > 0 && stage != SUSTAIN) {
			if (stage <= HOLD) {
				float len = stage == DELAY ? delay : stage == ATTACK ? attack : hold;
				float use = std::min(n, std::max(0.0f, len - t));
				t += use;
				n -= use;
				value = stage == DELAY ? 0 : stage == ATTACK ? (len > 0 ? t / len : 1) : 1;
				if (t >= len) {
					stage++;
					t = 0;
					if (stage == HOLD)
						value = 1;
				}
			} else if (stage == DECAY) {
				value = decay > 0 ? value - n / decay : sustain;
				n = 0;
				if (value <= sustain) {
					value = sustain;
					stage = SUSTAIN;
				}
			} else { // RELEASE
				value = release > 0 ? value - n / release : 0;
				n = 0;
				if (value < 0)
					value = 0;
				return;
			}
		}
	}
	void noteOff() { stage = RELEASE; }
};

// a triangle LFO, -1 .. 1, after its delay
struct Lfo {
	float delay = 0, phase = 0, inc = 0;
	float value() const {
		if (delay > 0)
			return 0;
		return phase < 0.25f ? 4 * phase : phase < 0.75f ? 2 - 4 * phase : 4 * phase - 4;
	}
	void advance(float n) {
		if (delay > 0) {
			delay -= n;
			return;
		}
		phase += inc * n;
		phase -= std::floor(phase);
	}
};

// the reverb: Schroeder's design with eight parallel low-pass comb filters
// and four allpass filters per side (as in the public domain Freeverb)
class Reverb {
public:
	void init(int rate) {
		static const int COMB[8] = {1116, 1188, 1277, 1356, 1422, 1491, 1557, 1617};
		static const int ALLPASS[4] = {556, 441, 341, 225};
		for (int s = 0; s < 2; s++) {
			for (int k = 0; k < 8; k++)
				comb_[s][k].init((COMB[k] + s * 23) * rate / 44100);
			for (int k = 0; k < 4; k++)
				allpass_[s][k].init((ALLPASS[k] + s * 23) * rate / 44100);
		}
	}
	void process(float in, float &l, float &r) {
		float x = in * 0.015f, out[2];
		for (int s = 0; s < 2; s++) {
			float o = 0;
			for (Comb &c : comb_[s])
				o += c.process(x);
			for (Allpass &a : allpass_[s])
				o = a.process(o);
			out[s] = o;
		}
		// room size 0.2, no damping, width 0.5, level 0.9
		l += out[0] * 2.025f + out[1] * 0.675f;
		r += out[1] * 2.025f + out[0] * 0.675f;
	}

private:
	struct Comb {
		std::vector<float> buf;
		size_t i = 0;
		void init(int n) { buf.assign((size_t)std::max(1, n), 0.0f); }
		float process(float x) {
			float o = buf[i];
			buf[i] = x + o * 0.756f;
			if (++i == buf.size())
				i = 0;
			return o;
		}
	};
	struct Allpass {
		std::vector<float> buf;
		size_t i = 0;
		void init(int n) { buf.assign((size_t)std::max(1, n), 0.0f); }
		float process(float x) {
			float b = buf[i];
			buf[i] = x + b * 0.5f;
			if (++i == buf.size())
				i = 0;
			return b - x;
		}
	};
	Comb comb_[2][8];
	Allpass allpass_[2][4];
};

class Sf2Synth : public Synth {
public:
	bool load(const std::string &path, int outRate, std::string &error);
	void shortMessage(uint8_t status, uint8_t d1, uint8_t d2) override;
	void sysex(const uint8_t *data, size_t len) override;
	void render(int16_t *out, int frames, float gain) override;
	void reset() override;

private:
	struct Preset {
		int bank, program;
		std::vector<Zone> zones;
	};
	std::vector<Preset> presets_;
	std::map<int, int> presetIndex_; // bank * 128 + program
	std::vector<std::vector<Zone>> instruments_;
	std::vector<Sample> samples_;
	std::vector<int16_t> data_;
	int outRate_ = 44100;

	struct Channel {
		int program = 0, bank = 0;
		int volume = 100, expression = 127, pan = 64, modWheel = 0, reverb = 40;
		bool sustain = false;
		int bend = 8192;
		float bendRange = 2; // semitones
		int rpn = 0x3FFF;
		float atten() const { return concaveCb(volume) + concaveCb(expression); }
	};
	Channel ch_[16];

	struct Voice {
		bool active = false, released = false, sustained = false;
		uint8_t ch = 0, key = 0;
		uint32_t age = 0;
		int exclusive = 0;
		// the sample: positions in data_
		double pos = 0;
		uint32_t end = 0, loopStart = 0, loopEnd = 0;
		int loopMode = 0;
		float baseCents = 0, rateRatio = 1;
		// the sound
		float attenCb = 0, pan = 0, reverb = 0;
		float fc = 13500, q = 0;
		bool filtered = false;
		float z1 = 0, z2 = 0;
		int modEnvToPitch = 0, modEnvToFilter = 0, modLfoToPitch = 0, modLfoToFilter = 0, modLfoToVol = 0;
		int vibLfoToPitch = 0;
		VolEnv vol;
		ModEnv mod;
		Lfo modLfo, vibLfo;
		float gain = 0; // at the end of the last block
	};
	static constexpr int VOICES = 128;
	Voice voices_[VOICES];
	uint32_t age_ = 0;
	Reverb reverb_;

	const Preset *findPreset(int bank, int program) const;
	void noteOn(int c, int key, int vel);
	void noteOff(int c, int key);
	void startVoice(int c, int key, int vel, const int *g, const Sample &s);
	Voice &allocVoice();
	void renderVoice(Voice &v, float *l, float *r, float *rev, int n);
	void controller(int c, int cc, int val);
};

bool Sf2Synth::load(const std::string &path, int outRate, std::string &error) {
	outRate_ = outRate;
	FILE *f = fsu::open(path, "rb");
	if (!f) {
		error = "cannot open " + path;
		return false;
	}
	auto fail = [&](const char *e) {
		fclose(f);
		error = std::string(e) + ": " + path;
		return false;
	};
	fsu::seek(f, 0, SEEK_END);
	int64_t fileSize = fsu::tell(f);
	fsu::seek(f, 0, SEEK_SET);
	uint8_t h[12];
	if (fread(h, 1, 12, f) != 12 || memcmp(h, "RIFF", 4) || memcmp(h + 8, "sfbk", 4))
		return fail("no SoundFont 2");
	int64_t riffEnd = 8 + (int64_t)rd32(h + 4);
	std::map<std::string, std::vector<uint8_t>> pdta;
	bool haveSamples = false;
	int64_t pos = 12;
	while (pos + 8 <= riffEnd) {
		fsu::seek(f, pos, SEEK_SET);
		uint8_t ch[12];
		if (fread(ch, 1, 8, f) != 8)
			break;
		uint32_t size = rd32(ch + 4);
		int64_t next = pos + 8 + size + (size & 1);
		if (!memcmp(ch, "LIST", 4) && size >= 4 && fread(ch + 8, 1, 4, f) == 4) {
			bool sdta = !memcmp(ch + 8, "sdta", 4), isPdta = !memcmp(ch + 8, "pdta", 4);
			int64_t sub = pos + 12, listEnd = pos + 8 + size;
			while ((sdta || isPdta) && sub + 8 <= listEnd) {
				fsu::seek(f, sub, SEEK_SET);
				uint8_t sh[8];
				if (fread(sh, 1, 8, f) != 8)
					break;
				uint32_t ss = rd32(sh + 4);
				std::string id((const char *)sh, 4);
				if (sub + 8 + (int64_t)ss > fileSize)
					return fail("SoundFont truncated");
				if (sdta && id == "smpl") {
					data_.resize(ss / 2 + 64); // a little silence after the last sample
					if (fread(data_.data(), 2, ss / 2, f) != ss / 2)
						return fail("SoundFont truncated");
					haveSamples = true;
				} else if (isPdta) {
					std::vector<uint8_t> &d = pdta[id];
					d.resize(ss);
					if (fread(d.data(), 1, ss, f) != ss)
						return fail("SoundFont truncated");
				}
				sub += 8 + ss + (ss & 1);
			}
		}
		pos = next;
	}
	fclose(f);
	f = nullptr;
	for (const char *id : {"phdr", "pbag", "pgen", "inst", "ibag", "igen", "shdr"})
		if (pdta[id].empty()) {
			error = std::string("SoundFont without ") + id + ": " + path;
			return false;
		}
	if (!haveSamples) {
		error = "SoundFont without samples: " + path;
		return false;
	}
#if defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_BIG_ENDIAN__
	for (int16_t &s : data_)
		s = (int16_t)rd16((const uint8_t *)&s);
#endif

	const std::vector<uint8_t> &phdr = pdta["phdr"], &pbag = pdta["pbag"], &pgen = pdta["pgen"];
	const std::vector<uint8_t> &inst = pdta["inst"], &ibag = pdta["ibag"], &igen = pdta["igen"];
	const std::vector<uint8_t> &shdr = pdta["shdr"];
	size_t nPbag = pbag.size() / 4, nPgen = pgen.size() / 4, nIbag = ibag.size() / 4, nIgen = igen.size() / 4;

	// the zones of bags [b0, b1): the global zone (the first without a link)
	// gives the defaults of the others
	auto zones = [](const std::vector<uint8_t> &bag, size_t nBag, const std::vector<uint8_t> &gen, size_t nGen,
	                size_t b0, size_t b1, int linkGen) {
		std::vector<Zone> out;
		Zone global;
		for (size_t b = b0; b < b1 && b + 1 < nBag; b++) {
			Zone z;
			size_t g0 = rd16(&bag[b * 4]), g1 = std::min<size_t>(rd16(&bag[(b + 1) * 4]), nGen);
			for (size_t g = g0; g < g1; g++) {
				int op = rd16(&gen[g * 4]);
				int16_t amount = (int16_t)rd16(&gen[g * 4 + 2]);
				if (op == linkGen) {
					z.link = (uint16_t)amount;
					break;
				}
				if (op < GEN_COUNT) {
					z.gen[op] = amount;
					z.set |= 1ull << op;
				}
			}
			if (z.link < 0) {
				if (b == b0)
					global = z;
				continue;
			}
			out.push_back(z);
		}
		for (Zone &z : out)
			for (int g = 0; g < GEN_COUNT; g++)
				if (!z.has(g) && global.has(g)) {
					z.gen[g] = global.gen[g];
					z.set |= 1ull << g;
				}
		return out;
	};

	for (size_t k = 0; k + 1 < shdr.size() / 46; k++) {
		const uint8_t *p = &shdr[k * 46];
		Sample s{rd32(p + 20),     rd32(p + 24), rd32(p + 28), rd32(p + 32), rd32(p + 36),
		         p[40] > 127 ? 60 : p[40], (int8_t)p[41], rd16(p + 44)};
		if (s.end > data_.size() - 64 || s.start >= s.end || !s.rate)
			s.type = 0x8000; // unusable
		samples_.push_back(s);
	}
	for (size_t k = 0; k + 1 < inst.size() / 22; k++) {
		std::vector<Zone> z = zones(ibag, nIbag, igen, nIgen, rd16(&inst[k * 22 + 20]), rd16(&inst[(k + 1) * 22 + 20]),
		                            SAMPLE_ID);
		z.erase(std::remove_if(z.begin(), z.end(), [&](const Zone &x) { return x.link >= (int)samples_.size(); }),
		        z.end());
		instruments_.push_back(std::move(z));
	}
	for (size_t k = 0; k + 1 < phdr.size() / 38; k++) {
		const uint8_t *p = &phdr[k * 38];
		Preset pr{(int)rd16(p + 22), (int)rd16(p + 20),
		          zones(pbag, nPbag, pgen, nPgen, rd16(p + 24), rd16(p + 38 + 24), INSTRUMENT)};
		pr.zones.erase(std::remove_if(pr.zones.begin(), pr.zones.end(),
		                              [&](const Zone &x) { return x.link >= (int)instruments_.size(); }),
		               pr.zones.end());
		presetIndex_.emplace(pr.bank * 128 + pr.program, (int)presets_.size());
		presets_.push_back(std::move(pr));
	}
	if (presets_.empty()) {
		error = "SoundFont without instruments: " + path;
		return false;
	}
	reverb_.init(outRate);
	reset();
	return true;
}

const Sf2Synth::Preset *Sf2Synth::findPreset(int bank, int program) const {
	auto find = [&](int b, int p) -> const Preset * {
		auto it = presetIndex_.find(b * 128 + p);
		return it == presetIndex_.end() ? nullptr : &presets_[(size_t)it->second];
	};
	if (const Preset *p = find(bank, program))
		return p;
	if (bank == 128)
		return find(128, 0);
	if (const Preset *p = find(0, program))
		return p;
	return nullptr;
}

void Sf2Synth::reset() {
	for (Channel &c : ch_)
		c = Channel();
	for (Voice &v : voices_)
		v.active = false;
}

Sf2Synth::Voice &Sf2Synth::allocVoice() {
	Voice *best = nullptr;
	for (Voice &v : voices_) {
		if (!v.active)
			return v;
		// else the quietest released voice, or the oldest one
		auto score = [](const Voice &x) { return (x.released ? 0.0f : 10.0f) + x.gain; };
		if (!best || score(v) < score(*best) || (score(v) == score(*best) && v.age < best->age))
			best = &v;
	}
	return *best;
}

void Sf2Synth::noteOn(int c, int key, int vel) {
	if (!vel) {
		noteOff(c, key);
		return;
	}
	const Channel &chan = ch_[c];
	const Preset *p = c == 9 ? findPreset(128, chan.program) : findPreset(chan.bank, chan.program);
	if (!p)
		return;
	age_++;
	for (const Zone &pz : p->zones) {
		if (!pz.matches(key, vel))
			continue;
		for (const Zone &iz : instruments_[(size_t)pz.link]) {
			if (!iz.matches(key, vel))
				continue;
			const Sample &s = samples_[(size_t)iz.link];
			if (s.type & 0x8000)
				continue;
			int g[GEN_COUNT];
			for (int k = 0; k < GEN_COUNT; k++) {
				g[k] = iz.has(k) ? iz.gen[k] : DEFAULTS.v[k];
				if (pz.has(k) && additive(k))
					g[k] += pz.gen[k];
			}
			startVoice(c, key, vel, g, s);
		}
	}
}

void Sf2Synth::startVoice(int c, int key, int vel, const int *g, const Sample &s) {
	// another note of the same exclusive class (a closing hi-hat) ends
	if (g[EXCLUSIVE_CLASS])
		for (Voice &o : voices_)
			if (o.active && o.ch == c && o.exclusive == g[EXCLUSIVE_CLASS] && o.age != age_) {
				o.vol.noteOff();
				o.vol.release = outRate_ * 0.005f;
				o.released = true;
			}
	Voice &v = allocVoice();
	v = Voice();
	v.active = true;
	v.ch = (uint8_t)c;
	v.key = (uint8_t)key;
	v.age = age_;
	v.exclusive = g[EXCLUSIVE_CLASS];

	int64_t size = (int64_t)data_.size() - 64;
	int64_t start = (int64_t)s.start + g[START_OFS] + 32768ll * g[START_COARSE];
	int64_t end = (int64_t)s.end + g[END_OFS] + 32768ll * g[END_COARSE];
	int64_t ls = (int64_t)s.loopStart + g[LOOP_START_OFS] + 32768ll * g[LOOP_START_COARSE];
	int64_t le = (int64_t)s.loopEnd + g[LOOP_END_OFS] + 32768ll * g[LOOP_END_COARSE];
	start = std::clamp<int64_t>(start, 0, size - 1);
	end = std::clamp<int64_t>(end, start + 1, size);
	v.pos = (double)start;
	v.end = (uint32_t)end;
	int mode = g[SAMPLE_MODES] & 3;
	if ((mode == 1 || mode == 3) && ls >= start && le > ls + 1 && le <= end) {
		v.loopMode = mode;
		v.loopStart = (uint32_t)ls;
		v.loopEnd = (uint32_t)le;
	}
	int root = g[ROOT_KEY] >= 0 ? g[ROOT_KEY] : s.key;
	int pitchKey = g[KEYNUM] >= 0 ? g[KEYNUM] : key;
	v.baseCents = (float)((pitchKey - root) * g[SCALE_TUNING] + g[COARSE_TUNE] * 100 + g[FINE_TUNE] + s.correction);
	v.rateRatio = (float)s.rate / (float)outRate_;

	int velocity = g[VELOCITY] >= 0 ? g[VELOCITY] : vel;
	// the initial attenuation scaled as by the EMU8000 the fonts are made for
	v.attenCb = std::max(0.0f, g[ATTENUATION] * 0.4f) + concaveCb(velocity);
	v.pan = std::clamp(g[PAN], -500, 500) / 1000.0f;
	v.reverb = std::clamp(g[REVERB_SEND], 0, 1000) / 1000.0f;
	v.fc = (float)g[FILTER_FC];
	v.q = (float)std::max(0, g[FILTER_Q]);
	v.modEnvToPitch = g[MOD_ENV_TO_PITCH];
	v.modEnvToFilter = g[MOD_ENV_TO_FILTER];
	v.modLfoToPitch = g[MOD_LFO_TO_PITCH];
	v.modLfoToFilter = g[MOD_LFO_TO_FILTER];
	v.modLfoToVol = g[MOD_LFO_TO_VOL];
	v.vibLfoToPitch = g[VIB_LFO_TO_PITCH];
	v.filtered = v.fc < 13500 || v.q > 0 || v.modEnvToFilter || v.modLfoToFilter;

	v.modLfo.delay = timecents(g[MOD_LFO_DELAY], outRate_);
	v.modLfo.inc = lfoHz(g[MOD_LFO_FREQ]) / outRate_;
	v.vibLfo.delay = timecents(g[VIB_LFO_DELAY], outRate_);
	v.vibLfo.inc = lfoHz(g[VIB_LFO_FREQ]) / outRate_;

	v.vol.delay = timecents(g[VOL_ENV_DELAY], outRate_);
	v.vol.attack = timecents(g[VOL_ENV_ATTACK], outRate_);
	v.vol.hold = timecents(g[VOL_ENV_HOLD] + (60 - key) * g[KEY_TO_VOL_ENV_HOLD], outRate_);
	v.vol.decay = timecents(g[VOL_ENV_DECAY] + (60 - key) * g[KEY_TO_VOL_ENV_DECAY], outRate_);
	v.vol.sustain = (float)std::clamp(g[VOL_ENV_SUSTAIN], 0, 1440);
	v.vol.release = timecents(g[VOL_ENV_RELEASE], outRate_);
	v.mod.delay = timecents(g[MOD_ENV_DELAY], outRate_);
	v.mod.attack = timecents(g[MOD_ENV_ATTACK], outRate_);
	v.mod.hold = timecents(g[MOD_ENV_HOLD] + (60 - key) * g[KEY_TO_MOD_ENV_HOLD], outRate_);
	v.mod.decay = timecents(g[MOD_ENV_DECAY] + (60 - key) * g[KEY_TO_MOD_ENV_DECAY], outRate_);
	v.mod.sustain = 1.0f - std::clamp(g[MOD_ENV_SUSTAIN], 0, 1000) / 1000.0f;
	v.mod.release = timecents(g[MOD_ENV_RELEASE], outRate_);
}

void Sf2Synth::noteOff(int c, int key) {
	for (Voice &v : voices_)
		if (v.active && v.ch == c && v.key == key && !v.released) {
			if (ch_[c].sustain) {
				v.sustained = true;
			} else {
				v.released = true;
				v.vol.noteOff();
				v.mod.noteOff();
			}
		}
}

void Sf2Synth::controller(int c, int cc, int val) {
	Channel &ch = ch_[c];
	switch (cc) {
	case 0: ch.bank = val; break;
	case 1: ch.modWheel = val; break;
	case 6: // data entry: the pitch bend range (RPN 0)
		if (ch.rpn == 0)
			ch.bendRange = (float)val;
		break;
	case 7: ch.volume = val; break;
	case 10: ch.pan = val; break;
	case 11: ch.expression = val; break;
	case 38:
		if (ch.rpn == 0)
			ch.bendRange = std::floor(ch.bendRange) + val / 100.0f;
		break;
	case 64:
		ch.sustain = val >= 64;
		if (!ch.sustain)
			for (Voice &v : voices_)
				if (v.active && v.ch == c && v.sustained) {
					v.sustained = false;
					v.released = true;
					v.vol.noteOff();
					v.mod.noteOff();
				}
		break;
	case 91: ch.reverb = val; break;
	case 98:
	case 99: ch.rpn = 0x3FFF; break; // NRPN: not supported
	case 100: ch.rpn = (ch.rpn & 0x3F80) | val; break;
	case 101: ch.rpn = (ch.rpn & 0x7F) | val << 7; break;
	case 120: // all sound off
		for (Voice &v : voices_)
			if (v.ch == c)
				v.active = false;
		break;
	case 121: // reset all controllers
		ch.modWheel = 0;
		ch.expression = 127;
		ch.sustain = false;
		ch.bend = 8192;
		ch.rpn = 0x3FFF;
		break;
	case 123: // all notes off
	case 124:
	case 125:
	case 126:
	case 127:
		for (Voice &v : voices_)
			if (v.active && v.ch == c && !v.released) {
				v.released = true;
				v.sustained = false;
				v.vol.noteOff();
				v.mod.noteOff();
			}
		break;
	default: break;
	}
}

void Sf2Synth::shortMessage(uint8_t status, uint8_t d1, uint8_t d2) {
	int c = status & 0x0F;
	switch (status & 0xF0) {
	case 0x80: noteOff(c, d1); break;
	case 0x90: noteOn(c, d1, d2); break;
	case 0xB0: controller(c, d1, d2); break;
	case 0xC0: ch_[c].program = d1; break;
	case 0xE0: ch_[c].bend = d1 | d2 << 7; break;
	default: break;
	}
}

void Sf2Synth::sysex(const uint8_t *data, size_t len) {
	// General MIDI on, Roland GS reset
	bool gm = len >= 4 && data[0] == 0x7E && data[2] == 0x09 && data[3] == 0x01;
	bool gs = len >= 7 && data[0] == 0x41 && data[2] == 0x42 && data[3] == 0x12 && data[4] == 0x40 && data[5] == 0x00 &&
	          data[6] == 0x7F;
	if (gm || gs)
		reset();
}

void Sf2Synth::renderVoice(Voice &v, float *l, float *r, float *rev, int n) {
	const Channel &ch = ch_[v.ch];
	float modEnv = v.mod.value, modLfo = v.modLfo.value(), vibLfo = v.vibLfo.value();
	float cents = v.baseCents + (ch.bend - 8192) / 8192.0f * ch.bendRange * 100 + modEnv * v.modEnvToPitch +
	              modLfo * v.modLfoToPitch + vibLfo * (v.vibLfoToPitch + ch.modWheel * 50 / 127.0f);
	cents = std::clamp(cents, -24000.0f, 24000.0f); // broken fonts
	double step = std::pow(2.0, cents / 1200.0) * v.rateRatio;

	float b0 = 1, b1 = 0, b2 = 0, a1 = 0, a2 = 0;
	if (v.filtered) {
		float fc = std::clamp(v.fc + modEnv * v.modEnvToFilter + modLfo * v.modLfoToFilter, 1500.0f, 13500.0f);
		float hz = std::min(lfoHz((int)fc), outRate_ * 0.45f);
		float qLin = (float)std::pow(10.0, v.q / 200.0); // cB -> linear
		float w = 2 * 3.14159265f * hz / outRate_, cw = std::cos(w), alpha = std::sin(w) / (2 * qLin);
		float a0 = 1 + alpha, comp = 1 / std::sqrt(qLin);
		b0 = (1 - cw) / 2 / a0 * comp;
		b1 = (1 - cw) / a0 * comp;
		b2 = b0;
		a1 = -2 * cw / a0;
		a2 = (1 - alpha) / a0;
	}

	float target = v.vol.gain() * cbToGain(v.attenCb + ch.atten() + modLfo * v.modLfoToVol);
	float g = v.gain, dg = (target - g) / n;
	float p = std::clamp(v.pan + (ch.pan - 64) / 128.0f, -0.5f, 0.5f);
	float pl = std::cos((p + 0.5f) * 1.5707963f), pr = std::sin((p + 0.5f) * 1.5707963f);
	float send = std::min(1.0f, v.reverb + ch.reverb * 0.2f / 127);

	const int16_t *d = data_.data();
	bool loop = v.loopMode == 1 || (v.loopMode == 3 && !v.released);
	for (int i = 0; i < n; i++) {
		uint32_t ip = (uint32_t)v.pos;
		float fr = (float)(v.pos - ip);
		uint32_t nx = ip + 1;
		if (loop && nx >= v.loopEnd)
			nx = v.loopStart;
		float s0 = d[ip], s1 = nx < v.end ? d[nx] : 0;
		float s = (s0 + (s1 - s0) * fr) * (1.0f / 32768);
		if (v.filtered) {
			float y = b0 * s + v.z1;
			v.z1 = b1 * s - a1 * y + v.z2;
			v.z2 = b2 * s - a2 * y;
			s = y;
		}
		g += dg;
		s *= g;
		l[i] += s * pl;
		r[i] += s * pr;
		rev[i] += s * send;
		v.pos += step;
		if (loop) {
			if (v.pos >= v.loopEnd)
				v.pos = v.loopStart + std::fmod(v.pos - v.loopStart, (double)(v.loopEnd - v.loopStart));
		} else if (v.pos >= v.end) {
			v.active = false;
			break;
		}
	}
	v.gain = target;
	v.vol.advance((float)n);
	v.mod.advance((float)n);
	v.modLfo.advance((float)n);
	v.vibLfo.advance((float)n);
	if (v.vol.stage == VolEnv::DONE || (v.released && target < 0.00005f && v.vol.gain() < 0.00005f))
		v.active = false;
}

// loud chords bent towards full scale instead of cut off (1 = full scale)
static float softLimit(float x) {
	constexpr float KNEE = 0.8f;
	float a = std::fabs(x);
	if (a <= KNEE)
		return x;
	return std::copysign(KNEE + (1 - KNEE) * std::tanh((a - KNEE) / (1 - KNEE)), x);
}

void Sf2Synth::render(int16_t *out, int frames, float gain) {
	constexpr int BLOCK = 64;
	float l[BLOCK], r[BLOCK], rev[BLOCK];
	// the overall level: about that of the CD music
	float scale = gain * 0.7f;
	for (int done = 0; done < frames; done += BLOCK) {
		int n = std::min(BLOCK, frames - done);
		std::fill(l, l + n, 0.0f);
		std::fill(r, r + n, 0.0f);
		std::fill(rev, rev + n, 0.0f);
		for (Voice &v : voices_)
			if (v.active)
				renderVoice(v, l, r, rev, n);
		for (int i = 0; i < n; i++) {
			reverb_.process(rev[i], l[i], r[i]);
			int16_t *o = out + (size_t)(done + i) * 2;
			o[0] = (int16_t)std::clamp(o[0] + (int)std::lrint(softLimit(l[i] * scale) * 32767), -32768, 32767);
			o[1] = (int16_t)std::clamp(o[1] + (int)std::lrint(softLimit(r[i] * scale) * 32767), -32768, 32767);
		}
	}
}

} // namespace

std::unique_ptr<Synth> createSf2Synth(const std::string &path, int outRate, std::string &error) {
	auto s = std::make_unique<Sf2Synth>();
	if (!s->load(path, outRate, error))
		return nullptr;
	return s;
}

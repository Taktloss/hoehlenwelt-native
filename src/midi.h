// Music output: receives the raw MIDI byte stream the game sends to the
// MPU-401 and the AdLib register writes, and renders them to PCM.
#pragma once

#include <cstdint>
#include <deque>
#include <memory>
#include <mutex>
#include <string>
#include <vector>

class Opl2;

class Synth {
public:
	virtual ~Synth() = default;
	virtual void shortMessage(uint8_t status, uint8_t d1, uint8_t d2) = 0;
	virtual void sysex(const uint8_t *data, size_t len) { (void)data; (void)len; }
	virtual void render(int16_t *out, int frames) = 0; // adds to stereo buffer
	virtual void reset() {}
};

class Midi {
public:
	Midi();
	~Midi();

	// returns false if no synthesizer could be created
	bool openSoundFont(const std::string &path, std::string &error);
	bool active() const { return synth_ != nullptr; }

	// AdLib music: the OPL2 synthesizer (opl.h) plays the register writes
	void enableOpl(int outRate);
	bool oplEnabled() const { return opl_ != nullptr; }

	void sendByte(uint8_t b);
	void oplWrite(uint8_t reg, uint8_t val);
	// adds to the stereo buffer; `volume` in percent (AdLib music)
	void render(int16_t *out, int frames, int volume = 100);

private:
	std::mutex mtx_;
	std::unique_ptr<Synth> synth_;
	uint8_t running_ = 0;
	uint8_t data_[2];
	int need_ = 0, have_ = 0;
	bool inSysex_ = false;
	std::vector<uint8_t> sysex_;

	// the register writes with their time, played this much later so that
	// they keep their spacing within an audio buffer
	static constexpr int64_t OPL_DELAY_US = 50000;
	struct OplWrite {
		int64_t us;
		uint8_t reg, val;
	};
	std::unique_ptr<Opl2> opl_;
	std::deque<OplWrite> oplQueue_;
	int outRate_ = 44100;
	double oplPos_ = 1; // position between the last two chip samples
	int oplPrev_ = 0, oplCur_ = 0;
	// fixed gain from the chip's level to the CD music's
	static constexpr int OPL_GAIN = 4;
};

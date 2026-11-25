#include "midi.h"

#include <algorithm>
#include <chrono>

#include "opl.h"

static int64_t steadyUs() {
	return std::chrono::duration_cast<std::chrono::microseconds>(
	           std::chrono::steady_clock::now().time_since_epoch())
	    .count();
}

Midi::Midi() = default;
Midi::~Midi() = default;

bool Midi::openSoundFont(const std::string &path, std::string &error) {
	(void)path;
	error = "no software synthesizer built in";
	return false;
}

static int dataBytes(uint8_t status) {
	switch (status & 0xF0) {
	case 0xC0:
	case 0xD0:
		return 1;
	case 0xF0:
		return 0;
	default:
		return 2;
	}
}

void Midi::sendByte(uint8_t b) {
	std::lock_guard<std::mutex> lk(mtx_);
	if (inSysex_) {
		if (b == 0xF7) {
			inSysex_ = false;
			if (synth_)
				synth_->sysex(sysex_.data(), sysex_.size());
			sysex_.clear();
		} else if (!(b & 0x80)) {
			sysex_.push_back(b);
		} else {
			inSysex_ = false;
			sysex_.clear();
		}
		if (inSysex_ || b == 0xF7)
			return;
	}
	if (b >= 0xF8)
		return; // real-time
	if (b == 0xF0) {
		inSysex_ = true;
		sysex_.clear();
		return;
	}
	if (b & 0x80) {
		running_ = b;
		need_ = dataBytes(b);
		have_ = 0;
		return;
	}
	if (!running_)
		return;
	data_[have_++] = b;
	if (have_ >= need_) {
		if (synth_)
			synth_->shortMessage(running_, data_[0], need_ > 1 ? data_[1] : 0);
		have_ = 0;
	}
}

void Midi::enableOpl(int outRate) {
	std::lock_guard<std::mutex> lk(mtx_);
	outRate_ = outRate;
	opl_ = std::make_unique<Opl2>();
}

void Midi::oplWrite(uint8_t reg, uint8_t val) {
	std::lock_guard<std::mutex> lk(mtx_);
	if (!opl_)
		return;
	if (oplQueue_.size() > 100000) // not played (no audio): keep the newest
		oplQueue_.pop_front();
	oplQueue_.push_back({steadyUs(), reg, val});
}

void Midi::render(int16_t *out, int frames, int volume) {
	std::lock_guard<std::mutex> lk(mtx_);
	if (synth_)
		synth_->render(out, frames);
	if (!opl_)
		return;
	int64_t now = steadyUs() - OPL_DELAY_US;
	double step = (double)Opl2::RATE / outRate_;
	for (int i = 0; i < frames; i++) {
		int64_t t = now + (int64_t)i * 1000000 / outRate_;
		while (!oplQueue_.empty() && oplQueue_.front().us <= t) {
			opl_->write(oplQueue_.front().reg, oplQueue_.front().val);
			oplQueue_.pop_front();
		}
		oplPos_ += step;
		while (oplPos_ >= 1) {
			oplPrev_ = oplCur_;
			oplCur_ = opl_->sample();
			oplPos_ -= 1;
		}
		int s = (int)(oplPrev_ + (oplCur_ - oplPrev_) * oplPos_) * OPL_GAIN * volume / 100;
		out[i * 2] = (int16_t)std::clamp(out[i * 2] + s, -32768, 32767);
		out[i * 2 + 1] = (int16_t)std::clamp(out[i * 2 + 1] + s, -32768, 32767);
	}
}

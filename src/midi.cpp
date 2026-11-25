#include "midi.h"

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>

#include "opl.h"
#include "sf2.h"

static int64_t steadyUs() {
	return std::chrono::duration_cast<std::chrono::microseconds>(
	           std::chrono::steady_clock::now().time_since_epoch())
	    .count();
}

Midi::Midi() = default;
Midi::~Midi() = default;

bool Midi::openSoundFont(const std::string &path, int outRate, std::string &error) {
	std::unique_ptr<Synth> s = createSf2Synth(path, outRate, error);
	if (!s)
		return false;
	std::lock_guard<std::mutex> lk(mtx_);
	outRate_ = outRate;
	synth_ = std::move(s);
	return true;
}

void Midi::queueMidi(MidiMessage m) {
	if (!synth_)
		return;
	if (midiQueue_.size() > 100000) // not played (no audio): keep the newest
		midiQueue_.pop_front();
	m.us = steadyUs();
	midiQueue_.push_back(std::move(m));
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
	// tests: the bytes as sent
	static FILE *dump = getenv("HWSAGA_MIDI_DUMP") ? fopen(getenv("HWSAGA_MIDI_DUMP"), "wb") : nullptr;
	if (dump) {
		fputc(b, dump);
		fflush(dump);
	}
	if (inSysex_) {
		if (b == 0xF7) {
			inSysex_ = false;
			queueMidi({0, 0xF0, 0, 0, sysex_});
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
		queueMidi({0, running_, data_[0], (uint8_t)(need_ > 1 ? data_[1] : 0), {}});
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
	int64_t now = steadyUs() - OPL_DELAY_US;
	if (synth_) {
		// in pieces of 32 frames, the messages due before each
		constexpr int PIECE = 32;
		for (int done = 0; done < frames; done += PIECE) {
			int64_t t = now + (int64_t)done * 1000000 / outRate_;
			while (!midiQueue_.empty() && midiQueue_.front().us <= t) {
				MidiMessage &m = midiQueue_.front();
				if (m.status == 0xF0)
					synth_->sysex(m.sysex.data(), m.sysex.size());
				else
					synth_->shortMessage(m.status, m.d1, m.d2);
				midiQueue_.pop_front();
			}
			synth_->render(out + (size_t)done * 2, std::min(PIECE, frames - done), volume / 100.0f);
		}
	}
	if (!opl_)
		return;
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

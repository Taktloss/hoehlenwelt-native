// CPU image filters for the 640x480 game screen: an edge-directed pixel-art
// scaler (own implementation of the xBR idea, any factor 2..6) and a CRT
// look (scanlines + aperture mask). The output is factor x larger in both
// directions; the renderer then scales it to the window.
#pragma once

#include <condition_variable>
#include <cstdint>
#include <functional>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

struct FilterSpec {
	bool linear = false; // SDL scaling quality (only for "linear")
	bool xbr = false;    // edge-directed scaler
	bool crt = false;    // scanlines and mask
	bool cpu() const { return xbr || crt; }
};

// "nearest", "linear", "xbr", "crt", "xbr+crt"; false if unknown
bool parseFilter(const std::string &name, FilterSpec &out);

class ImageFilter {
public:
	// threads <= 0: one per CPU core, at most 8
	explicit ImageFilter(int threads = 0);
	~ImageFilter();
	ImageFilter(const ImageFilter &) = delete;
	ImageFilter &operator=(const ImageFilter &) = delete;

	void configure(const FilterSpec &spec, int factor, int width, int height);
	int factor() const { return n_; }
	int outWidth() const { return w_ * n_; }
	int outHeight() const { return h_ * n_; }
	// src: w*h ARGB8888; dst: outWidth()*outHeight() ARGB8888; overlay (if
	// any) draws into dst after scaling, before the CRT look
	void run(const uint32_t *src, uint32_t *dst, const std::function<void(uint32_t *)> &overlay = {});

private:
	FilterSpec spec_;
	int n_ = 1, w_ = 0, h_ = 0;
	// padded source copy (2 pixels on every side) and neighbour distances
	int pw_ = 0;
	std::vector<uint32_t> pad_;
	std::vector<uint16_t> dRight_, dDown_, dMain_, dAnti_;
	// coverage tables (0..256): [line type][N*N] for the bottom-right corner
	std::vector<uint16_t> cover_[4];
	// CRT: per output row and mask column, a multiplier per channel (0..256+)
	std::vector<uint16_t> crtMul_;

	const uint32_t *src_ = nullptr;
	uint32_t *dst_ = nullptr;

	void buildTables();
	void prepare(int y0, int y1);
	void scaleRows(int y0, int y1);
	void nearestRows(int y0, int y1);
	void crtRows(int y0, int y1);

	// simple worker pool: every job is split into horizontal stripes
	std::vector<std::thread> workers_;
	std::mutex mu_;
	std::condition_variable cv_, doneCv_;
	std::function<void(int, int)> job_;
	int jobRows_ = 0;
	int generation_ = 0, pending_ = 0;
	bool quit_ = false;
	void parallel(int rows, const std::function<void(int, int)> &fn);
	void workerLoop(int index);
};

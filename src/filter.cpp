// CPU image filters, see filter.h.
//
// The scaler follows the idea of Hyllian's xBR: for each corner of a source
// pixel E, two weighted sums of colour differences along the two diagonal
// directions decide whether an edge crosses the corner; if it does, the
// corner is blended towards the neighbour colour along a 45 degree, shallow
// or steep line. Unlike xBR (fixed 2x/3x/4x shaders) the blend area is a
// coverage table computed for any factor, so the same code serves 2x..6x.
// Written from scratch for this project (no xBR/xBRZ/HQx source used).
#include "filter.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <cstring>
#include <utility>

bool parseFilter(const std::string &name, FilterSpec &out) {
	FilterSpec s;
	size_t pos = 0;
	bool any = false;
	while (pos <= name.size()) {
		size_t end = name.find('+', pos);
		if (end == std::string::npos)
			end = name.size();
		std::string part = name.substr(pos, end - pos);
		for (auto &c : part)
			c = (char)tolower((unsigned char)c);
		if (part == "nearest" || part == "none")
			;
		else if (part == "linear" || part == "smooth")
			s.linear = true;
		else if (part == "xbr")
			s.xbr = true;
		else if (part == "crt")
			s.crt = true;
		else
			return false;
		any = true;
		pos = end + 1;
	}
	if (!any)
		return false;
	out = s;
	return true;
}

// ------------------------------------------------------------- colour math

// perceptual-ish distance: luma counts double, chroma half (0..~1000)
static inline int colorDist(uint32_t a, uint32_t b) {
	if (a == b)
		return 0;
	int dr = (int)((a >> 16) & 0xFF) - (int)((b >> 16) & 0xFF);
	int dg = (int)((a >> 8) & 0xFF) - (int)((b >> 8) & 0xFF);
	int db = (int)(a & 0xFF) - (int)(b & 0xFF);
	int y = (77 * dr + 150 * dg + 29 * db) >> 8;
	int u = db - y, v = dr - y;
	// a different coverage (sprites with transparency, premultiplied) is an
	// edge as well; the game screen is opaque everywhere
	int da = (int)(a >> 24) - (int)(b >> 24);
	return 2 * std::abs(y) + ((std::abs(u) + std::abs(v)) >> 1) + 2 * std::abs(da) + 1;
}

// a + (b - a) * t / 256 per channel, alpha included (stays FF for opaque
// pixels)
static inline uint32_t mix(uint32_t a, uint32_t b, uint32_t t) {
	uint32_t s = 256 - t;
	uint32_t rb = (((a & 0xFF00FFu) * s + (b & 0xFF00FFu) * t) >> 8) & 0xFF00FFu;
	uint32_t g = (((a & 0x00FF00u) * s + (b & 0x00FF00u) * t) >> 8) & 0x00FF00u;
	uint32_t al = (((a >> 24) * s + (b >> 24) * t) >> 8) << 24;
	return al | rb | g;
}

static constexpr int SIMILAR = 24; // below this two colours count as equal

// ------------------------------------------------------------- setup

ImageFilter::ImageFilter(int threads) {
	unsigned hw = std::thread::hardware_concurrency();
	int total = threads > 0 ? std::min(threads, 64) : (int)std::clamp(hw ? hw : 1u, 1u, 8u);
	int extra = total - 1;
	for (int i = 0; i < extra; i++)
		workers_.emplace_back([this, i] { workerLoop(i + 1); });
}

ImageFilter::~ImageFilter() {
	{
		std::lock_guard<std::mutex> lk(mu_);
		quit_ = true;
	}
	cv_.notify_all();
	for (auto &t : workers_)
		t.join();
}

void ImageFilter::configure(const FilterSpec &spec, int factor, int width, int height) {
	spec_ = spec;
	n_ = std::clamp(factor, 1, 8);
	w_ = width;
	h_ = height;
	pw_ = w_ + 4;
	size_t np = (size_t)pw_ * (h_ + 4);
	pad_.assign(np, 0xFF000000u);
	dRight_.assign(np, 0);
	dDown_.assign(np, 0);
	dMain_.assign(np, 0);
	dAnti_.assign(np, 0);
	buildTables();
}

// Coverage of the bottom-right corner of an n x n block by the regions
// beyond the blend lines (block coordinates u right, v down, 0..1):
//   0: u + v > 1.5 (45 degrees), 1: u + 2v > 2 (shallow),
//   2: 2u + v > 2 (steep), 3: shallow or steep.
void ImageFilter::buildTables() {
	const int n = n_, ss = 16;
	for (int t = 0; t < 4; t++)
		cover_[t].assign((size_t)n * n, 0);
	for (int j = 0; j < n; j++)
		for (int i = 0; i < n; i++) {
			int cnt[4] = {0, 0, 0, 0};
			for (int sy = 0; sy < ss; sy++)
				for (int sx = 0; sx < ss; sx++) {
					double u = (i + (sx + 0.5) / ss) / n, v = (j + (sy + 0.5) / ss) / n;
					bool d = u + v > 1.5, sh = u + 2 * v > 2, st = 2 * u + v > 2;
					cnt[0] += d;
					cnt[1] += sh;
					cnt[2] += st;
					cnt[3] += sh || st;
				}
			for (int t = 0; t < 4; t++)
				cover_[t][(size_t)j * n + i] = (uint16_t)((cnt[t] * 256 + ss * ss / 2) / (ss * ss));
		}

	// CRT: a beam centred a bit above the middle of each source row, so even
	// at 2x the lower output row is the darker gap; RGB stripe mask over
	// output columns. Overall gain compensates the lost brightness.
	crtMul_.assign((size_t)n * 3 * 3, 256);
	for (int j = 0; j < n; j++) {
		double t = (j + 0.5) / n;
		double d = std::min(1.0, std::fabs(t - 0.4) / 0.5);
		double beam = spec_.crt ? 1.0 - 0.55 * d * d : 1.0;
		for (int m = 0; m < 3; m++)
			for (int c = 0; c < 3; c++) { // c: 0 red, 1 green, 2 blue
				double mask = (c == m) ? 1.0 : 0.82;
				double gain = 1.22;
				crtMul_[((size_t)j * 3 + m) * 3 + c] = (uint16_t)std::lround(beam * mask * gain * 256);
			}
	}
}

// ------------------------------------------------------------- threads

void ImageFilter::workerLoop(int index) {
	int seen = 0;
	for (;;) {
		std::function<void(int, int)> fn;
		int rows;
		{
			std::unique_lock<std::mutex> lk(mu_);
			cv_.wait(lk, [&] { return quit_ || generation_ != seen; });
			if (quit_)
				return;
			seen = generation_;
			fn = job_;
			rows = jobRows_;
		}
		int parts = (int)workers_.size() + 1;
		int y0 = rows * index / parts, y1 = rows * (index + 1) / parts;
		if (y0 < y1)
			fn(y0, y1);
		{
			std::lock_guard<std::mutex> lk(mu_);
			if (--pending_ == 0)
				doneCv_.notify_one();
		}
	}
}

void ImageFilter::parallel(int rows, const std::function<void(int, int)> &fn) {
	int parts = (int)workers_.size() + 1;
	if (parts == 1) {
		fn(0, rows);
		return;
	}
	{
		std::lock_guard<std::mutex> lk(mu_);
		job_ = fn;
		jobRows_ = rows;
		pending_ = parts - 1;
		generation_++;
	}
	cv_.notify_all();
	int y1 = rows / parts;
	if (y1 > 0)
		fn(0, y1);
	std::unique_lock<std::mutex> lk(mu_);
	doneCv_.wait(lk, [&] { return pending_ == 0; });
}

// ------------------------------------------------------------- filtering

void ImageFilter::run(const uint32_t *src, uint32_t *dst, const std::function<void(uint32_t *)> &overlay) {
	src_ = src;
	dst_ = dst;
	// an overlay goes between scaling and the CRT look: two passes then
	bool split = overlay && spec_.crt;
	if (spec_.xbr) {
		// padded copy with replicated border
		for (int y = 0; y < h_ + 4; y++) {
			int sy = std::clamp(y - 2, 0, h_ - 1);
			const uint32_t *s = src + (size_t)sy * w_;
			uint32_t *p = &pad_[(size_t)y * pw_];
			p[0] = p[1] = s[0];
			memcpy(p + 2, s, (size_t)w_ * 4);
			p[w_ + 2] = p[w_ + 3] = s[w_ - 1];
		}
		parallel(h_ + 3, [this](int y0, int y1) { prepare(y0, y1); });
		parallel(h_, [this, split](int y0, int y1) {
			scaleRows(y0, y1);
			if (spec_.crt && !split)
				crtRows(y0, y1);
		});
	} else {
		parallel(h_, [this, split](int y0, int y1) {
			nearestRows(y0, y1);
			if (spec_.crt && !split)
				crtRows(y0, y1);
		});
	}
	if (overlay)
		overlay(dst);
	if (split)
		parallel(h_, [this](int y0, int y1) { crtRows(y0, y1); });
}

// neighbour distances in the padded image: right, down, down-right ("main"
// diagonal) and down-left ("anti" diagonal)
void ImageFilter::prepare(int y0, int y1) {
	for (int y = y0; y < y1; y++) {
		const uint32_t *p = &pad_[(size_t)y * pw_];
		const uint32_t *q = p + pw_;
		size_t o = (size_t)y * pw_;
		for (int x = 0; x < pw_; x++) {
			dRight_[o + x] = (uint16_t)(x + 1 < pw_ ? colorDist(p[x], p[x + 1]) : 0);
			dDown_[o + x] = (uint16_t)colorDist(p[x], q[x]);
			dMain_[o + x] = (uint16_t)(x + 1 < pw_ ? colorDist(p[x], q[x + 1]) : 0);
			dAnti_[o + x] = (uint16_t)(x > 0 ? colorDist(p[x], q[x - 1]) : 0);
		}
	}
}

namespace {

// Corner analysis in a frame rotated so that the corner examined is the
// bottom-right one: x grows towards SX, y towards SY. Neighbours of E (0,0):
//   B (0,-1)  C (1,-1)  D (-1,0)  F (1,0)  G (-1,1)  H (0,1)  I (1,1)
//   F4 (2,0)  H5 (0,2)  I4 (2,1)  I5 (1,2)
struct Ctx {
	const uint32_t *pad;
	const uint16_t *dr, *dd, *dm, *da;
	int pw;
	size_t base; // padded index of E
};

template <int SX, int SY> struct Corner {
	static inline size_t at(const Ctx &c, int dx, int dy) {
		return c.base + (ptrdiff_t)(dy * SY) * c.pw + dx * SX;
	}
	static inline uint32_t px(const Ctx &c, int dx, int dy) { return c.pad[at(c, dx, dy)]; }
	// distance of two diagonal neighbours (rotated offsets)
	static inline int diag(const Ctx &c, int x1, int y1, int x2, int y2) {
		int ax = x1 * SX, ay = y1 * SY, bx = x2 * SX, by = y2 * SY;
		if (ay > by) {
			std::swap(ax, bx);
			std::swap(ay, by);
		}
		size_t i = c.base + (ptrdiff_t)ay * c.pw + ax;
		return bx > ax ? c.dm[i] : c.da[i];
	}
	// distance of two orthogonal neighbours
	static inline int ortho(const Ctx &c, int x1, int y1, int x2, int y2) {
		int ax = x1 * SX, ay = y1 * SY, bx = x2 * SX, by = y2 * SY;
		if (ay > by || ax > bx) {
			std::swap(ax, bx);
			std::swap(ay, by);
		}
		size_t i = c.base + (ptrdiff_t)ay * c.pw + ax;
		return by > ay ? c.dd[i] : c.dr[i];
	}

	// returns line type 0..3 and sets col, or -1 for no blend
	static inline int analyse(const Ctx &c, uint32_t &col) {
		int eF = ortho(c, 0, 0, 1, 0), eH = ortho(c, 0, 0, 0, 1);
		if (eF == 0 || eH == 0)
			return -1;
		int hf = diag(c, 0, 1, 1, 0), ei = diag(c, 0, 0, 1, 1);
		int wd1 = diag(c, 0, 0, 1, -1) + diag(c, 0, 0, -1, 1) + diag(c, 1, 1, 2, 0) + diag(c, 1, 1, 0, 2) + 4 * hf;
		int wd2 = diag(c, 0, 1, -1, 0) + diag(c, 0, 1, 1, 2) + diag(c, 1, 0, 2, 1) + diag(c, 1, 0, 0, -1) + 4 * ei;
		if (wd1 >= wd2)
			return -1;
		// keep the corners of solid rectangles (xBR's extra condition)
		uint32_t E = px(c, 0, 0), F = px(c, 1, 0), H = px(c, 0, 1), B = px(c, 0, -1), D = px(c, -1, 0);
		uint32_t I = px(c, 1, 1), C = px(c, 1, -1), G = px(c, -1, 1);
		auto same = [](uint32_t a, uint32_t b) { return colorDist(a, b) < SIMILAR; };
		bool ok = (!same(F, B) && !same(H, D)) ||
		          (same(E, I) && !same(F, px(c, 2, 1)) && !same(H, px(c, 1, 2))) || same(E, G) || same(E, C);
		if (!ok)
			return -1;
		col = eF <= eH ? F : H;
		int fg = colorDist(F, G), hc = colorDist(H, C);
		bool shallow = fg * 2 <= hc && !same(E, G) && !same(D, G);
		bool steep = hc * 2 <= fg && !same(E, C) && !same(B, C);
		return shallow && steep ? 3 : shallow ? 1 : steep ? 2 : 0;
	}
};

} // namespace

void ImageFilter::scaleRows(int y0, int y1) {
	const int n = n_, ow = w_ * n;
	Ctx c{pad_.data(), dRight_.data(), dDown_.data(), dMain_.data(), dAnti_.data(), pw_, 0};
	for (int y = y0; y < y1; y++) {
		for (int x = 0; x < w_; x++) {
			c.base = (size_t)(y + 2) * pw_ + x + 2;
			uint32_t E = pad_[c.base];
			uint32_t col[4];
			int type[4];
			type[0] = Corner<1, 1>::analyse(c, col[0]);   // bottom-right
			type[1] = Corner<-1, 1>::analyse(c, col[1]);  // bottom-left
			type[2] = Corner<1, -1>::analyse(c, col[2]);  // top-right
			type[3] = Corner<-1, -1>::analyse(c, col[3]); // top-left
			uint32_t *out = dst_ + (size_t)y * n * ow + (size_t)x * n;
			if ((type[0] & type[1] & type[2] & type[3]) == -1) {
				for (int j = 0; j < n; j++)
					std::fill(out + (size_t)j * ow, out + (size_t)j * ow + n, E);
				continue;
			}
			for (int j = 0; j < n; j++) {
				uint32_t *row = out + (size_t)j * ow;
				for (int i = 0; i < n; i++) {
					uint32_t v = E;
					for (int k = 0; k < 4; k++) {
						if (type[k] < 0)
							continue;
						int ti = (k & 1) ? n - 1 - i : i;
						int tj = (k & 2) ? n - 1 - j : j;
						uint32_t a = cover_[type[k]][(size_t)tj * n + ti];
						if (a)
							v = mix(v, col[k], a);
					}
					row[i] = v;
				}
			}
		}
	}
}

void ImageFilter::nearestRows(int y0, int y1) {
	const int n = n_, ow = w_ * n;
	for (int y = y0; y < y1; y++) {
		const uint32_t *s = src_ + (size_t)y * w_;
		uint32_t *row = dst_ + (size_t)y * n * ow;
		for (int x = 0; x < w_; x++)
			std::fill(row + (size_t)x * n, row + (size_t)x * n + n, s[x]);
		for (int j = 1; j < n; j++)
			memcpy(row + (size_t)j * ow, row, (size_t)ow * 4);
	}
}

void ImageFilter::crtRows(int y0, int y1) {
	const int n = n_, ow = w_ * n;
	for (int y = y0 * n; y < y1 * n; y++) {
		uint32_t *row = dst_ + (size_t)y * ow;
		const uint16_t *mul = &crtMul_[(size_t)(y % n) * 9];
		for (int x = 0; x < ow; x++) {
			const uint16_t *m = mul + (x % 3) * 3;
			uint32_t p = row[x];
			uint32_t r = std::min<uint32_t>(255, (((p >> 16) & 0xFF) * m[0]) >> 8);
			uint32_t g = std::min<uint32_t>(255, (((p >> 8) & 0xFF) * m[1]) >> 8);
			uint32_t b = std::min<uint32_t>(255, ((p & 0xFF) * m[2]) >> 8);
			row[x] = 0xFF000000u | (r << 16) | (g << 8) | b;
		}
	}
}

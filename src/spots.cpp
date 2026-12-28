#include "spots.h"

#include <algorithm>

namespace {

constexpr int REACH = 54; // how far an edge glows, in thirds of a pixel
constexpr float DIM = 0.40f;
constexpr uint32_t GLOW = 0xFFC860, GLOW_HOVER = 0xFFECB0;

// colour c with opacity a over black with opacity dim, as one ARGB value
uint32_t over(uint32_t c, float a, float dim) {
	float sum = a + dim * (1 - a);
	if (sum <= 0)
		return 0;
	uint32_t r = (uint32_t)(sum * 255 + 0.5f) << 24;
	for (int sh = 0; sh < 24; sh += 8)
		r |= (uint32_t)((float)(c >> sh & 255) * a / sum + 0.5f) << sh;
	return r;
}

struct Ramp {
	uint32_t in[2][REACH + 1], out[2][REACH + 1]; // [under the mouse][distance]
	Ramp() {
		for (int i = 0; i <= REACH; i++) {
			float f = 1.0f - (float)i / REACH;
			in[0][i] = over(GLOW, 0.05f + 0.13f * f * f, 0);
			in[1][i] = over(GLOW_HOVER, 0.16f + 0.22f * f * f, 0);
			// the rectangles do not follow the drawn shapes: fade into the dark
			out[0][i] = over(GLOW, 0.20f * f * f * f, DIM * (1 - f * f));
			out[1][i] = over(GLOW_HOVER, 0.42f * f * f * f, DIM * (1 - f * f));
		}
	}
};

} // namespace

const std::vector<uint32_t> &SpotLayer::render(const SpotScene &s) {
	static const Ramp ramp;
	constexpr size_t N = (size_t)W * H;
	label_.assign(N, 0);
	near_.assign(N, 0);
	dist_.assign(N, REACH);
	out_.assign(N, 0);
	const int top = std::clamp(s.top, 0, H), bottom = std::clamp(s.bottom, top, H);
	for (const Spot &r : s.spots) {
		// rounded corners
		int rad = std::max(0, std::min({12, (r.x1 - r.x0 + 1) / 3, (r.y1 - r.y0 + 1) / 3}));
		for (int y = std::max(r.y0, top); y <= r.y1 && y < bottom; y++) {
			int dy = std::max({r.y0 + rad - y, y - (r.y1 - rad), 0});
			for (int x = std::max(r.x0, 0); x <= r.x1 && x < W; x++) {
				int dx = std::max({r.x0 + rad - x, x - (r.x1 - rad), 0});
				if (dx * dx + dy * dy <= rad * rad + rad)
					label_[(size_t)y * W + x] = (uint8_t)r.id;
			}
		}
	}
	// distance to the nearest edge between two places (chamfer 3-4)
	for (int y = top; y < bottom; y++)
		for (int x = 0; x < W; x++) {
			size_t i = (size_t)y * W + x;
			uint8_t p = label_[i];
			auto edge = [&](uint8_t q) {
				if (q != p) {
					dist_[i] = 0;
					near_[i] = p ? p : q;
				}
			};
			if (x)
				edge(label_[i - 1]);
			if (x + 1 < W)
				edge(label_[i + 1]);
			if (y > top)
				edge(label_[i - W]);
			if (y + 1 < bottom)
				edge(label_[i + W]);
		}
	auto take = [&](size_t i, size_t j, int cost) {
		int d = dist_[j] + cost;
		if (d < dist_[i]) {
			dist_[i] = (uint8_t)d;
			near_[i] = near_[j];
		}
	};
	for (int y = top; y < bottom; y++)
		for (int x = 0; x < W; x++) {
			size_t i = (size_t)y * W + x;
			if (x)
				take(i, i - 1, 3);
			if (y > top) {
				take(i, i - W, 3);
				if (x)
					take(i, i - W - 1, 4);
				if (x + 1 < W)
					take(i, i - W + 1, 4);
			}
		}
	for (int y = bottom - 1; y >= top; y--)
		for (int x = W - 1; x >= 0; x--) {
			size_t i = (size_t)y * W + x;
			if (x + 1 < W)
				take(i, i + 1, 3);
			if (y + 1 < bottom) {
				take(i, i + W, 3);
				if (x + 1 < W)
					take(i, i + W + 1, 4);
				if (x)
					take(i, i + W - 1, 4);
			}
		}
	for (size_t i = (size_t)top * W; i < (size_t)bottom * W; i++) {
		uint8_t p = label_[i], t = p ? p : near_[i];
		bool hot = t && t == s.hover;
		out_[i] = p ? ramp.in[hot][dist_[i]] : ramp.out[hot][t ? dist_[i] : REACH];
	}
	return out_;
}

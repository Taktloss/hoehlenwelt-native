// High-resolution drawing of scaled sprites, see hires.h.
#include "hires.h"

#include <algorithm>
#include <cmath>

namespace hires {

bool enabled = false;

namespace {
std::vector<Sprite> sprites;
}

void record(Sprite &&s) {
	forget(s.key);
	sprites.push_back(std::move(s));
}

void forget(uint32_t key) {
	sprites.erase(std::remove_if(sprites.begin(), sprites.end(), [key](const Sprite &s) { return s.key == key; }),
	              sprites.end());
}

void clear() { sprites.clear(); }

bool any() { return !sprites.empty(); }

void prepare(const uint8_t *vram, const uint32_t pal[256], uint32_t *base) {
	for (size_t k = 0; k < sprites.size();) {
		Sprite &s = sprites[k];
		s.vis.assign((size_t)s.w * s.h, 0);
		int total = 0, kept = 0;
		for (int y = 0; y < s.h; y++) {
			int sy = s.y0 + y;
			if (sy < 0 || sy >= 480)
				continue;
			for (int x = 0; x < s.w; x++) {
				int sx = s.x0 + x;
				if (sx < 0 || sx >= 640)
					continue;
				size_t i = (size_t)y * s.w + x;
				uint8_t v = vram[sy * 640 + sx];
				if (s.drawn[i] >= 0) {
					total++;
					if (v == s.drawn[i]) {
						kept++;
						s.vis[i] = 1;
					}
				} else if (s.allowed[i] && v == s.before[i]) {
					s.vis[i] = 1;
				}
			}
		}
		// the frame no longer shows this sprite (moved on, other room, ...)
		if (total == 0 || kept * 10 < total * 8) {
			sprites.erase(sprites.begin() + (long)k);
			continue;
		}
		for (int y = 0; y < s.h; y++)
			for (int x = 0; x < s.w; x++) {
				size_t i = (size_t)y * s.w + x;
				if (s.vis[i] && s.drawn[i] >= 0)
					base[(s.y0 + y) * 640 + s.x0 + x] = pal[s.before[i]];
			}
		k++;
	}
}

namespace {

// "sharp bilinear": texels stay crisp, their borders are smoothed over about
// one output pixel (k = output pixels per texel)
inline float sharpen(float f, float k) {
	return std::clamp((f - 0.5f) * k + 0.5f, 0.0f, 1.0f);
}

// source coordinate at screen position u (pixel centres at k + 0.5) and the
// source pixels per screen pixel there
inline float mapPos(const std::vector<float> &m, float u, float &step) {
	float p = u - 0.5f;
	int n = (int)m.size();
	int k = std::clamp((int)std::floor(p), 0, n - 2);
	step = m[k + 1] - m[k];
	return m[k] + (p - (float)k) * step;
}

void drawSprite(const Sprite &s, const uint32_t pal[256], uint32_t *out, int n) {
	const int ow = 640 * n, oh = 480 * n;
	int X0 = std::max(0, s.x0 * n), X1 = std::min(ow, (s.x0 + s.w) * n);
	int Y0 = std::max(0, s.y0 * n), Y1 = std::min(oh, (s.y0 + s.h) * n);
	auto texel = [&](int x, int y) -> int {
		if (x < 0 || y < 0 || x >= s.srcW || y >= s.srcH)
			return 0;
		return s.src[(size_t)y * s.srcW + x];
	};
	for (int Y = Y0; Y < Y1; Y++) {
		int ly = Y / n - s.y0;
		float stepY;
		float t = mapPos(s.sy, ((float)Y + 0.5f) / (float)n - (float)s.y0, stepY);
		int iy = (int)std::floor(t);
		float fy = sharpen(t - (float)iy, (float)n / std::max(stepY, 0.25f));
		uint32_t *row = out + (size_t)Y * ow;
		for (int X = X0; X < X1; X++) {
			int lx = X / n - s.x0;
			if (!s.vis[(size_t)ly * s.w + lx])
				continue;
			float stepX;
			float u = mapPos(s.sx, ((float)X + 0.5f) / (float)n - (float)s.x0, stepX);
			int ix = (int)std::floor(u);
			float fx = sharpen(u - (float)ix, (float)n / std::max(stepX, 0.25f));
			int c[4] = {texel(ix, iy), texel(ix + 1, iy), texel(ix, iy + 1), texel(ix + 1, iy + 1)};
			float w[4] = {(1 - fx) * (1 - fy), fx * (1 - fy), (1 - fx) * fy, fx * fy};
			float a = 0, r = 0, g = 0, b = 0;
			for (int j = 0; j < 4; j++) {
				if (!c[j] || w[j] <= 0)
					continue;
				uint32_t p = pal[s.map[c[j]]];
				a += w[j];
				r += w[j] * (float)((p >> 16) & 0xFF);
				g += w[j] * (float)((p >> 8) & 0xFF);
				b += w[j] * (float)(p & 0xFF);
			}
			if (a <= 0.004f)
				continue;
			// r, g, b are premultiplied by a
			uint32_t d = row[X];
			float ia = 1 - a;
			int R = (int)(r + ia * (float)((d >> 16) & 0xFF) + 0.5f);
			int G = (int)(g + ia * (float)((d >> 8) & 0xFF) + 0.5f);
			int B = (int)(b + ia * (float)(d & 0xFF) + 0.5f);
			row[X] = 0xFF000000u | (uint32_t)std::min(R, 255) << 16 | (uint32_t)std::min(G, 255) << 8 |
			         (uint32_t)std::min(B, 255);
		}
	}
}

} // namespace

void composite(const uint32_t pal[256], uint32_t *out, int factor) {
	for (const Sprite &s : sprites)
		drawSprite(s, pal, out, factor);
}

} // namespace hires

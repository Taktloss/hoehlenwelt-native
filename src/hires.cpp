// High-resolution drawing of scaled sprites, see hires.h.
#include "hires.h"

#include "filter.h"

#include <algorithm>
#include <cmath>
#include <memory>

namespace hires {

bool enabled = false;
bool soft = false;

namespace {
// the sprites in the back buffer (being drawn), on the screen, and in the
// picture last presented (what prepare and composite work on)
std::vector<Sprite> next, screen, sprites;
}

void record(Sprite &&s) {
	forget(s.key);
	next.push_back(std::move(s));
}

void forget(uint32_t key) {
	next.erase(std::remove_if(next.begin(), next.end(), [key](const Sprite &s) { return s.key == key; }), next.end());
}

void commit() { screen = next; }

void latch() { sprites = screen; }

void clear() {
	next.clear();
	screen.clear();
	sprites.clear();
}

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

// the sprite in premultiplied ARGB (transparent = 0), scaled q x with the
// xbr filter (which treats a change of coverage as an edge)
const std::vector<uint32_t> &scaledSprite(const Sprite &s, const uint32_t pal[256], int q) {
	static std::unique_ptr<ImageFilter> filter;
	static std::vector<uint32_t> in, out;
	if (!filter)
		filter = std::make_unique<ImageFilter>(1);
	FilterSpec spec;
	spec.xbr = true;
	if (filter->factor() != q || filter->outWidth() != s.srcW * q || filter->outHeight() != s.srcH * q)
		filter->configure(spec, q, s.srcW, s.srcH);
	in.resize((size_t)s.srcW * s.srcH);
	for (size_t i = 0; i < in.size(); i++)
		in[i] = s.src[i] ? 0xFF000000u | (pal[s.map[s.src[i]]] & 0xFFFFFFu) : 0;
	out.resize((size_t)s.srcW * q * s.srcH * q);
	filter->run(in.data(), out.data());
	return out;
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
	// premultiplied colour and coverage at source position (u, t), bilinear
	// between the four texels with the weights fx, fy
	struct Acc {
		float a = 0, r = 0, g = 0, b = 0;
	};
	auto sample = [&](Acc &acc, float u, float t, float fx, float fy, float weight) {
		int ix = (int)std::floor(u), iy = (int)std::floor(t);
		int c[4] = {texel(ix, iy), texel(ix + 1, iy), texel(ix, iy + 1), texel(ix + 1, iy + 1)};
		float w[4] = {(1 - fx) * (1 - fy), fx * (1 - fy), (1 - fx) * fy, fx * fy};
		for (int j = 0; j < 4; j++) {
			if (!c[j] || w[j] <= 0)
				continue;
			uint32_t p = pal[s.map[c[j]]];
			float k = w[j] * weight;
			acc.a += k;
			acc.r += k * (float)((p >> 16) & 0xFF);
			acc.g += k * (float)((p >> 8) & 0xFF);
			acc.b += k * (float)(p & 0xFF);
		}
	};
	// soft: the sprite scaled with xbr (premultiplied ARGB, q x larger)
	int q = n;
	const std::vector<uint32_t> *big = soft ? &scaledSprite(s, pal, q) : nullptr;
	int bw = s.srcW * q, bh = s.srcH * q;
	auto sampleBig = [&](Acc &acc, float x, float y, float weight) {
		int ix = (int)std::floor(x), iy = (int)std::floor(y);
		float fx = x - (float)ix, fy = y - (float)iy;
		float w[4] = {(1 - fx) * (1 - fy), fx * (1 - fy), (1 - fx) * fy, fx * fy};
		int xs[4] = {ix, ix + 1, ix, ix + 1}, ys[4] = {iy, iy, iy + 1, iy + 1};
		for (int j = 0; j < 4; j++) {
			if (w[j] <= 0 || xs[j] < 0 || ys[j] < 0 || xs[j] >= bw || ys[j] >= bh)
				continue;
			uint32_t p = (*big)[(size_t)ys[j] * bw + xs[j]];
			float k = w[j] * weight;
			acc.a += k * (float)(p >> 24) / 255.0f;
			acc.r += k * (float)((p >> 16) & 0xFF);
			acc.g += k * (float)((p >> 8) & 0xFF);
			acc.b += k * (float)(p & 0xFF);
		}
	};
	for (int Y = Y0; Y < Y1; Y++) {
		int ly = Y / n - s.y0;
		float stepY;
		float t = mapPos(s.sy, ((float)Y + 0.5f) / (float)n - (float)s.y0, stepY);
		uint32_t *row = out + (size_t)Y * ow;
		for (int X = X0; X < X1; X++) {
			int lx = X / n - s.x0;
			if (!s.vis[(size_t)ly * s.w + lx])
				continue;
			float stepX;
			float u = mapPos(s.sx, ((float)X + 0.5f) / (float)n - (float)s.x0, stepX);
			Acc acc;
			if (soft) {
				// from the xbr-scaled sprite (q pixels per texel, texel i
				// covering [i*q, i*q + q)), bilinear, over the area of the
				// sprite under this output pixel when it is shrunk
				float dx = stepX / (float)n, dy = stepY / (float)n;
				int nx = dx > 1.0f ? 3 : 1, ny = dy > 1.0f ? 3 : 1;
				for (int j = 0; j < ny; j++)
					for (int i = 0; i < nx; i++) {
						float su = u + (ny > 1 || nx > 1 ? (float)(i - nx / 2) * dx / (float)nx : 0.0f);
						float st = t + (float)(j - ny / 2) * dy / (float)ny;
						sampleBig(acc, (su + 0.5f) * (float)q - 0.5f, (st + 0.5f) * (float)q - 0.5f,
						          1.0f / (float)(nx * ny));
					}
			} else {
				int ix = (int)std::floor(u), iy = (int)std::floor(t);
				float fx = sharpen(u - (float)ix, (float)n / std::max(stepX, 0.25f));
				float fy = sharpen(t - (float)iy, (float)n / std::max(stepY, 0.25f));
				sample(acc, u, t, fx, fy, 1.0f);
			}
			if (acc.a <= 0.004f)
				continue;
			// r, g, b are premultiplied by a
			uint32_t d = row[X];
			float ia = 1 - std::min(acc.a, 1.0f);
			int R = (int)(acc.r + ia * (float)((d >> 16) & 0xFF) + 0.5f);
			int G = (int)(acc.g + ia * (float)((d >> 8) & 0xFF) + 0.5f);
			int B = (int)(acc.b + ia * (float)(d & 0xFF) + 0.5f);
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

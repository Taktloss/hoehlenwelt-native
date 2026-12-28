// The menus' software canvas, see canvas.h.
#include "canvas.h"

#include <algorithm>
#include <cmath>
#include <cstring>

namespace {

struct FontGlyph {
	int code, data, x, y, w, h, advance;
};
#include "menufont.inc"

struct FontFace {
	const FontGlyph *glyphs;
	int count;
	std::vector<std::vector<uint8_t>> cover; // unpacked
	FontFace(const FontGlyph *g, int n, const uint8_t *data) : glyphs(g), count(n) {
		for (int k = 0; k < n; k++) {
			std::vector<uint8_t> c;
			size_t want = (size_t)(g[k].w * g[k].h);
			for (const uint8_t *p = data + g[k].data; c.size() < want;) {
				int b = *p++;
				if (b <= 0x80) {
					c.insert(c.end(), p, p + b);
					p += b;
				} else {
					c.insert(c.end(), (size_t)(256 - b), *p++);
				}
			}
			cover.push_back(std::move(c));
		}
	}
	int find(int code) const {
		const FontGlyph *e = glyphs + count;
		const FontGlyph *g = std::lower_bound(glyphs, e, code, [](const FontGlyph &a, int c) { return a.code < c; });
		return g != e && g->code == code ? (int)(g - glyphs) : -1;
	}
};

const FontFace &face(Face f) {
	static const FontFace title(kTitleGlyphs, (int)std::size(kTitleGlyphs), kTitleData);
	static const FontFace text(kTextGlyphs, (int)std::size(kTextGlyphs), kTextData);
	return f == Face::Title ? title : text;
}

std::vector<int> codepoints(const std::string &s) {
	std::vector<int> out;
	for (size_t i = 0; i < s.size();) {
		unsigned char c = (unsigned char)s[i++];
		int more = c < 0x80 ? 0 : (c & 0xE0) == 0xC0 ? 1 : (c & 0xF0) == 0xE0 ? 2 : (c & 0xF8) == 0xF0 ? 3 : -1;
		if (more < 0) {
			out.push_back('?');
			continue;
		}
		int cp = more == 0 ? c : c & (0x3F >> more);
		for (; more > 0 && i < s.size() && ((unsigned char)s[i] & 0xC0) == 0x80; more--)
			cp = cp << 6 | ((unsigned char)s[i++] & 0x3F);
		out.push_back(more ? '?' : cp);
	}
	return out;
}

std::string encode(const std::vector<int> &cps, size_t from, size_t to) {
	std::string s;
	for (size_t i = from; i < to; i++) {
		int c = cps[i];
		if (c < 0x80) {
			s += (char)c;
		} else if (c < 0x800) {
			s += (char)(0xC0 | c >> 6);
			s += (char)(0x80 | (c & 0x3F));
		} else {
			if (c < 0x10000) {
				s += (char)(0xE0 | c >> 12);
			} else {
				s += (char)(0xF0 | c >> 18);
				s += (char)(0x80 | (c >> 12 & 0x3F));
			}
			s += (char)(0x80 | (c >> 6 & 0x3F));
			s += (char)(0x80 | (c & 0x3F));
		}
	}
	return s;
}

uint32_t withAlpha(uint32_t argb, float k) {
	uint32_t a = (uint32_t)std::clamp((float)(argb >> 24) * k + 0.5f, 0.0f, 255.0f);
	return a << 24 | (argb & 0xFFFFFF);
}

// how much of pixel p the span a..b covers
float span(float a, float b, int p) { return std::clamp(std::min(b, p + 1.0f) - std::max(a, (float)p), 0.0f, 1.0f); }

} // namespace

void Canvas::resize(int w, int h) {
	if (w == w_ && h == h_)
		return;
	w_ = w;
	h_ = h;
	px_.assign((size_t)w * h, 0);
}

void Canvas::clear(uint32_t argb) { std::fill(px_.begin(), px_.end(), argb); }

void Canvas::blend(int x, int y, uint32_t s) {
	if (x < 0 || y < 0 || x >= w_ || y >= h_)
		return;
	uint32_t &d = px_[(size_t)y * w_ + x];
	uint32_t sa = s >> 24, da = d >> 24;
	if (sa == 0)
		return;
	if (sa == 255 || da == 0) {
		d = s;
		return;
	}
	uint32_t oa = sa * 255 + da * (255 - sa); // * 255
	uint32_t out = ((oa + 127) / 255) << 24;
	for (int sh = 0; sh < 24; sh += 8) {
		uint32_t sc = s >> sh & 255, dc = d >> sh & 255;
		out |= ((sc * sa * 255 + dc * da * (255 - sa) + oa / 2) / oa) << sh;
	}
	d = out;
}

void Canvas::fill(float x0, float y0, float x1, float y1, uint32_t argb) { gradientH(x0, y0, x1, y1, argb, argb); }

void Canvas::gradientH(float x0, float y0, float x1, float y1, uint32_t a, uint32_t b) {
	int X0 = std::max(0, (int)std::floor(x0)), X1 = std::min(w_, (int)std::ceil(x1));
	int Y0 = std::max(0, (int)std::floor(y0)), Y1 = std::min(h_, (int)std::ceil(y1));
	std::vector<uint32_t> row;
	for (int x = X0; x < X1; x++) {
		float t = std::clamp((x + 0.5f - x0) / (x1 - x0), 0.0f, 1.0f);
		uint32_t c = 0;
		for (int sh = 0; sh < 32; sh += 8)
			c |= (uint32_t)((float)(a >> sh & 255) * (1 - t) + (float)(b >> sh & 255) * t + 0.5f) << sh;
		row.push_back(withAlpha(c, span(x0, x1, x)));
	}
	for (int y = Y0; y < Y1; y++) {
		float v = span(y0, y1, y);
		for (int x = X0; x < X1; x++)
			blend(x, y, v == 1 ? row[(size_t)(x - X0)] : withAlpha(row[(size_t)(x - X0)], v));
	}
}

void Canvas::polygon(const std::vector<std::pair<float, float>> &pts, uint32_t argb) {
	float x0 = 1e9f, y0 = 1e9f, x1 = -1e9f, y1 = -1e9f;
	for (auto &p : pts) {
		x0 = std::min(x0, p.first);
		x1 = std::max(x1, p.first);
		y0 = std::min(y0, p.second);
		y1 = std::max(y1, p.second);
	}
	constexpr int N = 4; // samples per pixel and direction
	int X0 = std::max(0, (int)std::floor(x0)), X1 = std::min(w_, (int)std::ceil(x1));
	for (int y = std::max(0, (int)std::floor(y0)); y < std::min(h_, (int)std::ceil(y1)); y++)
		for (int x = X0; x < X1; x++) {
			int hits = 0;
			for (int k = 0; k < N * N; k++) {
				float px = x + (k % N + 0.5f) / N, py = y + (k / N + 0.5f) / N;
				bool in = false;
				for (size_t i = 0, j = pts.size() - 1; i < pts.size(); j = i++) {
					auto [ax, ay] = pts[i];
					auto [bx, by] = pts[j];
					if ((ay > py) != (by > py) && px < (bx - ax) * (py - ay) / (by - ay) + ax)
						in = !in;
				}
				hits += in;
			}
			if (hits)
				blend(x, y, withAlpha(argb, (float)hits / (N * N)));
		}
}

void Canvas::glow(float cx, float cy, float rx, float ry, uint32_t argb) {
	for (int y = std::max(0, (int)(cy - ry)); y < std::min(h_, (int)(cy + ry) + 1); y++)
		for (int x = std::max(0, (int)(cx - rx)); x < std::min(w_, (int)(cx + rx) + 1); x++) {
			float dx = (x + 0.5f - cx) / rx, dy = (y + 0.5f - cy) / ry, d = dx * dx + dy * dy;
			if (d < 1)
				blend(x, y, withAlpha(argb, (1 - d) * (1 - d)));
		}
}

void Canvas::image(const Image &im, float sx, float sy, float sw, float sh, float x, float y, float w, float h) {
	if (im.empty() || w <= 0 || h <= 0)
		return;
	int X0 = std::max(0, (int)std::lround(x)), X1 = std::min(w_, (int)std::lround(x + w));
	int Y0 = std::max(0, (int)std::lround(y)), Y1 = std::min(h_, (int)std::lround(y + h));
	// bilinear inside the part
	int lx = (int)std::min(sx, sx + sw), hx = std::min(im.w, (int)std::ceil(std::max(sx, sx + sw))) - 1;
	int ly = (int)std::min(sy, sy + sh), hy = std::min(im.h, (int)std::ceil(std::max(sy, sy + sh))) - 1;
	struct Pos {
		int a, b;
		uint32_t f; // 0..256
	};
	auto pos = [](float v, int lo, int hi) {
		float fl = std::floor(v);
		int i = (int)fl;
		return Pos{std::clamp(i, lo, hi), std::clamp(i + 1, lo, hi), (uint32_t)((v - fl) * 256)};
	};
	std::vector<Pos> cols;
	for (int X = X0; X < X1; X++)
		cols.push_back(pos(sx + (X + 0.5f - x) * sw / w - 0.5f, lx, hx));
	for (int Y = Y0; Y < Y1; Y++) {
		Pos r = pos(sy + (Y + 0.5f - y) * sh / h - 0.5f, ly, hy);
		const uint32_t *ra = &im.px[(size_t)r.a * im.w], *rb = &im.px[(size_t)r.b * im.w];
		for (int X = X0; X < X1; X++) {
			const Pos &c = cols[(size_t)(X - X0)];
			uint32_t p[4] = {ra[c.a], ra[c.b], rb[c.a], rb[c.b]}, out = 0;
			for (int s = 0; s < 32; s += 8) {
				uint32_t t = (p[0] >> s & 255) * (256 - c.f) + (p[1] >> s & 255) * c.f;
				uint32_t b = (p[2] >> s & 255) * (256 - c.f) + (p[3] >> s & 255) * c.f;
				out |= ((t * (256 - r.f) + b * r.f) >> 16) << s;
			}
			blend(X, Y, out);
		}
	}
}

float Canvas::text(Face f, float x, float y, float size, const std::string &utf8, uint32_t argb) {
	const FontFace &fa = face(f);
	float k = size / kFontSize, inv = 1 / k;
	y = std::round(y); // the same sharpness in every line
	for (int cp : codepoints(utf8)) {
		int n = fa.find(cp);
		if (n < 0)
			n = fa.find('?');
		const FontGlyph &g = fa.glyphs[n];
		const std::vector<uint8_t> &cv = fa.cover[(size_t)n];
		float gx = x + g.x * k, gy = y + g.y * k;
		for (int Y = (int)std::floor(gy); Y < (int)std::ceil(gy + g.h * k) && g.w; Y++)
			for (int X = (int)std::floor(gx); X < (int)std::ceil(gx + g.w * k); X++) {
				// the glyph's coverage averaged over this pixel; enlarged
				// text samples at least one glyph pixel's width
				float mx = (X + 0.5f - gx) * inv, my = (Y + 0.5f - gy) * inv, r = std::max(inv, 1.0f) / 2;
				float sum = 0;
				for (int v = std::max(0, (int)std::floor(my - r)); v < std::min(g.h, (int)std::ceil(my + r)); v++) {
					float wy = span(my - r, my + r, v);
					for (int u = std::max(0, (int)std::floor(mx - r)); u < std::min(g.w, (int)std::ceil(mx + r)); u++)
						sum += wy * span(mx - r, mx + r, u) * cv[(size_t)(v * g.w + u)];
				}
				blend(X, Y, withAlpha(argb, sum / (255 * 4 * r * r)));
			}
		x += (float)g.advance / 64 * k;
	}
	return x;
}

float Canvas::textWidth(Face f, float size, const std::string &utf8) {
	const FontFace &fa = face(f);
	float w = 0;
	for (int cp : codepoints(utf8)) {
		int n = fa.find(cp);
		w += (float)fa.glyphs[n < 0 ? fa.find('?') : n].advance / 64;
	}
	return w * size / kFontSize;
}

std::string Canvas::fit(Face f, float size, const std::string &utf8, float width) {
	if (textWidth(f, size, utf8) <= width)
		return utf8;
	std::vector<int> cps = codepoints(utf8);
	for (size_t keep = cps.size(); keep-- > 2;) { // the end says more than the start
		size_t head = keep / 3;
		std::string s = encode(cps, 0, head) + "…" + encode(cps, cps.size() - (keep - head), cps.size());
		if (textWidth(f, size, s) <= width)
			return s;
	}
	return "…";
}

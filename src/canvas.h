// A small software canvas for the menus: pictures, text and shapes drawn at
// the window's resolution. No dependencies; pixels are ARGB8888, not
// premultiplied, so that a canvas can also lie over the game's picture.
#pragma once

#include <cstdint>
#include <string>
#include <utility>
#include <vector>

struct Image {
	int w = 0, h = 0;
	std::vector<uint32_t> px;
	bool empty() const { return px.empty(); }
};

enum class Face { Title, Text };

class Canvas {
public:
	void resize(int w, int h);
	int width() const { return w_; }
	int height() const { return h_; }
	const std::vector<uint32_t> &pixels() const { return px_; }
	void clear(uint32_t argb);
	void copyFrom(const Canvas &o) { px_ = o.px_; }

	// `argb` with its alpha over what is there
	void blend(int x, int y, uint32_t argb);
	void fill(float x0, float y0, float x1, float y1, uint32_t argb);
	// from colour `a` at the left to `b` at the right
	void gradientH(float x0, float y0, float x1, float y1, uint32_t a, uint32_t b);
	// a filled polygon with smooth edges
	void polygon(const std::vector<std::pair<float, float>> &pts, uint32_t argb);
	// light around (cx, cy), fading out to the radii
	void glow(float cx, float cy, float rx, float ry, uint32_t argb);
	// the part (sx, sy, sw, sh) of the picture scaled to the rectangle.
	// A negative sw or sh (from the far edge) mirrors it.
	void image(const Image &im, float sx, float sy, float sw, float sh, float x, float y, float w, float h);

	// text with its baseline at y, `size` pixels high (em); returns the x after it
	float text(Face face, float x, float y, float size, const std::string &utf8, uint32_t argb);
	static float textWidth(Face face, float size, const std::string &utf8);
	// `utf8` shortened in the middle to fit `width`
	static std::string fit(Face face, float size, const std::string &utf8, float width);

private:
	int w_ = 0, h_ = 0;
	std::vector<uint32_t> px_;
};

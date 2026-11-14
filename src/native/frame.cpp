// Frame composition (segment 24).
#include <vector>

#include "globals.h"
#include "native.h"

namespace native {
namespace {

constexpr uint16_t G_CURSOR_VISIBLE = 0xFBC4;
constexpr uint16_t G_STATUS_PENDING = 0xFBD0; // status line must be (re)drawn
constexpr uint16_t G_STATUS_DRAWN = 0xFBD1;
constexpr uint16_t G_STATUS_TEXT = 0xF6FA;    // string
constexpr uint16_t G_FREE_PENDING = 0xFBCE;
constexpr uint16_t G_MOUSE_X = 0xFB8A, G_MOUSE_Y = 0xFB8C;
constexpr uint16_t G_BAND = 0xFB6C;           // current back buffer band * 4
constexpr uint16_t G_BACK_BANDS = 0xF696;
constexpr uint16_t G_CURSOR_SPRITE = 0x7F38;
constexpr uint16_t BAND_SIZE = 64000;

// text renderer parameters for the status line (used by the text drawing
// functions that are still original code)
void statusTextSetup(Ctx &c) {
	c.s16(g_objects + 0xDA8, c.g16(0xFB58));
	uint16_t x = (uint16_t)(0x140 - (c.g16(0xFB58) >> 1) + c.g8(G_STATUS_TEXT));
	c.s16(g_objects + 0xDAB, x);
	c.s8(g_objects + 0xDAA, 0x12);
	c.s8(g_objects + 0xA66, 1);
	c.s8(g_objects + 0xDA5, 1);
	c.s8(g_objects + 0xDA7, 0);
	c.s8(g_objects + 0xA67, 0);
	c.s16(g_objects + 0xC99, (uint16_t)(c.g8(G_STATUS_TEXT) * 0x144));
	c.s16(g_objects + 0xDAF, 0);
	c.s16(g_objects + 0xDB1, 0);
	c.s16(g_objects + 0xDB3, 1);
	c.s8(g_objects + 0xA68, 6);
	c.s8(g_objects + 0xDB8, 0);
	c.s16(g_objects + 0xDB5, c.g16(0xFB64));
	c.s8(g_objects + 0xDC1, 0x7B);
	c.s32(g_objects + 0xA6D, c.g32(0xFB08));
	c.s32(g_objects + 0xA71, c.g32(0xFB0C));
	c.s16(g_objects + 0xDA8, c.g16(0xFB42));
}

void statusTextPos(Ctx &c) {
	uint32_t v = (uint32_t)(int32_t)(int16_t)c.g16(g_objects + 0xDAB) + 0x3B100;
	c.s32(g_objects + 0xA6D, v);
	c.s32(g_objects + 0xA71, v);
	c.s16(g_objects + 0xDA8, c.g16(0xFB58));
	c.s16(g_objects + 0xDB3, 1);
}

// ---- draw list ----------------------------------------------------------

constexpr uint16_t G_NUM_OBJECTS = 0xFC04;
constexpr uint16_t G_DRAW_COUNT = 0xFC05, G_DRAW_LIST = 0xE187;

Ptr object(Ctx &c, int n) { return c.ds((uint16_t)(0x3633 + n * 0x377)); }

int32_t minNonZero(int32_t a, int32_t b) {
	if (a == 0)
		return b;
	if (b == 0)
		return a;
	return a < b ? a : b;
}

// screen rectangle of an object (old and new position), relative to its
// origin and clamped at 0, as computed by 24:2BD0
struct Extent {
	int16_t x1, x2, y1, y2;
};

Extent objectExtent(Ctx &c, Ptr o) {
	int32_t pos = (int32_t)c.rd(o, 0x008), old = (int32_t)c.rd(o, 0x00C);
	int32_t px = pos % 640, ox = old % 640, py = pos / 640, oy = old / 640;
	int32_t start = (int32_t)((uint32_t)minNonZero(py, oy) * 640u + (uint32_t)minNonZero(px, ox));
	auto abs16 = [](int32_t v) { int16_t w = (int16_t)v; return (int32_t)(w < 0 ? (int16_t)-w : w); };
	uint8_t rows = (uint8_t)(abs16(oy - py) + c.rb(o, 0x345));
	uint16_t width = (uint16_t)(abs16(ox - px) + c.rw(o, 0x343));
	if (c.rb(o, 0x35C) == 0x7B)
		width = (uint16_t)(width - c.rw(o, 0x350) * 2);
	int32_t origin = (int32_t)c.rd(o, 0x34A);
	int32_t sx = start % 640, sy = start / 640, gx = origin % 640, gy = origin / 640;
	auto clamp = [](int32_t v) { int16_t w = (int16_t)v; return w < 0 ? (int16_t)0 : w; };
	Extent e;
	e.x1 = clamp(sx - gx);
	e.x2 = clamp(sx + width - gx);
	e.y1 = clamp(sy - gy);
	e.y2 = clamp(sy + rows - gy);
	return e;
}

bool overlaps1(int16_t a1, int16_t a2, int16_t b1, int16_t b2) {
	return (b2 >= a1 && b2 <= a2) || (b1 >= a1 && b1 <= a2) || (a2 >= b1 && a2 <= b2) ||
	       (a1 >= b1 && a1 <= b2);
}

// first visible, not yet listed object overlapping object n; 0xFF if none
// (24:2BD0, searches n+1..count first, then 1..n)
uint8_t findOverlapping(Ctx &c, uint8_t n) {
	Extent a = objectExtent(c, object(c, n));
	uint8_t count = c.g8(G_NUM_OBJECTS);
	auto test = [&](int p) {
		Ptr o = object(c, p);
		if (c.rb(o, 2) == 0xFF || c.rb(o, 1) != 0)
			return false;
		Extent b = objectExtent(c, o);
		return overlaps1(a.x1, a.x2, b.x1, b.x2) && overlaps1(a.y1, a.y2, b.y1, b.y2);
	};
	if (n < count)
		for (int p = n + 1; p <= count; p++)
			if (test(p))
				return (uint8_t)p;
	if (n > 1)
		for (int p = 1; p <= n; p++)
			if (test(p))
				return (uint8_t)p;
	return 0xFF;
}

// adds every object touching object n (transitively) to the draw list
// (SortObjects 24:34F4)
void addOverlapping(Ctx &c, uint8_t n) {
	for (;;) {
		uint8_t p = findOverlapping(c, n);
		if (p == 0xFF)
			return;
		c.wb(object(c, p), 1, 1);
		uint8_t k = (uint8_t)(c.g8(G_DRAW_COUNT) + 1);
		c.s8(G_DRAW_COUNT, k);
		c.s8((uint16_t)(G_DRAW_LIST + k), p);
		addOverlapping(c, p);
	}
}

// procedure BuildDrawList   (24:354D)
// Lists the active objects, adds the objects they overlap (those must be
// redrawn as well) and sorts the list by depth, farthest first.
void BuildDrawList(Ctx &c) {
	c.s8(G_DRAW_COUNT, 0);
	uint8_t num = c.g8(G_NUM_OBJECTS);
	auto listed = [&](int i) {
		Ptr o = object(c, i);
		return c.rb(o, 1) != 0 && c.rb(o, 2) != 0xFF;
	};
	for (int i = 1; i <= num; i++)
		if (listed(i)) {
			uint8_t k = (uint8_t)(c.g8(G_DRAW_COUNT) + 1);
			c.s8(G_DRAW_COUNT, k);
			c.s8((uint16_t)(G_DRAW_LIST + k), (uint8_t)i);
		}
	for (int i = 1; i <= num; i++)
		if (listed(i))
			addOverlapping(c, (uint8_t)i);
	uint8_t count = c.g8(G_DRAW_COUNT);
	auto depth = [&](int k) { return c.rb(object(c, c.g8((uint16_t)(G_DRAW_LIST + k))), 0x342); };
	for (int i = 1; i <= count; i++) {
		uint8_t last = (uint8_t)(count - i);
		for (int j = 1; j <= last; j++)
			if (depth(j + 1) > depth(j)) {
				uint8_t t = c.g8((uint16_t)(G_DRAW_LIST + j));
				c.s8((uint16_t)(G_DRAW_LIST + j), c.g8((uint16_t)(G_DRAW_LIST + j + 1)));
				c.s8((uint16_t)(G_DRAW_LIST + j + 1), t);
			}
	}
}

// procedure RenderFrame   (24:384E)
// One frame: restore the background under the objects, draw them, draw the
// mouse cursor into the back buffer, copy the changed rectangles to the
// screen and take the cursor out of the back buffer again.
void RenderFrame(Ctx &c) {
	Machine &m = c.m;
	c.s8(G_CURSOR_VISIBLE, 0);
	if (c.g8(G_STATUS_PENDING)) {
		std::string status = c.pstr(c.ds(G_STATUS_TEXT));
		if (status != " " && c.g8(G_STATUS_DRAWN) == 0)
			c.callNear(24, 0x369A, Args().w(c.cpu.bp())); // nested, ignores its frame link
		statusTextSetup(c);
	}
	c.callFar(24, 0x354D); // build the sorted draw list
	c.callFar(24, 0x2832); // restore backgrounds
	if (c.g8(G_STATUS_PENDING)) {
		statusTextPos(c);
		c.s16(g_objects + 0xDB5, (uint16_t)(c.g8(G_STATUS_TEXT) - 1));
	}
	c.callFar(24, 0x28B0); // draw objects

	// the cursor: 32x32 pixels at the mouse position in the back buffer
	uint32_t cursorPos = (uint32_t)c.g16(G_MOUSE_Y) * 640 + c.g16(G_MOUSE_X);
	auto bandStart = [&](uint16_t &off) {
		uint16_t band = (uint16_t)((cursorPos / BAND_SIZE) << 2);
		off = (uint16_t)(cursorPos % BAND_SIZE);
		c.s16(G_BAND, band);
		return band;
	};
	auto bandPtr = [&](uint16_t band) { return c.gp((uint16_t)(G_BACK_BANDS + band)); };
	auto nextBand = [&](uint32_t &base, uint16_t &off) {
		uint16_t band = (uint16_t)(c.g16(G_BAND) + 4);
		c.s16(G_BAND, band);
		base = m.selBase(c.g16((uint16_t)(G_BACK_BANDS + band + 2)));
		off = (uint16_t)(off - BAND_SIZE);
	};

	std::vector<uint8_t> under(32 * 32);
	{
		uint16_t off;
		Ptr p = bandPtr(bandStart(off));
		uint32_t base = m.selBase(p.sel);
		uint16_t si = (uint16_t)(p.off + off);
		for (int row = 0; row < 32; row++) {
			for (int i = 0; i < 32; i++)
				under[row * 32 + i] = m.read8(base + (uint16_t)(si + i));
			si = (uint16_t)(si + 640);
			if (si > 0xF9FF)
				nextBand(base, si);
		}
	}
	{
		Ptr spr = c.gp(G_CURSOR_SPRITE);
		uint32_t sBase = m.selBase(spr.sel);
		uint16_t si = spr.off, off;
		Ptr p = bandPtr(bandStart(off));
		uint32_t base = m.selBase(p.sel);
		uint16_t di = (uint16_t)(p.off + off);
		for (int row = 0; row < 32; row++) {
			uint16_t cx = 32;
			do {
				uint8_t b = m.read8(sBase + si);
				if (b == 0) {
					uint16_t n = m.read8(sBase + si + 1u);
					si += 2;
					di = (uint16_t)(di + n);
					cx = (uint16_t)(cx - n + 1);
				} else {
					m.write8(base + di, b);
					si++;
					di++;
				}
			} while (--cx != 0);
			di = (uint16_t)(di + 0x260);
			if (di > 0xF9FF)
				nextBand(base, di);
		}
	}
	if (c.g8(G_STATUS_PENDING) && c.g16(g_objects + 0xDA8) < c.g16(0xFB42)) {
		c.s32(g_objects + 0xA6D, c.g32(0xFB08));
		c.s32(g_objects + 0xA71, c.g32(0xFB0C));
		c.s16(g_objects + 0xDA8, c.g16(0xFB42));
		c.s16(g_objects + 0xDB5, c.g16(0xFB64));
	}
	c.callFar(24, 0x2871); // copy the rectangles to the screen
	{
		uint16_t off;
		Ptr p = bandPtr(bandStart(off));
		uint32_t base = m.selBase(p.sel);
		uint16_t di = (uint16_t)(p.off + off);
		for (int row = 0; row < 32; row++) {
			for (int i = 0; i < 32; i++)
				m.write8(base + (uint16_t)(di + i), under[row * 32 + i]);
			di = (uint16_t)(di + 640);
			if (di > 0xF9FF)
				nextBand(base, di);
		}
	}
	if (c.g8(G_FREE_PENDING)) {
		c.s8(G_FREE_PENDING, 0);
		c.s8(g_labelObj + 1, 0);
		c.s8(g_labelObj + 2, 0xFF);
		c.callFar(9, 0x3EF6, Args().w(c.g16(g_labelObj + 0x12)).w(c.g16(g_labelObj + 0x10))); // MemFree
	}
	c.s8(G_CURSOR_VISIBLE, 1);
	if (c.g8(G_STATUS_PENDING)) {
		statusTextPos(c);
		c.s8(g_objects + 0xA66, 0);
		c.s16(g_objects + 0xDB5, (uint16_t)(c.g8(G_STATUS_TEXT) - 1));
		c.s8(G_STATUS_PENDING, 0);
	}
}

Register reg({
	{"RenderFrame", 24, 0x384E, 0, FAR, RenderFrame},
	{"BuildDrawList", 24, 0x354D, 0, FAR, BuildDrawList},
});

} // namespace
} // namespace native

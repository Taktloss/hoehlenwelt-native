// Frame composition (segment 24).
//
// The segment's assembler subroutines and nested procedures run only inside
// originals of native functions and have no native version: the back band
// and bank steps 24:0002, 24:001D (RenderFrame) and 24:003A (never called),
// ShadowCopyPixel 24:1CBA (DrawObjectScaled), FindOverlappingObject 24:2BD0
// and SortObjects 24:34F4 (BuildDrawList: findOverlapping, addOverlapping).
// (DosRead 24:3FF3 is native, resource.cpp: native SpriteSetLoad calls it.)
#include <vector>

#include "game.h"
#include "../hires.h"
#include "globals.h"
#include "native.h"

namespace native {
namespace {

constexpr uint16_t BAND_SIZE = 64000;

// text renderer parameters for the status line (used by the text drawing
// functions that are still original code)
void statusTextSetup(Ctx &c) {
	c.s16(g_objects + 3 * obj::SIZE + obj::WIDTH, c.g16(g_statusWidth));
	uint16_t x = (uint16_t)(0x140 - (c.g16(g_statusWidth) >> 1) + c.g8(g_statusLine));
	c.s16(g_objects + 3 * obj::SIZE + obj::X, x);
	c.s8(g_objects + 3 * obj::SIZE + obj::HEIGHT, 0x12);
	c.s8(g_objects + 3 * obj::SIZE + obj::CHANGED, 1);
	c.s8(g_objects + 3 * obj::SIZE + obj::FRAME, 1);
	c.s8(g_objects + 3 * obj::SIZE + obj::DEPTH, 0);
	c.s8(g_objects + 3 * obj::SIZE + obj::LAYER, 0);
	c.s16(g_objects + 3 * obj::SIZE + 0x234, (uint16_t)(c.g8(g_statusLine) * 0x144));
	c.s16(g_objects + 3 * obj::SIZE + obj::ORIGIN, 0);
	c.s16(g_objects + 3 * obj::SIZE + obj::ORIGIN + 2, 0);
	c.s16(g_objects + 3 * obj::SIZE + obj::PERIOD, 1);
	c.s8(g_objects + 3 * obj::SIZE + obj::MODE, 6);
	c.s8(g_objects + 3 * obj::SIZE + obj::EXTRA, 0);
	c.s16(g_objects + 3 * obj::SIZE + obj::CHANCE, c.g16(g_statusSaveInset));
	c.s8(g_objects + 3 * obj::SIZE + obj::MASKED, 0x7B);
	c.s32(g_objects + 3 * obj::SIZE + obj::POS, c.g32(g_statusSavePos));
	c.s32(g_objects + 3 * obj::SIZE + obj::FRAMES, c.g32(g_statusSaveFrame));
	c.s16(g_objects + 3 * obj::SIZE + obj::WIDTH, c.g16(g_statusSaveWidth));
}

void statusTextPos(Ctx &c) {
	uint32_t v = (uint32_t)(int32_t)(int16_t)c.g16(g_objects + 3 * obj::SIZE + obj::X) + 0x3B100;
	c.s32(g_objects + 3 * obj::SIZE + obj::POS, v);
	c.s32(g_objects + 3 * obj::SIZE + obj::FRAMES, v);
	c.s16(g_objects + 3 * obj::SIZE + obj::WIDTH, c.g16(g_statusWidth));
	c.s16(g_objects + 3 * obj::SIZE + obj::PERIOD, 1);
}

// ---- draw list ----------------------------------------------------------


Ptr object(Ctx &c, int n) { return gameObject(c, n); }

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
	int32_t pos = (int32_t)c.rd(o, obj::POS), old = (int32_t)c.rd(o, obj::FRAMES);
	int32_t px = pos % 640, ox = old % 640, py = pos / 640, oy = old / 640;
	int32_t start = (int32_t)((uint32_t)minNonZero(py, oy) * 640u + (uint32_t)minNonZero(px, ox));
	auto abs16 = [](int32_t v) { int16_t w = (int16_t)v; return (int32_t)(w < 0 ? (int16_t)-w : w); };
	uint8_t rows = (uint8_t)(abs16(oy - py) + c.rb(o, obj::HEIGHT));
	uint16_t width = (uint16_t)(abs16(ox - px) + c.rw(o, obj::WIDTH));
	if (c.rb(o, obj::MASKED) == obj::INSET)
		width = (uint16_t)(width - c.rw(o, obj::CHANCE) * 2);
	int32_t origin = (int32_t)c.rd(o, obj::ORIGIN);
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
	uint8_t count = c.g8(g_numObjects);
	auto test = [&](int p) {
		Ptr o = object(c, p);
		if (c.rb(o, obj::LAYER) == 0xFF || c.rb(o, obj::CHANGED) != 0)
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
		uint8_t k = (uint8_t)(c.g8(g_drawCount) + 1);
		c.s8(g_drawCount, k);
		c.s8((uint16_t)(g_drawList + k), p);
		addOverlapping(c, p);
	}
}

// procedure BuildDrawList   (24:354D)
// Lists the active objects, adds the objects they overlap (those must be
// redrawn as well) and sorts the list by depth, farthest first.
void BuildDrawList(Ctx &c) {
	c.s8(g_drawCount, 0);
	uint8_t num = c.g8(g_numObjects);
	auto listed = [&](int i) {
		Ptr o = object(c, i);
		return c.rb(o, obj::CHANGED) != 0 && c.rb(o, obj::LAYER) != 0xFF;
	};
	for (int i = 1; i <= num; i++)
		if (listed(i)) {
			uint8_t k = (uint8_t)(c.g8(g_drawCount) + 1);
			c.s8(g_drawCount, k);
			c.s8((uint16_t)(g_drawList + k), (uint8_t)i);
		}
	for (int i = 1; i <= num; i++)
		if (listed(i))
			addOverlapping(c, (uint8_t)i);
	uint8_t count = c.g8(g_drawCount);
	auto depth = [&](int k) { return c.rb(object(c, c.g8((uint16_t)(g_drawList + k))), 0x342); };
	for (int i = 1; i <= count; i++) {
		uint8_t last = (uint8_t)(count - i);
		for (int j = 1; j <= last; j++)
			if (depth(j + 1) > depth(j)) {
				uint8_t t = c.g8((uint16_t)(g_drawList + j));
				c.s8((uint16_t)(g_drawList + j), c.g8((uint16_t)(g_drawList + j + 1)));
				c.s8((uint16_t)(g_drawList + j + 1), t);
			}
	}
}

// procedure RenderFrame   (24:384E)
// One frame: restore the background under the objects, draw them, draw the
// mouse cursor into the back buffer, copy the changed rectangles to the
// screen and take the cursor out of the back buffer again.
void RenderFrame(Ctx &c) {
	Machine &m = c.m;
	c.s8(g_cursorVisible, 0);
	if (c.g8(g_statusPending)) {
		std::string status = c.pstr(c.ds(g_statusLine));
		if (status != " " && c.g8(g_statusDrawn) == 0)
			c.callNear(24, 0x369A, Args().w(c.cpu.bp())); // nested, ignores its frame link
		statusTextSetup(c);
	}
	c.callFar(24, 0x354D); // build the sorted draw list
	c.callFar(24, 0x2832); // restore backgrounds
	if (c.g8(g_statusPending)) {
		statusTextPos(c);
		c.s16(g_objects + 3 * obj::SIZE + obj::CHANCE, (uint16_t)(c.g8(g_statusLine) - 1));
	}
	c.callFar(24, 0x28B0); // draw objects

	// the cursor: 32x32 pixels at the mouse position in the back buffer
	uint32_t cursorPos = (uint32_t)c.g16(g_cursorY) * 640 + c.g16(g_cursorX);
	auto bandStart = [&](uint16_t &off) {
		uint16_t band = (uint16_t)((cursorPos / BAND_SIZE) << 2);
		off = (uint16_t)(cursorPos % BAND_SIZE);
		c.s16(g_vramBank, band);
		return band;
	};
	auto bandPtr = [&](uint16_t band) { return c.gp((uint16_t)(g_backBands + band)); };
	auto nextBand = [&](uint32_t &base, uint16_t &off) {
		uint16_t band = (uint16_t)(c.g16(g_vramBank) + 4);
		c.s16(g_vramBank, band);
		base = m.selBase(c.g16((uint16_t)(g_backBands + band + 2)));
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
		Ptr spr = c.gp(g_cursorSprite);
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
	if (c.g8(g_statusPending) && c.g16(g_objects + 3 * obj::SIZE + obj::WIDTH) < c.g16(g_statusSaveWidth)) {
		c.s32(g_objects + 3 * obj::SIZE + obj::POS, c.g32(g_statusSavePos));
		c.s32(g_objects + 3 * obj::SIZE + obj::FRAMES, c.g32(g_statusSaveFrame));
		c.s16(g_objects + 3 * obj::SIZE + obj::WIDTH, c.g16(g_statusSaveWidth));
		c.s16(g_objects + 3 * obj::SIZE + obj::CHANCE, c.g16(g_statusSaveInset));
	}
	c.callFar(24, 0x2871); // copy the rectangles to the screen
	if (hires::enabled)
		hires::commit();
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
	if (c.g8(g_freePending)) {
		c.s8(g_freePending, 0);
		c.s8(g_labelObj + obj::CHANGED, 0);
		c.s8(g_labelObj + obj::LAYER, 0xFF);
		c.callFar(9, 0x3EF6, Args().w(c.g16(g_labelObj + obj::FRAMES + 6)).w(c.g16(g_labelObj + obj::FRAMES + 4))); // MemFree
	}
	c.s8(g_cursorVisible, 1);
	if (c.g8(g_statusPending)) {
		statusTextPos(c);
		c.s8(g_objects + 3 * obj::SIZE + obj::CHANGED, 0);
		c.s16(g_objects + 3 * obj::SIZE + obj::CHANCE, (uint16_t)(c.g8(g_statusLine) - 1));
		c.s8(g_statusPending, 0);
	}
}

Register reg({
	{"RenderFrame", 24, 0x384E, 0, FAR, RenderFrame},
	{"BuildDrawList", 24, 0x354D, 0, FAR, BuildDrawList},
});

} // namespace
} // namespace native

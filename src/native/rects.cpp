// Dirty rectangles of moving objects (segment 24).
//
// Each frame the area an object covered (old and new position) is first
// restored from the clean background into the back buffer, the objects are
// drawn, and the same area is copied from the back buffer to the screen.
//
//   ptr [0xF676 + band*4]  clean background band
//   ptr [0xF696 + band*4]  back buffer band
//   ptr [0xF6AE]           VESA window
//   dword [0x0032]         window size - 1
//   byte [0xFC05]          number of objects in the draw list
//   byte [0xE187 + k]      draw list (object numbers, k = 1..n)
//   objects at 0x3633 + n*0x377
//
// Object fields used here (see draw.cpp): +0x008 position, +0x00C previous
// position, +0x343 width, +0x345 height, +0x34A origin, +0x350 inset,
// +0x35C draw mode (0x7B: inset on both sides), +0x35D scale.
#include "game.h"
#include "globals.h"
#include "native.h"

namespace native {
namespace {

constexpr uint16_t OBJECTS = 0x3633;
constexpr uint16_t OBJ_SIZE = 0x377;
constexpr int32_t BAND_SIZE = 64000;

// minimum of two longints, ignoring zero values   (24:0070)
int32_t minNonZero(int32_t a, int32_t b) {
	if (a == 0)
		return b;
	if (b == 0)
		return a;
	return a < b ? a : b;
}

int16_t abs16(int16_t v) { return v < 0 ? (int16_t)-v : v; }

// bounding box of an object's old and new position, as the original
// computes it (including its 16-bit truncations)
struct Rect {
	int32_t rel;    // offset of the top-left corner relative to the origin
	uint8_t rows;
	uint16_t width;
};

Rect objectRect(Ctx &c, Ptr o, bool inset = true) {
	int32_t pos = (int32_t)c.rd(o, obj::POS), old = (int32_t)c.rd(o, obj::FRAMES);
	int32_t x1 = pos % 640, x2 = old % 640, y1 = pos / 640, y2 = old / 640;
	int32_t start = (int32_t)((uint32_t)minNonZero(y1, y2) * 640u + (uint32_t)minNonZero(x1, x2));
	Rect r;
	r.rel = (int32_t)((uint32_t)start - c.rd(o, obj::ORIGIN));
	r.rows = (uint8_t)(abs16((int16_t)(y2 - y1)) + c.rb(o, obj::HEIGHT));
	r.width = (uint16_t)(abs16((int16_t)(x2 - x1)) + c.rw(o, obj::WIDTH));
	if (inset && c.rb(o, obj::MASKED) == obj::INSET)
		r.width = (uint16_t)(r.width - c.rw(o, obj::CHANCE) * 2);
	return r;
}

// `rows` lines of `width` pixels at `rel` from the clean background into the
// back buffer
void restoreRows(Ctx &c, int32_t rel, uint8_t rows, uint16_t width) {
	Machine &m = c.m;
	uint16_t band = (uint16_t)((uint32_t)(rel / BAND_SIZE) << 2);
	uint16_t bandOff = (uint16_t)(rel % BAND_SIZE);
	Ptr src = c.gp((uint16_t)(g_bgBands + band)), dst = c.gp((uint16_t)(g_backBands + band));
	uint32_t sBase = m.selBase(src.sel), dBase = m.selBase(dst.sel);
	uint16_t si = (uint16_t)(src.off + bandOff), di = (uint16_t)(dst.off + bandOff);
	do {
		for (uint16_t i = 0; i < width; i++)
			m.write8(dBase + (uint16_t)(di + i), m.read8(sBase + (uint16_t)(si + i)));
		di = (uint16_t)(di + 640);
		si = (uint16_t)(si + 640);
		if (di > 0xF9FF) {
			si = (uint16_t)(si - BAND_SIZE);
			band += 4;
			dBase = m.selBase(c.g16((uint16_t)(g_backBands + band + 2)));
			sBase = m.selBase(c.g16((uint16_t)(g_bgBands + band + 2)));
			di = si;
		}
	} while (--rows != 0);
}

// the same from the back buffer to the screen (VESA window, bank switching)
void presentRows(Ctx &c, int32_t rel, uint8_t rows, uint16_t width) {
	Machine &m = c.m;
	uint16_t band = (uint16_t)((uint32_t)(rel / BAND_SIZE) << 2);
	uint16_t bandOff = (uint16_t)(rel % BAND_SIZE);
	int32_t winSize = (int32_t)(c.g32(g_winSize32M1) + 1);
	uint16_t winOff = (uint16_t)(rel % winSize);
	uint16_t bank = (uint16_t)(rel / winSize);
	uint16_t bankStep = (uint16_t)(0xFFFF / c.g16(g_vesaWinSizeM1));

	Ptr win = c.gp(g_window), src = c.gp((uint16_t)(g_backBands + band));
	uint32_t wBase = m.selBase(win.sel), sBase = m.selBase(src.sel);
	m.setBank(bank);
	uint16_t di = (uint16_t)(win.off + winOff), si = (uint16_t)(src.off + bandOff);
	uint16_t skip = (uint16_t)(640 - width);
	auto copy = [&](uint16_t n) {
		for (uint16_t i = 0; i < n; i++)
			m.write8(wBase + (uint16_t)(di + i), m.read8(sBase + (uint16_t)(si + i)));
		di = (uint16_t)(di + n);
		si = (uint16_t)(si + n);
	};
	do {
		uint16_t cx = width;
		uint32_t end = (uint32_t)di + cx;
		if (end > 0xFFFF) {
			// the line crosses the window: switch banks in the middle
			uint16_t rest = (uint16_t)end;
			copy((uint16_t)(cx - rest));
			cx = rest;
			bank = (uint16_t)(bank + bankStep);
			m.setBank(bank);
		}
		copy(cx);
		if ((uint32_t)di + skip > 0xFFFF) {
			bank = (uint16_t)(bank + bankStep);
			m.setBank(bank);
		}
		di = (uint16_t)(di + skip);
		si = (uint16_t)(si + skip);
		if (si > 0xF9FF) {
			si = (uint16_t)(si - BAND_SIZE);
			band += 4;
			sBase = m.selBase(c.g16((uint16_t)(g_backBands + band + 2)));
		}
	} while (--rows != 0);
}

// procedure RestoreObjectBackground(var obj)   (24:2639)
void restoreBackground(Ctx &c, Ptr o) {
	if (c.rd(o, obj::CLIP_LEFT) != 0) {
		c.callNear(24, 0x23C0, Args().p(o)); // scaled object
		return;
	}
	Rect r = objectRect(c, o);
	restoreRows(c, r.rel, r.rows, r.width);
}

// procedure PresentObjectRect(var obj)   (24:041E)
// copies the object's rectangle from the back buffer to the screen
void presentRect(Ctx &c, Ptr o) {
	if (c.rd(o, obj::CLIP_LEFT) != 0) {
		c.callNear(24, 0x00E4, Args().p(o)); // scaled object
		return;
	}
	Rect r = objectRect(c, o);
	presentRows(c, r.rel, r.rows, r.width);
}

// The clipped variants for scaled objects (clip words non-zero): the
// rectangle (without the inset) is cut where an object leaves the screen.
// A negative clip value (MinNonZero of left and right) moves the start right
// by its amount and shortens the width; a value over 100 cuts the width at
// the line's end. Otherwise width and start shift keep whatever the stack
// held (uninitialised locals of the original, read from the same frame).
struct Clipped {
	Rect r;
	int16_t off = 0;   // the negative clip (drawn only if off + width > 0)
	uint16_t add, width;
};

Clipped clip(Ctx &c, Ptr o, uint16_t add, uint16_t width) {
	Clipped k{objectRect(c, o, false), 0, add, width};
	int16_t l = (int16_t)c.rw(o, obj::CLIP_LEFT), rt = (int16_t)c.rw(o, obj::CLIP_LEFT + 2);
	if (l < 0 || rt < 0) {
		k.off = (int16_t)minNonZero(l, rt);
		k.add = (uint16_t)abs16(k.off);
		k.width = (uint16_t)(k.r.width - k.add);
	}
	return k;
}

bool overRight(Ctx &c, Ptr o) {
	return (int16_t)c.rw(o, obj::CLIP_LEFT) > 100 || (int16_t)c.rw(o, obj::CLIP_LEFT + 2) > 100;
}

// procedure RestoreObjectBackgroundClipped(var obj)   (24:23C0)
void RestoreObjectBackgroundClipped(Ctx &c) {
	uint16_t bp = c.frame(0x38E).off;
	Ptr o = c.argP(4);
	Clipped k = clip(c, o, c.rw(c.ss(bp), -0x38C), c.rw(c.ss(bp), -0x38E));
	if (overRight(c, o)) {
		k.width = (uint16_t)(640 - (uint16_t)(k.r.rel % 640));
		k.add = 0;
	}
	if ((int32_t)k.off + k.r.width > 0)
		restoreRows(c, (int32_t)((uint32_t)k.r.rel + k.add), k.r.rows, k.width);
}

// procedure PresentObjectRectClipped(var obj)   (24:00E4)
// (cut at the right: nothing at all if the clip is past the line's end)
void PresentObjectRectClipped(Ctx &c) {
	uint16_t bp = c.frame(0x392).off;
	Ptr o = c.argP(4);
	Clipped k = clip(c, o, c.rw(c.ss(bp), -0x390), c.rw(c.ss(bp), -0x392));
	if (overRight(c, o)) {
		k.off = (int16_t)minNonZero((int16_t)c.rw(o, obj::CLIP_LEFT), (int16_t)c.rw(o, obj::CLIP_LEFT + 2));
		if (k.off > 0x27F)
			return;
		k.width = (uint16_t)(640 - (uint16_t)(k.r.rel % 640));
		k.add = 0;
	}
	if ((int32_t)k.off + k.r.width > 0)
		presentRows(c, (int32_t)((uint32_t)k.r.rel + k.add), k.r.rows, k.width);
}

Ptr drawListObject(Ctx &c, int k) {
	uint8_t n = c.g8((uint16_t)(g_drawList + k));
	return c.ds((uint16_t)(OBJECTS + n * OBJ_SIZE));
}

void RestoreObjectBackground(Ctx &c) { restoreBackground(c, c.argP(6)); }
void PresentObjectRect(Ctx &c) { presentRect(c, c.argP(6)); }

// restore the background under all objects of the draw list   (24:2832)
void RestoreBackgrounds(Ctx &c) {
	uint8_t n = c.g8(g_drawCount);
	for (int k = 1; k <= n; k++)
		restoreBackground(c, drawListObject(c, k));
}

// copy the rectangles of all objects of the draw list to the screen   (24:2871)
void PresentObjects(Ctx &c) {
	uint8_t n = c.g8(g_drawCount);
	for (int k = 1; k <= n; k++)
		presentRect(c, drawListObject(c, k));
}

Register reg({
	{"RestoreObjectBackground", 24, 0x2639, 4, FAR, RestoreObjectBackground},
	{"PresentObjectRect", 24, 0x041E, 4, FAR, PresentObjectRect},
	{"RestoreObjectBackgroundClipped", 24, 0x23C0, 4, NEAR, RestoreObjectBackgroundClipped},
	{"PresentObjectRectClipped", 24, 0x00E4, 4, NEAR, PresentObjectRectClipped},
	{"RestoreBackgrounds", 24, 0x2832, 0, FAR, RestoreBackgrounds},
	{"PresentObjects", 24, 0x2871, 0, FAR, PresentObjects},
});

} // namespace
} // namespace native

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
#include "native.h"

namespace native {
namespace {

constexpr uint16_t G_WIN_SIZE_M1 = 0x0030;
constexpr uint16_t G_WIN_SIZE32_M1 = 0x0032;
constexpr uint16_t G_BG_BANDS = 0xF676;
constexpr uint16_t G_BACK_BANDS = 0xF696;
constexpr uint16_t G_WINDOW = 0xF6AE;
constexpr uint16_t G_DRAW_COUNT = 0xFC05;
constexpr uint16_t G_DRAW_LIST = 0xE187;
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

Rect objectRect(Ctx &c, Ptr o) {
	int32_t pos = (int32_t)c.rd(o, 0x008), old = (int32_t)c.rd(o, 0x00C);
	int32_t x1 = pos % 640, x2 = old % 640, y1 = pos / 640, y2 = old / 640;
	int32_t start = (int32_t)((uint32_t)minNonZero(y1, y2) * 640u + (uint32_t)minNonZero(x1, x2));
	Rect r;
	r.rel = (int32_t)((uint32_t)start - c.rd(o, 0x34A));
	r.rows = (uint8_t)(abs16((int16_t)(y2 - y1)) + c.rb(o, 0x345));
	r.width = (uint16_t)(abs16((int16_t)(x2 - x1)) + c.rw(o, 0x343));
	if (c.rb(o, 0x35C) == 0x7B)
		r.width = (uint16_t)(r.width - c.rw(o, 0x350) * 2);
	return r;
}

// procedure RestoreObjectBackground(var obj)   (24:2639)
void restoreBackground(Ctx &c, Ptr o) {
	if (c.rd(o, 0x35D) != 0) {
		c.callNear(24, 0x23C0, Args().p(o)); // scaled object
		return;
	}
	Machine &m = c.m;
	Rect r = objectRect(c, o);
	uint16_t band = (uint16_t)((uint32_t)(r.rel / BAND_SIZE) << 2);
	uint16_t bandOff = (uint16_t)(r.rel % BAND_SIZE);
	Ptr src = c.gp((uint16_t)(G_BG_BANDS + band)), dst = c.gp((uint16_t)(G_BACK_BANDS + band));
	uint32_t sBase = m.selBase(src.sel), dBase = m.selBase(dst.sel);
	uint16_t si = (uint16_t)(src.off + bandOff), di = (uint16_t)(dst.off + bandOff);
	uint16_t skip = (uint16_t)(640 - r.width);
	uint8_t rows = r.rows;
	do {
		for (uint16_t i = 0; i < r.width; i++)
			m.write8(dBase + (uint16_t)(di + i), m.read8(sBase + (uint16_t)(si + i)));
		di = (uint16_t)(di + r.width + skip);
		si = (uint16_t)(si + r.width + skip);
		if (di > 0xF9FF) {
			si = (uint16_t)(si - BAND_SIZE);
			band += 4;
			dBase = m.selBase(c.g16((uint16_t)(G_BACK_BANDS + band + 2)));
			sBase = m.selBase(c.g16((uint16_t)(G_BG_BANDS + band + 2)));
			di = si;
		}
	} while (--rows != 0);
}

// procedure PresentObjectRect(var obj)   (24:041E)
// copies the object's rectangle from the back buffer to the screen
void presentRect(Ctx &c, Ptr o) {
	if (c.rd(o, 0x35D) != 0) {
		c.callNear(24, 0x00E4, Args().p(o)); // scaled object
		return;
	}
	Machine &m = c.m;
	Rect r = objectRect(c, o);
	uint16_t band = (uint16_t)((uint32_t)(r.rel / BAND_SIZE) << 2);
	uint16_t bandOff = (uint16_t)(r.rel % BAND_SIZE);
	int32_t winSize = (int32_t)(c.g32(G_WIN_SIZE32_M1) + 1);
	uint16_t winOff = (uint16_t)(r.rel % winSize);
	uint16_t bank = (uint16_t)(r.rel / winSize);
	uint16_t bankStep = (uint16_t)(0xFFFF / c.g16(G_WIN_SIZE_M1));

	Ptr win = c.gp(G_WINDOW), src = c.gp((uint16_t)(G_BACK_BANDS + band));
	uint32_t wBase = m.selBase(win.sel), sBase = m.selBase(src.sel);
	m.setBank(bank);
	uint16_t di = (uint16_t)(win.off + winOff), si = (uint16_t)(src.off + bandOff);
	uint16_t skip = (uint16_t)(640 - r.width);
	auto copy = [&](uint16_t n) {
		for (uint16_t i = 0; i < n; i++)
			m.write8(wBase + (uint16_t)(di + i), m.read8(sBase + (uint16_t)(si + i)));
		di = (uint16_t)(di + n);
		si = (uint16_t)(si + n);
	};
	uint8_t rows = r.rows;
	do {
		uint16_t cx = r.width;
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
			sBase = m.selBase(c.g16((uint16_t)(G_BACK_BANDS + band + 2)));
		}
	} while (--rows != 0);
}

Ptr drawListObject(Ctx &c, int k) {
	uint8_t n = c.g8((uint16_t)(G_DRAW_LIST + k));
	return c.ds((uint16_t)(OBJECTS + n * OBJ_SIZE));
}

void RestoreObjectBackground(Ctx &c) { restoreBackground(c, c.argP(6)); }
void PresentObjectRect(Ctx &c) { presentRect(c, c.argP(6)); }

// restore the background under all objects of the draw list   (24:2832)
void RestoreBackgrounds(Ctx &c) {
	uint8_t n = c.g8(G_DRAW_COUNT);
	for (int k = 1; k <= n; k++)
		restoreBackground(c, drawListObject(c, k));
}

// copy the rectangles of all objects of the draw list to the screen   (24:2871)
void PresentObjects(Ctx &c) {
	uint8_t n = c.g8(G_DRAW_COUNT);
	for (int k = 1; k <= n; k++)
		presentRect(c, drawListObject(c, k));
}

Register reg({
	{"RestoreObjectBackground", 24, 0x2639, 4, FAR, RestoreObjectBackground},
	{"PresentObjectRect", 24, 0x041E, 4, FAR, PresentObjectRect},
	{"RestoreBackgrounds", 24, 0x2832, 0, FAR, RestoreBackgrounds},
	{"PresentObjects", 24, 0x2871, 0, FAR, PresentObjects},
});

} // namespace
} // namespace native

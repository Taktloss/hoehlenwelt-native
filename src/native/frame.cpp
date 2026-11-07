// Frame composition (segment 24).
#include <vector>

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
	c.s16(0x43DB, c.g16(0xFB58));
	uint16_t x = (uint16_t)(0x140 - (c.g16(0xFB58) >> 1) + c.g8(G_STATUS_TEXT));
	c.s16(0x43DE, x);
	c.s8(0x43DD, 0x12);
	c.s8(0x4099, 1);
	c.s8(0x43D8, 1);
	c.s8(0x43DA, 0);
	c.s8(0x409A, 0);
	c.s16(0x42CC, (uint16_t)(c.g8(G_STATUS_TEXT) * 0x144));
	c.s16(0x43E2, 0);
	c.s16(0x43E4, 0);
	c.s16(0x43E6, 1);
	c.s8(0x409B, 6);
	c.s8(0x43EB, 0);
	c.s16(0x43E8, c.g16(0xFB64));
	c.s8(0x43F4, 0x7B);
	c.s32(0x40A0, c.g32(0xFB08));
	c.s32(0x40A4, c.g32(0xFB0C));
	c.s16(0x43DB, c.g16(0xFB42));
}

void statusTextPos(Ctx &c) {
	uint32_t v = (uint32_t)(int32_t)(int16_t)c.g16(0x43DE) + 0x3B100;
	c.s32(0x40A0, v);
	c.s32(0x40A4, v);
	c.s16(0x43DB, c.g16(0xFB58));
	c.s16(0x43E6, 1);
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
		c.s16(0x43E8, (uint16_t)(c.g8(G_STATUS_TEXT) - 1));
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
					uint16_t n = m.read8(sBase + (uint16_t)(si + 1));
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
	if (c.g8(G_STATUS_PENDING) && c.g16(0x43DB) < c.g16(0xFB42)) {
		c.s32(0x40A0, c.g32(0xFB08));
		c.s32(0x40A4, c.g32(0xFB0C));
		c.s16(0x43DB, c.g16(0xFB42));
		c.s16(0x43E8, c.g16(0xFB64));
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
		c.s8(0x39AB, 0);
		c.s8(0x39AC, 0xFF);
		c.callFar(9, 0x3EF6, Args().w(c.g16(0x39BC)).w(c.g16(0x39BA))); // MemFree
	}
	c.s8(G_CURSOR_VISIBLE, 1);
	if (c.g8(G_STATUS_PENDING)) {
		statusTextPos(c);
		c.s8(0x4099, 0);
		c.s16(0x43E8, (uint16_t)(c.g8(G_STATUS_TEXT) - 1));
		c.s8(G_STATUS_PENDING, 0);
	}
}

Register reg({
	{"RenderFrame", 24, 0x384E, 0, FAR, RenderFrame},
});

} // namespace
} // namespace native

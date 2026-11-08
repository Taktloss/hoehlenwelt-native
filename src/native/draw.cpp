// Object drawing (segment 24).
//
// The 640x400 play field exists twice in memory as four bands of 64000
// bytes (100 lines each): the back buffer that is copied to the screen and
// the depth/walk mask of the room.
//   ptr [0xF686 + band*4]  mask band
//   ptr [0xF696 + band*4]  back buffer band
//   byte[0x0A1A + c]       colour remap table (shadow in the lower area)
//   byte[0xFBF2]           remap enabled
//
// Object record (0x377 bytes, passed by reference, copied by the original):
//   +0x008 longint  position (y*640 + x)
//   +0x00C ptr[]    frame pointers
//   +0x340 byte     current frame
//   +0x342 byte     depth
//   +0x343 word     width
//   +0x345 byte     height
//   +0x34A longint  origin subtracted from the position
//   +0x35C byte     masked (0 = opaque copy)
//   +0x35D int16    left clip, +0x35F int16 right clip; non-zero: clipped
//                   drawing (BlitSpriteMasked and friends)
//   +0x361 word     horizontal step (per 100), +0x363 word vertical step
//   +0x365 byte     pixels dropped per line, +0x366 byte lines dropped
#include "native.h"

namespace native {
namespace {

constexpr uint16_t G_MASK_BANDS = 0xF686;
constexpr uint16_t G_BACK_BANDS = 0xF696;
constexpr uint16_t G_REMAP = 0x0A1A;
constexpr uint16_t G_REMAP_ON = 0xFBF2;
constexpr uint16_t BAND_SIZE = 64000;

struct ObjView {
	uint32_t pos, origin, scale;
	Ptr frame;
	uint8_t depth, height, masked;
	uint16_t width;
};

ObjView readObject(Ctx &c, Ptr o) {
	ObjView v;
	v.pos = c.rd(o, 0x008);
	v.origin = c.rd(o, 0x34A);
	v.scale = c.rd(o, 0x35D);
	v.frame = c.rp(o, 0x00C + c.rb(o, 0x340) * 4);
	v.depth = c.rb(o, 0x342);
	v.width = c.rw(o, 0x343);
	v.height = c.rb(o, 0x345);
	v.masked = c.rb(o, 0x35C);
	return v;
}

// The run-length skips are read with lodsw. At SI = 0xFFFF its high byte
// comes from the next linear address (no 16-bit wrap).

// True if a skip in the RLE stream of a masked sprite is longer than the rest
// of its line. The pixel counter then wraps and the original's loop runs on
// through the whole segment, scribbling over the back buffer (a bug of the
// game: text sprites are drawn through an already freed selector, which
// reads from linear address 0). That case is left to the original code.
bool rleOverruns(Ctx &c, Ptr frame, uint16_t width, uint8_t height) {
	Machine &m = c.m;
	uint32_t base = m.selBase(frame.sel);
	uint16_t si = frame.off;
	uint8_t rows = height;
	do {
		uint16_t cx = width;
		do {
			if (m.read8(base + si) == 0) {
				uint16_t n = (uint8_t)(m.read8(base + si + 1u) - 1);
				if (n >= cx)
					return true;
				cx = (uint16_t)(cx - n);
				si = (uint16_t)(si + 2);
			} else
				si++;
		} while (--cx != 0);
	} while (--rows != 0);
	return false;
}

// procedure DrawObject(var obj)   (24:17EA)
void DrawObject(Ctx &c) {
	Ptr objPtr = c.argP(6);
	ObjView o = readObject(c, objPtr);
	if (o.scale != 0) {
		// BlitSpriteMasked copies the record itself
		c.callNear(24, 0x0F8F, Args().p(objPtr));
		return;
	}
	if (o.masked && rleOverruns(c, o.frame, o.width, o.height)) {
		c.callOriginal();
		return;
	}
	int32_t rel = (int32_t)(o.pos - o.origin);
	uint16_t band = (uint16_t)((uint32_t)(rel / BAND_SIZE) << 2); // byte offset into the band tables
	uint16_t bandOff = (uint16_t)(rel % BAND_SIZE);
	bool remapOn = c.g8(G_REMAP_ON) != 0;

	Ptr mask = c.gp((uint16_t)(G_MASK_BANDS + band));
	Ptr dst = c.gp((uint16_t)(G_BACK_BANDS + band));
	dst.off = (uint16_t)(dst.off + bandOff);
	mask.off = dst.off; // the original addresses both with DI
	Ptr src = o.frame;
	uint16_t lineSkip = (uint16_t)(640 - o.width);
	Machine &m = c.m;
	uint32_t dstBase = m.selBase(dst.sel), maskBase = m.selBase(mask.sel), srcBase = m.selBase(src.sel);
	uint32_t remapBase = m.selBase(c.ds(0).sel) + G_REMAP;
	uint16_t di = dst.off, si = src.off;

	auto nextLine = [&]() {
		di = (uint16_t)(di + lineSkip);
		if (di > 0xF9FF) {
			di = (uint16_t)(di - BAND_SIZE);
			band += 4;
			// only the selectors are reloaded, the offset continues
			mask.sel = c.g16((uint16_t)(G_MASK_BANDS + band + 2));
			dst.sel = c.g16((uint16_t)(G_BACK_BANDS + band + 2));
			dstBase = m.selBase(dst.sel);
			maskBase = m.selBase(mask.sel);
		}
	};
	// the lower part of the last band (from line 310 on) is drawn through
	// the remap table when remapping is enabled
	auto remapHere = [&]() { return remapOn && band == 0x0C && di >= 0x1900; };

	uint8_t rows = o.height;
	do {
		uint16_t cx = o.width;
		if (o.masked) {
			do {
				uint8_t b = m.read8(srcBase + si);
				if (b == 0) {
					// 0, n: skip n pixels (n = 0 means 256)
					uint16_t n = (uint8_t)(m.read8(srcBase + si + 1u) - 1);
					di = (uint16_t)(di + n + 1);
					cx = (uint16_t)(cx - n);
					si = (uint16_t)(si + 2);
				} else if ((m.read8(maskBase + di) & 0x7F) < o.depth) {
					si++;
					di++;
				} else {
					m.write8(dstBase + di, remapHere() ? m.read8(remapBase + b) : b);
					si++;
					di++;
				}
			} while (--cx != 0);
		} else if (remapHere()) {
			do {
				m.write8(dstBase + di, m.read8(remapBase + m.read8(srcBase + si)));
				si++;
				di++;
			} while (--cx != 0);
		} else {
			for (uint16_t i = 0; i < cx; i++) {
				m.write8(dstBase + di, m.read8(srcBase + si));
				si++;
				di++;
			}
		}
		nextLine();
	} while (--rows != 0);
}

// procedure DrawObjectToBackground(var obj)   (24:1A46)
// Draws the current frame into the clean background (static decoration
// that stays). Masked pixels behind the mask depth are left out; where the
// mask is above 0x3F the pixel goes through the shadow table at DS:0B1C.
void DrawObjectToBackground(Ctx &c) {
	constexpr uint16_t G_BG_BANDS = 0xF676, G_SHADOW = 0x0B1C;
	Ptr objPtr = c.argP(6);
	ObjView o = readObject(c, objPtr);
	if (o.scale != 0) {
		c.callNear(24, 0x0F8F, Args().p(objPtr)); // BlitSpriteMasked
		return;
	}
	Machine &m = c.m;
	int32_t rel = (int32_t)(o.pos - o.origin);
	uint16_t band = (uint16_t)((uint32_t)(rel / BAND_SIZE) << 2);
	Ptr dst = c.gp((uint16_t)(G_BG_BANDS + band)), mask = c.gp((uint16_t)(G_MASK_BANDS + band));
	uint32_t dstBase = m.selBase(dst.sel), maskBase = m.selBase(mask.sel), srcBase = m.selBase(o.frame.sel);
	uint32_t shadowBase = m.selBase(c.ds(0).sel) + G_SHADOW;
	uint16_t di = (uint16_t)(dst.off + rel % BAND_SIZE), si = o.frame.off;
	uint16_t lineSkip = (uint16_t)(640 - o.width);
	uint8_t rows = o.height;
	do {
		uint16_t cx = o.width;
		if (o.masked) {
			do {
				uint8_t b = m.read8(srcBase + si);
				if (b == 0) {
					uint16_t n = (uint8_t)(m.read8(srcBase + si + 1u) - 1);
					di = (uint16_t)(di + n + 1);
					cx = (uint16_t)(cx - n);
					si = (uint16_t)(si + 2);
					continue;
				}
				uint8_t d = m.read8(maskBase + di) & 0x7F;
				if (d >= o.depth)
					m.write8(dstBase + di, d > 0x3F ? m.read8(shadowBase + b) : b);
				si++;
				di++;
			} while (--cx != 0);
		} else {
			for (uint16_t i = 0; i < cx; i++)
				m.write8(dstBase + (uint16_t)(di + i), m.read8(srcBase + (uint16_t)(si + i)));
			di = (uint16_t)(di + cx);
			si = (uint16_t)(si + cx);
		}
		di = (uint16_t)(di + lineSkip);
		if (di > 0xF9FF) {
			di = (uint16_t)(di - BAND_SIZE);
			band += 4;
			dstBase = m.selBase(c.g16((uint16_t)(G_BG_BANDS + band + 2)));
			maskBase = m.selBase(c.g16((uint16_t)(G_MASK_BANDS + band + 2)));
		}
	} while (--rows != 0);
}

// procedure SpriteSetFree(var obj; count: Byte)   (24:3D65)
// releases the frames 1..count and marks the object unused
void SpriteSetFree(Ctx &c) {
	Ptr o = c.argP(8);
	c.wb(o, 0, 0);
	uint8_t n = c.argB(6);
	for (int i = 1; i <= n; i++)
		c.callFar(9, 0x3EF6, Args().p(c.rp(o, 0xC + i * 4))); // MemFree
}

// procedure DrawObjectScaled(var obj)   (24:1CC6)
// Masked drawing with perspective scaling: per line `hdrop` pixels and in
// total `vdrop` lines are left out, spread by step counters in units of 100.
void DrawObjectScaled(Ctx &c) {
	Ptr objPtr = c.argP(6);
	ObjView o = readObject(c, objPtr);
	if (o.scale != 0) {
		c.callNear(24, 0x06A0, Args().p(objPtr)); // clipped at the screen edge
		return;
	}
	uint16_t hstep = c.rw(objPtr, 0x361), vstep = c.rw(objPtr, 0x363);
	uint8_t hdrop = c.rb(objPtr, 0x365), vdrop = c.rb(objPtr, 0x366);

	int32_t rel = (int32_t)(o.pos - o.origin) + (int32_t)vdrop * 640;
	rel += (hdrop & 1) ? (hdrop >> 1) : (int32_t)(hdrop >> 1) - 1;
	uint16_t band = (uint16_t)((uint32_t)(rel / BAND_SIZE) << 2);
	uint16_t bandOff = (uint16_t)(rel % BAND_SIZE);
	uint16_t backStep = (uint16_t)(o.width - hdrop);

	Machine &m = c.m;
	Ptr maskP = c.gp((uint16_t)(G_MASK_BANDS + band));
	Ptr dstP = c.gp((uint16_t)(G_BACK_BANDS + band));
	uint32_t dstBase = m.selBase(dstP.sel), maskBase = m.selBase(maskP.sel), srcBase = m.selBase(o.frame.sel);
	uint16_t di = (uint16_t)(dstP.off + bandOff), si = o.frame.off;
	uint16_t lineSkip = (uint16_t)(640 - o.width);
	lineSkip = (uint16_t)((lineSkip & 0xFF00) | (uint8_t)(lineSkip + hdrop)); // "add dl, hdrop"

	auto bandCheck = [&]() {
		if (di > 0xF9FF) {
			di = (uint16_t)(di - BAND_SIZE);
			band += 4;
			maskBase = m.selBase(c.g16((uint16_t)(G_MASK_BANDS + band + 2)));
			dstBase = m.selBase(c.g16((uint16_t)(G_BACK_BANDS + band + 2)));
		}
	};
	auto src8 = [&](uint16_t o2) { return m.read8(srcBase + (uint16_t)(si + o2)); };

	uint16_t vacc = vstep;
	uint8_t vrem = vdrop;
	uint8_t rows = o.height;
	// leading empty lines
	while (src8(2) == 0) {
		si += 2;
		di = (uint16_t)(di + 640);
		bandCheck();
		rows--;
	}
	do {
		uint16_t hacc = hstep;
		uint8_t hrem = hdrop;
		// true when the next pixel is left out
		auto drop = [&]() {
			if (hrem == 0)
				return false;
			hacc = (uint16_t)(hacc - 100);
			if (hacc > 100)
				return false;
			hrem--;
			hacc = (uint16_t)(hacc + hstep);
			return true;
		};
		uint16_t cx = o.width;
		do {
			uint8_t b = src8(0);
			if (b != 0) {
				if (drop()) {
					si++;
				} else if ((m.read8(maskBase + di) & 0x7F) < o.depth) {
					di++;
					si++;
				} else {
					m.write8(dstBase + di, b);
					di++;
					si++;
				}
			} else {
				uint16_t n = src8(1);
				si += 2;
				uint16_t k = n;
				do {
					if (!drop())
						di++;
				} while (--k != 0);
				cx = (uint16_t)(cx - n + 1);
			}
		} while (--cx != 0);

		bool dropLine = false;
		if (vrem != 0) {
			vacc = (uint16_t)(vacc - 100);
			if (vacc <= 100) {
				vrem--;
				vacc = (uint16_t)(vacc + vstep);
				dropLine = true;
			}
		}
		di = dropLine ? (uint16_t)(di - backStep) : (uint16_t)(di + lineSkip);
		bandCheck();
	} while (--rows != 0);
}

// procedure DrawObjectInset(var obj)   (24:1BB5)
// Opaque drawing for objects with draw mode 0x7B. Code 0, n skips n pixels;
// code 0x63 steps one pixel back and moves the next line 2 pixels right.
void DrawObjectInset(Ctx &c) {
	ObjView o = readObject(c, c.argP(6));
	int32_t rel = (int32_t)(o.pos - o.origin);
	uint16_t band = (uint16_t)((uint32_t)(rel / BAND_SIZE) << 2);
	uint16_t bandOff = (uint16_t)(rel % BAND_SIZE);
	Machine &m = c.m;
	Ptr dstP = c.gp((uint16_t)(G_BACK_BANDS + band));
	uint32_t dstBase = m.selBase(dstP.sel), srcBase = m.selBase(o.frame.sel);
	uint16_t di = (uint16_t)(dstP.off + bandOff), si = o.frame.off;
	uint16_t lineSkip = (uint16_t)(640 - o.width);
	uint8_t rows = o.height;
	do {
		uint16_t cx = o.width, extra = 0;
		do {
			uint8_t b = m.read8(srcBase + si);
			if (b == 0) {
				uint16_t n = (uint8_t)(m.read8(srcBase + si + 1u) - 1);
				si += 2;
				di = (uint16_t)(di + n + 1);
				cx = (uint16_t)(cx - n);
			} else if (b == 0x63) {
				si++;
				extra += 2;
				di--;
			} else {
				m.write8(dstBase + di, b);
				si++;
				di++;
			}
		} while (--cx != 0);
		di = (uint16_t)(di + lineSkip + extra);
		if (di > 0xF9FF) {
			di = (uint16_t)(di - BAND_SIZE);
			// the original always takes the band after the first one
			dstBase = m.selBase(c.g16((uint16_t)(G_BACK_BANDS + band + 4 + 2)));
		}
	} while (--rows != 0);
}

// procedure DrawObjects   (24:28B0)
// draws all objects of the draw list into the back buffer
void DrawObjects(Ctx &c) {
	constexpr uint16_t G_DRAW_MODE = 0xFC2F;
	constexpr uint16_t G_DRAW_COUNT = 0xFC05, G_DRAW_LIST = 0xE187;
	uint8_t mode = c.g8(G_DRAW_MODE);
	if (mode == 3) {
		c.callOriginal(); // colour-remapped drawing (water etc.), not ported yet
		return;
	}
	if (mode != 0)
		return;
	uint8_t n = c.g8(G_DRAW_COUNT);
	for (int k = 1; k <= n; k++) {
		uint8_t num = c.g8((uint16_t)(G_DRAW_LIST + k));
		Ptr o = c.ds((uint16_t)(0x3633 + num * 0x377));
		if (c.rb(o, 2) == 1)
			continue;
		uint16_t fn;
		if (c.rd(o, 0x34A) != 0)
			fn = c.rw(o, 0x363) == 0 ? 0x17EA : 0x1CC6;
		else
			fn = c.rb(o, 0x35C) == 0x7B ? 0x1BB5 : 0x17EA;
		c.callFar(24, fn, Args().p(o));
	}
}

// procedure ObjectSetPos(var obj: TObject; x, y: Integer)   (24:3DAB)
// Moves an object, keeping the previous position for the background
// restore. Positions are clipped against the origin (+0x34A, scrolling
// rooms) and the 640x400 screen; objects drawn with an inset (mode 0x7B)
// are pushed back inside, others get the overhang in +0x35D (clip value,
// the previous one moves to +0x35F). x and y are value parameters the
// original changes in place.
void ObjectSetPos(Ctx &c) {
	Ptr o = c.argP(0xA);
	int16_t x = (int16_t)c.argW(8), y = (int16_t)c.argW(6);
	int32_t org = (int32_t)c.rd(o, 0x34A);
	uint16_t ox = 0, oy = 0;
	if (org != 0) {
		ox = (uint16_t)(org % 640);
		oy = (uint16_t)(org / 640);
	}
	bool inset = c.rb(o, 0x35C) == 0x7B;
	if (inset)
		c.ww(o, 0x343, (uint16_t)(c.rw(o, 0x343) - c.rw(o, 0x350) * 2));
	c.ww(o, 6, c.rw(o, 4));
	c.wd(o, 0xC, c.rd(o, 8));
	c.ww(o, 0x35F, c.rw(o, 0x35D));
	c.ww(o, 0x35D, 0);
	int32_t right = (int32_t)x + c.rw(o, 0x343) - ox;
	if (right >= 640) {
		if (inset)
			x = (int16_t)(x - (uint16_t)(right - 640));
		else
			c.ww(o, 0x35D, (uint16_t)(x - ox));
	} else if ((int32_t)x - ox <= 0) {
		if (inset)
			x = (int16_t)(ox + 1);
		else
			c.ww(o, 0x35D, (uint16_t)(x - ox));
	}
	int32_t bottom = (int32_t)(int16_t)(c.rb(o, 0x345) + y) - oy;
	if (bottom >= 400)
		y = (int16_t)(y - (uint16_t)(bottom - 400));
	else if ((int32_t)y - oy < 0)
		y = (int16_t)(oy + 1);
	if (inset)
		c.ww(o, 0x343, (uint16_t)(c.rw(o, 0x343) + c.rw(o, 0x350) * 2));
	c.wd(o, 8, (uint32_t)((int32_t)y * 640 + x));
	c.ww(o, 0x346, (uint16_t)x);
	c.ww(o, 0x348, (uint16_t)y);
	c.setArgW(8, (uint16_t)x);
	c.setArgW(6, (uint16_t)y);
}

// procedure ObjectInit(var obj; x, y: Integer; origin: Longint; frame,
//   depth: Byte; period: Word; dirty, flag: Byte)   (24:3CBB)
void ObjectInit(Ctx &c) {
	Ptr o = c.argP(0x18);
	c.wb(o, 0x340, c.argB(0xE));
	c.wd(o, 0x34A, (uint32_t)c.argW(0x10) | (uint32_t)c.argW(0x12) << 16);
	c.wb(o, 0x342, c.argB(0xC));
	c.ww(o, 0x346, c.argW(0x16));
	c.ww(o, 0x348, c.argW(0x14));
	c.ww(o, 0x35F, 0);
	c.ww(o, 0x35D, 0);
	c.wb(o, 1, c.argB(8));
	c.wb(o, 2, 3);
	c.ww(o, 0x34E, c.argW(0xA));
	c.wb(o, 0x353, c.argB(6));
	c.ww(o, 0x361, 0);
	c.ww(o, 0x363, 0);
	c.wb(o, 0x365, 0);
	c.wb(o, 0x366, 0);
	c.callFar(24, 0x3DAB, Args().p(o).w(c.argW(0x16)).w(c.argW(0x14))); // ObjectSetPos
	c.ww(o, 6, c.rw(o, 4));
	c.wd(o, 0xC, c.rd(o, 8));
}

Register reg({
	{"ObjectInit", 24, 0x3CBB, 0x16, FAR, ObjectInit},
	{"ObjectSetPos", 24, 0x3DAB, 8, FAR, ObjectSetPos},
	{"DrawObject", 24, 0x17EA, 4, FAR, DrawObject},
	{"DrawObjectToBackground", 24, 0x1A46, 4, FAR, DrawObjectToBackground},
	{"SpriteSetFree", 24, 0x3D65, 6, FAR, SpriteSetFree},
	{"DrawObjectInset", 24, 0x1BB5, 4, FAR, DrawObjectInset},
	{"DrawObjects", 24, 0x28B0, 0, FAR, DrawObjects},
	{"DrawObjectScaled", 24, 0x1CC6, 4, FAR, DrawObjectScaled},
});

} // namespace
} // namespace native

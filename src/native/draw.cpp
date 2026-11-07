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
//   +0x35D longint  scale; non-zero: scaled drawing (BlitSpriteMasked)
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

// procedure DrawObject(var obj)   (24:17EA)
void DrawObject(Ctx &c) {
	Ptr objPtr = c.argP(6);
	ObjView o = readObject(c, objPtr);
	if (o.scale != 0) {
		// BlitSpriteMasked copies the record itself
		c.callNear(24, 0x0F8F, Args().p(objPtr));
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
					uint16_t n = (uint8_t)(m.read8(srcBase + (uint16_t)(si + 1)) - 1);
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

Register reg({
	{"DrawObject", 24, 0x17EA, 4, FAR, DrawObject},
});

} // namespace
} // namespace native

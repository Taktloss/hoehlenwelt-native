// Text objects (segment 24).
//
// Spoken lines and labels are drawn as ordinary objects: RenderText builds a
// sprite from the font glyphs and places it in an object slot.
//
//   byte [0x0318 + ch]      glyph number of a character
//   ptr  [0x82AC + n*4]     glyph n: 18 lines in sprite encoding
//                           (0,n = n transparent pixels, 1 = no pixel,
//                            0x3F = text colour, other = palette index)
//   byte [0xFC13]           first object number for texts
//   word [0xD963 + slot*3]  size of the text sprite, byte [+2] object number
#include "native.h"

namespace native {
namespace {

constexpr uint16_t G_NUM_OBJECTS = 0xFC04;
constexpr uint16_t G_TEXT_FIRST_OBJ = 0xFC13;
constexpr uint16_t G_TEXT_SLOTS = 0xD963;
constexpr uint16_t G_GLYPH_OF_CHAR = 0x0318;
constexpr uint16_t G_GLYPHS = 0x82AC;
constexpr uint16_t G_ALLOC_FLAG = 0x002E;
constexpr uint16_t G_KEEP_STATE = 0xFBCC;
constexpr uint16_t G_SAVED_STATE = 0xDD8F;
constexpr int GLYPH_H = 18;

// procedure RenderText(slot: Byte; x, y: Integer; s: String; colour: Byte)   (24:494C)
void RenderText(Ctx &c) {
	uint8_t slot = c.argB(16);
	uint16_t x = c.argW(14), y = c.argW(12);
	std::string s = c.pstr(c.argP(8));
	uint8_t colour = c.argB(6);
	if (s.size() > 0x46)
		s.resize(0x46);
	uint8_t len = (uint8_t)s.size();

	c.s8(G_NUM_OBJECTS, (uint8_t)(c.g8(G_NUM_OBJECTS) + 1));
	uint8_t objNo = (uint8_t)(c.g8(G_TEXT_FIRST_OBJ) + slot - 1);
	uint16_t size = (uint16_t)(len * GLYPH_H + len * GLYPH_H * GLYPH_H);
	uint16_t slotRec = (uint16_t)(G_TEXT_SLOTS + slot * 3);
	c.s16(slotRec, size);
	c.s8((uint16_t)(slotRec + 2), objNo);

	Ptr obj = c.ds((uint16_t)(0x3633 + objNo * 0x377));
	uint32_t mem = c.callFar(9, 0x3E99, Args().w(c.g8(G_ALLOC_FLAG)).d(size)); // MemAlloc
	Ptr dst{(uint16_t)mem, (uint16_t)(mem >> 16)};
	c.wd(obj, 0x10, mem); // frame 1

	std::vector<Ptr> glyph(len + 1);
	for (int i = 1; i <= len; i++) {
		uint8_t g = c.g8((uint16_t)(G_GLYPH_OF_CHAR + (uint8_t)s[i - 1]));
		glyph[i] = c.gp((uint16_t)(G_GLYPHS + g * 4));
	}
	auto put = [&](uint8_t b) {
		c.wb(dst, 0, b);
		dst.off++;
	};
	uint16_t width = 0;
	for (int row = 1; row <= GLYPH_H; row++) {
		width = 0;
		for (int i = 1; i <= len; i++) {
			Ptr &src = glyph[i];
			uint8_t col = 1;
			if (i > 1) {
				put(0x63); // one pixel overlap between characters
				width++;
			}
			while (col <= GLYPH_H) {
				uint8_t b = c.rb(src, 0);
				if (b == 0) {
					put(0);
					src.off++;
					uint8_t n = c.rb(src, 0);
					put(n);
					col = (uint8_t)(col + n);
					width = (uint16_t)(width + n);
					src.off++;
				} else if (b == 1) {
					src.off++;
					col++;
				} else {
					put(b == 0x3F ? colour : b);
					width++;
					src.off++;
					col++;
				}
			}
		}
	}

	c.wb(obj, 0x345, GLYPH_H);
	c.wb(obj, 0x001, 1);
	c.wb(obj, 0x340, 1);
	c.wb(obj, 0x342, 0);
	c.wb(obj, 0x002, 3);
	c.ww(obj, 0x350, (uint16_t)(len - 1));
	c.wd(obj, 0x34A, 0);
	c.ww(obj, 0x34E, 1);
	c.wb(obj, 0x003, 6);
	c.wb(obj, 0x353, 0);
	c.wb(obj, 0x35C, 0x7B);
	c.ww(obj, 0x343, width);
	if (x == 0) {
		x = (uint16_t)(0x140 - (width >> 1) + len - 1); // centred
		c.setArgW(14, x);
	}
	c.callFar(24, 0x3DAB, Args().p(obj).w(x).w(y)); // ObjectSetPos
	c.wd(obj, 0x00C, c.rd(obj, 0x008));
	if (c.g8(G_KEEP_STATE))
		c.s8((uint16_t)(G_SAVED_STATE + objNo), c.rb(obj, 2));
}

Register reg({
	{"RenderText", 24, 0x494C, 12, FAR, RenderText},
});

} // namespace
} // namespace native

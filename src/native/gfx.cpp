// Graphics primitives of segment 5: VESA bank switching, palette, vertical
// retrace and the background loader.
#include <cstdio>

#include "../vfs.h"
#include "native.h"
#include "resource.h"

namespace native {
namespace {

// globals (DS = segment 26)
constexpr uint16_t G_VESA_WRITE_WIN = 0xFB72;
constexpr uint16_t G_PACK_BUFFERS = 0xF676; // far pointers to 64000-byte buffers (1-based)

// procedure VesaSetBank(window, bank: Word)   INT 10h AX=4F05h
void VesaSetBank(Ctx &c) {
	uint16_t window = c.argW(6), bank = c.argW(8);
	if (window == 0)
		c.m.setBank(bank);
	c.retW(0x004F);
}

// wait for the start of the next vertical retrace
void WaitVSync(Ctx &c) {
	c.m.waitUntilUs(c.m.nextRetraceUs());
}

// procedure SetDacPalette(var pal: array[0..767] of Byte)
// waits for the retrace, then programs all 256 DAC entries
void SetDacPalette(Ctx &c) {
	uint8_t pal[768];
	Ptr src = c.argP(6);
	for (int i = 0; i < 768; i++)
		pal[i] = c.rb(src, i);
	c.m.waitUntilUs(c.m.nextRetraceUs());
	for (int i = 0; i < 256; i++) {
		c.out8(0x3C8, (uint8_t)i);
		c.out8(0x3C9, pal[i * 3]);
		c.out8(0x3C9, pal[i * 3 + 1]);
		c.out8(0x3C9, pal[i * 3 + 2]);
	}
}

// procedure LoadBackground(ref: Longint)
// Reads a packed 640x400 picture into the pack buffers and unpacks it into
// video memory, starting at bank 0. RLE: c <= 0x80 copies c bytes,
// c > 0x80 repeats the next byte 256 - c times; ends after 256000 pixels.
void LoadBackground(Ctx &c) {
	uint32_t ref = c.argD(6);
	std::vector<uint8_t> packed;
	if (!readResource(c, ref, packed)) {
		c.callOriginal();
		return;
	}
	// the original leaves the packed data in the buffers (64000 bytes each)
	for (size_t pos = 0, i = 1; pos < packed.size(); pos += 64000, i++) {
		Ptr buf = c.gp((uint16_t)(G_PACK_BUFFERS + (i - 1) * 4));
		size_t n = std::min<size_t>(64000, packed.size() - pos);
		for (size_t k = 0; k < n; k++)
			c.wb(buf, (int)k, packed[pos + k]);
	}

	Machine &m = c.m;
	m.syncWindow();
	uint32_t out = 0, in = 0;
	auto put = [&](uint8_t v) {
		if (out < m.vram.size())
			m.vram[out] = v;
		out++;
	};
	auto next = [&]() -> uint8_t { return in < packed.size() ? packed[in++] : 0; };
	do {
		uint8_t code = next();
		if (code <= 0x80) {
			for (int i = 0; i < code; i++)
				put(next());
		} else {
			uint8_t v = next();
			for (int i = 0; i < 256 - code; i++)
				put(v);
		}
	} while (out < 256000);

	// the original switches banks at each 64 KB boundary and ends in the
	// bank holding the last pixel
	uint16_t win = c.g16(G_VESA_WRITE_WIN);
	int lastBank = (int)(out >> 16);
	if (win == 0) {
		m.vesaBank = lastBank & 15;
		m.reloadWindow();
	}
}

Register reg({
	{"VesaSetBank", 5, 0x1A82, 4, FAR, VesaSetBank},
	{"WaitVSync", 5, 0x369B, 0, FAR | NO_VERIFY, WaitVSync},
	{"SetDacPalette", 5, 0x36A9, 4, FAR | NO_VERIFY, SetDacPalette},
	{"LoadBackground", 5, 0x1AEC, 4, FAR, LoadBackground},
});

} // namespace
} // namespace native

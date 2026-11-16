// Graphics primitives of segment 5: VESA bank switching, palette, vertical
// retrace and the background loader.
#include <algorithm>
#include <cstdio>

#include "../vfs.h"
#include "game.h"
#include "globals.h"
#include "native.h"
#include "resource.h"

namespace native {
namespace {

// globals (DS = segment 26)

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
		Ptr buf = c.gp((uint16_t)(g_bgBands + (i - 1) * 4));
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
	uint16_t win = c.g16(g_vesaWriteWin);
	int lastBank = (int)(out >> 16);
	if (win == 0) {
		m.vesaBank = lastBank & 15;
		m.reloadWindow();
	}
}

// ---- palette fades --------------------------------------------------------
// The current palette is at DS:041A (256 RGB entries, 0..63). A fade writes
// palette * level / 63 into DS:071A, sets it and waits `vsyncs` retraces per
// step. Byte DS:0B1A remembers that the screen is faded out.


void fadeStep(Ctx &c, uint8_t level, uint8_t vsyncs) {
	for (int i = 0; i < 0x300; i++)
		c.s8((uint16_t)(g_fadePal + i), (uint8_t)((c.g8((uint16_t)(g_palette + i)) * level) / 63));
	c.callFar(5, 0x36A9, Args().p(c.ds(g_fadePal)));
	for (int i = 1; i <= vsyncs; i++)
		c.callFar(5, 0x369B);
}

// procedure FadeOut(step, vsyncs: Byte)   (5:3744)
void FadeOut(Ctx &c) {
	if (c.g8(g_fadedOut))
		return;
	uint8_t step = c.argB(8), vsyncs = c.argB(6);
	uint8_t level = 63;
	for (bool more = true; more;) {
		if (level >= step) {
			level = (uint8_t)(level - step);
		} else {
			more = false;
			level = 0;
		}
		fadeStep(c, level, vsyncs);
	}
	c.s8(g_fadedOut, 1);
}

// procedure FadeIn(pal: TPalette; step, vsyncs: Byte)   (5:382A)
// fades the current palette in; the palette argument is copied but unused
void FadeIn(Ctx &c) {
	uint8_t step = c.argB(8), vsyncs = c.argB(6);
	uint8_t level = 0;
	for (bool more = true; more;) {
		if (level + step < 63) {
			level = (uint8_t)(level + step);
		} else {
			more = false;
			level = 63;
		}
		fadeStep(c, level, vsyncs);
	}
	c.s8(g_fadedOut, 0);
}

// procedure SaveScreen   (24:5593)
// Copies the screen (640 x 400, through the 64K VESA read window) into the
// four back bands (0xFA00 bytes each), then the back bands into the
// background bands. The MemMoves split where a window or a band ends, as
// in the original.
void SaveScreen(Ctx &c) {
	constexpr uint32_t BAND = 0xFA00, WINDOW = 0x10000, SCREEN = 4 * BAND;
	Regs r = c.entryRegs();
	uint16_t bp = c.frame(4).off;
	Ptr step = c.ss(bp - 2), bank = c.ss(bp - 4); // the bank number of the next 64K
	auto band = [&](uint16_t at, int b) { return c.g16((uint16_t)(at + 4 * b)); };
	r.ax = (uint16_t)(0xFFFF / c.g16(g_vesaWinSizeM1));
	r.dx = (uint16_t)(0xFFFF % c.g16(g_vesaWinSizeM1));
	c.ww(step, 0, r.ax);
	c.ww(bank, 0, 0);
	for (uint32_t pos = 0;;) {
		c.callRegs(5, 0x1A82, true, r, Args().w(c.rw(bank)).w(c.g16(g_vesaReadWin))); // VesaSetBank
		for (uint32_t off = 0; off < WINDOW && pos < SCREEN;) {
			int b = (int)(pos / BAND);
			uint32_t inBand = pos % BAND;
			uint32_t n = std::min(WINDOW - off, BAND - inBand);
			c.callFar(9, 0x3F19, Args().w(c.g16(g_windowSel)).w((uint16_t)off).w(band(g_backBands + 2, b))
			                         .w((uint16_t)(band(g_backBands, b) + inBand)).w((uint16_t)n)); // MemMove
			off += n;
			pos += n;
		}
		if (pos >= SCREEN)
			break;
		r.cx = (uint16_t)c.cpu.r[R_CX];
		r.si = (uint16_t)c.cpu.r[R_SI];
		r.di = (uint16_t)c.cpu.r[R_DI];
		r.ax = c.rw(step);
		c.ww(bank, 0, (uint16_t)(c.rw(bank) + r.ax));
	}
	for (int b = 0; b < 4; b++)
		c.callFar(9, 0x3F19, Args().w(band(g_backBands + 2, b)).w(band(g_backBands, b)).w(band(g_bgBands + 2, b))
		                         .w(band(g_bgBands, b)).w((uint16_t)BAND)); // MemMove
	c.cpu.loadSeg(S_ES, r.es);
}

// procedure MakeSaveThumbnail(var thumb: Object)   (22:2DA5)
// The save game picture: frame 1 of thumb becomes a 160 x 100 copy of the
// back bands, each band shrunk to a quarter by ShrinkCopy4 (DS:SI = band,
// ES:DI = destination, which it advances).
// Exit: AX, CX, ES from the last ShrinkCopy4.
void MakeSaveThumbnail(Ctx &c) {
	Regs r = c.entryRegs();
	Ptr thumb = c.argP(6);
	c.ww(thumb, obj::WIDTH, 160);
	c.wb(thumb, obj::HEIGHT, 100);
	c.wb(thumb, obj::FRAME, 1);
	Ptr dst = c.rp(thumb, (uint16_t)(obj::FRAMES + 4 * c.rb(thumb, obj::FRAME)));
	r.ax = dst.off;
	r.dx = dst.sel;
	r.di = dst.off;
	r.es = dst.sel;
	for (int b = 0; b < 4; b++) {
		r.si = c.g16((uint16_t)(g_backBands + 4 * b));
		r.ds = c.g16((uint16_t)(g_backBands + 4 * b + 2));
		c.callRegs(22, 0x2D91, false, r, Args().w(c.m.segSel[26])); // ShrinkCopy4
		r.ds = 0;
	}
	c.cpu.set16(R_AX, r.ax);
	c.cpu.set16(R_CX, r.cx);
	c.cpu.loadSeg(S_ES, r.es);
}

Register reg({
	{"MakeSaveThumbnail", 22, 0x2DA5, 4, FAR, MakeSaveThumbnail},
	{"SaveScreen", 24, 0x5593, 0, FAR, SaveScreen},
	{"FadeOut", 5, 0x3744, 4, FAR, FadeOut},
	{"FadeIn", 5, 0x382A, 8, FAR, FadeIn},
	{"VesaSetBank", 5, 0x1A82, 4, FAR, VesaSetBank},
	{"WaitVSync", 5, 0x369B, 0, FAR | NO_VERIFY, WaitVSync},
	{"SetDacPalette", 5, 0x36A9, 4, FAR | NO_VERIFY, SetDacPalette},
	{"LoadBackground", 5, 0x1AEC, 4, FAR, LoadBackground},
});

} // namespace
} // namespace native

// Graphics primitives of segment 5: VESA bank switching, palette, vertical
// retrace and the background loader.
#include <algorithm>
#include <cstdio>
#include <cstdlib>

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


// for smooth fades (Machine::noteFade): the palette and the level per colour
void noteFade(Ctx &c, uint8_t level, int colour = -1) {
	uint8_t base[768], levels[256];
	for (int i = 0; i < 768; i++)
		base[i] = c.g8((uint16_t)(g_palette + i));
	for (int i = 0; i < 256; i++)
		levels[i] = colour < 0 || i == colour ? level : 63;
	c.m.noteFade(base, levels);
}

void fadeStep(Ctx &c, uint8_t level, uint8_t vsyncs) {
	for (int i = 0; i < 0x300; i++)
		c.s8((uint16_t)(g_fadePal + i), (uint8_t)((c.g8((uint16_t)(g_palette + i)) * level) / 63));
	noteFade(c, level);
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
// back bands, every 4th pixel of every 4th row (the original's assembler
// step ShrinkCopy4, 22:2D91, does one band of 25 such rows).
// Exit: AX, CX, ES as ShrinkCopy4 leaves them.
void MakeSaveThumbnail(Ctx &c) {
	Ptr thumb = c.argP(6);
	c.ww(thumb, obj::WIDTH, 160);
	c.wb(thumb, obj::HEIGHT, 100);
	c.wb(thumb, obj::FRAME, 1);
	Ptr dst = c.rp(thumb, (uint16_t)(obj::FRAMES + 4 * c.rb(thumb, obj::FRAME)));
	uint16_t di = dst.off;
	for (int b = 0; b < 4; b++) {
		Ptr src = c.gp((uint16_t)(g_backBands + 4 * b));
		for (int row = 0; row < 25; row++) {
			for (int x = 0; x < 160; x++) {
				c.wb(P(dst.sel, di), 0, c.rb(src));
				di++;
				src.off += 4;
			}
			src.off += 0x780; // the next 3 rows
		}
	}
	c.cpu.set16(R_AX, dst.off);
	c.cpu.set16(R_CX, 0);
	c.cpu.loadSeg(S_ES, dst.sel);
}

// ---- mouse cursor (segment 5) ----
//
// The cursor is 32x32 (RLE sprite at g_cursorSprite: 0, n skips n pixels),
// drawn straight into the VESA window; g_cursorX/Y is where it is shown, the
// back buffer holds the picture under it. DS:E544 is a scratch buffer.

constexpr uint16_t CURSOR_BUF = 0xE544;

void vesaBankInt(Ctx &c, uint16_t bank) {
	Regs r = c.entryRegs();
	r.ax = 0x4F05;
	r.bx = 0;
	r.dx = bank;
	c.intRegs(0x10, r);
}

// procedure VesaNextBank   (5:260D)
// g_bank advances by 64K / (window granularity - 1) and is selected;
// registers are kept
void VesaNextBank(Ctx &c) {
	uint16_t bank = (uint16_t)(c.g16(g_bank) + 0x10000u / c.g16(g_winM1));
	c.s16(g_bank, bank);
	vesaBankInt(c, bank);
	for (int r : {R_AX, R_BX, R_CX, R_DX, R_SI, R_DI})
		c.cpu.set16(r, (uint16_t)c.entryR[r]);
}

// the screen at linear offset lin: its bank selected (g_bank), the offset
// in the window returned
uint16_t cursorWindow(Ctx &c, uint32_t lin) {
	uint16_t gran = (uint16_t)(c.g16(g_winM1) + 1), off;
	if (!gran) {
		c.s16(g_bank, (uint16_t)(lin >> 16));
		off = (uint16_t)lin;
	} else {
		c.s16(g_bank, (uint16_t)(lin / gran));
		off = (uint16_t)(lin % gran);
	}
	return off;
}

// writes into the VESA window, switching banks (VesaNextBank) at its end
struct Screen {
	Ctx &c;
	uint32_t base;
	uint16_t di;
	Screen(Ctx &c, uint32_t lin) : c(c) {
		uint16_t off = cursorWindow(c, lin);
		vesaBankInt(c, c.g16(g_bank));
		Ptr win = c.gp(g_window);
		base = c.m.selBase(win.sel);
		di = (uint16_t)(win.off + off);
	}
	void nextBank() {
		uint16_t bank = (uint16_t)(c.g16(g_bank) + 0x10000u / c.g16(g_winM1));
		c.s16(g_bank, bank);
		vesaBankInt(c, bank);
	}
	// advance by n, switching at the window's end
	void skip(uint16_t n) {
		bool carry = (uint32_t)di + n > 0xFFFF;
		di = (uint16_t)(di + n);
		if (carry)
			nextBank();
	}
	// a line of n pixels from get(), split at the window's end, then skip
	template <class F> void row(uint16_t n, uint16_t lineSkip, F get) {
		if ((uint32_t)di + n > 0xFFFF) {
			uint16_t rest = (uint16_t)(di + n);
			for (uint16_t i = 0; i < (uint16_t)(n - rest); i++)
				c.m.write8(base + di++, get());
			nextBank();
			n = rest;
		}
		for (uint16_t i = 0; i < n; i++)
			c.m.write8(base + di++, get());
		skip(lineSkip);
	}
};

// reads the back buffer from linear offset lin on (g_vramBank: its band;
// NextBandSegment, 5:25F2, advances it)
struct BackReader {
	Ctx &c;
	uint32_t base;
	uint16_t si;
	BackReader(Ctx &c, uint32_t lin) : c(c) {
		c.s16(g_vramBank, (uint16_t)((lin / 0xFA00) << 2));
		Ptr p = c.gp((uint16_t)(g_backBands + c.g16(g_vramBank)));
		base = c.m.selBase(p.sel);
		si = (uint16_t)(p.off + lin % 0xFA00);
	}
	uint8_t get() { return c.m.read8(base + si++); }
	void nextLine(uint16_t skip) {
		si = (uint16_t)(si + skip);
		if (si > 0xF9FF) {
			c.s16(g_vramBank, (uint16_t)(c.g16(g_vramBank) + 4));
			base = c.m.selBase(c.g16((uint16_t)(g_backBands + 2 + c.g16(g_vramBank))));
			si = (uint16_t)(si - 0xFA00);
		}
	}
};

// the cursor sprite onto the buffer at DS:di, lines `pitch` apart
void cursorOntoBuffer(Ctx &c, uint16_t di, uint16_t pitch) {
	Machine &m = c.m;
	uint32_t ds = m.selBase(c.ds(0).sel);
	Ptr spr = c.gp(g_cursorSprite);
	uint32_t sBase = m.selBase(spr.sel);
	uint16_t si = spr.off;
	for (int row = 0; row < 0x20; row++) {
		uint16_t cx = 0x20;
		do {
			uint8_t b = m.read8(sBase + si);
			if (b == 0) {
				uint16_t n = (uint8_t)(m.read8(sBase + si + 1u) - 1);
				si += 2;
				di = (uint16_t)(di + n + 1);
				cx = (uint16_t)(cx - n - 1);
			} else {
				m.write8(ds + di++, b);
				si++;
				cx--;
			}
		} while (cx);
		di = (uint16_t)(di + pitch - 0x20);
	}
}

// procedure CursorBankOffset   (5:2CD6)
// The cursor taken off the screen: the 32x32 box at g_cursorX/Y gets the
// back buffer back (as DrawCursor's "old place").
// Exit: AX = the window offset of the last row's end, CX = 0,
// ES = the window.
void CursorBankOffset(Ctx &c) {
	c.s16(g_winM1, c.g16(g_vesaWinSizeM1));
	uint32_t lin = (uint32_t)c.g16(g_cursorY) * 640 + c.g16(g_cursorX);
	Screen scr(c, lin);
	BackReader back(c, lin);
	uint16_t ax = 0;
	for (int row = 0; row < 0x20; row++) {
		ax = (uint16_t)(scr.di + 0x20);
		scr.row(0x20, 0x260, [&]() { return back.get(); });
		back.nextLine(0x260);
	}
	c.cpu.set16(R_AX, ax);
	c.cpu.set16(R_CX, 0);
	c.cpu.loadSeg(S_ES, c.g16((uint16_t)(g_window + 2)));
}

// procedure DrawCursor   (5:26E7)
// The mouse driver's event handler (BX buttons, CX/DX position * 8).
// Buttons: a press of the left (1) or right (2) button registers only if
// none is pending and ends a running speech line; both (3) or none clear
// it. Then, unless hidden or already drawing, the cursor moves to the
// position (clamped to 608, 368):
//  - away from where it was (the 32x32 boxes apart): the old place gets the
//    back buffer back; the new background goes to the buffer, the sprite
//    over it, the buffer onto the screen;
//  - overlapping: the union box from the back buffer into the buffer, the
//    sprite into it at its place, the box onto the screen;
//  - not moved: the sprite straight onto the screen again.
// (The boxes are tested with the cursor's width and height; drawn are
// always 32x32.)
void DrawCursor(Ctx &c) {
	Machine &m = c.m;
	uint8_t buttons = (uint8_t)c.entryR[R_BX];
	auto press = [&](uint8_t b) {
		if (c.g8(g_mouseButton))
			return;
		c.s8(g_mouseButton, b);
		if ((int16_t)c.g16(g_sayTime) > 0)
			c.s16(g_sayTime, 0);
	};
	if (buttons == 0 || buttons == 3)
		c.s8(g_mouseButton, 0);
	else if (buttons == 1 || buttons == 2)
		press(buttons);
	else
		c.s8(g_mouseButton, buttons);
	if (!c.g8(g_cursorVisible) || c.g8(g_cursorDrawing))
		return;
	c.s8(g_cursorDrawing, 1);
	c.s16(g_winM1, c.g16(g_vesaWinSizeM1));
	uint16_t x = std::min<uint16_t>((uint16_t)(c.entryR[R_CX] >> 3), 0x260);
	uint16_t y = std::min<uint16_t>((uint16_t)(c.entryR[R_DX] >> 3), 0x170);
	c.s16(g_mouseX, x);
	c.s16(g_mouseY, y);
	uint16_t oldX = c.g16(g_cursorX), oldY = c.g16(g_cursorY);
	uint16_t w = c.g16(g_cursorWidth), h = c.g8(g_cursorHeight);
	auto overlap = [](uint16_t a1, uint16_t a2, uint16_t b1, uint16_t b2) {
		return (a2 >= b1 && a2 <= b2) || (a1 >= b1 && a1 <= b2) || (b2 >= a1 && b2 <= a2) ||
		       (b1 >= a1 && b1 <= a2);
	};
	uint32_t ds = m.selBase(c.ds(0).sel);
	auto buf = [&](uint16_t &i) { return m.read8(ds + i++); };

	if (!overlap(x, (uint16_t)(x + w), oldX, (uint16_t)(oldX + w)) ||
	    !overlap(y, (uint16_t)(y + h), oldY, (uint16_t)(oldY + h))) {
		{ // the old place
			uint32_t lin = (uint32_t)oldY * 640 + oldX;
			Screen scr(c, lin);
			BackReader back(c, lin);
			for (int row = 0; row < 0x20; row++) {
				scr.row(0x20, 0x260, [&]() { return back.get(); });
				back.nextLine(0x260);
			}
		}
		uint32_t lin = (uint32_t)y * 640 + x;
		BackReader back(c, lin);
		for (uint16_t row = 0, di = CURSOR_BUF; row < 0x20; row++) {
			for (int i = 0; i < 0x20; i++)
				m.write8(ds + di++, back.get());
			back.nextLine(0x260);
		}
		cursorOntoBuffer(c, CURSOR_BUF, 0x20);
		Screen scr(c, lin);
		uint16_t si = CURSOR_BUF;
		for (int row = 0; row < 0x20; row++)
			scr.row(0x20, 0x260, [&]() { return buf(si); });
	} else if (oldY != y || oldX != x) {
		int32_t minX = std::min<int32_t>((int16_t)x, (int16_t)oldX), minY = std::min<int32_t>((int16_t)y, (int16_t)oldY);
		uint32_t lin = (uint32_t)(minY * 640 + minX);
		uint16_t dX = (int32_t)(int16_t)x != minX ? (uint16_t)(x - oldX) : 0;
		uint16_t dY = (int32_t)(int16_t)y != minY ? (uint16_t)(y - oldY) : 0;
		uint8_t rows = (uint8_t)(std::abs((int16_t)(oldY - y)) + 0x20);
		uint16_t bw = (uint16_t)(std::abs((int16_t)(oldX - x)) + 0x20);
		BackReader back(c, lin);
		uint16_t di = CURSOR_BUF;
		uint8_t r = rows;
		do {
			for (int i = 0; i < (uint8_t)bw; i++)
				m.write8(ds + di++, back.get());
			back.nextLine((uint16_t)(640 - bw));
		} while (--r);
		cursorOntoBuffer(c, (uint16_t)(CURSOR_BUF + dX + (uint16_t)(bw * dY)), bw);
		uint32_t lin2 = (uint32_t)std::min(y, oldY) * 640 + std::min(x, oldX);
		c.s16(g_vramBank, (uint16_t)((lin2 / 0xFA00) << 2));
		Screen scr(c, lin2);
		uint16_t si = CURSOR_BUF;
		r = rows;
		do
			scr.row((uint8_t)bw, (uint16_t)(640 - bw), [&]() { return buf(si); });
		while (--r);
	} else {
		Screen scr(c, (uint32_t)y * 640 + x);
		Ptr spr = c.gp(g_cursorSprite);
		uint32_t sBase = m.selBase(spr.sel);
		uint16_t si = spr.off;
		for (int row = 0; row < 0x20; row++) {
			uint16_t cx = 0x20;
			do {
				uint8_t b = m.read8(sBase + si);
				if (b == 0) {
					uint16_t n = m.read8(sBase + si + 1u);
					si += 2;
					scr.skip(n);
					cx = (uint16_t)(cx - n);
				} else {
					m.write8(scr.base + scr.di, b);
					si++;
					scr.skip(1);
					cx--;
				}
			} while (cx);
			scr.skip(0x260);
		}
	}
	c.s16(g_cursorY, y);
	c.s16(g_cursorX, x);
	c.s8(g_cursorDrawing, 0);
}

// procedure MenuDrawObjectSprite(var obj; screen: Boolean)   (6:0EA9)
// Frame 1 of a menu object (RLE, 0 + n skips n) at its position, into the
// back buffer or (screen) straight into the VESA window (one bank: no
// switching). In the back buffer, the band change also reloads the source
// segment with DS (a bug of the original: the rest is read from DGROUP).
void MenuDrawObjectSprite(Ctx &c) {
	Machine &m = c.m;
	Ptr o = c.argP(8);
	Ptr frame = c.rp(o, 0x10);
	uint32_t pos = c.rd(o, obj::POS);
	uint16_t width = c.rw(o, obj::WIDTH), lineSkip = (uint16_t)(640 - width);
	uint8_t rows = c.rb(o, obj::HEIGHT);
	uint32_t sBase = m.selBase(frame.sel), dBase;
	uint16_t si = frame.off, di, band = 0;
	bool screen = c.argB(6) != 0;
	if (screen) {
		c.s16(g_winM1, c.g16(g_vesaWinSizeM1));
		uint16_t gran = (uint16_t)(c.g16(g_winM1) + 1), bank, off;
		if (!gran) {
			bank = (uint16_t)(pos >> 16);
			off = (uint16_t)pos;
		} else {
			bank = (uint16_t)(pos / gran);
			off = (uint16_t)(pos % gran);
		}
		vesaBankInt(c, bank);
		Ptr win = c.gp(g_window);
		dBase = m.selBase(win.sel);
		di = (uint16_t)(win.off + off);
	} else {
		band = (uint16_t)((pos / 0xFA00) << 2);
		Ptr p = c.gp((uint16_t)(g_backBands + band));
		dBase = m.selBase(p.sel);
		di = (uint16_t)(p.off + pos % 0xFA00);
	}
	do {
		uint16_t cx = width;
		do {
			uint8_t b = m.read8(sBase + si);
			if (b == 0) {
				uint16_t n = (uint8_t)(m.read8(sBase + si + 1u) - 1);
				si += 2;
				di = (uint16_t)(di + n + 1);
				cx = (uint16_t)(cx - n - 1);
			} else {
				m.write8(dBase + di++, b);
				si++;
				cx--;
			}
		} while (cx);
		di = (uint16_t)(di + lineSkip);
		if (!screen && di > 0xF9FF) {
			band += 4;
			dBase = m.selBase(c.g16((uint16_t)(g_backBands + band + 2)));
			di = (uint16_t)(di - 0xFA00);
			sBase = m.selBase(c.ds(0).sel);
		}
	} while (--rows);
}

// ---- palette files ----------------------------------------------------------
// A palette resource: a longint size, 0x300 bytes of RGB (size - 0x100), then
// the 256-byte remap table (into g_remap). The file is <name>.<nnn> with
// nnn = res div 10000000 (three digits) at offset res mod 10000000.
// Frame (0x69A bytes, as in the original): -0x100 the name, -0x180 the file,
// -0x182 the colour counter, -0x496 the RGB bytes, -0x49A the size,
// -0x59A the number string, -0x69A the path. Returns bp.
uint16_t paletteFileRead(Ctx &c, Regs &r, uint16_t blank, uint16_t dot) {
	constexpr int SEG = 5;
	uint16_t bp = c.frame(0x69A).off;
	Ptr name = c.ss((uint16_t)(bp - 0x100)), file = c.ss((uint16_t)(bp - 0x180)), size = c.ss((uint16_t)(bp - 0x49A));
	Ptr rgb = c.ss((uint16_t)(bp - 0x496)), num = c.ss((uint16_t)(bp - 0x59A)), path = c.ss((uint16_t)(bp - 0x69A));
	auto str = [&](uint16_t off) { return P(c.m.segSel[SEG], off); };
	uint32_t res = c.argD(6);
	Ptr src = P(c.argW(12), c.argW(10));
	auto divMod = [&]() { // SYS_LongDivMod by 10000000
		r.ax = (uint16_t)res;
		r.dx = (uint16_t)(res >> 16);
		r.cx = 0x9680;
		r.bx = 0x98;
	};
	r.es = c.cpu.s[S_SS].sel;
	uint8_t n = c.rb(src);
	r.ax = (uint16_t)((r.ax & 0xFF00) | n);
	for (int i = 0; i <= n; i++) // the name (a string[255]) into the frame
		c.wb(name, i, c.rb(src, i));
	r.si = (uint16_t)(c.argW(10) + n + 1);
	r.di = (uint16_t)(bp - 0x100 + n + 1);
	r.cx = 0;
	// num := Str(res div 10000000 : 3) with the blanks as '0'
	divMod();
	c.callRegs(25, 0x0CDD, true, r); // SYS_LongDivMod
	c.callFar(25, 0x1B6C, Args().w(r.dx).w(r.ax).w(3).p(num).w(0xFF)); // SYS_StrLong
	for (;;) {
		r.ax = (uint16_t)c.callFar(25, 0x0E60, Args().p(str(blank)).p(num)); // SYS_Pos(' ', num)
		if ((int16_t)r.ax <= 0)
			break;
		r.ax = (uint16_t)c.callFar(25, 0x0E60, Args().p(str(blank)).p(num));
		c.wb(num, r.ax, '0');
	}
	c.callFar(25, 0x0DB5, Args().p(path).p(name)); // SYS_StrLoad
	c.callFar(25, 0x0E34, Args().p(path).p(str(dot))); // + '.'
	c.callFar(25, 0x0E34, Args().p(path).p(num));
	c.callFar(25, 0x0DCF, Args().p(path).p(num).w(0xFF)); // SYS_StrStore: num := path
	c.callFar(25, 0x0ACA, Args().p(file).p(num)); // SYS_Assign
	r.bx = (uint16_t)c.cpu.r[R_BX];
	r.si = (uint16_t)c.cpu.r[R_SI];
	r.di = (uint16_t)(bp - 0x180);
	c.callRegs(25, 0x0B05, true, r, Args().p(file).w(1)); // SYS_Reset(file, 1)
	r.di = (uint16_t)(bp - 0x180);
	divMod();
	c.callRegs(25, 0x0CDD, true, r, Args().p(file)); // SYS_LongDivMod
	c.callFar(25, 0x0C58, Args().p(file).w(r.bx).w(r.cx)); // SYS_Seek(file, the offset)
	c.callFar(25, 0x0BF0, Args().p(file).p(size).w(4).w(0).w(0)); // SYS_BlockRead
	c.callFar(25, 0x0BF0, Args().p(file).p(rgb).w(c.rw(size) - 0x100).w(0).w(0));
	c.callFar(25, 0x0BF0, Args().p(file).p(c.ds(g_remap)).w(0x100).w(0).w(0));
	c.callFar(25, 0x0B86, Args().p(file)); // SYS_Close
	return bp;
}

// colours from..255 of g_palette from the file's RGB bytes (the counter
// in the frame)
void paletteFromFile(Ctx &c, uint16_t bp, uint16_t from) {
	Ptr i = c.ss((uint16_t)(bp - 0x182));
	for (c.ww(i, 0, from);; c.ww(i, 0, (uint16_t)(c.rw(i) + 1))) {
		uint16_t k = (uint16_t)(c.rw(i) * 3);
		for (int j = 0; j < 3; j++)
			c.s8((uint16_t)(g_palette + k + j), c.rb(c.ss((uint16_t)(bp + k + j)), -0x496));
		if (c.rw(i) == 0xFF)
			break;
	}
}

} // namespace

// the game's own colours 0..63 (the interface), in percent (also used by
// the launcher)
extern const uint8_t INTERFACE_COLOURS[0xC0] = {
    0, 0, 0, 17, 36, 14, 23, 47, 16, 34, 58, 14, 48, 70, 13, 70, 83, 8, 39, 17, 17, 45, 22, 20,
    52, 28, 27, 58, 34, 31, 64, 41, 38, 70, 48, 44, 77, 56, 50, 83, 64, 58, 89, 72, 66, 95, 81, 73,
    100, 88, 0, 95, 64, 5, 92, 45, 8, 89, 28, 11, 80, 14, 14, 69, 11, 20, 59, 9, 25, 50, 8, 28,
    8, 8, 11, 17, 17, 22, 27, 27, 34, 38, 38, 45, 50, 50, 58, 63, 63, 69, 77, 77, 81, 91, 91, 94,
    36, 8, 17, 42, 13, 20, 50, 17, 27, 56, 23, 31, 64, 31, 38, 70, 41, 45, 78, 50, 53, 17, 19, 23,
    23, 25, 31, 30, 33, 41, 36, 41, 48, 42, 48, 58, 50, 56, 67, 56, 64, 75, 63, 72, 84, 70, 81, 94,
    13, 27, 13, 17, 34, 19, 22, 44, 27, 27, 52, 36, 31, 61, 47, 36, 69, 58, 42, 78, 70, 31, 19, 38,
    38, 25, 52, 41, 33, 63, 42, 41, 72, 47, 52, 81, 55, 67, 91, 63, 84, 100, 0, 0, 0, 100, 100, 100,
};

namespace {

// procedure LoadPalette(name: string; res: Longint)   (5:2ED0)
// A room's palette: colours 64..255 from the file, 0..63 the interface
// colours (percent * 63 / 100).
// Exit: CX = 100, ES = SS.
void LoadPalette(Ctx &c) {
	Regs r = c.entryRegs();
	uint16_t bp = paletteFileRead(c, r, 0x2ECC, 0x2ECE);
	paletteFromFile(c, bp, 0x40);
	for (int k = 0; k < 0xC0; k++)
		c.s8((uint16_t)(g_palette + k), INTERFACE_COLOURS[k]);
	Ptr i = c.ss((uint16_t)(bp - 0x182));
	for (c.ww(i, 0, 0);; c.ww(i, 0, (uint16_t)(c.rw(i) + 1))) {
		uint16_t k = (uint16_t)(c.rw(i) * 3);
		for (int j = 0; j < 3; j++)
			c.s8((uint16_t)(g_palette + k + j), (uint8_t)(c.g8((uint16_t)(g_palette + k + j)) * 63 / 100));
		if (c.rw(i) == 0x3F)
			break;
	}
	c.cpu.set16(R_CX, 100);
	c.cpu.loadSeg(S_ES, r.es);
}

// procedure LoadFullscreenImage(name: string; res: Longint)   (5:34CD)
// The palette (all 256 colours) and remap table of a full-screen picture.
// Exit: CX as SYS_Close leaves it, ES = SS.
void LoadFullscreenImage(Ctx &c) {
	Regs r = c.entryRegs();
	uint16_t bp = paletteFileRead(c, r, 0x34C9, 0x34CB);
	uint16_t cx = (uint16_t)c.cpu.r[R_CX];
	paletteFromFile(c, bp, 0);
	c.cpu.set16(R_CX, cx);
	c.cpu.loadSeg(S_ES, r.es);
}

// procedure ClearVgaMemory   (5:367E)
// all planes enabled, the first 0x3E80 bytes of the window zeroed
void ClearVgaMemory(Ctx &c) {
	c.out8(0x3C4, 2); // the map mask: all four planes
	c.out8(0x3C5, 0xF);
	Ptr vga = P(c.g16(g_windowSel), 0);
	for (int i = 0; i < 0x3E80; i++)
		c.wb(vga, i, 0);
}

// procedure SetBlackPalette   (5:36FB)
// Exit: AX from SetDacPalette.
void SetBlackPalette(Ctx &c) {
	for (int k = 0; k < 0x300; k++)
		c.s8((uint16_t)(g_fadePal + k), 0);
	c.cpu.set16(R_AX, (uint16_t)c.callFar(5, 0x36A9, Args().p(c.ds(g_fadePal)))); // SetDacPalette
}

// procedure FadeTo(pal: TPalette; step, vsyncs, colour: Byte)   (5:393E)
// The current palette set again with colour `colour` faded in from black;
// the palette argument is copied but unused.
// Exit: ES as at entry.
void FadeTo(Ctx &c) {
	uint8_t step = c.argB(10), vsyncs = c.argB(8), colour = c.argB(6);
	uint16_t es = c.cpu.s[S_ES].sel;
	c.callFar(25, 0x0C88, Args().p(c.ds(g_palette)).p(c.ds(g_fadePal)).w(0x300)); // SYS_Move
	uint8_t level = 0;
	for (bool more = true; more;) {
		if (level + step >= 63) {
			more = false;
			level = 63;
		} else {
			level = (uint8_t)(level + step);
		}
		for (int j = 0; j < 3; j++) {
			uint16_t k = (uint16_t)(colour * 3 + j);
			c.s8((uint16_t)(g_fadePal + k), (uint8_t)(c.g8((uint16_t)(g_palette + k)) * level / 63));
		}
		noteFade(c, level, colour);
		c.callFar(5, 0x36A9, Args().p(c.ds(g_fadePal))); // SetDacPalette
		for (int i = 1; i <= vsyncs; i++)
			c.callFar(5, 0x369B); // WaitVSync
	}
	c.s8(g_fadedOut, 0);
	c.cpu.loadSeg(S_ES, es);
}

// procedure LoadMask(res: Longint)   (5:20CE)
// The room's walk/depth mask: the packed resource (HW.<nnn> at the offset,
// a longint size first) is read into a 0xFA00 buffer and unpacked into the
// four mask bands (g_maskBands, 0xFA00 bytes each). A code byte above 0x80
// repeats the next byte 256 - code times, else the next `code` bytes are
// copied. Kept from the original: the input index starts over at 0 when it
// reaches 0xFA00; a copy reaching the band's end goes byte by byte and
// changes the band only after a byte at 0xFA00 itself (pos > 0xFA00); a
// run reaching the end fills the band and goes on in the next.
// The SYS_* locals are in the frame (0x2AA bytes) as in the original
// (LoadMaskNextBand and LoadMaskWrapInput, its frame-sharing subroutines,
// are only called from here).
// Exit: AX, CX, DI from MemFree; ES the band of the last run, else as at
// entry.
void LoadMask(Ctx &c) {
	constexpr int SEG = 5;
	constexpr uint16_t BAND = 0xFA00;
	Regs r = c.entryRegs();
	uint16_t bp = c.frame(0x2AA).off;
	Ptr file = c.ss((uint16_t)(bp - 0x80)), size = c.ss((uint16_t)(bp - 0x84));
	Ptr num = c.ss((uint16_t)(bp - 0x19E)), path = c.ss((uint16_t)(bp - 0x2AA));
	auto str = [&](uint16_t off) { return P(c.m.segSel[SEG], off); };
	uint32_t res = c.argD(6);
	auto divMod = [&]() { // SYS_LongDivMod by 10000000
		r.ax = (uint16_t)res;
		r.dx = (uint16_t)(res >> 16);
		r.cx = 0x9680;
		r.bx = 0x98;
	};
	c.s32(g_roomMaskRes, res);
	// num := Str(res div 10000000 : 3) with the blanks as '0'
	divMod();
	c.callRegs(25, 0x0CDD, true, r); // SYS_LongDivMod
	c.callFar(25, 0x1B6C, Args().w(r.dx).w(r.ax).w(3).p(num).w(0xFF)); // SYS_StrLong
	for (;;) {
		r.ax = (uint16_t)c.callFar(25, 0x0E60, Args().p(str(0x20C8)).p(num)); // SYS_Pos(' ', num)
		if ((int16_t)r.ax <= 0)
			break;
		r.ax = (uint16_t)c.callFar(25, 0x0E60, Args().p(str(0x20C8)).p(num));
		c.wb(num, r.ax, '0');
	}
	c.callFar(25, 0x0DB5, Args().p(path).p(str(0x20CA))); // SYS_StrLoad 'HW.'
	c.callFar(25, 0x0E34, Args().p(path).p(num));
	c.callFar(25, 0x0DCF, Args().p(path).p(num).w(0xFF)); // SYS_StrStore: num := path
	c.callFar(25, 0x0ACA, Args().p(file).p(num)); // SYS_Assign
	r.bx = (uint16_t)c.cpu.r[R_BX];
	r.si = (uint16_t)c.cpu.r[R_SI];
	r.di = (uint16_t)(bp - 0x80);
	c.callRegs(25, 0x0B05, true, r, Args().p(file).w(1)); // SYS_Reset(file, 1)
	r.di = (uint16_t)(bp - 0x80);
	divMod();
	c.callRegs(25, 0x0CDD, true, r, Args().p(file)); // SYS_LongDivMod
	c.callFar(25, 0x0C58, Args().p(file).w(r.bx).w(r.cx)); // SYS_Seek(file, the offset)
	c.callFar(25, 0x0BF0, Args().p(file).p(size).w(4).w(0).w(0)); // SYS_BlockRead: the size
	c.ww(c.ss(bp), -0x9E, (uint16_t)(0xFFFF / c.g16(g_vesaWinSizeM1))); // (unused)
	uint32_t mem = c.callFar(9, 0x3E99, Args().w(c.g8(g_allocFlag)).d(BAND)); // MemAlloc
	Ptr packed = P((uint16_t)(mem >> 16), (uint16_t)mem);
	c.callFar(25, 0x0BF0, Args().p(file).p(packed).w(c.rw(size)).w(0).w(0)); // SYS_BlockRead

	uint8_t band = 1;
	uint16_t in = 0, pos = 0;
	auto bandSeg = [&]() { return c.g16((uint16_t)(g_maskBands + band * 4 - 2)); };
	auto bandOff = [&]() { return c.g16((uint16_t)(g_maskBands + band * 4 - 4)); };
	auto nextIn = [&]() {
		if (++in >= BAND)
			in = 0;
	};
	auto nextBand = [&]() {
		band++;
		pos = 0;
	};
	auto fill = [&](uint16_t n, uint8_t v) { // rep stos at the band's pos
		r.es = bandSeg();
		uint16_t di = (uint16_t)(bandOff() + pos);
		for (uint16_t k = 0; k < n; k++)
			c.wb(P(r.es, (uint16_t)(di + k)), 0, v);
	};
	auto copyBytes = [&](uint8_t n) {
		for (int k = 1; k <= n; k++) {
			c.wb(P(bandSeg(), (uint16_t)(bandOff() + pos)), 0, c.rb(packed, in));
			nextIn();
			pos++;
			if (pos > BAND)
				nextBand();
		}
	};
	do {
		uint8_t code = c.rb(packed, in);
		if (code > 0x80) { // a run
			nextIn();
			uint8_t v = c.rb(packed, in);
			uint8_t n = (uint8_t)(0x100 - code);
			if ((uint16_t)(n + pos) >= BAND) { // to the band's end, the rest in the next
				uint16_t first = (uint16_t)(BAND - pos);
				fill(first, v);
				nextBand();
				if (band < 5) {
					uint16_t rest = (uint16_t)(n - first);
					fill(rest, v);
					pos = rest;
				}
			} else {
				fill(n, v);
				pos = (uint16_t)(pos + n);
			}
			nextIn();
		} else { // a copy
			nextIn();
			if ((uint16_t)(code + in) >= BAND || (uint16_t)(code + pos) >= BAND) {
				copyBytes(code);
			} else {
				c.callFar(9, 0x3E5E, Args().w(packed.sel).w((uint16_t)(packed.off + in)).w(bandSeg())
				                         .w((uint16_t)(bandOff() + pos)).w(code)); // MemCopyToVram
				pos = (uint16_t)(pos + code);
				if (pos > BAND)
					nextBand();
				in = (uint16_t)(in + code);
				if (in >= BAND)
					in = 0;
			}
		}
	} while (band < 5);
	c.callFar(25, 0x0B86, Args().p(file)); // SYS_Close
	c.callFar(9, 0x3EF6, Args().d(mem)); // MemFree
	c.cpu.loadSeg(S_ES, r.es);
}

// procedure CrtcSet400Lines   (5:2DD7)
// VESA 640x480 (mode 101h) programmed to 400 lines: a synchronous reset
// around the clock/sync polarity (Misc Output, 3C2h), CRTC protection off,
// then the vertical timings.
void CrtcSet400Lines(Ctx &c) {
	auto seq = [&](uint8_t i, uint8_t v) {
		c.out8(0x3C4, i);
		c.out8(0x3C5, v);
	};
	auto crtc = [&](uint8_t i, uint8_t v) {
		c.out8(0x3D4, i);
		c.out8(0x3D5, v);
	};
	seq(0, 1); // synchronous reset
	c.out8(0x3C2, (uint8_t)((c.in8(0x3CC) & 0x7F) | 0x40));
	seq(0, 3);
	c.out8(0x3D4, 0x11); // the write protection off
	c.out8(0x3D5, (uint8_t)(c.in8(0x3D5) & 0x7F));
	crtc(6, 0xBF);    // vertical total
	crtc(7, 0x1F);    // overflow
	crtc(0x10, 0x9C); // vertical retrace start
	crtc(0x11, 0xE);  // retrace end
	crtc(0x12, 0x8F); // display end
	crtc(0x15, 0x96); // blank start
	crtc(0x16, 0xB9); // blank end
}

// procedure SetVideoMode(vesa: Boolean)   (5:2E67)
// VGA mode 13h (320x200), or VESA 640x400 (mode 100h); without it 640x480 (101h)
// cut to 400 lines. The Registers record (Intr) is in the frame as in the
// original.
void SetVideoMode(Ctx &c) {
	Regs r = c.entryRegs();
	uint16_t bp = c.frame(0x14).off;
	Ptr regs = c.ss((uint16_t)(bp - 0x14)); // AL, AH, BX
	auto intr = [&]() {
		r.di = (uint16_t)(bp - 0x14);
		c.callRegs(9, 0x3F7C, true, r, Args().w(0x10).p(regs)); // Intr($10, regs)
	};
	auto vesaMode = [&](uint16_t mode) {
		c.wb(regs, 1, 0x4F);
		c.wb(regs, 0, 2);
		c.ww(regs, 2, mode);
		intr();
	};
	if (!c.argB(6)) {
		c.wb(regs, 1, 0);
		c.wb(regs, 0, 0x13);
		intr();
	} else {
		vesaMode(0x100);
		if (c.rb(regs, 0) != 0x4F || c.rb(regs, 1)) { // not supported
			vesaMode(0x101);
			c.callNear(5, 0x2DD7); // CrtcSet400Lines
		}
	}
}

// Not rewritten (only called from originals of native procedures):
// LoadBgNextBank and LoadBgNextBuffer (5:1A95, 5:1AC7; LoadBackground),
// LongMin (5:26AD; DrawCursor), NextBandSegment (5:25F2; DrawCursor and
// CursorBankOffset).

Register reg({
	{"LoadMask", 5, 0x20CE, 4, FAR, LoadMask},
	{"CursorBankOffset", 5, 0x2CD6, 0, FAR, CursorBankOffset},
	{"CrtcSet400Lines", 5, 0x2DD7, 0, NEAR, CrtcSet400Lines},
	{"SetVideoMode", 5, 0x2E67, 2, FAR, SetVideoMode},
	{"LoadPalette", 5, 0x2ED0, 8, FAR, LoadPalette},
	{"LoadFullscreenImage", 5, 0x34CD, 8, FAR, LoadFullscreenImage},
	{"ClearVgaMemory", 5, 0x367E, 0, FAR, ClearVgaMemory},
	{"SetBlackPalette", 5, 0x36FB, 0, FAR, SetBlackPalette},
	{"FadeTo", 5, 0x393E, 10, FAR, FadeTo},
	{"VesaNextBank", 5, 0x260D, 0, NEAR, VesaNextBank},
	{"DrawCursor", 5, 0x26E7, 0, FAR, DrawCursor},
	{"MenuDrawObjectSprite", 6, 0x0EA9, 8, NEAR, MenuDrawObjectSprite},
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

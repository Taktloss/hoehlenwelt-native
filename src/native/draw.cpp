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
#include <functional>

#include "game.h"
#include "globals.h"
#include "../hires.h"
#include "native.h"

namespace native {

// The mouse cursor laid into the back buffer for a moment, so that what
// `present` copies to the screen shows it: the back buffer under it (width x
// height of the cursor) saved to buf, the cursor sprite (RLE, 0 + n skips n)
// drawn over it, present(), the saved block put back. g_vramBank tracks the
// band (NextBackBand*). Exit: AX the width, CX 0, ES the last band.
void cursorOverBackBuffer(Ctx &c, Ptr buf, const std::function<void()> &present) {
	Machine &m = c.m;
	uint32_t pos = (uint32_t)c.g16(g_cursorY) * 640 + c.g16(g_cursorX);
	uint16_t width = c.g16(g_cursorWidth), lineSkip = (uint16_t)(640 - width);
	uint8_t height = c.g8(g_cursorHeight);
	uint32_t base = 0;
	uint16_t sel = 0;
	auto start = [&]() {
		c.s16(g_vramBank, (uint16_t)((pos / 64000) << 2));
		Ptr p = c.gp((uint16_t)(g_backBands + c.g16(g_vramBank)));
		sel = p.sel;
		base = m.selBase(p.sel);
		return (uint16_t)(p.off + pos % 64000);
	};
	auto nextBand = [&](uint16_t &off) {
		if (off <= 0xF9FF)
			return;
		c.s16(g_vramBank, (uint16_t)(c.g16(g_vramBank) + 4));
		sel = c.g16((uint16_t)(g_backBands + 2 + c.g16(g_vramBank)));
		base = m.selBase(sel);
		off = (uint16_t)(off - 64000);
	};
	uint32_t bufBase = m.selBase(buf.sel);
	auto copyRows = [&](bool save) { // back buffer <-> buf
		uint16_t off = start(), bi = buf.off;
		uint8_t rows = height;
		do {
			for (uint16_t i = 0; i < (uint8_t)width; i++, off++, bi++) {
				if (save)
					m.write8(bufBase + bi, m.read8(base + off));
				else
					m.write8(base + off, m.read8(bufBase + bi));
			}
			off = (uint16_t)(off + lineSkip);
			nextBand(off);
		} while (--rows != 0);
	};
	copyRows(true);
	{
		Ptr spr = c.gp(g_cursorSprite);
		uint32_t sBase = m.selBase(spr.sel);
		uint16_t si = spr.off, di = start();
		uint8_t rows = height;
		do {
			uint16_t cx = (uint8_t)width;
			do {
				uint8_t b = m.read8(sBase + si);
				if (b == 0) {
					uint16_t n = m.read8(sBase + si + 1u);
					si += 2;
					di = (uint16_t)(di + n);
					cx = (uint16_t)(cx - n);
				} else {
					m.write8(base + di, b);
					si++;
					di++;
					cx--;
				}
			} while (cx != 0);
			di = (uint16_t)(di + lineSkip);
			nextBand(di);
		} while (--rows != 0);
	}
	present();
	copyRows(false);
	c.cpu.set16(R_AX, width);
	c.cpu.set16(R_CX, 0);
	c.cpu.loadSeg(S_ES, sel);
}

namespace {

constexpr uint16_t BAND_SIZE = 64000;

void memMove(Ctx &c, Ptr src, Ptr dst, uint16_t n) { c.callFar(9, 0x3F19, Args().p(src).p(dst).w(n)); }

struct ObjView {
	uint32_t pos, origin, scale;
	Ptr frame;
	uint8_t depth, height, masked;
	uint16_t width;
};

ObjView readObject(Ctx &c, Ptr o) {
	ObjView v;
	v.pos = c.rd(o, obj::POS);
	v.origin = c.rd(o, obj::ORIGIN);
	v.scale = c.rd(o, obj::CLIP_LEFT);
	v.frame = c.rp(o, 0x00C + c.rb(o, obj::FRAME) * 4);
	v.depth = c.rb(o, obj::DEPTH);
	v.width = c.rw(o, obj::WIDTH);
	v.height = c.rb(o, obj::HEIGHT);
	v.masked = c.rb(o, obj::MASKED);
	return v;
}

// an object record's identity for hires.h
uint32_t objKey(Ctx &c, Ptr o) { return c.m.selBase(o.sel) + o.off; }

// The run-length skips are read with lodsw. At SI = 0xFFFF its high byte
// comes from the next linear address (no 16-bit wrap).

// True if a skip in the RLE stream of a masked sprite is longer than the rest
// of its line. The pixel counter then wraps and the original's loop runs on
// through the whole segment, scribbling over the back buffer (a bug of the
// game: text sprites are drawn through an already freed selector, which
// reads from linear address 0).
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

// VesaSetBankAX   (24:005F): VESA function 4F05, window A to `bank`
void vesaSetBank(Ctx &c, uint16_t bank) {
	Regs r = c.entryRegs();
	r.ax = 0x4F05;
	r.bx = 0;
	r.dx = bank;
	c.intRegs(0x10, r);
}

// procedure DrawObjectToScreen(var obj)   (24:16D0)
// Copies the current frame opaquely straight into the VESA window at the
// object's position (no origin, no mask). A line crossing the window's end
// is split; the bank then advances by 64K / window granularity. (The first
// bank comes from position / (granularity + 1), the advancing one starts at
// position / window size: both agree for the usual 64K windows.)
void DrawObjectToScreen(Ctx &c) {
	ObjView o = readObject(c, c.argP(6));
	Machine &m = c.m;
	uint32_t winSize = c.g32(g_winSize32M1) + 1;
	uint16_t bank = (uint16_t)((int32_t)o.pos / (int32_t)winSize);
	uint16_t step = (uint16_t)(0xFFFF / c.g16(g_vesaWinSizeM1));
	c.s16(g_winM1, c.g16(g_vesaWinSizeM1));
	uint16_t gran = (uint16_t)(c.g16(g_winM1) + 1), first, off;
	if (!gran) { // 64K: the high word is the bank
		first = (uint16_t)(o.pos >> 16);
		off = (uint16_t)o.pos;
	} else {
		first = (uint16_t)(o.pos / gran);
		off = (uint16_t)(o.pos % gran);
	}
	vesaSetBank(c, first);
	Ptr win = c.gp(g_window);
	uint32_t dstBase = m.selBase(win.sel), srcBase = m.selBase(o.frame.sel);
	uint16_t di = (uint16_t)(win.off + off), si = o.frame.off;
	uint16_t lineSkip = (uint16_t)(640 - o.width);
	auto copy = [&](uint16_t n) {
		for (; n; n--)
			m.write8(dstBase + di++, m.read8(srcBase + si++));
	};
	auto nextBank = [&]() {
		bank = (uint16_t)(bank + step);
		vesaSetBank(c, bank);
	};
	uint8_t rows = o.height;
	do {
		uint16_t rest = (uint16_t)(di + o.width); // past the window's end
		if ((uint32_t)di + o.width > 0xFFFF) {
			copy((uint16_t)(o.width - rest));
			nextBank();
			copy(rest);
		} else
			copy(o.width);
		bool carry = (uint32_t)di + lineSkip > 0xFFFF;
		di = (uint16_t)(di + lineSkip);
		if (carry)
			nextBank();
	} while (--rows != 0);
	c.cpu.set16(R_CX, 0);
	c.cpu.loadSeg(S_ES, win.sel);
}

// procedure DrawUiSprite(var obj; mode: Byte)   (24:3B16)
// Redraws a UI object under the mouse cursor: its background back (and,
// with mode 3, the object), then cursorOverBackBuffer with PresentObjectRect
// (the frame's buffer at -0x170E).
void DrawUiSprite(Ctx &c) {
	uint16_t bp = c.frame(0x170E).off;
	Ptr copy = c.ss((uint16_t)(bp - 0x378));
	for (uint16_t i = 0; i < obj::SIZE; i++) // the record is a value parameter
		c.wb(copy, i, c.rb(c.argP(8), i));
	c.s8(g_cursorVisible, 0);
	c.callFar(24, 0x2639, Args().p(copy)); // RestoreObjectBackground
	if (c.argB(6) == 3)
		c.callFar(24, 0x17EA, Args().p(copy)); // DrawObject
	cursorOverBackBuffer(c, c.ss((uint16_t)(bp - 0x170E)),
	                     [&]() { c.callFar(24, 0x041E, Args().p(copy)); }); // PresentObjectRect
	c.s8(g_cursorVisible, 1);
}

// procedure StatusLineShadeBackground   (24:369A)
// Before the status line text is drawn: saves the bottom 21 lines of the
// back buffer and the background, darkens the box (5, 379)-(635, 396) in
// both through the remap table and copies the back buffer's bottom to the
// screen.
void StatusLineShadeBackground(Ctx &c) {
	Machine &m = c.m;
	const uint16_t x1 = 5, x2 = 0x27B, y1 = 0x17B, y2 = 0x18C;
	uint32_t pos = (uint32_t)y1 * 640 + x1;
	uint16_t band = (uint16_t)((pos / BAND_SIZE) << 2), off = (uint16_t)(pos % BAND_SIZE);
	uint16_t width = x2 - x1;
	auto bottom = [&](uint16_t bands) { // the last 21 lines of band 3
		Ptr p = c.gp((uint16_t)(bands + 0xC));
		p.off = (uint16_t)(p.off - 0x3A80);
		return p;
	};
	memMove(c, bottom(g_backBands), c.gp(g_statusBackSave), 0x3480);
	memMove(c, bottom(g_bgBands), c.gp(g_statusBgSave), 0x3480);
	uint32_t remap = m.selBase(c.ds(0).sel) + g_remap;
	for (uint16_t bands : {g_bgBands, g_backBands}) {
		Ptr p = c.gp((uint16_t)(bands + band));
		uint32_t base = m.selBase(p.sel);
		uint16_t di = (uint16_t)(p.off + off);
		for (uint8_t rows = (uint8_t)(y2 - y1); rows; rows--) {
			for (uint16_t i = 0; i < width; i++, di++)
				m.write8(base + di, m.read8(remap + m.read8(base + di)));
			di = (uint16_t)(di + 640 - width);
		}
	}
	int32_t win = (int32_t)(c.g32(g_winSize32M1) + 1);
	c.callFar(5, 0x1A82, Args().w((uint16_t)(0x3B380 / win)).w(c.g16(g_vesaWriteWin))); // VesaSetBank
	memMove(c, bottom(g_backBands), Ptr{(uint16_t)(0x3B380 % win), c.g16(g_windowSel)}, 0x3480);
	c.s8(g_statusDrawn, 1);
}

// minimum of two longints, ignoring zero values   (MinNonZero, 24:0070)
int32_t minNonZero(int32_t a, int32_t b) {
	if (a == 0)
		return b;
	if (b == 0)
		return a;
	return a < b ? a : b;
}

// procedure BlitSpriteMasked(var obj)   (24:0F8F)
// DrawObject for objects cut at a screen edge (clip words non-zero): the
// masked RLE sprite with a column counter per line. Cut at the right (a
// clip over 100; MinNonZero of both, nothing if past 639): pixels from
// column 640 on are left out. Cut at the left (a negative clip): the counter
// starts at the left clip + 500 and pixels below 500 are left out. If
// neither applies, mode and counters are the original's uninitialised
// locals (read from the same frame).
// DrawObjectShadedClipped (24:11DF): the pixels through the shadow table, a
// mask value over 0x3F counting 0x40 less; drawn pixels are not counted
// (a bug: they can spill past the cut).
void blitClipped(Ctx &c, bool shaded) {
	uint16_t bp = c.frame(0x392).off;
	Ptr objPtr = c.argP(4);
	if (hires::enabled)
		hires::forget(objKey(c, objPtr));
	ObjView o = readObject(c, objPtr);
	uint16_t leftMode = c.rw(c.ss(bp), -0x38C), counter = c.rw(c.ss(bp), -0x38E);
	uint16_t lineStart = c.rw(c.ss(bp), -0x392);
	int32_t rel = (int32_t)(o.pos - o.origin);
	uint16_t bandOff = (uint16_t)(rel % BAND_SIZE), col0 = (uint16_t)(bandOff % 640);
	c.s16(g_vramBank, (uint16_t)((uint32_t)(rel / BAND_SIZE) << 2));
	int16_t l = (int16_t)c.rw(objPtr, obj::CLIP_LEFT), rt = (int16_t)c.rw(objPtr, obj::CLIP_LEFT + 2);
	int16_t off = 0;
	if (l < 0 || rt < 0) {
		off = l;
		counter = lineStart = (uint16_t)(l + 500);
		leftMode = 1;
	}
	if (l > 100 || rt > 100) {
		off = (int16_t)minNonZero(l, rt);
		lineStart = col0;
		if (off > 0x27F)
			return;
		leftMode = 0;
	}
	if ((int32_t)off + o.width <= 0)
		return;
	uint16_t cnt = leftMode ? counter : col0;
	uint32_t shadow = c.m.selBase(c.ds(0).sel) + g_shadow;
	auto visible = [&](uint8_t d) {
		d &= 0x7F;
		if (shaded && d > 0x3F)
			d -= 0x40;
		return d >= o.depth;
	};

	Machine &m = c.m;
	uint16_t band = c.g16(g_vramBank);
	Ptr dstP = c.gp((uint16_t)(g_backBands + band));
	uint32_t dBase = m.selBase(dstP.sel), srcBase = m.selBase(o.frame.sel);
	uint32_t mBase = m.selBase(c.g16((uint16_t)(g_maskBands + band + 2)));
	uint16_t di = (uint16_t)(dstP.off + bandOff), si = o.frame.off;
	auto bankCheck = [&]() { // VramNextBank (24:003A)
		if (di <= 0xF9FF)
			return;
		di = (uint16_t)(di - BAND_SIZE);
		band = (uint16_t)(c.g16(g_vramBank) + 4);
		c.s16(g_vramBank, band);
		mBase = m.selBase(c.g16((uint16_t)(g_maskBands + band + 2)));
		dBase = m.selBase(c.g16((uint16_t)(g_backBands + band + 2)));
	};
	uint8_t rows = o.height;
	do {
		uint16_t cx = o.width;
		do {
			uint8_t b = m.read8(srcBase + si);
			bool draw = false;
			if (b == 0) { // 0, n: skip n pixels
				uint16_t n = (uint8_t)(m.read8(srcBase + si + 1u) - 1);
				si++;
				di = (uint16_t)(di + n);
				cnt = (uint16_t)(cnt + n);
				cx = (uint16_t)(cx - n);
			} else if (!leftMode) {
				if (cnt <= 0x27F) {
					bankCheck();
					draw = visible(m.read8(mBase + di));
				}
			} else if (cnt >= 500) {
				draw = visible(m.read8(mBase + di)); // before the band check
				if (draw)
					bankCheck();
			}
			if (draw)
				m.write8(dBase + di, shaded ? m.read8(shadow + b) : b);
			si++;
			di++;
			if (!draw)
				bankCheck();
			if (!(draw && shaded)) // the shaded copy does not count drawn pixels
				cnt++;
		} while (--cx != 0);
		di = (uint16_t)(di + 640 - o.width);
		cnt = lineStart;
		bankCheck();
	} while (--rows != 0);
}
void BlitSpriteMasked(Ctx &c) { blitClipped(c, false); }
void DrawObjectShadedClipped(Ctx &c) { blitClipped(c, true); }

// procedure DrawObjectShaded(var obj)   (24:1451)
// DrawObject for objects in the shade: masked pixels always go through the
// shadow table (DS:0B1C); a mask value over 0x3F counts 0x40 less for the
// depth test. With remapping on, the lower area (band 3 from offset 0x1900,
// line 310 on) uses the remap table instead, for opaque objects too (tested
// once per line there). Objects cut at a screen edge: the clipped variant.
void DrawObjectShaded(Ctx &c) {
	Ptr objPtr = c.argP(6);
	ObjView o = readObject(c, objPtr);
	if (o.scale != 0) {
		c.callNear(24, 0x11DF, Args().p(objPtr)); // DrawObjectShadedClipped
		return;
	}
	int32_t rel = (int32_t)(o.pos - o.origin);
	uint16_t band = (uint16_t)((uint32_t)(rel / BAND_SIZE) << 2);
	bool remapOn = c.g8(g_remapOn) != 0;
	Machine &m = c.m;
	Ptr dstP = c.gp((uint16_t)(g_backBands + band));
	uint32_t dBase = m.selBase(dstP.sel), srcBase = m.selBase(o.frame.sel);
	uint32_t mBase = m.selBase(c.g16((uint16_t)(g_maskBands + band + 2)));
	uint32_t ds = m.selBase(c.ds(0).sel);
	uint16_t di = (uint16_t)(dstP.off + rel % BAND_SIZE), si = o.frame.off;
	auto lower = [&]() { return remapOn && band == 0x0C && di >= 0x1900; };
	uint8_t rows = o.height;
	do {
		uint16_t cx = o.width;
		if (o.masked) {
			do {
				uint8_t b = m.read8(srcBase + si);
				if (b == 0) { // 0, n: skip n pixels
					uint16_t n = (uint8_t)(m.read8(srcBase + si + 1u) - 1);
					si += 2;
					di = (uint16_t)(di + n + 1);
					cx = (uint16_t)(cx - n);
					continue;
				}
				uint8_t d = m.read8(mBase + di) & 0x7F;
				if (d > 0x3F)
					d -= 0x40;
				if (d >= o.depth)
					m.write8(dBase + di, m.read8(ds + (lower() ? g_remap : g_shadow) + b));
				si++;
				di++;
			} while (--cx != 0);
		} else if (lower()) {
			for (; cx; cx--, si++, di++)
				m.write8(dBase + di, m.read8(ds + g_remap + m.read8(srcBase + si)));
		} else {
			for (; cx; cx--, si++, di++)
				m.write8(dBase + di, m.read8(srcBase + si));
		}
		di = (uint16_t)(di + 640 - o.width);
		if (di > 0xF9FF) {
			di = (uint16_t)(di - BAND_SIZE);
			band += 4;
			dBase = m.selBase(c.g16((uint16_t)(g_backBands + band + 2)));
			mBase = m.selBase(c.g16((uint16_t)(g_maskBands + band + 2)));
		}
	} while (--rows != 0);
}

// --- high-resolution copies of scaled sprites (see hires.h) ---

// linear address of screen offset L in a band table (4 bands of 100 lines)
uint32_t bandAddr(Ctx &c, uint16_t table, uint32_t L) {
	Ptr p = c.gp((uint16_t)(table + (L / BAND_SIZE) * 4));
	return c.m.selBase(p.sel) + (uint16_t)(p.off + L % BAND_SIZE);
}

// before DrawObjectScaled draws: the unscaled sprite, its rectangle, the
// back buffer and depth mask there
bool hiresBegin(Ctx &c, hires::Sprite &s, Ptr objPtr, const ObjView &o, int32_t rel, uint8_t hdrop, uint8_t vdrop,
                bool shaded) {
	if (!hires::enabled)
		return false;
	s.key = objKey(c, objPtr);
	if (rel < 0) {
		hires::forget(s.key);
		return false;
	}
	Machine &m = c.m;
	s.srcW = o.width;
	s.srcH = o.height;
	s.src.assign((size_t)s.srcW * s.srcH, 0);
	uint32_t srcBase = m.selBase(o.frame.sel);
	uint16_t si = o.frame.off;
	auto rd = [&](uint16_t k) { return m.read8(srcBase + (uint16_t)(si + k)); };
	int lead = 0;
	while (lead < s.srcH && rd(2) == 0) { // leading empty lines, as the draw skips them
		si += 2;
		lead++;
	}
	for (int y = lead; y < s.srcH; y++) {
		int x = 0;
		while (x < s.srcW) {
			uint8_t b = rd(0);
			if (b) {
				s.src[(size_t)y * s.srcW + x++] = b;
				si++;
			} else {
				uint8_t n = rd(1);
				si += 2;
				if (!n)
					break;
				x += n;
			}
		}
	}
	// which source column and line end up where: the draw's step counters
	// (the same left-out columns in every line; a left-out line is drawn
	// over by the next one; the leading empty lines are not scaled)
	uint16_t hstep = c.rw(objPtr, obj::HSTEP), vstep = c.rw(objPtr, obj::VSTEP);
	std::vector<int> cols, rows;
	{
		uint16_t hacc = hstep;
		uint8_t hrem = hdrop;
		for (int x = 0; x < s.srcW; x++) {
			bool drop = false;
			if (hrem != 0) {
				hacc = (uint16_t)(hacc - 100);
				if (hacc <= 100) {
					hrem--;
					hacc = (uint16_t)(hacc + hstep);
					drop = true;
				}
			}
			if (!drop)
				cols.push_back(x);
		}
		for (int y = 0; y < lead; y++)
			rows.push_back(y);
		uint16_t vacc = vstep;
		uint8_t vrem = vdrop;
		bool open = false; // the last dest line will be drawn over
		for (int y = lead; y < s.srcH; y++) {
			if (open)
				rows.back() = y;
			else
				rows.push_back(y);
			open = false;
			if (vrem != 0) {
				vacc = (uint16_t)(vacc - 100);
				if (vacc <= 100) {
					vrem--;
					vacc = (uint16_t)(vacc + vstep);
					open = true;
				}
			}
		}
	}
	s.x0 = (int)(rel % 640);
	s.y0 = (int)(rel / 640);
	s.w = std::min((int)cols.size(), 640 - s.x0);
	s.h = std::min((int)rows.size(), 400 - s.y0);
	if (s.w <= 1 || s.h <= 1) {
		hires::forget(s.key);
		return false;
	}
	// source position of each screen pixel's centre: evenly spread between
	// the first and the last kept column / line (the leading empty lines 1:1)
	s.sx.resize(s.w);
	for (int k = 0; k < s.w; k++)
		s.sx[k] = (float)cols[0] + (float)k * (float)(cols[s.w - 1] - cols[0]) / (float)(s.w - 1);
	s.sy.resize(s.h);
	int l0 = std::min(lead, s.h - 1);
	for (int k = 0; k < s.h; k++)
		s.sy[k] = k < l0 || s.h - 1 == l0 ? (float)rows[k]
		                                  : (float)rows[l0] + (float)(k - l0) * (float)(rows[s.h - 1] - rows[l0]) /
		                                                          (float)(s.h - 1 - l0);
	uint32_t shadow = m.selBase(c.ds(0).sel) + g_shadow;
	for (int k = 0; k < 256; k++)
		s.map[k] = shaded ? m.read8(shadow + k) : (uint8_t)k;
	size_t n = (size_t)s.w * s.h;
	s.before.resize(n);
	s.allowed.resize(n);
	for (int yy = 0; yy < s.h; yy++)
		for (int xx = 0; xx < s.w; xx++) {
			uint32_t L = (uint32_t)((s.y0 + yy) * 640 + s.x0 + xx);
			size_t i = (size_t)yy * s.w + xx;
			s.before[i] = m.read8(bandAddr(c, g_backBands, L));
			uint8_t d = m.read8(bandAddr(c, g_maskBands, L)) & 0x7F;
			if (shaded && d > 0x3F)
				d -= 0x40;
			s.allowed[i] = d >= o.depth;
		}
	return true;
}

// after drawing: which pixels the game drew
void hiresEnd(Ctx &c, hires::Sprite &s) {
	s.drawn.resize((size_t)s.w * s.h);
	for (int yy = 0; yy < s.h; yy++)
		for (int xx = 0; xx < s.w; xx++) {
			size_t i = (size_t)yy * s.w + xx;
			uint8_t v = c.m.read8(bandAddr(c, g_backBands, (uint32_t)((s.y0 + yy) * 640 + s.x0 + xx)));
			s.drawn[i] = v != s.before[i] ? v : -1;
		}
	hires::record(std::move(s));
}

// procedure DrawObjectScaledClipped(var obj)   (24:06A0)
// procedure DrawObjectScaledShadedClipped(var obj)   (24:0AFB)
// DrawObjectScaled(Shaded) for objects cut at a screen edge, with the
// column counter of BlitSpriteMasked: cut at the right (a clip over 100),
// pixels from column 640 on are left out; cut at the left (a negative clip,
// MinNonZero of both), the counter starts at clip + 500 + half the dropped
// pixels and pixels below 500 are left out. Dropped pixels do not count.
// Only the shaded copy checks the band before a pixel in the right-cut mode,
// and it counts only the pixels it does not draw (a bug: drawn pixels can
// spill past column 639 into the next line).
// A dropped line that leaves the band at its start goes back to the band
// before (at the line's start offset). Neither cut: mode and counters are
// the original's uninitialised locals (from the same frame).
void scaledClipped(Ctx &c, bool shaded) {
	uint16_t bp = c.frame(0x3A6).off;
	Ptr objPtr = c.argP(4);
	if (hires::enabled)
		hires::forget(objKey(c, objPtr));
	ObjView o = readObject(c, objPtr);
	uint16_t leftMode = c.rw(c.ss(bp), -0x394), counter = c.rw(c.ss(bp), -0x396);
	uint16_t lineStart = c.rw(c.ss(bp), -0x3A4);
	uint16_t hstep = c.rw(objPtr, obj::HSTEP), vstep = c.rw(objPtr, obj::VSTEP);
	uint8_t hdrop = c.rb(objPtr, obj::HDROP), vdrop = c.rb(objPtr, obj::VDROP);
	uint16_t half = (hdrop & 1) ? (uint16_t)(hdrop >> 1) : (uint16_t)((hdrop >> 1) - 1);

	int32_t rel = (int32_t)(o.pos - o.origin) + (int32_t)vdrop * 640 + (int16_t)half;
	uint16_t bandOff = (uint16_t)(rel % BAND_SIZE), col0 = (uint16_t)(bandOff % 640);
	c.s16(g_vramBank, (uint16_t)((uint32_t)(rel / BAND_SIZE) << 2));
	uint16_t backStep = (uint16_t)(o.width - hdrop);
	int16_t l = (int16_t)c.rw(objPtr, obj::CLIP_LEFT), rt = (int16_t)c.rw(objPtr, obj::CLIP_LEFT + 2);
	int16_t off = 0;
	if (l < 0 || rt < 0) {
		off = (int16_t)minNonZero(l, rt);
		counter = lineStart = (uint16_t)(off + 500 + half);
		leftMode = 1;
	}
	if (l > 100 || rt > 100) {
		lineStart = col0;
		leftMode = 0;
	}
	if ((int32_t)off + o.width <= 0)
		return;
	uint16_t cnt = leftMode ? counter : col0;

	Machine &m = c.m;
	uint32_t shadow = m.selBase(c.ds(0).sel) + g_shadow;
	uint16_t band = c.g16(g_vramBank);
	Ptr dstP = c.gp((uint16_t)(g_backBands + band));
	uint32_t dBase = m.selBase(dstP.sel), srcBase = m.selBase(o.frame.sel);
	uint32_t mBase = m.selBase(c.g16((uint16_t)(g_maskBands + band + 2)));
	uint16_t di = (uint16_t)(dstP.off + bandOff), si = o.frame.off;
	auto nextBand = [&]() { // VramNextBank (24:003A)
		di = (uint16_t)(di - BAND_SIZE);
		band = (uint16_t)(c.g16(g_vramBank) + 4);
		c.s16(g_vramBank, band);
		mBase = m.selBase(c.g16((uint16_t)(g_maskBands + band + 2)));
		dBase = m.selBase(c.g16((uint16_t)(g_backBands + band + 2)));
	};
	auto bankCheck = [&]() {
		if (di > 0xF9FF)
			nextBand();
	};
	uint16_t lineSkip = (uint16_t)(640 - o.width);
	lineSkip = (uint16_t)((lineSkip & 0xFF00) | (uint8_t)(lineSkip + hdrop)); // "add dl, hdrop"
	uint16_t vacc = vstep;
	uint8_t vrem = vdrop, rows = o.height;
	while (m.read8(srcBase + (uint16_t)(si + 2)) == 0) { // leading empty lines
		si += 2;
		di = (uint16_t)(di + 640);
		bankCheck();
		rows--;
	}
	do {
		uint16_t hacc = hstep, lineDi = di;
		uint8_t hrem = hdrop;
		auto drop = [&]() { // true when the next pixel is left out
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
			uint8_t b = m.read8(srcBase + si);
			if (b == 0) { // 0, n: skip n pixels
				uint16_t n = m.read8(srcBase + si + 1u);
				si += 2;
				uint16_t k = n;
				do {
					if (!drop()) {
						di++;
						cnt++;
					}
				} while (--k != 0);
				cx = (uint16_t)(cx - n + 1);
			} else if (drop()) {
				si++;
			} else {
				bool draw = false;
				if (leftMode ? cnt >= 500 : cnt <= 0x27F) {
					if (leftMode || shaded)
						bankCheck();
					uint8_t d = m.read8(mBase + di) & 0x7F;
					if (shaded && d > 0x3F)
						d -= 0x40;
					draw = d >= o.depth;
				}
				if (draw)
					m.write8(dBase + di, shaded ? m.read8(shadow + b) : b);
				si++;
				di++;
				if (!(draw && shaded)) // the shaded copy does not count drawn pixels
					cnt++;
			}
		} while (--cx != 0);
		cnt = lineStart;
		bool dropLine = false;
		if (vrem != 0) {
			vacc = (uint16_t)(vacc - 100);
			if (vacc <= 100) {
				vrem--;
				vacc = (uint16_t)(vacc + vstep);
				dropLine = true;
			}
		}
		if (!dropLine) {
			di = (uint16_t)(di + lineSkip);
			bankCheck();
		} else if (di < backStep) { // back over the band's start
			c.s16(g_vramBank, (uint16_t)(c.g16(g_vramBank) - 8));
			di = (uint16_t)(lineDi - 0x600);
			nextBand();
		} else
			di = (uint16_t)(di - backStep);
	} while (--rows != 0);
}
void DrawObjectScaledClipped(Ctx &c) { scaledClipped(c, false); }
void DrawObjectScaledShadedClipped(Ctx &c) { scaledClipped(c, true); }

// procedure DrawObject(var obj)   (24:17EA)
void DrawObject(Ctx &c) {
	Ptr objPtr = c.argP(6);
	if (hires::enabled)
		hires::forget(objKey(c, objPtr));
	ObjView o = readObject(c, objPtr);
	if (o.scale != 0) {
		// BlitSpriteMasked copies the record itself
		c.callNear(24, 0x0F8F, Args().p(objPtr));
		return;
	}
	// an overrunning skip (see rleOverruns) runs the same 16-bit loop as the
	// original, through the whole segment; the instructions the original
	// takes for it are counted, so that the (virtual) time goes on as there
	bool overrun = o.masked && rleOverruns(c, o.frame, o.width, o.height);
	uint64_t steps = 0;
	int32_t rel = (int32_t)(o.pos - o.origin);
	uint16_t band = (uint16_t)((uint32_t)(rel / BAND_SIZE) << 2); // byte offset into the band tables
	uint16_t bandOff = (uint16_t)(rel % BAND_SIZE);
	bool remapOn = c.g8(g_remapOn) != 0;

	Ptr mask = c.gp((uint16_t)(g_maskBands + band));
	Ptr dst = c.gp((uint16_t)(g_backBands + band));
	dst.off = (uint16_t)(dst.off + bandOff);
	mask.off = dst.off; // the original addresses both with DI
	Ptr src = o.frame;
	uint16_t lineSkip = (uint16_t)(640 - o.width);
	Machine &m = c.m;
	uint32_t dstBase = m.selBase(dst.sel), maskBase = m.selBase(mask.sel), srcBase = m.selBase(src.sel);
	uint32_t remapBase = m.selBase(c.ds(0).sel) + g_remap;
	uint16_t di = dst.off, si = src.off;

	auto nextLine = [&]() {
		di = (uint16_t)(di + lineSkip);
		if (di > 0xF9FF) {
			di = (uint16_t)(di - BAND_SIZE);
			band += 4;
			// only the selectors are reloaded, the offset continues
			mask.sel = c.g16((uint16_t)(g_maskBands + band + 2));
			dst.sel = c.g16((uint16_t)(g_backBands + band + 2));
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
					steps += 11;
				} else if ((m.read8(maskBase + di) & 0x7F) < o.depth) {
					si++;
					di++;
					steps += 9;
				} else {
					bool remap = remapHere();
					m.write8(dstBase + di, remap ? m.read8(remapBase + b) : b);
					si++;
					di++;
					steps += !remapOn ? 8 : remap ? 17 : 12;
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
		steps += 6;
	} while (--rows != 0);
	if (overrun)
		c.cpu.icount += steps;
}

// procedure DrawObjectToBackground(var obj)   (24:1A46)
// Draws the current frame into the clean background (static decoration
// that stays). Masked pixels behind the mask depth are left out; where the
// mask is above 0x3F the pixel goes through the shadow table at DS:0B1C.
void DrawObjectToBackground(Ctx &c) {
	Ptr objPtr = c.argP(6);
	ObjView o = readObject(c, objPtr);
	if (o.scale != 0) {
		c.callNear(24, 0x0F8F, Args().p(objPtr)); // BlitSpriteMasked
		return;
	}
	Machine &m = c.m;
	int32_t rel = (int32_t)(o.pos - o.origin);
	uint16_t band = (uint16_t)((uint32_t)(rel / BAND_SIZE) << 2);
	Ptr dst = c.gp((uint16_t)(g_bgBands + band)), mask = c.gp((uint16_t)(g_maskBands + band));
	uint32_t dstBase = m.selBase(dst.sel), maskBase = m.selBase(mask.sel), srcBase = m.selBase(o.frame.sel);
	uint32_t shadowBase = m.selBase(c.ds(0).sel) + g_shadow;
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
			dstBase = m.selBase(c.g16((uint16_t)(g_bgBands + band + 2)));
			maskBase = m.selBase(c.g16((uint16_t)(g_maskBands + band + 2)));
		}
	} while (--rows != 0);
}

// procedure SpriteSetFree(var obj; count: Byte)   (24:3D65)
// releases the frames 1..count and marks the object unused
void SpriteSetFree(Ctx &c) {
	Ptr o = c.argP(8);
	c.wb(o, obj::ACTIVE, 0);
	uint8_t n = c.argB(6);
	for (int i = 1; i <= n; i++)
		c.callFar(9, 0x3EF6, Args().p(c.rp(o, 0xC + i * 4))); // MemFree
}

// procedure DrawObjectScaled(var obj)   (24:1CC6)
// Masked drawing with perspective scaling: per line `hdrop` pixels and in
// total `vdrop` lines are left out, spread by step counters in units of 100.
// DrawObjectScaledShaded (24:1F35): the pixels through the shadow table
// (ShadowCopyPixel), a mask value over 0x3F counting 0x40 less.
void drawScaled(Ctx &c, bool shaded) {
	Ptr objPtr = c.argP(6);
	ObjView o = readObject(c, objPtr);
	if (o.scale != 0) { // clipped at the screen edge
		c.callNear(24, shaded ? 0x0AFB : 0x06A0, Args().p(objPtr));
		return;
	}
	uint32_t shadow = c.m.selBase(c.ds(0).sel) + g_shadow;
	uint16_t hstep = c.rw(objPtr, obj::HSTEP), vstep = c.rw(objPtr, obj::VSTEP);
	uint8_t hdrop = c.rb(objPtr, obj::HDROP), vdrop = c.rb(objPtr, obj::VDROP);

	int32_t rel = (int32_t)(o.pos - o.origin) + (int32_t)vdrop * 640;
	rel += (hdrop & 1) ? (hdrop >> 1) : (int32_t)(hdrop >> 1) - 1;
	uint16_t band = (uint16_t)((uint32_t)(rel / BAND_SIZE) << 2);
	uint16_t bandOff = (uint16_t)(rel % BAND_SIZE);
	uint16_t backStep = (uint16_t)(o.width - hdrop);
	hires::Sprite hs;
	bool hiresOn = hiresBegin(c, hs, objPtr, o, rel, hdrop, vdrop, shaded);

	Machine &m = c.m;
	Ptr maskP = c.gp((uint16_t)(g_maskBands + band));
	Ptr dstP = c.gp((uint16_t)(g_backBands + band));
	uint32_t dstBase = m.selBase(dstP.sel), maskBase = m.selBase(maskP.sel), srcBase = m.selBase(o.frame.sel);
	uint16_t di = (uint16_t)(dstP.off + bandOff), si = o.frame.off;
	uint16_t lineSkip = (uint16_t)(640 - o.width);
	lineSkip = (uint16_t)((lineSkip & 0xFF00) | (uint8_t)(lineSkip + hdrop)); // "add dl, hdrop"

	auto bandCheck = [&]() {
		if (di > 0xF9FF) {
			di = (uint16_t)(di - BAND_SIZE);
			band += 4;
			maskBase = m.selBase(c.g16((uint16_t)(g_maskBands + band + 2)));
			dstBase = m.selBase(c.g16((uint16_t)(g_backBands + band + 2)));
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
				} else {
					uint8_t d = m.read8(maskBase + di) & 0x7F;
					if (shaded && d > 0x3F)
						d -= 0x40;
					if (d >= o.depth)
						m.write8(dstBase + di, shaded ? m.read8(shadow + b) : b);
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
	if (hiresOn)
		hiresEnd(c, hs);
}
void DrawObjectScaled(Ctx &c) { drawScaled(c, false); }
void DrawObjectScaledShaded(Ctx &c) { drawScaled(c, true); }

// The inset RLE stream (draw mode 0x7B and the room-setup variants): code
// 0, n skips n pixels; code 0x63 steps one pixel back and moves the next line
// 2 pixels right; other bytes are opaque pixels, drawn into the bands at
// `bands` (or, with `clear`, their pixel set to 0: carving into the mask).
// Exit as the original: AX the last skip (or the width), ES the band.
void drawInset(Ctx &c, uint16_t bands, bool clear) {
	ObjView o = readObject(c, c.argP(6));
	int32_t rel = (int32_t)(o.pos - o.origin);
	uint16_t band = (uint16_t)((uint32_t)(rel / BAND_SIZE) << 2);
	uint16_t bandOff = (uint16_t)(rel % BAND_SIZE);
	Machine &m = c.m;
	Ptr dstP = c.gp((uint16_t)(bands + band));
	uint16_t es = dstP.sel;
	uint32_t dstBase = m.selBase(es), srcBase = m.selBase(o.frame.sel);
	uint16_t di = (uint16_t)(dstP.off + bandOff), si = o.frame.off;
	uint16_t lineSkip = (uint16_t)(640 - o.width), ax = o.width;
	uint8_t rows = o.height;
	do {
		uint16_t cx = o.width, extra = 0;
		do {
			uint8_t b = m.read8(srcBase + si);
			if (b == 0) {
				ax = (uint8_t)(m.read8(srcBase + si + 1u) - 1);
				si += 2;
				di = (uint16_t)(di + ax + 1);
				cx = (uint16_t)(cx - ax);
			} else if (b == 0x63) {
				si++;
				extra += 2;
				di--;
			} else {
				m.write8(dstBase + di, clear ? 0 : b);
				si++;
				di++;
			}
		} while (--cx != 0);
		di = (uint16_t)(di + lineSkip + extra);
		if (di > 0xF9FF) {
			di = (uint16_t)(di - BAND_SIZE);
			// the original always takes the band after the first one
			es = c.g16((uint16_t)(bands + band + 4 + 2));
			dstBase = m.selBase(es);
		}
	} while (--rows != 0);
	c.cpu.set16(R_AX, ax);
	c.cpu.loadSeg(S_ES, es);
}

// procedure DrawObjectInset(var obj)   (24:1BB5)
// Opaque drawing for objects with draw mode 0x7B, into the back buffer.
void DrawObjectInset(Ctx &c) {
	drawInset(c, g_backBands, false);
}

// procedure DrawObjectToBackgroundRaw(var obj)   (24:22BB)
// The same into the clean background (decoration that stays).
void DrawObjectToBackgroundRaw(Ctx &c) {
	drawInset(c, g_bgBands, false);
}

// procedure ClearMaskUnderObject(var obj)   (24:21B1)
// Sets the mask to 0 under the object's opaque pixels (always in front).
void ClearMaskUnderObject(Ctx &c) {
	drawInset(c, g_maskBands, true);
}

// procedure DrawObjects   (24:28B0)
// draws all objects of the draw list into the back buffer. Draw mode 3
// (rooms with shadows): an object standing where the depth mask has the
// shadow bit (0x40..0x7F, 0xC0..0xFF at its position) is drawn through the
// shadow table, which the shade zone at the object selects if the room has
// zones; other modes than 0 and 3 draw nothing.
void DrawObjects(Ctx &c) {
	uint8_t mode = c.g8(g_drawMode);
	if (mode != 0 && mode != 3)
		return;
	uint8_t n = c.g8(g_drawCount);
	for (int k = 1; k <= n; k++) {
		uint8_t num = c.g8((uint16_t)(g_drawList + k));
		Ptr o = gameObject(c, num);
		if (c.rb(o, obj::LAYER) == 1)
			continue;
		bool shaded = false;
		if (mode == 3) {
			uint32_t pos = c.rd(o, obj::POS);
			Ptr band = c.gp((uint16_t)(g_maskBands + (pos / BAND_SIZE) * 4));
			uint8_t m = c.rb(P(band.sel, (uint16_t)(band.off + pos % BAND_SIZE)));
			shaded = !(m < 0x40 || (m > 0x7F && m < 0xC0));
			c.s8(g_objMaskVisible, shaded);
			if (shaded && c.g8(g_shadeZonesOn)) {
				uint16_t zone = (uint16_t)c.callFar(24, 0x5438, Args().p(o).w(c.g8(g_numShadeZones))); // ShadeZoneAtObject
				c.callFar(24, 0x552F, Args().w(zone)); // SelectShadeTable
			}
		}
		uint16_t fn;
		if (c.rd(o, obj::ORIGIN) != 0) {
			if (c.rw(o, obj::VSTEP) == 0)
				fn = shaded ? 0x1451 : 0x17EA; // DrawObject(Shaded)
			else
				fn = shaded ? 0x1F35 : 0x1CC6; // DrawObjectScaled(Shaded)
		} else {
			fn = c.rb(o, obj::MASKED) == obj::INSET ? 0x1BB5 : shaded ? 0x1451 : 0x17EA;
		}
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
	int32_t org = (int32_t)c.rd(o, obj::ORIGIN);
	uint16_t ox = 0, oy = 0;
	if (org != 0) {
		ox = (uint16_t)(org % 640);
		oy = (uint16_t)(org / 640);
	}
	bool inset = c.rb(o, obj::MASKED) == obj::INSET;
	if (inset)
		c.ww(o, obj::WIDTH, (uint16_t)(c.rw(o, obj::WIDTH) - c.rw(o, obj::CHANCE) * 2));
	c.ww(o, 6, c.rw(o, 4));
	c.wd(o, obj::FRAMES, c.rd(o, obj::POS));
	c.ww(o, obj::CLIP_RIGHT, c.rw(o, obj::CLIP_LEFT));
	c.ww(o, obj::CLIP_LEFT, 0);
	int32_t right = (int32_t)x + c.rw(o, obj::WIDTH) - ox;
	if (right >= 640) {
		if (inset)
			x = (int16_t)(x - (uint16_t)(right - 640));
		else
			c.ww(o, obj::CLIP_LEFT, (uint16_t)(x - ox));
	} else if ((int32_t)x - ox <= 0) {
		if (inset)
			x = (int16_t)(ox + 1);
		else
			c.ww(o, obj::CLIP_LEFT, (uint16_t)(x - ox));
	}
	int32_t bottom = (int32_t)(int16_t)(c.rb(o, obj::HEIGHT) + y) - oy;
	if (bottom >= 400)
		y = (int16_t)(y - (uint16_t)(bottom - 400));
	else if ((int32_t)y - oy < 0)
		y = (int16_t)(oy + 1);
	if (inset)
		c.ww(o, obj::WIDTH, (uint16_t)(c.rw(o, obj::WIDTH) + c.rw(o, obj::CHANCE) * 2));
	c.wd(o, obj::POS, (uint32_t)((int32_t)y * 640 + x));
	c.ww(o, obj::X, (uint16_t)x);
	c.ww(o, obj::Y, (uint16_t)y);
	c.setArgW(8, (uint16_t)x);
	c.setArgW(6, (uint16_t)y);
}

// procedure ObjectInit(var obj; x, y: Integer; origin: Longint; frame,
//   depth: Byte; period: Word; dirty, flag: Byte)   (24:3CBB)
void ObjectInit(Ctx &c) {
	Ptr o = c.argP(0x18);
	c.wb(o, obj::FRAME, c.argB(0xE));
	c.wd(o, obj::ORIGIN, (uint32_t)c.argW(0x10) | (uint32_t)c.argW(0x12) << 16);
	c.wb(o, obj::DEPTH, c.argB(0xC));
	c.ww(o, obj::X, c.argW(0x16));
	c.ww(o, obj::Y, c.argW(0x14));
	c.ww(o, obj::CLIP_RIGHT, 0);
	c.ww(o, obj::CLIP_LEFT, 0);
	c.wb(o, obj::CHANGED, c.argB(8));
	c.wb(o, obj::LAYER, 3);
	c.ww(o, obj::PERIOD, c.argW(0xA));
	c.wb(o, obj::EXTRA, c.argB(6));
	c.ww(o, obj::HSTEP, 0);
	c.ww(o, obj::VSTEP, 0);
	c.wb(o, obj::HDROP, 0);
	c.wb(o, obj::VDROP, 0);
	c.callFar(24, 0x3DAB, Args().p(o).w(c.argW(0x16)).w(c.argW(0x14))); // ObjectSetPos
	c.ww(o, 6, c.rw(o, 4));
	c.wd(o, obj::FRAMES, c.rd(o, obj::POS));
}

Register reg({
	{"ObjectInit", 24, 0x3CBB, 0x16, FAR, ObjectInit},
	{"ObjectSetPos", 24, 0x3DAB, 8, FAR, ObjectSetPos},
	{"DrawObject", 24, 0x17EA, 4, FAR, DrawObject},
	{"DrawObjectToBackground", 24, 0x1A46, 4, FAR, DrawObjectToBackground},
	{"SpriteSetFree", 24, 0x3D65, 6, FAR, SpriteSetFree},
	{"DrawObjectInset", 24, 0x1BB5, 4, FAR, DrawObjectInset},
	{"DrawObjectToScreen", 24, 0x16D0, 4, FAR, DrawObjectToScreen},
	{"BlitSpriteMasked", 24, 0x0F8F, 4, NEAR, BlitSpriteMasked},
	{"DrawObjectScaledClipped", 24, 0x06A0, 4, NEAR, DrawObjectScaledClipped},
	{"DrawObjectScaledShadedClipped", 24, 0x0AFB, 4, NEAR, DrawObjectScaledShadedClipped},
	{"DrawObjectShadedClipped", 24, 0x11DF, 4, NEAR, DrawObjectShadedClipped},
	{"DrawObjectShaded", 24, 0x1451, 4, FAR, DrawObjectShaded},
	{"DrawObjectScaledShaded", 24, 0x1F35, 4, FAR, DrawObjectScaledShaded},
	{"DrawUiSprite", 24, 0x3B16, 6, FAR, DrawUiSprite},
	{"StatusLineShadeBackground", 24, 0x369A, 2, NEAR, StatusLineShadeBackground},
	{"ClearMaskUnderObject", 24, 0x21B1, 4, FAR, ClearMaskUnderObject},
	{"DrawObjectToBackgroundRaw", 24, 0x22BB, 4, FAR, DrawObjectToBackgroundRaw},
	{"DrawObjects", 24, 0x28B0, 0, FAR, DrawObjects},
	{"DrawObjectScaled", 24, 0x1CC6, 4, FAR, DrawObjectScaled},
});

} // namespace
} // namespace native

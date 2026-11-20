// Borland Pascal CRT unit (segment 20).
#include "globals.h"
#include "native.h"

namespace native {
namespace {

// procedure Delay(ms: Word)   (20:0A17)
// The original counts down a loop calibrated at start-up; here the time is
// waited for directly while interrupts keep running.
void Delay(Ctx &c) {
	uint16_t ms = c.argW(6);
	if (ms)
		c.m.waitUntilUs(c.m.nowUs() + (uint64_t)ms * 1000);
}

// 20:0A35  the calibrated delay loop (registers: DX:AX count, ES:DI the
// BIOS tick byte, BL its value): counts down until the count runs out (CF)
// or the timer interrupt changes the tick. Only the start-up calibration
// uses it now (Delay above waits for the time itself). Timed like the
// interpreter runs the original: five instructions per iteration, and as a
// spinning loop it idles 1 ms after about 2048 iterations (runSlice), so
// the calibrated count comes out about the same.
void DelayLoop(Ctx &c) {
	Regs r = c.entryRegs();
	uint32_t n = ((uint32_t)r.dx << 16) | r.ax;
	uint8_t bl = (uint8_t)r.bx;
	Ptr tick = P(r.es, r.di);
	uint32_t f = c.cpu.flags & ~(uint32_t)(F_CF | F_ZF | F_SF | F_OF | F_AF | F_PF);
	for (int k = 0;; k++) {
		c.m.cpu.icount += 3; // sub, sbb, jb
		bool out = n == 0;
		n--;
		if (out) {
			f |= F_CF | F_SF | F_AF | F_PF; // sbb dx, 0 from 0 with borrow: FFFF
			break;
		}
		c.m.cpu.icount += 2; // cmp, je
		if ((k & 2047) == 2047) {
			// end of the slice: timers, then the idle millisecond; a timer
			// interrupt raised here is taken before the next comparison
			c.m.servicePoint();
			c.m.waitIdle(1000);
		}
		uint8_t v = c.rb(tick);
		if (v != bl) {
			uint8_t d = (uint8_t)(bl - v);
			if (bl < v)
				f |= F_CF;
			if (d & 0x80)
				f |= F_SF;
			if (((bl ^ v) & (bl ^ d)) & 0x80)
				f |= F_OF;
			if ((bl ^ v ^ d) & 0x10)
				f |= F_AF;
			uint8_t p = (uint8_t)(d ^ (d >> 4));
			p ^= p >> 2;
			p ^= p >> 1;
			if (!(p & 1)) // even number of set bits
				f |= F_PF;
			break;
		}
	}
	c.cpu.set16(R_AX, (uint16_t)n);
	c.cpu.set16(R_DX, (uint16_t)(n >> 16));
	c.cpu.flags = f;
}

// 20:0D83  the video BIOS (ES kept)
void video(Ctx &c, Regs &r) {
	uint16_t es = r.es;
	c.intRegs(0x10, r);
	r.es = es;
}
void store(Ctx &c, const Regs &r) {
	c.cpu.set16(R_AX, r.ax);
	c.cpu.set16(R_BX, r.bx);
	c.cpu.set16(R_CX, r.cx);
	c.cpu.set16(R_DX, r.dx);
}
void CrtVideoInt(Ctx &c) {
	Regs r = c.entryRegs();
	video(c, r);
	store(c, r);
	c.cpu.loadSeg(S_ES, r.es);
}

// 20:0804  the video mode AL (graphics modes: 3); AH set: the 8x8 font
// (43/50 lines), with the EGA's cursor emulation fixed for 43 lines
void setMode(Ctx &c, Regs &r) {
	Ptr bios = P(c.g16(g_seg0040), 0x87); // the EGA's info byte (0040:0087): cursor emulation
	c.wb(bios, 0, c.rb(bios) & 0xFE);
	if ((r.ax & 0xFF) != 7 && (r.ax & 0xFF) >= 4)
		r.ax = (uint16_t)((r.ax & 0xFF00) | 3);
	uint16_t mode = r.ax;
	r.ax &= 0xFF;
	video(c, r);
	r.ax = mode;
	if (!(r.ax >> 8))
		return;
	r.ax = 0x1112; // the 8x8 font
	r.bx &= 0xFF00;
	video(c, r);
	r.ax = 0x1130; // font info: DL the rows - 1
	r.bx &= 0xFF;
	r.dx &= 0xFF00;
	video(c, r);
	if ((r.dx & 0xFF) == 0x2A) { // 43 lines
		c.wb(bios, 0, c.rb(bios) | 1);
		r.ax = 0x100; // the cursor shape
		r.cx = 0x600;
		video(c, r);
		r.ax = (uint16_t)((r.ax & 0xFF) | 0x1200); // the alternate print screen
		r.bx = (uint16_t)((r.bx & 0xFF00) | 0x20);
		video(c, r);
	}
}
void CrtSetMode(Ctx &c) {
	Regs r = c.entryRegs();
	setMode(c, r);
	store(c, r);
}

// 20:0851  LastMode, the screen size, CheckSnow (CGA), the full window
void getVideoState(Ctx &c, Regs &r) {
	r.ax = (uint16_t)((r.ax & 0xFF) | 0xF00); // AL mode, AH columns
	video(c, r);
	uint16_t mode = r.ax;
	r.ax = 0x1130;
	r.bx &= 0xFF;
	r.dx &= 0xFF00;
	video(c, r);
	r.ax = mode;
	r.cx &= 0xFF00;
	r.dx &= 0xFF;
	if (!(r.dx & 0xFF)) { // no EGA: 25 lines
		r.dx = 0x18;
		if ((r.ax & 0xFF) <= 3)
			r.cx = (uint16_t)((r.cx & 0xFF00) | 1);
	}
	r.dx = (uint16_t)((r.dx & 0xFF) << 8 | (uint8_t)((r.ax >> 8) - 1));
	r.ax &= 0xFF;
	if ((r.dx >> 8) > 0x18)
		r.ax |= 0x100; // Font8x8
	c.s16(g_crtLastMode, r.ax);
	c.s16(g_crtScreenSize, r.dx);
	c.s8(g_crtCheckSnow, (uint8_t)r.cx);
	c.s8(g_crtDirectVideo, 1);
	r.ax = 0;
	c.s16(g_crtWindMin, 0);
	c.s16(g_crtWindMax, r.dx);
}
void CrtGetVideoState(Ctx &c) {
	Regs r = c.entryRegs();
	getVideoState(c, r);
	store(c, r);
}

// 20:0790  the unit's start: a text mode, the attribute at the cursor as
// NormAttr, Delay calibrated on a BIOS tick (55 ms), Ctrl-Break (INT 1Bh)
// through a DPMI real-mode callback to 20:0899
void crtInit(Ctx &c, Regs &r) {
	r.ax = (uint16_t)((r.ax & 0xFF) | 0xF00);
	video(c, r);
	if ((r.ax & 0xFF) != 7 && (r.ax & 0xFF) > 3) {
		r.ax = 3;
		setMode(c, r);
	}
	getVideoState(c, r);
	r.ax = (uint16_t)((r.ax & 0xFF) | 0x800); // the character and attribute at the cursor
	r.bx &= 0xFF;
	video(c, r);
	uint8_t attr = (uint8_t)((r.ax >> 8) & 0x7F);
	c.s8(g_crtNormAttr, attr);
	c.s8(g_crtTextAttr, attr);
	c.s8(g_crtCheckEOF, 0);
	c.s8(g_crtScanCode, 0);
	c.s8(g_crtBreakFlag, 0);
	c.s8(g_crtCheckBreak, 1);
	r.es = c.g16(g_seg0040);
	r.di = 0x6C; // the BIOS tick count
	uint8_t tick = c.rb(P(r.es, r.di));
	while (tick == c.rb(P(r.es, r.di)))
		c.poll();
	r.bx = (uint16_t)((r.bx & 0xFF00) | c.rb(P(r.es, r.di)));
	r.ax = 0xFFE4;
	r.dx = 0xFFFF;
	c.callRegs(20, 0x0A35, false, r); // DelayLoop: until the next tick
	uint32_t n = ~((uint32_t)r.dx << 16 | r.ax);
	r.cx = 0x37;
	r.ax = (uint16_t)(n / 0x37);
	r.dx = (uint16_t)(n % 0x37);
	c.s16(g_crtDelayCount, r.ax);
	r.ax = 0x303; // DPMI: a real-mode callback
	r.si = 0x899;
	r.di = g_crtBreakCallRegs;
	r.es = c.m.segSel[26];
	r.ds = c.m.segSel[20];
	c.intRegs(0x31, r);
	r.ds = 0;
	r.ax = 0x201; // DPMI: the real-mode vector 1Bh to it (CX:DX)
	r.bx = (uint16_t)((r.bx & 0xFF00) | 0x1B);
	c.intRegs(0x31, r);
}
void CrtInit(Ctx &c) {
	Regs r = c.entryRegs();
	crtInit(c, r);
	c.cpu.loadSeg(S_ES, r.es);
}

// procedure CrtCtrlBreakHalt   (20:0753): Halt(255)
void CrtCtrlBreakHalt(Ctx &c) {
	Regs r = c.entryRegs();
	r.ax = 0xFF;
	c.callRegs(25, 0x0271, true, r); // SYS_Halt
}

// procedure AssignCrt(var f: Text)   (20:0AAB): closed, the 128-byte
// buffer in the record, the CRT driver's open function 20:0AD6
void AssignCrt(Ctx &c) {
	Ptr f = P(c.argW(8), c.argW(6));
	c.ww(f, 2, 0xD7B0); // fmClosed
	c.ww(f, 4, 0x80); // BufSize
	c.ww(f, 0xC, (uint16_t)(f.off + 0x80)); // BufPtr
	c.ww(f, 0xE, f.sel);
	c.ww(f, 0x10, 0xAD6); // OpenFunc
	c.ww(f, 0x12, c.m.segSel[20]);
	c.wb(f, 0x30, 0); // Name
}

// the unit's initialisation   (20:0760): Input and Output to the screen
void CrtUnitInit(Ctx &c) {
	Regs r = c.entryRegs();
	uint16_t es = r.es;
	crtInit(c, r);
	c.callFar(20, 0x0AAB, Args().p(c.ds(g_input))); // AssignCrt
	c.callFar(25, 0x0670, Args().p(c.ds(g_input))); // SYS_ResetText
	c.callFar(20, 0x0AAB, Args().p(c.ds(g_output)));
	c.callFar(25, 0x0675, Args().p(c.ds(g_output))); // SYS_RewriteText
	c.cpu.loadSeg(S_ES, es);
}

// procedure TextMode(mode: Integer)   (20:08E6)
void CrtTextMode(Ctx &c) {
	Regs r = c.entryRegs();
	r.ax = c.argW(6);
	setMode(c, r);
	getVideoState(c, r);
	c.s8(g_crtTextAttr, c.g8(g_crtNormAttr));
	c.cpu.set16(R_CX, r.cx);
}

// ---- the CRT text file driver (AssignCrt's open function and what it
// installs). Input (CrtInput 20:0B0E, the ReadLn line editor) is opened at
// start-up but never read by the game, so it stays the original.

constexpr uint16_t CRT_OUTPUT = 0x0BBB, CRT_INPUT = 0x0B0E, CRT_CLOSE = 0x0BEC;
constexpr uint16_t FM_INPUT = 0xD7B1, FM_OUTPUT = 0xD7B2;

uint8_t windMinX(Ctx &c) { return c.g8(g_crtWindMin); }

// 20:0C51  line feed at the cursor (DH, DL): at the window's last line the
// window scrolls up one line instead
void lineFeed(Ctx &c, Regs &r) {
	r.dx = (uint16_t)(r.dx + 0x100);
	if ((uint8_t)(r.dx >> 8) <= c.g8(g_crtWindMax + 1))
		return;
	r.dx = (uint16_t)(r.dx - 0x100);
	uint16_t cx = r.cx, dx = r.dx;
	r.ax = 0x601;
	r.bx = (uint16_t)((r.bx & 0xFF) | c.g8(g_crtTextAttr) << 8);
	r.cx = c.g16(g_crtWindMin);
	r.dx = c.g16(g_crtWindMax);
	video(c, r);
	r.dx = dx;
	r.cx = cx;
}

// 20:0BF8  one character through the BIOS (cursor from and back to it):
// bell, backspace, CR, LF, else written with TextAttr, wrapping at the
// window's right edge. BX, CX, DX, ES kept.
void writeChar(Ctx &c, Regs &r, uint8_t ch) {
	uint16_t bx = r.bx, cx = r.cx, dx = r.dx, es = r.es;
	uint16_t ax = (uint16_t)((r.ax & 0xFF00) | ch);
	r.ax = (uint16_t)((r.ax & 0xFF) | 0x300); // the cursor
	r.bx &= 0xFF;
	video(c, r);
	r.ax = ax;
	if (ch == 7) {
		r.ax = (uint16_t)((r.ax & 0xFF) | 0xE00);
		video(c, r);
	} else if (ch == 8) {
		if ((uint8_t)r.dx != windMinX(c))
			r.dx = (uint16_t)(r.dx - 1);
	} else if (ch == 0xD) {
		r.dx = (uint16_t)((r.dx & 0xFF00) | windMinX(c));
	} else if (ch == 0xA) {
		lineFeed(c, r);
	} else {
		r.ax = (uint16_t)((r.ax & 0xFF) | 0x900);
		r.bx = c.g8(g_crtTextAttr);
		r.cx = 1;
		uint16_t d = r.dx;
		video(c, r);
		r.dx = (uint16_t)((d & 0xFF00) | (uint8_t)(d + 1));
		if ((uint8_t)r.dx > c.g8(g_crtWindMax)) {
			r.dx = (uint16_t)((r.dx & 0xFF00) | windMinX(c));
			lineFeed(c, r);
		}
	}
	r.ax = (uint16_t)((r.ax & 0xFF) | 0x200); // the cursor back
	r.bx &= 0xFF;
	video(c, r);
	r.bx = bx;
	r.cx = cx;
	r.dx = dx;
	r.es = es;
}

// 20:0D1B  the characters from SI up to DI written straight into the text
// screen at row BH, column BL with TextAttr (B000 in mode 7, else B800).
// The CGA snow check (waiting for the retrace per character) is left out.
void flushRun(Ctx &c, uint16_t si, uint16_t di, uint16_t bx, uint16_t es) {
	if (si == di)
		return;
	Ptr bios = P(c.g16(g_seg0040), 0);
	uint16_t at = (uint16_t)(((uint8_t)(bx >> 8) * c.rb(bios, 0x4A) + (uint8_t)bx) * 2);
	uint16_t seg = c.rb(bios, 0x49) == 7 ? c.g16(g_segB000) : c.g16(g_segB800);
	uint8_t attr = c.g8(g_crtTextAttr);
	for (uint16_t k = si; k != di; k++, at += 2)
		c.ww(P(seg, at), 0, (uint16_t)(attr << 8 | c.rb(P(es, k))));
}

// 20:0C80  DirectVideo output of CX characters at ES:DI: the cursor from
// the BIOS data area, runs of plain characters written straight into the
// screen, control characters as in writeChar; the cursor stored and set in
// the CRT controller
void directWrite(Ctx &c, Regs &r, uint16_t es, uint16_t di, uint16_t n) {
	Ptr bios = P(c.g16(g_seg0040), 0);
	r.dx = c.rw(bios, 0x50);
	r.bx = r.dx;
	uint16_t si = di;
	for (; n; n--) {
		uint8_t ch = c.rb(P(es, di));
		if (ch == 7 || ch == 8 || ch == 0xA || ch == 0xD) {
			flushRun(c, si, di, r.bx, es);
			if (ch == 7) {
				uint16_t cx = r.cx, dx = r.dx;
				r.ax = 0xE07;
				video(c, r);
				r.dx = dx;
				r.cx = cx;
			} else if (ch == 8) {
				if ((uint8_t)r.dx != windMinX(c))
					r.dx = (uint16_t)(r.dx - 1);
			} else if (ch == 0xA) {
				lineFeed(c, r);
			} else {
				r.dx = (uint16_t)((r.dx & 0xFF00) | windMinX(c));
			}
			di++;
		} else {
			di++;
			r.dx = (uint16_t)((r.dx & 0xFF00) | (uint8_t)(r.dx + 1));
			if ((uint8_t)r.dx <= c.g8(g_crtWindMax))
				continue;
			flushRun(c, si, di, r.bx, es);
			lineFeed(c, r);
			r.dx = (uint16_t)((r.dx & 0xFF00) | windMinX(c));
		}
		si = di;
		r.bx = r.dx;
	}
	flushRun(c, si, di, r.bx, es);
	c.ww(bios, 0x50, r.dx);
	uint16_t pos = (uint16_t)((uint8_t)(r.dx >> 8) * c.rb(bios, 0x4A) + (uint8_t)r.dx);
	uint16_t port = c.rw(bios, 0x63);
	c.out8(port, 0xE);
	c.out8((uint16_t)(port + 1), (uint8_t)(pos >> 8));
	c.out8(port, 0xF);
	c.out8((uint16_t)(port + 1), (uint8_t)pos);
}

// 20:08BD  Ctrl-Break seen (the callback set g_crtBreakFlag): the keyboard
// buffer emptied, "^C" and a new line, then Halt(255)
void checkBreak(Ctx &c, Regs &r) {
	if (!c.g8(g_crtBreakFlag))
		return;
	c.s8(g_crtBreakFlag, 0);
	for (;;) {
		r.ax = 0x100;
		if (c.intRegs(0x16, r) & F_ZF) // no key waiting
			break;
		r.ax = 0;
		c.intRegs(0x16, r);
	}
	for (uint8_t ch : {(uint8_t)'^', (uint8_t)'C', (uint8_t)0xD, (uint8_t)0xA})
		writeChar(c, r, ch);
	c.callFar(20, 0x0753); // CrtCtrlBreakHalt
}

// function CrtOpen(var f: Text): Integer   (20:0AD6), AssignCrt's open
// function: input (Reset) reads through CrtInput, everything else is made
// output (Rewrite, Append) through CrtOutput
void CrtOpen(Ctx &c) {
	Ptr f = c.argP(6);
	uint16_t inOut = CRT_INPUT, flush = CRT_CLOSE, close = CRT_CLOSE;
	if (c.rw(f, 2) != FM_INPUT) {
		c.ww(f, 2, FM_OUTPUT);
		inOut = flush = CRT_OUTPUT;
	}
	uint16_t cs = c.m.segSel[20];
	c.ww(f, 0x14, inOut);
	c.ww(f, 0x16, cs);
	c.ww(f, 0x18, flush);
	c.ww(f, 0x1A, cs);
	c.ww(f, 0x1C, close);
	c.ww(f, 0x1E, cs);
	c.cpu.set16(R_BX, flush);
	c.cpu.set16(R_CX, close);
	c.cpu.set16(R_DI, f.off);
	c.retW(0);
}

// function CrtOutput(var f: Text): Integer   (20:0BBB): the buffered
// characters to the screen (through the BIOS unless DirectVideo)
void CrtOutput(Ctx &c) {
	Regs r = c.entryRegs();
	Ptr f = c.argP(6);
	uint16_t n = c.rw(f, 8);
	c.ww(f, 8, 0);
	if (n) {
		Ptr buf = c.rp(f, 0xC);
		r.es = buf.sel;
		if (!c.g8(g_crtDirectVideo)) {
			for (uint16_t k = 0; k < n; k++)
				writeChar(c, r, c.rb(P(buf.sel, (uint16_t)(buf.off + k))));
		} else {
			directWrite(c, r, buf.sel, buf.off, n);
		}
	}
	checkBreak(c, r);
	c.cpu.loadSeg(S_ES, r.es);
	c.retW(0);
}

// function CrtClose(var f: Text): Integer   (20:0BEC)
void CrtClose(Ctx &c) { c.retW(0); }

Register reg({
	{"Delay", 20, 0x0A17, 2, FAR | NO_VERIFY, Delay},
	{"DelayLoop", 20, 0x0A35, 0, NEAR | NO_VERIFY, DelayLoop},
	{"CrtCtrlBreakHalt", 20, 0x0753, 0, FAR, CrtCtrlBreakHalt},
	{"CrtUnitInit", 20, 0x0760, 0, FAR, CrtUnitInit},
	{"CrtInit", 20, 0x0790, 0, NEAR, CrtInit},
	{"CrtSetMode", 20, 0x0804, 0, NEAR, CrtSetMode},
	{"CrtGetVideoState", 20, 0x0851, 0, NEAR, CrtGetVideoState},
	{"CrtTextMode", 20, 0x08E6, 2, FAR, CrtTextMode},
	{"AssignCrt", 20, 0x0AAB, 4, FAR, AssignCrt},
	{"CrtVideoInt", 20, 0x0D83, 0, NEAR, CrtVideoInt},
	{"CrtOpen", 20, 0x0AD6, 4, FAR | RET_AX, CrtOpen},
	{"CrtOutput", 20, 0x0BBB, 4, FAR | RET_AX, CrtOutput},
	{"CrtClose", 20, 0x0BEC, 4, FAR | RET_AX, CrtClose},
});

} // namespace
} // namespace native

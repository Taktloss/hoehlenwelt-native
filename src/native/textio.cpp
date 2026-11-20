// Borland Pascal runtime (segment 25): I/O errors, the range check and the
// text files (Assign, Reset/Rewrite, Close, Write, WriteLn).
//
// A text file is a TextRec; its driver functions (open, in/out, flush,
// close: far procedures taking the record) do the DOS side: the DOS driver
// of the System unit is at the end of this file (the game's Input and
// Output go to the Crt unit's driver right after start-up, so only its open
// function runs). The routines work in registers and leave them as the
// original does, so the state is a Regs (the drivers' registers come back
// into it where the original does not restore them).
#include "globals.h"
#include "native.h"

namespace native {
namespace {

// TextRec
constexpr uint16_t TR_MODE = 2, TR_BUFSIZE = 4, TR_BUFPOS = 8, TR_BUFEND = 0xA, TR_BUFPTR = 0xC;
constexpr uint16_t TR_OPEN = 0x10, TR_INOUT = 0x14, TR_FLUSH = 0x18, TR_CLOSE = 0x1C;
constexpr uint16_t FM_CLOSED = 0xD7B0, FM_INPUT = 0xD7B1, FM_OUTPUT = 0xD7B2;
// I/O errors
constexpr uint16_t ERR_NOT_ASSIGNED = 102, ERR_NOT_OPEN = 103, ERR_NOT_OUTPUT = 105;
constexpr uint16_t RUN_ERROR = 0x026D; // RunError(AX)

void setRegs(Ctx &c, const Regs &r) {
	c.cpu.set16(R_AX, r.ax);
	c.cpu.set16(R_BX, r.bx);
	c.cpu.set16(R_CX, r.cx);
	c.cpu.set16(R_DX, r.dx);
	c.cpu.set16(R_SI, r.si);
	c.cpu.set16(R_DI, r.di);
	c.cpu.loadSeg(S_ES, r.es);
}

void setZf(Ctx &c, bool z) { c.cpu.flags = (c.cpu.flags & ~(uint32_t)F_ZF) | (z ? (uint32_t)F_ZF : 0u); }

// a driver function of the text file ES:rec (the function's offset in the
// record): the registers as the driver leaves them, its error into
// InOutRes. True if it succeeded.
bool driver(Ctx &c, Regs &r, uint16_t rec, uint16_t func) {
	Ptr f = P(r.es, rec);
	setRegs(c, r);
	uint32_t res = c.callFarPtr(P(c.rw(f, func + 2), c.rw(f, func)), Args().w(r.es).w(rec));
	r.ax = (uint16_t)res;
	r.bx = (uint16_t)c.cpu.r[R_BX];
	r.cx = (uint16_t)c.cpu.r[R_CX];
	r.dx = (uint16_t)c.cpu.r[R_DX];
	r.si = (uint16_t)c.cpu.r[R_SI];
	r.di = (uint16_t)c.cpu.r[R_DI];
	r.es = c.cpu.s[S_ES].sel;
	if (r.ax)
		c.s16(g_inOutRes, r.ax);
	return r.ax == 0;
}

// 25:0706  the driver function at offset BX of ES:DI (DI and ES kept)
bool textCall(Ctx &c, Regs &r) {
	uint16_t di = r.di, es = r.es;
	bool ok = driver(c, r, r.di, r.bx);
	r.di = di;
	r.es = es;
	return ok;
}

// 25:0925 / 25:0933  ES:BX's in/out (write the buffer) or flush function
bool textInOut(Ctx &c, Regs &r) { return driver(c, r, r.bx, TR_INOUT); }
bool textFlush(Ctx &c, Regs &r) { return driver(c, r, r.bx, TR_FLUSH); }

// 25:0803  DX spaces into the output buffer of ES:BX, written out whenever
// it is full
void writePadding(Ctx &c, Regs &r) {
	if (c.g16(g_inOutRes))
		return;
	if (c.rw(P(r.es, r.bx), TR_MODE) != FM_OUTPUT) {
		c.s16(g_inOutRes, ERR_NOT_OUTPUT);
		return;
	}
	do {
		Ptr t = P(r.es, r.bx);
		r.di = c.rw(t, TR_BUFPOS);
		r.cx = (uint16_t)(c.rw(t, TR_BUFSIZE) - r.di); // room
		if (r.dx < r.cx)
			r.cx = r.dx;
		r.dx = (uint16_t)(r.dx - r.cx);
		r.si = c.rw(t, TR_BUFPTR);
		Ptr buf = P(c.rw(t, TR_BUFPTR + 2), r.si);
		r.ax = (uint16_t)((r.ax & 0xFF00) | ' ');
		for (; r.cx; r.cx--)
			c.wb(buf, r.di++, ' ');
		c.ww(t, TR_BUFPOS, r.di);
		if (r.di == c.rw(t, TR_BUFSIZE)) {
			uint16_t dx = r.dx, es = r.es, bx = r.bx;
			textInOut(c, r);
			r.dx = dx;
			r.es = es;
			r.bx = bx;
		}
	} while (r.dx);
}

// 25:0852  AX bytes from DX:SI into the output buffer of ES:BX, written
// out whenever it is full. ZF set unless an error stopped it.
bool writeBytes(Ctx &c, Regs &r) {
	if (c.g16(g_inOutRes))
		return false;
	if (c.rw(P(r.es, r.bx), TR_MODE) != FM_OUTPUT) {
		c.s16(g_inOutRes, ERR_NOT_OUTPUT);
		return false;
	}
	do {
		Ptr t = P(r.es, r.bx);
		r.di = c.rw(t, TR_BUFPOS);
		r.cx = (uint16_t)(c.rw(t, TR_BUFSIZE) - r.di);
		if (r.ax < r.cx)
			r.cx = r.ax;
		r.ax = (uint16_t)(r.ax - r.cx);
		Ptr buf = P(c.rw(t, TR_BUFPTR + 2), c.rw(t, TR_BUFPTR));
		for (; r.cx; r.cx--)
			c.wb(buf, r.di++, c.rb(P(r.dx, r.si++)));
		c.ww(t, TR_BUFPOS, r.di);
		if (r.di == c.rw(t, TR_BUFSIZE)) {
			Regs keep = r;
			textInOut(c, r);
			r.ax = keep.ax;
			r.dx = keep.dx;
			r.si = keep.si;
			r.es = keep.es;
			r.bx = keep.bx;
		}
	} while (r.ax);
	return true;
}

// function IOResult: Integer   (25:058A)
void SYS_IOResult(Ctx &c) {
	c.cpu.set16(R_AX, c.g16(g_inOutRes));
	c.s16(g_inOutRes, 0);
}

// 25:0591  {$I+}: a run-time error for a failed I/O
void SYS_IOCheck(Ctx &c) {
	if (c.g16(g_inOutRes)) {
		c.cpu.set16(R_AX, c.g16(g_inOutRes));
		c.jumpOut(RUN_ERROR);
	}
}

// 25:059F  {$R+}: DX:AX within the bounds at CS:DI of the caller (low,
// high: longints), else run-time error 201. Exit: SI = SP, ES = that CS.
void SYS_RangeCheckLong(Ctx &c) {
	uint16_t es = c.argW(4); // the caller's CS
	Ptr bounds = P(es, (uint16_t)c.cpu.r[R_DI]);
	int32_t v = (int32_t)(((uint32_t)c.cpu.dx() << 16) | c.cpu.ax());
	c.cpu.set16(R_SI, (uint16_t)c.cpu.r[R_SP]);
	c.cpu.loadSeg(S_ES, es);
	if (v < (int32_t)c.rd(bounds, 0) || v > (int32_t)c.rd(bounds, 4)) {
		c.cpu.set16(R_AX, 201);
		c.jumpOut(RUN_ERROR);
	}
}

// procedure Assign(var t: Text; name: string)   (25:05F2)
// The record closed, the 128-byte buffer inside it, the DOS driver's open
// function (25:112C), the name (at most 79 characters, up to a NUL)
// zero-terminated.
void SYS_AssignText(Ctx &c) {
	Regs r = c.entryRegs();
	r.bx = (uint16_t)c.cpu.r[R_SP];
	r.dx = 0;
	r.di = c.argW(10);
	r.es = c.argW(12);
	Ptr name = P(c.argW(8), c.argW(6));
	Ptr t = P(r.es, r.di);
	c.ww(t, 0, 0); // handle
	c.ww(t, TR_MODE, FM_CLOSED);
	c.ww(t, TR_BUFSIZE, 0x80);
	c.ww(t, 6, 0);
	c.ww(t, TR_BUFPOS, 0);
	c.ww(t, TR_BUFEND, 0);
	c.ww(t, TR_BUFPTR, (uint16_t)(r.di + 0x80));
	c.ww(t, TR_BUFPTR + 2, r.es);
	c.ww(t, TR_OPEN, 0x112C);
	c.ww(t, TR_OPEN + 2, c.m.segSel[25]);
	for (uint16_t k = TR_INOUT; k < 0x30; k += 2) // the other functions, the user data
		c.ww(t, k, 0);
	r.di += 0x30;
	r.si = name.off;
	uint8_t len = c.rb(P(name.sel, r.si++));
	r.cx = len < 0x4F ? len : 0x4F;
	while (r.cx) {
		uint8_t ch = c.rb(P(name.sel, r.si++));
		if (!ch)
			break;
		c.wb(P(r.es, r.di++), 0, ch);
		r.cx--;
	}
	c.wb(P(r.es, r.di++), 0, 0);
	r.ax = 0;
	setRegs(c, r);
}

// 25:067D  Reset (DX = fmInput) / Rewrite (fmOutput) of a text file: an
// open one closed first; the driver's open function, the record closed
// again if it fails.
void openText(Ctx &c, uint16_t mode) {
	Regs r = c.entryRegs();
	r.dx = mode;
	c.frame(0);
	r.di = c.argW(6);
	r.es = c.argW(8);
	r.ax = c.rw(P(r.es, r.di), TR_MODE);
	if (r.ax == FM_INPUT || r.ax == FM_OUTPUT) {
		c.callRegs(25, 0x06CA, true, r, Args().w(r.dx).w(r.es).w(r.di)); // SYS_CloseText (DX saved)
		r.dx = mode;
	} else if (r.ax != FM_CLOSED) {
		c.s16(g_inOutRes, ERR_NOT_ASSIGNED);
		setRegs(c, r);
		return;
	}
	r.ax = 0;
	Ptr t = P(r.es, r.di);
	c.ww(t, TR_MODE, r.dx);
	c.ww(t, TR_BUFPOS, 0);
	c.ww(t, TR_BUFEND, 0);
	r.bx = TR_OPEN;
	if (!textCall(c, r))
		c.ww(t, TR_MODE, FM_CLOSED);
	setRegs(c, r);
}

// procedure Reset(var t: Text)   (25:0670)
void SYS_ResetText(Ctx &c) { openText(c, FM_INPUT); }

// procedure Rewrite(var t: Text)   (25:0675)
void SYS_RewriteText(Ctx &c) { openText(c, FM_OUTPUT); }

// procedure Close(var t: Text)   (25:06CA)
// An output file's buffer written out first; the driver's close function.
void SYS_CloseText(Ctx &c) {
	Regs r = c.entryRegs();
	r.ax = (uint16_t)((r.ax & 0xFF00) | 1); // close (not just flush)
	c.frame(0);
	r.di = c.argW(6);
	r.es = c.argW(8);
	uint16_t mode = c.rw(P(r.es, r.di), TR_MODE);
	if (mode != FM_INPUT && mode != FM_OUTPUT) {
		c.s16(g_inOutRes, ERR_NOT_OPEN);
		setRegs(c, r);
		return;
	}
	if (mode == FM_OUTPUT) {
		uint16_t ax = r.ax;
		r.bx = TR_INOUT;
		textCall(c, r);
		r.ax = ax;
	}
	if (r.ax & 0xFF) {
		r.bx = TR_CLOSE;
		textCall(c, r);
		c.ww(P(r.es, r.di), TR_MODE, FM_CLOSED);
	}
	setRegs(c, r);
}

// 25:0706  the driver function at offset BX of the text file ES:DI; ZF if
// it succeeded
void SYS_TextCall(Ctx &c) {
	Regs r = c.entryRegs();
	bool ok = textCall(c, r);
	setRegs(c, r);
	setZf(c, ok);
}

// 25:0803  (registered for its callers outside: see writePadding)
void TextWritePadding(Ctx &c) {
	Regs r = c.entryRegs();
	writePadding(c, r);
	setRegs(c, r);
}

// 25:0852  (see writeBytes)
void TextWriteBytes(Ctx &c) {
	Regs r = c.entryRegs();
	bool z = writeBytes(c, r);
	setRegs(c, r);
	setZf(c, z);
}

// procedure WriteLn(var t: Text)   (25:08E9): CR LF, flushed if the file
// has a flush function (the console)
void SYS_WriteLn(Ctx &c) {
	Regs r = c.entryRegs();
	c.frame(0);
	r.bx = c.argW(6);
	r.es = c.argW(8);
	r.ax = 2;
	r.si = 0x15A; // "\r\n"
	r.dx = c.m.segSel[26];
	if (writeBytes(c, r) && c.rw(P(r.es, r.bx), TR_FLUSH + 2))
		textFlush(c, r);
	setRegs(c, r);
}

// 25:090A  the end of a Write: flushed if the file has a flush function
void SYS_WriteEnd(Ctx &c) {
	Regs r = c.entryRegs();
	c.frame(0);
	r.bx = c.argW(6);
	r.es = c.argW(8);
	if (c.rw(P(r.es, r.bx), TR_FLUSH + 2) && !c.g16(g_inOutRes))
		textFlush(c, r);
	setRegs(c, r);
}

// 25:0925 / 25:0933  (see textInOut / textFlush)
void SYS_TextInOut(Ctx &c) {
	Regs r = c.entryRegs();
	textInOut(c, r);
	setRegs(c, r);
}
void SYS_TextFlush(Ctx &c) {
	Regs r = c.entryRegs();
	textFlush(c, r);
	setRegs(c, r);
}

// procedure Write(var t: Text; ch: Char : width)   (25:0987)
void SYS_WriteChar(Ctx &c) {
	Regs r = c.entryRegs();
	c.frame(0);
	r.bx = c.argW(10);
	r.es = c.argW(12);
	r.dx = (uint16_t)(c.argW(6) - 1);
	if ((int16_t)c.argW(6) > 1) // right-aligned
		writePadding(c, r);
	if (!c.g16(g_inOutRes)) {
		Ptr t = P(r.es, r.bx);
		if (c.rw(t, TR_MODE) != FM_OUTPUT) {
			c.s16(g_inOutRes, ERR_NOT_OUTPUT);
		} else {
			c.ww(t, TR_BUFPOS, (uint16_t)(c.rw(t, TR_BUFPOS) + 1));
			r.di = c.rw(t, TR_BUFPOS);
			r.dx = c.rw(t, TR_BUFSIZE);
			r.bx = c.rw(t, TR_BUFPTR);
			r.es = c.rw(t, TR_BUFPTR + 2);
			r.ax = (uint16_t)((r.ax & 0xFF00) | c.argB(8));
			c.wb(P(r.es, (uint16_t)(r.bx + r.di - 1)), 0, (uint8_t)r.ax);
			if (r.di == r.dx) { // full
				r.bx = c.argW(10);
				r.es = c.argW(12);
				textInOut(c, r);
			}
		}
	}
	setRegs(c, r);
}

// procedure Write(var t: Text; s: string : width)   (25:0A0D)
void SYS_WriteStr(Ctx &c) {
	Regs r = c.entryRegs();
	c.frame(0);
	Ptr s = P(c.argW(10), c.argW(8));
	r.ax = c.rb(s);
	r.bx = c.argW(12);
	r.es = c.argW(14);
	r.dx = (uint16_t)(c.argW(6) - r.ax);
	if ((int16_t)c.argW(6) > (int16_t)r.ax) { // right-aligned
		uint16_t ax = r.ax;
		writePadding(c, r);
		r.ax = ax;
	}
	if (r.ax) {
		r.si = (uint16_t)(s.off + 1);
		r.dx = s.sel;
		writeBytes(c, r);
	}
	setRegs(c, r);
}

// procedure Write(var t: Text; v: Longint : width)   (25:0A95)
void SYS_WriteLong(Ctx &c) {
	Regs r = c.entryRegs();
	uint16_t bp = c.frame(0x20).off;
	r.ax = c.argW(8);
	r.dx = c.argW(10);
	r.di = bp; // the digits end here
	r.es = c.cpu.s[S_SS].sel;
	c.callRegs(25, 0x1A89, false, r); // SYS_LongToDec: CX digits at ES:DI
	r.bx = c.argW(12);
	r.es = c.argW(14);
	r.dx = (uint16_t)(c.argW(6) - r.cx);
	if ((int16_t)c.argW(6) > (int16_t)r.cx) {
		uint16_t cx = r.cx, di = r.di;
		writePadding(c, r);
		r.di = di;
		r.cx = cx;
	}
	r.ax = r.cx;
	r.si = r.di;
	r.dx = c.cpu.s[S_SS].sel;
	writeBytes(c, r);
	setRegs(c, r);
}

// ---- the DOS driver of text files (what Assign installs). Each leaves the
// registers as the original does (the callers keep them).

constexpr uint16_t FM_INOUT = 0xD7B3; // Append
constexpr uint16_t DRV_READ = 0x0717, DRV_WRITE = 0x0747, DRV_WRITE_DEVICE = 0x076C, DRV_CLOSE = 0x078C;
constexpr uint16_t ERR_DISK_WRITE = 101;

bool carry(uint16_t flags) { return flags & F_CF; }

// 25:11B9  Append: to the file's end, and back before a ^Z in its last 128
// bytes (truncated there)
void appendSeek(Ctx &c, Regs &r, Ptr t) {
	r.dx = 0;
	r.cx = 0;
	r.bx = c.rw(t, 0);
	r.ax = 0x4202;
	c.intRegs(0x21, r);
	uint32_t at = ((uint32_t)r.dx << 16 | r.ax);
	at = at >= 0x80 ? at - 0x80 : 0;
	r.cx = (uint16_t)(at >> 16);
	r.dx = (uint16_t)at;
	r.bx = c.rw(t, 0);
	r.ax = 0x4200;
	c.intRegs(0x21, r);
	r.dx = (uint16_t)(t.off + 0x80);
	r.cx = 0x80;
	r.bx = c.rw(t, 0);
	r.ax = (uint16_t)((r.ax & 0xFF) | 0x3F00);
	if (carry(c.intRegs(0x21, r)))
		r.ax = 0;
	for (r.bx = 0; r.bx != r.ax; r.bx++) {
		if (c.rb(t, 0x80 + r.bx) != 0x1A)
			continue;
		r.dx = (uint16_t)(r.bx - r.ax);
		r.cx = 0xFFFF;
		r.bx = c.rw(t, 0);
		r.ax = 0x4202;
		c.intRegs(0x21, r);
		r.cx = 0;
		r.bx = c.rw(t, 0);
		r.ax = (uint16_t)((r.ax & 0xFF) | 0x4000);
		c.intRegs(0x21, r);
		break;
	}
}

void driverExit(Ctx &c, const Regs &r) {
	c.cpu.set16(R_BX, r.bx);
	c.cpu.set16(R_CX, r.cx);
	c.cpu.set16(R_DX, r.dx);
	c.cpu.set16(R_DI, r.di);
	c.cpu.loadSeg(S_ES, r.es);
	c.retW(r.ax);
}

// function TextOpen(var t: Text): Integer   (25:112C), Assign's open
// function: the file opened (Reset), created (Rewrite) or opened for
// writing (Append); no name = standard input/output. Input reads through
// TextRead, output through TextWrite, or TextWriteDevice (flushed after
// every Write) on a character device.
void TextOpen(Ctx &c) {
	Regs r = c.entryRegs();
	r.bx = (uint16_t)c.cpu.r[R_SP];
	Ptr t = c.argP(6);
	r.ds = t.sel;
	r.di = t.off;
	r.cx = 0;
	c.ww(t, 0, 0);
	uint16_t mode = c.rw(t, TR_MODE);
	r.ax = 0x3D00; // open, read only
	if (mode != FM_INPUT) {
		r.ax = 0x3D02; // open, read/write
		c.ww(t, 0, 1); // standard output
		if (mode != FM_INOUT)
			r.ax = 0x3C02; // create
	}
	if (c.rb(t, 0x30)) {
		r.dx = (uint16_t)(t.off + 0x30);
		if (carry(c.intRegs(0x21, r))) {
			driverExit(c, r);
			return;
		}
		c.ww(t, 0, r.ax);
	}
	uint16_t seg = c.m.segSel[25];
	r.ax = DRV_READ;
	r.dx = seg;
	r.cx = 0;
	r.bx = 0;
	if (mode != FM_INPUT) {
		r.bx = c.rw(t, 0);
		r.ax = 0x4400; // device information
		c.intRegs(0x21, r);
		bool device = r.dx & 0x80;
		r.ax = DRV_WRITE_DEVICE;
		r.dx = seg;
		r.cx = r.ax;
		r.bx = r.dx;
		if (!device) {
			if (mode == FM_INOUT)
				appendSeek(c, r, t);
			r.ax = DRV_WRITE;
			r.dx = seg;
			r.cx = 0;
			r.bx = 0;
		}
		c.ww(t, TR_MODE, FM_OUTPUT);
	}
	c.ww(t, TR_INOUT, r.ax);
	c.ww(t, TR_INOUT + 2, r.dx);
	c.ww(t, TR_FLUSH, r.cx);
	c.ww(t, TR_FLUSH + 2, r.bx);
	c.ww(t, TR_CLOSE, DRV_CLOSE);
	c.ww(t, TR_CLOSE + 2, seg);
	r.ax = 0;
	driverExit(c, r);
}

// function TextRead(var t: Text): Integer   (25:0717): the buffer filled
void TextRead(Ctx &c) {
	Regs r = c.entryRegs();
	Ptr t = c.argP(6);
	r.es = t.sel;
	r.di = t.off;
	Ptr buf = c.rp(t, TR_BUFPTR);
	r.ds = buf.sel;
	r.dx = buf.off;
	r.cx = c.rw(t, TR_BUFSIZE);
	r.bx = c.rw(t, 0);
	r.ax = (uint16_t)((r.ax & 0xFF) | 0x3F00);
	if (carry(c.intRegs(0x21, r))) {
		c.ww(t, TR_BUFEND, 0);
	} else {
		c.ww(t, TR_BUFEND, r.ax);
		r.ax = 0;
	}
	c.ww(t, TR_BUFPOS, 0);
	r.es = t.sel;
	r.di = t.off;
	driverExit(c, r);
}

// the buffer written out (TextWrite 25:0747: all of it or error 101;
// TextWriteDevice 25:076C: no check of the count)
void textWrite(Ctx &c, bool device) {
	Regs r = c.entryRegs();
	Ptr t = c.argP(6);
	r.es = t.sel;
	r.di = t.off;
	Ptr buf = c.rp(t, TR_BUFPTR);
	r.ds = buf.sel;
	r.dx = buf.off;
	r.cx = c.rw(t, TR_BUFPOS);
	c.ww(t, TR_BUFPOS, 0);
	r.bx = c.rw(t, 0);
	r.ax = (uint16_t)((r.ax & 0xFF) | 0x4000);
	if (!carry(c.intRegs(0x21, r))) {
		if (device)
			r.ax = 0;
		else
			r.ax = r.ax == r.cx ? 0 : ERR_DISK_WRITE;
	}
	r.es = t.sel;
	r.di = t.off;
	driverExit(c, r);
}

// function TextWrite(var t: Text): Integer   (25:0747)
void TextWrite(Ctx &c) { textWrite(c, false); }

// function TextWriteDevice(var t: Text): Integer   (25:076C)
void TextWriteDevice(Ctx &c) { textWrite(c, true); }

// function TextClose(var t: Text): Integer   (25:078C): the handle closed
// unless it is one of DOS's standard handles (0 to 4)
void TextClose(Ctx &c) {
	Regs r = c.entryRegs();
	Ptr t = c.argP(6);
	r.es = t.sel;
	r.di = t.off;
	r.bx = c.rw(t, 0);
	if (r.bx > 4) {
		r.ax = (uint16_t)((r.ax & 0xFF) | 0x3E00);
		if (!carry(c.intRegs(0x21, r)))
			r.ax = 0;
	} else {
		r.ax = 0;
	}
	r.es = t.sel;
	r.di = t.off;
	c.cpu.set16(R_BX, r.bx);
	c.cpu.set16(R_DI, r.di);
	c.cpu.loadSeg(S_ES, r.es);
	c.retW(r.ax);
}

Register reg({
	{"TextOpen", 25, 0x112C, 4, FAR | RET_AX, TextOpen},
	{"TextRead", 25, 0x0717, 4, FAR | RET_AX, TextRead},
	{"TextWrite", 25, 0x0747, 4, FAR | RET_AX, TextWrite},
	{"TextWriteDevice", 25, 0x076C, 4, FAR | RET_AX, TextWriteDevice},
	{"TextClose", 25, 0x078C, 4, FAR | RET_AX, TextClose},
	{"SYS_IOResult", 25, 0x058A, 0, FAR, SYS_IOResult},
	{"SYS_IOCheck", 25, 0x0591, 0, FAR, SYS_IOCheck},
	{"SYS_RangeCheckLong", 25, 0x059F, 0, FAR, SYS_RangeCheckLong},
	{"SYS_AssignText", 25, 0x05F2, 8, FAR, SYS_AssignText},
	{"SYS_ResetText", 25, 0x0670, 4, FAR, SYS_ResetText},
	{"SYS_RewriteText", 25, 0x0675, 4, FAR, SYS_RewriteText},
	{"SYS_CloseText", 25, 0x06CA, 4, FAR, SYS_CloseText},
	{"SYS_TextCall", 25, 0x0706, 0, NEAR, SYS_TextCall},
	{"TextWritePadding", 25, 0x0803, 0, NEAR, TextWritePadding},
	{"TextWriteBytes", 25, 0x0852, 0, NEAR, TextWriteBytes},
	{"SYS_WriteLn", 25, 0x08E9, 4, FAR, SYS_WriteLn},
	{"SYS_WriteEnd", 25, 0x090A, 4, FAR, SYS_WriteEnd},
	{"SYS_TextInOut", 25, 0x0925, 0, NEAR, SYS_TextInOut},
	{"SYS_TextFlush", 25, 0x0933, 0, NEAR, SYS_TextFlush},
	{"SYS_WriteChar", 25, 0x0987, 4, FAR, SYS_WriteChar},
	{"SYS_WriteStr", 25, 0x0A0D, 6, FAR, SYS_WriteStr},
	{"SYS_WriteLong", 25, 0x0A95, 6, FAR, SYS_WriteLong},
});

} // namespace
} // namespace native

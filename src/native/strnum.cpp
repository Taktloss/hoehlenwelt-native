// Borland Pascal runtime (segment 25): strings and numbers (Delete, set
// membership, Randomize, Str and Val of longints, Move, FillChar).
// Register results as the original leaves them where callers read them.
#include "globals.h"
#include "native.h"

namespace native {
namespace {

// procedure Delete(var s: string; index, count: Integer)   (25:0F5D)
// Through two copies on the stack: s[1..index-1] + s[index+count..].
void SYS_Delete(Ctx &c) {
	uint16_t es = c.cpu.s[S_ES].sel;
	uint16_t bp = c.frame(0x200).off;
	int16_t count = (int16_t)c.argW(6), index = (int16_t)c.argW(8);
	Ptr s = P(c.argW(12), c.argW(10));
	if (count > 0 && index > 0 && index <= 0xFF) {
		if (count > 0xFF)
			c.setArgW(6, count = 0xFF);
		Ptr head = c.ss((uint16_t)(bp - 0x100)), tail = c.ss((uint16_t)(bp - 0x200));
		c.callFar(25, 0x0DF3, Args().p(head).p(s).w(1).w((uint16_t)(index - 1))); // SYS_Copy
		c.callFar(25, 0x0DF3, Args().p(tail).p(s).w((uint16_t)(index + count)).w(0xFF));
		c.callFar(25, 0x0E34, Args().p(head).p(tail)); // SYS_StrConcat
		c.callFar(25, 0x0DCF, Args().p(head).p(s).w(0xFF)); // SYS_StrStore
	}
	c.cpu.loadSeg(S_ES, es);
}

// 25:1081  set membership: element AL in a set stored from byte DH on, DL
// bytes long, AH = 1. In range: DX the byte, AL the bit mask (CL the bit,
// CH the byte); else DX:AX = 0 (no bit).
void SYS_InSet(Ctx &c) {
	uint16_t ax = c.cpu.ax(), dx = c.cpu.dx();
	uint8_t al = (uint8_t)ax, ah = (uint8_t)(ax >> 8), dl = (uint8_t)dx, dh = (uint8_t)(dx >> 8);
	uint8_t byte = (uint8_t)((al >> 3) - dh);
	uint8_t cl = 3;
	if ((al >> 3) < dh || byte >= dl) {
		ax = (int16_t)ax < 0 ? 0xFFFF : 0; // cwd; xchg
		dx = 0;
	} else {
		dx = byte;
		cl = al & 7;
		al = (uint8_t)(ah << cl | ah >> ((8 - cl) & 7)); // rol
		ax = (uint16_t)(ah << 8 | al);
	}
	c.cpu.set16(R_AX, ax);
	c.cpu.set16(R_DX, dx);
	c.cpu.set16(R_CX, (uint16_t)(byte << 8 | cl));
}

// procedure Randomize   (25:1A7C): RandSeed from the time of day
void SYS_Randomize(Ctx &c) {
	Regs r = c.entryRegs();
	r.ax = (uint16_t)((r.ax & 0xFF) | 0x2C00);
	c.intRegs(0x21, r);
	c.s16(g_randSeed, r.cx); // seconds, hundredths
	c.s16(g_randSeed + 2, r.dx); // hours, minutes
	c.cpu.set16(R_AX, r.ax);
	c.cpu.set16(R_CX, r.cx);
	c.cpu.set16(R_DX, r.dx);
}

// 25:1A89  DX:AX in decimal, the digits ending before ES:DI. Exit: DI the
// first character, CX the length, AX = BX = DX = 0, SI = 10.
void SYS_LongToDec(Ctx &c) {
	int32_t v = (int32_t)(((uint32_t)c.cpu.dx() << 16) | c.cpu.ax());
	uint16_t es = c.cpu.s[S_ES].sel, end = (uint16_t)c.cpu.r[R_DI], di = end;
	uint32_t n = v < 0 ? 0u - (uint32_t)v : (uint32_t)v;
	uint8_t digit;
	do {
		digit = (uint8_t)(n % 10);
		n /= 10;
		c.wb(P(es, --di), 0, (uint8_t)('0' + digit));
	} while (n);
	if (v < 0)
		c.wb(P(es, --di), 0, '-');
	c.cpu.set16(R_AX, 0);
	c.cpu.set16(R_BX, 0);
	c.cpu.set16(R_DX, 0);
	c.cpu.set16(R_SI, 10);
	c.cpu.set16(R_DI, di);
	c.cpu.set16(R_CX, (uint16_t)(end - di));
}

// procedure Str(v: Longint : width; var s: string)   (25:1B6C)
// Right-aligned in width (at most the string's size).
void SYS_StrLong(Ctx &c) {
	uint16_t bp = c.frame(0x20).off;
	c.cpu.set16(R_AX, c.argW(14));
	c.cpu.set16(R_DX, c.argW(16));
	c.cpu.set16(R_DI, bp);
	uint16_t es = c.cpu.s[S_ES].sel;
	c.cpu.loadSeg(S_ES, c.cpu.s[S_SS].sel);
	SYS_LongToDec(c);
	c.cpu.loadSeg(S_ES, es);
	Ptr digits = c.ss((uint16_t)c.cpu.r[R_DI]);
	int16_t len = (int16_t)c.cpu.r[R_CX];
	int16_t size = (int16_t)c.argW(6), width = (int16_t)c.argW(12);
	Ptr s = P(c.argW(10), c.argW(8));
	if (width > size)
		width = size;
	if (len > size)
		len = size;
	if (width < len)
		width = len;
	c.wb(s, 0, (uint8_t)width);
	uint16_t at = 1;
	for (int16_t k = 0; k < width - len; k++)
		c.wb(s, at++, ' ');
	for (int16_t k = 0; k < len; k++)
		c.wb(s, at++, c.rb(digits, k));
	uint16_t pad = (uint16_t)(width - len);
	c.cpu.set16(R_AX, pad ? (uint16_t)((pad & 0xFF00) | ' ') : 0); // AL the padding character
	c.cpu.set16(R_CX, 0);
	c.cpu.set16(R_DX, (uint16_t)size);
	c.cpu.set16(R_SI, (uint16_t)(digits.off + len));
	c.cpu.set16(R_DI, (uint16_t)(s.off + at));
	c.cpu.loadSeg(S_ES, s.sel);
}

// 25:1AC5  CX characters at ES:DI as a longint: an optional sign, decimal
// digits or '$' and hex digits. CF on overflow or a bad character (DI at
// it, CX left); DX:AX the value.
bool parseLong(Ctx &c, uint16_t &cx, uint16_t &di, uint32_t &value) {
	uint16_t es = c.cpu.s[S_ES].sel;
	uint32_t v = 0;
	bool negative = false;
	value = 0;
	if (!cx)
		return false;
	uint8_t ch = c.rb(P(es, di));
	if (ch == '+' || ch == '-') {
		negative = ch == '-';
		di++;
		if (!--cx)
			return false;
	}
	if (c.rb(P(es, di)) == '$') { // hex
		di++;
		if (!--cx)
			return false;
		for (;;) {
			uint8_t d = c.rb(P(es, di));
			if (d >= 'a')
				d -= 0x20;
			if (d >= '0' && d <= '9')
				d -= '0';
			else if (d >= 'A' && d <= 'F')
				d -= 'A' - 10;
			else
				break; // to the end check below
			for (int k = 0; k < 4; k++) {
				bool out = v >> 31;
				v <<= 1;
				value = v;
				if (out)
					return false;
			}
			v |= d;
			di++;
			if (!--cx) {
				value = negative ? 0u - v : v;
				return true;
			}
		}
	} else {
		while (cx) {
			uint8_t d = (uint8_t)(c.rb(P(es, di)) - '0');
			if (d > 9)
				break;
			if (v >> 28) { // test dh, 0F0h
				value = v;
				return false;
			}
			v = v * 10 + d;
			di++;
			cx--;
		}
	}
	value = v;
	if (!v)
		return true;
	if (negative)
		value = v = 0u - v;
	return !(((negative ? 0xFFFFu : 0u) ^ (v >> 16)) & 0x8000); // the sign as wanted
}

// procedure Val(s: string; var v: Longint; var code: Integer)   (25:1BB7)
// Leading blanks skipped; code 0 or the position of the error (v = 0).
void SYS_Val(Ctx &c) {
	c.frame(0);
	Ptr s = P(c.argW(12), c.argW(10));
	uint16_t cx = c.rb(s), di = (uint16_t)(s.off + 1);
	while (cx && c.rb(P(s.sel, di)) == ' ') {
		di++;
		cx--;
	}
	uint16_t es = c.cpu.s[S_ES].sel;
	c.cpu.loadSeg(S_ES, s.sel);
	uint32_t v;
	bool ok = parseLong(c, cx, di, v);
	if (!ok || cx) {
		cx = (uint16_t)(di - s.off);
		v = 0;
	}
	c.cpu.loadSeg(S_ES, es);
	c.ww(P(c.argW(8), c.argW(6)), 0, cx);
	c.cpu.set16(R_AX, (uint16_t)v);
	c.cpu.set16(R_DX, (uint16_t)(v >> 16));
	c.cpu.set16(R_CX, cx);
	c.cpu.set16(R_DI, c.argW(6));
	c.cpu.loadSeg(S_ES, c.argW(8));
}

// procedure Move(const src; var dst; count: Word)   (25:1BE8), backwards
// when the areas overlap that way
void MoveBytes(Ctx &c) {
	Ptr src = P(c.argW(14), c.argW(12)), dst = P(c.argW(10), c.argW(8));
	uint16_t n = c.argW(6);
	if (src.off < dst.off) {
		for (uint16_t k = n; k--;)
			c.wb(dst, k, c.rb(src, k));
	} else {
		for (uint16_t k = 0; k < n; k++)
			c.wb(dst, k, c.rb(src, k));
	}
	c.cpu.loadSeg(S_ES, dst.sel);
}

// procedure FillChar(var x; count: Word; value: Byte)   (25:1C0C)
void SYS_FillChar(Ctx &c) {
	Ptr dst = P(c.argW(12), c.argW(10));
	uint16_t n = c.argW(8);
	uint8_t v = c.argB(6);
	for (uint16_t k = 0; k < n; k++)
		c.wb(dst, k, v);
	c.cpu.set16(R_AX, (uint16_t)((c.cpu.ax() & 0xFF00) | v));
	c.cpu.set16(R_CX, 0);
	c.cpu.set16(R_DI, (uint16_t)(dst.off + n));
	c.cpu.loadSeg(S_ES, dst.sel);
}

Register reg({
	{"SYS_Delete", 25, 0x0F5D, 8, FAR, SYS_Delete},
	{"SYS_InSet", 25, 0x1081, 0, FAR, SYS_InSet},
	{"SYS_Randomize", 25, 0x1A7C, 0, FAR, SYS_Randomize},
	{"SYS_LongToDec", 25, 0x1A89, 0, NEAR, SYS_LongToDec},
	{"SYS_StrLong", 25, 0x1B6C, 12, FAR, SYS_StrLong},
	{"SYS_Val", 25, 0x1BB7, 8, FAR, SYS_Val},
	{"MoveBytes", 25, 0x1BE8, 10, FAR, MoveBytes},
	{"SYS_FillChar", 25, 0x1C0C, 8, FAR, SYS_FillChar},
});

} // namespace
} // namespace native

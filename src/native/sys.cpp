// Borland Pascal 7 System unit (segment 25): memory, string and longint
// helpers. Register-convention helpers (LongMul, LongDivMod, ...) take their
// operands in DX:AX / BX:CX like the originals.
#include "native.h"
#include "game.h"
#include "globals.h"

namespace native {
namespace {

// byte copy with the semantics of "cld; rep movsb" (forward, 16-bit offsets)
void movsb(Ctx &c, Ptr dst, Ptr src, uint16_t n) {
	if (!n)
		return;
	uint32_t d = c.lin(dst), s = c.lin(src);
	bool wraps = (uint32_t)dst.off + n > 0x10000 || (uint32_t)src.off + n > 0x10000;
	bool overlapFwd = d > s && d < s + n; // forward copy replicates the source
	if (!wraps && !overlapFwd && d + n <= Machine::MEM_SIZE && s + n <= Machine::MEM_SIZE) {
		memmove(&c.m.mem[d], &c.m.mem[s], n);
		return;
	}
	for (uint16_t i = 0; i < n; i++)
		c.wb(dst, i, c.rb(src, i));
}

// procedure Move(var Source, Dest; Count: Word)
void Move(Ctx &c) {
	movsb(c, c.argP(8), c.argP(12), c.argW(6));
}

// DX:AX := DX:AX * BX:CX
void LongMul(Ctx &c) {
	int32_t a = (int32_t)(c.cpu.ax() | ((uint32_t)c.cpu.dx() << 16));
	int32_t b = (int32_t)(c.cpu.cx() | ((uint32_t)c.cpu.bx() << 16));
	c.retD((uint32_t)((int64_t)a * b));
}

// DX:AX := DX:AX div BX:CX, BX:CX := DX:AX mod BX:CX
void LongDivMod(Ctx &c) {
	int32_t a = (int32_t)(c.cpu.ax() | ((uint32_t)c.cpu.dx() << 16));
	int32_t b = (int32_t)(c.cpu.cx() | ((uint32_t)c.cpu.bx() << 16));
	if (b == 0 || (a == INT32_MIN && b == -1)) {
		c.callOriginal(); // runtime error 200 / divide fault
		return;
	}
	int32_t q = a / b, r = a % b;
	c.retD((uint32_t)q);
	c.cpu.set16(R_CX, (uint16_t)r);
	c.cpu.set16(R_BX, (uint16_t)((uint32_t)r >> 16));
}

void LongShr(Ctx &c) {
	uint32_t v = c.cpu.ax() | ((uint32_t)c.cpu.dx() << 16);
	int n = c.cpu.cl() & 31;
	if (n > 16) {
		c.callOriginal(); // 16-bit shrd with a count above 16
		return;
	}
	c.retD(v >> n);
}

void LongShl(Ctx &c) {
	uint32_t v = c.cpu.ax() | ((uint32_t)c.cpu.dx() << 16);
	int n = c.cpu.cl() & 31;
	if (n > 16) {
		c.callOriginal();
		return;
	}
	c.retD(v << n);
}

// load string src into the temporary at [sp+8] (left on the stack)
void StrLoad(Ctx &c) {
	Ptr dst = c.argP(10), src = c.argP(6);
	movsb(c, dst, src, (uint16_t)(c.rb(src) + 1));
}

// dest := src, truncated to maxLen
void StrStore(Ctx &c) {
	Ptr src = c.argP(12), dst = c.argP(8);
	uint8_t maxLen = (uint8_t)c.argW(6);
	uint8_t n = std::min(c.rb(src), maxLen);
	c.wb(dst, 0, n);
	movsb(c, dst + 1, src + 1, n);
}

// temporary at [sp+12] := Copy(src, index, count)
void Copy(Ctx &c) {
	Ptr dst = c.argP(14), src = c.argP(10);
	int16_t index = c.argI(8), count = c.argI(6);
	uint16_t len = c.rb(src);
	uint16_t idx = index > 0 ? (uint16_t)index : 1;
	uint16_t n = 0;
	if (len >= idx) {
		n = (uint16_t)(len - idx + 1);
		uint16_t cnt = count < 0 ? 0 : (uint16_t)count;
		if (n > cnt)
			n = cnt;
	}
	c.wb(dst, 0, (uint8_t)n);
	movsb(c, dst + 1, src + idx, n);
}

// temporary at [sp+8] := temporary + src (at most 255 characters)
void StrConcat(Ctx &c) {
	Ptr dst = c.argP(10), src = c.argP(6);
	uint8_t dlen = c.rb(dst), slen = c.rb(src);
	uint8_t n = slen;
	if (dlen + slen > 255) {
		c.wb(dst, 0, 255);
		n = (uint8_t)~dlen;
	} else {
		c.wb(dst, 0, (uint8_t)(dlen + slen));
	}
	movsb(c, dst + (1 + dlen), src + 1, n);
}

// function Pos(Substr, S: String): Byte
void Pos(Ctx &c) {
	std::string s = c.pstr(c.argP(6)), sub = c.pstr(c.argP(10));
	uint16_t r = 0;
	if (!sub.empty() && sub.size() <= s.size()) {
		size_t p = s.find(sub);
		if (p != std::string::npos)
			r = (uint16_t)(p + 1);
	}
	c.retW(r);
}

// compare s1 with s2, result in the flags (like "cmp s1, s2")
void StrCmp(Ctx &c) {
	Ptr s1 = c.argP(10), s2 = c.argP(6);
	uint8_t l1 = c.rb(s1), l2 = c.rb(s2);
	int n = std::min(l1, l2);
	for (int i = 1; i <= n; i++) {
		uint8_t a = c.rb(s1, i), b = c.rb(s2, i);
		if (a != b) {
			c.cpu.cmpFlags(1, a, b);
			return;
		}
	}
	c.cpu.cmpFlags(1, l1, l2);
}

// temporary at [sp+6] := Ch
void CharToStr(Ctx &c) {
	Ptr dst = c.argP(8);
	c.wb(dst, 0, 1);
	c.wb(dst, 1, c.argB(6));
}

// function Random(n: Word): Word   (25:19E7)
// RandSeed (DS:0126) := RandSeed * $08088405 + 1; result = RandSeed * n shr 32
void Random(Ctx &c) {
	uint32_t seed = c.g32(g_randSeed) * 0x08088405u + 1;
	c.s32(g_randSeed, seed);
	c.retW((uint16_t)(((uint64_t)seed * c.argW(6)) >> 32));
}

Register reg({
	{"SYS_Random", 25, 0x19E7, 2, FAR | RET_AX, Random},
	{"SYS_Move", 25, 0x0C88, 10, FAR, Move},
	{"SYS_LongMul", 25, 0x0CA0, 0, FAR | RET_DXAX, LongMul},
	{"SYS_LongDivMod", 25, 0x0CDD, 0, FAR | RET_DXAX | RET_BXCX, LongDivMod},
	{"SYS_LongShr", 25, 0x0D83, 0, FAR | RET_DXAX, LongShr},
	{"SYS_LongShl", 25, 0x0D9C, 0, FAR | RET_DXAX, LongShl},
	{"SYS_StrLoad", 25, 0x0DB5, 4, FAR, StrLoad},
	{"SYS_StrStore", 25, 0x0DCF, 10, FAR, StrStore},
	{"SYS_Copy", 25, 0x0DF3, 8, FAR, Copy},
	{"SYS_StrConcat", 25, 0x0E34, 4, FAR, StrConcat},
	{"SYS_Pos", 25, 0x0E60, 8, FAR | RET_AX, Pos},
	{"SYS_StrCmp", 25, 0x0EA6, 8, FAR | RET_FLAGS, StrCmp},
	{"SYS_CharToStr", 25, 0x0ED1, 2, FAR, CharToStr},
});

} // namespace
} // namespace native

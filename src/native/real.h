// Turbo Pascal 6-byte reals, computed by the original runtime (segment 25)
// until the real arithmetic is ported. A real travels in AX:BX:DX (low to
// high word), the second operand in CX:SI:DI.
#pragma once
#include "native.h"

namespace native {

struct Real48 {
	uint16_t lo = 0, mid = 0, hi = 0;
	bool operator==(const Real48 &o) const { return lo == o.lo && mid == o.mid && hi == o.hi; }
};

inline Real48 realCall(Ctx &c, uint16_t off, Real48 a, Real48 b = {}) {
	c.cpu.set16(R_AX, a.lo);
	c.cpu.set16(R_BX, a.mid);
	c.cpu.set16(R_DX, a.hi);
	c.cpu.set16(R_CX, b.lo);
	c.cpu.set16(R_SI, b.mid);
	c.cpu.set16(R_DI, b.hi);
	c.callFar(25, off);
	return {c.cpu.ax(), (uint16_t)c.cpu.r[R_BX], c.cpu.dx()};
}

inline Real48 realFromLong(Ctx &c, int32_t v) {
	c.cpu.set16(R_AX, (uint16_t)v);
	c.cpu.set16(R_DX, (uint16_t)((uint32_t)v >> 16));
	c.callFar(25, 0x154E); // SYS_LongToReal
	return {c.cpu.ax(), (uint16_t)c.cpu.r[R_BX], c.cpu.dx()};
}
inline Real48 realAdd(Ctx &c, Real48 a, Real48 b) { return realCall(c, 0x1528, a, b); }
inline Real48 realSub(Ctx &c, Real48 a, Real48 b) { return realCall(c, 0x152E, a, b); }
inline Real48 realSqrt(Ctx &c, Real48 a) { return realCall(c, 0x1601, a); }
inline Real48 realMul(Ctx &c, Real48 a, Real48 b) { return realCall(c, 0x153A, a, b); }
inline Real48 realDiv(Ctx &c, Real48 a, Real48 b) { return realCall(c, 0x1540, a, b); }
inline Real48 realArcTan(Ctx &c, Real48 a) { return realCall(c, 0x184A, a); }
// compares a with b; returns <0, 0, >0
inline int realCmp(Ctx &c, Real48 a, Real48 b) {
	realCall(c, 0x154A, a, b);
	if (c.cpu.flags & F_ZF)
		return 0;
	return (c.cpu.flags & F_CF) ? -1 : 1;
}
inline int32_t realTrunc(Ctx &c, Real48 a) {
	realCall(c, 0x1552, a);
	return (int32_t)(((uint32_t)c.cpu.dx() << 16) | c.cpu.ax());
}
inline int32_t realRound(Ctx &c, Real48 a) {
	realCall(c, 0x155A, a);
	return (int32_t)(((uint32_t)c.cpu.dx() << 16) | c.cpu.ax());
}

} // namespace native

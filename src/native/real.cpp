// Borland Pascal runtime (segment 25): the 6-byte Real arithmetic.
//
// A Real travels in AX:BX:DX (low to high word), a second operand in
// CX:SI:DI: AL the exponent (0: the value 0, else 2^(AL-129) scaled), DH's
// top bit the sign, the other 39 bits the mantissa behind a hidden 1. The
// routines compute on the 48-bit mantissa M = DX:BX:AX with the hidden bit
// set and AL as a guard byte, round at bit 7 (+0x80) and put the exponent
// back into AL. The register state (other registers, CF and ZF) comes out
// as the original leaves it: the near routines are called with registers.
#include <utility>

#include "native.h"

namespace native {
namespace {

struct RealRegs {
	uint16_t ax, bx, cx, dx, si, di;
	bool cf = false, zf = false;
};

constexpr uint64_t MASK48 = (1ull << 48) - 1, TOP48 = 1ull << 47;
constexpr uint16_t SEG = 25;
constexpr uint16_t RUN_ERROR = 0x026D; // RunError(AX)

uint64_t m48(const RealRegs &r) { return (uint64_t)r.dx << 32 | (uint64_t)r.bx << 16 | r.ax; }
void setM48(RealRegs &r, uint64_t m) {
	r.ax = (uint16_t)m;
	r.bx = (uint16_t)(m >> 16);
	r.dx = (uint16_t)(m >> 32);
}
uint8_t lo(uint16_t w) { return (uint8_t)w; }
uint8_t hi(uint16_t w) { return (uint8_t)(w >> 8); }
uint16_t withLo(uint16_t w, uint8_t b) { return (uint16_t)((w & 0xFF00) | b); }
uint16_t withHi(uint16_t w, uint8_t b) { return (uint16_t)((w & 0x00FF) | b << 8); }

RealRegs load(Ctx &c) {
	RealRegs r;
	r.ax = c.cpu.ax();
	r.bx = (uint16_t)c.cpu.r[R_BX];
	r.cx = (uint16_t)c.cpu.r[R_CX];
	r.dx = c.cpu.dx();
	r.si = (uint16_t)c.cpu.r[R_SI];
	r.di = (uint16_t)c.cpu.r[R_DI];
	return r;
}
void store(Ctx &c, const RealRegs &r) {
	c.cpu.set16(R_AX, r.ax);
	c.cpu.set16(R_BX, r.bx);
	c.cpu.set16(R_CX, r.cx);
	c.cpu.set16(R_DX, r.dx);
	c.cpu.set16(R_SI, r.si);
	c.cpu.set16(R_DI, r.di);
	c.cpu.flags = (c.cpu.flags & ~(uint32_t)(F_CF | F_ZF)) | (r.cf ? (uint32_t)F_CF : 0u) | (r.zf ? (uint32_t)F_ZF : 0u);
}

// 25:13D6  the result 0 (under- or overflow of a product or quotient)
void zero(RealRegs &r) {
	r.ax = r.bx = r.dx = 0;
	r.cf = false;
	r.zf = true;
}

// 25:13BB  rounding and packing of a product or quotient: CX the biased
// exponent with the (inverted) sign in bit 15. CF on overflow.
void pack(RealRegs &r, uint64_t m) {
	m += 0x80;
	if (m >> 48) { // rcr dx: the mantissa was all ones
		m &= MASK48;
		m |= TOP48;
		r.cx++;
	}
	setM48(r, m);
	if (r.cx & 0x4000) {
		zero(r);
		return;
	}
	r.cx++;
	r.ax = withLo(r.ax, lo(r.cx));
	uint8_t ch = hi(r.cx);
	r.dx ^= (uint16_t)(ch << 8); // the sign into the hidden bit
	r.cf = ch & 1; // exponent beyond 255
	ch >>= 1;
	r.cx = withHi(r.cx, ch);
	r.zf = ch == 0;
}

// 25:1217  AX:BX:DX + CX:SI:DI. The operand with the smaller exponent is
// shifted right (a difference of 41 and more: the other one is the
// result); like signs add, else the smaller magnitude is subtracted and the
// result normalised. CF on overflow.
void add(RealRegs &r) {
	r.cf = false;
	if (!lo(r.cx)) { // + 0
		r.zf = true;
		return;
	}
	if (!lo(r.ax)) { // 0 +
		r.ax = r.cx;
		r.bx = r.si;
		r.dx = r.di;
		r.zf = true;
		return;
	}
	if (lo(r.ax) > lo(r.cx)) { // the smaller exponent into AX:BX:DX
		std::swap(r.ax, r.cx);
		std::swap(r.bx, r.si);
		std::swap(r.dx, r.di);
	}
	uint8_t shift = (uint8_t)(lo(r.cx) - lo(r.ax));
	if (shift >= 0x29) { // too small to matter
		r.zf = shift == 0x29;
		r.ax = r.cx;
		r.bx = r.si;
		r.dx = r.di;
		return;
	}
	uint8_t exp = lo(r.cx);
	uint16_t signExp = (uint16_t)((r.dx & 0x8000) | exp); // BP: CH the sign, CL the exponent
	bool unlike = (r.dx ^ r.di) & 0x8000;
	r.dx |= 0x8000;
	r.di |= 0x8000;
	uint64_t a = m48(RealRegs{withLo(r.ax, 0), r.bx, 0, r.dx, 0, 0}) >> shift;
	uint64_t b = (uint64_t)r.di << 32 | (uint64_t)r.si << 16 | (uint16_t)(hi(r.cx) << 8);
	r.cx = signExp;
	uint64_t m;
	if (!unlike) {
		m = a + b;
		if (m >> 48) { // carry: one bit right
			m = (m >> 1) | TOP48;
			r.cx = withLo(r.cx, (uint8_t)(lo(r.cx) + 1));
			if (!lo(r.cx)) {
				setM48(r, m & MASK48);
				r.cf = true;
				r.zf = true;
				return;
			}
		}
	} else {
		if (a >= b) {
			m = a - b;
		} else {
			m = b - a;
			r.cx ^= 0x8000; // the sign of the larger
		}
		setM48(r, m);
		r.di = (uint16_t)(r.dx | r.bx | r.ax);
		if (!m) {
			r.zf = true;
			return;
		}
		while (!(m & TOP48)) { // normalise
			m <<= 1;
			r.cx = withLo(r.cx, (uint8_t)(lo(r.cx) - 1));
			if (!lo(r.cx)) {
				setM48(r, m & MASK48);
				zero(r);
				return;
			}
		}
	}
	// 25:1284  round
	m += 0x80;
	setM48(r, m & MASK48);
	if (m >> 48) {
		r.dx = (uint16_t)(r.dx >> 1 | 0x8000);
		r.cx = withLo(r.cx, (uint8_t)(lo(r.cx) + 1));
		if (!lo(r.cx)) {
			r.cf = true;
			r.zf = true;
			return;
		}
	}
	r.ax = withLo(r.ax, lo(r.cx));
	r.dx = (uint16_t)((r.dx & 0x7FFF) | (r.cx & 0x8000));
	r.zf = hi(r.dx) == 0;
}

// 25:1213  AX:BX:DX - CX:SI:DI
void sub(RealRegs &r) {
	r.di ^= 0x8000;
	add(r);
}

// 25:12DA  AX:BX:DX * CX:SI:DI: the top 48 bits of the 96-bit product of
// the mantissas. Register traces of the original's three ways (a factor
// with only 16 significant bits takes a short way) are kept.
void mul(RealRegs &r) {
	if (!lo(r.ax) || !lo(r.cx)) {
		zero(r);
		return;
	}
	uint16_t bp = r.dx | 0x8000;
	uint16_t sign = (r.dx ^ r.di) & 0x8000;
	unsigned expSum = (unsigned)lo(r.ax) + lo(r.cx);
	uint16_t signExp = (uint16_t)(sign + expSum); // DH: the sign, bit 0 the exponent's carry
	r.di |= 0x8000;
	uint64_t a = (uint64_t)bp << 32 | (uint64_t)r.bx << 16 | (uint16_t)(hi(r.ax) << 8);
	uint64_t b = (uint64_t)r.di << 32 | (uint64_t)r.si << 16 | (uint16_t)(hi(r.cx) << 8);
	unsigned __int128 p = (unsigned __int128)a * b;
	if (!(hi(r.ax) == 0 && r.bx == 0)) {
		if (hi(r.cx) == 0 && r.si == 0) { // the second factor short: the operands swapped
			r.si = r.bx;
			r.di = bp;
		} else { // the long way: SI, DI the last partial sums
			unsigned __int128 rest = p - ((unsigned __int128)bp * r.di << 64);
			r.si = (uint16_t)(rest >> 64);
			r.di = (uint16_t)(rest >> 80);
		}
	}
	uint64_t m = (uint64_t)(p >> 48);
	r.cx = signExp;
	if (!(m & TOP48)) {
		m <<= 1;
		r.cx--;
	}
	r.cx -= 0x8081;
	pack(r, m);
}

// 25:13DD  AX:BX:DX / CX:SI:DI: the restoring division gives 42 quotient
// bits of the mantissas (the original collects them inverted, three words
// with sentinels; its last word's 6 spare bits come out as ones).
void divide(RealRegs &r) {
	if (!lo(r.ax)) {
		zero(r);
		return;
	}
	uint16_t bp = r.dx | 0x8000;
	uint16_t sign = (r.dx ^ r.di) & 0x8000;
	r.di |= 0x8000;
	uint16_t signExp = (uint16_t)(sign + lo(r.ax) - lo(r.cx)); // DH: the sign minus the borrow
	uint64_t a = (uint64_t)bp << 24 | (uint64_t)r.bx << 8 | hi(r.ax);
	uint64_t b = (uint64_t)r.di << 24 | (uint64_t)r.si << 8 | hi(r.cx);
	uint64_t q = (uint64_t)(((unsigned __int128)a << 41) / b);
	uint64_t m = (q << 6 | 0x3F) & MASK48;
	r.cx = signExp;
	if (!(m & TOP48)) {
		m <<= 1;
		r.cx--;
	}
	r.cx += 0x8080;
	pack(r, m);
}

// 25:146B  |a| against |b| (exponent, then the mantissa words): the flags
// of the first difference
void cmpAbs(RealRegs &r) {
	auto flags = [&](uint32_t x, uint32_t y) {
		r.cf = x < y;
		r.zf = x == y;
		return x != y;
	};
	if (flags(lo(r.ax), lo(r.cx)))
		return;
	if (!lo(r.ax)) { // both 0
		r.cf = false;
		r.zf = true;
		return;
	}
	if (flags(r.dx, r.di) || flags(r.bx, r.si))
		return;
	flags(hi(r.ax), hi(r.cx));
}

// 25:1454  a against b: CF a < b, ZF a = b
void cmp(RealRegs &r) {
	if ((r.dx ^ r.di) & 0x8000) { // unlike signs: the negative one is less
		r.zf = false;
		r.cf = r.dx >> 15;
		return;
	}
	cmpAbs(r);
	if ((r.dx & 0x8000) && !r.zf) // both negative: the larger magnitude is less
		r.cf = !r.cf;
}

// 25:147E  the longint DX:AX as a Real. Exit: CH the sign byte.
void longToReal(RealRegs &r) {
	r.bx = r.ax | r.dx;
	if (!r.bx) {
		r.zf = true;
		r.cf = false;
		return;
	}
	r.cx = withHi(r.cx, hi(r.dx));
	uint32_t v = (uint32_t)r.dx << 16 | r.ax;
	if (r.dx & 0x8000)
		v = 0u - v;
	r.dx = (uint16_t)(v >> 16);
	r.bx = (uint16_t)v;
	r.ax = 0xA0; // 2^32
	if (!r.dx) { // the original's byte steps
		r.dx = r.bx;
		r.bx = 0;
		r.ax = 0x90;
		if (!hi(r.dx)) {
			r.dx = (uint16_t)(r.dx << 8);
			r.ax = 0x88;
		}
	}
	while (!(r.dx & 0x8000)) {
		r.ax--;
		r.dx = (uint16_t)(r.dx << 1 | r.bx >> 15);
		r.bx = (uint16_t)(r.bx << 1);
	}
	if (!(hi(r.cx) & 0x80))
		r.dx &= 0x7FFF;
	r.cf = false;
	r.zf = false;
}

// 25:14BA  the Real as a longint DX:AX, CH = 0: truncated, 1: rounded.
// CF when it does not fit.
void realToLong(RealRegs &r) {
	std::swap(r.ax, r.bx); // BL the exponent, BH the low mantissa byte
	uint8_t exp = lo(r.bx);
	uint8_t shift = (uint8_t)(0xA0 - exp);
	r.cx = withLo(r.cx, shift);
	r.cf = exp > 0xA0;
	if (r.cf)
		return;
	uint8_t sign = hi(r.dx);
	r.dx |= 0x8000;
	uint8_t rest; // BH: the bits shifted out, the rounding bit on top
	uint32_t v;
	if (shift >= 0x20) {
		rest = hi(r.dx);
		v = 0;
		if (shift > 0x20) { // below 1/2
			r.bx = (uint16_t)(rest << 8 | sign);
			r.ax = r.dx = 0;
			r.zf = false;
			return;
		}
	} else {
		uint64_t m = ((uint64_t)r.dx << 16 | r.ax) << 8 | hi(r.bx);
		m >>= shift;
		v = (uint32_t)(m >> 8);
		rest = (uint8_t)m;
		r.cx = withLo(r.cx, 0);
	}
	if (hi(r.cx)) { // round
		uint64_t s = (uint64_t)v + (rest >> 7);
		rest = (uint8_t)(rest << 1);
		v = (uint32_t)s;
		if (s >> 32) {
			r.ax = (uint16_t)v;
			r.dx = (uint16_t)(v >> 16);
			r.bx = (uint16_t)(rest << 8 | sign);
			r.cf = true;
			return;
		}
	}
	r.ax = (uint16_t)v;
	r.dx = (uint16_t)(v >> 16);
	r.cx = r.ax | r.dx;
	if (!r.cx) {
		r.bx = (uint16_t)(rest << 8 | sign);
		r.cf = false;
		r.zf = true;
		return;
	}
	if (sign & 0x80) {
		v = 0u - v;
		r.ax = (uint16_t)v;
		r.dx = (uint16_t)(v >> 16);
	}
	uint8_t bl = (uint8_t)(sign ^ hi(r.dx)); // the sign has to come out as wanted
	r.cf = bl >> 7;
	bl = (uint8_t)(bl << 1);
	r.zf = bl == 0;
	r.bx = (uint16_t)(rest << 8 | bl);
}

// a Real from the code segment (the series' coefficients)
void loadB(Ctx &c, RealRegs &r, uint16_t at) {
	Ptr p = P(c.m.segSel[SEG], at);
	r.cx = c.rw(p, 0);
	r.si = c.rw(p, 2);
	r.di = c.rw(p, 4);
}
void setB(RealRegs &r, uint16_t ax, uint16_t bx, uint16_t dx) {
	r.cx = ax;
	r.si = bx;
	r.di = dx;
}

// 25:1998  the polynomial ((t0*y + t1)*y + ... + t(n-1))*y + 1 of y in
// AX:BX:DX, coefficients at CS:DI, n = CX
void polyEval(Ctx &c, RealRegs &r) {
	uint16_t y[3] = {r.ax, r.bx, r.dx};
	uint16_t at = r.di, n = r.cx;
	Ptr t = P(c.m.segSel[SEG], at);
	r.ax = c.rw(t, 0);
	r.bx = c.rw(t, 2);
	r.dx = c.rw(t, 4);
	for (;;) {
		setB(r, y[0], y[1], y[2]);
		mul(r);
		at += 6;
		if (!--n)
			break;
		loadB(c, r, at);
		add(r);
	}
	setB(r, 0x81, 0, 0); // + 1
	add(r);
}

// 25:1979  x * P(x^2): the arctangent series near 0 (coefficients at
// 25:195B)
void oddPoly(Ctx &c, RealRegs &r) {
	uint16_t x[3] = {r.ax, r.bx, r.dx};
	setB(r, x[0], x[1], x[2]);
	mul(r);
	r.di = 0x195B;
	r.cx = 5;
	polyEval(c, r);
	setB(r, x[0], x[1], x[2]);
	mul(r);
}

// 25:1574 / 25:157E / 25:1592  add, subtract, divide; CX:SI:DI kept
// (the near routines are only called from here now, not registered)
template <void (*op)(RealRegs &)> void keepB(RealRegs &r) {
	uint16_t cx = r.cx, si = r.si, di = r.di;
	op(r);
	r.cx = cx;
	r.si = si;
	r.di = di;
}

// an entry point: the register state in and out
template <void (*op)(RealRegs &)> void nearOp(Ctx &c) {
	RealRegs r = load(c);
	op(r);
	store(c, r);
}

// the far operations: run-time error 205 on overflow
template <void (*op)(RealRegs &)> void farOp(Ctx &c) {
	RealRegs r = load(c);
	op(r);
	store(c, r);
	if (r.cf) {
		c.cpu.set16(R_AX, 205);
		c.jumpOut(RUN_ERROR);
	}
}

// function x / y   (25:1540): error 200 for y = 0
void SYS_RealDiv(Ctx &c) {
	RealRegs r = load(c);
	if (!lo(r.cx)) {
		c.cpu.set16(R_AX, 200);
		c.jumpOut(RUN_ERROR);
		return;
	}
	divide(r);
	store(c, r);
	if (r.cf) {
		c.cpu.set16(R_AX, 205);
		c.jumpOut(RUN_ERROR);
	}
}

// function Trunc / Round   (25:1552 / 25:155A): error 207 out of range
template <uint8_t ROUND> void toLong(Ctx &c) {
	RealRegs r = load(c);
	r.cx = withHi(r.cx, ROUND);
	realToLong(r);
	store(c, r);
	if (r.cf) {
		c.cpu.set16(R_AX, 207);
		c.jumpOut(RUN_ERROR);
	}
}

// function Sqrt(x)   (25:1601): Newton's iteration y := (x/y + y)/2 from
// y = x with the halved exponent, until a step changes less than 2^-20
// of y; error 207 for x < 0
void SYS_RealSqrt(Ctx &c) {
	RealRegs r = load(c);
	uint16_t x[3] = {r.ax, r.bx, r.dx};
	setB(r, x[0], x[1], x[2]);
	if (lo(r.ax)) {
		if (r.dx & 0x8000) {
			c.cpu.set16(R_AX, 207);
			c.jumpOut(RUN_ERROR);
			return;
		}
		uint8_t exp = (uint8_t)((int8_t)(uint8_t)(lo(r.cx) + 0x80) >> 1) + 0x80;
		r.cx = withLo(r.cx, exp);
		uint8_t limit = (uint8_t)(exp - 0x14);
		uint8_t diffExp;
		do {
			r.ax = x[0];
			r.bx = x[1];
			r.dx = x[2];
			keepB<divide>(r); // x / y
			keepB<add>(r); // + y
			r.ax = withLo(r.ax, (uint8_t)(lo(r.ax) - 1)); // / 2
			uint16_t y[3] = {r.ax, r.bx, r.dx};
			sub(r); // the step
			diffExp = lo(r.ax);
			setB(r, y[0], y[1], y[2]);
		} while (diffExp >= limit);
	}
	r.ax = r.cx;
	r.bx = r.si;
	r.dx = r.di;
	store(c, r);
}

// function ArcTan(x)   (25:184A)
// For |x| > 1 through pi/2 - ArcTan(1/x); below tan(pi/12) the series,
// else reduced with one of two (bound, t, ArcTan(t)) entries at 25:192B by
// ArcTan(x) = ArcTan(t) + ArcTan((x - t) / (1 + x*t)).
void SYS_RealArcTan(Ctx &c) {
	RealRegs r = load(c);
	if (lo(r.ax)) {
		unsigned quadrant = 0; // bit 0: negative, bit 1: inverted
		if (r.dx & 0x8000) {
			quadrant = 1;
			r.dx &= 0x7FFF;
		}
		setB(r, 0x81, 0, 0);
		cmp(r);
		if (!r.cf) { // >= 1: 1/x
			std::swap(r.ax, r.cx);
			std::swap(r.bx, r.si);
			std::swap(r.dx, r.di);
			divide(r);
			quadrant += 2;
		}
		setB(r, 0x4A7E, 0xE98E, 0x0C6F); // tan(pi/12)
		cmp(r);
		if (r.cf) {
			oddPoly(c, r);
		} else {
			uint16_t entry = 0x192B;
			bool below = false;
			for (int k = 0; k < 2 && !below; k++) {
				loadB(c, r, entry);
				cmp(r);
				below = r.cf;
				if (!below)
					entry += 0x12;
			}
			if (!below)
				entry -= 6;
			entry += 6; // t
			uint16_t x[3] = {r.ax, r.bx, r.dx};
			loadB(c, r, entry);
			keepB<sub>(r); // x - t
			uint16_t d[3] = {r.ax, r.bx, r.dx};
			r.ax = x[0];
			r.bx = x[1];
			r.dx = x[2];
			mul(r); // x * t
			setB(r, 0x81, 0, 0);
			add(r); // + 1
			setB(r, r.ax, r.bx, r.dx);
			r.ax = d[0];
			r.bx = d[1];
			r.dx = d[2];
			divide(r);
			oddPoly(c, r);
			loadB(c, r, (uint16_t)(entry + 6)); // + ArcTan(t)
			add(r);
		}
		if (quadrant & 2) { // pi/2 - y
			setB(r, r.ax, r.bx, r.dx);
			r.ax = 0x2181;
			r.bx = 0xDAA2;
			r.dx = 0x490F;
			sub(r);
		}
		r.cx = (uint16_t)quadrant;
		if (quadrant & 1)
			r.dx |= 0x8000;
	}
	store(c, r);
}

void SYS_RealCmp(Ctx &c) { nearOp<cmp>(c); }
void SYS_LongToReal(Ctx &c) { nearOp<longToReal>(c); }

Register reg({
	{"SYS_RealAdd", 25, 0x1528, 0, FAR | RET_DXAX | RET_BXCX, farOp<add>},
	{"SYS_RealSub", 25, 0x152E, 0, FAR | RET_DXAX | RET_BXCX, farOp<sub>},
	{"SYS_RealMul", 25, 0x153A, 0, FAR | RET_DXAX | RET_BXCX, farOp<mul>},
	{"SYS_RealDiv", 25, 0x1540, 0, FAR | RET_DXAX | RET_BXCX, SYS_RealDiv},
	{"SYS_RealCmp", 25, 0x154A, 0, FAR | RET_DXAX | RET_BXCX, SYS_RealCmp},
	{"SYS_LongToReal", 25, 0x154E, 0, FAR | RET_DXAX | RET_BXCX, SYS_LongToReal},
	{"SYS_RealTrunc", 25, 0x1552, 0, FAR | RET_DXAX | RET_BXCX, toLong<0>},
	{"SYS_RealRound", 25, 0x155A, 0, FAR | RET_DXAX | RET_BXCX, toLong<1>},
	{"SYS_RealSqrt", 25, 0x1601, 0, FAR | RET_DXAX | RET_BXCX, SYS_RealSqrt},
	{"SYS_RealArcTan", 25, 0x184A, 0, FAR | RET_DXAX | RET_BXCX, SYS_RealArcTan},
});

} // namespace
} // namespace native

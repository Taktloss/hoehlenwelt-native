// Runtime routines the decompiler cannot translate (tools/decomp.py), written
// by hand instruction by instruction: register results and flags as the
// original leaves them, checked by the verifier like everything else.
#include "native.h"

namespace native {
namespace {

void setFlags(Ctx &c, uint32_t mask, uint32_t set) {
	c.cpu.flags = (c.cpu.flags & ~mask) | (set & mask);
}

// 25:13DD  Real48 division AX:BX:DX / CX:SI:DI (near, register convention).
// The quotient is built from three words of 16 shifted-in bits each (the
// original pushes the first two inside the loop), then rounded and packed
// by the tail shared with the multiplication (25:13BB).
void RealDiv(Ctx &c) {
	uint16_t ax = c.cpu.ax(), bx = (uint16_t)c.cpu.r[R_BX], cx = (uint16_t)c.cpu.r[R_CX];
	uint16_t dx = c.cpu.dx(), si = (uint16_t)c.cpu.r[R_SI], di = (uint16_t)c.cpu.r[R_DI];
	auto zero = [&]() { // 25:13D6: xor ax, ax; mov bx, ax; mov dx, ax
		ax = bx = dx = 0;
		c.cpu.set16(R_AX, 0);
		c.cpu.set16(R_BX, 0);
		c.cpu.set16(R_DX, 0);
		c.cpu.set16(R_CX, cx);
		c.cpu.set16(R_DI, di);
		setFlags(c, F_CF | F_ZF | F_SF | F_OF, F_ZF);
	};
	if (!(ax & 0xFF)) { // dividend zero
		zero();
		return;
	}
	uint16_t bp = dx; // mantissa high word of the dividend
	dx ^= di;
	di |= 0x8000;
	bp |= 0x8000;
	dx &= 0x8000;
	{ // xchg dl, al; sub dl, cl; sbb dh, al
		uint8_t dl = (uint8_t)dx, al = (uint8_t)ax;
		ax = (uint16_t)((ax & 0xFF00) | dl);
		dl = al;
		uint8_t cl = (uint8_t)cx;
		unsigned borrow = dl < cl;
		dl = (uint8_t)(dl - cl);
		uint8_t dh = (uint8_t)((dx >> 8) - (uint8_t)ax - borrow);
		dx = (uint16_t)(dh << 8 | dl);
	}
	uint16_t expSign = dx; // push dx
	uint16_t q[2];
	int nq = 0;
	ax = (uint16_t)((ax & 0xFF00) | 2);
	dx = 1;
	unsigned cf;
	// remainder AH:BX:BP against the divisor CH:SI:DI
	auto ge = [&]() {
		if (bp != di)
			return bp > di;
		if (bx != si)
			return bx > si;
		return (uint8_t)(ax >> 8) >= (uint8_t)(cx >> 8);
	};
	auto subtract = [&]() { // sub ah, ch; sbb bx, si; sbb bp, di
		uint8_t ah = (uint8_t)(ax >> 8), ch = (uint8_t)(cx >> 8);
		unsigned b = ah < ch;
		ah = (uint8_t)(ah - ch);
		uint32_t t = (uint32_t)bx - si - b;
		b = (t >> 16) & 1;
		bx = (uint16_t)t;
		t = (uint32_t)bp - di - b;
		bp = (uint16_t)t;
		ax = (uint16_t)((ax & 0xFF) | ah << 8);
	};
	enum { L13FE, L1410, L1414 } at = L13FE;
	for (;;) {
		if (at == L13FE) {
			if (ge()) {
				subtract();
				cf = 0;
			} else
				cf = 1;
			at = L1410;
		}
		if (at == L1410) { // rcl dx, 1; jb 1425
			unsigned out = dx >> 15;
			dx = (uint16_t)(dx << 1 | cf);
			if (out) {
				uint8_t al = (uint8_t)((uint8_t)ax - 1); // dec al; js 1433
				ax = (uint16_t)((ax & 0xFF00) | al);
				if (al & 0x80)
					break;
				q[nq++] = dx; // push dx
				dx = al ? 1 : 0x40;
			}
			at = L1414;
		}
		// 1414: shl ah, 1; rcl bx, 1; rcl bp, 1; jae 13FE
		uint8_t ah = (uint8_t)(ax >> 8);
		unsigned c1 = ah >> 7, c2 = bx >> 15, c3 = bp >> 15;
		ax = (uint16_t)((ax & 0xFF) | (uint8_t)(ah << 1) << 8);
		bx = (uint16_t)(bx << 1 | c1);
		bp = (uint16_t)(bp << 1 | c2);
		if (!c3) {
			at = L13FE;
			continue;
		}
		subtract();
		cf = 0; // clc
		at = L1410;
	}
	// 1433: the last word shifted into place, the pushed ones popped
	ax = (uint16_t)(dx << 6);
	cx = (uint16_t)((cx & 0xFF00) | 6);
	bx = q[1];
	dx = q[0];
	cx = expSign;
	ax = (uint16_t)~ax;
	bx = (uint16_t)~bx;
	dx ^= 0xFFFF;
	if (!(dx & 0x8000)) { // rcl ax/bx/dx, 1 with CF = 0 (from xor)
		unsigned c1 = ax >> 15, c2 = bx >> 15;
		ax = (uint16_t)(ax << 1);
		bx = (uint16_t)(bx << 1 | c1);
		dx = (uint16_t)(dx << 1 | c2);
		cx--;
	}
	cx += 0x8080;
	// 13BB: round
	{
		uint32_t t = (uint32_t)ax + 0x80;
		ax = (uint16_t)t;
		t = (uint32_t)bx + (t >> 16);
		bx = (uint16_t)t;
		t = (uint32_t)dx + (t >> 16);
		dx = (uint16_t)t;
		if (t >> 16) { // rcr dx, 1 with CF = 1
			dx = (uint16_t)(dx >> 1 | 0x8000);
			cx++;
		}
	}
	if (cx & 0x4000) { // over- or underflow
		zero();
		return;
	}
	cx++;
	ax = (uint16_t)((ax & 0xFF00) | (uint8_t)cx);
	uint8_t ch = (uint8_t)(cx >> 8);
	dx ^= (uint16_t)(ch << 8);
	unsigned outCf = ch & 1, outOf = ch >> 7; // shr ch, 1
	ch >>= 1;
	cx = (uint16_t)((cx & 0xFF) | ch << 8);
	c.cpu.set16(R_AX, ax);
	c.cpu.set16(R_BX, bx);
	c.cpu.set16(R_CX, cx);
	c.cpu.set16(R_DX, dx);
	c.cpu.set16(R_DI, di);
	setFlags(c, F_CF | F_ZF | F_SF | F_OF, (outCf ? (uint32_t)F_CF : 0u) | (ch ? 0u : (uint32_t)F_ZF) | (outOf ? (uint32_t)F_OF : 0u));
}

// 25:0433  DOS memory block of AX bytes through the DPMI host (RTM import 5):
// the selector comes back in a word the original reserves on its stack and
// passes by address. CF set on failure, DX = the selector.
void AllocDosBlock(Ctx &c) {
	uint16_t ax = c.cpu.ax();
	Ptr slot = c.frame(2);
	uint16_t off = (uint16_t)(slot.off - 2);
	c.ww(c.ss(off), 0, 0);
	uint16_t res = (uint16_t)c.callImport("RTM", 5, Args().w(0).w(ax).w(2).w(0).w(0).w(c.cpu.s[S_SS].sel).w(off));
	c.cpu.set16(R_DX, c.rw(c.ss(off)));
	c.cpu.set16(R_AX, res);
	setFlags(c, F_CF | F_ZF | F_SF | F_OF, (res ? (uint32_t)F_CF : (uint32_t)F_ZF) | (res & 0x8000 ? (uint32_t)F_SF : 0u));
}

// 9:3F7C  procedure Intr(IntNo: Byte; var Regs: Registers) (Dos unit).
// The original writes the interrupt number into its own "int" instruction
// and restores it afterwards. DS and ES from the record are loaded only when
// they are valid selectors (verr), BP goes in as the record says.
void Intr(Ctx &c) {
	uint8_t n = (uint8_t)c.argW(10);
	Ptr rec = c.argP(6);
	uint16_t f[10];
	for (int i = 0; i < 10; i++)
		f[i] = c.rw(rec, 2 * i); // AX BX CX DX BP SI DI DS ES Flags
	auto valid = [&](uint16_t sel) {
		uint32_t b, l;
		return c.m.descriptor(sel, b, l);
	};
	// the DS the original runs with: its code segment alias, unless the
	// record holds a valid selector
	uint16_t dsAlias = (uint16_t)(c.m.segSel[9] + c.g16(0x12A));
	uint16_t es = valid(f[8]) ? f[8] : c.cpu.s[S_ES].sel;
	uint16_t ds = valid(f[7]) ? f[7] : dsAlias;
	Regs r{f[0], f[1], f[2], f[3], f[5], f[6], es};
	r.ds = ds;
	// the flags the interrupt sees (and a BIOS service may hand back
	// unchanged): those of "add ax, [0x12A]" computing the alias, ZF from the
	// last verr (on the record's DS)
	{
		uint16_t a1 = c.m.segSel[9], a2 = c.g16(0x12A);
		uint32_t sum = (uint32_t)a1 + a2;
		uint16_t res = (uint16_t)sum;
		uint8_t lo = (uint8_t)res;
		lo ^= lo >> 4;
		lo ^= lo >> 2;
		lo ^= lo >> 1;
		uint32_t fl = (sum >> 16 ? F_CF : 0u) | (!(lo & 1) ? F_PF : 0u) | ((a1 ^ a2 ^ res) & 0x10 ? F_AF : 0u) |
		              (res & 0x8000 ? (uint32_t)F_SF : 0u) |
		              ((~(a1 ^ a2) & (a1 ^ res)) & 0x8000 ? (uint32_t)F_OF : 0u) | (valid(f[7]) ? (uint32_t)F_ZF : 0u);
		setFlags(c, F_CF | F_PF | F_AF | F_ZF | F_SF | F_OF, fl);
	}
	uint16_t bp = c.cpu.bp();
	c.cpu.set16(R_BP, f[4]);
	uint16_t fl = c.intRegs(n, r);
	c.cpu.set16(R_BP, bp);
	uint16_t dsAfter = r.dsOut ? r.dsOut : ds;
	uint16_t out[10] = {r.ax, r.bx, r.cx, r.dx, f[4], r.si, r.di, dsAfter, r.es, fl};
	for (int i = 0; i < 10; i++)
		c.ww(rec, 2 * i, out[i]);
	c.cpu.set16(R_AX, fl);
	c.cpu.set16(R_BX, r.bx);
	c.cpu.set16(R_CX, r.cx);
	c.cpu.set16(R_DX, r.dx);
	c.cpu.set16(R_SI, r.si);
	c.cpu.set16(R_DI, (uint16_t)(rec.off + 20));
	c.cpu.loadSeg(S_ES, rec.sel);
}

Register reg({
	{"RealDiv", 25, 0x13DD, 0, NEAR, RealDiv},
	{"AllocDosBlock", 25, 0x0433, 0, NEAR, AllocDosBlock},
	{"Intr", 9, 0x3F7C, 6, FAR, Intr},
});

} // namespace
} // namespace native

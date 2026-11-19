// Borland Pascal runtime (segment 25): the heap of the protected-mode
// runtime, and two small helpers of the start-up and Halt.
//
// Requests of up to g_heapLimit bytes come out of sub-blocks of
// g_heapBlock bytes (DPMI memory through RTM); larger ones get a block of
// their own. A sub-block is a segment:
//   +0 'TP' (0x5054)  +4 the first free entry  +8 the free bytes
//   +0xA the next sub-block (a ring, g_heapList the one used last)
// and from +0xC on the entries, 4-byte aligned; a free entry holds the
// offset of the next free one (ascending, 0 at the end) and its size.
// The routines work in registers and leave them as the original does
// (callers read them), so the state is a Regs.
#include "globals.h"
#include "native.h"

namespace native {
namespace {

constexpr uint16_t SUB_SIGNATURE = 0x5054;
constexpr uint16_t SUB_FREE = 4, SUB_AVAIL = 8, SUB_NEXT = 0xA, SUB_HEADER = 0xC;
constexpr uint16_t FREE_NEXT = 0, FREE_SIZE = 2;

// 25:0433 (rtl.cpp): AX bytes of DPMI memory, the selector in DX
bool allocDos(Ctx &c, Regs &r) {
	c.callRegs(25, 0x0433, false, r);
	return !(c.cpu.flags & F_CF);
}

// 25:04B8  the first free entry of at least AX bytes in sub-block ES taken
// (first fit; the rest stays free behind it): BX its offset, SI the link
// to it
bool takeFree(Ctx &c, Regs &r) {
	r.bx = SUB_FREE;
	for (;;) {
		r.si = r.bx;
		r.bx = c.rw(P(r.es, r.bx));
		if (!r.bx)
			return false;
		uint16_t size = c.rw(P(r.es, r.bx), FREE_SIZE);
		r.dx = (uint16_t)(size - r.ax); // what is left
		if (size >= r.ax)
			break;
	}
	r.cx = c.rw(P(r.es, r.bx), FREE_NEXT);
	if (r.dx) {
		r.di = (uint16_t)(r.bx + r.ax);
		c.ww(P(r.es, r.di), FREE_NEXT, r.cx);
		c.ww(P(r.es, r.di), FREE_SIZE, r.dx);
		r.cx = r.di;
	}
	c.ww(P(r.es, r.si), 0, r.cx);
	c.ww(P(r.es, 0), SUB_AVAIL, (uint16_t)(c.rw(P(r.es, 0), SUB_AVAIL) - r.ax));
	return true;
}

// 25:047C  a new sub-block, linked into the ring behind g_heapList: ES
bool newSubBlock(Ctx &c, Regs &r) {
	uint16_t size = r.ax;
	r.ax = c.g16(g_heapBlock);
	bool ok = allocDos(c, r);
	if (ok) {
		r.es = r.dx;
		uint16_t avail = (uint16_t)(c.g16(g_heapBlock) - SUB_HEADER);
		Ptr b = P(r.es, 0);
		c.ww(b, 0, SUB_SIGNATURE);
		c.ww(b, 2, 0);
		c.ww(b, SUB_FREE, SUB_HEADER); // one free entry: all of it
		c.ww(b, 6, 0);
		c.ww(b, SUB_AVAIL, avail);
		uint16_t next = r.es;
		r.cx = c.g16(g_heapList);
		if (r.cx) {
			next = c.rw(P(r.cx, 0), SUB_NEXT);
			c.ww(P(r.cx, 0), SUB_NEXT, r.es);
		}
		c.ww(b, SUB_NEXT, next);
		c.ww(b, SUB_HEADER + FREE_NEXT, 0);
		c.ww(b, SUB_HEADER + FREE_SIZE, avail);
		r.di = SUB_HEADER + 4;
	}
	r.ax = size;
	return ok;
}

// 25:044E  AX bytes from the sub-blocks (the ring from g_heapList, then a
// new one): DX:AX, the block becomes g_heapList
bool subAlloc(Ctx &c, Regs &r) {
	r.ax = (uint16_t)((r.ax + 3) & ~3);
	bool ok = false;
	r.cx = c.g16(g_heapList);
	if (r.cx) {
		do {
			r.es = r.cx;
			if ((ok = takeFree(c, r)))
				break;
			r.cx = c.rw(P(r.es, 0), SUB_NEXT);
		} while (r.cx != c.g16(g_heapList));
	}
	if (!ok) {
		if (!newSubBlock(c, r))
			return false;
		ok = takeFree(c, r);
	}
	c.s16(g_heapList, r.es);
	r.ax = r.bx;
	r.dx = r.es;
	return ok;
}

// 25:03DB  GetMem of AX bytes: DX:AX. When nothing is left, HeapError
// decides (0: fail, 1: nil, 2: try again).
bool getMem(Ctx &c, Regs &r) {
	if (!r.ax) {
		r.dx = 0;
		return true;
	}
	c.s16(g_heapRequest, r.ax);
	for (;;) {
		bool ok;
		if (r.ax < c.g16(g_heapLimit)) {
			ok = subAlloc(c, r);
			if (!ok) {
				r.ax = c.g16(g_heapRequest);
				ok = allocDos(c, r);
			}
		} else {
			ok = allocDos(c, r);
			if (!ok && c.g16(g_heapLimit)) { // too big for a block of its own: a sub-block after all
				r.ax = c.g16(g_heapRequest);
				r.bx = (uint16_t)(c.g16(g_heapBlock) - SUB_HEADER);
				if (r.ax <= r.bx)
					ok = subAlloc(c, r);
			}
		}
		if (ok)
			return true;
		r.ax = 0;
		if (c.g32(g_heapError)) {
			uint32_t res = c.callFarPtr(P(c.g16(g_heapError + 2), c.g16(g_heapError)), Args().w(c.g16(g_heapRequest)));
			r.ax = (uint16_t)res;
			r.dx = (uint16_t)(res >> 16);
		}
		uint16_t answer = r.ax;
		r.ax = c.g16(g_heapRequest);
		if (answer > 1)
			continue;
		if (answer == 0)
			return false;
		r.ax = r.dx = 0; // nil
		return true;
	}
}

// 25:0539  the free entry at BX joined with the next one if adjacent
void joinNext(Ctx &c, Regs &r) {
	r.si = (uint16_t)(r.bx + c.rw(P(r.es, r.bx), FREE_SIZE));
	if (r.si == c.rw(P(r.es, r.bx), FREE_NEXT)) {
		r.ax = c.rw(P(r.es, r.si), FREE_NEXT);
		c.ww(P(r.es, r.bx), FREE_NEXT, r.ax);
		r.ax = c.rw(P(r.es, r.si), FREE_SIZE);
		c.ww(P(r.es, r.bx), FREE_SIZE, (uint16_t)(c.rw(P(r.es, r.bx), FREE_SIZE) + r.ax));
	}
}

// 25:04E9  FreeMem of AX bytes at BX:CX. A block of its own (offset 0) or
// an empty sub-block goes back to DPMI; else the entry is put into the
// free list and joined with its neighbours. Fails on a bad pointer.
bool freeMem(Ctx &c, Regs &r) {
	if (!r.ax)
		return true;
	auto freeSelector = [&]() {
		r.ax = c.m.segSel[26];
		if (r.ax == r.bx) // the data segment
			return false;
		uint32_t res = c.callImport("RTM", 6, Args().w(r.bx));
		r.ax = (uint16_t)res;
		r.dx = (uint16_t)(res >> 16);
		return true;
	};
	if (!r.cx)
		return freeSelector();
	r.ax = (uint16_t)((r.ax + 3) & ~3);
	r.es = r.bx;
	r.bx = r.cx;
	if (c.rw(P(r.es, 0)) != SUB_SIGNATURE || (r.bx & 3))
		return false;
	r.si = SUB_FREE; // the free entry before it: DI
	for (;;) {
		r.di = r.si;
		r.si = c.rw(P(r.es, r.si));
		if (!r.si || r.bx < r.si)
			break;
		if (r.bx == r.si) // already free
			return false;
	}
	c.ww(P(r.es, r.bx), FREE_NEXT, r.si);
	c.ww(P(r.es, r.bx), FREE_SIZE, r.ax);
	r.ax = (uint16_t)(r.ax + c.rw(P(r.es, 0), SUB_AVAIL));
	c.ww(P(r.es, 0), SUB_AVAIL, r.ax);
	if ((uint16_t)(r.ax + SUB_HEADER) == c.g16(g_heapBlock)) { // empty: out of the ring
		r.ax = 0;
		r.bx = r.es;
		r.dx = c.rw(P(r.es, 0), SUB_NEXT);
		if (r.bx != r.dx) {
			r.ax = c.g16(g_heapList);
			do {
				r.es = r.ax;
				r.ax = c.rw(P(r.es, 0), SUB_NEXT);
			} while (r.ax != r.bx);
			c.ww(P(r.es, 0), SUB_NEXT, r.dx);
			r.ax = r.es;
		}
		c.s16(g_heapList, r.ax);
		return freeSelector();
	}
	joinNext(c, r);
	c.ww(P(r.es, r.di), FREE_NEXT, r.bx);
	r.bx = r.di;
	joinNext(c, r);
	return true;
}

void setRegs(Ctx &c, const Regs &r) {
	c.cpu.set16(R_AX, r.ax);
	c.cpu.set16(R_BX, r.bx);
	c.cpu.set16(R_CX, r.cx);
	c.cpu.set16(R_DX, r.dx);
	c.cpu.set16(R_SI, r.si);
	c.cpu.set16(R_DI, r.di);
	c.cpu.loadSeg(S_ES, r.es);
}

// function GetMem(size): DX:AX   (25:033E); runtime error 203 when the
// heap is full
void SYS_GetMem(Ctx &c) {
	Regs r = c.entryRegs();
	c.frame(0);
	r.ax = c.argW(6);
	bool ok = getMem(c, r);
	setRegs(c, r);
	if (!ok) {
		c.cpu.set16(R_AX, 203);
		c.jumpOut(0x026D); // RunError
	}
}

// procedure FreeMem(p, size)   (25:0358); runtime error 204 on a bad
// pointer
void SYS_FreeMem(Ctx &c) {
	Regs r = c.entryRegs();
	c.frame(0);
	r.ax = c.argW(6);
	r.cx = c.argW(8);
	r.bx = c.argW(10);
	bool ok = freeMem(c, r);
	setRegs(c, r);
	if (!ok) {
		c.cpu.set16(R_AX, 204);
		c.jumpOut(0x026D); // RunError
	}
}

// function MemAvail: DX:AX   (25:0378)
// The free DPMI memory (RTM) and the free bytes of every sub-block.
// Exit: CX the last sub-block's link, ES the last sub-block.
void SYS_MemAvail(Ctx &c) {
	c.frame(0);
	uint32_t avail = c.callImport("RTM", 21, Args().w(2).w(0));
	uint16_t es = c.cpu.s[S_ES].sel;
	uint16_t cx = c.g16(g_heapList);
	if (cx) {
		do {
			es = cx;
			avail += c.rw(P(es, 0), SUB_AVAIL);
			cx = c.rw(P(es, 0), SUB_NEXT);
		} while (cx != c.g16(g_heapList));
	}
	c.cpu.set16(R_AX, (uint16_t)avail);
	c.cpu.set16(R_DX, (uint16_t)(avail >> 16));
	c.cpu.set16(R_CX, cx);
	c.cpu.loadSeg(S_ES, es);
}

// 25:0108  an interrupt (BL) reflected from real mode to the protected-mode
// handler at CS:SI: a real-mode callback (DPMI 0303h, its register
// structure at DS:FEB2h), then set as the real-mode vector (0201h)
void DpmiHookRealModeInt(Ctx &c) {
	constexpr int SEG = 25;
	Regs r = c.entryRegs();
	r.ax = 0x303;
	r.di = 0xFEB2;
	r.es = c.m.segSel[26];
	r.ds = c.m.segSel[SEG];
	c.intRegs(0x31, r);
	r.ds = 0;
	r.ax = 0x201;
	c.intRegs(0x31, r);
	c.cpu.loadSeg(S_ES, r.es);
}

// 25:0301  AX written in base CX as digits ending before DS:BX (Halt's
// "Runtime error nnn at ssss:oooo"). Exit: BX the first digit, AX = 0.
void HaltFormatNumber(Ctx &c) {
	uint16_t ax = c.cpu.ax(), bx = (uint16_t)c.cpu.r[R_BX], base = (uint16_t)c.cpu.r[R_CX];
	uint8_t digit;
	do {
		digit = (uint8_t)(ax % base);
		ax /= base;
		digit = (uint8_t)(digit + (digit < 10 ? '0' : 'A' - 10));
		c.s8(--bx, digit);
	} while (ax);
	c.cpu.set16(R_AX, 0);
	c.cpu.set16(R_BX, bx);
	c.cpu.set16(R_DX, digit);
}

Register reg({
	{"DpmiHookRealModeInt", 25, 0x0108, 0, NEAR, DpmiHookRealModeInt},
	{"HaltFormatNumber", 25, 0x0301, 0, NEAR, HaltFormatNumber},
	{"SYS_GetMem", 25, 0x033E, 2, FAR, SYS_GetMem},
	{"SYS_FreeMem", 25, 0x0358, 6, FAR, SYS_FreeMem},
	{"SYS_MemAvail", 25, 0x0378, 0, FAR, SYS_MemAvail},
});

} // namespace
} // namespace native

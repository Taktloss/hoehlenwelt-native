// Memory helpers of the game (segment 9) and its Windows heap calls
// (segment 7): blocks from the global heap (GlobalAlloc + GlobalLock).
#include "globals.h"
#include "native.h"

namespace native {
namespace {

// procedure MemMove(var src, dst; count: Word)   (9:3F19)
// copies count div 4 dwords forward
void MemMove(Ctx &c) {
	Ptr src = c.argP(12), dst = c.argP(8);
	uint16_t n = (uint16_t)(c.argW(6) >> 2);
	for (uint16_t i = 0; i < n; i++)
		c.wd(dst, i * 4, c.rd(src, i * 4));
}

// procedure MemCopyToVram(var src, dst; count: Word)   (9:3E5E)
// copies count bytes forward (words, then the odd byte)
void MemCopyToVram(Ctx &c) {
	Ptr src = c.argP(12), dst = c.argP(8);
	uint16_t n = c.argW(6);
	for (uint16_t i = 0; i < n / 2; i++) {
		c.ww(dst, 0, c.rw(src));
		src.off = (uint16_t)(src.off + 2);
		dst.off = (uint16_t)(dst.off + 2);
	}
	if (n & 1)
		c.wb(dst, 0, c.rb(src));
}

// procedure GlobalAllocPtr(flags: Word; size: Longint): Pointer   (7:3F93)
uint32_t globalAllocPtr(Ctx &c, uint16_t flags, uint32_t size) {
	uint16_t h = (uint16_t)c.callImport("KERNEL", 15, Args().w(flags).d(size)); // GlobalAlloc
	return c.callImport("KERNEL", 18, Args().w(h)); // GlobalLock
}
void GlobalAllocPtr(Ctx &c) {
	uint16_t es = c.cpu.s[S_ES].sel;
	uint32_t p = globalAllocPtr(c, c.argW(10), (uint32_t)c.argW(8) << 16 | c.argW(6));
	c.cpu.set16(R_AX, (uint16_t)p);
	c.cpu.set16(R_DX, (uint16_t)(p >> 16));
	c.cpu.loadSeg(S_ES, es);
}

// procedure GlobalFreePtr(p: Pointer)   (7:3FAE)
uint32_t globalFreePtr(Ctx &c, uint16_t sel) {
	uint16_t h = (uint16_t)c.callImport("KERNEL", 21, Args().w(sel)); // GlobalHandle
	c.callImport("KERNEL", 19, Args().w(h)); // GlobalUnlock
	return c.callImport("KERNEL", 17, Args().w(h)); // GlobalFree
}
void GlobalFreePtr(Ctx &c) {
	uint16_t es = c.cpu.s[S_ES].sel;
	uint32_t res = globalFreePtr(c, c.argW(8));
	c.cpu.set16(R_AX, (uint16_t)res);
	c.cpu.set16(R_DX, (uint16_t)(res >> 16));
	c.cpu.loadSeg(S_ES, es);
}

// function MemAlloc(flags: Word; size: Longint): Pointer   (9:3E99)
// Out of memory: the game ends with the message (and nil, the original's
// uninitialised result).
void MemAlloc(Ctx &c) {
	uint16_t es = c.cpu.s[S_ES].sel;
	c.s32(g_allocCount, c.g32(g_allocCount) + 1);
	uint32_t p = globalAllocPtr(c, c.argW(10), (uint32_t)c.argW(8) << 16 | c.argW(6));
	if (!p) {
		c.s8(g_leaveRoom, 1);
		c.s8(g_quit, 1);
		c.callFar(25, 0x0DCF, Args().p(P(c.m.segSel[9], 0x3E78)).p(c.ds(g_errorMsg)).w(0x46)); // SYS_StrStore "Nicht genug Speicher vorhanden !"
	}
	c.cpu.loadSeg(S_ES, es);
	c.retD(p);
}

// function MemFree(p: Pointer): Word   (9:3EF6)
void MemFree(Ctx &c) {
	uint16_t es = c.cpu.s[S_ES].sel;
	c.s32(g_freeCount, c.g32(g_freeCount) + 1);
	uint32_t res = globalFreePtr(c, c.argW(8));
	c.cpu.set16(R_DX, (uint16_t)(res >> 16));
	c.cpu.loadSeg(S_ES, es);
	c.retW((uint16_t)res);
}

void MemUnitInit(Ctx &c) {
	c.s32(g_allocCount, 0);
	c.s32(g_freeCount, 0);
}

// procedure GetIntVec(n: Byte; var vec: Pointer)   (9:3F46): DOS 35h
void GetIntVec(Ctx &c) {
	Regs r = c.entryRegs();
	r.ax = (uint16_t)(0x3500 | c.argB(10));
	c.intRegs(0x21, r);
	Ptr vec = P(c.argW(8), c.argW(6));
	c.ww(vec, 0, r.bx);
	c.ww(vec, 2, r.es);
	c.cpu.loadSeg(S_ES, vec.sel);
}

// procedure SetIntVec(n: Byte; vec: Pointer)   (9:3F5E): DOS 25h
void SetIntVec(Ctx &c) {
	Regs r = c.entryRegs();
	r.ax = (uint16_t)(0x2500 | c.argB(10));
	r.dx = c.argW(6);
	r.ds = c.argW(8);
	c.intRegs(0x21, r);
	c.cpu.set16(R_AX, r.ax);
}

Register reg({
	{"MemMove", 9, 0x3F19, 10, FAR, MemMove},
	{"MemCopyToVram", 9, 0x3E5E, 10, FAR, MemCopyToVram},
	{"GlobalAllocPtr", 7, 0x3F93, 6, FAR, GlobalAllocPtr},
	{"GlobalFreePtr", 7, 0x3FAE, 4, FAR, GlobalFreePtr},
	{"MemAlloc", 9, 0x3E99, 6, FAR | RET_DXAX, MemAlloc},
	{"MemFree", 9, 0x3EF6, 4, FAR | RET_AX, MemFree},
	{"MemUnitInit", 9, 0x3F31, 0, FAR, MemUnitInit},
	{"GetIntVec", 9, 0x3F46, 6, FAR, GetIntVec},
	{"SetIntVec", 9, 0x3F5E, 6, FAR, SetIntVec},
});

} // namespace
} // namespace native

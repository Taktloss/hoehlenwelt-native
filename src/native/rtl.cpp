// Runtime routines the decompiler cannot translate (tools/decomp.py), written
// by hand instruction by instruction: register results and flags as the
// original leaves them, checked by the verifier like everything else.
#include "globals.h"
#include "native.h"
#include "game.h"

namespace native {
namespace {

void setFlags(Ctx &c, uint32_t mask, uint32_t set) {
	c.cpu.flags = (c.cpu.flags & ~mask) | (set & mask);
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
	uint16_t dsAlias = (uint16_t)(c.m.segSel[9] + c.g16(g_selectorInc));
	uint16_t es = valid(f[8]) ? f[8] : c.cpu.s[S_ES].sel;
	uint16_t ds = valid(f[7]) ? f[7] : dsAlias;
	Regs r{f[0], f[1], f[2], f[3], f[5], f[6], es};
	r.ds = ds;
	// the flags the interrupt sees (and a BIOS service may hand back
	// unchanged): those of "add ax, [0x12A]" computing the alias, ZF from the
	// last verr (on the record's DS)
	{
		uint16_t a1 = c.m.segSel[9], a2 = c.g16(g_selectorInc);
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

// the word the loader patched into the code at 25:off (relocated
// selectors: KERNEL.114 __AHINCR, the __0000H/__A000H/... selectors)
uint16_t fixup(Ctx &c, uint16_t off) {
	return c.rw(P(c.m.segSel[25], off));
}

// 25:0007  System unit initialisation (called first by the main program).
// Not verified: the verifier's nested run of the original start routine
// (stack limits from SP, DPMI vectors, Input/Output) leaves the game
// hanging; the scenarios check it, every one of them starts with it.
void SysInit(Ctx &c) {
	const uint16_t cs = c.m.segSel[25], dg = c.m.segSel[26];
	Regs r = c.entryRegs();
	c.s16(g_prefixSeg, r.es); // PSP selector
	c.s16(g_startDI, r.di);
	uint16_t sp = (uint16_t)(c.cpu.sp() + 4);
	c.ww(c.ss(0xA), 0, 0x10);
	c.ww(c.ss(0xC), 0, sp);
	c.ww(c.ss(0xE), 0, sp);
	c.cpu.set16(R_BP, 0); // xor bp, bp: the main program's frame chain ends here
	r.ax = 0x400; // DPMI version: CL = processor type
	c.intRegs(0x31, r);
	c.s8(g_test8086, (uint8_t)((uint8_t)r.cx - 1));
	r.cx = (uint16_t)((r.cx & 0xFF00) | (uint8_t)((uint8_t)r.cx - 1));
	c.s16(g_selectorInc, fixup(c, 0x39)); // __AHINCR
	c.s16(g_seg0040, fixup(c, 0x3F)); // __0040H (System.Seg0040)
	c.s16(g_windowSel, fixup(c, 0x45)); // __A000H
	c.s16(g_segB000, fixup(c, 0x4B)); // __B000H
	c.s16(g_segB800, fixup(c, 0x51)); // __B800H
	// save 21 real mode interrupt vectors (table at cs:0242: AL, vector)
	uint16_t di = 0xFE5E, si = 0x242;
	for (int k = 0x15; k > 0; k--) {
		uint16_t w = c.rw(P(cs, si));
		si += 2;
		r.bx = (uint16_t)((r.bx & 0xFF00) | (w >> 8));
		r.ax = (uint16_t)(0x200 | (w & 0xFF));
		r.si = si;
		r.di = di;
		c.intRegs(0x31, r);
		c.s16(di, r.dx);
		c.s16((uint16_t)(di + 2), r.cx);
		di += 4;
	}
	r.cx = 0; // the loop counter
	r.si = si;
	r.di = di;
	uint16_t es = (uint16_t)(cs + fixup(c, 0x75));
	r.ax = es;
	c.ww(P(es, 2), 0, c.g16(g_savedIntVecs + 0x14));
	c.ww(P(es, 4), 0, c.g16(g_savedIntVecs + 0x16));
	r.es = es;
	r.ax = c.g16(g_savedIntVecs + 0x16);
	auto dpmi = [&](uint16_t ax, uint8_t bl, uint16_t dx) {
		r.ax = ax;
		r.bx = (uint16_t)((r.bx & 0xFF00) | bl);
		r.dx = dx;
		r.cx = cs;
		c.intRegs(0x31, r);
	};
	dpmi(0x203, 0, 0x14F); // exception 0 (divide error)
	r.ax = 0xFB43;
	r.bx = 0x100;
	c.intRegs(0x2F, r);
	if (r.bx != 0xFB43) {
		dpmi(0x203, 0xC, 0x155); // stack fault
		dpmi(0x203, 0xD, 0x15B); // general protection
	}
	dpmi(0x205, 0x21, 0x1A2); // int 21h
	r.bx = (uint16_t)((r.bx & 0xFF00) | 0x23);
	r.si = 0x1C8;
	c.callRegs(25, 0x0108, false, r); // Ctrl-Break
	r.bx = (uint16_t)((r.bx & 0xFF00) | 0x24);
	r.si = 0x1D8;
	c.callRegs(25, 0x0108, false, r); // critical error
	c.cpu.set16(R_AX, r.ax);
	c.cpu.set16(R_BX, r.bx);
	c.cpu.set16(R_CX, r.cx);
	c.cpu.set16(R_DX, r.dx);
	c.cpu.set16(R_SI, r.si);
	c.cpu.set16(R_DI, r.di);
	c.cpu.loadSeg(S_ES, r.es);
	// Input and Output: Assign(f, ''); Reset(Input); Rewrite(Output)
	c.callFar(25, 0x05F2, Args().w(dg).w(0xFC5E).w(cs).w(0x26C)); // SYS_AssignText
	c.callFar(25, 0x0670, Args().w(dg).w(0xFC5E));                 // SYS_ResetText
	c.callFar(25, 0x05F2, Args().w(dg).w(0xFD5E).w(cs).w(0x26C));
	c.callFar(25, 0x0675, Args().w(dg).w(0xFD5E)); // SYS_RewriteText
	c.s16(g_exitProc, 0x11C); // ExitProc := the System unit's exit procedure
	c.s16(g_exitProc + 2, cs);
	c.cpu.loadSeg(S_DS, dg);
	c.bpOut = 0;
}

// 25:02E3  call the ExitProc chain: every procedure is removed from
// ExitProc before it runs and may install the next one
void ExitChain(Ctx &c) {
	for (;;) {
		uint16_t off = c.g16(g_exitProc), seg = c.g16(g_exitProc + 2);
		c.cpu.set16(R_BX, off);
		c.cpu.loadSeg(S_ES, seg);
		c.cpu.set16(R_AX, seg);
		if (!(seg | off)) {
			c.cpu.flags |= F_ZF;
			return;
		}
		c.s16(g_exitProc, 0);
		c.s16(g_exitProc + 2, 0);
		c.s16(g_inOutRes, 0); // InOutRes
		c.cpu.set16(R_AX, 0x2E3);
		c.callFarPtr(P(seg, off));
	}
}

// 25:0271  Halt(ExitCode in AX): exit procedures, "Runtime error N at
// SSSS:OOOO." when ErrorAddr is set, then DOS function 4Ch
void SysHalt(Ctx &c) {
	c.cpu.loadSeg(S_DS, c.m.segSel[26]);
	c.s16(g_exitCode, c.cpu.ax());
	c.s16(g_errorAddr, 0); // ErrorAddr
	c.s16(g_errorAddr + 2, 0);
	if (c.g16(g_prefixSeg))
		ExitChain(c);
	Regs r = c.entryRegs();
	if (c.g16(g_errorAddr) | c.g16(g_errorAddr + 2)) {
		r.cx = 10;
		r.ax = c.g8(g_exitCode);
		r.bx = 0x149;
		c.callRegs(25, 0x0301, false, r); // the number into the message
		r.cx = 0x10;
		r.ax = c.g16(g_errorAddr + 2);
		r.bx = 0x151;
		c.callRegs(25, 0x0301, false, r);
		r.ax = c.g16(g_errorAddr);
		r.bx = 0x156;
		c.callRegs(25, 0x0301, false, r);
		r.ax = (uint16_t)((r.ax & 0xFF) | 0x900);
		r.dx = 0x138;
		c.intRegs(0x21, r);
	}
	r.ax = (uint16_t)(0x4C00 | c.g8(g_exitCode));
	c.intRegs(0x21, r); // terminates
}

// procedure SysExitProc   (25:011C), the System unit's exit procedure:
// Input and Output closed, the 21 real mode interrupt vectors saved at
// start-up put back (the table at CS:0242: AL, vector)
void SysExitProc(Ctx &c) {
	uint16_t cs = c.m.segSel[25], dg = c.cpu.s[S_DS].sel;
	c.callFar(25, 0x06CA, Args().w(dg).w(0xFC5E)); // SYS_CloseText(Input)
	c.callFar(25, 0x06CA, Args().w(dg).w(0xFD5E)); // SYS_CloseText(Output)
	Regs r = c.entryRegs();
	r.ax = c.cpu.ax();
	r.bx = (uint16_t)c.cpu.r[R_BX];
	r.cx = (uint16_t)c.cpu.r[R_CX];
	r.dx = c.cpu.dx();
	r.es = c.cpu.s[S_ES].sel;
	uint16_t di = g_savedIntVecs, si = 0x242;
	for (int k = 0x15; k > 0; k--) {
		uint16_t w = c.rw(P(cs, si));
		si += 2;
		r.bx = (uint16_t)((r.bx & 0xFF00) | (w >> 8));
		r.ax = (uint16_t)((0x200 | (w & 0xFF)) + 1); // DPMI: set real mode vector
		r.dx = c.g16(di);
		r.cx = c.g16((uint16_t)(di + 2));
		r.si = si;
		r.di = di;
		c.intRegs(0x31, r);
		di += 4;
	}
	c.cpu.set16(R_AX, r.ax);
	c.cpu.set16(R_BX, r.bx);
	c.cpu.set16(R_CX, 0);
	c.cpu.set16(R_DX, r.dx);
	c.cpu.set16(R_SI, si);
	c.cpu.set16(R_DI, di);
	c.cpu.loadSeg(S_ES, r.es);
}

// 25:01A2  the System unit's int 21h handler: the call goes to the
// previous handler (saved at CS:2) with interrupts enabled; a Ctrl-Break
// seen meanwhile (the int 23h handler 25:01C8 sets CS:6) ends the program
// with Halt(255), else the previous handler's registers and flags return
void SysInt21(Ctx &c) {
	Regs r = c.entryRegs();
	uint16_t cs = c.m.segSel[25];
	c.cpu.flags |= F_IF;
	c.callRegsPtr(P(c.rw(P(cs, 4)), c.rw(P(cs, 2))), r, Args().w((uint16_t)c.cpu.flags));
	c.cpu.loadSeg(S_ES, r.es);
	if (!c.rb(P(cs, 6)))
		return;
	uint16_t alias = (uint16_t)(cs + c.g16(g_selectorInc)); // writable alias of the code segment
	c.wb(P(alias, 6), 0, 0);
	r.ax = 0xFF;
	c.callRegs(25, 0x0271, true, r); // SYS_Halt
}

Register reg({
	{"SysExitProc", 25, 0x011C, 0, FAR | NO_VERIFY, SysExitProc},
	{"SysInt21", 25, 0x01A2, 2, FAR | RET_AX | RET_FLAGS, SysInt21},
	{"AllocDosBlock", 25, 0x0433, 0, NEAR, AllocDosBlock},
	{"Intr", 9, 0x3F7C, 6, FAR, Intr},
	{"SysInit", 25, 0x0007, 0, FAR | NO_VERIFY, SysInit},
	{"ExitChain", 25, 0x02E3, 0, NEAR | NO_VERIFY, ExitChain},
	{"SysHalt", 25, 0x0271, 0, FAR | NO_VERIFY, SysHalt},
});

} // namespace
} // namespace native

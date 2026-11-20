// Native replacements for functions of HW.EXE.
//
// The port proceeds function by function: a replaced function gets a host
// trap at its entry point, so every call from the original code lands in the
// C++ implementation. Native code reads its arguments from the original stack
// frame, works on the original data in guest memory and may call functions
// that are not ported yet (callFar/callNear). Once every function is native,
// the interpreter and HW.EXE are no longer needed.
//
// Each implementation is registered with the NE segment:offset of the
// original, its calling convention and the number of argument bytes it
// removes from the stack (the operand of "retf N"/"ret N").
//
// Verification: with HWSAGA_VERIFY the original is executed on a snapshot of
// the machine before each native call and the results are compared (memory,
// video memory, palette and the result registers).
#pragma once

#include <cstdint>
#include <initializer_list>
#include <string>
#include <vector>

#include "../machine.h"

namespace native {

struct Ptr {
	uint16_t off = 0, sel = 0;
	bool null() const { return off == 0 && sel == 0; }
	Ptr operator+(int d) const { return {(uint16_t)(off + d), sel}; }
};

inline Ptr P(uint16_t sel, uint16_t off) { return {off, sel}; }

// registers exchanged with a guest function that takes or returns values in
// registers (runtime helpers, assembler routines)
struct Regs {
	uint16_t ax, bx, cx, dx, si, di, es;
	// DS for the call and the 386 segment registers: loaded before the call
	// unless 0 (then the current ones stay, DGROUP for DS); FS and GS are
	// read back afterwards
	uint16_t ds = 0, fs = 0, gs = 0;
	uint16_t dsOut = 0; // DS as the callee left it (helpers that return a DS)
};

class Ctx;
using Impl = void (*)(Ctx &);

enum Flags : uint32_t {
	FAR = 0,
	NEAR = 1 << 0,
	// do not verify against the original (I/O, timing or waiting functions)
	NO_VERIFY = 1 << 1,
	// result registers compared by the verifier
	RET_AL = 1 << 2,
	RET_AX = 1 << 3,
	RET_DXAX = 1 << 4,
	RET_BXCX = 1 << 5,
	RET_FLAGS = 1 << 6, // CF, ZF, SF, OF
	// a pass-through hook (runs the original) that ends a verification: when
	// a verified function reaches it, original and native run are compared
	// at that point (memory and the hook's arguments), e.g. RoomLoop at the
	// end of every room setup, which would otherwise wait for input
	BOUNDARY = 1 << 7,
	// the native code covers the body of an interrupt handler (entered
	// behind its register pushes): it ends by jumping to the original
	// epilogue at offset Fn::pop (pop ...; iret) in the same segment
	EXIT_JUMP = 1 << 8,
	// a Pascal interrupt procedure, registered at its prologue: the
	// registers are pushed (AX BX CX DX SI DI DS ES) as the original does,
	// the native code is the body, then the registers are popped and the
	// procedure returns with iret
	INTERRUPT = 1 << 9,
};

struct Fn {
	const char *name;
	uint16_t seg, off;
	uint16_t pop; // argument bytes removed on return
	uint32_t flags;
	Impl impl;
};

// static registration: native::Register reg({ {...}, {...} });
struct Register {
	Register(std::initializer_list<Fn> fns);
};

// arguments for calls into guest code, pushed in Pascal order
class Args {
public:
	Args &w(uint16_t v) { words.push_back(v); return *this; }
	Args &b(uint8_t v) { return w(v); }
	Args &d(uint32_t v) { return w((uint16_t)(v >> 16)).w((uint16_t)v); }
	Args &p(Ptr v) { return w(v.sel).w(v.off); }
	std::vector<uint16_t> words;
};

class Ctx {
public:
	Ctx(Machine &m, const Fn &f);

	Machine &m;
	Cpu &cpu;
	const Fn &fn;

	// ---- arguments, addressed like the original after "push bp; mov bp,sp":
	// the first word above the return address is [bp+4] (near) or [bp+6] (far)
	// [bp + off] wraps within SS as in the original: a frame bigger than 32K
	// (DialogRun's) reaches its deepest locals as [bp + positive offset]
	uint32_t argAddr(int bp) const {
		return cpu.s[S_SS].base + (uint16_t)(frame_ - cpu.s[S_SS].base + bp - 2);
	}
	uint16_t argW(int bp) const { return m.read16(argAddr(bp)); }
	int16_t argI(int bp) const { return (int16_t)argW(bp); }
	uint8_t argB(int bp) const { return (uint8_t)argW(bp); }
	uint32_t argD(int bp) const { return argW(bp) | ((uint32_t)argW(bp + 2) << 16); }
	Ptr argP(int bp) const { return {argW(bp), argW(bp + 2)}; }
	// some originals modify their (by-value) arguments on the stack
	void setArgW(int bp, uint16_t v) { m.write16(argAddr(bp), v); }
	void setArgB(int bp, uint8_t v) { m.write8(argAddr(bp), v); }

	// ---- guest memory (offsets wrap at 64 KB like the original)
	uint32_t lin(Ptr p) const { return m.selBase(p.sel) + p.off; }
	uint8_t rb(Ptr p, int o = 0) const { return m.read8(m.selBase(p.sel) + (uint16_t)(p.off + o)); }
	uint16_t rw(Ptr p, int o = 0) const { return m.read16(m.selBase(p.sel) + (uint16_t)(p.off + o)); }
	uint32_t rd(Ptr p, int o = 0) const { return m.read32(m.selBase(p.sel) + (uint16_t)(p.off + o)); }
	Ptr rp(Ptr p, int o = 0) const { return {rw(p, o), rw(p, o + 2)}; }
	void wb(Ptr p, int o, uint8_t v) { m.write8(m.selBase(p.sel) + (uint16_t)(p.off + o), v); }
	void ww(Ptr p, int o, uint16_t v) { m.write16(m.selBase(p.sel) + (uint16_t)(p.off + o), v); }
	void wd(Ptr p, int o, uint32_t v) { m.write32(m.selBase(p.sel) + (uint16_t)(p.off + o), v); }
	// Pascal string (length byte + characters)
	std::string pstr(Ptr p) const;
	void setPstr(Ptr p, const std::string &s, int maxLen = 255);

	// ---- globals in the data segment (DS = segment 26)
	Ptr ds(uint16_t off) const { return {off, m.segSel[26]}; }
	uint8_t g8(uint16_t off) const { return rb(ds(off)); }
	uint16_t g16(uint16_t off) const { return rw(ds(off)); }
	int16_t gi16(uint16_t off) const { return (int16_t)rw(ds(off)); }
	uint32_t g32(uint16_t off) const { return rd(ds(off)); }
	Ptr gp(uint16_t off) const { return rp(ds(off)); }
	void s8(uint16_t off, uint8_t v) { wb(ds(off), 0, v); }
	void s16(uint16_t off, uint16_t v) { ww(ds(off), 0, v); }
	void s32(uint16_t off, uint32_t v) { wd(ds(off), 0, v); }

	// ---- results
	void retW(uint16_t v) { cpu.set16(R_AX, v); }
	void retB(uint8_t v) { cpu.setAL(v); }
	void retD(uint32_t v) { cpu.set16(R_AX, (uint16_t)v); cpu.set16(R_DX, (uint16_t)(v >> 16)); }
	// leave through a guest address instead of returning: the stack is as
	// at entry (return address on top), e.g. the runtime error exit
	void jumpOut(uint16_t off);
	// BP the function hands back (runNative restores the caller's otherwise)
	int32_t bpOut = -1;
	void retP(Ptr p) { cpu.set16(R_AX, p.off); cpu.set16(R_DX, p.sel); }

	// ---- calls into functions that are still original code (NE seg:off)
	uint32_t callFar(int seg, uint16_t off, const Args &a = Args());
	uint32_t callNear(int seg, uint16_t off, const Args &a = Args());
	// a far call through a pointer (an interrupt handler chained with
	// "pushf; call far [old]": the flags are the first argument word)
	uint32_t callFarPtr(Ptr target, const Args &a = Args());
	// a call with register arguments and results: r is loaded into the CPU
	// before and read back after the call (including ES)
	void callRegs(int seg, uint16_t off, bool far, Regs &r, const Args &a = Args());
	// the same for a far call through a pointer (an interrupt vector, a driver)
	void callRegsPtr(Ptr t, Regs &r, const Args &a = Args());
	void callRegsAt(uint16_t sel, uint16_t off, bool far, Regs &r, const Args &a = Args());
	Regs entryRegs() const;
	// a software interrupt (DOS, BIOS, DPMI) with the registers in r;
	// returns the flags afterwards (CF = error for most DOS functions)
	uint16_t intRegs(uint8_t n, Regs &r);
	// a call of a KERNEL or RTM import (GlobalDosAlloc, ...): result dx:ax;
	// callImportRegs with register arguments and results (InitTask)
	uint32_t callImport(const char *module, int ordinal, const Args &a = Args());
	void callImportRegs(const char *module, int ordinal, Regs &r, const Args &a = Args());
	// one step of a busy-wait loop: lets time pass and interrupts run (the
	// original polls a flag that a timer or keyboard handler sets)
	void poll();
	// run the original implementation of this function with the same
	// arguments and registers (fallback for rare cases)
	void callOriginal();

	// ---- I/O ports (VGA DAC, ...)
	void out8(uint16_t port, uint8_t v) { m.out8(port, v); }
	// a port read takes time (1 us): native loops polling a port (the
	// vertical retrace) would never see it change otherwise
	// Interrupts raised meanwhile are taken right away, as in the original
	// polling loop: pending until the next guest call they would run at
	// another point (after a VESA bank switch, for instance)
	uint8_t in8(uint16_t port) {
		m.cpu.icount += Machine::INSTR_PER_US;
		m.nativePortRead = true;
		uint8_t v = m.in8(port);
		m.nativePortRead = false;
		m.servicePoint(); // interrupts are taken here, through a guest stub
		return v;
	}

	// ---- a stack frame like "enter size, 0" of the original: locals that
	// are passed by address (buffers, var parameters) live in guest memory
	// at [bp - N] = frame() + (-N); SP and BP are restored on return
	Ptr frame(uint16_t size);
	Ptr ss(uint16_t off) const { return {off, cpu.s[S_SS].sel}; }

	// register state at entry (for register-convention helpers)
	uint32_t entryR[8];
	uint32_t entryFlags;

private:
	uint32_t frame_; // linear address of the return address
};

// install all registered functions into the loaded program
// spec (HWSAGA_NATIVE): "" or "all" = everything, "none", or a comma list
// of names; "-name" disables single functions
void install(Machine &m, const std::string &spec, const std::string &verifySpec);
// summary of the port (names, counts)
void printStatus(Machine &m);
// verification statistics at exit
void printVerifyReport();

} // namespace native

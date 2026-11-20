// Sound effects (segment 23): 8-bit samples on the Sound Blaster, played
// by single-cycle DMA (DSP command 14h) from a buffer in DOS memory. A
// sample crossing a 64K DMA page plays in two parts, the interrupt handler
// starting the second; a looping sample restarts from its interrupt.
//
// The samples have 20 slots (g_samples, 1-based); the volume is applied to
// the DOS buffer from a copy of the data on the heap.
#include <cstdio>

#include "globals.h"
#include "native.h"

namespace native {
namespace {

constexpr uint8_t SFX_SB = 1, SLOTS = 20;
// a slot (g_samples)
constexpr uint16_t SLOT_SIZE = 0x1A;
constexpr uint16_t S_PAGE = 0, S_ADDR = 1, S_COUNT = 3, S_COUNT2 = 5, S_BUFFER = 7, S_DATA = 0xB, S_LENGTH = 0xF,
                   S_LOADED = 0x11, S_DOS_SEL = 0x12, S_START = 0x14, S_DOS_SEG = 0x16, S_RATE = 0x18;
constexpr uint32_t FILE_UNIT = 10000000; // a resource reference: file number * FILE_UNIT + offset
// the 8237's page registers of DMA channels 0..3
constexpr uint8_t DMA_PAGE_PORT[4] = {0x87, 0x83, 0x81, 0x82};
constexpr uint16_t ISR_OFF = 0x2341; // the interrupt handler's entry (its register pushes)

uint16_t slot(uint8_t s) { return (uint16_t)(g_samples + (uint8_t)(s - 1) * SLOT_SIZE); }
Ptr farAt(Ctx &c, uint16_t at) { return P(c.g16(at + 2), c.g16(at)); }
uint16_t sbPort(Ctx &c, uint16_t reg) { return (uint16_t)(c.g16(g_sbPort) + reg); }
uint8_t dma(Ctx &c) { return c.g8(g_sbDma); }
uint8_t pagePort(Ctx &c) { return dma(c) < 4 ? DMA_PAGE_PORT[dma(c)] : 0; }

// 23:24FD  procedure SbDspWrite(b: Byte): once the DSP takes it
void dspWrite(Ctx &c, uint8_t b) {
	while (c.in8(sbPort(c, 0xC)) & 0x80) {
	}
	c.out8(sbPort(c, 0xC), b);
	c.cpu.set16(R_AX, (uint16_t)((c.cpu.ax() & 0xFF00) | b));
}

// a DMA transfer (read, single mode) of count+1 bytes at page:addr
void startDma(Ctx &c, uint8_t page, uint16_t addr, uint16_t count) {
	c.out8(0xA, (uint8_t)(dma(c) + 4)); // the channel masked
	c.out8(0xC, 0);
	c.out8(0xB, (uint8_t)(0x48 + dma(c)));
	uint16_t port = (uint8_t)(dma(c) * 2);
	c.out8(port, (uint8_t)addr);
	c.out8(port, (uint8_t)(addr >> 8));
	c.out8(pagePort(c), page);
	c.out8(port + 1, (uint8_t)count);
	c.out8(port + 1, (uint8_t)(count >> 8));
	c.out8(0xA, dma(c));
}

// the DSP's 8-bit single-cycle output of n+1 bytes (the original's low
// byte only less one)
void startDsp(Ctx &c, uint8_t lo, uint8_t hi) {
	dspWrite(c, 0x14);
	dspWrite(c, (uint8_t)(lo - 1));
	dspWrite(c, hi);
}

// the volume (0..100) applied: the heap copy into the DOS buffer, each
// byte as (b - 80h) * volume / 100 (the original's: the sign not restored)
void applyVolume(Ctx &c, uint8_t s, uint8_t volume) {
	uint16_t sl = slot(s);
	Ptr buf = farAt(c, sl + S_BUFFER), data = farAt(c, sl + S_DATA);
	uint16_t n = (uint16_t)(c.g16(sl + S_LENGTH) - 1);
	for (uint16_t k = 0; k != (uint16_t)(n + 1); k++)
		c.wb(buf, k, c.rb(data, k));
	uint16_t k = 0;
	do {
		uint16_t v = (uint16_t)((uint8_t)(c.rb(buf, k) - 0x80) * volume);
		c.wb(buf, k, (uint8_t)(v / 100));
		k++;
	} while (--n);
	c.cpu.loadSeg(S_ES, buf.sel);
}

// procedure SampleApplyVolume(s, volume: Byte)   (23:082D)
void SampleApplyVolume(Ctx &c) { applyVolume(c, c.argB(8), c.argB(6)); }

// procedure SamplesApplyVolume(volume: Byte)   (23:089A): all loaded
void SamplesApplyVolume(Ctx &c) {
	for (uint8_t s = 1; s <= SLOTS; s++)
		if (c.g8(slot(s) + S_LOADED) == 1)
			applyVolume(c, s, c.argB(6));
}

// the IRQ line of the Sound Blaster masked (or unmasked) at its PIC
void maskIrq(Ctx &c, bool mask) {
	uint8_t irq = c.g8(g_sbIrq);
	uint16_t port = irq < 8 ? 0x21 : 0xA1;
	uint8_t bit = (uint8_t)(1 << ((irq < 8 ? irq : irq - 8) & 0x1F));
	uint8_t m = c.in8(port);
	c.out8(port, mask ? (uint8_t)(m | bit) : (uint8_t)(m & ~bit));
}
uint8_t irqVector(Ctx &c) {
	uint8_t irq = c.g8(g_sbIrq);
	return (uint8_t)(irq < 8 ? irq + 8 : irq + 0x68);
}

// procedure SbIsr; interrupt   (23:2341): the end of a DMA transfer
// The second part of a split sample; else a looping sample again; else
// the old vector back.
void SbIsr(Ctx &c) {
	c.in8(sbPort(c, 0xE)); // acknowledge
	uint16_t sl = slot(c.g8(g_sampleSlot));
	if (c.g8(g_sampleSplit)) { // from the next 64K page
		startDma(c, (uint8_t)(c.g8(sl + S_PAGE) + 1), 0, c.g16(sl + S_COUNT2));
		uint16_t n = c.g16(sl + S_COUNT2);
		startDsp(c, (uint8_t)n, (uint8_t)((uint16_t)(n - 1) >> 8));
		c.s8(g_sampleSplit, 0);
	} else if (c.g8(g_sampleLoop)) {
		if (c.g16(sl + S_COUNT2))
			c.s8(g_sampleSplit, 1);
		startDma(c, c.g8(sl + S_PAGE), c.g16(sl + S_ADDR), c.g16(sl + S_COUNT));
		uint16_t n = c.g16(sl + S_COUNT);
		startDsp(c, (uint8_t)n, (uint8_t)(n >> 8));
	} else {
		maskIrq(c, true);
		Regs r = c.entryRegs();
		r.ax = (uint16_t)(0x2500 | irqVector(c)); // DOS: set the vector
		r.dx = c.g16(g_oldSbIrqVec);
		r.ds = c.g16(g_oldSbIrqVec + 2);
		c.intRegs(0x21, r);
		maskIrq(c, false);
		if (c.g8(g_sbIrq) >= 8)
			c.out8(0xA0, 0x20);
	}
	c.out8(0x20, 0x20); // end of interrupt
}

// procedure SbHaltDma   (23:2516): DSP command D0h
void SbHaltDma(Ctx &c) { dspWrite(c, 0xD0); }

// procedure SampleLoad(s: Byte; ref: Longint; rate: Word)   (23:2527)
// The sample at the resource ref (a longint length, then the data) into
// slot s: a DOS buffer for the DMA, the heap copy, the volume applied.
void SampleLoad(Ctx &c) {
	uint16_t bp = c.frame(0x28C).off;
	if (c.g8(g_sfxType) != SFX_SB)
		return;
	uint8_t s = c.argB(12);
	uint32_t ref = (uint32_t)c.argW(10) << 16 | c.argW(8);
	uint16_t sl = slot(s);
	Ptr name = c.ss((uint16_t)(bp - 0x180)), file = c.ss((uint16_t)(bp - 0x80));
	char digits[8]; // the file: the CD path + "HW." + the number in 3 digits
	snprintf(digits, sizeof digits, "%03d", (int)((int32_t)ref / (int32_t)FILE_UNIT));
	Ptr path = c.ds(g_cdPath);
	uint8_t n = c.rb(path);
	for (int k = 1; k <= n; k++)
		c.wb(name, k, c.rb(path, k));
	for (const char *p = "HW."; *p; p++)
		c.wb(name, ++n, (uint8_t)*p);
	for (const char *p = digits; *p; p++)
		c.wb(name, ++n, (uint8_t)*p);
	c.wb(name, 0, n);
	c.callFar(25, 0x0ACA, Args().p(file).p(name)); // SYS_Assign
	c.callFar(25, 0x0B05, Args().p(file).w(1)); // SYS_Reset
	c.callFar(25, 0x0C58, Args().p(file).d((uint32_t)((int32_t)ref % (int32_t)FILE_UNIT))); // SYS_Seek
	c.callFar(25, 0x0BF0, Args().p(file).p(c.ds(sl + S_LENGTH)).w(4).d(0)); // SYS_BlockRead
	uint16_t length = c.g16(sl + S_LENGTH);
	uint32_t dos = c.callImport("KERNEL", 184, Args().d(length)); // GlobalDosAlloc: DX segment, AX selector
	c.s16(sl + S_DOS_SEL, (uint16_t)dos);
	c.s16(sl + S_BUFFER, 0);
	c.s16(sl + S_BUFFER + 2, (uint16_t)dos);
	c.s32(sl + S_DATA, c.callFar(9, 0x3E99, Args().w(c.g8(g_allocFlag)).d(length))); // MemAlloc
	c.s16(sl + S_DOS_SEG, (uint16_t)(dos >> 16));
	c.s16(sl + S_START, 1);
	c.callFar(25, 0x0BF0, Args().p(file).d(c.g32(sl + S_BUFFER)).w(length).d(0)); // SYS_BlockRead
	c.callFar(9, 0x3E5E, Args().d(c.g32(sl + S_BUFFER)).d(c.g32(sl + S_DATA)).w(length)); // MemCopyToVram: the heap copy
	c.s8(sl + S_LOADED, 1);
	c.s16(sl + S_RATE, c.argW(6));
	c.callFar(23, 0x082D, Args().w(s).w(c.g8(g_sfxVolume))); // SampleApplyVolume
	c.callFar(25, 0x0B86, Args().p(file)); // SYS_Close
}

// procedure SamplePlay(s, loop: Byte)   (23:2789)
// The DMA from the DOS buffer's physical address (behind its first byte),
// in two parts across a 64K page (the original's split: the part up to
// address mod FFFFh), the handler on the IRQ, the DSP's time constant
// 256 - 1000000 / rate.
void SamplePlay(Ctx &c) {
	uint8_t s = c.argB(8);
	uint16_t sl = slot(s);
	if (!c.g8(sl + S_LOADED))
		return;
	SbHaltDma(c);
	c.s8(g_sampleLoop, c.argB(6) ? s : 0);
	c.s8(g_sampleSlot, s);
	uint16_t seg = c.g16(sl + S_DOS_SEG), length = c.g16(sl + S_LENGTH);
	c.s8(g_sampleSplit, (uint32_t)(uint16_t)(seg << 4) + length > 0xFFFF);
	uint32_t addr = ((uint32_t)seg << 4) + c.g16(sl + S_START);
	c.s8(g_dmaPage, (uint8_t)((addr >> 16) & 0xF));
	uint16_t count; // the first part's count - 1
	if (!c.g8(g_sampleSplit)) {
		count = (uint16_t)(length - c.g16(sl + S_START) - 1);
		c.s16(sl + S_COUNT2, 0);
	} else {
		count = (uint16_t)(0 - (uint16_t)(addr % 0xFFFF));
		c.s16(sl + S_COUNT2, (uint16_t)(length - count - 3));
	}
	c.s8(sl + S_PAGE, c.g8(g_dmaPage));
	c.s16(sl + S_ADDR, (uint16_t)addr);
	c.s16(sl + S_COUNT, count);
	maskIrq(c, true);
	c.callFar(9, 0x3F46, Args().w(irqVector(c)).p(c.ds(g_oldSbIrqVec))); // GetIntVec
	c.callFar(9, 0x3F5E, Args().w(irqVector(c)).p(P(c.m.segSel[23], ISR_OFF))); // SetIntVec
	dspWrite(c, 0x40); // the time constant
	dspWrite(c, (uint8_t)(0x100 - 1000000 / c.g16(sl + S_RATE)));
	startDma(c, c.g8(g_dmaPage), (uint16_t)addr, count);
	maskIrq(c, false);
	startDsp(c, (uint8_t)count, (uint8_t)(count >> 8));
}

// procedure SampleFree(s: Byte)   (23:2BE7)
void SampleFree(Ctx &c) {
	if (c.g8(g_sfxType) != SFX_SB)
		return;
	uint8_t s = c.argB(6);
	uint16_t sl = slot(s);
	SbHaltDma(c);
	c.callImport("KERNEL", 185, Args().w(c.g16(sl + S_DOS_SEL))); // GlobalDosFree
	c.callFar(9, 0x3EF6, Args().d(c.g32(sl + S_DATA))); // MemFree
	c.cpu.set16(R_AX, s);
	c.s8(sl + S_LOADED, 0);
	c.s8(g_sampleLoop, 0);
	c.s8(g_sampleSlot, 0);
}

// 23:2C37  function SbDspReadByte: nested in SbDetect: the byte from the
// DSP's read port once its "data available" bit is set; after 10000 polls
// without it the parent's result (detected, [bp-3]) is cleared and the
// port read anyway. Run in the original's frame (pushed parent bp, return
// address, enter 4) so that the stack below is the same.
uint8_t dspReadByte(Ctx &c, uint16_t parentBp) {
	uint16_t sp = c.cpu.sp(), bp = c.cpu.bp();
	c.cpu.push16(parentBp);
	c.cpu.push16(0x2CC3);
	Ptr f = c.frame(4);
	c.wb(f + (-2), 0, 0);
	c.ww(f + (-4), 0, 0);
	while (!c.rb(f + (-2))) {
		c.ww(f + (-4), 0, (uint16_t)(c.rw(f + (-4)) + 1));
		c.wb(f + (-2), 0, (c.in8(sbPort(c, 0xE)) & 0x80) == 0x80);
		if (c.rw(f + (-4)) == 10000) {
			c.wb(f + (-2), 0, 1);
			c.wb(c.ss((uint16_t)(parentBp - 3)), 0, 0);
		}
	}
	uint8_t b = c.in8(sbPort(c, 0xA));
	c.wb(f + (-1), 0, b);
	c.cpu.set16(R_SP, sp);
	c.cpu.set16(R_BP, bp);
	return b;
}

// function SbDetect(a, b: Word): Boolean   (23:2C8A; the arguments are
// unused): the DSP reset (1 to the reset port, a vertical retrace, 0)
// answers with AAh within 100 reads; then the speaker is switched on
void SbDetect(Ctx &c) {
	Ptr f = c.frame(6);
	uint16_t bp = c.cpu.bp();
	c.wb(f + (-2), 0, 0);
	c.ww(f + (-6), 0, 0);
	c.out8(sbPort(c, 6), 1);
	c.callFar(5, 0x369B); // WaitVSync
	c.out8(sbPort(c, 6), 0);
	c.wb(f + (-3), 0, 1);
	while (!c.rb(f + (-2))) {
		c.ww(f + (-6), 0, (uint16_t)(c.rw(f + (-6)) + 1));
		c.wb(f + (-2), 0, dspReadByte(c, bp) == 0xAA);
		if (c.rw(f + (-6)) == 100) {
			c.wb(f + (-2), 0, 1);
			c.wb(f + (-3), 0, 0);
		}
	}
	if (c.rb(f + (-3)))
		dspWrite(c, 0xD1); // speaker on
	uint8_t ok = c.rb(f + (-3));
	c.wb(f + (-1), 0, ok);
	c.retB(ok);
}

Register reg({
	{"SbDetect", 23, 0x2C8A, 4, FAR | RET_AL, SbDetect},
	{"SampleApplyVolume", 23, 0x082D, 4, FAR, SampleApplyVolume},
	{"SamplesApplyVolume", 23, 0x089A, 2, FAR, SamplesApplyVolume},
	{"SbIsr", 23, 0x2341, 0, INTERRUPT | NO_VERIFY, SbIsr},
	{"SbHaltDma", 23, 0x2516, 0, FAR, SbHaltDma},
	{"SampleLoad", 23, 0x2527, 8, FAR, SampleLoad},
	{"SamplePlay", 23, 0x2789, 4, FAR, SamplePlay},
	{"SampleFree", 23, 0x2BE7, 2, FAR, SampleFree},
});

} // namespace
} // namespace native

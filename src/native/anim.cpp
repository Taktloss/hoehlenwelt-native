// Delta animations (segment 4): frame decoder for full-screen animations.
//
// Animation slot state in the data segment:
//   word  [0x306 + slot*2]          read position in the current buffer
//   byte  [0x30D + slot]            buffer index + 1 after the last frame
//   byte  [0x311 + slot]            current buffer index (1-based)
//   ptr   g_animBuffers[slot, i]           buffer i of the slot (i = 1..20)
//   word  [0x316]                   frame counter
#include "globals.h"
#include "native.h"

namespace native {
namespace {


// function AnimDecodeFrame(slot, frames, vsyncs: Byte): Boolean   (4:2C36)
//
// Decodes one frame of the slot's delta stream directly into the VESA
// window, starting in bank 0, then waits `vsyncs` retraces. Returns True
// when the stream is finished (code 0xFF); the slot then restarts.
//
// Codes: 0/1 skip 1, 2 skip u8, 3 skip u16, 4 one literal byte,
// 5 fill u8 count with byte, 6 fill u16 count with byte, 7 copy u8 count,
// 0xC7 next bank, 0xFD end of frame, 0xFE next buffer, 0xFF end of stream,
// any other code: copy u16 count bytes.
void AnimDecodeFrame(Ctx &c) {
	uint8_t vsyncs = c.argB(6), frames = c.argB(8), slot = c.argB(10);
	Machine &m = c.m;

	c.s16(g_frameCount, (uint16_t)(c.g16(g_frameCount) + frames));
	uint16_t pos = c.g16((uint16_t)(g_animPos + slot * 2));
	uint8_t buf = c.g8((uint16_t)(g_animBuf + slot));
	auto bufferPtr = [&](int i) { return c.gp((uint16_t)(g_animBuffers - 0x54 + slot * 0x50 + i * 4)); };
	// the original copies the buffer table at entry
	Ptr table[21];
	table[0] = bufferPtr(buf);
	for (int i = 2; i <= 20; i++)
		table[i - 1] = bufferPtr(i);

	uint16_t bankStep = (uint16_t)(0xFFFF / c.g16(g_vesaWinSizeM1));
	uint16_t bank = 0;
	m.setBank(bank);

	Ptr dst{0, c.g16(g_windowSel)};
	Ptr src = table[0] + pos;
	bool streamEnd = false;
	uint32_t base = m.selBase(dst.sel);
	auto put = [&](uint8_t v) {
		m.write8(base + dst.off, v);
		dst.off++;
	};
	auto get8 = [&]() {
		uint8_t v = c.rb(src);
		src.off++;
		return v;
	};
	auto get16 = [&]() {
		uint16_t v = c.rw(src);
		src.off += 2;
		return v;
	};
	auto copy = [&](uint16_t n) {
		for (uint16_t i = 0; i < n; i++)
			put(get8());
	};
	auto fill = [&](uint16_t n, uint8_t v) {
		for (uint16_t i = 0; i < n; i++)
			put(v);
	};

	for (;;) {
		uint8_t code = get8();
		if (code == 0xFD) {
			for (int i = 0; i < vsyncs; i++)
				m.waitUntilUs(m.nextRetraceUs());
			// the original's "dec frames; xor di,di; jne" never loops
			c.setArgB(8, (uint8_t)(frames - 1));
			break;
		}
		if (code == 0xFE) {
			src = table[buf];
			buf++;
			continue;
		}
		if (code == 0xFF) {
			streamEnd = true;
			break;
		}
		switch (code) {
		case 0xC7:
			bank = (uint16_t)(bank + bankStep);
			m.setBank(bank);
			dst.off = 0;
			break;
		case 0:
		case 1: dst.off++; break;
		case 2: dst.off = (uint16_t)(dst.off + get8()); break;
		case 3: dst.off = (uint16_t)(dst.off + get16()); break;
		case 4: put(get8()); break;
		case 5: {
			uint16_t w = get16();
			fill(w & 0xFF, (uint8_t)(w >> 8));
			break;
		}
		case 6: {
			uint16_t n = get16();
			fill(n, get8());
			break;
		}
		case 7: copy(get8()); break;
		default: copy(get16()); break;
		}
	}

	uint8_t result = 0;
	if (streamEnd) {
		result = 1;
		buf = 0xDE;
	}
	c.s8((uint16_t)(g_animLast + slot), (uint8_t)(c.g8((uint16_t)(g_animBuf + slot)) + 1));
	c.s16((uint16_t)(g_animPos + slot * 2), src.off);
	c.s8((uint16_t)(g_animBuf + slot), buf);
	if (buf == 0xDE) {
		c.s16((uint16_t)(g_animPos + slot * 2), 0);
		c.s8((uint16_t)(g_animBuf + slot), 1);
	} else {
		c.s16((uint16_t)(g_animPos + slot * 2), (uint16_t)(src.off - bufferPtr(buf).off));
	}
	c.retB(result);
}

// the chunk size of an animation's delta stream (each chunk is a block from
// MemAlloc)
constexpr uint16_t CHUNK = 0xF618;

// g_animBuffers[slot, i]
uint16_t animChunk(int slot, int i) { return (uint16_t)(g_animBuffers - 0x54 + slot * 0x50 + i * 4); }

// procedure AnimLoad(slot: Byte; anim: Longint)   (4:2765)
// Reads the delta stream of a resource (a Longint length, then the data)
// into chunks of CHUNK bytes of the slot. A slot already loaded (g_animBuf)
// gets the chunks after g_animLast (which then stays). Written step by step
// like the original, with the same runtime calls, locals and registers.
void AnimLoad(Ctx &c) {
	constexpr int SEG = 4;
	Regs r = c.entryRegs();
	uint8_t slot = c.argB(10);
	uint32_t anim = c.argD(6);
	// locals (num, path: string; length, part: Longint; n, i, ...: Byte)
	uint16_t bp = c.frame(0x20E).off;
	Ptr num = c.ss(bp - 0x10E), path = c.ss(bp - 0x20E), length = c.ss(bp - 8), part = c.ss(bp - 4);
	Ptr chunks = c.ss(bp - 0xB), i = c.ss(bp - 0xA), limit = c.ss(bp - 0x10F), rest = c.ss(bp - 0xE);
	auto str = [&](uint16_t off) { return P(c.m.segSel[SEG], off); };
	Ptr file = c.ds(g_resFile);
	auto divMod = [&](uint32_t v, uint32_t d) { // SYS_LongDivMod: dx:ax quotient, bx:cx remainder
		r.ax = (uint16_t)v;
		r.dx = (uint16_t)(v >> 16);
		r.cx = (uint16_t)d;
		r.bx = (uint16_t)(d >> 16);
	};
	// chunk k of the slot := MemAlloc(size); read size bytes into it
	auto loadChunk = [&](int k, uint32_t size, bool setDi) {
		uint32_t mem = c.callFar(9, 0x3E99, Args().w(c.g8(g_allocFlag)).d(size)); // MemAlloc
		r.ax = (uint16_t)mem;
		r.dx = (uint16_t)(mem >> 16);
		if (setDi)
			r.di = (uint16_t)(slot * 0x50 + k * 4);
		c.s32(animChunk(slot, k), mem);
		c.callFar(25, 0x0BF0, Args().p(file).d(c.g32(animChunk(slot, k))).w((uint16_t)size).w(0).w(0)); // SYS_BlockRead
	};

	// num := Str(anim div 10000000 : 3) with the blanks as '0'
	divMod(anim, 10000000);
	c.callRegs(25, 0x0CDD, true, r); // SYS_LongDivMod
	c.callFar(25, 0x1B6C, Args().w(r.dx).w(r.ax).w(3).p(num).w(0xFF)); // SYS_StrLong
	for (;;) {
		r.ax = (uint16_t)c.callFar(25, 0x0E60, Args().p(str(0x2756)).p(num)); // SYS_Pos(' ', num)
		if ((int16_t)r.ax <= 0)
			break;
		r.ax = (uint16_t)c.callFar(25, 0x0E60, Args().p(str(0x2756)).p(num));
		c.wb(num, r.ax, '0');
	}
	// num := 'HW.' + num for HW.013 (game directory), else the CD path
	c.callFar(25, 0x0EA6, Args().p(num).p(str(0x2758))); // SYS_StrCmp(num, '013')
	if (!(c.cpu.flags & F_ZF)) {
		c.callFar(25, 0x0DB5, Args().p(path).p(c.ds(g_cdPath))); // SYS_StrLoad
		c.callFar(25, 0x0E34, Args().p(path).p(str(0x2760))); // + 'HW'
		c.callFar(25, 0x0E34, Args().p(path).p(str(0x2763))); // + '.'
		c.callFar(25, 0x0E34, Args().p(path).p(num));
	} else {
		c.callFar(25, 0x0DB5, Args().p(path).p(str(0x275C))); // 'HW.'
		c.callFar(25, 0x0E34, Args().p(path).p(num));
	}
	c.callFar(25, 0x0DCF, Args().p(path).p(num).w(0xFF)); // SYS_StrStore: num := path
	c.callFar(25, 0x0ACA, Args().p(file).p(num)); // SYS_Assign
	r.bx = (uint16_t)c.cpu.r[R_BX];
	r.si = (uint16_t)c.cpu.r[R_SI];
	c.callRegs(25, 0x0B05, true, r, Args().p(file).w(1)); // SYS_Reset(file, 1)
	divMod(anim, 10000000);
	c.callRegs(25, 0x0CDD, true, r, Args().p(file)); // SYS_LongDivMod
	c.callFar(25, 0x0C58, Args().p(file).w(r.bx).w(r.cx)); // SYS_Seek(file, the offset)
	c.callFar(25, 0x0BF0, Args().p(file).p(length).w(4).w(0).w(0)); // SYS_BlockRead: the length
	divMod(c.rd(length), CHUNK);
	c.callRegs(25, 0x0CDD, true, r); // SYS_LongDivMod
	c.wb(chunks, 0, (uint8_t)r.ax); // the full chunks

	bool append = c.g8((uint16_t)(g_animBuf + slot)) != 0;
	auto first = [&]() { return append ? c.g8((uint16_t)(g_animLast + slot)) : 0; }; // chunks before
	if (c.rb(chunks) >= 1) {
		c.wb(limit, 0, c.rb(chunks));
		if (1 <= c.rb(limit))
			for (c.wb(i, 0, 1);; c.wb(i, 0, (uint8_t)(c.rb(i) + 1))) {
				loadChunk(c.rb(i) + first(), CHUNK, true);
				if (c.rb(i) == c.rb(limit))
					break;
			}
		// the rest: length - chunks * CHUNK
		c.wd(part, 0, c.rb(chunks));
		r.ax = c.rw(part);
		r.dx = c.rw(part, 2);
		r.cx = CHUNK;
		r.bx = 0;
		c.callRegs(25, 0x0CA0, true, r); // SYS_LongMul
		c.ww(part, 0, r.ax);
		c.ww(part, 2, r.dx);
		r.ax = c.rw(length);
		r.dx = (uint16_t)((uint16_t)(c.rw(length, 2) - c.rw(part, 2)) - (r.ax < c.rw(part)));
		c.ww(length, 0, (uint16_t)(r.ax - c.rw(part)));
		c.ww(length, 2, r.dx);
		c.ww(rest, 0, c.rw(length));
		loadChunk(c.rb(chunks) + 1 + first(), c.rw(rest), true);
		if (!append)
			c.s8((uint16_t)(g_animLast + slot), (uint8_t)(c.rb(chunks) + 1));
	} else if (!append) { // one chunk
		loadChunk(1, c.rd(length), false);
		c.s8((uint16_t)(g_animLast + slot), 1);
	} else
		loadChunk(first() + 1, c.rd(length), true);
	c.callFar(25, 0x0B86, Args().p(file)); // SYS_Close
	r.cx = (uint16_t)c.cpu.r[R_CX];
	c.s16((uint16_t)(g_animPos + slot * 2), 0);
	c.s8((uint16_t)(g_animBuf + slot), 1);
	c.cpu.set16(R_AX, slot);
	c.cpu.set16(R_CX, r.cx);
	c.cpu.loadSeg(S_ES, r.es);
}

// procedure AnimFree(slot: Byte; anim: Longint)   (4:379B)
// Frees the chunks of the slot: reads the resource's length again for
// their number. Compiled with range checks ({$R+}); step by step like the
// original.
void AnimFree(Ctx &c) {
	constexpr int SEG = 4;
	Regs r = c.entryRegs();
	uint8_t slot = c.argB(10);
	uint32_t anim = c.argD(6);
	uint16_t bp = c.frame(0x206).off;
	Ptr num = c.ss(bp - 0x106), path = c.ss(bp - 0x206), length = c.ss(bp - 4);
	Ptr chunks = c.ss(bp - 6), i = c.ss(bp - 5), limit = c.ss(bp - 0x107);
	auto str = [&](uint16_t off) { return P(c.m.segSel[SEG], off); };
	Ptr file = c.ds(g_resFile);
	auto divMod = [&](uint32_t v, uint32_t d) {
		r.ax = (uint16_t)v;
		r.dx = (uint16_t)(v >> 16);
		r.cx = (uint16_t)d;
		r.bx = (uint16_t)(d >> 16);
	};
	// {$R+}: dx:ax within the bounds at CS:di (SYS_RangeCheckLong)
	auto rangeCheck = [&](uint16_t bounds) {
		r.di = bounds;
		Ptr t = str(bounds);
		int32_t v = (int32_t)(((uint32_t)r.dx << 16) | r.ax);
		r.es = c.m.segSel[SEG];
		if (v < (int32_t)c.rd(t, 0) || v > (int32_t)c.rd(t, 4))
			c.callRegs(25, 0x05C1, true, r); // RunError 201
	};
	constexpr uint16_t BYTE_RANGE = 0x3776, SLOT_RANGE = 0x378B, CHUNK_RANGE = 0x3793;
	auto freeChunk = [&](uint16_t k) { // with the original's range checks of k and slot
		r.ax = k;
		r.dx = (uint16_t)((int16_t)k < 0 ? 0xFFFF : 0);
		rangeCheck(CHUNK_RANGE);
		r.cx = (uint16_t)(r.ax << 2);
		r.ax = slot;
		r.dx = 0;
		rangeCheck(SLOT_RANGE);
		uint16_t at = (uint16_t)(g_animBuffers - 0x54 + r.ax * 0x50 + r.cx);
		c.callFar(9, 0x3EF6, Args().d(c.g32(at))); // MemFree
	};

	divMod(anim, 10000000);
	c.callRegs(25, 0x0CDD, true, r); // SYS_LongDivMod
	c.callFar(25, 0x1B6C, Args().w(r.dx).w(r.ax).w(3).p(num).w(0xFF)); // SYS_StrLong
	for (;;) {
		r.ax = (uint16_t)c.callFar(25, 0x0E60, Args().p(str(0x3774)).p(num)); // SYS_Pos(' ', num)
		if ((int16_t)r.ax <= 0)
			break;
		r.ax = (uint16_t)c.callFar(25, 0x0E60, Args().p(str(0x3774)).p(num));
		r.dx = (uint16_t)((int16_t)r.ax < 0 ? 0xFFFF : 0);
		rangeCheck(BYTE_RANGE);
		c.wb(num, r.ax, '0');
	}
	c.callFar(25, 0x0EA6, Args().p(num).p(str(0x377E))); // SYS_StrCmp(num, '013')
	if (!(c.cpu.flags & F_ZF)) {
		c.callFar(25, 0x0DB5, Args().p(path).p(c.ds(g_cdPath))); // SYS_StrLoad
		c.callFar(25, 0x0E34, Args().p(path).p(str(0x3786))); // + 'HW'
		c.callFar(25, 0x0E34, Args().p(path).p(str(0x3789))); // + '.'
		c.callFar(25, 0x0E34, Args().p(path).p(num));
	} else {
		c.callFar(25, 0x0DB5, Args().p(path).p(str(0x3782))); // 'HW.'
		c.callFar(25, 0x0E34, Args().p(path).p(num));
	}
	c.callFar(25, 0x0DCF, Args().p(path).p(num).w(0xFF)); // SYS_StrStore
	c.callFar(25, 0x0ACA, Args().p(file).p(num)); // SYS_Assign
	r.bx = (uint16_t)c.cpu.r[R_BX];
	r.si = (uint16_t)c.cpu.r[R_SI];
	c.callRegs(25, 0x0B05, true, r, Args().p(file).w(1)); // SYS_Reset
	divMod(anim, 10000000);
	c.callRegs(25, 0x0CDD, true, r, Args().p(file)); // SYS_LongDivMod
	c.callFar(25, 0x0C58, Args().p(file).w(r.bx).w(r.cx)); // SYS_Seek
	c.callFar(25, 0x0BF0, Args().p(file).p(length).w(4).w(0).w(0)); // SYS_BlockRead: the length
	divMod(c.rd(length), CHUNK);
	c.callRegs(25, 0x0CDD, true, r); // SYS_LongDivMod
	rangeCheck(BYTE_RANGE);
	c.wb(chunks, 0, (uint8_t)r.ax);
	if (c.rb(chunks) >= 1) {
		c.wb(limit, 0, c.rb(chunks));
		if (1 <= c.rb(limit))
			for (c.wb(i, 0, 1);; c.wb(i, 0, (uint8_t)(c.rb(i) + 1))) {
				freeChunk(c.rb(i));
				if (c.rb(i) == c.rb(limit))
					break;
			}
		freeChunk((uint16_t)(c.rb(chunks) + 1));
	} else {
		r.ax = slot;
		r.dx = 0;
		rangeCheck(SLOT_RANGE);
		c.callFar(9, 0x3EF6, Args().d(c.g32(animChunk(r.ax, 1)))); // MemFree
	}
	c.callFar(25, 0x0B86, Args().p(file)); // SYS_Close
	c.cpu.loadSeg(S_ES, r.es);
}

Register reg({
	{"AnimFree", 4, 0x379B, 6, FAR, AnimFree},
	{"AnimLoad", 4, 0x2765, 6, FAR, AnimLoad},
	{"AnimDecodeFrame", 4, 0x2C36, 6, FAR | RET_AL, AnimDecodeFrame},
});

} // namespace
} // namespace native

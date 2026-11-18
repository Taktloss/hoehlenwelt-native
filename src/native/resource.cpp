#include "resource.h"

#include <cstdio>
#include <initializer_list>

#include "../fileutil.h"
#include "../vfs.h"
#include "game.h"
#include "globals.h"
#include "native.h"

namespace native {

namespace {

uint16_t bigEndian16(Ctx &c, Ptr p) { return (uint16_t)(c.rb(p, 0) << 8 | c.rb(p, 1)); }

// procedure DosRead(var buf; count, handle: Word)   (24:3FF3, nested in
// SpriteSetLoad): DOS read (INT 21h AH=3Fh) of count bytes into buf. Exit:
// the registers as DOS leaves them (AX = bytes read), SI = buf's offset.
void DosRead(Ctx &c) {
	Regs r = c.entryRegs();
	Ptr buf = c.argP(10);
	r.ax = 0x3F00;
	r.bx = c.argW(6);
	r.cx = c.argW(8);
	r.si = buf.off;
	r.dx = buf.off;
	r.ds = buf.sel;
	c.intRegs(0x21, r);
	r.ds = 0;
	c.cpu.loadSeg(S_ES, r.es);
}

// procedure SpriteSetLoad(var obj: TObject; sprites: Longint; first: Byte)
//   (24:401D)
// Loads a sprite set resource into the frames first+1.. of obj. The
// resource: width (big-endian word), height and number of frames (bytes),
// then per frame its size (big-endian word), its draw mode (obj::MASKED)
// and the pixels, which go into a block from MemAlloc.
// Written step by step like the original, with the same runtime calls,
// DOS calls and locals: later code reads what they leave on the stack and
// in the registers.
void SpriteSetLoad(Ctx &c) {
	constexpr int SEG = 24;
	constexpr uint16_t FRAME_SIZES = 0x22E; // word[]: the size of frame k at + k * 2
	Regs r = c.entryRegs();
	Ptr obj = c.argP(12);
	uint32_t sprites = c.argD(8);
	uint8_t first = c.argB(6);
	// locals (var name: string; path: string; handle, ...: Word)
	uint16_t bp = c.frame(0x2D0).off;
	Ptr num = c.ss(bp - 0x190), path = c.ss(bp - 0x2D0);
	Ptr width = c.ss(bp - 0x86), height = c.ss(bp - 0x87), count = c.ss(bp - 0x88);
	Ptr mode = c.ss(bp - 0x89), size = c.ss(bp - 0x8C);
	Ptr handle = c.ss(bp - 0x192), offsetLo = c.ss(bp - 0x196), offsetHi = c.ss(bp - 0x194);
	Ptr nFrames = c.ss(bp - 0x1D2), i = c.ss(bp - 2);
	auto str = [&](uint16_t off) { return P(c.m.segSel[SEG], off); };
	// the registers the original carries on with after a call
	auto reload = [&](std::initializer_list<int> regs) {
		for (int x : regs)
			(x == R_BX ? r.bx : x == R_CX ? r.cx : x == R_DX ? r.dx : x == R_SI ? r.si : r.di) =
			    (uint16_t)c.cpu.r[x];
	};
	auto dosRead = [&](Ptr dst, uint16_t n) {
		c.callNear(24, 0x3FF3, Args().p(dst).w(n).w(c.rw(handle)).w(bp)); // DosRead
	};

	// num := Str(sprites div 10000000 : 3) with the blanks as '0'
	r.ax = (uint16_t)sprites;
	r.dx = (uint16_t)(sprites >> 16);
	r.cx = 0x9680;
	r.bx = 0x98; // 10000000
	c.callRegs(25, 0x0CDD, true, r); // SYS_LongDivMod
	c.callFar(25, 0x1B6C, Args().w(r.dx).w(r.ax).w(3).p(num).w(0xFF)); // SYS_StrLong
	for (;;) {
		uint16_t blank = (uint16_t)c.callFar(25, 0x0E60, Args().p(str(0x400C)).p(num)); // SYS_Pos(' ', num)
		if ((int16_t)blank <= 0)
			break;
		blank = (uint16_t)c.callFar(25, 0x0E60, Args().p(str(0x400C)).p(num));
		c.wb(num, blank, '0');
	}
	// name := 'HW.' + num + #0 for HW.002 (game directory), else the CD path
	c.callFar(25, 0x0EA6, Args().p(num).p(str(0x400E))); // SYS_StrCmp(num, '002')
	if (!(c.cpu.flags & F_ZF)) {
		c.callFar(25, 0x0DB5, Args().p(path).p(c.ds(g_cdPath))); // SYS_StrLoad
		c.callFar(25, 0x0E34, Args().p(path).p(str(0x4018))); // + 'HW'
		c.callFar(25, 0x0E34, Args().p(path).p(str(0x401B))); // + '.'
		c.callFar(25, 0x0E34, Args().p(path).p(num));
	} else {
		c.callFar(25, 0x0DB5, Args().p(path).p(str(0x4012))); // 'HW.'
		c.callFar(25, 0x0E34, Args().p(path).p(num));
	}
	c.callFar(25, 0x0E34, Args().p(path).p(str(0x4016))); // + #0
	c.callFar(25, 0x0DCF, Args().p(path).p(num).w(0xFF)); // SYS_StrStore: num := path
	reload({R_BX, R_CX, R_SI, R_DI});

	// open (DS:DX = the characters of num), seek to the offset
	r.ax = 0x3D90;
	r.dx = (uint16_t)(num.off + 1);
	r.ds = c.cpu.s[S_SS].sel;
	c.intRegs(0x21, r);
	r.ds = 0;
	c.ww(handle, 0, r.ax);
	r.ax = (uint16_t)sprites;
	r.dx = (uint16_t)(sprites >> 16);
	r.cx = 0x9680;
	r.bx = 0x98;
	c.callRegs(25, 0x0CDD, true, r); // SYS_LongDivMod: remainder in bx:cx
	c.ww(offsetLo, 0, r.cx);
	c.ww(offsetHi, 0, r.bx);
	r.dx = c.rw(offsetLo);
	r.cx = c.rw(offsetHi);
	r.bx = c.rw(handle);
	r.ax = 0x4200;
	c.intRegs(0x21, r);

	// header
	dosRead(width, 2);
	c.ww(width, 0, bigEndian16(c, width));
	dosRead(height, 1);
	dosRead(count, 1);
	reload({R_DX, R_CX, R_SI, R_DI});
	c.ww(nFrames, 0, c.rb(count));
	// the frames
	if (c.rw(nFrames) >= 1) {
		for (c.ww(i, 0, 1);; c.ww(i, 0, c.rw(i) + 1)) {
			uint16_t k = (uint16_t)(first + c.rw(i));
			dosRead(size, 2);
			c.ww(size, 0, bigEndian16(c, size));
			uint32_t mem = c.callFar(9, 0x3E99, Args().w(c.g8(g_allocFlag)).w(0).w(c.rw(size))); // MemAlloc
			c.wd(obj, obj::FRAMES + k * 4, mem);
			c.ww(obj, FRAME_SIZES + k * 2, c.rw(size));
			dosRead(mode, 1);
			c.wb(obj, obj::MASKED, c.rb(mode));
			dosRead(c.rp(obj, obj::FRAMES + k * 4), c.rw(size));
			reload({R_DX, R_CX, R_SI});
			r.di = obj.off;
			r.es = obj.sel;
			c.ww(obj, 4, 0);
			c.ww(obj, obj::WIDTH, c.rw(width));
			c.wb(obj, obj::HEIGHT, c.rb(height));
			c.wb(obj, obj::MODE, 0xFF);
			c.wb(obj, obj::NUM_FRAMES, c.rb(count));
			c.wb(obj, obj::ACTIVE, 1);
			c.wb(obj, obj::LAYER, 3);
			c.ww(obj, obj::CLIP_RIGHT, 0);
			c.ww(obj, obj::CLIP_LEFT, 0);
			c.ww(obj, obj::HSTEP, 0);
			c.ww(obj, obj::VSTEP, 0);
			c.wb(obj, obj::HDROP, 0);
			c.wb(obj, obj::VDROP, 0);
			if (c.rw(i) == c.rw(nFrames))
				break;
		}
	}
	// close
	r.ax = 0x3E00;
	r.bx = c.rw(handle);
	c.intRegs(0x21, r);
	c.cpu.set16(R_AX, r.ax);
	c.cpu.set16(R_CX, r.cx);
	c.cpu.set16(R_DI, r.di);
	c.cpu.loadSeg(S_ES, r.es);
}

Register reg({
	{"DosRead", 24, 0x3FF3, 10, NEAR, DosRead},
	{"SpriteSetLoad", 24, 0x401D, 10, FAR, SpriteSetLoad},
});

} // namespace

std::string resourceFileName(Ctx &c, uint32_t fileNo) {
	char num[16];
	snprintf(num, sizeof(num), "%03u", fileNo % 1000);
	// HW.012 belongs to the minimal installation in the game directory
	if (std::string(num) == "012")
		return std::string("HW.") + num;
	return c.pstr(c.ds(g_cdPath)) + "HW." + num;
}

bool readResource(Ctx &c, uint32_t ref, std::vector<uint8_t> &out) {
	std::string hostPath;
	FILE *f = c.m.vfs.openHost(resourceFileName(c, ref / 10000000), false, false, hostPath);
	if (!f)
		return false;
	uint8_t hdr[4];
	bool ok = fsu::seek(f, ref % 10000000, SEEK_SET) == 0 && fread(hdr, 1, 4, f) == 4;
	if (ok) {
		uint32_t size = hdr[0] | (hdr[1] << 8) | (hdr[2] << 16) | ((uint32_t)hdr[3] << 24);
		out.resize(size);
		ok = size < (64u << 20) && fread(out.data(), 1, size, f) == size;
	}
	fclose(f);
	return ok;
}

} // namespace native

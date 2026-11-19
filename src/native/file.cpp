// Borland Pascal runtime (segment 25): typed and untyped files (Assign,
// Reset, Rewrite, Close, Read/Write of a record, BlockRead, Seek) on DOS
// handles. The routines leave the registers as the original does (callers
// read them), so the state is a Regs.
#include "globals.h"
#include "native.h"

namespace native {
namespace {

// FileRec
constexpr uint16_t FR_HANDLE = 0, FR_MODE = 2, FR_RECSIZE = 4, FR_NAME = 0x30;
constexpr uint16_t FM_CLOSED = 0xD7B0, FM_INOUT = 0xD7B3;
// I/O errors
constexpr uint16_t ERR_READ_PAST_END = 100, ERR_DISK_FULL = 101, ERR_NOT_ASSIGNED = 102, ERR_NOT_OPEN = 103;

void setRegs(Ctx &c, const Regs &r) {
	c.cpu.set16(R_AX, r.ax);
	c.cpu.set16(R_BX, r.bx);
	c.cpu.set16(R_CX, r.cx);
	c.cpu.set16(R_DX, r.dx);
	c.cpu.set16(R_SI, r.si);
	c.cpu.set16(R_DI, r.di);
	c.cpu.loadSeg(S_ES, r.es);
}

// a DOS call with DS = ds: false (and the error in InOutRes) on failure
bool dos(Ctx &c, Regs &r, uint16_t ds = 0) {
	r.ds = ds;
	uint16_t fl = c.intRegs(0x21, r);
	r.ds = 0;
	if (fl & F_CF) {
		c.s16(g_inOutRes, r.ax);
		return false;
	}
	return true;
}

// 25:0BAB  ES:DI open, else error 103 (ZF clear)
bool checkOpen(Ctx &c, const Regs &r) {
	if (c.rw(P(r.es, r.di), FR_MODE) == FM_INOUT)
		return true;
	c.s16(g_inOutRes, ERR_NOT_OPEN);
	return false;
}

// procedure Assign(var f; name: string)   (25:0ACA)
// The record closed and cleared, the name (at most 79 characters, up to a
// NUL) zero-terminated.
void SYS_Assign(Ctx &c) {
	Regs r = c.entryRegs();
	r.dx = 0;
	r.bx = (uint16_t)c.cpu.r[R_SP];
	r.di = c.argW(10);
	r.es = c.argW(12);
	Ptr name = P(c.argW(8), c.argW(6));
	Ptr f = P(r.es, r.di);
	c.ww(f, FR_HANDLE, 0);
	c.ww(f, FR_MODE, FM_CLOSED);
	for (uint16_t k = 4; k < FR_NAME; k += 2)
		c.ww(f, k, 0);
	r.di += FR_NAME;
	r.si = name.off;
	uint8_t len = c.rb(P(name.sel, r.si++));
	r.cx = len < 0x4F ? len : 0x4F;
	while (r.cx) {
		uint8_t ch = c.rb(P(name.sel, r.si++));
		if (!ch)
			break;
		c.wb(P(r.es, r.di++), 0, ch);
		r.cx--;
	}
	c.wb(P(r.es, r.di++), 0, 0);
	r.ax = 0;
	setRegs(c, r);
}

// 25:0B14  Reset (open, AX = 3Dh with FileMode; no name: handle 0) /
// Rewrite (create, AX = 3C00h; no name: handle 1) with the record size;
// an open file closed first
void openFile(Ctx &c, uint16_t ax, uint16_t noNameHandle) {
	Regs r = c.entryRegs();
	r.ax = ax;
	r.dx = noNameHandle;
	c.frame(0);
	r.di = c.argW(8);
	r.es = c.argW(10);
	Ptr f = P(r.es, r.di);
	uint16_t mode = c.rw(f, FR_MODE);
	if (mode == FM_INOUT) {
		c.callRegs(25, 0x0B86, true, r, Args().w(r.ax).w(r.dx).w(r.es).w(r.di)); // SYS_Close (AX, DX saved)
		r.ax = ax;
		r.dx = noNameHandle;
	} else if (mode != FM_CLOSED) {
		c.s16(g_inOutRes, ERR_NOT_ASSIGNED);
		setRegs(c, r);
		return;
	}
	if (!c.rb(f, FR_NAME)) {
		std::swap(r.ax, r.dx);
	} else {
		r.dx = (uint16_t)(r.di + FR_NAME);
		r.cx = 0; // attributes
		if (!dos(c, r, r.es)) {
			setRegs(c, r);
			return;
		}
	}
	c.ww(f, FR_MODE, FM_INOUT);
	c.ww(f, FR_HANDLE, r.ax);
	r.ax = c.argW(6);
	c.ww(f, FR_RECSIZE, r.ax);
	setRegs(c, r);
}

// procedure Reset(var f; recSize)   (25:0B05)
void SYS_Reset(Ctx &c) { openFile(c, (uint16_t)(0x3D00 | c.g8(g_fileMode)), 0); }

// procedure Rewrite(var f; recSize)   (25:0B0E)
void SYS_Rewrite(Ctx &c) { openFile(c, 0x3C00, 1); }

// procedure Close(var f)   (25:0B86): the DOS handle closed (not the
// standard ones, 0..4)
void SYS_Close(Ctx &c) {
	Regs r = c.entryRegs();
	r.bx = (uint16_t)c.cpu.r[R_SP];
	r.di = c.argW(6);
	r.es = c.argW(8);
	if (checkOpen(c, r)) {
		r.bx = c.rw(P(r.es, r.di), FR_HANDLE);
		if (r.bx > 4) {
			r.ax = (uint16_t)((r.ax & 0xFF) | 0x3E00);
			dos(c, r);
		}
		c.ww(P(r.es, r.di), FR_MODE, FM_CLOSED);
	}
	setRegs(c, r);
}

// 25:0BAB  (see checkOpen; ZF set if open)
void SYS_CheckOpen(Ctx &c) {
	Regs r = c.entryRegs();
	bool ok = checkOpen(c, r);
	c.cpu.flags = (c.cpu.flags & ~(uint32_t)F_ZF) | (ok ? (uint32_t)F_ZF : 0u);
}

// 25:0BC6  one record read (AH = 3Fh) or written (40h) at the buffer; a
// short transfer is error 100 (read past end) / 101 (disk full)
void transferRecord(Ctx &c, uint8_t fn, uint16_t shortError) {
	Regs r = c.entryRegs();
	r.ax = (uint16_t)((r.ax & 0xFF) | fn << 8);
	r.dx = shortError;
	c.frame(0);
	r.di = c.argW(10);
	r.es = c.argW(12);
	if (checkOpen(c, r)) {
		r.dx = c.argW(6); // the buffer
		r.cx = c.rw(P(r.es, r.di), FR_RECSIZE);
		r.bx = c.rw(P(r.es, r.di), FR_HANDLE);
		bool ok = dos(c, r, c.argW(8));
		r.dx = shortError;
		if (ok && r.ax != r.cx)
			c.s16(g_inOutRes, shortError);
	}
	setRegs(c, r);
}

// procedure Read(var f: file of T; var v)   (25:0BBA)
void SYS_ReadRec(Ctx &c) { transferRecord(c, 0x3F, ERR_READ_PAST_END); }

// procedure Write(var f: file of T; var v)   (25:0BC1)
void SYS_WriteRec(Ctx &c) { transferRecord(c, 0x40, ERR_DISK_FULL); }

// procedure BlockRead(var f; var buf; count; var result)   (25:0BF0)
// count records; the number read into result, or (without result) a short
// read is error 100. Not open or a DOS error: result 0.
void SYS_BlockRead(Ctx &c) {
	Regs r = c.entryRegs();
	r.bx = (uint16_t)((r.bx & 0xFF00) | 0x3F);
	r.cx = ERR_READ_PAST_END;
	c.frame(0);
	r.di = c.argW(16);
	r.es = c.argW(18);
	auto result = [&]() { // the result variable: DX = its segment | offset
		r.di = c.argW(6);
		r.es = c.argW(8);
		r.dx = (uint16_t)(r.es | r.di);
		return r.dx != 0;
	};
	bool ok = checkOpen(c, r);
	if (ok) {
		r.ax = c.argW(10); // count
		if (r.ax) {
			uint16_t recSize = c.rw(P(r.es, r.di), FR_RECSIZE);
			uint32_t bytes = (uint32_t)r.ax * recSize;
			r.cx = (uint16_t)bytes;
			r.dx = c.argW(12);
			r.ax = (uint16_t)((r.ax & 0xFF) | (r.bx & 0xFF) << 8);
			r.bx = c.rw(P(r.es, r.di), FR_HANDLE);
			ok = dos(c, r, c.argW(14));
			r.cx = ERR_READ_PAST_END;
			if (ok) {
				r.dx = (uint16_t)(r.ax % recSize);
				r.ax = (uint16_t)(r.ax / recSize);
			}
		}
	}
	if (ok) {
		if (result())
			c.ww(P(r.es, r.di), 0, r.ax);
		else if (r.ax != c.argW(10))
			c.s16(g_inOutRes, r.cx);
	} else if (result()) {
		r.ax = 0;
		c.ww(P(r.es, r.di), 0, 0);
	}
	setRegs(c, r);
}

// procedure Seek(var f; n: Longint)   (25:0C58): to record n
void SYS_Seek(Ctx &c) {
	Regs r = c.entryRegs();
	c.frame(0);
	r.di = c.argW(10);
	r.es = c.argW(12);
	if (checkOpen(c, r)) {
		uint16_t recSize = c.rw(P(r.es, r.di), FR_RECSIZE);
		uint32_t low = (uint32_t)c.argW(6) * recSize;
		r.cx = (uint16_t)((uint32_t)c.argW(8) * recSize + (low >> 16)); // the offset's high word
		r.dx = (uint16_t)low;
		r.bx = c.rw(P(r.es, r.di), FR_HANDLE);
		r.ax = 0x4200; // from the start
		dos(c, r);
	}
	setRegs(c, r);
}

Register reg({
	{"SYS_Assign", 25, 0x0ACA, 8, FAR, SYS_Assign},
	{"SYS_Reset", 25, 0x0B05, 6, FAR, SYS_Reset},
	{"SYS_Rewrite", 25, 0x0B0E, 6, FAR, SYS_Rewrite},
	{"SYS_Close", 25, 0x0B86, 4, FAR, SYS_Close},
	{"SYS_CheckOpen", 25, 0x0BAB, 0, NEAR, SYS_CheckOpen},
	{"SYS_ReadRec", 25, 0x0BBA, 4, FAR, SYS_ReadRec},
	{"SYS_WriteRec", 25, 0x0BC1, 4, FAR, SYS_WriteRec},
	{"SYS_BlockRead", 25, 0x0BF0, 14, FAR, SYS_BlockRead},
	{"SYS_Seek", 25, 0x0C58, 8, FAR, SYS_Seek},
});

} // namespace
} // namespace native

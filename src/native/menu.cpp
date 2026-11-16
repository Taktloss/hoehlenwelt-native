// The options menu (segment 6).
#include "globals.h"
#include "native.h"

namespace native {
namespace {

// MenuScreen's locals, as offsets from its BP
constexpr uint16_t MENU_SAVE_FILE = 0x7FAC;   // file record (bp - 0x8054)
constexpr uint16_t MENU_SAVE_COUNT = 0x6BBA;  // word (bp - 0x9446)
constexpr uint16_t SAVE_RECORD_SIZE = 0x4D22; // one save file

// procedure MenuCountSaveFiles   (6:3B95), nested in the menu
// Counts the save files: opens "save.001", "save.002", ... until one is
// missing and stores how many there are in the menu's local.
void MenuCountSaveFiles(Ctx &c) {
	constexpr int SEG = 6;
	Regs r = c.entryRegs();
	uint16_t parentBp = c.argW(4);
	uint16_t bp = c.frame(0x304).off;
	Ptr name = c.ss(bp - 0x100), number = c.ss(bp - 0x200), tmp = c.ss(bp - 0x304);
	Ptr done = c.ss(bp - 0x201), n = c.ss(bp - 0x204);
	Ptr file = c.ss((uint16_t)(parentBp + MENU_SAVE_FILE));
	c.wb(done, 0, 0);
	c.ww(n, 0, 1);
	do {
		// name := 'save.' + n as three digits with leading zeros
		c.callFar(25, 0x0DCF, Args().p(P(c.m.segSel[SEG], 0x3B8F)).p(name).w(0xFF)); // SYS_StrStore "save."
		c.callFar(25, 0x1B6C, Args().w(0).w(c.rw(n)).w(3).p(number).w(0xFF));       // SYS_StrLong
		for (int k = 1; k <= 2; k++)
			if (c.rb(number, k) == ' ')
				c.wb(number, k, '0');
		c.callFar(25, 0x0DB5, Args().p(tmp).p(name));         // SYS_StrLoad
		c.callFar(25, 0x0E34, Args().p(tmp).p(number));       // SYS_StrConcat
		c.callFar(25, 0x0DCF, Args().p(tmp).p(name).w(0xFF)); // SYS_StrStore
		c.callFar(25, 0x0ACA, Args().p(file).p(name));        // SYS_Assign
		r.bx = (uint16_t)c.cpu.r[R_BX];
		r.si = (uint16_t)c.cpu.r[R_SI];
		r.di = file.off;
		c.callRegs(25, 0x0B05, true, r, Args().p(file).w(SAVE_RECORD_SIZE)); // SYS_Reset
		r.ax = (uint16_t)c.callFar(25, 0x058A);                               // SYS_IOResult
		if (r.ax == 0)
			c.callFar(25, 0x0B86, Args().p(file)); // SYS_Close
		else
			c.wb(done, 0, 1);
		c.ww(n, 0, (uint16_t)(c.rw(n) + 1));
	} while (!c.rb(done));
	c.ww(c.ss((uint16_t)(parentBp + MENU_SAVE_COUNT)), 0, (uint16_t)(c.rw(n) - 2));
	c.cpu.loadSeg(S_ES, r.es);
}

Register reg({
	{"MenuCountSaveFiles", 6, 0x3B95, 2, NEAR, MenuCountSaveFiles},
});

} // namespace
} // namespace native

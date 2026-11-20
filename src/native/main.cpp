// The main program (segment 1): the keyboard and timer interrupt handlers
// and Main.
#include <iterator>

#include "calls.h"
#include "flags.h"
#include "game.h"
#include "globals.h"
#include "native.h"

namespace native {
namespace {

// procedure KeyboardIsr; interrupt   (1:0002), INT 9 (an INTERRUPT entry:
// the register pushes and pops around it as in the original)
// The keyboard disabled (KBC command 0xADh) while the scan code is read: a
// make code of a new key becomes g_key (ESC also sets g_escPressed and ends
// the frame wait), Shift (0x2A, 0x36) goes to g_shiftKey; a break code is
// kept only for the key held. The key acknowledged (port 61h bit 7), EOI,
// the keyboard enabled again (0xAE).
void KeyboardIsr(Ctx &c) {
	auto kbc = [&](uint8_t cmd) {
		c.cpu.set16(R_AX, cmd);
		c.callNear(1, 0x007E); // KbcWriteCommand
	};
	kbc(0xAD);
	c.callNear(1, 0x0088); // KbcWaitReady
	uint8_t code = c.in8(0x60);
	if (code >= 0x80) { // released
		if ((uint8_t)(c.g8(g_key) + 0x80) == code)
			c.s8(g_key, code);
		else if ((uint8_t)(c.g8(g_shiftKey) + 0x80) == code)
			c.s8(g_shiftKey, code);
	} else if (code != c.g8(g_key)) {
		if (code == 0x2A || code == 0x36) {
			c.s8(g_shiftKey, code);
		} else {
			if (code == 1) { // ESC
				c.s8(g_escPressed, 1);
				c.s8(g_frameFlag, 1);
			}
			c.s8(g_key, code);
		}
	}
	uint8_t ctl = c.in8(0x61); // acknowledge: bit 7 pulsed
	c.out8(0x61, (uint8_t)(ctl | 0x80));
	c.out8(0x61, ctl);
	c.out8(0x20, 0x20); // EOI
	kbc(0xAE);
	c.cpu.loadSeg(S_DS, c.m.segSel[26]);
}

// procedure KbcWriteCommand   (1:007E): AL to the keyboard controller
void KbcWriteCommand(Ctx &c) {
	uint16_t ax = (uint16_t)c.entryR[R_AX];
	c.callNear(1, 0x0088, Args().w(ax)); // KbcWaitReady (AX pushed)
	c.out8(0x64, (uint8_t)ax);
}

// procedure KbcWaitReady   (1:0088)
// The controller's input buffer polled until empty (port 64h bit 1), at
// most 65536 times (the outer LOOPNE runs once).
void KbcWaitReady(Ctx &c) {
	uint16_t n = 0;
	uint8_t status;
	do {
		status = c.in8(0x64);
		n--;
	} while (n && (status & 2));
}

// procedure TimerIsr; interrupt   (1:00A3), INT 8 (the register pushes and
// pops around it as in the original)
// g_timerTicks counts; the old handler is called when the PIT steps add up
// to 64K (the BIOS clock keeps its rate), else just EOI. Unless already
// inside: the music ticks, and the frame counter: at 0 the frame ends if
// the game waits for it (g_frameDone), else it waits one tick more.
void TimerIsr(Ctx &c) {
	uint16_t frameTicks = c.g16(g_frameTicks);
	c.s16(g_timerTicks, (uint16_t)(c.g16(g_timerTicks) + 1));
	uint32_t sum = (uint32_t)c.g16(g_pitAccum) + c.g16(g_pitStep);
	c.s16(g_pitAccum, (uint16_t)sum);
	if ((uint16_t)(c.g16(g_pitStepHigh) + (sum >> 16))) { // 64K passed: the BIOS handler (pushf; call far)
		c.callFarPtr(P(c.g16(g_oldTimerIsr + 2), c.g16(g_oldTimerIsr)), Args().w((uint16_t)c.cpu.flags));
	}
	c.out8(0x20, 0x20); // EOI
	if (c.g8(g_timerBusy) != 1) {
		c.s8(g_timerBusy, 1);
		if (c.g16(g_musicTimerOn))
			c.callFar(23, 0x15D6); // MidiTick
		c.s16(g_frameTickCount, (uint16_t)(c.g16(g_frameTickCount) - 1));
		if (!c.g16(g_frameTickCount)) {
			if (!c.g8(g_frameDone)) {
				c.s16(g_frameTickCount, (uint16_t)(c.g16(g_frameTickCount) + 1));
			} else {
				c.s8(g_frameFlag, 1);
				c.s16(g_frameTickCount, frameTicks);
			}
		}
		c.s8(g_timerBusy, 0);
	}
	c.cpu.loadSeg(S_DS, c.m.segSel[26]);
}

// procedure InstallTimer   (1:0124)
// The PIT (channel 0, mode 3) set to g_pitDivisor; the step added per tick
// for the BIOS clock is the divisor (0: 64K, in the high word); INT 8 set
// to TimerIsr (1:00A3, its register pushes), then INT 2Fh AX=FB43h BX=100h.
// Exit: ES as at entry.
void InstallTimer(Ctx &c) {
	constexpr int SEG = 1;
	Regs r = c.entryRegs();
	uint16_t frameTicks = c.g16(g_frameTicks);
	c.out8(0x43, 0x36);
	c.s16(g_frameTickCount, frameTicks);
	uint16_t divisor = c.g16(g_pitDivisor);
	r.ax = divisor;
	c.s16(g_pitStep, divisor);
	c.s16(g_pitStepHigh, divisor == 0 ? 1 : 0);
	c.s16(g_pitAccum, 0);
	c.s8(g_timerBusy, 0);
	c.out8(0x40, (uint8_t)divisor);
	c.out8(0x40, (uint8_t)(divisor >> 8));
	uint16_t ds = c.m.segSel[SEG];
	r.ax = 0x2508; // set vector 8
	r.dx = 0xA3;
	r.bx = ds;
	r.ds = ds;
	c.intRegs(0x21, r);
	r.ds = 0;
	r.ax = 0xFB43;
	r.bx = 0x100;
	r.ds = ds;
	c.intRegs(0x2F, r);
	r.ds = 0;
	c.cpu.loadSeg(S_ES, r.es);
}

// the units' initialisation, in the order the program runs them (after
// SYS_Init and the CRT unit's)
const struct {
	uint8_t seg;
	uint16_t off;
} UNIT_INITS[] = {
    {9, 0x3F31}, {5, 0x3A3E}, {5, 0x2DD2}, {5, 0x25ED}, {24, 0x571E}, {23, 0x3274}, {4, 0x39A1}, {22, 0xA133},
    {21, 0x597E}, {20, 0x074E}, {18, 0x3E8C}, {18, 0x3B15}, {18, 0x3293}, {18, 0x2F04}, {18, 0x2C54},
    {18, 0x26A1}, {18, 0x237B}, {19, 0xD915}, {17, 0x3FBC}, {18, 0x1B99}, {18, 0x15FE}, {18, 0x0E8D},
    {18, 0x0980}, {18, 0x047B}, {17, 0x3DB3}, {17, 0x391B}, {17, 0x3745}, {17, 0x322C}, {17, 0x2DD9},
    {17, 0x29DC}, {17, 0x23CF}, {17, 0x20CF}, {17, 0x1B5E}, {17, 0x1686}, {17, 0x0F78}, {17, 0x0C00},
    {17, 0x0957}, {17, 0x0488}, {16, 0x3EB8}, {16, 0x37DF}, {16, 0x33C7}, {16, 0x2D56}, {16, 0x26FB},
    {16, 0x235E}, {16, 0x1EC9}, {16, 0x1952}, {16, 0x1602}, {16, 0x0EB9}, {16, 0x07C7}, {16, 0x045C},
    {15, 0x3F18}, {15, 0x3C0F}, {15, 0x3987}, {15, 0x3748}, {15, 0x31CE}, {15, 0x2C9C}, {15, 0x28B7},
    {15, 0x2580}, {15, 0x20DB}, {15, 0x1E4C}, {15, 0x1A82}, {15, 0x15A0}, {14, 0x3FC6}, {15, 0x0B50},
    {14, 0x39CE}, {14, 0x346D}, {14, 0x2FDC}, {14, 0x2054}, {14, 0x1AD4}, {14, 0x1899}, {14, 0x0F58},
    {14, 0x0D28}, {12, 0x3F14}, {14, 0x0B2F}, {12, 0x3CB6}, {11, 0x3F63}, {2, 0x3F0C}, {13, 0x3EAF},
    {13, 0x274E}, {12, 0x3A2C}, {12, 0x2AED}, {13, 0x19C8}, {12, 0x2707}, {12, 0x23BF}, {12, 0x1D25},
    {11, 0x3CF4}, {11, 0x3958}, {1, 0x3FFA}, {11, 0x377A}, {12, 0x1789}, {11, 0x2FC1}, {11, 0x24C1},
    {11, 0x17DD}, {11, 0x146D}, {9, 0x3E59}, {11, 0x10B8}, {11, 0x07BA}, {10, 0x3E7B}, {10, 0x3101},
    {10, 0x29C5}, {10, 0x25BE}, {9, 0x3C80}, {10, 0x1F4B}, {9, 0x3B90}, {7, 0x3F8E}, {10, 0x0A36},
    {9, 0x37A4}, {9, 0x33B4}, {9, 0x2B85}, {9, 0x27D9}, {9, 0x2439}, {8, 0x3FCF}, {9, 0x22A7}, {9, 0x1E4D},
    {9, 0x1028}, {9, 0x0C4A}, {9, 0x05C0}, {8, 0x3C3E}, {8, 0x38BE}, {8, 0x3682}, {8, 0x33E9}, {8, 0x31AF},
    {8, 0x3005}, {8, 0x2C90}, {8, 0x2818}, {1, 0x3FF0}, {8, 0x2537}, {1, 0x3DE7}, {8, 0x208F}, {8, 0x1D35},
    {8, 0x18F5}, {7, 0x3F27}, {7, 0x3779}, {7, 0x2269}, {1, 0x3CB0}, {7, 0x1B93}, {1, 0x3253}, {1, 0x2E61},
    {1, 0x2C54}, {1, 0x26BB}, {1, 0x238D}, {1, 0x22FE}, {1, 0x216C}, {1, 0x1585}, {1, 0x12A6}, {2, 0x380E},
    {6, 0x4FA4}, {5, 0x1A7D}, {4, 0x2751}, {3, 0x5706}, {2, 0x34AD},
};

// the inventory's item pictures (frames 0..0x43 of g_itemSet)
const uint32_t ITEM_SPRITES[] = {
    139922, 140953, 141361, 141951, 142366, 142898, 143416, 143811, 144166, 144489, 144921, 145329, 145746,
    146143, 146580, 146802, 147366, 147699, 148361, 148669, 149050, 149322, 149747, 150017, 150234, 150511,
    150954, 151195, 151809, 152289, 152624, 153049, 153398, 153737, 154101, 1817841, 1818432, 1819021,
    1819612, 1820201, 1820620, 1820976, 1821672, 1822204, 1822585, 1823015, 1823593, 1824023, 1824452,
    1824882, 1825313, 1825744, 1826175, 1826604, 1827034, 1827464, 147699, 2364370, 2364595, 2365014, 2365414,
    2365625, 2366277, 2366996, 2367438, 2367833, 2368234, 2368927,
};

// procedure Main   (1:03C0), the program
// The units initialised; at least 2,750,000 bytes of extended memory
// needed (below 3,500,000 a 1 MB swap file through RTM, g_lowMemory);
// HW.WSA (from INSTALL: the VESA window size and which windows read and
// write); the data from the game directory (hw.001 there) or the CD
// (MSCDEX, "X:"); the configuration and hardware checks, the cursor, font
// and buffers, the mouse handler (DrawCursor) and the keyboard and timer
// handlers; the intro; the objects reset, the hero's, the verbs', the
// items' and the bar's sprites loaded; then the rooms until g_quit. At the
// end everything freed, the vectors, the PIT and the music back, text
// mode, the swap file closed.
void Main(Ctx &c) {
	constexpr int SEG = 1;
	Regs r = c.entryRegs();
	auto str = [&](uint16_t off) { return P(c.m.segSel[SEG], off); };
	auto reload = [&](std::initializer_list<int> regs) {
		for (int k : regs)
			(k == R_AX ? r.ax : k == R_BX ? r.bx : k == R_CX ? r.cx : k == R_DX ? r.dx : k == R_SI ? r.si : r.di) =
			    (uint16_t)c.cpu.r[k];
	};
	auto write = [&](uint16_t s) { c.callFar(25, 0x0A0D, Args().p(c.ds(g_output)).p(str(s)).w(0)); }; // SYS_WriteStr
	auto writeLn = [&](uint16_t s) {
		write(s);
		c.callFar(25, 0x08E9, Args().p(c.ds(g_output))); // SYS_WriteLn
	};
	auto halt = [&]() {
		r.ax = 0;
		c.callRegs(25, 0x0271, true, r); // SYS_Halt
	};
	auto memAvail = [&](Args a = Args()) { return (int32_t)c.callFar(25, 0x0378, a); }; // SYS_MemAvail
	auto memFree = [&](uint16_t at) { c.callFar(9, 0x3EF6, Args().d(c.g32(at))); }; // MemFree
	auto spriteFree = [&](uint16_t set, uint16_t n) { c.callFar(24, 0x3D65, Args().p(c.ds(set)).w(n)); };
	auto setIntVec = [&](uint16_t n, uint16_t saved) { // SetIntVec(n, the saved vector)
		return c.callFar(9, 0x3F5E, Args().w(n).d(c.g32(saved)));
	};
	constexpr int32_t MEM_NEEDED = 2750000, MEM_NO_SWAP = 3500000;

	c.callImportRegs("KERNEL", 91, r); // InitTask
	c.callRegs(25, 0x0007, true, r); // SYS_Init
	c.callRegs(20, 0x0760, true, r); // CrtUnitInit
	for (auto &u : UNIT_INITS)
		c.callFar(u.seg, u.off);
	uint16_t bp = c.frame(0x100).off;
	c.s8(g_fileMode, 0); // read-only

	// the memory
	uint32_t avail = (uint32_t)memAvail();
	r.ax = (uint16_t)avail;
	r.dx = (uint16_t)(avail >> 16);
	if ((int32_t)avail < MEM_NEEDED) {
		write(0x17B); // "Sie benötigen "
		avail = (uint32_t)memAvail(Args().p(c.ds(g_output)));
		c.callFar(25, 0x0A95, Args().p(c.ds(g_output)).d((uint32_t)(MEM_NEEDED - (int32_t)avail)).w(0)); // SYS_WriteLong
		writeLn(0x18A); // " Bytes mehr freien EXTENDED Speicher."
		writeLn(0x1B0); // "Programmstart leider nicht möglich."
		writeLn(0x1D4); // "Bitte starten Sie das Programm INSTALL.EXE und"
		writeLn(0x203); // "lesen Sie die Hinweise unter dem Punkt README.HLP !!"
		halt();
		return;
	}
	avail = (uint32_t)memAvail();
	r.ax = (uint16_t)avail;
	r.dx = (uint16_t)(avail >> 16);
	if ((int32_t)avail < MEM_NO_SWAP) { // a swap file
		c.s8(g_lowMemory, 1);
		writeLn(0x238); // "Nur wenig EXTENDED Speicher verfügbar...Swap-File wird benötigt..."
		c.callFar(20, 0x0A17, Args().w(2000)); // Delay
		r.ax = (uint16_t)c.callImport("RTM", 35, Args().p(c.ds(0x10)).d(1000000)); // open the swap file
		if (r.ax == 0) {
			writeLn(0x27B); // "Swap-File geöffnet (1 MB) !"
		} else if (r.ax == 1) {
			writeLn(0x297); // "Nicht genug Festplatten-Speicher für SWAP-File !"
			writeLn(0x2C8); // "Sie brauchen noch 1 MB Festplatten-Speicher für SWAP-File !"
			halt();
			return;
		} else if (r.ax == 0x22) {
			writeLn(0x304); // "Swap-File kann nicht geöffnet werden !"
			writeLn(0x32B); // "Programm abgebrochen !"
			halt();
			return;
		}
		c.callFar(20, 0x0A17, Args().w(1000)); // Delay
	} else {
		c.s8(g_lowMemory, 0);
	}

	// HW.WSA: the VESA window size and the read/write windows
	c.callFar(25, 0x0ACA, Args().p(c.ds(g_wsaFile)).p(str(0x342))); // SYS_Assign "HW.WSA"
	reload({R_BX, R_SI});
	c.callRegs(25, 0x0B05, true, r, Args().p(c.ds(g_wsaFile)).w(2)); // SYS_Reset(file, 2)
	if ((uint16_t)c.callFar(25, 0x058A)) { // SYS_IOResult
		writeLn(0x349); // "! Bitte erst INSTALL.EXE starten !"
		halt();
		return;
	}
	c.callFar(25, 0x0BBA, Args().p(c.ds(g_wsaFile)).p(c.ds(g_vesaWinSizeM1))); // SYS_ReadRec
	c.callFar(25, 0x0BBA, Args().p(c.ds(g_wsaFile)).p(c.ds(g_vesaReadWin)));
	c.callFar(25, 0x0BBA, Args().p(c.ds(g_wsaFile)).p(c.ds(g_vesaWriteWin)));
	c.s32(g_winSize32M1, c.g16(g_vesaWinSizeM1));
	switch (c.g16(g_vesaReadWin)) { // the window attributes of window A: which window to use
	case 0: c.s16(g_vesaReadWin, 1); c.s16(g_vesaWriteWin, 1); break;
	case 3: c.s16(g_vesaReadWin, 0); c.s16(g_vesaWriteWin, 1); break;
	case 5: c.s16(g_vesaReadWin, 1); c.s16(g_vesaWriteWin, 0); break;
	case 7: c.s16(g_vesaReadWin, 0); c.s16(g_vesaWriteWin, 0); break;
	}
	c.callFar(25, 0x0B86, Args().p(c.ds(g_wsaFile))); // SYS_Close

	// the data: the game directory or the CD
	c.callFar(25, 0x0ACA, Args().p(c.ds(g_wsaFile)).p(str(0x36C))); // SYS_Assign "hw.001"
	reload({R_BX, R_SI});
	c.callRegs(25, 0x0B05, true, r, Args().p(c.ds(g_wsaFile)).w(2)); // SYS_Reset
	if ((uint16_t)c.callFar(25, 0x058A)) { // SYS_IOResult: not here
		if (!(uint8_t)c.callFar(23, 0x2E4A)) { // MscdexPresent
			writeLn(0x376); // "MSCDex nicht installiert !"
			writeLn(0x391); // "Programm abgebrochen."
			halt();
			return;
		}
		Ptr drive = c.ss((uint16_t)(bp - 0x100));
		c.callFar(25, 0x0ED1, Args().p(drive).w(c.g16(g_cdDrive) + 'A')); // SYS_CharToStr
		c.callFar(25, 0x0E34, Args().p(drive).p(str(0x3A7))); // + ":"
		c.callFar(25, 0x0DCF, Args().p(drive).p(c.ds(g_cdPath)).w(3)); // SYS_StrStore
	} else {
		c.callFar(25, 0x0DCF, Args().p(str(0x373)).p(c.ds(g_cdPath)).w(3)); // SYS_StrStore ".\"
		c.callFar(25, 0x0B86, Args().p(c.ds(g_wsaFile))); // SYS_Close
	}
	avail = (uint32_t)memAvail();
	c.s32(g_memAvailStart, avail);
	write(0x3A9); // "Verfügbarer Speicher: "
	avail = (uint32_t)memAvail(Args().p(c.ds(g_output)));
	c.callFar(25, 0x0A95, Args().p(c.ds(g_output)).d(avail).w(0)); // SYS_WriteLong
	c.callFar(25, 0x08E9, Args().p(c.ds(g_output))); // SYS_WriteLn
	c.callFar(20, 0x0A17, Args().w(1000)); // Delay

	// the set-up
	c.s8(g_gameStarted, 0);
	c.callFar(21, 0x0B4C); // ReadConfigAndCheckHw
	spriteSetLoad(c, c.ds(g_cursorObj), resource(1, 139713), 0);
	spriteSetLoad(c, c.ds(g_cursorObj), resource(1, 323244), 5);
	spriteSetLoad(c, c.ds(g_fontSet), resource(1, 38982), 0);
	reload({R_BX, R_CX, R_SI, R_DI});
	r.ax = c.g16(g_cursorSprite);
	r.dx = c.g16(g_cursorSprite + 2);
	c.s32(g_crosshairSprite, c.g32(g_cursorSprite));
	c.callRegs(21, 0x0F64, true, r); // AllocBuffers
	c.callRegs(21, 0x1406, true, r); // InitTables
	c.s8(g_gameStarted, 0);
	r.cx = 0x1F; // every mouse event
	r.es = c.m.segSel[5];
	r.dx = 0x26E7; // DrawCursor
	r.ax = 0xC;
	c.intRegs(0x33, r);
	r.ax = 0x2509; // INT 9: KeyboardIsr (1:0002, its register pushes)
	r.dx = 2;
	r.bx = c.m.segSel[SEG];
	r.ds = r.bx;
	c.intRegs(0x21, r);
	r.ds = 0;
	c.callNear(1, 0x0124); // InstallTimer
	c.callFar(21, 0x3FBD); // Intro

	// the objects 1..16 reset (the counter is g_frameCounter, as in the original)
	for (c.s16(g_frameCounter, 1);; c.s16(g_frameCounter, (uint16_t)(c.g16(g_frameCounter) + 1))) {
		Ptr o = gameObject(c, c.g16(g_frameCounter));
		c.wb(o, obj::LAYER, 0xFF);
		c.ww(o, obj::CLIP_RIGHT, 0);
		c.ww(o, obj::CLIP_LEFT, 0);
		c.ww(o, obj::HSTEP, 0);
		c.ww(o, obj::VSTEP, 0);
		c.wb(o, obj::HDROP, 0);
		c.wb(o, obj::VDROP, 0);
		if (c.g16(g_frameCounter) == 0x10)
			break;
	}
	c.callFar(22, 0x598B, Args().w(c.g8(g_flags + flag::WEARING_BREATHING_MASK))); // RegisterHeroSprites
	for (int i = 0; i < 8; i++) // the verbs
		spriteSetLoad(c, c.ds(g_verbIconSet), resource(1, 30734 + i * 1031), (uint16_t)i);
	for (size_t i = 0; i < std::size(ITEM_SPRITES); i++)
		spriteSetLoad(c, c.ds(g_itemSet), resource(1, ITEM_SPRITES[i]), (uint16_t)i);
	spriteSetLoad(c, c.ds(g_uiObjects), resource(1, 223642), 0);
	spriteSetLoad(c, c.ds(g_uiObjects + obj::SIZE), resource(1, 221776), 0);
	spriteSetLoad(c, c.ds(g_invBarSet), resource(1, 0), 0);
	spriteSetLoad(c, c.ds(g_invBarSet), resource(1, 15367), 1);
	reload({R_AX, R_DX, R_BX, R_CX, R_SI, R_DI});

	// the game
	do {
		if (!c.g8(g_quit))
			c.callRegs(2, 0x317A, true, r); // RunCurrentRoom
	} while (!c.g8(g_quit));

	// the end
	c.s8(g_cursorVisible, 0);
	r.ax = 0;
	c.intRegs(0x33, r); // the mouse driver reset
	for (int i = 0; i < 3; i++)
		spriteFree((uint16_t)(g_heroSprites + i * obj::SIZE), 0xFF88);
	spriteFree(g_objects, 0xFF88);
	spriteFree(g_uiObjects, 2);
	spriteFree((uint16_t)(g_uiObjects + obj::SIZE), 2);
	spriteFree(g_cursorObj, 1);
	memFree((uint16_t)(g_cursorObj + obj::FRAMES + 0x18));
	spriteFree(g_fontSet, 0x5C);
	spriteFree(g_verbIconSet, 8);
	spriteFree(g_itemSet, 0x44);
	spriteFree(g_invBarSet, 2);
	for (uint16_t bands : {g_backBands, g_maskBands, g_bgBands})
		for (c.s16(g_frameCounter, 1);; c.s16(g_frameCounter, (uint16_t)(c.g16(g_frameCounter) + 1))) {
			memFree((uint16_t)(bands + c.g16(g_frameCounter) * 4 - 4));
			if (c.g16(g_frameCounter) == 4)
				break;
		}
	memFree(g_barSave);
	memFree(g_statusBackSave);
	memFree(g_statusBgSave);
	uint32_t res = setIntVec(9, g_oldKbdIsr);
	r.ax = (uint16_t)res;
	r.dx = (uint16_t)(res >> 16);
	if (c.g8(g_musicPlaying)) {
		c.callRegs(23, 0x20D2, true, r, Args().w(4)); // MusicFade
		c.callRegs(23, 0x1A24, true, r); // MusicStop
	}
	for (c.s16(g_frameCounter, 1);; c.s16(g_frameCounter, (uint16_t)(c.g16(g_frameCounter) + 1))) {
		c.callFar(23, 0x1D53, Args().w(c.g8(g_frameCounter))); // MusicFreeSlot
		if (c.g16(g_frameCounter) == 0xA)
			break;
	}
	c.out8(0x43, 0x36); // the PIT back to 18.2 Hz
	c.out8(0x40, 0);
	c.out8(0x40, 0);
	setIntVec(8, g_oldTimerIsr);
	uint8_t irq = c.g8(g_sbIrq); // the Sound Blaster's vector (IRQ 8.. on the second PIC)
	setIntVec((uint16_t)(irq >= 8 ? irq + 0x68 : irq + 8), g_oldSbIrqVec);
	reload({R_AX, R_DX, R_BX, R_CX, R_SI, R_DI});
	c.callRegs(23, 0x221A, true, r); // MusicFreeAll
	c.callRegs(20, 0x08E6, true, r, Args().w(3)); // CrtTextMode(CO80)
	r.ax = 0x1200; // the BIOS: enable the screen refresh
	r.bx = (uint16_t)((r.bx & 0xFF00) | 0x36);
	c.intRegs(0x10, r);
	if (c.g8(g_lowMemory))
		r.ax = (uint16_t)c.callImport("RTM", 36, Args().w(1)); // close the swap file
	halt();
}

Register reg({
	{"Main", 1, 0x03C0, 0, FAR | NO_VERIFY, Main},
	{"KeyboardIsr", 1, 0x0002, 0, INTERRUPT | NO_VERIFY, KeyboardIsr},
	{"KbcWriteCommand", 1, 0x007E, 0, NEAR, KbcWriteCommand},
	{"KbcWaitReady", 1, 0x0088, 0, NEAR, KbcWaitReady},
	{"TimerIsr", 1, 0x00A3, 0, INTERRUPT | NO_VERIFY, TimerIsr},
	{"InstallTimer", 1, 0x0124, 0, NEAR, InstallTimer},
});

} // namespace
} // namespace native

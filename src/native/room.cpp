// LoadRoom (2:3818): enters a room. Fades out, shows the arrest picture or
// the chapter screen if one is pending, resets the per-room state, loads the
// mask, background and palette, places the room's objects (Room*Objects),
// builds the status line and fades in.
#include "calls.h"
#include "flags.h"
#include "game.h"
#include "globals.h"
#include "native.h"

#include <initializer_list>

namespace native {
namespace {

// the room setup procedure LoadRoom calls with 1; byRegs: the original's
// registers flow through the call (callRegs), else only AX and CX come back
struct RoomSetup {
	int seg;
	uint16_t off;
	bool byRegs = true;
};

// (`menu`: GameMenu's copy of the table, without room 0x20's variant)
const RoomSetup *roomSetup(Ctx &c, uint8_t room, bool menu = false) {
	auto flag = [&](uint16_t f) { return c.g8((uint16_t)(g_flags + f)) != 0; };
	static const RoomSetup
	    r01{20, 0x0098}, r02{18, 0x3B4B}, r03{18, 0x3326}, r04{18, 0x2F3B}, r06{18, 0x2C6F}, r07{18, 0x271F},
	    r08{18, 0x23B6}, r09{18, 0x1BBC}, r0Aa{17, 0x3DBD}, r0Ab{12, 0x3CDE}, r0B{18, 0x161C}, r0C{18, 0x0EDC},
	    r0D{18, 0x09D4}, r0E{18, 0x04B9}, r0Fa{17, 0x393D}, r0Fb{18, 0x001F}, r10{17, 0x3774}, r11{17, 0x32D1},
	    r12{17, 0x2DFC}, r13{17, 0x29FF}, r14{17, 0x23FF}, r15{17, 0x2110}, r16{17, 0x1BB7}, r17{17, 0x169C},
	    r18{15, 0x3205}, r19{15, 0x2D11}, r1A{15, 0x28FF}, r1B{17, 0x0FB2}, r1C{17, 0x0C20}, r1D{17, 0x0978},
	    r1E{17, 0x04E2}, r1F{14, 0x18B3}, r20{14, 0x0FB4}, r20a{11, 0x3CFF}, r21{14, 0x0D55}, r22{14, 0x0B39}, r23{17, 0x003E},
	    r24{16, 0x382E}, r25a{16, 0x2D72}, r25b{16, 0x271F}, r25c{16, 0x33E3}, r26{16, 0x2397}, r27{16, 0x1EEE},
	    r28a{14, 0x1B1F}, r28b{16, 0x19B4}, r29{15, 0x15D5, false}, r2A{15, 0x1AC2, false}, r2B{16, 0x1639},
	    r2C{16, 0x0F06, false}, r2D{15, 0x20FD, false}, r2E{15, 0x1E68, false}, r2F{15, 0x2596}, r30{16, 0x080F},
	    r31{16, 0x0493}, r32{16, 0x0027}, r33{15, 0x3C30}, r34{15, 0x39B9}, r35{14, 0x3A0B, false},
	    r36{15, 0x0033, false}, r37{14, 0x34AA, false}, r39{14, 0x2FF8}, r3A{14, 0x2080}, r3Ca{14, 0x0132},
	    r3Cb{15, 0x0C86}, r3D{12, 0x3A58}, r3E{15, 0x376D};
	switch (room) {
	case 0x01: return &r01;
	case 0x02: return &r02;
	case 0x03: return &r03;
	case 0x04: return &r04;
	case 0x06: return &r06;
	case 0x07: return &r07;
	case 0x08: return &r08;
	case 0x09: return &r09;
	case 0x0A: return flag(flag::ROOM0A_FIRST_VISIT) ? &r0Aa : &r0Ab;
	case 0x0B: return &r0B;
	case 0x0C: return &r0C;
	case 0x0D: return &r0D;
	case 0x0E: return &r0E;
	case 0x0F: return flag(flag::ROOM3C_REACHED) ? &r0Fa : &r0Fb;
	case 0x10: return &r10;
	case 0x11: return &r11;
	case 0x12: return &r12;
	case 0x13: return &r13;
	case 0x14: return &r14;
	case 0x15: return &r15;
	case 0x16: return &r16;
	case 0x17: return &r17;
	case 0x18: return &r18;
	case 0x19: return &r19;
	case 0x1A: return &r1A;
	case 0x1B: return &r1B;
	case 0x1C: return &r1C;
	case 0x1D: return &r1D;
	case 0x1E: return &r1E;
	case 0x1F: return &r1F;
	case 0x20: return !menu && flag(flag::CRYSTAL_DELIVERED_TO_CAL) ? &r20a : &r20;
	case 0x21: return &r21;
	case 0x22: return &r22;
	case 0x23: return &r23;
	case 0x24: return &r24;
	case 0x25:
		if (flag(flag::LECTURE_STARTS_NEXT_INN_VISIT) || flag(flag::INN_LECTURE_VARIANT_ACTIVE))
			return &r25a;
		if (flag(flag::ROOM25B_GUILD_MEETING_PENDING) || flag(flag::AT_GUILD_MEETING_ROOM25B))
			return &r25b;
		return &r25c;
	case 0x26: return &r26;
	case 0x27: return &r27;
	case 0x28: return flag(flag::SUSI_FED_ROOM28) ? &r28a : &r28b;
	case 0x29: return &r29;
	case 0x2A: return &r2A;
	case 0x2B: return &r2B;
	case 0x2C: return &r2C;
	case 0x2D: return &r2D;
	case 0x2E: return &r2E;
	case 0x2F: return &r2F;
	case 0x30: return &r30;
	case 0x31: return &r31;
	case 0x32: return &r32;
	case 0x33: return &r33;
	case 0x34: return &r34;
	case 0x35: return &r35;
	case 0x36: return &r36;
	case 0x37: return &r37;
	case 0x39: return &r39;
	case 0x3A: return &r3A;
	case 0x3C: return flag(flag::ROOM3C_OFFICER_AT_DESK) ? &r3Ca : &r3Cb;
	case 0x3D: return &r3D;
	case 0x3E: return &r3E;
	default: return nullptr; // 05 (the overview), 38, 3B: no setup
	}
}

} // namespace

// MapScreen's room setup after the map: the room's objects placed again
// (the procedures taking registers get r, after the others AX and CX are
// reloaded).
void mapRoomSetup(Ctx &c, Regs &r, uint8_t room) {
	const RoomSetup *s = roomSetup(c, room);
	if (!s)
		return;
	if (s->byRegs) {
		c.callRegs(s->seg, s->off, true, r, Args().w(0));
	} else {
		c.callFar(s->seg, s->off, Args().w(0));
		r.ax = (uint16_t)c.cpu.r[R_AX];
		r.cx = (uint16_t)c.cpu.r[R_CX];
	}
}

// GameMenu's room setup after a menu without loading: the room's objects
// placed again, `arg` the "new game" flag; AL holds the room (the
// procedures taking registers get r, the others reload AX, CX, SI, DI).
void menuRoomSetup(Ctx &c, Regs &r, uint8_t room, uint8_t arg) {
	const RoomSetup *s = roomSetup(c, room, true);
	if (!s)
		return;
	if (s->byRegs) {
		r.ax = (uint16_t)((r.ax & 0xFF00) | arg);
		c.callRegs(s->seg, s->off, true, r, Args().w(r.ax));
	} else {
		c.callFar(s->seg, s->off, Args().w(arg));
		r.ax = (uint16_t)c.cpu.r[R_AX];
		r.cx = (uint16_t)c.cpu.r[R_CX];
		r.si = (uint16_t)c.cpu.r[R_SI];
		r.di = (uint16_t)c.cpu.r[R_DI];
	}
}

namespace {

// procedure LoadRoom(room: Byte; background, mask, palette: Longint)
// (Regs r: the registers flow through the calls as in the original)
void LoadRoom(Ctx &c) {
	constexpr int SEG = 2;
	const Ptr hw = P(c.m.segSel[SEG], 0x3813), space = P(c.m.segSel[SEG], 0x3816); // "HW", " "
	Regs r = c.entryRegs();
	uint8_t room = c.argB(18);
	uint32_t background = c.argD(14), mask = c.argD(10), palette = c.argD(6);
	auto reload = [&](std::initializer_list<int> regs) {
		for (int k : regs)
			(k == R_AX ? r.ax : k == R_BX ? r.bx : k == R_CX ? r.cx : k == R_DX ? r.dx : k == R_SI ? r.si : r.di) =
			    (uint16_t)c.cpu.r[k];
	};
	auto fadeOut = [&]() { c.callFar(5, 0x3744, Args().w(3).w(0)); };
	auto fadeIn = [&]() { return c.callFar(5, 0x382A, Args().p(c.ds(g_palette)).w(3).w(0)); };
	auto nextFrame = [&]() { // the frame tick: wait for the timer
		c.s16(g_frameCounter, (uint16_t)(c.g16(g_frameCounter) + 1));
		c.s8(g_frameDone, 1);
		while (!c.g8(g_frameFlag))
			c.poll();
		c.s8(g_frameDone, 0);
		c.s8(g_frameFlag, 0);
	};

	c.s8(g_cursorVisible, 0);
	c.s32(g_roomBgRes, background);
	c.s32(g_roomMaskRes, mask);
	c.s32(g_roomPalRes, palette);
	c.s8(g_escPressed, 0);
	fadeOut();
	reload({R_AX, R_CX, R_SI, R_DI});
	c.s8(g_firstRoom, c.g8(g_prevRoom) == 0xFF);

	if (c.g8(g_flags + flag::ROOM17_ARRESTED_SCENE_PENDING)) { // the arrest picture, 200 frames
		c.callRegs(5, 0x1AEC, true, r, Args().d(resource(8, 8543828))); // LoadBackground
		c.callRegs(5, 0x34CD, true, r, Args().p(hw).d(resource(15, 80184))); // LoadFullscreenImage
		fadeIn();
		for (int i = 1; i <= 200; i++)
			c.callFar(5, 0x369B); // WaitVSync
		fadeOut();
		reload({R_AX, R_CX, R_SI, R_DI});
	}
	if (uint8_t chapter = c.g8(g_chapter)) { // the chapter screen
		r.ax = (uint16_t)((r.ax & 0xFF00) | chapter);
		c.callRegs(22, 0x9720, true, r, Args().w(r.ax)); // ChapterScreen
		uint32_t res = fadeIn();
		r.ax = (uint16_t)res;
		r.dx = (uint16_t)(res >> 16);
		if (!c.g8(g_cdOk)) {
			while (c.g8(g_mouseButton) != 1) // until clicked
				c.poll();
		} else { // the chapter's CD track, until it ends or Esc
			c.callRegs(23, 0x1A24, true, r); // MusicStop
			c.callFar(23, 0x3165, Args().w(c.g8(g_chapter) + 0xD)); // CdPlayTrack
			uint16_t status = 0;
			do {
				r.ax = (uint16_t)(c.g16(g_frameCounter) / 15);
				r.dx = (uint16_t)(c.g16(g_frameCounter) % 15);
				if (r.dx == 0) // every 15th frame
					status = r.ax = (uint16_t)c.callFar(23, 0x3012); // CdStatus
				nextFrame();
			} while (status != 0x100 && !c.g8(g_escPressed));
			c.callFar(23, 0x31B0); // CdStop
		}
		c.s8(g_chapter, 0);
		fadeOut();
	}

	// the per-room state
	c.s8(g_hotspot, 0);
	c.s8(g_prevHotspot, 0);
	c.callFar(25, 0x0DCF, Args().p(space).p(c.ds(g_hotspotName)).w(0x14)); // SYS_StrStore
	c.callFar(25, 0x0DCF, Args().p(space).p(c.ds(g_statusLine)).w(0x46)); // SYS_StrStore
	c.s16(g_verb, 0);
	c.s16(g_object1, 0);
	c.s16(g_object2, 0);
	c.s16(g_action, 0);
	c.s8(g_unusedFC07, 0);
	c.s8(g_unusedFBC7, 0);
	c.s8(g_sequenceActive, 0);
	c.s8(g_unusedFC06, 0);
	c.s8(g_barOpen, 0);
	c.s8(g_statusDrawn, 0);
	c.s8(g_leaveRoom, 0);
	c.s8(g_heroScale, 0);
	c.s8(g_loadedScale, 0xFF);
	c.s8(g_useAnimPending, 0);
	c.s8(g_useAnimWithObj, 0);
	c.s8(g_cursorHotX, 0x10);
	c.s8(g_cursorHotY, 0x10);
	c.s8(g_cursorLabelDY, 8);
	c.s8(g_entryWalkPending, 0);
	c.s8(g_exitWalkPending, 0);
	c.s8(g_seqHeroWalk, 0);
	c.s8(g_seqHeroPlace, 0);
	c.s8(g_actionCountdown, 0);
	c.s8(g_seqNoCursor, 0);
	c.s8(g_entrySayPending, 0);
	c.s8(g_shadeZonesOn, 0);
	c.s8(g_numSoundCues, 0);
	c.wd(c.ds(g_acc), 0, 0); // the Real48 0
	c.s16(g_acc + 4, 0);
	c.s8(g_sayActive, 0);
	c.s8(g_subtitlePending, 0);
	c.s8(g_seqAfterPending, 0);
	c.s8(g_seqHideAfter, 0);
	c.s8(g_remapOn, 0);
	for (int o = 1; o <= 15; o++)
		for (int k = 1; k <= 4; k++) { // the objects' pending sound cues
			c.s8((uint16_t)(g_objects + o * obj::SIZE + obj::EXTRA + k), 0);
			c.s8((uint16_t)(g_objects + o * obj::SIZE + obj::SOUNDS + 3 + k), 0);
		}
	for (int k = 0; k < 12; k++)
		c.s16((uint16_t)(g_depthBands + 2 * k), 0x3E7);
	for (int k = 0; k < 8; k++)
		c.s16((uint16_t)(g_scaleBands + 2 * k), 0x3E7);
	c.s8(g_drawMode, 0);
	c.s8(g_objMaskVisible, 0);

	c.callFar(5, 0x20CE, Args().d(mask)); // LoadMask
	reload({R_AX, R_CX, R_SI, R_DI});
	c.callRegs(5, 0x1AEC, true, r, Args().d(background)); // LoadBackground
	r.di = 0x3813;
	c.callRegs(5, 0x2ED0, true, r, Args().p(hw).d(palette)); // LoadPalette
	c.callRegs(24, 0x5593, true, r); // SaveScreen
	c.callFar(9, 0x3F19, Args().w(c.g16(g_backBands + 2)).w(c.g16(g_backBands)).w(c.g16(g_barSave + 2))
	                         .w(c.g16(g_barSave)).w(0x7800)); // MemMove: the bar's background
	reload({R_AX, R_DX, R_BX, R_CX, R_SI});
	r.ax = (uint16_t)((r.ax & 0xFF00) | room);
	if (const RoomSetup *s = roomSetup(c, room)) {
		if (s->byRegs)
			c.callRegs(s->seg, s->off, true, r, Args().w(1));
		else {
			c.callFar(s->seg, s->off, Args().w(1));
			reload({R_AX, R_CX});
		}
	}

	c.s8(g_statusPending, 0);
	c.callRegs(24, 0x470A, true, r, Args().p(c.ds(g_statusLine)).w(2)); // TextToObjects
	c.callRegs(24, 0x44FD, true, r, Args().p(c.ds(g_statusLine)).w(2)); // DrawStatusLine
	c.callFar(24, 0x384E); // RenderFrame
	reload({R_SI, R_DI});
	c.s16(g_mouseSaveX, (uint16_t)(c.g16(g_mouseX) << 3));
	r.ax = (uint16_t)(c.g16(g_mouseY) << 3);
	c.s16(g_mouseSaveY, r.ax);
	c.callRegs(5, 0x2D83, true, r); // CursorShow
	fadeIn();
	c.cpu.loadSeg(S_ES, r.es);
}

Register reg({
	{"LoadRoom", 2, 0x3818, 14, FAR, LoadRoom},
});

} // namespace
} // namespace native

// Interaction in the rooms (segment 4): the verb menu of a hotspot and the
// walk to a room exit.
//
// A hotspot's verbs (hotspot info, see game.h): up to five verb numbers and
// icon classes. The verb menu shows the icons in a row below the hotspot's
// name label (g_labelObj), as temporary objects after the room's, and
// defines a hotspot per icon (ids from g_numHotspots + 0x12). Hotspots up
// to 0x11 are the inventory slots (their verb numbers count * 100).
#include <initializer_list>

#include "calls.h"
#include "game.h"
#include "globals.h"
#include "native.h"

namespace native {
namespace {

constexpr uint8_t LAST_SLOT_HOTSPOT = 0x11; // hotspots 2..0x11: the inventory
constexpr uint16_t VERB_NAME_SIZE = 0x15;

// the name of verb v (String[20])
Ptr verbName(Ctx &c, uint8_t v) { return c.ds((uint16_t)(g_verbNames + (v - 1) * VERB_NAME_SIZE)); }

void frameWait(Ctx &c) {
	c.s8(g_frameDone, 1);
	while (!c.g8(g_frameFlag))
		c.poll();
	c.s8(g_frameDone, 0);
	c.s8(g_frameFlag, 0);
}

// procedure VerbMenu(hotspot: Byte)   (4:0447)
// The verbs of a hotspot as icons below its name (kept on the screen: the
// row moved left/up if needed), until a mouse button: the verb under the
// pointer is named in the status line. A verb chosen starts the action
// (g_actionPending, walking there for room hotspots) or, for "use with /
// put in / put on" (2, 0xE, 0x11), waits for the second object
// (g_useState, the item as cursor for inventory slots). Clicked elsewhere,
// nothing.
void VerbMenu(Ctx &c) {
	const Ptr space = P(c.m.segSel[4], 0x0411), dummy = P(c.m.segSel[4], 0x0441);
	Regs r = c.entryRegs();
	uint16_t bp = c.frame(0x10C).off;
	Ptr tmp = c.ss((uint16_t)(bp - 0x10C));
	auto reload = [&](std::initializer_list<int> regs) {
		for (int k : regs)
			(k == R_AX ? r.ax : k == R_BX ? r.bx : k == R_CX ? r.cx : k == R_DX ? r.dx : k == R_SI ? r.si : r.di) =
			    (uint16_t)c.cpu.r[k];
	};
	auto label = [&](uint16_t f) { return (uint16_t)(g_labelObj + f); };
	auto drawStatus = [&]() {
		c.callRegs(24, 0x44FD, true, r, Args().p(c.ds(g_statusLine)).w(0x3F)); // DrawStatusLine
	};
	auto toStatus = [&](Ptr s) {
		c.callFar(25, 0x0DCF, Args().p(s).p(c.ds(g_statusLine)).w(0x46)); // SYS_StrStore
	};
	auto append = [&](Ptr s) { // statusLine += s
		c.callFar(25, 0x0DB5, Args().p(tmp).p(c.ds(g_statusLine))); // SYS_StrLoad
		c.callFar(25, 0x0E34, Args().p(tmp).p(s));                  // SYS_StrConcat
		toStatus(tmp);
	};

	uint8_t h = c.argB(8);
	Ptr info = hotspotInfo(c, h), name = c.ds((uint16_t)(info.off + hsinfo::NAME));
	if (c.g8(g_sayTextShown))
		c.callFar(24, 0x5351); // RemoveSayText
	c.s8(label(obj::LAYER), 3);
	c.callFar(22, 0x3068); // ClearStatusLine
	uint8_t savedNum = c.g8(g_numObjects);
	uint8_t nVerbs = 0;
	for (int i = 0; i < 5; i++)
		if (c.rb(info, hsinfo::VERBS + i))
			nVerbs++;
	if (nVerbs) {
		// the label moved so that the icon row stays on the screen
		uint8_t dx = 0, dy = 0;
		if ((int16_t)(uint16_t)((nVerbs << 5) + c.g16(label(obj::X))) >= 0x27F)
			dx = (uint8_t)(((nVerbs & 7) << 5) + c.g16(label(obj::X)) - 0x27F);
		if ((int16_t)(uint16_t)(c.g16(label(obj::Y)) + 0x34) > 0x179)
			dy = (uint8_t)(c.g16(label(obj::Y)) - 0x145);
		if (!c.g8(g_hotspotNameShown))
			c.s8(label(obj::LAYER), 1);
		c.callFar(24, 0x384E); // RenderFrame
		bool redrawLabel = false;
		if (c.g8(g_hotspotNameShown)) {
		} else if (h <= LAST_SLOT_HOTSPOT) {
			c.s8(label(obj::LAYER), 0xFF);
		} else { // the name label for room hotspots
			c.callFar(25, 0x0DCF, Args().p(name).p(c.ds(g_hotspotName)).w(0x14)); // SYS_StrStore
			reload({R_AX, R_CX});
			c.callRegs(24, 0x42A9, true, r, Args().p(c.ds(g_hotspotName)).w(0x3F)); // DrawHotspotName
			c.s8(label(obj::LAYER), 3);
			c.s8(g_hotspotNameShown, 1);
			c.s8(g_prevHotspot, h);
			redrawLabel = true;
		}
		c.callFar(24, 0x3DAB, Args().p(c.ds(g_labelObj)).w((uint16_t)(c.g16(label(obj::X)) - dx))
		                          .w((uint16_t)(c.g16(label(obj::Y)) - dy))); // ObjectSetPos
		reload({R_CX});
		if (dx || dy)
			redrawLabel = true;

		// the icons: objects after the room's, 32 pixels apart
		uint8_t nIcons = 0;
		for (uint8_t icon = c.rb(info, hsinfo::ICONS); icon; icon = c.rb(info, (uint16_t)(hsinfo::ICONS + nIcons))) {
			nIcons++;
			c.s8(g_numObjects, (uint8_t)(c.g8(g_numObjects) + 1));
			Ptr o = gameObject(c, c.g8(g_numObjects));
			c.wd(o, obj::FRAMES + 4, c.g32((uint16_t)(g_verbIconSet + obj::FRAMES + icon * 4)));
			c.ww(o, obj::WIDTH, c.g16(g_verbIconSet + obj::WIDTH));
			c.wb(o, obj::HEIGHT, c.g8(g_verbIconSet + obj::HEIGHT));
			c.wb(o, obj::FRAME, 1);
			c.wb(o, 0, 1);
			c.wb(o, obj::MASKED, c.g8(g_verbIconSet + obj::MASKED));
			c.ww(o, 0x230, c.g16((uint16_t)(g_verbIconSet + 0x22E + icon * 2)));
			c.wb(o, obj::MODE, 0xFF);
			objectInit(c, o, {(uint16_t)(((nIcons - 1) << 5) + c.g16(label(obj::X))), (uint16_t)(c.g16(label(obj::Y)) + 0x14)},
			           0, 1, 0, 0, 1, 0);
			reload({R_CX});
		}
		if (nIcons > 0) {
			uint8_t first = (uint8_t)(c.g8(g_numHotspots) + 0x12), last = (uint8_t)(first + nIcons - 1);
			Ptr geom = c.ds((uint16_t)(g_hotspotGeom + h * 0xF));
			for (uint8_t i = 1; i <= nIcons; i++) {
				uint16_t x = (uint16_t)(((i - 1) << 5) + c.g16(label(obj::X))), y = c.g16(label(obj::Y));
				r.ax = c.rb(geom, 0xE);
				c.callRegs(22, 0x0A4F, true, r,
				           Args().w(0).w(0).w(0).w(0).w(0).w(0).w(0).w(0).w(0).w(0).p(space).w((uint16_t)(first + i - 1)).w(1)
				               .w(x).w((uint16_t)(y + 0x14)).w((uint16_t)(x + 0x20)).w((uint16_t)(y + 0x34)).w(1)
				               .w(c.rw(geom, 0xA)).w(c.rw(geom, 0xC)).w(r.ax)); // DefineHotspot
				r.ax = (uint16_t)((r.ax & 0xFF00) | i);
			}
			c.s8(g_mouseButton, 0xFF);
			uint8_t shown = 0xFF, at;
			do {
				c.callFar(22, 0x0423, Args().w((uint16_t)((r.ax & 0xFF00) | last))); // HotspotAtCursor
				reload({R_AX, R_DX, R_BX, R_CX, R_SI});
				at = (uint8_t)r.ax;
				if (c.g8(g_numObjects) >= 2) {
					c.callFar(22, 0x28BB); // HeroWalkUpdate
					reload({R_DX, R_BX, R_CX, R_SI});
					if (!c.g8(g_heroWalking) && !c.g8(g_statusTimerOn)) {
						c.s8(g_statusTimerOn, 1);
						c.s16(g_sayTimer, c.g8(g_sayFrames));
					}
				}
				c.s8(label(obj::CHANGED), redrawLabel ? 1 : 0);
				redrawLabel = false;
				if (shown != at && at >= first) { // the verb under the pointer
					toStatus(verbName(c, c.rb(info, (uint16_t)(hsinfo::VERBS + at - first))));
					reload({R_AX, R_DX, R_BX, R_CX, R_SI});
					drawStatus();
					shown = at;
				} else if (shown != at && at < first) {
					if (shown >= first && shown <= last) {
						toStatus(space);
						reload({R_AX, R_DX, R_BX, R_CX, R_SI});
						drawStatus();
					}
					shown = at;
				}
				c.callRegs(22, 0x33DA, true, r); // AnimateObjects
				c.callFar(24, 0x384E);           // RenderFrame
				c.s16(g_frameCounter, (uint16_t)(c.g16(g_frameCounter) + 1));
				r.ax = (uint16_t)c.callFar(22, 0x339D); // EndFrame
				frameWait(c);
			} while (c.g8(g_mouseButton) != 2 && c.g8(g_mouseButton) != 1);

			if (at >= first) { // a verb chosen
				uint8_t slot = (uint8_t)(at - first);
				uint8_t v = c.rb(info, (uint16_t)(hsinfo::VERBS + slot));
				c.s8(g_mouseButton, 1);
				c.callFar(25, 0x0DB5, Args().p(tmp).p(verbName(c, v))); // SYS_StrLoad
				c.callFar(25, 0x0E34, Args().p(tmp).p(name));           // SYS_StrConcat
				toStatus(tmp);
				reload({R_CX});
				c.s8(g_menuVerbSlot, (uint8_t)(slot + 1));
				c.s8(g_menuHotspotIdx, h);
				uint8_t slotItem = c.g8((uint16_t)(c.g8(g_inventoryScroll) + h + g_inventory - 3));
				if (v == 2 || v == 0xE || v == 0x11) { // "with"/"in"/"on" what?
					append(P(c.m.segSel[4], v == 2 ? 0x0413 : v == 0xE ? 0x0419 : 0x041E)); // " mit ", " in ", " auf "
					c.s8(g_useState, 1);
					c.callFar(25, 0x0DCF, Args().p(c.ds(g_statusLine)).p(c.ds(g_sentence)).w(0x46)); // SYS_StrStore
					reload({R_CX});
					c.s8(g_statusTimerOn, 0);
					c.s8(g_selectedHotspot, h);
					if (h <= LAST_SLOT_HOTSPOT) {
						c.s16(g_verb, (uint16_t)(v * 100));
						c.s16(g_object1, slotItem);
						c.callFar(22, 0x3BFC, Args().w((uint16_t)(((uint16_t)(c.g8(g_inventoryScroll) + h - 2) & 0xFF00) | slotItem))
						                          .w(1)); // SetItemCursor
						reload({R_AX, R_CX});
					} else {
						c.s16(g_verb, v);
						c.s16(g_object1, h);
					}
					c.setArgB(8, 0);
					c.s8(g_mouseButton, 0xFF);
				} else {
					c.s8(g_statusTimerOn, 0);
					c.s8(g_actionPending, 1);
					if (h > LAST_SLOT_HOTSPOT) {
						c.s16(g_verb, v);
						c.s16(g_object1, h);
						r.ax = v;
						if (v == 0xA || v == 0x1E) { // "Schlage .. ein", "Reiße .. nieder"
							c.callFar(25, 0x0DB5, Args().p(tmp).p(P(c.m.segSel[4], v == 0xA ? 0x0424 : 0x0432))); // SYS_StrLoad
							c.callFar(25, 0x0E34, Args().p(tmp).p(name));                                           // SYS_StrConcat
							c.callFar(25, 0x0E34, Args().p(tmp).p(P(c.m.segSel[4], v == 0xA ? 0x042D : 0x0439)));    // SYS_StrConcat
							toStatus(tmp);
							reload({R_AX, R_CX});
						}
					} else {
						c.s16(g_verb, (uint16_t)(v * 100));
						c.s16(g_object1, slotItem);
						r.ax = slotItem;
					}
					r.ax = (uint16_t)((r.ax & 0xFF00) | h);
					c.s8(g_selectedHotspot, h);
					c.s8(g_useState, 0);
					if (h <= LAST_SLOT_HOTSPOT) {
						c.s8(g_mouseButton, 0xFF);
					} else {
						c.callFar(22, 0x1FCE); // WalkTo
						reload({R_AX, R_CX});
					}
				}
				drawStatus();
			} else { // clicked elsewhere
				toStatus(dummy);
				c.callFar(22, 0x3068); // ClearStatusLine
				c.setArgB(8, 0);
				c.s8(g_mouseButton, 0xFF);
			}
			// the icons away
			uint8_t n = c.g8(g_numObjects);
			for (uint8_t k = (uint8_t)(savedNum + 1); k != 0 && k <= n; k++) {
				c.wb(gameObject(c, k), obj::LAYER, 1);
				c.wb(gameObject(c, k), obj::CHANGED, 1);
				if (k == n)
					break;
			}
			c.s8(label(obj::CHANGED), 1);
			if (!at || (h >= 2 && h <= 0xD))
				c.s8(label(obj::LAYER), 1);
			r.ax = (uint16_t)c.callFar(24, 0x384E); // RenderFrame
			r.ax = (uint16_t)((r.ax & 0xFF00) | savedNum);
			c.s8(g_numObjects, savedNum);
		}
	}
	c.cpu.set16(R_AX, r.ax);
	c.cpu.loadSeg(S_ES, r.es);
}

// procedure RoomExitWalk   (4:1E85)
// The hero walks to the exit (g_walkTarget) as if clicked there, frames
// running until he arrives.
void RoomExitWalk(Ctx &c) {
	Regs r = c.entryRegs();
	auto reload = [&]() {
		r.dx = (uint16_t)c.cpu.r[R_DX];
		r.bx = (uint16_t)c.cpu.r[R_BX];
		r.cx = (uint16_t)c.cpu.r[R_CX];
		r.si = (uint16_t)c.cpu.r[R_SI];
	};
	if (c.g8(g_hotspotNameShown)) {
		c.s8(g_hotspotNameShown, 0);
		c.s8(g_freePending, 1);
		c.s8(g_labelObj + obj::LAYER, 1);
		c.s8(g_labelObj + obj::CHANGED, 1);
		c.callFar(24, 0x384E); // RenderFrame
	}
	c.callFar(5, 0x2DB6); // CursorHide
	c.callFar(5, 0x2CD6); // CursorBankOffset
	c.s8(g_cursorVisible, 0);
	c.s16(g_mouseX, (uint16_t)(c.g16(g_walkTargetX) - c.g8(g_cursorHotX)));
	c.s16(g_mouseY, (uint16_t)(c.g16(g_walkTargetY) - c.g8(g_cursorHotY)));
	c.s8(g_hotspot, 0);
	c.s8(g_mouseButton, 1);
	c.callFar(22, 0x1FCE); // WalkTo
	reload();
	do {
		c.callRegs(22, 0x33DA, true, r); // AnimateObjects
		c.callFar(24, 0x354D);           // RestoreObjects
		c.callFar(22, 0x28BB);           // HeroWalkUpdate
		c.callFar(24, 0x2832);           // SaveUnderObjects
		c.callFar(24, 0x28B0);           // DrawObjects
		c.callFar(24, 0x2871);           // RestoreCursorArea
		c.s16(g_frameCounter, (uint16_t)(c.g16(g_frameCounter) + 1));
		c.callFar(22, 0x339D); // EndFrame
		reload();
		frameWait(c);
	} while (c.g8(g_heroWalking));
	c.s8(g_exitWalkPending, 0);
	c.cpu.loadSeg(S_ES, r.es);
}

void RoomLoopUnitInit(Ctx &) {}

Register reg({
	{"VerbMenu", 4, 0x0447, 4, FAR, VerbMenu},
	{"RoomExitWalk", 4, 0x1E85, 2, FAR, RoomExitWalk},
	{"RoomLoopUnitInit", 4, 0x2751, 0, FAR, RoomLoopUnitInit},
});

} // namespace
} // namespace native

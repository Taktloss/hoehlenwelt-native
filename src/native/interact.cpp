// Interaction in the rooms (segment 4): the verb menu of a hotspot and the
// walk to a room exit.
//
// A hotspot's verbs (hotspot info, see game.h): up to five verb numbers and
// icon classes. The verb menu shows the icons in a row below the hotspot's
// name label (g_labelObj), as temporary objects after the room's, and
// defines a hotspot per icon (ids from g_numHotspots + 0x12). Hotspots up
// to 0x11 are the inventory slots (their verb numbers count * 100).
#include <initializer_list>

#include "../host.h"
#include "calls.h"
#include "flags.h"
#include "game.h"
#include "globals.h"
#include "native.h"
#include "rooms.h"
#include "verbs.h"

namespace native {
namespace {

constexpr uint8_t LAST_SLOT_HOTSPOT = 0x11; // hotspots 2..0x11: the inventory
constexpr uint16_t VERB_NAME_SIZE = 0x15;

// the name of verb v (String[20])
Ptr verbName(Ctx &c, uint8_t v) { return c.ds((uint16_t)(g_verbNames + (v - 1) * VERB_NAME_SIZE)); }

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

// ---- the hero's use animations (HeroUseAnim* set them up, the room loop
// runs them through SceneLampsKey or, with a second object, SceneSpecial2)

using RegsReload = std::initializer_list<int>;
void reloadRegs(Ctx &c, Regs &r, RegsReload regs) {
	for (int k : regs)
		(k == R_AX ? r.ax : k == R_BX ? r.bx : k == R_CX ? r.cx : k == R_DX ? r.dx : k == R_SI ? r.si : r.di) =
		    (uint16_t)c.cpu.r[k];
}

// The use animation as a new object at the hero (offset by the sprite
// set's dx/dy, in the overview at the hero's position with another
// origin), its frame sequence by the kind (g_useAnimKind); the hero hidden.
// Returns the object number.
uint8_t useAnimStart(Ctx &c, uint16_t bp, bool allKinds, bool overview) {
	if (c.g8(g_sayTextShown))
		c.callFar(24, 0x5351); // RemoveSayText
	c.s8(g_numObjects, (uint8_t)(c.g8(g_numObjects) + 1));
	Ptr dx = c.ss((uint16_t)(bp - 1)), dy = c.ss((uint16_t)(bp - 2));
	c.callFar(22, 0x7A51, Args().w(c.g8(g_heroScale)).w(c.g8(g_heroFacing)).p(dx).p(dy)); // HeroUseAnimLoadSprites
	static const struct {
		uint8_t kind;
		bool common;
		uint16_t seq[10];
	} seqs[] = {
	    {5, true, {1, 2, 2, 2, 2, 2, 1, 0, 0, 0}},  {3, true, {1, 2, 3, 3, 3, 3, 2, 1, 0, 0}},
	    {4, true, {1, 4, 4, 4, 4, 4, 1, 0, 0, 0}},  {8, false, {1, 2, 2, 3, 2, 2, 3, 2, 1, 0}},
	    {9, false, {1, 2, 2, 2, 2, 2, 1, 0, 0, 0}}, {0xD, false, {1, 2, 2, 3, 3, 4, 4, 0, 0, 0}},
	    {0xF, false, {4, 3, 3, 2, 2, 1, 1, 0, 0, 0}}, {0xE, false, {2, 1, 1, 1, 1, 1, 2, 0, 0, 0}},
	};
	uint8_t n = c.g8(g_numObjects);
	Ptr o = gameObject(c, n);
	for (auto &q : seqs)
		if (q.kind == c.g8(g_useAnimKind) && (q.common || allKinds)) {
			Args a;
			for (uint16_t v : q.seq)
				a.w(v);
			c.callFar(24, 0x4CD5, a.p(o).w(1)); // ObjectSetFrameSequence
			break;
		}
	c.wb(o, obj::RUNNING, 1);
	if (overview) {
		objectInit(c, o, {c.g16(g_heroX), c.g16(g_heroY)}, 0x2F86, 1, c.g8(g_heroDepth), 2, 1, 0);
	} else {
		uint16_t x = (uint16_t)((int8_t)c.rb(dx) + c.g16(g_heroX)), y = (uint16_t)((int8_t)c.rb(dy) + c.g16(g_heroY));
		objectInit(c, o, {x, y}, 0x1451F, 1, (uint16_t)((y & 0xFF00) | c.g8(g_heroDepth)), 2, 1, 0);
	}
	c.ww(o, obj::VSTEP, c.g16(g_hero + obj::VSTEP));
	c.ww(o, obj::HSTEP, c.g16(g_hero + obj::HSTEP));
	c.wb(o, obj::HDROP, c.g8(g_hero + obj::HDROP));
	c.wb(o, obj::VDROP, c.g8(g_hero + obj::VDROP));
	c.s8(g_hero + obj::LAYER, 0xFF);
	return n;
}

// The sound cues (5 bytes each: word frame, byte sample, byte arg, byte
// stop frame) at the animation's frame g_frameCount.
void useAnimSounds(Ctx &c, Regs &r) {
	uint8_t n = c.g8(g_numSoundCues);
	for (uint8_t i = 1; i <= n && i != 0; i++) {
		Ptr cue = c.ds((uint16_t)(g_soundCues + i * 5 - 5));
		if (c.rw(cue, 0) == c.g16(g_frameCount)) {
			r.si = i;
			r.di = (uint16_t)(i * 5);
			r.ax = c.rb(cue, 3);
			c.callRegs(23, 0x2789, true, r, Args().w(c.rb(cue, 2)).w(r.ax)); // SamplePlay
		}
		if (c.rb(cue, 4) && c.rb(cue, 4) == c.g16(g_frameCount))
			c.callFar(23, 0x2516); // SbHaltDma
		if (i == n)
			break;
	}
}

// the item the sequence takes or gives (g_seqGiveItem 0xFF: only taken)
void useAnimItems(Ctx &c, uint16_t ax) {
	uint8_t give = c.g8(g_seqGiveItem), take = c.g8(g_seqTakeItem);
	if (!give)
		return;
	auto w = [&](uint8_t v) { return (uint16_t)((ax & 0xFF00) | v); };
	if (give == 0xFF)
		c.callFar(22, 0x0849, Args().w(w(take))); // InventoryRemove
	else if (take)
		c.callFar(22, 0x08C5, Args().w(w(take)).w(w(give))); // InventoryReplace
	else
		c.callFar(22, 0x081C, Args().w(w(give))); // InventoryAdd
	c.callFar(22, 0x0508); // HotspotsEnable
	if (c.g8(g_barOpen))
		c.callFar(22, 0x2E07, Args().w(1)); // InventoryDraw
}

// one frame of the room while the animation runs
void useAnimFrame(Ctx &c, Regs &r) {
	c.s8(g_hotspot, (uint8_t)c.callFar(22, 0x0423, Args().w((uint16_t)(c.g8(g_numHotspots) + 0x11)))); // HotspotAtCursor
	c.callFar(22, 0x932A, Args().p(c.ds(g_hotspot)));                                                   // UpdateStatusLine
	reloadRegs(c, r, {R_DX, R_BX, R_CX, R_SI});
	c.callRegs(22, 0x33DA, true, r); // AnimateObjects
}
void useAnimEndFrame(Ctx &c) {
	c.callFar(24, 0x384E); // RenderFrame
	c.s16(g_frameCounter, (uint16_t)(c.g16(g_frameCounter) + 1));
	c.callFar(22, 0x339D); // EndFrame
	frameWait(c);
	c.s16(g_frameCount, (uint16_t)(c.g16(g_frameCount) + 1));
}

// whether the hero's animation is the one named s (SYS_StrCmp)
bool heroAnimIs(Ctx &c, uint16_t s) {
	c.callFar(25, 0x0EA6, Args().p(c.ds(g_heroAnimName)).p(P(c.m.segSel[4], s))); // SYS_StrCmp
	return c.cpu.flags & 0x40;
}

// The breathing mask on or off: the hero's sprites exchanged (the hero
// object kept in the local copy at [bp - 0x37C] and set up again), then
// the hero says `text`.
void heroMaskChange(Ctx &c, Regs &r, uint16_t bp, uint8_t on, uint16_t text) {
	Ptr saved = c.ss((uint16_t)(bp - 0x37C));
	c.callFar(25, 0x0C88, Args().p(c.ds(g_hero)).p(saved).w(obj::SIZE)); // SYS_Move
	c.s8(g_flags + flag::WEARING_BREATHING_MASK, on);
	for (int k = 0; k < 3; k++)
		c.callFar(24, 0x3D65, Args().p(c.ds((uint16_t)(g_heroSprites + k * obj::SIZE))).w(0xFF88)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(g_objects)).w(0xFF88));                                     // SpriteSetFree
	uint16_t ax = (uint16_t)c.callFar(22, 0x598B, Args().w(on)); // RegisterHeroSprites
	c.callFar(24, 0x3CBB, Args().p(c.ds(g_hero)).w(c.rw(saved, obj::X)).w(c.rw(saved, obj::Y)).d(c.rd(saved, obj::ORIGIN))
	                          .w((uint16_t)((ax & 0xFF00) | c.rb(saved, obj::FRAME)))
	                          .w((uint16_t)((ax & 0xFF00) | c.rb(saved, obj::DEPTH))).w(c.rw(saved, obj::PERIOD)).w(1).w(0)); // ObjectInit
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	c.callFar(24, 0x384E);                           // RenderFrame
	reloadRegs(c, r, {R_AX, R_CX});
	const Ptr empty = P(c.m.segSel[4], 0x10C4);
	c.callRegs(22, 0x32CB, true, r, Args().p(P(c.m.segSel[4], text)).p(empty).p(empty).p(empty).p(empty)); // Say
}

// room 1's security lock: the lamps on show the lock (key hotspot 0x1D
// usable), off hide it (the lock hotspot 0x1B usable)
void room1LockHotspots(Ctx &c, Regs &r, bool lampsOn) {
	auto define = [&](uint16_t name, uint16_t id, Args head, uint16_t enabled) {
		c.callRegs(22, 0x0A4F, true, r, head.p(P(c.m.segSel[4], name)).w(id).w(1).w(0x1CA).w(0xEF).w(0x1D5).w(0xFB)
		                                    .w(enabled).w(0x1CF).w(0x11A).w(0x77)); // DefineHotspot
	};
	for (int k = 4; k <= 7; k++)
		c.wb(gameObject(c, k), obj::LAYER, lampsOn ? 3 : 0xFF);
	define(0x107B, 0x1B, Args().w(1).w(0).w(0).w(0).w(0).w(0).w(0).w(0).w(0).w(0), lampsOn ? 0 : 1); // "Sicherheitsschloß"
	define(0x108D, 0x1D, Args().w(1).w(0).w(4).w(0).w(6).w(1).w(0).w(0).w(0).w(0), lampsOn ? 1 : 0); // "Masterkey"
}

// procedure HeroUseAnimLoadSprites(scale, facing: Byte; var dx, dy:
// ShortInt)   (22:7A51)
// The sprites of the hero's use animation (g_useAnimKind) for his scale
// (1/2 near, 3/4 middle, 6/7 far) and facing (0x11..0x88) into the next
// object (g_numObjects), with the offset to the hero's position. Some
// sets exist with the breathing mask; nothing is loaded for a combination
// without sprites.
void HeroUseAnimLoadSprites(Ctx &c) {
	uint8_t scale = c.argB(16), facing = c.argB(14), kind = c.g8(g_useAnimKind);
	bool mask = c.g8(g_flags + flag::WEARING_BREATHING_MASK);
	Ptr o = gameObject(c, c.g8(g_numObjects));
	auto load = [&](uint32_t sprites, uint32_t sprites2, int8_t dx, int8_t dy) {
		spriteSetLoad(c, o, sprites, 0);
		if (sprites2)
			spriteSetLoad(c, o, sprites2, 1);
		c.wb(P(c.argW(12), c.argW(10)), 0, (uint8_t)dx);
		c.wb(P(c.argW(8), c.argW(6)), 0, (uint8_t)dy);
	};
	auto file7 = [](uint32_t off) { return resource(7, off); };
	bool kneel = kind == 0xD || kind == 0xF; // the mask on or off
	if (scale == 1 || scale == 2) {
		switch (facing) {
		case 0x11:
			if (kind != 8)
				load(file7(1001664), file7(975093), -15, -2);
			else
				load(file7(639446), 0, 0, 0);
			break;
		case 0x22:
			if (kneel)
				load(resource(1, 1275844), 0, 0, 0);
			break;
		case 0x44:
			load(file7(mask ? 1203653 : 1038603), 0, -4, 0);
			break;
		case 0x55:
			if (kind == 8)
				load(file7(650896), 0, 0, 0);
			else if (mask)
				load(file7(1146113), file7(1134625), -10, -2);
			else
				load(file7(998041), file7(986567), -10, -2);
			break;
		case 0x66:
			load(file7(mask ? 1149742 : 1005287), 0, 6, -3);
			break;
		case 0x77:
			load(file7(1055270), 0, 4, -2);
			break;
		case 0x88:
			if (mask)
				load(file7(1166418), 0, -1, -3);
			else if (kind != 8)
				load(file7(1021945), 0, -1, -3);
			else
				load(file7(662346), 0, -1, 0);
			break;
		}
	} else if (scale == 3 || scale == 4) {
		switch (facing) {
		case 0x11:
			load(file7(1112480), 0, -6, 0x1D);
			break;
		case 0x22:
			if (kneel)
				load(resource(1, 1293632), 0, 0, 0);
			break;
		case 0x44:
			load(file7(mask ? 1220320 : 1092971), 0, 0xA, 0x1E);
			break;
		case 0x55:
			load(file7(1103141), 0, 0, 0x1D);
			break;
		case 0x66:
			load(file7(mask ? 1183095 : 1072421), 0, 0xB, 0x1C);
			break;
		case 0x77:
			load(file7(1121819), 0, 0xA, 0x1C);
			break;
		case 0x88:
			load(file7(mask ? 1193371 : 1082694), 0, 6, 0x1C);
			break;
		}
	} else if (scale == 6 || scale == 7) {
		if (facing == 0x77)
			load(file7(1132393), 0, 0x15, 0x58);
		else if (facing == 0x11)
			load(resource(1, c.g8(g_room) != room::R05_CAVE_OVERVIEW ? 1391040 : 1305079), 0, 0, 0);
	}
}

// procedure SetTalkTarget(x, y: Integer; l1..l5: String; start, end:
// Integer; color: Byte)   (22:31DB)
// A subtitle (up to five lines, each cut to 70 characters) at (x, y) for
// the frames start..end of the next sequence.
void SetTalkTarget(Ctx &c) {
	uint16_t bp = c.frame(0x168).off;
	for (int k = 0; k < 5; k++) { // the value parameters, copied into the frame
		Ptr src = P(c.argW(30 - 4 * k), c.argW(28 - 4 * k)), dst = c.ss((uint16_t)(bp - 0x48 * (k + 1)));
		uint8_t n = c.rb(src);
		if (n >= 0x46)
			n = 0x46;
		c.wb(dst, 0, n);
		for (int i = 1; i <= n; i++)
			c.wb(dst, i, c.rb(src, i));
	}
	c.s8(g_subtitlePending, 1);
	c.s16(g_subtitleX, c.argW(34));
	c.s16(g_subtitleY, c.argW(32));
	for (int k = 0; k < 5; k++)
		c.callFar(25, 0x0DCF, Args().p(c.ss((uint16_t)(bp - 0x48 * (k + 1)))).p(c.ds((uint16_t)(g_subtitleLines + 0x48 * k)))
		                          .w(0x46)); // SYS_StrStore
	c.s16(g_subtitleStart, c.argW(10));
	c.s16(g_subtitleEnd, c.argW(8));
	c.s8(g_subtitleColor, c.argB(6));
	c.cpu.set16(R_AX, (uint16_t)((c.argW(8) & 0xFF00) | c.argB(6)));
	c.cpu.loadSeg(S_ES, c.cpu.s[S_SS].sel);
}

// ---- RunSequence: the animation set up by SeqSetup1/2 (file animations
// played over the room), and what the game does before and after some of
// them

bool seqAnim(Ctx &c, uint32_t res) { return c.g32(g_seqAnimRes) == res; }
bool seqAnim2(Ctx &c, uint32_t res) { return c.g32(g_seqAnimRes2) == res; }

// the big animations: with little memory the hero's sprites are freed
// while they play
bool seqNeedsMemory(Ctx &c) {
	static const uint32_t anims[] = {
	    resource(6, 5135417), resource(6, 4053977), resource(6, 7923879),  resource(6, 9140314),
	    resource(9, 2139560), resource(6, 2269387), resource(11, 3157746), resource(6, 1195806),
	    resource(9, 3455857), resource(9, 4440287),
	};
	for (uint32_t a : anims)
		if (seqAnim(c, a))
			return true;
	return false;
}

// room 0x28 (the dragon cave): the hero is drawn shaded during most
// sequences (not the four of the dragon itself)
bool seqDragonCaveShade(Ctx &c) {
	return c.g8(g_room) == room::R28_DRAGON_CAVE && !seqAnim(c, resource(6, 5614636)) &&
	       !seqAnim(c, resource(6, 9849577)) && !seqAnim(c, resource(9, 2438033)) && !seqAnim(c, resource(9, 2460662));
}
void seqUnshadeHero(Ctx &c) {
	c.s8(g_drawMode, 3);
	c.callFar(24, 0x2639, Args().p(c.ds(g_hero)));    // RestoreObjectBackground
	c.callFar(5, 0x36A9, Args().p(c.ds(g_palette)));  // SetDacPalette
	c.callFar(24, 0x1451, Args().p(c.ds(g_hero)));    // DrawObjectShaded
	c.callFar(24, 0x041E, Args().p(c.ds(g_hero)));    // PresentObjectRect
}

void placeObject(Ctx &c, call::Point at, uint16_t depth, uint32_t sprites, uint16_t hotspot) {
	c.callFar(22, 0x032E, Args().w(at.x).w(at.y).w(depth).d(sprites).w(hotspot)); // PlaceObject
}

// the hero walks to g_seqHeroWalkX/Y first (other objects animated with
// g_seqAnimateWalk) and then faces g_seqHeroWalkFrame
void seqHeroWalk(Ctx &c) {
	uint16_t mx = c.g16(g_mouseX), my = c.g16(g_mouseY);
	c.s16(g_mouseX, (uint16_t)(c.g16(g_seqHeroWalkX) - c.g8(g_cursorHotX)));
	c.s16(g_mouseY, (uint16_t)(c.g16(g_seqHeroWalkY) - c.g8(g_cursorHotY)));
	c.s8(g_hotspot, 0);
	c.s8(g_mouseButton, 1);
	c.callFar(22, 0x1FCE); // WalkTo
	c.s16(g_mouseX, mx);
	c.s16(g_mouseY, my);
	c.callFar(5, 0x2DB6); // CursorHide
	c.callFar(5, 0x2CD6); // CursorBankOffset
	do {
		if (c.g8(g_seqAnimateWalk))
			c.callFar(22, 0x33DA); // AnimateObjects
		c.callFar(24, 0x354D);     // RestoreObjects
		c.callFar(22, 0x28BB);     // HeroWalkUpdate
		if (!c.g8(g_heroWalking)) {
			uint8_t f = c.g8(g_seqHeroWalkFrame);
			c.s8(g_heroFrame, f);
			c.s8(g_arriveFrame, f);
			c.s8(g_heroFacing, f);
		}
		c.callFar(24, 0x2832); // SaveUnderObjects
		c.callFar(24, 0x28B0); // DrawObjects
		c.callFar(24, 0x2871); // RestoreCursorArea
		c.s16(g_frameCounter, (uint16_t)(c.g16(g_frameCounter) + 1));
		if (c.g16(g_frameCounter) == 0xFF9A)
			c.s16(g_frameCounter, 2);
		frameWait(c);
	} while (c.g8(g_heroWalking));
	c.s8(g_seqHeroWalk, 0);
}

// SeqAfterStates: up to three objects shown in their frame (0: hidden) for
// one frame before the sequence, then hidden while it plays
void seqAfterStatesShow(Ctx &c) {
	const uint16_t objs[] = {g_seqAfterObj1, g_seqAfterObj2, g_seqAfterObj3};
	const uint16_t frames[] = {g_seqAfterFrame1, g_seqAfterFrame2, g_seqAfterFrame3};
	for (int k = 0; k < 3; k++) {
		if (!c.g8(objs[k]))
			continue;
		Ptr o = gameObject(c, c.g8(objs[k]));
		if (!c.g8(frames[k])) {
			c.wb(o, obj::LAYER, 0xFF);
		} else {
			c.wb(o, obj::FRAME, c.g8(frames[k]));
			c.wb(o, obj::CHANGED, 1);
		}
	}
	c.callFar(24, 0x384E); // RenderFrame
	for (uint16_t a : objs)
		if (c.g8(a))
			c.wb(gameObject(c, c.g8(a)), obj::LAYER, 0xFF);
}

// One animation (slot 1 or 2) frame by frame until it ends: every
// g_seqFrameDivisor-th frame the sound cues and the next frame (at x, y
// with AnimPlayFrames, else decoded in place). The first animation also
// shows the subtitle (SetTalkTarget) and waits for every frame; the second
// waits only after its frames.
void seqPlay(Ctx &c, Regs &r, int slot, uint16_t x, uint16_t y) {
	c.s8(g_sequenceActive, 0);
	do {
		c.s8(g_hero + obj::CHANGED, 0);
		if (c.g8(g_seqAnimateObjects)) {
			c.callFar(22, 0x33DA); // AnimateObjects
			c.callFar(24, 0x354D); // RestoreObjects
			c.callFar(24, 0x2832); // SaveUnderObjects
			c.callFar(24, 0x28B0); // DrawObjects
			c.callFar(24, 0x2871); // RestoreCursorArea
		}
		c.s16(g_frameCounter, (uint16_t)(c.g16(g_frameCounter) + 1));
		if (c.g16(g_frameCounter) == 0xFF9A)
			c.s16(g_frameCounter, 2);
		if (c.g16(g_frameCounter) % c.g8(g_seqFrameDivisor) == 0) {
			if (c.g8(g_numSoundCues) > 0)
				useAnimSounds(c, r);
			uint8_t delay = c.g8(g_seqFrameDelay), done;
			if (x || y)
				done = (uint8_t)c.callFar(4, 0x3001, Args().w((uint16_t)slot).w(1).w(delay).w(x).w(y)); // AnimPlayFrames
			else
				done = (uint8_t)c.callFar(4, 0x2C36, Args().w((uint16_t)slot).w(1).w(delay)); // AnimDecodeFrame
			c.s8(g_sequenceActive, done);
			if (slot == 1 && c.g8(g_subtitlePending)) {
				if (c.g16(g_frameCount) == c.g16(g_subtitleStart)) {
					c.callFar(22, 0x7FDE); // SequenceShowSubtitle
					c.s16(g_subtitleStart, 0);
				}
				if (c.g16(g_frameCount) == c.g16(g_subtitleEnd)) {
					c.s8(g_subtitleEnded, 1);
					if (c.g8(g_sayTextShown)) {
						c.callFar(24, 0x5351); // RemoveSayText
						c.callFar(5, 0x2DB6);  // CursorHide
					}
					c.s8(g_subtitlePending, 0);
				}
			}
			if (slot == 2 && !c.g8(g_seqFrameDelay))
				frameWait(c);
		}
		if (slot == 1 && !c.g8(g_seqFrameDelay))
			frameWait(c);
	} while (!c.g8(g_sequenceActive));
}

void seqFreeAnims(Ctx &c, bool both) {
	c.callFar(4, 0x379B, Args().w(1).d(c.g32(g_seqAnimRes))); // AnimFree
	if (both)
		c.callFar(4, 0x379B, Args().w(2).d(c.g32(g_seqAnimRes2))); // AnimFree
	if (c.g8(g_lowMemory) && seqNeedsMemory(c))
		c.callFar(22, 0x9B80, Args().w(c.g8(g_flags + flag::WEARING_BREATHING_MASK))); // LoadMainHeroSprites
}

// after particular sequences: objects shown, hidden or set up again
void afterSequence(Ctx &c) {
	auto hideObj = [&](int k) { // object k's area restored on the screen, hidden
		c.callFar(24, 0x2639, Args().p(gameObject(c, k))); // RestoreObjectBackground
		c.callFar(24, 0x041E, Args().p(gameObject(c, k))); // PresentObjectRect
		c.wb(gameObject(c, k), obj::LAYER, 0xFF);
		c.wb(gameObject(c, k), obj::CHANGED, 0);
	};
	auto loopObj = [&](int k, call::Point at, uint16_t frames, uint16_t period) { // the hero behind, k looping
		c.s8(g_hero + obj::LAYER, 1);
		c.s8(g_hero + obj::CHANGED, 1);
		objectInit(c, gameObject(c, k), at, 0, 1, 9, 4, 0, 0);
		c.callFar(24, 0x4D3D, Args().p(gameObject(c, k)).w(frames).w(period)); // ObjectSetLoopAnim
		c.wb(gameObject(c, k), obj::LAYER, 3);
	};
	auto screenHotspot = [&](uint16_t enabled) { // the whole screen as hotspot 0x14
		defineHotspot(c, {}, P(c.m.segSel[22], 0x8172), 0x14, 2, {0, 0, 0x27F, 0x18F}, enabled, {0x237, 0xE1}, 0xFF88); // " "
	};
	if (seqAnim(c, resource(9, 1697522)))
		c.wb(gameObject(c, 9), obj::LAYER, 3);
	if (seqAnim(c, resource(9, 2019083)))
		c.wb(gameObject(c, 8), obj::LAYER, 3);
	if (seqAnim(c, resource(9, 5805540)) || seqAnim(c, resource(11, 1704348)))
		c.wb(gameObject(c, 4), obj::LAYER, 3);
	if (seqAnim(c, resource(9, 4996402))) {
		c.callFar(24, 0x3DAB, Args().p(c.ds(g_hero)).w(0xDB).w(0x119)); // ObjectSetPos
		hideObj(4);
	}
	if (seqAnim(c, resource(9, 5047524)))
		loopObj(4, {0xE4, 0x13B}, 0xC, 3);
	if (seqAnim(c, resource(9, 3910325)) || seqAnim(c, resource(9, 4238561)))
		loopObj(4, {0xE4, 0x13B}, 0xC, 3);
	if (seqAnim(c, resource(9, 4086035))) {
		c.callFar(24, 0x3DAB, Args().p(c.ds(g_hero)).w(0x1B9).w(0x16E)); // ObjectSetPos
		c.callFar(22, 0x5638, Args().w(0x16E));                         // HeroScaleByY
		hideObj(4);
	}
	if (seqAnim(c, resource(6, 4541150)) || seqAnim(c, resource(6, 4766896)))
		hideObj(5);
	if (seqAnim(c, resource(9, 4349364))) {
		c.s8(g_hero + obj::LAYER, 1);
		c.s8(g_hero + obj::CHANGED, 1);
		screenHotspot(1);
	}
	if (seqAnim(c, resource(9, 9192531)) || seqAnim(c, resource(11, 3328))) {
		c.s8(g_hero + obj::LAYER, 3);
		c.s8(g_hero + obj::CHANGED, 1);
		c.s8(g_flags + flag::ROOM2F_REBEL_TALK_SEQ_PLAYED, 0);
		screenHotspot(0);
	}
	if (seqAnim(c, resource(6, 4463807)))
		loopObj(5, {0x102, 0x10A}, 4, 4);
	if (seqAnim(c, resource(6, 36276)))
		placeObject(c, {0xCA, 0x94}, 9, resource(1, 349372), 0x1A);
	if (seqAnim(c, resource(6, 5726658)))
		placeObject(c, {0x160, 0}, 9, resource(1, 1572566), 0);
	if (seqAnim2(c, resource(11, 1032112)))
		placeAnim(c, {0x152, 0x7E}, 9, resource(1, 3270935), 0);
	if (c.g8(g_seqPlaceAnimObj)) {
		placeAnim(c, {0x12C, 0x5B}, 9, c.g32(g_animObjectRes), 0);
		c.s8(g_seqPlaceAnimObj, 0);
	}
	if (seqAnim(c, resource(11, 220157)))
		placeAnim(c, {0xC5, 0x2A}, 9, resource(1, 3208450), 0);
}

// procedure RunSequence   (22:8174)
// Plays the sequence prepared by SeqSetup1/2: status line, labels and
// speech cleared, the "after" states shown, the hero walked into place,
// then the animation (and a second one) over the room with the hero
// hidden. Afterwards the hero shown or placed, objects per animation set
// up, the sequence's object drawn into the background, the item exchanged.
void RunSequence(Ctx &c) {
	Regs r = c.entryRegs();
	const uint32_t r2LampLit = resource(9, 4219934); // object 4 shown while the label is cleared
	c.callFar(22, 0x3068); // ClearStatusLine
	if (c.g8(g_hotspotNameShown)) {
		c.s8(g_hotspotNameShown, 0);
		c.s8(g_freePending, 1);
		c.s8(g_labelObj + obj::LAYER, 1);
		c.s8(g_labelObj + obj::CHANGED, 1);
		if (seqAnim(c, r2LampLit))
			c.wb(gameObject(c, 4), obj::LAYER, 3);
		c.callFar(24, 0x384E); // RenderFrame
		if (seqAnim(c, r2LampLit))
			c.wb(gameObject(c, 4), obj::LAYER, 0xFF);
		c.s8(g_labelObj + obj::LAYER, 0xFF);
	}
	if (c.g8(g_barOpen))
		c.callFar(22, 0x2CA6); // HideHotspotName
	if (c.g8(g_sayTextShown))
		c.callFar(24, 0x5351); // RemoveSayText
	if (c.g8(g_seqHideAfter)) {
		c.callFar(22, 0x9926, Args().w(c.g8(g_seqAfterObj1))); // RunFrame
		c.wb(gameObject(c, c.g8(g_seqAfterObj1)), obj::LAYER, 0xFF);
	}
	if (c.g8(g_seqAfterPending))
		seqAfterStatesShow(c);
	c.callFar(5, 0x2DB6); // CursorHide
	c.callFar(5, 0x2CD6); // CursorBankOffset
	if (c.g8(g_seqHeroWalk))
		seqHeroWalk(c);
	c.s16(g_frameCount, 0);
	c.s8(g_hero + obj::LAYER, 0xFF);
	const uint32_t mineCart = resource(6, 7821512); // the dialogue partner stays visible
	if (c.g8(g_dialogRunning) && !seqAnim2(c, mineCart))
		c.wb(gameObject(c, c.g8(g_dialogNpcObj)), obj::LAYER, 0xFF);
	if (!c.g8(g_seqFrameDivisor))
		c.s8(g_seqFrameDivisor, 1);
	if (c.g8(g_subtitlePending))
		c.s8(g_subtitleEnded, 0);
	if (seqDragonCaveShade(c)) {
		for (int k = 0; k < 64; k++) { // the shadow colours into the fade palette
			uint8_t col = c.g8((uint16_t)(g_shadow + k));
			for (int j = 0; j < 3; j++)
				c.s8((uint16_t)(g_fadePal + k * 3 + j), c.g8((uint16_t)(g_palette + col * 3 + j)));
		}
		c.s8(g_drawMode, 0);
		c.callFar(24, 0x2639, Args().p(c.ds(g_hero)));   // RestoreObjectBackground
		c.callFar(24, 0x17EA, Args().p(c.ds(g_hero)));   // DrawObject
		c.callFar(5, 0x36A9, Args().p(c.ds(g_fadePal))); // SetDacPalette
		c.callFar(24, 0x041E, Args().p(c.ds(g_hero)));   // PresentObjectRect
		if (seqAnim(c, resource(6, 6163481)))
			placeObject(c, {0x149, 0x122}, 9, resource(1, 1783248), 0);
		if (seqAnim(c, resource(6, 7886425)))
			placeObject(c, {0x149, 0x122}, 9, resource(1, 1783459), 0);
	}
	if (c.g8(g_lowMemory) && seqNeedsMemory(c))
		c.callFar(24, 0x3D65, Args().p(c.ds(g_heroSprites)).w(0xFF88)); // SpriteSetFree
	bool two = c.g32(g_seqAnimRes2) != 0;
	c.callFar(4, 0x2765, Args().w(1).d(c.g32(g_seqAnimRes))); // AnimLoad
	if (two)
		c.callFar(4, 0x2765, Args().w(2).d(c.g32(g_seqAnimRes2))); // AnimLoad
	seqPlay(c, r, 1, c.g16(g_seqAnimX), c.g16(g_seqAnimY));
	if (seqDragonCaveShade(c))
		seqUnshadeHero(c);
	if (two) {
		seqPlay(c, r, 2, c.g16(g_seqAnimX2), c.g16(g_seqAnimY2));
		seqFreeAnims(c, true);
		if (c.g8(g_room) == room::R28_DRAGON_CAVE)
			seqUnshadeHero(c);
		if (seqAnim2(c, mineCart)) {
			placeAnim(c, {0x1D0, 0xA3}, 9, resource(1, 1783726), 0);
			placeAnim(c, {0x1ED, 0x118}, 9, resource(1, 1831600), 0);
		}
		if (seqAnim2(c, resource(6, 4109555))) {
			placeAnim(c, {0x144, 0x104}, 9, resource(1, 1495697), 0);
			objectInit(c, gameObject(c, 4), {0x158, 0x105}, 0, 1, 9, 4, 1, 1);
			c.callFar(24, 0x4D3D, Args().p(gameObject(c, 4)).w(1).w(0xFFFF)); // ObjectSetLoopAnim
		}
		if (seqAnim2(c, resource(11, 2663586)))
			placeAnim(c, {0x13E, 0x133}, 9, resource(1, 3325295), 0);
	} else {
		seqFreeAnims(c, false);
	}
	if (seqAnim(c, resource(6, 3235761))) { // the dialogue partner gets other sprites
		Ptr npc = gameObject(c, c.g8(g_dialogNpcObj));
		c.callFar(24, 0x3D65, Args().p(npc).w(c.rb(npc, obj::NUM_FRAMES))); // SpriteSetFree
		spriteSetLoad(c, npc, resource(2, 482787), 0);
		objectInit(c, npc, {0x128, 0x155}, 0x1451F, 1, c.g8(g_heroDepth), 4, 1, 0);
		c.s8(g_dialogNpcFrames, 1);
		c.callFar(24, 0x4D6B, Args().p(npc).w(c.g8(g_dialogNpcFrames)).w(2)); // ObjectSetAnimMode8
		c.wb(npc, obj::RUNNING, 0);
		c.wb(npc, obj::LAYER, 3);
	}
	// the hero visible again (not in the rooms where the sequence leaves
	// him elsewhere; in the mountain lake from chapter 1 on hidden)
	if (c.g8(g_dialogRunning) && !seqAnim2(c, mineCart)) {
		c.wb(gameObject(c, c.g8(g_dialogNpcObj)), obj::LAYER, 3);
	} else {
		uint8_t room = c.g8(g_room);
		bool keep = room >= 8 && (room <= 0xA || room == 0x10 || room == 0x15 || room == 0x17 || room == 0x21 ||
		                          room == 0x2F || room == 0x37 || room == 0x3E);
		if (!keep) {
			bool hide = c.g8(g_chapter) && room == room::R1B_MOUNTAIN_LAKE;
			c.s8(g_hero + obj::LAYER, hide ? 0xFF : 3);
			c.s8(g_hero + obj::CHANGED, hide ? 0 : 1);
		}
	}
	if (c.g8(g_seqHideAfter)) {
		c.s8(g_seqHideAfter, 0);
		c.wb(gameObject(c, c.g8(g_seqAfterObj1)), obj::LAYER, 3);
	}
	if (c.g8(g_seqAfterPending)) {
		c.s8(g_seqAfterPending, 0);
		for (uint16_t a : {g_seqAfterObj1, g_seqAfterObj2, g_seqAfterObj3})
			if (c.g8(a))
				c.wb(gameObject(c, c.g8(a)), obj::LAYER, 3);
	}
	c.s8(g_sequenceActive, 0);
	if (c.g8(g_leaveRoom))
		c.s8(g_hero + obj::LAYER, 1);
	afterSequence(c);
	if (c.g32(g_seqSpriteRes)) { // the sequence's object, drawn into the background
		c.s8(g_numObjects, (uint8_t)(c.g8(g_numObjects) + 1));
		Ptr o = gameObject(c, c.g8(g_numObjects));
		c.callFar(24, 0x401D, Args().p(o).d(c.g32(g_seqSpriteRes)).w(0)); // SpriteSetLoad
		objectInit(c, o, {c.g16(g_seqObjX), c.g16(g_seqObjY)}, 0, 1, c.g8(g_seqObjDepth), 1, 0, 0);
		c.ww(o, 6, c.rw(o, 4));
		c.callFar(24, 0x1A46, Args().p(o)); // DrawObjectToBackground
		c.wb(o, obj::CHANGED, 1);
	}
	if (c.g8(g_seqHeroPlace)) { // the hero placed (SeqHeroExit)
		if (seqAnim(c, resource(6, 36276)))
			c.callFar(5, 0x20CE, Args().d(resource(14, 486833))); // LoadMask
		uint8_t f = c.g8(g_seqHeroPlaceFrame);
		c.s8(g_heroFrame, f);
		c.s8(g_arriveFrame, f);
		c.s8(g_heroFacing, f);
		c.s16(g_heroX, c.g16(g_seqHeroPlaceX));
		c.s16(g_heroY, c.g16(g_seqHeroPlaceY));
		c.callFar(24, 0x3DAB, Args().p(c.ds(g_hero)).w(c.g16(g_heroX)).w(c.g16(g_heroY))); // ObjectSetPos
		c.s8(g_seqHeroPlace, 0);
		c.s8(g_hero + obj::CHANGED, 1);
	}
	if (seqAnim(c, resource(9, 1611566))) {
		c.callFar(24, 0x17EA, Args().p(gameObject(c, 5))); // DrawObject
		c.callFar(24, 0x1A46, Args().p(gameObject(c, 5))); // DrawObjectToBackground
		c.wb(gameObject(c, 5), obj::LAYER, 0xFF);
		c.wb(gameObject(c, 4), obj::CHANGED, 1);
	}
	if (c.g8(g_seqRenderAtEnd))
		c.callFar(24, 0x384E); // RenderFrame
	if (seqAnim(c, resource(6, 5131135)))
		c.wb(gameObject(c, 6), obj::LAYER, 3);
	uint16_t ax = 0;
	if (c.g32(g_seqSpriteRes)) {
		ax = (uint16_t)c.callFar(24, 0x3D65, Args().p(gameObject(c, c.g8(g_numObjects))).w(1)); // SpriteSetFree
		c.s8(g_numObjects, (uint8_t)(c.g8(g_numObjects) - 1));
	}
	if (!c.g8(g_leaveRoom) && !c.g8(g_flags + flag::GAME_OVER) && !c.g8(g_seqNoCursor))
		c.callFar(5, 0x2D83); // CursorShow
	if (c.g8(g_seqGiveItem)) {
		useAnimItems(c, ax);
	}
	c.s8(g_numSoundCues, 0);
}

// procedure SceneLampsKey   (4:1162)
// The hero's use animation (alone). At its 6th sequence step the
// sequence's object is drawn into the background and the item exchanged;
// some animations by name: "R1LampenAus"/"R1LampenAn" (room 1's lamps and
// lock), afterwards "MaskeAb"/"MaskeAuf" (the breathing mask) and
// "Essenbringen" (the guard brings the food bowl, room 0x0C).
void SceneLampsKey(Ctx &c) {
	Regs r = c.entryRegs();
	uint16_t bp = c.frame(0x380).off;
	uint8_t anim = useAnimStart(c, bp, true, c.g8(g_room) == room::R05_CAVE_OVERVIEW);
	Ptr a = gameObject(c, anim);
	bool stepDone = false;
	c.s16(g_frameCount, 0);
	do {
		useAnimFrame(c, r);
		if (c.g8(g_numSoundCues) > 0)
			useAnimSounds(c, r);
		if (!stepDone && c.rb(a, obj::SEQ_POS) == 6) {
			stepDone = true;
			if (c.g8(g_room) == room::R05_CAVE_OVERVIEW)
				c.callFar(22, 0x3068); // ClearStatusLine
			bool sprite = c.g32(g_seqSpriteRes) != 0;
			if (sprite) { // the sequence's object, drawn into the background
				c.s8(g_numObjects, (uint8_t)(c.g8(g_numObjects) + 1));
				Ptr o = gameObject(c, c.g8(g_numObjects));
				c.callFar(24, 0x401D, Args().p(o).d(c.g32(g_seqSpriteRes)).w(0)); // SpriteSetLoad
				objectInit(c, o, {c.g16(g_seqObjX), c.g16(g_seqObjY)}, 0, 1, c.g8(g_seqObjDepth), 1, 0, 0);
				c.ww(o, 6, c.rw(o, 4));
				c.callFar(24, 0x1A46, Args().p(o)); // DrawObjectToBackground
				c.wb(o, obj::CHANGED, 1);
			}
			if (heroAnimIs(c, 0x1064)) // "R1LampenAus"
				for (int k = 4; k <= 6; k++)
					c.wb(gameObject(c, k), obj::FRAME, 1);
			c.callFar(24, 0x384E); // RenderFrame
			bool on = heroAnimIs(c, 0x1070); // "R1LampenAn"
			reloadRegs(c, r, {R_AX, R_CX});
			if (on)
				room1LockHotspots(c, r, true);
			bool off = heroAnimIs(c, 0x1064); // "R1LampenAus"
			reloadRegs(c, r, {R_AX, R_CX});
			if (off)
				room1LockHotspots(c, r, false);
			r.ax = 0;
			if (sprite) {
				r.ax = (uint16_t)c.callFar(24, 0x3D65, Args().p(gameObject(c, c.g8(g_numObjects))).w(1)); // SpriteSetFree
				c.s8(g_numObjects, (uint8_t)(c.g8(g_numObjects) - 1));
			}
			useAnimItems(c, r.ax);
		}
		useAnimEndFrame(c);
	} while (c.rb(a, obj::RUNNING));
	uint8_t kind = c.g8(g_useAnimKind);
	c.callFar(24, 0x3D65, Args().p(a).w(kind == 8 ? 3 : kind == 0xE ? 2 : 4)); // SpriteSetFree
	c.s8(g_numObjects, (uint8_t)(c.g8(g_numObjects) - 1));
	if (heroAnimIs(c, 0x1097)) // "MaskeAb"
		heroMaskChange(c, r, bp, 0, 0x109F); // "Aaaah. Endlich wieder Frischluft...!"
	c.s8(g_hero + obj::LAYER, 3);
	c.callFar(24, 0x384E); // RenderFrame
	c.s8(g_useAnimPending, 0);
	c.s8(g_numSoundCues, 0);
	if (heroAnimIs(c, 0x10C5)) { // "Essenbringen": the guard with the bowl
		seqSetup1(c, {0x107, 0x8A}, resource(6, 250555), 6, 0, 1, {0x15A, 0x121}, 9, resource(1, 169894), 0, 0, 0, 1);
		reloadRegs(c, r, {R_AX, R_CX});
		c.callRegs(22, 0x31DB, true, r,
		           Args().w(0x18F).w(0x78).p(P(c.m.segSel[4], 0x10D2)).p(P(c.m.segSel[4], 0x10DF)).p(P(c.m.segSel[4], 0x1105))
		               .p(P(c.m.segSel[4], 0x10C4)).p(P(c.m.segSel[4], 0x10C4)).w(0x2E).w(0x6B).w(0x1E)); // SetTalkTarget "Na Kumpel ! .."
		setSoundCue(c, 1, 3, 0x73, 0, 0);
		setSoundCue(c, 2, 2, 4, 0, 0);
		setSoundCue(c, 3, 8, 0x26, 0, 0);
		reloadRegs(c, r, {R_AX, R_CX});
		c.callRegs(22, 0x0A4F, true, r,
		           Args().w(1).w(0).w(4).w(0).w(0).w(0).w(0).w(0).w(0).w(0).p(P(c.m.segSel[4], 0x111D)).w(0x19).w(1)
		               .w(0x15A).w(0x121).w(0x16E).w(0x130).w(1).w(0x14A).w(0x131).w(0x11)); // DefineHotspot "Blechnapf"
		c.s8(g_flags + flag::ROOM0C_FOOD_BOWL_DELIVERED, 1);
	}
	bool maskOn = heroAnimIs(c, 0x1127); // "MaskeAuf"
	reloadRegs(c, r, {R_AX, R_CX});
	if (maskOn)
		heroMaskChange(c, r, bp, 1, 0x1130); // "Die Athmosphäre da draußen ist dünn und ungesund."
	c.cpu.set16(R_AX, r.ax);
	c.cpu.set16(R_CX, r.cx);
	c.cpu.loadSeg(S_ES, r.es);
}

// procedure SceneSpecial2   (4:1A2A)
// The hero's use animation together with the sequence's object (two
// sprite sets possible, animated once or in a mode, started after
// g_useAnimDelay frames), until both stopped; the object then stays in the
// background, the item is exchanged.
void SceneSpecial2(Ctx &c) {
	Regs r = c.entryRegs();
	uint16_t bp = c.frame(0xA).off;
	uint8_t anim = useAnimStart(c, bp, false, false);
	c.s8(g_numObjects, (uint8_t)(c.g8(g_numObjects) + 1));
	Ptr o = gameObject(c, c.g8(g_numObjects));
	c.callFar(24, 0x401D, Args().p(o).d(c.g32(g_seqSpriteRes)).w(0)); // SpriteSetLoad
	uint8_t n1 = c.rb(o, obj::NUM_FRAMES);
	if (c.g32(g_seqSpriteRes2)) {
		c.callFar(24, 0x401D, Args().p(o).d(c.g32(g_seqSpriteRes2)).w(c.rb(o, obj::NUM_FRAMES))); // SpriteSetLoad
		c.wb(o, obj::NUM_FRAMES, (uint8_t)(c.rb(o, obj::NUM_FRAMES) + n1));
	}
	objectInit(c, o, {c.g16(g_seqObjX), c.g16(g_seqObjY)}, 0, 1, c.g8(g_seqObjDepth), 1, 0, 0);
	c.ww(o, 6, c.rw(o, 4));
	c.wb(o, obj::CHANGED, 1);
	if (c.g8(g_useAnimOnce) != 1)
		c.callFar(24, 0x4DCD, Args().p(o).w(c.rb(o, obj::NUM_FRAMES)).w(c.g8(g_useAnimMode))); // ObjectSetAnimModeA
	else
		c.callFar(24, 0x4D9F, Args().p(o).w(c.rb(o, obj::NUM_FRAMES)).w(c.g8(g_useAnimMode))); // ObjectSetAnimMode5
	if (c.g32(g_seqSpriteRes) == 0x00A19DEA)
		c.callFar(22, 0x3068); // ClearStatusLine
	c.s16(g_frameCount, 0);
	do {
		if (!c.g16(g_useAnimDelay))
			c.wb(o, obj::RUNNING, 1);
		c.s16(g_useAnimDelay, (uint16_t)(c.g16(g_useAnimDelay) - 1));
		if (c.g8(g_numSoundCues) > 0)
			useAnimSounds(c, r);
		useAnimFrame(c, r);
		useAnimEndFrame(c);
	} while (c.rb(gameObject(c, anim), obj::RUNNING) || c.rb(o, obj::RUNNING));
	c.callFar(24, 0x1A46, Args().p(o)); // DrawObjectToBackground
	uint16_t ax = (uint16_t)c.callFar(24, 0x3D65, Args().p(o).w(c.rb(o, obj::NUM_FRAMES))); // SpriteSetFree
	c.s8(g_numObjects, (uint8_t)(c.g8(g_numObjects) - 1));
	useAnimItems(c, ax);
	c.callFar(24, 0x3D65, Args().p(gameObject(c, anim)).w(4)); // SpriteSetFree
	c.s8(g_numObjects, (uint8_t)(c.g8(g_numObjects) - 1));
	c.s8(g_hero + obj::LAYER, 3);
	c.callFar(24, 0x384E); // RenderFrame
	reloadRegs(c, r, {R_AX, R_CX});
	c.s8(g_useAnimWithObj, 0);
	c.s8(g_numSoundCues, 0);
	c.cpu.set16(R_AX, r.ax);
	c.cpu.set16(R_CX, r.cx);
	c.cpu.loadSeg(S_ES, r.es);
}

// procedure SeqAfterHide(obj: Byte)   (22:02CA)
// After the next sequence object obj is hidden.
void SeqAfterHide(Ctx &c) {
	c.s8(g_seqHideAfter, 1);
	c.s8(g_seqAfterObj1, c.argB(6));
}

// procedure LoadMainHeroSprites(mask: Boolean)   (22:9B80)
// The hero's walking sprites into g_heroSprites, from HW.002: 8 directions
// of 17 frames (4 sets of 4, then 1), at frame dir * 17 + set * 4. With the
// breathing mask on (flag WEARING_BREATHING_MASK) the second series, which
// shares direction 7's first three sets with the first.
// (The frame numbers go out as a ShortInt: 0x83 and 0x87 are pushed as
// -125 and -121.)
void LoadMainHeroSprites(Ctx &c) {
	static const uint32_t normal[40] = {
	    0,      14480,  29516,  44471,  59819,  63438,  80437,  97025,  113767, 130653,
	    135256, 152911, 170585, 188337, 206211, 210879, 227878, 244466, 261208, 278094,
	    282697, 297177, 312213, 327168, 342516, 346135, 361945, 376720, 391981, 407475,
	    411988, 429721, 447596, 465369, 482787, 487512, 503322, 518097, 533358, 548852};
	static const uint32_t masked[40] = {
	    553365, 567869, 582929, 597908, 613280, 616905, 633901, 650489, 667231, 684117,
	    688720, 706375, 724049, 741801, 759675, 764331, 781327, 797915, 814657, 831543,
	    836146, 850650, 865710, 880689, 896061, 899686, 915524, 930327, 945616, 961138,
	    411988, 429721, 447596, 465369, 482787, 965658, 981496, 996299, 1011588, 1027110};
	const uint32_t *offs = c.argB(6) ? masked : normal;
	for (int i = 0; i < 40; i++) {
		int frame = i / 5 * 17 + i % 5 * 4;
		spriteSetLoad(c, c.ds(g_heroSprites), resource(2, offs[i]), (uint16_t)(int16_t)(int8_t)frame);
	}
}

// ---- the room loop

// one frame's end: EndFrame has shown it, then wait for the timer's frame
// flag (g_frameDone tells the timer interrupt that the frame is done)
void waitFrame(Ctx &c) {
	c.s8(g_frameDone, 1);
	while (!c.g8(g_frameFlag))
		c.poll();
	c.s8(g_frameDone, 0);
	c.s8(g_frameFlag, 0);
}

// objects 4..0x10 above y 50 (in the inventory bar's strip) hidden while a
// full-screen view (game menu, map) is open; their layers are kept in
// g_savedState
void hideTopObjects(Ctx &c, uint16_t bp, Regs &r) {
	Ptr k = c.ss((uint16_t)(bp - 1));
	c.wb(k, 0, 4);
	for (;;) {
		uint8_t n = c.rb(k);
		Ptr o = c.ds((uint16_t)(g_objects + n * obj::SIZE));
		r.dx = (uint16_t)((r.dx & 0xFF00) | c.rb(o, obj::LAYER));
		c.s8((uint16_t)(g_savedState + n), (uint8_t)r.dx);
		r.ax = n;
		r.di = (uint16_t)(n * obj::SIZE);
		if ((int16_t)c.rw(o, obj::Y) < 0x32)
			c.wb(o, obj::LAYER, 0xFF);
		if (n == 0x10)
			break;
		c.wb(k, 0, (uint8_t)(n + 1));
	}
}

// the crosshair as cursor, then the world map
void openMap(Ctx &c, Regs &r) {
	r.ax = c.g16(g_crosshairSprite);
	r.dx = c.g16(g_crosshairSprite + 2);
	c.s16(g_cursorSprite, r.ax);
	c.s16(g_cursorSprite + 2, r.dx);
	c.callRegs(5, 0x0C3C, true, r); // MapScreen
}

// ShowSayText(line1..line5) with the room loop's frame: the say text
// (g_sayActive) counts down and is removed
void showSayText(Ctx &c, uint16_t bp, Regs &r) {
	r.di = 0xF8AA;
	c.callRegs(4, 0x0002, true, r,
	           Args().p(c.ds(g_sayLine1)).p(c.ds(g_sayLine1 + 0x48)).p(c.ds(g_sayLine1 + 0x90)).p(c.ds(g_sayLine1 + 0xD8))
	               .p(c.ds(g_sayLine1 + 0x120)).w(bp));
}

// the hero's walk at the room's start (to the entry point, or g_autoWalk*),
// frame by frame until he stands
void entryWalk(Ctx &c, Regs &r, bool render) {
	reloadRegs(c, r, {R_DX, R_BX, R_CX, R_SI});
	do {
		c.callRegs(22, 0x33DA, true, r); // AnimateObjects
		if (render) {
			c.callFar(22, 0x28BB); // HeroWalkUpdate
			c.callFar(24, 0x384E); // RenderFrame
		} else {
			c.callFar(24, 0x354D); // RestoreObjects
			c.callFar(22, 0x28BB); // HeroWalkUpdate
			if (!c.g8(g_heroWalking)) {
				uint8_t dir = c.g8(g_walkTargetDir);
				c.s8(g_heroFrame, dir);
				c.s8(g_arriveFrame, dir);
				c.s8(g_heroFacing, dir);
			}
			c.callFar(24, 0x2832); // SaveUnderObjects
			c.callFar(24, 0x28B0); // DrawObjects
			c.callFar(24, 0x2871); // RestoreCursorArea
		}
		c.s16(g_frameCounter, (uint16_t)(c.g16(g_frameCounter) + 1));
		c.callFar(22, 0x339D); // EndFrame
		reloadRegs(c, r, {R_AX, R_DX, R_BX, R_CX, R_SI, R_DI});
		waitFrame(c);
	} while (c.g8(g_heroWalking));
}

// the left mouse button: walk, or pick the first / second object of a verb
// ("Benutze X mit Y": g_useState 1 waits for the second object)
void leftClick(Ctx &c, uint16_t bp, Regs &r) {
	uint8_t h = c.g8(g_hotspot);
	bool slot = h >= 2 && h <= 0xD; // an inventory slot
	if (c.g8(g_useState) != 1) {
		if (h > LAST_SLOT_HOTSPOT || !h)
			c.callFar(22, 0x1FCE); // WalkTo
		h = c.g8(g_hotspot);
		if (h > LAST_SLOT_HOTSPOT) {
			c.s8(g_actionPending, 1);
			c.s16(g_verb, verb::WALK);
			c.s16(g_object1, h);
		} else {
			if (h && !c.g8(g_useState))
				c.callFar(22, 0x3068); // ClearStatusLine
			if (!c.g8(g_useState) || !c.g8(g_hotspot)) {
				c.s8(g_actionPending, 0);
				c.s16(g_verb, 0);
				c.s16(g_object1, 0);
			}
		}
		return;
	}
	if (h <= LAST_SLOT_HOTSPOT && !slot)
		return;
	// the second object
	c.s16(g_object2, h);
	if (c.g16(g_verb) >= 0x64 && slot) { // an item with an item
		c.s16(g_verb, (uint16_t)(c.g16(g_verb) + 0x2710));
		c.s16(g_object2, c.g8((uint16_t)(c.g8(g_inventoryScroll) + h + g_inventory - 3)));
	}
	Ptr tmp = c.ss((uint16_t)(bp - 0x106));
	c.callFar(25, 0x0DB5, Args().p(tmp).p(c.ds(g_sentence))); // SYS_StrLoad
	c.callFar(25, 0x0E34, Args().p(tmp).p(c.ds((uint16_t)(h * hsinfo::SIZE + g_hotspotInfo + 0x10)))); // SYS_StrConcat
	c.callFar(25, 0x0DCF, Args().p(tmp).p(c.ds(g_statusLine)).w(0x46)); // SYS_StrStore
	reloadRegs(c, r, {R_AX, R_CX});
	c.callRegs(24, 0x44FD, true, r, Args().p(c.ds(g_statusLine)).w(0x3F)); // DrawStatusLine
	c.s8(g_useState, 2);
	c.s8(g_actionPending, 1);
	c.s8(g_selectedHotspot, c.g8(g_hotspot));
	c.callFar(22, 0x3BFC, Args().w(0).w(1)); // SetItemCursor
	c.s8(g_mouseButton, 1);
	if (c.g8(g_hotspot) > LAST_SLOT_HOTSPOT)
		c.callFar(22, 0x1FCE); // WalkTo
}

// a story event a dialogue left behind (flags it set while running)
void dialogAftermath(Ctx &c, Regs &r) {
	if (c.g8(g_flags + flag::MAOMI_FAREWELL_DONE)) {
		c.s8(g_flags + flag::MAOMI_FAREWELL_DONE, 0);
		startDialog(c, 0x1D, 2, 1, 0, 0, 0, 0);
		reloadRegs(c, r, {R_AX, R_DX, R_BX, R_CX, R_SI, R_DI});
	}
	if (c.g8(g_flags + flag::GUSMAR_APPEARED)) {
		c.s8(g_flags + flag::GUSMAR_APPEARED, 0);
		startDialog(c, 0x18, 3, 1, 0, 0, 0, 0);
		reloadRegs(c, r, {R_AX, R_DX, R_BX, R_CX, R_SI, R_DI});
	}
	if (c.g8(g_flags + flag::SEKAMIDOOR_PARTING_TALK_DONE)) {
		c.s8(g_flags + flag::SEKAMIDOOR_PARTING_TALK_DONE, 0);
		seqSetup1(c, {0, 0}, resource(9, 1766004), 6, 0, 0, {0, 0}, 0, 0, 0, 0, 0, 0);
		seqHeroExit(c, {1, 0x162}, 0x55, {0, 0}, 0, 1);
		reloadRegs(c, r, {R_AX, R_DX, R_BX, R_CX, R_SI, R_DI});
		c.s8(g_leaveRoom, 1);
		c.s8(g_room, room::R1F_RUINED_CITY_VIEW);
	}
}

// the room's action: object1 alone, or object1 * 100 + object2 (two items:
// the smaller number first)
void composeAction(Ctx &c, Regs &r) {
	uint16_t o1 = c.g16(g_object1), o2 = c.g16(g_object2);
	if (!o2)
		r.ax = o1;
	else if (c.g16(g_verb) >= 0x2710 && o1 >= o2)
		r.ax = (uint16_t)(o2 * 0x64 + o1);
	else
		r.ax = (uint16_t)(o1 * 0x64 + o2);
	c.s16(g_action, r.ax);
}

void dispatchAction(Ctx &c, Regs &r) {
	r.ax = c.g16(g_action);
	c.s16(g_lastAction, r.ax);
	c.callRegs(2, 0x34B2, true, r, Args().w(c.g16(g_verb)).w(c.g16(g_action))); // DispatchRoomAction
	c.s16(g_action, 0);
	c.s8(g_actionPending, 0);
	r.ax = 0;
	c.s16(g_verb, 0);
}

// "Klickbare Stellen zeigen": the enabled hotspots of the room for the host
// (only reads the game's data)
void tellSpots(Ctx &c) {
	if (!c.m.host.wantSpots())
		return;
	SpotScene s;
	if (c.g8(g_cursorVisible) && !c.g8(g_sayActive) && !c.g8(g_dialogActive) && !c.g8(g_sequenceActive)) {
		for (int i = LAST_SLOT_HOTSPOT + 1; i <= c.g8(g_numHotspots) + LAST_SLOT_HOTSPOT; i++) {
			uint16_t h = (uint16_t)(g_hotspotGeom + i * 15);
			if (c.g8(h))
				s.spots.push_back({i, (int16_t)c.g16((uint16_t)(h + 2)), (int16_t)c.g16((uint16_t)(h + 4)),
				                   (int16_t)c.g16((uint16_t)(h + 6)), (int16_t)c.g16((uint16_t)(h + 8))});
		}
		s.hover = c.g8(g_hotspot);
	} else {
		return;
	}
	if (c.g8(g_barOpen))
		s.top = 48; // the inventory
	if (c.g8(g_statusDrawn))
		s.bottom = 379; // the status line
	c.m.host.showSpots(std::move(s));
}

// procedure RoomLoop(numHotspots: Byte)   (4:1F4A)
// The room runs: the walk graph from the room's waypoints, the entry walk
// and say text, then one frame per pass (input, keys F2/F5/F9, mouse
// buttons, walking, the status line, animation, the composed action to the
// room script, sequences, dialogues, use animations) until the room is left
// or the game quits. Its frame (0x106 bytes: [bp-1] a counter, [bp-6/-4]
// the saved mouse position, [bp-0x106] a string) is shared with the nested
// procedures it calls (HandleInput, VerbMenu, ShowSayText, ...).
void RoomLoop(Ctx &c) {
	Regs r = c.entryRegs();
	uint16_t bp = c.frame(0x106).off;
	Ptr k = c.ss((uint16_t)(bp - 1)), last = c.ss((uint16_t)(bp - 7));
	// the waypoints 1..n-2 also as graph nodes 3..n (after start and end)
	c.wb(last, 0, (uint8_t)(c.g8(g_numWaypoints) - 2));
	if (1 <= c.rb(last)) {
		c.wb(k, 0, 1);
		for (;;) {
			uint8_t n = c.rb(k);
			c.s16((uint16_t)(((n + 2) << 2) + g_roomWaypoints + 0x4C), c.g16((uint16_t)((n << 2) + g_roomWaypoints - 4)));
			c.s16((uint16_t)(((n + 2) << 2) + g_roomWaypoints + 0x4E), c.g16((uint16_t)((n << 2) + g_roomWaypoints - 2)));
			if (n == c.rb(last))
				break;
			c.wb(k, 0, (uint8_t)(n + 1));
		}
	}
	c.s16(g_pathStartX, 1);
	c.s16(g_pathEndX, 1);
	c.s16(g_pathStartY, 0);
	c.s16(g_pathEndY, 0);
	c.s8(g_numHotspots, c.argB(6));
	c.callFar(22, 0x1BC6); // BuildWaypointGraph
	c.callFar(22, 0x1CBB); // LinkStartEnd
	c.s8(g_cursorVisible, 1);
	c.s8(g_unusedFC07, 0);
	c.callFar(22, 0x0508); // HotspotsEnable
	reloadRegs(c, r, {R_DX, R_BX, R_CX, R_SI, R_DI});
	for (uint16_t g : {g_heroWalking, g_hotspotNameShown, g_statusTimerOn, g_freePending})
		c.s8(g, 0);
	for (uint16_t g : {g_frameCounter, g_object2, g_object1, g_verb, g_action})
		c.s16(g, 0);
	r.ax = 0;
	c.s16(g_lastAction, 0);
	for (uint16_t g : {g_hotspot, g_prevHotspot, g_selectedHotspot, g_statusPending, g_leftPressed, g_rightPressed,
	                   g_useState, g_actionPending, g_sayTextShown})
		c.s8(g, 0);
	if (c.g8(g_room) != room::R05_CAVE_OVERVIEW)
		c.s8(g_sayActive, 0);
	c.s8(g_justLoaded, 0);

	if (c.g8(g_entryWalkPending)) { // walk in from the entry point
		c.callFar(5, 0x2DB6); // CursorHide
		c.callFar(5, 0x2CD6); // CursorBankOffset
		r.dx = c.g8(g_cursorHotX);
		c.s16(g_mouseX, (uint16_t)(c.g16(g_walkTargetX) - r.dx));
		r.dx = c.g8(g_cursorHotX); // (the original takes the X hot spot for Y too)
		c.s16(g_mouseY, (uint16_t)(c.g16(g_walkTargetY) - r.dx));
		c.s8(g_hotspot, 0);
		c.s8(g_mouseButton, 1);
		c.callFar(22, 0x1FCE); // WalkTo
		entryWalk(c, r, false);
		c.s8(g_entryWalkPending, 0);
		c.callRegs(5, 0x2D83, true, r); // CursorShow
	}
	if (c.g8(g_entrySayPending)) {
		c.s8(g_entrySayPending, 0);
		c.s8(g_sayActive, 1);
		showSayText(c, bp, r);
	}
	if (c.g8(g_autoWalkPending)) { // a scripted walk, the mouse position kept
		c.s8(g_cursorVisible, 0);
		c.s8(g_mouseButton, 1);
		Ptr mx = c.ss((uint16_t)(bp - 6)), my = c.ss((uint16_t)(bp - 4));
		c.ww(mx, 0, c.g16(g_mouseX));
		c.ww(my, 0, c.g16(g_mouseY));
		c.s16(g_mouseX, c.g16(g_autoWalkX));
		c.s16(g_mouseY, c.g16(g_autoWalkY));
		c.s8(g_hotspot, 0);
		c.callFar(22, 0x1FCE); // WalkTo
		c.s16(g_mouseX, c.rw(mx));
		c.s16(g_mouseY, c.rw(my));
		c.s8(g_mouseButton, 0);
		c.callFar(22, 0x7546, Args().w(0).w(1)); // ScrollInventory
		entryWalk(c, r, true);
		c.s8(g_autoWalkPending, 0);
	}
	if (c.g8(g_sequenceActive))
		c.callRegs(22, 0x8174, true, r); // RunSequence

	for (;;) {
		r.ax = (uint16_t)c.callFar(22, 0x0423, Args().w(c.g8(g_numHotspots) + 0x11)); // HotspotAtCursor
		c.s8(g_hotspot, (uint8_t)r.ax);
		if (c.g8(g_room) == room::R05_CAVE_OVERVIEW && c.g8(g_hotspot) != c.g8(g_prevHotspot))
			c.callFar(22, 0x7769); // OverviewCursor
		tellSpots(c);
		c.callFar(22, 0x932A, Args().p(c.ds(g_hotspot))); // UpdateStatusLine
		reloadRegs(c, r, {R_AX, R_DX, R_BX, R_CX, R_SI, R_DI});
		c.callRegs(4, 0x0C4A, true, r, Args().w(bp)); // HandleInput
		r.ax = (uint16_t)((r.ax & 0xFF00) | c.g8(g_key));
		uint8_t key = (uint8_t)r.ax;
		if (c.m.host.playing() && !c.g8(g_sayActive)) // "Speichern und beenden"
			key = 0x3C;
		if (key == 0x3C) { // F2: quick save (not while someone speaks)
			if (!c.g8(g_sayActive)) {
				r.di = 0x1F49;
				Ptr empty = P(c.m.segSel[4], 0x1F49);
				c.callRegs(22, 0x32CB, true, r,
				           Args().p(P(c.m.segSel[4], 0x1F32)).p(empty).p(empty).p(empty).p(empty)); // Say "Spielstand gesichert !"
				r.ax = (uint16_t)((r.ax & 0xFF00) | c.g8(g_hero + obj::LAYER));
				c.s8(g_savedHeroLayer, (uint8_t)r.ax);
				c.callRegs(6, 0x0016, true, r); // QuickSave
			}
		} else if (key == 0x3F) { // F5: the game menu
			c.callFar(22, c.g8(g_room) != room::R05_CAVE_OVERVIEW ? 0x39BD : 0x7546,
			          Args().w(0).w(c.g8(g_room) != room::R05_CAVE_OVERVIEW ? 0 : 1)); // SetCursorShape / ScrollInventory
			reloadRegs(c, r, {R_DX, R_BX, R_CX, R_SI});
			hideTopObjects(c, bp, r);
			c.callRegs(6, 0x3D29, true, r); // GameMenu
		} else if (key == 0x43 && c.g8(g_flags + flag::HAS_CAVE_MAP)) { // F9: the map
			c.callFar(22, 0x39BD, Args().w(0).w(0)); // SetCursorShape
			reloadRegs(c, r, {R_BX, R_CX, R_SI});
			c.s8(g_itemCursor, 0);
			hideTopObjects(c, bp, r);
			openMap(c, r);
		}
		if (c.g8(g_seqNoCursor)) { // a sequence ends on the map
			c.callFar(22, 0x39BD, Args().w(0).w(0)); // SetCursorShape
			reloadRegs(c, r, {R_BX, R_CX, R_SI, R_DI});
			c.s8(g_itemCursor, 0);
			openMap(c, r);
		}
		if (c.g8(g_flags + flag::GAME_OVER))
			c.callRegs(6, 0x3D29, true, r); // GameMenu
		if (c.g8(g_justLoaded) || c.g8(g_leaveRoom)) {
			c.cpu.loadSeg(S_ES, r.es);
			return;
		}
		r.ax = (uint16_t)((r.ax & 0xFF00) | c.g8(g_mouseButton));
		if ((uint8_t)r.ax == 2) { // right button: the verb menu on a room hotspot
			if (c.g8(g_hotspot) && c.g8(g_hotspot) > LAST_SLOT_HOTSPOT) {
				r.ax = (uint16_t)((r.ax & 0xFF00) | c.g8(g_hotspot));
				c.callRegs(4, 0x0447, true, r, Args().w(r.ax).w(bp)); // VerbMenu
			}
		} else if ((uint8_t)r.ax == 1) {
			leftClick(c, bp, r);
		}
		if (c.g8(g_hotspot) != c.g8(g_prevHotspot))
			c.s8(g_prevHotspot, c.g8(g_hotspot));
		c.callFar(22, 0x28BB); // HeroWalkUpdate
		reloadRegs(c, r, {R_SI, R_DI});
		// the hero within 50 lines of the screen top: no name over the bar
		r.ax = c.g16(g_hero + obj::ORIGIN);
		r.dx = c.g16(g_hero + obj::ORIGIN + 2);
		r.cx = 0x280;
		r.bx = 0;
		c.callRegs(25, 0x0CDD, true, r); // SYS_LongDivMod: origin div 640
		int32_t dy = (int32_t)(int16_t)c.g16(g_heroY) - (int32_t)((uint32_t)r.dx << 16 | r.ax);
		r.cx = r.ax;
		r.bx = r.dx;
		r.ax = (uint16_t)dy;
		r.dx = (uint16_t)((uint32_t)dy >> 16);
		if (dy <= 0x32 && c.g8(g_barOpen))
			c.callRegs(22, 0x2CA6, true, r); // HideHotspotName
		// the status line goes after g_sayFrames frames of standing still
		if (!c.g8(g_heroWalking) && !c.g8(g_statusTimerOn) && (!c.g8(g_useState) || c.g8(g_useState) == 2)) {
			c.s8(g_statusTimerOn, 1);
			c.s16(g_sayTimer, c.g8(g_sayFrames));
		}
		if (c.g8(g_statusTimerOn)) {
			c.s16(g_sayTimer, (uint16_t)(c.g16(g_sayTimer) - 1));
			if (!c.g16(g_sayTimer)) {
				c.callFar(22, 0x3068); // ClearStatusLine
				reloadRegs(c, r, {R_DX, R_BX, R_CX, R_SI});
			}
		}
		c.callRegs(22, 0x33DA, true, r); // AnimateObjects
		c.callFar(24, 0x384E); // RenderFrame
		c.s16(g_frameCounter, (uint16_t)(c.g16(g_frameCounter) + 1));
		c.callFar(22, 0x339D); // EndFrame
		reloadRegs(c, r, {R_AX, R_DX, R_BX, R_CX, R_SI, R_DI});
		if (c.g8(g_actionPending))
			composeAction(c, r);
		// under water the action goes at once, else when the hero stands
		if (c.g8(g_room) == room::R37_UNDERWATER_TUNNEL)
			dispatchAction(c, r);
		if (!c.g8(g_heroWalking) && c.g16(g_action))
			dispatchAction(c, r);
		if (c.g8(g_sequenceActive))
			c.callRegs(22, 0x8174, true, r); // RunSequence
		if (c.g8(g_dialogActive)) {
			if (c.g8(g_dialogId) != 0x18)
				c.callRegs(19, 0xABBA, true, r); // DialogRun
			else
				c.callRegs(19, 0xD62A, true, r); // DialogRun010 (the HW010 dialogue)
			dialogAftermath(c, r);
		}
		if (c.g8(g_sequenceActive))
			c.callRegs(22, 0x8174, true, r); // RunSequence
		if (c.g8(g_useAnimPending))
			c.callRegs(4, 0x1162, true, r, Args().w(bp)); // SceneLampsKey
		if (c.g8(g_useAnimWithObj))
			c.callRegs(4, 0x1A2A, true, r, Args().w(bp)); // SceneSpecial2
		if (c.g8(g_sayActive))
			showSayText(c, bp, r);
		if (c.g8(g_musicType) == 4) { // CD: every 15th frame, restart a finished track
			r.ax = (uint16_t)(c.g16(g_frameCounter) / 0xF);
			r.cx = 0xF;
			r.dx = r.ax;
			if (c.g16(g_frameCounter) % 0xF == 0) {
				c.callFar(23, 0x2E7F); // CdMusicRestartIfDone
				reloadRegs(c, r, {R_DX, R_BX, R_CX, R_SI, R_DI});
			}
		}
		waitFrame(c);
		if (c.g8(g_leaveRoom) || c.g8(g_quit))
			break;
	}
	if (c.g8(g_sayTextShown)) {
		c.callFar(24, 0x5351); // RemoveSayText
		reloadRegs(c, r, {R_DX, R_BX, R_CX, R_SI, R_DI});
	}
	if (c.g8(g_exitWalkPending))
		c.callRegs(4, 0x1E85, true, r, Args().w(bp)); // RoomExitWalk
	c.s8(g_prevRoom, c.g8(g_lastEnteredRoom));
	c.cpu.loadSeg(S_ES, r.es);
}

Register reg({
	{"RoomLoop", 4, 0x1F4A, 2, FAR | NO_VERIFY | BOUNDARY, RoomLoop},
	{"SeqAfterHide", 22, 0x02CA, 2, FAR, SeqAfterHide},
	{"LoadMainHeroSprites", 22, 0x9B80, 2, FAR, LoadMainHeroSprites},
	{"VerbMenu", 4, 0x0447, 4, FAR, VerbMenu},
	{"RoomExitWalk", 4, 0x1E85, 2, FAR, RoomExitWalk},
	{"RoomLoopUnitInit", 4, 0x2751, 0, FAR, RoomLoopUnitInit},
	{"SceneLampsKey", 4, 0x1162, 2, FAR, SceneLampsKey},
	{"RunSequence", 22, 0x8174, 0, FAR, RunSequence},
	{"HeroUseAnimLoadSprites", 22, 0x7A51, 12, FAR, HeroUseAnimLoadSprites},
	{"SetTalkTarget", 22, 0x31DB, 30, FAR, SetTalkTarget},
	{"SceneSpecial2", 4, 0x1A2A, 2, FAR, SceneSpecial2},
});

} // namespace
} // namespace native

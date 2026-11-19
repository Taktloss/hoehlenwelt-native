// The travel map (segment 5): MapScreen's journey to a destination.
#include <cstdlib>

#include "calls.h"
#include "flags.h"
#include "game.h"
#include "globals.h"
#include "native.h"
#include "real.h"
#include "rooms.h"

namespace native {
namespace {

// the map line object (g_mapLineObj) walks from its start to this point
constexpr uint16_t LINE_END_X = 0x368, LINE_END_Y = 0x36A;     // words
constexpr uint16_t LINE_START_X = 0x36C, LINE_START_Y = 0x36E; // words

// the three animations of the map: unrolling, the journey loop, rolling up
// (slots 1..3)
constexpr uint32_t MAP_ANIMS[] = {resource(9, 7119991), resource(9, 6320004), resource(9, 7704165)};
constexpr uint32_t MAP_CORNER_SPRITES = resource(1, 2821701);

// the map's corner (bit 0: top left, 1: top right, 2: bottom right) for the
// way from room to dest; 0: none
uint8_t mapCorner(uint8_t room, uint8_t dest) {
	using namespace room;
	switch (room) {
	case R18_STABLES:
		return dest == R30_MULLOOH_RENTAL || dest == R32_DESERT_RUIN || dest == R35_WATERFALL ? 4 : 1;
	case R24_VILLAGE_AIRFIELD:
	case R29_JUNGLE_PLATEAU:
	case R2C_BERG_WOLKENHEIM:
		return dest == R35_WATERFALL ? 2 : 1;
	case R30_MULLOOH_RENTAL:
	case R32_DESERT_RUIN:
		if (dest == R32_DESERT_RUIN || dest == R35_WATERFALL)
			return 2;
		return dest == R18_STABLES ? 4 : 1;
	case R35_WATERFALL:
		return dest == R2C_BERG_WOLKENHEIM ? 2 : 4;
	default:
		return 0;
	}
}

// the marker of the hero's place on the map
constexpr uint32_t MAP_MARKER = resource(1, 1814428);

// procedure MapObjectStepLine(var line: Object)   (5:0002)
// One step of the line object from its start towards its end, in Real48
// (the original runtime): slope = dy / dx (0 for a vertical line). Along
// the longer axis the position moves by 1, the other coordinate is
// start + offset * slope (or offset / slope; left alone when the slope is
// 0), rounded.
void MapObjectStepLine(Ctx &c) {
	Ptr line = P(c.argW(8), c.argW(6));
	auto w = [&](uint16_t off) { return (int16_t)c.rw(line, off); };
	auto real = [&](int16_t v) { return realFromLong(c, v); };
	int16_t dx = (int16_t)(w(LINE_END_X) - w(LINE_START_X)), dy = (int16_t)(w(LINE_END_Y) - w(LINE_START_Y));
	Real48 slope{};
	if (dx) { // (the runtime calls in the original's order)
		Real48 rdx = real(dx);
		slope = realDiv(c, real(dy), rdx);
	}
	if (std::abs(dx) <= std::abs(dy)) { // steep: y steps
		c.ww(line, obj::Y, (uint16_t)(w(obj::Y) + (w(LINE_END_Y) >= w(LINE_START_Y) ? 1 : -1)));
		if (realCmp(c, slope, Real48{}) != 0) {
			Real48 start = real(w(LINE_START_X));
			Real48 off = realDiv(c, real((int16_t)(w(obj::Y) - w(LINE_START_Y))), slope);
			c.ww(line, obj::X, (uint16_t)realRound(c, realAdd(c, off, start)));
		}
	} else { // flat: x steps
		c.ww(line, obj::X, (uint16_t)(w(obj::X) + (w(LINE_END_X) >= w(LINE_START_X) ? 1 : -1)));
		Real48 start = real(w(LINE_START_Y));
		Real48 off = realMul(c, real((int16_t)(w(obj::X) - w(LINE_START_X))), slope);
		c.ww(line, obj::Y, (uint16_t)realRound(c, realAdd(c, off, start)));
	}
}

// procedure MapPlaceRoomMarker   (5:0214)
// Marks the region of the current room on the map.
// Exit: AX from PlaceAnim (AL = g_room if no region has the room), ES as at
// entry.
void MapPlaceRoomMarker(Ctx &c) {
	struct Region {
		uint8_t first, last; // rooms
		call::Point at;
	};
	static const Region REGIONS[] = {
	    {0x05, 0x09, {0x195, 0x10}}, // the spaceship
	    {0x0A, 0x1A, {0x147, 0x5A}}, {0x2F, 0x2F, {0x147, 0x5A}}, {0x3C, 0x3C, {0x147, 0x5A}},
	    {0x20, 0x21, {0x180, 0xB0}}, {0x23, 0x26, {0x1A8, 0x83}}, {0x2C, 0x2E, {0x187, 0xE1}},
	    {0x30, 0x31, {0xB5, 0x110}}, {0x35, 0x3A, {0x54, 0x77}},  {0x3E, 0x3E, {0x172, 0x3D}},
	    {0x1B, 0x1B, {0x17D, 0x94}}, {0x1C, 0x1C, {0x165, 0x95}}, {0x27, 0x28, {0x165, 0x95}},
	    {0x29, 0x2B, {0x155, 0x8D}}, {0x32, 0x32, {0xB5, 0xFC}},  {0x33, 0x34, {0xA8, 0xD1}},
	    {0x1E, 0x1E, {0x190, 0x8B}}, {0x1F, 0x1F, {0x190, 0x9C}}, {0x1D, 0x1D, {0x189, 0x8B}},
	};
	uint16_t es = c.cpu.s[S_ES].sel;
	uint8_t room = c.g8(g_room);
	uint16_t ax = (uint16_t)((c.entryR[R_AX] & 0xFF00) | room);
	for (const Region &r : REGIONS)
		if (room >= r.first && room <= r.last) {
			ax = (uint16_t)c.callFar(22, 0x7040, Args().w(r.at.x).w(r.at.y).w(0).d(MAP_MARKER).w(0)); // PlaceAnim
			break;
		}
	c.cpu.set16(R_AX, ax);
	c.cpu.loadSeg(S_ES, es);
}

// procedure MapPlaceStoryAnims   (5:0567)
// The places the story has revealed get their animation on the map.
void MapPlaceStoryAnims(Ctx &c) {
	struct Place {
		uint16_t flag1, flag2; // both must be set (flag2 0: only flag1)
		call::Point at;
		uint32_t sprites;
	};
	static const Place PLACES[] = {
	    {flag::TALKED_TO_HELLAMI_AT_LAKE, 0, {0x171, 0xB9}, resource(1, 2008056)},
	    {flag::SUSI_JOINED_HERO, 0, {0x14B, 0xAD}, resource(1, 2007616)},
	    {flag::KNOWS_DRAKKEN_ENCLAVE_RUINS, flag::GOT_MAP_SUEDMEERFLECK, {0xA7, 0x115}, resource(1, 2002647)},
	    {flag::MAP_DESERT_TEMPLE_KNOWN, flag::GOT_MAP_SUEDMEERFLECK, {0x9B, 0xEC}, resource(1, 2006591)},
	    {flag::VISITED_SEKAMIDOOR, flag::GOT_MAP_BERG_WOLKENHEIM, {0x16D, 0xC9}, resource(1, 2004204)},
	    {flag::MINDHOOR_LOCATION_KNOWN, flag::TOOK_DEPOSITED_ITEM_CAVE, {0x38, 0x93}, resource(1, 2005665)},
	};
	uint16_t es = c.cpu.s[S_ES].sel;
	for (const Place &p : PLACES)
		if (c.g8((uint16_t)(g_flags + p.flag1)) && (!p.flag2 || c.g8((uint16_t)(g_flags + p.flag2))))
			placeAnim(c, p.at, 0, p.sprites, 0);
	c.cpu.loadSeg(S_ES, es);
}

// procedure MapInitObjects(var line: Object)   (5:0420)
// Puts the map line object on the current room's place of the map (rooms
// without one keep its position), hides it and makes that its line start.
// Exit: AX = the start y, ES = the object's segment.
void MapInitObjects(Ctx &c) {
	using namespace room;
	struct Place {
		uint8_t room;
		call::Point at;
	};
	static const Place PLACES[] = {
	    {R18_STABLES, {0x148, 0x7F}},         {R24_VILLAGE_AIRFIELD, {0x1A9, 0xA8}},
	    {R29_JUNGLE_PLATEAU, {0x156, 0xB2}},  {R2C_BERG_WOLKENHEIM, {0x188, 0x106}},
	    {R30_MULLOOH_RENTAL, {0xB6, 0x135}},  {R32_DESERT_RUIN, {0xB6, 0x121}},
	    {R33_DESERT_TEMPLE, {0xA9, 0xF6}},    {R35_WATERFALL, {0x55, 0x9C}},
	};
	Ptr line = c.argP(6);
	for (const Place &p : PLACES)
		if (c.g8(g_room) == p.room) {
			objectInit(c, line, p.at, 0, 1, 1, 4, 1, 0);
			break;
		}
	c.wb(line, obj::LAYER, 0xFF);
	c.ww(line, LINE_START_X, c.rw(line, obj::X));
	uint16_t y = c.rw(line, obj::Y);
	c.ww(line, LINE_START_Y, y);
	c.cpu.set16(R_AX, y);
	c.cpu.loadSeg(S_ES, line.sel);
}

// procedure MapTravelToHotspot(hotspot: Byte)   (5:062F), nested in
// MapScreen (its destination room is the local at bp - 0x24)
// Unrolls the map in the corner of the way, draws the line object to the
// hotspot (a right click skips), lets the loop animation run to its frame
// 0x4F, rolls the map up and fades out. With g_lowMemory the hero's and
// object 0's sprites make room and there are no animations.
void MapTravelToHotspot(Ctx &c) {
	uint16_t parentBp = c.argW(6);
	uint8_t hotspot = c.argB(8);
	uint8_t dest = c.rb(c.ss(parentBp), -0x24);
	bool lowMemory = c.g8(g_lowMemory) != 0;
	uint16_t x = 0, y = 0; // the animations' position
	auto tick = [&]() { // the next frame: one retrace
		c.s16(g_frameCounter, (uint16_t)(c.g16(g_frameCounter) + 1));
		c.callFar(5, 0x369B); // WaitVSync
	};
	auto every = [&](uint16_t n) { return c.g16(g_frameCounter) % n == 0; };
	auto play = [&](int slot) { // AnimPlayFrames(slot, 1 frame, 0, x, y): True at the end
		return (uint8_t)c.callFar(4, 0x3001, Args().w(slot).w(1).w(0).w(x).w(y)) != 0;
	};
	auto playToEnd = [&](int slot) {
		for (bool done = false; !done; tick())
			if (every(6))
				done = play(slot);
	};

	uint8_t corner = mapCorner(c.g8(g_room), dest);
	if (c.g8(g_hotspotNameShown)) { // take the hotspot's name away
		c.s8(g_hotspotNameShown, 0);
		c.s8(g_freePending, 1);
		c.s8(g_labelObj + obj::LAYER, 1);
		c.s8(g_labelObj + obj::CHANGED, 1);
		c.callFar(24, 0x384E); // RenderFrame
		c.s8(g_labelObj + obj::LAYER, 0xFF);
	}
	if (lowMemory) {
		for (int k = 0; k < 3; k++)
			c.callFar(24, 0x3D65, Args().p(c.ds((uint16_t)(g_heroSprites + k * obj::SIZE))).w(0xFF88)); // SpriteSetFree
		c.callFar(24, 0x3D65, Args().p(c.ds(g_objects)).w(0xFF88)); // SpriteSetFree
	}
	c.callFar(5, 0x2DB6); // CursorHide
	c.callFar(5, 0x2CD6); // CursorBankOffset
	if (!lowMemory) {
		if (corner == 1)
			placeAnim(c, {0x23, 0x16}, 0, MAP_CORNER_SPRITES, 0);
		else if (corner == 2) {
			placeAnim(c, {0x161, 0x16}, 0, MAP_CORNER_SPRITES, 0);
			x = 0x13E;
		} else if (corner == 4) {
			placeAnim(c, {0x161, 0xDE}, 0, MAP_CORNER_SPRITES, 0);
			x = 0x13E;
			y = 0xC8;
		}
		for (int slot = 1; slot <= 3; slot++) {
			c.s8((uint16_t)(g_animBuf + slot), 0);
			c.callFar(4, 0x2765, Args().w(slot).d(MAP_ANIMS[slot - 1])); // AnimLoad
		}
		playToEnd(1); // unroll
	}

	// the line to the hotspot's centre
	uint16_t line = (uint16_t)(g_objects + c.g8(g_mapLineObj) * obj::SIZE);
	uint16_t geom = (uint16_t)(g_hotspotGeom + hotspot * 0xF);
	c.s16((uint16_t)(line + LINE_END_X), (uint16_t)(c.g16((uint16_t)(geom + 0xA)) - 5));
	c.s16((uint16_t)(line + LINE_END_Y), (uint16_t)(c.g16((uint16_t)(geom + 0xC)) - 5));
	c.s16(g_frameCount, 0);
	c.s16(g_frameCounter, 3);
	for (;;) {
		if (!lowMemory && every(6) && play(2)) { // the loop animation again from its start
			c.s16(g_frameCount, 0);
			play(2);
		}
		if (every(4)) {
			c.callFar(5, 0x0002, Args().p(c.ds(line))); // MapObjectStepLine
			if (every(0x20)) { // a dot of the line into the background
				objectInit(c, c.ds(line), {c.g16((uint16_t)(line + obj::X)), c.g16((uint16_t)(line + obj::Y))}, 0x0, 1,
				           1, 4, 1, 0);
				c.callFar(24, 0x354D); // RestoreObjects
				c.callFar(24, 0x2832); // SaveUnderObjects
				c.callFar(24, 0x28B0); // DrawObjects
				c.callFar(24, 0x2871); // RestoreCursorArea
				c.callFar(24, 0x1A46, Args().p(c.ds(line))); // DrawObjectToBackground
			}
		}
		tick();
		if (c.g16((uint16_t)(line + obj::X)) == c.g16((uint16_t)(line + LINE_END_X)) &&
		    c.g16((uint16_t)(line + obj::Y)) == c.g16((uint16_t)(line + LINE_END_Y)))
			break;
		if (c.g8(g_mouseButton) == 2)
			break;
	}

	if (!lowMemory) {
		while (c.g16(g_frameCount) != 0x4F) {
			if (every(6))
				play(2);
			tick();
		}
		playToEnd(3); // roll up
		for (int slot = 1; slot <= 3; slot++)
			c.callFar(4, 0x379B, Args().w(slot).d(MAP_ANIMS[slot - 1])); // AnimFree
	}
	c.callFar(5, 0x3744, Args().w(3).w(0)); // FadeOut
	if (lowMemory)
		c.callFar(22, 0x598B, Args().w(0)); // RegisterHeroSprites
	c.cpu.loadSeg(S_ES, c.m.segSel[26]);
}

// procedure MapAutoTravel(hotspot: Byte)   (5:0A53), nested in MapScreen
// The Mullooh ride: the line runs to the hotspot by itself while the
// Mullooh object (the parent's local at bp - 0x25) cycles its 10 frames; a
// right click stops it.
void MapAutoTravel(Ctx &c) {
	uint16_t parentBp = c.argW(6);
	uint8_t hotspot = c.argB(8);
	auto every = [&](uint16_t n) { return c.g16(g_frameCounter) % n == 0; };
	if (c.g8(g_hotspotNameShown)) { // take the hotspot's name away
		c.s8(g_hotspotNameShown, 0);
		c.s8(g_freePending, 1);
		c.s8(g_labelObj + obj::LAYER, 1);
		c.s8(g_labelObj + obj::CHANGED, 1);
		c.callFar(24, 0x384E); // RenderFrame
		c.s8(g_labelObj + obj::LAYER, 0xFF);
	}
	Ptr line = gameObject(c, c.g8(g_mapLineObj));
	uint16_t geom = (uint16_t)(g_hotspotGeom + hotspot * 0xF);
	c.ww(line, LINE_END_X, (uint16_t)(c.g16((uint16_t)(geom + 0xA)) - 5));
	c.ww(line, LINE_END_Y, (uint16_t)(c.g16((uint16_t)(geom + 0xC)) - 5));
	for (;;) {
		if (every(2)) { // the Mullooh's next frame
			Ptr mullooh = gameObject(c, c.rb(c.ss(parentBp), -0x25));
			c.wb(mullooh, obj::FRAME, (uint8_t)(c.rb(mullooh, obj::FRAME) + 1));
			if (c.rb(mullooh, obj::FRAME) > 10)
				c.wb(mullooh, obj::FRAME, 1);
		}
		if (every(4)) {
			c.callFar(5, 0x0002, Args().p(line)); // MapObjectStepLine
			if (every(0x20)) { // a dot of the line into the background
				objectInit(c, line, {c.rw(line, obj::X), c.rw(line, obj::Y)}, 0, 1, 1, 4, 1, 0);
				c.callFar(24, 0x1A46, Args().p(line)); // DrawObjectToBackground
			}
		}
		c.callFar(24, 0x384E); // RenderFrame
		c.s16(g_frameCounter, (uint16_t)(c.g16(g_frameCounter) + 1));
		for (int k = 0; k < 2; k++)
			c.callFar(5, 0x369B); // WaitVSync
		if (c.rw(line, obj::X) == c.rw(line, LINE_END_X) && c.rw(line, obj::Y) == c.rw(line, LINE_END_Y))
			break;
		if (c.g8(g_mouseButton) == 2)
			break;
	}
	c.cpu.loadSeg(S_ES, line.sel);
}

// procedure MapScreen   (5:0C3C)
// The travel map (inventory button or a ride). The room is put aside: its
// objects hidden (layers kept in the frame), a pending chapter screen shown
// first (with its CD track, until the track ends or ESC; without CD until a
// click). The map comes with the destinations known so far (hotspots
// 0x12..0x1B, the room's own ones moved up by 10 meanwhile). Opened from
// the bar it only shows (right click: back); on Susi a click on a
// destination travels there (MapTravelToHotspot), on the Mullooh the ride
// goes by itself (MapAutoTravel). Then the room comes back, or with a
// journey its destination is entered.
// Frame locals (MapTravelToHotspot and MapAutoTravel read -0x24 and -0x25,
// the arrays and the counter are kept in the frame as in the original,
// where the saved CHANGED bytes of objects from 0x10 on overwrite saved
// layers): -1 counter, -2 saved g_numHotspots, -0x13 + i saved layer of
// object i, -0x23 + i its CHANGED (never restored), -0x23 journey,
// -0x24 destination room, -0x25 the Mullooh object, -0x2A saved mask,
// -0x2C CD status, -0x2D object count.
// Exit: AX, CX, ES as the original leaves them.
void MapScreen(Ctx &c) {
	constexpr int SEG = 5;
	Regs r = c.entryRegs();
	uint16_t bp = c.frame(0x2E).off;
	auto L = [&](int off) { return c.ss((uint16_t)(bp + off)); };
	const Ptr counter = L(-1), savedHotspots = L(-2), journey = L(-0x23), dest = L(-0x24), mullooh = L(-0x25);
	const Ptr savedMask = L(-0x2A), cdStatus = L(-0x2C), count = L(-0x2D);
	auto str = [&](uint16_t off) { return P(c.m.segSel[SEG], off); };
	auto reload = [&](std::initializer_list<int> regs) {
		for (int k : regs)
			(k == R_AX ? r.ax : k == R_BX ? r.bx : k == R_CX ? r.cx : k == R_DX ? r.dx : k == R_SI ? r.si : r.di) =
			    (uint16_t)c.cpu.r[k];
	};
	auto setAL = [&](uint8_t v) { r.ax = (uint16_t)((r.ax & 0xFF00) | v); };
	auto flag = [&](uint16_t f) { return c.g8((uint16_t)(g_flags + f)); };
	auto fadeOut = [&]() { c.callFar(5, 0x3744, Args().w(3).w(0)); };
	auto fadeIn = [&]() { return c.callFar(5, 0x382A, Args().p(c.ds(g_palette)).w(3).w(0)); };
	auto loadBackground = [&](uint32_t res) { c.callRegs(5, 0x1AEC, true, r, Args().d(res)); };
	auto lineObj = [&]() { return gameObject(c, c.g8(g_mapLineObj)); };
	auto tick = [&]() {
		c.s16(g_frameCounter, (uint16_t)(c.g16(g_frameCounter) + 1));
		frameWait(c);
	};
	auto endFrame = [&]() {
		c.callFar(24, 0x384E); // RenderFrame
		c.s16(g_frameCounter, (uint16_t)(c.g16(g_frameCounter) + 1));
		c.callFar(22, 0x339D); // EndFrame
		frameWait(c);
	};
	auto pointer = [&]() { // the hotspot under the pointer named, objects animated
		r.ax = (uint16_t)c.callFar(22, 0x0423, Args().w(c.g8(g_numHotspots) + 0x11)); // HotspotAtCursor
		c.s8(g_hotspot, (uint8_t)r.ax);
		c.callFar(22, 0x932A, Args().p(c.ds(g_hotspot))); // UpdateStatusLine
		reload({R_DX, R_BX, R_CX, R_SI});
		c.callRegs(22, 0x33DA, true, r); // AnimateObjects
		if (c.g8(g_hotspot) != c.g8(g_prevHotspot))
			c.s8(g_prevHotspot, c.g8(g_hotspot));
	};
	// the room's hotspots 0x12..0x1B and the map's (+10) swapped
	auto moveHotspots = [&](bool away) {
		for (c.wb(counter, 0, 0x12);; c.wb(counter, 0, (uint8_t)(c.rb(counter) + 1))) {
			uint8_t i = c.rb(counter);
			Ptr g = c.ds((uint16_t)(g_hotspotGeom + i * 0xF)), g2 = c.ds((uint16_t)(g_hotspotGeom + (i + 0xA) * 0xF));
			Ptr h = hotspotInfo(c, i), h2 = hotspotInfo(c, i + 0xA);
			c.callFar(25, 0x0C88, Args().p(away ? g : g2).p(away ? g2 : g).w(0xF)); // SYS_Move
			c.callFar(25, 0x0C88, Args().p(away ? h : h2).p(away ? h2 : h).w(0x2F)); // SYS_Move
			if (away)
				reload({R_AX, R_CX, R_SI});
			else
				reload({R_AX, R_CX});
			if (i == 0x1B)
				break;
		}
	};
	auto lineObjectLoad = [&]() {
		c.s8(g_numObjects, (uint8_t)(c.g8(g_numObjects) + 1));
		c.s8(g_mapLineObj, c.g8(g_numObjects));
		spriteSetLoad(c, lineObj(), resource(1, 1816701), 0);
		c.wb(lineObj(), obj::LAYER, 0xFF);
	};
	auto lineObjectFree = [&]() {
		c.callFar(24, 0x3D65, Args().p(lineObj()).w(1)); // SpriteSetFree
		c.s8(g_numObjects, (uint8_t)(c.g8(g_numObjects) - 1));
	};

	// the room put aside
	c.s8(g_escPressed, 0);
	fadeOut();
	c.wb(savedHotspots, 0, c.g8(g_numHotspots));
	c.callFar(23, 0x2516); // SbHaltDma
	if (c.g8(g_hotspotNameShown)) {
		c.s8(g_hotspotNameShown, 0);
		c.s8(g_freePending, 1);
		c.s8(g_labelObj + obj::LAYER, 1);
		c.s8(g_labelObj + obj::CHANGED, 1);
		c.callFar(24, 0x384E); // RenderFrame
		c.s8(g_labelObj + obj::LAYER, 0xFF);
	}
	if (c.g8(g_sayTextShown))
		c.callFar(24, 0x5351); // RemoveSayText
	c.callFar(22, 0x3068); // ClearStatusLine
	reload({R_AX, R_CX, R_SI, R_DI});
	c.callRegs(22, 0x2CA6, true, r); // HideHotspotName
	c.wb(count, 0, c.g8(g_numObjects));
	if (c.rb(count) >= 1)
		for (c.wb(counter, 0, 1);; c.wb(counter, 0, (uint8_t)(c.rb(counter) + 1))) {
			uint8_t i = c.rb(counter);
			Ptr o = gameObject(c, i);
			c.wb(L(i - 0x13), 0, c.rb(o, obj::LAYER));
			c.wb(L(c.rb(counter) - 0x23), 0, c.rb(gameObject(c, c.rb(counter)), obj::CHANGED));
			c.wb(gameObject(c, c.rb(counter)), obj::LAYER, 0xFF);
			if (c.rb(counter) == c.rb(count))
				break;
		}
	c.callFar(5, 0x2DB6); // CursorHide
	c.callFar(5, 0x2CD6); // CursorBankOffset
	reload({R_AX, R_CX, R_SI, R_DI});

	if (c.g8(g_chapter)) { // the chapter screen
		setAL(c.g8(g_chapter));
		c.callRegs(22, 0x9720, true, r, Args().w(r.ax)); // ChapterScreen
		uint32_t res = fadeIn();
		r.ax = (uint16_t)res;
		r.dx = (uint16_t)(res >> 16);
		if (!c.g8(g_cdOk)) {
			while (c.g8(g_mouseButton) != 1)
				c.poll();
		} else {
			c.callRegs(23, 0x1A24, true, r); // MusicStop
			c.callFar(23, 0x3165, Args().w(c.g8(g_chapter) + 0xD)); // CdPlayTrack
			c.ww(cdStatus, 0, 0);
			do {
				if (c.g16(g_frameCounter) % 0xF == 0)
					c.ww(cdStatus, 0, (uint16_t)c.callFar(23, 0x3012)); // CdStatus
				tick();
			} while (c.rw(cdStatus) != 0x100 && !c.g8(g_escPressed));
			c.callFar(23, 0x31B0); // CdStop
		}
		c.s8(g_chapter, 0);
		fadeOut();
		reload({R_CX, R_SI, R_DI});
	}

	// the map
	c.s8(g_mouseButton, 0xFF);
	c.s8(g_cursorVisible, 0);
	if (flag(flag::GOT_MAP_NW_VELDOOR))
		loadBackground(resource(4, 8626473)); // the maps found so far
	else if (flag(flag::GOT_MAP_SUEDMEERFLECK))
		loadBackground(resource(8, 7232795));
	else if (!flag(flag::GOT_MAP_BERG_WOLKENHEIM))
		loadBackground(resource(8, 7079179));
	else
		loadBackground(resource(8, 7133148));
	c.wd(savedMask, 0, c.g32(g_roomMaskRes));
	c.callFar(5, 0x20CE, Args().d(resource(14, 0))); // LoadMask
	reload({R_CX, R_SI, R_DI});
	c.s32(g_roomMaskRes, c.rd(savedMask));
	c.callRegs(24, 0x5593, true, r); // SaveScreen
	c.callFar(5, 0x0567); // MapPlaceStoryAnims
	c.callFar(5, 0x0214); // MapPlaceRoomMarker
	reload({R_AX, R_CX});
	if (flag(flag::MULLOOH_RIDE_IN_PROGRESS)) { // the Mullooh (10 frames) and its rider
		c.s8(g_numObjects, (uint8_t)(c.g8(g_numObjects) + 1));
		c.wb(mullooh, 0, c.g8(g_numObjects));
		r.ax = c.g8(g_numObjects);
		for (int i = 0; i < 10; i++)
			spriteSetLoad(c, gameObject(c, c.rb(mullooh)), resource(1, 2486091 + i * 29387), (uint16_t)i);
		placeAnim(c, {0x15F, 0xB}, 0, resource(1, 2439284), 0);
		objectInit(c, gameObject(c, c.rb(mullooh)), {0x15F, 0x4E}, 0x0, 1, 1, 4, 1, 1);
		reload({R_AX, R_CX});
	}
	c.callRegs(5, 0x34CD, true, r, Args().p(str(0xBC0)).d(resource(15, 54484)) /* "HW" */); // LoadFullscreenImage
	fadeIn();
	moveHotspots(true);
	auto hotspot = [&](uint16_t name, uint8_t id, call::Rect rc, uint16_t enabled, call::Point walk) {
		Args a;
		call::verbArgs(a, {}).p(str(name)).w(id).w(1).w(rc.x1).w(rc.y1).w(rc.x2).w(rc.y2).w(enabled).w(walk.x).w(walk.y).w(0);
		c.callRegs(22, 0x0A4F, true, r, a); // DefineHotspot
	};
	// enabled: the AL the original computes (a flag byte as it is or 0/1),
	// pushed with AH
	auto both = [&](uint16_t f1, uint16_t f2) { setAL(flag(f1) && flag(f2) ? 1 : 0); return r.ax; };
	hotspot(0xBC3, 0x12, {0x1A3, 0x9F, 0x1C0, 0xB2}, 1, {0x1AE, 0xAD}); // "Wiesen-Sulzthal"
	hotspot(0xBD3, 0x13, {0x142, 0x79, 0x15D, 0x8B}, 1, {0x14D, 0x84}); // "Wahringen"
	setAL(flag(flag::SUSI_JOINED_HERO));
	hotspot(0xBDD, 0x14, {0x14C, 0xAE, 0x166, 0xBD}, r.ax, {0x15B, 0xB7}); // "Josbaols Plateau"
	hotspot(0xBEE, 0x15, {0x17A, 0xCD, 0x193, 0xE1}, both(flag::GOT_MAP_BERG_WOLKENHEIM, flag::VISITED_SEKAMIDOOR),
	        {0x186, 0xDA});
	setAL(flag(flag::GOT_MAP_BERG_WOLKENHEIM));
	hotspot(0xBFF, 0x16, {0x17F, 0x104, 0x19B, 0x10D}, r.ax, {0x18D, 0x10B}); // "Berg-Wolkenheim"
	setAL(flag(flag::GOT_MAP_SUEDMEERFLECK));
	hotspot(0xC0F, 0x17, {0xAD, 0x12E, 0xC9, 0x13F}, r.ax, {0xBB, 0x13A}); // "Südmeerfleck"
	hotspot(0xC1C, 0x18, {0x9E, 0xEC, 0xBF, 0x101}, both(flag::GOT_MAP_SUEDMEERFLECK, flag::MAP_DESERT_TEMPLE_KNOWN),
	        {0xAE, 0xFB});
	hotspot(0xC25, 0x19, {0x4C, 0x94, 0x68, 0xAC}, both(flag::MINDHOOR_LOCATION_KNOWN, flag::GOT_MAP_NW_VELDOOR),
	        {0x5A, 0xA1});
	hotspot(0xC2E, 0x1A, {0xAC, 0x11A, 0xC6, 0x129},
	        both(flag::GOT_MAP_SUEDMEERFLECK, flag::KNOWS_DRAKKEN_ENCLAVE_RUINS), {0xB9, 0x125});
	r.di = 0xC34;
	hotspot(0xC34, 0x1B, {0x172, 0xBA, 0x191, 0xC1},
	        both(flag::TOOK_DEPOSITED_ITEM_CAVE, flag::TALKED_TO_HELLAMI_AT_LAKE), {0x183, 0xBE});
	c.s8(g_numHotspots, 0xA);
	c.callRegs(5, 0x2D83, true, r); // CursorShow
	c.wb(journey, 0, 0);

	if (!flag(flag::FLYING_ON_SUSI) && !flag(flag::MULLOOH_RIDE_IN_PROGRESS)) { // only look
		do {
			pointer();
			endFrame();
		} while (c.g8(g_mouseButton) != 2);
		fadeOut();
	}
	if (flag(flag::FLYING_ON_SUSI)) { // a click on a destination flies there
		lineObjectLoad();
		static const struct { uint8_t hotspot, room; } destinations[] = {
		    {0x12, 0x24}, {0x13, 0x18}, {0x14, 0x29}, {0x16, 0x2C}, {0x17, 0x30}, {0x19, 0x35}, {0x1A, 0x32}};
		do {
			pointer();
			if (c.g8(g_mouseButton) == 2) { // back where we are
				c.s8(g_leaveRoom, 1);
				c.wb(dest, 0, c.g8(g_room));
				c.wb(journey, 0, 1);
			}
			if (c.g8(g_mouseButton) == 1) {
				r.ax = c.g8(g_hotspot);
				for (auto &d : destinations)
					if (d.hotspot == (uint8_t)r.ax) {
						c.wb(dest, 0, d.room);
						c.wb(journey, 0, 1);
					}
				if (c.rb(journey) && c.rb(dest) != c.g8(g_room)) {
					r.ax = (uint16_t)c.callFar(5, 0x0420, Args().p(lineObj())); // MapInitObjects
					c.callFar(5, 0x062F, Args().w((r.ax & 0xFF00) | c.g8(g_hotspot)).w(bp)); // MapTravelToHotspot
				}
			}
			endFrame();
		} while (!c.rb(journey));
		fadeOut();
		lineObjectFree();
	}
	if (flag(flag::MULLOOH_RIDE_IN_PROGRESS)) { // the ride between the ruin and the temple
		lineObjectLoad();
		if (c.g8(g_room) != room::R32_DESERT_RUIN) {
			c.wb(dest, 0, room::R32_DESERT_RUIN);
			c.s8(g_hotspot, 0x1A);
		} else {
			c.wb(dest, 0, room::R33_DESERT_TEMPLE);
			c.s8(g_hotspot, 0x18);
		}
		c.wb(journey, 0, 1);
		r.ax = (uint16_t)c.callFar(5, 0x0420, Args().p(lineObj())); // MapInitObjects
		c.callFar(5, 0x0A53, Args().w((r.ax & 0xFF00) | c.g8(g_hotspot)).w(bp)); // MapAutoTravel
		lineObjectFree();
		c.callFar(24, 0x3D65, Args().p(gameObject(c, c.rb(mullooh))).w(0xA)); // SpriteSetFree
		c.s8(g_numObjects, (uint8_t)(c.g8(g_numObjects) - 1));
		fadeOut();
	}
	c.s8(g_flags + flag::FLYING_ON_SUSI, 0);
	c.s8(g_seqNoCursor, 0);
	c.s8(g_flags + flag::MULLOOH_RIDE_IN_PROGRESS, 0);

	// the room back
	c.callFar(5, 0x2DB6); // CursorHide
	c.callFar(5, 0x20CE, Args().d(c.g32(g_roomMaskRes))); // LoadMask
	reload({R_AX, R_CX, R_SI, R_DI});
	loadBackground(c.g32(g_roomBgRes));
	r.di = 0xBC0;
	c.callRegs(5, 0x2ED0, true, r, Args().p(str(0xBC0)).d(c.g32(g_roomPalRes))); // LoadPalette "HW"
	c.callRegs(24, 0x5593, true, r); // SaveScreen
	c.callFar(9, 0x3F19, Args().d(c.g32(g_backBands)).d(c.g32(g_barSave)).w(0x7800)); // MemMove
	reload({R_AX, R_DX, R_BX, R_CX, R_SI});
	setAL(c.g8(g_room));
	mapRoomSetup(c, r, c.g8(g_room));
	if (c.g8(g_room) == room::R05_CAVE_OVERVIEW) {
		if (!flag(flag::BOOK_IN_CAVE))
			placeAnim(c, {0x36, 0x87}, 0, resource(1, 1304666), 0x14);
		if (!flag(flag::MAP_IN_CAVE))
			placeAnim(c, {0x64, 0x17B}, 0, resource(1, 1304843), 0x15);
		placeBackgroundObject(c, 1, {c.g16(g_bgObjectX), c.g16(g_bgObjectY)}, 0, c.g32(g_bgObjectRes), 0);
		moveHotspots(false);
		c.s8(g_hero + obj::LAYER, 3);
	}
	if (c.g8(g_room) != room::R05_CAVE_OVERVIEW) { // the layers back
		setAL(c.g8(g_numObjects));
		c.wb(count, 0, (uint8_t)r.ax);
		setAL(1);
		if (1 <= c.rb(count))
			for (c.wb(counter, 0, 1);; c.wb(counter, 0, (uint8_t)(c.rb(counter) + 1))) {
				r.ax = c.rb(counter);
				c.wb(gameObject(c, (uint8_t)r.ax), obj::LAYER, c.rb(L(c.rb(counter) - 0x13)));
				setAL(c.rb(counter));
				if ((uint8_t)r.ax == c.rb(count))
					break;
			}
	}
	c.s8(g_defaultCursor, 0);
	c.s8(g_hero + obj::CHANGED, 1);
	setAL(c.rb(savedHotspots));
	c.s8(g_numHotspots, (uint8_t)r.ax);
	if (c.rb(journey)) { // into the destination
		if (c.g8(g_room) == room::R33_DESERT_TEMPLE)
			c.s8(g_flags + flag::ROOM32_ARRIVED_BY_MULLOOH, 1);
		c.s8(g_prevRoom, 0x63);
		setAL(c.rb(dest));
		c.s8(g_room, (uint8_t)r.ax);
		c.s8(g_leaveRoom, 1);
	} else {
		c.callFar(24, 0x384E); // RenderFrame
		fadeIn();
		reload({R_AX, R_CX, R_SI, R_DI});
		c.callRegs(5, 0x2D83, true, r); // CursorShow
	}
	c.cpu.set16(R_AX, r.ax);
	c.cpu.set16(R_CX, r.cx);
	c.cpu.loadSeg(S_ES, r.es);
}

Register reg({
	{"MapObjectStepLine", 5, 0x0002, 4, FAR, MapObjectStepLine},
	{"MapScreen", 5, 0x0C3C, 0, FAR, MapScreen},
	{"MapPlaceRoomMarker", 5, 0x0214, 0, FAR, MapPlaceRoomMarker},
	{"MapPlaceStoryAnims", 5, 0x0567, 0, FAR, MapPlaceStoryAnims},
	{"MapInitObjects", 5, 0x0420, 4, FAR, MapInitObjects},
	{"MapTravelToHotspot", 5, 0x062F, 4, FAR, MapTravelToHotspot},
	{"MapAutoTravel", 5, 0x0A53, 4, FAR, MapAutoTravel},
});

} // namespace
} // namespace native

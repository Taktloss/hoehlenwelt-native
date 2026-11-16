// The travel map (segment 5): MapScreen's journey to a destination.
#include "calls.h"
#include "game.h"
#include "globals.h"
#include "native.h"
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

Register reg({
	{"MapInitObjects", 5, 0x0420, 4, FAR, MapInitObjects},
	{"MapTravelToHotspot", 5, 0x062F, 4, FAR, MapTravelToHotspot},
});

} // namespace
} // namespace native

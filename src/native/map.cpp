// The travel map (segment 5): MapScreen's journey to a destination.
#include "calls.h"
#include "flags.h"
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

// the marker of the hero's place on the map
constexpr uint32_t MAP_MARKER = resource(1, 1814428);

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

Register reg({
	{"MapPlaceRoomMarker", 5, 0x0214, 0, FAR, MapPlaceRoomMarker},
	{"MapPlaceStoryAnims", 5, 0x0567, 0, FAR, MapPlaceStoryAnims},
	{"MapInitObjects", 5, 0x0420, 4, FAR, MapInitObjects},
	{"MapTravelToHotspot", 5, 0x062F, 4, FAR, MapTravelToHotspot},
	{"MapAutoTravel", 5, 0x0A53, 4, FAR, MapAutoTravel},
});

} // namespace
} // namespace native

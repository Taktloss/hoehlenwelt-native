// Room object setups (segments 14-18): place the objects, hotspots, sounds
// and music of a room. LoadRoom (2:3818) calls them with 1 when a room is
// entered; segment 5 (2nd argument 0) and loading a game (segment 6) call
// them as well. Derived with tools/derive_setup.py --tables; the room
// number is the one LoadRoom dispatches on.
#include "calls.h"
#include "dialogs.h"
#include "flags.h"
#include "globals.h"
#include "items.h"
#include "native.h"
#include "game.h"
#include "rooms.h"

#include <initializer_list>

namespace native {
namespace {

Ptr codeStr(Ctx &c, int seg, uint16_t off) { return {off, c.m.segSel[seg]}; }

// Say with up to five lines from a code segment; 0 = the empty line.
void sayLines(Ctx &c, int seg, uint16_t empty, std::initializer_list<uint16_t> lines) {
	Args a;
	int n = 0;
	for (uint16_t l : lines) {
		a.p(codeStr(c, seg, l));
		n++;
	}
	for (; n < 5; n++)
		a.p(codeStr(c, seg, empty));
	c.callFar(22, 0x32CB, a); // Say
}

// procedure Room02Objects   (18:3B4B), derived by tools/derive_setup.py
void Room02Objects(Ctx &c) {
	constexpr int SEG = 18;
	if (c.argB(6)) {
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			if (c.g8(g_prevRoom) != room::R01_SPACESHIP_COCKPIT) {
				if (c.g8(g_prevRoom) != room::R03_CARGO_HOLD) {
					objectInit(c, c.ds(g_hero), {0x18E, 0x12E}, 0x1451F, 0x22, 0x4, 0x4, 0x1, 0x0);
				} else {
					objectInit(c, c.ds(g_hero), {0x1DE, 0x125}, 0x1451F, 0x22, 0x4, 0x4, 0x1, 0x0);
				}
			} else {
				objectInit(c, c.ds(g_hero), {0x18E, 0x12E}, 0x1451F, 0x22, 0x4, 0x4, 0x1, 0x0);
			}
		}
		if (c.g8(g_firstRoom)) {
			if (c.g8(g_musicType) != 1) {
				if (c.g8(g_musicType) != 3) {
					if (c.g8(g_musicType) != 5) {
						if (c.g8(g_musicType) == 2) {
							musicLoad(c, 0x1, resource(5, 0));
							musicLoad(c, 0x2, resource(5, 290861));
						} else {
							if (c.g8(g_musicType) == 4) {
								musicLoad(c, 0x1, resource(5, 0));
								musicLoad(c, 0x2, resource(5, 290861));
							}
						}
					} else {
						musicLoad(c, 0x1, resource(5, 0));
						musicLoad(c, 0x2, resource(5, 290861));
					}
				} else {
					musicLoad(c, 0x1, resource(5, 303318));
					musicLoad(c, 0x2, resource(5, 576824));
				}
			} else {
				musicLoad(c, 0x1, resource(5, 895732));
				musicLoad(c, 0x2, resource(5, 1162684));
			}
			c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
		} else {
			if (c.g8(g_justLoaded)) {
				if (c.g8(g_musicType) != 1) {
					if (c.g8(g_musicType) != 3) {
						if (c.g8(g_musicType) != 5) {
							if (c.g8(g_musicType) == 2) {
								musicLoad(c, 0x1, resource(5, 0));
								musicLoad(c, 0x2, resource(5, 290861));
							} else {
								if (c.g8(g_musicType) == 4) {
									musicLoad(c, 0x1, resource(5, 0));
									musicLoad(c, 0x2, resource(5, 290861));
								}
							}
						} else {
							musicLoad(c, 0x1, resource(5, 0));
							musicLoad(c, 0x2, resource(5, 290861));
						}
					} else {
						musicLoad(c, 0x1, resource(5, 303318));
						musicLoad(c, 0x2, resource(5, 576824));
					}
				} else {
					musicLoad(c, 0x1, resource(5, 895732));
					musicLoad(c, 0x2, resource(5, 1162684));
				}
				c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
			}
		}
		sampleLoad(c, 0x1, resource(5, 1342425), 0x2B67);
		sampleLoad(c, 0x2, resource(5, 1336534), 0x2B67);
	}
	if (c.g8(g_flags + flag::ROOM2_CARGO_HATCH_CLOSED)) {
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x3B1A), 0x12, 0x1, {0x1BD, 0xFF, 0x206, 0x121}, 0x1, {0x209, 0x148}, 0x66); // "Luke"
	} else {
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x3B1F), 0x12, 0x1, {0x1DF, 0xFF, 0x206, 0x121}, 0x1, {0x1DE, 0x125}, 0x66); // "Laderaum"
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x3B1A), 0x13, 0x1, {0x1D3, 0x114, 0x222, 0x13C}, (!c.g8(g_flags + flag::ROOM2_CARGO_HATCH_CLOSED)), {0x217, 0x140}, 0x66); // "Luke"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x3B28), 0x14, 0x1, {0x10C, 0xDF, 0x1A2, 0x153}, 0x1, {0x128, 0x177}, 0xFF88); // "Raumschiff"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x3B33), 0x15, 0x1, {0xE6, 0x2A, 0x11A, 0x92}, 0x1, {0xF6, 0x177}, 0x77); // "Bergzinken"
	defineHotspot(c, {}, codeStr(c, SEG, 0x3B3E), 0x16, 0x1, {0x181, 0x105, 0x19B, 0x12A}, 0x1, {0x18E, 0x12E}, 0x66); // "Tür"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::USE, 0x0}, {verb::SHOVE, 0x1}}, codeStr(c, SEG, 0x3B42), 0x17, 0x1, {0x21D, 0x114, 0x27F, 0x143}, (!c.g8(g_flags + flag::MOONCAR_IN_CARGO_HOLD)), {0x248, 0x149}, 0xFF88); // "Mondauto"
	c.s16(g_depthBands + 4, 0x3E7);
	c.s16(g_depthBands + 8, 0x0);
	c.s16(g_scaleBands + 0xC, 0x0);
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	c.s8(g_drawMode, 0);
	if (c.g8(g_flags + flag::ROOM2_CARGO_HATCH_CLOSED)) {
		placeAnim(c, {0x1C2, 0xF8}, 0x9, resource(1, 204809), 0x0);
	}
	if (!c.g8(g_flags + flag::MOONCAR_IN_CARGO_HOLD)) {
		placeAnim(c, {0x21D, 0x108}, 0x0, resource(1, 410929), 0x0);
	}
}

// procedure Room03Objects   (18:3326), derived by tools/derive_setup.py
void Room03Objects(Ctx &c) {
	constexpr int SEG = 18;
	if (c.argB(6)) {
		spriteSetLoad(c, c.ds(g_objects + 4 * obj::SIZE), resource(1, 155134), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 5 * obj::SIZE), resource(1, 155540), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 6 * obj::SIZE), resource(1, 155582), 0x0);
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			objectInit(c, c.ds(g_hero), {0x262, 0x10C}, 0x1451F, 0x55, 0x2, 0x4, 0x1, 0x0);
		}
		objectInit(c, c.ds(g_objects + 4 * obj::SIZE), {0x31, 0x99}, 0x0, 0x1, 0x9, 0x4, 0x1, 0x1);
		objectInit(c, c.ds(g_objects + 5 * obj::SIZE), {0x80, 0xAE}, 0x0, 0x1, 0x9, 0x4, 0x1, 0x1);
		objectInit(c, c.ds(g_objects + 6 * obj::SIZE), {0x82, 0xB3}, 0x0, 0x1, 0x9, 0x4, 0x1, 0x1);
		c.callFar(24, 0x4C9F, Args().p(c.ds(g_objects + 4 * obj::SIZE)).w(0x2).w(0x2).w(0x1388)); // ObjectSetRandomAnim
		c.callFar(24, 0x4C9F, Args().p(c.ds(g_objects + 5 * obj::SIZE)).w(0x2).w(0x2).w(0x157C)); // ObjectSetRandomAnim
		c.callFar(24, 0x4C9F, Args().p(c.ds(g_objects + 6 * obj::SIZE)).w(0x2).w(0x2).w(0x1770)); // ObjectSetRandomAnim
		if (c.g8(g_firstRoom)) {
			if (c.g8(g_musicType) != 1) {
				if (c.g8(g_musicType) != 3) {
					if (c.g8(g_musicType) != 5) {
						if (c.g8(g_musicType) == 2) {
							musicLoad(c, 0x1, resource(5, 0));
							musicLoad(c, 0x2, resource(5, 290861));
						} else {
							if (c.g8(g_musicType) == 4) {
								musicLoad(c, 0x1, resource(5, 0));
								musicLoad(c, 0x2, resource(5, 290861));
							}
						}
					} else {
						musicLoad(c, 0x1, resource(5, 0));
						musicLoad(c, 0x2, resource(5, 290861));
					}
				} else {
					musicLoad(c, 0x1, resource(5, 303318));
					musicLoad(c, 0x2, resource(5, 576824));
				}
			} else {
				musicLoad(c, 0x1, resource(5, 895732));
				musicLoad(c, 0x2, resource(5, 1162684));
			}
			c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
		} else {
			if (c.g8(g_justLoaded)) {
				if (c.g8(g_musicType) != 1) {
					if (c.g8(g_musicType) != 3) {
						if (c.g8(g_musicType) != 5) {
							if (c.g8(g_musicType) == 2) {
								musicLoad(c, 0x1, resource(5, 0));
								musicLoad(c, 0x2, resource(5, 290861));
							} else {
								if (c.g8(g_musicType) == 4) {
									musicLoad(c, 0x1, resource(5, 0));
									musicLoad(c, 0x2, resource(5, 290861));
								}
							}
						} else {
							musicLoad(c, 0x1, resource(5, 0));
							musicLoad(c, 0x2, resource(5, 290861));
						}
					} else {
						musicLoad(c, 0x1, resource(5, 303318));
						musicLoad(c, 0x2, resource(5, 576824));
					}
				} else {
					musicLoad(c, 0x1, resource(5, 895732));
					musicLoad(c, 0x2, resource(5, 1162684));
				}
				c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
			}
		}
		sampleLoad(c, 0x1, resource(5, 1199906), 0x2B67);
		sampleLoad(c, 0x2, resource(5, 1472735), 0x1388);
		sampleLoad(c, 0x3, resource(5, 1473809), 0x2B67);
		sampleLoad(c, 0x4, resource(5, 1203847), 0x2B67);
		sampleLoad(c, 0x5, resource(5, 1335666), 0x2B67);
		sampleLoad(c, 0x6, resource(5, 1407580), 0x2B67);
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x3298), 0x12, 0x1, {0xEC, 0x57, 0x175, 0xAD}, 0x1, {0x141, 0xF2}, 0x77); // "Regal"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::PULL, 0x0}}, codeStr(c, SEG, 0x329E), 0x13, 0x1, {0x151, 0x7F, 0x16F, 0x97}, 0x1, {0x13F, 0xFD}, 0xFF88); // "Hebel"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x32A4), 0x14, 0x1, {0xBF, 0xAF, 0x1A0, 0xB4}, 0x1, {0x141, 0xF2}, 0x77); // "Werkbank"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x32AD), 0x15, 0x1, {0x91, 0x99, 0xA9, 0xA5}, 0x1, {0xAF, 0x106}, 0x66); // "Kasten"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::OPEN, 0x1}, {verb::SHOVE, 0x2}}, codeStr(c, SEG, 0x32B4), 0x16, 0x1, {0x31, 0x86, 0x72, 0xFA}, 0x1, {0x78, 0x113}, 0x66); // "Aggregat"
	if (c.g8(g_flags + flag::ROOM3_CHARGED_BATTERY_IN_CHARGER)) {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x32BD), 0x17, 0x1, {0x5A, 0x9B, 0x66, 0xAC}, 0x1, {0x83, 0x102}, 0x55); // "Batterie"
	} else {
		if (c.g8(g_flags + flag::ROOM3_EMPTY_BATTERY_IN_CHARGER)) {
			defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x32AD), 0x17, 0x1, {0x5A, 0x9B, 0x66, 0xAC}, 0x1, {0x83, 0x102}, 0x55); // "Kasten"
		} else {
			defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x32C6), 0x17, 0x1, {0x5A, 0x9B, 0x66, 0xAC}, 0x1, {0x83, 0x102}, 0x55); // "Hohlraum"
		}
	}
	defineHotspot(c, {}, codeStr(c, SEG, 0x32CF), 0x18, 0x1, {0x258, 0x50, 0x27F, 0x18F}, 0x1, {0x262, 0x10C}, 0x11); // "Planetenoberfläche"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::PRESS, 0x0}}, codeStr(c, SEG, 0x32E2), 0x19, 0x1, {0x5D, 0xB3, 0x62, 0xBC}, 0x1, {0x77, 0x120}, 0x66); // "Schalter"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::START, 0x1}, {verb::SHOVE, 0x0}}, codeStr(c, SEG, 0x32EB), 0x1A, 0x1, {0xCC, 0xC5, 0x1BB, 0x118}, c.g8(g_flags + flag::MOONCAR_IN_CARGO_HOLD), {0xAF, 0x123}, 0x11); // "Mondauto"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x32F4), 0x1B, 0x1, {0xD2, 0xEA, 0x146, 0x122}, c.g8(g_flags + flag::MOONCAR_IN_CARGO_HOLD), {0xBF, 0x12C}, 0x11); // "Räder"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::PRESS, 0x0}}, codeStr(c, SEG, 0x32FA), 0x1C, 0x1, {0x174, 0xDB, 0x177, 0xE1}, c.g8(g_flags + flag::MOONCAR_IN_CARGO_HOLD), {0x168, 0x12A}, 0x77); // "Knopf"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x3300), 0x1D, 0x1, {0x154, 0xCF, 0x172, 0xE0}, c.g8(g_flags + flag::MOONCAR_IN_CARGO_HOLD), {0x168, 0x12A}, 0x77); // "Cockpit"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x3308), 0x1E, 0x1, {0x184, 0xD6, 0x1BA, 0xE1}, (c.g8(g_flags + flag::ROOM3_MOONCAR_HOOD_OPEN) && c.g8(g_flags + flag::MOONCAR_IN_CARGO_HOLD)), {0x1E7, 0x10D}, 0x55); // "Maschine"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::CLOSE, 0x0}}, codeStr(c, SEG, 0x3311), 0x1F, 0x1, {0x175, 0xBA, 0x1B4, 0xD7}, (c.g8(g_flags + flag::ROOM3_MOONCAR_HOOD_OPEN) && c.g8(g_flags + flag::MOONCAR_IN_CARGO_HOLD)), {0x191, 0x129}, 0x77); // "Klappe"
	if (c.g8(g_flags + flag::ROOM3_SHAFT_HOTSPOT_SHOWS_CHARGED_BATTERY)) {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x32BD), 0x20, 0x1, {0x1A4, 0xD7, 0x1BE, 0xDE}, c.g8(g_flags + flag::MOONCAR_IN_CARGO_HOLD), {0x1AF, 0x127}, 0x77); // "Batterie"
	} else {
		if (c.g8(g_flags + flag::ROOM3_SHAFT_HOTSPOT_SHOWS_EMPTY_BATTERY)) {
			defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x32AD), 0x20, 0x1, {0x1A4, 0xD7, 0x1BE, 0xDE}, c.g8(g_flags + flag::MOONCAR_IN_CARGO_HOLD), {0x1AF, 0x127}, 0x77); // "Kasten"
		} else {
			defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x3318), 0x20, 0x1, {0x1A4, 0xDA, 0x1BE, 0xDE}, (c.g8(g_flags + flag::ROOM3_MOONCAR_HOOD_OPEN) && c.g8(g_flags + flag::MOONCAR_IN_CARGO_HOLD)), {0x1AF, 0x127}, 0x77); // "Schacht"
		}
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x3}, {verb::PRESS, 0x1}}, codeStr(c, SEG, 0x3320), 0x21, 0x1, {0x136, 0x113, 0x14D, 0x123}, c.g8(g_flags + flag::ROOM3_MOONCAR_BLOCKED), {0x143, 0x12A}, 0x77); // "Klotz"
	c.s16(g_depthBands, 0x3E7);
	c.s16(g_depthBands + 4, 0x121);
	c.s16(g_depthBands + 8, 0x0);
	c.s16(g_scaleBands, 0x0);
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	if (!c.g8(g_flags + flag::MOONCAR_IN_CARGO_HOLD)) {
		placeAnim(c, {0xCA, 0x94}, 0x9, resource(1, 349372), 0x0);
		c.callFar(5, 0x20CE, Args().w(0x85F).w(0xA8B1)); // LoadMask
	}
	if (c.g8(g_flags + flag::ROOM3_LEVER_PULLED)) {
		placeAnim(c, {0x151, 0x80}, 0x9, resource(1, 215982), 0x0);
	}
	if (!c.g8(g_flags + flag::ROOM3_EMPTY_BATTERY_ON_BENCH)) {
		placeAnim(c, {0x8F, 0x97}, 0x9, resource(1, 167958), 0x15);
	}
	if (c.g8(g_flags + flag::ROOM3_EMPTY_BATTERY_IN_CHARGER)) {
		placeAnim(c, {0x5B, 0x9C}, 0x9, resource(1, 216887), 0x0);
	}
	if (c.g8(g_flags + flag::ROOM3_CHARGED_BATTERY_IN_CHARGER)) {
		placeAnim(c, {0x5B, 0x9C}, 0x9, resource(1, 217118), 0x0);
	}
	if (!c.g8(g_flags + flag::ROOM3_MOONCAR_BLOCKED)) {
		if (c.g8(g_flags + flag::MOONCAR_IN_CARGO_HOLD)) {
			placeAnim(c, {0x132, 0x111}, 0x3, resource(1, 168385), 0x21);
		}
	}
	if (c.g8(g_flags + flag::ROOM3_MOONCAR_HOOD_OPEN)) {
		if (c.g8(g_flags + flag::ROOM3_SHAFT_HAS_CHARGED_BATTERY)) {
			placeAnim(c, {0x174, 0xA1}, 0x3, resource(1, 398047), 0x0);
		} else {
			if (c.g8(g_flags + flag::ROOM3_SHAFT_HAS_EMPTY_BATTERY)) {
				placeAnim(c, {0x174, 0xA1}, 0x3, resource(1, 403229), 0x0);
			} else {
				placeAnim(c, {0x174, 0xA1}, 0x3, resource(1, 392865), 0x0);
			}
		}
	}
	c.s8(g_drawMode, 0);
}

// procedure Room04Objects   (18:2F3B), derived by tools/derive_setup.py
void Room04Objects(Ctx &c) {
	constexpr int SEG = 18;
	if (c.argB(6)) {
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			if (c.g8(g_prevRoom) != room::R02_LANDING_SITE) {
				objectInit(c, c.ds(g_hero), {0x3F, 0xA3}, 0x1451F, 0x44, 0x4, 0x4, 0x1, 0x0);
			} else {
				objectInit(c, c.ds(g_hero), {0x3F, 0xA3}, 0x1451F, 0x44, 0x4, 0x4, 0x1, 0x0);
				c.s8(g_firstRoom, 1);
			}
		}
		if (c.g8(g_firstRoom)) {
			if (c.g8(g_musicType) != 1) {
				if (c.g8(g_musicType) != 3) {
					if (c.g8(g_musicType) != 5) {
						if (c.g8(g_musicType) == 2) {
							musicLoad(c, 0x1, resource(5, 136957));
							musicLoad(c, 0x2, resource(5, 255023));
						} else {
							if (c.g8(g_musicType) == 4) {
								musicLoad(c, 0x1, resource(5, 136957));
								musicLoad(c, 0x2, resource(5, 255023));
							}
						}
					} else {
						musicLoad(c, 0x1, resource(5, 136957));
						musicLoad(c, 0x2, resource(5, 255023));
					}
				} else {
					musicLoad(c, 0x1, resource(5, 428341));
					musicLoad(c, 0x2, resource(5, 540982));
				}
			} else {
				musicLoad(c, 0x1, resource(5, 1027930));
				musicLoad(c, 0x2, resource(5, 1093576));
			}
			c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
		} else {
			if (c.g8(g_justLoaded)) {
				if (c.g8(g_musicType) != 1) {
					if (c.g8(g_musicType) != 3) {
						if (c.g8(g_musicType) != 5) {
							if (c.g8(g_musicType) == 2) {
								musicLoad(c, 0x1, resource(5, 136957));
								musicLoad(c, 0x2, resource(5, 255023));
							} else {
								if (c.g8(g_musicType) == 4) {
									musicLoad(c, 0x1, resource(5, 136957));
									musicLoad(c, 0x2, resource(5, 255023));
								}
							}
						} else {
							musicLoad(c, 0x1, resource(5, 136957));
							musicLoad(c, 0x2, resource(5, 255023));
						}
					} else {
						musicLoad(c, 0x1, resource(5, 428341));
						musicLoad(c, 0x2, resource(5, 540982));
					}
				} else {
					musicLoad(c, 0x1, resource(5, 1027930));
					musicLoad(c, 0x2, resource(5, 1093576));
				}
				c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
			}
		}
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x2F09), 0x12, 0x1, {0x73, 0xCF, 0xD9, 0x128}, 0x1, {0x123, 0x139}, 0x66); // "Schlucht"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::USE, 0x0}}, codeStr(c, SEG, 0x2F12), 0x13, 0x1, {0x172, 0x2, 0x1A5, 0x29}, 0x1, {0x152, 0x139}, 0xFF88); // "Fahrzeug"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x2F1B), 0x14, 0x1, {0xBB, 0x133, 0x1E3, 0x155}, 0x0, {0x7B, 0x141}, 0x1); // "Felsbrücke"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x2F26), 0x15, 0x1, {0x6E, 0x11, 0xD9, 0x7B}, 0x1, {0x123, 0x139}, 0x77); // "Himmel"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x2F2D), 0x16, 0x1, {0x100, 0x4A, 0x15C, 0x129}, 0x1, {0x152, 0x139}, 0x77); // "Felsen"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x2F34), 0x17, 0x2, {0x1F3, 0xBF, 0x27F, 0x136}, 0x1, {0x238, 0xE6}, 0x77); // "Tunnel"
	defineHotspot(c, {}, codeStr(c, SEG, 0x2F34), 0x18, 0x2, {0x0, 0x5E, 0x4B, 0x13B}, 0x1, {0x1C, 0x142}, 0x66); // "Tunnel"
	c.s16(g_depthBands, 0x3E7);
	c.s16(g_depthBands + 4, 0x123);
	c.s16(g_depthBands + 8, 0x0);
	c.s16(g_scaleBands + 8, 0x0);
	c.s16(g_scaleBands + 6, 0xDC);
	c.s16(g_scaleBands + 4, 0x118);
	c.s16(g_scaleBands + 2, 0x118);
	c.s16(g_scaleBands, 0x15E);
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	if (c.argB(6)) {
		if (!c.g8(g_justLoaded)) {
			c.callFar(22, 0x737B, Args().w(0x32).w(0x145).w(0x22)); // SetHeroEntryWalk
		}
	}
	c.s8(g_drawMode, 3);
	c.s8(g_shadeZonesOn, 1);
	c.callFar(22, 0x73B7, Args().p(c.ds(g_shadeZone4)).w(0x32)); // BuildShadeTable
	c.callFar(22, 0x73B7, Args().p(c.ds(g_shadeZone3)).w(0x23)); // BuildShadeTable
	c.callFar(22, 0x73B7, Args().p(c.ds(g_shadeZone5)).w(0x14)); // BuildShadeTable
	c.callFar(24, 0x53FA, Args().w(0x1).w(0x0).w(0x9F).w(0x42).w(0xDC).w(0x5)); // DefineShadeZone
	c.callFar(24, 0x53FA, Args().w(0x2).w(0x0).w(0xDD).w(0x42).w(0x130).w(0x3)); // DefineShadeZone
	c.callFar(24, 0x53FA, Args().w(0x3).w(0x209).w(0xE3).w(0x266).w(0x118).w(0x5)); // DefineShadeZone
	c.callFar(24, 0x53FA, Args().w(0x4).w(0x209).w(0x119).w(0x266).w(0x138).w(0x3)); // DefineShadeZone
	c.callFar(24, 0x552F, Args().w(0x3)); // SelectShadeTable
}

// procedure Room06Objects   (18:2C6F), derived by tools/derive_setup.py
void Room06Objects(Ctx &c) {
	constexpr int SEG = 18;
	if (c.argB(6)) {
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			objectInit(c, c.ds(g_hero), {0x1CC, 0xB9}, 0x1451F, 0x44, 0x4, 0x4, 0x1, 0x0);
		}
		if (c.g8(g_firstRoom)) {
			if (c.g8(g_musicType) != 1) {
				if (c.g8(g_musicType) != 3) {
					if (c.g8(g_musicType) != 5) {
						if (c.g8(g_musicType) == 2) {
							musicLoad(c, 0x1, resource(5, 136957));
							musicLoad(c, 0x2, resource(5, 255023));
						} else {
							if (c.g8(g_musicType) == 4) {
								musicLoad(c, 0x1, resource(5, 136957));
								musicLoad(c, 0x2, resource(5, 255023));
							}
						}
					} else {
						musicLoad(c, 0x1, resource(5, 136957));
						musicLoad(c, 0x2, resource(5, 255023));
					}
				} else {
					musicLoad(c, 0x1, resource(5, 428341));
					musicLoad(c, 0x2, resource(5, 540982));
				}
			} else {
				musicLoad(c, 0x1, resource(5, 1027930));
				musicLoad(c, 0x2, resource(5, 1093576));
			}
			c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
		} else {
			if (c.g8(g_justLoaded)) {
				if (c.g8(g_musicType) != 1) {
					if (c.g8(g_musicType) != 3) {
						if (c.g8(g_musicType) != 5) {
							if (c.g8(g_musicType) == 2) {
								musicLoad(c, 0x1, resource(5, 136957));
								musicLoad(c, 0x2, resource(5, 255023));
							} else {
								if (c.g8(g_musicType) == 4) {
									musicLoad(c, 0x1, resource(5, 136957));
									musicLoad(c, 0x2, resource(5, 255023));
								}
							}
						} else {
							musicLoad(c, 0x1, resource(5, 136957));
							musicLoad(c, 0x2, resource(5, 255023));
						}
					} else {
						musicLoad(c, 0x1, resource(5, 428341));
						musicLoad(c, 0x2, resource(5, 540982));
					}
				} else {
					musicLoad(c, 0x1, resource(5, 1027930));
					musicLoad(c, 0x2, resource(5, 1093576));
				}
				c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
			}
		}
		sampleLoad(c, 0x1, resource(5, 1477474), 0x3B07);
		sampleLoad(c, 0x2, resource(5, 1540024), 0x1770);
		sampleLoad(c, 0x3, resource(5, 1508659), 0x2B67);
		sampleLoad(c, 0x4, resource(5, 1208261), 0x2B67);
	}
	if (c.g8(g_flags + flag::ROOM6_INNER_AIRLOCK_DOOR_OPEN)) {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::CLOSE, 0x2}}, codeStr(c, SEG, 0x2C59), 0x12, 0x1, {0x4C, 0x9B, 0x7B, 0xF4}, 0x1, {0x74, 0xFB}, 0x66); // "Innentür"
	} else {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::OPEN, 0x3}}, codeStr(c, SEG, 0x2C59), 0x12, 0x1, {0x4C, 0x9B, 0x7B, 0xF4}, 0x1, {0x74, 0xFB}, 0x66); // "Innentür"
	}
	if (c.g8(g_flags + flag::ROOM6_OUTER_AIRLOCK_DOOR_OPEN)) {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::CLOSE, 0x2}}, codeStr(c, SEG, 0x2C62), 0x13, 0x1, {0x1E0, 0x5C, 0x20D, 0xAE}, 0x1, {0x1CC, 0xB9}, 0xFF88); // "Außentür"
	} else {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::OPEN, 0x3}}, codeStr(c, SEG, 0x2C62), 0x13, 0x1, {0x1E0, 0x5C, 0x20D, 0xAE}, 0x1, {0x1CC, 0xB9}, 0xFF88); // "Außentür"
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TURN, 0x0}, {verb::TAKE, 0x1}}, codeStr(c, SEG, 0x2C6B), 0x14, 0x1, {0x113, 0x73, 0x153, 0xB8}, 0x1, {0x135, 0xD2}, 0x77); // "Rad"
	c.s16(g_depthBands + 4, 0x3E7);
	c.s16(g_depthBands + 8, 0x0);
	c.s16(g_scaleBands + 4, 0x0);
	c.s8(g_drawMode, 0);
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	if (c.g8(g_flags + flag::ROOM6_OUTER_AIRLOCK_DOOR_OPEN)) {
		placeAnimObject(c, 0x4, {0x1DE, 0x55}, 0x9, resource(1, 470036), 0x0);
	}
	if (c.g8(g_flags + flag::ROOM6_INNER_AIRLOCK_DOOR_OPEN)) {
		placeAnimObject(c, 0x4, {0x48, 0x96}, 0x9, resource(1, 490404), 0x0);
	}
}

// procedure Room07Objects   (18:271F), derived by tools/derive_setup.py
void Room07Objects(Ctx &c) {
	constexpr int SEG = 18;
	auto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x26CE, l); };
	if (c.argB(6)) {
		spriteSetLoad(c, c.ds(g_objects + 4 * obj::SIZE), resource(1, 410454), 0x0);
		objectInit(c, c.ds(g_objects + 4 * obj::SIZE), {0x2A, 0x8D}, 0x0, 0x1, 0x5, 0x4, 0x1, 0x1);
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 4 * obj::SIZE)).w(0x1).w(0xFFFF)); // ObjectSetLoopAnim
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			if (c.g8(g_prevRoom) != room::R08_COMMANDER_OFFICE) {
				if (c.g8(g_prevRoom) != room::R06_AIRLOCK) {
					objectInit(c, c.ds(g_hero), {0x27F, 0x168}, 0x1451F, 0x55, 0x4, 0x4, 0x1, 0x0);
					c.callFar(22, 0x737B, Args().w(0x130).w(0x14B).w(0x33)); // SetHeroEntryWalk
					say({0x26A6}); // "Wau ! Das sind ja vielleicht Höhlen...!"
					c.s8(g_entrySayPending, 1);
					c.s8(g_firstRoom, 1);
				} else {
					objectInit(c, c.ds(g_hero), {0x27F, 0x168}, 0x1451F, 0x55, 0x4, 0x4, 0x1, 0x0);
					c.callFar(22, 0x737B, Args().w(0x130).w(0x14B).w(0x33)); // SetHeroEntryWalk
					say({0x26A6}); // "Wau ! Das sind ja vielleicht Höhlen...!"
					c.s8(g_entrySayPending, 1);
					c.s8(g_firstRoom, 1);
				}
			} else {
				objectInit(c, c.ds(g_hero), {0x21D, 0x156}, 0x1451F, 0x33, 0x4, 0x4, 0x1, 0x0);
			}
		}
		if (c.g8(g_firstRoom)) {
			if (c.g8(g_musicType) != 1) {
				if (c.g8(g_musicType) != 3) {
					if (c.g8(g_musicType) != 5) {
						if (c.g8(g_musicType) == 2) {
							musicLoad(c, 0x1, resource(5, 92671));
							musicLoad(c, 0x2, RES_NONE);
						} else {
							if (c.g8(g_musicType) == 4) {
								musicLoad(c, 0x1, resource(5, 92671));
								musicLoad(c, 0x2, RES_NONE);
							}
						}
					} else {
						musicLoad(c, 0x1, resource(5, 92671));
						musicLoad(c, 0x2, RES_NONE);
					}
				} else {
					musicLoad(c, 0x1, resource(5, 384016));
					musicLoad(c, 0x2, RES_NONE);
				}
			} else {
				musicLoad(c, 0x1, resource(5, 1142402));
				musicLoad(c, 0x2, RES_NONE);
			}
			c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
		} else {
			if (c.g8(g_justLoaded)) {
				if (c.g8(g_musicType) != 1) {
					if (c.g8(g_musicType) != 3) {
						if (c.g8(g_musicType) != 5) {
							if (c.g8(g_musicType) == 2) {
								musicLoad(c, 0x1, resource(5, 92671));
								musicLoad(c, 0x2, RES_NONE);
							} else {
								if (c.g8(g_musicType) == 4) {
									musicLoad(c, 0x1, resource(5, 92671));
									musicLoad(c, 0x2, RES_NONE);
								}
							}
						} else {
							musicLoad(c, 0x1, resource(5, 92671));
							musicLoad(c, 0x2, RES_NONE);
						}
					} else {
						musicLoad(c, 0x1, resource(5, 384016));
						musicLoad(c, 0x2, RES_NONE);
					}
				} else {
					musicLoad(c, 0x1, resource(5, 1142402));
					musicLoad(c, 0x2, RES_NONE);
				}
				c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
			}
		}
		sampleLoad(c, 0x1, resource(5, 1189981), 0x2B67);
		sampleLoad(c, 0x2, resource(5, 1542438), 0x2B67);
		sampleLoad(c, 0x3, resource(5, 1199906), 0x2B67);
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x26CF), 0x12, 0x1, {0x0, 0x5C, 0x38, 0xEA}, 0x1, {0x58, 0x100}, 0x66); // "Gang"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x26D4), 0x13, 0x1, {0x1B6, 0x6B, 0x27F, 0x138}, 0x1, {0x1D8, 0x14E}, 0xFF88); // "Häuschen"
	if (c.g8(g_flags + flag::DRAGON_AT_PLATFORM)) {
		defineHotspot(c, {}, codeStr(c, SEG, 0x26DD), 0x14, 0x1, {0x109, 0xA6, 0x1A9, 0xDE}, 0x1, {0xB2, 0x115}, 0x21); // "Drachen"
	} else {
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x26E5), 0x14, 0x1, {0xDA, 0x9F, 0x14E, 0x10A}, 0x1, {0x71, 0xFE}, 0xFF88); // "Plattform"
	}
	if (c.g8(g_flags + flag::ROOM7_DOOR_OPEN)) {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::CLOSE, 0x0}}, codeStr(c, SEG, 0x26EF), 0x15, 0x1, {0x1FF, 0xE4, 0x241, 0x14C}, 0x1, {0x21D, 0x156}, 0x77); // "Tür"
	} else {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::OPEN, 0x0}}, codeStr(c, SEG, 0x26EF), 0x15, 0x1, {0x1FF, 0xE4, 0x241, 0x14C}, 0x1, {0x21D, 0x156}, 0x77); // "Tür"
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x26F3), 0x16, 0x1, {0x168, 0xCF, 0x192, 0x117}, 0x1, {0x173, 0x129}, 0x77); // "Tal"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x26F7), 0x17, 0x1, {0x16E, 0x10C, 0x179, 0x11A}, 0x1, {0x162, 0x12C}, 0xFF88); // "Blümchen"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x2700), 0x18, 0x1, {0x23, 0x10D, 0x6D, 0x156}, 0x1, {0xA9, 0x158}, 0x44); // "Skulptur"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TALK_TO, 0x0}}, codeStr(c, SEG, 0x2709), 0x19, 0x1, {0x24, 0x90, 0x44, 0xEC}, 0x1, {0x58, 0x100}, 0x66); // "Wachmann"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x2712), 0x1A, 0x2, {0xC7, 0x32, 0x129, 0x78}, 0x1, {0x71, 0xFE}, 0xFF88); // "Stützpfeiler"
	c.s16(g_depthBands + 4, 0x3E7);
	c.s16(g_depthBands + 8, 0x0);
	c.s16(g_scaleBands + 4, 0x0);
	c.s16(g_scaleBands + 2, 0x156);
	c.s16(g_scaleBands, 0x190);
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	c.s8(g_drawMode, 3);
	c.callFar(22, 0x73B7, Args().p(c.ds(g_shadow)).w(0x34)); // BuildShadeTable
	if (c.g8(g_flags + flag::ROOM7_FLOWER_PICKED)) {
		placeAnim(c, {0x169, 0x109}, 0x9, resource(1, 168992), 0x17);
	}
	if (c.g8(g_flags + flag::ROOM7_DOOR_OPEN)) {
		placeAnimObject(c, 0x4, {0x1FD, 0xD9}, 0x9, resource(1, 436980), 0x0);
	}
	if (c.g8(g_flags + flag::DRAGON_AT_PLATFORM)) {
		if (c.g8(g_flags + flag::ROOM7_DRAGON_LANDING_SEQ_SHOWN)) {
			placeAnim(c, {0x106, 0xA4}, 0x9, resource(1, 1331547), 0x0);
		} else {
			seqSetup1(c, {0x7E, 0x1E}, resource(6, 1923638), 0x0, 0x1, 0x1, {0x106, 0xA4}, 0x9, resource(1, 1331547), 0x0, 0x0, 0x0, 0x1);
			c.s8(g_flags + flag::ROOM7_DRAGON_LANDING_SEQ_SHOWN, 1);
		}
	}
}

// procedure Room08Objects   (18:23B6), derived by tools/derive_setup.py
void Room08Objects(Ctx &c) {
	constexpr int SEG = 18;
	if (c.argB(6)) {
		spriteSetLoad(c, c.ds(g_objects + 4 * obj::SIZE), resource(1, 218261), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 5 * obj::SIZE), resource(1, 232966), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 5 * obj::SIZE), resource(1, 262616), 0x3);
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			objectInit(c, c.ds(g_hero), {0x85, 0x12F}, 0x1451F, 0x1, 0x4, 0x4, 0x0, 0x0);
		}
		objectInit(c, c.ds(g_objects + 4 * obj::SIZE), {0x165, 0xBF}, 0x0, 0x1, 0x9, 0x4, 0x1, 0x1);
		objectInit(c, c.ds(g_objects + 5 * obj::SIZE), {0x1B0, 0xCD}, 0x0, 0x1, 0x9, 0x4, 0x1, 0x1);
		c.callFar(24, 0x4D6B, Args().p(c.ds(g_objects + 4 * obj::SIZE)).w(0x3).w(0x23)); // ObjectSetAnimMode8
		c.callFar(24, 0x4D6B, Args().p(c.ds(g_objects + 5 * obj::SIZE)).w(0x6).w(0x5)); // ObjectSetAnimMode8
		c.s8(g_hero + obj::LAYER, 255);
		if (c.g8(g_firstRoom)) {
			if (c.g8(g_musicType) != 1) {
				if (c.g8(g_musicType) != 3) {
					if (c.g8(g_musicType) != 5) {
						if (c.g8(g_musicType) == 2) {
							musicLoad(c, 0x1, resource(5, 92671));
							musicLoad(c, 0x2, RES_NONE);
						} else {
							if (c.g8(g_musicType) == 4) {
								musicLoad(c, 0x1, resource(5, 92671));
								musicLoad(c, 0x2, RES_NONE);
							}
						}
					} else {
						musicLoad(c, 0x1, resource(5, 92671));
						musicLoad(c, 0x2, RES_NONE);
					}
				} else {
					musicLoad(c, 0x1, resource(5, 384016));
					musicLoad(c, 0x2, RES_NONE);
				}
			} else {
				musicLoad(c, 0x1, resource(5, 1142402));
				musicLoad(c, 0x2, RES_NONE);
			}
			c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
		} else {
			if (c.g8(g_justLoaded)) {
				if (c.g8(g_musicType) != 1) {
					if (c.g8(g_musicType) != 3) {
						if (c.g8(g_musicType) != 5) {
							if (c.g8(g_musicType) == 2) {
								musicLoad(c, 0x1, resource(5, 92671));
								musicLoad(c, 0x2, RES_NONE);
							} else {
								if (c.g8(g_musicType) == 4) {
									musicLoad(c, 0x1, resource(5, 92671));
									musicLoad(c, 0x2, RES_NONE);
								}
							}
						} else {
							musicLoad(c, 0x1, resource(5, 92671));
							musicLoad(c, 0x2, RES_NONE);
						}
					} else {
						musicLoad(c, 0x1, resource(5, 384016));
						musicLoad(c, 0x2, RES_NONE);
					}
				} else {
					musicLoad(c, 0x1, resource(5, 1142402));
					musicLoad(c, 0x2, RES_NONE);
				}
				c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
			}
		}
		sampleLoad(c, 0x1, resource(5, 1792909), 0x2B67);
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TALK_TO, 0x0}}, codeStr(c, SEG, 0x2380), 0x12, 0x1, {0x1C3, 0xCF, 0x208, 0x158}, 0x1, {0x85, 0x12F}, 0x22); // "Drakken"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x2388), 0x13, 0x1, {0x229, 0x3C, 0x279, 0xB5}, 0x1, {0x85, 0x12F}, 0x22); // "Portrait"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TALK_TO, 0x0}}, codeStr(c, SEG, 0x2391), 0x14, 0x1, {0x158, 0xC1, 0x18B, 0x11E}, 0x1, {0x85, 0x12F}, 0x22); // "Mädchen"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x2399), 0x15, 0x1, {0x33, 0xA1, 0x9B, 0x12F}, 0x1, {0x85, 0x12F}, 0x22); // "Tür"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x239D), 0x16, 0x1, {0xD7, 0x9F, 0xEE, 0xF6}, 0x1, {0x85, 0x12F}, 0x22); // "Lasergewehr"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x23A9), 0x17, 0x1, {0x13F, 0x12D, 0x163, 0x148}, 0x1, {0x85, 0x12F}, 0x22); // "Laserpistole"
	c.s16(g_depthBands + 4, 0x3E7);
	c.s16(g_depthBands + 8, 0x0);
	c.s16(g_scaleBands, 0x0);
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	c.s8(g_drawMode, 0);
}

// procedure Room09Objects   (18:1BBC), derived by tools/derive_setup.py
void Room09Objects(Ctx &c) {
	constexpr int SEG = 18;
	if (c.argB(6)) {
		spriteSetLoad(c, c.ds(g_objects + 4 * obj::SIZE), resource(1, 427576), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 5 * obj::SIZE), resource(1, 1214095), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 6 * obj::SIZE), resource(1, 1242707), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 7 * obj::SIZE), resource(1, 174549), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 8 * obj::SIZE), resource(1, 1259759), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 9 * obj::SIZE), resource(1, 225508), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 10 * obj::SIZE), resource(1, 1264096), 0x0);
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			objectInit(c, c.ds(g_hero), {0x13C, 0xBE}, 0x1451F, 0x11, 0x4, 0x4, 0x0, 0x0);
		}
		objectInit(c, c.ds(g_objects + 4 * obj::SIZE), {0xE6, 0x7}, 0x0, 0x1, 0x9, 0x4, 0x1, 0x1);
		objectInit(c, c.ds(g_objects + 5 * obj::SIZE), {0x17B, 0x2D}, 0x0, 0x1, 0x9, 0x4, 0x1, 0x1);
		objectInit(c, c.ds(g_objects + 6 * obj::SIZE), {0x1D4, 0x8}, 0x0, 0x1, 0x9, 0x4, 0x1, 0x1);
		objectInit(c, c.ds(g_objects + 7 * obj::SIZE), {0x1F5, 0x67}, 0x0, 0x1, 0x9, 0x4, 0x1, 0x1);
		objectInit(c, c.ds(g_objects + 8 * obj::SIZE), {0x1A1, 0x74}, 0x0, 0x1, 0x9, 0x4, 0x1, 0x1);
		objectInit(c, c.ds(g_objects + 9 * obj::SIZE), {0x15A, 0xA5}, 0x0, 0x1, 0x9, 0x4, 0x1, 0x1);
		objectInit(c, c.ds(g_objects + 10 * obj::SIZE), {0x19B, 0x19}, 0x0, 0x1, 0x9, 0x4, 0x1, 0x1);
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 4 * obj::SIZE)).w(0x1).w(0xFFFF)); // ObjectSetLoopAnim
		c.callFar(24, 0x4DFD, Args().w(0x1).w(0x96).w(0x1).w(0x1).w(0x1).w(0x2).w(0x3).w(0x4).w(0x5).w(0x6).w(0x6).w(0x6).w(0x6).w(0x7).w(0x7).w(0x7).w(0x7).w(0x7).w(0x8).w(0x9).w(0xA).w(0xB).w(0xC).w(0xD).w(0xE).w(0xD).w(0xE).w(0xD).w(0xE).w(0xD).w(0xE).w(0xD).w(0xE).w(0xD).w(0xE).w(0xD).w(0xE).w(0xD).w(0xE).w(0xD).w(0xE).w(0xD).w(0xE).w(0xD).w(0xE).w(0xC).w(0xB).w(0xA).w(0x9).w(0x8).w(0x7).w(0xF).w(0x10).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(c.ds(g_objects + 5 * obj::SIZE)).w(0x2)); // ObjectSetRandomSequence
		c.callFar(24, 0x4DFD, Args().w(0x2).w(0xFA).w(0x1).w(0x2).w(0x2).w(0x2).w(0x2).w(0x3).w(0x4).w(0x5).w(0x3).w(0x3).w(0x5).w(0x5).w(0x5).w(0x5).w(0x5).w(0x5).w(0x5).w(0x5).w(0x5).w(0x5).w(0x3).w(0x3).w(0x5).w(0x5).w(0x5).w(0x5).w(0x5).w(0x5).w(0x3).w(0x3).w(0x5).w(0x5).w(0x3).w(0x2).w(0x2).w(0x6).w(0x6).w(0x6).w(0x1).w(0x7).w(0x7).w(0x7).w(0x1).w(0x1).w(0x1).w(0x1).w(0x7).w(0x7).w(0x7).w(0x1).w(0x1).w(0x1).w(0x1).w(0x1).w(0x1).w(0x8).w(0x8).w(0x8).w(0x8).w(0x8).w(0x8).w(0x8).w(0x8).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(c.ds(g_objects + 6 * obj::SIZE)).w(0x2)); // ObjectSetRandomSequence
		c.callFar(24, 0x4DFD, Args().w(0x3).w(0x1C2).w(0x1).w(0x2).w(0x1).w(0x2).w(0x1).w(0x2).w(0x1).w(0x2).w(0x1).w(0x2).w(0x1).w(0x2).w(0x1).w(0x2).w(0x1).w(0x2).w(0x1).w(0x2).w(0x1).w(0x2).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(c.ds(g_objects + 7 * obj::SIZE)).w(0x2)); // ObjectSetRandomSequence
		c.callFar(24, 0x4DFD, Args().w(0x4).w(0xFA).w(0x1).w(0x1).w(0x2).w(0x2).w(0x2).w(0x2).w(0x1).w(0x3).w(0x3).w(0x1).w(0x1).w(0x3).w(0x3).w(0x1).w(0x1).w(0x3).w(0x3).w(0x1).w(0x1).w(0x1).w(0x1).w(0x6).w(0x5).w(0x5).w(0x4).w(0x5).w(0x5).w(0x4).w(0x5).w(0x5).w(0x4).w(0x4).w(0x4).w(0x4).w(0x6).w(0x1).w(0x1).w(0x1).w(0x1).w(0x1).w(0x1).w(0x1).w(0x7).w(0x7).w(0x7).w(0x7).w(0x7).w(0x7).w(0x7).w(0x7).w(0x7).w(0x7).w(0x7).w(0x7).w(0x7).w(0x7).w(0x7).w(0x7).w(0x7).w(0x7).w(0x7).w(0x7).w(0x7).w(0x7).w(0x7).w(0x7).w(0x7).w(0x7).w(0x7).w(0x7).w(0x7).w(0x7).w(0x7).w(0x7).w(0x7).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).p(c.ds(g_objects + 8 * obj::SIZE)).w(0x2)); // ObjectSetRandomSequence
		c.callFar(24, 0x4DFD, Args().w(0x5).w(0xFA).w(0x1).w(0x2).w(0x2).w(0x2).w(0x2).w(0x2).w(0x2).w(0x2).w(0x2).w(0x2).w(0x2).w(0x2).w(0x2).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(c.ds(g_objects + 9 * obj::SIZE)).w(0x2)); // ObjectSetRandomSequence
		c.callFar(24, 0x4DFD, Args().w(0x6).w(0x12C).w(0x1).w(0x2).w(0x2).w(0x2).w(0x2).w(0x2).w(0x2).w(0x2).w(0x2).w(0x3).w(0x3).w(0x3).w(0x3).w(0x3).w(0x2).w(0x2).w(0x2).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(c.ds(g_objects + 10 * obj::SIZE)).w(0x2)); // ObjectSetRandomSequence
		c.s8(g_hero + obj::LAYER, 255);
		if (!c.g8(g_flags + flag::ROOM9_DRAGON_PILOT_APPEARED)) {
			c.s8(g_objects + 4 * obj::SIZE + obj::LAYER, 255);
		}
		c.s8(g_firstRoom, 1);
		if (c.g8(g_musicType) != 1) {
			if (c.g8(g_musicType) != 3) {
				if (c.g8(g_musicType) != 5) {
					if (c.g8(g_musicType) == 2) {
						musicLoad(c, 0x1, resource(5, 268316));
						musicLoad(c, 0x2, RES_NONE);
					} else {
						if (c.g8(g_musicType) == 4) {
							musicLoad(c, 0x1, resource(5, 268316));
							musicLoad(c, 0x2, RES_NONE);
						}
					}
				} else {
					musicLoad(c, 0x1, resource(5, 268316));
					musicLoad(c, 0x2, RES_NONE);
				}
			} else {
				musicLoad(c, 0x1, resource(5, 554227));
				musicLoad(c, 0x2, RES_NONE);
			}
		} else {
			musicLoad(c, 0x1, resource(5, 1110758));
			musicLoad(c, 0x2, RES_NONE);
		}
		c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
		c.s8(g_actionCountdown, 3);
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x1B9E), 0x12, 0x1, {0x0, 0x63, 0x24C, 0x178}, 0x1, {0x13C, 0xBE}, 0x11); // "Flugdrache"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x1BA9), 0x13, 0x1, {0x57, 0x21, 0x105, 0xEB}, 0x1, {0x13C, 0xBE}, 0x11); // "Aufbau"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TALK_TO, 0x1}}, codeStr(c, SEG, 0x1BB0), 0x14, 0x1, {0x172, 0x7, 0x1FC, 0xCB}, 0x1, {0x13C, 0xBE}, 0x11); // "Leute"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x1BB6), 0x15, 0x1, {0xB8, 0x2, 0xD4, 0x33}, 0x1, {0x13C, 0xBE}, 0x11); // "Pilot"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TALK_TO, 0x1}}, codeStr(c, SEG, 0x1BB0), 0x16, 0x1, {0x13F, 0x8A, 0x1AE, 0xF8}, 0x1, {0x13C, 0xBE}, 0x11); // "Leute"
	c.s16(g_depthBands + 4, 0x3E7);
	c.s16(g_depthBands + 8, 0x0);
	c.s16(g_scaleBands, 0x0);
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	c.s8(g_drawMode, 0);
	if (c.g8(g_flags + flag::ROOM9_DRAGON_PILOT_APPEARED)) {
		placeAnim(c, {0xB6, 0x0}, 0x9, resource(1, 421794), 0x15);
	}
}

// procedure Room0AObjects   (17:3DBD), derived by tools/derive_setup.py
void Room0AObjects(Ctx &c) {
	constexpr int SEG = 17;
	if (c.argB(6)) {
		spriteSetLoad(c, c.ds(g_objects + 4 * obj::SIZE), resource(1, 1265069), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 5 * obj::SIZE), resource(1, 1267200), 0x0);
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			if (c.g8(g_prevRoom) != room::R3E_SHIP_HOLD) {
				objectInit(c, c.ds(g_hero), {0xD1, 0x148}, 0x1451F, 0x22, 0x4, 0x4, 0x1, 0x0);
			} else {
				objectInit(c, c.ds(g_hero), {0xD1, 0x148}, 0x1451F, 0x22, 0x4, 0x4, 0x1, 0x0);
			}
		}
		objectInit(c, c.ds(g_objects + 4 * obj::SIZE), {0x1C, 0xF5}, 0x0, 0x1, 0x9, 0x4, 0x1, 0x0);
		objectInit(c, c.ds(g_objects + 5 * obj::SIZE), {0x11F, 0xE3}, 0x0, 0x1, 0x9, 0x4, 0x1, 0x0);
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 4 * obj::SIZE)).w(0x1).w(0xFFFF)); // ObjectSetLoopAnim
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 5 * obj::SIZE)).w(0x1).w(0xFFFF)); // ObjectSetLoopAnim
		c.s8(g_hero + obj::LAYER, 255);
		c.s8(g_firstRoom, 1);
		if (c.g8(g_musicType) != 1) {
			if (c.g8(g_musicType) != 3) {
				if (c.g8(g_musicType) != 5) {
					if (c.g8(g_musicType) == 2) {
						musicLoad(c, 0x1, resource(5, 74475));
						musicLoad(c, 0x2, RES_NONE);
					} else {
						if (c.g8(g_musicType) == 4) {
							musicLoad(c, 0x1, resource(5, 74475));
							musicLoad(c, 0x2, RES_NONE);
						}
					}
				} else {
					musicLoad(c, 0x1, resource(5, 74475));
					musicLoad(c, 0x2, RES_NONE);
				}
			} else {
				musicLoad(c, 0x1, resource(5, 366715));
				musicLoad(c, 0x2, RES_NONE);
			}
		} else {
			musicLoad(c, 0x1, resource(5, 980628));
			musicLoad(c, 0x2, RES_NONE);
		}
		c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x3DB8), 0x12, 0x1, {0x0, 0x5C, 0x38, 0xEA}, 0x1, {0x58, 0x100}, 0x66); // "Gang"
	c.s16(g_depthBands + 4, 0x3E7);
	c.s16(g_depthBands + 8, 0x0);
	c.s16(g_scaleBands + 4, 0x0);
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	c.s8(g_drawMode, 3);
	c.callFar(22, 0x73B7, Args().p(c.ds(g_shadow)).w(0x34)); // BuildShadeTable
	startDialog(c, dlg::HUSBARUL_ARRIVAL, 0x11, 0x1, 0x0, 0x0, 0x0, 0x0);
	c.s8(g_flags + flag::ROOM0A_FIRST_VISIT, 0);
}

// procedure Room0BObjects   (18:161C), derived by tools/derive_setup.py
void Room0BObjects(Ctx &c) {
	constexpr int SEG = 18;
	if (c.argB(6)) {
		spriteSetLoad(c, c.ds(g_objects + 4 * obj::SIZE), resource(1, 797909), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 5 * obj::SIZE), resource(1, 827941), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 6 * obj::SIZE), resource(1, 830073), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 7 * obj::SIZE), resource(1, 830713), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 8 * obj::SIZE), resource(1, 860685), 0x0);
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			if (c.g8(g_prevRoom) != room::R0C_CELL_101) {
				if (c.g8(g_prevRoom) != room::R0D_CELL_102) {
					if (c.g8(g_prevRoom) != room::R0E_CELL_103) {
						if (c.g8(g_prevRoom) != room::R0F_PRISON_CORRIDOR_GUARD) {
							if (c.g8(g_prevRoom) != room::R3C_NOTICE_BOARD) {
								objectInit(c, c.ds(g_hero), {0x192, 0x124}, 0x1451F, 0x55, 0x2, 0x4, 0x1, 0x0);
							} else {
								objectInit(c, c.ds(g_hero), {0x13F, 0x133}, 0x1451F, 0x77, 0x2, 0x4, 0x1, 0x0);
							}
						} else {
							objectInit(c, c.ds(g_hero), {0x151, 0xE5}, 0x1451F, 0x33, 0x2, 0x4, 0x1, 0x0);
						}
					} else {
						objectInit(c, c.ds(g_hero), {0x13D, 0xD8}, 0x1451F, 0x33, 0x2, 0x4, 0x1, 0x0);
					}
				} else {
					objectInit(c, c.ds(g_hero), {0xEB, 0x129}, 0x1451F, 0x11, 0x2, 0x4, 0x1, 0x0);
				}
			} else {
				objectInit(c, c.ds(g_hero), {0x192, 0x124}, 0x1451F, 0x55, 0x2, 0x4, 0x1, 0x0);
			}
		}
		objectInit(c, c.ds(g_objects + 4 * obj::SIZE), {0x4E, 0x51}, 0x0, 0x1, 0x9, 0x4, 0x1, 0x1);
		objectInit(c, c.ds(g_objects + 5 * obj::SIZE), {0x101, 0x9F}, 0x0, 0x2, 0x9, 0x4, 0x1, 0x1);
		objectInit(c, c.ds(g_objects + 6 * obj::SIZE), {0x120, 0xAE}, 0x0, 0x4, 0x9, 0x4, 0x1, 0x1);
		objectInit(c, c.ds(g_objects + 7 * obj::SIZE), {0x1E8, 0x51}, 0x0, 0x4, 0x9, 0x4, 0x1, 0x1);
		objectInit(c, c.ds(g_objects + 8 * obj::SIZE), {0x168, 0x9F}, 0x0, 0x4, 0x9, 0x4, 0x1, 0x1);
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 4 * obj::SIZE)).w(0x4).w(0x2)); // ObjectSetLoopAnim
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 5 * obj::SIZE)).w(0x4).w(0x2)); // ObjectSetLoopAnim
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 6 * obj::SIZE)).w(0x4).w(0x2)); // ObjectSetLoopAnim
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 7 * obj::SIZE)).w(0x4).w(0x2)); // ObjectSetLoopAnim
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 8 * obj::SIZE)).w(0x4).w(0x2)); // ObjectSetLoopAnim
		if (c.g8(g_prevRoom) < 12) {
			c.s8(g_firstRoom, 1);
		} else {
			if (c.g8(g_prevRoom) > 15) {
				c.s8(g_firstRoom, 1);
			}
		}
		if (c.g8(g_firstRoom)) {
			if (c.g8(g_musicType) != 1) {
				if (c.g8(g_musicType) != 3) {
					if (c.g8(g_musicType) != 5) {
						if (c.g8(g_musicType) == 2) {
							musicLoad(c, 0x1, resource(5, 227148));
							musicLoad(c, 0x2, RES_NONE);
						} else {
							if (c.g8(g_musicType) == 4) {
								musicLoad(c, 0x1, resource(5, 227148));
								musicLoad(c, 0x2, RES_NONE);
							}
						}
					} else {
						musicLoad(c, 0x1, resource(5, 227148));
						musicLoad(c, 0x2, RES_NONE);
					}
				} else {
					musicLoad(c, 0x1, resource(5, 513077));
					musicLoad(c, 0x2, RES_NONE);
				}
			} else {
				musicLoad(c, 0x1, resource(5, 895732));
				musicLoad(c, 0x2, RES_NONE);
			}
			c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
		} else {
			if (c.g8(g_justLoaded)) {
				if (c.g8(g_musicType) != 1) {
					if (c.g8(g_musicType) != 3) {
						if (c.g8(g_musicType) != 5) {
							if (c.g8(g_musicType) == 2) {
								musicLoad(c, 0x1, resource(5, 227148));
								musicLoad(c, 0x2, RES_NONE);
							} else {
								if (c.g8(g_musicType) == 4) {
									musicLoad(c, 0x1, resource(5, 227148));
									musicLoad(c, 0x2, RES_NONE);
								}
							}
						} else {
							musicLoad(c, 0x1, resource(5, 227148));
							musicLoad(c, 0x2, RES_NONE);
						}
					} else {
						musicLoad(c, 0x1, resource(5, 513077));
						musicLoad(c, 0x2, RES_NONE);
					}
				} else {
					musicLoad(c, 0x1, resource(5, 895732));
					musicLoad(c, 0x2, RES_NONE);
				}
				c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
			}
		}
		sampleLoad(c, 0x1, resource(5, 1189981), 0x2B67);
		sampleLoad(c, 0x2, resource(5, 1542438), 0x2B67);
	}
	if (c.g8(g_flags + flag::CELL101_DOOR_CLOSED)) {
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x1603), 0x12, 0x1, {0x193, 0x94, 0x1BA, 0x131}, 0x1, {0x190, 0x133}, 0xFF88); // "Zellentür"
	} else {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::CLOSE, 0x0}}, codeStr(c, SEG, 0x1603), 0x12, 0x1, {0x193, 0x94, 0x1BA, 0x131}, 0x1, {0x190, 0x133}, 0xFF88); // "Zellentür"
	}
	if (c.g8(g_flags + flag::CELL102_DOOR_CLOSED)) {
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x1603), 0x13, 0x1, {0xC7, 0x94, 0xEA, 0x131}, 0x1, {0xEB, 0x133}, 0x66); // "Zellentür"
	} else {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::CLOSE, 0x0}}, codeStr(c, SEG, 0x1603), 0x13, 0x1, {0xC7, 0x94, 0xEA, 0x131}, 0x1, {0xEB, 0x133}, 0x66); // "Zellentür"
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x160D), 0x14, 0x1, {0x151, 0xB0, 0x18B, 0xE2}, 0x1, {0x147, 0xE5}, 0xFF88); // "Gang"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x1612), 0x15, 0x1, {0xA3, 0x16F, 0x1F1, 0x18F}, 0x1, {0x13F, 0x133}, 0x33); // "Amtsstube"
	if (c.g8(g_flags + flag::CELL103_DOOR_CLOSED)) {
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x1603), 0x16, 0x1, {0x136, 0xB2, 0x148, 0xD7}, 0x1, {0x13D, 0xD8}, 0x77); // "Zellentür"
	} else {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::CLOSE, 0x0}}, codeStr(c, SEG, 0x1603), 0x16, 0x1, {0x136, 0xB2, 0x148, 0xD7}, 0x1, {0x13D, 0xD8}, 0x77); // "Zellentür"
	}
	c.s16(g_depthBands, 0x3E7);
	c.s16(g_depthBands + 4, 0xE3);
	c.s16(g_depthBands + 8, 0x0);
	c.s16(g_scaleBands + 0xC, 0x0);
	c.s16(g_scaleBands + 0xA, 0xD9);
	c.s16(g_scaleBands + 8, 0xF7);
	c.s16(g_scaleBands + 6, 0xF7);
	c.s16(g_scaleBands + 4, 0x115);
	c.s16(g_scaleBands + 2, 0x115);
	c.s16(g_scaleBands, 0x132);
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	c.s8(g_drawMode, 0);
	if (!c.g8(g_flags + flag::CELL101_DOOR_CLOSED)) {
		placeAnimObject(c, 0x3, {0x193, 0x91}, 0x9, resource(1, 881659), 0x0);
	}
	if (!c.g8(g_flags + flag::CELL102_DOOR_CLOSED)) {
		placeAnimObject(c, 0x3, {0xC2, 0x91}, 0x9, resource(1, 863313), 0x0);
	}
	if (!c.g8(g_flags + flag::CELL103_DOOR_CLOSED)) {
		placeAnimObject(c, 0x2, {0x134, 0xAF}, 0x9, resource(1, 170237), 0x0);
	}
}

// arguments of 10 calls in Room0CObjects (SampleLoad)
const uint16_t kRoom0CObjectsCalls1[][4] = {
	{0x1, 0x30D, 0x3FA2, 0x2B67}, {0x2, 0x30D, 0x18DD, 0x2B67},
	{0x3, 0x312, 0x79A6, 0x2B67}, {0x4, 0x313, 0x4A84, 0x2775},
	{0x5, 0x313, 0x6039, 0x1388}, {0x6, 0x313, 0x247F, 0x2B67},
	{0x7, 0x315, 0xA41A, 0x2B67}, {0x8, 0x312, 0xC19B, 0x2B67},
	{0x9, 0x312, 0xA80A, 0x2B67}, {0xA, 0x312, 0xB766, 0x2B67},
};

// procedure Room0CObjects   (18:0EDC), derived by tools/derive_setup.py
void Room0CObjects(Ctx &c) {
	constexpr int SEG = 18;
	if (c.argB(6)) {
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			if (c.g8(g_prevRoom) != room::R0B_PRISON_CORRIDOR_FRONT) {
				if (c.g8(g_prevRoom) != room::R15_GUARD_ROOM) {
					objectInit(c, c.ds(g_hero), {0x153, 0x158}, 0x1451F, 0x77, 0x4, 0x4, 0x1, 0x0);
				} else {
					objectInit(c, c.ds(g_hero), {0x1DE, 0x158}, 0x1451F, 0x55, 0x4, 0x4, 0x1, 0x0);
				}
			} else {
				objectInit(c, c.ds(g_hero), {0x18F, 0x131}, 0x1451F, 0x33, 0x4, 0x4, 0x1, 0x0);
			}
		}
		if (c.g8(g_prevRoom) != room::R0B_PRISON_CORRIDOR_FRONT) {
			c.s8(g_firstRoom, 1);
		}
		if (c.g8(g_firstRoom)) {
			if (c.g8(g_musicType) != 1) {
				if (c.g8(g_musicType) != 3) {
					if (c.g8(g_musicType) != 5) {
						if (c.g8(g_musicType) == 2) {
							musicLoad(c, 0x1, resource(5, 227148));
							musicLoad(c, 0x2, RES_NONE);
						} else {
							if (c.g8(g_musicType) == 4) {
								musicLoad(c, 0x1, resource(5, 227148));
								musicLoad(c, 0x2, RES_NONE);
							}
						}
					} else {
						musicLoad(c, 0x1, resource(5, 227148));
						musicLoad(c, 0x2, RES_NONE);
					}
				} else {
					musicLoad(c, 0x1, resource(5, 513077));
					musicLoad(c, 0x2, RES_NONE);
				}
			} else {
				musicLoad(c, 0x1, resource(5, 895732));
				musicLoad(c, 0x2, RES_NONE);
			}
			c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
		} else {
			if (c.g8(g_justLoaded)) {
				if (c.g8(g_musicType) != 1) {
					if (c.g8(g_musicType) != 3) {
						if (c.g8(g_musicType) != 5) {
							if (c.g8(g_musicType) == 2) {
								musicLoad(c, 0x1, resource(5, 227148));
								musicLoad(c, 0x2, RES_NONE);
							} else {
								if (c.g8(g_musicType) == 4) {
									musicLoad(c, 0x1, resource(5, 227148));
									musicLoad(c, 0x2, RES_NONE);
								}
							}
						} else {
							musicLoad(c, 0x1, resource(5, 227148));
							musicLoad(c, 0x2, RES_NONE);
						}
					} else {
						musicLoad(c, 0x1, resource(5, 513077));
						musicLoad(c, 0x2, RES_NONE);
					}
				} else {
					musicLoad(c, 0x1, resource(5, 895732));
					musicLoad(c, 0x2, RES_NONE);
				}
				c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
			}
		}
		for (const auto &e : kRoom0CObjectsCalls1)
			c.callFar(23, 0x2527, Args().w(e[0]).w(e[1]).w(e[2]).w(e[3])); // SampleLoad
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::DIG, 0x1}}, codeStr(c, SEG, 0x0E92), 0x12, 0x1, {0xC2, 0x138, 0x1D0, 0x174}, 0x1, {0x140, 0x14B}, 0x33); // "Boden"
	if (c.g8(g_flags + flag::CELL101_DOOR_CLOSED)) {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::OPEN, 0x5}, {verb::SMASH, 0x1}, {verb::KNOCK_2, 0x0}}, codeStr(c, SEG, 0x0E98), 0x13, 0x1, {0x173, 0xB8, 0x1AB, 0x129}, 0x1, {0x18F, 0x131}, 0x77); // "Zellentür"
	} else {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::CLOSE, 0x0}}, codeStr(c, SEG, 0x0E98), 0x13, 0x1, {0x173, 0xB8, 0x1AB, 0x129}, 0x1, {0x18F, 0x131}, 0x77); // "Zellentür"
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::DESTROY, 0x0}, {verb::ANNIHILATE, 0x0}, {verb::TEAR, 0x0}, {verb::KNOCK_2, 0x0}}, codeStr(c, SEG, 0x0EA2), 0x14, 0x1, {0x0, 0x4E, 0xA4, 0x125}, 0x1, {0xB3, 0x143}, 0x55); // "Wand"
	if (c.g8(g_flags + flag::ROOM0C_KNOCKED_WALL_14)) {
		if (c.g8(g_flags + flag::ROOM0C_KNOCKED_WALL_15)) {
			if (c.g8(g_flags + flag::ROOM0C_KNOCKED_WALL_16)) {
				defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::DESTROY, 0x0}, {verb::ANNIHILATE, 0x0}, {verb::TEAR, 0x0}, {verb::KNOCK_2, 0x0}}, codeStr(c, SEG, 0x0EA2), 0x15, 0x1, {0x1DD, 0x69, 0x27F, 0x134}, 0x1, {0x1E9, 0x158}, 0x11); // "Wand"
			} else {
				defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::DESTROY, 0x0}, {verb::ANNIHILATE, 0x0}, {verb::TEAR, 0x0}, {verb::KNOCK_2, 0x0}}, codeStr(c, SEG, 0x0EA2), 0x15, 0x1, {0x1DD, 0x69, 0x27F, 0x134}, 0x1, {0x1DB, 0x13D}, 0x11); // "Wand"
			}
		} else {
			defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::DESTROY, 0x0}, {verb::ANNIHILATE, 0x0}, {verb::TEAR, 0x0}, {verb::KNOCK_2, 0x0}}, codeStr(c, SEG, 0x0EA2), 0x15, 0x1, {0x1DD, 0x69, 0x27F, 0x134}, 0x1, {0x1DB, 0x13D}, 0x11); // "Wand"
		}
	} else {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::DESTROY, 0x0}, {verb::ANNIHILATE, 0x0}, {verb::TEAR, 0x0}, {verb::KNOCK_2, 0x0}}, codeStr(c, SEG, 0x0EA2), 0x15, 0x1, {0x1DD, 0x69, 0x27F, 0x134}, 0x1, {0x1DB, 0x13D}, 0x11); // "Wand"
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::DESTROY, 0x0}, {verb::ANNIHILATE, 0x0}, {verb::TEAR, 0x0}, {verb::KNOCK_2, 0x0}}, codeStr(c, SEG, 0x0EA2), 0x16, 0x1, {0xC4, 0x7F, 0x16E, 0x127}, 0x1, {0x116, 0x131}, 0x77); // "Wand"
	if (c.g8(g_flags + flag::ROOM0C_BUNK_BROKEN)) {
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0EA7), 0x17, 0x1, {0x48, 0x13E, 0xA4, 0x186}, 0x1, {0xB4, 0x158}, 0x55); // "Pritsche"
	} else {
		if (c.g8(g_flags + flag::ROOM0C_BUNK_FOLDED_UP)) {
			defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::USE, 0x0}, {verb::PULL, 0x0}}, codeStr(c, SEG, 0x0EA7), 0x17, 0x1, {0x3C, 0x108, 0x9C, 0x149}, 0x1, {0xA3, 0x158}, 0x55); // "Pritsche"
		} else {
			defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::USE, 0x0}, {verb::PRESS, 0x0}}, codeStr(c, SEG, 0x0EA7), 0x17, 0x1, {0x3E, 0x129, 0xAB, 0x14B}, 0x1, {0xA3, 0x158}, 0x55); // "Pritsche"
		}
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x0EB0), 0x18, 0x1, {0x61, 0x169, 0x98, 0x177}, (c.g8(g_flags + flag::ROOM0C_BUNK_BROKEN) && c.g8(g_flags + flag::ROOM0C_PLANK_ON_FLOOR)), {0xA3, 0x158}, 0x55); // "Latte"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x0EB6), 0x19, 0x1, {0x15A, 0x121, 0x16E, 0x130}, c.g8(g_flags + flag::ROOM0C_FOOD_BOWL_DELIVERED), {0x14A, 0x131}, 0x11); // "Blechnapf"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x0EC0), 0x1A, 0x1, {0x1B5, 0x13B, 0x1BE, 0x144}, c.g8(g_flags + flag::ROOM0C_SPOON_ON_FLOOR), {0x19A, 0x158}, 0xFF88); // "Löffel"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x0EB6), 0x1B, 0x1, {0x1B2, 0x14F, 0x1C6, 0x157}, c.g8(g_flags + flag::ROOM0C_BOWL_ON_FLOOR), {0x190, 0x158}, 0x11); // "Blechnapf"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x0EC7), 0x1C, 0x1, {0x1DC, 0x142, 0x1EE, 0x14C}, c.g8(g_flags + flag::ROOM0C_PORRIDGE_ON_FLOOR), {0x1E6, 0x156}, 0x77); // "Brei"
	if (c.g8(g_flags + flag::ROOM0C_LOOSE_STONE_FOUND)) {
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0ECC), 0x1D, 0x1, {0x21B, 0x124, 0x244, 0x150}, 0x1, {0x1DE, 0x158}, 0x11); // "Mauerstein"
	}
	if (c.g8(g_flags + flag::ROOM0C_HOLE_HOTSPOT)) {
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0ED7), 0x1D, 0x1, {0x21B, 0x124, 0x244, 0x150}, 0x1, {0x1DE, 0x158}, 0x11); // "Loch"
	}
	c.s16(g_depthBands + 4, 0x3E7);
	c.s16(g_depthBands + 8, 0x0);
	c.s16(g_scaleBands + 4, 0x0);
	c.s16(g_scaleBands + 2, 0x131);
	c.s16(g_scaleBands, 0x157);
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	c.s8(g_drawMode, 0);
	if (c.g8(g_flags + flag::ROOM0C_BUNK_BROKEN)) {
		placeAnimObject(c, 0x2, {0x33, 0x107}, 0x9, resource(1, 628722), 0x0);
	}
	if (c.g8(g_flags + flag::ROOM0C_BUNK_FOLDED_UP)) {
		placeAnimObject(c, 0x3, {0x3A, 0x107}, 0x9, resource(1, 539220), 0x0);
	}
	if (c.g8(g_flags + flag::ROOM0C_FOOD_BOWL_DELIVERED)) {
		placeAnim(c, {0x15A, 0x121}, 0x9, resource(1, 169894), 0x0);
	}
	if (!c.g8(g_flags + flag::CELL101_DOOR_CLOSED)) {
		placeAnimObject(c, 0x4, {0x16F, 0xAA}, 0x9, resource(1, 665722), 0x0);
	}
	if (c.g8(g_flags + flag::ROOM0C_BOWL_ON_FLOOR)) {
		placeAnim(c, {0x1B0, 0x139}, 0x9, resource(1, 172397), 0x0);
		if (!c.g8(g_flags + flag::ROOM0C_BOWL_ON_FLOOR)) {
			placeAnim(c, {0x1B0, 0x14D}, 0x9, resource(1, 420907), 0x1B);
		}
		if (!c.g8(g_flags + flag::ROOM0C_PORRIDGE_ON_FLOOR)) {
			placeAnim(c, {0x1DA, 0x140}, 0x9, resource(1, 421442), 0x1C);
		}
		if (!c.g8(g_flags + flag::ROOM0C_SPOON_ON_FLOOR)) {
			placeAnim(c, {0x1B3, 0x139}, 0x9, resource(1, 421239), 0x1A);
		}
	} else {
		if (c.g8(g_flags + flag::ROOM0C_PORRIDGE_ON_FLOOR)) {
			placeAnim(c, {0x1B0, 0x139}, 0x9, resource(1, 172397), 0x0);
			if (!c.g8(g_flags + flag::ROOM0C_BOWL_ON_FLOOR)) {
				placeAnim(c, {0x1B0, 0x14D}, 0x9, resource(1, 420907), 0x1B);
			}
			if (!c.g8(g_flags + flag::ROOM0C_PORRIDGE_ON_FLOOR)) {
				placeAnim(c, {0x1DA, 0x140}, 0x9, resource(1, 421442), 0x1C);
			}
			if (!c.g8(g_flags + flag::ROOM0C_SPOON_ON_FLOOR)) {
				placeAnim(c, {0x1B3, 0x139}, 0x9, resource(1, 421239), 0x1A);
			}
		} else {
			if (c.g8(g_flags + flag::ROOM0C_SPOON_ON_FLOOR)) {
				placeAnim(c, {0x1B0, 0x139}, 0x9, resource(1, 172397), 0x0);
				if (!c.g8(g_flags + flag::ROOM0C_BOWL_ON_FLOOR)) {
					placeAnim(c, {0x1B0, 0x14D}, 0x9, resource(1, 420907), 0x1B);
				}
				if (!c.g8(g_flags + flag::ROOM0C_PORRIDGE_ON_FLOOR)) {
					placeAnim(c, {0x1DA, 0x140}, 0x9, resource(1, 421442), 0x1C);
				}
				if (!c.g8(g_flags + flag::ROOM0C_SPOON_ON_FLOOR)) {
					placeAnim(c, {0x1B3, 0x139}, 0x9, resource(1, 421239), 0x1A);
				}
			}
		}
	}
	if (c.g8(g_flags + flag::ROOM0C_HOLE_BROKEN_GFX)) {
		placeAnim(c, {0x1DC, 0x11E}, 0x1, resource(1, 1305382), 0x0);
		c.callFar(5, 0x20CE, Args().w(0x85E).w(0xCCA0)); // LoadMask
	}
}

// procedure Room0DObjects   (18:09D4), derived by tools/derive_setup.py
void Room0DObjects(Ctx &c) {
	constexpr int SEG = 18;
	if (c.argB(6)) {
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			if (c.g8(g_prevRoom) == room::R0B_PRISON_CORRIDOR_FRONT) {
				objectInit(c, c.ds(g_hero), {0x13D, 0x12E}, 0x1451F, 0x33, 0x4, 0x4, 0x1, 0x0);
			} else {
				if (c.g8(g_prevRoom) != room::R0F_PRISON_CORRIDOR_GUARD) {
					objectInit(c, c.ds(g_hero), {0x13D, 0x12E}, 0x1451F, 0x33, 0x4, 0x4, 0x1, 0x0);
				} else {
					objectInit(c, c.ds(g_hero), {0x13D, 0x12E}, 0x1451F, 0x33, 0x4, 0x4, 0x1, 0x0);
				}
			}
			if (c.g8(g_flags + flag::HERO_ARRESTED_PENDING_CELL)) {
				objectInit(c, c.ds(g_hero), {0xE1, 0x15E}, 0x1451F, 0xFF88, 0x4, 0x4, 0x1, 0x0);
			}
		}
		if (c.g8(g_prevRoom) != room::R0B_PRISON_CORRIDOR_FRONT) {
			if (c.g8(g_prevRoom) != room::R0F_PRISON_CORRIDOR_GUARD) {
				c.s8(g_firstRoom, 1);
			}
		}
		if (c.g8(g_firstRoom)) {
			if (c.g8(g_musicType) != 1) {
				if (c.g8(g_musicType) != 3) {
					if (c.g8(g_musicType) != 5) {
						if (c.g8(g_musicType) == 2) {
							musicLoad(c, 0x1, resource(5, 227148));
							musicLoad(c, 0x2, RES_NONE);
						} else {
							if (c.g8(g_musicType) == 4) {
								musicLoad(c, 0x1, resource(5, 227148));
								musicLoad(c, 0x2, RES_NONE);
							}
						}
					} else {
						musicLoad(c, 0x1, resource(5, 227148));
						musicLoad(c, 0x2, RES_NONE);
					}
				} else {
					musicLoad(c, 0x1, resource(5, 513077));
					musicLoad(c, 0x2, RES_NONE);
				}
			} else {
				musicLoad(c, 0x1, resource(5, 895732));
				musicLoad(c, 0x2, RES_NONE);
			}
			c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
		} else {
			if (c.g8(g_justLoaded)) {
				if (c.g8(g_musicType) != 1) {
					if (c.g8(g_musicType) != 3) {
						if (c.g8(g_musicType) != 5) {
							if (c.g8(g_musicType) == 2) {
								musicLoad(c, 0x1, resource(5, 227148));
								musicLoad(c, 0x2, RES_NONE);
							} else {
								if (c.g8(g_musicType) == 4) {
									musicLoad(c, 0x1, resource(5, 227148));
									musicLoad(c, 0x2, RES_NONE);
								}
							}
						} else {
							musicLoad(c, 0x1, resource(5, 227148));
							musicLoad(c, 0x2, RES_NONE);
						}
					} else {
						musicLoad(c, 0x1, resource(5, 513077));
						musicLoad(c, 0x2, RES_NONE);
					}
				} else {
					musicLoad(c, 0x1, resource(5, 895732));
					musicLoad(c, 0x2, RES_NONE);
				}
				c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
			}
		}
		sampleLoad(c, 0x1, resource(5, 1189981), 0x2B67);
		sampleLoad(c, 0x2, resource(5, 1542438), 0x2B67);
		sampleLoad(c, 0x3, resource(5, 1595908), 0x2775);
		sampleLoad(c, 0x4, resource(5, 1554314), 0x2B67);
		sampleLoad(c, 0x5, resource(5, 1558246), 0x2B67);
	}
	if (c.g8(g_flags + flag::HERO_ARRESTED_PENDING_CELL)) {
		if (!c.g8(g_justLoaded)) {
			c.s8(g_flags + flag::CELL102_DOOR_CLOSED, 1);
		}
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::DIG, 0x1}}, codeStr(c, SEG, 0x0985), 0x12, 0x1, {0xCA, 0x148, 0x1B9, 0x17C}, 0x1, {0x12E, 0x14C}, 0x33); // "Boden"
	if (c.g8(g_flags + flag::CELL102_DOOR_CLOSED)) {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::OPEN, 0x5}, {verb::SMASH, 0x1}, {verb::KNOCK_2, 0x0}}, codeStr(c, SEG, 0x098B), 0x13, 0x1, {0x122, 0xAC, 0x15E, 0x12B}, 0x1, {0x13D, 0x12E}, 0x77); // "Zellentür"
	} else {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::CLOSE, 0x0}}, codeStr(c, SEG, 0x098B), 0x13, 0x1, {0x122, 0xAC, 0x15E, 0x12B}, 0x1, {0x13D, 0x12E}, 0x77); // "Zellentür"
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::DESTROY, 0x0}, {verb::ANNIHILATE, 0x0}, {verb::TEAR, 0x0}, {verb::KNOCK_2, 0x0}}, codeStr(c, SEG, 0x0995), 0x14, 0x1, {0xF, 0xA3, 0x9E, 0x12C}, 0x1, {0x9E, 0x141}, 0x55); // "Wand"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::DESTROY, 0x0}, {verb::ANNIHILATE, 0x0}, {verb::TEAR, 0x0}, {verb::KNOCK_2, 0x0}}, codeStr(c, SEG, 0x0995), 0x15, 0x1, {0x1E2, 0x8C, 0x27F, 0x15D}, 0x1, {0x1CD, 0x13B}, 0x11); // "Wand"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::DESTROY, 0x0}, {verb::ANNIHILATE, 0x0}, {verb::TEAR, 0x0}, {verb::KNOCK_2, 0x0}}, codeStr(c, SEG, 0x0995), 0x16, 0x1, {0xBE, 0x8D, 0x120, 0x128}, 0x1, {0xF0, 0x12D}, 0x77); // "Wand"
	if (c.g8(g_flags + flag::ROOM0D_BUNK_FOLDED_UP)) {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::USE, 0x0}, {verb::PULL, 0x0}}, codeStr(c, SEG, 0x099A), 0x17, 0x1, {0x1E3, 0x107, 0x243, 0x146}, 0x1, {0x1DA, 0x15E}, 0x11); // "Pritsche"
	} else {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::USE, 0x0}, {verb::PRESS, 0x0}}, codeStr(c, SEG, 0x099A), 0x17, 0x1, {0x1C8, 0x126, 0x244, 0x14E}, 0x1, {0x1DA, 0x15E}, 0x11); // "Pritsche"
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x09A3), 0x18, 0x1, {0x22, 0x5A, 0x80, 0xAB}, 0x1, {0xAC, 0x14B}, 0x55); // "Fenster"
	c.s16(g_depthBands + 4, 0x3E7);
	c.s16(g_depthBands + 8, 0x0);
	c.s16(g_scaleBands + 4, 0x0);
	c.s16(g_scaleBands + 2, 0x12E);
	c.s16(g_scaleBands, 0x15E);
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	c.s8(g_drawMode, 0);
	if (c.g8(g_flags + flag::CELL102_DOOR_CLOSED)) {
		if (c.g8(g_flags + flag::HERO_ARRESTED_PENDING_CELL)) {
			placeAnimObject(c, 0x4, {0x120, 0xAA}, 0x9, resource(1, 706394), 0x0);
		}
	} else {
		placeAnimObject(c, 0x4, {0x120, 0xAA}, 0x9, resource(1, 706394), 0x0);
	}
	if (c.g8(g_flags + flag::ROOM0D_BUNK_FOLDED_UP)) {
		placeAnimObject(c, 0x3, {0x1C6, 0x107}, 0x9, resource(1, 565102), 0x0);
	}
	if (c.g8(g_flags + flag::HERO_ARRESTED_PENDING_CELL)) {
		if (!c.g8(g_justLoaded)) {
			placeAnim(c, {0x127, 0xBC}, 0x9, resource(1, 1807883), 0x0);
			seqSetup1(c, {0xB8, 0x8A}, resource(6, 9118949), 0x6, 0x0, 0x1, {0x120, 0xAA}, 0x9, resource(1, 747066), 0x0, 0x0, 0x0, 0x1);
			c.callFar(22, 0x31DB, Args().w(0x141).w(0x78).p(codeStr(c, SEG, 0x09AB)).p(codeStr(c, SEG, 0x09D3)).p(codeStr(c, SEG, 0x09D3)).p(codeStr(c, SEG, 0x09D3)).p(codeStr(c, SEG, 0x09D3)).w(0x1).w(0x3F).w(0x1E)); // SetTalkTarget "Hier kommst Du nicht mehr raus ! Haha !"
			setSoundCue(c, 0x1, 0x2, 0x40, 0x0, 0x0);
			c.s8(g_flags + flag::HERO_ARRESTED_PENDING_CELL, 0);
			if (!c.g8(g_flags + flag::CELL102_TIMER_DISABLED)) {
				c.s8(g_actionCountdown, 4);
				c.s8(g_flags + flag::ROOM0D_EXECUTION_COUNTDOWN, 1);
			}
		}
	}
}

// procedure Room0EObjects   (18:04B9), derived by tools/derive_setup.py
void Room0EObjects(Ctx &c) {
	constexpr int SEG = 18;
	if (c.argB(6)) {
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			if (c.g8(g_prevRoom) != room::R0B_PRISON_CORRIDOR_FRONT) {
				if (c.g8(g_prevRoom) != room::R10_SECRET_PASSAGE) {
					if (c.g8(g_prevRoom) != room::R11_CELL_201) {
						objectInit(c, c.ds(g_hero), {0x153, 0x158}, 0x1451F, 0x77, 0x4, 0x4, 0x1, 0x0);
					} else {
						objectInit(c, c.ds(g_hero), {0xCB, 0x158}, 0x1451F, 0x77, 0x4, 0x4, 0x0, 0x0);
					}
				} else {
					objectInit(c, c.ds(g_hero), {0xCB, 0x158}, 0x1451F, 0x33, 0x4, 0x4, 0x1, 0x0);
				}
			} else {
				objectInit(c, c.ds(g_hero), {0x18F, 0x131}, 0x1451F, 0x33, 0x4, 0x4, 0x1, 0x0);
			}
		}
		if (c.g8(g_prevRoom) != room::R0B_PRISON_CORRIDOR_FRONT) {
			if (c.g8(g_prevRoom) != room::R11_CELL_201) {
				c.s8(g_firstRoom, 1);
			}
		}
		if (c.g8(g_firstRoom)) {
			if (c.g8(g_musicType) != 1) {
				if (c.g8(g_musicType) != 3) {
					if (c.g8(g_musicType) != 5) {
						if (c.g8(g_musicType) == 2) {
							musicLoad(c, 0x1, resource(5, 227148));
							musicLoad(c, 0x2, RES_NONE);
						} else {
							if (c.g8(g_musicType) == 4) {
								musicLoad(c, 0x1, resource(5, 227148));
								musicLoad(c, 0x2, RES_NONE);
							}
						}
					} else {
						musicLoad(c, 0x1, resource(5, 227148));
						musicLoad(c, 0x2, RES_NONE);
					}
				} else {
					musicLoad(c, 0x1, resource(5, 513077));
					musicLoad(c, 0x2, RES_NONE);
				}
			} else {
				musicLoad(c, 0x1, resource(5, 895732));
				musicLoad(c, 0x2, RES_NONE);
			}
			c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
		} else {
			if (c.g8(g_justLoaded)) {
				if (c.g8(g_musicType) != 1) {
					if (c.g8(g_musicType) != 3) {
						if (c.g8(g_musicType) != 5) {
							if (c.g8(g_musicType) == 2) {
								musicLoad(c, 0x1, resource(5, 227148));
								musicLoad(c, 0x2, RES_NONE);
							} else {
								if (c.g8(g_musicType) == 4) {
									musicLoad(c, 0x1, resource(5, 227148));
									musicLoad(c, 0x2, RES_NONE);
								}
							}
						} else {
							musicLoad(c, 0x1, resource(5, 227148));
							musicLoad(c, 0x2, RES_NONE);
						}
					} else {
						musicLoad(c, 0x1, resource(5, 513077));
						musicLoad(c, 0x2, RES_NONE);
					}
				} else {
					musicLoad(c, 0x1, resource(5, 895732));
					musicLoad(c, 0x2, RES_NONE);
				}
				c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
			}
		}
		sampleLoad(c, 0x1, resource(5, 1189981), 0x2B67);
		sampleLoad(c, 0x2, resource(5, 1542438), 0x2B67);
		sampleLoad(c, 0x3, resource(5, 1595908), 0x2775);
		sampleLoad(c, 0x4, resource(5, 1554314), 0x2B67);
		sampleLoad(c, 0x5, resource(5, 1558246), 0x2B67);
		sampleLoad(c, 0x6, resource(5, 1609183), 0x2B67);
		sampleLoad(c, 0x7, resource(5, 1586175), 0x2B67);
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::DIG, 0x1}}, codeStr(c, SEG, 0x0480), 0x12, 0x1, {0xF0, 0x138, 0x1D0, 0x174}, 0x1, {0x140, 0x14B}, 0x33); // "Boden"
	if (c.g8(g_flags + flag::CELL103_DOOR_CLOSED)) {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::OPEN, 0x5}, {verb::SMASH, 0x1}, {verb::KNOCK_2, 0x0}}, codeStr(c, SEG, 0x0486), 0x13, 0x1, {0x173, 0xB8, 0x1AB, 0x129}, 0x1, {0x18F, 0x131}, 0x77); // "Zellentür"
	} else {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::CLOSE, 0x0}}, codeStr(c, SEG, 0x0486), 0x13, 0x1, {0x173, 0xB8, 0x1AB, 0x129}, 0x1, {0x18F, 0x131}, 0x77); // "Zellentür"
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::DESTROY, 0x0}, {verb::ANNIHILATE, 0x0}, {verb::TEAR, 0x0}, {verb::KNOCK_2, 0x0}}, codeStr(c, SEG, 0x0490), 0x14, 0x1, {0x0, 0x4E, 0xA4, 0x125}, 0x1, {0xB3, 0x143}, 0x55); // "Wand"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::DESTROY, 0x0}, {verb::ANNIHILATE, 0x0}, {verb::TEAR, 0x0}, {verb::KNOCK_2, 0x0}}, codeStr(c, SEG, 0x0490), 0x15, 0x1, {0x1DD, 0x69, 0x27F, 0x134}, 0x1, {0x1F2, 0x14D}, 0x11); // "Wand"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::DESTROY, 0x0}, {verb::ANNIHILATE, 0x0}, {verb::TEAR, 0x0}, {verb::KNOCK_2, 0x0}}, codeStr(c, SEG, 0x0490), 0x16, 0x1, {0xC4, 0x7F, 0x16E, 0x127}, 0x1, {0x116, 0x131}, 0x77); // "Wand"
	if (c.g8(g_flags + flag::ROOM0E_BUNK_FOLDED_UP)) {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::USE, 0x0}, {verb::PULL, 0x0}}, codeStr(c, SEG, 0x0495), 0x17, 0x1, {0x3C, 0x108, 0x9C, 0x149}, 0x1, {0xA3, 0x158}, 0x55); // "Pritsche"
	} else {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::USE, 0x0}, {verb::PRESS, 0x0}}, codeStr(c, SEG, 0x0495), 0x17, 0x1, {0x3E, 0x129, 0xAB, 0x14B}, 0x1, {0xA3, 0x158}, 0x55); // "Pritsche"
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x049E), 0x18, 0x1, {0x77, 0x13A, 0xAC, 0x160}, c.g8(g_flags + flag::ROOM0E_FLOOR_PATCH_VISIBLE), {0xBA, 0x158}, 0x44); // "noch mehr Boden"
	defineHotspot(c, {}, codeStr(c, SEG, 0x04AE), 0x19, 0x1, {0x9E, 0x145, 0xE1, 0x158}, c.g8(g_flags + flag::ROOM0E_SECRET_PASSAGE_VISIBLE), {0xCB, 0x158}, 0x77); // "Geheimgang"
	if (c.g8(g_flags + flag::ROOM0E_HOLE_DUG_GFX)) {
		placeAnim(c, {0x8B, 0x13E}, 0x9, resource(1, 432274), 0x0);
	}
	if (c.g8(g_prevRoom) == room::R11_CELL_201) {
		if (!c.g8(g_justLoaded)) {
			seqSetup1(c, {0x4F, 0xAE}, resource(6, 5025788), 0x0, 0x2, 0x1, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x1);
		}
	}
	c.s16(g_depthBands + 4, 0x3E7);
	c.s16(g_depthBands + 8, 0x0);
	c.s16(g_scaleBands + 4, 0x0);
	c.s16(g_scaleBands + 2, 0x131);
	c.s16(g_scaleBands, 0x157);
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	c.s8(g_drawMode, 0);
	if (!c.g8(g_flags + flag::CELL103_DOOR_CLOSED)) {
		placeAnimObject(c, 0x4, {0x16F, 0xAA}, 0x9, resource(1, 665722), 0x0);
	}
	if (c.g8(g_flags + flag::ROOM0E_BUNK_FOLDED_UP)) {
		placeAnimObject(c, 0x3, {0x3A, 0x107}, 0x9, resource(1, 539220), 0x0);
	}
}

// procedure Room0FaObjects   (17:393D), derived by tools/derive_setup.py
void Room0FaObjects(Ctx &c) {
	constexpr int SEG = 17;
	if (c.argB(6)) {
		spriteSetLoad(c, c.ds(g_objects + 4 * obj::SIZE), resource(1, 797909), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 5 * obj::SIZE), resource(1, 819829), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 6 * obj::SIZE), resource(1, 830073), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 7 * obj::SIZE), resource(1, 830713), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 8 * obj::SIZE), resource(1, 860685), 0x0);
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			if (c.g8(g_prevRoom) != room::R0B_PRISON_CORRIDOR_FRONT) {
				if (c.g8(g_prevRoom) != room::R14_PRISON_CORRIDOR_REAR) {
					if (c.g8(g_prevRoom) != room::R11_CELL_201) {
						objectInit(c, c.ds(g_hero), {0x140, 0x150}, 0x1451F, 0x77, 0x2, 0x4, 0x1, 0x0);
					} else {
						objectInit(c, c.ds(g_hero), {0x122, 0xFD}, 0x1451F, 0x11, 0x4, 0x4, 0x1, 0x0);
					}
				} else {
					objectInit(c, c.ds(g_hero), {0x14C, 0xDE}, 0x1451F, 0x44, 0x2, 0x4, 0x1, 0x0);
				}
			} else {
				objectInit(c, c.ds(g_hero), {0x140, 0x150}, 0x1451F, 0x77, 0x2, 0x4, 0x1, 0x0);
			}
		}
		objectInit(c, c.ds(g_objects + 4 * obj::SIZE), {0x4E, 0x51}, 0x0, 0x1, 0x9, 0x4, 0x1, 0x1);
		objectInit(c, c.ds(g_objects + 5 * obj::SIZE), {0xC5, 0x7D}, 0x0, 0x2, 0x9, 0x4, 0x1, 0x1);
		objectInit(c, c.ds(g_objects + 6 * obj::SIZE), {0x120, 0xAE}, 0x0, 0x4, 0x9, 0x4, 0x1, 0x1);
		objectInit(c, c.ds(g_objects + 7 * obj::SIZE), {0x1E8, 0x51}, 0x0, 0x4, 0x9, 0x4, 0x1, 0x1);
		objectInit(c, c.ds(g_objects + 8 * obj::SIZE), {0x168, 0x9F}, 0x0, 0x4, 0x9, 0x4, 0x1, 0x1);
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 4 * obj::SIZE)).w(0x4).w(0x2)); // ObjectSetLoopAnim
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 5 * obj::SIZE)).w(0x4).w(0x2)); // ObjectSetLoopAnim
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 6 * obj::SIZE)).w(0x4).w(0x2)); // ObjectSetLoopAnim
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 7 * obj::SIZE)).w(0x4).w(0x2)); // ObjectSetLoopAnim
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 8 * obj::SIZE)).w(0x4).w(0x2)); // ObjectSetLoopAnim
		if (c.g8(g_prevRoom) != room::R0B_PRISON_CORRIDOR_FRONT) {
			if (c.g8(g_prevRoom) != room::R11_CELL_201) {
				if (c.g8(g_prevRoom) != room::R14_PRISON_CORRIDOR_REAR) {
					c.s8(g_firstRoom, 1);
				}
			}
		}
		if (c.g8(g_firstRoom)) {
			if (c.g8(g_musicType) != 1) {
				if (c.g8(g_musicType) != 3) {
					if (c.g8(g_musicType) != 5) {
						if (c.g8(g_musicType) == 2) {
							musicLoad(c, 0x1, resource(5, 227148));
							musicLoad(c, 0x2, RES_NONE);
						} else {
							if (c.g8(g_musicType) == 4) {
								musicLoad(c, 0x1, resource(5, 227148));
								musicLoad(c, 0x2, RES_NONE);
							}
						}
					} else {
						musicLoad(c, 0x1, resource(5, 227148));
						musicLoad(c, 0x2, RES_NONE);
					}
				} else {
					musicLoad(c, 0x1, resource(5, 513077));
					musicLoad(c, 0x2, RES_NONE);
				}
			} else {
				musicLoad(c, 0x1, resource(5, 895732));
				musicLoad(c, 0x2, RES_NONE);
			}
			c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
		} else {
			if (c.g8(g_justLoaded)) {
				if (c.g8(g_musicType) != 1) {
					if (c.g8(g_musicType) != 3) {
						if (c.g8(g_musicType) != 5) {
							if (c.g8(g_musicType) == 2) {
								musicLoad(c, 0x1, resource(5, 227148));
								musicLoad(c, 0x2, RES_NONE);
							} else {
								if (c.g8(g_musicType) == 4) {
									musicLoad(c, 0x1, resource(5, 227148));
									musicLoad(c, 0x2, RES_NONE);
								}
							}
						} else {
							musicLoad(c, 0x1, resource(5, 227148));
							musicLoad(c, 0x2, RES_NONE);
						}
					} else {
						musicLoad(c, 0x1, resource(5, 513077));
						musicLoad(c, 0x2, RES_NONE);
					}
				} else {
					musicLoad(c, 0x1, resource(5, 895732));
					musicLoad(c, 0x2, RES_NONE);
				}
				c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
			}
		}
		sampleLoad(c, 0x1, resource(5, 1189981), 0x2B67);
		sampleLoad(c, 0x2, resource(5, 1542438), 0x2B67);
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x3920), 0x12, 0x1, {0x127, 0xA0, 0x16B, 0xE1}, 0x1, {0x14C, 0xDE}, 0xFF88); // "Gang"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x3920), 0x13, 0x1, {0xA3, 0x16F, 0x1F1, 0x18F}, 0x1, {0x148, 0x155}, 0x33); // "Gang"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x3925), 0x14, 0x1, {0x13B, 0xE7, 0x1A5, 0x127}, 0x1, {0x15D, 0x13E}, 0x77); // "Tisch"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TALK_TO, 0x3}, {verb::BEAT_UP, 0x0}}, codeStr(c, SEG, 0x392B), 0x15, 0x1, {0x151, 0xD0, 0x17A, 0x119}, 0x0, {0x15D, 0x13E}, 0x77); // "Wächter"
	if (c.g8(g_flags + flag::CELL201_DOOR_CLOSED)) {
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x3933), 0x16, 0x1, {0x103, 0xAF, 0x115, 0xFE}, 0x1, {0x122, 0xFD}, 0x55); // "Zellentür"
	} else {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::CLOSE, 0x0}}, codeStr(c, SEG, 0x3933), 0x16, 0x1, {0x103, 0xAF, 0x115, 0xFE}, 0x1, {0x122, 0xFD}, 0x55); // "Zellentür"
	}
	c.s16(g_depthBands, 0x3E7);
	c.s16(g_depthBands + 4, 0x126);
	c.s16(g_depthBands + 8, 0x0);
	c.s16(g_scaleBands + 0xC, 0x0);
	c.s16(g_scaleBands + 0xA, 0xD9);
	c.s16(g_scaleBands + 8, 0xF7);
	c.s16(g_scaleBands + 6, 0xF7);
	c.s16(g_scaleBands + 4, 0x114);
	c.s16(g_scaleBands + 2, 0x117);
	c.s16(g_scaleBands, 0x133);
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	c.s8(g_drawMode, 0);
	if (!c.g8(g_flags + flag::CELL201_DOOR_CLOSED)) {
		placeAnimObject(c, 0x3, {0x100, 0xAD}, 0x9, resource(1, 900005), 0x0);
	}
}

// procedure Room0FbObjects   (18:001F), derived by tools/derive_setup.py
void Room0FbObjects(Ctx &c) {
	constexpr int SEG = 18;
	if (c.argB(6)) {
		spriteSetLoad(c, c.ds(g_objects + 4 * obj::SIZE), resource(1, 797909), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 5 * obj::SIZE), resource(1, 819829), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 6 * obj::SIZE), resource(1, 830073), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 7 * obj::SIZE), resource(1, 830713), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 8 * obj::SIZE), resource(1, 860685), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 9 * obj::SIZE), resource(1, 969562), 0x0);
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			if (c.g8(g_prevRoom) != room::R0B_PRISON_CORRIDOR_FRONT) {
				objectInit(c, c.ds(g_hero), {0x140, 0x150}, 0x1451F, 0x77, 0x2, 0x4, 0x1, 0x0);
			} else {
				objectInit(c, c.ds(g_hero), {0x140, 0x150}, 0x1451F, 0x77, 0x2, 0x4, 0x1, 0x0);
			}
		}
		objectInit(c, c.ds(g_objects + 4 * obj::SIZE), {0x4E, 0x51}, 0x0, 0x1, 0x9, 0x4, 0x1, 0x1);
		objectInit(c, c.ds(g_objects + 5 * obj::SIZE), {0xC5, 0x7D}, 0x0, 0x2, 0x9, 0x4, 0x1, 0x1);
		objectInit(c, c.ds(g_objects + 6 * obj::SIZE), {0x120, 0xAE}, 0x0, 0x4, 0x9, 0x4, 0x1, 0x1);
		objectInit(c, c.ds(g_objects + 7 * obj::SIZE), {0x1E8, 0x51}, 0x0, 0x4, 0x9, 0x4, 0x1, 0x1);
		objectInit(c, c.ds(g_objects + 8 * obj::SIZE), {0x168, 0x9F}, 0x0, 0x4, 0x9, 0x4, 0x1, 0x1);
		objectInit(c, c.ds(g_objects + 9 * obj::SIZE), {0x13D, 0xB9}, 0x0, 0x1, 0x9, 0x4, 0x1, 0x1);
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 4 * obj::SIZE)).w(0x4).w(0x2)); // ObjectSetLoopAnim
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 5 * obj::SIZE)).w(0x4).w(0x2)); // ObjectSetLoopAnim
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 6 * obj::SIZE)).w(0x4).w(0x2)); // ObjectSetLoopAnim
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 7 * obj::SIZE)).w(0x4).w(0x2)); // ObjectSetLoopAnim
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 8 * obj::SIZE)).w(0x4).w(0x2)); // ObjectSetLoopAnim
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 9 * obj::SIZE)).w(0x1).w(0xFFFF)); // ObjectSetLoopAnim
		if (c.g8(g_prevRoom) != room::R0B_PRISON_CORRIDOR_FRONT) {
			c.s8(g_firstRoom, 1);
		}
		if (c.g8(g_firstRoom)) {
			if (c.g8(g_musicType) != 1) {
				if (c.g8(g_musicType) != 3) {
					if (c.g8(g_musicType) != 5) {
						if (c.g8(g_musicType) == 2) {
							musicLoad(c, 0x1, resource(5, 227148));
							musicLoad(c, 0x2, RES_NONE);
						} else {
							if (c.g8(g_musicType) == 4) {
								musicLoad(c, 0x1, resource(5, 227148));
								musicLoad(c, 0x2, RES_NONE);
							}
						}
					} else {
						musicLoad(c, 0x1, resource(5, 227148));
						musicLoad(c, 0x2, RES_NONE);
					}
				} else {
					musicLoad(c, 0x1, resource(5, 513077));
					musicLoad(c, 0x2, RES_NONE);
				}
			} else {
				musicLoad(c, 0x1, resource(5, 895732));
				musicLoad(c, 0x2, RES_NONE);
			}
			c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
		} else {
			if (c.g8(g_justLoaded)) {
				if (c.g8(g_musicType) != 1) {
					if (c.g8(g_musicType) != 3) {
						if (c.g8(g_musicType) != 5) {
							if (c.g8(g_musicType) == 2) {
								musicLoad(c, 0x1, resource(5, 227148));
								musicLoad(c, 0x2, RES_NONE);
							} else {
								if (c.g8(g_musicType) == 4) {
									musicLoad(c, 0x1, resource(5, 227148));
									musicLoad(c, 0x2, RES_NONE);
								}
							}
						} else {
							musicLoad(c, 0x1, resource(5, 227148));
							musicLoad(c, 0x2, RES_NONE);
						}
					} else {
						musicLoad(c, 0x1, resource(5, 513077));
						musicLoad(c, 0x2, RES_NONE);
					}
				} else {
					musicLoad(c, 0x1, resource(5, 895732));
					musicLoad(c, 0x2, RES_NONE);
				}
				c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
			}
		}
	}
	if (c.g8(g_flags + flag::ROOM0F_GUARD_WARNING_GIVEN)) {
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0002), 0x12, 0x1, {0x12B, 0xB0, 0x18B, 0xE2}, 0x1, {0x112, 0x115}, 0x22);
	} else {
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0002), 0x12, 0x1, {0x12B, 0xB0, 0x18B, 0xE2}, 0x1, {0xF7, 0x137}, 0xFF88);
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0002), 0x13, 0x1, {0xA3, 0x16F, 0x1F1, 0x18F}, 0x1, {0x148, 0x155}, 0x33);
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0007), 0x14, 0x1, {0x13B, 0xE7, 0x1A5, 0x127}, 0x1, {0x15D, 0x13E}, 0x77);
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TALK_TO, 0x3}, {verb::BEAT_UP, 0x0}}, codeStr(c, SEG, 0x000D), 0x15, 0x1, {0x151, 0xD0, 0x17A, 0x119}, 0x1, {0x15D, 0x13E}, 0x77); // "Wächter"
	if (c.g8(g_flags + flag::ROOM0F_GUARD_WARNING_GIVEN)) {
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0015), 0x16, 0x1, {0x103, 0xAF, 0x115, 0xFE}, 0x1, {0x112, 0x115}, 0x22); // "Zellentür"
	} else {
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0015), 0x16, 0x1, {0x103, 0xAF, 0x115, 0xFE}, 0x1, {0xF7, 0x137}, 0xFF88); // "Zellentür"
	}
	c.s16(g_depthBands, 0x3E7);
	c.s16(g_depthBands + 4, 0x0);
	c.s16(g_scaleBands + 0xC, 0x0);
	c.s16(g_scaleBands + 0xA, 0xD9);
	c.s16(g_scaleBands + 8, 0xF7);
	c.s16(g_scaleBands + 6, 0xF7);
	c.s16(g_scaleBands + 4, 0x114);
	c.s16(g_scaleBands + 2, 0x117);
	c.s16(g_scaleBands, 0x133);
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	c.s8(g_drawMode, 0);
}

// procedure Room10Objects   (17:3774), derived by tools/derive_setup.py
void Room10Objects(Ctx &c) {
	constexpr int SEG = 17;
	if (c.argB(6)) {
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			objectInit(c, c.ds(g_hero), {0x94, 0x14F}, 0x1451F, 0x11, 0x4, 0x4, 0x0, 0x0);
		}
		c.s8(g_hero + obj::LAYER, 255);
		c.s8(g_firstRoom, 1);
		if (c.g8(g_musicType) != 1) {
			if (c.g8(g_musicType) != 3) {
				if (c.g8(g_musicType) != 5) {
					if (c.g8(g_musicType) == 2) {
						musicLoad(c, 0x1, resource(5, 290861));
						musicLoad(c, 0x2, RES_NONE);
					} else {
						if (c.g8(g_musicType) == 4) {
							musicLoad(c, 0x1, resource(5, 290861));
							musicLoad(c, 0x2, RES_NONE);
						}
					}
				} else {
					musicLoad(c, 0x1, resource(5, 290861));
					musicLoad(c, 0x2, RES_NONE);
				}
			} else {
				musicLoad(c, 0x1, resource(5, 576824));
				musicLoad(c, 0x2, RES_NONE);
			}
		} else {
			musicLoad(c, 0x1, resource(5, 1162684));
			musicLoad(c, 0x2, RES_NONE);
		}
		c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x374A), 0x12, 0x1, {0x35, 0xCA, 0x237, 0x131}, 0x1, {0x94, 0x14F}, 0x11); // "Geheimgang"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x3755), 0x13, 0x1, {0x21, 0x67, 0x7B, 0x82}, 0x1, {0x94, 0x14F}, 0x11); // "Zelle 103"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x375F), 0x14, 0x1, {0x1ED, 0x61, 0x243, 0x80}, 0x1, {0x94, 0x14F}, 0x11); // "Ende des Geheimgangs"
	c.s16(g_depthBands + 4, 0x3E7);
	c.s16(g_depthBands + 8, 0x0);
	c.s16(g_scaleBands, 0x0);
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	c.s8(g_drawMode, 0);
}

// procedure Room11Objects   (17:32D1), derived by tools/derive_setup.py
void Room11Objects(Ctx &c) {
	constexpr int SEG = 17;
	auto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x32A7, l); };
	if (c.argB(6)) {
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			if (c.g8(g_prevRoom) != room::R0E_CELL_103) {
				if (c.g8(g_prevRoom) != room::R10_SECRET_PASSAGE) {
					if (c.g8(g_prevRoom) == room::R14_PRISON_CORRIDOR_REAR) {
						objectInit(c, c.ds(g_hero), {0xEF, 0x12E}, 0x1451F, 0x33, 0x4, 0x4, 0x1, 0x0);
					} else {
						if (c.g8(g_prevRoom) != room::R0F_PRISON_CORRIDOR_GUARD) {
							objectInit(c, c.ds(g_hero), {0x13D, 0x12E}, 0x1451F, 0x33, 0x4, 0x4, 0x1, 0x0);
						} else {
							objectInit(c, c.ds(g_hero), {0xEF, 0x12E}, 0x1451F, 0x33, 0x4, 0x4, 0x1, 0x0);
						}
					}
				} else {
					objectInit(c, c.ds(g_hero), {0x1A3, 0x160}, 0x1451F, 0x44, 0x4, 0x4, 0x1, 0x0);
					say({0x3231, 0x3263, 0x3286}); // "Verdammt. Entweder hat den Gang jemand gebuddelt,"
					c.s8(g_entrySayPending, 1);
				}
			} else {
				objectInit(c, c.ds(g_hero), {0x1A3, 0x160}, 0x1451F, 0xFF88, 0x4, 0x4, 0x0, 0x0);
			}
		}
		if (c.g8(g_prevRoom) < 14) {
			c.s8(g_firstRoom, 1);
		} else {
			if (c.g8(g_prevRoom) > 16) {
				if (c.g8(g_prevRoom) != room::R14_PRISON_CORRIDOR_REAR) {
					c.s8(g_firstRoom, 1);
				}
			}
		}
		if (c.g8(g_firstRoom)) {
			if (c.g8(g_musicType) != 1) {
				if (c.g8(g_musicType) != 3) {
					if (c.g8(g_musicType) != 5) {
						if (c.g8(g_musicType) == 2) {
							musicLoad(c, 0x1, resource(5, 227148));
							musicLoad(c, 0x2, RES_NONE);
						} else {
							if (c.g8(g_musicType) == 4) {
								musicLoad(c, 0x1, resource(5, 227148));
								musicLoad(c, 0x2, RES_NONE);
							}
						}
					} else {
						musicLoad(c, 0x1, resource(5, 227148));
						musicLoad(c, 0x2, RES_NONE);
					}
				} else {
					musicLoad(c, 0x1, resource(5, 513077));
					musicLoad(c, 0x2, RES_NONE);
				}
			} else {
				musicLoad(c, 0x1, resource(5, 895732));
				musicLoad(c, 0x2, RES_NONE);
			}
			c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
		} else {
			if (c.g8(g_justLoaded)) {
				if (c.g8(g_musicType) != 1) {
					if (c.g8(g_musicType) != 3) {
						if (c.g8(g_musicType) != 5) {
							if (c.g8(g_musicType) == 2) {
								musicLoad(c, 0x1, resource(5, 227148));
								musicLoad(c, 0x2, RES_NONE);
							} else {
								if (c.g8(g_musicType) == 4) {
									musicLoad(c, 0x1, resource(5, 227148));
									musicLoad(c, 0x2, RES_NONE);
								}
							}
						} else {
							musicLoad(c, 0x1, resource(5, 227148));
							musicLoad(c, 0x2, RES_NONE);
						}
					} else {
						musicLoad(c, 0x1, resource(5, 513077));
						musicLoad(c, 0x2, RES_NONE);
					}
				} else {
					musicLoad(c, 0x1, resource(5, 895732));
					musicLoad(c, 0x2, RES_NONE);
				}
				c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
			}
		}
		sampleLoad(c, 0x1, resource(5, 1189981), 0x2B67);
		sampleLoad(c, 0x2, resource(5, 1542438), 0x2B67);
		sampleLoad(c, 0x3, resource(5, 1595908), 0x2775);
		sampleLoad(c, 0x4, resource(5, 1558246), 0x2B67);
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::DIG, 0x1}}, codeStr(c, SEG, 0x32A8), 0x12, 0x1, {0xCA, 0x148, 0x1B9, 0x17C}, 0x1, {0x12E, 0x14C}, 0x33); // "Boden"
	if (c.g8(g_flags + flag::CELL201_DOOR_CLOSED)) {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::OPEN, 0x5}}, codeStr(c, SEG, 0x32AE), 0x13, 0x1, {0xD3, 0xAE, 0x110, 0x12B}, 0x1, {0xEF, 0x12E}, 0x77); // "Zellentür"
	} else {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::CLOSE, 0x0}}, codeStr(c, SEG, 0x32AE), 0x13, 0x1, {0xD3, 0xAE, 0x110, 0x12B}, 0x1, {0xEF, 0x12E}, 0x77); // "Zellentür"
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::KNOCK_2, 0x0}}, codeStr(c, SEG, 0x32B8), 0x14, 0x1, {0xF, 0xA3, 0x9E, 0x12C}, 0x1, {0x9E, 0x141}, 0x55); // "Wand"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::KNOCK_2, 0x0}}, codeStr(c, SEG, 0x32B8), 0x15, 0x1, {0x1E2, 0x8C, 0x27F, 0x15D}, 0x1, {0x1EC, 0x15A}, 0x11); // "Wand"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::KNOCK_2, 0x0}}, codeStr(c, SEG, 0x32B8), 0x16, 0x1, {0x110, 0x58, 0x1C5, 0x128}, 0x1, {0x158, 0x12D}, 0x77); // "Wand"
	if (c.g8(g_flags + flag::ROOM11_BUNK_FOLDED_UP)) {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::USE, 0x0}, {verb::PULL, 0x0}}, codeStr(c, SEG, 0x32BD), 0x17, 0x1, {0x1E3, 0x107, 0x243, 0x146}, 0x1, {0x1DA, 0x15E}, 0x11); // "Pritsche"
	} else {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::USE, 0x0}, {verb::PRESS, 0x0}}, codeStr(c, SEG, 0x32BD), 0x17, 0x1, {0x1C8, 0x126, 0x244, 0x14E}, 0x1, {0x1DA, 0x15E}, 0x11); // "Pritsche"
	}
	defineHotspot(c, {}, codeStr(c, SEG, 0x32C6), 0x18, 0x1, {0x18D, 0x13D, 0x1DD, 0x15F}, c.g8(g_flags + flag::ROOM11_SECRET_PASSAGE_VISIBLE), {0x1A3, 0x160}, 0xFF88); // "Geheimgang"
	if (c.g8(g_prevRoom) == room::R0E_CELL_103) {
		if (!c.g8(g_justLoaded)) {
			seqSetup1(c, {0x162, 0xC8}, resource(6, 5094418), 0x0, 0x2, 0x1, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x1);
		}
	}
	c.s16(g_depthBands + 4, 0x3E7);
	c.s16(g_depthBands + 8, 0x0);
	c.s16(g_scaleBands + 4, 0x0);
	c.s16(g_scaleBands + 2, 0x12E);
	c.s16(g_scaleBands, 0x15E);
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	c.s8(g_drawMode, 0);
	if (!c.g8(g_flags + flag::CELL201_DOOR_CLOSED)) {
		placeAnimObject(c, 0x4, {0xC4, 0xAA}, 0x9, resource(1, 757237), 0x0);
	}
	if (c.g8(g_flags + flag::ROOM11_BUNK_FOLDED_UP)) {
		placeAnimObject(c, 0x3, {0x1C6, 0x108}, 0x9, resource(1, 565102), 0x0);
	}
}

// procedure Room12Objects   (17:2DFC), derived by tools/derive_setup.py
void Room12Objects(Ctx &c) {
	constexpr int SEG = 17;
	if (c.argB(6)) {
		spriteSetLoad(c, c.ds(g_objects + 4 * obj::SIZE), resource(1, 436388), 0x0);
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			if (c.g8(g_prevRoom) != room::R14_PRISON_CORRIDOR_REAR) {
				objectInit(c, c.ds(g_hero), {0x13F, 0x131}, 0x1451F, 0x33, 0x4, 0x4, 0x1, 0x0);
			} else {
				objectInit(c, c.ds(g_hero), {0x13F, 0x131}, 0x1451F, 0x33, 0x4, 0x4, 0x1, 0x0);
			}
		}
		objectInit(c, c.ds(g_objects + 4 * obj::SIZE), {0x7F, 0x106}, 0x0, 0x1, 0x9, 0x4, 0x1, 0x0);
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 4 * obj::SIZE)).w(0x1).w(0xFFFF)); // ObjectSetLoopAnim
		if (c.g8(g_prevRoom) != room::R14_PRISON_CORRIDOR_REAR) {
			c.s8(g_firstRoom, 1);
		}
		if (c.g8(g_firstRoom)) {
			if (c.g8(g_musicType) != 1) {
				if (c.g8(g_musicType) != 3) {
					if (c.g8(g_musicType) != 5) {
						if (c.g8(g_musicType) == 2) {
							musicLoad(c, 0x1, resource(5, 227148));
							musicLoad(c, 0x2, RES_NONE);
						} else {
							if (c.g8(g_musicType) == 4) {
								musicLoad(c, 0x1, resource(5, 227148));
								musicLoad(c, 0x2, RES_NONE);
							}
						}
					} else {
						musicLoad(c, 0x1, resource(5, 227148));
						musicLoad(c, 0x2, RES_NONE);
					}
				} else {
					musicLoad(c, 0x1, resource(5, 513077));
					musicLoad(c, 0x2, RES_NONE);
				}
			} else {
				musicLoad(c, 0x1, resource(5, 895732));
				musicLoad(c, 0x2, RES_NONE);
			}
			c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
		} else {
			if (c.g8(g_justLoaded)) {
				if (c.g8(g_musicType) != 1) {
					if (c.g8(g_musicType) != 3) {
						if (c.g8(g_musicType) != 5) {
							if (c.g8(g_musicType) == 2) {
								musicLoad(c, 0x1, resource(5, 227148));
								musicLoad(c, 0x2, RES_NONE);
							} else {
								if (c.g8(g_musicType) == 4) {
									musicLoad(c, 0x1, resource(5, 227148));
									musicLoad(c, 0x2, RES_NONE);
								}
							}
						} else {
							musicLoad(c, 0x1, resource(5, 227148));
							musicLoad(c, 0x2, RES_NONE);
						}
					} else {
						musicLoad(c, 0x1, resource(5, 513077));
						musicLoad(c, 0x2, RES_NONE);
					}
				} else {
					musicLoad(c, 0x1, resource(5, 895732));
					musicLoad(c, 0x2, RES_NONE);
				}
				c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
			}
		}
		sampleLoad(c, 0x1, resource(5, 1189981), 0x2B67);
		sampleLoad(c, 0x2, resource(5, 1542438), 0x2B67);
		sampleLoad(c, 0x3, resource(5, 1595908), 0x2775);
		sampleLoad(c, 0x4, resource(5, 1558246), 0x2B67);
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::DIG, 0x1}}, codeStr(c, SEG, 0x2DDE), 0x12, 0x1, {0xC2, 0x138, 0x1D0, 0x174}, 0x1, {0x140, 0x14B}, 0x33); // "Boden"
	if (c.g8(g_flags + flag::CELL202_DOOR_CLOSED)) {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::OPEN, 0x5}}, codeStr(c, SEG, 0x2DE4), 0x13, 0x1, {0x122, 0xAC, 0x15E, 0x12B}, 0x1, {0x13D, 0x12E}, 0x77); // "Zellentür"
	} else {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::CLOSE, 0x0}}, codeStr(c, SEG, 0x2DE4), 0x13, 0x1, {0x122, 0xAC, 0x15E, 0x12B}, 0x1, {0x13D, 0x12E}, 0x77); // "Zellentür"
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::KNOCK_2, 0x0}}, codeStr(c, SEG, 0x2DEE), 0x14, 0x1, {0x0, 0x4E, 0xA4, 0x125}, 0x1, {0xB3, 0x143}, 0x55); // "Wand"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::KNOCK_2, 0x0}}, codeStr(c, SEG, 0x2DEE), 0x15, 0x1, {0x1DD, 0x69, 0x27F, 0x134}, 0x1, {0x1F2, 0x14D}, 0x11); // "Wand"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::KNOCK_2, 0x0}}, codeStr(c, SEG, 0x2DEE), 0x16, 0x1, {0xBE, 0x8D, 0x120, 0x128}, 0x1, {0xF0, 0x12E}, 0x77); // "Wand"
	if (c.g8(g_flags + flag::ROOM12_BUNK_FOLDED_UP)) {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::USE, 0x0}, {verb::PULL, 0x0}}, codeStr(c, SEG, 0x2DF3), 0x17, 0x1, {0x3C, 0x108, 0x9C, 0x149}, 0x1, {0xA3, 0x158}, 0x55); // "Pritsche"
	} else {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::USE, 0x0}, {verb::PRESS, 0x0}}, codeStr(c, SEG, 0x2DF3), 0x17, 0x1, {0x3E, 0x129, 0xAB, 0x14B}, 0x1, {0xA3, 0x158}, 0x55); // "Pritsche"
	}
	c.s16(g_depthBands + 4, 0x3E7);
	c.s16(g_depthBands + 8, 0x0);
	c.s16(g_scaleBands + 4, 0x0);
	c.s16(g_scaleBands + 2, 0x131);
	c.s16(g_scaleBands, 0x157);
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	c.s8(g_drawMode, 0);
	if (c.g8(g_flags + flag::HELLAMI_CELL_NOT_VISITED)) {
		if (c.argB(6)) {
			c.callFar(22, 0x737B, Args().w(0x106).w(0x158).w(0x44)); // SetHeroEntryWalk
		}
		startDialog(c, dlg::HELLAMI_CELL, 0x10, 0x1, 0x0, 0x0, 0x0, 0x0);
	} else {
		c.s8(g_objects + 4 * obj::SIZE + obj::LAYER, 255);
		placeAnim(c, {0x6A, 0xF4}, 0x9, resource(1, 3164156), 0x0);
	}
	if (!c.g8(g_flags + flag::CELL202_DOOR_CLOSED)) {
		placeAnimObject(c, 0x4, {0x120, 0xAA}, 0x9, resource(1, 706394), 0x0);
	}
	if (c.g8(g_flags + flag::ROOM12_BUNK_FOLDED_UP)) {
		placeAnimObject(c, 0x3, {0x3A, 0x107}, 0x9, resource(1, 539220), 0x0);
	}
	if (!c.g8(g_flags + flag::ROOM12_BUNK_FOLDED_UP)) {
		if (!c.g8(g_flags + flag::HELLAMI_CELL_NOT_VISITED)) {
			placeAnimObject(c, 0x1, {0x3A, 0x107}, 0x9, resource(1, 539220), 0x0);
		}
	}
	c.s8(g_flags + flag::HELLAMI_CELL_NOT_VISITED, 0);
}

// procedure Room13Objects   (17:29FF), derived by tools/derive_setup.py
void Room13Objects(Ctx &c) {
	constexpr int SEG = 17;
	if (c.argB(6)) {
		spriteSetLoad(c, c.ds(g_objects + 4 * obj::SIZE), resource(1, 2271496), 0x0);
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			if (c.g8(g_prevRoom) != room::R14_PRISON_CORRIDOR_REAR) {
				objectInit(c, c.ds(g_hero), {0xEF, 0x12E}, 0x1451F, 0x33, 0x4, 0x4, 0x1, 0x0);
			} else {
				objectInit(c, c.ds(g_hero), {0xEF, 0x12E}, 0x1451F, 0x33, 0x4, 0x4, 0x1, 0x0);
			}
		}
		objectInit(c, c.ds(g_objects + 4 * obj::SIZE), {0x1C5, 0xBA}, 0x0, 0x1, 0x9, 0x4, 0x1, 0x1);
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 4 * obj::SIZE)).w(0x1).w(0xFFFF)); // ObjectSetLoopAnim
		if (c.g8(g_prevRoom) != room::R14_PRISON_CORRIDOR_REAR) {
			c.s8(g_firstRoom, 1);
		}
		if (c.g8(g_firstRoom)) {
			if (c.g8(g_musicType) != 1) {
				if (c.g8(g_musicType) != 3) {
					if (c.g8(g_musicType) != 5) {
						if (c.g8(g_musicType) == 2) {
							musicLoad(c, 0x1, resource(5, 227148));
							musicLoad(c, 0x2, RES_NONE);
						} else {
							if (c.g8(g_musicType) == 4) {
								musicLoad(c, 0x1, resource(5, 227148));
								musicLoad(c, 0x2, RES_NONE);
							}
						}
					} else {
						musicLoad(c, 0x1, resource(5, 227148));
						musicLoad(c, 0x2, RES_NONE);
					}
				} else {
					musicLoad(c, 0x1, resource(5, 513077));
					musicLoad(c, 0x2, RES_NONE);
				}
			} else {
				musicLoad(c, 0x1, resource(5, 895732));
				musicLoad(c, 0x2, RES_NONE);
			}
			c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
		} else {
			if (c.g8(g_justLoaded)) {
				if (c.g8(g_musicType) != 1) {
					if (c.g8(g_musicType) != 3) {
						if (c.g8(g_musicType) != 5) {
							if (c.g8(g_musicType) == 2) {
								musicLoad(c, 0x1, resource(5, 227148));
								musicLoad(c, 0x2, RES_NONE);
							} else {
								if (c.g8(g_musicType) == 4) {
									musicLoad(c, 0x1, resource(5, 227148));
									musicLoad(c, 0x2, RES_NONE);
								}
							}
						} else {
							musicLoad(c, 0x1, resource(5, 227148));
							musicLoad(c, 0x2, RES_NONE);
						}
					} else {
						musicLoad(c, 0x1, resource(5, 513077));
						musicLoad(c, 0x2, RES_NONE);
					}
				} else {
					musicLoad(c, 0x1, resource(5, 895732));
					musicLoad(c, 0x2, RES_NONE);
				}
				c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
			}
		}
		sampleLoad(c, 0x1, resource(5, 1189981), 0x2B67);
		sampleLoad(c, 0x2, resource(5, 1542438), 0x2B67);
		sampleLoad(c, 0x3, resource(5, 1595908), 0x2775);
		sampleLoad(c, 0x4, resource(5, 1199906), 0x2B67);
		sampleLoad(c, 0x5, resource(5, 1558246), 0x2B67);
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::DIG, 0x1}}, codeStr(c, SEG, 0x29E1), 0x12, 0x1, {0xC2, 0x138, 0x1D0, 0x174}, 0x1, {0x140, 0x14B}, 0x33); // "Boden"
	if (c.g8(g_flags + flag::CELL203_DOOR_CLOSED)) {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::OPEN, 0x5}}, codeStr(c, SEG, 0x29E7), 0x13, 0x1, {0xD3, 0xAE, 0x110, 0x12B}, 0x1, {0xEF, 0x12E}, 0x77); // "Zellentür"
	} else {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::CLOSE, 0x0}}, codeStr(c, SEG, 0x29E7), 0x13, 0x1, {0xD3, 0xAE, 0x110, 0x12B}, 0x1, {0xEF, 0x12E}, 0x77); // "Zellentür"
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::KNOCK_2, 0x0}}, codeStr(c, SEG, 0x29F1), 0x14, 0x1, {0x0, 0x4E, 0xA4, 0x125}, 0x1, {0xB3, 0x143}, 0x55); // "Wand"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::KNOCK_2, 0x0}}, codeStr(c, SEG, 0x29F1), 0x15, 0x1, {0x1DD, 0x69, 0x27F, 0x134}, 0x1, {0x1F2, 0x14D}, 0x11); // "Wand"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::KNOCK_2, 0x0}}, codeStr(c, SEG, 0x29F1), 0x16, 0x1, {0x111, 0x79, 0x1C6, 0x12A}, 0x1, {0x158, 0x131}, 0x77); // "Wand"
	if (c.g8(g_flags + flag::ROOM13_BUNK_FOLDED_UP)) {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::USE, 0x0}, {verb::PULL, 0x0}}, codeStr(c, SEG, 0x29F6), 0x17, 0x1, {0x3C, 0x108, 0x9C, 0x149}, 0x1, {0xA3, 0x158}, 0x55); // "Pritsche"
	} else {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::USE, 0x0}, {verb::PRESS, 0x0}}, codeStr(c, SEG, 0x29F6), 0x17, 0x1, {0x3E, 0x129, 0xAB, 0x14B}, 0x1, {0xA3, 0x158}, 0x55); // "Pritsche"
	}
	c.callFar(22, 0x99D2, Args()); // DefineHotspot18
	c.s16(g_depthBands + 4, 0x3E7);
	c.s16(g_depthBands + 8, 0x0);
	c.s16(g_scaleBands + 6, 0x0);
	c.s16(g_scaleBands + 4, 0x12D);
	c.s16(g_scaleBands + 2, 0x131);
	c.s16(g_scaleBands, 0x157);
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	c.s8(g_drawMode, 0);
	if (!c.g8(g_flags + flag::CELL203_DOOR_CLOSED)) {
		placeAnimObject(c, 0x4, {0xC4, 0xAA}, 0x9, resource(1, 757237), 0x0);
	}
	if (c.g8(g_flags + flag::ROOM13_BUNK_FOLDED_UP)) {
		placeAnimObject(c, 0x3, {0x3A, 0x107}, 0x9, resource(1, 539220), 0x0);
	}
}

// procedure Room14Objects   (17:23FF), derived by tools/derive_setup.py
void Room14Objects(Ctx &c) {
	constexpr int SEG = 17;
	if (c.argB(6)) {
		spriteSetLoad(c, c.ds(g_objects + 4 * obj::SIZE), resource(1, 797909), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 5 * obj::SIZE), resource(1, 827941), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 6 * obj::SIZE), resource(1, 830073), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 7 * obj::SIZE), resource(1, 830713), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 8 * obj::SIZE), resource(1, 852929), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 9 * obj::SIZE), resource(1, 862817), 0x0);
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			if (c.g8(g_prevRoom) == room::R11_CELL_201) {
				objectInit(c, c.ds(g_hero), {0x13F, 0x133}, 0x1451F, 0x77, 0x2, 0x4, 0x1, 0x0);
			} else {
				if (c.g8(g_prevRoom) != room::R0F_PRISON_CORRIDOR_GUARD) {
					if (c.g8(g_prevRoom) != room::R12_CELL_202) {
						if (c.g8(g_prevRoom) != room::R13_CELL_203) {
							if (c.g8(g_prevRoom) != room::R16_BARRACKS_YARD) {
								objectInit(c, c.ds(g_hero), {0x13F, 0x133}, 0x1451F, 0x77, 0x2, 0x4, 0x1, 0x0);
							} else {
								objectInit(c, c.ds(g_hero), {0x13D, 0xD8}, 0x1451F, 0x33, 0x4, 0x4, 0x1, 0x0);
							}
						} else {
							objectInit(c, c.ds(g_hero), {0xEB, 0x133}, 0x1451F, 0x22, 0x2, 0x4, 0x1, 0x0);
						}
					} else {
						objectInit(c, c.ds(g_hero), {0x160, 0xF7}, 0x1451F, 0x55, 0x2, 0x4, 0x1, 0x0);
					}
				} else {
					objectInit(c, c.ds(g_hero), {0x13F, 0x133}, 0x1451F, 0x77, 0x2, 0x4, 0x1, 0x0);
				}
			}
		}
		objectInit(c, c.ds(g_objects + 4 * obj::SIZE), {0x4E, 0x51}, 0x0, 0x1, 0x9, 0x4, 0x1, 0x1);
		objectInit(c, c.ds(g_objects + 5 * obj::SIZE), {0x101, 0x9F}, 0x0, 0x2, 0x9, 0x4, 0x1, 0x1);
		objectInit(c, c.ds(g_objects + 6 * obj::SIZE), {0x120, 0xAE}, 0x0, 0x4, 0x9, 0x4, 0x1, 0x1);
		objectInit(c, c.ds(g_objects + 7 * obj::SIZE), {0x1E8, 0x51}, 0x0, 0x4, 0x9, 0x4, 0x1, 0x1);
		objectInit(c, c.ds(g_objects + 8 * obj::SIZE), {0x18D, 0x7E}, 0x0, 0x4, 0x9, 0x4, 0x1, 0x1);
		objectInit(c, c.ds(g_objects + 9 * obj::SIZE), {0x154, 0xAE}, 0x0, 0x4, 0x9, 0x4, 0x1, 0x1);
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 4 * obj::SIZE)).w(0x4).w(0x2)); // ObjectSetLoopAnim
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 5 * obj::SIZE)).w(0x4).w(0x2)); // ObjectSetLoopAnim
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 6 * obj::SIZE)).w(0x4).w(0x2)); // ObjectSetLoopAnim
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 7 * obj::SIZE)).w(0x4).w(0x2)); // ObjectSetLoopAnim
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 8 * obj::SIZE)).w(0x4).w(0x2)); // ObjectSetLoopAnim
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 9 * obj::SIZE)).w(0x4).w(0x2)); // ObjectSetLoopAnim
		if (c.g8(g_prevRoom) != room::R0F_PRISON_CORRIDOR_GUARD) {
			if (c.g8(g_prevRoom) < 17) {
				c.s8(g_firstRoom, 1);
			} else {
				if (c.g8(g_prevRoom) > 19) {
					c.s8(g_firstRoom, 1);
				}
			}
		}
		if (c.g8(g_firstRoom)) {
			if (c.g8(g_musicType) != 1) {
				if (c.g8(g_musicType) != 3) {
					if (c.g8(g_musicType) != 5) {
						if (c.g8(g_musicType) == 2) {
							musicLoad(c, 0x1, resource(5, 227148));
							musicLoad(c, 0x2, RES_NONE);
						} else {
							if (c.g8(g_musicType) == 4) {
								musicLoad(c, 0x1, resource(5, 227148));
								musicLoad(c, 0x2, RES_NONE);
							}
						}
					} else {
						musicLoad(c, 0x1, resource(5, 227148));
						musicLoad(c, 0x2, RES_NONE);
					}
				} else {
					musicLoad(c, 0x1, resource(5, 513077));
					musicLoad(c, 0x2, RES_NONE);
				}
			} else {
				musicLoad(c, 0x1, resource(5, 895732));
				musicLoad(c, 0x2, RES_NONE);
			}
			c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
		} else {
			if (c.g8(g_justLoaded)) {
				if (c.g8(g_musicType) != 1) {
					if (c.g8(g_musicType) != 3) {
						if (c.g8(g_musicType) != 5) {
							if (c.g8(g_musicType) == 2) {
								musicLoad(c, 0x1, resource(5, 227148));
								musicLoad(c, 0x2, RES_NONE);
							} else {
								if (c.g8(g_musicType) == 4) {
									musicLoad(c, 0x1, resource(5, 227148));
									musicLoad(c, 0x2, RES_NONE);
								}
							}
						} else {
							musicLoad(c, 0x1, resource(5, 227148));
							musicLoad(c, 0x2, RES_NONE);
						}
					} else {
						musicLoad(c, 0x1, resource(5, 513077));
						musicLoad(c, 0x2, RES_NONE);
					}
				} else {
					musicLoad(c, 0x1, resource(5, 895732));
					musicLoad(c, 0x2, RES_NONE);
				}
				c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
			}
		}
		sampleLoad(c, 0x1, resource(5, 1189981), 0x2B67);
		sampleLoad(c, 0x2, resource(5, 1542438), 0x2B67);
	}
	if (c.g8(g_flags + flag::CELL202_DOOR_CLOSED)) {
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x23D4), 0x12, 0x1, {0x16B, 0xB0, 0x17D, 0xFE}, 0x1, {0x160, 0xF7}, 0x11); // "Zellentür"
	} else {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::CLOSE, 0x0}}, codeStr(c, SEG, 0x23D4), 0x12, 0x1, {0x16B, 0xB0, 0x17D, 0xFE}, 0x1, {0x160, 0xF7}, 0x11); // "Zellentür"
	}
	if (c.g8(g_flags + flag::CELL203_DOOR_CLOSED)) {
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x23D4), 0x13, 0x1, {0xC7, 0x94, 0xEA, 0x131}, 0x1, {0xEB, 0x133}, 0x66); // "Zellentür"
	} else {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::CLOSE, 0x0}}, codeStr(c, SEG, 0x23D4), 0x13, 0x1, {0xC7, 0x94, 0xEA, 0x131}, 0x1, {0xEB, 0x133}, 0x66); // "Zellentür"
	}
	if (c.g8(g_flags + flag::ROOM3C_REACHED)) {
		defineHotspot(c, {}, codeStr(c, SEG, 0x23DE), 0x14, 0x1, {0xA3, 0x16F, 0x1F1, 0x18F}, 0x1, {0x13F, 0x133}, 0x33); // "Gang"
	} else {
		defineHotspot(c, {}, codeStr(c, SEG, 0x23E3), 0x14, 0x1, {0xA3, 0x16F, 0x1F1, 0x18F}, 0x1, {0x13F, 0x133}, 0x33); // "Zelle 201"
	}
	defineHotspot(c, {}, codeStr(c, SEG, 0x23ED), 0x15, 0x1, {0x151, 0xB0, 0x18B, 0xE2}, 0x0, {0x147, 0xE5}, 0xFF88); // "Dummy"
	if (c.g8(g_flags + flag::BLOCK2_EXIT_DOOR_CLOSED)) {
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x23F3), 0x16, 0x1, {0x136, 0xB2, 0x148, 0xD7}, 0x1, {0x13D, 0xD8}, 0x77); // "Ausgangstür"
	} else {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::CLOSE, 0x0}}, codeStr(c, SEG, 0x23F3), 0x16, 0x1, {0x136, 0xB2, 0x148, 0xD7}, 0x1, {0x13D, 0xD8}, 0x77); // "Ausgangstür"
	}
	c.s16(g_depthBands, 0x3E7);
	c.s16(g_depthBands + 4, 0xE3);
	c.s16(g_depthBands + 8, 0x0);
	c.s16(g_scaleBands + 0xC, 0x0);
	c.s16(g_scaleBands + 0xA, 0xD9);
	c.s16(g_scaleBands + 8, 0xFD);
	c.s16(g_scaleBands + 6, 0xFE);
	c.s16(g_scaleBands + 4, 0x115);
	c.s16(g_scaleBands + 2, 0x115);
	c.s16(g_scaleBands, 0x132);
	if (!c.g8(g_flags + flag::CELL203_DOOR_CLOSED)) {
		placeAnimObject(c, 0x3, {0xC2, 0x91}, 0x9, resource(1, 863313), 0x0);
	}
	if (!c.g8(g_flags + flag::CELL202_DOOR_CLOSED)) {
		placeAnimObject(c, 0x3, {0x16A, 0xAD}, 0x9, resource(1, 905047), 0x0);
	}
	if (!c.g8(g_flags + flag::BLOCK2_EXIT_DOOR_CLOSED)) {
		placeAnimObject(c, 0x2, {0x134, 0xAF}, 0x9, resource(1, 170237), 0x0);
	}
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	c.s8(g_drawMode, 0);
}

// procedure Room15Objects   (17:2110), derived by tools/derive_setup.py
void Room15Objects(Ctx &c) {
	constexpr int SEG = 17;
	if (c.argB(6)) {
		spriteSetLoad(c, c.ds(g_objects + 4 * obj::SIZE), resource(1, 225773), 0x0);
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			objectInit(c, c.ds(g_hero), {0x13C, 0xE2}, 0x1451F, 0x11, 0x0, 0x4, 0x0, 0x0);
		}
		c.s8(g_hero + obj::LAYER, 255);
		objectInit(c, c.ds(g_objects + 4 * obj::SIZE), {0x1A9, 0x8C}, 0x0, 0x1, 0x9, 0x4, 0x1, 0x1);
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 4 * obj::SIZE)).w(0x2).w(0xC)); // ObjectSetLoopAnim
		c.s8(g_firstRoom, 1);
		if (c.g8(g_musicType) != 1) {
			if (c.g8(g_musicType) != 3) {
				if (c.g8(g_musicType) != 5) {
					if (c.g8(g_musicType) == 2) {
						musicLoad(c, 0x1, resource(5, 290861));
						musicLoad(c, 0x2, RES_NONE);
					} else {
						if (c.g8(g_musicType) == 4) {
							musicLoad(c, 0x1, resource(5, 290861));
							musicLoad(c, 0x2, RES_NONE);
						}
					}
				} else {
					musicLoad(c, 0x1, resource(5, 290861));
					musicLoad(c, 0x2, RES_NONE);
				}
			} else {
				musicLoad(c, 0x1, resource(5, 576824));
				musicLoad(c, 0x2, RES_NONE);
			}
		} else {
			musicLoad(c, 0x1, resource(5, 1162684));
			musicLoad(c, 0x2, RES_NONE);
		}
		c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
	}
	if (c.g8(g_flags + flag::ROOM15_SLEEPING_GUARD_NOTICED)) {
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x20D9), 0x12, 0x1, {0x186, 0x8D, 0x1D4, 0xF3}, 0x1, {0x13C, 0xE2}, 0x11); // "Wächter"
	} else {
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x20D4), 0x12, 0x1, {0x186, 0x8D, 0x1D4, 0xF3}, 0x1, {0x13C, 0xE2}, 0x11); // "Mann"
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x20E1), 0x13, 0x1, {0x102, 0xDE, 0x1D0, 0x10C}, 0x1, {0x13C, 0xE2}, 0x11); // "Tisch"
	if (c.g8(g_flags + flag::ROOM15_MASTER_KEY_NOTICED)) {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x5}, {verb::IGNORE, 0x1}}, codeStr(c, SEG, 0x20FB), 0x14, 0x1, {0x146, 0xE3, 0x166, 0xEF}, 0x1, {0x13C, 0xE2}, 0x11); // "Hauptschlüssel"
	} else {
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x20E7), 0x14, 0x1, {0x146, 0xE3, 0x166, 0xEF}, 0x1, {0x13C, 0xE2}, 0x11); // "Objekt der Begierde"
	}
	defineHotspot(c, {}, codeStr(c, SEG, 0x210A), 0x15, 0x1, {0x0, 0x141, 0x27F, 0x18F}, 0x1, {0x13C, 0xE2}, 0x11); // "Zelle"
	c.s16(g_depthBands + 4, 0x3E7);
	c.s16(g_depthBands + 8, 0x0);
	c.s16(g_scaleBands, 0x0);
	if (!c.g8(g_flags + flag::MASTER_KEY_ON_TABLE)) {
		placeAnim(c, {0x143, 0xDF}, 0x9, resource(1, 232179), 0x14);
	}
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	c.s8(g_drawMode, 0);
}

// procedure Room16Objects   (17:1BB7), derived by tools/derive_setup.py
void Room16Objects(Ctx &c) {
	constexpr int SEG = 17;
	if (c.argB(6)) {
		spriteSetLoad(c, c.ds(g_objects + 4 * obj::SIZE), resource(1, 2271686), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 5 * obj::SIZE), resource(1, 2917534), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 5 * obj::SIZE), resource(1, 2951122), 0x4);
		spriteSetLoad(c, c.ds(g_objects + 5 * obj::SIZE), resource(1, 2984710), 0x8);
		spriteSetLoad(c, c.ds(g_objects + 5 * obj::SIZE), resource(1, 3018298), 0xC);
		spriteSetLoad(c, c.ds(g_objects + 5 * obj::SIZE), resource(1, 3051886), 0x10);
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			if (c.g8(g_flags + flag::ROOM16_ESCAPE_SEQ_PENDING)) {
				objectInit(c, c.ds(g_hero), {0x10B, 0x15E}, 0x1451F, 0x77, 0x4, 0x4, 0x0, 0x0);
			} else {
				if (c.g8(g_prevRoom) != room::R1A_WAHRINGEN_GATE) {
					if (c.g8(g_prevRoom) != room::R3C_NOTICE_BOARD) {
						if (c.g8(g_prevRoom) != room::R3D_NUT_STORE) {
							if (c.g8(g_prevRoom) == room::R14_PRISON_CORRIDOR_REAR) {
								objectInit(c, c.ds(g_hero), {0xD0, 0xEA}, 0x1451F, 0x22, 0x4, 0x4, 0x1, 0x0);
							}
						} else {
							objectInit(c, c.ds(g_hero), {0x164, 0x11A}, 0x1451F, 0x44, 0x4, 0x4, 0x1, 0x0);
						}
					} else {
						objectInit(c, c.ds(g_hero), {0x136, 0xE2}, 0x1451F, 0x33, 0x4, 0x4, 0x1, 0x0);
					}
				} else {
					objectInit(c, c.ds(g_hero), {0x10B, 0x15E}, 0x1451F, 0x77, 0x4, 0x4, 0x1, 0x0);
				}
			}
		}
		objectInit(c, c.ds(g_objects + 4 * obj::SIZE), {0x129, 0x166}, 0x0, 0x1, 0x9, 0x4, 0x1, 0x1);
		objectInit(c, c.ds(g_objects + 5 * obj::SIZE), {0x1F4, 0x30}, 0x0, 0x1, 0x9, 0x4, c.g8(g_flags + flag::FUEL_LEAK_ALARM_RAISED), 0x1);
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 4 * obj::SIZE)).w(0x1).w(0xFFFF)); // ObjectSetLoopAnim
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 5 * obj::SIZE)).w(0x14).w(0x2)); // ObjectSetLoopAnim
		if (c.g8(g_flags + flag::ROOM16_ESCAPE_SEQ_PENDING)) {
			c.s8(g_hero + obj::LAYER, 255);
		}
		if (c.g8(g_prevRoom) != room::R3C_NOTICE_BOARD) {
			c.s8(g_firstRoom, 1);
		}
		if (c.g8(g_firstRoom)) {
			if (c.g8(g_musicType) != 1) {
				if (c.g8(g_musicType) != 3) {
					if (c.g8(g_musicType) != 5) {
						if (c.g8(g_musicType) == 2) {
							musicLoad(c, 0x1, resource(5, 255023));
							musicLoad(c, 0x2, resource(5, 74475));
						} else {
							if (c.g8(g_musicType) == 4) {
								musicLoad(c, 0x1, resource(5, 255023));
								musicLoad(c, 0x2, resource(5, 74475));
							}
						}
					} else {
						musicLoad(c, 0x1, resource(5, 255023));
						musicLoad(c, 0x2, resource(5, 74475));
					}
				} else {
					musicLoad(c, 0x1, resource(5, 540982));
					musicLoad(c, 0x2, resource(5, 366715));
				}
			} else {
				musicLoad(c, 0x1, resource(5, 1093576));
				musicLoad(c, 0x2, resource(5, 980628));
			}
			c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
		} else {
			if (c.g8(g_justLoaded)) {
				if (c.g8(g_musicType) != 1) {
					if (c.g8(g_musicType) != 3) {
						if (c.g8(g_musicType) != 5) {
							if (c.g8(g_musicType) == 2) {
								musicLoad(c, 0x1, resource(5, 255023));
								musicLoad(c, 0x2, resource(5, 74475));
							} else {
								if (c.g8(g_musicType) == 4) {
									musicLoad(c, 0x1, resource(5, 255023));
									musicLoad(c, 0x2, resource(5, 74475));
								}
							}
						} else {
							musicLoad(c, 0x1, resource(5, 255023));
							musicLoad(c, 0x2, resource(5, 74475));
						}
					} else {
						musicLoad(c, 0x1, resource(5, 540982));
						musicLoad(c, 0x2, resource(5, 366715));
					}
				} else {
					musicLoad(c, 0x1, resource(5, 1093576));
					musicLoad(c, 0x2, resource(5, 980628));
				}
				c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
			}
		}
	}
	if (!c.g8(g_flags + flag::FUEL_LEAK_ALARM_RAISED)) {
		c.s8(g_objects + 5 * obj::SIZE + obj::LAYER, 255);
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x1B63), 0x12, 0x2, {0x7A, 0x72, 0x22B, 0xBE}, 0x1, {0x101, 0xF3}, 0xFF88); // "Gelände"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x1B6B), 0x13, 0x1, {0xAD, 0x92, 0x144, 0xEA}, 0x1, {0x136, 0xE2}, 0x77); // "Stabsgebäude"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x1B78), 0x14, 0x2, {0x9, 0x93, 0x7B, 0xD7}, 0x1, {0xDB, 0xF4}, 0x66); // "Unterkünfte"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TALK_TO, 0x0}}, codeStr(c, SEG, 0x1B84), 0x15, 0x1, {0xF7, 0x160, 0x118, 0x17F}, 0x1, {0x114, 0x167}, 0x22); // "Wachsoldat"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x1B8F), 0x16, 0x2, {0x135, 0x7D, 0x183, 0xA9}, 0x1, {0x10C, 0xFE}, 0xFF88); // "Ufo"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x1B93), 0x17, 0x2, {0x157, 0xE7, 0x1A1, 0x122}, 0x1, {0x164, 0x11A}, 0xFF88); // "Schuppen"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x1B9C), 0x18, 0x2, {0x4F, 0xFA, 0x9C, 0x128}, 0x1, {0x103, 0x115}, 0x55); // "Bunker"
	if (c.g8(g_flags + flag::ROOM16_SHED_DOOR_LOCKED)) {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::OPEN, 0x1}}, codeStr(c, SEG, 0x1BA3), 0x19, 0x1, {0x161, 0x106, 0x16E, 0x11A}, 0x1, {0x164, 0x11A}, 0xFF88); // "Schuppentür"
	} else {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::CLOSE, 0x0}}, codeStr(c, SEG, 0x1BA3), 0x19, 0x1, {0x161, 0x106, 0x16E, 0x11A}, 0x1, {0x164, 0x11A}, 0xFF88); // "Schuppentür"
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x1BAF), 0x1A, 0x1, {0xCA, 0xDE, 0xD4, 0xEC}, 0x1, {0xD0, 0xEA}, 0x66); // "Eingang"
	c.s16(g_depthBands + 4, 0x3E7);
	c.s16(g_depthBands + 8, 0x0);
	if (c.g8(g_flags + flag::ROOM16_ESCAPE_SEQ_PENDING)) {
		seqSetup1(c, {0x50, 0x45}, resource(6, 3891152), 0x0, 0x1, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x1);
		c.s8(g_leaveRoom, 1);
		c.s8(g_room, room::R17_SOLDIERS_DEPARTURE);
		c.s8(g_flags + flag::ROOM16_ESCAPE_SEQ_PENDING, 0);
	}
	c.s16(g_scaleBands + 0xE, 0xC8);
	c.s16(g_scaleBands + 0xC, 0x258);
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	c.s8(g_drawMode, 0);
	if (!c.g8(g_flags + flag::ROOM16_SHED_DOOR_LOCKED)) {
		placeAnim(c, {0x15E, 0x103}, 0x9, resource(1, 1979061), 0x0);
	}
}

// procedure Room17Objects   (17:169C), derived by tools/derive_setup.py
void Room17Objects(Ctx &c) {
	constexpr int SEG = 17;
	if (c.argB(6)) {
		spriteSetLoad(c, c.ds(g_objects + 4 * obj::SIZE), resource(1, 1463769), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 5 * obj::SIZE), resource(1, 1473985), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 6 * obj::SIZE), resource(1, 1475813), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 7 * obj::SIZE), resource(1, 1478988), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 8 * obj::SIZE), resource(1, 3380515), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 9 * obj::SIZE), resource(1, 3384178), 0x0);
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			objectInit(c, c.ds(g_hero), {0xF6, 0x108}, 0x1451F, 0x11, 0x4, 0x4, 0x0, 0x0);
		}
		objectInit(c, c.ds(g_objects + 4 * obj::SIZE), {0x62, 0x44}, 0x0, 0x1, 0x9, 0x4, 0x1, 0x1);
		objectInit(c, c.ds(g_objects + 5 * obj::SIZE), {0x97, 0x14}, 0x0, 0x1, 0x9, 0x4, 0x1, 0x1);
		objectInit(c, c.ds(g_objects + 6 * obj::SIZE), {0xA9, 0x67}, 0x0, 0x1, 0x9, 0x4, 0x1, 0x1);
		objectInit(c, c.ds(g_objects + 7 * obj::SIZE), {0x9C, 0x4C}, 0x0, 0x1, 0x9, 0x4, 0x1, 0x1);
		objectInit(c, c.ds(g_objects + 8 * obj::SIZE), {0x110, 0x90}, 0x0, 0x1, 0x9, 0x4, 0x1, 0x1);
		objectInit(c, c.ds(g_objects + 9 * obj::SIZE), {0x155, 0x84}, 0x0, 0x1, 0x9, 0x4, 0x1, 0x1);
		c.callFar(24, 0x4DFD, Args().w(0x1).w(0x15E).w(0x1).w(0x2).w(0x2).w(0x2).w(0x2).w(0x2).w(0x3).w(0x3).w(0x3).w(0x3).w(0x3).w(0x2).w(0x2).w(0x2).w(0x2).w(0x2).w(0x3).w(0x3).w(0x3).w(0x3).w(0x1).w(0x4).w(0x4).w(0x4).w(0x4).w(0x4).w(0x1).w(0x1).w(0x1).w(0x1).w(0x1).w(0x4).w(0x4).w(0x4).w(0x4).w(0x4).w(0x1).w(0x1).w(0x1).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(c.ds(g_objects + 4 * obj::SIZE)).w(0x2)); // ObjectSetRandomSequence
		c.callFar(24, 0x4DFD, Args().w(0x2).w(0x15E).w(0x1).w(0x2).w(0x2).w(0x1).w(0x1).w(0x1).w(0x1).w(0x2).w(0x2).w(0x1).w(0x3).w(0x4).w(0x4).w(0x3).w(0x3).w(0x4).w(0x4).w(0x3).w(0x3).w(0x4).w(0x4).w(0x3).w(0x3).w(0x5).w(0x5).w(0x6).w(0x6).w(0x5).w(0x5).w(0x6).w(0x6).w(0x5).w(0x5).w(0x6).w(0x6).w(0x5).w(0x5).w(0x1).w(0x1).w(0x2).w(0x2).w(0x1).w(0x1).w(0x2).w(0x2).w(0x1).w(0x1).w(0x7).w(0x8).w(0x8).w(0x7).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(c.ds(g_objects + 5 * obj::SIZE)).w(0x2)); // ObjectSetRandomSequence
		c.callFar(24, 0x4C9F, Args().p(c.ds(g_objects + 6 * obj::SIZE)).w(0x7).w(0x5).w(0xC8)); // ObjectSetRandomAnim
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 7 * obj::SIZE)).w(0x2).w(0x5)); // ObjectSetLoopAnim
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 8 * obj::SIZE)).w(0x1).w(0xFFFF)); // ObjectSetLoopAnim
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 9 * obj::SIZE)).w(0x1).w(0xFFFF)); // ObjectSetLoopAnim
		if (c.g8(g_flags + flag::ROOM17_ARRESTED_SCENE_PENDING)) {
			c.s8(g_objects + 9 * obj::SIZE + obj::LAYER, 255);
		}
		c.s8(g_hero + obj::LAYER, 255);
		if (c.g8(g_prevRoom) != room::R17_SOLDIERS_DEPARTURE) {
			c.s8(g_firstRoom, 1);
		}
		if (c.g8(g_firstRoom)) {
			if (c.g8(g_musicType) != 1) {
				if (c.g8(g_musicType) != 3) {
					if (c.g8(g_musicType) != 5) {
						if (c.g8(g_musicType) == 2) {
							musicLoad(c, 0x1, resource(5, 268316));
							musicLoad(c, 0x2, RES_NONE);
						} else {
							if (c.g8(g_musicType) == 4) {
								musicLoad(c, 0x1, resource(5, 268316));
								musicLoad(c, 0x2, RES_NONE);
							}
						}
					} else {
						musicLoad(c, 0x1, resource(5, 268316));
						musicLoad(c, 0x2, RES_NONE);
					}
				} else {
					musicLoad(c, 0x1, resource(5, 554227));
					musicLoad(c, 0x2, RES_NONE);
				}
			} else {
				musicLoad(c, 0x1, resource(5, 1110758));
				musicLoad(c, 0x2, RES_NONE);
			}
			c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
		} else {
			if (c.g8(g_justLoaded)) {
				if (c.g8(g_musicType) != 1) {
					if (c.g8(g_musicType) != 3) {
						if (c.g8(g_musicType) != 5) {
							if (c.g8(g_musicType) == 2) {
								musicLoad(c, 0x1, resource(5, 268316));
								musicLoad(c, 0x2, RES_NONE);
							} else {
								if (c.g8(g_musicType) == 4) {
									musicLoad(c, 0x1, resource(5, 268316));
									musicLoad(c, 0x2, RES_NONE);
								}
							}
						} else {
							musicLoad(c, 0x1, resource(5, 268316));
							musicLoad(c, 0x2, RES_NONE);
						}
					} else {
						musicLoad(c, 0x1, resource(5, 554227));
						musicLoad(c, 0x2, RES_NONE);
					}
				} else {
					musicLoad(c, 0x1, resource(5, 1110758));
					musicLoad(c, 0x2, RES_NONE);
				}
				c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
			}
		}
	}
	if (c.g8(g_flags + flag::ROOM17_ARRESTED_SCENE_PENDING)) {
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x168B), 0x12, 0x1, {0x190, 0x30, 0xE3, 0x8E}, 0x1, {0xF6, 0x108}, 0x11); // "Drakken"
	} else {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TALK_TO, 0x0}}, codeStr(c, SEG, 0x168B), 0x12, 0x1, {0x14F, 0x87, 0x173, 0x10C}, 0x1, {0xF6, 0x108}, 0x11); // "Drakken"
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x1693), 0x13, 0x1, {0x57, 0x30, 0xE3, 0x8E}, 0x1, {0xF6, 0x108}, 0x11); // "Soldaten"
	c.s16(g_depthBands + 4, 0x3E7);
	c.s16(g_depthBands + 8, 0x0);
	c.s16(g_scaleBands, 0x0);
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	c.s8(g_drawMode, 0);
	if (c.g8(g_flags + flag::ROOM17_ARRESTED_SCENE_PENDING)) {
		placeAnim(c, {0x18C, 0x2}, 0x9, resource(1, 3394748), 0x0);
		startDialog(c, dlg::HELLAMI_ESCAPE_TRICK, 0x12, 0x1, 0x0, 0x0, 0x0, 0x0);
	} else {
		placeAnim(c, {0x146, 0x85}, 0x9, resource(1, 3387841), 0x0);
	}
}

// procedure Room19Objects   (15:2D11), derived by tools/derive_setup.py
void Room19Objects(Ctx &c) {
	constexpr int SEG = 15;
	if (c.argB(6)) {
		spriteSetLoad(c, c.ds(g_objects + 4 * obj::SIZE), resource(1, 1964951), 0x0);
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			if (c.g8(g_prevRoom) != room::R0A_GUARD_CAPTAIN) {
				if (c.g8(g_prevRoom) != room::R18_STABLES) {
					if (c.g8(g_prevRoom) != room::R1A_WAHRINGEN_GATE) {
						if (c.g8(g_prevRoom) != room::R2F_SHADY_MEN) {
							objectInit(c, c.ds(g_hero), {0x37, 0x178}, 0x1451F, 0x11, 0x4, 0x4, 0x1, 0x0);
						} else {
							objectInit(c, c.ds(g_hero), {0x105, 0x13D}, 0x1451F, 0x33, 0x6, 0x4, 0x1, 0x0);
						}
					} else {
						objectInit(c, c.ds(g_hero), {0x27E, 0x11C}, 0x1451F, 0x11, 0x8, 0x4, 0x1, 0x0);
						c.callFar(22, 0x737B, Args().w(0x246).w(0x11C).w(0x55)); // SetHeroEntryWalk
					}
				} else {
					objectInit(c, c.ds(g_hero), {0x2F, 0x116}, 0x1451F, 0x66, 0x8, 0x4, 0x1, 0x0);
					c.callFar(22, 0x737B, Args().w(0x6E).w(0x152).w(0x22)); // SetHeroEntryWalk
				}
			} else {
				objectInit(c, c.ds(g_hero), {0xC3, 0x162}, 0x1451F, 0x33, 0x4, 0x4, 0x1, 0x0);
			}
		}
		objectInit(c, c.ds(g_objects + 4 * obj::SIZE), {0x191, 0xED}, 0x0, 0x1, 0x9, 0x4, 0x1, 0x1);
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 4 * obj::SIZE)).w(0x1).w(0xFFFF)); // ObjectSetLoopAnim
		if (c.g8(g_prevRoom) != room::R18_STABLES) {
			if (c.g8(g_prevRoom) != room::R1A_WAHRINGEN_GATE) {
				c.s8(g_firstRoom, 1);
			}
		}
		if (c.g8(g_firstRoom)) {
			if (c.g8(g_musicType) != 1) {
				if (c.g8(g_musicType) != 3) {
					if (c.g8(g_musicType) != 5) {
						if (c.g8(g_musicType) == 2) {
							musicLoad(c, 0x1, resource(5, 39410));
							musicLoad(c, 0x2, resource(5, 290861));
						} else {
							if (c.g8(g_musicType) == 4) {
								musicLoad(c, 0x1, resource(5, 39410));
								musicLoad(c, 0x2, resource(5, 290861));
							}
						}
					} else {
						musicLoad(c, 0x1, resource(5, 39410));
						musicLoad(c, 0x2, resource(5, 290861));
					}
				} else {
					musicLoad(c, 0x1, resource(5, 331763));
					musicLoad(c, 0x2, resource(5, 576824));
				}
			} else {
				musicLoad(c, 0x1, resource(5, 935894));
				musicLoad(c, 0x2, resource(5, 1162684));
			}
			c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
		} else {
			if (c.g8(g_justLoaded)) {
				if (c.g8(g_musicType) != 1) {
					if (c.g8(g_musicType) != 3) {
						if (c.g8(g_musicType) != 5) {
							if (c.g8(g_musicType) == 2) {
								musicLoad(c, 0x1, resource(5, 39410));
								musicLoad(c, 0x2, resource(5, 290861));
							} else {
								if (c.g8(g_musicType) == 4) {
									musicLoad(c, 0x1, resource(5, 39410));
									musicLoad(c, 0x2, resource(5, 290861));
								}
							}
						} else {
							musicLoad(c, 0x1, resource(5, 39410));
							musicLoad(c, 0x2, resource(5, 290861));
						}
					} else {
						musicLoad(c, 0x1, resource(5, 331763));
						musicLoad(c, 0x2, resource(5, 576824));
					}
				} else {
					musicLoad(c, 0x1, resource(5, 935894));
					musicLoad(c, 0x2, resource(5, 1162684));
				}
				c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
			}
		}
		sampleLoad(c, 0x1, resource(5, 1199906), 0x2B67);
	}
	defineHotspot(c, {}, codeStr(c, SEG, 0x2CA1), 0x12, 0x2, {0x50, 0x94, 0x82, 0x14A}, 0x1, {0x27, 0x10E}, 0x66); // "Flugplatz"
	defineHotspot(c, {}, codeStr(c, SEG, 0x2CAB), 0x13, 0x2, {0x23A, 0x37, 0x27F, 0x18A}, 0x1, {0x27E, 0x11C}, 0x11); // "Ausgang"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x2CB3), 0x14, 0x1, {0xDD, 0x5F, 0x16A, 0x140}, 0x1, {0x10D, 0x14E}, 0xFF88); // "Wirtshaus"
	defineHotspot(c, {}, codeStr(c, SEG, 0x2CBD), 0x15, 0x1, {0xE1, 0xC5, 0x108, 0x136}, 0x1, {0x105, 0x13D}, 0x77); // "Eingang"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x2CC5), 0x16, 0x1, {0x165, 0xA8, 0x1C5, 0x154}, 0x1, {0x156, 0x170}, 0xFF88); // "Warenstand"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x2CD0), 0x17, 0x1, {0x194, 0xB6, 0x1C7, 0xE7}, 0x1, {0x156, 0x170}, 0xFF88); // "Schweinsbohnen"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x2CDF), 0x18, 0x1, {0x1F2, 0xEB, 0x24A, 0x124}, 0x1, {0x1DA, 0x169}, 0x11); // "Golaanüsse"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x2CEA), 0x19, 0x1, {0x22D, 0x114, 0x27D, 0x16F}, 0x1, {0x1DB, 0x180}, 0x11); // "Bullerkohl"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x2CF5), 0x1A, 0x1, {0x14E, 0xF1, 0x189, 0x11C}, 0x1, {0x156, 0x170}, 0xFF88); // "Dapfsalat"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x2CFF), 0x1B, 0x1, {0x21, 0x13E, 0x47, 0x15A}, c.g8(g_flags + flag::ROOM19_CRATE_HIDDEN), {0x4C, 0x166}, 0x66); // "Holzkiste"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TALK_TO, 0x0}}, codeStr(c, SEG, 0x2D09), 0x1C, 0x1, {0x18A, 0xDE, 0x1B2, 0x15F}, 0x1, {0x156, 0x170}, 0xFF88); // "Magolia"
	c.s16(g_depthBands + 4, 0x3E7);
	c.s16(g_depthBands + 8, 0x14B);
	c.s16(g_depthBands + 0xC, 0x134);
	c.s16(g_depthBands + 0x10, 0x0);
	c.s16(g_scaleBands + 0xA, 0x0);
	c.s16(g_scaleBands + 8, 0x106);
	c.s16(g_scaleBands + 6, 0x107);
	c.s16(g_scaleBands + 4, 0x130);
	c.s16(g_scaleBands + 2, 0x131);
	c.s16(g_scaleBands, 0x165);
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	c.s8(g_drawMode, 3);
	c.callFar(22, 0x73B7, Args().p(c.ds(g_shadow)).w(0x37)); // BuildShadeTable
	if (!c.g8(g_flags + flag::ROOM19_CRATE_HIDDEN)) {
		placeAnim(c, {0x1D, 0x138}, 0x9, resource(1, 1986246), 0x1B);
	}
}

// procedure Room1AObjects   (15:28FF), derived by tools/derive_setup.py
void Room1AObjects(Ctx &c) {
	constexpr int SEG = 15;
	if (c.argB(6)) {
		spriteSetLoad(c, c.ds(g_objects + 4 * obj::SIZE), resource(1, 1965511), 0x0);
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			if (c.g8(g_prevRoom) != room::R0A_GUARD_CAPTAIN) {
				if (c.g8(g_prevRoom) != room::R19_MARKET_SQUARE) {
					if (c.g8(g_prevRoom) != room::R16_BARRACKS_YARD) {
						objectInit(c, c.ds(g_hero), {0x5B, 0x172}, 0x1451F, 0x11, 0x4, 0x4, 0x1, 0x0);
					} else {
						objectInit(c, c.ds(g_hero), {0x17A, 0x172}, 0x1451F, 0x55, 0x4, 0x4, 0x1, 0x0);
						placeAnim(c, {0x18F, 0xCF}, 0x9, resource(1, 1315213), 0x0);
						seqSetup1(c, {0x156, 0xBE}, resource(9, 2670314), 0xA, 0x0, 0x1, {0x18F, 0xCF}, 0x9, resource(1, 1323380), 0x0, 0x0, 0x0, 0x1);
					}
				} else {
					objectInit(c, c.ds(g_hero), {0x5B, 0x172}, 0x1451F, 0x11, 0x4, 0x4, 0x1, 0x0);
					c.callFar(22, 0x737B, Args().w(0xC8).w(0x178).w(0x22)); // SetHeroEntryWalk
				}
			} else {
				objectInit(c, c.ds(g_hero), {0x19, 0x184}, 0x1451F, 0x33, 0x2, 0x4, 0x1, 0x0);
			}
		}
		objectInit(c, c.ds(g_objects + 4 * obj::SIZE), {0x21A, 0x125}, 0x0, 0x1, 0x9, 0x4, 0x1, 0x1);
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 4 * obj::SIZE)).w(0x1).w(0xFFFF)); // ObjectSetLoopAnim
		if (c.g8(g_prevRoom) != room::R19_MARKET_SQUARE) {
			c.s8(g_firstRoom, 1);
		}
		if (c.g8(g_firstRoom)) {
			if (c.g8(g_musicType) != 1) {
				if (c.g8(g_musicType) != 3) {
					if (c.g8(g_musicType) != 5) {
						if (c.g8(g_musicType) == 2) {
							musicLoad(c, 0x1, resource(5, 39410));
							musicLoad(c, 0x2, resource(5, 290861));
						} else {
							if (c.g8(g_musicType) == 4) {
								musicLoad(c, 0x1, resource(5, 39410));
								musicLoad(c, 0x2, resource(5, 290861));
							}
						}
					} else {
						musicLoad(c, 0x1, resource(5, 39410));
						musicLoad(c, 0x2, resource(5, 290861));
					}
				} else {
					musicLoad(c, 0x1, resource(5, 331763));
					musicLoad(c, 0x2, resource(5, 576824));
				}
			} else {
				musicLoad(c, 0x1, resource(5, 935894));
				musicLoad(c, 0x2, resource(5, 1162684));
			}
			c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
		} else {
			if (c.g8(g_justLoaded)) {
				if (c.g8(g_musicType) != 1) {
					if (c.g8(g_musicType) != 3) {
						if (c.g8(g_musicType) != 5) {
							if (c.g8(g_musicType) == 2) {
								musicLoad(c, 0x1, resource(5, 39410));
								musicLoad(c, 0x2, resource(5, 290861));
							} else {
								if (c.g8(g_musicType) == 4) {
									musicLoad(c, 0x1, resource(5, 39410));
									musicLoad(c, 0x2, resource(5, 290861));
								}
							}
						} else {
							musicLoad(c, 0x1, resource(5, 39410));
							musicLoad(c, 0x2, resource(5, 290861));
						}
					} else {
						musicLoad(c, 0x1, resource(5, 331763));
						musicLoad(c, 0x2, resource(5, 576824));
					}
				} else {
					musicLoad(c, 0x1, resource(5, 935894));
					musicLoad(c, 0x2, resource(5, 1162684));
				}
				c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
			}
		}
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x28BC), 0x12, 0x1, {0x5D, 0x37, 0x115, 0x85}, 0x1, {0xC0, 0x172}, 0x77); // "Wahringen"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x28C6), 0x13, 0x1, {0xFE, 0xC6, 0x18C, 0x171}, 0x1, {0x12D, 0x173}, 0xFF88); // "Mauer"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x28CC), 0x14, 0x1, {0x0, 0x37, 0x87, 0x17D}, 0x1, {0xB9, 0x18F}, 0x66); // "Häuschen"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x28D5), 0x15, 0x1, {0x192, 0xD2, 0x1E2, 0x16D}, 0x1, {0x17A, 0x172}, 0x11); // "Kasernentor"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TALK_TO, 0x0}}, codeStr(c, SEG, 0x28E1), 0x16, 0x1, {0x206, 0x11C, 0x229, 0x16E}, 0x1, {0x1DA, 0x17B}, 0xFF88); // "Wachsoldat"
	defineHotspot(c, {}, codeStr(c, SEG, 0x28EC), 0x17, 0x1, {0x76, 0xF3, 0xE9, 0x180}, 0x1, {0x5B, 0x172}, 0x55); // "Marktplatz"
	defineHotspot(c, {}, codeStr(c, SEG, 0x28F7), 0x18, 0x1, {0x0, 0xF2, 0x47, 0x17D}, 0x1, {0x19, 0x184}, 0x77); // "Eingang"
	c.s16(g_depthBands, 0x3E7);
	c.s16(g_depthBands + 4, 0x182);
	c.s16(g_depthBands + 8, 0x0);
	c.s16(g_scaleBands + 6, 0x0);
	c.s16(g_scaleBands + 4, 0x172);
	c.s16(g_scaleBands + 2, 0x17C);
	c.s16(g_scaleBands, 0x1A4);
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	c.s8(g_drawMode, 0);
}

// procedure Room1BObjects   (17:0FB2), derived by tools/derive_setup.py
void Room1BObjects(Ctx &c) {
	constexpr int SEG = 17;
	if (c.argB(6)) {
		spriteSetLoad(c, c.ds(g_objects + 4 * obj::SIZE), resource(1, 1500843), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 5 * obj::SIZE), resource(1, 1579092), 0x0);
		if (!c.g8(g_flags + flag::ROOM1B_NUT_FALL_SETUP_DONE)) {
			if (c.g8(g_flags + flag::HELLAMI_LEFT_LAKE)) {
				if (c.g8(g_flags + flag::BOUGHT_CLIMBING_GEAR)) {
					c.s8(g_flags + flag::ROOM1B_NUT_FALL_SETUP_DONE, 1);
					c.s8(g_flags + flag::ROOM1B_NUTS_FLOATING_IN_LAKE, 1);
					c.s8(g_flags + flag::ROOM1B_NUTS_ON_TREE, 0);
					c.s8(g_flags + flag::ROOM1B_SINGLE_NUT_PRESENT, 1);
					c.s8(g_flags + flag::ROOM1B_LAKE_SHADOW_PRESENT, 1);
				}
			}
		}
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			if (c.g8(g_prevRoom) != room::R1C_CLIFF_PATH) {
				if (c.g8(g_prevRoom) != room::R1D_FORK_IN_THE_ROAD) {
					objectInit(c, c.ds(g_hero), {0xB9, 0x142}, 0x1451F, 0x22, 0x4, 0x4, 0x1, 0x0);
				} else {
					objectInit(c, c.ds(g_hero), {0xA, 0x156}, 0x1451F, 0x11, 0x4, 0x4, 0x1, 0x0);
					c.callFar(22, 0x737B, Args().w(0x37).w(0x156).w(0x11)); // SetHeroEntryWalk
				}
			} else {
				objectInit(c, c.ds(g_hero), {0xA4, 0xBA}, 0x1451F, 0x11, 0x4, 0x4, 0x1, 0x0);
			}
		}
		if (c.g8(g_flags + flag::ROOM1B_ARRIVAL_SEQ_PENDING)) {
			c.s8(g_hero + obj::LAYER, 255);
			c.s8(g_firstRoom, 1);
		}
		if (c.g8(g_firstRoom)) {
			if (c.g8(g_musicType) != 1) {
				if (c.g8(g_musicType) != 3) {
					if (c.g8(g_musicType) != 5) {
						if (c.g8(g_musicType) == 2) {
							musicLoad(c, 0x1, resource(5, 176943));
							musicLoad(c, 0x2, resource(5, 0));
						} else {
							if (c.g8(g_musicType) == 4) {
								musicLoad(c, 0x1, resource(5, 176943));
								musicLoad(c, 0x2, resource(5, 0));
							}
						}
					} else {
						musicLoad(c, 0x1, resource(5, 176943));
						musicLoad(c, 0x2, resource(5, 0));
					}
				} else {
					musicLoad(c, 0x1, resource(5, 466727));
					musicLoad(c, 0x2, resource(5, 303318));
				}
			} else {
				musicLoad(c, 0x1, resource(5, 1045554));
				musicLoad(c, 0x2, resource(5, 895732));
			}
			c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
		} else {
			if (c.g8(g_justLoaded)) {
				if (c.g8(g_musicType) != 1) {
					if (c.g8(g_musicType) != 3) {
						if (c.g8(g_musicType) != 5) {
							if (c.g8(g_musicType) == 2) {
								musicLoad(c, 0x1, resource(5, 176943));
								musicLoad(c, 0x2, resource(5, 0));
							} else {
								if (c.g8(g_musicType) == 4) {
									musicLoad(c, 0x1, resource(5, 176943));
									musicLoad(c, 0x2, resource(5, 0));
								}
							}
						} else {
							musicLoad(c, 0x1, resource(5, 176943));
							musicLoad(c, 0x2, resource(5, 0));
						}
					} else {
						musicLoad(c, 0x1, resource(5, 466727));
						musicLoad(c, 0x2, resource(5, 303318));
					}
				} else {
					musicLoad(c, 0x1, resource(5, 1045554));
					musicLoad(c, 0x2, resource(5, 895732));
				}
				c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
			}
		}
		sampleLoad(c, 0x1, resource(5, 1199906), 0x2B67);
		sampleLoad(c, 0x2, resource(5, 1659701), 0x2B67);
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0F7D), 0x12, 0x2, {0x3E, 0x67, 0x8B, 0xDA}, 0x1, {0x6D, 0xBA}, 0x11); // "Pfad"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0F7D), 0x13, 0x2, {0x8C, 0xB6, 0xB0, 0xCE}, 0x1, {0x6D, 0xBA}, 0x11); // "Pfad"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0F82), 0x14, 0x2, {0x6, 0x12F, 0x56, 0x15D}, 0x1, {0xA, 0x156}, 0x55); // "Weg"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0F86), 0x15, 0x1, {0x8C, 0xF8, 0x1A7, 0x129}, 0x1, {0xCC, 0x141}, 0xFF88); // "See"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0F8A), 0x16, 0x2, {0x183, 0xA4, 0x1ED, 0xEF}, 0x1, {0x1D6, 0xFF}, 0x55); // "Baum"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0F8F), 0x17, 0x2, {0x193, 0xD3, 0x1A1, 0xE4}, 0x0, {0x1D6, 0xFF}, 0x55); // " "
	if (c.g8(g_flags + flag::ROOM1B_NUTS_ON_TREE)) {
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0F91), 0x17, 0x2, {0x193, 0xD3, 0x1A1, 0xE4}, 0x1, {0x1D6, 0xFF}, 0x55); // "Nüsse"
	}
	if (c.g8(g_flags + flag::ROOM1B_NUTS_FLOATING_IN_LAKE)) {
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0F91), 0x17, 0x2, {0x18F, 0x109, 0x1A1, 0x112}, 0x1, {0xCC, 0x141}, 0xFF88); // "Nüsse"
	}
	if (c.g8(g_flags + flag::HAS_NUTS_FROM_LAKE)) {
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0F91), 0x17, 0x2, {0x18F, 0x109, 0x1A1, 0x112}, 0x0, {0xCC, 0x141}, 0xFF88); // "Nüsse"
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0F97), 0x18, 0x2, {0x157, 0x10F, 0x190, 0x118}, c.g8(g_flags + flag::ROOM1B_LAKE_SHADOW_PRESENT), {0x1D6, 0xFF}, 0x55); // "Schatten"
	defineHotspot(c, {{verb::TALK_TO, 0x0}}, codeStr(c, SEG, 0x0FA0), 0x19, 0x1, {0x148, 0x105, 0x16D, 0x147}, (!c.g8(g_flags + flag::HELLAMI_LEFT_LAKE)), {0xB9, 0x142}, 0x22); // "Hellami"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x0FA8), 0x1A, 0x2, {0x1E2, 0xF9, 0x1EC, 0x101}, c.g8(g_flags + flag::ROOM1B_SINGLE_NUT_PRESENT), {0x1F2, 0x101}, 0x55); // "Nuss"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x0FAD), 0x1B, 0x1, {0xAD, 0x143, 0xB9, 0x154}, c.g8(g_flags + flag::ROOM1B_MUSHROOM_PRESENT), {0x96, 0x158}, 0x11); // "Pilz"
	c.s16(g_depthBands, 0x3E7);
	c.s16(g_depthBands + 4, 0x142);
	c.s16(g_depthBands + 8, 0xC1);
	c.s16(g_depthBands + 0xC, 0x0);
	if (c.g8(g_flags + flag::ROOM1B_NUTS_ON_TREE)) {
		placeAnim(c, {0x191, 0xD3}, 0x9, resource(1, 1497084), 0x0);
	}
	if (!c.g8(g_flags + flag::ROOM1B_MUSHROOM_PRESENT)) {
		placeAnim(c, {0xAE, 0x143}, 0x9, resource(1, 1817068), 0x1B);
	}
	if (c.g8(g_flags + flag::ROOM1B_ARRIVAL_SEQ_PENDING)) {
		objectInit(c, c.ds(g_objects + 4 * obj::SIZE), {0x158, 0x105}, 0x0, 0x1, 0x9, 0x4, 0x0, 0x0);
		seqSetup2(c, {0x0, 0x0}, {0x99, 0x93}, resource(6, 4053977), resource(6, 4109555), 0x5, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x1);
		startDialog(c, dlg::HELLAMI_MOUNTAIN_LAKE, 0x11, 0x1, 0x0, 0x0, 0x0, 0x0);
		setSoundCue(c, 0x1, 0x2, 0xE, 0x0, 0x0);
		setSoundCue(c, 0x2, 0x2, 0x16, 0x0, 0x0);
		c.s8(g_flags + flag::ROOM1B_ARRIVAL_SEQ_PENDING, 0);
	} else {
		if (c.g8(g_flags + flag::HELLAMI_LEFT_LAKE)) {
			objectInit(c, c.ds(g_objects + 4 * obj::SIZE), {0x158, 0x105}, 0x0, 0x1, 0x9, 0x4, 0x0, 0x0);
			c.s8(g_objects + 4 * obj::SIZE + obj::LAYER, 255);
			if (c.g8(g_flags + flag::ROOM1B_SINGLE_NUT_PRESENT)) {
				placeAnim(c, {0x1DE, 0xF5}, 0x3, resource(1, 1817546), 0x0);
			}
			if (c.g8(g_flags + flag::ROOM1B_LAKE_SHADOW_PRESENT)) {
				placeAnim(c, {0x153, 0xFB}, 0x3, resource(1, 1497469), 0x0);
			}
			if (!c.g8(g_flags + flag::ROOM1B_LAKE_SHADOW_PRESENT)) {
				if (c.g8(g_flags + flag::ROOM1B_NUTS_FLOATING_IN_LAKE)) {
					placeAnim(c, {0x153, 0xFB}, 0x3, resource(1, 1606593), 0x0);
				}
			}
		} else {
			objectInit(c, c.ds(g_objects + 4 * obj::SIZE), {0x158, 0x105}, 0x0, 0x1, 0x9, 0x4, 0x1, 0x1);
			c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 4 * obj::SIZE)).w(0x1).w(0xFFFF)); // ObjectSetLoopAnim
			placeAnim(c, {0x144, 0x104}, 0x9, resource(1, 1495697), 0x0);
		}
	}
	objectInit(c, c.ds(g_objects + 5 * obj::SIZE), {0x102, 0x10A}, 0x0, 0x1, 0x9, 0x4, 0x0, 0x0);
	c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 5 * obj::SIZE)).w(0x4).w(0x4)); // ObjectSetLoopAnim
	if (c.g8(g_flags + flag::ROOM1B_SWIM_STATE) != 2) {
		c.s8(g_objects + 5 * obj::SIZE + obj::LAYER, 255);
	} else {
		c.s8(g_objects + 5 * obj::SIZE + obj::LAYER, 3);
	}
	c.s16(g_scaleBands + 0xE, 0xAF);
	c.s16(g_scaleBands + 0xC, 0x100);
	c.s16(g_scaleBands + 0xA, 0x101);
	c.s16(g_scaleBands + 8, 0x11E);
	c.s16(g_scaleBands + 6, 0x11F);
	c.s16(g_scaleBands + 4, 0x140);
	c.s16(g_scaleBands + 2, 0x158);
	c.s16(g_scaleBands, 0x18F);
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	c.s8(g_drawMode, 0);
}

// procedure Room1CObjects   (17:0C20), derived by tools/derive_setup.py
void Room1CObjects(Ctx &c) {
	constexpr int SEG = 17;
	if (c.argB(6)) {
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			if (c.g8(g_prevRoom) != room::R1B_MOUNTAIN_LAKE) {
				if (c.g8(g_prevRoom) != room::R27_CAVE_BUSH) {
					objectInit(c, c.ds(g_hero), {0x90, 0x18D}, 0x1451F, 0xFF88, 0x4, 0x4, 0x1, 0x0);
				} else {
					objectInit(c, c.ds(g_hero), {0x181, 0x9D}, 0x1451F, 0x77, 0x4, 0x4, 0x0, 0x0);
					c.s8(g_firstRoom, 1);
					seqSetup1(c, {0xFF, 0x0}, resource(6, 5726658), 0x0, 0x2, 0x1, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x1);
					placeAnim(c, {0x160, 0x0}, 0x9, resource(1, 1566040), 0x0);
				}
			} else {
				objectInit(c, c.ds(g_hero), {0x90, 0x18D}, 0x1451F, 0xFF88, 0x4, 0x4, 0x1, 0x0);
			}
		}
		if (c.g8(g_firstRoom)) {
			if (c.g8(g_musicType) != 1) {
				if (c.g8(g_musicType) != 3) {
					if (c.g8(g_musicType) != 5) {
						if (c.g8(g_musicType) == 2) {
							musicLoad(c, 0x1, resource(5, 176943));
							musicLoad(c, 0x2, resource(5, 0));
						} else {
							if (c.g8(g_musicType) == 4) {
								musicLoad(c, 0x1, resource(5, 176943));
								musicLoad(c, 0x2, resource(5, 0));
							}
						}
					} else {
						musicLoad(c, 0x1, resource(5, 176943));
						musicLoad(c, 0x2, resource(5, 0));
					}
				} else {
					musicLoad(c, 0x1, resource(5, 466727));
					musicLoad(c, 0x2, resource(5, 303318));
				}
			} else {
				musicLoad(c, 0x1, resource(5, 1045554));
				musicLoad(c, 0x2, resource(5, 895732));
			}
			c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
		} else {
			if (c.g8(g_justLoaded)) {
				if (c.g8(g_musicType) != 1) {
					if (c.g8(g_musicType) != 3) {
						if (c.g8(g_musicType) != 5) {
							if (c.g8(g_musicType) == 2) {
								musicLoad(c, 0x1, resource(5, 176943));
								musicLoad(c, 0x2, resource(5, 0));
							} else {
								if (c.g8(g_musicType) == 4) {
									musicLoad(c, 0x1, resource(5, 176943));
									musicLoad(c, 0x2, resource(5, 0));
								}
							}
						} else {
							musicLoad(c, 0x1, resource(5, 176943));
							musicLoad(c, 0x2, resource(5, 0));
						}
					} else {
						musicLoad(c, 0x1, resource(5, 466727));
						musicLoad(c, 0x2, resource(5, 303318));
					}
				} else {
					musicLoad(c, 0x1, resource(5, 1045554));
					musicLoad(c, 0x2, resource(5, 895732));
				}
				c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
			}
		}
		sampleLoad(c, 0x1, resource(5, 1199906), 0x2B67);
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0C05), 0x12, 0x1, {0xF3, 0x32, 0x27F, 0x72}, 0x1, {0x181, 0x9D}, 0x77); // "Felswand"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0C0E), 0x13, 0x1, {0xA8, 0x16D, 0x139, 0x18F}, 0x1, {0x90, 0x18D}, 0x44); // "Pfad"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::SHOVE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x0C13), 0x14, 0x1, {0x52, 0x13C, 0x6D, 0x156}, 0x1, {0x8F, 0x163}, 0x66); // "Stein"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::SHOVE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x0C13), 0x15, 0x1, {0xD0, 0x12D, 0xFB, 0x15C}, 0x1, {0xE3, 0x164}, 0x77); // "Stein"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::SHOVE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x0C13), 0x16, 0x1, {0xF2, 0xFA, 0x117, 0x119}, 0x1, {0x128, 0x12A}, 0x66); // "Stein"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::SHOVE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x0C13), 0x17, 0x1, {0x152, 0x113, 0x187, 0x149}, 0x1, {0x132, 0x12D}, 0x11); // "Stein"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x0C19), 0x18, 0x1, {0x46, 0x143, 0x70, 0x15C}, c.g8(g_flags + flag::ROOM1C_BADGE_REVEALED), {0x8F, 0x163}, 0x66); // "Objekt"
	if (c.g8(g_flags + flag::ROOM1C_BADGE_REVEALED)) {
		placeAnim(c, {0x3D, 0x139}, 0x9, resource(1, 1828016), 0x14);
	} else {
		if (c.g8(g_flags + flag::ROOM1C_BADGE_TAKEN)) {
			placeAnim(c, {0x3D, 0x139}, 0x9, resource(1, 1829808), 0x14);
		}
	}
	c.s16(g_depthBands + 4, 0x3E7);
	c.s16(g_depthBands + 8, 0x0);
	c.s16(g_scaleBands, 0x0);
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	c.s8(g_drawMode, 3);
}

// procedure Room1DObjects   (17:0978), derived by tools/derive_setup.py
void Room1DObjects(Ctx &c) {
	constexpr int SEG = 17;
	if (c.argB(6)) {
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			if (c.g8(g_prevRoom) != room::R23_GROCERY_STREET) {
				if (c.g8(g_prevRoom) != room::R1B_MOUNTAIN_LAKE) {
					if (c.g8(g_prevRoom) != room::R1E_DRAGON_FACE_STATUE) {
						objectInit(c, c.ds(g_hero), {0x4E, 0x163}, 0x1451F, 0x11, 0x2, 0x4, 0x1, 0x0);
					} else {
						objectInit(c, c.ds(g_hero), {0xC9, 0xA6}, 0x1451F, 0x55, 0x4, 0x4, 0x1, 0x0);
					}
				} else {
					objectInit(c, c.ds(g_hero), {0x4E, 0x163}, 0x1451F, 0x11, 0x2, 0x4, 0x1, 0x0);
				}
			} else {
				objectInit(c, c.ds(g_hero), {0xBE, 0xA0}, 0x1451F, 0x11, 0x6, 0x4, 0x1, 0x0);
			}
		}
		if (c.g8(g_prevRoom) != room::R1B_MOUNTAIN_LAKE) {
			if (c.g8(g_prevRoom) != room::R1E_DRAGON_FACE_STATUE) {
				c.s8(g_firstRoom, 1);
			}
		}
		if (c.g8(g_firstRoom)) {
			if (c.g8(g_musicType) != 1) {
				if (c.g8(g_musicType) != 3) {
					if (c.g8(g_musicType) != 5) {
						if (c.g8(g_musicType) == 2) {
							musicLoad(c, 0x1, resource(5, 176943));
							musicLoad(c, 0x2, resource(5, 0));
						} else {
							if (c.g8(g_musicType) == 4) {
								musicLoad(c, 0x1, resource(5, 176943));
								musicLoad(c, 0x2, resource(5, 0));
							}
						}
					} else {
						musicLoad(c, 0x1, resource(5, 176943));
						musicLoad(c, 0x2, resource(5, 0));
					}
				} else {
					musicLoad(c, 0x1, resource(5, 466727));
					musicLoad(c, 0x2, resource(5, 303318));
				}
			} else {
				musicLoad(c, 0x1, resource(5, 1045554));
				musicLoad(c, 0x2, resource(5, 895732));
			}
			c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
		} else {
			if (c.g8(g_justLoaded)) {
				if (c.g8(g_musicType) != 1) {
					if (c.g8(g_musicType) != 3) {
						if (c.g8(g_musicType) != 5) {
							if (c.g8(g_musicType) == 2) {
								musicLoad(c, 0x1, resource(5, 176943));
								musicLoad(c, 0x2, resource(5, 0));
							} else {
								if (c.g8(g_musicType) == 4) {
									musicLoad(c, 0x1, resource(5, 176943));
									musicLoad(c, 0x2, resource(5, 0));
								}
							}
						} else {
							musicLoad(c, 0x1, resource(5, 176943));
							musicLoad(c, 0x2, resource(5, 0));
						}
					} else {
						musicLoad(c, 0x1, resource(5, 466727));
						musicLoad(c, 0x2, resource(5, 303318));
					}
				} else {
					musicLoad(c, 0x1, resource(5, 1045554));
					musicLoad(c, 0x2, resource(5, 895732));
				}
				c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
			}
		}
	}
	if (c.g8(g_flags + flag::ROOM1E_VISITED)) {
		defineHotspot(c, {}, codeStr(c, SEG, 0x095C), 0x12, 0x1, {0x6F, 0x64, 0xCD, 0x7A}, 0x1, {0x99, 0xA0}, 0x55); // "Ortschaft"
	} else {
		defineHotspot(c, {}, codeStr(c, SEG, 0x095C), 0x12, 0x1, {0x6F, 0x64, 0xCD, 0x7A}, 0x1, {0xC9, 0xA6}, 0xFF88); // "Ortschaft"
	}
	defineHotspot(c, {}, codeStr(c, SEG, 0x0966), 0x13, 0x1, {0xC3, 0x8B, 0xFE, 0xAD}, 0x1, {0xC9, 0xA6}, 0xFF88); // "Wegabzweigung"
	defineHotspot(c, {}, codeStr(c, SEG, 0x0974), 0x14, 0x1, {0x0, 0x124, 0x67, 0x18F}, 0x1, {0x17, 0x15F}, 0x55); // "Weg"
	c.s16(g_depthBands, 0x3E7);
	c.s16(g_depthBands + 4, 0x139);
	c.s16(g_depthBands + 8, 0xAA);
	c.s16(g_depthBands + 0xC, 0x0);
	c.s16(g_scaleBands + 0xE, 0xA0);
	c.s16(g_scaleBands + 0xC, 0xDC);
	c.s16(g_scaleBands + 0xA, 0xDC);
	c.s16(g_scaleBands + 8, 0xF1);
	c.s16(g_scaleBands + 6, 0xF1);
	c.s16(g_scaleBands + 4, 0x12C);
	c.s8(g_drawMode, 0);
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
}

// procedure Room1EObjects   (17:04E2), derived by tools/derive_setup.py
void Room1EObjects(Ctx &c) {
	constexpr int SEG = 17;
	if (c.argB(6)) {
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			if (c.g8(g_prevRoom) != room::R1D_FORK_IN_THE_ROAD) {
				if (c.g8(g_prevRoom) != room::R1F_RUINED_CITY_VIEW) {
					objectInit(c, c.ds(g_hero), {0x14, 0x11B}, 0x1451F, 0x11, 0x4, 0x4, 0x1, 0x0);
				} else {
					objectInit(c, c.ds(g_hero), {0x1E0, 0x8B}, 0x1451F, 0x44, 0x6, 0x4, 0x1, 0x0);
				}
			} else {
				objectInit(c, c.ds(g_hero), {0x5F, 0xD5}, 0x1451F, 0x11, 0x4, 0x4, 0x1, 0x0);
			}
		}
		if (c.g8(g_prevRoom) != room::R1D_FORK_IN_THE_ROAD) {
			c.s8(g_firstRoom, 1);
		}
		if (c.g8(g_firstRoom)) {
			if (c.g8(g_musicType) != 1) {
				if (c.g8(g_musicType) != 3) {
					if (c.g8(g_musicType) != 5) {
						if (c.g8(g_musicType) == 2) {
							musicLoad(c, 0x1, resource(5, 176943));
							musicLoad(c, 0x2, resource(5, 0));
						} else {
							if (c.g8(g_musicType) == 4) {
								musicLoad(c, 0x1, resource(5, 176943));
								musicLoad(c, 0x2, resource(5, 0));
							}
						}
					} else {
						musicLoad(c, 0x1, resource(5, 176943));
						musicLoad(c, 0x2, resource(5, 0));
					}
				} else {
					musicLoad(c, 0x1, resource(5, 466727));
					musicLoad(c, 0x2, resource(5, 303318));
				}
			} else {
				musicLoad(c, 0x1, resource(5, 1045554));
				musicLoad(c, 0x2, resource(5, 895732));
			}
			c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
		} else {
			if (c.g8(g_justLoaded)) {
				if (c.g8(g_musicType) != 1) {
					if (c.g8(g_musicType) != 3) {
						if (c.g8(g_musicType) != 5) {
							if (c.g8(g_musicType) == 2) {
								musicLoad(c, 0x1, resource(5, 176943));
								musicLoad(c, 0x2, resource(5, 0));
							} else {
								if (c.g8(g_musicType) == 4) {
									musicLoad(c, 0x1, resource(5, 176943));
									musicLoad(c, 0x2, resource(5, 0));
								}
							}
						} else {
							musicLoad(c, 0x1, resource(5, 176943));
							musicLoad(c, 0x2, resource(5, 0));
						}
					} else {
						musicLoad(c, 0x1, resource(5, 466727));
						musicLoad(c, 0x2, resource(5, 303318));
					}
				} else {
					musicLoad(c, 0x1, resource(5, 1045554));
					musicLoad(c, 0x2, resource(5, 895732));
				}
				c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
			}
		}
		sampleLoad(c, 0x1, resource(5, 1472735), 0x1770);
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x048D), 0x12, 0x1, {0x0, 0x37, 0x4C, 0xD3}, 0x1, {0x1, 0xB4}, 0x55); // "Weg"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0491), 0x13, 0x1, {0x0, 0xEA, 0x11, 0x18F}, 0x1, {0x1, 0x12D}, 0x55); // "Bergpfad"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x049A), 0x14, 0x1, {0x8A, 0xBE, 0xE3, 0x15D}, 0x1, {0x8F, 0x172}, 0xFF88); // "Statue"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x04A1), 0x15, 0x1, {0x99, 0xCF, 0xB8, 0xF8}, 0x1, {0x8F, 0x172}, 0xFF88); // "Drachengesicht"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x04B0), 0x16, 0x1, {0x9C, 0xDD, 0xA3, 0xE3}, 0x1, {0x8F, 0x172}, 0xFF88); // "linkes Auge"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x04BC), 0x17, 0x1, {0xAA, 0xE1, 0xB0, 0xE5}, 0x1, {0x8F, 0x172}, 0xFF88); // "rechtes Auge"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x04C9), 0x18, 0x1, {0xA2, 0xD6, 0xA9, 0xDD}, 0x1, {0x8F, 0x172}, 0xFF88); // "Vertiefung"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x04D4), 0x19, 0x1, {0x9C, 0xEE, 0xAC, 0xF7}, 0x1, {0x8F, 0x172}, 0xFF88); // "Maul"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x04D9), 0x1A, 0x1, {0x14A, 0x2F, 0x27F, 0x18F}, (!c.g8(g_flags + flag::ROOM1E_STATUE_COMPLETE)), {0x163, 0xC7}, 0xFF88); // "Schlucht"
	if (c.g8(g_flags + flag::ROOM1E_STATUE_COMPLETE)) {
		defineHotspot(c, {}, codeStr(c, SEG, 0x048D), 0x1B, 0x1, {0x1FD, 0x37, 0x27F, 0x89}, 0x1, {0x1E0, 0x8B}, 0xFF88); // "Weg"
	} else {
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x048D), 0x1B, 0x1, {0x1FD, 0x37, 0x27F, 0x89}, 0x1, {0x163, 0xC7}, 0xFF88); // "Weg"
	}
	c.s16(g_depthBands, 0x3E7);
	c.s16(g_depthBands + 4, 0x140);
	c.s16(g_depthBands + 8, 0xD3);
	c.s16(g_depthBands + 0xC, 0x0);
	c.s16(g_scaleBands + 0xC, 0x0);
	c.s16(g_scaleBands + 0xA, 0x36);
	c.s16(g_scaleBands + 8, 0x81);
	c.s16(g_scaleBands + 6, 0x82);
	c.s16(g_scaleBands + 4, 0xE1);
	c.s16(g_scaleBands + 2, 0xE2);
	c.s16(g_scaleBands, 0x161);
	c.s8(g_drawMode, 0);
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	c.s8(g_flags + flag::ROOM1E_VISITED, 1);
	if (c.g8(g_flags + flag::ROOM1E_GEM_IN_LEFT_EYE)) {
		placeAnim(c, {0x97, 0xDF}, 0x9, resource(1, 1966967), 0x0);
	}
	if (c.g8(g_flags + flag::ROOM1E_GEM_IN_RIGHT_EYE)) {
		placeAnim(c, {0xA7, 0xE1}, 0x9, resource(1, 1967070), 0x0);
	}
	if (c.g8(g_flags + flag::ROOM1E_GEM_HORN_IN_FOREHEAD)) {
		placeAnim(c, {0x9D, 0xD6}, 0x9, resource(1, 1967173), 0x0);
	}
	if (c.g8(g_flags + flag::ROOM1E_STATUE_COMPLETE)) {
		placeAnim(c, {0x152, 0x7E}, 0x9, resource(1, 3270935), 0x0);
	}
}

// procedure Room1FObjects   (14:18B3), derived by tools/derive_setup.py
void Room1FObjects(Ctx &c) {
	constexpr int SEG = 14;
	if (c.argB(6)) {
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			if (c.g8(g_prevRoom) != room::R1E_DRAGON_FACE_STATUE) {
				if (c.g8(g_prevRoom) != room::R20_SEKAMIDOOR) {
					objectInit(c, c.ds(g_hero), {0x1, 0x17D}, 0x1451F, 0x11, 0x2, 0x4, 0x1, 0x0);
				} else {
					objectInit(c, c.ds(g_hero), {0x8, 0x12E}, 0x1451F, 0x11, 0x4, 0x4, 0x1, 0x0);
					c.callFar(22, 0x737B, Args().w(0x8E).w(0x12E).w(0x11)); // SetHeroEntryWalk
				}
			} else {
				objectInit(c, c.ds(g_hero), {0x1, 0x17D}, 0x1451F, 0x11, 0x2, 0x4, 0x1, 0x0);
				c.callFar(22, 0x737B, Args().w(0x1E).w(0x17D).w(0x11)); // SetHeroEntryWalk
			}
		}
		if (c.g8(g_prevRoom) != room::R20_SEKAMIDOOR) {
			c.s8(g_firstRoom, 1);
		}
		if (c.g8(g_firstRoom)) {
			if (c.g8(g_musicType) != 1) {
				if (c.g8(g_musicType) != 3) {
					if (c.g8(g_musicType) != 5) {
						if (c.g8(g_musicType) == 2) {
							musicLoad(c, 0x1, resource(5, 92671));
							musicLoad(c, 0x2, RES_NONE);
						} else {
							if (c.g8(g_musicType) == 4) {
								musicLoad(c, 0x1, resource(5, 92671));
								musicLoad(c, 0x2, RES_NONE);
							}
						}
					} else {
						musicLoad(c, 0x1, resource(5, 92671));
						musicLoad(c, 0x2, RES_NONE);
					}
				} else {
					musicLoad(c, 0x1, resource(5, 384016));
					musicLoad(c, 0x2, RES_NONE);
				}
			} else {
				musicLoad(c, 0x1, resource(5, 1142402));
				musicLoad(c, 0x2, RES_NONE);
			}
			c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
		} else {
			if (c.g8(g_justLoaded)) {
				if (c.g8(g_musicType) != 1) {
					if (c.g8(g_musicType) != 3) {
						if (c.g8(g_musicType) != 5) {
							if (c.g8(g_musicType) == 2) {
								musicLoad(c, 0x1, resource(5, 92671));
								musicLoad(c, 0x2, RES_NONE);
							} else {
								if (c.g8(g_musicType) == 4) {
									musicLoad(c, 0x1, resource(5, 92671));
									musicLoad(c, 0x2, RES_NONE);
								}
							}
						} else {
							musicLoad(c, 0x1, resource(5, 92671));
							musicLoad(c, 0x2, RES_NONE);
						}
					} else {
						musicLoad(c, 0x1, resource(5, 384016));
						musicLoad(c, 0x2, RES_NONE);
					}
				} else {
					musicLoad(c, 0x1, resource(5, 1142402));
					musicLoad(c, 0x2, RES_NONE);
				}
				c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
			}
		}
	}
	defineHotspot(c, {}, codeStr(c, SEG, 0x189E), 0x12, 0x1, {0x0, 0x153, 0x43, 0x18F}, 0x1, {0x1, 0x17D}, 0x55); // "Weg"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x18A2), 0x13, 0x2, {0x1D2, 0x33, 0x253, 0x8B}, 0x1, {0x8, 0x12E}, 0x55); // "Ruinenstadt"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x18AE), 0x14, 0x1, {0xD6, 0xEA, 0x1AA, 0x18D}, 0x1, {0xCA, 0x139}, 0xFF88); // "Fluß"
	c.s16(g_depthBands, 0x3E7);
	c.s16(g_depthBands + 4, 0x136);
	c.s16(g_depthBands + 8, 0x0);
	c.s16(g_scaleBands + 4, 0x0);
	c.s8(g_drawMode, 3);
	c.callFar(22, 0x73B7, Args().p(c.ds(g_shadow)).w(0x39)); // BuildShadeTable
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
}

// procedure Room21Objects   (14:0D55), derived by tools/derive_setup.py
void Room21Objects(Ctx &c) {
	constexpr int SEG = 14;
	if (c.argB(6)) {
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			objectInit(c, c.ds(g_hero), {0x13A, 0xDC}, 0x1451F, 0x11, 0x0, 0x4, 0x0, 0x0);
		}
		c.s8(g_hero + obj::LAYER, 255);
		if (c.g8(g_prevRoom) != room::R20_SEKAMIDOOR) {
			c.s8(g_firstRoom, 1);
		}
		if (c.g8(g_firstRoom)) {
			if (c.g8(g_musicType) != 1) {
				if (c.g8(g_musicType) != 3) {
					if (c.g8(g_musicType) != 5) {
						if (c.g8(g_musicType) == 2) {
							musicLoad(c, 0x1, resource(5, 92671));
							musicLoad(c, 0x2, RES_NONE);
						} else {
							if (c.g8(g_musicType) == 4) {
								musicLoad(c, 0x1, resource(5, 92671));
								musicLoad(c, 0x2, RES_NONE);
							}
						}
					} else {
						musicLoad(c, 0x1, resource(5, 92671));
						musicLoad(c, 0x2, RES_NONE);
					}
				} else {
					musicLoad(c, 0x1, resource(5, 384016));
					musicLoad(c, 0x2, RES_NONE);
				}
			} else {
				musicLoad(c, 0x1, resource(5, 1142402));
				musicLoad(c, 0x2, RES_NONE);
			}
			c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
		} else {
			if (c.g8(g_justLoaded)) {
				if (c.g8(g_musicType) != 1) {
					if (c.g8(g_musicType) != 3) {
						if (c.g8(g_musicType) != 5) {
							if (c.g8(g_musicType) == 2) {
								musicLoad(c, 0x1, resource(5, 92671));
								musicLoad(c, 0x2, RES_NONE);
							} else {
								if (c.g8(g_musicType) == 4) {
									musicLoad(c, 0x1, resource(5, 92671));
									musicLoad(c, 0x2, RES_NONE);
								}
							}
						} else {
							musicLoad(c, 0x1, resource(5, 92671));
							musicLoad(c, 0x2, RES_NONE);
						}
					} else {
						musicLoad(c, 0x1, resource(5, 384016));
						musicLoad(c, 0x2, RES_NONE);
					}
				} else {
					musicLoad(c, 0x1, resource(5, 1142402));
					musicLoad(c, 0x2, RES_NONE);
				}
				c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
			}
		}
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::PRESS, 0x1}, {verb::TAKE, 0x3}}, codeStr(c, SEG, 0x0D2D), 0x12, 0x1, {0x93, 0x32, 0x1C1, 0x18F}, 0x1, {0x13A, 0xDC}, 0x11); // "Statue"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0D34), 0x13, 0x1, {0x121, 0x4F, 0x14A, 0x79}, 0x1, {0x13A, 0xDC}, 0x11); // "Maul"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x0D39), 0x14, 0x1, {0x12A, 0x57, 0x142, 0xDC}, c.g8(g_flags + flag::ROOM21_CRYSTAL_IN_STATUE_MOUTH), {0x13A, 0xDC}, 0x11); // "funkelndes Etwas"
	defineHotspot(c, {}, codeStr(c, SEG, 0x0D4A), 0x15, 0x1, {0x0, 0x14F, 0x27F, 0x18F}, 0x1, {0x13A, 0xDC}, 0x11); // "Sekamidoor"
	c.s16(g_depthBands + 4, 0x3E7);
	c.s16(g_depthBands + 8, 0x0);
	c.s16(g_scaleBands, 0x0);
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	c.s8(g_drawMode, 0);
	if (c.g8(g_flags + flag::ROOM21_CRYSTAL_IN_STATUE_MOUTH)) {
		placeAnim(c, {0x128, 0x50}, 0x9, resource(1, 3176741), 0x0);
	}
}

// procedure Room22Objects   (14:0B39), derived by tools/derive_setup.py
void Room22Objects(Ctx &c) {
	constexpr int SEG = 14;
	if (c.argB(6)) {
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			objectInit(c, c.ds(g_hero), {0x13C, 0xE2}, 0x1451F, 0x11, 0x0, 0x4, 0x0, 0x0);
		}
		c.s8(g_hero + obj::LAYER, 255);
		c.s8(g_firstRoom, 0);
		if (c.g8(g_justLoaded)) {
			if (c.g8(g_musicType) != 1) {
				if (c.g8(g_musicType) != 3) {
					if (c.g8(g_musicType) != 5) {
						if (c.g8(g_musicType) == 2) {
							musicLoad(c, 0x1, resource(5, 92671));
							musicLoad(c, 0x2, RES_NONE);
						} else {
							if (c.g8(g_musicType) == 4) {
								musicLoad(c, 0x1, resource(5, 92671));
								musicLoad(c, 0x2, RES_NONE);
							}
						}
					} else {
						musicLoad(c, 0x1, resource(5, 92671));
						musicLoad(c, 0x2, RES_NONE);
					}
				} else {
					musicLoad(c, 0x1, resource(5, 384016));
					musicLoad(c, 0x2, RES_NONE);
				}
			} else {
				musicLoad(c, 0x1, resource(5, 1142402));
				musicLoad(c, 0x2, RES_NONE);
			}
			c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
		}
		sampleLoad(c, 0x1, resource(5, 1945752), 0x2B67);
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0B34), 0x12, 0x1, {0x186, 0x8D, 0x1D4, 0xF3}, 0x1, {0x13C, 0xE2}, 0x11); // "Mann"
	if (c.g8(g_flags + flag::ROOM22_MIRROR_CUTSCENE_PENDING)) {
		c.s8(g_flags + flag::ROOM22_MIRROR_CUTSCENE_PENDING, 0);
		seqSetup1(c, {0x0, 0x0}, resource(11, 3953236), 0x9, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x1);
		setSoundCue(c, 0x1, 0x1, 0x3E, 0x0, 0x0);
		c.s8(g_leaveRoom, 1);
		c.s8(g_room, room::R20_SEKAMIDOOR);
		c.s8(g_flags + flag::ROOM20_STONE_BLOCKS_RAISED, 0);
		c.s8(g_flags + flag::ROOM20_LIGHT_TOWERS_ACTIVE, 1);
		c.s8(g_flags + flag::ROOM22_MIRROR_SEQ_DONE, 1);
		c.s8(g_flags + flag::ROOM21_CRYSTAL_IN_STATUE_MOUTH, 1);
		c.s8(g_flags + flag::ROOM20_LIGHTBEAM_DIALOG_PENDING, 1);
	}
	if (c.g8(g_flags + flag::ROOM22_ESCAPE_CUTSCENE_PENDING)) {
		c.s8(g_flags + flag::ROOM22_ESCAPE_CUTSCENE_PENDING, 0);
		seqSetup1(c, {0x40, 0xC8}, resource(11, 4738704), 0x8, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x1);
		c.s8(g_chapter, 8);
		c.s8(g_flags + flag::GAME_OVER, 1);
	}
	c.s16(g_depthBands + 4, 0x3E7);
	c.s16(g_depthBands + 8, 0x0);
	c.s16(g_scaleBands, 0x0);
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	c.s8(g_drawMode, 0);
}

// procedure Room23Objects   (17:003E), derived by tools/derive_setup.py
void Room23Objects(Ctx &c) {
	constexpr int SEG = 17;
	if (c.argB(6)) {
		spriteSetLoad(c, c.ds(g_objects + 4 * obj::SIZE), resource(1, 1351935), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 5 * obj::SIZE), resource(1, 1490029), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 6 * obj::SIZE), resource(1, 1491136), 0x0);
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			if (c.g8(g_prevRoom) != room::R26_OSTHOR_SHOP) {
				if (c.g8(g_prevRoom) != room::R25_INN) {
					if (c.g8(g_prevRoom) != room::R24_VILLAGE_AIRFIELD) {
						objectInit(c, c.ds(g_hero), {0x1E8, 0x101}, 0x1451F, 0x33, 0x6, 0x4, 0x1, 0x0);
					} else {
						objectInit(c, c.ds(g_hero), {0xF9, 0x11D}, 0x1451F, 0x22, 0x6, 0x4, 0x1, 0x0);
					}
				} else {
					objectInit(c, c.ds(g_hero), {0x260, 0x171}, 0x1451F, 0x44, 0x2, 0x4, 0x1, 0x0);
				}
			} else {
				objectInit(c, c.ds(g_hero), {0x2B, 0x18C}, 0x1451F, 0x11, 0x2, 0x4, 0x1, 0x0);
			}
		}
		objectInit(c, c.ds(g_objects + 4 * obj::SIZE), {0x187, 0x10B}, 0x0, 0x1, 0x9, 0x4, 0x1, 0x1);
		objectInit(c, c.ds(g_objects + 5 * obj::SIZE), {0x1A4, 0x105}, 0x0, 0x1, 0x9, 0x4, 0x1, 0x1);
		objectInit(c, c.ds(g_objects + 6 * obj::SIZE), {0x196, 0x104}, 0x0, 0x1, 0x3, 0x4, 0x1, 0x0);
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 4 * obj::SIZE)).w(0x2).w(0x7)); // ObjectSetLoopAnim
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 5 * obj::SIZE)).w(0x1).w(0xFFFF)); // ObjectSetLoopAnim
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 6 * obj::SIZE)).w(0x7).w(0x3)); // ObjectSetLoopAnim
		c.s8(g_objects + 6 * obj::SIZE + obj::LAYER, 255);
		if (c.g8(g_prevRoom) < 36) {
			c.s8(g_firstRoom, 1);
		} else {
			if (c.g8(g_prevRoom) > 38) {
				c.s8(g_firstRoom, 1);
			}
		}
		if (c.g8(g_firstRoom)) {
			if (c.g8(g_musicType) != 1) {
				if (c.g8(g_musicType) != 3) {
					if (c.g8(g_musicType) != 5) {
						if (c.g8(g_musicType) == 2) {
							musicLoad(c, 0x1, resource(5, 255023));
							musicLoad(c, 0x2, resource(5, 290861));
						} else {
							if (c.g8(g_musicType) == 4) {
								musicLoad(c, 0x1, resource(5, 255023));
								musicLoad(c, 0x2, resource(5, 290861));
							}
						}
					} else {
						musicLoad(c, 0x1, resource(5, 255023));
						musicLoad(c, 0x2, resource(5, 290861));
					}
				} else {
					musicLoad(c, 0x1, resource(5, 540982));
					musicLoad(c, 0x2, resource(5, 576824));
				}
			} else {
				musicLoad(c, 0x1, resource(5, 1093576));
				musicLoad(c, 0x2, resource(5, 1162684));
			}
			c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
		} else {
			if (c.g8(g_justLoaded)) {
				if (c.g8(g_musicType) != 1) {
					if (c.g8(g_musicType) != 3) {
						if (c.g8(g_musicType) != 5) {
							if (c.g8(g_musicType) == 2) {
								musicLoad(c, 0x1, resource(5, 255023));
								musicLoad(c, 0x2, resource(5, 290861));
							} else {
								if (c.g8(g_musicType) == 4) {
									musicLoad(c, 0x1, resource(5, 255023));
									musicLoad(c, 0x2, resource(5, 290861));
								}
							}
						} else {
							musicLoad(c, 0x1, resource(5, 255023));
							musicLoad(c, 0x2, resource(5, 290861));
						}
					} else {
						musicLoad(c, 0x1, resource(5, 540982));
						musicLoad(c, 0x2, resource(5, 576824));
					}
				} else {
					musicLoad(c, 0x1, resource(5, 1093576));
					musicLoad(c, 0x2, resource(5, 1162684));
				}
				c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
			}
		}
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0002), 0x12, 0x1, {0x219, 0x46, 0x27F, 0x18F}, 0x1, {0x1F4, 0x16D}, 0x22);
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x000C), 0x13, 0x1, {0x0, 0x46, 0x57, 0x183}, 0x1, {0x66, 0x174}, 0x55); // "Krämerladen"
	defineHotspot(c, {}, codeStr(c, SEG, 0x0018), 0x14, 0x1, {0x242, 0xDB, 0x27F, 0x17A}, 0x1, {0x27F, 0x15E}, 0x11); // "Eingang"
	defineHotspot(c, {}, codeStr(c, SEG, 0x0020), 0x15, 0x1, {0xED, 0xDE, 0x13A, 0x128}, 0x1, {0xCA, 0x11D}, 0x55); // "Flugplatz"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TALK_TO, 0x0}}, codeStr(c, SEG, 0x002A), 0x16, 0x1, {0x186, 0xFC, 0x1C0, 0x14C}, 0x1, {0x172, 0x168}, 0xFF88); // "Polizist"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0033), 0x17, 0x1, {0x60, 0xF7, 0x89, 0x12A}, 0x1, {0x74, 0x14F}, 0x77); // "Plakat"
	defineHotspot(c, {}, codeStr(c, SEG, 0x0018), 0x18, 0x1, {0x0, 0xE7, 0x1F, 0x18F}, 0x1, {0x1, 0x18A}, 0x55); // "Eingang"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x003A), 0x19, 0x2, {0x1E4, 0xF6, 0x219, 0x125}, 0x1, {0x1C1, 0x100}, 0x55); // "Weg"
	c.s16(g_depthBands, 0x3E7);
	c.s16(g_depthBands + 4, 0x130);
	c.s16(g_depthBands + 8, 0x128);
	c.s16(g_depthBands + 0xC, 0x0);
	c.s16(g_scaleBands + 0xC, 0x0);
	c.s16(g_scaleBands + 0xA, 0x118);
	c.s16(g_scaleBands + 8, 0x13F);
	c.s16(g_scaleBands + 6, 0x140);
	c.s16(g_scaleBands + 4, 0x167);
	c.s16(g_scaleBands + 2, 0x168);
	c.s16(g_scaleBands, 0x190);
	if (!c.g8(g_flags + flag::ROOM23_NOTICE_SHOWS_LECTURE)) {
		placeAnim(c, {0x5C, 0xF2}, 0x9, resource(1, 1487046), 0x0);
	}
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	c.s8(g_drawMode, 3);
	c.callFar(22, 0x73B7, Args().p(c.ds(g_shadow)).w(0x37)); // BuildShadeTable
}

// procedure Room25aObjects   (16:2D72), derived by tools/derive_setup.py
void Room25aObjects(Ctx &c) {
	constexpr int SEG = 16;
	if (c.argB(6)) {
		spriteSetLoad(c, c.ds(g_objects + 4 * obj::SIZE), resource(1, 1480708), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 5 * obj::SIZE), resource(1, 1517873), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 6 * obj::SIZE), resource(1, 1582108), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 7 * obj::SIZE), resource(1, 1354702), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 8 * obj::SIZE), resource(1, 1640630), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 9 * obj::SIZE), resource(1, 1678835), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 10 * obj::SIZE), resource(1, 1711618), 0x0);
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			objectInit(c, c.ds(g_hero), {0x1EE, 0xF3}, 0x1451F, 0x44, 0x6, 0x4, 0x1, 0x0);
		}
		objectInit(c, c.ds(g_objects + 4 * obj::SIZE), {0x1DA, 0xE9}, 0x0, 0x1, 0x3, 0x4, 0x1, 0x0);
		objectInit(c, c.ds(g_objects + 5 * obj::SIZE), {0x98, 0xC2}, 0x0, 0x1, 0x9, 0x4, 0x1, 0x1);
		objectInit(c, c.ds(g_objects + 6 * obj::SIZE), {0x24A, 0xD1}, 0x0, 0x1, 0x9, 0x4, 0x1, 0x1);
		objectInit(c, c.ds(g_objects + 7 * obj::SIZE), {0x1CC, 0x11D}, 0x0, 0x1, 0x3, 0x4, 0x1, 0x0);
		objectInit(c, c.ds(g_objects + 8 * obj::SIZE), {0x23, 0x5F}, 0x0, 0x1, 0x9, 0x4, 0x1, 0x1);
		objectInit(c, c.ds(g_objects + 9 * obj::SIZE), {0x19D, 0xC4}, 0x0, 0x1, 0x5, 0x4, 0x1, 0x0);
		objectInit(c, c.ds(g_objects + 10 * obj::SIZE), {0xFD, 0xE7}, 0x0, 0x1, 0x3, 0x4, 0x1, 0x0);
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 4 * obj::SIZE)).w(0x1).w(0xFFFF)); // ObjectSetLoopAnim
		c.callFar(24, 0x4DFD, Args().w(0x1).w(0xFA).w(0x1).w(0x2).w(0x3).w(0x4).w(0x5).w(0x6).w(0x5).w(0x4).w(0x5).w(0x6).w(0x5).w(0x4).w(0x5).w(0x6).w(0x5).w(0x4).w(0x5).w(0x6).w(0x5).w(0x4).w(0x5).w(0x6).w(0x5).w(0x3).w(0x2).w(0x1).w(0x7).w(0x7).w(0x7).w(0x8).w(0x8).w(0x8).w(0x8).w(0x8).w(0x8).w(0x9).w(0x9).w(0x9).w(0x9).w(0x8).w(0x8).w(0x8).w(0x8).w(0x8).w(0x8).w(0x9).w(0x9).w(0x9).w(0x9).w(0x8).w(0x8).w(0x8).w(0x8).w(0x8).w(0x8).w(0x9).w(0x9).w(0x9).w(0x9).w(0x8).w(0x8).w(0x8).w(0x8).w(0x8).w(0x8).w(0x9).w(0x9).w(0x9).w(0x9).w(0x8).w(0x8).w(0x8).w(0x8).w(0x8).w(0x8).w(0x7).w(0x1).w(0x1).w(0x0).w(0x0).p(c.ds(g_objects + 5 * obj::SIZE)).w(0x2)); // ObjectSetRandomSequence
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 6 * obj::SIZE)).w(0x2).w(0x4)); // ObjectSetLoopAnim
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 7 * obj::SIZE)).w(0x1).w(0xFFFF)); // ObjectSetLoopAnim
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 8 * obj::SIZE)).w(0x1).w(0xFFFF)); // ObjectSetLoopAnim
		c.callFar(24, 0x4DFD, Args().w(0x2).w(0x96).w(0x1).w(0x1).w(0x1).w(0x1).w(0x1).w(0x2).w(0x2).w(0x2).w(0x2).w(0x2).w(0x1).w(0x1).w(0x1).w(0x1).w(0x1).w(0x2).w(0x3).w(0x3).w(0x3).w(0x3).w(0x4).w(0x4).w(0x1).w(0x5).w(0x5).w(0x6).w(0x6).w(0x6).w(0x6).w(0x6).w(0x7).w(0x8).w(0x9).w(0x9).w(0x9).w(0x9).w(0x9).w(0xA).w(0xA).w(0xA).w(0xA).w(0xA).w(0x9).w(0x9).w(0x9).w(0x9).w(0x9).w(0xA).w(0xA).w(0xA).w(0xA).w(0xA).w(0x9).w(0x9).w(0x9).w(0x9).w(0x9).w(0xA).w(0xA).w(0xA).w(0xA).w(0xA).w(0x9).w(0x9).w(0x9).w(0x9).w(0x9).w(0x8).w(0xB).w(0xB).w(0xB).w(0xB).w(0xB).w(0xB).w(0xB).w(0x7).w(0x7).w(0x7).w(0x1).w(0x0).p(c.ds(g_objects + 9 * obj::SIZE)).w(0x2)); // ObjectSetRandomSequence
		c.callFar(24, 0x4DFD, Args().w(0x3).w(0x96).w(0x1).w(0x2).w(0x3).w(0x4).w(0x4).w(0x4).w(0x4).w(0x4).w(0x4).w(0x4).w(0x4).w(0x4).w(0x4).w(0x4).w(0x4).w(0x4).w(0x4).w(0x5).w(0x5).w(0x5).w(0x5).w(0x6).w(0x6).w(0x6).w(0x6).w(0x5).w(0x5).w(0x5).w(0x5).w(0x6).w(0x6).w(0x6).w(0x6).w(0x2).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(c.ds(g_objects + 10 * obj::SIZE)).w(0x2)); // ObjectSetRandomSequence
		if (c.g8(g_prevRoom) != room::R23_GROCERY_STREET) {
			c.s8(g_firstRoom, 1);
		}
		if (c.g8(g_firstRoom)) {
			if (c.g8(g_musicType) != 1) {
				if (c.g8(g_musicType) != 3) {
					if (c.g8(g_musicType) != 5) {
						if (c.g8(g_musicType) == 2) {
							musicLoad(c, 0x1, resource(5, 255023));
							musicLoad(c, 0x2, resource(5, 290861));
						} else {
							if (c.g8(g_musicType) == 4) {
								musicLoad(c, 0x1, resource(5, 255023));
								musicLoad(c, 0x2, resource(5, 290861));
							}
						}
					} else {
						musicLoad(c, 0x1, resource(5, 255023));
						musicLoad(c, 0x2, resource(5, 290861));
					}
				} else {
					musicLoad(c, 0x1, resource(5, 540982));
					musicLoad(c, 0x2, resource(5, 576824));
				}
			} else {
				musicLoad(c, 0x1, resource(5, 1093576));
				musicLoad(c, 0x2, resource(5, 1162684));
			}
			c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
		} else {
			if (c.g8(g_justLoaded)) {
				if (c.g8(g_musicType) != 1) {
					if (c.g8(g_musicType) != 3) {
						if (c.g8(g_musicType) != 5) {
							if (c.g8(g_musicType) == 2) {
								musicLoad(c, 0x1, resource(5, 255023));
								musicLoad(c, 0x2, resource(5, 290861));
							} else {
								if (c.g8(g_musicType) == 4) {
									musicLoad(c, 0x1, resource(5, 255023));
									musicLoad(c, 0x2, resource(5, 290861));
								}
							}
						} else {
							musicLoad(c, 0x1, resource(5, 255023));
							musicLoad(c, 0x2, resource(5, 290861));
						}
					} else {
						musicLoad(c, 0x1, resource(5, 540982));
						musicLoad(c, 0x2, resource(5, 576824));
					}
				} else {
					musicLoad(c, 0x1, resource(5, 1093576));
					musicLoad(c, 0x2, resource(5, 1162684));
				}
				c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
			}
		}
		sampleLoad(c, 0x1, resource(5, 1776919), 0x2710);
		sampleLoad(c, 0x2, resource(5, 1782565), 0x2B67);
	}
	if (!c.g8(g_flags + flag::QUALBERT_IN_INN)) {
		c.s8(g_objects + 4 * obj::SIZE + obj::LAYER, 255);
		c.s8(g_objects + 7 * obj::SIZE + obj::LAYER, 255);
	}
	if (!c.g8(g_flags + flag::LECTURE_STARTS_NEXT_INN_VISIT)) {
		c.s8(g_objects + 8 * obj::SIZE + obj::LAYER, 255);
	}
	defineHotspot(c, {}, codeStr(c, SEG, 0x2D5B), 0x12, 0x1, {0x1F3, 0x87, 0x221, 0xF3}, 0x1, {0x1EE, 0xF3}, 0xFF88); // "Ausgang"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TALK_TO, 0x0}}, codeStr(c, SEG, 0x2D63), 0x13, 0x1, {0x1DA, 0xEA, 0x202, 0x17B}, 0x1, {0x1B1, 0x153}, 0x22); // "Gast"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TALK_TO, 0x0}}, codeStr(c, SEG, 0x2D68), 0x14, 0x1, {0x24C, 0xD2, 0x27F, 0x121}, 0x1, {0x21C, 0x152}, 0x22); // "Wirt"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TALK_TO, 0x0}}, codeStr(c, SEG, 0x2D6D), 0x15, 0x1, {0xA8, 0xC2, 0xC7, 0x101}, 0x1, {0xD7, 0x150}, 0x77); // "Frau"
	c.s16(g_depthBands + 4, 0x3E7);
	c.s16(g_depthBands + 8, 0xFA);
	c.s16(g_depthBands + 0xC, 0x0);
	c.s16(g_scaleBands + 4, 0x0);
	c.s16(g_scaleBands + 2, 0xF3);
	c.s16(g_scaleBands, 0x14F);
	if (!c.g8(g_flags + flag::QUALBERT_IN_INN)) {
		placeAnim(c, {0x1C9, 0xE8}, 0x9, resource(1, 1594882), 0x13);
	}
	if (!c.g8(g_flags + flag::LECTURE_STARTS_NEXT_INN_VISIT)) {
		placeAnim(c, {0x1C, 0x60}, 0x9, resource(1, 1673073), 0x13);
	}
	if (c.g8(g_flags + flag::LECTURE_STARTS_NEXT_INN_VISIT)) {
		c.s8(g_flags + flag::LECTURE_STARTS_NEXT_INN_VISIT, 0);
		c.s8(g_flags + flag::INN_LECTURE_VARIANT_ACTIVE, 1);
		c.s8(g_flags + flag::ATTENDED_DRAGON_LECTURE, 1);
		c.s8(g_flags + flag::KNOWS_ABOUT_DRAGONFIRE, 1);
		c.s8(g_flags + flag::ROOM23_NOTICE_SHOWS_LECTURE, 0);
		c.callFar(22, 0x737B, Args().w(0xD2).w(0x153).w(0x66)); // SetHeroEntryWalk
		startDialog(c, dlg::DOLMONAR_LECTURE, 0x7, 0x1, 0x0, 0x0, 0x0, 0x0);
		c.callFar(22, 0x0849, Args().w(item::ADMISSION_TICKET)); // InventoryRemove
		c.callFar(22, 0x0508, Args()); // HotspotsEnable
		c.s8(g_flags + flag::LECTURE_TICKET_BOUGHT, 0);
	}
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	c.s8(g_drawMode, 0);
}

// procedure Room25bObjects   (16:271F), derived by tools/derive_setup.py
void Room25bObjects(Ctx &c) {
	constexpr int SEG = 16;
	if (c.argB(6)) {
		spriteSetLoad(c, c.ds(g_objects + 4 * obj::SIZE), resource(1, 1517873), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 5 * obj::SIZE), resource(1, 1981492), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 6 * obj::SIZE), resource(1, 1582108), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 7 * obj::SIZE), resource(1, 1678835), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 8 * obj::SIZE), resource(1, 1711618), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 9 * obj::SIZE), resource(1, 1985563), 0x0);
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			objectInit(c, c.ds(g_hero), {0x1EE, 0xF3}, 0x1451F, 0x44, 0x6, 0x4, 0x1, 0x0);
		}
		objectInit(c, c.ds(g_objects + 4 * obj::SIZE), {0x98, 0xC2}, 0x0, 0x1, 0x9, 0x4, 0x1, 0x1);
		objectInit(c, c.ds(g_objects + 5 * obj::SIZE), {0x8D, 0x6F}, 0x0, 0x1, 0x9, 0x4, 0x1, 0x1);
		objectInit(c, c.ds(g_objects + 6 * obj::SIZE), {0x24A, 0xD1}, 0x0, 0x1, 0x9, 0x4, 0x1, 0x1);
		objectInit(c, c.ds(g_objects + 7 * obj::SIZE), {0x19D, 0xC4}, 0x0, 0x1, 0x5, 0x4, 0x1, 0x0);
		objectInit(c, c.ds(g_objects + 8 * obj::SIZE), {0xFD, 0xE7}, 0x0, 0x1, 0x3, 0x4, 0x1, 0x0);
		objectInit(c, c.ds(g_objects + 9 * obj::SIZE), {0x1F9, 0x8D}, 0x0, 0x1, 0x3, 0x4, 0x0, 0x0);
		c.callFar(24, 0x4DFD, Args().w(0x1).w(0xFA).w(0x1).w(0x2).w(0x3).w(0x4).w(0x5).w(0x6).w(0x5).w(0x4).w(0x5).w(0x6).w(0x5).w(0x4).w(0x5).w(0x6).w(0x5).w(0x4).w(0x5).w(0x6).w(0x5).w(0x4).w(0x5).w(0x6).w(0x5).w(0x3).w(0x2).w(0x1).w(0x7).w(0x7).w(0x7).w(0x8).w(0x8).w(0x8).w(0x8).w(0x8).w(0x8).w(0x9).w(0x9).w(0x9).w(0x9).w(0x8).w(0x8).w(0x8).w(0x8).w(0x8).w(0x8).w(0x9).w(0x9).w(0x9).w(0x9).w(0x8).w(0x8).w(0x8).w(0x8).w(0x8).w(0x8).w(0x9).w(0x9).w(0x9).w(0x9).w(0x8).w(0x8).w(0x8).w(0x8).w(0x8).w(0x8).w(0x9).w(0x9).w(0x9).w(0x9).w(0x8).w(0x8).w(0x8).w(0x8).w(0x8).w(0x8).w(0x7).w(0x1).w(0x1).w(0x0).w(0x0).p(c.ds(g_objects + 4 * obj::SIZE)).w(0x2)); // ObjectSetRandomSequence
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 5 * obj::SIZE)).w(0x1).w(0xFFFF)); // ObjectSetLoopAnim
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 6 * obj::SIZE)).w(0x2).w(0x4)); // ObjectSetLoopAnim
		c.callFar(24, 0x4DFD, Args().w(0x2).w(0x96).w(0x1).w(0x1).w(0x1).w(0x1).w(0x1).w(0x2).w(0x2).w(0x2).w(0x2).w(0x2).w(0x1).w(0x1).w(0x1).w(0x1).w(0x1).w(0x2).w(0x3).w(0x3).w(0x3).w(0x3).w(0x4).w(0x4).w(0x1).w(0x5).w(0x5).w(0x6).w(0x6).w(0x6).w(0x6).w(0x6).w(0x7).w(0x8).w(0x9).w(0x9).w(0x9).w(0x9).w(0x9).w(0xA).w(0xA).w(0xA).w(0xA).w(0xA).w(0x9).w(0x9).w(0x9).w(0x9).w(0x9).w(0xA).w(0xA).w(0xA).w(0xA).w(0xA).w(0x9).w(0x9).w(0x9).w(0x9).w(0x9).w(0xA).w(0xA).w(0xA).w(0xA).w(0xA).w(0x9).w(0x9).w(0x9).w(0x9).w(0x9).w(0x8).w(0xB).w(0xB).w(0xB).w(0xB).w(0xB).w(0xB).w(0xB).w(0x7).w(0x7).w(0x7).w(0x1).w(0x0).p(c.ds(g_objects + 7 * obj::SIZE)).w(0x2)); // ObjectSetRandomSequence
		c.callFar(24, 0x4DFD, Args().w(0x3).w(0x96).w(0x1).w(0x2).w(0x3).w(0x4).w(0x4).w(0x4).w(0x4).w(0x4).w(0x4).w(0x4).w(0x4).w(0x4).w(0x4).w(0x4).w(0x4).w(0x4).w(0x4).w(0x5).w(0x5).w(0x5).w(0x5).w(0x6).w(0x6).w(0x6).w(0x6).w(0x5).w(0x5).w(0x5).w(0x5).w(0x6).w(0x6).w(0x6).w(0x6).w(0x2).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(c.ds(g_objects + 8 * obj::SIZE)).w(0x2)); // ObjectSetRandomSequence
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 9 * obj::SIZE)).w(0x1).w(0xFFFF)); // ObjectSetLoopAnim
		c.s8(g_objects + 9 * obj::SIZE + obj::LAYER, 255);
		if (c.g8(g_prevRoom) != room::R23_GROCERY_STREET) {
			c.s8(g_firstRoom, 1);
		}
		if (c.g8(g_firstRoom)) {
			if (c.g8(g_musicType) != 1) {
				if (c.g8(g_musicType) != 3) {
					if (c.g8(g_musicType) != 5) {
						if (c.g8(g_musicType) == 2) {
							musicLoad(c, 0x1, resource(5, 255023));
							musicLoad(c, 0x2, resource(5, 290861));
						} else {
							if (c.g8(g_musicType) == 4) {
								musicLoad(c, 0x1, resource(5, 255023));
								musicLoad(c, 0x2, resource(5, 290861));
							}
						}
					} else {
						musicLoad(c, 0x1, resource(5, 255023));
						musicLoad(c, 0x2, resource(5, 290861));
					}
				} else {
					musicLoad(c, 0x1, resource(5, 540982));
					musicLoad(c, 0x2, resource(5, 576824));
				}
			} else {
				musicLoad(c, 0x1, resource(5, 1093576));
				musicLoad(c, 0x2, resource(5, 1162684));
			}
			c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
		} else {
			if (c.g8(g_justLoaded)) {
				if (c.g8(g_musicType) != 1) {
					if (c.g8(g_musicType) != 3) {
						if (c.g8(g_musicType) != 5) {
							if (c.g8(g_musicType) == 2) {
								musicLoad(c, 0x1, resource(5, 255023));
								musicLoad(c, 0x2, resource(5, 290861));
							} else {
								if (c.g8(g_musicType) == 4) {
									musicLoad(c, 0x1, resource(5, 255023));
									musicLoad(c, 0x2, resource(5, 290861));
								}
							}
						} else {
							musicLoad(c, 0x1, resource(5, 255023));
							musicLoad(c, 0x2, resource(5, 290861));
						}
					} else {
						musicLoad(c, 0x1, resource(5, 540982));
						musicLoad(c, 0x2, resource(5, 576824));
					}
				} else {
					musicLoad(c, 0x1, resource(5, 1093576));
					musicLoad(c, 0x2, resource(5, 1162684));
				}
				c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
			}
		}
		sampleLoad(c, 0x1, resource(5, 1776919), 0x2710);
		sampleLoad(c, 0x2, resource(5, 1782565), 0x2B67);
	}
	if (!c.g8(g_flags + flag::ROOM25B_GUILD_MEETING_PENDING)) {
		c.s8(g_objects + 5 * obj::SIZE + obj::LAYER, 255);
	}
	defineHotspot(c, {}, codeStr(c, SEG, 0x2700), 0x12, 0x1, {0x1F3, 0x87, 0x221, 0xF3}, 0x1, {0x1EE, 0xF3}, 0xFF88); // "Ausgang"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TALK_TO, 0x0}}, codeStr(c, SEG, 0x2708), 0x13, 0x1, {0x1DA, 0xEA, 0x202, 0x17B}, 0x0, {0x1B1, 0x153}, 0x22); // "Gast"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TALK_TO, 0x0}}, codeStr(c, SEG, 0x270D), 0x14, 0x1, {0x24C, 0xD2, 0x27F, 0x121}, 0x1, {0x21C, 0x152}, 0x22); // "Wirt"
	defineHotspot(c, {}, codeStr(c, SEG, 0x2712), 0x15, 0x1, {0x1C0, 0x8D, 0x210, 0xF4}, 0x1, {0x1DA, 0x100}, 0xFF88); // "Drakken"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x271A), 0x16, 0x1, {0xA8, 0xC2, 0xC7, 0x101}, 0x1, {0xD7, 0x150}, 0x77); // "Frau"
	c.s16(g_depthBands + 4, 0x3E7);
	c.s16(g_depthBands + 8, 0xFA);
	c.s16(g_depthBands + 0xC, 0x0);
	c.s16(g_scaleBands + 4, 0x96);
	c.s16(g_scaleBands + 2, 0x101);
	c.s16(g_scaleBands, 0x14F);
	if (c.g8(g_flags + flag::ROOM25B_GUILD_MEETING_PENDING)) {
		c.s8(g_flags + flag::ROOM25B_GUILD_MEETING_PENDING, 0);
		c.s8(g_flags + flag::AT_GUILD_MEETING_ROOM25B, 1);
		c.callFar(22, 0x737B, Args().w(0xD2).w(0x153).w(0x66)); // SetHeroEntryWalk
		startDialog(c, dlg::DOLMONAR_LECTURE_QUESTIONS, 0x7, 0x21, 0x0, 0x0, 0x0, 0x0);
		c.callFar(22, 0x0849, Args().w(item::ADMISSION_TICKET_2)); // InventoryRemove
		c.callFar(22, 0x0508, Args()); // HotspotsEnable
		c.s8(g_flags + flag::HAS_ENTRANCE_TICKET, 0);
	}
	if (c.g8(g_flags + flag::ROOM25B_MEETING_WARNING_SEQ_DONE)) {
		placeAnim(c, {0x1BD, 0x94}, 0x9, resource(1, 1982285), 0x15);
	}
	if (c.g8(g_flags + flag::ROOM25B_MEETING_WARNING_SEQ_DONE)) {
		placeAnim(c, {0x80, 0x61}, 0x9, resource(1, 1613341), 0x0);
	}
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	c.s8(g_drawMode, 0);
}

// procedure Room25cObjects   (16:33E3), derived by tools/derive_setup.py
void Room25cObjects(Ctx &c) {
	constexpr int SEG = 16;
	if (c.argB(6)) {
		spriteSetLoad(c, c.ds(g_objects + 4 * obj::SIZE), resource(1, 1480708), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 5 * obj::SIZE), resource(1, 1517873), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 6 * obj::SIZE), resource(1, 1582108), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 7 * obj::SIZE), resource(1, 1354702), 0x0);
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			objectInit(c, c.ds(g_hero), {0x1EE, 0xF3}, 0x1451F, 0x44, 0x6, 0x4, 0x1, 0x0);
		}
		objectInit(c, c.ds(g_objects + 4 * obj::SIZE), {0x1DA, 0xE9}, 0x0, 0x1, 0x3, 0x4, 0x1, 0x0);
		objectInit(c, c.ds(g_objects + 5 * obj::SIZE), {0x98, 0xC2}, 0x0, 0x1, 0x9, 0x4, 0x1, 0x1);
		objectInit(c, c.ds(g_objects + 6 * obj::SIZE), {0x24A, 0xD1}, 0x0, 0x1, 0x9, 0x4, 0x1, 0x1);
		objectInit(c, c.ds(g_objects + 7 * obj::SIZE), {0x1CC, 0x11D}, 0x0, 0x1, 0x3, 0x4, 0x1, 0x0);
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 4 * obj::SIZE)).w(0x1).w(0xFFFF)); // ObjectSetLoopAnim
		c.callFar(24, 0x4DFD, Args().w(0x1).w(0x15E).w(0x1).w(0x2).w(0x3).w(0x4).w(0x5).w(0x6).w(0x5).w(0x4).w(0x5).w(0x6).w(0x5).w(0x4).w(0x5).w(0x6).w(0x5).w(0x4).w(0x5).w(0x6).w(0x5).w(0x4).w(0x5).w(0x6).w(0x5).w(0x3).w(0x2).w(0x1).w(0x7).w(0x7).w(0x7).w(0x8).w(0x8).w(0x8).w(0x8).w(0x8).w(0x8).w(0x9).w(0x9).w(0x9).w(0x9).w(0x8).w(0x8).w(0x8).w(0x8).w(0x8).w(0x8).w(0x9).w(0x9).w(0x9).w(0x9).w(0x8).w(0x8).w(0x8).w(0x8).w(0x8).w(0x8).w(0x9).w(0x9).w(0x9).w(0x9).w(0x8).w(0x8).w(0x8).w(0x8).w(0x8).w(0x8).w(0x9).w(0x9).w(0x9).w(0x9).w(0x8).w(0x8).w(0x8).w(0x8).w(0x8).w(0x8).w(0x7).w(0x1).w(0x1).w(0x0).w(0x0).p(c.ds(g_objects + 5 * obj::SIZE)).w(0x2)); // ObjectSetRandomSequence
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 6 * obj::SIZE)).w(0x2).w(0x4)); // ObjectSetLoopAnim
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 7 * obj::SIZE)).w(0x1).w(0xFFFF)); // ObjectSetLoopAnim
		if (!c.g8(g_flags + flag::QUALBERT_IN_INN)) {
			c.s8(g_objects + 4 * obj::SIZE + obj::LAYER, 255);
			c.s8(g_objects + 7 * obj::SIZE + obj::LAYER, 255);
		}
		if (c.g8(g_prevRoom) != room::R23_GROCERY_STREET) {
			c.s8(g_firstRoom, 1);
		}
		if (c.g8(g_firstRoom)) {
			if (c.g8(g_musicType) != 1) {
				if (c.g8(g_musicType) != 3) {
					if (c.g8(g_musicType) != 5) {
						if (c.g8(g_musicType) == 2) {
							musicLoad(c, 0x1, resource(5, 255023));
							musicLoad(c, 0x2, resource(5, 290861));
						} else {
							if (c.g8(g_musicType) == 4) {
								musicLoad(c, 0x1, resource(5, 255023));
								musicLoad(c, 0x2, resource(5, 290861));
							}
						}
					} else {
						musicLoad(c, 0x1, resource(5, 255023));
						musicLoad(c, 0x2, resource(5, 290861));
					}
				} else {
					musicLoad(c, 0x1, resource(5, 540982));
					musicLoad(c, 0x2, resource(5, 576824));
				}
			} else {
				musicLoad(c, 0x1, resource(5, 1093576));
				musicLoad(c, 0x2, resource(5, 1162684));
			}
			c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
		} else {
			if (c.g8(g_justLoaded)) {
				if (c.g8(g_musicType) != 1) {
					if (c.g8(g_musicType) != 3) {
						if (c.g8(g_musicType) != 5) {
							if (c.g8(g_musicType) == 2) {
								musicLoad(c, 0x1, resource(5, 255023));
								musicLoad(c, 0x2, resource(5, 290861));
							} else {
								if (c.g8(g_musicType) == 4) {
									musicLoad(c, 0x1, resource(5, 255023));
									musicLoad(c, 0x2, resource(5, 290861));
								}
							}
						} else {
							musicLoad(c, 0x1, resource(5, 255023));
							musicLoad(c, 0x2, resource(5, 290861));
						}
					} else {
						musicLoad(c, 0x1, resource(5, 540982));
						musicLoad(c, 0x2, resource(5, 576824));
					}
				} else {
					musicLoad(c, 0x1, resource(5, 1093576));
					musicLoad(c, 0x2, resource(5, 1162684));
				}
				c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
			}
		}
		sampleLoad(c, 0x1, resource(5, 1776919), 0x2710);
		sampleLoad(c, 0x2, resource(5, 1782565), 0x2B67);
		sampleLoad(c, 0x3, resource(5, 1831380), 0x2B67);
	}
	defineHotspot(c, {}, codeStr(c, SEG, 0x33CC), 0x12, 0x1, {0x1F3, 0x87, 0x221, 0xF3}, 0x1, {0x1EE, 0xF3}, 0xFF88); // "Ausgang"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TALK_TO, 0x0}}, codeStr(c, SEG, 0x33D4), 0x13, 0x1, {0x1DA, 0xEA, 0x202, 0x17B}, 0x1, {0x1B1, 0x153}, 0x22); // "Gast"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TALK_TO, 0x0}}, codeStr(c, SEG, 0x33D9), 0x14, 0x1, {0x24C, 0xD2, 0x27F, 0x121}, 0x1, {0x21C, 0x152}, 0x22); // "Wirt"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TALK_TO, 0x0}}, codeStr(c, SEG, 0x33DE), 0x15, 0x1, {0xA8, 0xC2, 0xC7, 0x101}, 0x1, {0xD7, 0x150}, 0x77); // "Frau"
	c.s16(g_depthBands + 4, 0x3E7);
	c.s16(g_depthBands + 8, 0xFA);
	c.s16(g_depthBands + 0xC, 0x0);
	c.s16(g_scaleBands + 4, 0x0);
	c.s16(g_scaleBands + 2, 0xF3);
	c.s16(g_scaleBands, 0x14F);
	if (!c.g8(g_flags + flag::QUALBERT_IN_INN)) {
		placeAnim(c, {0x1C9, 0xE8}, 0x9, resource(1, 1594882), 0x13);
	}
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	c.s8(g_drawMode, 3);
	c.callFar(22, 0x73B7, Args().p(c.ds(g_shadow)).w(0x37)); // BuildShadeTable
}

// procedure Room26Objects   (16:2397), derived by tools/derive_setup.py
void Room26Objects(Ctx &c) {
	constexpr int SEG = 16;
	if (c.argB(6)) {
		spriteSetLoad(c, c.ds(g_objects + 4 * obj::SIZE), resource(1, 1539448), 0x0);
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			objectInit(c, c.ds(g_hero), {0x277, 0x133}, 0x1451F, 0x44, 0x4, 0x4, 0x1, 0x0);
		}
		objectInit(c, c.ds(g_objects + 4 * obj::SIZE), {0x12A, 0xDB}, 0x0, 0x1, 0x5, 0x4, 0x1, 0x1);
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 4 * obj::SIZE)).w(0x1).w(0xFFFF)); // ObjectSetLoopAnim
		if (c.g8(g_prevRoom) != room::R23_GROCERY_STREET) {
			c.s8(g_firstRoom, 1);
		}
		if (c.g8(g_firstRoom)) {
			if (c.g8(g_musicType) != 1) {
				if (c.g8(g_musicType) != 3) {
					if (c.g8(g_musicType) != 5) {
						if (c.g8(g_musicType) == 2) {
							musicLoad(c, 0x1, resource(5, 255023));
							musicLoad(c, 0x2, resource(5, 290861));
						} else {
							if (c.g8(g_musicType) == 4) {
								musicLoad(c, 0x1, resource(5, 255023));
								musicLoad(c, 0x2, resource(5, 290861));
							}
						}
					} else {
						musicLoad(c, 0x1, resource(5, 255023));
						musicLoad(c, 0x2, resource(5, 290861));
					}
				} else {
					musicLoad(c, 0x1, resource(5, 540982));
					musicLoad(c, 0x2, resource(5, 576824));
				}
			} else {
				musicLoad(c, 0x1, resource(5, 1093576));
				musicLoad(c, 0x2, resource(5, 1162684));
			}
			c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
		} else {
			if (c.g8(g_justLoaded)) {
				if (c.g8(g_musicType) != 1) {
					if (c.g8(g_musicType) != 3) {
						if (c.g8(g_musicType) != 5) {
							if (c.g8(g_musicType) == 2) {
								musicLoad(c, 0x1, resource(5, 255023));
								musicLoad(c, 0x2, resource(5, 290861));
							} else {
								if (c.g8(g_musicType) == 4) {
									musicLoad(c, 0x1, resource(5, 255023));
									musicLoad(c, 0x2, resource(5, 290861));
								}
							}
						} else {
							musicLoad(c, 0x1, resource(5, 255023));
							musicLoad(c, 0x2, resource(5, 290861));
						}
					} else {
						musicLoad(c, 0x1, resource(5, 540982));
						musicLoad(c, 0x2, resource(5, 576824));
					}
				} else {
					musicLoad(c, 0x1, resource(5, 1093576));
					musicLoad(c, 0x2, resource(5, 1162684));
				}
				c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
			}
		}
	}
	defineHotspot(c, {}, codeStr(c, SEG, 0x2363), 0x12, 0x1, {0x255, 0x92, 0x27F, 0x134}, 0x1, {0x277, 0x133}, 0xFF88); // "Ausgang"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TALK_TO, 0x0}}, codeStr(c, SEG, 0x236B), 0x13, 0x1, {0x139, 0xDB, 0x158, 0x113}, 0x1, {0x11B, 0x164}, 0xFF88); // "Osthor"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x2372), 0x14, 0x1, {0x1E4, 0x117, 0x213, 0x145}, 0x1, {0x1F7, 0x14F}, 0x77); // "Bündel"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x2379), 0x15, 0x1, {0x84, 0xB1, 0xB5, 0xBE}, 0x1, {0x99, 0x120}, 0x77); // "Sahnetorten"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x2385), 0x16, 0x1, {0xFB, 0xD4, 0x106, 0xE4}, 0x1, {0xCE, 0x159}, 0xFF88); // "Dose"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x238A), 0x17, 0x1, {0x98, 0x164, 0xC3, 0x16C}, 0x1, {0xE2, 0x17A}, 0x44); // "Messer"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x2391), 0x18, 0x1, {0x156, 0x116, 0x168, 0x11D}, 0x1, {0x139, 0x165}, 0xFF88); // "Karte"
	c.s16(g_depthBands + 4, 0x3E7);
	c.s16(g_depthBands + 8, 0x0);
	c.s16(g_scaleBands + 4, 0x0);
	c.s16(g_scaleBands + 2, 0x11D);
	c.s16(g_scaleBands, 0x163);
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	c.s8(g_drawMode, 0);
	if (c.g8(g_flags + flag::ROOM26_BOUGHT_LECTURE_TICKET)) {
		placeAnim(c, {0x154, 0x114}, 0x9, resource(1, 436731), 0x18);
	}
	if (c.g8(g_flags + flag::ROOM26_BOUGHT_CREAM_PIES)) {
		placeAnim(c, {0x82, 0xAE}, 0x9, resource(1, 1589962), 0x15);
	}
	if (c.g8(g_flags + flag::BOUGHT_KNIFE_FROM_OSTHOR)) {
		placeAnim(c, {0x97, 0x162}, 0x9, resource(1, 1590976), 0x17);
	}
	if (c.g8(g_flags + flag::ROOM26_BOUGHT_CAN)) {
		placeAnim(c, {0xF8, 0xD2}, 0x9, resource(1, 1591703), 0x16);
	}
	if (c.g8(g_flags + flag::BOUGHT_CLIMBING_GEAR)) {
		placeAnim(c, {0x1DF, 0x115}, 0x9, resource(1, 1592070), 0x14);
	}
}

// procedure Room27Objects   (16:1EEE), derived by tools/derive_setup.py
void Room27Objects(Ctx &c) {
	constexpr int SEG = 16;
	if (c.argB(6)) {
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			if (c.g8(g_prevRoom) != room::R1C_CLIFF_PATH) {
				if (c.g8(g_prevRoom) != room::R28_DRAGON_CAVE) {
					objectInit(c, c.ds(g_hero), {0x10D, 0x136}, 0x3986, 0x1, 0x4, 0x4, 0x1, 0x0);
				} else {
					objectInit(c, c.ds(g_hero), {0x1C7, 0x35}, 0x3986, 0x1, 0x4, 0x4, 0x1, 0x0);
					c.s8(g_firstRoom, 1);
				}
			} else {
				objectInit(c, c.ds(g_hero), {0x10D, 0x136}, 0x3986, 0x1, 0x4, 0x4, 0x1, 0x0);
				c.s8(g_firstRoom, 1);
			}
		}
		if (c.g8(g_firstRoom)) {
			if (c.g8(g_musicType) != 1) {
				if (c.g8(g_musicType) != 3) {
					if (c.g8(g_musicType) != 5) {
						if (c.g8(g_musicType) == 2) {
							musicLoad(c, 0x1, resource(5, 255023));
							musicLoad(c, 0x2, RES_NONE);
						} else {
							if (c.g8(g_musicType) == 4) {
								musicLoad(c, 0x1, resource(5, 255023));
								musicLoad(c, 0x2, RES_NONE);
							}
						}
					} else {
						musicLoad(c, 0x1, resource(5, 255023));
						musicLoad(c, 0x2, RES_NONE);
					}
				} else {
					musicLoad(c, 0x1, resource(5, 540982));
					musicLoad(c, 0x2, RES_NONE);
				}
			} else {
				musicLoad(c, 0x1, resource(5, 1093576));
				musicLoad(c, 0x2, RES_NONE);
			}
			c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
		} else {
			if (c.g8(g_justLoaded)) {
				if (c.g8(g_musicType) != 1) {
					if (c.g8(g_musicType) != 3) {
						if (c.g8(g_musicType) != 5) {
							if (c.g8(g_musicType) == 2) {
								musicLoad(c, 0x1, resource(5, 255023));
								musicLoad(c, 0x2, RES_NONE);
							} else {
								if (c.g8(g_musicType) == 4) {
									musicLoad(c, 0x1, resource(5, 255023));
									musicLoad(c, 0x2, RES_NONE);
								}
							}
						} else {
							musicLoad(c, 0x1, resource(5, 255023));
							musicLoad(c, 0x2, RES_NONE);
						}
					} else {
						musicLoad(c, 0x1, resource(5, 540982));
						musicLoad(c, 0x2, RES_NONE);
					}
				} else {
					musicLoad(c, 0x1, resource(5, 1093576));
					musicLoad(c, 0x2, RES_NONE);
				}
				c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
			}
		}
	}
	defineHotspot(c, {}, codeStr(c, SEG, 0x1ECE), 0x1, 0x1, {0x0, 0x0, 0x280, 0x10}, 0x1, {0x0, 0x0}, 0x0); // "Globales Menu"
	if (c.g8(g_flags + flag::ROOM27_CAVE_BEHIND_BUSH_FOUND)) {
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x1EDC), 0x12, 0x1, {0x1B6, 0x17, 0x1D9, 0x26}, 0x1, {0x1C7, 0x3A}, 0x1); // "Busch"
	} else {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TEAR, 0x0}}, codeStr(c, SEG, 0x1EDC), 0x12, 0x1, {0x1B6, 0x17, 0x1D9, 0x26}, 0x1, {0x1C7, 0x3A}, 0x1); // "Busch"
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TEAR, 0x0}}, codeStr(c, SEG, 0x1EDC), 0x13, 0x1, {0x1B0, 0x48, 0x1D8, 0x59}, 0x1, {0x1C5, 0x63}, 0x1); // "Busch"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TEAR, 0x0}}, codeStr(c, SEG, 0x1EDC), 0x14, 0x1, {0x1AF, 0xCF, 0x1C4, 0xDD}, 0x1, {0x1AF, 0xE8}, 0x1); // "Busch"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TEAR, 0x0}}, codeStr(c, SEG, 0x1EDC), 0x15, 0x1, {0x167, 0x76, 0x179, 0x88}, 0x1, {0x170, 0x92}, 0x1); // "Busch"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TEAR, 0x0}}, codeStr(c, SEG, 0x1EDC), 0x16, 0x1, {0x112, 0x76, 0x140, 0x85}, 0x1, {0x12A, 0x90}, 0x1); // "Busch"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TEAR, 0x0}}, codeStr(c, SEG, 0x1EDC), 0x17, 0x1, {0xFB, 0x9D, 0x11D, 0xAA}, 0x1, {0x10C, 0xB4}, 0x1); // "Busch"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TEAR, 0x0}}, codeStr(c, SEG, 0x1EDC), 0x18, 0x1, {0xD9, 0xB0, 0xEC, 0xD0}, 0x1, {0xE3, 0xE4}, 0x1); // "Busch"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TEAR, 0x0}}, codeStr(c, SEG, 0x1EDC), 0x19, 0x1, {0xF5, 0xD0, 0x110, 0xDE}, 0x1, {0x103, 0xE7}, 0x1); // "Busch"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TEAR, 0x0}}, codeStr(c, SEG, 0x1EDC), 0x1A, 0x1, {0xD8, 0xE8, 0xF1, 0xF2}, 0x1, {0xE4, 0xFB}, 0x1); // "Busch"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TEAR, 0x0}}, codeStr(c, SEG, 0x1EDC), 0x1B, 0x1, {0xD3, 0x109, 0xE9, 0x119}, 0x1, {0xDF, 0x122}, 0x1); // "Busch"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x1EE2), 0x1C, 0x1, {0x1BA, 0x1A, 0x1D3, 0x22}, c.g8(g_flags + flag::ROOM27_CAVE_BEHIND_BUSH_FOUND), {0x1C7, 0x35}, 0x1); // "Höhle"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x1EE8), 0x1D, 0x1, {0x0, 0x119, 0x280, 0x190}, 0x1, {0x10D, 0x136}, 0x1); // "Boden"
	if (c.g8(g_flags + flag::ROOM27_CAVE_BEHIND_BUSH_FOUND)) {
		placeAnim(c, {0x1BB, 0x16}, 0x1, resource(1, 174923), 0x0);
	}
	c.s16(g_depthBands + 4, 0x3E7);
	c.s16(g_depthBands + 8, 0x0);
	c.s16(g_scaleBands + 0xC, 0x0);
	c.callFar(22, 0x5638, Args().w(0x25)); // HeroScaleByY
	c.s8(g_drawMode, 3);
}

// procedure Room28aObjects   (14:1B1F), derived by tools/derive_setup.py
void Room28aObjects(Ctx &c) {
	constexpr int SEG = 14;
	if (c.argB(6)) {
		spriteSetLoad(c, c.ds(g_objects + 4 * obj::SIZE), resource(1, 1726432), 0x0);
		objectInit(c, c.ds(g_objects + 4 * obj::SIZE), {0x40, 0x10}, 0x0, 0x1, 0x9, 0x4, 0x1, 0x1);
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 4 * obj::SIZE)).w(0x1).w(0xFFFF)); // ObjectSetLoopAnim
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			c.s8(g_firstRoom, 1);
			if (c.g8(g_flags + flag::SUSI_JOINED_HERO)) {
				objectInit(c, c.ds(g_hero), {0xDE, 0xF9}, 0x1451F, 0x33, 0x4, 0x4, 0x0, 0x0);
				seqSetup1(c, {0x55, 0x92}, resource(6, 5614636), 0x5, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x1);
			} else {
				objectInit(c, c.ds(g_hero), {0x111, 0xFA}, 0x1451F, 0x55, 0x4, 0x4, 0x1, 0x0);
			}
		}
		if (c.g8(g_firstRoom)) {
			if (c.g8(g_musicType) != 1) {
				if (c.g8(g_musicType) != 3) {
					if (c.g8(g_musicType) != 5) {
						if (c.g8(g_musicType) == 2) {
							musicLoad(c, 0x1, resource(5, 136957));
							musicLoad(c, 0x2, resource(5, 176943));
						} else {
							if (c.g8(g_musicType) == 4) {
								musicLoad(c, 0x1, resource(5, 136957));
								musicLoad(c, 0x2, resource(5, 176943));
							}
						}
					} else {
						musicLoad(c, 0x1, resource(5, 136957));
						musicLoad(c, 0x2, resource(5, 176943));
					}
				} else {
					musicLoad(c, 0x1, resource(5, 428341));
					musicLoad(c, 0x2, resource(5, 466727));
				}
			} else {
				musicLoad(c, 0x1, resource(5, 1027930));
				musicLoad(c, 0x2, resource(5, 1045554));
			}
			c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
		} else {
			if (c.g8(g_justLoaded)) {
				if (c.g8(g_musicType) != 1) {
					if (c.g8(g_musicType) != 3) {
						if (c.g8(g_musicType) != 5) {
							if (c.g8(g_musicType) == 2) {
								musicLoad(c, 0x1, resource(5, 136957));
								musicLoad(c, 0x2, resource(5, 176943));
							} else {
								if (c.g8(g_musicType) == 4) {
									musicLoad(c, 0x1, resource(5, 136957));
									musicLoad(c, 0x2, resource(5, 176943));
								}
							}
						} else {
							musicLoad(c, 0x1, resource(5, 136957));
							musicLoad(c, 0x2, resource(5, 176943));
						}
					} else {
						musicLoad(c, 0x1, resource(5, 428341));
						musicLoad(c, 0x2, resource(5, 466727));
					}
				} else {
					musicLoad(c, 0x1, resource(5, 1027930));
					musicLoad(c, 0x2, resource(5, 1045554));
				}
				c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
			}
		}
		sampleLoad(c, 0x1, resource(5, 1716019), 0x2B67);
		sampleLoad(c, 0x2, resource(5, 1766628), 0x2B67);
		sampleLoad(c, 0x3, resource(5, 1774698), 0x2B67);
		sampleLoad(c, 0x4, resource(5, 1199906), 0x2B67);
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x1AD9), 0x12, 0x1, {0x57, 0x2A, 0x15C, 0xEE}, c.g8(g_flags + flag::SUSI_JOINED_HERO), {0xA9, 0xF4}, 0xFF88); // "Ausgang"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x1AE1), 0x13, 0x1, {0x1A1, 0x32, 0x27F, 0x18F}, 0x1, {0x14C, 0x16B}, 0x11); // "Höhle"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TALK_TO, 0x0}}, codeStr(c, SEG, 0x1AE7), 0x14, 0x1, {0x54, 0x90, 0xEC, 0x114}, (!c.g8(g_flags + flag::SUSI_JOINED_HERO)), {0x111, 0xFA}, 0x55); // "Susi"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x1AEC), 0x15, 0x1, {0x1D4, 0x113, 0x1E5, 0x121}, 0x0, {0x166, 0x154}, 0x11); // "Maul"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x1AF1), 0x16, 0x1, {0x1DF, 0x115, 0x1E5, 0x11A}, 0x0, {0x166, 0x154}, 0x11); // "Dorn"
	defineHotspot(c, {{verb::TAKE, 0x0}}, codeStr(c, SEG, 0x1AF6), 0x17, 0x1, {0x148, 0x121, 0x15A, 0x12E}, c.g8(g_flags + flag::ROOM28_THROWN_NUT_LYING), {0x166, 0x154}, 0x11); // "Golaanuss"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x1B00), 0x18, 0x1, {0x226, 0xF9, 0x277, 0x122}, 0x0, {0x166, 0x154}, 0x11); // "Schwingen"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x1B0A), 0x19, 0x1, {0x151, 0x168, 0x180, 0x17D}, 0x1, {0x136, 0x163}, 0x33); // "Flocken"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x1AF6), 0x1A, 0x1, {0x1ED, 0x117, 0x1F7, 0x121}, c.g8(g_flags + flag::ROOM28_MUSHY_NUT_PRESENT), {0x166, 0x154}, 0x11); // "Golaanuss"
	if (c.g8(g_flags + flag::KNOWS_ABOUT_DRAGONFIRE)) {
		c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1B12)).p(c.ds(g_hotspotInfo + 0x4A7)).w(0x1E)); // SYS_StrStore "Drachenfeuer"
	}
	if (!c.g8(g_flags + flag::SUSI_JOINED_HERO)) {
		placeAnim(c, {0x55, 0x91}, 0x9, resource(1, 2227614), 0x0);
	}
	if (c.g8(g_flags + flag::ROOM28_THROWN_NUT_LYING)) {
		placeAnim(c, {0x149, 0x122}, 0x9, resource(1, 1783248), 0x0);
	}
	if (c.g8(g_flags + flag::ROOM28_MUSHY_NUT_PRESENT)) {
		placeAnim(c, {0x1ED, 0x118}, 0x9, resource(1, 1831600), 0x0);
	} else {
		placeAnim(c, {0x1ED, 0x118}, 0x9, resource(1, 1831706), 0x0);
	}
	placeAnim(c, {0x1E4, 0xA4}, 0x9, resource(1, 2247403), 0x0);
	c.s16(g_depthBands + 4, 0x3E7);
	c.s16(g_depthBands + 8, 0x0);
	if (c.g8(g_flags + flag::SUSI_JOINED_HERO)) {
		c.s16(g_scaleBands + 0xE, 0x1);
		c.s16(g_scaleBands + 0xC, 0xC8);
		c.s16(g_scaleBands + 0xA, 0xC9);
		c.s16(g_scaleBands + 8, 0xF3);
		c.s16(g_scaleBands + 6, 0xF9);
		c.s16(g_scaleBands + 4, 0x153);
		c.s16(g_scaleBands + 2, 0x166);
		c.s16(g_scaleBands, 0x1C7);
	} else {
		c.s16(g_scaleBands + 0xE, 0x1);
		c.s16(g_scaleBands + 0xC, 0xC7);
		c.s16(g_scaleBands + 0xA, 0xC9);
		c.s16(g_scaleBands + 8, 0xF9);
		c.s16(g_scaleBands + 6, 0xFA);
		c.s16(g_scaleBands + 4, 0x153);
		c.s16(g_scaleBands + 2, 0x166);
		c.s16(g_scaleBands, 0x1C7);
	}
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	c.s8(g_drawMode, 3);
	c.s8(g_shadeZonesOn, 1);
	c.callFar(22, 0x73B7, Args().p(c.ds(g_shadeZone4)).w(0x2A)); // BuildShadeTable
	c.callFar(22, 0x73B7, Args().p(c.ds(g_shadeZone3)).w(0x1E)); // BuildShadeTable
	c.callFar(22, 0x73B7, Args().p(c.ds(g_shadeZone5)).w(0x17)); // BuildShadeTable
	c.callFar(24, 0x53FA, Args().w(0x1).w(0x0).w(0x123).w(0x280).w(0x13B).w(0x4)); // DefineShadeZone
	c.callFar(24, 0x53FA, Args().w(0x2).w(0x0).w(0x13B).w(0x280).w(0x163).w(0x3)); // DefineShadeZone
	c.callFar(24, 0x53FA, Args().w(0x3).w(0x0).w(0x163).w(0x280).w(0x18F).w(0x5)); // DefineShadeZone
	c.callFar(24, 0x552F, Args().w(0x3)); // SelectShadeTable
}

// procedure Room28bObjects   (16:19B4), derived by tools/derive_setup.py
void Room28bObjects(Ctx &c) {
	constexpr int SEG = 16;
	if (c.argB(6)) {
		spriteSetLoad(c, c.ds(g_objects + 4 * obj::SIZE), resource(1, 1726432), 0x0);
		objectInit(c, c.ds(g_objects + 4 * obj::SIZE), {0x40, 0x10}, 0x0, 0x1, 0x9, 0x4, 0x1, 0x1);
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 4 * obj::SIZE)).w(0x1).w(0xFFFF)); // ObjectSetLoopAnim
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			c.s8(g_firstRoom, 1);
			objectInit(c, c.ds(g_hero), {0xDE, 0xF9}, 0x1451F, 0x33, 0x4, 0x4, 0x0, 0x0);
			seqSetup1(c, {0x55, 0x92}, resource(6, 5614636), 0x5, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x1);
		}
		if (c.g8(g_firstRoom)) {
			if (c.g8(g_musicType) != 1) {
				if (c.g8(g_musicType) != 3) {
					if (c.g8(g_musicType) != 5) {
						if (c.g8(g_musicType) == 2) {
							musicLoad(c, 0x1, resource(5, 136957));
							musicLoad(c, 0x2, resource(5, 176943));
						} else {
							if (c.g8(g_musicType) == 4) {
								musicLoad(c, 0x1, resource(5, 136957));
								musicLoad(c, 0x2, resource(5, 176943));
							}
						}
					} else {
						musicLoad(c, 0x1, resource(5, 136957));
						musicLoad(c, 0x2, resource(5, 176943));
					}
				} else {
					musicLoad(c, 0x1, resource(5, 428341));
					musicLoad(c, 0x2, resource(5, 466727));
				}
			} else {
				musicLoad(c, 0x1, resource(5, 1027930));
				musicLoad(c, 0x2, resource(5, 1045554));
			}
			c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
		} else {
			if (c.g8(g_justLoaded)) {
				if (c.g8(g_musicType) != 1) {
					if (c.g8(g_musicType) != 3) {
						if (c.g8(g_musicType) != 5) {
							if (c.g8(g_musicType) == 2) {
								musicLoad(c, 0x1, resource(5, 136957));
								musicLoad(c, 0x2, resource(5, 176943));
							} else {
								if (c.g8(g_musicType) == 4) {
									musicLoad(c, 0x1, resource(5, 136957));
									musicLoad(c, 0x2, resource(5, 176943));
								}
							}
						} else {
							musicLoad(c, 0x1, resource(5, 136957));
							musicLoad(c, 0x2, resource(5, 176943));
						}
					} else {
						musicLoad(c, 0x1, resource(5, 428341));
						musicLoad(c, 0x2, resource(5, 466727));
					}
				} else {
					musicLoad(c, 0x1, resource(5, 1027930));
					musicLoad(c, 0x2, resource(5, 1045554));
				}
				c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
			}
		}
		sampleLoad(c, 0x1, resource(5, 1716019), 0x2B67);
		sampleLoad(c, 0x2, resource(5, 1766628), 0x2B67);
		sampleLoad(c, 0x3, resource(5, 1774698), 0x2B67);
		sampleLoad(c, 0x4, resource(5, 1199906), 0x2B67);
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x1957), 0x12, 0x1, {0x57, 0x2A, 0x15C, 0xEE}, 0x1, {0xA9, 0xF4}, 0xFF88); // "Ausgang"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x195F), 0x13, 0x1, {0x1A1, 0x32, 0x27F, 0x18F}, 0x1, {0x14C, 0x16B}, 0x11); // "Höhle"
	if (c.g8(g_flags + flag::DRAGON_KNOCKED_OUT)) {
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x196D), 0x14, 0x1, {0x1D0, 0xF7, 0x27E, 0x127}, 0x1, {0x166, 0x154}, 0x11); // "Flugdrache"
	} else {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TALK_TO, 0x0}}, codeStr(c, SEG, 0x1965), 0x14, 0x1, {0x1E5, 0xA4, 0x27F, 0x123}, 0x1, {0x166, 0x154}, 0x11); // "Kreatur"
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x1978), 0x15, 0x1, {0x1D4, 0x113, 0x1E5, 0x121}, c.g8(g_flags + flag::DRAGON_KNOCKED_OUT), {0x166, 0x154}, 0x11); // "Maul"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x197D), 0x16, 0x1, {0x1DF, 0x115, 0x1E5, 0x11A}, c.g8(g_flags + flag::ROOM28_THORN_HOTSPOT_ENABLED), {0x166, 0x154}, 0x11); // "Dorn"
	defineHotspot(c, {{verb::TAKE, 0x0}}, codeStr(c, SEG, 0x1982), 0x17, 0x1, {0x148, 0x121, 0x15A, 0x12E}, c.g8(g_flags + flag::ROOM28_THROWN_NUT_LYING), {0x166, 0x154}, 0x11); // "Golaanuss"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x198C), 0x18, 0x1, {0x226, 0xF9, 0x277, 0x122}, c.g8(g_flags + flag::DRAGON_KNOCKED_OUT), {0x166, 0x154}, 0x11); // "Schwingen"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x1996), 0x19, 0x1, {0x151, 0x168, 0x180, 0x17D}, 0x1, {0x136, 0x163}, 0x33); // "Flocken"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x199E), 0x1A, 0x1, {0x1ED, 0x117, 0x1F7, 0x121}, c.g8(g_flags + flag::ROOM28_MUSHY_NUT_PRESENT), {0x166, 0x154}, 0x11); // "Golanuss"
	if (c.g8(g_flags + flag::ROOM28_DRAGON_IDENTIFIED_YOUNG)) {
		c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x196D)).p(c.ds(g_hotspotInfo + 0x3BC)).w(0x1E)); // SYS_StrStore "Flugdrache"
	}
	if (c.g8(g_flags + flag::KNOWS_ABOUT_DRAGONFIRE)) {
		c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x19A7)).p(c.ds(g_hotspotInfo + 0x4A7)).w(0x1E)); // SYS_StrStore "Drachenfeuer"
	}
	if (c.g8(g_flags + flag::DRAGON_KNOCKED_OUT)) {
		placeAnim(c, {0x1D0, 0xA3}, 0x9, resource(1, 1759109), 0x0);
	}
	if (c.g8(g_flags + flag::ROOM28_THROWN_NUT_LYING)) {
		placeAnim(c, {0x149, 0x122}, 0x9, resource(1, 1783248), 0x0);
	}
	if (c.g8(g_flags + flag::ROOM28_MUSHY_NUT_PRESENT)) {
		placeAnim(c, {0x1ED, 0x118}, 0x9, resource(1, 1831600), 0x0);
	} else {
		placeAnim(c, {0x1ED, 0x118}, 0x9, resource(1, 1831706), 0x0);
	}
	c.s16(g_depthBands + 4, 0x3E7);
	c.s16(g_depthBands + 8, 0x0);
	c.s16(g_scaleBands + 0xE, 0x1);
	c.s16(g_scaleBands + 0xC, 0xC8);
	c.s16(g_scaleBands + 0xA, 0xC9);
	c.s16(g_scaleBands + 8, 0xF3);
	c.s16(g_scaleBands + 6, 0xF9);
	c.s16(g_scaleBands + 4, 0x153);
	c.s16(g_scaleBands + 2, 0x166);
	c.s16(g_scaleBands, 0x1C7);
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	c.s8(g_drawMode, 3);
	c.s8(g_shadeZonesOn, 1);
	c.callFar(22, 0x73B7, Args().p(c.ds(g_shadeZone4)).w(0x2A)); // BuildShadeTable
	c.callFar(22, 0x73B7, Args().p(c.ds(g_shadeZone3)).w(0x1E)); // BuildShadeTable
	c.callFar(22, 0x73B7, Args().p(c.ds(g_shadeZone5)).w(0x17)); // BuildShadeTable
	c.callFar(24, 0x53FA, Args().w(0x1).w(0x0).w(0x123).w(0x280).w(0x13B).w(0x4)); // DefineShadeZone
	c.callFar(24, 0x53FA, Args().w(0x2).w(0x0).w(0x13B).w(0x280).w(0x163).w(0x3)); // DefineShadeZone
	c.callFar(24, 0x53FA, Args().w(0x3).w(0x0).w(0x163).w(0x280).w(0x18F).w(0x5)); // DefineShadeZone
	c.callFar(24, 0x552F, Args().w(0x3)); // SelectShadeTable
}

// procedure Room29Objects   (15:15D5), derived by tools/derive_setup.py
void Room29Objects(Ctx &c) {
	constexpr int SEG = 15;
	if (c.argB(6)) {
		spriteSetLoad(c, c.ds(g_objects + 4 * obj::SIZE), resource(1, 2016708), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 4 * obj::SIZE), resource(1, 2031780), 0x9);
		spriteSetLoad(c, c.ds(g_objects + 5 * obj::SIZE), resource(1, 2046807), 0x0);
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			if (c.g8(g_prevRoom) != room::R2A_TEMPLE_PORTAL) {
				objectInit(c, c.ds(g_hero), {0x25F, 0x145}, 0x1451F, 0x22, 0x2, 0x4, 0x0, 0x0);
				placeAnim(c, {0x1ED, 0x10F}, 0x1, resource(1, 2008294), 0x0);
				seqSetup1(c, {0x134, 0x80}, resource(9, 1611566), 0x6, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
				seqAfterStates(c, {0x4, 0x0}, {0x5, 0x0}, {0x2, 0x0});
				c.s8(g_firstRoom, 1);
			} else {
				objectInit(c, c.ds(g_hero), {0x23D, 0x108}, 0x1451F, 0x55, 0x6, 0x4, 0x1, 0x0);
				c.s8(g_firstRoom, 1);
				c.callFar(22, 0x737B, Args().w(0x224).w(0x108).w(0x55)); // SetHeroEntryWalk
			}
		}
		if (c.g8(g_firstRoom)) {
			if (c.g8(g_musicType) != 1) {
				if (c.g8(g_musicType) != 3) {
					if (c.g8(g_musicType) != 5) {
						if (c.g8(g_musicType) == 2) {
							musicLoad(c, 0x1, resource(5, 136957));
							musicLoad(c, 0x2, RES_NONE);
						} else {
							if (c.g8(g_musicType) == 4) {
								musicLoad(c, 0x1, resource(5, 136957));
								musicLoad(c, 0x2, RES_NONE);
							}
						}
					} else {
						musicLoad(c, 0x1, resource(5, 136957));
						musicLoad(c, 0x2, RES_NONE);
					}
				} else {
					musicLoad(c, 0x1, resource(5, 428341));
					musicLoad(c, 0x2, RES_NONE);
				}
			} else {
				musicLoad(c, 0x1, resource(5, 1027930));
				musicLoad(c, 0x2, RES_NONE);
			}
			c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
		} else {
			if (c.g8(g_justLoaded)) {
				if (c.g8(g_musicType) != 1) {
					if (c.g8(g_musicType) != 3) {
						if (c.g8(g_musicType) != 5) {
							if (c.g8(g_musicType) == 2) {
								musicLoad(c, 0x1, resource(5, 136957));
								musicLoad(c, 0x2, RES_NONE);
							} else {
								if (c.g8(g_musicType) == 4) {
									musicLoad(c, 0x1, resource(5, 136957));
									musicLoad(c, 0x2, RES_NONE);
								}
							}
						} else {
							musicLoad(c, 0x1, resource(5, 136957));
							musicLoad(c, 0x2, RES_NONE);
						}
					} else {
						musicLoad(c, 0x1, resource(5, 428341));
						musicLoad(c, 0x2, RES_NONE);
					}
				} else {
					musicLoad(c, 0x1, resource(5, 1027930));
					musicLoad(c, 0x2, RES_NONE);
				}
				c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
			}
		}
	}
	objectInit(c, c.ds(g_objects + 4 * obj::SIZE), {0x1EC, 0x10E}, 0x0, 0x1, 0x3, 0x4, 0x0, 0x0);
	objectInit(c, c.ds(g_objects + 5 * obj::SIZE), {0x1ED, 0x10F}, 0x0, 0x1, 0x3, 0x4, 0x0, 0x0);
	if (!c.g8(g_sequenceActive)) {
		c.callFar(24, 0x17EA, Args().p(c.ds(g_objects + 4 * obj::SIZE))); // DrawObject
		c.callFar(24, 0x041E, Args().p(c.ds(g_objects + 4 * obj::SIZE))); // PresentObjectRect
	}
	c.s8(g_objects + 5 * obj::SIZE + obj::LAYER, 255);
	c.callFar(24, 0x4C9F, Args().p(c.ds(g_objects + 4 * obj::SIZE)).w(0x12).w(0x4).w(0xFA)); // ObjectSetRandomAnim
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x15A5), 0x12, 0x1, {0xA8, 0xB3, 0x14C, 0x138}, 0x1, {0x1A2, 0x132}, 0x66); // "Urwald"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x15A5), 0x13, 0x1, {0x14C, 0x79, 0x21C, 0x10C}, 0x1, {0x1A2, 0x132}, 0x66); // "Urwald"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x15AC), 0x14, 0x1, {0x1F6, 0x33, 0x23B, 0x6D}, 0x1, {0x227, 0x135}, 0x77); // "Felswand"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x15AC), 0x15, 0x1, {0x21D, 0x6D, 0x23B, 0xAD}, 0x1, {0x227, 0x135}, 0x77); // "Felswand"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x15AC), 0x16, 0x1, {0x23B, 0x33, 0x27F, 0x12F}, 0x1, {0x227, 0x135}, 0x77); // "Felswand"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x15B5), 0x17, 0x2, {0x213, 0xAD, 0x23B, 0x120}, 0x1, {0x23D, 0x108}, 0x11); // "Pfad"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::CLIMB_ONTO, 0x0}}, codeStr(c, SEG, 0x15BA), 0x18, 0x1, {0x1F2, 0x111, 0x23A, 0x141}, 0x1, {0x1DD, 0x145}, 0x11); // "Susi"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x15BF), 0x19, 0x1, {0x187, 0x124, 0x1D3, 0x18F}, 0x1, {0x1A4, 0x135}, 0x33); // "Plateau"
	if (c.g8(g_flags + flag::ROOM29_BLOSSOM_PRESENT)) {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x15C7), 0x1A, 0x1, {0x1CE, 0x139, 0x1D7, 0x141}, 0x1, {0x1DE, 0x13D}, 0x44); // "Blüte"
	} else {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x15CD), 0x1A, 0x1, {0x1CF, 0x13F, 0x1D7, 0x146}, 0x1, {0x1DE, 0x13D}, 0x44); // "Stengel"
	}
	if (!c.g8(g_flags + flag::ROOM29_BLOSSOM_PRESENT)) {
		if (c.g8(g_flags + flag::ROOM29_STEM_LEFT_AFTER_BLOSSOM)) {
			placeAnim(c, {0x1CE, 0x13A}, 0x5, resource(1, 2364128), 0x1A);
		} else {
			placeAnim(c, {0x1CE, 0x13A}, 0x5, resource(1, 2364249), 0x1A);
		}
	}
	c.s16(g_depthBands, 0x3E7);
	c.s16(g_depthBands + 4, 0x141);
	c.s16(g_depthBands + 8, 0x11F);
	c.s16(g_depthBands + 0xC, 0x0);
	c.s16(g_scaleBands + 0xC, 0x0);
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	c.s8(g_drawMode, 3);
	c.s8(g_shadeZonesOn, 0);
}

// procedure Room2AObjects   (15:1AC2), derived by tools/derive_setup.py
void Room2AObjects(Ctx &c) {
	constexpr int SEG = 15;
	if (c.argB(6)) {
		spriteSetLoad(c, c.ds(g_objects + 4 * obj::SIZE), resource(1, 2140336), 0x0);
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			if (c.g8(g_prevRoom) != room::R2B_DRAGON_STATUE_HALL) {
				if (c.g8(g_prevRoom) != room::R29_JUNGLE_PLATEAU) {
					objectInit(c, c.ds(g_hero), {0xB, 0x189}, 0x1451F, 0x11, 0x2, 0x4, 0x1, 0x0);
					c.callFar(22, 0x737B, Args().w(0x60).w(0x189).w(0x11)); // SetHeroEntryWalk
					c.s8(g_firstRoom, 1);
				} else {
					objectInit(c, c.ds(g_hero), {0xB, 0x189}, 0x1451F, 0x11, 0x4, 0x4, 0x1, 0x0);
					c.callFar(22, 0x737B, Args().w(0x60).w(0x189).w(0x11)); // SetHeroEntryWalk
				}
			} else {
				objectInit(c, c.ds(g_hero), {0xAE, 0xCE}, 0x1451F, 0x22, 0x4, 0x4, 0x1, 0x0);
				c.callFar(5, 0x20CE, Args().w(0x859).w(0x7B91)); // LoadMask
				c.s16(g_roomMaskRes, 0x7B91);
				c.s16(g_roomMaskRes + 2, 0x859);
				if (c.g8(g_flags + flag::ROOM2A_ENTERED_FROM_TEMPLE)) {
					seqSetup1(c, {0x0, 0xC8}, resource(9, 346685), 0x4, 0x0, 0x1, {0xAE, 0x11F}, 0x3, resource(1, 1992326), 0x0, 0x0, 0x0, 0x1);
					c.s8(g_flags + flag::ROOM2A_ENTERED_FROM_TEMPLE, 0);
					c.s8(g_flags + flag::ROOM2A_JOSBAOL_ARRIVAL_PENDING, 1);
				}
				c.s8(g_firstRoom, 1);
			}
		}
		if (c.g8(g_firstRoom)) {
			if (c.g8(g_musicType) != 1) {
				if (c.g8(g_musicType) != 3) {
					if (c.g8(g_musicType) != 5) {
						if (c.g8(g_musicType) == 2) {
							musicLoad(c, 0x1, resource(5, 92671));
							musicLoad(c, 0x2, RES_NONE);
						} else {
							if (c.g8(g_musicType) == 4) {
								musicLoad(c, 0x1, resource(5, 92671));
								musicLoad(c, 0x2, RES_NONE);
							}
						}
					} else {
						musicLoad(c, 0x1, resource(5, 92671));
						musicLoad(c, 0x2, RES_NONE);
					}
				} else {
					musicLoad(c, 0x1, resource(5, 384016));
					musicLoad(c, 0x2, RES_NONE);
				}
			} else {
				musicLoad(c, 0x1, resource(5, 1142402));
				musicLoad(c, 0x2, RES_NONE);
			}
			c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
		} else {
			if (c.g8(g_justLoaded)) {
				if (c.g8(g_musicType) != 1) {
					if (c.g8(g_musicType) != 3) {
						if (c.g8(g_musicType) != 5) {
							if (c.g8(g_musicType) == 2) {
								musicLoad(c, 0x1, resource(5, 92671));
								musicLoad(c, 0x2, RES_NONE);
							} else {
								if (c.g8(g_musicType) == 4) {
									musicLoad(c, 0x1, resource(5, 92671));
									musicLoad(c, 0x2, RES_NONE);
								}
							}
						} else {
							musicLoad(c, 0x1, resource(5, 92671));
							musicLoad(c, 0x2, RES_NONE);
						}
					} else {
						musicLoad(c, 0x1, resource(5, 384016));
						musicLoad(c, 0x2, RES_NONE);
					}
				} else {
					musicLoad(c, 0x1, resource(5, 1142402));
					musicLoad(c, 0x2, RES_NONE);
				}
				c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
			}
		}
	}
	objectInit(c, c.ds(g_objects + 4 * obj::SIZE), {0xC1, 0x125}, 0x0, 0x1, 0x3, 0x4, 0x0, 0x0);
	c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 4 * obj::SIZE)).w(0x1).w(0xFFFF)); // ObjectSetLoopAnim
	c.s8(g_objects + 4 * obj::SIZE + obj::LAYER, 255);
	if (c.g8(g_flags + flag::ROOM2A_JOSBAOL_PRESENT)) {
		placeAnim(c, {0xAE, 0x11F}, 0x9, resource(1, 1992326), 0x0);
	}
	if (c.g8(g_flags + flag::ROOM2A_JOSBAOL_ARRIVAL_PENDING)) {
		c.s8(g_flags + flag::ROOM2A_JOSBAOL_PRESENT, 1);
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x1A87), 0x12, 0x2, {0x52, 0x60, 0x112, 0xCF}, 0x1, {0xAE, 0xCE}, 0x66); // "Tempel"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x1A8E), 0x13, 0x2, {0x9D, 0xA0, 0xCD, 0xCD}, 0x1, {0xAE, 0xCE}, 0x66); // "Tempelportal"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x1A9B), 0x14, 0x2, {0x0, 0xD8, 0x46, 0x18F}, 0x1, {0xB, 0x189}, 0x55); // "Urwaldpfad"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TALK_TO, 0x0}}, codeStr(c, SEG, 0x1AA6), 0x15, 0x1, {0xAD, 0x11E, 0xD5, 0x185}, c.g8(g_flags + flag::ROOM2A_JOSBAOL_PRESENT), {0xEC, 0x189}, 0x66); // "Josbaol"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x1AAE), 0x16, 0x1, {0x11E, 0x32, 0x188, 0xD0}, 0x1, {0x155, 0x16E}, 0xFF88); // "Felswand"
	if (!c.g8(g_flags + flag::MET_JOSBAOL)) {
		c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1AB7)).p(c.ds(g_hotspotInfo + 0x3EB)).w(0x1E)); // SYS_StrStore "Einsiedler"
	}
	c.s16(g_depthBands, 0x3E7);
	c.s16(g_depthBands + 4, 0x184);
	c.s16(g_depthBands + 8, 0x0);
	c.s16(g_scaleBands + 0xE, 0x0);
	c.s16(g_scaleBands + 0xC, 0xD0);
	c.s16(g_scaleBands + 0xA, 0xD1);
	c.s16(g_scaleBands + 8, 0x168);
	c.s16(g_scaleBands + 6, 0x169);
	c.s16(g_scaleBands + 4, 0x188);
	c.s16(g_scaleBands + 2, 0x189);
	c.s16(g_scaleBands, 0x3E7);
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	c.s8(g_drawMode, 3);
	c.s8(g_shadeZonesOn, 0);
}

// procedure Room2BObjects   (16:1639), derived by tools/derive_setup.py
void Room2BObjects(Ctx &c) {
	constexpr int SEG = 16;
	if (c.argB(6)) {
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			if (c.g8(g_prevRoom) != room::R2A_TEMPLE_PORTAL) {
				objectInit(c, c.ds(g_hero), {0x26E, 0x183}, 0x1451F, 0x55, 0x4, 0x4, 0x1, 0x0);
				c.callFar(22, 0x737B, Args().w(0x244).w(0x183).w(0x55)); // SetHeroEntryWalk
				c.s8(g_firstRoom, 1);
			} else {
				objectInit(c, c.ds(g_hero), {0x26E, 0x183}, 0x1451F, 0x55, 0x4, 0x4, 0x1, 0x0);
				c.s8(g_firstRoom, 1);
				c.callFar(22, 0x737B, Args().w(0x244).w(0x183).w(0x55)); // SetHeroEntryWalk
			}
		}
		if (c.g8(g_firstRoom)) {
			if (c.g8(g_musicType) != 1) {
				if (c.g8(g_musicType) != 3) {
					if (c.g8(g_musicType) != 5) {
						if (c.g8(g_musicType) == 2) {
							musicLoad(c, 0x1, resource(5, 136957));
							musicLoad(c, 0x2, RES_NONE);
						} else {
							if (c.g8(g_musicType) == 4) {
								musicLoad(c, 0x1, resource(5, 136957));
								musicLoad(c, 0x2, RES_NONE);
							}
						}
					} else {
						musicLoad(c, 0x1, resource(5, 136957));
						musicLoad(c, 0x2, RES_NONE);
					}
				} else {
					musicLoad(c, 0x1, resource(5, 428341));
					musicLoad(c, 0x2, RES_NONE);
				}
			} else {
				musicLoad(c, 0x1, resource(5, 1027930));
				musicLoad(c, 0x2, RES_NONE);
			}
			c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
		} else {
			if (c.g8(g_justLoaded)) {
				if (c.g8(g_musicType) != 1) {
					if (c.g8(g_musicType) != 3) {
						if (c.g8(g_musicType) != 5) {
							if (c.g8(g_musicType) == 2) {
								musicLoad(c, 0x1, resource(5, 136957));
								musicLoad(c, 0x2, RES_NONE);
							} else {
								if (c.g8(g_musicType) == 4) {
									musicLoad(c, 0x1, resource(5, 136957));
									musicLoad(c, 0x2, RES_NONE);
								}
							}
						} else {
							musicLoad(c, 0x1, resource(5, 136957));
							musicLoad(c, 0x2, RES_NONE);
						}
					} else {
						musicLoad(c, 0x1, resource(5, 428341));
						musicLoad(c, 0x2, RES_NONE);
					}
				} else {
					musicLoad(c, 0x1, resource(5, 1027930));
					musicLoad(c, 0x2, RES_NONE);
				}
				c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
			}
		}
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x1607), 0x12, 0x1, {0x114, 0x49, 0x19F, 0xD7}, 0x1, {0x139, 0xDE}, 0xFF88); // "Drachenstatue"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x1607), 0x13, 0x1, {0x137, 0x32, 0x177, 0x49}, 0x1, {0x139, 0xDE}, 0xFF88); // "Drachenstatue"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x1615), 0x14, 0x1, {0x151, 0xD, 0x161, 0x22}, 0x1, {0x139, 0xDE}, 0xFF88); // "Horn"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x161A), 0x15, 0x1, {0x148, 0x24, 0x166, 0x2E}, 0x1, {0x139, 0xDE}, 0xFF88); // "Auge"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x161F), 0x16, 0x1, {0x23C, 0x67, 0x27F, 0x18F}, 0x1, {0x26E, 0x183}, 0x11); // "Ausgang"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x1627), 0x17, 0x1, {0x15C, 0x27, 0x166, 0x2E}, c.g8(g_flags + flag::ROOM2B_STATUE_GEM_SPOTTED), {0x139, 0xDE}, 0xFF88); // "Edelstein"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x1631), 0x18, 0x1, {0x142, 0x6B, 0x171, 0x77}, (c.g8(g_flags + flag::KNOWS_NAME_HALANTOOR) && !c.g8(g_flags + flag::HAS_MAGIC_MIRRORS)), {0x139, 0xDE}, 0xFF88); // "Spiegel"
	c.s16(g_depthBands + 4, 0x3E7);
	c.s16(g_depthBands + 8, 0x0);
	c.s16(g_scaleBands, 0x0);
	if (c.g8(g_flags + flag::ROOM2B_STATUE_GEM_PRESENT)) {
		placeAnim(c, {0x15B, 0x28}, 0x7, resource(1, 2327773), 0x17);
	}
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	c.s8(g_drawMode, 3);
	c.s8(g_shadeZonesOn, 0);
	if (c.g8(g_flags + flag::KNOWS_NAME_HALANTOOR)) {
		if (!c.g8(g_flags + flag::HAS_MAGIC_MIRRORS)) {
			placeAnim(c, {0x140, 0x6A}, 0x9, resource(1, 2820614), 0x0);
		}
	}
}

// procedure Room2CObjects   (16:0F06), derived by tools/derive_setup.py
void Room2CObjects(Ctx &c) {
	constexpr int SEG = 16;
	if (c.argB(6)) {
		spriteSetLoad(c, c.ds(g_objects + 4 * obj::SIZE), resource(1, 1936428), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 5 * obj::SIZE), resource(1, 1953334), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 6 * obj::SIZE), resource(1, 2116238), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 7 * obj::SIZE), resource(1, 2116894), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 8 * obj::SIZE), resource(1, 2142574), 0x0);
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			if (c.g8(g_prevRoom) != room::R2D_WOLKENHEIM_INN) {
				objectInit(c, c.ds(g_hero), {0x26E, 0x16A}, 0x1451F, 0x22, 0x4, 0x4, 0x0, 0x0);
				placeAnim(c, {0x1FD, 0x134}, 0x9, resource(1, 1919600), 0x0);
				seqSetup1(c, {0x147, 0xAC}, resource(9, 233840), 0x6, 0x0, 0x1, {0x1FD, 0x134}, 0x9, resource(1, 1923807), 0x0, 0x0, 0x0, 0x1);
				seqAfterStates(c, {0x4, 0x1}, {0x5, 0x1}, {0x2, 0x0});
			} else {
				objectInit(c, c.ds(g_hero), {0x15F, 0x8B}, 0x1451F, 0x55, 0x4, 0x4, 0x1, 0x0);
				placeAnim(c, {0x1FD, 0x134}, 0x9, resource(1, 1923807), 0x0);
			}
		}
		c.s8(g_firstRoom, 1);
		if (c.g8(g_musicType) != 1) {
			if (c.g8(g_musicType) != 3) {
				if (c.g8(g_musicType) != 5) {
					if (c.g8(g_musicType) == 2) {
						musicLoad(c, 0x1, resource(5, 268316));
						musicLoad(c, 0x2, resource(5, 148150));
					} else {
						if (c.g8(g_musicType) == 4) {
							musicLoad(c, 0x1, resource(5, 268316));
							musicLoad(c, 0x2, resource(5, 148150));
						}
					}
				} else {
					musicLoad(c, 0x1, resource(5, 268316));
					musicLoad(c, 0x2, resource(5, 148150));
				}
			} else {
				musicLoad(c, 0x1, resource(5, 554227));
				musicLoad(c, 0x2, resource(5, 437894));
			}
		} else {
			musicLoad(c, 0x1, resource(5, 1110758));
			musicLoad(c, 0x2, resource(5, 1004434));
		}
		c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
	}
	objectInit(c, c.ds(g_objects + 4 * obj::SIZE), {0x22E, 0x154}, 0x0, 0x1, 0x3, 0x4, 0x0, 0x0);
	objectInit(c, c.ds(g_objects + 5 * obj::SIZE), {0x1FD, 0x134}, 0x0, 0x1, 0x3, 0x4, 0x0, 0x0);
	objectInit(c, c.ds(g_objects + 6 * obj::SIZE), {0x166, 0x13B}, 0x0, 0x1, 0x3, 0x4, 0x0, 0x0);
	objectInit(c, c.ds(g_objects + 7 * obj::SIZE), {0x1C7, 0x136}, 0x0, 0x1, 0x3, 0x4, 0x0, 0x0);
	objectInit(c, c.ds(g_objects + 8 * obj::SIZE), {0x1A2, 0x137}, 0x0, 0x1, 0x3, 0x4, 0x0, 0x0);
	c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 6 * obj::SIZE)).w(0x1).w(0xFFFF)); // ObjectSetLoopAnim
	c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 7 * obj::SIZE)).w(0x1).w(0xFFFF)); // ObjectSetLoopAnim
	if (c.g8(g_flags + flag::MAOMI_RESCUED_FROM_GULDONOR)) {
		if (c.g8(g_flags + flag::ARRIVED_IN_SEKAMIDOOR_WITH_MAOMI)) {
			c.s8(g_objects + 8 * obj::SIZE + obj::LAYER, 255);
			c.s8(g_objects + 8 * obj::SIZE + obj::CHANGED, 0);
		} else {
			c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 8 * obj::SIZE)).w(0x1).w(0xFFFF)); // ObjectSetLoopAnim
			placeAnim(c, {0x19C, 0x133}, 0x9, resource(1, 2143313), 0x0);
		}
	} else {
		c.s8(g_objects + 8 * obj::SIZE + obj::LAYER, 255);
		c.s8(g_objects + 8 * obj::SIZE + obj::CHANGED, 0);
	}
	c.callFar(24, 0x4DFD, Args().w(0x1).w(0x96).w(0x1).w(0x2).w(0x2).w(0x3).w(0x3).w(0x3).w(0x4).w(0x5).w(0x6).w(0x7).w(0x8).w(0x8).w(0xA).w(0xB).w(0xC).w(0xC).w(0xC).w(0xD).w(0xE).w(0xE).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(c.ds(g_objects + 4 * obj::SIZE)).w(0x2)); // ObjectSetRandomSequence
	c.callFar(24, 0x4DFD, Args().w(0x2).w(0x96).w(0x1).w(0x2).w(0x3).w(0x4).w(0x5).w(0x5).w(0x5).w(0x5).w(0x5).w(0x5).w(0x5).w(0x5).w(0x5).w(0x5).w(0x5).w(0x5).w(0x4).w(0x3).w(0x2).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(c.ds(g_objects + 5 * obj::SIZE)).w(0x2)); // ObjectSetRandomSequence
	c.s16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W, 0x0);
	if (!c.g8(g_sequenceActive)) {
		placeAnim(c, {0x1FD, 0x134}, 0x9, resource(1, 1923807), 0x0);
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0EBE), 0x12, 0x1, {0x33, 0x15C, 0x110, 0x188}, 0x1, {0x167, 0x16F}, 0x55); // "Landeplatz"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0EC9), 0x13, 0x1, {0x1C5, 0x122, 0x22E, 0x15D}, 0x1, {0x1FB, 0x161}, 0x77); // "Stallungen"
	if (c.g8(g_flags + flag::GINBART_STABLE_FEE_SETTLED)) {
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0ED4), 0x14, 0x2, {0x170, 0x49, 0x1B6, 0x8B}, 0x1, {0x173, 0x8B}, 0x11); // "Wirtshaus"
	} else {
		if (c.g8(g_flags + flag::SUSI_IN_GINBART_STABLE)) {
			defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0ED4), 0x14, 0x2, {0x170, 0x49, 0x1B6, 0x8B}, 0x1, {0x173, 0x8B}, 0x11); // "Wirtshaus"
		} else {
			defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0ED4), 0x14, 0x2, {0x170, 0x49, 0x1B6, 0x8B}, 0x1, {0x18E, 0x158}, 0x66); // "Wirtshaus"
		}
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::CLIMB_ONTO, 0x0}}, codeStr(c, SEG, 0x0EDE), 0x15, 0x1, {0x200, 0x134, 0x240, 0x164}, 0x1, {0x1EC, 0x16A}, 0x11); // "Susi"
	defineHotspot(c, {}, codeStr(c, SEG, 0x0EE3), 0x16, 0x1, {0x161, 0x10A, 0x180, 0x12D}, 0x1, {0x18E, 0x158}, 0x66); // "Pfad"
	defineHotspot(c, {}, codeStr(c, SEG, 0x0EE3), 0x17, 0x1, {0x176, 0x12D, 0x192, 0x15A}, 0x1, {0x18E, 0x158}, 0x66); // "Pfad"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TALK_TO, 0x0}}, codeStr(c, SEG, 0x0EE8), 0x18, 0x1, {0x1C0, 0x136, 0x1D6, 0x160}, 0x1, {0x1AD, 0x166}, 0xFF88); // "Stallmeister"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TALK_TO, 0x0}}, codeStr(c, SEG, 0x0EF5), 0x19, 0x1, {0x163, 0x13A, 0x17F, 0x15C}, 0x1, {0x188, 0x158}, 0x55); // "Graubart"
	defineHotspot(c, {{verb::TALK_TO, 0x0}}, codeStr(c, SEG, 0x0EFE), 0x1A, 0x1, {0x19B, 0x132, 0x1AC, 0x15B}, (c.g8(g_flags + flag::MAOMI_RESCUED_FROM_GULDONOR) && !c.g8(g_flags + flag::ARRIVED_IN_SEKAMIDOOR_WITH_MAOMI)), {0x1B0, 0x164}, 0x66); // "Maomi"
	defineHotspot(c, {}, codeStr(c, SEG, 0x0F04), 0x1B, 0x2, {0x146, 0x2F, 0x176, 0xFD}, 0x1, {0x0, 0x0}, 0x66); // " "
	c.s16(g_depthBands, 0x3E7);
	c.s16(g_depthBands + 4, 0xEF);
	c.s16(g_depthBands + 8, 0x0);
	c.s16(g_scaleBands + 0xE, 0x6E);
	c.s16(g_scaleBands + 0xC, 0x156);
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	c.s8(g_drawMode, 3);
	c.s8(g_shadeZonesOn, 0);
}

// procedure Room2DObjects   (15:20FD), derived by tools/derive_setup.py
void Room2DObjects(Ctx &c) {
	constexpr int SEG = 15;
	if (c.argB(6)) {
		spriteSetLoad(c, c.ds(g_objects + 4 * obj::SIZE), resource(1, 1956822), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 5 * obj::SIZE), resource(1, 1957571), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 6 * obj::SIZE), resource(1, 1979838), 0x0);
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			if (c.g8(g_prevRoom) == room::R2E_INN_BACK_ROOM) {
				if (c.g8(g_flags + flag::ROOM2D_MAOMI_ESCAPE_PENDING)) {
					placeAnim(c, {0x109, 0x80}, 0x5, resource(1, 2215693), 0x0);
					objectInit(c, c.ds(g_hero), {0x108, 0x119}, 0x1451F, 0x44, 0x4, 0x4, 0x0, 0x0);
					seqSetup1(c, {0xC4, 0x57}, resource(9, 3093217), 0x3, 0x0, 0x1, {0x109, 0x80}, 0x5, resource(1, 2215693), 0x0, 0x0, 0x0, 0x1);
					c.s8(g_flags + flag::ROOM2D_BACKDOOR_OPEN, 1);
				} else {
					placeAnim(c, {0x109, 0x80}, 0x5, resource(1, 2215693), 0x0);
					objectInit(c, c.ds(g_hero), {0x118, 0x119}, 0x1451F, 0x11, 0x4, 0x4, 0x0, 0x0);
					seqSetup1(c, {0xC4, 0x57}, resource(9, 3204575), 0x3, 0x0, 0x1, {0x109, 0x80}, 0x5, resource(1, 2199719), 0x0, 0x0, 0x0, 0x1);
					c.s8(g_flags + flag::ROOM2D_BACKDOOR_OPEN, 0);
				}
			} else {
				if (c.g8(g_prevRoom) != room::R2C_BERG_WOLKENHEIM) {
					objectInit(c, c.ds(g_hero), {0x15F, 0x11B}, 0x1451F, 0x33, 0x2, 0x4, 0x1, 0x0);
				} else {
					objectInit(c, c.ds(g_hero), {0x48, 0xD9}, 0x1451F, 0x55, 0x4, 0x4, 0x1, 0x0);
					c.callFar(22, 0x737B, Args().w(0x118).w(0x119).w(0x33)); // SetHeroEntryWalk
				}
			}
		}
		c.s8(g_firstRoom, 1);
		if (c.g8(g_musicType) != 1) {
			if (c.g8(g_musicType) != 3) {
				if (c.g8(g_musicType) != 5) {
					if (c.g8(g_musicType) == 2) {
						musicLoad(c, 0x1, resource(5, 74475));
						musicLoad(c, 0x2, RES_NONE);
					} else {
						if (c.g8(g_musicType) == 4) {
							musicLoad(c, 0x1, resource(5, 74475));
							musicLoad(c, 0x2, RES_NONE);
						}
					}
				} else {
					musicLoad(c, 0x1, resource(5, 74475));
					musicLoad(c, 0x2, RES_NONE);
				}
			} else {
				musicLoad(c, 0x1, resource(5, 366715));
				musicLoad(c, 0x2, RES_NONE);
			}
		} else {
			musicLoad(c, 0x1, resource(5, 980628));
			musicLoad(c, 0x2, RES_NONE);
		}
		c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
	}
	objectInit(c, c.ds(g_objects + 4 * obj::SIZE), {0xE5, 0x144}, 0x0, 0x1, 0x1, 0x4, 0x1, 0x0);
	objectInit(c, c.ds(g_objects + 5 * obj::SIZE), {0x69, 0x142}, 0x0, 0x1, 0x1, 0x4, 0x1, 0x0);
	objectInit(c, c.ds(g_objects + 6 * obj::SIZE), {0x74, 0xC8}, 0x0, 0x1, 0x1, 0x4, 0x1, 0x0);
	if (!c.g8(g_sequenceActive)) {
		if (c.g8(g_flags + flag::ROOM2D_BACKDOOR_OPEN)) {
			placeAnim(c, {0x109, 0x80}, 0x6, resource(1, 2215693), 0x0);
		}
	}
	c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 5 * obj::SIZE)).w(0x10).w(0x3)); // ObjectSetLoopAnim
	c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 6 * obj::SIZE)).w(0x1).w(0xFFFF)); // ObjectSetLoopAnim
	c.callFar(24, 0x4DFD, Args().w(0x1).w(0x226).w(0x1).w(0x1).w(0x2).w(0x2).w(0x3).w(0x3).w(0x3).w(0x4).w(0x4).w(0x4).w(0x4).w(0x5).w(0x5).w(0x5).w(0x5).w(0x5).w(0x5).w(0x5).w(0x5).w(0x6).w(0x6).w(0x6).w(0x6).w(0x6).w(0x6).w(0x6).w(0x6).w(0x6).w(0x6).w(0x6).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(c.ds(g_objects + 4 * obj::SIZE)).w(0x2)); // ObjectSetRandomSequence
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x20E0), 0x12, 0x2, {0x0, 0x33, 0x9D, 0xE4}, 0x1, {0x48, 0xD9}, 0x55); // "Ausgang"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::OPEN, 0x0}}, codeStr(c, SEG, 0x20E8), 0x13, 0x1, {0x10D, 0x85, 0x149, 0x107}, 0x1, {0x118, 0x119}, 0x11); // "Hintertür"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TALK_TO, 0x1}}, codeStr(c, SEG, 0x20F2), 0x14, 0x1, {0x53, 0x12C, 0x108, 0x187}, 0x1, {0xAD, 0x156}, 0x44); // "Leute"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TALK_TO, 0x0}}, codeStr(c, SEG, 0x20F8), 0x15, 0x1, {0x5C, 0xBC, 0x8B, 0x100}, 0x1, {0xBA, 0x14F}, 0x66); // "Wirt"
	c.s16(g_depthBands, 0x3E7);
	c.s16(g_depthBands + 4, 0x11B);
	c.s16(g_depthBands + 8, 0x0);
	c.s16(g_scaleBands + 4, 0x96);
	c.s16(g_scaleBands + 2, 0x97);
	c.s16(g_scaleBands, 0x118);
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	c.s8(g_drawMode, 3);
	c.s8(g_shadeZonesOn, 0);
}

// procedure Room2EObjects   (15:1E68), derived by tools/derive_setup.py
void Room2EObjects(Ctx &c) {
	constexpr int SEG = 15;
	if (c.argB(6)) {
		spriteSetLoad(c, c.ds(g_objects + 4 * obj::SIZE), resource(1, 2053574), 0x0);
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			if (c.g8(g_prevRoom) != room::R2D_WOLKENHEIM_INN) {
				objectInit(c, c.ds(g_hero), {0x22F, 0x11F}, 0x1451F, 0x55, 0x2, 0x4, 0x1, 0x0);
			} else {
				objectInit(c, c.ds(g_hero), {0x22F, 0x11F}, 0x1451F, 0x55, 0x4, 0x4, 0x1, 0x0);
				c.callFar(22, 0x737B, Args().w(0x214).w(0x11F).w(0x55)); // SetHeroEntryWalk
			}
		}
		c.s8(g_firstRoom, 1);
		if (c.g8(g_musicType) != 1) {
			if (c.g8(g_musicType) != 3) {
				if (c.g8(g_musicType) != 5) {
					if (c.g8(g_musicType) == 2) {
						musicLoad(c, 0x1, resource(5, 268316));
						musicLoad(c, 0x2, resource(5, 148150));
					} else {
						if (c.g8(g_musicType) == 4) {
							musicLoad(c, 0x1, resource(5, 268316));
							musicLoad(c, 0x2, resource(5, 148150));
						}
					}
				} else {
					musicLoad(c, 0x1, resource(5, 268316));
					musicLoad(c, 0x2, resource(5, 148150));
				}
			} else {
				musicLoad(c, 0x1, resource(5, 554227));
				musicLoad(c, 0x2, resource(5, 437894));
			}
		} else {
			musicLoad(c, 0x1, resource(5, 1110758));
			musicLoad(c, 0x2, resource(5, 1004434));
		}
		c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
	}
	c.s16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W, 0x0);
	if (!c.g8(g_flags + flag::ROOM2E_MAOMI_REUNION_DONE)) {
		c.callFar(22, 0x737B, Args().w(0x108).w(0x122).w(0x55)); // SetHeroEntryWalk
		startDialog(c, dlg::MAOMI_BACK_ROOM_REUNION, 0x2, 0x1, 0x0, 0x0, 0x0, 0x0);
	}
	c.s8(g_flags + flag::ROOM2E_MAOMI_REUNION_DONE, 1);
	objectInit(c, c.ds(g_objects + 4 * obj::SIZE), {0xB0, 0xAC}, 0x0, 0x1, 0x3, 0x4, 0x1, 0x0);
	if (c.g8(g_flags + flag::MAOMI_IN_BACKROOM)) {
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 4 * obj::SIZE)).w(0x1).w(0xFFFF)); // ObjectSetLoopAnim
	} else {
		c.s8(g_objects + 4 * obj::SIZE + obj::LAYER, 255);
		placeAnim(c, {0x9E, 0x9F}, 0x3, resource(1, 2223680), 0x0);
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TALK_TO, 0x0}}, codeStr(c, SEG, 0x1E51), 0x12, 0x1, {0x9D, 0x9F, 0xBE, 0x10A}, c.g8(g_flags + flag::MAOMI_IN_BACKROOM), {0x108, 0x122}, 0x55); // "Maomi"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x1E57), 0x13, 0x1, {0x146, 0x63, 0x1A9, 0xED}, 0x1, {0x150, 0x114}, 0x77); // "Hinterzimmer"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x1E64), 0x14, 0x1, {0x230, 0x79, 0x266, 0x141}, 0x1, {0x276, 0x11F}, 0x11); // "Tür"
	c.s16(g_depthBands + 4, 0x3E7);
	c.s16(g_depthBands + 8, 0x0);
	c.s16(g_scaleBands, 0x0);
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	c.s8(g_drawMode, 3);
	c.s8(g_shadeZonesOn, 0);
}

// procedure Room2FObjects   (15:2596), derived by tools/derive_setup.py
void Room2FObjects(Ctx &c) {
	constexpr int SEG = 15;
	if (c.argB(6)) {
		spriteSetLoad(c, c.ds(g_objects + 4 * obj::SIZE), resource(1, 1973210), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 5 * obj::SIZE), resource(1, 1975976), 0x0);
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			if (c.g8(g_prevRoom) == room::R19_MARKET_SQUARE) {
				objectInit(c, c.ds(g_hero), {0x27F, 0xDD}, 0x1451F, 0x55, 0x4, 0x4, 0x1, 0x0);
				c.callFar(22, 0x737B, Args().w(0x262).w(0xDD).w(0x55)); // SetHeroEntryWalk
				if (c.g8(g_flags + flag::STINK_MUSHROOM_PRANK_PENDING)) {
					c.s8(g_flags + flag::STINK_MUSHROOM_PRANK_PENDING, 0);
					c.s8(g_flags + flag::ROOM2F_REBEL_TALK_SEQ_PLAYED, 1);
					seqSetup1(c, {0x1A1, 0x4C}, resource(9, 4349364), 0x6, 0x0, 0x1, {0x1E4, 0x93}, 0x9, resource(1, 2400195), 0x0, 0x0, 0x0, 0x1);
					c.callFar(22, 0x737B, Args().w(0x237).w(0xE1).w(0x55)); // SetHeroEntryWalk
					startDialog(c, dlg::REBELS_AFTER_PRANK, 0x14, 0x1, 0x0, 0x0, 0x0, 0x0);
				}
			} else {
				objectInit(c, c.ds(g_hero), {0x262, 0xDD}, 0x1451F, 0x55, 0x4, 0x4, 0x1, 0x0);
			}
		}
		objectInit(c, c.ds(g_objects + 4 * obj::SIZE), {0x1C2, 0x64}, 0x0, 0x1, 0x9, 0x4, 0x1, 0x1);
		objectInit(c, c.ds(g_objects + 5 * obj::SIZE), {0x140, 0x73}, 0x0, 0x1, 0x9, 0x4, 0x1, 0x1);
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 4 * obj::SIZE)).w(0x1).w(0xFFFF)); // ObjectSetLoopAnim
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 5 * obj::SIZE)).w(0x1).w(0xFFFF)); // ObjectSetLoopAnim
		if (!c.g8(g_flags + flag::REBELS_AT_TAVERN_TABLE)) {
			c.s8(g_flags + flag::ROOM2F_REBELS_GONE_THIS_VISIT, 1);
		}
		c.s8(g_firstRoom, 1);
		if (c.g8(g_musicType) != 1) {
			if (c.g8(g_musicType) != 3) {
				if (c.g8(g_musicType) != 5) {
					if (c.g8(g_musicType) == 2) {
						musicLoad(c, 0x1, resource(5, 74475));
						musicLoad(c, 0x2, resource(5, 227148));
					} else {
						if (c.g8(g_musicType) == 4) {
							musicLoad(c, 0x1, resource(5, 74475));
							musicLoad(c, 0x2, resource(5, 227148));
						}
					}
				} else {
					musicLoad(c, 0x1, resource(5, 74475));
					musicLoad(c, 0x2, resource(5, 227148));
				}
			} else {
				musicLoad(c, 0x1, resource(5, 366715));
				musicLoad(c, 0x2, resource(5, 513077));
			}
		} else {
			musicLoad(c, 0x1, resource(5, 980628));
			musicLoad(c, 0x2, resource(5, 895732));
		}
		c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TALK_TO, 0x0}}, codeStr(c, SEG, 0x2585), 0x12, 0x1, {0x12E, 0x5F, 0x1EE, 0xAC}, c.g8(g_flags + flag::REBELS_AT_TAVERN_TABLE), {0x237, 0xE1}, 0x55); // "Männer"
	defineHotspot(c, {}, codeStr(c, SEG, 0x258C), 0x13, 0x1, {0x267, 0x9E, 0x27F, 0xFF}, 0x1, {0x27F, 0xDD}, 0x11); // "Ausgang"
	defineHotspot(c, {}, codeStr(c, SEG, 0x2594), 0x14, 0x2, {0x0, 0x0, 0x27F, 0x18F}, 0x0, {0x237, 0xE1}, 0xFF88); // " "
	c.s16(g_depthBands + 4, 0x3E7);
	c.s16(g_depthBands + 8, 0x0);
	c.s16(g_scaleBands, 0x0);
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	c.s8(g_drawMode, 0);
	if (c.g8(g_flags + flag::ROOM2F_REBELS_GONE_THIS_VISIT)) {
		c.s8(g_objects + 4 * obj::SIZE + obj::LAYER, 255);
		c.s8(g_objects + 5 * obj::SIZE + obj::LAYER, 255);
		placeAnim(c, {0x12B, 0x5C}, 0x9, resource(1, 2412369), 0x12);
	}
	if (!c.g8(g_flags + flag::ROOM2F_REBEL_TALK_SEQ_PLAYED)) {
		if (c.g8(g_flags + flag::ROOM2F_REBELS_GONE_THIS_VISIT)) {
			placeAnim(c, {0x1E4, 0x5D}, 0x9, resource(1, 2905990), 0x0);
		} else {
			placeAnim(c, {0x1E4, 0x5D}, 0x9, resource(1, 2894446), 0x0);
		}
	}
}

// procedure Room30Objects   (16:080F), derived by tools/derive_setup.py
void Room30Objects(Ctx &c) {
	constexpr int SEG = 16;
	if (c.argB(6)) {
		spriteSetLoad(c, c.ds(g_objects + 4 * obj::SIZE), resource(1, 1840874), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 5 * obj::SIZE), resource(1, 1813266), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 6 * obj::SIZE), resource(1, 1887105), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 7 * obj::SIZE), resource(1, 1911757), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 8 * obj::SIZE), resource(1, 1910361), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 9 * obj::SIZE), resource(1, 1816781), 0x0);
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			if (c.g8(g_prevRoom) != room::R31_SOUTH_SEA_HARBOUR) {
				objectInit(c, c.ds(g_hero), {0x48, 0x112}, 0x1451F, 0x44, 0x4, 0x4, 0x0, 0x0);
				seqSetup1(c, {0x2D, 0xC0}, resource(6, 9884859), 0x6, 0x0, 0x1, {0x63, 0xDB}, 0x9, resource(1, 1836343), 0x0, 0x0, 0x0, 0x1);
				seqAfterStates(c, {0x7, 0x1}, {0x8, 0x1}, {0x2, 0x0});
				placeAnim(c, {0x63, 0xDB}, 0x9, resource(1, 1831812), 0x0);
				c.s8(g_flags + flag::ROOM30_LANDED_BY_DRAGON_SEQ, 1);
				c.s8(g_flags + flag::ROOM30_ARRIVED_BY_DRAGON, 1);
			} else {
				objectInit(c, c.ds(g_hero), {0x28, 0x148}, 0x1451F, 0x11, 0x4, 0x4, 0x1, 0x0);
			}
		}
		objectInit(c, c.ds(g_objects + 4 * obj::SIZE), {0x1C2, 0xF8}, 0x0, 0x1, 0x3, 0x4, 0x1, 0x0);
		objectInit(c, c.ds(g_objects + 5 * obj::SIZE), {0x1B2, 0x146}, 0x0, 0x1, 0x3, 0x4, 0x1, 0x0);
		objectInit(c, c.ds(g_objects + 6 * obj::SIZE), {0x1C3, 0xA1}, 0x0, 0x1, 0x9, 0x4, 0x1, 0x1);
		objectInit(c, c.ds(g_objects + 7 * obj::SIZE), {0x64, 0xFC}, 0x0, 0x1, 0x9, 0x4, 0x0, 0x1);
		objectInit(c, c.ds(g_objects + 8 * obj::SIZE), {0xAA, 0xDC}, 0x0, 0x1, 0x9, 0x4, 0x0, 0x1);
		objectInit(c, c.ds(g_objects + 9 * obj::SIZE), {0x16D, 0xF4}, 0x0, 0x1, 0x9, 0x4, 0x1, 0x1);
		c.callFar(24, 0x4DFD, Args().w(0x1).w(0x96).w(0x1).w(0x2).w(0x3).w(0x3).w(0x3).w(0x3).w(0x3).w(0x3).w(0x3).w(0x4).w(0x5).w(0x6).w(0x6).w(0x6).w(0x7).w(0x8).w(0x9).w(0x9).w(0x9).w(0x9).w(0x9).w(0x9).w(0x9).w(0x9).w(0x9).w(0xA).w(0xB).w(0xC).w(0xD).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(c.ds(g_objects + 4 * obj::SIZE)).w(0x2)); // ObjectSetRandomSequence
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 5 * obj::SIZE)).w(0x1).w(0xFFFF)); // ObjectSetLoopAnim
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 6 * obj::SIZE)).w(0x8).w(0x2)); // ObjectSetLoopAnim
		c.callFar(24, 0x4DFD, Args().w(0x2).w(0x96).w(0x1).w(0x1).w(0x2).w(0x2).w(0x2).w(0x3).w(0x4).w(0x5).w(0x6).w(0x7).w(0x8).w(0x9).w(0xA).w(0xB).w(0xB).w(0xB).w(0xC).w(0xD).w(0xD).w(0x9).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(c.ds(g_objects + 7 * obj::SIZE)).w(0x2)); // ObjectSetRandomSequence
		c.callFar(24, 0x4DFD, Args().w(0x3).w(0x96).w(0x1).w(0x2).w(0x3).w(0x4).w(0x4).w(0x4).w(0x4).w(0x4).w(0x4).w(0x4).w(0x4).w(0x4).w(0x4).w(0x4).w(0x3).w(0x2).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(c.ds(g_objects + 8 * obj::SIZE)).w(0x2)); // ObjectSetRandomSequence
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 9 * obj::SIZE)).w(0x1).w(0xFFFF)); // ObjectSetLoopAnim
		if (c.g8(g_prevRoom) != room::R31_SOUTH_SEA_HARBOUR) {
			c.s8(g_firstRoom, 1);
		}
		if (c.g8(g_firstRoom)) {
			if (c.g8(g_musicType) != 1) {
				if (c.g8(g_musicType) != 3) {
					if (c.g8(g_musicType) != 5) {
						if (c.g8(g_musicType) == 2) {
							musicLoad(c, 0x1, resource(5, 39410));
							musicLoad(c, 0x2, resource(5, 290861));
						} else {
							if (c.g8(g_musicType) == 4) {
								musicLoad(c, 0x1, resource(5, 39410));
								musicLoad(c, 0x2, resource(5, 290861));
							}
						}
					} else {
						musicLoad(c, 0x1, resource(5, 39410));
						musicLoad(c, 0x2, resource(5, 290861));
					}
				} else {
					musicLoad(c, 0x1, resource(5, 331763));
					musicLoad(c, 0x2, resource(5, 576824));
				}
			} else {
				musicLoad(c, 0x1, resource(5, 935894));
				musicLoad(c, 0x2, resource(5, 1162684));
			}
			c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
		} else {
			if (c.g8(g_justLoaded)) {
				if (c.g8(g_musicType) != 1) {
					if (c.g8(g_musicType) != 3) {
						if (c.g8(g_musicType) != 5) {
							if (c.g8(g_musicType) == 2) {
								musicLoad(c, 0x1, resource(5, 39410));
								musicLoad(c, 0x2, resource(5, 290861));
							} else {
								if (c.g8(g_musicType) == 4) {
									musicLoad(c, 0x1, resource(5, 39410));
									musicLoad(c, 0x2, resource(5, 290861));
								}
							}
						} else {
							musicLoad(c, 0x1, resource(5, 39410));
							musicLoad(c, 0x2, resource(5, 290861));
						}
					} else {
						musicLoad(c, 0x1, resource(5, 331763));
						musicLoad(c, 0x2, resource(5, 576824));
					}
				} else {
					musicLoad(c, 0x1, resource(5, 935894));
					musicLoad(c, 0x2, resource(5, 1162684));
				}
				c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
			}
		}
	}
	defineHotspot(c, {}, codeStr(c, SEG, 0x07CC), 0x12, 0x1, {0x0, 0x102, 0x44, 0x18F}, 0x1, {0x1, 0x148}, 0x55); // "Südmeerfleck"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x07D9), 0x13, 0x1, {0x0, 0x37, 0x120, 0xC5}, 0x1, {0x63, 0x11E}, 0x77); // "Felspfeiler"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x07E5), 0x14, 0x1, {0x1F8, 0x7E, 0x27F, 0x15A}, 0x1, {0x19A, 0x15D}, 0x11); // "Mullooh-Verleih"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x07F5), 0x15, 0x1, {0x7E, 0xC2, 0x131, 0xFB}, 0x1, {0xC9, 0x111}, 0x77); // "Baracke"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::CLIMB_ONTO, 0x0}}, codeStr(c, SEG, 0x07FD), 0x16, 0x1, {0x79, 0xDC, 0xB8, 0x10D}, 0x1, {0xC9, 0x111}, 0x55); // "Susi"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TALK_TO, 0x0}}, codeStr(c, SEG, 0x0802), 0x17, 0x1, {0x164, 0xF5, 0x178, 0x10D}, 0x1, {0x15F, 0x111}, 0xFF88); // "Remgur"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TALK_TO, 0x0}}, codeStr(c, SEG, 0x0809), 0x18, 0x1, {0x1C0, 0xF7, 0x1E9, 0x17A}, 0x1, {0x183, 0x17F}, 0x11); // "Alina"
	c.s16(g_depthBands, 0x3E7);
	c.s16(g_depthBands + 4, 0x16B);
	c.s16(g_depthBands + 8, 0x12B);
	c.s16(g_depthBands + 0xC, 0x0);
	c.s16(g_scaleBands + 0xE, 0x0);
	c.s16(g_scaleBands + 0xC, 0x110);
	c.s16(g_scaleBands + 0xA, 0x114);
	c.s16(g_scaleBands + 8, 0x12C);
	c.s16(g_scaleBands + 6, 0x12D);
	c.s16(g_scaleBands + 4, 0x151);
	c.s16(g_scaleBands + 2, 0x152);
	c.s16(g_scaleBands, 0x17E);
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	c.s8(g_drawMode, 3);
	c.callFar(22, 0x73B7, Args().p(c.ds(g_shadow)).w(0x32)); // BuildShadeTable
	c.s8(g_flags + flag::ROOM30_VISITED, 1);
}

// procedure Room31Objects   (16:0493), derived by tools/derive_setup.py
void Room31Objects(Ctx &c) {
	constexpr int SEG = 16;
	if (c.argB(6)) {
		spriteSetLoad(c, c.ds(g_objects + 4 * obj::SIZE), resource(1, 408411), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 5 * obj::SIZE), resource(1, 1980069), 0x0);
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			if (c.g8(g_prevRoom) != room::R30_MULLOOH_RENTAL) {
				objectInit(c, c.ds(g_hero), {0xBA, 0x17D}, 0x1451F, 0x11, 0x4, 0x4, 0x1, 0x0);
			} else {
				objectInit(c, c.ds(g_hero), {0xBA, 0x17D}, 0x1451F, 0x11, 0x4, 0x4, 0x1, 0x0);
				c.callFar(22, 0x737B, Args().w(0x188).w(0x17D).w(0x11)); // SetHeroEntryWalk
			}
		}
		objectInit(c, c.ds(g_objects + 4 * obj::SIZE), {0x58, 0xC8}, 0x0, 0x1, 0x9, 0x4, 0x1, 0x1);
		objectInit(c, c.ds(g_objects + 5 * obj::SIZE), {0x204, 0xE4}, 0x0, 0x1, 0x9, 0x4, 0x1, 0x1);
		c.callFar(24, 0x4C9F, Args().p(c.ds(g_objects + 4 * obj::SIZE)).w(0x5).w(0x5).w(0x96)); // ObjectSetRandomAnim
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 5 * obj::SIZE)).w(0x1).w(0xFFFF)); // ObjectSetLoopAnim
		if (c.g8(g_prevRoom) != room::R30_MULLOOH_RENTAL) {
			c.s8(g_firstRoom, 1);
		}
		if (c.g8(g_firstRoom)) {
			if (c.g8(g_musicType) != 1) {
				if (c.g8(g_musicType) != 3) {
					if (c.g8(g_musicType) != 5) {
						if (c.g8(g_musicType) == 2) {
							musicLoad(c, 0x1, resource(5, 39410));
							musicLoad(c, 0x2, resource(5, 290861));
						} else {
							if (c.g8(g_musicType) == 4) {
								musicLoad(c, 0x1, resource(5, 39410));
								musicLoad(c, 0x2, resource(5, 290861));
							}
						}
					} else {
						musicLoad(c, 0x1, resource(5, 39410));
						musicLoad(c, 0x2, resource(5, 290861));
					}
				} else {
					musicLoad(c, 0x1, resource(5, 331763));
					musicLoad(c, 0x2, resource(5, 576824));
				}
			} else {
				musicLoad(c, 0x1, resource(5, 935894));
				musicLoad(c, 0x2, resource(5, 1162684));
			}
			c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
		} else {
			if (c.g8(g_justLoaded)) {
				if (c.g8(g_musicType) != 1) {
					if (c.g8(g_musicType) != 3) {
						if (c.g8(g_musicType) != 5) {
							if (c.g8(g_musicType) == 2) {
								musicLoad(c, 0x1, resource(5, 39410));
								musicLoad(c, 0x2, resource(5, 290861));
							} else {
								if (c.g8(g_musicType) == 4) {
									musicLoad(c, 0x1, resource(5, 39410));
									musicLoad(c, 0x2, resource(5, 290861));
								}
							}
						} else {
							musicLoad(c, 0x1, resource(5, 39410));
							musicLoad(c, 0x2, resource(5, 290861));
						}
					} else {
						musicLoad(c, 0x1, resource(5, 331763));
						musicLoad(c, 0x2, resource(5, 576824));
					}
				} else {
					musicLoad(c, 0x1, resource(5, 935894));
					musicLoad(c, 0x2, resource(5, 1162684));
				}
				c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
			}
		}
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TALK_TO, 0x0}}, codeStr(c, SEG, 0x0461), 0x12, 0x1, {0x201, 0xDD, 0x228, 0x10C}, 0x1, {0x26C, 0x10F}, 0x66); // "Mann"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0466), 0x13, 0x1, {0xF8, 0x10C, 0x1DB, 0x170}, 0x1, {0x1D5, 0x17D}, 0x66); // "Südmeerfleck"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0473), 0x14, 0x1, {0x0, 0x73, 0xC7, 0x164}, 0x1, {0x68, 0x17F}, 0x77); // "Warenstand"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TALK_TO, 0x0}}, codeStr(c, SEG, 0x047E), 0x15, 0x1, {0x46, 0xBE, 0x6E, 0x109}, 0x1, {0x68, 0x17F}, 0x77); // "Majulie"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0486), 0x16, 0x1, {0x132, 0x126, 0x176, 0x143}, 0x1, {0x1D5, 0x17D}, 0x66); // "Hafen"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x048C), 0x17, 0x2, {0x0, 0x37, 0x2C, 0x157}, 0x1, {0xBA, 0x17D}, 0x55); // "Straße"
	c.s16(g_depthBands, 0x3E7);
	c.s16(g_depthBands + 4, 0x17E);
	c.s16(g_depthBands + 8, 0x0);
	c.s16(g_scaleBands + 6, 0xC8);
	c.s16(g_scaleBands + 4, 0x10E);
	c.s16(g_scaleBands + 2, 0x110);
	c.s16(g_scaleBands, 0x17E);
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	c.s8(g_drawMode, 0);
	if (c.g8(g_flags + flag::HAENDLERIN_GAVE_BOWL)) {
		placeAnim(c, {0x98, 0xC1}, 0x9, resource(1, 1515888), 0x0);
	}
}

// procedure Room32Objects   (16:0027), derived by tools/derive_setup.py
void Room32Objects(Ctx &c) {
	constexpr int SEG = 16;
	if (c.argB(6)) {
		spriteSetLoad(c, c.ds(g_objects + 4 * obj::SIZE), resource(1, 1559652), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 5 * obj::SIZE), resource(1, 1563921), 0x0);
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			if (c.g8(g_prevRoom) != room::R30_MULLOOH_RENTAL) {
				if (c.g8(g_flags + flag::ROOM32_ARRIVED_BY_MULLOOH)) {
					objectInit(c, c.ds(g_hero), {0x135, 0x141}, 0x1451F, 0x22, 0x2, 0x4, 0x0, 0x0);
					seqSetup1(c, {0x5E, 0xB4}, resource(9, 2753022), 0x6, 0x0, 0x1, {0x91, 0xE0}, 0x9, resource(1, 2355074), 0x0, 0x0, 0x0, 0x1);
					seqAfterStates(c, {0x4, 0x1}, {0x5, 0x3}, {0x2, 0x0});
					placeAnim(c, {0x91, 0xE0}, 0x9, resource(1, 2346020), 0x0);
				} else {
					objectInit(c, c.ds(g_hero), {0x211, 0xD4}, 0x1451F, 0x44, 0x4, 0x4, 0x0, 0x0);
					seqSetup1(c, {0x11C, 0x59}, resource(9, 2680023), 0x6, 0x0, 0x1, {0x200, 0x9E}, 0x9, resource(1, 1906154), 0x0, 0x0, 0x0, 0x1);
					placeAnim(c, {0x200, 0x9E}, 0x9, resource(1, 1901947), 0x0);
				}
			} else {
				objectInit(c, c.ds(g_hero), {0x258, 0x154}, 0x1451F, 0x55, 0x2, 0x4, 0x1, 0x0);
			}
		}
		objectInit(c, c.ds(g_objects + 4 * obj::SIZE), {0xE8, 0x105}, 0x0, 0x1, 0x9, 0x4, 0x1, 0x1);
		objectInit(c, c.ds(g_objects + 5 * obj::SIZE), {0x90, 0x10D}, 0x0, 0x1, 0x9, 0x4, 0x1, 0x1);
		c.callFar(24, 0x4C9F, Args().p(c.ds(g_objects + 4 * obj::SIZE)).w(0x5).w(0x6).w(0x15E)); // ObjectSetRandomAnim
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 5 * obj::SIZE)).w(0x5).w(0x3)); // ObjectSetLoopAnim
		if (c.g8(g_prevRoom) != room::R33_DESERT_TEMPLE) {
			c.s8(g_firstRoom, 1);
		}
		if (c.g8(g_firstRoom)) {
			if (c.g8(g_musicType) != 1) {
				if (c.g8(g_musicType) != 1) {
					if (c.g8(g_musicType) != 3) {
						if (c.g8(g_musicType) != 5) {
							if (c.g8(g_musicType) == 2) {
								musicLoad(c, 0x1, resource(5, 227148));
								musicLoad(c, 0x2, resource(5, 74475));
							} else {
								if (c.g8(g_musicType) == 4) {
									musicLoad(c, 0x1, resource(5, 227148));
									musicLoad(c, 0x2, resource(5, 74475));
								}
							}
						} else {
							musicLoad(c, 0x1, resource(5, 227148));
							musicLoad(c, 0x2, resource(5, 74475));
						}
					} else {
						musicLoad(c, 0x1, resource(5, 513077));
						musicLoad(c, 0x2, resource(5, 366715));
					}
				} else {
					musicLoad(c, 0x1, resource(5, 895732));
					musicLoad(c, 0x2, resource(5, 980628));
				}
			}
			c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
		} else {
			if (c.g8(g_justLoaded)) {
				if (c.g8(g_musicType) != 1) {
					if (c.g8(g_musicType) != 1) {
						if (c.g8(g_musicType) != 3) {
							if (c.g8(g_musicType) != 5) {
								if (c.g8(g_musicType) == 2) {
									musicLoad(c, 0x1, resource(5, 227148));
									musicLoad(c, 0x2, resource(5, 74475));
								} else {
									if (c.g8(g_musicType) == 4) {
										musicLoad(c, 0x1, resource(5, 227148));
										musicLoad(c, 0x2, resource(5, 74475));
									}
								}
							} else {
								musicLoad(c, 0x1, resource(5, 227148));
								musicLoad(c, 0x2, resource(5, 74475));
							}
						} else {
							musicLoad(c, 0x1, resource(5, 513077));
							musicLoad(c, 0x2, resource(5, 366715));
						}
					} else {
						musicLoad(c, 0x1, resource(5, 895732));
						musicLoad(c, 0x2, resource(5, 980628));
					}
				}
				c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
			}
		}
		sampleLoad(c, 0x1, resource(5, 1806643), 0x2B67);
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0002), 0x12, 0x1, {0xF9, 0x98, 0x1ED, 0x11E}, 0x1, {0x143, 0x109}, 0xFF88);
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0009), 0x13, 0x1, {0x1FB, 0x37, 0x27F, 0x122}, 0x1, {0x227, 0x132}, 0x77);
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0014), 0x14, 0x1, {0x2F, 0xAE, 0x80, 0x16E}, 0x1, {0xAF, 0x143}, 0x44); // "Stein"
	if (c.g8(g_flags + flag::HAENDLERIN_GAVE_BOWL)) {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::CLIMB_ONTO, 0x0}}, codeStr(c, SEG, 0x001A), 0x15, 0x1, {0xAC, 0xF9, 0xFC, 0x131}, 0x1, {0x144, 0x142}, 0x66); // "Mullooh"
	} else {
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x001A), 0x15, 0x1, {0xAC, 0xF9, 0xFC, 0x131}, 0x1, {0x144, 0x142}, 0x66); // "Mullooh"
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::CLIMB_ONTO, 0x0}}, codeStr(c, SEG, 0x0022), 0x16, 0x1, {0x203, 0x9E, 0x253, 0xCF}, 0x1, {0x264, 0xD3}, 0x55); // "Susi"
	c.s16(g_depthBands, 0x3E7);
	c.s16(g_depthBands + 4, 0x119);
	c.s16(g_depthBands + 8, 0x0);
	c.s16(g_scaleBands + 0xE, 0x0);
	c.s16(g_scaleBands + 0xC, 0xD2);
	c.s16(g_scaleBands + 0xA, 0xD7);
	c.s16(g_scaleBands + 8, 0x140);
	c.s16(g_scaleBands + 6, 0x143);
	c.s16(g_scaleBands + 4, 0x172);
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	c.s8(g_drawMode, 3);
	c.callFar(22, 0x73B7, Args().p(c.ds(g_shadow)).w(0x32)); // BuildShadeTable
	if (c.g8(g_sequenceActive)) {
		if (c.g8(g_flags + flag::ROOM32_ARRIVED_BY_MULLOOH)) {
			placeAnim(c, {0x200, 0x9E}, 0x9, resource(1, 1906154), 0x0);
		}
	} else {
		placeAnim(c, {0x200, 0x9E}, 0x9, resource(1, 1906154), 0x0);
	}
	c.s8(g_flags + flag::ROOM32_ARRIVED_BY_MULLOOH, 0);
}

// procedure Room34Objects   (15:39B9), derived by tools/derive_setup.py
void Room34Objects(Ctx &c) {
	constexpr int SEG = 15;
	if (c.argB(6)) {
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			if (c.g8(g_prevRoom) != room::R33_DESERT_TEMPLE) {
				objectInit(c, c.ds(g_hero), {0x20, 0x184}, 0x1451F, 0x11, 0x4, 0x4, 0x1, 0x0);
			} else {
				objectInit(c, c.ds(g_hero), {0x20, 0x184}, 0x1451F, 0x11, 0x4, 0x4, 0x1, 0x0);
			}
		}
		c.s8(g_firstRoom, 1);
		if (c.g8(g_musicType) != 1) {
			if (c.g8(g_musicType) != 3) {
				if (c.g8(g_musicType) != 5) {
					if (c.g8(g_musicType) == 2) {
						musicLoad(c, 0x1, resource(5, 136957));
						musicLoad(c, 0x2, RES_NONE);
					} else {
						if (c.g8(g_musicType) == 4) {
							musicLoad(c, 0x1, resource(5, 136957));
							musicLoad(c, 0x2, RES_NONE);
						}
					}
				} else {
					musicLoad(c, 0x1, resource(5, 136957));
					musicLoad(c, 0x2, RES_NONE);
				}
			} else {
				musicLoad(c, 0x1, resource(5, 428341));
				musicLoad(c, 0x2, RES_NONE);
			}
		} else {
			musicLoad(c, 0x1, resource(5, 1027930));
			musicLoad(c, 0x2, RES_NONE);
		}
		c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
		sampleLoad(c, 0x1, resource(5, 1199906), 0x2B67);
		c.s8(g_flags + flag::FOUND_MANYANA_TEMPLE, 1);
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x398C), 0x12, 0x1, {0x106, 0x1A, 0x190, 0xE3}, 0x1, {0x116, 0xE1}, 0xFF88); // "Statue"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x3993), 0x13, 0x1, {0x129, 0x43, 0x12C, 0x48}, 0x1, {0x116, 0xE1}, 0xFF88); // "Edelstein"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x399D), 0x14, 0x1, {0x18B, 0xC3, 0x18F, 0xC9}, 0x1, {0x175, 0xF0}, 0xFF88); // "rätselhaftes Objekt"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x39B1), 0x15, 0x1, {0x0, 0x37, 0x3D, 0x18E}, 0x1, {0x1, 0x18A}, 0x44); // "Ausgang"
	c.s16(g_depthBands + 4, 0x3E7);
	c.s16(g_depthBands + 8, 0x0);
	c.s16(g_scaleBands, 0x0);
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	c.s8(g_drawMode, 3);
	c.callFar(22, 0x73B7, Args().p(c.ds(g_shadow)).w(0x2D)); // BuildShadeTable
	if (!c.g8(g_flags + flag::ROOM34_STONE_IN_PLACE)) {
		placeAnim(c, {0x128, 0x42}, 0x9, resource(1, 1816631), 0x13);
	}
	if (!c.g8(g_flags + flag::ROOM34_GOLD_CUP_PRESENT)) {
		placeAnim(c, {0x18A, 0xC2}, 0x9, resource(1, 1988180), 0x14);
	}
}

// procedure Room35Objects   (14:3A0B), derived by tools/derive_setup.py
void Room35Objects(Ctx &c) {
	constexpr int SEG = 14;
	if (c.argB(6)) {
		spriteSetLoad(c, c.ds(g_objects + 4 * obj::SIZE), resource(1, 2300779), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 5 * obj::SIZE), resource(1, 2318034), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 6 * obj::SIZE), resource(1, 2325890), 0x0);
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			if (c.g8(g_prevRoom) != room::R36_LAKE_SHORE) {
				objectInit(c, c.ds(g_hero), {0x4B, 0x149}, 0x1451F, 0x44, 0x2, 0x2, 0x0, 0x0);
				placeAnim(c, {0x3D, 0x113}, 0x9, resource(1, 2309620), 0x0);
				seqSetup1(c, {0xF, 0xD3}, resource(9, 2652401), 0x6, 0x0, 0x1, {0x3D, 0x113}, 0x9, resource(1, 2313827), 0x0, 0x0, 0x0, 0x0);
				seqAfterStates(c, {0x2, 0x0}, {0x0, 0x0}, {0x0, 0x0});
				c.s8(g_firstRoom, 1);
			} else {
				objectInit(c, c.ds(g_hero), {0x102, 0x185}, 0x1451F, 0x55, 0x2, 0x2, 0x1, 0x0);
			}
		}
		if (c.g8(g_firstRoom)) {
			if (c.g8(g_musicType) != 1) {
				if (c.g8(g_musicType) != 3) {
					if (c.g8(g_musicType) != 5) {
						if (c.g8(g_musicType) == 2) {
							musicLoad(c, 0x1, resource(5, 92671));
							musicLoad(c, 0x2, resource(5, 148150));
						} else {
							if (c.g8(g_musicType) == 4) {
								musicLoad(c, 0x1, resource(5, 92671));
								musicLoad(c, 0x2, resource(5, 148150));
							}
						}
					} else {
						musicLoad(c, 0x1, resource(5, 92671));
						musicLoad(c, 0x2, resource(5, 148150));
					}
				} else {
					musicLoad(c, 0x1, resource(5, 384016));
					musicLoad(c, 0x2, resource(5, 437894));
				}
			} else {
				musicLoad(c, 0x1, resource(5, 1142402));
				musicLoad(c, 0x2, resource(5, 1004434));
			}
			c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
		} else {
			if (c.g8(g_justLoaded)) {
				if (c.g8(g_musicType) != 1) {
					if (c.g8(g_musicType) != 3) {
						if (c.g8(g_musicType) != 5) {
							if (c.g8(g_musicType) == 2) {
								musicLoad(c, 0x1, resource(5, 92671));
								musicLoad(c, 0x2, resource(5, 148150));
							} else {
								if (c.g8(g_musicType) == 4) {
									musicLoad(c, 0x1, resource(5, 92671));
									musicLoad(c, 0x2, resource(5, 148150));
								}
							}
						} else {
							musicLoad(c, 0x1, resource(5, 92671));
							musicLoad(c, 0x2, resource(5, 148150));
						}
					} else {
						musicLoad(c, 0x1, resource(5, 384016));
						musicLoad(c, 0x2, resource(5, 437894));
					}
				} else {
					musicLoad(c, 0x1, resource(5, 1142402));
					musicLoad(c, 0x2, resource(5, 1004434));
				}
				c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
			}
		}
		sampleLoad(c, 0x1, resource(5, 1973903), 0x2B67);
	}
	objectInit(c, c.ds(g_objects + 4 * obj::SIZE), {0xAA, 0x129}, 0x0, 0x1, 0x9, 0x4, 0x0, 0x0);
	objectInit(c, c.ds(g_objects + 5 * obj::SIZE), {0x3C, 0x133}, 0x0, 0x1, 0x9, 0x4, 0x0, 0x0);
	objectInit(c, c.ds(g_objects + 6 * obj::SIZE), {0x82, 0x113}, 0x0, 0x1, 0x9, 0x4, 0x0, 0x0);
	c.callFar(24, 0x4DFD, Args().w(0x1).w(0x96).w(0x1).w(0x2).w(0x2).w(0x3).w(0x3).w(0x3).w(0x4).w(0x5).w(0x6).w(0x7).w(0x8).w(0x9).w(0xA).w(0xB).w(0xC).w(0xC).w(0xC).w(0xD).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(c.ds(g_objects + 5 * obj::SIZE)).w(0x2)); // ObjectSetRandomSequence
	c.callFar(24, 0x4DFD, Args().w(0x2).w(0x96).w(0x1).w(0x2).w(0x3).w(0x4).w(0x5).w(0x5).w(0x5).w(0x5).w(0x5).w(0x5).w(0x5).w(0x5).w(0x5).w(0x5).w(0x5).w(0x5).w(0x4).w(0x3).w(0x2).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(c.ds(g_objects + 6 * obj::SIZE)).w(0x2)); // ObjectSetRandomSequence
	c.callFar(24, 0x4C9F, Args().p(c.ds(g_objects + 4 * obj::SIZE)).w(0x7).w(0x3).w(0x2EE)); // ObjectSetRandomAnim
	if (!c.g8(g_sequenceActive)) {
		placeAnim(c, {0x3D, 0x113}, 0x9, resource(1, 2313827), 0x0);
	}
	c.s8(itemOff(item::PELLETS) + item::VERBS + 1, 5);
	c.s8(itemOff(item::PELLETS) + item::VERB_ARGS + 1, 0);
	c.callFar(22, 0x0508, Args()); // HotspotsEnable
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::CLIMB_ONTO, 0x0}}, codeStr(c, SEG, 0x39D3), 0x12, 0x1, {0x51, 0x111, 0x93, 0x148}, 0x1, {0xA1, 0x148}, 0x55); // "Susi"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x39D8), 0x13, 0x1, {0x12C, 0x32, 0x17E, 0x132}, 0x1, {0x102, 0x185}, 0xFF88); // "Wasserfall"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x39E3), 0x14, 0x1, {0x132, 0x12E, 0x27F, 0x18F}, 0x1, {0x102, 0x185}, 0x11); // "See"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x39E7), 0x15, 0x1, {0x192, 0x168, 0x1CB, 0x17B}, 0x1, {0x102, 0x185}, 0x11); // "Schwemmholz"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x39F3), 0x16, 0x1, {0xA5, 0x163, 0x132, 0x18F}, 0x1, {0x102, 0x185}, 0x11); // "Ufer"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x39F8), 0x17, 0x1, {0xB4, 0xCD, 0xFE, 0x118}, 0x1, {0x9F, 0x148}, 0xFF88); // "Hütte"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TALK_TO, 0x0}}, codeStr(c, SEG, 0x39FE), 0x18, 0x1, {0xA5, 0x126, 0xCD, 0x163}, 0x1, {0x7F, 0x160}, 0xFF88); // "Zep"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x6}, {verb::PRESS, 0x0}}, codeStr(c, SEG, 0x3A02), 0x19, 0x1, {0x19, 0x139, 0x3B, 0x163}, c.g8(g_flags + flag::ROOM35_PYRAMID_UP), {0x3E, 0x160}, 0x55); // "Pyramide"
	if (!c.g8(g_flags + flag::ROOM35_PYRAMID_UP)) {
		placeAnim(c, {0x1B, 0x13C}, 0x9, resource(1, 3336314), 0x0);
	}
	c.s16(g_depthBands, 0x3E7);
	c.s16(g_depthBands + 4, 0x0);
	c.s16(g_scaleBands + 0xE, 0x0);
	c.s16(g_scaleBands + 0xC, 0x148);
	c.s16(g_scaleBands + 0xA, 0x149);
	c.s16(g_scaleBands + 8, 0x15F);
	c.s16(g_scaleBands + 6, 0x160);
	c.s16(g_scaleBands + 4, 0x184);
	c.s16(g_scaleBands + 2, 0x185);
	c.s16(g_scaleBands, 0x3E7);
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	c.s8(g_drawMode, 0);
	c.s8(g_shadeZonesOn, 0);
}

// procedure Room36Objects   (15:0033), derived by tools/derive_setup.py
void Room36Objects(Ctx &c) {
	constexpr int SEG = 15;
	if (c.argB(6)) {
		spriteSetLoad(c, c.ds(g_objects + 4 * obj::SIZE), resource(1, 2369267), 0x0);
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			if (c.g8(g_prevRoom) != room::R35_WATERFALL) {
				if (c.g8(g_prevRoom) != room::R37_UNDERWATER_TUNNEL) {
					objectInit(c, c.ds(g_hero), {0x1B9, 0x16E}, 0x1451F, 0x66, 0x4, 0x4, 0x1, 0x0);
				} else {
					objectInit(c, c.ds(g_hero), {0x1B9, 0x16E}, 0x1451F, 0x66, 0x4, 0x4, 0x0, 0x0);
					c.s8(g_hero + obj::LAYER, 255);
					seqSetup1(c, {0x93, 0xC3}, resource(9, 4238561), 0x6, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
					c.s8(g_flags + flag::ROOM36_HERO_IN_LAKE, 1);
				}
			} else {
				objectInit(c, c.ds(g_hero), {0x1B9, 0x16E}, 0x1451F, 0x66, 0x4, 0x4, 0x1, 0x0);
				c.s8(g_flags + flag::ROOM36_HERO_ON_FAR_SHORE, 0);
				c.s8(g_flags + flag::ROOM36_HERO_IN_LAKE, 0);
			}
		}
		if (c.g8(g_firstRoom)) {
			if (c.g8(g_musicType) != 1) {
				if (c.g8(g_musicType) != 3) {
					if (c.g8(g_musicType) != 5) {
						if (c.g8(g_musicType) == 2) {
							musicLoad(c, 0x1, resource(5, 92671));
							musicLoad(c, 0x2, resource(5, 148150));
						} else {
							if (c.g8(g_musicType) == 4) {
								musicLoad(c, 0x1, resource(5, 92671));
								musicLoad(c, 0x2, resource(5, 148150));
							}
						}
					} else {
						musicLoad(c, 0x1, resource(5, 92671));
						musicLoad(c, 0x2, resource(5, 148150));
					}
				} else {
					musicLoad(c, 0x1, resource(5, 384016));
					musicLoad(c, 0x2, resource(5, 437894));
				}
			} else {
				musicLoad(c, 0x1, resource(5, 1142402));
				musicLoad(c, 0x2, resource(5, 1004434));
			}
			c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
		} else {
			if (c.g8(g_justLoaded)) {
				if (c.g8(g_musicType) != 1) {
					if (c.g8(g_musicType) != 3) {
						if (c.g8(g_musicType) != 5) {
							if (c.g8(g_musicType) == 2) {
								musicLoad(c, 0x1, resource(5, 92671));
								musicLoad(c, 0x2, resource(5, 148150));
							} else {
								if (c.g8(g_musicType) == 4) {
									musicLoad(c, 0x1, resource(5, 92671));
									musicLoad(c, 0x2, resource(5, 148150));
								}
							}
						} else {
							musicLoad(c, 0x1, resource(5, 92671));
							musicLoad(c, 0x2, resource(5, 148150));
						}
					} else {
						musicLoad(c, 0x1, resource(5, 384016));
						musicLoad(c, 0x2, resource(5, 437894));
					}
				} else {
					musicLoad(c, 0x1, resource(5, 1142402));
					musicLoad(c, 0x2, resource(5, 1004434));
				}
				c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
			}
		}
	}
	objectInit(c, c.ds(g_objects + 4 * obj::SIZE), {0xE4, 0x13B}, 0x0, 0x1, 0x3, 0x4, 0x0, 0x0);
	c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 4 * obj::SIZE)).w(0xC).w(0x3)); // ObjectSetLoopAnim
	if (c.g8(g_flags + flag::ROOM36_HERO_IN_LAKE)) {
		c.s8(g_objects + 4 * obj::SIZE + obj::LAYER, 3);
	} else {
		c.s8(g_objects + 4 * obj::SIZE + obj::LAYER, 255);
	}
	if (c.g8(g_prevRoom) == room::R37_UNDERWATER_TUNNEL) {
		c.s8(g_objects + 4 * obj::SIZE + obj::LAYER, 255);
	}
	if (c.g8(g_flags + flag::ROOM36_HERO_IN_LAKE)) {
		objectInit(c, c.ds(g_objects + 4 * obj::SIZE), {0xE4, 0x13B}, 0x0, 0x1, 0x9, 0x4, 0x0, 0x0);
		c.s8(itemOff(item::DRAGON_FIRE) + item::VERBS + 2, 0);
		c.s8(itemOff(item::DRAGON_FIRE) + item::VERB_ARGS + 2, 0);
		c.callFar(22, 0x0508, Args()); // HotspotsEnable
		defineHotspot(c, {}, codeStr(c, SEG, 0x0002), 0x12, 0x2, {0x0, 0x2F, 0x280, 0x190}, 0x1, {0x0, 0x0}, 0x66);
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0004), 0x13, 0x2, {0x0, 0x33, 0x64, 0x18F}, 0x1, {0x0, 0x0}, 0x66);
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0004), 0x14, 0x2, {0x1EB, 0x135, 0x27F, 0x18F}, 0x1, {0x0, 0x0}, 0x66);
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::DIVE_INTO, 0x0}}, codeStr(c, SEG, 0x0009), 0x15, 0x2, {0x63, 0x121, 0x125, 0x18E}, 0x1, {0x0, 0x0}, 0x66);
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::DIVE_INTO, 0x0}}, codeStr(c, SEG, 0x0009), 0x16, 0x2, {0x125, 0x137, 0x1EB, 0x163}, 0x1, {0x0, 0x0}, 0x66);
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x000D), 0x17, 0x2, {0x66, 0x161, 0xA0, 0x178}, 0x1, {0x0, 0x0}, 0x66); // "Schwemmholz"
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0019), 0x18, 0x2, {0x9D, 0x9D, 0xE8, 0xEC}, 0x1, {0x0, 0x0}, 0x66); // "Baum"
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x001E), 0x19, 0x2, {0x9A, 0xF5, 0xF0, 0x120}, 0x1, {0x0, 0x0}, 0x66); // "Büsche"
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0004), 0x1A, 0x2, {0xC6, 0x10E, 0x124, 0x123}, 0x1, {0x0, 0x0}, 0x66);
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0025), 0x1B, 0x2, {0x121, 0xFE, 0x12B, 0x10B}, c.g8(g_flags + flag::ROOM36_MUSHROOM_PRESENT), {0x0, 0x0}, 0x66); // "Pilz"
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x002A), 0x1C, 0x2, {0xC6, 0x100, 0xD4, 0x112}, c.g8(g_flags + flag::ROOM36_BUSHES_CLEARED), {0x0, 0x0}, 0x66); // "Pyramide"
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x002A), 0x1D, 0x2, {0x23D, 0x139, 0x26F, 0x171}, c.g8(g_flags + flag::ROOM36_PYRAMID2_UP), {0x0, 0x0}, 0x66); // "Pyramide"
	} else {
		c.s8(itemOff(item::DRAGON_FIRE) + item::VERBS + 2, 17);
		c.s8(itemOff(item::DRAGON_FIRE) + item::VERB_ARGS + 2, 0);
		c.callFar(22, 0x0508, Args()); // HotspotsEnable
		defineHotspot(c, {}, codeStr(c, SEG, 0x0002), 0x12, 0x1, {0xCD, 0x2F, 0x117, 0x17C}, 0x1, {0x0, 0x0}, 0x66);
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0004), 0x13, 0x1, {0x0, 0x65, 0x64, 0x18F}, 0x1, {0x1B9, 0x16E}, 0x66);
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0004), 0x14, 0x1, {0x1EB, 0x135, 0x27F, 0x18F}, 0x1, {0x1B9, 0x16E}, 0x66);
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0009), 0x15, 0x1, {0x63, 0x121, 0x125, 0x18E}, 0x1, {0x1B9, 0x16E}, 0x66);
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0009), 0x16, 0x1, {0x125, 0x137, 0x1EB, 0x163}, 0x1, {0x1B9, 0x16E}, 0x66);
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x000D), 0x17, 0x1, {0x66, 0x161, 0xA0, 0x178}, 0x1, {0x144, 0x17D}, 0x66); // "Schwemmholz"
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0019), 0x18, 0x1, {0x9D, 0x9D, 0xE8, 0xEC}, 0x1, {0x144, 0x17D}, 0x66); // "Baum"
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x001E), 0x19, 0x2, {0x9A, 0xF5, 0xF0, 0x120}, 0x1, {0x144, 0x17D}, 0x66); // "Büsche"
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0004), 0x1A, 0x2, {0xC6, 0x10E, 0x124, 0x123}, 0x1, {0x1B9, 0x16E}, 0x66);
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0025), 0x1B, 0x2, {0x121, 0xFE, 0x12B, 0x10B}, c.g8(g_flags + flag::ROOM36_MUSHROOM_PRESENT), {0x144, 0x17D}, 0x66); // "Pilz"
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x002A), 0x1C, 0x2, {0xC6, 0x100, 0xD4, 0x112}, c.g8(g_flags + flag::ROOM36_BUSHES_CLEARED), {0x144, 0x17D}, 0x66); // "Pyramide"
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::PRESS, 0x0}}, codeStr(c, SEG, 0x002A), 0x1D, 0x1, {0x23D, 0x139, 0x26F, 0x171}, c.g8(g_flags + flag::ROOM36_PYRAMID2_UP), {0x231, 0x16D}, 0x11); // "Pyramide"
	}
	if (c.g8(g_flags + flag::ROOM36_HERO_ON_FAR_SHORE)) {
		c.s8(itemOff(item::DRAGON_FIRE) + item::VERBS + 2, 0);
		c.s8(itemOff(item::DRAGON_FIRE) + item::VERB_ARGS + 2, 0);
		c.callFar(22, 0x0508, Args()); // HotspotsEnable
		defineHotspot(c, {}, codeStr(c, SEG, 0x0002), 0x12, 0x2, {0x114, 0x2F, 0x27F, 0x180}, 0x1, {0x0, 0x0}, 0x33);
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0004), 0x13, 0x2, {0x0, 0x33, 0x64, 0x18F}, 0x1, {0xDB, 0x119}, 0x33);
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0004), 0x14, 0x2, {0x1EB, 0x135, 0x27F, 0x18F}, 0x1, {0xDB, 0x119}, 0x33);
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0009), 0x15, 0x2, {0x63, 0x121, 0x125, 0x18E}, 0x1, {0xDB, 0x119}, 0x33);
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0009), 0x16, 0x2, {0x125, 0x137, 0x1EB, 0x163}, 0x1, {0xDB, 0x119}, 0x33);
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x000D), 0x17, 0x2, {0x66, 0x161, 0xA0, 0x178}, 0x1, {0xDB, 0x119}, 0x33); // "Schwemmholz"
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0019), 0x18, 0x1, {0x9D, 0x9D, 0xE8, 0xEC}, 0x1, {0xF3, 0x102}, 0x66); // "Baum"
		if (c.g8(g_flags + flag::ROOM36_NOTICED_SOMETHING_IN_BUSHES)) {
			defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TEAR, 0x0}}, codeStr(c, SEG, 0x001E), 0x19, 0x1, {0x9A, 0xF5, 0xF0, 0x120}, 0x1, {0xD6, 0x119}, 0x66); // "Büsche"
		} else {
			defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x001E), 0x19, 0x1, {0x9A, 0xF5, 0xF0, 0x120}, 0x1, {0xD6, 0x119}, 0x66); // "Büsche"
		}
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0004), 0x1A, 0x2, {0xC6, 0x10E, 0x124, 0x123}, 0x1, {0xDB, 0x119}, 0x33);
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x0025), 0x1B, 0x2, {0x121, 0xFE, 0x12B, 0x10B}, c.g8(g_flags + flag::ROOM36_MUSHROOM_PRESENT), {0x10F, 0x110}, 0xFF88); // "Pilz"
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::PRESS, 0x0}}, codeStr(c, SEG, 0x002A), 0x1C, 0x2, {0xC6, 0x100, 0xD4, 0x112}, c.g8(g_flags + flag::ROOM36_BUSHES_CLEARED), {0xD6, 0x119}, 0x66); // "Pyramide"
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x002A), 0x1D, 0x2, {0x23D, 0x139, 0x26F, 0x171}, c.g8(g_flags + flag::ROOM36_PYRAMID2_UP), {0xDB, 0x119}, 0x33); // "Pyramide"
		c.callFar(24, 0x2639, Args().p(c.ds(g_objects + 4 * obj::SIZE))); // RestoreObjectBackground
		c.callFar(24, 0x041E, Args().p(c.ds(g_objects + 4 * obj::SIZE))); // PresentObjectRect
		c.s8(g_objects + 4 * obj::SIZE + obj::LAYER, 255);
		c.s8(g_objects + 4 * obj::SIZE + obj::CHANGED, 0);
	}
	if (c.g8(g_flags + flag::ROOM36_BUSHES_CLEARED)) {
		placeAnim(c, {0xC0, 0xFB}, 0x9, resource(1, 3320915), 0x0);
	}
	if (!c.g8(g_flags + flag::ROOM36_PYRAMID2_UP)) {
		placeAnim(c, {0x23F, 0x13B}, 0x9, resource(1, 3337530), 0x0);
	}
	if (c.g8(g_flags + flag::ROOM36_PYRAMID1_REVEALED)) {
		placeAnim(c, {0xC0, 0xFB}, 0x9, resource(1, 3320915), 0x0);
	}
	if (c.g8(g_flags + flag::ROOM36_PYRAMID1_PRESSED)) {
		placeAnim(c, {0xC0, 0xFB}, 0x9, resource(1, 3323082), 0x0);
	}
	if (!c.g8(g_flags + flag::ROOM36_MUSHROOM_PRESENT)) {
		placeAnim(c, {0x121, 0xFF}, 0x9, resource(1, 3164017), 0x0);
	}
	c.s16(g_depthBands + 4, 0x3E7);
	c.s16(g_depthBands + 8, 0x0);
	c.s16(g_scaleBands + 0xC, 0x0);
	c.s16(g_scaleBands + 0xA, 0x122);
	c.s16(g_scaleBands + 8, 0x12C);
	c.s16(g_scaleBands + 6, 0x154);
	c.s16(g_scaleBands + 4, 0x169);
	c.s16(g_scaleBands + 2, 0x17E);
	c.s16(g_scaleBands, 0x3E7);
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	c.s8(g_drawMode, 0);
	c.s8(g_shadeZonesOn, 0);
}

// procedure Room37Objects   (14:34AA), derived by tools/derive_setup.py
void Room37Objects(Ctx &c) {
	constexpr int SEG = 14;
	if (c.argB(6)) {
		spriteSetLoad(c, c.ds(g_objects + 4 * obj::SIZE), resource(1, 2783261), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 4 * obj::SIZE), resource(1, 2802512), 0x8);
		spriteSetLoad(c, c.ds(g_objects + 5 * obj::SIZE), resource(1, 3088281), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 5 * obj::SIZE), resource(1, 3109911), 0x4);
		spriteSetLoad(c, c.ds(g_objects + 5 * obj::SIZE), resource(1, 3131576), 0x8);
		spriteSetLoad(c, c.ds(g_objects + 5 * obj::SIZE), resource(1, 3153199), 0xC);
		spriteSetLoad(c, c.ds(g_objects + 6 * obj::SIZE), resource(1, 3085474), 0x0);
		c.s8(g_flags + flag::ROOM37_AIR_TIMER, 0);
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			if (c.g8(g_prevRoom) != room::R36_LAKE_SHORE) {
				if (c.g8(g_prevRoom) != room::R39_PYRAMID_PORTAL) {
					objectInit(c, c.ds(g_hero), {0x140, 0x183}, 0x1451F, 0x55, 0x4, 0x4, 0x1, 0x0);
					c.s8(g_firstRoom, 1);
				} else {
					objectInit(c, c.ds(g_hero), {0x140, 0x183}, 0x1451F, 0x55, 0x4, 0x4, 0x0, 0x0);
					seqSetup1(c, {0xE5, 0xC8}, resource(11, 1704348), 0x5, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x1);
					c.s8(g_firstRoom, 1);
				}
			} else {
				placeAnim(c, {0x10B, 0x24}, 0x0, resource(1, 2779961), 0x0);
				objectInit(c, c.ds(g_hero), {0x140, 0x183}, 0x1451F, 0x55, 0x4, 0x4, 0x0, 0x0);
				seqSetup2(c, {0x8F, 0x1E}, {0xC2, 0x8B}, resource(9, 5805540), resource(9, 5967677), 0x3, 0x0, 0x1, {0x10B, 0x24}, 0x0, resource(1, 2816227), 0x0, 0x0, 0x0, 0x1);
				c.s8(g_firstRoom, 1);
			}
		}
		if (c.g8(g_firstRoom)) {
			if (c.g8(g_musicType) != 1) {
				if (c.g8(g_musicType) != 3) {
					if (c.g8(g_musicType) != 5) {
						if (c.g8(g_musicType) == 2) {
							musicLoad(c, 0x1, resource(5, 255023));
							musicLoad(c, 0x2, RES_NONE);
						} else {
							if (c.g8(g_musicType) == 4) {
								musicLoad(c, 0x1, resource(5, 255023));
								musicLoad(c, 0x2, RES_NONE);
							}
						}
					} else {
						musicLoad(c, 0x1, resource(5, 255023));
						musicLoad(c, 0x2, RES_NONE);
					}
				} else {
					musicLoad(c, 0x1, resource(5, 540982));
					musicLoad(c, 0x2, RES_NONE);
				}
			} else {
				musicLoad(c, 0x1, resource(5, 1093576));
				musicLoad(c, 0x2, RES_NONE);
			}
			c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
		} else {
			if (c.g8(g_justLoaded)) {
				if (c.g8(g_musicType) != 1) {
					if (c.g8(g_musicType) != 3) {
						if (c.g8(g_musicType) != 5) {
							if (c.g8(g_musicType) == 2) {
								musicLoad(c, 0x1, resource(5, 255023));
								musicLoad(c, 0x2, RES_NONE);
							} else {
								if (c.g8(g_musicType) == 4) {
									musicLoad(c, 0x1, resource(5, 255023));
									musicLoad(c, 0x2, RES_NONE);
								}
							}
						} else {
							musicLoad(c, 0x1, resource(5, 255023));
							musicLoad(c, 0x2, RES_NONE);
						}
					} else {
						musicLoad(c, 0x1, resource(5, 540982));
						musicLoad(c, 0x2, RES_NONE);
					}
				} else {
					musicLoad(c, 0x1, resource(5, 1093576));
					musicLoad(c, 0x2, RES_NONE);
				}
				c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
			}
		}
	}
	c.s8(g_hero + obj::LAYER, 255);
	objectInit(c, c.ds(g_objects + 4 * obj::SIZE), {0x102, 0xF9}, 0x0, 0x1, 0x4, 0x4, 0x0, 0x0);
	c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 4 * obj::SIZE)).w(0xE).w(0x2)); // ObjectSetLoopAnim
	c.s8(g_objects + 4 * obj::SIZE + obj::LAYER, 255);
	objectInit(c, c.ds(g_objects + 5 * obj::SIZE), {0x149, 0xF2}, 0x0, 0x1, 0x4, 0x4, 0x1, 0x0);
	c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 5 * obj::SIZE)).w(0xE).w(0x2)); // ObjectSetLoopAnim
	objectInit(c, c.ds(g_objects + 6 * obj::SIZE), {0x14C, 0x14D}, 0x0, 0x1, 0x4, 0x4, 0x1, 0x0);
	c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 6 * obj::SIZE)).w(0x1).w(0xFFFF)); // ObjectSetLoopAnim
	if (c.g8(g_flags + flag::SNARE_PLANT_STUNNED)) {
		c.s8(g_objects + 5 * obj::SIZE + obj::LAYER, 255);
		c.s8(g_objects + 6 * obj::SIZE + obj::LAYER, 255);
		placeAnim(c, {0x143, 0x12A}, 0x9, resource(1, 2862528), 0x0);
	}
	if (c.g8(g_flags + flag::ROOM37_TUNNEL_ROCK_MOVED)) {
		placeAnim(c, {0x1B3, 0xF1}, 0x9, resource(1, 3178803), 0x0);
	}
	if (c.g8(g_flags + flag::PICKED_SNARE_PLANT_BEAD)) {
		placeAnim(c, {0x172, 0x12B}, 0x9, resource(1, 3320809), 0x0);
	} else {
		if (c.g8(g_flags + flag::AIR_BEAN_IDENTIFIED)) {
			placeAnim(c, {0x172, 0x12B}, 0x9, resource(1, 3320809), 0x0);
		}
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x3472), 0x12, 0x1, {0xCC, 0x30, 0x16A, 0x6C}, 0x1, {0x6F, 0x6F}, 0x11); // "Wasseroberfläche"
	if (c.g8(g_flags + flag::ROOM37_TUNNEL_ROCK_MOVED)) {
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x348A), 0x13, 0x1, {0x1D1, 0xFA, 0x21B, 0x174}, 0x1, {0x6F, 0x6F}, 0x11); // "Tunnel"
	} else {
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x3483), 0x13, 0x1, {0x1C6, 0xFE, 0x218, 0x174}, 0x1, {0x6F, 0x6F}, 0x11); // "Felsen"
	}
	if (c.g8(g_flags + flag::SNARE_PLANT_STUNNED)) {
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x3491), 0x14, 0x1, {0x144, 0x130, 0x1B6, 0x176}, 0x1, {0x6F, 0x6F}, 0x11); // "Schlingpflanze"
	} else {
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x3491), 0x14, 0x1, {0x148, 0xEC, 0x1B7, 0x16A}, 0x1, {0x6F, 0x6F}, 0x11); // "Schlingpflanze"
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x34A0), 0x15, 0x1, {0x143, 0x13B, 0x152, 0x14B}, c.g8(g_flags + flag::SNARE_PLANT_STUNNED), {0x6F, 0x6F}, 0x11); // "Kügelchen"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x34A0), 0x16, 0x1, {0x161, 0x141, 0x170, 0x150}, c.g8(g_flags + flag::SNARE_PLANT_STUNNED), {0x6F, 0x6F}, 0x11); // "Kügelchen"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x34A0), 0x17, 0x1, {0x171, 0x129, 0x180, 0x139}, (!c.g8(g_flags + flag::PICKED_SNARE_PLANT_BEAD)), {0x6F, 0x6F}, 0x11); // "Kügelchen"
	c.s8(itemOff(item::PELLETS) + item::VERBS + 1, 5);
	c.s8(itemOff(item::PELLETS) + item::VERB_ARGS + 1, 0);
	c.callFar(22, 0x0508, Args()); // HotspotsEnable
	c.s16(g_depthBands + 4, 0x3E7);
	c.s16(g_depthBands + 8, 0x0);
	c.s16(g_scaleBands, 0x0);
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	c.s8(g_drawMode, 0);
	c.s8(g_shadeZonesOn, 0);
}

// procedure Room39Objects   (14:2FF8), derived by tools/derive_setup.py
void Room39Objects(Ctx &c) {
	constexpr int SEG = 14;
	if (c.argB(6)) {
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			if (c.g8(g_prevRoom) != room::R3A_PYRAMID_HALL) {
				if (c.g8(g_prevRoom) == room::R37_UNDERWATER_TUNNEL) {
					objectInit(c, c.ds(g_hero), {0x10A, 0x146}, 0x1451F, 0x33, 0x4, 0x4, 0x0, 0x0);
					if (c.g8(g_flags + flag::ROOM39_PORTAL_OPEN)) {
						seqSetup1(c, {0xA0, 0xC2}, resource(11, 756876), 0x6, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x1);
					} else {
						seqSetup1(c, {0xA0, 0xC2}, resource(9, 5240657), 0x6, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x1);
					}
					c.s8(g_firstRoom, 1);
				} else {
					objectInit(c, c.ds(g_hero), {0x10A, 0x146}, 0x1451F, 0x33, 0x4, 0x4, 0x1, 0x0);
					c.s8(g_firstRoom, 1);
				}
			} else {
				objectInit(c, c.ds(g_hero), {0x10A, 0x146}, 0x1451F, 0x33, 0x4, 0x4, 0x1, 0x0);
			}
		}
		if (c.g8(g_firstRoom)) {
			if (c.g8(g_musicType) != 1) {
				if (c.g8(g_musicType) != 3) {
					if (c.g8(g_musicType) != 5) {
						if (c.g8(g_musicType) == 2) {
							musicLoad(c, 0x1, resource(5, 136957));
							musicLoad(c, 0x2, resource(5, 0));
						} else {
							if (c.g8(g_musicType) == 4) {
								musicLoad(c, 0x1, resource(5, 136957));
								musicLoad(c, 0x2, resource(5, 0));
							}
						}
					} else {
						musicLoad(c, 0x1, resource(5, 136957));
						musicLoad(c, 0x2, resource(5, 0));
					}
				} else {
					musicLoad(c, 0x1, resource(5, 428341));
					musicLoad(c, 0x2, resource(5, 303318));
				}
			} else {
				musicLoad(c, 0x1, resource(5, 1027930));
				musicLoad(c, 0x2, resource(5, 895732));
			}
			c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
		} else {
			if (c.g8(g_justLoaded)) {
				if (c.g8(g_musicType) != 1) {
					if (c.g8(g_musicType) != 3) {
						if (c.g8(g_musicType) != 5) {
							if (c.g8(g_musicType) == 2) {
								musicLoad(c, 0x1, resource(5, 136957));
								musicLoad(c, 0x2, resource(5, 0));
							} else {
								if (c.g8(g_musicType) == 4) {
									musicLoad(c, 0x1, resource(5, 136957));
									musicLoad(c, 0x2, resource(5, 0));
								}
							}
						} else {
							musicLoad(c, 0x1, resource(5, 136957));
							musicLoad(c, 0x2, resource(5, 0));
						}
					} else {
						musicLoad(c, 0x1, resource(5, 428341));
						musicLoad(c, 0x2, resource(5, 303318));
					}
				} else {
					musicLoad(c, 0x1, resource(5, 1027930));
					musicLoad(c, 0x2, resource(5, 895732));
				}
				c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
			}
		}
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x2FE1), 0x12, 0x1, {0xA5, 0x170, 0x1DC, 0x18E}, 0x1, {0x10A, 0x146}, 0x33); // "Becken"
	if (c.g8(g_flags + flag::ROOM39_PORTAL_OPEN)) {
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x2FE8), 0x13, 0x1, {0xD4, 0x36, 0x1B0, 0x137}, 0x1, {0x138, 0x146}, 0x77); // "Portal"
	} else {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::OPEN, 0x0}}, codeStr(c, SEG, 0x2FE8), 0x13, 0x1, {0xD4, 0x36, 0x1B0, 0x137}, 0x1, {0x138, 0x146}, 0x77); // "Portal"
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::PRESS, 0x0}}, codeStr(c, SEG, 0x2FEF), 0x14, 0x1, {0x67, 0xEF, 0x9E, 0x141}, 0x1, {0xB6, 0x147}, 0x55); // "Pyramide"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::PRESS, 0x0}}, codeStr(c, SEG, 0x2FEF), 0x15, 0x1, {0x1CF, 0xED, 0x20A, 0x141}, 0x1, {0x1B7, 0x146}, 0x11); // "Pyramide"
	c.s16(g_depthBands + 4, 0x3E7);
	c.s16(g_depthBands + 8, 0x0);
	c.s16(g_scaleBands, 0x0);
	if (c.g8(g_flags + flag::ROOM39_PYRAMID_SEQ_STEP) >= 4) {
		if (c.g8(g_flags + flag::ROOM39_PYRAMID_SEQ_STEP) > 7) {
			if (c.g8(g_flags + flag::ROOM39_PYRAMID_SEQ_STEP) != 8) {
				if (c.g8(g_flags + flag::ROOM39_PYRAMID_SEQ_STEP) <= 16) {
					placeAnim(c, {0x12C, 0x5B}, 0x9, resource(1, 3308079), 0x0);
				}
			} else {
				placeAnim(c, {0x12C, 0x5B}, 0x9, resource(1, 3301714), 0x0);
			}
		} else {
			placeAnim(c, {0x12C, 0x5B}, 0x9, resource(1, 3295349), 0x0);
		}
	}
	if (!c.g8(g_flags + flag::ROOM39_LEFT_PYRAMID_AT_REST)) {
		placeAnim(c, {0x5F, 0xED}, 0x9, resource(1, 2875042), 0x0);
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::PULL, 0x0}}, codeStr(c, SEG, 0x2FEF), 0x14, 0x1, {0x67, 0xEF, 0x9E, 0x141}, 0x1, {0xB6, 0x147}, 0x55); // "Pyramide"
	}
	if (!c.g8(g_flags + flag::ROOM39_RIGHT_PYRAMID_AT_REST)) {
		placeAnim(c, {0x1CA, 0xEB}, 0x9, resource(1, 2887978), 0x0);
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::PULL, 0x0}}, codeStr(c, SEG, 0x2FEF), 0x15, 0x1, {0x1CF, 0xED, 0x20A, 0x141}, 0x1, {0x1B7, 0x146}, 0x11); // "Pyramide"
	}
	if (c.g8(g_flags + flag::ROOM39_PORTAL_OPEN)) {
		placeAnim(c, {0xC5, 0x2A}, 0x9, resource(1, 3208450), 0x0);
		placeAnim(c, {0xCF, 0xB4}, 0x9, resource(1, 3240566), 0x0);
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x2FEF), 0x14, 0x1, {0x67, 0xEF, 0x9E, 0x141}, 0x1, {0xB6, 0x147}, 0x55); // "Pyramide"
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x2FEF), 0x15, 0x1, {0x1CF, 0xED, 0x20A, 0x141}, 0x1, {0x1B7, 0x146}, 0x11); // "Pyramide"
	}
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	c.s8(g_drawMode, 0);
	c.s8(g_shadeZonesOn, 0);
}

// procedure Room3AObjects   (14:2080), derived by tools/derive_setup.py
void Room3AObjects(Ctx &c) {
	constexpr int SEG = 14;
	if (c.argB(6)) {
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			if (c.g8(g_prevRoom) == room::R39_PYRAMID_PORTAL) {
				if (c.g8(g_flags + flag::ROOM3A_HERO_LEDGE_POS) != 1) {
					if (c.g8(g_flags + flag::ROOM3A_HERO_LEDGE_POS) != 2) {
						if (c.g8(g_flags + flag::ROOM3A_HERO_LEDGE_POS) != 3) {
							if (c.g8(g_flags + flag::ROOM3A_HERO_LEDGE_POS) == 4) {
								objectInit(c, c.ds(g_hero), {0x251, 0xCA}, 0x1451F, 0x55, 0x2, 0x2, 0x1, 0x0);
							}
						} else {
							objectInit(c, c.ds(g_hero), {0x8C, 0xAF}, 0x1451F, 0x55, 0x2, 0x2, 0x1, 0x0);
						}
					} else {
						objectInit(c, c.ds(g_hero), {0x98, 0x14E}, 0x1451F, 0x55, 0x2, 0x2, 0x1, 0x0);
					}
				} else {
					objectInit(c, c.ds(g_hero), {0x122, 0x183}, 0x1451F, 0x55, 0x2, 0x2, 0x1, 0x0);
				}
			} else {
				objectInit(c, c.ds(g_hero), {0x122, 0x183}, 0x1451F, 0x55, 0x2, 0x2, 0x1, 0x0);
				c.s8(g_firstRoom, 1);
			}
		}
		if (c.g8(g_firstRoom)) {
			if (c.g8(g_musicType) != 1) {
				if (c.g8(g_musicType) != 3) {
					if (c.g8(g_musicType) != 5) {
						if (c.g8(g_musicType) == 2) {
							musicLoad(c, 0x1, resource(5, 136957));
							musicLoad(c, 0x2, resource(5, 0));
						} else {
							if (c.g8(g_musicType) == 4) {
								musicLoad(c, 0x1, resource(5, 136957));
								musicLoad(c, 0x2, resource(5, 0));
							}
						}
					} else {
						musicLoad(c, 0x1, resource(5, 136957));
						musicLoad(c, 0x2, resource(5, 0));
					}
				} else {
					musicLoad(c, 0x1, resource(5, 428341));
					musicLoad(c, 0x2, resource(5, 303318));
				}
			} else {
				musicLoad(c, 0x1, resource(5, 1027930));
				musicLoad(c, 0x2, resource(5, 895732));
			}
			c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
		} else {
			if (c.g8(g_justLoaded)) {
				if (c.g8(g_musicType) != 1) {
					if (c.g8(g_musicType) != 3) {
						if (c.g8(g_musicType) != 5) {
							if (c.g8(g_musicType) == 2) {
								musicLoad(c, 0x1, resource(5, 136957));
								musicLoad(c, 0x2, resource(5, 0));
							} else {
								if (c.g8(g_musicType) == 4) {
									musicLoad(c, 0x1, resource(5, 136957));
									musicLoad(c, 0x2, resource(5, 0));
								}
							}
						} else {
							musicLoad(c, 0x1, resource(5, 136957));
							musicLoad(c, 0x2, resource(5, 0));
						}
					} else {
						musicLoad(c, 0x1, resource(5, 428341));
						musicLoad(c, 0x2, resource(5, 303318));
					}
				} else {
					musicLoad(c, 0x1, resource(5, 1027930));
					musicLoad(c, 0x2, resource(5, 895732));
				}
				c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
			}
		}
	}
	if (c.g8(g_flags + flag::ROOM3A_HERO_LEDGE_POS) == 1) {
		defineHotspot(c, {}, codeStr(c, SEG, 0x2059), 0x12, 0x2, {0x0, 0x2F, 0xCA, 0x16C}, 0x1, {0x0, 0x0}, 0x77); // " "
		defineHotspot(c, {}, codeStr(c, SEG, 0x2059), 0x13, 0x2, {0x1C2, 0x2F, 0x27F, 0x18F}, 0x1, {0x0, 0x0}, 0x77); // " "
		defineHotspot(c, {}, codeStr(c, SEG, 0x2059), 0x14, 0x2, {0x0, 0x0, 0x1, 0x1}, 0x1, {0x0, 0x0}, 0x77); // " "
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x205B), 0x15, 0x2, {0x0, 0x136, 0x32, 0x17D}, 0x1, {0x29, 0x179}, 0x11); // "Durchgang"
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x205B), 0x16, 0x2, {0x24E, 0xF1, 0x27F, 0x139}, 0x1, {0x231, 0x12D}, 0x55); // "Durchgang"
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x205B), 0x17, 0x2, {0x7F, 0x113, 0xB1, 0x150}, 0x1, {0x0, 0x0}, 0x11); // "Durchgang"
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x205B), 0x18, 0x2, {0x0, 0xBE, 0x33, 0xF9}, 0x1, {0x0, 0x0}, 0x11); // "Durchgang"
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x205B), 0x19, 0x2, {0x22E, 0x94, 0x262, 0xD8}, 0x1, {0x0, 0x0}, 0x11); // "Durchgang"
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x2065), 0x1A, 0x2, {0x61, 0x8B, 0x82, 0xAE}, c.g8(g_flags + flag::ROOM3A_PYRAMID_A_UP), {0x0, 0x0}, 0x55); // "Pyramide"
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::PRESS, 0x0}}, codeStr(c, SEG, 0x2065), 0x1B, 0x1, {0x78, 0x15D, 0x9E, 0x17B}, c.g8(g_flags + flag::ROOM3A_PYRAMID_B_UP), {0xA5, 0x182}, 0x77); // "Pyramide"
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x2065), 0x1C, 0x2, {0x1A4, 0x88, 0x1C3, 0xAC}, c.g8(g_flags + flag::ROOM3A_PYRAMID_C_UP), {0x0, 0x0}, 0x77); // "Pyramide"
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x205B), 0x1D, 0x2, {0x97, 0x89, 0xBE, 0xB0}, 0x1, {0x0, 0x0}, 0x77); // "Durchgang"
		if (c.g8(g_flags + flag::ROOM3A_GEM_REVEALED)) {
			defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x206E), 0x1E, 0x1, {0x13C, 0x130, 0x144, 0x138}, (!c.g8(g_flags + flag::ROOM3A_GEM_TAKEN)), {0x136, 0x136}, 0x77); // "Edelstein"
		} else {
			defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x206E), 0x1E, 0x2, {0x113, 0x82, 0x11C, 0x8D}, 0x1, {0x0, 0x0}, 0x77); // "Edelstein"
		}
		defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x2078), 0x1F, 0x2, {0x229, 0x136, 0x27F, 0x18F}, 0x1, {0x27E, 0x189}, 0x11); // "Ausgang"
	} else {
		if (c.g8(g_flags + flag::ROOM3A_HERO_LEDGE_POS) == 2) {
			defineHotspot(c, {}, codeStr(c, SEG, 0x2059), 0x12, 0x2, {0xC6, 0x2F, 0x27F, 0x18F}, 0x1, {0x0, 0x0}, 0x77); // " "
			defineHotspot(c, {}, codeStr(c, SEG, 0x2059), 0x13, 0x2, {0x80, 0x2F, 0xC6, 0x102}, 0x1, {0x0, 0x0}, 0x77); // " "
			defineHotspot(c, {}, codeStr(c, SEG, 0x2059), 0x14, 0x2, {0x0, 0x14F, 0xC6, 0x18F}, 0x1, {0x0, 0x0}, 0x77); // " "
			defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x205B), 0x15, 0x2, {0x0, 0x136, 0x32, 0x17D}, 0x1, {0x0, 0x0}, 0x11); // "Durchgang"
			defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x205B), 0x16, 0x2, {0x24E, 0xF1, 0x27F, 0x139}, 0x1, {0x0, 0x0}, 0xFF88); // "Durchgang"
			defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x205B), 0x17, 0x2, {0x7F, 0x113, 0xB1, 0x150}, 0x1, {0xC0, 0x14E}, 0x11); // "Durchgang"
			defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x205B), 0x18, 0x2, {0x0, 0xBE, 0x33, 0xF9}, 0x1, {0x2D, 0xF2}, 0x55); // "Durchgang"
			defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x205B), 0x19, 0x2, {0x22E, 0x94, 0x262, 0xD8}, 0x1, {0x0, 0x0}, 0x11); // "Durchgang"
			defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x2065), 0x1A, 0x2, {0x61, 0x8B, 0x82, 0xAE}, c.g8(g_flags + flag::ROOM3A_PYRAMID_A_UP), {0x0, 0x0}, 0x55); // "Pyramide"
			defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x2065), 0x1B, 0x2, {0x78, 0x15D, 0x9E, 0x17B}, c.g8(g_flags + flag::ROOM3A_PYRAMID_B_UP), {0x0, 0x0}, 0x77); // "Pyramide"
			defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x2065), 0x1C, 0x2, {0x1A4, 0x88, 0x1C3, 0xAC}, c.g8(g_flags + flag::ROOM3A_PYRAMID_C_UP), {0x0, 0x0}, 0x77); // "Pyramide"
			defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x205B), 0x1D, 0x2, {0x97, 0x89, 0xBE, 0xB0}, 0x1, {0x0, 0x0}, 0x77); // "Durchgang"
			if (c.g8(g_flags + flag::ROOM3A_GEM_REVEALED)) {
				defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x206E), 0x1E, 0x2, {0x13C, 0x130, 0x144, 0x138}, (!c.g8(g_flags + flag::ROOM3A_GEM_TAKEN)), {0x0, 0x0}, 0x77); // "Edelstein"
			} else {
				defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x206E), 0x1E, 0x2, {0x113, 0x82, 0x11C, 0x8D}, 0x1, {0x0, 0x0}, 0x77); // "Edelstein"
			}
			defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x2078), 0x1F, 0x2, {0x229, 0x1FE, 0x27F, 0x18F}, 0x1, {0x0, 0x0}, 0x33); // "Ausgang"
		} else {
			if (c.g8(g_flags + flag::ROOM3A_HERO_LEDGE_POS) == 3) {
				defineHotspot(c, {}, codeStr(c, SEG, 0x2059), 0x12, 0x2, {0x0, 0x2F, 0x88, 0x18F}, 0x1, {0x0, 0x0}, 0x77); // " "
				defineHotspot(c, {}, codeStr(c, SEG, 0x2059), 0x13, 0x2, {0x88, 0xF3, 0xB4, 0x18F}, 0x1, {0x0, 0x0}, 0x77); // " "
				defineHotspot(c, {}, codeStr(c, SEG, 0x2059), 0x14, 0x2, {0xB4, 0x2F, 0x27F, 0x18F}, 0x1, {0x0, 0x0}, 0x77); // " "
				defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x205B), 0x15, 0x2, {0x0, 0x136, 0x32, 0x17D}, 0x1, {0x0, 0x0}, 0x11); // "Durchgang"
				defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x205B), 0x16, 0x2, {0x24E, 0xF1, 0x27F, 0x139}, 0x1, {0x0, 0x0}, 0xFF88); // "Durchgang"
				defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x205B), 0x17, 0x2, {0x7F, 0x113, 0xB1, 0x150}, 0x1, {0x0, 0x0}, 0x11); // "Durchgang"
				defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x205B), 0x18, 0x2, {0x0, 0xBE, 0x33, 0xF9}, 0x1, {0x0, 0x0}, 0x11); // "Durchgang"
				defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x205B), 0x19, 0x2, {0x22E, 0x94, 0x262, 0xD8}, 0x1, {0x0, 0x0}, 0x55); // "Durchgang"
				defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::PRESS, 0x0}}, codeStr(c, SEG, 0x2065), 0x1A, 0x1, {0x61, 0x8B, 0x82, 0xAE}, c.g8(g_flags + flag::ROOM3A_PYRAMID_A_UP), {0x87, 0xB0}, 0x55); // "Pyramide"
				defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x2065), 0x1B, 0x2, {0x78, 0x15D, 0x9E, 0x17B}, c.g8(g_flags + flag::ROOM3A_PYRAMID_B_UP), {0x0, 0x0}, 0x77); // "Pyramide"
				defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x2065), 0x1C, 0x2, {0x1A4, 0x88, 0x1C3, 0xAC}, c.g8(g_flags + flag::ROOM3A_PYRAMID_C_UP), {0x0, 0x0}, 0x77); // "Pyramide"
				defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x205B), 0x1D, 0x2, {0x97, 0x89, 0xBE, 0xB0}, 0x1, {0xB2, 0xAF}, 0x11); // "Durchgang"
				if (c.g8(g_flags + flag::ROOM3A_GEM_REVEALED)) {
					defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x206E), 0x1E, 0x2, {0x13C, 0x130, 0x144, 0x138}, (!c.g8(g_flags + flag::ROOM3A_GEM_TAKEN)), {0x0, 0x0}, 0x77); // "Edelstein"
				} else {
					defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x206E), 0x1E, 0x2, {0x113, 0x82, 0x11C, 0x8D}, 0x1, {0x0, 0x0}, 0x77); // "Edelstein"
				}
				defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x2078), 0x1F, 0x2, {0x229, 0x1FE, 0x27F, 0x18F}, 0x1, {0x0, 0x0}, 0x33); // "Ausgang"
			} else {
				if (c.g8(g_flags + flag::ROOM3A_HERO_LEDGE_POS) == 4) {
					defineHotspot(c, {}, codeStr(c, SEG, 0x2059), 0x12, 0x2, {0x0, 0x2F, 0x1C8, 0x18F}, 0x1, {0x0, 0x0}, 0x33); // " "
					defineHotspot(c, {}, codeStr(c, SEG, 0x2059), 0x13, 0x2, {0x1C8, 0xF4, 0x27F, 0x18F}, 0x1, {0x0, 0x0}, 0x33); // " "
					defineHotspot(c, {}, codeStr(c, SEG, 0x2059), 0x14, 0x2, {0x276, 0x2F, 0x27F, 0x18F}, 0x1, {0x0, 0x0}, 0x33); // " "
					defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x205B), 0x15, 0x2, {0x0, 0x136, 0x32, 0x17D}, 0x1, {0x0, 0x0}, 0x33); // "Durchgang"
					defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x205B), 0x16, 0x2, {0x24E, 0xF1, 0x27F, 0x139}, 0x1, {0x0, 0x0}, 0x33); // "Durchgang"
					defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x205B), 0x17, 0x2, {0x7F, 0x113, 0xB1, 0x150}, 0x1, {0x0, 0x0}, 0x33); // "Durchgang"
					defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x205B), 0x18, 0x2, {0x0, 0xBE, 0x33, 0xF9}, 0x1, {0x0, 0x0}, 0x33); // "Durchgang"
					defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x205B), 0x19, 0x2, {0x22E, 0x94, 0x262, 0xD8}, 0x1, {0x26D, 0xCA}, 0x11); // "Durchgang"
					defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x2065), 0x1A, 0x2, {0x61, 0x8B, 0x82, 0xAE}, c.g8(g_flags + flag::ROOM3A_PYRAMID_A_UP), {0x0, 0x0}, 0x33); // "Pyramide"
					defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x2065), 0x1B, 0x2, {0x78, 0x15D, 0x9E, 0x17B}, c.g8(g_flags + flag::ROOM3A_PYRAMID_B_UP), {0x0, 0x0}, 0x33); // "Pyramide"
					defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::PRESS, 0x0}}, codeStr(c, SEG, 0x2065), 0x1C, 0x1, {0x1A4, 0x88, 0x1C3, 0xAC}, c.g8(g_flags + flag::ROOM3A_PYRAMID_C_UP), {0x1C7, 0xAE}, 0x55); // "Pyramide"
					defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x205B), 0x1D, 0x2, {0x97, 0x89, 0xBE, 0xB0}, 0x1, {0x0, 0x0}, 0x33); // "Durchgang"
					if (c.g8(g_flags + flag::ROOM3A_GEM_REVEALED)) {
						defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x206E), 0x1E, 0x2, {0x13C, 0x130, 0x144, 0x138}, (!c.g8(g_flags + flag::ROOM3A_GEM_TAKEN)), {0x0, 0x0}, 0x77); // "Edelstein"
					} else {
						defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x206E), 0x1E, 0x2, {0x113, 0x82, 0x11C, 0x8D}, 0x1, {0x0, 0x0}, 0x77); // "Edelstein"
					}
					defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x2078), 0x1F, 0x2, {0x229, 0x1FE, 0x27F, 0x18F}, 0x1, {0x0, 0x0}, 0x33); // "Ausgang"
				}
			}
		}
	}
	c.s16(g_depthBands, 0x3E7);
	c.s16(g_depthBands + 4, 0x17A);
	c.s16(g_depthBands + 8, 0x12E);
	c.s16(g_depthBands + 0xC, 0xFA);
	c.s16(g_depthBands + 0x10, 0x0);
	if (!c.g8(g_flags + flag::ROOM3A_PYRAMID_A_UP)) {
		placeAnim(c, {0x5F, 0x8A}, 0x9, resource(1, 3327350), 0x0);
	}
	if (!c.g8(g_flags + flag::ROOM3A_PYRAMID_B_UP)) {
		placeAnim(c, {0x75, 0x15B}, 0x9, resource(1, 3325322), 0x0);
	}
	if (!c.g8(g_flags + flag::ROOM3A_PYRAMID_C_UP)) {
		placeAnim(c, {0x1A2, 0x88}, 0x9, resource(1, 3328725), 0x0);
	}
	if (c.g8(g_flags + flag::ROOM3A_GEM_REVEALED)) {
		placeAnim(c, {0x116, 0x86}, 0x9, resource(1, 3325249), 0x0);
		if (!c.g8(g_flags + flag::ROOM3A_GEM_TAKEN)) {
			placeAnim(c, {0x13E, 0x133}, 0x9, resource(1, 3325295), 0x0);
		}
	}
	c.s16(g_scaleBands + 0xC, 0x0);
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	c.s8(g_drawMode, 0);
	c.s8(g_shadeZonesOn, 0);
}

// procedure Room3CaObjects   (14:0132), derived by tools/derive_setup.py
void Room3CaObjects(Ctx &c) {
	constexpr int SEG = 14;
	if (c.argB(6)) {
		spriteSetLoad(c, c.ds(g_objects + 4 * obj::SIZE), resource(1, 1967276), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 5 * obj::SIZE), resource(1, 1969254), 0x0);
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			if (c.g8(g_prevRoom) != room::R16_BARRACKS_YARD) {
				if (c.g8(g_prevRoom) != room::R0B_PRISON_CORRIDOR_FRONT) {
					objectInit(c, c.ds(g_hero), {0x88, 0x12A}, 0x1451F, 0x22, 0x4, 0x4, 0x1, 0x0);
				} else {
					objectInit(c, c.ds(g_hero), {0x20A, 0x14E}, 0x1451F, 0x44, 0x4, 0x4, 0x0, 0x0);
					seqSetup1(c, {0x108, 0x94}, resource(9, 5178149), 0x5, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x1);
					startDialog(c, dlg::KEY_BOX_OFFICER_CAUGHT, 0x10, 0x1, 0x0, 0x0, 0x0, 0x0);
				}
			} else {
				objectInit(c, c.ds(g_hero), {0x88, 0x12A}, 0x1451F, 0x22, 0x4, 0x4, 0x1, 0x0);
				if (c.g8(g_flags + flag::HAS_KEY_BLUE)) {
					seqSetup1(c, {0x0, 0x0}, resource(9, 1766004), 0x6, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
					seqHeroExit(c, {0x88, 0x145}, 0x22, {0x0, 0x0}, 0x0, 0x1);
					startDialog(c, dlg::KEY_BOX_OFFICER_CAUGHT, 0x11, 0x1, 0x0, 0x0, 0x0, 0x0);
				}
			}
		}
		objectInit(c, c.ds(g_objects + 4 * obj::SIZE), {0x144, 0xCC}, 0x0, 0x1, 0x9, 0x4, 0x1, 0x1);
		objectInit(c, c.ds(g_objects + 5 * obj::SIZE), {0x23, 0xD7}, 0x0, 0x1, 0x9, 0x4, 0x1, 0x1);
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 4 * obj::SIZE)).w(0x1).w(0xFFFF)); // ObjectSetLoopAnim
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 5 * obj::SIZE)).w(0x1).w(0xFFFF)); // ObjectSetLoopAnim
		if (c.g8(g_prevRoom) != room::R16_BARRACKS_YARD) {
			c.s8(g_firstRoom, 1);
		}
		if (c.g8(g_firstRoom)) {
			if (c.g8(g_musicType) != 1) {
				if (c.g8(g_musicType) != 3) {
					if (c.g8(g_musicType) != 5) {
						if (c.g8(g_musicType) == 2) {
							musicLoad(c, 0x1, resource(5, 255023));
							musicLoad(c, 0x2, resource(5, 74475));
						} else {
							if (c.g8(g_musicType) == 4) {
								musicLoad(c, 0x1, resource(5, 255023));
								musicLoad(c, 0x2, resource(5, 74475));
							}
						}
					} else {
						musicLoad(c, 0x1, resource(5, 255023));
						musicLoad(c, 0x2, resource(5, 74475));
					}
				} else {
					musicLoad(c, 0x1, resource(5, 540982));
					musicLoad(c, 0x2, resource(5, 366715));
				}
			} else {
				musicLoad(c, 0x1, resource(5, 1093576));
				musicLoad(c, 0x2, resource(5, 980628));
			}
			c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
		} else {
			if (c.g8(g_justLoaded)) {
				if (c.g8(g_musicType) != 1) {
					if (c.g8(g_musicType) != 3) {
						if (c.g8(g_musicType) != 5) {
							if (c.g8(g_musicType) == 2) {
								musicLoad(c, 0x1, resource(5, 255023));
								musicLoad(c, 0x2, resource(5, 74475));
							} else {
								if (c.g8(g_musicType) == 4) {
									musicLoad(c, 0x1, resource(5, 255023));
									musicLoad(c, 0x2, resource(5, 74475));
								}
							}
						} else {
							musicLoad(c, 0x1, resource(5, 255023));
							musicLoad(c, 0x2, resource(5, 74475));
						}
					} else {
						musicLoad(c, 0x1, resource(5, 540982));
						musicLoad(c, 0x2, resource(5, 366715));
					}
				} else {
					musicLoad(c, 0x1, resource(5, 1093576));
					musicLoad(c, 0x2, resource(5, 980628));
				}
				c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
			}
		}
		sampleLoad(c, 0x1, resource(5, 1199906), 0x2B67);
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0002), 0x12, 0x1, {0xC7, 0xAD, 0xE5, 0xD3}, 0x1, {0xD6, 0x12C}, 0x77);
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0011), 0x13, 0x1, {0xD7, 0xB4, 0xE1, 0xC1}, 0x1, {0xD6, 0x12C}, 0x77); // "Dienstplan"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x001C), 0x14, 0x1, {0xD8, 0xC3, 0xE1, 0xCE}, 0x1, {0xD6, 0x12C}, 0x77); // "Urlaubsplan"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0028), 0x15, 0x1, {0xCB, 0xBB, 0xD6, 0xC3}, 0x1, {0xD6, 0x12C}, 0x77); // "Zellenbelegungsplan"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x003C), 0x16, 0x1, {0x1B1, 0xB5, 0x1D6, 0xFB}, 0x1, {0x1BD, 0x145}, 0x77); // "Schlüsselkasten"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x004C), 0x17, 0x1, {0xCC, 0xC5, 0xD7, 0xCD}, 0x1, {0xD6, 0x12C}, 0x77); // "Frachtpläne"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x0058), 0x18, 0x1, {0x1B6, 0xD0, 0x1BD, 0xDC}, 0x1, {0x1BD, 0x145}, 0x77); // "weißer Schlüssel"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x0069), 0x19, 0x1, {0x1C0, 0xCE, 0x1C7, 0xDB}, 0x1, {0x1BD, 0x145}, 0x77); // "grüner Schlüssel"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x007A), 0x1A, 0x1, {0x1CB, 0xCD, 0x1D2, 0xDA}, 0x1, {0x1BD, 0x145}, 0x77); // "roter Schlüssel"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x008A), 0x1B, 0x1, {0x1B5, 0xDF, 0x1BC, 0xEB}, 0x1, {0x1BD, 0x145}, 0x77); // "gelber Schlüssel"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x009B), 0x1C, 0x1, {0x1C0, 0xDE, 0x1C7, 0xEB}, 0x1, {0x1BD, 0x145}, 0x77); // "schwarzer Schlüssel"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x00AF), 0x1D, 0x1, {0x1CC, 0xDF, 0x1D3, 0xEB}, 0x1, {0x1BD, 0x145}, 0x77); // "oranger Schlüssel"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x00C1), 0x1E, 0x1, {0x1B6, 0xEE, 0x1BC, 0xFA}, 0x1, {0x1BD, 0x145}, 0x77); // "brauner Schlüssel"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x00D3), 0x1F, 0x1, {0x1C0, 0xEE, 0x1C7, 0xFA}, 0x1, {0x1BD, 0x145}, 0x77); // "blauer Schlüssel"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x00E4), 0x20, 0x1, {0x1CB, 0xEE, 0x1D2, 0xFA}, 0x1, {0x1BD, 0x145}, 0x77); // "grauer Schlüssel"
	if (c.g8(g_flags + flag::ROOM3C_DRAWER1_OPEN)) {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::CLOSE, 0x0}}, codeStr(c, SEG, 0x00F5), 0x21, 0x1, {0x1AB, 0xFC, 0x1CF, 0x111}, 0x1, {0x1BD, 0x145}, 0x77); // "Schublade"
	} else {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::OPEN, 0x0}}, codeStr(c, SEG, 0x00F5), 0x21, 0x1, {0x1AB, 0xFC, 0x1CF, 0x111}, 0x1, {0x1BD, 0x145}, 0x77); // "Schublade"
	}
	if (c.g8(g_flags + flag::ROOM3C_DRAWER2_OPEN)) {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::CLOSE, 0x0}}, codeStr(c, SEG, 0x00F5), 0x22, 0x1, {0x1AB, 0x112, 0x1CF, 0x128}, 0x1, {0x1BD, 0x145}, 0x77); // "Schublade"
	} else {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::OPEN, 0x0}}, codeStr(c, SEG, 0x00F5), 0x22, 0x1, {0x1AB, 0x112, 0x1CF, 0x128}, 0x1, {0x1BD, 0x145}, 0x77); // "Schublade"
	}
	if (c.g8(g_flags + flag::ROOM3C_DRAWER3_OPEN)) {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::CLOSE, 0x0}}, codeStr(c, SEG, 0x00F5), 0x23, 0x1, {0x1AB, 0x128, 0x1CF, 0x13E}, 0x1, {0x1BD, 0x145}, 0x77); // "Schublade"
	} else {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::OPEN, 0x0}}, codeStr(c, SEG, 0x00F5), 0x23, 0x1, {0x1AB, 0x128, 0x1CF, 0x13E}, 0x1, {0x1BD, 0x145}, 0x77); // "Schublade"
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x00FF), 0x24, 0x1, {0x1BE, 0x12C, 0x1CE, 0x130}, (c.g8(g_flags + flag::ROOM3C_DRAWER3_OPEN) && c.g8(g_flags + flag::ROOM3C_LEAVE_PASS_IN_DRAWER)), {0x1BD, 0x145}, 0x77); // "Urlaubsschein"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TALK_TO, 0x0}}, codeStr(c, SEG, 0x010D), 0x25, 0x1, {0x13F, 0xCD, 0x160, 0xF4}, 0x1, {0x117, 0x145}, 0xFF88); // "Drakkenoffzier"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x011C), 0x26, 0x1, {0x19, 0xD1, 0x3B, 0xFE}, 0x1, {0x93, 0x145}, 0x66); // "Soldat"
	defineHotspot(c, {}, codeStr(c, SEG, 0x0123), 0x27, 0x1, {0x71, 0xB3, 0xB1, 0x128}, 0x1, {0x88, 0x12A}, 0x66); // "Ausgang"
	defineHotspot(c, {}, codeStr(c, SEG, 0x012B), 0x28, 0x1, {0x1FF, 0xAA, 0x243, 0x145}, 0x1, {0x202, 0x14B}, 0xFF88); // "Keller"
	c.s16(g_depthBands + 4, 0x3E7);
	c.s16(g_depthBands + 8, 0x0);
	c.s16(g_scaleBands + 4, 0x0);
	c.s16(g_scaleBands + 2, 0x122);
	c.s16(g_scaleBands, 0x144);
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	c.s8(g_drawMode, 0);
	if (c.g8(g_flags + flag::HAS_KEY_WHITE)) {
		placeAnim(c, {0x1B5, 0xCE}, 0x9, resource(1, 2268657), 0x18);
	}
	if (c.g8(g_flags + flag::HAS_KEY_GREEN)) {
		placeAnim(c, {0x1C0, 0xCD}, 0x9, resource(1, 2268991), 0x19);
	}
	if (c.g8(g_flags + flag::HAS_KEY_RED)) {
		placeAnim(c, {0x1CA, 0xCD}, 0x9, resource(1, 2269325), 0x1A);
	}
	if (c.g8(g_flags + flag::HAS_KEY_YELLOW)) {
		placeAnim(c, {0x1B4, 0xDD}, 0x9, resource(1, 2269659), 0x1B);
	}
	if (c.g8(g_flags + flag::HAS_KEY_BLACK)) {
		placeAnim(c, {0x1BF, 0xDD}, 0x9, resource(1, 2269993), 0x1C);
	}
	if (c.g8(g_flags + flag::HAS_KEY_ORANGE)) {
		placeAnim(c, {0x1CB, 0xDD}, 0x9, resource(1, 2270327), 0x1D);
	}
	if (c.g8(g_flags + flag::HAS_KEY_BROWN)) {
		placeAnim(c, {0x1B4, 0xEC}, 0x9, resource(1, 2270661), 0x1E);
	}
	if (c.g8(g_flags + flag::HAS_KEY_BLUE)) {
		placeAnim(c, {0x1C0, 0xEC}, 0x9, resource(1, 2270995), 0x1F);
	}
	if (c.g8(g_flags + flag::HAS_KEY_GREY)) {
		placeAnim(c, {0x1CB, 0xEC}, 0x9, resource(1, 2271329), 0x20);
	}
	if (c.g8(g_flags + flag::ROOM3C_DRAWER1_OPEN)) {
		placeAnim(c, {0x19C, 0xFC}, 0x9, resource(1, 2279889), 0x0);
	}
	if (c.g8(g_flags + flag::ROOM3C_DRAWER2_OPEN)) {
		placeAnim(c, {0x19C, 0x10F}, 0x9, resource(1, 2277327), 0x0);
	}
	if (c.g8(g_flags + flag::ROOM3C_DRAWER3_OPEN)) {
		if (c.g8(g_flags + flag::ROOM3C_LEAVE_PASS_IN_DRAWER)) {
			placeAnim(c, {0x19C, 0x126}, 0x9, resource(1, 2273130), 0x0);
		} else {
			placeAnim(c, {0x19C, 0x126}, 0x9, resource(1, 2274547), 0x0);
		}
	}
	c.s8(g_flags + flag::ROOM3C_REACHED, 1);
	if (!c.g8(g_flags + flag::ROOM3C_FIRST_ENTRY_INIT_DONE)) {
		c.s8(g_flags + flag::ROOM3C_FIRST_ENTRY_INIT_DONE, 1);
		c.s8(g_flags + flag::CELL101_DOOR_CLOSED, 1);
		c.s8(g_flags + flag::CELL102_DOOR_CLOSED, 1);
		c.s8(g_flags + flag::CELL103_DOOR_CLOSED, 1);
		c.s8(g_flags + flag::CELL201_DOOR_CLOSED, 1);
		c.s8(g_flags + flag::CELL202_DOOR_CLOSED, 1);
		c.s8(g_flags + flag::CELL203_DOOR_CLOSED, 1);
		c.s8(g_flags + flag::BLOCK2_EXIT_DOOR_CLOSED, 1);
	}
}

// procedure Room3CbObjects   (15:0C86), derived by tools/derive_setup.py
void Room3CbObjects(Ctx &c) {
	constexpr int SEG = 15;
	if (c.argB(6)) {
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			if (c.g8(g_prevRoom) != room::R16_BARRACKS_YARD) {
				if (c.g8(g_prevRoom) != room::R0B_PRISON_CORRIDOR_FRONT) {
					objectInit(c, c.ds(g_hero), {0x88, 0x12A}, 0x1451F, 0x22, 0x4, 0x4, 0x1, 0x0);
				} else {
					objectInit(c, c.ds(g_hero), {0x20A, 0x14E}, 0x1451F, 0x44, 0x4, 0x4, 0x0, 0x0);
					seqSetup1(c, {0x108, 0x94}, resource(9, 5178149), 0x5, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x1);
				}
			} else {
				objectInit(c, c.ds(g_hero), {0x88, 0x12A}, 0x1451F, 0x22, 0x4, 0x4, 0x1, 0x0);
			}
		}
		if (c.g8(g_prevRoom) != room::R16_BARRACKS_YARD) {
			c.s8(g_firstRoom, 1);
		}
		if (c.g8(g_firstRoom)) {
			if (c.g8(g_musicType) != 1) {
				if (c.g8(g_musicType) != 3) {
					if (c.g8(g_musicType) != 5) {
						if (c.g8(g_musicType) == 2) {
							musicLoad(c, 0x1, resource(5, 255023));
							musicLoad(c, 0x2, resource(5, 74475));
						} else {
							if (c.g8(g_musicType) == 4) {
								musicLoad(c, 0x1, resource(5, 255023));
								musicLoad(c, 0x2, resource(5, 74475));
							}
						}
					} else {
						musicLoad(c, 0x1, resource(5, 255023));
						musicLoad(c, 0x2, resource(5, 74475));
					}
				} else {
					musicLoad(c, 0x1, resource(5, 540982));
					musicLoad(c, 0x2, resource(5, 366715));
				}
			} else {
				musicLoad(c, 0x1, resource(5, 1093576));
				musicLoad(c, 0x2, resource(5, 980628));
			}
			c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
		} else {
			if (c.g8(g_justLoaded)) {
				if (c.g8(g_musicType) != 1) {
					if (c.g8(g_musicType) != 3) {
						if (c.g8(g_musicType) != 5) {
							if (c.g8(g_musicType) == 2) {
								musicLoad(c, 0x1, resource(5, 255023));
								musicLoad(c, 0x2, resource(5, 74475));
							} else {
								if (c.g8(g_musicType) == 4) {
									musicLoad(c, 0x1, resource(5, 255023));
									musicLoad(c, 0x2, resource(5, 74475));
								}
							}
						} else {
							musicLoad(c, 0x1, resource(5, 255023));
							musicLoad(c, 0x2, resource(5, 74475));
						}
					} else {
						musicLoad(c, 0x1, resource(5, 540982));
						musicLoad(c, 0x2, resource(5, 366715));
					}
				} else {
					musicLoad(c, 0x1, resource(5, 1093576));
					musicLoad(c, 0x2, resource(5, 980628));
				}
				c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
			}
		}
		sampleLoad(c, 0x1, resource(5, 1199906), 0x2B67);
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0B55), 0x12, 0x1, {0xC7, 0xAD, 0xE5, 0xD3}, 0x1, {0xD6, 0x12C}, 0x77); // "Anschlagebrett"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0B64), 0x13, 0x1, {0xD7, 0xB4, 0xE1, 0xC1}, 0x1, {0xD6, 0x12C}, 0x77); // "Dienstplan"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0B6F), 0x14, 0x1, {0xD8, 0xC3, 0xE1, 0xCE}, 0x1, {0xD6, 0x12C}, 0x77); // "Urlaubsplan"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0B7B), 0x15, 0x1, {0xCB, 0xBB, 0xD6, 0xC3}, 0x1, {0xD6, 0x12C}, 0x77); // "Zellenbelegungsplan"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0B8F), 0x16, 0x1, {0x1B1, 0xB5, 0x1D6, 0xFB}, 0x1, {0x1BD, 0x145}, 0x77); // "Schlüsselkasten"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0B9F), 0x17, 0x1, {0xCC, 0xC5, 0xD7, 0xCD}, 0x1, {0xD6, 0x12C}, 0x77); // "Frachtpläne"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x0BAB), 0x18, 0x1, {0x1B6, 0xD0, 0x1BD, 0xDC}, 0x1, {0x1BD, 0x145}, 0x77); // "weißer Schlüssel"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x0BBC), 0x19, 0x1, {0x1C0, 0xCE, 0x1C7, 0xDB}, 0x1, {0x1BD, 0x145}, 0x77); // "grüner Schlüssel"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x0BCD), 0x1A, 0x1, {0x1CB, 0xCD, 0x1D2, 0xDA}, 0x1, {0x1BD, 0x145}, 0x77); // "roter Schlüssel"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x0BDD), 0x1B, 0x1, {0x1B5, 0xDF, 0x1BC, 0xEB}, 0x1, {0x1BD, 0x145}, 0x77); // "gelber Schlüssel"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x0BEE), 0x1C, 0x1, {0x1C0, 0xDE, 0x1C7, 0xEB}, 0x1, {0x1BD, 0x145}, 0x77); // "schwarzer Schlüssel"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x0C02), 0x1D, 0x1, {0x1CC, 0xDF, 0x1D3, 0xEB}, 0x1, {0x1BD, 0x145}, 0x77); // "oranger Schlüssel"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x0C14), 0x1E, 0x1, {0x1B6, 0xEE, 0x1BC, 0xFA}, 0x1, {0x1BD, 0x145}, 0x77); // "brauner Schlüssel"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x0C26), 0x1F, 0x1, {0x1C0, 0xEE, 0x1C7, 0xFA}, 0x1, {0x1BD, 0x145}, 0x77); // "blauer Schlüssel"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x0C37), 0x20, 0x1, {0x1CB, 0xEE, 0x1D2, 0xFA}, 0x1, {0x1BD, 0x145}, 0x77); // "grauer Schlüssel"
	if (c.g8(g_flags + flag::ROOM3C_DRAWER1_OPEN)) {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::CLOSE, 0x0}}, codeStr(c, SEG, 0x0C48), 0x21, 0x1, {0x1AB, 0xFC, 0x1CF, 0x111}, 0x1, {0x1BD, 0x145}, 0x77); // "Schublade"
	} else {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::OPEN, 0x0}}, codeStr(c, SEG, 0x0C48), 0x21, 0x1, {0x1AB, 0xFC, 0x1CF, 0x111}, 0x1, {0x1BD, 0x145}, 0x77); // "Schublade"
	}
	if (c.g8(g_flags + flag::ROOM3C_DRAWER2_OPEN)) {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::CLOSE, 0x0}}, codeStr(c, SEG, 0x0C48), 0x22, 0x1, {0x1AB, 0x112, 0x1CF, 0x128}, 0x1, {0x1BD, 0x145}, 0x77); // "Schublade"
	} else {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::OPEN, 0x0}}, codeStr(c, SEG, 0x0C48), 0x22, 0x1, {0x1AB, 0x112, 0x1CF, 0x128}, 0x1, {0x1BD, 0x145}, 0x77); // "Schublade"
	}
	if (c.g8(g_flags + flag::ROOM3C_DRAWER3_OPEN)) {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::CLOSE, 0x0}}, codeStr(c, SEG, 0x0C48), 0x23, 0x1, {0x1AB, 0x128, 0x1CF, 0x13E}, 0x1, {0x1BD, 0x145}, 0x77); // "Schublade"
	} else {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::OPEN, 0x0}}, codeStr(c, SEG, 0x0C48), 0x23, 0x1, {0x1AB, 0x128, 0x1CF, 0x13E}, 0x1, {0x1BD, 0x145}, 0x77); // "Schublade"
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x0C52), 0x24, 0x1, {0x1BE, 0x12C, 0x1CE, 0x130}, (c.g8(g_flags + flag::ROOM3C_DRAWER3_OPEN) && c.g8(g_flags + flag::ROOM3C_LEAVE_PASS_IN_DRAWER)), {0x1BD, 0x145}, 0x77); // "Urlaubsschein"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TALK_TO, 0x0}}, codeStr(c, SEG, 0x0C60), 0x25, 0x1, {0x1BE, 0x116, 0x1CE, 0x119}, 0x0, {0x1BD, 0x145}, 0x77); // "Drakkenoffizier"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0C70), 0x26, 0x1, {0x1BE, 0x116, 0x1CE, 0x119}, 0x0, {0x1BD, 0x145}, 0x77); // "Soldat"
	defineHotspot(c, {}, codeStr(c, SEG, 0x0C77), 0x27, 0x1, {0x71, 0xB3, 0xB1, 0x128}, 0x1, {0x88, 0x12A}, 0x66); // "Ausgang"
	defineHotspot(c, {}, codeStr(c, SEG, 0x0C7F), 0x28, 0x1, {0x1FF, 0xAA, 0x243, 0x145}, 0x1, {0x202, 0x14B}, 0xFF88); // "Keller"
	c.s16(g_depthBands + 4, 0x3E7);
	c.s16(g_depthBands + 8, 0x0);
	c.s16(g_scaleBands + 4, 0x0);
	c.s16(g_scaleBands + 2, 0x122);
	c.s16(g_scaleBands, 0x144);
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	c.s8(g_drawMode, 0);
	if (c.g8(g_flags + flag::HAS_KEY_WHITE)) {
		placeAnim(c, {0x1B5, 0xCE}, 0x9, resource(1, 2268657), 0x18);
	}
	if (c.g8(g_flags + flag::HAS_KEY_GREEN)) {
		placeAnim(c, {0x1C0, 0xCD}, 0x9, resource(1, 2268991), 0x19);
	}
	if (c.g8(g_flags + flag::HAS_KEY_RED)) {
		placeAnim(c, {0x1CA, 0xCD}, 0x9, resource(1, 2269325), 0x1A);
	}
	if (c.g8(g_flags + flag::HAS_KEY_YELLOW)) {
		placeAnim(c, {0x1B4, 0xDD}, 0x9, resource(1, 2269659), 0x1B);
	}
	if (c.g8(g_flags + flag::HAS_KEY_BLACK)) {
		placeAnim(c, {0x1BF, 0xDD}, 0x9, resource(1, 2269993), 0x1C);
	}
	if (c.g8(g_flags + flag::HAS_KEY_ORANGE)) {
		placeAnim(c, {0x1CB, 0xDD}, 0x9, resource(1, 2270327), 0x1D);
	}
	if (c.g8(g_flags + flag::HAS_KEY_BROWN)) {
		placeAnim(c, {0x1B4, 0xEC}, 0x9, resource(1, 2270661), 0x1E);
	}
	if (c.g8(g_flags + flag::HAS_KEY_BLUE)) {
		placeAnim(c, {0x1C0, 0xEC}, 0x9, resource(1, 2270995), 0x1F);
	}
	if (c.g8(g_flags + flag::HAS_KEY_GREY)) {
		placeAnim(c, {0x1CB, 0xEC}, 0x9, resource(1, 2271329), 0x20);
	}
	if (c.g8(g_flags + flag::ROOM3C_DRAWER1_OPEN)) {
		placeAnim(c, {0x19C, 0xFC}, 0x9, resource(1, 2279889), 0x0);
	}
	if (c.g8(g_flags + flag::ROOM3C_DRAWER2_OPEN)) {
		placeAnim(c, {0x19C, 0x10F}, 0x9, resource(1, 2277327), 0x0);
	}
	if (c.g8(g_flags + flag::ROOM3C_DRAWER3_OPEN)) {
		if (c.g8(g_flags + flag::ROOM3C_LEAVE_PASS_IN_DRAWER)) {
			placeAnim(c, {0x19C, 0x126}, 0x9, resource(1, 2273130), 0x0);
		} else {
			placeAnim(c, {0x19C, 0x126}, 0x9, resource(1, 2274547), 0x0);
		}
	}
	c.s8(g_flags + flag::ROOM3C_REACHED, 1);
	if (!c.g8(g_flags + flag::ROOM3C_FIRST_ENTRY_INIT_DONE)) {
		c.s8(g_flags + flag::ROOM3C_FIRST_ENTRY_INIT_DONE, 1);
		c.s8(g_flags + flag::CELL101_DOOR_CLOSED, 1);
		c.s8(g_flags + flag::CELL102_DOOR_CLOSED, 1);
		c.s8(g_flags + flag::CELL103_DOOR_CLOSED, 1);
		c.s8(g_flags + flag::CELL201_DOOR_CLOSED, 1);
		c.s8(g_flags + flag::CELL202_DOOR_CLOSED, 1);
		c.s8(g_flags + flag::CELL203_DOOR_CLOSED, 1);
		c.s8(g_flags + flag::BLOCK2_EXIT_DOOR_CLOSED, 1);
	}
}

// procedure Room3EObjects   (15:376D), derived by tools/derive_setup.py
void Room3EObjects(Ctx &c) {
	constexpr int SEG = 15;
	if (c.argB(6)) {
		spriteSetLoad(c, c.ds(g_objects + 4 * obj::SIZE), resource(1, 916394), 0x0);
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			objectInit(c, c.ds(g_hero), {0xCB, 0x12E}, 0x1451F, 0x11, 0x4, 0x4, 0x0, 0x0);
		}
		objectInit(c, c.ds(g_objects + 4 * obj::SIZE), {0x1AF, 0xB2}, 0x0, 0x1, 0x9, 0x4, 0x1, 0x1);
		c.callFar(24, 0x4D6B, Args().p(c.ds(g_objects + 4 * obj::SIZE)).w(0x3).w(0x23)); // ObjectSetAnimMode8
		c.s8(g_hero + obj::LAYER, 255);
		if (c.g8(g_firstRoom)) {
			if (c.g8(g_musicType) != 1) {
				if (c.g8(g_musicType) != 3) {
					if (c.g8(g_musicType) != 5) {
						if (c.g8(g_musicType) == 2) {
							musicLoad(c, 0x1, resource(5, 268316));
							musicLoad(c, 0x2, RES_NONE);
						} else {
							if (c.g8(g_musicType) == 4) {
								musicLoad(c, 0x1, resource(5, 268316));
								musicLoad(c, 0x2, RES_NONE);
							}
						}
					} else {
						musicLoad(c, 0x1, resource(5, 268316));
						musicLoad(c, 0x2, RES_NONE);
					}
				} else {
					musicLoad(c, 0x1, resource(5, 554227));
					musicLoad(c, 0x2, RES_NONE);
				}
			} else {
				musicLoad(c, 0x1, resource(5, 1110758));
				musicLoad(c, 0x2, RES_NONE);
			}
			c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
		} else {
			if (c.g8(g_justLoaded)) {
				if (c.g8(g_musicType) != 1) {
					if (c.g8(g_musicType) != 3) {
						if (c.g8(g_musicType) != 5) {
							if (c.g8(g_musicType) == 2) {
								musicLoad(c, 0x1, resource(5, 268316));
								musicLoad(c, 0x2, RES_NONE);
							} else {
								if (c.g8(g_musicType) == 4) {
									musicLoad(c, 0x1, resource(5, 268316));
									musicLoad(c, 0x2, RES_NONE);
								}
							}
						} else {
							musicLoad(c, 0x1, resource(5, 268316));
							musicLoad(c, 0x2, RES_NONE);
						}
					} else {
						musicLoad(c, 0x1, resource(5, 554227));
						musicLoad(c, 0x2, RES_NONE);
					}
				} else {
					musicLoad(c, 0x1, resource(5, 1110758));
					musicLoad(c, 0x2, RES_NONE);
				}
				c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
			}
		}
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x374D), 0x12, 0x1, {0x0, 0x130, 0x27F, 0x18F}, 0x1, {0xCB, 0x12E}, 0x11); // "Laderaum"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::OPEN, 0x4}, {verb::KNOCK_2, 0x1}}, codeStr(c, SEG, 0x3756), 0x13, 0x1, {0x96, 0x7D, 0x1F5, 0x12D}, 0x1, {0xCB, 0x12E}, 0x11); // "Tür"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x375A), 0x14, 0x1, {0x0, 0xFD, 0x11F, 0x18F}, 0x1, {0xCB, 0x12E}, 0x11); // "Holzkisten"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TALK_TO, 0x0}}, codeStr(c, SEG, 0x3765), 0x15, 0x1, {0x1AB, 0xB4, 0x202, 0x135}, 0x1, {0xCB, 0x12E}, 0x11); // "Mädchen"
	c.s16(g_depthBands + 4, 0x3E7);
	c.s16(g_depthBands + 8, 0x0);
	c.s16(g_scaleBands, 0x0);
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	c.s8(g_drawMode, 0);
}

// procedure Room18Objects   (15:3205), derived by tools/derive_setup.py
void Room18Objects(Ctx &c) {
	constexpr int SEG = 15;
	if (c.argB(6)) {
		spriteSetLoad(c, c.ds(g_objects + 4 * obj::SIZE), resource(1, 1815855), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 5 * obj::SIZE), resource(1, 1955078), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 6 * obj::SIZE), resource(1, 1944874), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 7 * obj::SIZE), resource(1, 1965855), 0x0);
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			if (c.g8(g_prevRoom) != room::R19_MARKET_SQUARE) {
				objectInit(c, c.ds(g_hero), {0x113, 0x14B}, 0x1451F, 0x22, 0x6, 0x4, 0x0, 0x0);
				seqSetup1(c, {0x45, 0xCF}, resource(9, 261913), 0x6, 0x0, 0x1, {0xA2, 0x115}, 0x9, resource(1, 1932221), 0x0, 0x0, 0x0, 0x1);
				seqAfterStates(c, {0x5, 0x1}, {0x6, 0x1}, {0x2, 0x0});
				placeAnim(c, {0xA2, 0x115}, 0x9, resource(1, 1928014), 0x0);
				c.s8(g_flags + flag::ROOM18_LANDED_BY_DRAGON_SEQ, 1);
				c.s8(g_flags + flag::ROOM18_SUSI_WAITING_OUTSIDE, 1);
			} else {
				objectInit(c, c.ds(g_hero), {0x250, 0x16D}, 0x1451F, 0x44, 0x6, 0x4, 0x1, 0x0);
			}
		}
		objectInit(c, c.ds(g_objects + 4 * obj::SIZE), {0x90, 0xF7}, 0x0, 0x1, 0x9, 0x4, 0x1, 0x1);
		objectInit(c, c.ds(g_objects + 5 * obj::SIZE), {0xA2, 0x115}, 0x0, 0x1, 0x9, 0x4, 0x0, 0x1);
		objectInit(c, c.ds(g_objects + 6 * obj::SIZE), {0xCF, 0x135}, 0x0, 0x1, 0x9, 0x4, 0x0, 0x1);
		objectInit(c, c.ds(g_objects + 7 * obj::SIZE), {0x118, 0x11D}, 0x0, 0x1, 0x9, 0x4, 0x0, 0x1);
		c.s8(g_objects + 7 * obj::SIZE + obj::LAYER, 255);
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 4 * obj::SIZE)).w(0x4).w(0x2)); // ObjectSetLoopAnim
		c.callFar(24, 0x4DFD, Args().w(0x1).w(0x96).w(0x1).w(0x2).w(0x3).w(0x4).w(0x5).w(0x5).w(0x5).w(0x5).w(0x5).w(0x5).w(0x5).w(0x5).w(0x5).w(0x5).w(0x5).w(0x5).w(0x4).w(0x3).w(0x2).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(c.ds(g_objects + 5 * obj::SIZE)).w(0x2)); // ObjectSetRandomSequence
		c.callFar(24, 0x4DFD, Args().w(0x2).w(0x96).w(0x1).w(0x2).w(0x2).w(0x3).w(0x3).w(0x3).w(0x4).w(0x5).w(0x6).w(0x7).w(0x8).w(0x9).w(0xA).w(0xB).w(0xC).w(0xC).w(0xC).w(0xD).w(0xE).w(0xE).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(c.ds(g_objects + 6 * obj::SIZE)).w(0x2)); // ObjectSetRandomSequence
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 7 * obj::SIZE)).w(0x1).w(0xFFFF)); // ObjectSetLoopAnim
		if (c.g8(g_prevRoom) != room::R19_MARKET_SQUARE) {
			c.s8(g_firstRoom, 1);
		}
		if (c.g8(g_firstRoom)) {
			if (c.g8(g_musicType) != 1) {
				if (c.g8(g_musicType) != 3) {
					if (c.g8(g_musicType) != 5) {
						if (c.g8(g_musicType) == 2) {
							musicLoad(c, 0x1, resource(5, 39410));
							musicLoad(c, 0x2, resource(5, 290861));
						} else {
							if (c.g8(g_musicType) == 4) {
								musicLoad(c, 0x1, resource(5, 39410));
								musicLoad(c, 0x2, resource(5, 290861));
							}
						}
					} else {
						musicLoad(c, 0x1, resource(5, 39410));
						musicLoad(c, 0x2, resource(5, 290861));
					}
				} else {
					musicLoad(c, 0x1, resource(5, 331763));
					musicLoad(c, 0x2, resource(5, 576824));
				}
			} else {
				musicLoad(c, 0x1, resource(5, 935894));
				musicLoad(c, 0x2, resource(5, 1162684));
			}
			c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
		} else {
			if (c.g8(g_justLoaded)) {
				if (c.g8(g_musicType) != 1) {
					if (c.g8(g_musicType) != 3) {
						if (c.g8(g_musicType) != 5) {
							if (c.g8(g_musicType) == 2) {
								musicLoad(c, 0x1, resource(5, 39410));
								musicLoad(c, 0x2, resource(5, 290861));
							} else {
								if (c.g8(g_musicType) == 4) {
									musicLoad(c, 0x1, resource(5, 39410));
									musicLoad(c, 0x2, resource(5, 290861));
								}
							}
						} else {
							musicLoad(c, 0x1, resource(5, 39410));
							musicLoad(c, 0x2, resource(5, 290861));
						}
					} else {
						musicLoad(c, 0x1, resource(5, 331763));
						musicLoad(c, 0x2, resource(5, 576824));
					}
				} else {
					musicLoad(c, 0x1, resource(5, 935894));
					musicLoad(c, 0x2, resource(5, 1162684));
				}
				c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
			}
		}
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x31D3), 0x12, 0x2, {0x83, 0x112, 0xCE, 0x12E}, 0x1, {0xAF, 0x14D}, 0x77); // "Stallungen"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x4}}, codeStr(c, SEG, 0x31DE), 0x13, 0x1, {0x155, 0x132, 0x1B6, 0x173}, 0x1, {0x149, 0x17C}, 0xFF88); // "Frachtgut"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x31E8), 0x14, 0x1, {0x21B, 0xBB, 0x27B, 0x167}, 0x1, {0x250, 0x16D}, 0xFF88); // "Marktplatz"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TALK_TO, 0x0}}, codeStr(c, SEG, 0x31F3), 0x15, 0x1, {0x115, 0x11D, 0x121, 0x144}, 0x1, {0x104, 0x14B}, 0xFF88); // "Stallmeister"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::CLIMB_ONTO, 0x0}}, codeStr(c, SEG, 0x3200), 0x16, 0x1, {0xA3, 0x115, 0xF6, 0x147}, c.g8(g_flags + flag::SUSI_JOINED_HERO), {0x92, 0x14B}, 0x11); // "Susi"
	c.s16(g_depthBands, 0x3E7);
	c.s16(g_depthBands + 4, 0x179);
	c.s16(g_depthBands + 8, 0x160);
	c.s16(g_depthBands + 0xC, 0x0);
	c.s16(g_scaleBands + 0xE, 0x0);
	c.s16(g_scaleBands + 0xC, 0x14A);
	c.s16(g_scaleBands + 0xA, 0x14C);
	c.s16(g_scaleBands + 8, 0x168);
	c.s16(g_scaleBands + 6, 0x169);
	c.s16(g_scaleBands + 4, 0x186);
	c.s16(g_scaleBands, 0x1A4);
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	c.s8(g_drawMode, 3);
	c.callFar(22, 0x73B7, Args().p(c.ds(g_shadow)).w(0x32)); // BuildShadeTable
	if (!(c.g8(g_room) - c.g8(g_lastEnteredRoom))) {
		placeAnim(c, {0xA2, 0x115}, 0x9, resource(1, 1932221), 0x0);
	}
}

// procedure Room20Objects   (14:0FB4), derived by tools/derive_setup.py
void Room20Objects(Ctx &c) {
	constexpr int SEG = 14;
	uint8_t loc1 = 0; // [bp - 1]
	loc1 = 0;
	if (c.argB(6)) {
		spriteSetLoad(c, c.ds(g_objects + 4 * obj::SIZE), resource(1, 3170873), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 5 * obj::SIZE), resource(1, 3171672), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 6 * obj::SIZE), resource(1, 3176394), 0x0);
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			if (c.g8(g_prevRoom) == room::R1F_RUINED_CITY_VIEW) {
				objectInit(c, c.ds(g_hero), {0x1, 0x162}, 0x1451F, 0x11, 0x2, 0x4, 0x1, 0x0);
				if (c.g8(g_flags + flag::HAS_MAGIC_MIRRORS)) {
					if ((int16_t)c.g16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W) <= 8) {
						if ((int16_t)c.g16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W) <= 4) {
							c.callFar(22, 0x737B, Args().w(0x11B).w(0x166).w(0x77)); // SetHeroEntryWalk
							startDialog(c, dlg::MAOMI_MIRRORS_RETURN, 0x3, 0x1, 0x0, 0x0, 0x0, 0x0);
						} else {
							c.callFar(22, 0x737B, Args().w(0x11B).w(0x166).w(0x77)); // SetHeroEntryWalk
							startDialog(c, dlg::MAOMI_MIRRORS_RETURN, 0x3, 0x2, 0x0, 0x0, 0x0, 0x0);
						}
					} else {
						c.callFar(22, 0x737B, Args().w(0x11B).w(0x166).w(0x77)); // SetHeroEntryWalk
						startDialog(c, dlg::MAOMI_MIRRORS_RETURN, 0x3, 0x3, 0x0, 0x0, 0x0, 0x0);
					}
				} else {
					if (c.g8(g_flags + flag::HAS_QUELTHAN_FROM_CELL)) {
						if ((int16_t)c.g16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W) <= 8) {
							if ((int16_t)c.g16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W) <= 4) {
								c.callFar(22, 0x737B, Args().w(0x11B).w(0x166).w(0x77)); // SetHeroEntryWalk
								startDialog(c, dlg::MAOMI_QUEL_THAN_RETURN, 0x3, 0x1, 0x0, 0x0, 0x0, 0x0);
							} else {
								c.callFar(22, 0x737B, Args().w(0x11B).w(0x166).w(0x77)); // SetHeroEntryWalk
								startDialog(c, dlg::MAOMI_QUEL_THAN_RETURN, 0x3, 0x2, 0x0, 0x0, 0x0, 0x0);
							}
						} else {
							c.callFar(22, 0x737B, Args().w(0x11B).w(0x166).w(0x77)); // SetHeroEntryWalk
							startDialog(c, dlg::MAOMI_QUEL_THAN_RETURN, 0x3, 0x3, 0x0, 0x0, 0x0, 0x0);
						}
					} else {
						c.callFar(22, 0x737B, Args().w(0x5C).w(0x15F).w(0x11)); // SetHeroEntryWalk
					}
				}
			} else {
				if (c.g8(g_prevRoom) == room::R21_SEKAMIDOOR_STATUE) {
					if (c.g8(g_flags + flag::ARRIVED_IN_SEKAMIDOOR_WITH_MAOMI)) {
						if (c.g8(g_flags + flag::TOOK_CRYSTAL_FROM_STATUE)) {
							objectInit(c, c.ds(g_hero), {0x1A0, 0x159}, 0x1451F, 0x77, 0x2, 0x4, 0x1, 0x0);
							c.callFar(22, 0x737B, Args().w(0x11B).w(0x166).w(0x77)); // SetHeroEntryWalk
							c.s16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W, 0x0);
							startDialog(c, dlg::MAOMI_CRYSTAL_RETURN, 0x3, 0x1, 0x0, 0x0, 0x0, 0x0);
						} else {
							objectInit(c, c.ds(g_hero), {0x1A0, 0x159}, 0x1451F, 0x6E, 0x2, 0x4, 0x1, 0x0);
						}
					} else {
						objectInit(c, c.ds(g_hero), {0x1A0, 0x159}, 0x1451F, 0x77, 0x2, 0x4, 0x1, 0x0);
						seqSetup1(c, {0x12, 0xEB}, resource(11, 1084512), 0x6, 0x0, 0x1, {0xD1, 0xFE}, 0x3, resource(1, 1999175), 0x0, 0x0, 0x0, 0x1);
						seqHeroExit(c, {0x11B, 0x166}, 0x77, {0x0, 0x0}, 0x0, 0x1);
						c.s8(g_flags + flag::ARRIVED_IN_SEKAMIDOOR_WITH_MAOMI, 1);
						loc1 = 1;
						c.callFar(5, 0x20CE, Args().w(0x858).w(0x9D2C)); // LoadMask
						c.s16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W, 0x0);
						startDialog(c, dlg::MAOMI_SEKAMIDOOR_CONFESSION, 0x3, 0x0, 0x1, 0x0, 0x0, 0x0);
					}
				} else {
					objectInit(c, c.ds(g_hero), {0x11B, 0x166}, 0x1451F, 0x77, 0x2, 0x4, 0x1, 0x0);
					if (c.g8(g_flags + flag::ROOM20_LIGHTBEAM_DIALOG_PENDING)) {
						c.s8(g_flags + flag::ROOM20_LIGHTBEAM_DIALOG_PENDING, 0);
						startDialog(c, dlg::SEKAMIDOOR_LIGHT_BEAM, 0x3, 0x1, 0x0, 0x0, 0x0, 0x0);
					}
				}
			}
		}
		objectInit(c, c.ds(g_objects + 4 * obj::SIZE), {0x155, 0x105}, 0x0, 0x1, 0x9, 0x4, 0x0, 0x1);
		objectInit(c, c.ds(g_objects + 5 * obj::SIZE), {0xD8, 0xFF}, 0x0, 0x1, 0x3, 0x4, 0x0, 0x1);
		objectInit(c, c.ds(g_objects + 6 * obj::SIZE), {0x88, 0x107}, 0x0, 0x1, 0x9, 0x4, 0x0, 0x1);
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 4 * obj::SIZE)).w(0x1).w(0xFFFF)); // ObjectSetLoopAnim
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 5 * obj::SIZE)).w(0x1).w(0xFFFF)); // ObjectSetLoopAnim
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 6 * obj::SIZE)).w(0x1).w(0xFFFF)); // ObjectSetLoopAnim
		c.s8(g_objects + 4 * obj::SIZE + obj::LAYER, 255);
		c.s8(g_objects + 5 * obj::SIZE + obj::LAYER, 255);
		c.s8(g_objects + 6 * obj::SIZE + obj::LAYER, 255);
		if (c.g8(g_prevRoom) != room::R1F_RUINED_CITY_VIEW) {
			if (c.g8(g_prevRoom) < 33) {
				c.s8(g_firstRoom, 1);
			} else {
				if (c.g8(g_prevRoom) > 34) {
					c.s8(g_firstRoom, 1);
				}
			}
		}
		if (c.g8(g_firstRoom)) {
			if (c.g8(g_musicType) != 1) {
				if (c.g8(g_musicType) != 3) {
					if (c.g8(g_musicType) != 5) {
						if (c.g8(g_musicType) == 2) {
							musicLoad(c, 0x1, resource(5, 92671));
							musicLoad(c, 0x2, RES_NONE);
						} else {
							if (c.g8(g_musicType) == 4) {
								musicLoad(c, 0x1, resource(5, 92671));
								musicLoad(c, 0x2, RES_NONE);
							}
						}
					} else {
						musicLoad(c, 0x1, resource(5, 92671));
						musicLoad(c, 0x2, RES_NONE);
					}
				} else {
					musicLoad(c, 0x1, resource(5, 384016));
					musicLoad(c, 0x2, RES_NONE);
				}
			} else {
				musicLoad(c, 0x1, resource(5, 1142402));
				musicLoad(c, 0x2, RES_NONE);
			}
			c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
		} else {
			if (c.g8(g_justLoaded)) {
				if (c.g8(g_musicType) != 1) {
					if (c.g8(g_musicType) != 3) {
						if (c.g8(g_musicType) != 5) {
							if (c.g8(g_musicType) == 2) {
								musicLoad(c, 0x1, resource(5, 92671));
								musicLoad(c, 0x2, RES_NONE);
							} else {
								if (c.g8(g_musicType) == 4) {
									musicLoad(c, 0x1, resource(5, 92671));
									musicLoad(c, 0x2, RES_NONE);
								}
							}
						} else {
							musicLoad(c, 0x1, resource(5, 92671));
							musicLoad(c, 0x2, RES_NONE);
						}
					} else {
						musicLoad(c, 0x1, resource(5, 384016));
						musicLoad(c, 0x2, RES_NONE);
					}
				} else {
					musicLoad(c, 0x1, resource(5, 1142402));
					musicLoad(c, 0x2, RES_NONE);
				}
				c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
			}
		}
	}
	defineHotspot(c, {}, codeStr(c, SEG, 0x0F5D), 0x12, 0x1, {0x0, 0x118, 0x75, 0x18F}, 0x1, {0x1, 0x162}, 0x55); // "Weg"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0F61), 0x13, 0x2, {0x82, 0x32, 0x1FC, 0x12F}, 0x1, {0x130, 0x15B}, 0x77); // "Tempelstadt"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0F6D), 0x14, 0x1, {0x171, 0xEC, 0x1D4, 0x17D}, 0x1, {0x1A0, 0x159}, 0x77); // "Statue"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0F74), 0x15, 0x1, {0x10E, 0x132, 0x155, 0x140}, 0x1, {0x131, 0x144}, 0x77); // "Stein"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0F7A), 0x16, 0x1, {0x4C, 0x6E, 0x89, 0x155}, c.g8(g_flags + flag::ROOM20_LIGHT_TOWERS_ACTIVE), {0x97, 0x15D}, 0x66); // "Turm"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0F7A), 0x17, 0x1, {0x1DE, 0x6D, 0x222, 0x158}, c.g8(g_flags + flag::ROOM20_LIGHT_TOWERS_ACTIVE), {0x1CC, 0x156}, 0xFF88); // "Turm"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0F7A), 0x18, 0x1, {0x120, 0xAD, 0x141, 0x134}, c.g8(g_flags + flag::ROOM20_LIGHT_TOWERS_ACTIVE), {0x131, 0x137}, 0x77); // "Turm"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0F7F), 0x19, 0x1, {0x0, 0x0, 0x0, 0x0}, 0x0, {0x0, 0x0}, 0x0); // "Lichtstrahl"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0F7F), 0x1A, 0x1, {0x0, 0x0, 0x0, 0x0}, 0x0, {0x0, 0x0}, 0x0); // "Lichtstrahl"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0F7F), 0x1B, 0x1, {0x0, 0x0, 0x0, 0x0}, 0x0, {0x0, 0x0}, 0x0); // "Lichtstrahl"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0F8B), 0x1C, 0x1, {0x44, 0x12B, 0x72, 0x152}, c.g8(g_flags + flag::ROOM20_STONE_BLOCKS_RAISED), {0x74, 0x158}, 0x66); // "Steinquader"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0F8B), 0x1D, 0x1, {0x1E4, 0x127, 0x214, 0x152}, c.g8(g_flags + flag::ROOM20_STONE_BLOCKS_RAISED), {0x1D0, 0x14F}, 0x11); // "Steinquader"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0F8B), 0x1E, 0x1, {0x125, 0x120, 0x13B, 0x136}, c.g8(g_flags + flag::ROOM20_STONE_BLOCKS_RAISED), {0x12D, 0x137}, 0x77); // "Steinquader"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TALK_TO, 0x0}}, codeStr(c, SEG, 0x0F97), 0x1F, 0x1, {0x14C, 0xFC, 0x178, 0x15D}, c.g8(g_flags + flag::GUSMAR_PRESENT), {0x11B, 0x166}, 0x77); // "Gusmar"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0F9E), 0x20, 0x1, {0x0, 0x0, 0x0, 0x0}, 0x0, {0x0, 0x0}, 0x0); // "Loch"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0FA3), 0x21, 0x1, {0x0, 0x0, 0x0, 0x0}, c.g8(g_flags + flag::ROOM20_MIRROR_HOLLOWS_ACTIVE), {0x0, 0x0}, 0x0); // "Vertiefung"
	defineHotspot(c, {{verb::TALK_TO, 0x0}}, codeStr(c, SEG, 0x0FAE), 0x22, 0x1, {0xD3, 0xFF, 0xF0, 0x15F}, c.g8(g_flags + flag::ARRIVED_IN_SEKAMIDOOR_WITH_MAOMI), {0x11B, 0x166}, 0x77); // "Maomi"
	c.s16(g_depthBands, 0x3E7);
	c.s16(g_depthBands + 4, 0x15C);
	c.s16(g_depthBands + 8, 0x13F);
	c.s16(g_depthBands + 0xC, 0x0);
	c.s16(g_scaleBands + 0xA, 0x0);
	c.s16(g_scaleBands + 8, 0x131);
	c.s16(g_scaleBands + 6, 0x132);
	c.s16(g_scaleBands + 4, 0x165);
	c.s16(g_scaleBands + 2, 0x167);
	c.s16(g_scaleBands, 0x19A);
	c.s8(g_drawMode, 0);
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	if (c.g8(g_flags + flag::ARRIVED_IN_SEKAMIDOOR_WITH_MAOMI)) {
		if (!loc1) {
			placeAnim(c, {0xD1, 0xFE}, 0x3, resource(1, 1999175), 0x0);
		}
	}
	if (c.g8(g_flags + flag::GUSMAR_PRESENT)) {
		placeAnim(c, {0x147, 0xFA}, 0x3, resource(1, 1996311), 0x0);
	}
	if (c.g8(g_flags + flag::ROOM20_STONE_BLOCKS_RAISED)) {
		placeAnim(c, {0x115, 0x113}, 0x9, resource(1, 3329953), 0x0);
		placeAnim(c, {0x41, 0x128}, 0x9, resource(1, 3331530), 0x0);
		placeAnim(c, {0x1E3, 0x127}, 0x9, resource(1, 3333922), 0x0);
	}
	if (c.g8(g_flags + flag::ROOM20_STONE_BLOCKS_RAISED)) {
		c.callFar(5, 0x20CE, Args().w(0x858).w(0xEA90)); // LoadMask
	} else {
		if (c.g8(g_flags + flag::ROOM20_LIGHT_TOWERS_ACTIVE)) {
			c.callFar(5, 0x20CE, Args().w(0x858).w(0xEA90)); // LoadMask
		} else {
			if (c.g8(g_flags + flag::GUSMAR_PRESENT)) {
				c.callFar(5, 0x20CE, Args().w(0x858).w(0xC2DC)); // LoadMask
			} else {
				if (c.g8(g_flags + flag::ARRIVED_IN_SEKAMIDOOR_WITH_MAOMI)) {
					c.callFar(5, 0x20CE, Args().w(0x858).w(0x9D2C)); // LoadMask
				}
			}
		}
	}
}

// procedure Room24Objects   (16:382E), derived by tools/derive_setup.py
void Room24Objects(Ctx &c) {
	constexpr int SEG = 16;
	if (c.argB(6)) {
		spriteSetLoad(c, c.ds(g_objects + 4 * obj::SIZE), resource(1, 1502120), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 5 * obj::SIZE), resource(1, 1615096), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 6 * obj::SIZE), resource(1, 1619880), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 7 * obj::SIZE), resource(1, 1624067), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 8 * obj::SIZE), resource(1, 1678120), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 9 * obj::SIZE), resource(1, 2053791), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 9 * obj::SIZE), resource(1, 2097022), 0x9);
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			if (c.g8(g_prevRoom) != room::R23_GROCERY_STREET) {
				objectInit(c, c.ds(g_hero), {0x18F, 0x116}, 0x1451F, 0x22, 0x4, 0x4, 0x0, 0x0);
				placeAnim(c, {0x11E, 0xE0}, 0x9, resource(1, 1893533), 0x0);
				seqSetup1(c, {0xFC, 0xC2}, resource(9, 74591), 0x6, 0x0, 0x1, {0x11E, 0xE0}, 0x9, resource(1, 1897740), 0x0, 0x0, 0x0, 0x1);
				seqAfterStates(c, {0x9, 0x1}, {0x2, 0x0}, {0x0, 0x0});
				c.s8(g_flags + flag::ROOM24_LANDED_BY_DRAGON_SEQ, 1);
				c.s8(g_flags + flag::ROOM24_ARRIVED_BY_DRAGON, 1);
			} else {
				objectInit(c, c.ds(g_hero), {0x96, 0x140}, 0x1451F, 0x11, 0x4, 0x4, 0x1, 0x0);
			}
		}
		objectInit(c, c.ds(g_objects + 4 * obj::SIZE), {0x20B, 0x82}, 0x0, 0x1, 0x9, 0x4, 0x1, 0x1);
		objectInit(c, c.ds(g_objects + 5 * obj::SIZE), {0xC9, 0x109}, 0x0, 0x1, 0x9, 0x4, 0x1, 0x1);
		objectInit(c, c.ds(g_objects + 6 * obj::SIZE), {0x49, 0x10C}, 0x0, 0x1, 0x9, 0x4, 0x1, 0x1);
		objectInit(c, c.ds(g_objects + 7 * obj::SIZE), {0x17, 0xDD}, 0x0, 0x1, 0x9, 0x4, 0x1, 0x1);
		objectInit(c, c.ds(g_objects + 8 * obj::SIZE), {0x217, 0xF0}, 0x0, 0x1, 0x9, 0x4, 0x1, 0x1);
		objectInit(c, c.ds(g_objects + 9 * obj::SIZE), {0x113, 0xE0}, 0x0, 0x1, 0x9, 0x4, 0x0, 0x1);
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 4 * obj::SIZE)).w(0x6).w(0x2)); // ObjectSetLoopAnim
		c.callFar(24, 0x4C9F, Args().p(c.ds(g_objects + 5 * obj::SIZE)).w(0x2).w(0x8).w(0x12C)); // ObjectSetRandomAnim
		c.callFar(24, 0x4C9F, Args().p(c.ds(g_objects + 6 * obj::SIZE)).w(0x2).w(0x8).w(0x12C)); // ObjectSetRandomAnim
		c.callFar(24, 0x4C9F, Args().p(c.ds(g_objects + 7 * obj::SIZE)).w(0x2).w(0x8).w(0x12C)); // ObjectSetRandomAnim
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 8 * obj::SIZE)).w(0x1).w(0xFFFF)); // ObjectSetLoopAnim
		if (!c.g8(g_flags + flag::SUSI_JOINED_HERO)) {
			c.s8(g_objects + 9 * obj::SIZE + obj::LAYER, 255);
		}
		c.callFar(24, 0x4DFD, Args().w(0x1).w(0x96).w(0x1).w(0x2).w(0x3).w(0x4).w(0x5).w(0x6).w(0x7).w(0x8).w(0x9).w(0xA).w(0xB).w(0xC).w(0xC).w(0xD).w(0xD).w(0xC).w(0xC).w(0xD).w(0xD).w(0xB).w(0xA).w(0x9).w(0x8).w(0x7).w(0x6).w(0x5).w(0x4).w(0x3).w(0x2).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(c.ds(g_objects + 9 * obj::SIZE)).w(0x2)); // ObjectSetRandomSequence
		if (c.g8(g_prevRoom) != room::R23_GROCERY_STREET) {
			c.s8(g_firstRoom, 1);
		}
		if (c.g8(g_firstRoom)) {
			if (c.g8(g_musicType) != 1) {
				if (c.g8(g_musicType) != 3) {
					if (c.g8(g_musicType) != 5) {
						if (c.g8(g_musicType) == 2) {
							musicLoad(c, 0x1, resource(5, 255023));
							musicLoad(c, 0x2, resource(5, 290861));
						} else {
							if (c.g8(g_musicType) == 4) {
								musicLoad(c, 0x1, resource(5, 255023));
								musicLoad(c, 0x2, resource(5, 290861));
							}
						}
					} else {
						musicLoad(c, 0x1, resource(5, 255023));
						musicLoad(c, 0x2, resource(5, 290861));
					}
				} else {
					musicLoad(c, 0x1, resource(5, 540982));
					musicLoad(c, 0x2, resource(5, 576824));
				}
			} else {
				musicLoad(c, 0x1, resource(5, 1093576));
				musicLoad(c, 0x2, resource(5, 1162684));
			}
			c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
		} else {
			if (c.g8(g_justLoaded)) {
				if (c.g8(g_musicType) != 1) {
					if (c.g8(g_musicType) != 3) {
						if (c.g8(g_musicType) != 5) {
							if (c.g8(g_musicType) == 2) {
								musicLoad(c, 0x1, resource(5, 255023));
								musicLoad(c, 0x2, resource(5, 290861));
							} else {
								if (c.g8(g_musicType) == 4) {
									musicLoad(c, 0x1, resource(5, 255023));
									musicLoad(c, 0x2, resource(5, 290861));
								}
							}
						} else {
							musicLoad(c, 0x1, resource(5, 255023));
							musicLoad(c, 0x2, resource(5, 290861));
						}
					} else {
						musicLoad(c, 0x1, resource(5, 540982));
						musicLoad(c, 0x2, resource(5, 576824));
					}
				} else {
					musicLoad(c, 0x1, resource(5, 1093576));
					musicLoad(c, 0x2, resource(5, 1162684));
				}
				c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
			}
		}
		sampleLoad(c, 0x1, resource(5, 1199906), 0x2B67);
		sampleLoad(c, 0x2, resource(5, 1818360), 0x2B67);
		sampleLoad(c, 0x3, resource(5, 1825113), 0x2B67);
	}
	defineHotspot(c, {}, codeStr(c, SEG, 0x37E4), 0x12, 0x1, {0x0, 0x32, 0xBD, 0x101}, 0x1, {0x48, 0x140}, 0x55); // "Dorf"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x37E9), 0x13, 0x2, {0x0, 0x3C, 0x27F, 0x99}, 0x1, {0x19C, 0x123}, 0x77); // "Berge"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x37EF), 0x14, 0x2, {0x152, 0xCE, 0x1F7, 0x107}, 0x1, {0x19C, 0x123}, 0x77); // "Stallungen"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TALK_TO, 0x0}}, codeStr(c, SEG, 0x37FA), 0x15, 0x1, {0x213, 0xF0, 0x225, 0x11E}, 0x1, {0x203, 0x135}, 0xFF88); // "Stallmeister"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TALK_TO, 0x0}}, codeStr(c, SEG, 0x3807), 0x16, 0x1, {0x0, 0xDC, 0xE8, 0x187}, 0x1, {0x112, 0x18E}, 0x66); // "drei Brüder"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x3813), 0x17, 0x1, {0x7C, 0x134, 0x8F, 0x13F}, 0x1, {0xA5, 0x18D}, 0x55); // "Fetzen"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x381A), 0x18, 0x2, {0xB5, 0x109, 0x205, 0x120}, 0x1, {0x15A, 0x123}, 0x77); // "Landebahn"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::CLIMB_ONTO, 0x0}}, codeStr(c, SEG, 0x3824), 0x19, 0x1, {0x11E, 0xE0, 0x16E, 0x111}, c.g8(g_flags + flag::SUSI_JOINED_HERO), {0x10D, 0x116}, 0x11); // "Susi"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x3829), 0x1A, 0x2, {0xCA, 0x9B, 0xFD, 0xEF}, 0x1, {0x109, 0x118}, 0x66); // "Turm"
	c.s16(g_depthBands, 0x3E7);
	c.s16(g_depthBands + 4, 0x16F);
	c.s16(g_depthBands + 8, 0x0);
	c.s16(g_scaleBands + 0xE, 0x0);
	c.s16(g_scaleBands + 0xC, 0x115);
	c.s16(g_scaleBands + 0xA, 0x117);
	c.s16(g_scaleBands + 8, 0x134);
	c.s16(g_scaleBands + 6, 0x136);
	c.s16(g_scaleBands + 4, 0x155);
	c.s16(g_scaleBands + 2, 0x156);
	c.s16(g_scaleBands, 0x186);
	if (c.argB(6)) {
		if (!c.g8(g_justLoaded)) {
			if (c.g8(g_prevRoom) == room::R23_GROCERY_STREET) {
				c.callFar(22, 0x737B, Args().w(0xF2).w(0x140).w(0x22)); // SetHeroEntryWalk
			}
		}
	}
	if (!c.g8(g_flags + flag::ROOM24_GLOVE_PRESENT)) {
		placeAnim(c, {0x78, 0x132}, 0x9, resource(1, 1678396), 0x17);
	}
	if (!(c.g8(g_room) - c.g8(g_lastEnteredRoom))) {
		if (c.g8(g_flags + flag::SUSI_JOINED_HERO)) {
			placeAnim(c, {0x11E, 0xE0}, 0x9, resource(1, 1897740), 0x0);
		}
	}
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	c.s8(g_drawMode, 3);
	c.callFar(22, 0x73B7, Args().p(c.ds(g_shadow)).w(0x37)); // BuildShadeTable
}

// procedure Room33Objects   (15:3C30), derived by tools/derive_setup.py
void Room33Objects(Ctx &c) {
	constexpr int SEG = 15;
	if (c.argB(6)) {
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			if (c.g8(g_prevRoom) == room::R32_DESERT_RUIN) {
				objectInit(c, c.ds(g_hero), {0x11B, 0x183}, 0x1451F, 0x22, 0x4, 0x4, 0x0, 0x0);
				c.s8(g_hero + obj::LAYER, 255);
				placeAnim(c, {0x76, 0x122}, 0x9, resource(1, 2327912), 0x0);
				seqSetup1(c, {0x3C, 0xE8}, resource(9, 2810966), 0x6, 0x0, 0x1, {0x76, 0x122}, 0x9, resource(1, 2336966), 0x0, 0x0, 0x0, 0x1);
			} else {
				if (c.g8(g_prevRoom) != 99) {
					if (c.g8(g_prevRoom) != room::R34_TEMPLE_INTERIOR) {
						objectInit(c, c.ds(g_hero), {0x1, 0x170}, 0x1451F, 0x11, 0x4, 0x4, 0x1, 0x0);
					} else {
						objectInit(c, c.ds(g_hero), {0x121, 0x168}, 0x1451F, 0x44, 0x4, 0x4, 0x0, 0x0);
						seqSetup1(c, {0x104, 0xA3}, resource(9, 980943), 0x6, 0x0, 0x1, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x1);
					}
				} else {
					objectInit(c, c.ds(g_hero), {0x11B, 0x183}, 0x1451F, 0x22, 0x4, 0x4, 0x0, 0x0);
					c.s8(g_hero + obj::LAYER, 255);
					placeAnim(c, {0x76, 0x122}, 0x9, resource(1, 2327912), 0x0);
					seqSetup1(c, {0x3C, 0xE8}, resource(9, 2810966), 0x6, 0x0, 0x1, {0x76, 0x122}, 0x9, resource(1, 2336966), 0x0, 0x0, 0x0, 0x1);
				}
			}
		}
		if (c.g8(g_prevRoom) != room::R32_DESERT_RUIN) {
			c.s8(g_firstRoom, 1);
		}
		if (c.g8(g_firstRoom)) {
			if (c.g8(g_musicType) != 1) {
				if (c.g8(g_musicType) != 3) {
					if (c.g8(g_musicType) != 5) {
						if (c.g8(g_musicType) == 2) {
							musicLoad(c, 0x1, resource(5, 227148));
							musicLoad(c, 0x2, resource(5, 74475));
						} else {
							if (c.g8(g_musicType) == 4) {
								musicLoad(c, 0x1, resource(5, 227148));
								musicLoad(c, 0x2, resource(5, 74475));
							}
						}
					} else {
						musicLoad(c, 0x1, resource(5, 227148));
						musicLoad(c, 0x2, resource(5, 74475));
					}
				} else {
					musicLoad(c, 0x1, resource(5, 513077));
					musicLoad(c, 0x2, resource(5, 366715));
				}
			} else {
				musicLoad(c, 0x1, resource(5, 895732));
				musicLoad(c, 0x2, resource(5, 980628));
			}
			c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
		} else {
			if (c.g8(g_justLoaded)) {
				if (c.g8(g_musicType) != 1) {
					if (c.g8(g_musicType) != 3) {
						if (c.g8(g_musicType) != 5) {
							if (c.g8(g_musicType) == 2) {
								musicLoad(c, 0x1, resource(5, 227148));
								musicLoad(c, 0x2, resource(5, 74475));
							} else {
								if (c.g8(g_musicType) == 4) {
									musicLoad(c, 0x1, resource(5, 227148));
									musicLoad(c, 0x2, resource(5, 74475));
								}
							}
						} else {
							musicLoad(c, 0x1, resource(5, 227148));
							musicLoad(c, 0x2, resource(5, 74475));
						}
					} else {
						musicLoad(c, 0x1, resource(5, 513077));
						musicLoad(c, 0x2, resource(5, 366715));
					}
				} else {
					musicLoad(c, 0x1, resource(5, 895732));
					musicLoad(c, 0x2, resource(5, 980628));
				}
				c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
			}
		}
		sampleLoad(c, 0x1, resource(5, 1806643), 0x2B67);
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x3C14), 0x12, 0x1, {0x2E, 0x107, 0xDD, 0x153}, 0x1, {0x80, 0x176}, 0x77); // "Wüste"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x3C1A), 0x13, 0x1, {0x15B, 0x45, 0x265, 0xD2}, 0x1, {0x125, 0x169}, 0xFF88); // "Tempel"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::CLIMB_ONTO, 0x0}}, codeStr(c, SEG, 0x3C21), 0x14, 0x1, {0x77, 0x13A, 0xE2, 0x173}, 0x1, {0x12A, 0x184}, 0x66); // "Mulloh"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x3C28), 0x15, 0x1, {0x1B0, 0x91, 0x1E5, 0xCB}, 0x1, {0x125, 0x169}, 0xFF88); // "Eingang"
	c.s16(g_depthBands + 4, 0x3E7);
	c.s16(g_depthBands + 8, 0x0);
	c.s16(g_scaleBands + 8, 0x0);
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	c.s8(g_drawMode, 0);
	if (c.g8(g_prevRoom) == room::R34_TEMPLE_INTERIOR) {
		placeAnim(c, {0x76, 0x122}, 0x9, resource(1, 2336966), 0x0);
	} else {
		if (!(c.g8(g_room) - c.g8(g_lastEnteredRoom))) {
			placeAnim(c, {0x76, 0x122}, 0x9, resource(1, 2336966), 0x0);
		}
	}
	if (!c.g8(g_flags + flag::ROOM2B_GEM_TAKEN_FROM_STATUE_EYE)) {
		c.s8(g_flags + flag::ROOM2B_STATUE_GEM_PRESENT, 1);
	}
	c.s8(g_flags + flag::MAP_DESERT_TEMPLE_KNOWN, 1);
}

Register reg({
	{"Room18Objects", 15, 0x3205, 2, FAR, Room18Objects},
	{"Room20Objects", 14, 0x0FB4, 2, FAR, Room20Objects},
	{"Room24Objects", 16, 0x382E, 2, FAR, Room24Objects},
	{"Room33Objects", 15, 0x3C30, 2, FAR, Room33Objects},
	{"Room02Objects", 18, 0x3B4B, 2, FAR, Room02Objects},
	{"Room03Objects", 18, 0x3326, 2, FAR, Room03Objects},
	{"Room04Objects", 18, 0x2F3B, 2, FAR, Room04Objects},
	{"Room06Objects", 18, 0x2C6F, 2, FAR, Room06Objects},
	{"Room07Objects", 18, 0x271F, 2, FAR, Room07Objects},
	{"Room08Objects", 18, 0x23B6, 2, FAR, Room08Objects},
	{"Room09Objects", 18, 0x1BBC, 2, FAR, Room09Objects},
	{"Room0AObjects", 17, 0x3DBD, 2, FAR, Room0AObjects},
	{"Room0BObjects", 18, 0x161C, 2, FAR, Room0BObjects},
	{"Room0CObjects", 18, 0x0EDC, 2, FAR, Room0CObjects},
	{"Room0DObjects", 18, 0x09D4, 2, FAR, Room0DObjects},
	{"Room0EObjects", 18, 0x04B9, 2, FAR, Room0EObjects},
	{"Room0FaObjects", 17, 0x393D, 2, FAR, Room0FaObjects},
	{"Room0FbObjects", 18, 0x001F, 2, FAR, Room0FbObjects},
	{"Room10Objects", 17, 0x3774, 2, FAR, Room10Objects},
	{"Room11Objects", 17, 0x32D1, 2, FAR, Room11Objects},
	{"Room12Objects", 17, 0x2DFC, 2, FAR, Room12Objects},
	{"Room13Objects", 17, 0x29FF, 2, FAR, Room13Objects},
	{"Room14Objects", 17, 0x23FF, 2, FAR, Room14Objects},
	{"Room15Objects", 17, 0x2110, 2, FAR, Room15Objects},
	{"Room16Objects", 17, 0x1BB7, 2, FAR, Room16Objects},
	{"Room17Objects", 17, 0x169C, 2, FAR, Room17Objects},
	{"Room19Objects", 15, 0x2D11, 2, FAR, Room19Objects},
	{"Room1AObjects", 15, 0x28FF, 2, FAR, Room1AObjects},
	{"Room1BObjects", 17, 0x0FB2, 2, FAR, Room1BObjects},
	{"Room1CObjects", 17, 0x0C20, 2, FAR, Room1CObjects},
	{"Room1DObjects", 17, 0x0978, 2, FAR, Room1DObjects},
	{"Room1EObjects", 17, 0x04E2, 2, FAR, Room1EObjects},
	{"Room1FObjects", 14, 0x18B3, 2, FAR, Room1FObjects},
	{"Room21Objects", 14, 0x0D55, 2, FAR, Room21Objects},
	{"Room22Objects", 14, 0x0B39, 2, FAR, Room22Objects},
	{"Room23Objects", 17, 0x003E, 2, FAR, Room23Objects},
	{"Room25aObjects", 16, 0x2D72, 2, FAR, Room25aObjects},
	{"Room25bObjects", 16, 0x271F, 2, FAR, Room25bObjects},
	{"Room25cObjects", 16, 0x33E3, 2, FAR, Room25cObjects},
	{"Room26Objects", 16, 0x2397, 2, FAR, Room26Objects},
	{"Room27Objects", 16, 0x1EEE, 2, FAR, Room27Objects},
	{"Room28aObjects", 14, 0x1B1F, 2, FAR, Room28aObjects},
	{"Room28bObjects", 16, 0x19B4, 2, FAR, Room28bObjects},
	{"Room29Objects", 15, 0x15D5, 2, FAR, Room29Objects},
	{"Room2AObjects", 15, 0x1AC2, 2, FAR, Room2AObjects},
	{"Room2BObjects", 16, 0x1639, 2, FAR, Room2BObjects},
	{"Room2CObjects", 16, 0x0F06, 2, FAR, Room2CObjects},
	{"Room2DObjects", 15, 0x20FD, 2, FAR, Room2DObjects},
	{"Room2EObjects", 15, 0x1E68, 2, FAR, Room2EObjects},
	{"Room2FObjects", 15, 0x2596, 2, FAR, Room2FObjects},
	{"Room30Objects", 16, 0x080F, 2, FAR, Room30Objects},
	{"Room31Objects", 16, 0x0493, 2, FAR, Room31Objects},
	{"Room32Objects", 16, 0x0027, 2, FAR, Room32Objects},
	{"Room34Objects", 15, 0x39B9, 2, FAR, Room34Objects},
	{"Room35Objects", 14, 0x3A0B, 2, FAR, Room35Objects},
	{"Room36Objects", 15, 0x0033, 2, FAR, Room36Objects},
	{"Room37Objects", 14, 0x34AA, 2, FAR, Room37Objects},
	{"Room39Objects", 14, 0x2FF8, 2, FAR, Room39Objects},
	{"Room3AObjects", 14, 0x2080, 2, FAR, Room3AObjects},
	{"Room3CaObjects", 14, 0x0132, 2, FAR, Room3CaObjects},
	{"Room3CbObjects", 15, 0x0C86, 2, FAR, Room3CbObjects},
	{"Room3EObjects", 15, 0x376D, 2, FAR, Room3EObjects},
});

} // namespace
} // namespace native

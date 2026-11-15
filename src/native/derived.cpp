// Further procedures derived with tools/derive_setup.py --tables: game state
// reset and table setup (segment 21) and smaller straight-line helpers of
// other segments. Names from re/names.txt where known.
#include "calls.h"
#include "dialogs.h"
#include "flags.h"
#include "globals.h"
#include "items.h"
#include "native.h"
#include "game.h"
#include "rooms.h"
#include "verbs.h"

#include <initializer_list>

namespace native {
namespace {

Ptr codeStr(Ctx &c, int seg, uint16_t off) { return {off, c.m.segSel[seg]}; }

[[maybe_unused]] void defaultResponse(Ctx &c) { c.callFar(22, 0x4773); }

// Say with up to five lines from a code segment; 0 = the empty line.
[[maybe_unused]] void sayLines(Ctx &c, int seg, uint16_t empty, std::initializer_list<uint16_t> lines) {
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

// procedure Room3DActionUnitInit   (1:1585), derived by tools/derive_setup.py
void Room3DActionUnitInit(Ctx &c) {
}

// procedure Room21ActionUnitInit   (1:26BB), derived by tools/derive_setup.py
void Room21ActionUnitInit(Ctx &c) {
}



// procedure Room3AActionUnitInit   (7:1B93), derived by tools/derive_setup.py
void Room3AActionUnitInit(Ctx &c) {
}

// procedure Room37ActionUnitInit   (7:2269), derived by tools/derive_setup.py
void Room37ActionUnitInit(Ctx &c) {
}

// procedure Room36ActionUnitInit   (7:3779), derived by tools/derive_setup.py
void Room36ActionUnitInit(Ctx &c) {
}

// procedure Room30ActionUnitInit   (9:05C0), derived by tools/derive_setup.py
void Room30ActionUnitInit(Ctx &c) {
}

// procedure Room2BActionUnitInit   (9:1028), derived by tools/derive_setup.py
void Room2BActionUnitInit(Ctx &c) {
}

// procedure Room28bActionUnitInit   (9:1E4D), derived by tools/derive_setup.py
void Room28bActionUnitInit(Ctx &c) {
}

// procedure Room25cActionUnitInit   (9:2B85), derived by tools/derive_setup.py
void Room25cActionUnitInit(Ctx &c) {
}

// procedure Room24ActionUnitInit   (9:33B4), derived by tools/derive_setup.py
void Room24ActionUnitInit(Ctx &c) {
}

// procedure Room12ActionUnitInit   (11:07BA), derived by tools/derive_setup.py
void Room12ActionUnitInit(Ctx &c) {
}

// procedure Room0FbActionUnitInit   (11:17DD), derived by tools/derive_setup.py
void Room0FbActionUnitInit(Ctx &c) {
}

// procedure Room0EActionUnitInit   (11:24C1), derived by tools/derive_setup.py
void Room0EActionUnitInit(Ctx &c) {
}

// procedure Room20aObjects   (11:3CFF), derived by tools/derive_setup.py
void Room20aObjects(Ctx &c) {
	constexpr int SEG = 11;
	if (c.argB(6)) {
		spriteSetLoad(c, c.ds(g_objects + 4 * obj::SIZE), resource(1, 3170873), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 5 * obj::SIZE), resource(1, 3171672), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 6 * obj::SIZE), resource(1, 3173992), 0x0);
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			if (c.g8(g_prevRoom) == room::R20_SEKAMIDOOR) {
				objectInit(c, c.ds(g_hero), {0xAB, 0x165}, 0x1451F, 0x55, 0x2, 0x4, 0x1, 0x0);
				seqSetup1(c, {0x7C, 0xA8}, resource(11, 4652467), 0x7, 0x0, 0x1, {0x9C, 0xE4}, 0x9, resource(1, 3348207), 0x0, 0x0, 0x0, 0x1);
				seqHeroExit(c, {0x0, 0x0}, 0x0, {0xB1, 0x164}, 0x77, 0x1);
				startDialog(c, dlg::DRAKKEN_AMBUSH, 0x3, 0x1, 0x0, 0x0, 0x0, 0x0);
			}
		}
		objectInit(c, c.ds(g_objects + 4 * obj::SIZE), {0x155, 0x105}, 0x0, 0x1, 0x9, 0x4, 0x0, 0x1);
		objectInit(c, c.ds(g_objects + 5 * obj::SIZE), {0xED, 0xFF}, 0x0, 0x1, 0x9, 0x4, 0x0, 0x0);
		objectInit(c, c.ds(g_objects + 6 * obj::SIZE), {0xBE, 0xE5}, 0x0, 0x1, 0x9, 0x4, 0x0, 0x0);
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 4 * obj::SIZE)).w(0x1).w(0xFFFF)); // ObjectSetLoopAnim
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 5 * obj::SIZE)).w(0x1).w(0xFFFF)); // ObjectSetLoopAnim
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 6 * obj::SIZE)).w(0x1).w(0xFFFF)); // ObjectSetLoopAnim
		c.s8(g_objects + 4 * obj::SIZE + obj::LAYER, 255);
		c.s8(g_objects + 5 * obj::SIZE + obj::LAYER, 255);
		c.s8(g_objects + 6 * obj::SIZE + obj::LAYER, 255);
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
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TALK_TO, 0x0}}, codeStr(c, SEG, 0x3CF9), 0x22, 0x1, {0xD3, 0xFF, 0xF0, 0x15F}, c.g8(g_flags + flag::ARRIVED_IN_SEKAMIDOOR_WITH_MAOMI), {0x11B, 0x166}, 0x77); // "Maomi"
	c.s16(g_depthBands, 0x3E7);
	c.s16(g_depthBands + 4, 0x15C);
	c.s16(g_depthBands + 8, 0x13F);
	c.s16(g_depthBands + 0xC, 0x0);
	c.s16(g_scaleBands + 4, 0x0);
	c.s8(g_drawMode, 0);
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
}

// procedure Room7ActionUnitInit   (12:1D25), derived by tools/derive_setup.py
void Room7ActionUnitInit(Ctx &c) {
}

// procedure Room2ActionUnitInit   (12:2AED), derived by tools/derive_setup.py
void Room2ActionUnitInit(Ctx &c) {
}

// procedure Room3DObjects   (12:3A58), derived by tools/derive_setup.py
void Room3DObjects(Ctx &c) {
	constexpr int SEG = 12;
	if (c.argB(6)) {
		spriteSetLoad(c, c.ds(g_objects + 4 * obj::SIZE), resource(1, 1971626), 0x0);
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			if (c.g8(g_prevRoom) != room::R16_BARRACKS_YARD) {
				objectInit(c, c.ds(g_hero), {0x27F, 0x14D}, 0x1451F, 0x55, 0x4, 0x4, 0x1, 0x0);
				c.callFar(22, 0x737B, Args().w(0x25A).w(0x14D).w(0x55)); // SetHeroEntryWalk
			} else {
				objectInit(c, c.ds(g_hero), {0x27F, 0x14D}, 0x1451F, 0x55, 0x4, 0x4, 0x1, 0x0);
				c.callFar(22, 0x737B, Args().w(0x25A).w(0x14D).w(0x55)); // SetHeroEntryWalk
			}
		}
		objectInit(c, c.ds(g_objects + 4 * obj::SIZE), {0x1EF, 0xB9}, 0x0, 0x1, 0x9, 0x4, 0x1, 0x1);
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 4 * obj::SIZE)).w(0x1).w(0xFFFF)); // ObjectSetLoopAnim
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
	}
	defineHotspot(c, {}, codeStr(c, SEG, 0x3A31), 0x12, 0x1, {0x258, 0x32, 0x27F, 0x18F}, 0x1, {0x27F, 0x14D}, 0x11); // "Ausgang"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x3A39), 0x13, 0x1, {0xB2, 0xCA, 0x1BC, 0x143}, 0x1, {0x189, 0x140}, 0x66); // "Nüssehaufen"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x3A45), 0x14, 0x1, {0x1F4, 0xB9, 0x209, 0xD9}, 0x1, {0x1D7, 0x134}, 0xFF88); // "Sprechanlage"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::PRESS, 0x0}}, codeStr(c, SEG, 0x3A52), 0x15, 0x1, {0x1FC, 0xD1, 0x200, 0xD5}, 0x1, {0x1D7, 0x134}, 0xFF88); // "Knopf"
	c.s16(g_depthBands + 4, 0x3E7);
	c.s16(g_depthBands + 8, 0x0);
	c.s16(g_scaleBands, 0x0);
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	c.s8(g_drawMode, 3);
}

// procedure Room0AbObjects   (12:3CDE), derived by tools/derive_setup.py
void Room0AbObjects(Ctx &c) {
	constexpr int SEG = 12;
	if (c.argB(6)) {
		spriteSetLoad(c, c.ds(g_objects + 4 * obj::SIZE), resource(1, 1966044), 0x0);
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			if (c.g8(g_prevRoom) != room::R1A_WAHRINGEN_GATE) {
				objectInit(c, c.ds(g_hero), {0x52, 0x129}, 0x1451F, 0x33, 0x4, 0x4, 0x1, 0x0);
			} else {
				objectInit(c, c.ds(g_hero), {0x52, 0x131}, 0x1451F, 0x33, 0x4, 0x4, 0x1, 0x0);
			}
		}
		objectInit(c, c.ds(g_objects + 4 * obj::SIZE), {0x16D, 0xF8}, 0x0, 0x1, 0x9, 0x4, 0x1, 0x1);
		c.callFar(24, 0x4D3D, Args().p(c.ds(g_objects + 4 * obj::SIZE)).w(0x1).w(0xFFFF)); // ObjectSetLoopAnim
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
		sampleLoad(c, 0x1, resource(5, 1848867), 0x2B67);
	}
	defineHotspot(c, {}, codeStr(c, SEG, 0x3CBB), 0x12, 0x1, {0x38, 0xE0, 0x6E, 0x133}, 0x1, {0x52, 0x131}, 0x77); // "Ausgang"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TALK_TO, 0x0}}, codeStr(c, SEG, 0x3CC3), 0x13, 0x1, {0x164, 0xED, 0x185, 0x10E}, 0x1, {0x13E, 0x145}, 0xFF88); // "Wachleiter"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TALK_TO, 0x3}}, codeStr(c, SEG, 0x3CCE), 0x14, 0x1, {0x1BC, 0x10A, 0x1E8, 0x15A}, 0x1, {0x143, 0x15E}, 0x22); // "Drakkenoffizier"
	c.s16(g_depthBands + 4, 0x3E7);
	c.s16(g_depthBands + 8, 0x0);
	c.s16(g_scaleBands + 0xA, 0x0);
	c.s16(g_scaleBands + 8, 0x12C);
	c.s16(g_scaleBands + 6, 0x12D);
	c.s16(g_scaleBands + 4, 0x144);
	c.s16(g_scaleBands + 2, 0x146);
	c.s16(g_scaleBands, 0x168);
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	c.s8(g_drawMode, 3);
}

// procedure Room01Objects   (20:0098), derived by tools/derive_setup.py
void Room01Objects(Ctx &c) {
	constexpr int SEG = 20;
	if (c.argB(6)) {
		spriteSetLoad(c, c.ds(g_objects + 4 * obj::SIZE), resource(1, 156761), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 5 * obj::SIZE), resource(1, 158349), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 6 * obj::SIZE), resource(1, 164977), 0x0);
		spriteSetLoad(c, c.ds(g_objects + 7 * obj::SIZE), resource(1, 156601), 0x0);
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + obj::CHANGED, 1);
		} else {
			if (c.g8(g_prevRoom) != 255) {
				objectInit(c, c.ds(g_hero), {0x6C, 0xF4}, 0x1451F, 0x22, 0x4, 0x4, 0x1, 0x0);
			} else {
				objectInit(c, c.ds(g_hero), {0x6C, 0xF4}, 0x1451F, 0x22, 0x4, 0x4, 0x1, 0x0);
				c.s8(g_firstRoom, 1);
			}
		}
		objectInit(c, c.ds(g_objects + 4 * obj::SIZE), {0x1BC, 0xDD}, 0x0, 0x1, 0x9, 0x4, 0x0, 0x1);
		objectInit(c, c.ds(g_objects + 5 * obj::SIZE), {0x1FD, 0xC1}, 0x0, 0x1, 0x9, 0x4, 0x0, 0x1);
		objectInit(c, c.ds(g_objects + 6 * obj::SIZE), {0x19B, 0xB8}, 0x0, 0x1, 0x9, 0x4, 0x0, 0x1);
		objectInit(c, c.ds(g_objects + 7 * obj::SIZE), {0x1D3, 0xCF}, 0x0, 0x1, 0x9, 0x4, 0x0, 0x1);
		c.callFar(24, 0x4D6B, Args().p(c.ds(g_objects + 4 * obj::SIZE)).w(0x3).w(0x3)); // ObjectSetAnimMode8
		c.callFar(24, 0x4D6B, Args().p(c.ds(g_objects + 5 * obj::SIZE)).w(0x3).w(0x3)); // ObjectSetAnimMode8
		c.callFar(24, 0x4D6B, Args().p(c.ds(g_objects + 6 * obj::SIZE)).w(0x3).w(0x3)); // ObjectSetAnimMode8
		c.callFar(24, 0x4D6B, Args().p(c.ds(g_objects + 7 * obj::SIZE)).w(0x1).w(0x3)); // ObjectSetAnimMode8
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
		sampleLoad(c, 0x1, resource(5, 1203847), 0x2B67);
		sampleLoad(c, 0x2, resource(5, 1257547), 0x2B67);
		sampleLoad(c, 0x3, resource(5, 1199906), 0x2B67);
		sampleLoad(c, 0x4, resource(5, 1281928), 0x2B67);
		sampleLoad(c, 0x5, resource(5, 1184184), 0x2B67);
		sampleLoad(c, 0x6, resource(5, 1208261), 0x2B67);
		sampleLoad(c, 0x7, resource(5, 1335666), 0x2B67);
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::OPEN, 0x0}}, codeStr(c, SEG, 0x0002), 0x12, 0x1, {0x3A, 0x71, 0x72, 0xED}, 0x1, {0x58, 0xF3}, 0x66);
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::PRESS, 0x0}}, codeStr(c, SEG, 0x000F), 0x13, 0x1, {0x76, 0xB7, 0x79, 0xBB}, 0x1, {0x89, 0x10A}, 0x66); // "Knopf"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::PRESS, 0x0}}, codeStr(c, SEG, 0x0015), 0x14, 0x1, {0x76, 0xAC, 0x79, 0xB1}, 0x1, {0x5F, 0xFF}, 0xFF88); // "Taste"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x001B), 0x15, 0x1, {0xD4, 0xC0, 0xEC, 0xCA}, 0x1, {0xDE, 0x109}, 0x77); // "Messuhr"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0023), 0x16, 0x1, {0x50, 0x89, 0x60, 0x96}, 0x0, {0x6C, 0xF4}, 0x66); // "Fensterchen"
	if (c.g8(g_flags + flag::ROOM1_LOCKER_CLOSED)) {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::OPEN, 0x0}, {verb::MOVE, 0x1}}, codeStr(c, SEG, 0x002F), 0x17, 0x1, {0x0, 0x5E, 0x38, 0x103}, 0x1, {0x2F, 0x110}, 0x66); // "Blechschrank"
	} else {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::CLOSE, 0x0}, {verb::MOVE, 0x1}}, codeStr(c, SEG, 0x002F), 0x17, 0x1, {0x0, 0x5E, 0x38, 0x103}, 0x1, {0x2F, 0x110}, 0x66); // "Blechschrank"
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::USE, 0x1}}, codeStr(c, SEG, 0x003C), 0x18, 0x1, {0x149, 0xE8, 0x18C, 0x13E}, 0x1, {0x143, 0x114}, 0x22); // "Pilotensessel"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::USE, 0x2}}, codeStr(c, SEG, 0x004A), 0x19, 0x1, {0x196, 0xC4, 0x1EB, 0xEC}, 0x1, {0x1C8, 0x11D}, 0x77); // "Konsolen"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::PRESS, 0x0}}, codeStr(c, SEG, 0x0053), 0x1A, 0x1, {0x1D1, 0xCE, 0x1E5, 0xD7}, 0x1, {0x1EC, 0x123}, 0x66); // "Schalter"
	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x005C), 0x1B, 0x1, {0x1CA, 0xEF, 0x1D5, 0xFB}, (!c.g8(g_flags + flag::ROOM1_KEY_IN_SWITCH_LOCK)), {0x1CF, 0x11A}, 0x77); // "Sicherheitsschloß"
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TALK_TO, 0x0}}, codeStr(c, SEG, 0x006E), 0x1C, 0x1, {0xAD, 0x59, 0x10D, 0xBE}, 0x1, {0x116, 0x10A}, 0x66); // "Cal"
	if (c.g8(g_flags + flag::ROOM1_KEY_IN_SWITCH_LOCK)) {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}, {verb::TURN, 0x1}}, codeStr(c, SEG, 0x0072), 0x1D, 0x1, {0x1CA, 0xEF, 0x1D5, 0xFB}, 0x1, {0x1CF, 0x11A}, 0x77); // "Masterkey"
	} else {
		defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x007C), 0x1D, 0x1, {0x1AA, 0xCC, 0x1B4, 0xD2}, (!c.g8(g_flags + flag::ROOM1_KEY_TAKEN)), {0x198, 0x11E}, 0xFF88); // "Schlüssel"
	}
	defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x0086), 0x1E, 0x1, {0x1D, 0xAF, 0x22, 0xB5}, (!c.g8(g_flags + flag::ROOM1_LOCKER_CLOSED) && c.g8(g_flags + flag::ROOM1_OXYGEN_CARTRIDGE_IN_LOCKER)), {0x2F, 0x110}, 0x66); // "Sauerstoffpatrone"
	if (!c.g8(g_flags + flag::ROOM1_KEY_IN_SWITCH_LOCK)) {
		c.s8(g_objects + 4 * obj::SIZE + obj::LAYER, 255);
		c.s8(g_objects + 5 * obj::SIZE + obj::LAYER, 255);
		c.s8(g_objects + 6 * obj::SIZE + obj::LAYER, 255);
		c.s8(g_objects + 7 * obj::SIZE + obj::LAYER, 255);
	}
	c.s16(g_depthBands, 0x3E7);
	c.s16(g_depthBands + 4, 0x140);
	c.s16(g_depthBands + 8, 0x0);
	c.s16(g_scaleBands + 4, 0x0);
	c.s16(g_scaleBands + 2, 0x124);
	c.s16(g_scaleBands, 0x172);
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	if (c.g8(g_flags + flag::ROOM1_KEY_IN_SWITCH_LOCK)) {
		placeAnim(c, {0x1A7, 0xCC}, 0x9, resource(1, 155732), 0x0);
	} else {
		if (c.g8(g_flags + flag::ROOM1_KEY_TAKEN)) {
			placeAnim(c, {0x1A7, 0xCC}, 0x9, resource(1, 155732), 0x0);
		}
	}
	if (c.g8(g_flags + flag::ROOM1_KEY_IN_SWITCH_LOCK)) {
		placeAnim(c, {0x1C9, 0xEC}, 0x9, resource(1, 155867), 0x0);
	}
	if (!c.g8(g_flags + flag::ROOM1_LOCKER_CLOSED)) {
		placeAnim(c, {0x12, 0x62}, 0x9, resource(1, 183814), 0x0);
	}
	if (!c.g8(g_flags + flag::ROOM1_LOCKER_CLOSED)) {
		if (!c.g8(g_flags + flag::ROOM1_OXYGEN_CARTRIDGE_IN_LOCKER)) {
			placeAnim(c, {0x1A, 0xAD}, 0x9, resource(1, 167819), 0x0);
		}
	}
	if (!c.g8(g_flags)) {
		placeAnim(c, {0x33, 0x5E}, 0x9, resource(1, 323558), 0x0);
	}
	c.s8(g_drawMode, 0);
}

// procedure ResetGameState   (21:0002), derived by tools/derive_setup.py
void ResetGameState(Ctx &c) {
	c.s8(g_flags, 1);
	c.s8(g_flags + flag::ROOM1_CABIN_PRESSURIZED, 1);
	c.s8(g_flags + flag::ROOM1_GREEN_SWITCH_ACTIVE, 0);
	c.s8(g_flags + flag::ROOM1_LOCKER_CLOSED, 1);
	c.s8(g_flags + flag::ROOM1_KEY_IN_SWITCH_LOCK, 0);
	c.s8(g_flags + flag::ROOM1_KEY_TAKEN, 0);
	c.s8(g_flags + flag::ROOM2_CARGO_HATCH_CLOSED, 1);
	c.s8(g_flags + flag::ROOM2_CARGO_HATCH_OPEN, 0);
	c.s8(g_flags + flag::ROOM1_OXYGEN_CARTRIDGE_IN_LOCKER, 1);
	c.s8(g_flags + flag::HAS_OXYGEN_CARTRIDGE, 0);
	c.s8(g_flags + flag::MASK_HAS_OXYGEN_CARTRIDGE, 0);
	c.s8(g_flags + flag::WEARING_BREATHING_MASK, 0);
	c.s8(g_flags + flag::ROOM3_LEVER_PULLED, 0);
	c.s8(g_flags + flag::ROOM3_LEVER_NOT_PULLED, 1);
	c.s8(g_flags + flag::ROOM3_BLOCKER_RELEASED, 0);
	c.s8(g_flags + flag::ROOM3_EMPTY_BATTERY_ON_BENCH, 1);
	c.s8(g_flags + flag::HAS_EMPTY_BATTERY, 0);
	c.s8(g_flags + flag::ROOM3_EMPTY_BATTERY_IN_CHARGER, 0);
	c.s8(g_flags + flag::ROOM3_CHARGED_BATTERY_IN_CHARGER, 0);
	c.s8(g_flags + flag::HAS_CHARGED_BATTERY, 0);
	c.s8(g_flags + flag::DRAKKEN_OFFICER_MET, 0);
	c.s8(g_flags + flag::DRAKKEN_OFFICER_PROVOKED_ONCE, 0);
	c.s8(g_flags + flag::DRAKKEN_OFFICER_INSULTED, 0);
	c.s8(g_flags + flag::DRAGON_AT_PLATFORM, 0);
	c.s8(g_flags + flag::DRAKKEN_OFFICER_DIALOG_ENDED, 0);
	c.s8(g_flags + flag::DRAKKEN_OFFICER_SENT_HERO_AWAY, 0);
	c.s8(g_flags + flag::DRAKKEN_OFFICER_DEFIED, 0);
	c.s8(g_flags + flag::UNUSED_1B, 0);
	c.s8(g_flags + flag::GAME_OVER, 0);
	c.s8(g_flags + flag::ROOM3_SHAFT_HAS_CHARGED_BATTERY, 0);
	c.s8(g_flags + flag::ROOM3_SHAFT_HAS_EMPTY_BATTERY, 0);
	c.s8(g_flags + flag::ROOM3_SHAFT_HOTSPOT_SHOWS_CHARGED_BATTERY, 0);
	c.s8(g_flags + flag::ROOM3_SHAFT_HOTSPOT_SHOWS_EMPTY_BATTERY, 0);
	c.s8(g_flags + flag::ROOM3_SHAFT_EMPTY, 0);
	c.s8(g_flags + flag::ROOM3_MOONCAR_HOOD_OPEN, 0);
	c.s8(g_flags + flag::ROOM3_MOONCAR_POWERED, 0);
	c.s8(g_flags + flag::ROOM3_MOONCAR_BLOCKED, 1);
	c.s8(g_flags + flag::MOONCAR_IN_CARGO_HOLD, 1);
	c.s8(g_flags + flag::ROOM6_OUTER_AIRLOCK_DOOR_OPEN, 1);
	c.s8(g_flags + flag::ROOM6_INNER_AIRLOCK_DOOR_OPEN, 0);
	c.s8(g_flags + flag::TALKED_TO_ROOM7_GUARD, 0);
	c.s8(g_flags + flag::ROOM7_FLOWER_HESITATED, 0);
	c.s8(g_flags + flag::ROOM7_FLOWER_PICKED, 0);
	c.s8(g_flags + flag::ROOM7_DOOR_OPEN, 0);
	c.s8(g_flags + flag::ROOM6_AIRLOCK_PRESSURIZED, 0);
	c.s8(g_flags + flag::ROOM6_WHEEL_TURNED, 0);
	c.s8(g_flags + flag::ROOM6_WHEEL_TURNED_2, 0);
	c.s8(g_flags + flag::ROOM0C_KNOCKED_WALL_14, 0);
	c.s8(g_flags + flag::ROOM0C_KNOCKED_WALL_15, 0);
	c.s8(g_flags + flag::ROOM0C_KNOCKED_WALL_16, 0);
	c.s8(g_flags + flag::CELL101_DOOR_CLOSED, 1);
	c.s8(g_flags + flag::ROOM0C_BUNK_BROKEN, 0);
	c.s8(g_flags + flag::ROOM0C_BUNK_MOVE_COUNT, 0);
	c.s8(g_flags + flag::ROOM0C_BUNK_FOLDED_UP, 0);
	c.s8(g_flags + flag::ROOM0C_PLANK_ON_FLOOR, 0);
	c.s8(g_flags + flag::ROOM0C_PLANK_ON_FLOOR, 0);
	c.s8(g_flags + flag::HAS_PLANK, 1);
	c.s8(g_flags + flag::ROOM0C_FOOD_BOWL_DELIVERED, 0);
	c.s8(g_flags + flag::HAS_TIN_BOWL, 0);
	c.s8(g_flags + flag::TIN_BOWL_HAS_PORRIDGE, 1);
	c.s8(g_flags + flag::CELL102_DOOR_CLOSED, 1);
	c.s8(g_flags + flag::HELLAMI_SNUBBED_HERO, 0);
	c.s8(g_flags + flag::HELLAMI_SYMPATHY_COUNT, 0);
	c.s8(g_flags + flag::HELLAMI_ASKED_HER_CRIME, 0);
	c.s8(g_flags + flag::HELLAMI_ASKED_FARE_DODGERS, 0);
	c.s8(g_flags + flag::HELLAMI_ASKED_DESTINATION, 0);
	c.s8(g_flags + flag::HELLAMI_ASKED_DRAGONMASTERS, 0);
	c.s8(g_flags + flag::HELLAMI_ASKED_DRAGON_ISLAND, 0);
	c.s8(g_flags + flag::HELLAMI_DIALOG_FINISHED, 0);
	c.s8(g_flags + flag::UNUSED_44, 0);
	c.s8(g_flags + flag::CELL103_DOOR_CLOSED, 1);
	c.s8(g_flags + flag::ROOM0E_BUNK_FOLDED_UP, 0);
	c.s8(g_flags + flag::ROOM0D_BUNK_FOLDED_UP, 0);
	c.s8(g_flags + flag::ROOM0F_GUARD_WARNING_GIVEN, 0);
	c.s8(g_flags + flag::CELL102_TIMER_DISABLED, 0);
	c.s8(g_flags + flag::ROOM0C_SPOON_IN_BOWL, 1);
	c.s8(g_flags + flag::ROOM0C_PORRIDGE_ON_FLOOR, 0);
	c.s8(g_flags + flag::ROOM0C_PORRIDGE_ON_FLOOR, 0);
	c.s8(g_flags + flag::ROOM0C_BOWL_ON_FLOOR, 0);
	c.s8(g_flags + flag::ROOM0C_SPOON_ON_FLOOR, 0);
	c.s8(g_flags + flag::HAS_SPOON, 0);
	c.s8(g_flags + flag::HAS_PORRIDGE, 0);
	c.s8(g_flags + flag::ROOM9_DRAGON_PILOT_APPEARED, 0);
	c.s8(g_flags + flag::ROOM0C_LOOSE_STONE_FOUND, 0);
	c.s8(g_flags + flag::ROOM0C_WALL_INTACT, 1);
	c.s8(g_flags + flag::ROOM0C_HOLE_BROKEN_GFX, 0);
	c.s8(g_flags + flag::ROOM0C_HOLE_HOTSPOT, 0);
	c.s8(g_flags + flag::HAS_BOOK, 0);
	c.s8(g_flags + flag::BOOK_IN_CAVE, 1);
	c.s8(g_flags + flag::MAP_IN_CAVE, 1);
	c.s8(g_flags + flag::HAS_CAVE_MAP, 0);
	c.s8(g_flags + flag::ROOM0E_FLOOR_PATCH_VISIBLE, 0);
	c.s8(g_flags + flag::ROOM0E_SECRET_PASSAGE_VISIBLE, 0);
	c.s8(g_flags + flag::ROOM0E_SECRET_PASSAGE_DUG, 0);
	c.s8(g_flags + flag::ROOM0E_HOLE_DUG_GFX, 0);
	c.s8(g_flags + flag::SECRET_PASSAGE_TO_CELL201_KNOWN, 0);
	c.s8(g_flags + flag::CELL201_DOOR_CLOSED, 1);
	c.s8(g_flags + flag::ROOM11_BUNK_FOLDED_UP, 1);
	c.s8(g_flags + flag::ROOM12_BUNK_FOLDED_UP, 0);
	c.s8(g_flags + flag::ROOM13_BUNK_FOLDED_UP, 0);
	c.s8(g_flags + flag::ROOM11_SECRET_PASSAGE_VISIBLE, 1);
	c.s8(g_flags + flag::CELL202_DOOR_CLOSED, 1);
	c.s8(g_flags + flag::CELL203_DOOR_CLOSED, 1);
	c.s8(g_flags + flag::BLOCK2_EXIT_DOOR_CLOSED, 1);
	c.s8(g_flags + flag::ROOM15_SLEEPING_GUARD_NOTICED, 0);
	c.s8(g_flags + flag::ROOM15_MASTER_KEY_NOTICED, 0);
	c.s8(g_flags + flag::MASTER_KEY_ON_TABLE, 1);
	c.s8(g_flags + flag::ROOM7_DRAGON_LANDING_SEQ_SHOWN, 0);
	c.s8(g_flags + flag::ROOM27_CAVE_BEHIND_BUSH_FOUND, 0);
	c.s8(g_flags + flag::ROOM3_AGGREGATE_SEQ_SHOWN, 0);
	c.s8(g_flags + flag::HELLAMI_CELL_NOT_VISITED, 1);
	c.s8(g_flags + flag::ESCAPED_WITH_HELLAMI, 0);
	c.s8(g_flags + flag::ESCAPED_WITH_HELLAMI_2, 0);
	c.s8(g_flags + flag::ROOM16_ESCAPE_SEQ_PENDING, 0);
	c.s8(g_flags + flag::ROOM1B_ARRIVAL_SEQ_PENDING, 0);
	c.s8(g_flags + flag::MET_TAVERN_KOLLIE, 0);
	c.s8(g_flags + flag::TAVERN_KOLLIE_INTIMIDATED, 0);
	c.s8(g_flags + flag::KNOWS_QUELTHAN_QUEST, 0);
	c.s8(g_flags + flag::KOLLIE_REVEALED_TRANSPORT, 0);
	c.s8(g_flags + flag::KOLLIE_BLUFFED_AND_RELEASED, 0);
	c.s8(g_flags + flag::ROOM23_NOTICE_SHOWS_LECTURE, 1);
	c.s8(g_flags + flag::ROOM1B_SWIM_STATE, 0);
	c.s8(g_flags + flag::TALKED_TO_HELLAMI_AT_LAKE, 0);
	c.s8(g_flags + flag::HELLAMI_LEFT_LAKE, 0);
	c.s8(g_flags + flag::ROOM2B_STATUE_GEM_SPOTTED, 0);
	c.s8(g_flags + flag::ROOM2B_STATUE_GEM_PRESENT, 0);
	c.s8(g_flags + flag::QUALBERT_MET_OFFER_DECLINED, 0);
	c.s8(g_flags + flag::BROTHERS_HIRED_HERO_VS_QUALBERT, 0);
	c.s8(g_flags + flag::QUALBERT_PAID_DELIVERY_REWARD, 0);
	c.s8(g_flags + flag::CREAM_PIE_1_CARRIED, 0);
	c.s8(g_flags + flag::CREAM_PIE_2_CARRIED, 0);
	c.s8(g_flags + flag::QUALBERT_UNUSED_84, 0);
	c.s8(g_flags + flag::PACKAGE_DELIVERED_TO_BROTHERS, 0);
	c.s8(g_flags + flag::GOT_PACKAGE_FROM_QUALBERT, 0);
	c.s8(g_flags + flag::OSTHOR_UNUSED_87, 0);
	c.s8(g_flags + flag::OSTHOR_GREETED_THIS_VISIT, 0);
	c.s8(g_flags + flag::LECTURE_TICKET_BOUGHT, 0);
	c.s8(g_flags + flag::OSTHOR_GAVE_BOTH_PIES, 0);
	c.s8(g_flags + flag::HAS_BEER_CAN, 0);
	c.s8(g_flags + flag::BOUGHT_KNIFE_FROM_OSTHOR, 0);
	c.s8(g_flags + flag::BOUGHT_CLIMBING_GEAR, 0);
	c.s8(g_flags + flag::OSTHOR_UNUSED_8D, 0);
	c.s8(g_flags + flag::MONEY_FOLINT, 0);
	c.s8(g_flags + flag::GOT_PACKAGE_FROM_QUALBERT, 0);
	c.s8(g_flags + flag::QUALBERT_DEAL_PAY_LATER, 0);
	c.s8(g_flags + flag::QUALBERT_DEAL_25_FOLINT, 0);
	c.s8(g_flags + flag::QUALBERT_DEAL_35_FOLINT, 0);
	c.s8(g_flags + flag::MET_THREE_BROTHERS, 0);
	c.s8(g_flags + flag::QUALBERT_HIT_WITH_PIE, 0);
	c.s8(g_flags + flag::BROTHERS_PAID_PIE_REWARD, 0);
	c.s8(g_flags + flag::HEARD_OF_LAKKASOOR, 0);
	c.s8(g_flags + flag::BROTHERS_GAVE_PIE_ADVANCE, 0);
	c.s8(g_flags + flag::BROTHERS_DLG41_EVENT5, 0);
	c.s8(g_flags + flag::ROOM1B_LAKE_SHADOW_PRESENT, 0);
	c.s8(g_flags + flag::QUALBERT_PIE_DONE_UNUSED, 0);
	c.s8(g_flags + flag::QUALBERT_IN_INN, 1);
	c.s8(g_flags + flag::WIRT_BOUGHT_BEER_RECIPE, 0);
	c.s8(g_flags + flag::WIRT_RECIPE_PRICE_DECLINED, 0);
	c.s8(g_flags + flag::WIRT_WANTS_BEER_RECIPE, 0);
	c.s8(g_flags + flag::TALKED_TO_WIRT, 0);
	c.s8(g_flags + flag::ASKED_WIRT_FOR_BEER, 0);
	c.s8(g_flags + flag::ATTENDED_DRAGON_LECTURE, 0);
	c.s8(g_flags + flag::ROOM1B_NUTS_ON_TREE, 1);
	c.s8(g_flags + flag::ROOM1B_NUTS_FLOATING_IN_LAKE, 0);
	c.s8(g_flags + flag::HAS_GOLAA_NUT, 0);
	c.s8(g_flags + flag::HAS_NUTS_FROM_LAKE, 0);
	c.s8(g_flags + flag::ROOM1B_NUT_FALL_SETUP_DONE, 0);
	c.s8(g_flags + flag::HELLAMI_DIALOG_COMPLETE, 0);
	c.s8(g_flags + flag::ROOM28_DRAGON_PRESENT, 1);
	c.s8(g_flags + flag::ROOM28_DRAGON_FIRST_LOOK_PENDING, 1);
	c.s8(g_flags + flag::ROOM28_DRAGON_IDENTIFIED_YOUNG, 0);
	c.s8(g_flags + flag::ROOM28_DRAGON_LOOK_INIT_PENDING, 1);
	c.s8(g_flags + flag::ROOM28_DRAGON_LOOKED_AB, 0);
	c.s8(g_flags + flag::ROOM28_DRAGON_NOTICED, 0);
	c.s8(g_flags + flag::ROOM28_DRAGON_LOOKED_AD, 0);
	c.s8(g_flags + flag::DRAGON_THORN_REMOVED_AWAITING_FOOD, 0);
	c.s8(g_flags + flag::DRAGON_EXPLAINED_PROBLEM, 0);
	c.s8(g_flags + flag::DRAGON_KNOCKED_OUT, 0);
	c.s8(g_flags + flag::DRAGON_KO_MARK_B1, 0);
	c.s8(g_flags + flag::DRAGON_KO_MARK_B2, 0);
	c.s8(g_flags + flag::ROOM28_THORN_HOTSPOT_ENABLED, 0);
	c.s8(g_flags + flag::ROOM28_THROWN_NUT_LYING, 0);
	c.s8(g_flags + flag::ROOM28_MUSHY_NUT_PRESENT, 1);
	c.s8(g_flags + flag::LECTURE_STARTS_NEXT_INN_VISIT, 0);
	c.s8(g_flags + flag::KNOWS_ABOUT_DRAGONFIRE, 0);
	c.s8(g_flags + flag::DRAGON_FIRST_TALK_PENDING, 1);
	c.s8(g_flags + flag::DRAGON_NAMED_SUSI, 0);
	c.s8(g_flags + flag::SUSI_DLG23_FAREWELL, 0);
	c.s8(g_flags + flag::DRAGON_THORN_REMOVED, 0);
	c.s8(g_flags + flag::GREMGOR_UNUSED_BB, 0);
	c.s8(g_flags + flag::GREMGOR_UNUSED_BC, 0);
	c.s8(g_flags + flag::SUSI_IN_GREMGOR_STABLE, 0);
	c.s8(g_flags + flag::TALKED_TO_GREMGOR, 0);
	c.s8(g_flags + flag::ROOM24_ARRIVED_BY_DRAGON, 0);
	c.s8(g_flags + flag::ROOM24_GLOVE_PRESENT, 1);
	c.s8(g_flags + flag::TOOK_GLOVE_ROOM24, 0);
	c.s8(g_flags + flag::HERO_ARRESTED_PENDING_CELL, 0);
	c.s8(g_flags + flag::ROOM0D_EXECUTION_COUNTDOWN, 0);
	c.s8(g_flags + flag::ROOM1B_MUSHROOM_PRESENT, 1);
	c.s8(g_flags + flag::HAS_STINKPILZ, 0);
	c.s8(g_flags + flag::DLG48_ESCAPE_TRICK_EVENT, 0);
	c.s8(g_flags + flag::ROOM1C_BADGE_REVEALED, 0);
	c.s8(g_flags + flag::ROOM1C_STONE_UNMOVED, 1);
	c.s8(g_flags + flag::ROOM1C_BADGE_TAKEN, 0);
	c.s8(g_flags + flag::MET_ALINA, 0);
	c.s8(g_flags + flag::ALINA_TEMPLE_NEWS_READY, 0);
	c.s8(g_flags + flag::HEARD_ALINA_SICK_MULLOOH_STORY, 0);
	c.s8(g_flags + flag::ALINA_UNUSED_CE, 0);
	c.s8(g_flags + flag::ALINA_COMPLIMENTED, 0);
	c.s8(g_flags + flag::ALINA_NO_MULLOOH_LEFT_D0, 0);
	c.s8(g_flags + flag::ALINA_NO_MULLOOH_LEFT_D1, 0);
	c.s8(g_flags + flag::ALINA_JOKE_REVEALED, 0);
	c.s8(g_flags + flag::TOLD_ALINA_BIG_HERO, 0);
	c.s8(g_flags + flag::TOLD_ALINA_POOR_WRETCH, 0);
	c.s8(g_flags + flag::ALINA_MAOMI_DISCUSSED, 0);
	c.s8(g_flags + flag::ALINA_MAOMI_NOT_YET_DISCUSSED, 1);
	c.s8(g_flags + flag::ALINA_IMPRESSED, 0);
	c.s8(g_flags + flag::ASKED_ALINA_SENT_TO_DESERT, 0);
	c.s8(g_flags + flag::ALINA_COMMON_GROUND, 0);
	c.s8(g_flags + flag::MET_DIKTOR, 0);
	c.s8(g_flags + flag::INN_LECTURE_VARIANT_ACTIVE, 0);
	c.s8(g_flags + flag::LECTURE_PENDING, 0);
	c.s8(g_flags + flag::SUSI_JOINED_HERO, 0);
	c.s8(g_flags + flag::ROOM28_FLAKES_USED_COUNT, 0);
	c.s8(g_flags + flag::TOOK_DEPOSITED_ITEM_CAVE, 0);
	c.s8(g_flags + flag::GOT_MAP_BERG_WOLKENHEIM, 0);
	c.s8(g_flags + flag::GOT_MAP_SUEDMEERFLECK, 0);
	c.s8(g_flags + flag::GOT_MAP_NW_VELDOOR, 0);
	c.s8(g_flags + flag::FOUND_MANYANA_TEMPLE, 0);
	c.s8(g_flags + flag::GRAUBART_INTRODUCED, 0);
	c.s8(g_flags + flag::GRAUBART_RETURN_VISIT, 0);
	c.s8(g_flags + flag::LOOKED_AT_LONELY_MULLOOH, 0);
	c.s8(g_flags + flag::MET_GULDONOR, 0);
	c.s8(g_flags + flag::GOT_PENSION_KEY, 0);
	c.s8(g_flags + flag::GULDONOR_SERVED_HERO, 0);
	c.s8(g_flags + flag::MAOMI_PLAN_TIE_UP_GULDONOR, 0);
	c.s8(g_flags + flag::HAENDLERIN_MET_AS_STRANGER, 0);
	c.s8(g_flags + flag::HAENDLERIN_KNOWS_NAME, 0);
	c.s8(g_flags + flag::ROOM31_SCHOLAR_REVISIT_UNSET, 0);
	c.s8(g_flags + flag::ADMIRED_HAENDLERIN, 0);
	c.s8(g_flags + flag::HAENDLERIN_GAVE_BOWL, 0);
	c.s8(g_flags + flag::HAENDLERIN_SUSPECTS_SPY, 0);
	c.s8(g_flags + flag::ASKED_HAENDLERIN_LAKKASOOR, 0);
	c.s8(g_flags + flag::DLG73_EV9_DONE_UNUSED, 0);
	c.s8(g_flags + flag::ROOM2A_JOSBAOL_ARRIVAL_PENDING, 0);
	c.s8(g_flags + flag::ROOM2A_ENTERED_FROM_TEMPLE, 0);
	c.s8(g_flags + flag::ROOM2A_JOSBAOL_PRESENT, 0);
	c.s8(g_flags + flag::ROOM31_DIKTOR_TALK_COMPLETE, 0);
	c.s8(g_flags + flag::ROOM31_DIKTOR_RESUME_CHJANT, 1);
	c.s8(g_flags + flag::ROOM31_DIKTOR_RESUME_DIKTOR, 1);
	c.s8(g_flags + flag::ROOM31_DIKTOR_RESUME_BRANDMARK, 1);
	c.s8(g_flags + flag::ROOM31_DIKTOR_RESUME_TWO_BRANDS, 1);
	c.s8(g_flags + flag::HAS_GREYWHITE_MUSHROOM, 0);
	c.s8(g_flags + flag::HAS_FLOWER_TO_SELL, 0);
	c.s8(g_flags + flag::HAS_ROOT_TO_SELL, 0);
	c.s8(g_flags + flag::HAS_STONE_OF_LAKKASOOR, 0);
	c.s8(g_flags + flag::ROOM34_STONE_IN_PLACE, 1);
	c.s8(g_flags + flag::HAS_TEMPLE_RELIC_CHALICE, 0);
	c.s8(g_flags + flag::ROOM2E_MAOMI_REUNION_DONE, 0);
	c.s8(g_flags + flag::MAOMI_REUNION_AGREED_LATER, 0);
	c.s8(g_flags + flag::FLYING_ON_SUSI, 0);
	c.s16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W, 0x0);
	c.s16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W, 0x0);
	c.s8(g_flags + flag::JOSBAOL_TOLD_ABOUT_MAOMI, 0);
	c.s8(g_flags + flag::GRAUBART_TOPIC_BERGWOLKENHEIM_UNSET, 0);
	c.s8(g_flags + flag::KNOWS_NAME_DOLMONAR, 0);
	c.s8(g_flags + flag::KNOWS_NAME_LAKKASOOR, 0);
	c.s8(g_flags + flag::KNOWS_NAME_HALANTOOR, 0);
	c.s8(g_flags + flag::KNOWS_NAME_MINDHOOR, 0);
	c.s8(g_flags + flag::GRAUBART_TOLD_ABOUT_DOLMONAR, 0);
	c.s8(g_flags + flag::MINDHOOR_LOCATION_KNOWN, 0);
	c.s8(g_flags + flag::LAKKASOOR_LOCATION_HINT_KNOWN, 0);
	c.s8(g_flags + flag::UNUSED_115, 0);
	c.s8(g_flags + flag::GINBART_MET_WITH_MAOMI, 0);
	c.s8(g_flags + flag::GINBART_ASKED_SUSI_ORIGIN, 0);
	c.s8(g_flags + flag::STALLMASTER_GREETED, 0);
	c.s8(g_flags + flag::GINBART_ANSWER_SUSI_INHERITED, 0);
	c.s8(g_flags + flag::GINBART_ANSWER_SUSI_BOUGHT, 0);
	c.s8(g_flags + flag::GINBART_ANSWER_SUSI_CARVED, 0);
	c.s8(g_flags + flag::GINBART_ASKED_WHY_IMPROPER, 0);
	c.s8(g_flags + flag::GINBART_ASKED_DRAGONMASTERS_LINK, 0);
	c.s8(g_flags + flag::GINBART_ANSWER_SPECIAL_NET, 0);
	c.s8(g_flags + flag::GINBART_ANSWER_FLEW_TO_ME, 0);
	c.s8(g_flags + flag::GINBART_ASKED_GRAUBART_STORIES, 0);
	c.s8(g_flags + flag::GINBART_DEFENDED_STORIES, 0);
	c.s8(g_flags + flag::GOT_SUSI_CERTIFICATE, 0);
	c.s8(g_flags + flag::GINBART_DLG66_ENDED, 0);
	c.s8(g_flags + flag::GINBART_GAVE_TIP, 0);
	c.s8(g_flags + flag::GINBART_DLG67_GREETED, 0);
	c.s8(g_flags + flag::GINBART_SHOWN_MIRRORS, 0);
	c.s8(g_flags + flag::HAS_MAGIC_MIRRORS, 0);
	c.s8(g_flags + flag::GINBART_TOLD_GEM_COUNT, 0);
	c.s8(g_flags + flag::GINBART_GEM_PROBLEM_TOPIC_UNSET, 0);
	c.s8(g_flags + flag::GINBART_TOLD_TEMPLE_COUNT, 0);
	c.s8(g_flags + flag::GINBART_TEMPLE_PROBLEM_TOPIC_UNSET, 0);
	c.s8(g_flags + flag::HAS_TEMPLE_GEM_ROOM3A, 0);
	c.s8(g_flags + flag::TEMPLE_B_FOUND_UNSET, 0);
	c.s8(g_flags + flag::HAS_TEMPLE_GEM_ROOM2B, 0);
	c.s8(g_flags + flag::TEMPLE_C_FOUND_UNSET, 0);
	c.s8(g_flags + flag::ROOM30_VISITED, 0);
	c.s8(g_flags + flag::UNUSED_132, 0);
	c.s8(g_flags + flag::ROOM30_LANDED_BY_DRAGON_SEQ, 0);
	c.s8(g_flags + flag::ROOM24_LANDED_BY_DRAGON_SEQ, 0);
	c.s8(g_flags + flag::ROOM18_LANDED_BY_DRAGON_SEQ, 0);
	c.s8(g_flags + flag::ROOM30_ARRIVED_BY_DRAGON, 0);
	c.s8(g_flags + flag::SUSI_IN_GREMGOR_STABLE_137, 0);
	c.s8(g_flags + flag::SUSI_COLLECTED_FROM_GREMGOR, 0);
	c.s8(g_flags + flag::GREMGOR_FAREWELL_DONE, 0);
	c.s8(g_flags + flag::ROOM25B_GUILD_MEETING_PENDING, 0);
	c.s8(g_flags + flag::AT_GUILD_MEETING_ROOM25B, 0);
	c.s8(g_flags + flag::HAS_ENTRANCE_TICKET, 0);
	c.s8(g_flags + flag::DOLMONAR_ASKED_TAME_WILD_DRAGONS, 0);
	c.s8(g_flags + flag::DOLMONAR_ASKED_DRAGON_VALUE, 0);
	c.s8(g_flags + flag::DOLMONAR_ASKED_DRAGONMASTERS_FATE, 0);
	c.s8(g_flags + flag::MAOMI_POST_RESCUE_GREETED, 0);
	c.s8(g_flags + flag::MAOMI_POST_RESCUE_LEFT_EARLY, 0);
	c.s8(g_flags + flag::MAOMI_POST_RESCUE_RESUME_PLAN, 0);
	c.s8(g_flags + flag::MAOMI_TOLD_ABOUT_GULDONOR, 0);
	c.s8(g_flags + flag::MET_JOSBAOL, 0);
	c.s8(g_flags + flag::JOSBAOL_LEFT_EARLY, 0);
	c.s8(g_flags + flag::JOSBAOL_LEFT_LATER, 0);
	c.s8(g_flags + flag::MAOMI_RESCUED_FROM_GULDONOR, 0);
	c.s8(g_flags + flag::ROOM25B_MEETING_WARNING_SEQ_DONE, 0);
	c.s8(g_flags + flag::MARKET_NUTS_BOUGHT_NEED_CONTAINER, 0);
	c.s8(g_flags + flag::MARKETWOMAN_GREETED, 0);
	c.s8(g_flags + flag::HAS_MARKET_CRATE, 0);
	c.s8(g_flags + flag::MARKET_NUTS_DEAL_DONE, 0);
	c.s8(g_flags + flag::HAS_PASS_FOR_NUT_DELIVERY, 0);
	c.s8(g_flags + flag::GUARD_STAN_LAUREL_JOKE_MADE, 0);
	c.s8(g_flags + flag::ROOM1A_GUARD_NOT_YET_PASSED, 1);
	c.s8(g_flags + flag::ROOM1A_GUARD_TALKED, 0);
	c.s8(g_flags + flag::INN_DRINK_ORDERED_KIND, 0);
	c.s8(g_flags + flag::MAOMI_IN_BACKROOM, 1);
	c.s8(g_flags + flag::ROOM2D_MAOMI_ESCAPE_PENDING, 0);
	c.s8(g_flags + flag::HAS_GOLAA_NUT_CRATE, 0);
	c.s8(g_flags + flag::ROOM19_CRATE_HIDDEN, 0);
	c.s8(g_flags + flag::ROOM19_CRATE_OWNER_WARNED, 0);
	c.s8(g_flags + flag::ROOM18_SUSI_WAITING_OUTSIDE, 0);
	c.s8(g_flags + flag::ROOM18_SUSI_IN_STABLE_UNPAID, 0);
	c.s8(g_flags + flag::ROOM18_STABLEKEEPER_MET, 0);
	c.s8(g_flags + flag::SUSI_FED_ROOM28, 0);
	c.s8(g_flags + flag::ROOM3C_KEYS_CARRIED_COUNT, 0);
	c.s8(g_flags + flag::HAS_KEY_WHITE, 0);
	c.s8(g_flags + flag::HAS_KEY_GREEN, 0);
	c.s8(g_flags + flag::HAS_KEY_RED, 0);
	c.s8(g_flags + flag::HAS_KEY_YELLOW, 0);
	c.s8(g_flags + flag::HAS_KEY_BLACK, 0);
	c.s8(g_flags + flag::HAS_KEY_ORANGE, 0);
	c.s8(g_flags + flag::HAS_KEY_BROWN, 0);
	c.s8(g_flags + flag::HAS_KEY_BLUE, 0);
	c.s8(g_flags + flag::HAS_KEY_GREY, 0);
	c.s8(g_flags + flag::ROOM3C_REACHED, 0);
	c.s8(g_flags + flag::ROOM3C_FIRST_ENTRY_INIT_DONE, 0);
	c.s8(g_flags + flag::ROOM2B_GEM_TAKEN_FROM_STATUE_EYE, 0);
	c.s8(g_flags + flag::UNUSED_169, 0);
	c.s8(g_flags + flag::SUSI_IN_GINBART_STABLE, 0);
	c.s8(g_flags + flag::ROOM13_HINGE_SHOWN_AS_HINGE, 0);
	c.s8(g_flags + flag::ROOM13_HINGE_SHOWN_AS_PIN, 0);
	c.s8(g_flags + flag::ROOM13_QUELTHAN_IN_HINGE_VISIBLE, 0);
	c.s8(g_flags + flag::HAS_QUELTHAN_FROM_CELL, 0);
	c.s8(g_flags + flag::ROOM13_HINGE_LOOK_COUNT, 0);
	c.s8(g_flags + flag::ROOM13_QUELTHAN_TAKEN_FROM_HINGE, 0);
	c.s8(g_flags + flag::TALKED_TO_ROOM16_GUARD, 0);
	c.s8(g_flags + flag::ROOM3C_DRAWER3_OPEN, 0);
	c.s8(g_flags + flag::ROOM3C_DRAWER2_OPEN, 0);
	c.s8(g_flags + flag::ROOM3C_DRAWER1_OPEN, 0);
	c.s8(g_flags + flag::ROOM3C_LEAVE_PASS_IN_DRAWER, 1);
	c.s8(g_flags + flag::HAS_LEAVE_PASS, 0);
	c.s8(g_flags + flag::ZEP_SENT_HERO_TO_SEARCH, 0);
	c.s8(g_flags + flag::ZEP_MENTIONED_AIR_BEAN, 0);
	c.s8(g_flags + flag::ZEP_TOLD_OF_SECRET_TRICK, 0);
	c.s8(g_flags + flag::SURFACED_FROM_LAKE_DIVE, 0);
	c.s8(g_flags + flag::MET_ZEP, 0);
	c.s8(g_flags + flag::PICKED_SNARE_PLANT_BEAD, 0);
	c.s8(g_flags + flag::AIR_BEAN_IDENTIFIED, 0);
	c.s8(g_flags + flag::ZEP_SAID_TRY_AIR_BEAN, 0);
	c.s8(g_flags + flag::ASKED_ZEP_ABOUT_MINDHOOR, 0);
	c.s8(g_flags + flag::MULLOOH_RIDE_IN_PROGRESS, 0);
	c.s8(g_flags + flag::KNOWS_DRAKKEN_ENCLAVE_RUINS, 0);
	c.s8(g_flags + flag::ROOM2D_BACKDOOR_OPEN, 0);
	c.s8(g_flags + flag::MAP_DESERT_TEMPLE_KNOWN, 0);
	c.s8(g_flags + flag::ROOM32_ARRIVED_BY_MULLOOH, 0);
	c.s8(g_flags + flag::ROOM29_STEM_LEFT_AFTER_BLOSSOM, 0);
	c.s8(g_flags + flag::ROOM29_BLOSSOM_PRESENT, 1);
	c.s8(g_flags + flag::GOT_LILAC_BLOSSOM, 0);
	c.s8(g_flags + flag::ROOM1E_GEM_IN_LEFT_EYE, 0);
	c.s8(g_flags + flag::ROOM1E_GEM_IN_RIGHT_EYE, 0);
	c.s8(g_flags + flag::ROOM1E_GEM_HORN_IN_FOREHEAD, 0);
	c.s8(g_flags + flag::ROOM1E_VISITED, 0);
	c.s8(g_flags + flag::VISITED_SEKAMIDOOR, 0);
	c.s8(g_flags + flag::ROOM1F_SAW_RUINS, 0);
	c.s8(g_flags + flag::ROOM20_MIRROR_HOLLOWS_ACTIVE, 0);
	c.s8(g_flags + flag::ROOM20_LIGHT_TOWERS_ACTIVE, 0);
	c.s8(g_flags + flag::ROOM20_STONE_BLOCKS_RAISED, 0);
	c.s8(g_flags + flag::ROOM22_MIRROR_SEQ_DONE, 0);
	c.s8(g_flags + flag::GUSMAR_PRESENT, 0);
	c.s8(g_flags + flag::QUELTHAN_IN_TEMPLE_HOLE, 0);
	c.s8(g_flags + flag::GUSMAR_APPEARED, 0);
	c.s8(g_flags + flag::ROOM21_CRYSTAL_IN_STATUE_MOUTH, 0);
	c.s8(g_flags + flag::ROOM36_LAKE_REFUSED_ONCE, 0);
	c.s8(g_flags + flag::ROOM36_HERO_IN_LAKE, 0);
	c.s8(g_flags + flag::MAJULIE_DLG74_STARTED, 0);
	c.s8(g_flags + flag::MAJULIE_TOLD_OF_MIRROR_SELLER, 0);
	c.s8(g_flags + flag::MAJULIE_MENTIONED_STRANGER, 0);
	c.s8(g_flags + flag::MAJULIE_CUP_PRICE_60, 0);
	c.s8(g_flags + flag::MAJULIE_CUP_PRICE_80, 0);
	c.s8(g_flags + flag::MAJULIE_CUP_PRICE_100_ASKED, 0);
	c.s8(g_flags + flag::SOLD_GOLD_CUP_TO_MAJULIE, 0);
	c.s8(g_flags + flag::MAJULIE_DEAL_CLOSED, 0);
	c.s8(g_flags + flag::UNUSED_MAJULIE_1A0, 0);
	c.s8(g_flags + flag::ROOM2F_REBELS_DOLMONAR_STAGE, 0);
	c.s8(g_flags + flag::PROMISED_REBELS_RIOT_AT_KOMMANDANTUR, 0);
	c.s8(g_flags + flag::TALKED_TO_REBELS_DLG10, 0);
	c.s8(g_flags + flag::REBELS_THINK_ERIC_IS_SPY, 0);
	c.s8(g_flags + flag::REBELS_ANNOYED, 0);
	c.s8(g_flags + flag::REBELS_CHATTED_POLITELY, 0);
	c.s8(g_flags + flag::ROOM39_PYRAMID_SEQ_1_OR_SOLVED, 1);
	c.s8(g_flags + flag::ROOM39_PYRAMID_SEQ_2, 3);
	c.s8(g_flags + flag::ROOM39_PYRAMID_SEQ_3, 4);
	c.s8(g_flags + flag::ROOM39_PYRAMID_SEQ_4, 2);
	c.s8(g_flags + flag::ROOM39_PYRAMID_SEQ_5, 1);
	c.s8(g_flags + flag::ROOM39_PYRAMID_SEQ_6, 3);
	c.s8(g_flags + flag::ROOM39_PYRAMID_SEQ_7, 4);
	c.s8(g_flags + flag::ROOM39_PYRAMID_SEQ_8, 3);
	c.s8(g_flags + flag::ROOM39_PYRAMID_SEQ_9, 2);
	c.s8(g_flags + flag::ROOM39_PYRAMID_SEQ_10, 1);
	c.s8(g_flags + flag::ROOM39_PYRAMID_SEQ_11, 4);
	c.s8(g_flags + flag::ROOM39_PYRAMID_SEQ_12, 3);
	c.s8(g_flags + flag::ROOM39_PYRAMID_SEQ_STEP, 1);
	c.s8(g_flags + flag::ROOM39_PORTAL_OPEN, 0);
	c.s8(g_flags + flag::ROOM34_GOLD_CUP_PRESENT, 1);
	c.s8(g_flags + flag::ROOM2F_REBELS_GONE_THIS_VISIT, 0);
	c.s8(g_flags + flag::ROOM36_HERO_ON_FAR_SHORE, 0);
	c.s8(g_flags + flag::GINBART_STABLE_FEE_SETTLED, 0);
	c.s8(g_flags + flag::ROOM0A_FIRST_VISIT, 1);
	c.s8(g_flags + flag::TALKED_TO_WACHLEITER, 0);
	c.s8(g_flags + flag::REBELS_SUMMONED_TO_HALANTOOR, 0);
	c.s8(g_flags + flag::ROOM3A_HERO_LEDGE_POS, 1);
	c.s8(g_flags + flag::SNARE_PLANT_STUNNED, 0);
	c.s8(g_flags + flag::GOT_BARRACKS_PASS, 0);
	c.s8(g_flags + flag::ROOM2F_REBEL_TALK_SEQ_PLAYED, 0);
	c.s8(g_flags + flag::SUSI_LEFT_WITH_REMGUR, 0);
	c.s8(g_flags + flag::ROOM3C_OFFICER_AT_DESK, 1);
	c.s8(g_flags + flag::ROOM16_SHED_DOOR_LOCKED, 1);
	c.s8(g_flags + flag::INTERCOM_COMMANDER_RUSE_TRIED, 0);
	c.s8(g_flags + flag::INTERCOM_COMMANDER_RUSE_BURNED, 0);
	c.s8(g_flags + flag::INTERCOM_COLLABORATOR_RUSE_TRIED, 0);
	c.s8(g_flags + flag::INTERCOM_COLLABORATOR_RUSE_BURNED, 0);
	c.s8(g_flags + flag::INTERCOM_CAPTAIN_RUSE_TRIED, 0);
	c.s8(g_flags + flag::INTERCOM_CAPTAIN_RUSE_BURNED, 0);
	c.s8(g_flags + flag::FUEL_LEAK_ALARM_RAISED, 0);
	c.s8(g_flags + flag::ROOM36_MUSHROOM_PRESENT, 1);
	c.s8(g_flags + flag::ROOM37_TUNNEL_ROCK_MOVED, 0);
	c.s8(g_flags + flag::MAOMI_SUGGESTED_ASK_GINBART, 0);
	c.s8(g_flags + flag::ROOM1E_STATUE_COMPLETE, 0);
	c.s8(g_flags + flag::GUSMAR_SENT_HERO_AWAY_ONCE, 0);
	c.s8(g_flags + flag::GUSMAR_SENT_HERO_AWAY_TWICE, 0);
	c.s8(g_flags + flag::ASKED_GUSMAR_SAFURIL_HID_QUELTHAN, 0);
	c.s8(g_flags + flag::GUSMAR_FRIENDLY_BRIEF, 0);
	c.s8(g_flags + flag::GUSMAR_FRIENDLY_FULL, 0);
	c.s8(g_seqPlaceAnimObj, 0);
	c.s8(g_flags + flag::ROOM39_LEFT_PYRAMID_AT_REST, 1);
	c.s8(g_flags + flag::ROOM39_RIGHT_PYRAMID_AT_REST, 1);
	c.s8(g_flags + flag::REPORTED_RUMOR_TO_WACHLEITER, 0);
	c.s8(g_flags + flag::STINK_MUSHROOM_PRANK_PENDING, 0);
	c.s8(g_flags + flag::ARRIVED_IN_SEKAMIDOOR_WITH_MAOMI, 0);
	c.s8(g_flags + flag::REBELS_AT_TAVERN_TABLE, 1);
	c.s8(g_flags + flag::GOT_BREEDER_CONVENTION_TICKET, 0);
	c.s8(g_flags + flag::MET_DRAKKEN_OFFICER, 0);
	c.s8(g_flags + flag::OFFICER_COMPLAINTS_EXHAUSTED, 0);
	c.s8(g_flags + flag::OFFICER_COMPLAINED_NUT_PRICE, 0);
	c.s8(g_flags + flag::OFFICER_ASKED_ENLISTING, 0);
	c.s8(g_flags + flag::OFFICER_COMPLAINED_SHIP_NOISE, 0);
	c.s8(g_flags + flag::OFFICER_CLAIMED_BARRACK_FIRE, 0);
	c.s8(g_flags + flag::RETURNED_KEY_TO_OFFICER, 0);
	c.s8(g_flags + flag::ASKED_LECTURER_ABOUT_WILD_DRAGONS, 0);
	c.s8(g_flags + flag::ROOM37_AIR_TIMER, 0);
	c.s8(g_flags + flag::ROOM36_NOTICED_SOMETHING_IN_BUSHES, 0);
	c.s8(g_flags + flag::ROOM36_BUSHES_CLEARED, 0);
	c.s8(g_flags + flag::ROOM3A_PYRAMID_A_PUSHED, 0);
	c.s8(g_flags + flag::ROOM3A_PYRAMID_C_PUSHED, 0);
	c.s8(g_flags + flag::ROOM3A_GEM_REVEALED, 0);
	c.s8(g_flags + flag::ROOM3A_PYRAMID_A_UP, 1);
	c.s8(g_flags + flag::ROOM3A_PYRAMID_B_UP, 1);
	c.s8(g_flags + flag::ROOM3A_PYRAMID_C_UP, 1);
	c.s8(g_flags + flag::ROOM3A_GEM_TAKEN, 0);
	c.s8(g_flags + flag::MAOMI_STAYS_WITH_GUSMAR, 0);
	c.s8(g_flags + flag::SEKAMIDOOR_PARTING_TALK_DONE, 0);
	c.s8(g_flags + flag::ROOM20_QUELTHAN_SEQ_DONE, 0);
	c.s8(g_flags + flag::ROOM35_LOOKED_AT_PYRAMID, 0);
	c.s8(g_flags + flag::ROOM35_PYRAMID_UP, 1);
	c.s8(g_flags + flag::ROOM36_PYRAMID1_PRESSED, 0);
	c.s8(g_flags + flag::ROOM35_PYRAMID_PRESSED, 0);
	c.s8(g_flags + flag::ROOM36_PYRAMID2_UP, 1);
	c.s8(g_flags + flag::ROOM36_PYRAMID1_REVEALED, 0);
	c.s8(g_flags + flag::ROOM35_ASK_ZEP_WARNING_1, 0);
	c.s8(g_flags + flag::ROOM35_ASK_ZEP_WARNING_2, 0);
	c.s8(g_flags + flag::ATE_AIR_BEAN_UNDERWATER, 0);
	c.s8(g_flags + flag::MAOMI_DEFENDED_HER_LOOKS, 0);
	c.s8(g_flags + flag::MAOMI_TOLD_STABLEMASTER_VANISHED, 0);
	c.s8(g_flags + flag::ROOM26_BOUGHT_CAN, 0);
	c.s8(g_flags + flag::ROOM26_BOUGHT_CREAM_PIES, 0);
	c.s8(g_flags + flag::ROOM26_BOUGHT_LECTURE_TICKET, 0);
	c.s8(g_flags + flag::MAOMI_FAREWELL_DONE, 0);
	c.s8(g_flags + flag::ROOM22_MIRROR_CUTSCENE_PENDING, 0);
	c.s8(g_flags + flag::SAW_LIGHTBEAM_ON_STATUE, 0);
	c.s8(g_flags + flag::ROOM22_ESCAPE_CUTSCENE_PENDING, 0);
	c.s8(g_flags + flag::ROOM20_LIGHTBEAM_DIALOG_PENDING, 0);
	c.s8(g_flags + flag::TOOK_CRYSTAL_FROM_STATUE, 0);
	c.s8(g_flags + flag::CRYSTAL_DELIVERED_TO_CAL, 0);
	c.s8(g_flags + flag::FIRST_MULLOOH_RIDE_DONE, 0);
	c.s8(g_flags + flag::ROOM17_ARRESTED_SCENE_PENDING, 0);
}

// procedure InitTables   (21:1406), derived by tools/derive_setup.py
void InitTables(Ctx &c) {
	constexpr int SEG = 21;
	c.callFar(25, 0x1A7C, Args()); // SYS_Randomize
	c.callFar(5, 0x2E67, Args().w(0x1)); // SetVideoMode
	c.callFar(5, 0x367E, Args()); // ClearVgaMemory
	c.callFar(5, 0x2639, Args()); // MouseHide
	c.callFar(5, 0x2641, Args()); // MouseInit
	c.callFar(5, 0x36FB, Args()); // SetBlackPalette
	c.callFar(5, 0x2ED0, Args().p(codeStr(c, SEG, 0x1063)).w(0x8F0).w(0xD180)); // LoadPalette "HW"
	c.s16(g_walkSpeeds + 0x30, 0x83);
	c.s16(g_walkSpeeds + 0x32, 0x0);
	c.s16(g_walkSpeeds + 0x34, 0x1000);
	c.s16(g_walkSpeeds + 0x36, 0x9A82);
	c.s16(g_walkSpeeds + 0x38, 0x9999);
	c.s16(g_walkSpeeds + 0x3A, 0x7999);
	c.s16(g_walkSpeeds + 0x3C, 0xA82);
	c.s16(g_walkSpeeds + 0x3E, 0xA3D7);
	c.s16(g_walkSpeeds + 0x40, 0x5D70);
	c.s16(g_walkSpeeds + 0x42, 0x9A82);
	c.s16(g_walkSpeeds + 0x44, 0x9999);
	c.s16(g_walkSpeeds + 0x46, 0x3999);
	c.s16(g_walkSpeeds + 0x48, 0x1482);
	c.s16(g_walkSpeeds + 0x4A, 0x47AE);
	c.s16(g_walkSpeeds + 0x4C, 0x1AE1);
	c.s16(g_walkSpeeds + 0x4E, 0x3381);
	c.s16(g_walkSpeeds + 0x50, 0x3333);
	c.s16(g_walkSpeeds + 0x52, 0x7333);
	c.s16(g_walkSpeeds + 0x54, 0x3D81);
	c.s16(g_walkSpeeds + 0x56, 0xD70A);
	c.s16(g_walkSpeeds + 0x58, 0x30A3);
	c.s16(g_walkSpeeds + 0x5A, 0x5280);
	c.s16(g_walkSpeeds + 0x5C, 0x1EB8);
	c.s16(g_walkSpeeds + 0x5E, 0x6B85);
	c.s16(g_walkSpeeds, 0x6681);
	c.s16(g_walkSpeeds + 2, 0x6666);
	c.s16(g_walkSpeeds + 4, 0x6666);
	c.s16(g_walkSpeeds + 6, 0x5281);
	c.s16(g_walkSpeeds + 8, 0x1EB8);
	c.s16(g_walkSpeeds + 0xA, 0x4B85);
	c.s16(g_walkSpeeds + 0xC, 0x3D81);
	c.s16(g_walkSpeeds + 0xE, 0xD70A);
	c.s16(g_walkSpeeds + 0x10, 0x30A3);
	c.s16(g_walkSpeeds + 0x12, 0xA481);
	c.s16(g_walkSpeeds + 0x14, 0x3D70);
	c.s16(g_walkSpeeds + 0x16, 0x170A);
	c.s16(g_walkSpeeds + 0x18, 0x1F80);
	c.s16(g_walkSpeeds + 0x1A, 0xEB85);
	c.s16(g_walkSpeeds + 0x1C, 0x7851);
	c.s16(g_walkSpeeds + 0x1E, 0xF680);
	c.s16(g_walkSpeeds + 0x20, 0x5C28);
	c.s16(g_walkSpeeds + 0x22, 0x428F);
	c.s16(g_walkSpeeds + 0x24, 0xCD80);
	c.s16(g_walkSpeeds + 0x26, 0xCCCC);
	c.s16(g_walkSpeeds + 0x28, 0xCCC);
	c.s16(g_walkSpeeds + 0x2A, 0x337F);
	c.s16(g_walkSpeeds + 0x2C, 0x3333);
	c.s16(g_walkSpeeds + 0x2E, 0x3333);
	c.s16(g_walkSpeeds + 0x60, 0x6681);
	c.s16(g_walkSpeeds + 0x62, 0x6666);
	c.s16(g_walkSpeeds + 0x64, 0x6666);
	c.s16(g_walkSpeeds + 0x66, 0x5281);
	c.s16(g_walkSpeeds + 0x68, 0x1EB8);
	c.s16(g_walkSpeeds + 0x6A, 0x4B85);
	c.s16(g_walkSpeeds + 0x6C, 0x3D81);
	c.s16(g_walkSpeeds + 0x6E, 0xD70A);
	c.s16(g_walkSpeeds + 0x70, 0x30A3);
	c.s16(g_walkSpeeds + 0x72, 0xA481);
	c.s16(g_walkSpeeds + 0x74, 0x3D70);
	c.s16(g_walkSpeeds + 0x76, 0x170A);
	c.s16(g_walkSpeeds + 0x78, 0x1F80);
	c.s16(g_walkSpeeds + 0x7A, 0xEB85);
	c.s16(g_walkSpeeds + 0x7C, 0x7851);
	c.s16(g_walkSpeeds + 0x7E, 0xF680);
	c.s16(g_walkSpeeds + 0x80, 0x5C28);
	c.s16(g_walkSpeeds + 0x82, 0x428F);
	c.s16(g_walkSpeeds + 0x84, 0xCD80);
	c.s16(g_walkSpeeds + 0x86, 0xCCCC);
	c.s16(g_walkSpeeds + 0x88, 0xCCC);
	c.s16(g_walkSpeeds + 0x8A, 0x337F);
	c.s16(g_walkSpeeds + 0x8C, 0x3333);
	c.s16(g_walkSpeeds + 0x8E, 0x3333);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1066)).p(c.ds(g_verbNames)).w(0x14)); // SYS_StrStore "Untersuche "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1072)).p(c.ds(g_verbNames + 0x15)).w(0x14)); // SYS_StrStore "Benutze "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x107B)).p(c.ds(g_verbNames + 0x2A)).w(0x14)); // SYS_StrStore "Sprich mit "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1087)).p(c.ds(g_verbNames + 0x3F)).w(0x14)); // SYS_StrStore "Nimm "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1072)).p(c.ds(g_verbNames + 0x54)).w(0x14)); // SYS_StrStore "Benutze "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x108D)).p(c.ds(g_verbNames + 0x69)).w(0x14)); // SYS_StrStore "Drehe "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1094)).p(c.ds(g_verbNames + 0x7E)).w(0x14)); // SYS_StrStore "Drücke "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x109C)).p(c.ds(g_verbNames + 0x93)).w(0x14)); // SYS_StrStore "Grabe "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x10A3)).p(c.ds(g_verbNames + 0xA8)).w(0x14)); // SYS_StrStore "Klopfe "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x10AB)).p(c.ds(g_verbNames + 0xBD)).w(0x14)); // SYS_StrStore "Schlage ein "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x10B8)).p(c.ds(g_verbNames + 0xD2)).w(0x14)); // SYS_StrStore "Schiebe "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x10C1)).p(c.ds(g_verbNames + 0xE7)).w(0x14)); // SYS_StrStore "Schließe "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x10CB)).p(c.ds(g_verbNames + 0xFC)).w(0x14)); // SYS_StrStore "Starte "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x10D3)).p(c.ds(g_verbNames + 0x111)).w(0x14)); // SYS_StrStore "Stecke "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x10DB)).p(c.ds(g_verbNames + 0x126)).w(0x14)); // SYS_StrStore "Steig ins "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x10E6)).p(c.ds(g_verbNames + 0x13B)).w(0x14)); // SYS_StrStore "Verschiebe "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x10F2)).p(c.ds(g_verbNames + 0x150)).w(0x14)); // SYS_StrStore "Wirf "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x10F8)).p(c.ds(g_verbNames + 0x165)).w(0x14)); // SYS_StrStore "Öffne "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x10FF)).p(c.ds(g_verbNames + 0x17A)).w(0x14)); // SYS_StrStore "Ziehe "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1106)).p(c.ds(g_verbNames + 0x18F)).w(0x14)); // SYS_StrStore "Fülle "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x109C)).p(c.ds(g_verbNames + 0x1A4)).w(0x14)); // SYS_StrStore "Grabe "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x110D)).p(c.ds(g_verbNames + 0x1B9)).w(0x14)); // SYS_StrStore "Haue "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1113)).p(c.ds(g_verbNames + 0x1CE)).w(0x14)); // SYS_StrStore "Ignoriere "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x111E)).p(c.ds(g_verbNames + 0x1E3)).w(0x14)); // SYS_StrStore "Iß "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1122)).p(c.ds(g_verbNames + 0x1F8)).w(0x14)); // SYS_StrStore "Leere "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1129)).p(c.ds(g_verbNames + 0x20D)).w(0x14)); // SYS_StrStore "Rieche "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1131)).p(c.ds(g_verbNames + 0x222)).w(0x14)); // SYS_StrStore "Schmiere "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x113B)).p(c.ds(g_verbNames + 0x237)).w(0x14)); // SYS_StrStore "Zerstöre "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1145)).p(c.ds(g_verbNames + 0x24C)).w(0x14)); // SYS_StrStore "Vernichte "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1150)).p(c.ds(g_verbNames + 0x261)).w(0x14)); // SYS_StrStore "Reiße "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x10A3)).p(c.ds(g_verbNames + 0x276)).w(0x14)); // SYS_StrStore "Klopfe "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1157)).p(c.ds(g_verbNames + 0x28B)).w(0x14)); // SYS_StrStore "Verhaue "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1160)).p(c.ds(g_verbNames + 0x2A0)).w(0x14)); // SYS_StrStore "Steig auf "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x116B)).p(c.ds(g_verbNames + 0x2B5)).w(0x14)); // SYS_StrStore "Tauche in "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1176)).p(c.ds(g_verbNames + 0x2CA)).w(0x14)); // SYS_StrStore "Zerlege "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x117F)).p(c.ds(g_itemNames)).w(0x14)); // SYS_StrStore " "
	c.s8(itemOff(item::NONE) + 0x15, 1);
	c.s8(itemOff(item::NONE) + item::VERBS, 0);
	c.s8(itemOff(item::NONE) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::NONE) + item::VERBS + 1, 0);
	c.s8(itemOff(item::NONE) + item::VERB_ARGS + 1, 0);
	c.s8(itemOff(item::NONE) + item::VERBS + 2, 0);
	c.s8(itemOff(item::NONE) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::NONE) + item::VERBS + 3, 0);
	c.s8(itemOff(item::NONE) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::NONE) + item::VERBS + 4, 0);
	c.s8(itemOff(item::NONE) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::NONE) + 0x20, 0);
	c.s8(itemOff(item::NONE) + 0x21, 0);
	c.s8(itemOff(item::NONE) + 0x22, 0);
	c.s8(itemOff(item::NONE) + 0x23, 0);
	c.s8(itemOff(item::NONE) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1181)).p(c.ds(itemOff(item::MASTERKEY))).w(0x14)); // SYS_StrStore "Masterkey"
	c.s8(itemOff(item::MASTERKEY) + 0x15, 1);
	c.s8(itemOff(item::MASTERKEY) + item::VERBS, 1);
	c.s8(itemOff(item::MASTERKEY) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::MASTERKEY) + item::VERBS + 1, 2);
	c.s8(itemOff(item::MASTERKEY) + item::VERB_ARGS + 1, 1);
	c.s8(itemOff(item::MASTERKEY) + item::VERBS + 2, 0);
	c.s8(itemOff(item::MASTERKEY) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::MASTERKEY) + item::VERBS + 3, 0);
	c.s8(itemOff(item::MASTERKEY) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::MASTERKEY) + item::VERBS + 4, 0);
	c.s8(itemOff(item::MASTERKEY) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::MASTERKEY) + 0x20, 0);
	c.s8(itemOff(item::MASTERKEY) + 0x21, 0);
	c.s8(itemOff(item::MASTERKEY) + 0x22, 0);
	c.s8(itemOff(item::MASTERKEY) + 0x23, 0);
	c.s8(itemOff(item::MASTERKEY) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x118B)).p(c.ds(itemOff(item::OXYGEN_CARTRIDGE))).w(0x14)); // SYS_StrStore "Sauerstoffpatrone"
	c.s8(itemOff(item::OXYGEN_CARTRIDGE) + 0x15, 1);
	c.s8(itemOff(item::OXYGEN_CARTRIDGE) + item::VERBS, 1);
	c.s8(itemOff(item::OXYGEN_CARTRIDGE) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::OXYGEN_CARTRIDGE) + item::VERBS + 1, 2);
	c.s8(itemOff(item::OXYGEN_CARTRIDGE) + item::VERB_ARGS + 1, 1);
	c.s8(itemOff(item::OXYGEN_CARTRIDGE) + item::VERBS + 2, 0);
	c.s8(itemOff(item::OXYGEN_CARTRIDGE) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::OXYGEN_CARTRIDGE) + item::VERBS + 3, 0);
	c.s8(itemOff(item::OXYGEN_CARTRIDGE) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::OXYGEN_CARTRIDGE) + item::VERBS + 4, 0);
	c.s8(itemOff(item::OXYGEN_CARTRIDGE) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::OXYGEN_CARTRIDGE) + 0x20, 0);
	c.s8(itemOff(item::OXYGEN_CARTRIDGE) + 0x21, 0);
	c.s8(itemOff(item::OXYGEN_CARTRIDGE) + 0x22, 0);
	c.s8(itemOff(item::OXYGEN_CARTRIDGE) + 0x23, 0);
	c.s8(itemOff(item::OXYGEN_CARTRIDGE) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x119D)).p(c.ds(itemOff(item::BREATHING_MASK))).w(0x14)); // SYS_StrStore "Atemmaske"
	c.s8(itemOff(item::BREATHING_MASK) + 0x15, 1);
	c.s8(itemOff(item::BREATHING_MASK) + item::VERBS, 1);
	c.s8(itemOff(item::BREATHING_MASK) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::BREATHING_MASK) + item::VERBS + 1, 5);
	c.s8(itemOff(item::BREATHING_MASK) + item::VERB_ARGS + 1, 0);
	c.s8(itemOff(item::BREATHING_MASK) + item::VERBS + 2, 0);
	c.s8(itemOff(item::BREATHING_MASK) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::BREATHING_MASK) + item::VERBS + 3, 0);
	c.s8(itemOff(item::BREATHING_MASK) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::BREATHING_MASK) + item::VERBS + 4, 0);
	c.s8(itemOff(item::BREATHING_MASK) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::BREATHING_MASK) + 0x20, 0);
	c.s8(itemOff(item::BREATHING_MASK) + 0x21, 0);
	c.s8(itemOff(item::BREATHING_MASK) + 0x22, 0);
	c.s8(itemOff(item::BREATHING_MASK) + 0x23, 0);
	c.s8(itemOff(item::BREATHING_MASK) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x11A7)).p(c.ds(itemOff(item::BOX))).w(0x14)); // SYS_StrStore "Kasten"
	c.s8(itemOff(item::BOX) + 0x15, 1);
	c.s8(itemOff(item::BOX) + item::VERBS, 1);
	c.s8(itemOff(item::BOX) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::BOX) + item::VERBS + 1, 2);
	c.s8(itemOff(item::BOX) + item::VERB_ARGS + 1, 0);
	c.s8(itemOff(item::BOX) + item::VERBS + 2, 0);
	c.s8(itemOff(item::BOX) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::BOX) + item::VERBS + 3, 0);
	c.s8(itemOff(item::BOX) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::BOX) + item::VERBS + 4, 0);
	c.s8(itemOff(item::BOX) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::BOX) + 0x20, 0);
	c.s8(itemOff(item::BOX) + 0x21, 0);
	c.s8(itemOff(item::BOX) + 0x22, 0);
	c.s8(itemOff(item::BOX) + 0x23, 0);
	c.s8(itemOff(item::BOX) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x11AE)).p(c.ds(itemOff(item::BATTERY))).w(0x14)); // SYS_StrStore "Batterie"
	c.s8(itemOff(item::BATTERY) + 0x15, 1);
	c.s8(itemOff(item::BATTERY) + item::VERBS, 1);
	c.s8(itemOff(item::BATTERY) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::BATTERY) + item::VERBS + 1, 17);
	c.s8(itemOff(item::BATTERY) + item::VERB_ARGS + 1, 1);
	c.s8(itemOff(item::BATTERY) + item::VERBS + 2, 2);
	c.s8(itemOff(item::BATTERY) + item::VERB_ARGS + 2, 1);
	c.s8(itemOff(item::BATTERY) + item::VERBS + 3, 0);
	c.s8(itemOff(item::BATTERY) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::BATTERY) + item::VERBS + 4, 0);
	c.s8(itemOff(item::BATTERY) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::BATTERY) + 0x20, 0);
	c.s8(itemOff(item::BATTERY) + 0x21, 0);
	c.s8(itemOff(item::BATTERY) + 0x22, 0);
	c.s8(itemOff(item::BATTERY) + 0x23, 0);
	c.s8(itemOff(item::BATTERY) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x11B7)).p(c.ds(itemOff(item::BLOCK))).w(0x14)); // SYS_StrStore "Klotz"
	c.s8(itemOff(item::BLOCK) + 0x15, 1);
	c.s8(itemOff(item::BLOCK) + item::VERBS, 1);
	c.s8(itemOff(item::BLOCK) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::BLOCK) + item::VERBS + 1, 0);
	c.s8(itemOff(item::BLOCK) + item::VERB_ARGS + 1, 0);
	c.s8(itemOff(item::BLOCK) + item::VERBS + 2, 0);
	c.s8(itemOff(item::BLOCK) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::BLOCK) + item::VERBS + 3, 0);
	c.s8(itemOff(item::BLOCK) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::BLOCK) + item::VERBS + 4, 0);
	c.s8(itemOff(item::BLOCK) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::BLOCK) + 0x20, 0);
	c.s8(itemOff(item::BLOCK) + 0x21, 0);
	c.s8(itemOff(item::BLOCK) + 0x22, 0);
	c.s8(itemOff(item::BLOCK) + 0x23, 0);
	c.s8(itemOff(item::BLOCK) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x11BD)).p(c.ds(itemOff(item::FLOWER))).w(0x14)); // SYS_StrStore "Blume"
	c.s8(itemOff(item::FLOWER) + 0x15, 1);
	c.s8(itemOff(item::FLOWER) + item::VERBS, 1);
	c.s8(itemOff(item::FLOWER) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::FLOWER) + item::VERBS + 1, 0);
	c.s8(itemOff(item::FLOWER) + item::VERB_ARGS + 1, 0);
	c.s8(itemOff(item::FLOWER) + item::VERBS + 2, 0);
	c.s8(itemOff(item::FLOWER) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::FLOWER) + item::VERBS + 3, 0);
	c.s8(itemOff(item::FLOWER) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::FLOWER) + item::VERBS + 4, 0);
	c.s8(itemOff(item::FLOWER) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::FLOWER) + 0x20, 0);
	c.s8(itemOff(item::FLOWER) + 0x21, 0);
	c.s8(itemOff(item::FLOWER) + 0x22, 0);
	c.s8(itemOff(item::FLOWER) + 0x23, 0);
	c.s8(itemOff(item::FLOWER) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x11C3)).p(c.ds(itemOff(item::PLANK))).w(0x14)); // SYS_StrStore "Latte"
	c.s8(itemOff(item::PLANK) + 0x15, 1);
	c.s8(itemOff(item::PLANK) + item::VERBS, 1);
	c.s8(itemOff(item::PLANK) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::PLANK) + item::VERBS + 1, 2);
	c.s8(itemOff(item::PLANK) + item::VERB_ARGS + 1, 2);
	c.s8(itemOff(item::PLANK) + item::VERBS + 2, 0);
	c.s8(itemOff(item::PLANK) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::PLANK) + item::VERBS + 3, 0);
	c.s8(itemOff(item::PLANK) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::PLANK) + item::VERBS + 4, 0);
	c.s8(itemOff(item::PLANK) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::PLANK) + 0x20, 0);
	c.s8(itemOff(item::PLANK) + 0x21, 0);
	c.s8(itemOff(item::PLANK) + 0x22, 0);
	c.s8(itemOff(item::PLANK) + 0x23, 0);
	c.s8(itemOff(item::PLANK) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x11C9)).p(c.ds(itemOff(item::TIN_BOWL_WITH_FOOD))).w(0x14)); // SYS_StrStore "Blechnapf"
	c.s8(itemOff(item::TIN_BOWL_WITH_FOOD) + 0x15, 1);
	c.s8(itemOff(item::TIN_BOWL_WITH_FOOD) + item::VERBS, 1);
	c.s8(itemOff(item::TIN_BOWL_WITH_FOOD) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::TIN_BOWL_WITH_FOOD) + item::VERBS + 1, 17);
	c.s8(itemOff(item::TIN_BOWL_WITH_FOOD) + item::VERB_ARGS + 1, 1);
	c.s8(itemOff(item::TIN_BOWL_WITH_FOOD) + item::VERBS + 2, 26);
	c.s8(itemOff(item::TIN_BOWL_WITH_FOOD) + item::VERB_ARGS + 2, 1);
	c.s8(itemOff(item::TIN_BOWL_WITH_FOOD) + item::VERBS + 3, 35);
	c.s8(itemOff(item::TIN_BOWL_WITH_FOOD) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::TIN_BOWL_WITH_FOOD) + item::VERBS + 4, 0);
	c.s8(itemOff(item::TIN_BOWL_WITH_FOOD) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::TIN_BOWL_WITH_FOOD) + 0x20, 0);
	c.s8(itemOff(item::TIN_BOWL_WITH_FOOD) + 0x21, 0);
	c.s8(itemOff(item::TIN_BOWL_WITH_FOOD) + 0x22, 0);
	c.s8(itemOff(item::TIN_BOWL_WITH_FOOD) + 0x23, 0);
	c.s8(itemOff(item::TIN_BOWL_WITH_FOOD) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x11D3)).p(c.ds(itemOff(item::MAIN_KEY))).w(0x14)); // SYS_StrStore "Hauptschlüssel"
	c.s8(itemOff(item::MAIN_KEY) + 0x15, 1);
	c.s8(itemOff(item::MAIN_KEY) + item::VERBS, 1);
	c.s8(itemOff(item::MAIN_KEY) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::MAIN_KEY) + item::VERBS + 1, 2);
	c.s8(itemOff(item::MAIN_KEY) + item::VERB_ARGS + 1, 1);
	c.s8(itemOff(item::MAIN_KEY) + item::VERBS + 2, 0);
	c.s8(itemOff(item::MAIN_KEY) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::MAIN_KEY) + item::VERBS + 3, 0);
	c.s8(itemOff(item::MAIN_KEY) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::MAIN_KEY) + item::VERBS + 4, 0);
	c.s8(itemOff(item::MAIN_KEY) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::MAIN_KEY) + 0x20, 0);
	c.s8(itemOff(item::MAIN_KEY) + 0x21, 0);
	c.s8(itemOff(item::MAIN_KEY) + 0x22, 0);
	c.s8(itemOff(item::MAIN_KEY) + 0x23, 0);
	c.s8(itemOff(item::MAIN_KEY) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x119D)).p(c.ds(itemOff(item::BREATHING_MASK_WORN))).w(0x14)); // SYS_StrStore "Atemmaske"
	c.s8(itemOff(item::BREATHING_MASK_WORN) + 0x15, 1);
	c.s8(itemOff(item::BREATHING_MASK_WORN) + item::VERBS, 1);
	c.s8(itemOff(item::BREATHING_MASK_WORN) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::BREATHING_MASK_WORN) + item::VERBS + 1, 5);
	c.s8(itemOff(item::BREATHING_MASK_WORN) + item::VERB_ARGS + 1, 0);
	c.s8(itemOff(item::BREATHING_MASK_WORN) + item::VERBS + 2, 0);
	c.s8(itemOff(item::BREATHING_MASK_WORN) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::BREATHING_MASK_WORN) + item::VERBS + 3, 0);
	c.s8(itemOff(item::BREATHING_MASK_WORN) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::BREATHING_MASK_WORN) + item::VERBS + 4, 0);
	c.s8(itemOff(item::BREATHING_MASK_WORN) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::BREATHING_MASK_WORN) + 0x20, 0);
	c.s8(itemOff(item::BREATHING_MASK_WORN) + 0x21, 0);
	c.s8(itemOff(item::BREATHING_MASK_WORN) + 0x22, 0);
	c.s8(itemOff(item::BREATHING_MASK_WORN) + 0x23, 0);
	c.s8(itemOff(item::BREATHING_MASK_WORN) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x11C9)).p(c.ds(itemOff(item::TIN_BOWL))).w(0x14)); // SYS_StrStore "Blechnapf"
	c.s8(itemOff(item::TIN_BOWL) + 0x15, 1);
	c.s8(itemOff(item::TIN_BOWL) + item::VERBS, 1);
	c.s8(itemOff(item::TIN_BOWL) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::TIN_BOWL) + item::VERBS + 1, 2);
	c.s8(itemOff(item::TIN_BOWL) + item::VERB_ARGS + 1, 2);
	c.s8(itemOff(item::TIN_BOWL) + item::VERBS + 2, 0);
	c.s8(itemOff(item::TIN_BOWL) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::TIN_BOWL) + item::VERBS + 3, 0);
	c.s8(itemOff(item::TIN_BOWL) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::TIN_BOWL) + item::VERBS + 4, 0);
	c.s8(itemOff(item::TIN_BOWL) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::TIN_BOWL) + 0x20, 0);
	c.s8(itemOff(item::TIN_BOWL) + 0x21, 0);
	c.s8(itemOff(item::TIN_BOWL) + 0x22, 0);
	c.s8(itemOff(item::TIN_BOWL) + 0x23, 0);
	c.s8(itemOff(item::TIN_BOWL) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x11E2)).p(c.ds(itemOff(item::PORRIDGE))).w(0x14)); // SYS_StrStore "Brei"
	c.s8(itemOff(item::PORRIDGE) + 0x15, 1);
	c.s8(itemOff(item::PORRIDGE) + item::VERBS, 1);
	c.s8(itemOff(item::PORRIDGE) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::PORRIDGE) + item::VERBS + 1, 2);
	c.s8(itemOff(item::PORRIDGE) + item::VERB_ARGS + 1, 1);
	c.s8(itemOff(item::PORRIDGE) + item::VERBS + 2, 0);
	c.s8(itemOff(item::PORRIDGE) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::PORRIDGE) + item::VERBS + 3, 0);
	c.s8(itemOff(item::PORRIDGE) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::PORRIDGE) + item::VERBS + 4, 0);
	c.s8(itemOff(item::PORRIDGE) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::PORRIDGE) + 0x20, 0);
	c.s8(itemOff(item::PORRIDGE) + 0x21, 0);
	c.s8(itemOff(item::PORRIDGE) + 0x22, 0);
	c.s8(itemOff(item::PORRIDGE) + 0x23, 0);
	c.s8(itemOff(item::PORRIDGE) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x11E7)).p(c.ds(itemOff(item::SPOON))).w(0x14)); // SYS_StrStore "Löffel"
	c.s8(itemOff(item::SPOON) + 0x15, 1);
	c.s8(itemOff(item::SPOON) + item::VERBS, 1);
	c.s8(itemOff(item::SPOON) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::SPOON) + item::VERBS + 1, 2);
	c.s8(itemOff(item::SPOON) + item::VERB_ARGS + 1, 4);
	c.s8(itemOff(item::SPOON) + item::VERBS + 2, 21);
	c.s8(itemOff(item::SPOON) + item::VERB_ARGS + 2, 1);
	c.s8(itemOff(item::SPOON) + item::VERBS + 3, 0);
	c.s8(itemOff(item::SPOON) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::SPOON) + item::VERBS + 4, 0);
	c.s8(itemOff(item::SPOON) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::SPOON) + 0x20, 0);
	c.s8(itemOff(item::SPOON) + 0x21, 0);
	c.s8(itemOff(item::SPOON) + 0x22, 0);
	c.s8(itemOff(item::SPOON) + 0x23, 0);
	c.s8(itemOff(item::SPOON) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x11EE)).p(c.ds(itemOff(item::BOOK))).w(0x14)); // SYS_StrStore "Buch"
	c.s8(itemOff(item::BOOK) + 0x15, 1);
	c.s8(itemOff(item::BOOK) + item::VERBS, 1);
	c.s8(itemOff(item::BOOK) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::BOOK) + item::VERBS + 1, 0);
	c.s8(itemOff(item::BOOK) + item::VERB_ARGS + 1, 0);
	c.s8(itemOff(item::BOOK) + item::VERBS + 2, 0);
	c.s8(itemOff(item::BOOK) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::BOOK) + item::VERBS + 3, 0);
	c.s8(itemOff(item::BOOK) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::BOOK) + item::VERBS + 4, 0);
	c.s8(itemOff(item::BOOK) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::BOOK) + 0x20, 0);
	c.s8(itemOff(item::BOOK) + 0x21, 0);
	c.s8(itemOff(item::BOOK) + 0x22, 0);
	c.s8(itemOff(item::BOOK) + 0x23, 0);
	c.s8(itemOff(item::BOOK) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x11F3)).p(c.ds(itemOff(item::PORRIDGE_PLANK))).w(0x14)); // SYS_StrStore "Breilatte"
	c.s8(itemOff(item::PORRIDGE_PLANK) + 0x15, 1);
	c.s8(itemOff(item::PORRIDGE_PLANK) + item::VERBS, 1);
	c.s8(itemOff(item::PORRIDGE_PLANK) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::PORRIDGE_PLANK) + item::VERBS + 1, 2);
	c.s8(itemOff(item::PORRIDGE_PLANK) + item::VERB_ARGS + 1, 2);
	c.s8(itemOff(item::PORRIDGE_PLANK) + item::VERBS + 2, 0);
	c.s8(itemOff(item::PORRIDGE_PLANK) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::PORRIDGE_PLANK) + item::VERBS + 3, 0);
	c.s8(itemOff(item::PORRIDGE_PLANK) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::PORRIDGE_PLANK) + item::VERBS + 4, 0);
	c.s8(itemOff(item::PORRIDGE_PLANK) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::PORRIDGE_PLANK) + 0x20, 0);
	c.s8(itemOff(item::PORRIDGE_PLANK) + 0x21, 0);
	c.s8(itemOff(item::PORRIDGE_PLANK) + 0x22, 0);
	c.s8(itemOff(item::PORRIDGE_PLANK) + 0x23, 0);
	c.s8(itemOff(item::PORRIDGE_PLANK) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x11FD)).p(c.ds(itemOff(item::PASS))).w(0x14)); // SYS_StrStore "Passierschein"
	c.s8(itemOff(item::PASS) + 0x15, 1);
	c.s8(itemOff(item::PASS) + item::VERBS, 1);
	c.s8(itemOff(item::PASS) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::PASS) + item::VERBS + 1, 2);
	c.s8(itemOff(item::PASS) + item::VERB_ARGS + 1, 2);
	c.s8(itemOff(item::PASS) + item::VERBS + 2, 0);
	c.s8(itemOff(item::PASS) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::PASS) + item::VERBS + 3, 0);
	c.s8(itemOff(item::PASS) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::PASS) + item::VERBS + 4, 0);
	c.s8(itemOff(item::PASS) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::PASS) + 0x20, 0);
	c.s8(itemOff(item::PASS) + 0x21, 0);
	c.s8(itemOff(item::PASS) + 0x22, 0);
	c.s8(itemOff(item::PASS) + 0x23, 0);
	c.s8(itemOff(item::PASS) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x120B)).p(c.ds(itemOff(item::POLICE_BADGE))).w(0x14)); // SYS_StrStore "Polizeiabzeichen"
	c.s8(itemOff(item::POLICE_BADGE) + 0x15, 1);
	c.s8(itemOff(item::POLICE_BADGE) + item::VERBS, 1);
	c.s8(itemOff(item::POLICE_BADGE) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::POLICE_BADGE) + item::VERBS + 1, 0);
	c.s8(itemOff(item::POLICE_BADGE) + item::VERB_ARGS + 1, 0);
	c.s8(itemOff(item::POLICE_BADGE) + item::VERBS + 2, 0);
	c.s8(itemOff(item::POLICE_BADGE) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::POLICE_BADGE) + item::VERBS + 3, 0);
	c.s8(itemOff(item::POLICE_BADGE) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::POLICE_BADGE) + item::VERBS + 4, 0);
	c.s8(itemOff(item::POLICE_BADGE) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::POLICE_BADGE) + 0x20, 0);
	c.s8(itemOff(item::POLICE_BADGE) + 0x21, 0);
	c.s8(itemOff(item::POLICE_BADGE) + 0x22, 0);
	c.s8(itemOff(item::POLICE_BADGE) + 0x23, 0);
	c.s8(itemOff(item::POLICE_BADGE) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x121C)).p(c.ds(itemOff(item::GOLAA_NUT))).w(0x14)); // SYS_StrStore "Golaanuß"
	c.s8(itemOff(item::GOLAA_NUT) + 0x15, 1);
	c.s8(itemOff(item::GOLAA_NUT) + item::VERBS, 1);
	c.s8(itemOff(item::GOLAA_NUT) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::GOLAA_NUT) + item::VERBS + 1, 2);
	c.s8(itemOff(item::GOLAA_NUT) + item::VERB_ARGS + 1, 2);
	c.s8(itemOff(item::GOLAA_NUT) + item::VERBS + 2, 0);
	c.s8(itemOff(item::GOLAA_NUT) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::GOLAA_NUT) + item::VERBS + 3, 0);
	c.s8(itemOff(item::GOLAA_NUT) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::GOLAA_NUT) + item::VERBS + 4, 0);
	c.s8(itemOff(item::GOLAA_NUT) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::GOLAA_NUT) + 0x20, 0);
	c.s8(itemOff(item::GOLAA_NUT) + 0x21, 0);
	c.s8(itemOff(item::GOLAA_NUT) + 0x22, 0);
	c.s8(itemOff(item::GOLAA_NUT) + 0x23, 0);
	c.s8(itemOff(item::GOLAA_NUT) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1225)).p(c.ds(itemOff(item::GOLAA_NUTS))).w(0x14)); // SYS_StrStore "Golaanüsse"
	c.s8(itemOff(item::GOLAA_NUTS) + 0x15, 1);
	c.s8(itemOff(item::GOLAA_NUTS) + item::VERBS, 1);
	c.s8(itemOff(item::GOLAA_NUTS) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::GOLAA_NUTS) + item::VERBS + 1, 2);
	c.s8(itemOff(item::GOLAA_NUTS) + item::VERB_ARGS + 1, 0);
	c.s8(itemOff(item::GOLAA_NUTS) + item::VERBS + 2, 0);
	c.s8(itemOff(item::GOLAA_NUTS) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::GOLAA_NUTS) + item::VERBS + 3, 0);
	c.s8(itemOff(item::GOLAA_NUTS) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::GOLAA_NUTS) + item::VERBS + 4, 0);
	c.s8(itemOff(item::GOLAA_NUTS) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::GOLAA_NUTS) + 0x20, 0);
	c.s8(itemOff(item::GOLAA_NUTS) + 0x21, 0);
	c.s8(itemOff(item::GOLAA_NUTS) + 0x22, 0);
	c.s8(itemOff(item::GOLAA_NUTS) + 0x23, 0);
	c.s8(itemOff(item::GOLAA_NUTS) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1230)).p(c.ds(itemOff(item::GLOVE))).w(0x14)); // SYS_StrStore "Handschuh"
	c.s8(itemOff(item::GLOVE) + 0x15, 1);
	c.s8(itemOff(item::GLOVE) + item::VERBS, 1);
	c.s8(itemOff(item::GLOVE) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::GLOVE) + item::VERBS + 1, 2);
	c.s8(itemOff(item::GLOVE) + item::VERB_ARGS + 1, 2);
	c.s8(itemOff(item::GLOVE) + item::VERBS + 2, 0);
	c.s8(itemOff(item::GLOVE) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::GLOVE) + item::VERBS + 3, 0);
	c.s8(itemOff(item::GLOVE) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::GLOVE) + item::VERBS + 4, 0);
	c.s8(itemOff(item::GLOVE) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::GLOVE) + 0x20, 0);
	c.s8(itemOff(item::GLOVE) + 0x21, 0);
	c.s8(itemOff(item::GLOVE) + 0x22, 0);
	c.s8(itemOff(item::GLOVE) + 0x23, 0);
	c.s8(itemOff(item::GLOVE) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x123A)).p(c.ds(itemOff(item::KNIFE))).w(0x14)); // SYS_StrStore "Messer"
	c.s8(itemOff(item::KNIFE) + 0x15, 1);
	c.s8(itemOff(item::KNIFE) + item::VERBS, 1);
	c.s8(itemOff(item::KNIFE) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::KNIFE) + item::VERBS + 1, 2);
	c.s8(itemOff(item::KNIFE) + item::VERB_ARGS + 1, 2);
	c.s8(itemOff(item::KNIFE) + item::VERBS + 2, 0);
	c.s8(itemOff(item::KNIFE) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::KNIFE) + item::VERBS + 3, 0);
	c.s8(itemOff(item::KNIFE) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::KNIFE) + item::VERBS + 4, 0);
	c.s8(itemOff(item::KNIFE) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::KNIFE) + 0x20, 0);
	c.s8(itemOff(item::KNIFE) + 0x21, 0);
	c.s8(itemOff(item::KNIFE) + 0x22, 0);
	c.s8(itemOff(item::KNIFE) + 0x23, 0);
	c.s8(itemOff(item::KNIFE) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1241)).p(c.ds(itemOff(item::THORN))).w(0x14)); // SYS_StrStore "Dorn"
	c.s8(itemOff(item::THORN) + 0x15, 1);
	c.s8(itemOff(item::THORN) + item::VERBS, 1);
	c.s8(itemOff(item::THORN) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::THORN) + item::VERBS + 1, 2);
	c.s8(itemOff(item::THORN) + item::VERB_ARGS + 1, 2);
	c.s8(itemOff(item::THORN) + item::VERBS + 2, 0);
	c.s8(itemOff(item::THORN) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::THORN) + item::VERBS + 3, 0);
	c.s8(itemOff(item::THORN) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::THORN) + item::VERBS + 4, 0);
	c.s8(itemOff(item::THORN) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::THORN) + 0x20, 0);
	c.s8(itemOff(item::THORN) + 0x21, 0);
	c.s8(itemOff(item::THORN) + 0x22, 0);
	c.s8(itemOff(item::THORN) + 0x23, 0);
	c.s8(itemOff(item::THORN) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1246)).p(c.ds(itemOff(item::DRAGON_FIRE))).w(0x14)); // SYS_StrStore "Drachenfeuer"
	c.s8(itemOff(item::DRAGON_FIRE) + 0x15, 1);
	c.s8(itemOff(item::DRAGON_FIRE) + item::VERBS, 1);
	c.s8(itemOff(item::DRAGON_FIRE) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::DRAGON_FIRE) + item::VERBS + 1, 2);
	c.s8(itemOff(item::DRAGON_FIRE) + item::VERB_ARGS + 1, 0);
	c.s8(itemOff(item::DRAGON_FIRE) + item::VERBS + 2, 17);
	c.s8(itemOff(item::DRAGON_FIRE) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::DRAGON_FIRE) + item::VERBS + 3, 0);
	c.s8(itemOff(item::DRAGON_FIRE) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::DRAGON_FIRE) + item::VERBS + 4, 0);
	c.s8(itemOff(item::DRAGON_FIRE) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::DRAGON_FIRE) + 0x20, 0);
	c.s8(itemOff(item::DRAGON_FIRE) + 0x21, 0);
	c.s8(itemOff(item::DRAGON_FIRE) + 0x22, 0);
	c.s8(itemOff(item::DRAGON_FIRE) + 0x23, 0);
	c.s8(itemOff(item::DRAGON_FIRE) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1253)).p(c.ds(itemOff(item::STINK_MUSHROOM))).w(0x14)); // SYS_StrStore "Stinkpilz"
	c.s8(itemOff(item::STINK_MUSHROOM) + 0x15, 1);
	c.s8(itemOff(item::STINK_MUSHROOM) + item::VERBS, 1);
	c.s8(itemOff(item::STINK_MUSHROOM) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::STINK_MUSHROOM) + item::VERBS + 1, 17);
	c.s8(itemOff(item::STINK_MUSHROOM) + item::VERB_ARGS + 1, 1);
	c.s8(itemOff(item::STINK_MUSHROOM) + item::VERBS + 2, 0);
	c.s8(itemOff(item::STINK_MUSHROOM) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::STINK_MUSHROOM) + item::VERBS + 3, 0);
	c.s8(itemOff(item::STINK_MUSHROOM) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::STINK_MUSHROOM) + item::VERBS + 4, 0);
	c.s8(itemOff(item::STINK_MUSHROOM) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::STINK_MUSHROOM) + 0x20, 0);
	c.s8(itemOff(item::STINK_MUSHROOM) + 0x21, 0);
	c.s8(itemOff(item::STINK_MUSHROOM) + 0x22, 0);
	c.s8(itemOff(item::STINK_MUSHROOM) + 0x23, 0);
	c.s8(itemOff(item::STINK_MUSHROOM) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x121C)).p(c.ds(itemOff(item::GOLAA_NUT_2))).w(0x14)); // SYS_StrStore "Golaanuß"
	c.s8(itemOff(item::GOLAA_NUT_2) + 0x15, 1);
	c.s8(itemOff(item::GOLAA_NUT_2) + item::VERBS, 1);
	c.s8(itemOff(item::GOLAA_NUT_2) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::GOLAA_NUT_2) + item::VERBS + 1, 2);
	c.s8(itemOff(item::GOLAA_NUT_2) + item::VERB_ARGS + 1, 2);
	c.s8(itemOff(item::GOLAA_NUT_2) + item::VERBS + 2, 0);
	c.s8(itemOff(item::GOLAA_NUT_2) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::GOLAA_NUT_2) + item::VERBS + 3, 0);
	c.s8(itemOff(item::GOLAA_NUT_2) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::GOLAA_NUT_2) + item::VERBS + 4, 0);
	c.s8(itemOff(item::GOLAA_NUT_2) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::GOLAA_NUT_2) + 0x20, 0);
	c.s8(itemOff(item::GOLAA_NUT_2) + 0x21, 0);
	c.s8(itemOff(item::GOLAA_NUT_2) + 0x22, 0);
	c.s8(itemOff(item::GOLAA_NUT_2) + 0x23, 0);
	c.s8(itemOff(item::GOLAA_NUT_2) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x125D)).p(c.ds(itemOff(item::EQUIPMENT))).w(0x14)); // SYS_StrStore "Ausrüstung"
	c.s8(itemOff(item::EQUIPMENT) + 0x15, 1);
	c.s8(itemOff(item::EQUIPMENT) + item::VERBS, 1);
	c.s8(itemOff(item::EQUIPMENT) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::EQUIPMENT) + item::VERBS + 1, 2);
	c.s8(itemOff(item::EQUIPMENT) + item::VERB_ARGS + 1, 2);
	c.s8(itemOff(item::EQUIPMENT) + item::VERBS + 2, 0);
	c.s8(itemOff(item::EQUIPMENT) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::EQUIPMENT) + item::VERBS + 3, 0);
	c.s8(itemOff(item::EQUIPMENT) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::EQUIPMENT) + item::VERBS + 4, 0);
	c.s8(itemOff(item::EQUIPMENT) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::EQUIPMENT) + 0x20, 0);
	c.s8(itemOff(item::EQUIPMENT) + 0x21, 0);
	c.s8(itemOff(item::EQUIPMENT) + 0x22, 0);
	c.s8(itemOff(item::EQUIPMENT) + 0x23, 0);
	c.s8(itemOff(item::EQUIPMENT) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1268)).p(c.ds(itemOff(item::PURSE))).w(0x14)); // SYS_StrStore "Geldbörse"
	c.s8(itemOff(item::PURSE) + 0x15, 1);
	c.s8(itemOff(item::PURSE) + item::VERBS, 1);
	c.s8(itemOff(item::PURSE) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::PURSE) + item::VERBS + 1, 0);
	c.s8(itemOff(item::PURSE) + item::VERB_ARGS + 1, 0);
	c.s8(itemOff(item::PURSE) + item::VERBS + 2, 0);
	c.s8(itemOff(item::PURSE) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::PURSE) + item::VERBS + 3, 0);
	c.s8(itemOff(item::PURSE) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::PURSE) + item::VERBS + 4, 0);
	c.s8(itemOff(item::PURSE) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::PURSE) + 0x20, 0);
	c.s8(itemOff(item::PURSE) + 0x21, 0);
	c.s8(itemOff(item::PURSE) + 0x22, 0);
	c.s8(itemOff(item::PURSE) + 0x23, 0);
	c.s8(itemOff(item::PURSE) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1272)).p(c.ds(itemOff(item::MONEY))).w(0x14)); // SYS_StrStore "Geld"
	c.s8(itemOff(item::MONEY) + 0x15, 1);
	c.s8(itemOff(item::MONEY) + item::VERBS, 0);
	c.s8(itemOff(item::MONEY) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::MONEY) + item::VERBS + 1, 0);
	c.s8(itemOff(item::MONEY) + item::VERB_ARGS + 1, 0);
	c.s8(itemOff(item::MONEY) + item::VERBS + 2, 0);
	c.s8(itemOff(item::MONEY) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::MONEY) + item::VERBS + 3, 0);
	c.s8(itemOff(item::MONEY) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::MONEY) + item::VERBS + 4, 0);
	c.s8(itemOff(item::MONEY) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::MONEY) + 0x20, 0);
	c.s8(itemOff(item::MONEY) + 0x21, 0);
	c.s8(itemOff(item::MONEY) + 0x22, 0);
	c.s8(itemOff(item::MONEY) + 0x23, 0);
	c.s8(itemOff(item::MONEY) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1277)).p(c.ds(itemOff(item::ADMISSION_TICKET))).w(0x14)); // SYS_StrStore "Eintrittskarte"
	c.s8(itemOff(item::ADMISSION_TICKET) + 0x15, 1);
	c.s8(itemOff(item::ADMISSION_TICKET) + item::VERBS, 1);
	c.s8(itemOff(item::ADMISSION_TICKET) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::ADMISSION_TICKET) + item::VERBS + 1, 0);
	c.s8(itemOff(item::ADMISSION_TICKET) + item::VERB_ARGS + 1, 0);
	c.s8(itemOff(item::ADMISSION_TICKET) + item::VERBS + 2, 0);
	c.s8(itemOff(item::ADMISSION_TICKET) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::ADMISSION_TICKET) + item::VERBS + 3, 0);
	c.s8(itemOff(item::ADMISSION_TICKET) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::ADMISSION_TICKET) + item::VERBS + 4, 0);
	c.s8(itemOff(item::ADMISSION_TICKET) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::ADMISSION_TICKET) + 0x20, 0);
	c.s8(itemOff(item::ADMISSION_TICKET) + 0x21, 0);
	c.s8(itemOff(item::ADMISSION_TICKET) + 0x22, 0);
	c.s8(itemOff(item::ADMISSION_TICKET) + 0x23, 0);
	c.s8(itemOff(item::ADMISSION_TICKET) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1286)).p(c.ds(itemOff(item::CREAM_PIE))).w(0x14)); // SYS_StrStore "Torte"
	c.s8(itemOff(item::CREAM_PIE) + 0x15, 1);
	c.s8(itemOff(item::CREAM_PIE) + item::VERBS, 1);
	c.s8(itemOff(item::CREAM_PIE) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::CREAM_PIE) + item::VERBS + 1, 0);
	c.s8(itemOff(item::CREAM_PIE) + item::VERB_ARGS + 1, 0);
	c.s8(itemOff(item::CREAM_PIE) + item::VERBS + 2, 0);
	c.s8(itemOff(item::CREAM_PIE) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::CREAM_PIE) + item::VERBS + 3, 0);
	c.s8(itemOff(item::CREAM_PIE) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::CREAM_PIE) + item::VERBS + 4, 0);
	c.s8(itemOff(item::CREAM_PIE) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::CREAM_PIE) + 0x20, 0);
	c.s8(itemOff(item::CREAM_PIE) + 0x21, 0);
	c.s8(itemOff(item::CREAM_PIE) + 0x22, 0);
	c.s8(itemOff(item::CREAM_PIE) + 0x23, 0);
	c.s8(itemOff(item::CREAM_PIE) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1286)).p(c.ds(itemOff(item::CREAM_PIE_2))).w(0x14)); // SYS_StrStore "Torte"
	c.s8(itemOff(item::CREAM_PIE_2) + 0x15, 1);
	c.s8(itemOff(item::CREAM_PIE_2) + item::VERBS, 1);
	c.s8(itemOff(item::CREAM_PIE_2) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::CREAM_PIE_2) + item::VERBS + 1, 0);
	c.s8(itemOff(item::CREAM_PIE_2) + item::VERB_ARGS + 1, 0);
	c.s8(itemOff(item::CREAM_PIE_2) + item::VERBS + 2, 0);
	c.s8(itemOff(item::CREAM_PIE_2) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::CREAM_PIE_2) + item::VERBS + 3, 0);
	c.s8(itemOff(item::CREAM_PIE_2) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::CREAM_PIE_2) + item::VERBS + 4, 0);
	c.s8(itemOff(item::CREAM_PIE_2) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::CREAM_PIE_2) + 0x20, 0);
	c.s8(itemOff(item::CREAM_PIE_2) + 0x21, 0);
	c.s8(itemOff(item::CREAM_PIE_2) + 0x22, 0);
	c.s8(itemOff(item::CREAM_PIE_2) + 0x23, 0);
	c.s8(itemOff(item::CREAM_PIE_2) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x128C)).p(c.ds(itemOff(item::BEER_CAN))).w(0x14)); // SYS_StrStore "Bierdose"
	c.s8(itemOff(item::BEER_CAN) + 0x15, 1);
	c.s8(itemOff(item::BEER_CAN) + item::VERBS, 1);
	c.s8(itemOff(item::BEER_CAN) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::BEER_CAN) + item::VERBS + 1, 0);
	c.s8(itemOff(item::BEER_CAN) + item::VERB_ARGS + 1, 0);
	c.s8(itemOff(item::BEER_CAN) + item::VERBS + 2, 0);
	c.s8(itemOff(item::BEER_CAN) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::BEER_CAN) + item::VERBS + 3, 0);
	c.s8(itemOff(item::BEER_CAN) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::BEER_CAN) + item::VERBS + 4, 0);
	c.s8(itemOff(item::BEER_CAN) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::BEER_CAN) + 0x20, 0);
	c.s8(itemOff(item::BEER_CAN) + 0x21, 0);
	c.s8(itemOff(item::BEER_CAN) + 0x22, 0);
	c.s8(itemOff(item::BEER_CAN) + 0x23, 0);
	c.s8(itemOff(item::BEER_CAN) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1295)).p(c.ds(itemOff(item::PACKAGE))).w(0x14)); // SYS_StrStore "Päckchen"
	c.s8(itemOff(item::PACKAGE) + 0x15, 1);
	c.s8(itemOff(item::PACKAGE) + item::VERBS, 1);
	c.s8(itemOff(item::PACKAGE) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::PACKAGE) + item::VERBS + 1, 0);
	c.s8(itemOff(item::PACKAGE) + item::VERB_ARGS + 1, 0);
	c.s8(itemOff(item::PACKAGE) + item::VERBS + 2, 0);
	c.s8(itemOff(item::PACKAGE) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::PACKAGE) + item::VERBS + 3, 0);
	c.s8(itemOff(item::PACKAGE) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::PACKAGE) + item::VERBS + 4, 0);
	c.s8(itemOff(item::PACKAGE) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::PACKAGE) + 0x20, 0);
	c.s8(itemOff(item::PACKAGE) + 0x21, 0);
	c.s8(itemOff(item::PACKAGE) + 0x22, 0);
	c.s8(itemOff(item::PACKAGE) + 0x23, 0);
	c.s8(itemOff(item::PACKAGE) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x129E)).p(c.ds(itemOff(item::MAP_NE))).w(0x14)); // SYS_StrStore "Karte NO"
	c.s8(itemOff(item::MAP_NE) + 0x15, 1);
	c.s8(itemOff(item::MAP_NE) + item::VERBS, 1);
	c.s8(itemOff(item::MAP_NE) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::MAP_NE) + item::VERBS + 1, 0);
	c.s8(itemOff(item::MAP_NE) + item::VERB_ARGS + 1, 0);
	c.s8(itemOff(item::MAP_NE) + item::VERBS + 2, 0);
	c.s8(itemOff(item::MAP_NE) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::MAP_NE) + item::VERBS + 3, 0);
	c.s8(itemOff(item::MAP_NE) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::MAP_NE) + item::VERBS + 4, 0);
	c.s8(itemOff(item::MAP_NE) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::MAP_NE) + 0x20, 0);
	c.s8(itemOff(item::MAP_NE) + 0x21, 0);
	c.s8(itemOff(item::MAP_NE) + 0x22, 0);
	c.s8(itemOff(item::MAP_NE) + 0x23, 0);
	c.s8(itemOff(item::MAP_NE) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x12A7)).p(c.ds(itemOff(item::MAP_NW))).w(0x14)); // SYS_StrStore "Karte NW"
	c.s8(itemOff(item::MAP_NW) + 0x15, 1);
	c.s8(itemOff(item::MAP_NW) + item::VERBS, 1);
	c.s8(itemOff(item::MAP_NW) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::MAP_NW) + item::VERBS + 1, 0);
	c.s8(itemOff(item::MAP_NW) + item::VERB_ARGS + 1, 0);
	c.s8(itemOff(item::MAP_NW) + item::VERBS + 2, 0);
	c.s8(itemOff(item::MAP_NW) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::MAP_NW) + item::VERBS + 3, 0);
	c.s8(itemOff(item::MAP_NW) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::MAP_NW) + item::VERBS + 4, 0);
	c.s8(itemOff(item::MAP_NW) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::MAP_NW) + 0x20, 0);
	c.s8(itemOff(item::MAP_NW) + 0x21, 0);
	c.s8(itemOff(item::MAP_NW) + 0x22, 0);
	c.s8(itemOff(item::MAP_NW) + 0x23, 0);
	c.s8(itemOff(item::MAP_NW) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x12B0)).p(c.ds(itemOff(item::MAP_SE))).w(0x14)); // SYS_StrStore "Karte SO"
	c.s8(itemOff(item::MAP_SE) + 0x15, 1);
	c.s8(itemOff(item::MAP_SE) + item::VERBS, 1);
	c.s8(itemOff(item::MAP_SE) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::MAP_SE) + item::VERBS + 1, 0);
	c.s8(itemOff(item::MAP_SE) + item::VERB_ARGS + 1, 0);
	c.s8(itemOff(item::MAP_SE) + item::VERBS + 2, 0);
	c.s8(itemOff(item::MAP_SE) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::MAP_SE) + item::VERBS + 3, 0);
	c.s8(itemOff(item::MAP_SE) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::MAP_SE) + item::VERBS + 4, 0);
	c.s8(itemOff(item::MAP_SE) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::MAP_SE) + 0x20, 0);
	c.s8(itemOff(item::MAP_SE) + 0x21, 0);
	c.s8(itemOff(item::MAP_SE) + 0x22, 0);
	c.s8(itemOff(item::MAP_SE) + 0x23, 0);
	c.s8(itemOff(item::MAP_SE) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x12B9)).p(c.ds(itemOff(item::MAP_SW))).w(0x14)); // SYS_StrStore "Karte SW"
	c.s8(itemOff(item::MAP_SW) + 0x15, 1);
	c.s8(itemOff(item::MAP_SW) + item::VERBS, 1);
	c.s8(itemOff(item::MAP_SW) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::MAP_SW) + item::VERBS + 1, 0);
	c.s8(itemOff(item::MAP_SW) + item::VERB_ARGS + 1, 0);
	c.s8(itemOff(item::MAP_SW) + item::VERBS + 2, 0);
	c.s8(itemOff(item::MAP_SW) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::MAP_SW) + item::VERBS + 3, 0);
	c.s8(itemOff(item::MAP_SW) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::MAP_SW) + item::VERBS + 4, 0);
	c.s8(itemOff(item::MAP_SW) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::MAP_SW) + 0x20, 0);
	c.s8(itemOff(item::MAP_SW) + 0x21, 0);
	c.s8(itemOff(item::MAP_SW) + 0x22, 0);
	c.s8(itemOff(item::MAP_SW) + 0x23, 0);
	c.s8(itemOff(item::MAP_SW) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x12C2)).p(c.ds(itemOff(item::BOWL))).w(0x14)); // SYS_StrStore "Schale"
	c.s8(itemOff(item::BOWL) + 0x15, 1);
	c.s8(itemOff(item::BOWL) + item::VERBS, 1);
	c.s8(itemOff(item::BOWL) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::BOWL) + item::VERBS + 1, 0);
	c.s8(itemOff(item::BOWL) + item::VERB_ARGS + 1, 0);
	c.s8(itemOff(item::BOWL) + item::VERBS + 2, 0);
	c.s8(itemOff(item::BOWL) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::BOWL) + item::VERBS + 3, 0);
	c.s8(itemOff(item::BOWL) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::BOWL) + item::VERBS + 4, 0);
	c.s8(itemOff(item::BOWL) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::BOWL) + 0x20, 0);
	c.s8(itemOff(item::BOWL) + 0x21, 0);
	c.s8(itemOff(item::BOWL) + 0x22, 0);
	c.s8(itemOff(item::BOWL) + 0x23, 0);
	c.s8(itemOff(item::BOWL) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x12C9)).p(c.ds(itemOff(item::KEY))).w(0x14)); // SYS_StrStore "Schlüssel"
	c.s8(itemOff(item::KEY) + 0x15, 1);
	c.s8(itemOff(item::KEY) + item::VERBS, 1);
	c.s8(itemOff(item::KEY) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::KEY) + item::VERBS + 1, 2);
	c.s8(itemOff(item::KEY) + item::VERB_ARGS + 1, 0);
	c.s8(itemOff(item::KEY) + item::VERBS + 2, 0);
	c.s8(itemOff(item::KEY) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::KEY) + item::VERBS + 3, 0);
	c.s8(itemOff(item::KEY) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::KEY) + item::VERBS + 4, 0);
	c.s8(itemOff(item::KEY) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::KEY) + 0x20, 0);
	c.s8(itemOff(item::KEY) + 0x21, 0);
	c.s8(itemOff(item::KEY) + 0x22, 0);
	c.s8(itemOff(item::KEY) + 0x23, 0);
	c.s8(itemOff(item::KEY) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x12D3)).p(c.ds(itemOff(item::STONE_OF_LAKKASOOR))).w(0x14)); // SYS_StrStore "Stein von Lakkasoor"
	c.s8(itemOff(item::STONE_OF_LAKKASOOR) + 0x15, 1);
	c.s8(itemOff(item::STONE_OF_LAKKASOOR) + item::VERBS, 1);
	c.s8(itemOff(item::STONE_OF_LAKKASOOR) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::STONE_OF_LAKKASOOR) + item::VERBS + 1, 14);
	c.s8(itemOff(item::STONE_OF_LAKKASOOR) + item::VERB_ARGS + 1, 1);
	c.s8(itemOff(item::STONE_OF_LAKKASOOR) + item::VERBS + 2, 0);
	c.s8(itemOff(item::STONE_OF_LAKKASOOR) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::STONE_OF_LAKKASOOR) + item::VERBS + 3, 0);
	c.s8(itemOff(item::STONE_OF_LAKKASOOR) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::STONE_OF_LAKKASOOR) + item::VERBS + 4, 0);
	c.s8(itemOff(item::STONE_OF_LAKKASOOR) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::STONE_OF_LAKKASOOR) + 0x20, 0);
	c.s8(itemOff(item::STONE_OF_LAKKASOOR) + 0x21, 0);
	c.s8(itemOff(item::STONE_OF_LAKKASOOR) + 0x22, 0);
	c.s8(itemOff(item::STONE_OF_LAKKASOOR) + 0x23, 0);
	c.s8(itemOff(item::STONE_OF_LAKKASOOR) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x12E7)).p(c.ds(itemOff(item::CRATE))).w(0x14)); // SYS_StrStore "Kiste"
	c.s8(itemOff(item::CRATE) + 0x15, 1);
	c.s8(itemOff(item::CRATE) + item::VERBS, 1);
	c.s8(itemOff(item::CRATE) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::CRATE) + item::VERBS + 1, 2);
	c.s8(itemOff(item::CRATE) + item::VERB_ARGS + 1, 2);
	c.s8(itemOff(item::CRATE) + item::VERBS + 2, 0);
	c.s8(itemOff(item::CRATE) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::CRATE) + item::VERBS + 3, 0);
	c.s8(itemOff(item::CRATE) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::CRATE) + item::VERBS + 4, 0);
	c.s8(itemOff(item::CRATE) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::CRATE) + 0x20, 0);
	c.s8(itemOff(item::CRATE) + 0x21, 0);
	c.s8(itemOff(item::CRATE) + 0x22, 0);
	c.s8(itemOff(item::CRATE) + 0x23, 0);
	c.s8(itemOff(item::CRATE) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x12ED)).p(c.ds(itemOff(item::CERTIFICATE))).w(0x14)); // SYS_StrStore "Zertifikat"
	c.s8(itemOff(item::CERTIFICATE) + 0x15, 1);
	c.s8(itemOff(item::CERTIFICATE) + item::VERBS, 1);
	c.s8(itemOff(item::CERTIFICATE) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::CERTIFICATE) + item::VERBS + 1, 14);
	c.s8(itemOff(item::CERTIFICATE) + item::VERB_ARGS + 1, 0);
	c.s8(itemOff(item::CERTIFICATE) + item::VERBS + 2, 0);
	c.s8(itemOff(item::CERTIFICATE) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::CERTIFICATE) + item::VERBS + 3, 0);
	c.s8(itemOff(item::CERTIFICATE) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::CERTIFICATE) + item::VERBS + 4, 0);
	c.s8(itemOff(item::CERTIFICATE) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::CERTIFICATE) + 0x20, 0);
	c.s8(itemOff(item::CERTIFICATE) + 0x21, 0);
	c.s8(itemOff(item::CERTIFICATE) + 0x22, 0);
	c.s8(itemOff(item::CERTIFICATE) + 0x23, 0);
	c.s8(itemOff(item::CERTIFICATE) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1277)).p(c.ds(itemOff(item::ADMISSION_TICKET_2))).w(0x14)); // SYS_StrStore "Eintrittskarte"
	c.s8(itemOff(item::ADMISSION_TICKET_2) + 0x15, 1);
	c.s8(itemOff(item::ADMISSION_TICKET_2) + item::VERBS, 1);
	c.s8(itemOff(item::ADMISSION_TICKET_2) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::ADMISSION_TICKET_2) + item::VERBS + 1, 14);
	c.s8(itemOff(item::ADMISSION_TICKET_2) + item::VERB_ARGS + 1, 0);
	c.s8(itemOff(item::ADMISSION_TICKET_2) + item::VERBS + 2, 0);
	c.s8(itemOff(item::ADMISSION_TICKET_2) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::ADMISSION_TICKET_2) + item::VERBS + 3, 0);
	c.s8(itemOff(item::ADMISSION_TICKET_2) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::ADMISSION_TICKET_2) + item::VERBS + 4, 0);
	c.s8(itemOff(item::ADMISSION_TICKET_2) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::ADMISSION_TICKET_2) + 0x20, 0);
	c.s8(itemOff(item::ADMISSION_TICKET_2) + 0x21, 0);
	c.s8(itemOff(item::ADMISSION_TICKET_2) + 0x22, 0);
	c.s8(itemOff(item::ADMISSION_TICKET_2) + 0x23, 0);
	c.s8(itemOff(item::ADMISSION_TICKET_2) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x12F8)).p(c.ds(itemOff(item::GOLAA_CRATE))).w(0x14)); // SYS_StrStore "Golaakiste"
	c.s8(itemOff(item::GOLAA_CRATE) + 0x15, 1);
	c.s8(itemOff(item::GOLAA_CRATE) + item::VERBS, 1);
	c.s8(itemOff(item::GOLAA_CRATE) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::GOLAA_CRATE) + item::VERBS + 1, 2);
	c.s8(itemOff(item::GOLAA_CRATE) + item::VERB_ARGS + 1, 2);
	c.s8(itemOff(item::GOLAA_CRATE) + item::VERBS + 2, 0);
	c.s8(itemOff(item::GOLAA_CRATE) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::GOLAA_CRATE) + item::VERBS + 3, 0);
	c.s8(itemOff(item::GOLAA_CRATE) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::GOLAA_CRATE) + item::VERBS + 4, 0);
	c.s8(itemOff(item::GOLAA_CRATE) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::GOLAA_CRATE) + 0x20, 0);
	c.s8(itemOff(item::GOLAA_CRATE) + 0x21, 0);
	c.s8(itemOff(item::GOLAA_CRATE) + 0x22, 0);
	c.s8(itemOff(item::GOLAA_CRATE) + 0x23, 0);
	c.s8(itemOff(item::GOLAA_CRATE) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1303)).p(c.ds(itemOff(item::WHITE_KEY))).w(0x14)); // SYS_StrStore "weißer Schlüssel"
	c.s8(itemOff(item::WHITE_KEY) + 0x15, 1);
	c.s8(itemOff(item::WHITE_KEY) + item::VERBS, 1);
	c.s8(itemOff(item::WHITE_KEY) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::WHITE_KEY) + item::VERBS + 1, 2);
	c.s8(itemOff(item::WHITE_KEY) + item::VERB_ARGS + 1, 2);
	c.s8(itemOff(item::WHITE_KEY) + item::VERBS + 2, 0);
	c.s8(itemOff(item::WHITE_KEY) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::WHITE_KEY) + item::VERBS + 3, 0);
	c.s8(itemOff(item::WHITE_KEY) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::WHITE_KEY) + item::VERBS + 4, 0);
	c.s8(itemOff(item::WHITE_KEY) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::WHITE_KEY) + 0x20, 0);
	c.s8(itemOff(item::WHITE_KEY) + 0x21, 0);
	c.s8(itemOff(item::WHITE_KEY) + 0x22, 0);
	c.s8(itemOff(item::WHITE_KEY) + 0x23, 0);
	c.s8(itemOff(item::WHITE_KEY) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1314)).p(c.ds(itemOff(item::GREEN_KEY))).w(0x14)); // SYS_StrStore "grüner Schlüssel"
	c.s8(itemOff(item::GREEN_KEY) + 0x15, 1);
	c.s8(itemOff(item::GREEN_KEY) + item::VERBS, 1);
	c.s8(itemOff(item::GREEN_KEY) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::GREEN_KEY) + item::VERBS + 1, 2);
	c.s8(itemOff(item::GREEN_KEY) + item::VERB_ARGS + 1, 2);
	c.s8(itemOff(item::GREEN_KEY) + item::VERBS + 2, 0);
	c.s8(itemOff(item::GREEN_KEY) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::GREEN_KEY) + item::VERBS + 3, 0);
	c.s8(itemOff(item::GREEN_KEY) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::GREEN_KEY) + item::VERBS + 4, 0);
	c.s8(itemOff(item::GREEN_KEY) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::GREEN_KEY) + 0x20, 0);
	c.s8(itemOff(item::GREEN_KEY) + 0x21, 0);
	c.s8(itemOff(item::GREEN_KEY) + 0x22, 0);
	c.s8(itemOff(item::GREEN_KEY) + 0x23, 0);
	c.s8(itemOff(item::GREEN_KEY) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1325)).p(c.ds(itemOff(item::RED_KEY))).w(0x14)); // SYS_StrStore "roter Schlüssel"
	c.s8(itemOff(item::RED_KEY) + 0x15, 1);
	c.s8(itemOff(item::RED_KEY) + item::VERBS, 1);
	c.s8(itemOff(item::RED_KEY) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::RED_KEY) + item::VERBS + 1, 2);
	c.s8(itemOff(item::RED_KEY) + item::VERB_ARGS + 1, 2);
	c.s8(itemOff(item::RED_KEY) + item::VERBS + 2, 0);
	c.s8(itemOff(item::RED_KEY) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::RED_KEY) + item::VERBS + 3, 0);
	c.s8(itemOff(item::RED_KEY) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::RED_KEY) + item::VERBS + 4, 0);
	c.s8(itemOff(item::RED_KEY) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::RED_KEY) + 0x20, 0);
	c.s8(itemOff(item::RED_KEY) + 0x21, 0);
	c.s8(itemOff(item::RED_KEY) + 0x22, 0);
	c.s8(itemOff(item::RED_KEY) + 0x23, 0);
	c.s8(itemOff(item::RED_KEY) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1335)).p(c.ds(itemOff(item::YELLOW_KEY))).w(0x14)); // SYS_StrStore "gelber Schlüssel"
	c.s8(itemOff(item::YELLOW_KEY) + 0x15, 1);
	c.s8(itemOff(item::YELLOW_KEY) + item::VERBS, 1);
	c.s8(itemOff(item::YELLOW_KEY) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::YELLOW_KEY) + item::VERBS + 1, 2);
	c.s8(itemOff(item::YELLOW_KEY) + item::VERB_ARGS + 1, 2);
	c.s8(itemOff(item::YELLOW_KEY) + item::VERBS + 2, 0);
	c.s8(itemOff(item::YELLOW_KEY) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::YELLOW_KEY) + item::VERBS + 3, 0);
	c.s8(itemOff(item::YELLOW_KEY) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::YELLOW_KEY) + item::VERBS + 4, 0);
	c.s8(itemOff(item::YELLOW_KEY) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::YELLOW_KEY) + 0x20, 0);
	c.s8(itemOff(item::YELLOW_KEY) + 0x21, 0);
	c.s8(itemOff(item::YELLOW_KEY) + 0x22, 0);
	c.s8(itemOff(item::YELLOW_KEY) + 0x23, 0);
	c.s8(itemOff(item::YELLOW_KEY) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1346)).p(c.ds(itemOff(item::BLACK_KEY))).w(0x14)); // SYS_StrStore "schwarzer Schlüssel"
	c.s8(itemOff(item::BLACK_KEY) + 0x15, 1);
	c.s8(itemOff(item::BLACK_KEY) + item::VERBS, 1);
	c.s8(itemOff(item::BLACK_KEY) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::BLACK_KEY) + item::VERBS + 1, 2);
	c.s8(itemOff(item::BLACK_KEY) + item::VERB_ARGS + 1, 2);
	c.s8(itemOff(item::BLACK_KEY) + item::VERBS + 2, 0);
	c.s8(itemOff(item::BLACK_KEY) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::BLACK_KEY) + item::VERBS + 3, 0);
	c.s8(itemOff(item::BLACK_KEY) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::BLACK_KEY) + item::VERBS + 4, 0);
	c.s8(itemOff(item::BLACK_KEY) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::BLACK_KEY) + 0x20, 0);
	c.s8(itemOff(item::BLACK_KEY) + 0x21, 0);
	c.s8(itemOff(item::BLACK_KEY) + 0x22, 0);
	c.s8(itemOff(item::BLACK_KEY) + 0x23, 0);
	c.s8(itemOff(item::BLACK_KEY) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x135A)).p(c.ds(itemOff(item::ORANGE_KEY))).w(0x14)); // SYS_StrStore "oranger Schlüssel"
	c.s8(itemOff(item::ORANGE_KEY) + 0x15, 1);
	c.s8(itemOff(item::ORANGE_KEY) + item::VERBS, 1);
	c.s8(itemOff(item::ORANGE_KEY) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::ORANGE_KEY) + item::VERBS + 1, 2);
	c.s8(itemOff(item::ORANGE_KEY) + item::VERB_ARGS + 1, 2);
	c.s8(itemOff(item::ORANGE_KEY) + item::VERBS + 2, 0);
	c.s8(itemOff(item::ORANGE_KEY) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::ORANGE_KEY) + item::VERBS + 3, 0);
	c.s8(itemOff(item::ORANGE_KEY) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::ORANGE_KEY) + item::VERBS + 4, 0);
	c.s8(itemOff(item::ORANGE_KEY) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::ORANGE_KEY) + 0x20, 0);
	c.s8(itemOff(item::ORANGE_KEY) + 0x21, 0);
	c.s8(itemOff(item::ORANGE_KEY) + 0x22, 0);
	c.s8(itemOff(item::ORANGE_KEY) + 0x23, 0);
	c.s8(itemOff(item::ORANGE_KEY) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x136C)).p(c.ds(itemOff(item::BROWN_KEY))).w(0x14)); // SYS_StrStore "brauner Schlüssel"
	c.s8(itemOff(item::BROWN_KEY) + 0x15, 1);
	c.s8(itemOff(item::BROWN_KEY) + item::VERBS, 1);
	c.s8(itemOff(item::BROWN_KEY) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::BROWN_KEY) + item::VERBS + 1, 2);
	c.s8(itemOff(item::BROWN_KEY) + item::VERB_ARGS + 1, 2);
	c.s8(itemOff(item::BROWN_KEY) + item::VERBS + 2, 0);
	c.s8(itemOff(item::BROWN_KEY) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::BROWN_KEY) + item::VERBS + 3, 0);
	c.s8(itemOff(item::BROWN_KEY) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::BROWN_KEY) + item::VERBS + 4, 0);
	c.s8(itemOff(item::BROWN_KEY) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::BROWN_KEY) + 0x20, 0);
	c.s8(itemOff(item::BROWN_KEY) + 0x21, 0);
	c.s8(itemOff(item::BROWN_KEY) + 0x22, 0);
	c.s8(itemOff(item::BROWN_KEY) + 0x23, 0);
	c.s8(itemOff(item::BROWN_KEY) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x137E)).p(c.ds(itemOff(item::BLUE_KEY))).w(0x14)); // SYS_StrStore "blauer Schlüssel"
	c.s8(itemOff(item::BLUE_KEY) + 0x15, 1);
	c.s8(itemOff(item::BLUE_KEY) + item::VERBS, 1);
	c.s8(itemOff(item::BLUE_KEY) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::BLUE_KEY) + item::VERBS + 1, 2);
	c.s8(itemOff(item::BLUE_KEY) + item::VERB_ARGS + 1, 2);
	c.s8(itemOff(item::BLUE_KEY) + item::VERBS + 2, 0);
	c.s8(itemOff(item::BLUE_KEY) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::BLUE_KEY) + item::VERBS + 3, 0);
	c.s8(itemOff(item::BLUE_KEY) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::BLUE_KEY) + item::VERBS + 4, 0);
	c.s8(itemOff(item::BLUE_KEY) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::BLUE_KEY) + 0x20, 0);
	c.s8(itemOff(item::BLUE_KEY) + 0x21, 0);
	c.s8(itemOff(item::BLUE_KEY) + 0x22, 0);
	c.s8(itemOff(item::BLUE_KEY) + 0x23, 0);
	c.s8(itemOff(item::BLUE_KEY) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x138F)).p(c.ds(itemOff(item::GREY_KEY))).w(0x14)); // SYS_StrStore "grauer Schlüssel"
	c.s8(itemOff(item::GREY_KEY) + 0x15, 1);
	c.s8(itemOff(item::GREY_KEY) + item::VERBS, 1);
	c.s8(itemOff(item::GREY_KEY) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::GREY_KEY) + item::VERBS + 1, 2);
	c.s8(itemOff(item::GREY_KEY) + item::VERB_ARGS + 1, 2);
	c.s8(itemOff(item::GREY_KEY) + item::VERBS + 2, 0);
	c.s8(itemOff(item::GREY_KEY) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::GREY_KEY) + item::VERBS + 3, 0);
	c.s8(itemOff(item::GREY_KEY) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::GREY_KEY) + item::VERBS + 4, 0);
	c.s8(itemOff(item::GREY_KEY) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::GREY_KEY) + 0x20, 0);
	c.s8(itemOff(item::GREY_KEY) + 0x21, 0);
	c.s8(itemOff(item::GREY_KEY) + 0x22, 0);
	c.s8(itemOff(item::GREY_KEY) + 0x23, 0);
	c.s8(itemOff(item::GREY_KEY) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x13A0)).p(c.ds(itemOff(item::QUEL_THAN))).w(0x14)); // SYS_StrStore "Quel-Than"
	c.s8(itemOff(item::QUEL_THAN) + 0x15, 1);
	c.s8(itemOff(item::QUEL_THAN) + item::VERBS, 1);
	c.s8(itemOff(item::QUEL_THAN) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::QUEL_THAN) + item::VERBS + 1, 0);
	c.s8(itemOff(item::QUEL_THAN) + item::VERB_ARGS + 1, 0);
	c.s8(itemOff(item::QUEL_THAN) + item::VERBS + 2, 0);
	c.s8(itemOff(item::QUEL_THAN) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::QUEL_THAN) + item::VERBS + 3, 0);
	c.s8(itemOff(item::QUEL_THAN) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::QUEL_THAN) + item::VERBS + 4, 0);
	c.s8(itemOff(item::QUEL_THAN) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::QUEL_THAN) + 0x20, 0);
	c.s8(itemOff(item::QUEL_THAN) + 0x21, 0);
	c.s8(itemOff(item::QUEL_THAN) + 0x22, 0);
	c.s8(itemOff(item::QUEL_THAN) + 0x23, 0);
	c.s8(itemOff(item::QUEL_THAN) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x13AA)).p(c.ds(itemOff(item::LEAVE_PERMIT))).w(0x14)); // SYS_StrStore "Urlaubsschein"
	c.s8(itemOff(item::LEAVE_PERMIT) + 0x15, 1);
	c.s8(itemOff(item::LEAVE_PERMIT) + item::VERBS, 1);
	c.s8(itemOff(item::LEAVE_PERMIT) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::LEAVE_PERMIT) + item::VERBS + 1, 0);
	c.s8(itemOff(item::LEAVE_PERMIT) + item::VERB_ARGS + 1, 0);
	c.s8(itemOff(item::LEAVE_PERMIT) + item::VERBS + 2, 0);
	c.s8(itemOff(item::LEAVE_PERMIT) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::LEAVE_PERMIT) + item::VERBS + 3, 0);
	c.s8(itemOff(item::LEAVE_PERMIT) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::LEAVE_PERMIT) + item::VERBS + 4, 0);
	c.s8(itemOff(item::LEAVE_PERMIT) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::LEAVE_PERMIT) + 0x20, 0);
	c.s8(itemOff(item::LEAVE_PERMIT) + 0x21, 0);
	c.s8(itemOff(item::LEAVE_PERMIT) + 0x22, 0);
	c.s8(itemOff(item::LEAVE_PERMIT) + 0x23, 0);
	c.s8(itemOff(item::LEAVE_PERMIT) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x13B8)).p(c.ds(itemOff(item::PELLETS))).w(0x14)); // SYS_StrStore "Kügelchen"
	c.s8(itemOff(item::PELLETS) + 0x15, 1);
	c.s8(itemOff(item::PELLETS) + item::VERBS, 1);
	c.s8(itemOff(item::PELLETS) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::PELLETS) + item::VERBS + 1, 0);
	c.s8(itemOff(item::PELLETS) + item::VERB_ARGS + 1, 0);
	c.s8(itemOff(item::PELLETS) + item::VERBS + 2, 0);
	c.s8(itemOff(item::PELLETS) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::PELLETS) + item::VERBS + 3, 0);
	c.s8(itemOff(item::PELLETS) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::PELLETS) + item::VERBS + 4, 0);
	c.s8(itemOff(item::PELLETS) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::PELLETS) + 0x20, 0);
	c.s8(itemOff(item::PELLETS) + 0x21, 0);
	c.s8(itemOff(item::PELLETS) + 0x22, 0);
	c.s8(itemOff(item::PELLETS) + 0x23, 0);
	c.s8(itemOff(item::PELLETS) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x13C2)).p(c.ds(itemOff(item::ROOT))).w(0x14)); // SYS_StrStore "Wurzel"
	c.s8(itemOff(item::ROOT) + 0x15, 1);
	c.s8(itemOff(item::ROOT) + item::VERBS, 1);
	c.s8(itemOff(item::ROOT) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::ROOT) + item::VERBS + 1, 0);
	c.s8(itemOff(item::ROOT) + item::VERB_ARGS + 1, 0);
	c.s8(itemOff(item::ROOT) + item::VERBS + 2, 0);
	c.s8(itemOff(item::ROOT) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::ROOT) + item::VERBS + 3, 0);
	c.s8(itemOff(item::ROOT) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::ROOT) + item::VERBS + 4, 0);
	c.s8(itemOff(item::ROOT) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::ROOT) + 0x20, 0);
	c.s8(itemOff(item::ROOT) + 0x21, 0);
	c.s8(itemOff(item::ROOT) + 0x22, 0);
	c.s8(itemOff(item::ROOT) + 0x23, 0);
	c.s8(itemOff(item::ROOT) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x13C9)).p(c.ds(itemOff(item::BLOSSOM))).w(0x14)); // SYS_StrStore "Blüte"
	c.s8(itemOff(item::BLOSSOM) + 0x15, 1);
	c.s8(itemOff(item::BLOSSOM) + item::VERBS, 1);
	c.s8(itemOff(item::BLOSSOM) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::BLOSSOM) + item::VERBS + 1, 0);
	c.s8(itemOff(item::BLOSSOM) + item::VERB_ARGS + 1, 0);
	c.s8(itemOff(item::BLOSSOM) + item::VERBS + 2, 0);
	c.s8(itemOff(item::BLOSSOM) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::BLOSSOM) + item::VERBS + 3, 0);
	c.s8(itemOff(item::BLOSSOM) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::BLOSSOM) + item::VERBS + 4, 0);
	c.s8(itemOff(item::BLOSSOM) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::BLOSSOM) + 0x20, 0);
	c.s8(itemOff(item::BLOSSOM) + 0x21, 0);
	c.s8(itemOff(item::BLOSSOM) + 0x22, 0);
	c.s8(itemOff(item::BLOSSOM) + 0x23, 0);
	c.s8(itemOff(item::BLOSSOM) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x13CF)).p(c.ds(itemOff(item::STICK))).w(0x14)); // SYS_StrStore "Stock"
	c.s8(itemOff(item::STICK) + 0x15, 1);
	c.s8(itemOff(item::STICK) + item::VERBS, 1);
	c.s8(itemOff(item::STICK) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::STICK) + item::VERBS + 1, 0);
	c.s8(itemOff(item::STICK) + item::VERB_ARGS + 1, 0);
	c.s8(itemOff(item::STICK) + item::VERBS + 2, 0);
	c.s8(itemOff(item::STICK) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::STICK) + item::VERBS + 3, 0);
	c.s8(itemOff(item::STICK) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::STICK) + item::VERBS + 4, 0);
	c.s8(itemOff(item::STICK) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::STICK) + 0x20, 0);
	c.s8(itemOff(item::STICK) + 0x21, 0);
	c.s8(itemOff(item::STICK) + 0x22, 0);
	c.s8(itemOff(item::STICK) + 0x23, 0);
	c.s8(itemOff(item::STICK) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x13D5)).p(c.ds(itemOff(item::TEMPLE_GEM_ROOM2B))).w(0x14)); // SYS_StrStore "Edelstein"
	c.s8(itemOff(item::TEMPLE_GEM_ROOM2B) + 0x15, 1);
	c.s8(itemOff(item::TEMPLE_GEM_ROOM2B) + item::VERBS, 1);
	c.s8(itemOff(item::TEMPLE_GEM_ROOM2B) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::TEMPLE_GEM_ROOM2B) + item::VERBS + 1, 14);
	c.s8(itemOff(item::TEMPLE_GEM_ROOM2B) + item::VERB_ARGS + 1, 1);
	c.s8(itemOff(item::TEMPLE_GEM_ROOM2B) + item::VERBS + 2, 0);
	c.s8(itemOff(item::TEMPLE_GEM_ROOM2B) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::TEMPLE_GEM_ROOM2B) + item::VERBS + 3, 0);
	c.s8(itemOff(item::TEMPLE_GEM_ROOM2B) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::TEMPLE_GEM_ROOM2B) + item::VERBS + 4, 0);
	c.s8(itemOff(item::TEMPLE_GEM_ROOM2B) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::TEMPLE_GEM_ROOM2B) + 0x20, 0);
	c.s8(itemOff(item::TEMPLE_GEM_ROOM2B) + 0x21, 0);
	c.s8(itemOff(item::TEMPLE_GEM_ROOM2B) + 0x22, 0);
	c.s8(itemOff(item::TEMPLE_GEM_ROOM2B) + 0x23, 0);
	c.s8(itemOff(item::TEMPLE_GEM_ROOM2B) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x13D5)).p(c.ds(itemOff(item::TEMPLE_GEM_ROOM3A))).w(0x14)); // SYS_StrStore "Edelstein"
	c.s8(itemOff(item::TEMPLE_GEM_ROOM3A) + 0x15, 1);
	c.s8(itemOff(item::TEMPLE_GEM_ROOM3A) + item::VERBS, 1);
	c.s8(itemOff(item::TEMPLE_GEM_ROOM3A) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::TEMPLE_GEM_ROOM3A) + item::VERBS + 1, 14);
	c.s8(itemOff(item::TEMPLE_GEM_ROOM3A) + item::VERB_ARGS + 1, 1);
	c.s8(itemOff(item::TEMPLE_GEM_ROOM3A) + item::VERBS + 2, 0);
	c.s8(itemOff(item::TEMPLE_GEM_ROOM3A) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::TEMPLE_GEM_ROOM3A) + item::VERBS + 3, 0);
	c.s8(itemOff(item::TEMPLE_GEM_ROOM3A) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::TEMPLE_GEM_ROOM3A) + item::VERBS + 4, 0);
	c.s8(itemOff(item::TEMPLE_GEM_ROOM3A) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::TEMPLE_GEM_ROOM3A) + 0x20, 0);
	c.s8(itemOff(item::TEMPLE_GEM_ROOM3A) + 0x21, 0);
	c.s8(itemOff(item::TEMPLE_GEM_ROOM3A) + 0x22, 0);
	c.s8(itemOff(item::TEMPLE_GEM_ROOM3A) + 0x23, 0);
	c.s8(itemOff(item::TEMPLE_GEM_ROOM3A) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x13DF)).p(c.ds(itemOff(item::GREYWHITE_MUSHROOM))).w(0x14)); // SYS_StrStore "grauweißer Pilz"
	c.s8(itemOff(item::GREYWHITE_MUSHROOM) + 0x15, 1);
	c.s8(itemOff(item::GREYWHITE_MUSHROOM) + item::VERBS, 1);
	c.s8(itemOff(item::GREYWHITE_MUSHROOM) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::GREYWHITE_MUSHROOM) + item::VERBS + 1, 0);
	c.s8(itemOff(item::GREYWHITE_MUSHROOM) + item::VERB_ARGS + 1, 0);
	c.s8(itemOff(item::GREYWHITE_MUSHROOM) + item::VERBS + 2, 0);
	c.s8(itemOff(item::GREYWHITE_MUSHROOM) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::GREYWHITE_MUSHROOM) + item::VERBS + 3, 0);
	c.s8(itemOff(item::GREYWHITE_MUSHROOM) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::GREYWHITE_MUSHROOM) + item::VERBS + 4, 0);
	c.s8(itemOff(item::GREYWHITE_MUSHROOM) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::GREYWHITE_MUSHROOM) + 0x20, 0);
	c.s8(itemOff(item::GREYWHITE_MUSHROOM) + 0x21, 0);
	c.s8(itemOff(item::GREYWHITE_MUSHROOM) + 0x22, 0);
	c.s8(itemOff(item::GREYWHITE_MUSHROOM) + 0x23, 0);
	c.s8(itemOff(item::GREYWHITE_MUSHROOM) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x13EF)).p(c.ds(itemOff(item::CHALICE))).w(0x14)); // SYS_StrStore "Pokal"
	c.s8(itemOff(item::CHALICE) + 0x15, 1);
	c.s8(itemOff(item::CHALICE) + item::VERBS, 1);
	c.s8(itemOff(item::CHALICE) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::CHALICE) + item::VERBS + 1, 0);
	c.s8(itemOff(item::CHALICE) + item::VERB_ARGS + 1, 0);
	c.s8(itemOff(item::CHALICE) + item::VERBS + 2, 0);
	c.s8(itemOff(item::CHALICE) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::CHALICE) + item::VERBS + 3, 0);
	c.s8(itemOff(item::CHALICE) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::CHALICE) + item::VERBS + 4, 0);
	c.s8(itemOff(item::CHALICE) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::CHALICE) + 0x20, 0);
	c.s8(itemOff(item::CHALICE) + 0x21, 0);
	c.s8(itemOff(item::CHALICE) + 0x22, 0);
	c.s8(itemOff(item::CHALICE) + 0x23, 0);
	c.s8(itemOff(item::CHALICE) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x13F5)).p(c.ds(itemOff(item::MIRRORS))).w(0x14)); // SYS_StrStore "Spiegel"
	c.s8(itemOff(item::MIRRORS) + 0x15, 1);
	c.s8(itemOff(item::MIRRORS) + item::VERBS, 1);
	c.s8(itemOff(item::MIRRORS) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::MIRRORS) + item::VERBS + 1, 0);
	c.s8(itemOff(item::MIRRORS) + item::VERB_ARGS + 1, 0);
	c.s8(itemOff(item::MIRRORS) + item::VERBS + 2, 0);
	c.s8(itemOff(item::MIRRORS) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::MIRRORS) + item::VERBS + 3, 0);
	c.s8(itemOff(item::MIRRORS) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::MIRRORS) + item::VERBS + 4, 0);
	c.s8(itemOff(item::MIRRORS) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::MIRRORS) + 0x20, 0);
	c.s8(itemOff(item::MIRRORS) + 0x21, 0);
	c.s8(itemOff(item::MIRRORS) + 0x22, 0);
	c.s8(itemOff(item::MIRRORS) + 0x23, 0);
	c.s8(itemOff(item::MIRRORS) + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x13FD)).p(c.ds(itemOff(item::CRYSTAL))).w(0x14)); // SYS_StrStore "Kristall"
	c.s8(itemOff(item::CRYSTAL) + 0x15, 1);
	c.s8(itemOff(item::CRYSTAL) + item::VERBS, 1);
	c.s8(itemOff(item::CRYSTAL) + item::VERB_ARGS, 0);
	c.s8(itemOff(item::CRYSTAL) + item::VERBS + 1, 0);
	c.s8(itemOff(item::CRYSTAL) + item::VERB_ARGS + 1, 0);
	c.s8(itemOff(item::CRYSTAL) + item::VERBS + 2, 0);
	c.s8(itemOff(item::CRYSTAL) + item::VERB_ARGS + 2, 0);
	c.s8(itemOff(item::CRYSTAL) + item::VERBS + 3, 0);
	c.s8(itemOff(item::CRYSTAL) + item::VERB_ARGS + 3, 0);
	c.s8(itemOff(item::CRYSTAL) + item::VERBS + 4, 0);
	c.s8(itemOff(item::CRYSTAL) + item::VERB_ARGS + 4, 0);
	c.s8(itemOff(item::CRYSTAL) + 0x20, 0);
	c.s8(itemOff(item::CRYSTAL) + 0x21, 0);
	c.s8(itemOff(item::CRYSTAL) + 0x22, 0);
	c.s8(itemOff(item::CRYSTAL) + 0x23, 0);
	c.s8(itemOff(item::CRYSTAL) + 0x24, 0);
}





// arguments of 8 calls in DialogEvents1 (SetSoundCue)
const uint16_t kDialogEvents1Calls1[][5] = {
	{0x1, 0x2, 0x90, 0x0, 0x0},
	{0x2, 0x2, 0x9A, 0x0, 0x0},
	{0x3, 0x2, 0xA6, 0x0, 0x0},
	{0x4, 0x3, 0xAD, 0x0, 0x0},
	{0x5, 0x2, 0xB3, 0x0, 0x0},
	{0x6, 0x3, 0xB9, 0x0, 0x0},
	{0x7, 0x2, 0xBF, 0x0, 0x0},
	{0x8, 0x3, 0xC5, 0x0, 0x0},
};

// procedure DialogEvents1   (19:04B5), derived by tools/derive_setup.py
void DialogEvents1(Ctx &c) {
	constexpr int SEG = 19;
	if (c.argB(6) == dlg::GREMGOR) {
		if (c.argB(4) != 1) {
			if (c.argB(4) == 2) {
				if (c.g8(g_flags + flag::KOLLIE_REVEALED_TRANSPORT)) {
					if (c.g8(g_flags + flag::GOT_BREEDER_CONVENTION_TICKET)) {
						c.s8(g_dlgOption1, 6);
						c.s8(g_dlgOption2, 8);
						c.s8(g_dlgOption3, 19);
					} else {
						c.s8(g_dlgOption1, 5);
						c.s8(g_dlgOption2, 6);
						c.s8(g_dlgOption3, 8);
						c.s8(g_dlgOption4, 19);
					}
				} else {
					if (c.g8(g_flags + flag::KOLLIE_BLUFFED_AND_RELEASED)) {
						if (c.g8(g_flags + flag::GOT_BREEDER_CONVENTION_TICKET)) {
							c.s8(g_dlgOption1, 6);
							c.s8(g_dlgOption2, 8);
							c.s8(g_dlgOption3, 18);
						} else {
							c.s8(g_dlgOption1, 5);
							c.s8(g_dlgOption2, 6);
							c.s8(g_dlgOption3, 8);
							c.s8(g_dlgOption4, 18);
						}
					} else {
						if (c.g8(g_flags + flag::GOT_BREEDER_CONVENTION_TICKET)) {
							c.s8(g_dlgOption1, 6);
							c.s8(g_dlgOption2, 8);
						} else {
							c.s8(g_dlgOption1, 5);
							c.s8(g_dlgOption2, 6);
							c.s8(g_dlgOption3, 8);
						}
					}
				}
			} else {
				if (c.argB(4) == 3) {
					if (c.g8(g_flags + flag::KOLLIE_REVEALED_TRANSPORT)) {
						if (c.g8(g_flags + flag::GOT_BREEDER_CONVENTION_TICKET)) {
							c.s8(g_dlgOption1, 7);
							c.s8(g_dlgOption2, 8);
							c.s8(g_dlgOption3, 19);
						} else {
							c.s8(g_dlgOption1, 5);
							c.s8(g_dlgOption2, 7);
							c.s8(g_dlgOption3, 8);
							c.s8(g_dlgOption4, 19);
						}
					} else {
						if (c.g8(g_flags + flag::KOLLIE_BLUFFED_AND_RELEASED)) {
							if (c.g8(g_flags + flag::GOT_BREEDER_CONVENTION_TICKET)) {
								c.s8(g_dlgOption1, 7);
								c.s8(g_dlgOption2, 8);
								c.s8(g_dlgOption3, 18);
							} else {
								c.s8(g_dlgOption1, 5);
								c.s8(g_dlgOption2, 7);
								c.s8(g_dlgOption3, 8);
								c.s8(g_dlgOption4, 18);
							}
						} else {
							if (c.g8(g_flags + flag::GOT_BREEDER_CONVENTION_TICKET)) {
								c.s8(g_dlgOption1, 7);
								c.s8(g_dlgOption2, 8);
							} else {
								c.s8(g_dlgOption1, 5);
								c.s8(g_dlgOption2, 7);
								c.s8(g_dlgOption3, 8);
							}
						}
					}
				} else {
					if (c.argB(4) != 4) {
						if (c.argB(4) != 5) {
							if (c.argB(4) != 6) {
								if (c.argB(4) != 7) {
									if (c.argB(4) != 8) {
										if (c.argB(4) == 9) {
											c.s8(g_flags + flag::GREMGOR_FAREWELL_DONE, 1);
										}
									} else {
										c.s8(g_flags + flag::SUSI_IN_GREMGOR_STABLE, 0);
										c.s8(g_flags + flag::SUSI_COLLECTED_FROM_GREMGOR, 1);
										c.s8(g_flags + flag::SUSI_IN_GREMGOR_STABLE_137, 0);
										c.s8(g_flags + flag::MONEY_FOLINT, (uint8_t)(c.g8(g_flags + flag::MONEY_FOLINT) - 3));
									}
								} else {
									c.callFar(19, 0x7503, Args().w(item::ADMISSION_TICKET_2).w(0x8).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // DialogReceiveItem
									c.s8(g_flags + flag::MONEY_FOLINT, (uint8_t)(c.g8(g_flags + flag::MONEY_FOLINT) - 20));
									c.s8(g_flags + flag::HAS_ENTRANCE_TICKET, 1);
									c.s8(g_flags + flag::GOT_BREEDER_CONVENTION_TICKET, 1);
									if (c.g8(g_flags + flag::GRAUBART_TOLD_ABOUT_DOLMONAR)) {
										c.s8(g_flags + flag::ROOM25B_GUILD_MEETING_PENDING, 1);
									}
								}
							} else {
								c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x15))); // DialogAskForItem
								if (c.g8(g_dlgChosenItem) != item::MONEY) {
									if (c.g8(g_dlgChosenItem) != item::MONEY) {
										c.s8(g_dlgNpcNode, 21);
									} else {
										if (c.g8(g_flags + flag::MONEY_FOLINT) >= 3) {
											c.s8(g_dlgNpcNode, 21);
										} else {
											c.s8(g_dlgNpcNode, 20);
										}
									}
								} else {
									if (c.g8(g_flags + flag::MONEY_FOLINT) <= 2) {
										c.s8(g_dlgNpcNode, 20);
									} else {
										c.s8(g_dlgNpcNode, 19);
									}
								}
							}
						} else {
							c.s8(g_flags + flag::SUSI_IN_GREMGOR_STABLE_137, 1);
							c.s8(g_flags + flag::SUSI_IN_GREMGOR_STABLE, 1);
						}
					} else {
						c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x15))); // DialogAskForItem
						if (c.g8(g_dlgChosenItem) != item::MONEY) {
							if (c.g8(g_dlgChosenItem) != item::MONEY) {
								c.s8(g_dlgNpcNode, 14);
							} else {
								if (c.g8(g_flags + flag::MONEY_FOLINT) >= 20) {
									c.s8(g_dlgNpcNode, 14);
								} else {
									c.s8(g_dlgNpcNode, 13);
								}
							}
						} else {
							if (c.g8(g_flags + flag::MONEY_FOLINT) <= 19) {
								c.s8(g_dlgNpcNode, 13);
							} else {
								c.s8(g_dlgNpcNode, 12);
							}
						}
					}
				}
			}
		} else {
			if (c.g8(g_flags + flag::KOLLIE_REVEALED_TRANSPORT)) {
				c.s8(g_dlgOption1, 4);
				c.s8(g_dlgOption2, 8);
				c.s8(g_dlgOption3, 19);
			} else {
				if (c.g8(g_flags + flag::KOLLIE_BLUFFED_AND_RELEASED)) {
					c.s8(g_dlgOption1, 4);
					c.s8(g_dlgOption2, 8);
					c.s8(g_dlgOption3, 18);
				} else {
					c.s8(g_dlgOption1, 4);
					c.s8(g_dlgOption2, 8);
				}
			}
		}
	} else {
		if (c.argB(6) == dlg::THREE_BROTHERS_FIRST_MEETING) {
			if (c.argB(4) != 1) {
				if (c.argB(4) == 2) {
					c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x16))); // DialogAskForItem
					if (c.g8(g_dlgChosenItem) == item::PACKAGE) {
						c.s8(g_flags + flag::PACKAGE_DELIVERED_TO_BROTHERS, 1);
						c.s8(g_dlgNpcNode, 12);
						seqSetup1(c, {0x0, 0xC8}, resource(6, 5782867), 0x7, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0xFFFF, 0x23, 0x1);
						for (const auto &e : kDialogEvents1Calls1)
							setSoundCue(c, e[0], e[1], e[2], e[3], e[4]);
						setObjectStates(c, {0x5, 0x0, 0x1}, {0x6, 0x0, 0x1}, {0x7, 0x0, 0x1});
						c.s8((uint16_t)((uint16_t)(c.g8(g_dialogNpcObj) * 0x377) + 0x3635), 255);
					} else {
						c.s8(g_dlgNpcNode, 10);
					}
				} else {
					if (c.argB(4) != 4) {
						if (c.argB(4) == 5) {
							c.s8(g_flags + flag::BROTHERS_DLG41_EVENT5, 1);
						}
					}
				}
			} else {
				c.s8(g_flags + flag::MET_THREE_BROTHERS, 1);
			}
		} else {
			if (c.argB(6) != dlg::THREE_BROTHERS_QUALBERT) {
				if (c.argB(6) != dlg::THREE_BROTHERS_PROGRESS) {
					if (c.argB(6) != dlg::THREE_BROTHERS_REWARD) {
						if (c.argB(6) == dlg::HELLAMI_CELL) {
							if (c.argB(4) != 1) {
								if (c.argB(4) != 2) {
									if (c.argB(4) != 3) {
										if (c.argB(4) == 4) {
											seqSetup1(c, {0x0, 0x0}, resource(6, 3527003), 0x6, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
											setObjectStates(c, {0x4, 0x1, 0x1}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0});
											c.s8(g_leaveRoom, 1);
											c.s8(g_room, room::R16_BARRACKS_YARD);
											c.s8(g_flags + flag::ESCAPED_WITH_HELLAMI, 1);
											c.s8(g_flags + flag::ESCAPED_WITH_HELLAMI_2, 1);
											c.s8(g_flags + flag::ROOM16_ESCAPE_SEQ_PENDING, 1);
										}
									} else {
										seqSetup1(c, {0x0, 0x0}, resource(6, 3235761), 0x6, 0x0, 0x1, {0xB5, 0xC4}, 0x9, resource(1, 1439138), 0x0, 0x0, 0x0, 0x0);
										setObjectStates(c, {0x4, 0x1, 0x1}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0});
										seqHeroExit(c, {0x0, 0x0}, 0x0, {0x128, 0x155}, 0x77, 0x1);
									}
								} else {
									seqSetup1(c, {0x0, 0x0}, resource(6, 3227369), 0x6, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
									setObjectStates(c, {0x4, 0x0, 0x1}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0});
									c.callFar(22, 0x0849, Args().w(item::MAIN_KEY)); // InventoryRemove
									c.callFar(22, 0x0508, Args()); // HotspotsEnable
									c.s8(g_flags + flag::CELL102_TIMER_DISABLED, 0);
								}
							} else {
								seqSetup1(c, {0x0, 0x0}, resource(6, 3164065), 0x6, 0x0, 0x1, {0x6A, 0xD7}, 0x9, resource(1, 1419889), 0x0, 0x0, 0x0, 0x1);
								setObjectStates(c, {0x4, 0x1, 0x1}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0});
							}
						} else {
							if (c.argB(6) != dlg::HELLAMI_ESCAPE_TRICK) {
								if (c.argB(6) != dlg::KEY_BOX_OFFICER_CAUGHT) {
									if (c.argB(6) != dlg::JOSBAOL) {
										if (c.argB(6) == dlg::GINBART_FIRST_MEETING) {
											if (c.argB(4) != 1) {
												if (c.argB(4) != 2) {
													if (c.argB(4) != 3) {
														if (c.argB(4) != 4) {
															if (c.argB(4) == 5) {
																if (c.g8(g_flags + flag::GINBART_STABLE_FEE_SETTLED)) {
																	c.s8(g_dlgNpcNode, 18);
																} else {
																	c.s8(g_dlgNpcNode, 17);
																}
															}
														} else {
															defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x037B), 0x14, 0x2, {0x170, 0x49, 0x1B6, 0x8B}, 0x1, {0x173, 0x8B}, 0x11); // "Wirtshaus"
															c.s8(g_flags + flag::SUSI_IN_GINBART_STABLE, 1);
														}
													} else {
														defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x037B), 0x14, 0x2, {0x170, 0x49, 0x1B6, 0x8B}, 0x1, {0x173, 0x8B}, 0x11); // "Wirtshaus"
														c.s8(g_flags + flag::SUSI_IN_GINBART_STABLE, 1);
													}
												} else {
													c.s8(g_flags + flag::GINBART_STABLE_FEE_SETTLED, 1);
												}
											} else {
												c.s8(g_flags + flag::STALLMASTER_GREETED, 1);
												c.s8(g_flags + flag::GINBART_STABLE_FEE_SETTLED, 1);
											}
										} else {
											if (c.argB(6) != dlg::GINBART_RETURN) {
												if (c.argB(6) == dlg::GULDONOR_FIRST_MEETING) {
													if (c.argB(4) != 1) {
														if (c.argB(4) != 2) {
															if (c.argB(4) != 3) {
																if (c.argB(4) != 4) {
																	if (c.argB(4) != 5) {
																		if (c.argB(4) != 6) {
																			if (c.argB(4) != 7) {
																				if (c.argB(4) != 8) {
																					if (c.argB(4) == 9) {
																						seqAfterStates(c, {c.g8(g_dialogNpcObj), 0x1}, {0x6, 0x1}, {0x0, 0x0});
																						c.s8(g_flags + flag::GULDONOR_SERVED_HERO, 1);
																						if (c.g8(g_flags + flag::INN_DRINK_ORDERED_KIND) != 1) {
																							seqSetup1(c, {0x2E, 0x9E}, resource(9, 1799092), 0x4, 0x0, 0x1, {0x90, 0xE8}, 0x2, resource(1, 2143960), 0x0, 0x0, 0x0, 0x1);
																						} else {
																							seqSetup1(c, {0x2E, 0x9E}, resource(9, 1831920), 0x4, 0x0, 0x1, {0x90, 0xE8}, 0x2, resource(1, 2143960), 0x0, 0x0, 0x0, 0x1);
																						}
																					} else {
																						if (c.argB(4) == 10) {
																							seqAfterStates(c, {c.g8(g_dialogNpcObj), 0x1}, {0x6, 0x1}, {0x0, 0x0});
																							c.s8(g_flags + flag::GULDONOR_SERVED_HERO, 1);
																							if (c.g8(g_flags + flag::INN_DRINK_ORDERED_KIND) != 1) {
																								seqSetup1(c, {0x2E, 0x9E}, resource(9, 1799092), 0x4, 0x0, 0x1, {0x90, 0xE8}, 0x2, resource(1, 2143960), 0x0, 0x0, 0x0, 0x1);
																							} else {
																								seqSetup1(c, {0x2E, 0x9E}, resource(9, 1831920), 0x4, 0x0, 0x1, {0x90, 0xE8}, 0x2, resource(1, 2143960), 0x0, 0x0, 0x0, 0x1);
																							}
																						}
																					}
																				} else {
																					seqAfterStates(c, {c.g8(g_dialogNpcObj), 0x1}, {0x6, 0x1}, {0x0, 0x0});
																					if (c.g8(g_flags + flag::INN_DRINK_ORDERED_KIND) != 1) {
																						seqSetup1(c, {0x2E, 0x9E}, resource(9, 1900326), 0x4, 0x0, 0x1, {0x90, 0xE8}, 0x2, resource(1, 2143960), 0x0, 0x0, 0x0, 0x1);
																					} else {
																						seqSetup1(c, {0x2E, 0x9E}, resource(9, 1917912), 0x4, 0x0, 0x1, {0x90, 0xE8}, 0x2, resource(1, 2143960), 0x0, 0x0, 0x0, 0x1);
																					}
																				}
																			} else {
																				c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x15))); // DialogAskForItem
																				if (c.g8(g_dlgChosenItem) != item::MONEY) {
																					if (c.g8(g_dlgChosenItem) == item::MONEY) {
																						if (c.g8(g_flags + flag::MONEY_FOLINT) < 5) {
																							c.s8(g_dlgNpcNode, 30);
																						}
																					}
																					if (c.g8(g_dlgChosenItem) != item::MONEY) {
																						c.s8(g_dlgNpcNode, 31);
																					}
																				} else {
																					if (c.g8(g_flags + flag::MONEY_FOLINT) <= 4) {
																						c.s8(g_dlgNpcNode, 30);
																					} else {
																						c.s8(g_dlgNpcNode, 29);
																						c.s8(g_flags + flag::MONEY_FOLINT, (uint8_t)(c.g8(g_flags + flag::MONEY_FOLINT) - 5));
																					}
																				}
																			}
																		} else {
																			c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x15))); // DialogAskForItem
																			if (c.g8(g_dlgChosenItem) != item::MONEY) {
																				if (c.g8(g_dlgChosenItem) == item::MONEY) {
																					if (c.g8(g_flags + flag::MONEY_FOLINT) < 3) {
																						c.s8(g_dlgNpcNode, 26);
																					}
																				}
																				if (c.g8(g_dlgChosenItem) != item::MONEY) {
																					c.s8(g_dlgNpcNode, 27);
																				}
																			} else {
																				if (c.g8(g_flags + flag::MONEY_FOLINT) <= 2) {
																					c.s8(g_dlgNpcNode, 26);
																				} else {
																					c.s8(g_dlgNpcNode, 25);
																					c.s8(g_flags + flag::MONEY_FOLINT, (uint8_t)(c.g8(g_flags + flag::MONEY_FOLINT) - 3));
																				}
																			}
																		}
																	} else {
																		c.callFar(19, 0x7503, Args().w(item::KEY).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // DialogReceiveItem
																		c.s8(g_flags + flag::GOT_PENSION_KEY, 1);
																	}
																} else {
																	seqAfterStates(c, {c.g8(g_dialogNpcObj), 0x1}, {0x6, 0x1}, {0x0, 0x0});
																	seqSetup1(c, {0x2E, 0x9E}, resource(9, 1864744), 0x4, 0x0, 0x1, {0x90, 0xE8}, 0x2, resource(1, 2144568), 0x0, 0x0, 0x0, 0x1);
																	c.s8(g_flags + flag::INN_DRINK_ORDERED_KIND, 2);
																}
															} else {
																seqAfterStates(c, {c.g8(g_dialogNpcObj), 0x1}, {0x6, 0x1}, {0x0, 0x0});
																seqSetup1(c, {0x2E, 0x9E}, resource(9, 1882535), 0x4, 0x0, 0x1, {0x90, 0xE8}, 0x2, resource(1, 2144264), 0x0, 0x0, 0x0, 0x1);
																c.s8(g_flags + flag::INN_DRINK_ORDERED_KIND, 1);
															}
														} else {
															if (c.g8(g_flags + flag::GOT_PENSION_KEY)) {
																c.s8(g_dlgOption1, 10);
																c.s8(g_dlgOption2, 11);
																c.s8(g_dlgOption3, 13);
															} else {
																c.s8(g_dlgOption1, 10);
																c.s8(g_dlgOption2, 11);
																c.s8(g_dlgOption3, 12);
																c.s8(g_dlgOption4, 13);
															}
														}
													} else {
														c.s8(g_flags + flag::MET_GULDONOR, 1);
													}
												} else {
													if (c.argB(6) == dlg::GRAUBART) {
														if (c.argB(4) != 1) {
															if (c.argB(4) != 2) {
																if (c.argB(4) != 3) {
																	if (c.argB(4) != 4) {
																		if (c.argB(4) != 5) {
																			if (c.argB(4) != 6) {
																				if (c.argB(4) == 7) {
																					c.s8(g_flags + flag::LAKKASOOR_LOCATION_HINT_KNOWN, 1);
																				}
																			} else {
																				c.s8(g_flags + flag::MINDHOOR_LOCATION_KNOWN, 1);
																			}
																		} else {
																			c.s8(g_flags + flag::GRAUBART_TOLD_ABOUT_DOLMONAR, 1);
																			if (c.g8(g_flags + flag::HAS_ENTRANCE_TICKET)) {
																				c.s8(g_flags + flag::ROOM25B_GUILD_MEETING_PENDING, 1);
																			}
																		}
																	} else {
																		c.s8(g_dlgOption1, 13);
																		if (c.g8(g_flags + flag::KNOWS_NAME_LAKKASOOR)) {
																			c.s8(g_dlgOption2, 19);
																		}
																		if (c.g8(g_flags + flag::KNOWS_NAME_MINDHOOR)) {
																			c.s8(g_dlgOption2, 17);
																		}
																		if (c.g8(g_flags + flag::KNOWS_NAME_HALANTOOR)) {
																			c.s8(g_dlgOption2, 20);
																		}
																	}
																} else {
																	c.s8(g_dlgOption1, 13);
																	if (c.g8(g_flags + flag::JOSBAOL_TOLD_ABOUT_MAOMI)) {
																		c.s8(g_dlgOption2, 14);
																	}
																	if (c.g8(g_flags + flag::GRAUBART_TOPIC_BERGWOLKENHEIM_UNSET)) {
																		c.s8(g_dlgOption2, 15);
																	}
																	if (c.g8(g_flags + flag::KNOWS_NAME_DOLMONAR)) {
																		c.s8(g_dlgOption2, 16);
																	}
																}
															} else {
																c.s8(g_flags + flag::GRAUBART_RETURN_VISIT, 1);
																c.s8(g_flags + flag::GRAUBART_INTRODUCED, 0);
															}
														} else {
															c.s8(g_flags + flag::GRAUBART_INTRODUCED, 1);
														}
													} else {
														if (c.argB(6) == dlg::GULDONOR_RETURN) {
															if (c.argB(4) != 1) {
																if (c.argB(4) != 2) {
																	if (c.argB(4) != 3) {
																		if (c.argB(4) != 4) {
																			if (c.argB(4) != 5) {
																				if (c.argB(4) == 6) {
																					c.s8(g_flags + flag::GULDONOR_SERVED_HERO, 1);
																					seqAfterStates(c, {c.g8(g_dialogNpcObj), 0x1}, {0x6, 0x1}, {0x0, 0x0});
																					if (c.g8(g_flags + flag::INN_DRINK_ORDERED_KIND) != 1) {
																						seqSetup1(c, {0x2E, 0x9E}, resource(9, 1799092), 0x4, 0x0, 0x1, {0x90, 0xE8}, 0x2, resource(1, 2143960), 0x0, 0x0, 0x0, 0x1);
																					} else {
																						seqSetup1(c, {0x2E, 0x9E}, resource(9, 1831920), 0x4, 0x0, 0x1, {0x90, 0xE8}, 0x2, resource(1, 2143960), 0x0, 0x0, 0x0, 0x1);
																					}
																				} else {
																					if (c.argB(4) != 7) {
																						if (c.argB(4) == 11) {
																							seqAfterStates(c, {c.g8(g_dialogNpcObj), 0x1}, {0x6, 0x1}, {0x0, 0x0});
																							seqSetup1(c, {0x2E, 0x53}, resource(9, 2103452), 0x4, 0x0, 0x1, {0x109, 0x80}, 0x2, resource(1, 2207706), 0x0, 0x0, 0x0, 0x1);
																						} else {
																							if (c.argB(4) != 9) {
																								if (c.argB(4) == 12) {
																									c.callFar(22, 0x31DB, Args().w(0x7B).w(0x6E).p(codeStr(c, SEG, 0x0385)).p(codeStr(c, SEG, 0x03A6)).p(codeStr(c, SEG, 0x03CF)).p(codeStr(c, SEG, 0x03E0)).p(codeStr(c, SEG, 0x03E0)).w(0x2).w(0x46).w(0x2D)); // SetTalkTarget "Maomi, was willst Du denn hier ?" "Los verschwinde wieder an Deinen Platz !" "Was sagtest Du ?"
																									seqAfterStates(c, {c.g8(g_dialogNpcObj), 0x1}, {0x6, 0x1}, {0x0, 0x0});
																									seqSetup1(c, {0x2E, 0x53}, resource(9, 2114674), 0x4, 0x0, 0x1, {0x109, 0x80}, 0x2, resource(1, 2199719), 0x0, 0x0, 0x0, 0x1);
																								} else {
																									if (c.argB(4) != 10) {
																										if (c.argB(4) != 13) {
																											if (c.argB(4) == 14) {
																												c.callFar(22, 0x31DB, Args().w(0xAA).w(0x46).p(codeStr(c, SEG, 0x03E1)).p(codeStr(c, SEG, 0x041D)).p(codeStr(c, SEG, 0x0450)).p(codeStr(c, SEG, 0x0482)).p(codeStr(c, SEG, 0x03E0)).w(0xA).w(0x96).w(0x3F)); // SetTalkTarget "...die altbayrischen Sitten wieder einzuführen, bla, bla..." "...und dann kam dieser Mann und sagte, bla, bla..." "...ich besuchte dann das Oktoberfest, bla, bla..." "...und nun bin ich hier ! Gut, nicht wahr ?"
																												seqAfterStates(c, {c.g8(g_dialogNpcObj), 0x1}, {0x6, 0x1}, {0x0, 0x0});
																												seqSetup1(c, {0x2E, 0x53}, resource(9, 2139560), 0x2, 0x0, 0x1, {0x109, 0x80}, 0x2, resource(1, 2215693), 0x0, 0x0, 0x0, 0x1);
																												c.s8(g_flags + flag::ROOM2D_MAOMI_ESCAPE_PENDING, 1);
																												c.s8(g_flags + flag::ROOM2D_BACKDOOR_OPEN, 1);
																												c.s8(g_flags + flag::MAOMI_RESCUED_FROM_GULDONOR, 1);
																												c.s8(g_flags + flag::MAOMI_IN_BACKROOM, 0);
																											} else {
																												if (c.argB(4) == 15) {
																													c.s8(g_dlgOption1, 15);
																													if (c.g8(g_flags + flag::MAOMI_PLAN_TIE_UP_GULDONOR)) {
																														if (c.g8(g_flags + flag::GULDONOR_SERVED_HERO)) {
																															if (!c.g8(g_flags + flag::ROOM2D_MAOMI_ESCAPE_PENDING)) {
																																c.s8(g_dlgOption2, 25);
																															}
																														}
																													}
																												}
																											}
																										} else {
																											seqAfterStates(c, {c.g8(g_dialogNpcObj), 0x1}, {0x6, 0x1}, {0x0, 0x0});
																											seqSetup1(c, {0x2E, 0x53}, resource(9, 2128596), 0x4, 0x0, 0x1, {0x109, 0x80}, 0x2, resource(1, 2199719), 0x0, 0x0, 0x0, 0x1);
																										}
																									} else {
																										c.callFar(22, 0x31DB, Args().w(0x7B).w(0x6E).p(codeStr(c, SEG, 0x0385)).p(codeStr(c, SEG, 0x03A6)).p(codeStr(c, SEG, 0x03CF)).p(codeStr(c, SEG, 0x03E0)).p(codeStr(c, SEG, 0x03E0)).w(0x2).w(0x46).w(0x2D)); // SetTalkTarget "Maomi, was willst Du denn hier ?" "Los verschwinde wieder an Deinen Platz !" "Was sagtest Du ?"
																										seqAfterStates(c, {c.g8(g_dialogNpcObj), 0x1}, {0x6, 0x1}, {0x0, 0x0});
																										seqSetup1(c, {0x2E, 0x53}, resource(9, 2114674), 0x4, 0x0, 0x1, {0x109, 0x80}, 0x2, resource(1, 2199719), 0x0, 0x0, 0x0, 0x1);
																									}
																								}
																							} else {
																								seqAfterStates(c, {c.g8(g_dialogNpcObj), 0x1}, {0x6, 0x1}, {0x0, 0x0});
																								seqSetup1(c, {0x2E, 0x53}, resource(9, 2103452), 0x4, 0x0, 0x1, {0x109, 0x80}, 0x2, resource(1, 2207706), 0x0, 0x0, 0x0, 0x1);
																							}
																						}
																					} else {
																						c.s8(g_flags + flag::GULDONOR_SERVED_HERO, 1);
																						seqAfterStates(c, {c.g8(g_dialogNpcObj), 0x1}, {0x6, 0x1}, {0x0, 0x0});
																						if (c.g8(g_flags + flag::INN_DRINK_ORDERED_KIND) != 1) {
																							seqSetup1(c, {0x2E, 0x9E}, resource(9, 1799092), 0x4, 0x0, 0x1, {0x90, 0xE8}, 0x2, resource(1, 2143960), 0x0, 0x0, 0x0, 0x1);
																						} else {
																							seqSetup1(c, {0x2E, 0x9E}, resource(9, 1831920), 0x4, 0x0, 0x1, {0x90, 0xE8}, 0x2, resource(1, 2143960), 0x0, 0x0, 0x0, 0x1);
																						}
																					}
																				}
																			} else {
																				seqAfterStates(c, {c.g8(g_dialogNpcObj), 0x1}, {0x6, 0x1}, {0x0, 0x0});
																				if (c.g8(g_flags + flag::INN_DRINK_ORDERED_KIND) != 1) {
																					seqSetup1(c, {0x2E, 0x9E}, resource(9, 1900326), 0x4, 0x0, 0x1, {0x90, 0xE8}, 0x2, resource(1, 2143960), 0x0, 0x0, 0x0, 0x1);
																				} else {
																					seqSetup1(c, {0x2E, 0x9E}, resource(9, 1917912), 0x4, 0x0, 0x1, {0x90, 0xE8}, 0x2, resource(1, 2143960), 0x0, 0x0, 0x0, 0x1);
																				}
																			}
																		} else {
																			c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x15))); // DialogAskForItem
																			if (c.g8(g_dlgChosenItem) != item::MONEY) {
																				if (c.g8(g_dlgChosenItem) == item::MONEY) {
																					if (c.g8(g_flags + flag::MONEY_FOLINT) < 4) {
																						c.s8(g_dlgNpcNode, 12);
																					}
																				}
																				if (c.g8(g_dlgChosenItem) != item::MONEY) {
																					c.s8(g_dlgNpcNode, 13);
																				}
																			} else {
																				if (c.g8(g_flags + flag::MONEY_FOLINT) <= 3) {
																					c.s8(g_dlgNpcNode, 12);
																				} else {
																					c.s8(g_dlgNpcNode, 11);
																					c.s8(g_flags + flag::MONEY_FOLINT, (uint8_t)(c.g8(g_flags + flag::MONEY_FOLINT) - 4));
																				}
																			}
																		}
																	} else {
																		c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x15))); // DialogAskForItem
																		if (c.g8(g_dlgChosenItem) != item::MONEY) {
																			if (c.g8(g_dlgChosenItem) == item::MONEY) {
																				if (c.g8(g_flags + flag::MONEY_FOLINT) < 2) {
																					c.s8(g_dlgNpcNode, 8);
																				}
																			}
																			if (c.g8(g_dlgChosenItem) != item::MONEY) {
																				c.s8(g_dlgNpcNode, 9);
																			}
																		} else {
																			if (c.g8(g_flags + flag::MONEY_FOLINT) <= 1) {
																				c.s8(g_dlgNpcNode, 8);
																			} else {
																				c.s8(g_dlgNpcNode, 7);
																				c.s8(g_flags + flag::MONEY_FOLINT, (uint8_t)(c.g8(g_flags + flag::MONEY_FOLINT) - 2));
																			}
																		}
																	}
																} else {
																	seqAfterStates(c, {c.g8(g_dialogNpcObj), 0x1}, {0x6, 0x1}, {0x0, 0x0});
																	seqSetup1(c, {0x2E, 0x9E}, resource(9, 1864744), 0x4, 0x0, 0x1, {0x90, 0xE8}, 0x2, resource(1, 2144568), 0x0, 0x0, 0x0, 0x1);
																	c.s8(g_flags + flag::INN_DRINK_ORDERED_KIND, 2);
																}
															} else {
																seqAfterStates(c, {c.g8(g_dialogNpcObj), 0x1}, {0x6, 0x1}, {0x0, 0x0});
																seqSetup1(c, {0x2E, 0x9E}, resource(9, 1882535), 0x4, 0x0, 0x1, {0x90, 0xE8}, 0x2, resource(1, 2144264), 0x0, 0x0, 0x0, 0x1);
																c.s8(g_flags + flag::INN_DRINK_ORDERED_KIND, 1);
															}
														} else {
															if (c.argB(6) == dlg::MAOMI_BACK_ROOM_REUNION) {
																if (c.argB(4) != 1) {
																	if (c.argB(4) != 2) {
																		if (c.argB(4) != 3) {
																			if (c.argB(4) != 4) {
																				if (c.argB(4) != 5) {
																					if (c.argB(4) != 6) {
																						if (c.argB(4) != 7) {
																							if (c.argB(4) != 8) {
																								if (c.argB(4) != 9) {
																									if (c.argB(4) == 10) {
																										c.s8(g_flags + flag::MAOMI_PLAN_TIE_UP_GULDONOR, 1);
																									}
																								} else {
																									seqSetup1(c, {0x6E, 0x6C}, resource(9, 2946365), 0x6, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x1);
																								}
																							} else {
																								c.s16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) + 10));
																								c.s8(g_flags + flag::MAOMI_REUNION_AGREED_LATER, 1);
																								if ((int16_t)c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) > 9) {
																									c.s16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W) + 1));
																								}
																							}
																						} else {
																							if ((int16_t)c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) < 0) {
																								c.s16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W) - 1));
																							}
																						}
																					} else {
																						if (c.g8(g_flags + flag::MAOMI_REUNION_AGREED_LATER)) {
																							c.s8(g_dlgOption1, 31);
																						} else {
																							c.s8(g_dlgOption1, 31);
																							c.s8(g_dlgOption2, 32);
																						}
																					}
																				} else {
																					c.s16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) + 10));
																					if ((int16_t)c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) > 4) {
																						c.s16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W) + 1));
																					}
																					if ((int16_t)c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) < 0) {
																						c.s16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W) - 1));
																					}
																				}
																			} else {
																				c.s16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) - 10));
																				if ((int16_t)c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) > 4) {
																					c.s16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W) + 1));
																				}
																				if ((int16_t)c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) < 0) {
																					c.s16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W) - 1));
																				}
																			}
																		} else {
																			c.s16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) + 5));
																			if ((int16_t)c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) > 4) {
																				c.s16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W) + 1));
																			}
																			if ((int16_t)c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) < 0) {
																				c.s16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W) - 1));
																			}
																		}
																	} else {
																		if ((int16_t)c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) > 4) {
																			c.s16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W) + 1));
																		}
																		if ((int16_t)c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) < 0) {
																			c.s16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W) - 1));
																		}
																	}
																} else {
																	c.s16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) - 10));
																}
															} else {
																if (c.argB(6) == dlg::MAOMI_LAKKASOOR) {
																	if (c.argB(4) != 1) {
																		if (c.argB(4) != 2) {
																			if (c.argB(4) != 3) {
																				if (c.argB(4) != 4) {
																					if (c.argB(4) != 5) {
																						if (c.argB(4) == 6) {
																							c.s8(g_flags + flag::GOT_MAP_SUEDMEERFLECK, 1);
																							c.s8(g_flags + flag::MAOMI_FETCHING_SW_MAP, 0);
																							c.callFar(19, 0x7503, Args().w(item::MAP_SW).w(0x8).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // DialogReceiveItem
																						}
																					} else {
																						c.s8(g_flags + flag::KNOWS_NAME_LAKKASOOR, 1);
																					}
																				} else {
																					c.s8(g_flags + flag::LAKKASOOR_LOCATION_HINT_KNOWN, 1);
																				}
																			} else {
																				c.s8(g_flags + flag::MAOMI_FETCHING_SW_MAP, 1);
																			}
																		} else {
																			c.s8(g_dlgOption1, 7);
																			c.s8(g_dlgOption2, 8);
																			if (c.g8(g_flags + flag::HEARD_OF_LAKKASOOR)) {
																				c.s8(g_dlgOption3, 5);
																			}
																			if (c.g8(g_flags + flag::LAKKASOOR_LOCATION_HINT_KNOWN)) {
																				if (!c.g8(g_flags + flag::GOT_MAP_SUEDMEERFLECK)) {
																					c.s8(g_dlgOption3, 6);
																				}
																			}
																		}
																	} else {
																		c.s8(g_dlgOption1, 1);
																		c.s8(g_dlgOption2, 2);
																		c.s8(g_dlgOption3, 3);
																		if (c.g8(g_flags + flag::MAOMI_FETCHING_SW_MAP)) {
																			c.s8(g_dlgOption4, 23);
																		}
																	}
																} else {
																	if (c.argB(6) == dlg::MAOMI_FREED) {
																		if (c.argB(4) != 1) {
																			if (c.argB(4) != 2) {
																				if (c.argB(4) != 3) {
																					if (c.argB(4) != 4) {
																						if (c.argB(4) != 5) {
																							if (c.argB(4) != 6) {
																								if (c.argB(4) != 7) {
																									if (c.argB(4) != 8) {
																										if (c.argB(4) != 9) {
																											if (c.argB(4) != 10) {
																												if (c.argB(4) != 11) {
																													if (c.argB(4) != 12) {
																														if (c.argB(4) != 13) {
																															if (c.argB(4) != 14) {
																																if (c.argB(4) != 15) {
																																	if (c.argB(4) != 17) {
																																		if (c.argB(4) == 16) {
																																			c.s8(g_flags + flag::MAOMI_TOLD_ABOUT_GULDONOR, 0);
																																			c.s8(g_flags + flag::MAOMI_POST_RESCUE_RESUME_PLAN, 0);
																																			c.s8(g_flags + flag::MAOMI_POST_RESCUE_LEFT_EARLY, 0);
																																			c.s8(g_flags + flag::MAOMI_SUGGESTED_ASK_GINBART, 1);
																																			if ((int16_t)c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) < 25) {
																																				if ((int16_t)c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) >= 16) {
																																					c.s16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W) + 1));
																																				}
																																			} else {
																																				if ((int16_t)c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) <= 10000) {
																																					c.s16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W) + 2));
																																				}
																																			}
																																		}
																																	} else {
																																		c.s8(g_flags + flag::MAOMI_TOLD_ABOUT_GULDONOR, 1);
																																	}
																																} else {
																																	if (c.g8(g_flags + flag::MAOMI_POST_RESCUE_RESUME_PLAN)) {
																																		c.s8(g_dlgOption1, 32);
																																	} else {
																																		c.s8(g_dlgOption1, 33);
																																	}
																																}
																															} else {
																																c.s8(g_flags + flag::MAOMI_POST_RESCUE_RESUME_PLAN, 0);
																																if ((int16_t)c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) < 25) {
																																	if ((int16_t)c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) >= 16) {
																																		c.s16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W) + 1));
																																	}
																																} else {
																																	if ((int16_t)c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) <= 10000) {
																																		c.s16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W) + 2));
																																	}
																																}
																															}
																														} else {
																															c.s8(g_flags + flag::MAOMI_POST_RESCUE_RESUME_PLAN, 0);
																														}
																													} else {
																														c.s16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) + 10));
																														c.s8(g_flags + flag::MAOMI_POST_RESCUE_RESUME_PLAN, 0);
																													}
																												} else {
																													c.s16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) - 10));
																													c.s8(g_flags + flag::MAOMI_POST_RESCUE_RESUME_PLAN, 0);
																												}
																											} else {
																												c.s8(g_flags + flag::MAOMI_POST_RESCUE_RESUME_PLAN, 1);
																											}
																										} else {
																											c.s16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) - 10));
																										}
																									} else {
																										c.s16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) + 10));
																									}
																								} else {
																									c.s16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) + 20));
																								}
																							} else {
																								c.s16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) - 20));
																							}
																						} else {
																							c.s16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) - 10));
																							c.s8(g_flags + flag::MAOMI_POST_RESCUE_LEFT_EARLY, 0);
																						}
																					} else {
																						c.s16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) + 10));
																						c.s8(g_flags + flag::MAOMI_POST_RESCUE_LEFT_EARLY, 0);
																					}
																				} else {
																					c.s8(g_flags + flag::MAOMI_POST_RESCUE_LEFT_EARLY, 1);
																				}
																			} else {
																				if (c.g8(g_flags + flag::MAOMI_POST_RESCUE_LEFT_EARLY)) {
																					c.s8(g_dlgOption1, 1);
																					c.s8(g_dlgOption2, 2);
																					c.s8(g_dlgOption3, 3);
																				} else {
																					c.s8(g_dlgOption1, 3);
																					c.s8(g_dlgOption2, 4);
																					c.s8(g_dlgOption3, 5);
																				}
																			}
																		} else {
																			c.s8(g_flags + flag::MAOMI_POST_RESCUE_GREETED, 1);
																		}
																	} else {
																		if (c.argB(6) == dlg::GINBART_WITH_MAOMI) {
																			if (c.argB(4) != 28) {
																				if (c.argB(4) != 29) {
																					if (c.argB(4) != 1) {
																						if (c.argB(4) != 2) {
																							if (c.argB(4) != 3) {
																								if (c.argB(4) != 4) {
																									if (c.argB(4) != 5) {
																										if (c.argB(4) != 6) {
																											if (c.argB(4) != 7) {
																												if (c.argB(4) != 8) {
																													if (c.argB(4) != 9) {
																														if (c.argB(4) != 10) {
																															if (c.argB(4) != 11) {
																																if (c.argB(4) != 12) {
																																	if (c.argB(4) != 13) {
																																		if (c.argB(4) != 14) {
																																			if (c.argB(4) != 15) {
																																				if (c.argB(4) != 16) {
																																					if (c.argB(4) != 17) {
																																						if (c.argB(4) != 18) {
																																							if (c.argB(4) != 19) {
																																								if (c.argB(4) != 20) {
																																									if (c.argB(4) != 21) {
																																										if (c.argB(4) != 22) {
																																											if (c.argB(4) != 23) {
																																												if (c.argB(4) != 24) {
																																													if (c.argB(4) != 25) {
																																														if (c.argB(4) != 26) {
																																															if (c.argB(4) == 27) {
																																																if (c.g8(g_flags + flag::MAOMI_SUGGESTED_ASK_GINBART)) {
																																																	c.s8(g_dlgOption1, 44);
																																																	c.s8(g_dlgOption2, 45);
																																																} else {
																																																	c.s8(g_dlgOption1, 50);
																																																}
																																															}
																																														} else {
																																															c.s8(g_flags + flag::GINBART_STABLE_FEE_SETTLED, 1);
																																															c.s8(g_flags + flag::SUSI_IN_GINBART_STABLE, 0);
																																														}
																																													} else {
																																														c.s8(g_flags + flag::GINBART_GAVE_TIP, 1);
																																													}
																																												} else {
																																													c.s8(g_flags + flag::GINBART_DLG66_ENDED, 1);
																																												}
																																											} else {
																																												c.callFar(19, 0x7503, Args().w(item::CERTIFICATE).w(0x7).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // DialogReceiveItem
																																												c.s8(g_flags + flag::GOT_SUSI_CERTIFICATE, 1);
																																											}
																																										} else {
																																											if (c.g8(g_flags + flag::GINBART_ASKED_GRAUBART_STORIES)) {
																																												c.s8(g_dlgOption1, 19);
																																											} else {
																																												c.s8(g_dlgOption1, 19);
																																												c.s8(g_dlgOption2, 20);
																																											}
																																										}
																																									} else {
																																										if (c.g8(g_flags + flag::GINBART_DEFENDED_STORIES)) {
																																											c.s8(g_dlgOption1, 19);
																																										} else {
																																											c.s8(g_dlgOption1, 19);
																																											c.s8(g_dlgOption2, 21);
																																										}
																																									}
																																								} else {
																																									c.s8(g_flags + flag::GINBART_ASKED_GRAUBART_STORIES, 0);
																																									c.s8(g_flags + flag::GINBART_DEFENDED_STORIES, 0);
																																								}
																																							} else {
																																								c.s8(g_flags + flag::GINBART_DEFENDED_STORIES, 1);
																																							}
																																						} else {
																																							c.s8(g_flags + flag::GINBART_ASKED_GRAUBART_STORIES, 1);
																																						}
																																					} else {
																																						c.s8(g_flags + flag::GINBART_ANSWER_FLEW_TO_ME, 0);
																																						c.s8(g_flags + flag::GINBART_ANSWER_SPECIAL_NET, 0);
																																					}
																																				} else {
																																					if (c.g8(g_flags + flag::GINBART_ANSWER_SPECIAL_NET)) {
																																						c.s8(g_dlgOption1, 18);
																																					} else {
																																						c.s8(g_dlgOption1, 16);
																																						c.s8(g_dlgOption2, 18);
																																					}
																																				}
																																			} else {
																																				if (c.g8(g_flags + flag::GINBART_ANSWER_FLEW_TO_ME)) {
																																					c.s8(g_dlgOption1, 18);
																																				} else {
																																					c.s8(g_dlgOption1, 17);
																																					c.s8(g_dlgOption2, 18);
																																				}
																																			}
																																		} else {
																																			c.s8(g_flags + flag::GINBART_ANSWER_FLEW_TO_ME, 1);
																																		}
																																	} else {
																																		c.s8(g_flags + flag::GINBART_ANSWER_SPECIAL_NET, 1);
																																	}
																																} else {
																																	if (c.g8(g_flags + flag::GINBART_ASKED_WHY_IMPROPER)) {
																																		c.s8(g_dlgOption1, 13);
																																	} else {
																																		c.s8(g_dlgOption1, 11);
																																		c.s8(g_dlgOption2, 13);
																																	}
																																}
																															} else {
																																if (c.g8(g_flags + flag::GINBART_ASKED_DRAGONMASTERS_LINK)) {
																																	c.s8(g_dlgOption1, 13);
																																} else {
																																	c.s8(g_dlgOption1, 12);
																																	c.s8(g_dlgOption2, 13);
																																}
																															}
																														} else {
																															c.s8(g_flags + flag::GINBART_ASKED_DRAGONMASTERS_LINK, 1);
																														}
																													} else {
																														c.s8(g_flags + flag::GINBART_ASKED_WHY_IMPROPER, 1);
																													}
																												} else {
																													c.s8(g_dlgOption1, 8);
																													if (c.g8(g_flags + flag::GINBART_ANSWER_SUSI_INHERITED)) {
																														c.s8(g_dlgOption2, 9);
																													}
																													if (c.g8(g_flags + flag::GINBART_ANSWER_SUSI_BOUGHT)) {
																														c.s8(g_dlgOption2, 7);
																													}
																													if (!c.g8(g_flags + flag::GINBART_ANSWER_SUSI_INHERITED)) {
																														if (!c.g8(g_flags + flag::GINBART_ANSWER_SUSI_BOUGHT)) {
																															c.s8(g_dlgOption2, 7);
																															c.s8(g_dlgOption3, 9);
																														}
																													}
																												}
																											} else {
																												c.s8(g_dlgOption1, 8);
																												if (c.g8(g_flags + flag::GINBART_ANSWER_SUSI_INHERITED)) {
																													c.s8(g_dlgOption2, 10);
																												}
																												if (c.g8(g_flags + flag::GINBART_ANSWER_SUSI_CARVED)) {
																													c.s8(g_dlgOption2, 7);
																												}
																												if (!c.g8(g_flags + flag::GINBART_ANSWER_SUSI_INHERITED)) {
																													if (!c.g8(g_flags + flag::GINBART_ANSWER_SUSI_CARVED)) {
																														c.s8(g_dlgOption2, 7);
																														c.s8(g_dlgOption3, 10);
																													}
																												}
																											}
																										} else {
																											c.s8(g_flags + flag::GINBART_ANSWER_SUSI_INHERITED, 0);
																											c.s8(g_flags + flag::GINBART_ANSWER_SUSI_BOUGHT, 0);
																											c.s8(g_flags + flag::GINBART_ANSWER_SUSI_CARVED, 0);
																										}
																									} else {
																										c.s8(g_dlgOption1, 8);
																										if (c.g8(g_flags + flag::GINBART_ANSWER_SUSI_BOUGHT)) {
																											c.s8(g_dlgOption2, 10);
																										}
																										if (c.g8(g_flags + flag::GINBART_ANSWER_SUSI_CARVED)) {
																											c.s8(g_dlgOption2, 9);
																										}
																										if (!c.g8(g_flags + flag::GINBART_ANSWER_SUSI_BOUGHT)) {
																											if (!c.g8(g_flags + flag::GINBART_ANSWER_SUSI_CARVED)) {
																												c.s8(g_dlgOption2, 9);
																												c.s8(g_dlgOption3, 10);
																											}
																										}
																									}
																								} else {
																									c.s8(g_flags + flag::GINBART_ANSWER_SUSI_CARVED, 1);
																								}
																							} else {
																								c.s8(g_flags + flag::GINBART_ANSWER_SUSI_BOUGHT, 1);
																							}
																						} else {
																							c.s8(g_flags + flag::GINBART_ANSWER_SUSI_INHERITED, 1);
																						}
																					} else {
																						c.s8(g_flags + flag::GINBART_MET_WITH_MAOMI, 1);
																						c.s8(g_flags + flag::STALLMASTER_GREETED, 0);
																					}
																				} else {
																					if (c.g8(g_flags + flag::GOT_SUSI_CERTIFICATE)) {
																						c.s8(g_dlgNpcNode, 43);
																					} else {
																						c.s8(g_dlgNpcNode, 31);
																					}
																				}
																			} else {
																				c.s8(g_flags + flag::GINBART_ASKED_SUSI_ORIGIN, 1);
																			}
																		} else {
																			if (c.argB(6) == dlg::GINBART_AFTER_TIP) {
																				if (c.argB(4) != 1) {
																					if (c.argB(4) != 2) {
																						if (c.argB(4) != 3) {
																							if (c.argB(4) != 4) {
																								if (c.argB(4) != 5) {
																									if (c.argB(4) != 6) {
																										if (c.argB(4) != 7) {
																											if (c.argB(4) != 8) {
																												if (c.argB(4) != 9) {
																													if (c.argB(4) != 10) {
																														if (c.argB(4) != 11) {
																															if (c.argB(4) != 13) {
																																if (c.argB(4) != 14) {
																																	if (c.argB(4) != 15) {
																																		if (c.argB(4) == 16) {
																																			c.s8(g_flags + flag::SUSI_IN_GINBART_STABLE, 0);
																																		}
																																	} else {
																																		if (c.g8(g_flags + flag::SUSI_IN_GINBART_STABLE)) {
																																			c.s8(g_dlgOption1, 1);
																																			c.s8(g_dlgOption2, 2);
																																			c.s8(g_dlgOption3, 4);
																																		} else {
																																			c.s8(g_dlgOption1, 2);
																																			c.s8(g_dlgOption2, 3);
																																			c.s8(g_dlgOption3, 4);
																																		}
																																	}
																																} else {
																																	c.s8(g_flags + flag::HEARD_OF_LAKKASOOR, 1);
																																}
																															} else {
																																c.s8(g_flags + flag::REBELS_AT_TAVERN_TABLE, 1);
																															}
																														} else {
																															c.s8(g_flags + flag::GINBART_TOLD_TEMPLE_COUNT, 1);
																														}
																													} else {
																														c.s8(g_flags + flag::GINBART_TOLD_GEM_COUNT, 1);
																													}
																												} else {
																													if (c.g8(g_flags + flag::REBELS_AT_TAVERN_TABLE)) {
																														c.s8(g_dlgOption1, 28);
																														c.s8(g_dlgOption2, 29);
																														if (c.g8(g_flags + flag::ASKED_LECTURER_ABOUT_WILD_DRAGONS)) {
																															c.s8(g_dlgOption3, 31);
																														}
																													} else {
																														c.s8(g_dlgOption1, 28);
																														c.s8(g_dlgOption2, 29);
																														c.s8(g_dlgOption3, 30);
																														if (c.g8(g_flags + flag::ASKED_LECTURER_ABOUT_WILD_DRAGONS)) {
																															c.s8(g_dlgOption4, 31);
																														}
																													}
																												}
																											} else {
																												c.s8(g_dlgOption1, 11);
																												if (c.g8(g_flags + flag::FOUND_MANYANA_TEMPLE)) {
																													if (c.g8(g_flags + flag::TEMPLE_B_FOUND_UNSET)) {
																														if (c.g8(g_flags + flag::TEMPLE_C_FOUND_UNSET)) {
																															c.s8(g_dlgOption2, 25);
																														} else {
																															c.s8(g_dlgOption2, 26);
																														}
																													} else {
																														if (c.g8(g_flags + flag::TEMPLE_C_FOUND_UNSET)) {
																															c.s8(g_dlgOption2, 26);
																														} else {
																															c.s8(g_dlgOption2, 27);
																														}
																													}
																												} else {
																													if (c.g8(g_flags + flag::TEMPLE_C_FOUND_UNSET)) {
																														if (c.g8(g_flags + flag::TEMPLE_B_FOUND_UNSET)) {
																															c.s8(g_dlgOption2, 26);
																														} else {
																															c.s8(g_dlgOption2, 27);
																														}
																													} else {
																														c.s8(g_dlgOption2, 27);
																													}
																												}
																											}
																										} else {
																											c.s8(g_dlgOption1, 11);
																											if (c.g8(g_flags + flag::FOUND_MANYANA_TEMPLE)) {
																												if (c.g8(g_flags + flag::TEMPLE_B_FOUND_UNSET)) {
																													if (c.g8(g_flags + flag::TEMPLE_C_FOUND_UNSET)) {
																														c.s8(g_dlgOption2, 22);
																													} else {
																														c.s8(g_dlgOption2, 23);
																													}
																												} else {
																													if (c.g8(g_flags + flag::TEMPLE_C_FOUND_UNSET)) {
																														c.s8(g_dlgOption2, 23);
																													} else {
																														c.s8(g_dlgOption2, 24);
																													}
																												}
																											} else {
																												if (c.g8(g_flags + flag::TEMPLE_C_FOUND_UNSET)) {
																													if (c.g8(g_flags + flag::TEMPLE_B_FOUND_UNSET)) {
																														c.s8(g_dlgOption2, 23);
																													} else {
																														c.s8(g_dlgOption2, 24);
																													}
																												} else {
																													c.s8(g_dlgOption2, 24);
																												}
																											}
																										}
																									} else {
																										c.s8(g_dlgOption1, 11);
																										if (c.g8(g_flags + flag::HAS_STONE_OF_LAKKASOOR)) {
																											if (c.g8(g_flags + flag::HAS_TEMPLE_GEM_ROOM3A)) {
																												if (c.g8(g_flags + flag::HAS_TEMPLE_GEM_ROOM2B)) {
																													c.s8(g_dlgOption2, 19);
																												} else {
																													c.s8(g_dlgOption2, 20);
																												}
																											} else {
																												if (c.g8(g_flags + flag::HAS_TEMPLE_GEM_ROOM2B)) {
																													c.s8(g_dlgOption2, 20);
																												} else {
																													c.s8(g_dlgOption2, 21);
																												}
																											}
																										} else {
																											if (c.g8(g_flags + flag::HAS_TEMPLE_GEM_ROOM2B)) {
																												if (c.g8(g_flags + flag::HAS_TEMPLE_GEM_ROOM3A)) {
																													c.s8(g_dlgOption2, 20);
																												} else {
																													c.s8(g_dlgOption2, 21);
																												}
																											} else {
																												c.s8(g_dlgOption2, 21);
																											}
																										}
																									}
																								} else {
																									c.s8(g_dlgOption1, 11);
																									if (c.g8(g_flags + flag::HAS_STONE_OF_LAKKASOOR)) {
																										if (c.g8(g_flags + flag::HAS_TEMPLE_GEM_ROOM3A)) {
																											if (c.g8(g_flags + flag::HAS_TEMPLE_GEM_ROOM2B)) {
																												c.s8(g_dlgOption2, 16);
																											} else {
																												c.s8(g_dlgOption2, 17);
																											}
																										} else {
																											if (c.g8(g_flags + flag::HAS_TEMPLE_GEM_ROOM2B)) {
																												c.s8(g_dlgOption2, 17);
																											} else {
																												c.s8(g_dlgOption2, 18);
																											}
																										}
																									} else {
																										if (c.g8(g_flags + flag::HAS_TEMPLE_GEM_ROOM2B)) {
																											if (c.g8(g_flags + flag::HAS_TEMPLE_GEM_ROOM3A)) {
																												c.s8(g_dlgOption2, 17);
																											} else {
																												c.s8(g_dlgOption2, 18);
																											}
																										} else {
																											c.s8(g_dlgOption2, 18);
																										}
																									}
																								}
																							} else {
																								c.s8(g_flags + flag::GINBART_SHOWN_MIRRORS, 1);
																							}
																						} else {
																							c.s8(g_flags + flag::SUSI_IN_GINBART_STABLE, 1);
																						}
																					} else {
																						c.s8(g_dlgOption1, 11);
																						if (c.g8(g_flags + flag::GINBART_SHOWN_MIRRORS)) {
																							c.s8(g_dlgOption2, 14);
																						} else {
																							if (c.g8(g_flags + flag::HAS_MAGIC_MIRRORS)) {
																								c.s8(g_dlgOption2, 15);
																							} else {
																								if (c.g8(g_flags + flag::GINBART_TOLD_GEM_COUNT)) {
																									c.s8(g_dlgOption2, 7);
																								} else {
																									if (c.g8(g_flags + flag::GINBART_GEM_PROBLEM_TOPIC_UNSET)) {
																										c.s8(g_dlgOption2, 8);
																									} else {
																										if (c.g8(g_flags + flag::GINBART_TOLD_TEMPLE_COUNT)) {
																											c.s8(g_dlgOption2, 9);
																										} else {
																											if (c.g8(g_flags + flag::GINBART_TEMPLE_PROBLEM_TOPIC_UNSET)) {
																												c.s8(g_dlgOption2, 10);
																											} else {
																												c.s8(g_dlgOption2, 12);
																											}
																										}
																									}
																								}
																							}
																						}
																					}
																				} else {
																					c.s8(g_flags + flag::GINBART_DLG67_GREETED, 1);
																					c.s8(g_flags + flag::GINBART_MET_WITH_MAOMI, 0);
																					if (c.g8(g_flags + flag::SUSI_IN_GINBART_STABLE)) {
																						c.s8(g_dlgOption1, 1);
																						c.s8(g_dlgOption2, 2);
																						c.s8(g_dlgOption3, 4);
																					} else {
																						c.s8(g_dlgOption1, 2);
																						c.s8(g_dlgOption2, 3);
																						c.s8(g_dlgOption3, 4);
																					}
																				}
																			} else {
																				if (c.argB(6) != dlg::DRAKKEN_MARCHING_ORDERS) {
																					if (c.argB(6) == dlg::REMGUR) {
																						if (c.argB(4) != 1) {
																							if (c.argB(4) != 2) {
																								if (c.argB(4) != 3) {
																									if (c.argB(4) != 4) {
																										if (c.argB(4) != 5) {
																											if (c.argB(4) != 6) {
																												if (c.argB(4) != 7) {
																													if (c.argB(4) == 8) {
																														c.s8(g_flags + flag::SUSI_LEFT_WITH_REMGUR, 1);
																													}
																												} else {
																													c.s8(g_flags + flag::SUSI_LEFT_WITH_REMGUR, 0);
																												}
																											} else {
																												c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x17))); // DialogAskForItem
																												if (c.g8(g_dlgChosenItem) != item::MONEY) {
																													if (c.g8(g_dlgChosenItem) != item::MONEY) {
																														c.s8(g_dlgNpcNode, 26);
																													} else {
																														if (c.g8(g_flags + flag::MONEY_FOLINT) >= 7) {
																															c.s8(g_dlgNpcNode, 26);
																														} else {
																															c.s8(g_dlgNpcNode, 24);
																														}
																													}
																												} else {
																													if (c.g8(g_flags + flag::MONEY_FOLINT) <= 6) {
																														c.s8(g_dlgNpcNode, 24);
																													} else {
																														c.s8(g_dlgNpcNode, 25);
																														c.s8(g_flags + flag::MONEY_FOLINT, (uint8_t)(c.g8(g_flags + flag::MONEY_FOLINT) - 7));
																													}
																												}
																											}
																										} else {
																											c.s8(g_flags + flag::ROOM30_KEEPER_DEMANDED_DRAGON_PARKING, 1);
																										}
																									} else {
																										c.s8(g_flags + flag::ROOM30_KEEPER_INSULTED_BLACKLIST, 1);
																									}
																								} else {
																									c.s8(g_flags + flag::ROOM30_KEEPER_QUARRELED, 1);
																								}
																							} else {
																								c.s8(g_flags + flag::ROOM30_KEEPER_GREETED, 1);
																							}
																						} else {
																							c.s8(g_flags + flag::ROOM30_KEEPER_GREETED_WITH_DRAGON, 1);
																						}
																					} else {
																						if (c.argB(6) == dlg::ALINA) {
																							if (c.argB(4) != 1) {
																								if (c.argB(4) != 2) {
																									if (c.argB(4) != 3) {
																										if (c.argB(4) != 4) {
																											if (c.argB(4) != 5) {
																												if (c.argB(4) != 6) {
																													if (c.argB(4) != 7) {
																														if (c.argB(4) != 8) {
																															if (c.argB(4) != 9) {
																																if (c.argB(4) != 10) {
																																	if (c.argB(4) != 11) {
																																		if (c.argB(4) != 12) {
																																			if (c.argB(4) != 13) {
																																				if (c.argB(4) != 14) {
																																					if (c.argB(4) != 15) {
																																						if (c.argB(4) == 17) {
																																							c.s8(g_flags + flag::ALINA_COMMON_GROUND, 1);
																																						}
																																					} else {
																																						c.s8(g_flags + flag::ASKED_ALINA_SENT_TO_DESERT, 1);
																																					}
																																				} else {
																																					if (c.g8(g_flags + flag::ALINA_COMPLIMENTED)) {
																																						if (c.g8(g_flags + flag::HEARD_ALINA_SICK_MULLOOH_STORY)) {
																																							c.s8(g_dlgOption1, 29);
																																							c.s8(g_dlgOption2, 30);
																																						} else {
																																							c.s8(g_dlgOption1, 30);
																																						}
																																					} else {
																																						if (c.g8(g_flags + flag::HEARD_ALINA_SICK_MULLOOH_STORY)) {
																																							c.s8(g_dlgOption1, 1);
																																							c.s8(g_dlgOption2, 29);
																																							c.s8(g_dlgOption3, 30);
																																						} else {
																																							c.s8(g_dlgOption1, 1);
																																							c.s8(g_dlgOption2, 30);
																																						}
																																					}
																																				}
																																			} else {
																																				c.s8(g_flags + flag::ALINA_IMPRESSED, 1);
																																			}
																																		} else {
																																			c.s8(g_flags + flag::ALINA_JOKE_REVEALED, 1);
																																			c.s8(g_flags + flag::ALINA_IMPRESSED, 1);
																																		}
																																	} else {
																																		if (c.g8(g_flags + flag::TOLD_ALINA_BIG_HERO)) {
																																			c.s8(g_dlgNpcNode, 23);
																																		} else {
																																			c.s8(g_dlgNpcNode, 24);
																																		}
																																	}
																																} else {
																																	c.s8(g_flags + flag::ALINA_MAOMI_DISCUSSED, 1);
																																	c.s8(g_flags + flag::ALINA_MAOMI_NOT_YET_DISCUSSED, 0);
																																}
																															} else {
																																if (c.g8(g_flags + flag::TOLD_ALINA_BIG_HERO)) {
																																	c.s8(g_dlgNpcNode, 20);
																																} else {
																																	c.s8(g_dlgNpcNode, 21);
																																}
																															}
																														} else {
																															if (c.g8(g_flags + flag::TOLD_ALINA_BIG_HERO)) {
																																c.s8(g_dlgNpcNode, 17);
																															} else {
																																c.s8(g_dlgNpcNode, 18);
																															}
																														}
																													} else {
																														c.s8(g_flags + flag::TOLD_ALINA_POOR_WRETCH, 1);
																													}
																												} else {
																													c.s8(g_flags + flag::TOLD_ALINA_BIG_HERO, 1);
																												}
																											} else {
																												if (c.g8(g_flags + flag::ALINA_JOKE_REVEALED)) {
																													c.s8(g_dlgOption1, 6);
																												} else {
																													c.s8(g_dlgOption1, 6);
																													c.s8(g_dlgOption2, 7);
																												}
																											}
																										} else {
																											c.s8(g_flags + flag::ALINA_NO_MULLOOH_LEFT_D0, 1);
																											c.s8(g_flags + flag::ALINA_NO_MULLOOH_LEFT_D1, 1);
																										}
																									} else {
																										c.s8(g_flags + flag::ALINA_COMPLIMENTED, 1);
																									}
																								} else {
																									c.s8(g_flags + flag::ALINA_COMPLIMENTED, 0);
																								}
																							} else {
																								c.s8(g_flags + flag::MET_ALINA, 1);
																							}
																						} else {
																							if (c.argB(6) == dlg::MAJULIE_FIRST_MEETING) {
																								if (c.argB(4) != 1) {
																									if (c.argB(4) != 2) {
																										if (c.argB(4) != 3) {
																											if (c.argB(4) != 4) {
																												if (c.argB(4) != 5) {
																													if (c.argB(4) != 6) {
																														if (c.argB(4) != 7) {
																															if (c.argB(4) != 8) {
																																if (c.argB(4) != 9) {
																																	if (c.argB(4) != 10) {
																																		if (c.argB(4) != 11) {
																																			if (c.argB(4) != 12) {
																																				if (c.argB(4) == 13) {
																																					if (c.g8(g_flags + flag::HAENDLERIN_GAVE_BOWL)) {
																																						c.s8(g_dlgOption1, 40);
																																					} else {
																																						c.s8(g_dlgOption1, 38);
																																						c.s8(g_dlgOption1, 40);
																																					}
																																				}
																																			} else {
																																				c.s8(g_flags + flag::MAJULIE_MENTIONED_STRANGER, 1);
																																			}
																																		} else {
																																			c.callFar(19, 0x7503, Args().w(item::BOWL).w(0x4).w(0x98).w(0xC1).w(0x9).w(0xAF).w(0xB7F0).w(0x0)); // DialogReceiveItem
																																			c.s8(g_flags + flag::HAENDLERIN_GAVE_BOWL, 1);
																																			c.s8(g_flags + flag::MONEY_FOLINT, (uint8_t)(c.g8(g_flags + flag::MONEY_FOLINT) - 10));
																																		}
																																	} else {
																																		c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x15))); // DialogAskForItem
																																		if (c.g8(g_dlgChosenItem) != item::MONEY) {
																																			if (c.g8(g_dlgChosenItem) == item::MONEY) {
																																				if (c.g8(g_flags + flag::MONEY_FOLINT) < 10) {
																																					c.s8(g_dlgNpcNode, 37);
																																				}
																																			}
																																			if (c.g8(g_dlgChosenItem) != item::MONEY) {
																																				c.s8(g_dlgNpcNode, 38);
																																			}
																																		} else {
																																			if (c.g8(g_flags + flag::MONEY_FOLINT) <= 9) {
																																				c.s8(g_dlgNpcNode, 37);
																																			} else {
																																				c.s8(g_dlgNpcNode, 36);
																																			}
																																		}
																																	}
																																} else {
																																	c.s8(g_flags + flag::DLG73_EV9_DONE_UNUSED, 1);
																																}
																															} else {
																																c.callFar(19, 0x7503, Args().w(item::MAP_NW).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // DialogReceiveItem
																																c.s8(g_flags + flag::GOT_MAP_NW_VELDOOR, 1);
																															}
																														} else {
																															c.s8(g_flags + flag::ASKED_HAENDLERIN_LAKKASOOR, 1);
																														}
																													} else {
																														if (c.g8(g_flags + flag::GOT_MAP_NW_VELDOOR)) {
																															c.s8(g_dlgOption1, 25);
																														} else {
																															if (c.g8(g_flags + flag::HAENDLERIN_SUSPECTS_SPY)) {
																																c.s8(g_dlgOption1, 24);
																																c.s8(g_dlgOption2, 25);
																															} else {
																																c.s8(g_dlgOption1, 49);
																															}
																														}
																													}
																												} else {
																													c.s8(g_flags + flag::HAENDLERIN_SUSPECTS_SPY, 1);
																												}
																											} else {
																												c.s8(g_flags + flag::ADMIRED_HAENDLERIN, 1);
																											}
																										} else {
																											if (c.g8(g_flags + flag::ADMIRED_HAENDLERIN)) {
																												if (c.g8(g_flags + flag::HAENDLERIN_GAVE_BOWL)) {
																													c.s8(g_dlgOption1, 4);
																													c.s8(g_dlgOption2, 7);
																												} else {
																													c.s8(g_dlgOption1, 5);
																													c.s8(g_dlgOption2, 7);
																													c.s8(g_dlgOption3, 38);
																												}
																											} else {
																												if (c.g8(g_flags + flag::HAENDLERIN_GAVE_BOWL)) {
																													c.s8(g_dlgOption1, 4);
																													c.s8(g_dlgOption2, 7);
																													c.s8(g_dlgOption3, 5);
																												} else {
																													c.s8(g_dlgOption1, 5);
																													c.s8(g_dlgOption2, 6);
																													c.s8(g_dlgOption3, 7);
																													c.s8(g_dlgOption4, 38);
																												}
																											}
																										}
																									} else {
																										c.s8(g_flags + flag::HAENDLERIN_MET_AS_STRANGER, 0);
																										c.s8(g_flags + flag::HAENDLERIN_KNOWS_NAME, 1);
																										if (c.g8(g_flags + flag::HAENDLERIN_GAVE_BOWL)) {
																											c.s8(g_dlgOption1, 4);
																											c.s8(g_dlgOption2, 6);
																											c.s8(g_dlgOption3, 7);
																										} else {
																											c.s8(g_dlgOption1, 4);
																											c.s8(g_dlgOption2, 6);
																											c.s8(g_dlgOption3, 7);
																											c.s8(g_dlgOption4, 38);
																										}
																									}
																								} else {
																									c.s8(g_flags + flag::HAENDLERIN_MET_AS_STRANGER, 1);
																								}
																							} else {
																								if (c.argB(6) == dlg::MAJULIE_LAKKASOOR) {
																									if (c.argB(4) != 1) {
																										if (c.argB(4) != 2) {
																											if (c.argB(4) != 3) {
																												if (c.argB(4) != 4) {
																													if (c.argB(4) != 5) {
																														if (c.argB(4) != 6) {
																															if (c.argB(4) != 7) {
																																if (c.argB(4) != 8) {
																																	if (c.argB(4) != 9) {
																																		if (c.argB(4) != 10) {
																																			if (c.argB(4) != 11) {
																																				if (c.argB(4) != 12) {
																																					if (c.argB(4) != 13) {
																																						if (c.argB(4) != 14) {
																																							if (c.argB(4) != 15) {
																																								if (c.argB(4) != 16) {
																																									if (c.argB(4) == 17) {
																																										c.s8(g_flags + flag::KNOWS_NAME_MINDHOOR, 1);
																																									}
																																								} else {
																																									if (c.g8(g_flags + flag::UNUSED_MAJULIE_1A0)) {
																																										c.s8(g_dlgOption1, 37);
																																									} else {
																																										c.s8(g_dlgOption1, 9);
																																										c.s8(g_dlgOption2, 10);
																																									}
																																								}
																																							} else {
																																								c.s8(g_flags + flag::MAJULIE_TOLD_OF_MIRROR_SELLER, 1);
																																							}
																																						} else {
																																							if (c.g8(g_flags + flag::UNUSED_MAJULIE_1A0)) {
																																								c.s8(g_dlgOption1, 36);
																																								c.s8(g_dlgOption2, 37);
																																							} else {
																																								c.s8(g_dlgOption1, 36);
																																							}
																																						}
																																					} else {
																																						if (c.g8(g_flags + flag::MAJULIE_MENTIONED_STRANGER)) {
																																							c.s8(g_dlgOption1, 32);
																																							c.s8(g_dlgOption2, 33);
																																							c.s8(g_dlgOption3, 34);
																																							c.s8(g_dlgOption4, 35);
																																						} else {
																																							c.s8(g_dlgOption1, 32);
																																							c.s8(g_dlgOption2, 33);
																																							c.s8(g_dlgOption3, 35);
																																						}
																																						c.s8(g_flags + flag::MAJULIE_DEAL_CLOSED, 1);
																																					}
																																				} else {
																																					if (c.g8(g_flags + flag::MAJULIE_MENTIONED_STRANGER)) {
																																						c.s8(g_dlgOption1, 32);
																																						c.s8(g_dlgOption2, 33);
																																						c.s8(g_dlgOption3, 34);
																																						c.s8(g_dlgOption4, 35);
																																					} else {
																																						c.s8(g_dlgOption1, 32);
																																						c.s8(g_dlgOption2, 33);
																																						c.s8(g_dlgOption3, 35);
																																					}
																																				}
																																			} else {
																																				c.callFar(19, 0x7503, Args().w(item::MONEY).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // DialogReceiveItem
																																				if (c.g8(g_flags + flag::MAJULIE_CUP_PRICE_60)) {
																																					c.s8(g_flags + flag::MONEY_FOLINT, (uint8_t)(c.g8(g_flags + flag::MONEY_FOLINT) + 60));
																																				} else {
																																					if (c.g8(g_flags + flag::MAJULIE_CUP_PRICE_80)) {
																																						c.s8(g_flags + flag::MONEY_FOLINT, (uint8_t)(c.g8(g_flags + flag::MONEY_FOLINT) + 80));
																																					} else {
																																						c.s8(g_flags + flag::MONEY_FOLINT, (uint8_t)(c.g8(g_flags + flag::MONEY_FOLINT) + 100));
																																					}
																																				}
																																				c.callFar(22, 0x0849, Args().w(item::CHALICE)); // InventoryRemove
																																				c.callFar(22, 0x0508, Args()); // HotspotsEnable
																																				c.s8(g_flags + flag::HAS_TEMPLE_RELIC_CHALICE, 0);
																																				c.s8(g_flags + flag::SOLD_GOLD_CUP_TO_MAJULIE, 1);
																																			}
																																		} else {
																																			c.s8(g_flags + flag::MAJULIE_CUP_PRICE_100_ASKED, 1);
																																		}
																																	} else {
																																		c.s8(g_flags + flag::MAJULIE_CUP_PRICE_80, 1);
																																	}
																																} else {
																																	c.s8(g_flags + flag::MAJULIE_CUP_PRICE_60, 1);
																																}
																															} else {
																																c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x15))); // DialogAskForItem
																																if (c.g8(g_dlgChosenItem) != item::CHALICE) {
																																	c.s8(g_dlgNpcNode, 18);
																																} else {
																																	c.s8(g_dlgNpcNode, 17);
																																}
																															}
																														} else {
																															if (c.g8(g_flags + flag::HAS_STONE_OF_LAKKASOOR)) {
																																c.s8(g_dlgOption1, 18);
																																c.s8(g_dlgOption2, 19);
																															} else {
																																c.s8(g_dlgOption1, 19);
																															}
																														}
																													} else {
																														if (c.g8(g_flags + flag::HAS_STONE_OF_LAKKASOOR)) {
																															c.s8(g_dlgOption1, 13);
																															c.s8(g_dlgOption2, 14);
																															c.s8(g_dlgOption3, 15);
																														} else {
																															c.s8(g_dlgOption1, 13);
																															c.s8(g_dlgOption2, 15);
																														}
																													}
																												} else {
																													if (c.g8(g_flags + flag::FOUND_MANYANA_TEMPLE)) {
																														c.s8(g_dlgOption1, 11);
																														c.s8(g_dlgOption2, 12);
																														c.s8(g_dlgOption3, 15);
																													} else {
																														c.s8(g_dlgOption1, 11);
																														c.s8(g_dlgOption2, 15);
																													}
																												}
																											} else {
																												if (c.g8(g_flags + flag::FOUND_MANYANA_TEMPLE)) {
																													c.s8(g_dlgOption1, 7);
																													c.s8(g_dlgOption2, 8);
																												} else {
																													c.s8(g_dlgOption1, 7);
																												}
																											}
																										} else {
																											if (c.g8(g_flags + flag::MAJULIE_TOLD_OF_MIRROR_SELLER)) {
																												c.s8(g_dlgOption1, 51);
																												c.s8(g_dlgOption2, 52);
																											} else {
																												if (c.g8(g_flags + flag::MAJULIE_MENTIONED_STRANGER)) {
																													c.s8(g_dlgOption1, 32);
																													c.s8(g_dlgOption2, 33);
																													c.s8(g_dlgOption3, 34);
																													c.s8(g_dlgOption4, 35);
																												} else {
																													c.s8(g_dlgOption1, 32);
																													c.s8(g_dlgOption2, 33);
																													c.s8(g_dlgOption3, 35);
																												}
																											}
																										}
																									} else {
																										c.s8(g_flags + flag::MAJULIE_DLG74_STARTED, 1);
																									}
																								} else {
																									if (c.argB(6) == dlg::ZEP) {
																										if (c.argB(4) != 1) {
																											if (c.argB(4) != 2) {
																												if (c.argB(4) != 3) {
																													if (c.argB(4) != 4) {
																														if (c.argB(4) != 5) {
																															if (c.argB(4) != 6) {
																																if (c.argB(4) != 7) {
																																	if (c.argB(4) != 8) {
																																		if (c.argB(4) == 9) {
																																			c.s8(g_flags + flag::ZEP_SENT_HERO_TO_SEARCH, 1);
																																			c.s8(g_flags + flag::ZEP_MENTIONED_AIR_BEAN, 0);
																																		} else {
																																			if (c.argB(4) != 10) {
																																				if (c.argB(4) != 11) {
																																					if (c.argB(4) == 12) {
																																						if (c.g8(g_flags + flag::SURFACED_FROM_LAKE_DIVE)) {
																																							c.s8(g_dlgOption1, 30);
																																						} else {
																																							c.s8(g_dlgOption1, 22);
																																							c.s8(g_dlgOption2, 23);
																																							c.s8(g_dlgOption3, 24);
																																							c.s8(g_dlgOption4, 25);
																																						}
																																					}
																																				} else {
																																					c.s8(g_flags + flag::ZEP_SAID_TRY_AIR_BEAN, 1);
																																				}
																																			} else {
																																				c.s8(g_flags + flag::ZEP_SENT_HERO_TO_SEARCH, 1);
																																				c.s8(g_flags + flag::ZEP_MENTIONED_AIR_BEAN, 0);
																																			}
																																		}
																																	} else {
																																		c.s8(g_flags + flag::PICKED_SNARE_PLANT_BEAD, 0);
																																		c.s8(g_flags + flag::AIR_BEAN_IDENTIFIED, 1);
																																	}
																																} else {
																																	c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x18))); // DialogAskForItem
																																	if (c.g8(g_dlgChosenItem) != item::PELLETS) {
																																		c.s8(g_dlgNpcNode, 44);
																																	} else {
																																		c.s8(g_dlgNpcNode, 43);
																																	}
																																}
																															} else {
																																if (c.g8(g_flags + flag::PICKED_SNARE_PLANT_BEAD)) {
																																	c.s8(g_dlgOption3, 53);
																																}
																																c.s8(g_dlgOption1, 51);
																																c.s8(g_dlgOption2, 52);
																															}
																														} else {
																															c.s8(g_flags + flag::ZEP_TOLD_OF_SECRET_TRICK, 1);
																															c.s8(g_flags + flag::SURFACED_FROM_LAKE_DIVE, 0);
																														}
																													} else {
																														c.s8(g_flags + flag::ZEP_MENTIONED_AIR_BEAN, 1);
																													}
																												} else {
																													c.s8(g_flags + flag::ASKED_ZEP_ABOUT_MINDHOOR, 1);
																												}
																											} else {
																												c.s8(g_dlgOption1, 2);
																												c.s8(g_dlgOption2, 3);
																												if (c.g8(g_flags + flag::ASKED_ZEP_ABOUT_MINDHOOR)) {
																													if (c.g8(g_flags + flag::SURFACED_FROM_LAKE_DIVE)) {
																														c.s8(g_dlgOption3, 30);
																													}
																												}
																											}
																										} else {
																											c.s8(g_flags + flag::MET_ZEP, 1);
																										}
																									} else {
																										if (c.argB(6) == dlg::MAOMI_SEKAMIDOOR_CONFESSION) {
																											if (c.argB(4) == 1) {
																												c.s8(g_flags + flag::GUSMAR_APPEARED, 1);
																												c.s8(g_flags + flag::GUSMAR_PRESENT, 1);
																												defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TALK_TO, 0x0}}, codeStr(c, SEG, 0x04AE), 0x1F, 0x1, {0x14C, 0xFC, 0x178, 0x15D}, c.g8(g_flags + flag::GUSMAR_PRESENT), {0x11B, 0x166}, 0x77); // "Gusmar"
																												seqSetup1(c, {0x10B, 0xDD}, resource(9, 4265080), 0x6, 0x0, 0x1, {0x147, 0xFA}, 0x3, resource(1, 1996311), 0x0, 0x0, 0x0, 0x1);
																												c.callFar(5, 0x20CE, Args().w(0x858).w(0xC2DC)); // LoadMask
																											}
																										} else {
																											if (c.argB(6) == dlg::INTERCOM) {
																												if (c.argB(4) != 1) {
																													if (c.argB(4) != 2) {
																														if (c.argB(4) != 3) {
																															if (c.argB(4) != 4) {
																																if (c.argB(4) != 5) {
																																	if (c.argB(4) != 6) {
																																		if (c.argB(4) == 7) {
																																			c.s8(g_flags + flag::FUEL_LEAK_ALARM_RAISED, 1);
																																			c.s8(g_flags + flag::ROOM3C_OFFICER_AT_DESK, 0);
																																			c.s8(g_flags + flag::INTERCOM_CAPTAIN_RUSE_BURNED, 1);
																																		}
																																	} else {
																																		c.s8(g_flags + flag::INTERCOM_CAPTAIN_RUSE_TRIED, 0);
																																		c.s8(g_flags + flag::INTERCOM_CAPTAIN_RUSE_BURNED, 1);
																																	}
																																} else {
																																	if (c.g8(g_flags + flag::INTERCOM_CAPTAIN_RUSE_BURNED)) {
																																		c.s8(g_dlgNpcNode, 11);
																																	} else {
																																		if (c.g8(g_flags + flag::INTERCOM_CAPTAIN_RUSE_TRIED)) {
																																			c.s8(g_dlgNpcNode, 14);
																																		} else {
																																			c.s8(g_dlgNpcNode, 12);
																																			c.s8(g_flags + flag::INTERCOM_CAPTAIN_RUSE_TRIED, 1);
																																		}
																																	}
																																}
																															} else {
																																c.s8(g_flags + flag::INTERCOM_COLLABORATOR_RUSE_TRIED, 0);
																																c.s8(g_flags + flag::INTERCOM_COLLABORATOR_RUSE_BURNED, 1);
																															}
																														} else {
																															c.s8(g_flags + flag::INTERCOM_COMMANDER_RUSE_TRIED, 0);
																															c.s8(g_flags + flag::INTERCOM_COMMANDER_RUSE_BURNED, 1);
																														}
																													} else {
																														if (c.g8(g_flags + flag::INTERCOM_COLLABORATOR_RUSE_BURNED)) {
																															c.s8(g_dlgNpcNode, 11);
																														} else {
																															if (c.g8(g_flags + flag::INTERCOM_COLLABORATOR_RUSE_TRIED)) {
																																c.s8(g_dlgNpcNode, 13);
																															} else {
																																c.s8(g_dlgNpcNode, 12);
																																c.s8(g_flags + flag::INTERCOM_COLLABORATOR_RUSE_TRIED, 1);
																															}
																														}
																													}
																												} else {
																													if (c.g8(g_flags + flag::INTERCOM_COMMANDER_RUSE_BURNED)) {
																														c.s8(g_dlgNpcNode, 11);
																													} else {
																														if (c.g8(g_flags + flag::INTERCOM_COMMANDER_RUSE_TRIED)) {
																															c.s8(g_dlgNpcNode, 10);
																														} else {
																															c.s8(g_dlgNpcNode, 9);
																															c.s8(g_flags + flag::INTERCOM_COMMANDER_RUSE_TRIED, 1);
																														}
																													}
																												}
																											} else {
																												if (c.argB(6) != dlg::SEKAMIDOOR_LIGHT_BEAM) {
																													if (c.argB(6) != dlg::DRAKKEN_AMBUSH) {
																														if (c.argB(6) == dlg::DOLMONAR_LECTURE) {
																															if (c.argB(4) == 1) {
																																seqSetup1(c, {0xF, 0x2B}, resource(6, 6261894), 0x5, 0x0, 0x1, {0x1C, 0x60}, 0x9, resource(1, 1673073), 0x0, 0x0, 0x0, 0x1);
																																setObjectStates(c, {0x8, 0x1, 0x1}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0});
																															}
																														}
																													} else {
																														if (c.argB(4) == 1) {
																															c.s8(g_leaveRoom, 1);
																															c.s8(g_flags + flag::ROOM22_ESCAPE_CUTSCENE_PENDING, 1);
																															c.s8(g_room, room::R22_MAN_AT_TABLE);
																														}
																													}
																												} else {
																													if (c.argB(4) == 1) {
																														c.s8(g_flags + flag::SAW_LIGHTBEAM_ON_STATUE, 1);
																													}
																												}
																											}
																										}
																									}
																								}
																							}
																						}
																					}
																				} else {
																					if (c.argB(4) != 1) {
																						if (c.argB(4) == 2) {
																							c.s8(g_leaveRoom, 1);
																							c.s8(g_room, room::R17_SOLDIERS_DEPARTURE);
																							c.s8(g_flags + flag::ROOM17_ARRESTED_SCENE_PENDING, 1);
																						}
																					} else {
																						c.s8(g_leaveRoom, 1);
																						c.s8(g_room, room::R0D_CELL_102);
																						c.s8(g_flags + flag::HERO_ARRESTED_PENDING_CELL, 1);
																						c.s8(g_chapter, 6);
																					}
																				}
																			}
																		}
																	}
																}
															}
														}
													}
												}
											} else {
												if (c.argB(4) != 1) {
													if (c.argB(4) != 2) {
														if (c.argB(4) == 3) {
															c.s8(g_flags + flag::SUSI_IN_GINBART_STABLE, 1);
														}
													} else {
														c.s8(g_flags + flag::STALLMASTER_GREETED, 0);
														c.s8(g_flags + flag::SUSI_IN_GINBART_STABLE, 0);
													}
												} else {
													c.s8(g_flags + flag::GINBART_STABLE_FEE_SETTLED, 1);
												}
											}
										}
									} else {
										if (c.argB(4) != 1) {
											if (c.argB(4) != 2) {
												if (c.argB(4) != 3) {
													if (c.argB(4) != 4) {
														if (c.argB(4) == 5) {
															c.s8(g_flags + flag::JOSBAOL_TOLD_ABOUT_MAOMI, 1);
														}
													} else {
														c.callFar(19, 0x7503, Args().w(item::MAP_SE).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // DialogReceiveItem
														c.s8(g_flags + flag::GOT_MAP_BERG_WOLKENHEIM, 1);
													}
												} else {
													c.s8(g_flags + flag::JOSBAOL_LEFT_LATER, 1);
													c.s8(g_flags + flag::JOSBAOL_LEFT_EARLY, 0);
												}
											} else {
												c.s8(g_flags + flag::JOSBAOL_LEFT_EARLY, 1);
											}
										} else {
											c.s8(g_flags + flag::ROOM2A_JOSBAOL_ARRIVAL_PENDING, 0);
											c.s8(g_flags + flag::MET_JOSBAOL, 1);
										}
									}
								} else {
									if (c.argB(4) == 1) {
										c.s8(g_leaveRoom, 1);
										c.s8(g_room, room::R0D_CELL_102);
										c.s8(g_flags + flag::HERO_ARRESTED_PENDING_CELL, 1);
										c.s8(g_chapter, 5);
									}
								}
							} else {
								if (c.argB(4) == 2) {
									c.s8(g_flags + flag::DLG48_ESCAPE_TRICK_EVENT, 1);
									seqSetup1(c, {0x0, 0x0}, resource(6, 3929454), 0x0, 0x2, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x1);
									setObjectStates(c, {c.g8(g_dialogNpcObj), 0x1, 0x1}, {0x8, 0x1, 0x1}, {0x9, 0x1, 0x1});
									c.s8(g_leaveRoom, 1);
									c.s8(g_room, room::R1B_MOUNTAIN_LAKE);
									c.s8(g_flags + flag::ROOM1B_ARRIVAL_SEQ_PENDING, 1);
									c.s8(g_flags + flag::ROOM17_ARRESTED_SCENE_PENDING, 0);
								}
							}
						}
					} else {
						if (c.argB(4) != 1) {
							if (c.argB(4) == 2) {
								c.callFar(19, 0x7503, Args().w(item::MONEY).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // DialogReceiveItem
								c.s8(g_flags + flag::MONEY_FOLINT, (uint8_t)(c.g8(g_flags + flag::MONEY_FOLINT) + 20));
								c.s8(g_flags + flag::BROTHERS_PAID_PIE_REWARD, 1);
							}
						} else {
							c.callFar(19, 0x7503, Args().w(item::MONEY).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // DialogReceiveItem
							c.s8(g_flags + flag::MONEY_FOLINT, (uint8_t)(c.g8(g_flags + flag::MONEY_FOLINT) + 25));
							c.s8(g_flags + flag::BROTHERS_PAID_PIE_REWARD, 1);
						}
					}
				} else {
					if (c.argB(4) != 1) {
						if (c.argB(4) == 2) {
							c.s8(g_flags + flag::BROTHERS_GAVE_PIE_ADVANCE, 1);
						}
					} else {
						c.callFar(19, 0x7503, Args().w(item::MONEY).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // DialogReceiveItem
						c.s8(g_flags + flag::MONEY_FOLINT, (uint8_t)(c.g8(g_flags + flag::MONEY_FOLINT) + 5));
					}
				}
			} else {
				if (c.argB(4) == 1) {
					c.s8(g_flags + flag::BROTHERS_HIRED_HERO_VS_QUALBERT, 1);
				}
			}
		}
	}
}

// procedure DialogEvents2   (19:2589), derived by tools/derive_setup.py
void DialogEvents2(Ctx &c) {
	if (c.argB(6) != dlg::PLATFORM_GUARD) {
		if (c.argB(6) != dlg::BALKOPP) {
			if (c.argB(6) == dlg::DRAKKEN_OFFICER) {
				if (c.argB(4) != 1) {
					if (c.argB(4) != 2) {
						if (c.argB(4) != 3) {
							if (c.argB(4) != 4) {
								if (c.argB(4) != 5) {
									if (c.argB(4) != 6) {
										if (c.argB(4) != 7) {
											if (c.argB(4) == 8) {
												c.s8(g_flags + flag::DRAKKEN_OFFICER_PROVOKED_ONCE, 1);
												c.s8(g_flags + flag::DRAGON_AT_PLATFORM, 1);
												c.s8(g_flags + flag::DRAKKEN_OFFICER_DIALOG_ENDED, 1);
											}
										} else {
											c.s8(g_flags + flag::GAME_OVER, 1);
											seqSetup1(c, {0x0, 0x0}, resource(6, 326943), 0x0, 0x4, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
											setSoundCue(c, 0x1, 0x1, 0x1, 0x0, 0x0);
											c.s8(g_chapter, 15);
										}
									} else {
										c.s8(g_leaveRoom, 1);
										c.s8(g_room, room::R07_GUARD_HUT_PLATFORM);
										c.s8(g_flags + flag::DRAKKEN_OFFICER_SENT_HERO_AWAY, 1);
										c.s8(g_flags + flag::DRAGON_AT_PLATFORM, 1);
										c.s8(g_flags + flag::DRAKKEN_OFFICER_DIALOG_ENDED, 1);
									}
								} else {
									c.s8(g_flags + flag::DRAKKEN_OFFICER_DEFIED, 1);
								}
							} else {
								c.s8(g_flags + flag::DRAKKEN_OFFICER_INSULTED, 1);
							}
						} else {
							c.s8(g_flags + flag::DRAKKEN_OFFICER_PROVOKED_ONCE, 1);
						}
					} else {
						c.s8(g_leaveRoom, 1);
						c.s8(g_room, room::R07_GUARD_HUT_PLATFORM);
						c.s8(g_flags + flag::DRAKKEN_OFFICER_SENT_HERO_AWAY, 1);
						c.s8(g_flags + flag::DRAGON_AT_PLATFORM, 1);
						c.s8(g_flags + flag::DRAKKEN_OFFICER_DIALOG_ENDED, 1);
					}
				} else {
					c.s8(g_flags + flag::DRAKKEN_OFFICER_MET, 1);
				}
			} else {
				if (c.argB(6) == dlg::HELLAMI_SHIP_HOLD) {
					if (c.argB(4) != 1) {
						if (c.argB(4) != 2) {
							if (c.argB(4) != 3) {
								if (c.argB(4) != 4) {
									if (c.argB(4) != 5) {
										if (c.argB(4) != 6) {
											if (c.argB(4) != 7) {
												if (c.argB(4) == 8) {
													if (c.g8(g_flags + flag::HELLAMI_ASKED_HER_CRIME)) {
														if (c.g8(g_flags + flag::HELLAMI_ASKED_FARE_DODGERS)) {
															if (c.g8(g_flags + flag::HELLAMI_ASKED_DESTINATION)) {
																c.s8(g_dlgOption1, 25);
															} else {
																c.s8(g_dlgOption1, 12);
															}
														} else {
															if (c.g8(g_flags + flag::HELLAMI_ASKED_DESTINATION)) {
																c.s8(g_dlgOption1, 11);
															} else {
																c.s8(g_dlgOption1, 11);
																c.s8(g_dlgOption2, 12);
															}
														}
													} else {
														if (c.g8(g_flags + flag::HELLAMI_ASKED_FARE_DODGERS)) {
															if (c.g8(g_flags + flag::HELLAMI_ASKED_DESTINATION)) {
																c.s8(g_dlgOption1, 10);
															} else {
																c.s8(g_dlgOption1, 10);
																c.s8(g_dlgOption2, 12);
															}
														} else {
															if (c.g8(g_flags + flag::HELLAMI_ASKED_DESTINATION)) {
																c.s8(g_dlgOption1, 10);
																c.s8(g_dlgOption2, 11);
															} else {
																c.s8(g_dlgOption1, 11);
																c.s8(g_dlgOption2, 12);
															}
														}
													}
												} else {
													if (c.argB(4) == 9) {
														if (c.g8(g_flags + flag::HELLAMI_ASKED_DRAGON_ISLAND)) {
															if (c.g8(g_flags + flag::HELLAMI_ASKED_HER_CRIME)) {
																if (c.g8(g_flags + flag::HELLAMI_ASKED_FARE_DODGERS)) {
																	if (c.g8(g_flags + flag::HELLAMI_ASKED_DESTINATION)) {
																		c.s8(g_dlgOption1, 25);
																	} else {
																		c.s8(g_dlgOption1, 12);
																	}
																} else {
																	if (c.g8(g_flags + flag::HELLAMI_ASKED_DESTINATION)) {
																		c.s8(g_dlgOption1, 11);
																	} else {
																		c.s8(g_dlgOption1, 11);
																		c.s8(g_dlgOption2, 12);
																	}
																}
															} else {
																if (c.g8(g_flags + flag::HELLAMI_ASKED_FARE_DODGERS)) {
																	if (c.g8(g_flags + flag::HELLAMI_ASKED_DESTINATION)) {
																		c.s8(g_dlgOption1, 10);
																	} else {
																		c.s8(g_dlgOption1, 10);
																		c.s8(g_dlgOption2, 12);
																	}
																} else {
																	if (c.g8(g_flags + flag::HELLAMI_ASKED_DESTINATION)) {
																		c.s8(g_dlgOption1, 10);
																		c.s8(g_dlgOption2, 11);
																	} else {
																		c.s8(g_dlgOption1, 22);
																	}
																}
															}
														} else {
															c.s8(g_dlgOption1, 22);
														}
													} else {
														if (c.argB(4) == 10) {
															if (c.g8(g_flags + flag::HELLAMI_ASKED_DRAGON_ISLAND)) {
																if (c.g8(g_flags + flag::HELLAMI_ASKED_HER_CRIME)) {
																	if (c.g8(g_flags + flag::HELLAMI_ASKED_FARE_DODGERS)) {
																		if (c.g8(g_flags + flag::HELLAMI_ASKED_DESTINATION)) {
																			c.s8(g_dlgOption1, 25);
																		} else {
																			c.s8(g_dlgOption1, 12);
																		}
																	} else {
																		if (c.g8(g_flags + flag::HELLAMI_ASKED_DESTINATION)) {
																			c.s8(g_dlgOption1, 11);
																		} else {
																			c.s8(g_dlgOption1, 11);
																			c.s8(g_dlgOption2, 12);
																		}
																	}
																} else {
																	if (c.g8(g_flags + flag::HELLAMI_ASKED_FARE_DODGERS)) {
																		if (c.g8(g_flags + flag::HELLAMI_ASKED_DESTINATION)) {
																			c.s8(g_dlgOption1, 10);
																		} else {
																			c.s8(g_dlgOption1, 10);
																			c.s8(g_dlgOption2, 12);
																		}
																	} else {
																		if (c.g8(g_flags + flag::HELLAMI_ASKED_DESTINATION)) {
																			c.s8(g_dlgOption1, 10);
																			c.s8(g_dlgOption2, 11);
																		} else {
																			c.s8(g_dlgOption1, 21);
																		}
																	}
																}
															} else {
																c.s8(g_dlgOption1, 21);
															}
														} else {
															if (c.argB(4) != 11) {
																if (c.argB(4) == 12) {
																	c.s8(g_flags + flag::HELLAMI_DIALOG_FINISHED, 1);
																	c.s8(g_flags + flag::HELLAMI_SYMPATHY_COUNT, (uint8_t)(c.g8(g_flags + flag::HELLAMI_SYMPATHY_COUNT) + 1));
																	c.s8(g_chapter, 9);
																	c.s8(g_leaveRoom, 1);
																	c.s8(g_room, room::R0A_GUARD_CAPTAIN);
																}
															} else {
																c.s8(g_flags + flag::HELLAMI_DIALOG_FINISHED, 1);
																c.s8(g_leaveRoom, 1);
																c.s8(g_chapter, 9);
																c.s8(g_room, room::R0A_GUARD_CAPTAIN);
															}
														}
													}
												}
											} else {
												c.s8(g_flags + flag::HELLAMI_ASKED_DRAGON_ISLAND, 1);
											}
										} else {
											c.s8(g_flags + flag::HELLAMI_ASKED_DRAGONMASTERS, 1);
										}
									} else {
										c.s8(g_flags + flag::HELLAMI_ASKED_DESTINATION, 1);
									}
								} else {
									c.s8(g_flags + flag::HELLAMI_ASKED_FARE_DODGERS, 1);
								}
							} else {
								c.s8(g_flags + flag::HELLAMI_ASKED_HER_CRIME, 1);
							}
						} else {
							c.s8(g_flags + flag::HELLAMI_SNUBBED_HERO, 1);
						}
					} else {
						c.s8(g_flags + flag::HELLAMI_SYMPATHY_COUNT, (uint8_t)(c.g8(g_flags + flag::HELLAMI_SYMPATHY_COUNT) + 1));
					}
				} else {
					if (c.argB(6) == dlg::STABLE_MASTER) {
						if (c.argB(4) != 1) {
							if (c.argB(4) != 2) {
								if (c.argB(4) != 4) {
									if (c.argB(4) != 5) {
										if (c.argB(4) == 6) {
											c.s8(g_flags + flag::MONEY_FOLINT, (uint8_t)(c.g8(g_flags + flag::MONEY_FOLINT) - 3));
											c.s8(g_flags + flag::ROOM18_SUSI_IN_STABLE_UNPAID, 0);
											c.s8(g_flags + flag::ROOM18_SUSI_WAITING_OUTSIDE, 1);
										}
									} else {
										c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x15))); // DialogAskForItem
										if (c.g8(g_dlgChosenItem) != item::MONEY) {
											if (c.g8(g_dlgChosenItem) != item::MONEY) {
												c.s8(g_dlgNpcNode, 9);
											} else {
												if (c.g8(g_flags + flag::MONEY_FOLINT) >= 3) {
													c.s8(g_dlgNpcNode, 9);
												} else {
													c.s8(g_dlgNpcNode, 8);
												}
											}
										} else {
											if (c.g8(g_flags + flag::MONEY_FOLINT) <= 2) {
												c.s8(g_dlgNpcNode, 8);
											} else {
												c.s8(g_dlgNpcNode, 7);
											}
										}
									}
								} else {
									c.s8(g_flags + flag::ROOM18_SUSI_WAITING_OUTSIDE, 0);
									c.s8(g_flags + flag::ROOM18_SUSI_IN_STABLE_UNPAID, 1);
								}
							} else {
								c.s8(g_flags + flag::ROOM18_STABLEKEEPER_MET, 1);
							}
						} else {
							if (c.g8(g_flags + flag::ROOM18_SUSI_WAITING_OUTSIDE)) {
								c.s8(g_dlgOption1, 5);
								c.s8(g_dlgOption2, 6);
							} else {
								if (c.g8(g_flags + flag::ROOM18_SUSI_IN_STABLE_UNPAID)) {
									c.s8(g_dlgOption1, 6);
									c.s8(g_dlgOption2, 7);
								} else {
									c.s8(g_dlgOption1, 6);
								}
							}
						}
					} else {
						if (c.argB(6) == dlg::MAGOLIA) {
							if (c.argB(4) != 2) {
								if (c.argB(4) != 3) {
									if (c.argB(4) != 4) {
										if (c.argB(4) != 5) {
											if (c.argB(4) != 6) {
												if (c.argB(4) != 7) {
													if (c.argB(4) != 8) {
														if (c.argB(4) == 10) {
															c.s8(g_flags + flag::MARKET_NUTS_DEAL_DONE, 1);
															c.s8(g_flags + flag::MARKET_NUTS_BOUGHT_NEED_CONTAINER, 0);
														}
													} else {
														c.callFar(22, 0x0849, Args().w(item::CRATE)); // InventoryRemove
														c.callFar(22, 0x0508, Args()); // HotspotsEnable
														c.callFar(19, 0x7503, Args().w(item::GOLAA_CRATE).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // DialogReceiveItem
														c.s8(g_flags + flag::HAS_GOLAA_NUT_CRATE, 1);
													}
												} else {
													c.s8(g_flags + flag::MARKETWOMAN_GREETED, 1);
												}
											} else {
												c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x1C))); // DialogAskForItem
												if (c.g8(g_dlgChosenItem) != item::CRATE) {
													c.s8(g_dlgNpcNode, 21);
												} else {
													c.s8(g_dlgNpcNode, 20);
													c.s8(g_flags + flag::HAS_MARKET_CRATE, 0);
												}
											}
										} else {
											c.s8(g_flags + flag::MARKET_NUTS_BOUGHT_NEED_CONTAINER, 1);
											c.s8(g_flags + flag::MARKETWOMAN_GREETED, 0);
											c.s8(g_flags + flag::MONEY_FOLINT, (uint8_t)(c.g8(g_flags + flag::MONEY_FOLINT) - 10));
										}
									} else {
										c.s8(g_flags + flag::MARKET_NUTS_BOUGHT_NEED_CONTAINER, 1);
										c.s8(g_flags + flag::MARKETWOMAN_GREETED, 0);
									}
								} else {
									c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x1C))); // DialogAskForItem
									if (c.g8(g_dlgChosenItem) != item::MONEY) {
										if (c.g8(g_dlgChosenItem) != item::MONEY) {
											c.s8(g_dlgNpcNode, 19);
										} else {
											if (c.g8(g_flags + flag::MONEY_FOLINT) >= 10) {
												c.s8(g_dlgNpcNode, 19);
											} else {
												c.s8(g_dlgNpcNode, 15);
											}
										}
									} else {
										if (c.g8(g_flags + flag::MONEY_FOLINT) <= 9) {
											c.s8(g_dlgNpcNode, 15);
										} else {
											c.s8(g_dlgNpcNode, 14);
										}
									}
								}
							} else {
								c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x1C))); // DialogAskForItem
								if (c.g8(g_dlgChosenItem) != item::MONEY) {
									if (c.g8(g_dlgChosenItem) != item::MONEY) {
										c.s8(g_dlgNpcNode, 18);
									} else {
										if (c.g8(g_flags + flag::MONEY_FOLINT) >= 20) {
											c.s8(g_dlgNpcNode, 18);
										} else {
											c.s8(g_dlgNpcNode, 13);
										}
									}
								} else {
									if (c.g8(g_flags + flag::MONEY_FOLINT) <= 19) {
										c.s8(g_dlgNpcNode, 13);
									} else {
										c.s8(g_dlgNpcNode, 12);
									}
								}
							}
						} else {
							if (c.argB(6) == dlg::REBELS_DOLMONAR) {
								if (c.argB(4) != 1) {
									if (c.argB(4) != 2) {
										if (c.argB(4) != 3) {
											if (c.argB(4) != 4) {
												if (c.argB(4) == 5) {
													seqSetup1(c, {0xFF, 0x47}, resource(11, 3328), 0x6, 0x0, 0x1, {0x1E4, 0x5D}, 0x9, resource(1, 2905990), 0x0, 0x0, 0x0, 0x1);
													seqHeroExit(c, {0x0, 0x0}, 0x0, {0x213, 0xDF}, 0x77, 0x1);
													setObjectStates(c, {c.g8(g_dialogNpcObj), 0x1, 0x1}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0});
												}
											} else {
												seqSetup1(c, {0xFF, 0x47}, resource(9, 9192531), 0x6, 0x0, 0x1, {0x1E4, 0x5D}, 0x9, resource(1, 2894446), 0x0, 0x0, 0x0, 0x1);
												seqHeroExit(c, {0x0, 0x0}, 0x0, {0x213, 0xDF}, 0x77, 0x1);
												setObjectStates(c, {c.g8(g_dialogNpcObj), 0x1, 0x1}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0});
												c.s8(g_flags + flag::PROMISED_REBELS_RIOT_AT_KOMMANDANTUR, 1);
											}
										} else {
											seqSetup1(c, {0xFF, 0x47}, resource(9, 9192531), 0x6, 0x0, 0x1, {0x1E4, 0x5D}, 0x9, resource(1, 2894446), 0x0, 0x0, 0x0, 0x1);
											seqHeroExit(c, {0x0, 0x0}, 0x0, {0x213, 0xDF}, 0x77, 0x1);
											setObjectStates(c, {c.g8(g_dialogNpcObj), 0x1, 0x1}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0});
											c.s8(g_flags + flag::REBELS_RIOT_REFUSED, 1);
										}
									} else {
										seqSetup2(c, {0x127, 0x1B}, {0x13F, 0x0}, resource(9, 4440287), resource(9, 4590046), 0x6, 0x0, 0x1, {0x12B, 0x5C}, 0x9, resource(1, 2412369), 0x12, 0x0, 0x0, 0x0);
										setObjectStates(c, {0x4, 0x1, 0x1}, {0x5, 0x1, 0x1}, {c.g8(g_dialogNpcObj), 0x1, 0x1});
										c.s8(g_flags + flag::ROOM2F_REBELS_GONE_THIS_VISIT, 1);
										c.s8(g_flags + flag::REBELS_AT_TAVERN_TABLE, 0);
									}
								} else {
									seqSetup1(c, {0xFF, 0x47}, resource(9, 9192531), 0x6, 0x0, 0x1, {0x1E4, 0x5D}, 0x9, resource(1, 2894446), 0x0, 0x0, 0x0, 0x1);
									seqHeroExit(c, {0x0, 0x0}, 0x0, {0x213, 0xDF}, 0x77, 0x1);
									setObjectStates(c, {c.g8(g_dialogNpcObj), 0x1, 0x1}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0});
									c.s8(g_flags + flag::TALKED_TO_REBELS_DLG10, 1);
								}
							} else {
								if (c.argB(6) == dlg::HUSBARUL_ARRIVAL) {
									if (c.argB(4) != 1) {
										if (c.argB(4) == 2) {
											seqSetup1(c, {0x0, 0x0}, resource(6, 1116891), 0x6, 0x0, 0x1, {0xB, 0xF3}, 0x0, resource(1, 910089), 0x0, 0x0, 0x0, 0x0);
											setObjectStates(c, {0x4, 0x1, 0x1}, {0x0, 0x0, 0x1}, {0x0, 0x0, 0x0});
										}
									} else {
										seqSetup1(c, {0x0, 0x0}, resource(6, 1195806), 0x6, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
										setObjectStates(c, {0x4, 0x1, 0x1}, {0x5, 0x1, 0x1}, {0x0, 0x0, 0x0});
										c.s8(g_leaveRoom, 1);
										c.s8(g_room, room::R0C_CELL_101);
									}
								} else {
									if (c.argB(6) == dlg::REBELS_FIRST_MEETING) {
										if (c.argB(4) != 1) {
											if (c.argB(4) != 2) {
												if (c.argB(4) != 3) {
													if (c.argB(4) != 4) {
														if (c.argB(4) != 5) {
															if (c.argB(4) != 6) {
																if (c.argB(4) != 7) {
																	if (c.argB(4) != 9) {
																		if (c.argB(4) == 10) {
																			seqSetup1(c, {0xFF, 0x47}, resource(11, 3328), 0x6, 0x0, 0x1, {0x1E4, 0x5D}, 0x9, resource(1, 2905990), 0x0, 0x0, 0x0, 0x1);
																			seqHeroExit(c, {0x0, 0x0}, 0x0, {0x213, 0xDF}, 0x77, 0x1);
																			setObjectStates(c, {c.g8(g_dialogNpcObj), 0x1, 0x1}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0});
																		}
																	} else {
																		c.s8(g_flags + flag::KNOWS_NAME_DOLMONAR, 1);
																		c.s8(g_flags + flag::REBELS_MENTIONED_DOLMONAR, 1);
																		seqSetup1(c, {0xFF, 0x47}, resource(11, 3328), 0x6, 0x0, 0x1, {0x1E4, 0x5D}, 0x9, resource(1, 2905990), 0x0, 0x0, 0x0, 0x1);
																		seqHeroExit(c, {0x0, 0x0}, 0x0, {0x213, 0xDF}, 0x77, 0x1);
																		setObjectStates(c, {c.g8(g_dialogNpcObj), 0x1, 0x1}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0});
																	}
																} else {
																	seqSetup1(c, {0xFF, 0x47}, resource(11, 3328), 0x6, 0x0, 0x1, {0x1E4, 0x5D}, 0x9, resource(1, 2905990), 0x0, 0x0, 0x0, 0x1);
																	seqHeroExit(c, {0x0, 0x0}, 0x0, {0x213, 0xDF}, 0x77, 0x1);
																	setObjectStates(c, {c.g8(g_dialogNpcObj), 0x1, 0x1}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0});
																}
															} else {
																c.s8(g_flags + flag::REBELS_THINK_ERIC_IS_SPY, 1);
																c.s8(g_flags + flag::REBELS_ANNOYED, 0);
																c.s8(g_flags + flag::REBELS_CHATTED_POLITELY, 0);
																seqSetup1(c, {0xFF, 0x47}, resource(9, 9192531), 0x6, 0x0, 0x1, {0x1E4, 0x5D}, 0x9, resource(1, 2894446), 0x0, 0x0, 0x0, 0x1);
																seqHeroExit(c, {0x0, 0x0}, 0x0, {0x213, 0xDF}, 0x77, 0x1);
																setObjectStates(c, {c.g8(g_dialogNpcObj), 0x1, 0x1}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0});
															}
														} else {
															c.s8(g_flags + flag::REBELS_CHATTED_POLITELY, 1);
															seqSetup1(c, {0xFF, 0x47}, resource(9, 9192531), 0x6, 0x0, 0x1, {0x1E4, 0x5D}, 0x9, resource(1, 2894446), 0x0, 0x0, 0x0, 0x1);
															seqHeroExit(c, {0x0, 0x0}, 0x0, {0x213, 0xDF}, 0x77, 0x1);
															setObjectStates(c, {c.g8(g_dialogNpcObj), 0x1, 0x1}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0});
														}
													} else {
														c.s8(g_flags + flag::REBELS_ANNOYED, 1);
														c.s8(g_flags + flag::REBELS_CHATTED_POLITELY, 0);
														seqSetup1(c, {0xFF, 0x47}, resource(9, 9192531), 0x6, 0x0, 0x1, {0x1E4, 0x5D}, 0x9, resource(1, 2894446), 0x0, 0x0, 0x0, 0x1);
														seqHeroExit(c, {0x0, 0x0}, 0x0, {0x213, 0xDF}, 0x77, 0x1);
														setObjectStates(c, {c.g8(g_dialogNpcObj), 0x1, 0x1}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0});
													}
												} else {
													seqSetup2(c, {0x127, 0x1B}, {0x13F, 0x0}, resource(9, 4440287), resource(9, 4590046), 0x6, 0x0, 0x1, {0x12B, 0x5C}, 0x9, resource(1, 2412369), 0x12, 0x0, 0x0, 0x0);
													setObjectStates(c, {0x4, 0x1, 0x1}, {0x5, 0x1, 0x1}, {c.g8(g_dialogNpcObj), 0x1, 0x1});
													c.s8(g_flags + flag::ROOM2F_REBELS_GONE_THIS_VISIT, 1);
													c.s8(g_flags + flag::REBELS_AT_TAVERN_TABLE, 0);
												}
											} else {
												if (c.g8(g_flags + flag::GINBART_GAVE_TIP)) {
													c.s8(g_dlgOption1, 5);
													c.s8(g_dlgOption2, 6);
													c.s8(g_dlgOption3, 7);
													c.s8(g_dlgOption4, 8);
												} else {
													c.s8(g_dlgOption1, 5);
													c.s8(g_dlgOption2, 6);
												}
											}
										} else {
											c.s8(g_flags + flag::REBELS_CHATTED_POLITELY, 1);
											seqSetup1(c, {0xFF, 0x47}, resource(9, 9192531), 0x6, 0x0, 0x1, {0x1E4, 0x5D}, 0x9, resource(1, 2894446), 0x0, 0x0, 0x0, 0x1);
											seqHeroExit(c, {0x0, 0x0}, 0x0, {0x213, 0xDF}, 0x77, 0x1);
											setObjectStates(c, {c.g8(g_dialogNpcObj), 0x1, 0x1}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0});
										}
									} else {
										if (c.argB(6) == dlg::HUSBARUL_VISIT) {
											if (c.argB(4) != 1) {
												if (c.argB(4) != 2) {
													if (c.argB(4) != 3) {
														if (c.argB(4) != 4) {
															if (c.argB(4) == 5) {
																seqSetup1(c, {0x0, 0x0}, resource(9, 9226973), 0x6, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x1);
																setSoundCue(c, 0x1, 0x1, 0xF, 0x1, 0x0);
																seqAfterStates(c, {0x4, 0x1}, {0x0, 0x0}, {0x0, 0x0});
																c.s8(g_flags + flag::STINK_MUSHROOM_PRANK_PENDING, 1);
																if (c.g8(g_flags + flag::HAS_GREYWHITE_MUSHROOM)) {
																	c.callFar(22, 0x0849, Args().w(item::GREYWHITE_MUSHROOM)); // InventoryRemove
																	c.callFar(22, 0x0508, Args()); // HotspotsEnable
																	c.s8(g_flags + flag::HAS_GREYWHITE_MUSHROOM, 0);
																}
																if (c.g8(g_flags + flag::HAS_STINKPILZ)) {
																	c.callFar(22, 0x0849, Args().w(item::STINK_MUSHROOM)); // InventoryRemove
																	c.callFar(22, 0x0508, Args()); // HotspotsEnable
																	c.s8(g_flags + flag::HAS_STINKPILZ, 0);
																}
																c.s8(g_flags + flag::PROMISED_REBELS_RIOT_AT_KOMMANDANTUR, 0);
																c.s8(g_leaveRoom, 1);
																c.s8(g_room, room::R19_MARKET_SQUARE);
																c.s8(g_chapter, 13);
															} else {
																if (c.argB(4) != 6) {
																	if (c.argB(4) != 7) {
																		if (c.argB(4) != 9) {
																			if (c.argB(4) == 10) {
																				c.s8(g_leaveRoom, 1);
																				c.s8(g_room, room::R0D_CELL_102);
																				c.s8(g_flags + flag::HERO_ARRESTED_PENDING_CELL, 1);
																				c.s8(g_chapter, 2);
																			}
																		} else {
																			c.callFar(19, 0x7503, Args().w(item::MONEY).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // DialogReceiveItem
																			c.s8(g_flags + flag::MONEY_FOLINT, (uint8_t)(c.g8(g_flags + flag::MONEY_FOLINT) + 50));
																			c.s8(g_flags + flag::REPORTED_RUMOR_TO_WACHLEITER, 1);
																		}
																	} else {
																		c.callFar(19, 0x7503, Args().w(item::PASS).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // DialogReceiveItem
																		c.s8(g_flags + flag::HAS_PASS_FOR_NUT_DELIVERY, 1);
																		c.s8(g_flags + flag::GOT_BARRACKS_PASS, 1);
																	}
																} else {
																	seqSetup1(c, {0x120, 0xAA}, resource(9, 9184501), 0x6, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x1);
																	seqAfterStates(c, {0x4, 0x1}, {0x0, 0x0}, {0x0, 0x0});
																}
															}
														} else {
															if (c.g8(g_flags + flag::PROMISED_REBELS_RIOT_AT_KOMMANDANTUR)) {
																if (c.g8(g_flags + flag::HAS_STINKPILZ)) {
																	if (c.g8(g_flags + flag::REPORTED_RUMOR_TO_WACHLEITER)) {
																		c.s8(g_dlgOption1, 9);
																		c.s8(g_dlgOption2, 11);
																	} else {
																		c.s8(g_dlgOption1, 9);
																		c.s8(g_dlgOption2, 10);
																		c.s8(g_dlgOption3, 11);
																	}
																} else {
																	if (c.g8(g_flags + flag::HAS_GREYWHITE_MUSHROOM)) {
																		if (c.g8(g_flags + flag::REPORTED_RUMOR_TO_WACHLEITER)) {
																			c.s8(g_dlgOption1, 9);
																			c.s8(g_dlgOption2, 11);
																		} else {
																			c.s8(g_dlgOption1, 9);
																			c.s8(g_dlgOption2, 10);
																			c.s8(g_dlgOption3, 11);
																		}
																	} else {
																		if (c.g8(g_flags + flag::REPORTED_RUMOR_TO_WACHLEITER)) {
																			c.s8(g_dlgOption1, 11);
																		} else {
																			c.s8(g_dlgOption1, 10);
																			c.s8(g_dlgOption2, 11);
																		}
																	}
																}
															} else {
																if (c.g8(g_flags + flag::REPORTED_RUMOR_TO_WACHLEITER)) {
																	c.s8(g_dlgOption1, 11);
																} else {
																	c.s8(g_dlgOption1, 10);
																	c.s8(g_dlgOption2, 11);
																}
															}
														}
													} else {
														if (c.g8(g_flags + flag::HAS_GOLAA_NUT_CRATE)) {
															c.s8(g_dlgOption1, 7);
															if (!c.g8(g_flags + flag::GOT_BARRACKS_PASS)) {
																c.s8(g_dlgOption2, 8);
															}
														} else {
															c.s8(g_dlgOption1, 7);
														}
													}
												} else {
													c.s8(g_flags + flag::TALKED_TO_WACHLEITER, 1);
													seqSetup1(c, {0x0, 0x0}, resource(9, 1766004), 0x6, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
													seqHeroExit(c, {0x52, 0x131}, 0x77, {0x0, 0x0}, 0x0, 0x1);
													c.s8(g_leaveRoom, 1);
													c.s8(g_room, room::R1A_WAHRINGEN_GATE);
												}
											} else {
												c.s8(g_flags + flag::TALKED_TO_WACHLEITER, 1);
											}
										} else {
											if (c.argB(6) == dlg::REBELS_AFTER_PRANK) {
												if (c.argB(4) != 1) {
													if (c.argB(4) == 2) {
														c.s8(g_flags + flag::REBELS_AT_TAVERN_TABLE, 0);
														c.s8(g_flags + flag::KNOWS_NAME_HALANTOOR, 1);
														c.s8(g_flags + flag::REBELS_SUMMONED_TO_HALANTOOR, 1);
														seqSetup1(c, {0xFF, 0x47}, resource(11, 3328), 0x6, 0x0, 0x1, {0x1E4, 0x5D}, 0x9, resource(1, 2905990), 0x0, 0x0, 0x0, 0x1);
														seqHeroExit(c, {0x0, 0x0}, 0x0, {0x213, 0xDF}, 0x77, 0x1);
														setObjectStates(c, {c.g8(g_dialogNpcObj), 0x1, 0x1}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0});
													}
												} else {
													seqSetup2(c, {0x127, 0x1B}, {0x13F, 0x0}, resource(9, 4440287), resource(9, 4590046), 0x6, 0x0, 0x1, {0x12B, 0x5C}, 0x9, resource(1, 2412369), 0x12, 0x0, 0x0, 0x0);
													setObjectStates(c, {0x4, 0x1, 0x1}, {0x5, 0x1, 0x1}, {c.g8(g_dialogNpcObj), 0x1, 0x1});
													c.s8(g_flags + flag::ROOM2F_REBELS_GONE_THIS_VISIT, 1);
												}
											} else {
												if (c.argB(6) == dlg::GATE_GUARD) {
													if (c.argB(4) != 1) {
														if (c.argB(4) != 2) {
															if (c.argB(4) != 3) {
																if (c.argB(4) != 4) {
																	if (c.argB(4) != 5) {
																		if (c.argB(4) != 6) {
																			if (c.argB(4) == 7) {
																				seqSetup1(c, {0x156, 0xBE}, resource(9, 2268041), 0x6, 0x0, 0x1, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x1);
																				c.s8(g_leaveRoom, 1);
																				c.s8(g_room, room::R16_BARRACKS_YARD);
																				c.s8(g_flags + flag::ROOM1A_GUARD_NOT_YET_PASSED, 0);
																			}
																		} else {
																			seqSetup1(c, {0x156, 0xBE}, resource(9, 2247439), 0x6, 0x0, 0x1, {0x18F, 0xCF}, 0x9, resource(1, 1315213), 0x0, 0xFFFF, 0x12, 0x1);
																			c.s8(g_flags + flag::HAS_PASS_FOR_NUT_DELIVERY, 0);
																		}
																	} else {
																		if (c.g8(g_flags + flag::HAS_PASS_FOR_NUT_DELIVERY)) {
																			c.s8(g_dlgOption1, 12);
																			c.s8(g_dlgOption2, 13);
																		} else {
																			c.s8(g_dlgOption1, 13);
																		}
																	}
																} else {
																	c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x16))); // DialogAskForItem
																	if (c.g8(g_dlgChosenItem) != item::PASS) {
																		c.s8(g_dlgNpcNode, 7);
																	} else {
																		c.s8(g_dlgNpcNode, 6);
																	}
																}
															} else {
																c.s8(g_flags + flag::GUARD_STAN_LAUREL_JOKE_MADE, 1);
															}
														} else {
															if (c.g8(g_flags + flag::HAS_PASS_FOR_NUT_DELIVERY)) {
																if (c.g8(g_flags + flag::GUARD_STAN_LAUREL_JOKE_MADE)) {
																	c.s8(g_dlgOption1, 1);
																	c.s8(g_dlgOption2, 2);
																} else {
																	c.s8(g_dlgOption1, 1);
																	c.s8(g_dlgOption2, 2);
																	c.s8(g_dlgOption3, 3);
																	c.s8(g_dlgOption4, 4);
																}
															} else {
																c.s8(g_dlgOption1, 1);
																c.s8(g_dlgOption2, 2);
															}
														}
													} else {
														if (c.g8(g_flags + flag::HAS_PASS_FOR_NUT_DELIVERY)) {
															c.s8(g_dlgOption1, 1);
															c.s8(g_dlgOption2, 2);
															c.s8(g_dlgOption3, 3);
															c.s8(g_dlgOption4, 4);
														} else {
															c.s8(g_dlgOption1, 1);
															c.s8(g_dlgOption2, 2);
														}
													}
												} else {
													if (c.argB(6) == dlg::BARRACKS_GUARD) {
														if (c.argB(4) != 1) {
															if (c.argB(4) != 3) {
																if (c.argB(4) != 4) {
																	if (c.argB(4) != 5) {
																		if (c.argB(4) != 6) {
																			if (c.argB(4) != 7) {
																				if (c.argB(4) == 8) {
																					c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x15))); // DialogAskForItem
																					if (c.g8(g_dlgChosenItem) != item::LEAVE_PERMIT) {
																						c.s8(g_dlgNpcNode, 16);
																					} else {
																						c.s8(g_dlgNpcNode, 15);
																						c.callFar(22, 0x0849, Args().w(item::LEAVE_PERMIT)); // InventoryRemove
																						c.callFar(22, 0x0508, Args()); // HotspotsEnable
																						c.s8(g_flags + flag::HAS_LEAVE_PASS, 0);
																					}
																				}
																			} else {
																				if (c.g8(g_flags + flag::GUARD_STAN_LAUREL_JOKE_MADE)) {
																					c.s8(g_dlgNpcNode, 9);
																				} else {
																					c.s8(g_dlgNpcNode, 10);
																				}
																			}
																		} else {
																			if (c.g8(g_flags + flag::ROOM3C_KEYS_CARRIED_COUNT)) {
																				c.s8(g_dlgNpcNode, 7);
																			} else {
																				c.s8(g_dlgNpcNode, 8);
																			}
																		}
																	} else {
																		c.s8(g_leaveRoom, 1);
																		c.s8(g_room, room::R1A_WAHRINGEN_GATE);
																	}
																} else {
																	c.s8(g_leaveRoom, 1);
																	c.s8(g_room, room::R0D_CELL_102);
																	c.s8(g_flags + flag::HERO_ARRESTED_PENDING_CELL, 1);
																	c.s8(g_chapter, 3);
																	c.callFar(22, 0x9AD0, Args()); // InventoryRemoveColoredKeys
																}
															}
														} else {
															c.s8(g_flags + flag::TALKED_TO_ROOM16_GUARD, 1);
														}
													} else {
														if (c.argB(6) == dlg::KEY_BOX_OFFICER) {
															if (c.argB(4) != 1) {
																if (c.argB(4) != 2) {
																	if (c.argB(4) != 3) {
																		if (c.argB(4) != 4) {
																			if (c.argB(4) != 5) {
																				if (c.argB(4) != 6) {
																					if (c.argB(4) != 7) {
																						if (c.argB(4) != 8) {
																							if (c.argB(4) != 9) {
																								if (c.argB(4) != 10) {
																									if (c.argB(4) != 11) {
																										if (c.argB(4) != 12) {
																											if (c.argB(4) != 13) {
																												if (c.argB(4) == 14) {
																													c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x25))); // DialogAskForItem
																													if (c.g8(g_dlgChosenItem) != item::WHITE_KEY) {
																														c.s8(g_dlgNpcNode, 21);
																													} else {
																														c.s8(g_dlgNpcNode, 20);
																														c.s8(g_flags + flag::RETURNED_KEY_TO_OFFICER, 1);
																														c.s8(g_flags + flag::HAS_KEY_WHITE, 0);
																														c.callFar(22, 0x0849, Args().w(item::WHITE_KEY)); // InventoryRemove
																														c.callFar(22, 0x0508, Args()); // HotspotsEnable
																														c.s8(g_flags + flag::ROOM3C_KEYS_CARRIED_COUNT, (uint8_t)(c.g8(g_flags + flag::ROOM3C_KEYS_CARRIED_COUNT) - 1));
																													}
																												}
																											} else {
																												if (c.g8(g_flags + flag::RETURNED_KEY_TO_OFFICER)) {
																													c.s8(g_dlgOption1, 2);
																													c.s8(g_dlgOption2, 25);
																													c.s8(g_dlgOption3, 26);
																												} else {
																													c.s8(g_dlgOption1, 1);
																													c.s8(g_dlgOption2, 2);
																													c.s8(g_dlgOption3, 3);
																													c.s8(g_dlgOption4, 4);
																												}
																											}
																										} else {
																											c.callFar(19, 0x7503, Args().w(item::WHITE_KEY).w(0x4).w(0x1B5).w(0xCE).w(0x9).w(0xBB).w(0x3471).w(0x18)); // DialogReceiveItem
																											c.s8(g_flags + flag::HAS_KEY_WHITE, 1);
																											c.s8(g_flags + flag::ROOM3C_KEYS_CARRIED_COUNT, (uint8_t)(c.g8(g_flags + flag::ROOM3C_KEYS_CARRIED_COUNT) + 1));
																										}
																									} else {
																										if (c.g8(g_flags + flag::RETURNED_KEY_TO_OFFICER)) {
																											c.s8(g_dlgNpcNode, 26);
																										} else {
																											c.s8(g_dlgNpcNode, 15);
																										}
																									}
																								} else {
																									c.s8(g_flags + flag::OFFICER_COMPLAINED_NUT_PRICE, 0);
																									c.s8(g_flags + flag::OFFICER_ASKED_ENLISTING, 0);
																									c.s8(g_flags + flag::OFFICER_COMPLAINED_SHIP_NOISE, 0);
																									c.s8(g_flags + flag::OFFICER_COMPLAINTS_EXHAUSTED, 1);
																								}
																							} else {
																								if (c.g8(g_flags + flag::OFFICER_COMPLAINED_NUT_PRICE)) {
																									if (c.g8(g_flags + flag::OFFICER_ASKED_ENLISTING)) {
																										if (c.g8(g_flags + flag::OFFICER_COMPLAINED_SHIP_NOISE)) {
																											if (c.g8(g_flags + flag::OFFICER_CLAIMED_BARRACK_FIRE)) {
																												c.s8(g_dlgOption1, 11);
																												c.s8(g_dlgOption2, 12);
																											} else {
																												c.s8(g_dlgOption1, 7);
																												c.s8(g_dlgOption2, 8);
																												c.s8(g_dlgOption3, 9);
																											}
																										} else {
																											c.s8(g_dlgOption1, 7);
																											c.s8(g_dlgOption2, 8);
																											c.s8(g_dlgOption3, 9);
																										}
																									} else {
																										c.s8(g_dlgOption1, 7);
																										c.s8(g_dlgOption2, 8);
																										c.s8(g_dlgOption3, 9);
																									}
																								} else {
																									c.s8(g_dlgOption1, 7);
																									c.s8(g_dlgOption2, 8);
																									c.s8(g_dlgOption3, 9);
																								}
																							}
																						} else {
																							if (c.g8(g_flags + flag::OFFICER_COMPLAINED_NUT_PRICE)) {
																								if (c.g8(g_flags + flag::OFFICER_ASKED_ENLISTING)) {
																									if (c.g8(g_flags + flag::OFFICER_COMPLAINED_SHIP_NOISE)) {
																										if (c.g8(g_flags + flag::OFFICER_CLAIMED_BARRACK_FIRE)) {
																											c.s8(g_dlgOption1, 11);
																											c.s8(g_dlgOption2, 12);
																										} else {
																											c.s8(g_dlgOption1, 7);
																											c.s8(g_dlgOption2, 8);
																											c.s8(g_dlgOption3, 10);
																										}
																									} else {
																										c.s8(g_dlgOption1, 7);
																										c.s8(g_dlgOption2, 8);
																										c.s8(g_dlgOption3, 10);
																									}
																								} else {
																									c.s8(g_dlgOption1, 7);
																									c.s8(g_dlgOption2, 8);
																									c.s8(g_dlgOption3, 10);
																								}
																							} else {
																								c.s8(g_dlgOption1, 7);
																								c.s8(g_dlgOption2, 8);
																								c.s8(g_dlgOption3, 10);
																							}
																						}
																					} else {
																						if (c.g8(g_flags + flag::OFFICER_COMPLAINED_NUT_PRICE)) {
																							if (c.g8(g_flags + flag::OFFICER_ASKED_ENLISTING)) {
																								if (c.g8(g_flags + flag::OFFICER_COMPLAINED_SHIP_NOISE)) {
																									if (c.g8(g_flags + flag::OFFICER_CLAIMED_BARRACK_FIRE)) {
																										c.s8(g_dlgOption1, 11);
																										c.s8(g_dlgOption2, 12);
																									} else {
																										c.s8(g_dlgOption1, 7);
																										c.s8(g_dlgOption2, 9);
																										c.s8(g_dlgOption3, 10);
																									}
																								} else {
																									c.s8(g_dlgOption1, 7);
																									c.s8(g_dlgOption2, 9);
																									c.s8(g_dlgOption3, 10);
																								}
																							} else {
																								c.s8(g_dlgOption1, 7);
																								c.s8(g_dlgOption2, 9);
																								c.s8(g_dlgOption3, 10);
																							}
																						} else {
																							c.s8(g_dlgOption1, 7);
																							c.s8(g_dlgOption2, 9);
																							c.s8(g_dlgOption3, 10);
																						}
																					}
																				} else {
																					if (c.g8(g_flags + flag::OFFICER_COMPLAINED_NUT_PRICE)) {
																						if (c.g8(g_flags + flag::OFFICER_ASKED_ENLISTING)) {
																							if (c.g8(g_flags + flag::OFFICER_COMPLAINED_SHIP_NOISE)) {
																								if (c.g8(g_flags + flag::OFFICER_CLAIMED_BARRACK_FIRE)) {
																									c.s8(g_dlgOption1, 11);
																									c.s8(g_dlgOption2, 12);
																								} else {
																									c.s8(g_dlgOption1, 8);
																									c.s8(g_dlgOption2, 9);
																									c.s8(g_dlgOption3, 10);
																								}
																							} else {
																								c.s8(g_dlgOption1, 8);
																								c.s8(g_dlgOption2, 9);
																								c.s8(g_dlgOption3, 10);
																							}
																						} else {
																							c.s8(g_dlgOption1, 8);
																							c.s8(g_dlgOption2, 9);
																							c.s8(g_dlgOption3, 10);
																						}
																					} else {
																						c.s8(g_dlgOption1, 8);
																						c.s8(g_dlgOption2, 9);
																						c.s8(g_dlgOption3, 10);
																					}
																				}
																			} else {
																				if (c.g8(g_flags + flag::OFFICER_COMPLAINTS_EXHAUSTED)) {
																					c.s8(g_dlgNpcNode, 14);
																				} else {
																					c.s8(g_dlgNpcNode, 13);
																				}
																				c.s8(g_flags + flag::OFFICER_CLAIMED_BARRACK_FIRE, 1);
																			}
																		} else {
																			if (c.g8(g_flags + flag::OFFICER_COMPLAINTS_EXHAUSTED)) {
																				c.s8(g_dlgNpcNode, 12);
																			} else {
																				c.s8(g_dlgNpcNode, 11);
																			}
																			c.s8(g_flags + flag::OFFICER_COMPLAINED_SHIP_NOISE, 1);
																		}
																	} else {
																		if (c.g8(g_flags + flag::OFFICER_COMPLAINTS_EXHAUSTED)) {
																			c.s8(g_dlgNpcNode, 10);
																		} else {
																			c.s8(g_dlgNpcNode, 9);
																		}
																		c.s8(g_flags + flag::OFFICER_ASKED_ENLISTING, 1);
																	}
																} else {
																	if (c.g8(g_flags + flag::OFFICER_COMPLAINTS_EXHAUSTED)) {
																		c.s8(g_dlgNpcNode, 8);
																	} else {
																		c.s8(g_dlgNpcNode, 7);
																	}
																	c.s8(g_flags + flag::OFFICER_COMPLAINED_NUT_PRICE, 1);
																}
															} else {
																c.s8(g_flags + flag::MET_DRAKKEN_OFFICER, 1);
															}
														} else {
															if (c.argB(6) == dlg::PRISON_GUARD_CAUGHT) {
																if (c.argB(4) != 1) {
																	if (c.argB(4) != 2) {
																		if (c.argB(4) != 3) {
																			if (c.argB(4) == 4) {
																				seqSetup1(c, {0x0, 0x0}, resource(9, 1766004), 0x6, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
																				setObjectStates(c, {0x9, 0x0, 0x1}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0});
																				seqHeroExit(c, {0x15C, 0x138}, 0x77, {0x0, 0x0}, 0x0, 0x1);
																				c.s8(g_hero + obj::LAYER, 3);
																				c.callFar(24, 0x3D65, Args().p(c.ds((uint16_t)((uint16_t)(c.g8(g_dialogNpcObj) * 0x377) + 0x3633))).w(0x3)); // SpriteSetFree
																				spriteSetLoad(c, c.ds((uint16_t)((uint16_t)(c.g8(g_dialogNpcObj) * 0x377) + 0x3633)), resource(2, 482787), 0x0);
																				objectInit(c, c.ds((uint16_t)((uint16_t)(c.g8(g_dialogNpcObj) * 0x377) + 0x3633)), {0x15C, 0x138}, 0x1451F, 0x77, 0x4, 0x4, 0x0, 0x0);
																				c.callFar(24, 0x4D6B, Args().p(c.ds((uint16_t)((uint16_t)(c.g8(g_dialogNpcObj) * 0x377) + 0x3633))).w(0x1).w(0x2)); // ObjectSetAnimMode8
																				c.s8((uint16_t)((uint16_t)(c.g8(g_dialogNpcObj) * 0x377) + 0x3985), 0);
																				c.s8((uint16_t)((uint16_t)(c.g8(g_dialogNpcObj) * 0x377) + 0x3635), 255);
																			}
																		} else {
																			c.s8(g_leaveRoom, 1);
																			c.s8(g_room, room::R0D_CELL_102);
																			c.s8(g_flags + flag::HERO_ARRESTED_PENDING_CELL, 1);
																			c.s8(g_chapter, 5);
																		}
																	} else {
																		c.callFar(22, 0x0849, Args().w(item::MAIN_KEY)); // InventoryRemove
																		c.callFar(22, 0x0508, Args()); // HotspotsEnable
																		c.s8(g_flags + flag::CELL102_TIMER_DISABLED, 0);
																	}
																} else {
																	seqSetup1(c, {0xC3, 0x6F}, resource(11, 3612703), 0x7, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x1);
																}
															}
														}
													}
												}
											}
										}
									}
								}
							}
						}
					}
				}
			}
		} else {
			if (c.argB(4) == 1) {
				seqSetup1(c, {0x0, 0x0}, resource(6, 393381), 0x0, 0x2, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x1);
				c.s8(g_leaveRoom, 1);
				c.s8(g_room, room::R3E_SHIP_HOLD);
			}
		}
	} else {
		c.s8(g_flags + flag::TALKED_TO_ROOM7_GUARD, 1);
	}
}

// procedure DialogEvents3   (19:3A52), derived by tools/derive_setup.py
void DialogEvents3(Ctx &c) {
	constexpr int SEG = 19;
	if (c.argB(6) == dlg::HELLAMI_MOUNTAIN_LAKE) {
		if (c.argB(4) != 1) {
			if (c.argB(4) != 2) {
				if (c.argB(4) != 3) {
					if (c.argB(4) != 4) {
						if (c.argB(4) != 7) {
							if (c.argB(4) != 9) {
								if (c.argB(4) != 8) {
									if (c.argB(4) == 10) {
										c.s8(g_dlgOption1, 0);
									}
								} else {
									c.s8(g_flags + flag::HELLAMI_DIALOG_COMPLETE, 1);
								}
							}
						}
					} else {
						if (c.g8(g_flags + flag::TALKED_TO_HELLAMI_AT_LAKE)) {
							c.s8(g_dlgOption1, 10);
							c.s8(g_dlgOption2, 11);
							c.s8(g_dlgOption3, 45);
						} else {
							c.s8(g_dlgOption1, 10);
							c.s8(g_dlgOption2, 11);
						}
					}
				} else {
					if (c.g8(g_flags + flag::TALKED_TO_HELLAMI_AT_LAKE)) {
						c.s8(g_dlgOption1, 13);
						c.s8(g_dlgOption2, 14);
						c.s8(g_dlgOption3, 45);
					} else {
						c.s8(g_dlgOption1, 13);
						c.s8(g_dlgOption2, 14);
					}
				}
			} else {
				if (c.g8(g_flags + flag::TALKED_TO_HELLAMI_AT_LAKE)) {
					c.s8(g_dlgOption1, 3);
					c.s8(g_dlgOption2, 4);
					c.s8(g_dlgOption3, 5);
					c.s8(g_dlgOption4, 45);
				} else {
					c.s8(g_dlgOption1, 3);
					c.s8(g_dlgOption2, 4);
					c.s8(g_dlgOption3, 5);
				}
			}
		} else {
			c.s8(g_flags + flag::TALKED_TO_HELLAMI_AT_LAKE, 1);
		}
	} else {
		if (c.argB(6) == dlg::SUSI_FIRST_MEETING) {
			if (c.argB(4) != 1) {
				if (c.argB(4) != 2) {
					if (c.argB(4) != 3) {
						if (c.argB(4) != 4) {
							if (c.argB(4) != 6) {
								if (c.argB(4) != 7) {
									if (c.argB(4) != 9) {
										if (c.argB(4) != 10) {
											if (c.argB(4) == 12) {
												c.s8(g_flags + flag::DRAGON_EXPLAINED_PROBLEM, 1);
											}
										} else {
											seqSetup1(c, {0x141, 0x6D}, resource(6, 9683305), 0x6, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
										}
									} else {
										seqSetup1(c, {0x141, 0x6D}, resource(6, 6772915), 0x6, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
										setSoundCue(c, 0x1, 0x1, 0x4, 0x0, 0x0);
									}
								} else {
									seqSetup1(c, {0x141, 0x6D}, resource(6, 6534014), 0x6, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
									setSoundCue(c, 0x1, 0x1, 0x4, 0x0, 0x0);
								}
							} else {
								c.s8(g_flags + flag::DRAGON_NAMED_SUSI, 1);
							}
						} else {
							seqSetup1(c, {0x141, 0x6D}, resource(6, 6753251), 0x6, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
							setSoundCue(c, 0x1, 0x1, 0x4, 0x0, 0x0);
						}
					} else {
						seqSetup1(c, {0x141, 0x6D}, resource(6, 6646164), 0x6, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
						setSoundCue(c, 0x1, 0x1, 0x4, 0x0, 0x0);
					}
				} else {
					seqSetup1(c, {0x141, 0x6D}, resource(6, 6423412), 0x6, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
					setSoundCue(c, 0x1, 0x1, 0x4, 0x0, 0x0);
					setSoundCue(c, 0x2, 0x2, 0xA, 0x0, 0x0);
				}
			} else {
				seqSetup1(c, {0x141, 0x6D}, resource(6, 6277132), 0x6, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
				setSoundCue(c, 0x1, 0x1, 0x4, 0x0, 0x0);
				setSoundCue(c, 0x2, 0x2, 0xA, 0x0, 0x0);
			}
		} else {
			if (c.argB(6) == dlg::SUSI_FEEDING) {
				if (c.argB(4) == 3) {
					seqSetup1(c, {0x7A, 0x6A}, resource(9, 2438033), 0x6, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
				} else {
					if (c.argB(4) != 4) {
						if (c.argB(4) != 6) {
							if (c.argB(4) != 9) {
								if (c.argB(4) != 20) {
									if (c.argB(4) != 13) {
										if (c.argB(4) != 18) {
											if (c.argB(4) != 14) {
												if (c.argB(4) == 12) {
													seqSetup1(c, {0x141, 0x6D}, resource(6, 6753251), 0x6, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
													setSoundCue(c, 0x1, 0x1, 0x4, 0x0, 0x0);
												} else {
													if (c.argB(4) != 17) {
														if (c.argB(4) == 10) {
															seqSetup1(c, {0x141, 0x6D}, resource(6, 6772915), 0x6, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
															setSoundCue(c, 0x1, 0x1, 0x4, 0x0, 0x0);
														} else {
															if (c.argB(4) != 16) {
																if (c.argB(4) == 19) {
																	if (c.g8(g_flags + flag::ROOM28_THROWN_NUT_LYING)) {
																		seqSetup2(c, {0x141, 0x8F}, {0x141, 0x6D}, resource(6, 7923879), resource(6, 9586640), 0x5, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0xFFFF, 0x15, 0x0);
																	} else {
																		seqSetup2(c, {0x141, 0x8F}, {0x141, 0x6D}, resource(6, 9140314), resource(6, 9586640), 0x5, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0xFFFF, 0x15, 0x0);
																	}
																	c.s8(g_flags + flag::HAS_NUTS_FROM_LAKE, 0);
																	c.s8(g_flags + flag::DRAGON_THORN_REMOVED_AWAITING_FOOD, 0);
																	c.s8(g_flags + flag::SUSI_FED_ROOM28, 1);
																	c.s8(g_leaveRoom, 1);
																	c.s8(g_chapter, 10);
																	defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x39F7), 0x14, 0x1, {0x1D0, 0xF7, 0x27E, 0x127}, 0x0, {0x166, 0x154}, 0x11); // "Flugdrache"
																} else {
																	if (c.argB(4) != 15) {
																		if (c.argB(4) == 2) {
																			c.s8(g_flags + flag::SUSI_DLG23_FAREWELL, 1);
																		}
																	} else {
																		c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x14))); // DialogAskForItem
																		if (c.g8(g_dlgChosenItem) != item::GOLAA_NUTS) {
																			c.s8(g_dlgNpcNode, 15);
																		} else {
																			c.s8(g_dlgNpcNode, 14);
																		}
																	}
																}
															} else {
																seqSetup1(c, {0x141, 0x6D}, resource(6, 6772915), 0x6, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
																setSoundCue(c, 0x1, 0x1, 0x4, 0x0, 0x0);
															}
														}
													} else {
														seqSetup1(c, {0x141, 0x6D}, resource(6, 6753251), 0x6, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
														setSoundCue(c, 0x1, 0x1, 0x4, 0x0, 0x0);
													}
												}
											} else {
												if (c.g8(g_flags + flag::HAS_NUTS_FROM_LAKE)) {
													c.s8(g_dlgOption1, 19);
												} else {
													c.s8(g_dlgOption1, 20);
												}
											}
										}
									}
								} else {
									c.s8(g_dlgOption1, 0);
								}
							} else {
								c.s8(g_flags + flag::ROOM28_MUSHY_NUT_PRESENT, 0);
								seqSetup1(c, {0x141, 0x8F}, resource(9, 0), 0x5, 0x0, 0x1, {0x1ED, 0x118}, 0x9, resource(1, 1831706), 0x1A, 0x0, 0x0, 0x1);
								defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x39EF), 0x1A, 0x1, {0x1ED, 0x117, 0x1F7, 0x121}, c.g8(g_flags + flag::ROOM28_MUSHY_NUT_PRESENT), {0x166, 0x154}, 0x11); // "Golanuß"
							}
						} else {
							seqSetup1(c, {0x71, 0x77}, resource(9, 2460662), 0x6, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
							c.s8(g_leaveRoom, 1);
							c.s8(g_chapter, 11);
							c.s8(g_room, room::R29_JUNGLE_PLATEAU);
							c.s8(g_flags + flag::SUSI_JOINED_HERO, 1);
						}
					} else {
						seqSetup1(c, {0x7A, 0x6A}, resource(9, 2438033), 0x6, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
					}
				}
			} else {
				if (c.argB(6) == dlg::GUSMAR) {
					if (c.argB(4) != 1) {
						if (c.argB(4) != 3) {
							if (c.argB(4) != 4) {
								if (c.argB(4) != 5) {
									if (c.argB(4) != 6) {
										if (c.argB(4) != 7) {
											if (c.argB(4) != 8) {
												if (c.argB(4) != 9) {
													if (c.argB(4) != 10) {
														if (c.argB(4) != 11) {
															if (c.argB(4) != 12) {
																if (c.argB(4) != 13) {
																	if (c.argB(4) != 14) {
																		if (c.argB(4) != 15) {
																			if (c.argB(4) == 16) {
																				if (c.g8(g_flags + flag::KNOWS_QUELTHAN_QUEST)) {
																					c.s8(g_dlgNpcNode, 0);
																				} else {
																					c.s8(g_dlgNpcNode, 54);
																				}
																			}
																		} else {
																			c.s8(g_flags + flag::GUSMAR_FRIENDLY_BRIEF, 1);
																		}
																	} else {
																		c.s8(g_flags + flag::GUSMAR_FRIENDLY_FULL, 1);
																	}
																} else {
																	if (c.g8(g_flags + flag::GUSMAR_FRIENDLY_FULL)) {
																		c.s8(g_dlgOption1, 90);
																		c.s8(g_dlgOption2, 91);
																		c.s8(g_dlgOption3, 92);
																	} else {
																		if (c.g8(g_flags + flag::KNOWS_QUELTHAN_QUEST)) {
																			c.s8(g_dlgOption1, 90);
																			c.s8(g_dlgOption2, 91);
																			c.s8(g_dlgOption3, 92);
																		} else {
																			if (c.g8(g_flags + flag::GUSMAR_FRIENDLY_BRIEF)) {
																				c.s8(g_dlgOption1, 93);
																				c.s8(g_dlgOption2, 94);
																				c.s8(g_dlgOption3, 95);
																			}
																		}
																	}
																}
															} else {
																c.s8(g_flags + flag::GUSMAR_SENT_HERO_AWAY_TWICE, 1);
																c.s8(g_flags + flag::GUSMAR_SENT_HERO_AWAY_ONCE, 0);
															}
														} else {
															c.s8(g_flags + flag::SEKAMIDOOR_PARTING_TALK_DONE, 1);
															c.s8(g_flags + flag::ROOM19_CRATE_HIDDEN, 1);
															c.s8(g_flags + flag::KNOWS_QUELTHAN_QUEST, 1);
															c.s16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) - 10));
															c.s8(g_flags + flag::GUSMAR_SENT_HERO_AWAY_ONCE, 0);
															c.s8(g_flags + flag::GUSMAR_SENT_HERO_AWAY_TWICE, 0);
															c.s8(g_flags + flag::GUSMAR_FRIENDLY_FULL, 0);
															c.s8(g_flags + flag::GUSMAR_FRIENDLY_BRIEF, 0);
															if ((int16_t)c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) <= 5) {
																if ((int16_t)c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) < 0) {
																	c.s16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W) - 1));
																}
															} else {
																c.s16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W) + 1));
															}
														}
													} else {
														c.s8(g_flags + flag::SEKAMIDOOR_PARTING_TALK_DONE, 1);
														c.s8(g_flags + flag::ROOM19_CRATE_HIDDEN, 1);
														c.s8(g_flags + flag::KNOWS_QUELTHAN_QUEST, 1);
														c.s8(g_flags + flag::GUSMAR_SENT_HERO_AWAY_ONCE, 0);
														c.s8(g_flags + flag::GUSMAR_SENT_HERO_AWAY_TWICE, 0);
														c.s8(g_flags + flag::GUSMAR_FRIENDLY_FULL, 0);
														c.s8(g_flags + flag::GUSMAR_FRIENDLY_BRIEF, 0);
														if ((int16_t)c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) <= 5) {
															if ((int16_t)c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) < 0) {
																c.s16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W) - 1));
															}
														} else {
															c.s16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W) + 1));
														}
													}
												} else {
													c.s8(g_flags + flag::SEKAMIDOOR_PARTING_TALK_DONE, 1);
													c.s8(g_flags + flag::ROOM19_CRATE_HIDDEN, 1);
													c.s8(g_flags + flag::KNOWS_QUELTHAN_QUEST, 1);
													c.s16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) + 10));
													c.s8(g_flags + flag::GUSMAR_SENT_HERO_AWAY_ONCE, 0);
													c.s8(g_flags + flag::GUSMAR_SENT_HERO_AWAY_TWICE, 0);
													c.s8(g_flags + flag::GUSMAR_FRIENDLY_FULL, 0);
													c.s8(g_flags + flag::GUSMAR_FRIENDLY_BRIEF, 0);
													if ((int16_t)c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) <= 5) {
														if ((int16_t)c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) < 0) {
															c.s16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W) - 1));
														}
													} else {
														c.s16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W) + 1));
													}
												}
											} else {
												c.s8(g_flags + flag::SEKAMIDOOR_PARTING_TALK_DONE, 1);
												c.s8(g_flags + flag::ROOM19_CRATE_HIDDEN, 1);
												c.s8(g_flags + flag::KNOWS_QUELTHAN_QUEST, 1);
												if ((int16_t)c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) > 5) {
													c.s16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W) + 1));
												}
											}
										} else {
											c.s16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) - 10));
										}
									} else {
										c.s16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) + 10));
									}
								} else {
									c.s8(g_flags + flag::SEKAMIDOOR_PARTING_TALK_DONE, 1);
									c.s8(g_flags + flag::ROOM19_CRATE_HIDDEN, 1);
									c.s8(g_flags + flag::GUSMAR_FRIENDLY_BRIEF, 1);
									c.s8(g_flags + flag::KNOWS_QUELTHAN_QUEST, 1);
									c.s8(g_flags + flag::GUSMAR_FRIENDLY_FULL, 0);
									c.s8(g_flags + flag::GUSMAR_SENT_HERO_AWAY_ONCE, 0);
									c.s8(g_flags + flag::GUSMAR_SENT_HERO_AWAY_TWICE, 0);
								}
							} else {
								c.s8(g_flags + flag::GUSMAR_SENT_HERO_AWAY_ONCE, 0);
								c.s8(g_flags + flag::GUSMAR_SENT_HERO_AWAY_TWICE, 0);
								c.s8(g_flags + flag::GUSMAR_FRIENDLY_FULL, 1);
							}
						} else {
							c.s8(g_flags + flag::ASKED_GUSMAR_SAFURIL_HID_QUELTHAN, 1);
						}
					} else {
						if (c.g8(g_flags + flag::GUSMAR_SENT_HERO_AWAY_ONCE)) {
							c.s8(g_flags + flag::GUSMAR_SENT_HERO_AWAY_ONCE, 0);
							c.s8(g_flags + flag::GUSMAR_SENT_HERO_AWAY_TWICE, 1);
						} else {
							c.s8(g_flags + flag::GUSMAR_SENT_HERO_AWAY_ONCE, 1);
						}
					}
				} else {
					if (c.argB(6) == dlg::MAOMI_QUEL_THAN_RETURN) {
						if (c.argB(4) != 1) {
							if (c.argB(4) != 2) {
								if (c.argB(4) != 3) {
									if (c.argB(4) != 4) {
										if (c.argB(4) != 5) {
											if (c.argB(4) == 6) {
												seqSetup1(c, {0x0, 0x0}, resource(11, 3070042), 0xA, 0x0, 0x1, {0x115, 0x113}, 0x9, resource(1, 3329953), 0x0, 0x0, 0x0, 0x0);
												c.callFar(22, 0x032E, Args().w(0x41).w(0x128).w(0x9).w(0xCB).w(0x6C4A).w(0x0)); // PlaceObject
												c.callFar(22, 0x032E, Args().w(0x1E3).w(0x127).w(0x9).w(0xCB).w(0x75A2).w(0x0)); // PlaceObject
												c.s8(g_flags + flag::KNOWS_QUELTHAN_QUEST, 0);
												c.callFar(5, 0x20CE, Args().w(0x858).w(0xEA90)); // LoadMask
												defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x3A02), 0x1C, 0x1, {0x44, 0x12B, 0x72, 0x152}, 0x1, {0x74, 0x158}, 0x66); // "Steinquader"
												defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x3A02), 0x1D, 0x1, {0x1E4, 0x127, 0x214, 0x152}, 0x1, {0x1D0, 0x14F}, 0x11); // "Steinquader"
												defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x3A02), 0x1E, 0x1, {0x125, 0x120, 0x13B, 0x136}, 0x1, {0x12D, 0x137}, 0x77); // "Steinquader"
												if ((int16_t)c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) < 26) {
													if ((int16_t)c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) < 16) {
														if ((int16_t)c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) < -20) {
															if ((int16_t)c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) >= -10000) {
																c.s16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W) - 2));
															}
														} else {
															if ((int16_t)c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) <= -1) {
																c.s16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W) - 1));
															}
														}
													} else {
														c.s16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W) + 1));
													}
												} else {
													if ((int16_t)c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) <= 10000) {
														c.s16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W) + 2));
													}
												}
											}
										} else {
											seqSetup1(c, {0x8B, 0xB6}, resource(11, 2877450), 0x6, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x1);
											seqAfterStates(c, {0x4, 0x1}, {0x5, 0x1}, {c.g8(g_dialogNpcObj), 0x1});
											c.s8(g_flags + flag::QUELTHAN_IN_TEMPLE_HOLE, 1);
											c.s8(g_flags + flag::ROOM20_STONE_BLOCKS_RAISED, 1);
											c.s8(g_flags + flag::ROOM20_QUELTHAN_SEQ_DONE, 1);
											c.s8(g_flags + flag::ROOM20_MIRROR_HOLLOWS_ACTIVE, 1);
										}
									} else {
										seqSetup1(c, {0x8B, 0xB6}, resource(11, 2666408), 0x6, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x1);
										seqAfterStates(c, {0x4, 0x1}, {0x5, 0x1}, {c.g8(g_dialogNpcObj), 0x1});
									}
								} else {
									c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x22))); // DialogAskForItem
									if (c.g8(g_dlgChosenItem) != item::QUEL_THAN) {
										c.s8(g_dlgNpcNode, 16);
									} else {
										c.s8(g_dlgNpcNode, 12);
										c.callFar(22, 0x0849, Args().w(item::QUEL_THAN)); // InventoryRemove
										c.callFar(22, 0x0508, Args()); // HotspotsEnable
										c.s8(g_flags + flag::HAS_QUELTHAN_FROM_CELL, 0);
									}
								}
							} else {
								c.s16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) + 10));
							}
						} else {
							c.s16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) - 10));
						}
					} else {
						if (c.argB(6) == dlg::MAOMI_MIRROR_LEGEND) {
							if (c.argB(4) != 1) {
								if (c.argB(4) != 2) {
									if (c.argB(4) != 3) {
										if (c.argB(4) != 4) {
											if (c.argB(4) != 5) {
												if (c.argB(4) != 6) {
													if (c.argB(4) != 7) {
														if (c.argB(4) != 8) {
															if (c.argB(4) == 9) {
																c.s8(g_flags + flag::MAOMI_TOLD_STABLEMASTER_VANISHED, 1);
															}
														} else {
															c.s8(g_flags + flag::SEKAMIDOOR_PARTING_TALK_DONE, 1);
														}
													} else {
														c.s8(g_flags + flag::SEKAMIDOOR_PARTING_TALK_DONE, 1);
														c.s8(g_flags + flag::MAOMI_STAYS_WITH_GUSMAR, 1);
														c.s8(g_flags + flag::ROOM2F_REBELS_DOLMONAR_STAGE, 1);
														c.s8(g_flags + flag::REBELS_AT_TAVERN_TABLE, 1);
														c.s16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) + 10));
														if ((int16_t)c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) < 26) {
															if ((int16_t)c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) < 16) {
																if ((int16_t)c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) < -15) {
																	if ((int16_t)c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) >= -10000) {
																		c.s16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W) - 2));
																	}
																} else {
																	if ((int16_t)c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) <= -1) {
																		c.s16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W) - 1));
																	}
																}
															} else {
																c.s16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W) + 1));
															}
														} else {
															if ((int16_t)c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) <= 10000) {
																c.s16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W) + 2));
															}
														}
													}
												} else {
													c.s8(g_flags + flag::SEKAMIDOOR_PARTING_TALK_DONE, 1);
													c.s8(g_flags + flag::MAOMI_STAYS_WITH_GUSMAR, 1);
													c.s8(g_flags + flag::ROOM2F_REBELS_DOLMONAR_STAGE, 1);
													c.s8(g_flags + flag::REBELS_AT_TAVERN_TABLE, 1);
													c.s16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) - 10));
													if ((int16_t)c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) < 26) {
														if ((int16_t)c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) < 16) {
															if ((int16_t)c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) < -15) {
																if ((int16_t)c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) >= -10000) {
																	c.s16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W) - 2));
																}
															} else {
																if ((int16_t)c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) <= -1) {
																	c.s16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W) - 1));
																}
															}
														} else {
															c.s16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W) + 1));
														}
													} else {
														if ((int16_t)c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) <= 10000) {
															c.s16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W) + 2));
														}
													}
												}
											} else {
												c.s8(g_flags + flag::SEKAMIDOOR_PARTING_TALK_DONE, 1);
												c.s8(g_flags + flag::MAOMI_STAYS_WITH_GUSMAR, 1);
												c.s8(g_flags + flag::ROOM2F_REBELS_DOLMONAR_STAGE, 1);
												c.s8(g_flags + flag::REBELS_AT_TAVERN_TABLE, 1);
												if ((int16_t)c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) < 26) {
													if ((int16_t)c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) < 16) {
														if ((int16_t)c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) < -15) {
															if ((int16_t)c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) >= -10000) {
																c.s16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W) - 2));
															}
														} else {
															if ((int16_t)c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) <= -1) {
																c.s16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W) - 1));
															}
														}
													} else {
														c.s16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W) + 1));
													}
												} else {
													if ((int16_t)c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) <= 10000) {
														c.s16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W) + 2));
													}
												}
											}
										} else {
											if (c.g8(g_flags + flag::MAOMI_DEFENDED_HER_LOOKS)) {
												c.s8(g_dlgOption1, 16);
												c.s8(g_dlgOption2, 17);
											} else {
												c.s8(g_dlgOption1, 14);
												c.s8(g_dlgOption2, 15);
											}
										}
									} else {
										c.s8(g_flags + flag::MAOMI_DEFENDED_HER_LOOKS, 1);
									}
								} else {
									c.s16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) + 10));
								}
							} else {
								c.s16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) - 10));
							}
						} else {
							if (c.argB(6) == dlg::MAOMI_MIRRORS_RETURN) {
								if (c.argB(4) != 1) {
									if (c.argB(4) != 2) {
										if (c.argB(4) != 3) {
											if (c.argB(4) != 4) {
												if (c.argB(4) != 5) {
													if (c.argB(4) == 6) {
														c.s8(g_leaveRoom, 1);
														c.s8(g_room, room::R22_MAN_AT_TABLE);
														c.s8(g_flags + flag::ROOM22_MIRROR_CUTSCENE_PENDING, 1);
														if ((int16_t)c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) < 26) {
															if ((int16_t)c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) < 16) {
																if ((int16_t)c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) < -15) {
																	if ((int16_t)c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) >= -10000) {
																		c.s16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W) - 2));
																	}
																} else {
																	if ((int16_t)c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) <= -1) {
																		c.s16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W) - 1));
																	}
																}
															} else {
																c.s16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W) + 1));
															}
														} else {
															if ((int16_t)c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) <= 10000) {
																c.s16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W) + 2));
															}
														}
													}
												} else {
													c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x1F))); // DialogAskForItem
													if (c.g8(g_dlgChosenItem) != item::MIRRORS) {
														c.s8(g_dlgNpcNode, 12);
													} else {
														seqSetup1(c, {0x4C, 0xA9}, resource(11, 4149511), 0x7, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0xFFFF, 0x42, 0x1);
														c.s8(g_dlgNpcNode, 11);
														c.s8(g_flags + flag::HAS_MAGIC_MIRRORS, 0);
													}
												}
											} else {
												seqSetup2(c, {0x52, 0xA7}, {0x10B, 0xA6}, resource(11, 3627577), resource(11, 3836882), 0x6, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
												seqAfterStates(c, {0x4, 0x1}, {0x5, 0x1}, {c.g8(g_dialogNpcObj), 0x1});
											}
										} else {
											c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x1F))); // DialogAskForItem
											c.s16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) + 10));
											if (c.g8(g_dlgChosenItem) != item::MIRRORS) {
												c.s8(g_dlgNpcNode, 9);
											} else {
												seqSetup1(c, {0x4C, 0xA9}, resource(11, 4149511), 0x7, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0xFFFF, 0x42, 0x1);
												c.s8(g_dlgNpcNode, 8);
												c.s8(g_flags + flag::HAS_MAGIC_MIRRORS, 0);
											}
										}
									} else {
										c.s16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) - 10));
									}
								} else {
									c.s16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) + 10));
								}
							} else {
								if (c.argB(6) == dlg::MAOMI_CRYSTAL_RETURN) {
									if (c.argB(4) != 1) {
										if (c.argB(4) != 2) {
											if (c.argB(4) != 3) {
												if (c.argB(4) != 4) {
													if (c.argB(4) == 5) {
														seqSetup1(c, {0x23, 0xC8}, resource(11, 4548315), 0x6, 0x0, 0x1, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
														seqAfterStates(c, {0x5, 0x1}, {0x0, 0x0}, {0x0, 0x0});
													}
												} else {
													seqSetup1(c, {0x23, 0xC8}, resource(11, 4438337), 0x6, 0x0, 0x1, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
													seqAfterStates(c, {0x5, 0x1}, {0x0, 0x0}, {0x0, 0x0});
												}
											} else {
												seqSetup1(c, {0x23, 0xC8}, resource(11, 4206211), 0x6, 0x0, 0x1, {0x53, 0xF8}, 0x9, resource(1, 3340177), 0x0, 0x0, 0x0, 0x0);
												seqAfterStates(c, {0x4, 0x1}, {0x5, 0x1}, {0x0, 0x0});
												seqHeroExit(c, {0x0, 0x0}, 0x0, {0xAB, 0x165}, 0x55, 0x0);
												c.s8((uint16_t)((uint16_t)(c.g8(g_dialogNpcObj) * 0x377) + 0x3635), 255);
												c.s8(g_flags + flag::MAOMI_FAREWELL_DONE, 1);
											}
										} else {
											c.s16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W) + 1));
											if ((int16_t)c.g16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W) < 9) {
												if ((int16_t)c.g16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W) < 5) {
													c.s8(g_dlgNpcNode, 4);
												} else {
													c.s8(g_dlgNpcNode, 5);
												}
											} else {
												if ((int16_t)c.g16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W) > 1000) {
													c.s8(g_dlgNpcNode, 4);
												} else {
													c.s8(g_dlgNpcNode, 6);
												}
											}
										}
									} else {
										c.s16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W) - 1));
										if ((int16_t)c.g16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W) < 9) {
											if ((int16_t)c.g16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W) < 5) {
												c.s8(g_dlgNpcNode, 4);
											} else {
												c.s8(g_dlgNpcNode, 5);
											}
										} else {
											if ((int16_t)c.g16(g_flags + flag::MAOMI_AFFECTION_COUNTER_W) > 1000) {
												c.s8(g_dlgNpcNode, 4);
											} else {
												c.s8(g_dlgNpcNode, 6);
											}
										}
									}
								} else {
									if (c.argB(6) != 29) {
										if (c.argB(6) == dlg::POLICEMAN) {
											if (c.argB(4) != 1) {
												if (c.argB(4) != 2) {
													if (c.argB(4) != 3) {
														if (c.argB(4) != 4) {
															if (c.argB(4) != 5) {
																if (c.argB(4) != 6) {
																	if (c.argB(4) != 7) {
																		if (c.argB(4) == 8) {
																			seqSetup1(c, {0x126, 0xB9}, resource(6, 5131135), 0x0, 0x2, 0x1, {0x187, 0x102}, 0x9, resource(1, 1352187), 0x0, 0x0, 0x0, 0x0);
																			setObjectStates(c, {0x4, 0x1, 0x1}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0});
																		}
																	} else {
																		c.s8(g_flags + flag::TAVERN_KOLLIE_INTIMIDATED, 1);
																	}
																} else {
																	c.s8(g_flags + flag::TAVERN_KOLLIE_INTIMIDATED, 1);
																	c.s8(g_flags + flag::KOLLIE_BLUFFED_AND_RELEASED, 1);
																}
															} else {
																c.s8(g_leaveRoom, 1);
																c.s8(g_room, room::R0D_CELL_102);
																c.s8(g_flags + flag::HERO_ARRESTED_PENDING_CELL, 1);
																c.s8(g_chapter, 6);
															}
														} else {
															c.s8(g_flags + flag::KOLLIE_REVEALED_TRANSPORT, 1);
														}
													} else {
														if (c.g8(g_flags + flag::KNOWS_QUELTHAN_QUEST)) {
															c.s8(g_dlgOption1, 15);
															c.s8(g_dlgOption2, 16);
															c.s8(g_dlgOption3, 17);
														} else {
															c.s8(g_dlgOption1, 1);
															c.s8(g_dlgOption2, 2);
															c.s8(g_dlgOption3, 3);
														}
													}
												} else {
													c.s8(g_flags + flag::MET_TAVERN_KOLLIE, 1);
												}
											} else {
												c.s8(g_leaveRoom, 1);
												c.s8(g_room, room::R0D_CELL_102);
												c.s8(g_flags + flag::HERO_ARRESTED_PENDING_CELL, 1);
												c.s8(g_chapter, 6);
											}
										} else {
											if (c.argB(6) == dlg::QUALBERT_PACKAGE_OFFER) {
												if (c.argB(4) != 1) {
													if (c.argB(4) != 2) {
														if (c.argB(4) != 3) {
															if (c.argB(4) != 4) {
																if (c.argB(4) == 5) {
																	c.callFar(19, 0x7503, Args().w(item::PACKAGE).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // DialogReceiveItem
																	c.s8(g_flags + flag::GOT_PACKAGE_FROM_QUALBERT, 1);
																	c.s8(g_flags + flag::QUALBERT_DEAL_35_FOLINT, 1);
																}
															} else {
																c.callFar(19, 0x7503, Args().w(item::PACKAGE).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // DialogReceiveItem
																c.s8(g_flags + flag::GOT_PACKAGE_FROM_QUALBERT, 1);
																c.s8(g_flags + flag::QUALBERT_DEAL_25_FOLINT, 1);
															}
														} else {
															c.s8(g_flags + flag::QUALBERT_MET_OFFER_DECLINED, 0);
														}
													} else {
														c.callFar(19, 0x7503, Args().w(item::PACKAGE).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // DialogReceiveItem
														c.s8(g_flags + flag::GOT_PACKAGE_FROM_QUALBERT, 1);
														c.s8(g_flags + flag::QUALBERT_DEAL_PAY_LATER, 1);
													}
												} else {
													c.s8(g_flags + flag::QUALBERT_MET_OFFER_DECLINED, 1);
												}
											} else {
												if (c.argB(6) == dlg::DIKTOR) {
													if (c.argB(4) != 1) {
														if (c.argB(4) != 2) {
															if (c.argB(4) != 3) {
																if (c.argB(4) != 4) {
																	if (c.argB(4) != 5) {
																		if (c.argB(4) != 6) {
																			if (c.argB(4) != 7) {
																				if (c.argB(4) != 8) {
																					if (c.argB(4) != 9) {
																						if (c.argB(4) != 10) {
																							if (c.argB(4) != 11) {
																								if (c.argB(4) == 12) {
																									if (c.g8(g_flags + flag::ROOM31_DIKTOR_RESUME_CHJANT)) {
																										c.s8(g_dlgOption1, 10);
																									} else {
																										if (c.g8(g_flags + flag::ROOM31_DIKTOR_RESUME_DIKTOR)) {
																											c.s8(g_dlgOption1, 20);
																										} else {
																											if (c.g8(g_flags + flag::ROOM31_DIKTOR_RESUME_BRANDMARK)) {
																												if (c.g8(g_flags + flag::HAS_STINKPILZ)) {
																													c.s8(g_dlgOption1, 23);
																													c.s8(g_dlgOption2, 32);
																													c.s8(g_dlgOption3, 33);
																												} else {
																													if (c.g8(g_flags + flag::HAS_GREYWHITE_MUSHROOM)) {
																														c.s8(g_dlgOption1, 23);
																														c.s8(g_dlgOption2, 32);
																														c.s8(g_dlgOption3, 33);
																													} else {
																														if (c.g8(g_flags + flag::HAS_FLOWER_TO_SELL)) {
																															c.s8(g_dlgOption1, 23);
																															c.s8(g_dlgOption2, 32);
																															c.s8(g_dlgOption3, 33);
																														} else {
																															if (c.g8(g_flags + flag::HAS_ROOT_TO_SELL)) {
																																c.s8(g_dlgOption1, 23);
																																c.s8(g_dlgOption2, 32);
																																c.s8(g_dlgOption3, 33);
																															} else {
																																c.s8(g_dlgOption1, 23);
																															}
																														}
																													}
																												}
																											} else {
																												if (c.g8(g_flags + flag::ROOM31_DIKTOR_RESUME_TWO_BRANDS)) {
																													if (c.g8(g_flags + flag::HAS_STINKPILZ)) {
																														c.s8(g_dlgOption1, 26);
																														c.s8(g_dlgOption2, 32);
																														c.s8(g_dlgOption3, 33);
																													} else {
																														if (c.g8(g_flags + flag::HAS_GREYWHITE_MUSHROOM)) {
																															c.s8(g_dlgOption1, 26);
																															c.s8(g_dlgOption2, 32);
																															c.s8(g_dlgOption3, 33);
																														} else {
																															if (c.g8(g_flags + flag::HAS_FLOWER_TO_SELL)) {
																																c.s8(g_dlgOption1, 26);
																																c.s8(g_dlgOption2, 32);
																																c.s8(g_dlgOption3, 33);
																															} else {
																																if (c.g8(g_flags + flag::HAS_ROOT_TO_SELL)) {
																																	c.s8(g_dlgOption1, 26);
																																	c.s8(g_dlgOption2, 32);
																																	c.s8(g_dlgOption3, 33);
																																} else {
																																	c.s8(g_dlgOption1, 26);
																																}
																															}
																														}
																													}
																												}
																											}
																										}
																									}
																								} else {
																									if (c.argB(4) != 13) {
																										if (c.argB(4) != 14) {
																											if (c.argB(4) != 15) {
																												if (c.argB(4) != 16) {
																													if (c.argB(4) != 17) {
																														if (c.argB(4) != 18) {
																															if (c.argB(4) != 19) {
																																if (c.argB(4) != 20) {
																																	if (c.argB(4) == 21) {
																																		c.s8(g_flags + flag::KNOWS_DRAKKEN_ENCLAVE_RUINS, 1);
																																	}
																																} else {
																																	c.callFar(19, 0x7503, Args().w(item::MONEY).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // DialogReceiveItem
																																	c.s8(g_flags + flag::MONEY_FOLINT, (uint8_t)(c.g8(g_flags + flag::MONEY_FOLINT) + 70));
																																}
																															} else {
																																c.callFar(19, 0x7503, Args().w(item::MONEY).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // DialogReceiveItem
																																c.s8(g_flags + flag::MONEY_FOLINT, (uint8_t)(c.g8(g_flags + flag::MONEY_FOLINT) + 10));
																															}
																														} else {
																															c.callFar(22, 0x0849, Args().w(item::ROOT)); // InventoryRemove
																															c.callFar(22, 0x0508, Args()); // HotspotsEnable
																															c.s8(g_flags + flag::HAS_ROOT_TO_SELL, 0);
																														}
																													} else {
																														c.s8(g_flags + flag::HAS_ROOT_TO_SELL, 1);
																													}
																												} else {
																													c.callFar(22, 0x0849, Args().w(item::FLOWER)); // InventoryRemove
																													c.callFar(22, 0x0508, Args()); // HotspotsEnable
																													c.s8(g_flags + flag::HAS_FLOWER_TO_SELL, 0);
																												}
																											} else {
																												c.s8(g_flags + flag::HAS_FLOWER_TO_SELL, 1);
																											}
																										} else {
																											if (c.g8(g_flags + flag::ROOM31_DIKTOR_TALK_COMPLETE)) {
																												c.s8(g_dlgOption1, 7);
																												c.s8(g_dlgOption2, 8);
																											} else {
																												if (c.g8(g_flags + flag::ROOM31_DIKTOR_RESUME_BRANDMARK)) {
																													c.s8(g_dlgOption1, 23);
																												} else {
																													if (c.g8(g_flags + flag::ROOM31_DIKTOR_RESUME_TWO_BRANDS)) {
																														c.s8(g_dlgOption1, 26);
																													}
																												}
																											}
																										}
																									} else {
																										c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x12))); // DialogAskForItem
																										if (c.g8(g_dlgChosenItem) != item::FLOWER) {
																											if (c.g8(g_dlgChosenItem) == item::STINK_MUSHROOM) {
																												c.s8(g_dlgNpcNode, 23);
																											} else {
																												if (c.g8(g_dlgChosenItem) != item::GREYWHITE_MUSHROOM) {
																													if (c.g8(g_dlgChosenItem) != item::ROOT) {
																														c.s8(g_dlgNpcNode, 26);
																													} else {
																														c.s8(g_dlgNpcNode, 25);
																													}
																												} else {
																													c.s8(g_dlgNpcNode, 23);
																												}
																											}
																										} else {
																											c.s8(g_dlgNpcNode, 24);
																										}
																									}
																								}
																							} else {
																								c.s8(g_flags + flag::ROOM31_DIKTOR_TALK_COMPLETE, 1);
																							}
																						} else {
																							if (c.g8(g_flags + flag::ROOM31_DIKTOR_TALK_COMPLETE)) {
																								c.s8(g_flags + flag::ROOM31_DIKTOR_RESUME_TWO_BRANDS, 0);
																							} else {
																								c.s8(g_flags + flag::ROOM31_DIKTOR_RESUME_TWO_BRANDS, 1);
																							}
																						}
																					} else {
																						c.s8(g_flags + flag::ROOM31_DIKTOR_RESUME_TWO_BRANDS, 0);
																					}
																				} else {
																					if (c.g8(g_flags + flag::ROOM31_DIKTOR_TALK_COMPLETE)) {
																						c.s8(g_flags + flag::ROOM31_DIKTOR_RESUME_BRANDMARK, 0);
																					} else {
																						c.s8(g_flags + flag::ROOM31_DIKTOR_RESUME_BRANDMARK, 1);
																					}
																				}
																			} else {
																				c.s8(g_flags + flag::ROOM31_DIKTOR_RESUME_BRANDMARK, 0);
																			}
																		} else {
																			c.s8(g_flags + flag::ROOM31_DIKTOR_RESUME_DIKTOR, 1);
																		}
																	} else {
																		c.s8(g_flags + flag::ROOM31_DIKTOR_RESUME_DIKTOR, 0);
																	}
																} else {
																	c.s8(g_flags + flag::HEARD_ALINA_SICK_MULLOOH_STORY, 1);
																}
															} else {
																c.s8(g_flags + flag::ROOM31_DIKTOR_RESUME_CHJANT, 1);
															}
														} else {
															c.s8(g_flags + flag::ROOM31_DIKTOR_RESUME_CHJANT, 0);
														}
													} else {
														c.s8(g_flags + flag::MET_DIKTOR, 1);
													}
												} else {
													if (c.argB(6) == dlg::QUALBERT_PAYMENT) {
														if (c.argB(4) != 1) {
															if (c.argB(4) != 2) {
																if (c.argB(4) != 3) {
																	if (c.argB(4) != 4) {
																		if (c.argB(4) == 5) {
																			c.s8(g_flags + flag::QUALBERT_PAID_DELIVERY_REWARD, 1);
																		}
																	} else {
																		c.callFar(19, 0x7503, Args().w(item::MONEY).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // DialogReceiveItem
																		c.s8(g_flags + flag::MONEY_FOLINT, (uint8_t)(c.g8(g_flags + flag::MONEY_FOLINT) + 35));
																	}
																} else {
																	c.callFar(19, 0x7503, Args().w(item::MONEY).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // DialogReceiveItem
																	c.s8(g_flags + flag::MONEY_FOLINT, (uint8_t)(c.g8(g_flags + flag::MONEY_FOLINT) + 25));
																}
															} else {
																c.callFar(19, 0x7503, Args().w(item::MONEY).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // DialogReceiveItem
																c.s8(g_flags + flag::MONEY_FOLINT, (uint8_t)(c.g8(g_flags + flag::MONEY_FOLINT) + 10));
															}
														} else {
															if (c.g8(g_flags + flag::QUALBERT_DEAL_35_FOLINT)) {
																c.s8(g_dlgNpcNode, 7);
															} else {
																if (c.g8(g_flags + flag::QUALBERT_DEAL_25_FOLINT)) {
																	c.s8(g_dlgNpcNode, 6);
																} else {
																	if (c.g8(g_flags + flag::QUALBERT_DEAL_PAY_LATER)) {
																		c.s8(g_dlgNpcNode, 5);
																	}
																}
															}
														}
													} else {
														if (c.argB(6) == dlg::QUALBERT_PIE) {
															if (c.argB(4) == 1) {
																c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x13))); // DialogAskForItem
																if (c.g8(g_dlgChosenItem) == item::CREAM_PIE) {
																	c.s8(g_dlgNpcNode, 4);
																	c.s8(g_flags + flag::CREAM_PIE_1_CARRIED, 0);
																	c.s8(g_flags + flag::QUALBERT_PIE_DONE_UNUSED, 1);
																	c.s8(g_flags + flag::QUALBERT_HIT_WITH_PIE, 1);
																	c.s8(g_flags + flag::QUALBERT_IN_INN, 0);
																	if (c.g8(g_flags + flag::LECTURE_TICKET_BOUGHT)) {
																		c.s8(g_flags + flag::LECTURE_PENDING, 1);
																	}
																	seqSetup2(c, {0x186, 0xBE}, {0x189, 0x8D}, resource(6, 5135417), resource(6, 5346774), 0x6, 0x0, 0x1, {0x1C9, 0xE8}, 0x9, resource(1, 1594882), 0x13, 0xFFFF, 0x20, 0x1);
																	setSoundCue(c, 0x1, 0x3, 0x43, 0x0, 0x0);
																	c.callFar(22, 0x31DB, Args().w(0x1BE).w(0x96).p(codeStr(c, SEG, 0x3A0E)).p(codeStr(c, SEG, 0x3A32)).p(codeStr(c, SEG, 0x3A51)).p(codeStr(c, SEG, 0x3A51)).p(codeStr(c, SEG, 0x3A51)).w(0x69).w(0x8C).w(0x11)); // SetTalkTarget "Pfui Deibel ! So eine Gemeinheit..." "...wo ist die nächste Dusche ?"
																	setObjectStates(c, {0x4, 0x1, 0x1}, {0x7, 0x1, 0x1}, {0x0, 0x0, 0x0});
																} else {
																	if (c.g8(g_dlgChosenItem) == item::CREAM_PIE_2) {
																		c.s8(g_dlgNpcNode, 4);
																		c.s8(g_flags + flag::CREAM_PIE_2_CARRIED, 0);
																		c.s8(g_flags + flag::QUALBERT_PIE_DONE_UNUSED, 1);
																		c.s8(g_flags + flag::QUALBERT_HIT_WITH_PIE, 1);
																		c.s8(g_flags + flag::QUALBERT_IN_INN, 0);
																		if (c.g8(g_flags + flag::LECTURE_TICKET_BOUGHT)) {
																			c.s8(g_flags + flag::LECTURE_PENDING, 1);
																		}
																		seqSetup2(c, {0x186, 0xBE}, {0x189, 0x8D}, resource(6, 5135417), resource(6, 5346774), 0x6, 0x0, 0x1, {0x1C9, 0xE8}, 0x9, resource(1, 1594882), 0x13, 0xFFFF, 0x21, 0x1);
																		setSoundCue(c, 0x1, 0x3, 0x43, 0x0, 0x0);
																		c.callFar(22, 0x31DB, Args().w(0x1BE).w(0x96).p(codeStr(c, SEG, 0x3A0E)).p(codeStr(c, SEG, 0x3A32)).p(codeStr(c, SEG, 0x3A51)).p(codeStr(c, SEG, 0x3A51)).p(codeStr(c, SEG, 0x3A51)).w(0x69).w(0x8C).w(0x11)); // SetTalkTarget "Pfui Deibel ! So eine Gemeinheit..." "...wo ist die nächste Dusche ?"
																		setObjectStates(c, {0x4, 0x1, 0x1}, {0x7, 0x1, 0x1}, {0x0, 0x0, 0x0});
																	} else {
																		c.s8(g_dlgNpcNode, 5);
																	}
																}
															}
														} else {
															if (c.argB(6) == dlg::INN_KEEPER_DRINKS) {
																if (c.argB(4) != 1) {
																	if (c.argB(4) != 2) {
																		if (c.argB(4) != 5) {
																			if (c.argB(4) != 6) {
																				if (c.argB(4) != 7) {
																					if (c.argB(4) != 8) {
																						if (c.argB(4) != 9) {
																							if (c.argB(4) != 10) {
																								if (c.argB(4) != 11) {
																									if (c.argB(4) == 12) {
																										c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x14))); // DialogAskForItem
																										if (c.g8(g_dlgChosenItem) == item::BEER_CAN) {
																											if (c.g8(g_flags + flag::QUALBERT_IN_INN)) {
																												seqSetup1(c, {0x186, 0xBE}, resource(6, 6969358), 0x6, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0xFFFF, 0x22, 0x1);
																												seqAfterStates(c, {0x6, 0x1}, {0x4, 0x1}, {0x0, 0x0});
																											} else {
																												seqSetup1(c, {0x186, 0xBE}, resource(6, 6872068), 0x6, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0xFFFF, 0x22, 0x1);
																												seqAfterStates(c, {0x6, 0x1}, {0x0, 0x0}, {0x0, 0x0});
																											}
																											setSoundCue(c, 0x1, 0x1, 0x92, 0x1, 0xFFAB);
																											setSoundCue(c, 0x2, 0x2, 0xAC, 0x0, 0x0);
																											c.s8(g_dlgNpcNode, 21);
																											c.s8(g_flags + flag::HAS_BEER_CAN, 0);
																										} else {
																											c.s8(g_dlgNpcNode, 22);
																										}
																									} else {
																										if (c.argB(4) != 13) {
																											if (c.argB(4) != 14) {
																												if (c.argB(4) != 15) {
																													if (c.argB(4) != 16) {
																														if (c.argB(4) == 17) {
																															seqSetup1(c, {0x186, 0xBE}, resource(6, 6071328), 0x5, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x1);
																															setSoundCue(c, 0x1, 0x1, 0x2D, 0x1, 0x4B);
																															setSoundCue(c, 0x2, 0x2, 0x4C, 0x0, 0x0);
																															if (c.g8(g_flags + flag::QUALBERT_IN_INN)) {
																																seqAfterStates(c, {0x6, 0x1}, {0x4, 0x1}, {0x0, 0x0});
																															} else {
																																seqAfterStates(c, {0x6, 0x1}, {0x0, 0x0}, {0x0, 0x0});
																															}
																														}
																													} else {
																														seqSetup1(c, {0x186, 0xBE}, resource(6, 5976898), 0x5, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x1);
																														setSoundCue(c, 0x1, 0x1, 0x2D, 0x1, 0x4B);
																														setSoundCue(c, 0x2, 0x2, 0x4C, 0x0, 0x0);
																														if (c.g8(g_flags + flag::QUALBERT_IN_INN)) {
																															seqAfterStates(c, {0x6, 0x1}, {0x4, 0x1}, {0x0, 0x0});
																														} else {
																															seqAfterStates(c, {0x6, 0x1}, {0x0, 0x0}, {0x0, 0x0});
																														}
																													}
																												} else {
																													c.s8(g_flags + flag::WIRT_BOUGHT_BEER_RECIPE, 1);
																												}
																											} else {
																												c.callFar(19, 0x7503, Args().w(item::MONEY).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // DialogReceiveItem
																												c.s8(g_flags + flag::MONEY_FOLINT, (uint8_t)(c.g8(g_flags + flag::MONEY_FOLINT) + 25));
																											}
																										} else {
																											c.s8(g_flags + flag::WIRT_RECIPE_PRICE_DECLINED, 1);
																										}
																									}
																								} else {
																									if (c.g8(g_flags + flag::HEARD_OF_LAKKASOOR)) {
																										c.s8(g_dlgOption1, 1);
																										c.s8(g_dlgOption2, 33);
																										c.s8(g_dlgOption3, 34);
																									} else {
																										if (c.g8(g_flags + flag::ATTENDED_DRAGON_LECTURE)) {
																											c.s8(g_dlgOption1, 1);
																											c.s8(g_dlgOption2, 33);
																										} else {
																											c.s8(g_dlgOption1, 1);
																										}
																									}
																								}
																							} else {
																								c.s8(g_flags + flag::WIRT_WANTS_BEER_RECIPE, 1);
																							}
																						} else {
																							if (c.g8(g_flags + flag::HAS_BEER_CAN)) {
																								c.s8(g_dlgOption1, 20);
																								c.s8(g_dlgOption2, 25);
																							} else {
																								c.s8(g_dlgOption1, 19);
																								c.s8(g_dlgOption2, 20);
																							}
																						}
																					} else {
																						c.s8(g_flags + flag::TALKED_TO_WIRT, 1);
																					}
																				} else {
																					c.s8(g_flags + flag::TALKED_TO_WIRT, 1);
																				}
																			} else {
																				c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x14))); // DialogAskForItem
																				if (c.g8(g_dlgChosenItem) != item::MONEY) {
																					if (c.g8(g_dlgChosenItem) != item::MONEY) {
																						c.s8(g_dlgNpcNode, 19);
																					} else {
																						if (c.g8(g_flags + flag::MONEY_FOLINT) >= 10) {
																							c.s8(g_dlgNpcNode, 19);
																						} else {
																							c.s8(g_dlgNpcNode, 10);
																						}
																					}
																				} else {
																					if (c.g8(g_flags + flag::MONEY_FOLINT) <= 9) {
																						c.s8(g_dlgNpcNode, 10);
																					} else {
																						c.s8(g_dlgNpcNode, 30);
																						c.s8(g_flags + flag::MONEY_FOLINT, (uint8_t)(c.g8(g_flags + flag::MONEY_FOLINT) - 10));
																					}
																				}
																			}
																		} else {
																			c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x14))); // DialogAskForItem
																			if (c.g8(g_dlgChosenItem) != item::MONEY) {
																				if (c.g8(g_dlgChosenItem) != item::MONEY) {
																					c.s8(g_dlgNpcNode, 18);
																				} else {
																					if (c.g8(g_flags + flag::MONEY_FOLINT) >= 2) {
																						c.s8(g_dlgNpcNode, 18);
																					} else {
																						c.s8(g_dlgNpcNode, 9);
																					}
																				}
																			} else {
																				if (c.g8(g_flags + flag::MONEY_FOLINT) <= 1) {
																					c.s8(g_dlgNpcNode, 9);
																				} else {
																					c.s8(g_dlgNpcNode, 8);
																					c.s8(g_flags + flag::MONEY_FOLINT, (uint8_t)(c.g8(g_flags + flag::MONEY_FOLINT) - 2));
																				}
																			}
																		}
																	} else {
																		c.s8(g_flags + flag::ASKED_WIRT_FOR_BEER, 1);
																	}
																} else {
																	if (c.g8(g_flags + flag::ASKED_WIRT_FOR_BEER)) {
																		c.s8(g_dlgOption1, 4);
																		c.s8(g_dlgOption2, 5);
																		c.s8(g_dlgOption3, 24);
																	} else {
																		c.s8(g_dlgOption1, 3);
																		c.s8(g_dlgOption2, 4);
																		c.s8(g_dlgOption3, 5);
																		c.s8(g_dlgOption4, 24);
																	}
																}
															} else {
																if (c.argB(6) == dlg::INN_KEEPER_BEER_RECIPE) {
																	if (c.argB(4) == 1) {
																		c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x14))); // DialogAskForItem
																		if (c.g8(g_dlgChosenItem) == item::BEER_CAN) {
																			if (c.g8(g_flags + flag::QUALBERT_IN_INN)) {
																				seqSetup1(c, {0x186, 0xBE}, resource(6, 6969358), 0x6, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0xFFFF, 0x22, 0x1);
																				seqAfterStates(c, {0x6, 0x1}, {0x4, 0x1}, {0x0, 0x0});
																			} else {
																				seqSetup1(c, {0x186, 0xBE}, resource(6, 6872068), 0x6, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0xFFFF, 0x22, 0x1);
																				seqAfterStates(c, {0x6, 0x1}, {0x0, 0x0}, {0x0, 0x0});
																			}
																			c.s8(g_dlgNpcNode, 2);
																			c.s8(g_flags + flag::HAS_BEER_CAN, 0);
																		} else {
																			c.s8(g_dlgNpcNode, 4);
																		}
																	} else {
																		if (c.argB(4) != 2) {
																			if (c.argB(4) != 3) {
																				if (c.argB(4) != 4) {
																					if (c.argB(4) == 5) {
																						if (c.g8(g_flags + flag::ATTENDED_DRAGON_LECTURE)) {
																							c.s8(g_dlgOption1, 7);
																							c.s8(g_dlgOption2, 9);
																						} else {
																							if (c.g8(g_flags + flag::HEARD_OF_LAKKASOOR)) {
																								c.s8(g_dlgOption1, 7);
																								c.s8(g_dlgOption2, 8);
																								c.s8(g_dlgOption3, 9);
																							} else {
																								c.s8(g_dlgOption1, 9);
																							}
																						}
																					}
																				} else {
																					c.s8(g_flags + flag::WIRT_BOUGHT_BEER_RECIPE, 1);
																				}
																			} else {
																				c.callFar(19, 0x7503, Args().w(item::MONEY).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // DialogReceiveItem
																				c.s8(g_flags + flag::MONEY_FOLINT, (uint8_t)(c.g8(g_flags + flag::MONEY_FOLINT) + 25));
																			}
																		} else {
																			if (c.g8(g_flags + flag::ATTENDED_DRAGON_LECTURE)) {
																				c.s8(g_dlgOption1, 5);
																				c.s8(g_dlgOption2, 7);
																			} else {
																				if (c.g8(g_flags + flag::HEARD_OF_LAKKASOOR)) {
																					c.s8(g_dlgOption1, 5);
																					c.s8(g_dlgOption2, 7);
																					c.s8(g_dlgOption3, 8);
																				} else {
																					c.s8(g_dlgOption1, 5);
																				}
																			}
																		}
																	}
																} else {
																	if (c.argB(6) == dlg::DOLMONAR_LECTURE_QUESTIONS) {
																		if (c.argB(4) != 1) {
																			if (c.argB(4) != 2) {
																				if (c.argB(4) != 3) {
																					if (c.argB(4) != 4) {
																						if (c.argB(4) != 5) {
																							if (c.argB(4) != 6) {
																								if (c.argB(4) != 7) {
																									if (c.argB(4) != 8) {
																										if (c.argB(4) != 9) {
																											if (c.argB(4) != 10) {
																												if (c.argB(4) != 11) {
																													if (c.argB(4) != 12) {
																														if (c.argB(4) == 13) {
																															seqSetup1(c, {0x0, 0x0}, resource(9, 1766004), 0x6, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
																															setObjectStates(c, {0x9, 0x0, 0x1}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0});
																															seqHeroExit(c, {0x1DA, 0x100}, 0xFF88, {0x0, 0x0}, 0x0, 0x1);
																															c.s8(g_hero + obj::LAYER, 3);
																															c.callFar(24, 0x3D65, Args().p(c.ds((uint16_t)((uint16_t)(c.g8(g_dialogNpcObj) * 0x377) + 0x3633))).w(0x1)); // SpriteSetFree
																															spriteSetLoad(c, c.ds((uint16_t)((uint16_t)(c.g8(g_dialogNpcObj) * 0x377) + 0x3633)), resource(7, 345781), 0x0);
																															objectInit(c, c.ds((uint16_t)((uint16_t)(c.g8(g_dialogNpcObj) * 0x377) + 0x3633)), {0x1DA, 0x100}, 0x1451F, 0xFF88, 0x6, 0x4, 0x0, 0x0);
																															c.callFar(24, 0x4D6B, Args().p(c.ds((uint16_t)((uint16_t)(c.g8(g_dialogNpcObj) * 0x377) + 0x3633))).w(0x1).w(0x2)); // ObjectSetAnimMode8
																															c.s8((uint16_t)((uint16_t)(c.g8(g_dialogNpcObj) * 0x377) + 0x3985), 0);
																															c.s8((uint16_t)((uint16_t)(c.g8(g_dialogNpcObj) * 0x377) + 0x3635), 255);
																														} else {
																															if (c.argB(4) != 14) {
																																if (c.argB(4) == 15) {
																																	c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x15))); // DialogAskForItem
																																	if (c.g8(g_dlgChosenItem) == item::CREAM_PIE) {
																																		c.s8(g_dlgNpcNode, 26);
																																		c.s8(g_flags + flag::CREAM_PIE_1_CARRIED, 0);
																																		seqSetup1(c, {0x144, 0x78}, resource(9, 1766887), 0x5, 0x0, 0x1, {0x1F5, 0x9D}, 0x9, resource(1, 2138745), 0x0, 0xFFFF, 0x20, 0x1);
																																	} else {
																																		if (c.g8(g_dlgChosenItem) != item::CREAM_PIE_2) {
																																			c.s8(g_dlgNpcNode, 27);
																																		} else {
																																			c.s8(g_dlgNpcNode, 26);
																																			c.s8(g_flags + flag::CREAM_PIE_2_CARRIED, 0);
																																			seqSetup1(c, {0x144, 0x78}, resource(9, 1766887), 0x5, 0x0, 0x1, {0x1F5, 0x9D}, 0x9, resource(1, 2138745), 0x0, 0xFFFF, 0x21, 0x1);
																																		}
																																	}
																																} else {
																																	if (c.argB(4) != 16) {
																																		if (c.argB(4) != 17) {
																																			if (c.argB(4) != 18) {
																																				if (c.argB(4) != 19) {
																																					if (c.argB(4) != 20) {
																																						if (c.argB(4) == 21) {
																																							seqSetup1(c, {0x0, 0x0}, resource(9, 1766004), 0x6, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
																																							seqHeroExit(c, {0xD2, 0x153}, 0x66, {0x0, 0x0}, 0x0, 0x1);
																																							c.s8(g_hero + obj::LAYER, 3);
																																							c.callFar(24, 0x3D65, Args().p(c.ds((uint16_t)((uint16_t)(c.g8(g_dialogNpcObj) * 0x377) + 0x3633))).w(0x1)); // SpriteSetFree
																																							spriteSetLoad(c, c.ds((uint16_t)((uint16_t)(c.g8(g_dialogNpcObj) * 0x377) + 0x3633)), resource(2, 407475), 0x0);
																																							objectInit(c, c.ds((uint16_t)((uint16_t)(c.g8(g_dialogNpcObj) * 0x377) + 0x3633)), {0xD2, 0x153}, 0x1451F, 0x66, 0x4, 0x4, 0x0, 0x0);
																																							c.callFar(24, 0x4D6B, Args().p(c.ds((uint16_t)((uint16_t)(c.g8(g_dialogNpcObj) * 0x377) + 0x3633))).w(0x1).w(0x2)); // ObjectSetAnimMode8
																																							c.s8((uint16_t)((uint16_t)(c.g8(g_dialogNpcObj) * 0x377) + 0x3985), 0);
																																							c.s8((uint16_t)((uint16_t)(c.g8(g_dialogNpcObj) * 0x377) + 0x3635), 255);
																																						} else {
																																							if (c.argB(4) != 22) {
																																								if (c.argB(4) == 23) {
																																									c.s8(g_flags + flag::ASKED_LECTURER_ABOUT_WILD_DRAGONS, 1);
																																								}
																																							} else {
																																								seqSetup1(c, {0xF, 0x2B}, resource(9, 2040683), 0x6, 0x0, 0x1, {0x80, 0x61}, 0x9, resource(1, 1613341), 0x0, 0x0, 0x0, 0x1);
																																								setObjectStates(c, {0x5, 0x1, 0x1}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0});
																																							}
																																						}
																																					} else {
																																						seqSetup1(c, {0xEA, 0xBC}, resource(9, 2019083), 0x7, 0x0, 0x1, {0xED, 0xCC}, 0x3, resource(1, 2172296), 0x0, 0x0, 0x0, 0x1);
																																					}
																																				} else {
																																					seqSetup1(c, {0x144, 0x78}, resource(9, 1935498), 0x6, 0x0, 0x1, {0x1B9, 0x8C}, 0x9, resource(1, 2129051), 0x15, 0x0, 0x0, 0x0);
																																					c.callFar(22, 0x02CA, Args().w(0x7)); // SeqAfterHide
																																					setObjectStates(c, {0x9, 0x1, 0x1}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0});
																																				}
																																			} else {
																																				seqSetup1(c, {0xEA, 0xBC}, resource(9, 1997666), 0x7, 0x0, 0x1, {0xED, 0xCC}, 0x3, resource(1, 2144872), 0x0, 0x0, 0x0, 0x1);
																																				setObjectStates(c, {0x8, 0x1, 0x1}, {0x0, 0x0, 0x0}, {0x0, 0x0, 0x0});
																																			}
																																		} else {
																																			seqSetup1(c, {0x144, 0x78}, resource(9, 1766013), 0x6, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
																																			c.s8(g_leaveRoom, 1);
																																			c.s8(g_room, room::R0D_CELL_102);
																																			c.s8(g_flags + flag::HERO_ARRESTED_PENDING_CELL, 1);
																																			c.s8(g_chapter, 6);
																																		}
																																	}
																																}
																															}
																														}
																													} else {
																														seqSetup1(c, {0x144, 0x78}, resource(9, 1697522), 0x6, 0x0, 0x1, {0x1B9, 0x8C}, 0x9, resource(1, 2119357), 0x0, 0x0, 0x0, 0x1);
																														c.callFar(22, 0x02CA, Args().w(0x7)); // SeqAfterHide
																													}
																												}
																											} else {
																												c.s8(g_flags + flag::HEARD_OF_LAKKASOOR, 1);
																											}
																										} else {
																											if (!c.g8(g_flags + flag::ROOM25B_MEETING_WARNING_SEQ_DONE)) {
																												seqSetup1(c, {0x144, 0x78}, resource(9, 1639497), 0x6, 0x0, 0x1, {0x1BD, 0x94}, 0x9, resource(1, 1982285), 0x0, 0x0, 0x0, 0x1);
																												c.callFar(22, 0x02CA, Args().w(0x7)); // SeqAfterHide
																												c.s8(g_flags + flag::ROOM25B_MEETING_WARNING_SEQ_DONE, 1);
																											}
																										}
																									} else {
																										c.s8(g_flags + flag::DOLMONAR_ASKED_DRAGONMASTERS_FATE, 0);
																									}
																								} else {
																									c.s8(g_flags + flag::DOLMONAR_ASKED_DRAGONMASTERS_FATE, 1);
																								}
																							} else {
																								if (c.g8(g_flags + flag::DOLMONAR_ASKED_DRAGONMASTERS_FATE)) {
																									c.s8(g_dlgOption1, 16);
																									c.s8(g_dlgOption2, 17);
																								} else {
																									c.s8(g_dlgOption1, 16);
																									c.s8(g_dlgOption2, 17);
																									c.s8(g_dlgOption3, 18);
																								}
																							}
																						} else {
																							c.s8(g_flags + flag::DOLMONAR_ASKED_TAME_WILD_DRAGONS, 0);
																							c.s8(g_flags + flag::DOLMONAR_ASKED_DRAGON_VALUE, 0);
																						}
																					} else {
																						if (c.g8(g_flags + flag::DOLMONAR_ASKED_TAME_WILD_DRAGONS)) {
																							c.s8(g_dlgOption1, 4);
																						} else {
																							c.s8(g_dlgOption1, 2);
																							c.s8(g_dlgOption2, 4);
																						}
																					}
																				} else {
																					if (c.g8(g_flags + flag::DOLMONAR_ASKED_DRAGON_VALUE)) {
																						c.s8(g_dlgOption1, 4);
																					} else {
																						c.s8(g_dlgOption1, 3);
																						c.s8(g_dlgOption2, 4);
																					}
																				}
																			} else {
																				c.s8(g_flags + flag::DOLMONAR_ASKED_DRAGON_VALUE, 1);
																			}
																		} else {
																			c.s8(g_flags + flag::DOLMONAR_ASKED_TAME_WILD_DRAGONS, 1);
																		}
																	} else {
																		if (c.argB(6) == dlg::OSTHOR) {
																			if (c.argB(4) != 1) {
																				if (c.argB(4) != 2) {
																					if (c.argB(4) != 3) {
																						if (c.argB(4) != 4) {
																							if (c.argB(4) == 5) {
																								if (c.g8(g_flags + flag::BOUGHT_KNIFE_FROM_OSTHOR)) {
																									if (c.g8(g_flags + flag::BOUGHT_CLIMBING_GEAR)) {
																										if (c.g8(g_flags + flag::OSTHOR_UNUSED_8D)) {
																											c.s8(g_dlgOption1, 10);
																										} else {
																											c.s8(g_dlgOption1, 10);
																											c.s8(g_dlgOption2, 11);
																										}
																									} else {
																										if (c.g8(g_flags + flag::OSTHOR_UNUSED_8D)) {
																											c.s8(g_dlgOption1, 10);
																											c.s8(g_dlgOption2, 12);
																										} else {
																											c.s8(g_dlgOption1, 10);
																											c.s8(g_dlgOption2, 11);
																											c.s8(g_dlgOption3, 12);
																										}
																									}
																								} else {
																									if (c.g8(g_flags + flag::OSTHOR_UNUSED_8D)) {
																										if (c.g8(g_flags + flag::BOUGHT_CLIMBING_GEAR)) {
																											c.s8(g_dlgOption1, 9);
																											c.s8(g_dlgOption2, 10);
																										} else {
																											c.s8(g_dlgOption1, 9);
																											c.s8(g_dlgOption2, 10);
																											c.s8(g_dlgOption3, 12);
																										}
																									} else {
																										if (c.g8(g_flags + flag::BOUGHT_CLIMBING_GEAR)) {
																											c.s8(g_dlgOption1, 9);
																											c.s8(g_dlgOption2, 10);
																											c.s8(g_dlgOption3, 11);
																										} else {
																											c.s8(g_dlgOption1, 9);
																											c.s8(g_dlgOption2, 10);
																											c.s8(g_dlgOption3, 11);
																											c.s8(g_dlgOption4, 12);
																										}
																									}
																								}
																							} else {
																								if (c.argB(4) != 6) {
																									if (c.argB(4) != 7) {
																										if (c.argB(4) != 8) {
																											if (c.argB(4) != 9) {
																												if (c.argB(4) != 10) {
																													if (c.argB(4) != 11) {
																														if (c.argB(4) != 12) {
																															if (c.argB(4) != 13) {
																																if (c.argB(4) != 14) {
																																	if (c.argB(4) != 15) {
																																		if (c.argB(4) != 16) {
																																			if (c.argB(4) != 17) {
																																				if (c.argB(4) == 18) {
																																					c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x13))); // DialogAskForItem
																																					if (c.g8(g_dlgChosenItem) != item::MONEY) {
																																						if (c.g8(g_dlgChosenItem) != item::MONEY) {
																																							c.s8(g_dlgNpcNode, 17);
																																						} else {
																																							if (c.g8(g_flags + flag::MONEY_FOLINT) >= 8) {
																																								c.s8(g_dlgNpcNode, 17);
																																							} else {
																																								c.s8(g_dlgNpcNode, 16);
																																							}
																																						}
																																					} else {
																																						if (c.g8(g_flags + flag::MONEY_FOLINT) <= 7) {
																																							c.s8(g_dlgNpcNode, 16);
																																						} else {
																																							c.s8(g_dlgNpcNode, 15);
																																						}
																																					}
																																				}
																																			} else {
																																				c.callFar(19, 0x7503, Args().w(item::BEER_CAN).w(0x4).w(0xF8).w(0xD2).w(0x9).w(0xB0).w(0xE017).w(0x16)); // DialogReceiveItem
																																				c.s8(g_flags + flag::MONEY_FOLINT, (uint8_t)(c.g8(g_flags + flag::MONEY_FOLINT) - 20));
																																				c.s8(g_flags + flag::HAS_BEER_CAN, 1);
																																				c.s8(g_flags + flag::ROOM26_BOUGHT_CAN, 1);
																																			}
																																		} else {
																																			c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x13))); // DialogAskForItem
																																			if (c.g8(g_dlgChosenItem) != item::MONEY) {
																																				if (c.g8(g_dlgChosenItem) != item::MONEY) {
																																					c.s8(g_dlgNpcNode, 17);
																																				} else {
																																					if (c.g8(g_flags + flag::MONEY_FOLINT) >= 10) {
																																						c.s8(g_dlgNpcNode, 17);
																																					} else {
																																						c.s8(g_dlgNpcNode, 34);
																																					}
																																				}
																																			} else {
																																				if (c.g8(g_flags + flag::MONEY_FOLINT) <= 9) {
																																					c.s8(g_dlgNpcNode, 34);
																																				} else {
																																					c.s8(g_dlgNpcNode, 35);
																																				}
																																			}
																																		}
																																	} else {
																																		c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x13))); // DialogAskForItem
																																		if (c.g8(g_dlgChosenItem) != item::MONEY) {
																																			if (c.g8(g_dlgChosenItem) != item::MONEY) {
																																				c.s8(g_dlgNpcNode, 17);
																																			} else {
																																				if (c.g8(g_flags + flag::MONEY_FOLINT) >= 20) {
																																					c.s8(g_dlgNpcNode, 17);
																																				} else {
																																					c.s8(g_dlgNpcNode, 33);
																																				}
																																			}
																																		} else {
																																			if (c.g8(g_flags + flag::MONEY_FOLINT) <= 19) {
																																				c.s8(g_dlgNpcNode, 33);
																																			} else {
																																				c.s8(g_dlgNpcNode, 32);
																																			}
																																		}
																																	}
																																} else {
																																	c.callFar(19, 0x7503, Args().w(item::EQUIPMENT).w(0x4).w(0x1DF).w(0x115).w(0x9).w(0xB0).w(0xE186).w(0x14)); // DialogReceiveItem
																																	c.s8(g_flags + flag::MONEY_FOLINT, (uint8_t)(c.g8(g_flags + flag::MONEY_FOLINT) - 12));
																																	c.s8(g_flags + flag::BOUGHT_CLIMBING_GEAR, 1);
																																}
																															} else {
																																c.callFar(19, 0x7503, Args().w(item::BEER_CAN).w(0x4).w(0xF8).w(0xD2).w(0x9).w(0xB0).w(0xE017).w(0x16)); // DialogReceiveItem
																																c.s8(g_flags + flag::MONEY_FOLINT, (uint8_t)(c.g8(g_flags + flag::MONEY_FOLINT) - 10));
																																c.s8(g_flags + flag::HAS_BEER_CAN, 1);
																																c.s8(g_flags + flag::ROOM26_BOUGHT_CAN, 1);
																															}
																														} else {
																															c.callFar(19, 0x7503, Args().w(item::KNIFE).w(0x4).w(0x97).w(0x162).w(0x9).w(0xB0).w(0xDD40).w(0x17)); // DialogReceiveItem
																															c.s8(g_flags + flag::MONEY_FOLINT, (uint8_t)(c.g8(g_flags + flag::MONEY_FOLINT) - 8));
																															c.s8(g_flags + flag::BOUGHT_KNIFE_FROM_OSTHOR, 1);
																														}
																													} else {
																														c.callFar(19, 0x7503, Args().w(item::CREAM_PIE).w(0x4).w(0x82).w(0xAE).w(0x9).w(0xB0).w(0xD94A).w(0x15)); // DialogReceiveItem
																														c.s8(g_flags + flag::MONEY_FOLINT, (uint8_t)(c.g8(g_flags + flag::MONEY_FOLINT) - 3));
																														c.s8(g_flags + flag::OSTHOR_GAVE_BOTH_PIES, 1);
																														c.s8(g_flags + flag::CREAM_PIE_1_CARRIED, 1);
																														c.s8(g_flags + flag::CREAM_PIE_2_CARRIED, 1);
																														c.s8(g_flags + flag::ROOM26_BOUGHT_CREAM_PIES, 1);
																													}
																												} else {
																													c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x13))); // DialogAskForItem
																													if (c.g8(g_dlgChosenItem) != item::MONEY) {
																														if (c.g8(g_dlgChosenItem) != item::MONEY) {
																															c.s8(g_dlgNpcNode, 17);
																														} else {
																															if (c.g8(g_flags + flag::MONEY_FOLINT) >= 12) {
																																c.s8(g_dlgNpcNode, 17);
																															} else {
																																c.s8(g_dlgNpcNode, 28);
																															}
																														}
																													} else {
																														if (c.g8(g_flags + flag::MONEY_FOLINT) <= 11) {
																															c.s8(g_dlgNpcNode, 28);
																														} else {
																															c.s8(g_dlgNpcNode, 27);
																														}
																													}
																												}
																											} else {
																												c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x13))); // DialogAskForItem
																												if (c.g8(g_dlgChosenItem) != item::MONEY) {
																													if (c.g8(g_dlgChosenItem) != item::MONEY) {
																														c.s8(g_dlgNpcNode, 17);
																													} else {
																														if (c.g8(g_flags + flag::MONEY_FOLINT) >= 15) {
																															c.s8(g_dlgNpcNode, 17);
																														} else {
																															c.s8(g_dlgNpcNode, 26);
																														}
																													}
																												} else {
																													if (c.g8(g_flags + flag::MONEY_FOLINT) <= 14) {
																														c.s8(g_dlgNpcNode, 26);
																													} else {
																														c.s8(g_dlgNpcNode, 25);
																													}
																												}
																											}
																										} else {
																											c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x13))); // DialogAskForItem
																											if (c.g8(g_dlgChosenItem) != item::MONEY) {
																												if (c.g8(g_dlgChosenItem) != item::MONEY) {
																													c.s8(g_dlgNpcNode, 17);
																												} else {
																													if (c.g8(g_flags + flag::MONEY_FOLINT) >= 8) {
																														c.s8(g_dlgNpcNode, 17);
																													} else {
																														c.s8(g_dlgNpcNode, 24);
																													}
																												}
																											} else {
																												if (c.g8(g_flags + flag::MONEY_FOLINT) <= 7) {
																													c.s8(g_dlgNpcNode, 24);
																												} else {
																													c.s8(g_dlgNpcNode, 23);
																												}
																											}
																										}
																									} else {
																										c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x13))); // DialogAskForItem
																										if (c.g8(g_dlgChosenItem) != item::MONEY) {
																											if (c.g8(g_dlgChosenItem) != item::MONEY) {
																												c.s8(g_dlgNpcNode, 17);
																											} else {
																												if (c.g8(g_flags + flag::MONEY_FOLINT) >= 3) {
																													c.s8(g_dlgNpcNode, 17);
																												} else {
																													c.s8(g_dlgNpcNode, 20);
																												}
																											}
																										} else {
																											if (c.g8(g_flags + flag::MONEY_FOLINT) <= 2) {
																												c.s8(g_dlgNpcNode, 20);
																											} else {
																												c.s8(g_dlgNpcNode, 19);
																											}
																										}
																									}
																								} else {
																									c.callFar(19, 0x7503, Args().w(item::ADMISSION_TICKET).w(0x4).w(0x154).w(0x114).w(0x9).w(0x9F).w(0x407B).w(0x18)); // DialogReceiveItem
																									c.s8(g_flags + flag::MONEY_FOLINT, (uint8_t)(c.g8(g_flags + flag::MONEY_FOLINT) - 8));
																									c.s8(g_flags + flag::LECTURE_TICKET_BOUGHT, 1);
																									c.s8(g_flags + flag::ROOM26_BOUGHT_LECTURE_TICKET, 1);
																									if (!c.g8(g_flags + flag::QUALBERT_IN_INN)) {
																										c.s8(g_flags + flag::LECTURE_PENDING, 1);
																									}
																								}
																							}
																						} else {
																							if (c.g8(g_flags + flag::ROOM26_BOUGHT_CREAM_PIES)) {
																								if (c.g8(g_flags + flag::ROOM26_BOUGHT_CAN)) {
																									c.s8(g_dlgOption1, 5);
																									c.s8(g_dlgOption2, 6);
																								} else {
																									c.s8(g_dlgOption1, 5);
																									c.s8(g_dlgOption2, 6);
																									c.s8(g_dlgOption3, 8);
																								}
																							} else {
																								if (c.g8(g_flags + flag::ROOM26_BOUGHT_CAN)) {
																									c.s8(g_dlgOption1, 5);
																									c.s8(g_dlgOption2, 6);
																									c.s8(g_dlgOption3, 7);
																								} else {
																									if (c.g8(g_flags + flag::WIRT_BOUGHT_BEER_RECIPE)) {
																										c.s8(g_dlgOption1, 5);
																										c.s8(g_dlgOption2, 6);
																										c.s8(g_dlgOption3, 7);
																									} else {
																										c.s8(g_dlgOption1, 5);
																										c.s8(g_dlgOption2, 6);
																										c.s8(g_dlgOption3, 7);
																										c.s8(g_dlgOption4, 8);
																									}
																								}
																							}
																						}
																					} else {
																						if (c.g8(g_flags + flag::ROOM26_BOUGHT_LECTURE_TICKET)) {
																							c.s8(g_dlgOption1, 1);
																							c.s8(g_dlgOption2, 2);
																							c.s8(g_dlgOption3, 4);
																						} else {
																							c.s8(g_dlgOption1, 1);
																							c.s8(g_dlgOption2, 2);
																							c.s8(g_dlgOption3, 3);
																							c.s8(g_dlgOption4, 4);
																						}
																					}
																				} else {
																					if (c.g8(g_flags + flag::ROOM26_BOUGHT_LECTURE_TICKET)) {
																						c.s8(g_dlgOption1, 1);
																						c.s8(g_dlgOption2, 2);
																						c.s8(g_dlgOption3, 4);
																					} else {
																						c.s8(g_dlgOption1, 1);
																						c.s8(g_dlgOption2, 2);
																						c.s8(g_dlgOption3, 3);
																						c.s8(g_dlgOption4, 4);
																					}
																					c.s8(g_flags + flag::OSTHOR_GREETED_THIS_VISIT, 1);
																				}
																			} else {
																				c.s8(g_flags + flag::OSTHOR_GREETED_THIS_VISIT, 1);
																			}
																		}
																	}
																}
															}
														}
													}
												}
											}
										}
									} else {
										if (c.argB(4) != 1) {
											if (c.argB(4) == 2) {
												c.s8(g_flags + flag::CRYSTAL_DELIVERED_TO_CAL, 1);
												c.s8(g_chapter, 7);
												c.s8(g_leaveRoom, 1);
												c.s8(g_room, room::R20_SEKAMIDOOR);
											}
										} else {
											seqSetup1(c, {0x23, 0xC8}, resource(11, 4427237), 0x7, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
											seqAfterStates(c, {c.g8(g_dialogNpcObj), 0x1}, {0x0, 0x0}, {0x0, 0x0});
										}
									}
								}
							}
						}
					}
				}
			}
		}
	}
}

// procedure Room22ActionUnitInit   (1:238D), derived by tools/derive_setup.py
void Room22ActionUnitInit(Ctx &c) {
}

// procedure Room1FActionUnitInit   (1:2E61), derived by tools/derive_setup.py
void Room1FActionUnitInit(Ctx &c) {
}

// procedure Room28aActionUnitInit   (1:3253), derived by tools/derive_setup.py
void Room28aActionUnitInit(Ctx &c) {
}


// procedure OverviewStep   (3:56DB), derived by tools/derive_setup.py
void OverviewStep(Ctx &c) {
	c.s8(g_leaveRoom, 0);
	c.callFar(22, 0x7546, Args().w(0x0).w(0x1)); // ScrollInventory
	c.s16(g_depthBands + 8, 0x0);
	if (c.g8(g_overviewPos) > 15) {
		c.callFar(3, 0x23E8, Args()); // OverviewSetupB
	} else {
		c.callFar(3, 0x0458, Args()); // OverviewSetupA
	}
}

// procedure Room3AAction   (7:0128), derived by tools/derive_setup.py
void Room3AAction(Ctx &c) {
	constexpr int SEG = 7;
	auto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x004A, l); };
	if (c.g16(g_verb) == verb::WALK) {
		if (c.g16(g_action) != 31) {
			if (c.g16(g_action) == 21) {
				if (c.g8(g_flags + flag::ROOM3A_HERO_LEDGE_POS) == 1) {
					c.s8(g_flags + flag::ROOM3A_HERO_LEDGE_POS, 2);
					c.callFar(24, 0x3DAB, Args().p(c.ds(g_hero)).w(0xC1).w(0x14E)); // ObjectSetPos
					seqSetup1(c, {0x0, 0x0}, resource(9, 1766004), 0x6, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
					seqHeroExit(c, {0x93, 0x14E}, 0x55, {0x0, 0x0}, 0x0, 0x0);
					defineHotspot(c, {}, codeStr(c, SEG, 0x0002), 0x12, 0x2, {0xC6, 0x2F, 0x27F, 0x18F}, 0x1, {0x0, 0x0}, 0x77);
					defineHotspot(c, {}, codeStr(c, SEG, 0x0002), 0x13, 0x2, {0x80, 0x2F, 0xC6, 0x102}, 0x1, {0x0, 0x0}, 0x77);
					defineHotspot(c, {}, codeStr(c, SEG, 0x0002), 0x14, 0x2, {0x0, 0x14F, 0xC6, 0x18F}, 0x1, {0x0, 0x0}, 0x77);
					defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0004), 0x15, 0x2, {0x0, 0x136, 0x32, 0x17D}, 0x1, {0x0, 0x0}, 0x11);
					defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0004), 0x16, 0x2, {0x24E, 0xF1, 0x27F, 0x139}, 0x1, {0x0, 0x0}, 0xFF88);
					defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0004), 0x17, 0x2, {0x7F, 0x113, 0xB1, 0x150}, 0x1, {0xC0, 0x14E}, 0x11);
					defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0004), 0x18, 0x2, {0x0, 0xBE, 0x33, 0xF9}, 0x1, {0x2D, 0xF2}, 0x55);
					defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0004), 0x19, 0x2, {0x22E, 0x94, 0x262, 0xD8}, 0x1, {0x0, 0x0}, 0x11);
					defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x000E), 0x1A, 0x2, {0x61, 0x8B, 0x82, 0xAE}, c.g8(g_flags + flag::ROOM3A_PYRAMID_A_UP), {0x0, 0x0}, 0x55); // "Pyramide"
					defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x000E), 0x1B, 0x2, {0x78, 0x15D, 0x9E, 0x17B}, c.g8(g_flags + flag::ROOM3A_PYRAMID_B_UP), {0x0, 0x0}, 0x77); // "Pyramide"
					defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x000E), 0x1C, 0x2, {0x1A4, 0x88, 0x1C3, 0xAC}, c.g8(g_flags + flag::ROOM3A_PYRAMID_C_UP), {0x0, 0x0}, 0x77); // "Pyramide"
					defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0004), 0x1D, 0x2, {0x97, 0x89, 0xBE, 0xB0}, 0x1, {0x0, 0x0}, 0x77);
					if (c.g8(g_flags + flag::ROOM3A_GEM_REVEALED)) {
						defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x0017), 0x1E, 0x2, {0x13C, 0x130, 0x144, 0x138}, (!c.g8(g_flags + flag::ROOM3A_GEM_TAKEN)), {0x0, 0x0}, 0x77); // "Edelstein"
					} else {
						defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x0017), 0x1E, 0x2, {0x113, 0x82, 0x11C, 0x8D}, 0x1, {0x0, 0x0}, 0x77); // "Edelstein"
					}
					defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0021), 0x1F, 0x2, {0x229, 0x1FE, 0x27F, 0x18F}, 0x1, {0x0, 0x0}, 0x33); // "Ausgang"
				} else {
					if (c.g8(g_flags + flag::ROOM3A_HERO_LEDGE_POS) >= 2) {
						if (c.g8(g_flags + flag::ROOM3A_HERO_LEDGE_POS) <= 4) {
							say({0x0029}); // "Da führt kein direkter Weg hin !"
						}
					}
				}
			} else {
				if (c.g16(g_action) == 22) {
					if (c.g8(g_flags + flag::ROOM3A_HERO_LEDGE_POS) < 2) {
						if (c.g8(g_flags + flag::ROOM3A_HERO_LEDGE_POS) == 1) {
							c.s8(g_flags + flag::ROOM3A_HERO_LEDGE_POS, 4);
							c.callFar(24, 0x3DAB, Args().p(c.ds(g_hero)).w(0x272).w(0xCA)); // ObjectSetPos
							seqSetup1(c, {0x0, 0x0}, resource(9, 1766004), 0x6, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
							seqHeroExit(c, {0x251, 0xCA}, 0x55, {0x0, 0x0}, 0x0, 0x0);
							c.callFar(22, 0x5638, Args().w(0xCA)); // HeroScaleByY
							defineHotspot(c, {}, codeStr(c, SEG, 0x0002), 0x12, 0x2, {0x0, 0x2F, 0x1C8, 0x18F}, 0x1, {0x0, 0x0}, 0x33);
							defineHotspot(c, {}, codeStr(c, SEG, 0x0002), 0x13, 0x2, {0x1C8, 0xF4, 0x27F, 0x18F}, 0x1, {0x0, 0x0}, 0x33);
							defineHotspot(c, {}, codeStr(c, SEG, 0x0002), 0x14, 0x2, {0x276, 0x2F, 0x27F, 0x18F}, 0x1, {0x0, 0x0}, 0x33);
							defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0004), 0x15, 0x2, {0x0, 0x136, 0x32, 0x17D}, 0x1, {0x0, 0x0}, 0x33);
							defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0004), 0x16, 0x2, {0x24E, 0xF1, 0x27F, 0x139}, 0x1, {0x0, 0x0}, 0x33);
							defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0004), 0x17, 0x2, {0x7F, 0x113, 0xB1, 0x150}, 0x1, {0x0, 0x0}, 0x33);
							defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0004), 0x18, 0x2, {0x0, 0xBE, 0x33, 0xF9}, 0x1, {0x0, 0x0}, 0x33);
							defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0004), 0x19, 0x2, {0x22E, 0x94, 0x262, 0xD8}, 0x1, {0x26D, 0xCA}, 0x11);
							defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x000E), 0x1A, 0x2, {0x61, 0x8B, 0x82, 0xAE}, c.g8(g_flags + flag::ROOM3A_PYRAMID_A_UP), {0x0, 0x0}, 0x33); // "Pyramide"
							defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x000E), 0x1B, 0x2, {0x78, 0x15D, 0x9E, 0x17B}, c.g8(g_flags + flag::ROOM3A_PYRAMID_B_UP), {0x0, 0x0}, 0x33); // "Pyramide"
							defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::PRESS, 0x0}}, codeStr(c, SEG, 0x000E), 0x1C, 0x1, {0x1A4, 0x88, 0x1C3, 0xAC}, c.g8(g_flags + flag::ROOM3A_PYRAMID_C_UP), {0x1C7, 0xAE}, 0x55); // "Pyramide"
							defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0004), 0x1D, 0x2, {0x97, 0x89, 0xBE, 0xB0}, 0x1, {0x0, 0x0}, 0x33);
							if (c.g8(g_flags + flag::ROOM3A_GEM_REVEALED)) {
								defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x0017), 0x1E, 0x2, {0x13C, 0x130, 0x144, 0x138}, (!c.g8(g_flags + flag::ROOM3A_GEM_TAKEN)), {0x0, 0x0}, 0x77); // "Edelstein"
							} else {
								defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x0017), 0x1E, 0x2, {0x113, 0x82, 0x11C, 0x8D}, 0x1, {0x0, 0x0}, 0x77); // "Edelstein"
							}
							defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0021), 0x1F, 0x2, {0x229, 0x1FE, 0x27F, 0x18F}, 0x1, {0x0, 0x0}, 0x33); // "Ausgang"
						}
					} else {
						if (c.g8(g_flags + flag::ROOM3A_HERO_LEDGE_POS) <= 4) {
							say({0x0029}); // "Da führt kein direkter Weg hin !"
						}
					}
				} else {
					if (c.g16(g_action) == 23) {
						if (c.g8(g_flags + flag::ROOM3A_HERO_LEDGE_POS) == 1) {
							say({0x0029}); // "Da führt kein direkter Weg hin !"
						} else {
							if (c.g8(g_flags + flag::ROOM3A_HERO_LEDGE_POS) == 3) {
								say({0x0029}); // "Da führt kein direkter Weg hin !"
							} else {
								if (c.g8(g_flags + flag::ROOM3A_HERO_LEDGE_POS) != 4) {
									if (c.g8(g_flags + flag::ROOM3A_HERO_LEDGE_POS) == 2) {
										c.s8(g_flags + flag::ROOM3A_HERO_LEDGE_POS, 1);
										c.callFar(24, 0x3DAB, Args().p(c.ds(g_hero)).w(0x29).w(0x179)); // ObjectSetPos
										seqSetup1(c, {0x0, 0x0}, resource(9, 1766004), 0x6, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
										seqHeroExit(c, {0xE, 0x179}, 0x55, {0x0, 0x0}, 0x0, 0x0);
										defineHotspot(c, {}, codeStr(c, SEG, 0x0002), 0x12, 0x2, {0x0, 0x2F, 0xCA, 0x16C}, 0x1, {0x0, 0x0}, 0x77);
										defineHotspot(c, {}, codeStr(c, SEG, 0x0002), 0x13, 0x2, {0x1C2, 0x2F, 0x27F, 0x18F}, 0x1, {0x0, 0x0}, 0x77);
										defineHotspot(c, {}, codeStr(c, SEG, 0x0002), 0x14, 0x2, {0x0, 0x0, 0x1, 0x1}, 0x1, {0x0, 0x0}, 0x77);
										defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0004), 0x15, 0x2, {0x0, 0x136, 0x32, 0x17D}, 0x1, {0x29, 0x179}, 0x11);
										defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0004), 0x16, 0x2, {0x24E, 0xF1, 0x27F, 0x139}, 0x1, {0x231, 0x12D}, 0x55);
										defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0004), 0x17, 0x2, {0x7F, 0x113, 0xB1, 0x150}, 0x1, {0x0, 0x0}, 0x11);
										defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0004), 0x18, 0x2, {0x0, 0xBE, 0x33, 0xF9}, 0x1, {0x0, 0x0}, 0x11);
										defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0004), 0x19, 0x2, {0x22E, 0x94, 0x262, 0xD8}, 0x1, {0x0, 0x0}, 0x11);
										defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x000E), 0x1A, 0x2, {0x61, 0x8B, 0x82, 0xAE}, c.g8(g_flags + flag::ROOM3A_PYRAMID_A_UP), {0x0, 0x0}, 0x55); // "Pyramide"
										defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::PRESS, 0x0}}, codeStr(c, SEG, 0x000E), 0x1B, 0x1, {0x78, 0x15D, 0x9E, 0x17B}, c.g8(g_flags + flag::ROOM3A_PYRAMID_B_UP), {0xA5, 0x182}, 0x77); // "Pyramide"
										defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x000E), 0x1C, 0x2, {0x1A4, 0x88, 0x1C3, 0xAC}, c.g8(g_flags + flag::ROOM3A_PYRAMID_C_UP), {0x0, 0x0}, 0x77); // "Pyramide"
										defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0004), 0x1D, 0x2, {0x97, 0x89, 0xBE, 0xB0}, 0x1, {0x0, 0x0}, 0x77);
										if (c.g8(g_flags + flag::ROOM3A_GEM_REVEALED)) {
											defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x0017), 0x1E, 0x1, {0x13C, 0x130, 0x144, 0x138}, (!c.g8(g_flags + flag::ROOM3A_GEM_TAKEN)), {0x136, 0x136}, 0x77); // "Edelstein"
										} else {
											defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x0017), 0x1E, 0x2, {0x113, 0x82, 0x11C, 0x8D}, 0x1, {0x0, 0x0}, 0x77); // "Edelstein"
										}
										defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0021), 0x1F, 0x2, {0x229, 0x136, 0x27F, 0x18F}, 0x1, {0x27E, 0x189}, 0x11); // "Ausgang"
									}
								} else {
									say({0x0029}); // "Da führt kein direkter Weg hin !"
								}
							}
						}
					} else {
						if (c.g16(g_action) == 24) {
							if (c.g8(g_flags + flag::ROOM3A_HERO_LEDGE_POS) == 1) {
								say({0x0029}); // "Da führt kein direkter Weg hin !"
							} else {
								if (c.g8(g_flags + flag::ROOM3A_HERO_LEDGE_POS) == 3) {
									say({0x0029}); // "Da führt kein direkter Weg hin !"
								} else {
									if (c.g8(g_flags + flag::ROOM3A_HERO_LEDGE_POS) != 4) {
										if (c.g8(g_flags + flag::ROOM3A_HERO_LEDGE_POS) == 2) {
											c.s8(g_flags + flag::ROOM3A_HERO_LEDGE_POS, 3);
											c.callFar(24, 0x3DAB, Args().p(c.ds(g_hero)).w(0xB5).w(0xAF)); // ObjectSetPos
											seqSetup1(c, {0x0, 0x0}, resource(9, 1766004), 0x6, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
											seqHeroExit(c, {0x90, 0xAF}, 0x55, {0x0, 0x0}, 0x0, 0x0);
											defineHotspot(c, {}, codeStr(c, SEG, 0x0002), 0x12, 0x2, {0x0, 0x2F, 0x88, 0x18F}, 0x1, {0x0, 0x0}, 0x77);
											defineHotspot(c, {}, codeStr(c, SEG, 0x0002), 0x13, 0x2, {0x88, 0xF3, 0xB4, 0x18F}, 0x1, {0x0, 0x0}, 0x77);
											defineHotspot(c, {}, codeStr(c, SEG, 0x0002), 0x14, 0x2, {0xB4, 0x2F, 0x27F, 0x18F}, 0x1, {0x0, 0x0}, 0x77);
											defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0004), 0x15, 0x2, {0x0, 0x136, 0x32, 0x17D}, 0x1, {0x0, 0x0}, 0x11);
											defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0004), 0x16, 0x2, {0x24E, 0xF1, 0x27F, 0x139}, 0x1, {0x0, 0x0}, 0xFF88);
											defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0004), 0x17, 0x2, {0x7F, 0x113, 0xB1, 0x150}, 0x1, {0x0, 0x0}, 0x11);
											defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0004), 0x18, 0x2, {0x0, 0xBE, 0x33, 0xF9}, 0x1, {0x0, 0x0}, 0x11);
											defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0004), 0x19, 0x2, {0x22E, 0x94, 0x262, 0xD8}, 0x1, {0x0, 0x0}, 0x55);
											defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::PRESS, 0x0}}, codeStr(c, SEG, 0x000E), 0x1A, 0x1, {0x61, 0x8B, 0x82, 0xAE}, c.g8(g_flags + flag::ROOM3A_PYRAMID_A_UP), {0x87, 0xB0}, 0x55); // "Pyramide"
											defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x000E), 0x1B, 0x2, {0x78, 0x15D, 0x9E, 0x17B}, c.g8(g_flags + flag::ROOM3A_PYRAMID_B_UP), {0x0, 0x0}, 0x77); // "Pyramide"
											defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x000E), 0x1C, 0x2, {0x1A4, 0x88, 0x1C3, 0xAC}, c.g8(g_flags + flag::ROOM3A_PYRAMID_C_UP), {0x0, 0x0}, 0x77); // "Pyramide"
											defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0004), 0x1D, 0x2, {0x97, 0x89, 0xBE, 0xB0}, 0x1, {0xB2, 0xAF}, 0x11);
											if (c.g8(g_flags + flag::ROOM3A_GEM_REVEALED)) {
												defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x0017), 0x1E, 0x2, {0x13C, 0x130, 0x144, 0x138}, (!c.g8(g_flags + flag::ROOM3A_GEM_TAKEN)), {0x0, 0x0}, 0x77); // "Edelstein"
											} else {
												defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x0017), 0x1E, 0x2, {0x113, 0x82, 0x11C, 0x8D}, 0x1, {0x0, 0x0}, 0x77); // "Edelstein"
											}
											defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0021), 0x1F, 0x2, {0x229, 0x1FE, 0x27F, 0x18F}, 0x1, {0x0, 0x0}, 0x33); // "Ausgang"
										}
									} else {
										say({0x0029}); // "Da führt kein direkter Weg hin !"
									}
								}
							}
						} else {
							if (c.g16(g_action) == 29) {
								if (c.g8(g_flags + flag::ROOM3A_HERO_LEDGE_POS) == 1) {
									say({0x0029}); // "Da führt kein direkter Weg hin !"
								} else {
									if (c.g8(g_flags + flag::ROOM3A_HERO_LEDGE_POS) == 2) {
										say({0x0029}); // "Da führt kein direkter Weg hin !"
									} else {
										if (c.g8(g_flags + flag::ROOM3A_HERO_LEDGE_POS) != 4) {
											if (c.g8(g_flags + flag::ROOM3A_HERO_LEDGE_POS) == 3) {
												c.s8(g_flags + flag::ROOM3A_HERO_LEDGE_POS, 2);
												c.callFar(24, 0x3DAB, Args().p(c.ds(g_hero)).w(0x2D).w(0xF2)); // ObjectSetPos
												seqSetup1(c, {0x0, 0x0}, resource(9, 1766004), 0x6, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
												seqHeroExit(c, {0x19, 0xF2}, 0x55, {0x0, 0x0}, 0x0, 0x0);
												defineHotspot(c, {}, codeStr(c, SEG, 0x0002), 0x12, 0x2, {0xC6, 0x2F, 0x27F, 0x18F}, 0x1, {0x0, 0x0}, 0x77);
												defineHotspot(c, {}, codeStr(c, SEG, 0x0002), 0x13, 0x2, {0x80, 0x2F, 0xC6, 0x102}, 0x1, {0x0, 0x0}, 0x77);
												defineHotspot(c, {}, codeStr(c, SEG, 0x0002), 0x14, 0x2, {0x0, 0x14F, 0xC6, 0x18F}, 0x1, {0x0, 0x0}, 0x77);
												defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0004), 0x15, 0x2, {0x0, 0x136, 0x32, 0x17D}, 0x1, {0x0, 0x0}, 0x11);
												defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0004), 0x16, 0x2, {0x24E, 0xF1, 0x27F, 0x139}, 0x1, {0x0, 0x0}, 0xFF88);
												defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0004), 0x17, 0x2, {0x7F, 0x113, 0xB1, 0x150}, 0x1, {0xC0, 0x14E}, 0x11);
												defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0004), 0x18, 0x2, {0x0, 0xBE, 0x33, 0xF9}, 0x1, {0x2D, 0xF2}, 0x55);
												defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0004), 0x19, 0x2, {0x22E, 0x94, 0x262, 0xD8}, 0x1, {0x0, 0x0}, 0x11);
												defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x000E), 0x1A, 0x2, {0x61, 0x8B, 0x82, 0xAE}, c.g8(g_flags + flag::ROOM3A_PYRAMID_A_UP), {0x0, 0x0}, 0x55); // "Pyramide"
												defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x000E), 0x1B, 0x2, {0x78, 0x15D, 0x9E, 0x17B}, c.g8(g_flags + flag::ROOM3A_PYRAMID_B_UP), {0x0, 0x0}, 0x77); // "Pyramide"
												defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x000E), 0x1C, 0x2, {0x1A4, 0x88, 0x1C3, 0xAC}, c.g8(g_flags + flag::ROOM3A_PYRAMID_C_UP), {0x0, 0x0}, 0x77); // "Pyramide"
												defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0004), 0x1D, 0x2, {0x97, 0x89, 0xBE, 0xB0}, 0x1, {0x0, 0x0}, 0x77);
												if (c.g8(g_flags + flag::ROOM3A_GEM_REVEALED)) {
													defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x0017), 0x1E, 0x2, {0x13C, 0x130, 0x144, 0x138}, (!c.g8(g_flags + flag::ROOM3A_GEM_TAKEN)), {0x0, 0x0}, 0x77); // "Edelstein"
												} else {
													defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x0017), 0x1E, 0x2, {0x113, 0x82, 0x11C, 0x8D}, 0x1, {0x0, 0x0}, 0x77); // "Edelstein"
												}
												defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0021), 0x1F, 0x2, {0x229, 0x1FE, 0x27F, 0x18F}, 0x1, {0x0, 0x0}, 0x33); // "Ausgang"
											}
										} else {
											say({0x0029}); // "Da führt kein direkter Weg hin !"
										}
									}
								}
							} else {
								if (c.g16(g_action) == 25) {
									if (c.g8(g_flags + flag::ROOM3A_HERO_LEDGE_POS) >= 1) {
										if (c.g8(g_flags + flag::ROOM3A_HERO_LEDGE_POS) > 3) {
											if (c.g8(g_flags + flag::ROOM3A_HERO_LEDGE_POS) == 4) {
												c.s8(g_flags + flag::ROOM3A_HERO_LEDGE_POS, 1);
												c.callFar(24, 0x3DAB, Args().p(c.ds(g_hero)).w(0x22E).w(0x12D)); // ObjectSetPos
												seqSetup1(c, {0x0, 0x0}, resource(9, 1766004), 0x6, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0);
												seqHeroExit(c, {0x25A, 0x12D}, 0x11, {0x0, 0x0}, 0x0, 0x0);
												defineHotspot(c, {}, codeStr(c, SEG, 0x0002), 0x12, 0x2, {0x0, 0x2F, 0xCA, 0x16C}, 0x1, {0x0, 0x0}, 0x33);
												defineHotspot(c, {}, codeStr(c, SEG, 0x0002), 0x13, 0x2, {0x1C2, 0x2F, 0x27F, 0x131}, 0x1, {0x0, 0x0}, 0x33);
												defineHotspot(c, {}, codeStr(c, SEG, 0x0002), 0x14, 0x2, {0x0, 0x0, 0x1, 0x1}, 0x1, {0x0, 0x0}, 0x33);
												defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0004), 0x15, 0x2, {0x0, 0x136, 0x32, 0x17D}, 0x1, {0x29, 0x179}, 0x11);
												defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0004), 0x16, 0x2, {0x24E, 0xF1, 0x27F, 0x139}, 0x1, {0x231, 0x12D}, 0x55);
												defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0004), 0x17, 0x2, {0x7F, 0x113, 0xB1, 0x150}, 0x1, {0x0, 0x0}, 0x33);
												defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0004), 0x18, 0x2, {0x0, 0xBE, 0x33, 0xF9}, 0x1, {0x0, 0x0}, 0x33);
												defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0004), 0x19, 0x2, {0x22E, 0x94, 0x262, 0xD8}, 0x1, {0x0, 0x0}, 0x33);
												defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x000E), 0x1A, 0x2, {0x61, 0x8B, 0x82, 0xAE}, c.g8(g_flags + flag::ROOM3A_PYRAMID_A_UP), {0x0, 0x0}, 0x33); // "Pyramide"
												defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::PRESS, 0x0}}, codeStr(c, SEG, 0x000E), 0x1B, 0x1, {0x78, 0x15D, 0x9E, 0x17B}, c.g8(g_flags + flag::ROOM3A_PYRAMID_B_UP), {0xA5, 0x182}, 0x55); // "Pyramide"
												defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x000E), 0x1C, 0x2, {0x1A4, 0x88, 0x1C3, 0xAC}, c.g8(g_flags + flag::ROOM3A_PYRAMID_C_UP), {0x0, 0x0}, 0x33); // "Pyramide"
												defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0004), 0x1D, 0x2, {0x97, 0x89, 0xBE, 0xB0}, 0x1, {0x0, 0x0}, 0x33);
												if (c.g8(g_flags + flag::ROOM3A_GEM_REVEALED)) {
													defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x0017), 0x1E, 0x1, {0x13C, 0x130, 0x144, 0x138}, (!c.g8(g_flags + flag::ROOM3A_GEM_TAKEN)), {0x136, 0x136}, 0x77); // "Edelstein"
												} else {
													defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x0017), 0x1E, 0x2, {0x113, 0x82, 0x11C, 0x8D}, 0x1, {0x0, 0x0}, 0x77); // "Edelstein"
												}
												defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x0021), 0x1F, 0x2, {0x229, 0x1FE, 0x27F, 0x18F}, 0x1, {0x27E, 0x189}, 0x11); // "Ausgang"
											}
										} else {
											say({0x0029}); // "Da führt kein direkter Weg hin !"
										}
									}
								}
							}
						}
					}
				}
			}
		} else {
			c.s8(g_leaveRoom, 1);
			c.s8(g_room, room::R39_PYRAMID_PORTAL);
		}
	} else {
		if (c.g16(g_verb) == verb::EXAMINE) {
			if (c.g16(g_action) < 26) {
				if (c.g16(g_action) < 21) {
					defaultResponse(c);
				} else {
					say({0x0067}); // "Lauter Durchgänge."
				}
			} else {
				if (c.g16(g_action) > 28) {
					if (c.g16(g_action) != 30) {
						defaultResponse(c);
					} else {
						if (c.g8(g_flags + flag::ROOM3A_GEM_REVEALED)) {
							say({0x007A, 0x0091}); // "Ein kleiner Edelstein."
						} else {
							say({0x00B5, 0x0091}); // "Sieht so aus, als wäre da ein kleiner Edelstein."
						}
					}
				} else {
					say({0x004B}); // "Steinpyramiden ohne Ende..."
				}
			}
		} else {
			if (c.g16(g_verb) == verb::PRESS) {
				if (c.g16(g_action) != 26) {
					if (c.g16(g_action) == 27) {
						if (c.g8(g_flags + flag::ROOM3A_PYRAMID_C_PUSHED)) {
							c.callFar(22, 0x032E, Args().w(0x116).w(0x86).w(0x9).w(0xCB).w(0x53C1).w(0x0)); // PlaceObject
							seqSetup2(c, {0x59, 0xC5}, {0x108, 0x78}, resource(9, 9218560), resource(11, 2663586), 0x6, 0x0, 0x1, {0x75, 0x15B}, 0x9, resource(1, 3325322), 0x0, 0x0, 0x0, 0x0);
							defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::PRESS, 0x0}}, codeStr(c, SEG, 0x000E), 0x1B, 0x1, {0x78, 0x15D, 0x9E, 0x17B}, 0x0, {0xA5, 0x182}, 0x55); // "Pyramide"
							c.s8(g_flags + flag::ROOM3A_PYRAMID_B_UP, 0);
							c.s8(g_flags + flag::ROOM3A_GEM_REVEALED, 1);
							defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x0017), 0x1E, 0x1, {0x13C, 0x130, 0x144, 0x138}, 0x1, {0x136, 0x136}, 0x77); // "Edelstein"
						} else {
							say({0x00E6}); // "Die Pyramide ist blockiert."
						}
					} else {
						if (c.g16(g_action) == 28) {
							if (c.g8(g_flags + flag::ROOM3A_PYRAMID_A_PUSHED)) {
								seqSetup1(c, {0xC3, 0x57}, resource(11, 1697170), 0x6, 0x0, 0x1, {0x1A2, 0x88}, 0x9, resource(1, 3328725), 0x0, 0x0, 0x0, 0x0);
								defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x000E), 0x1C, 0x2, {0x1A4, 0x88, 0x1C3, 0xAC}, 0x0, {0x0, 0x0}, 0x33); // "Pyramide"
								c.s8(g_flags + flag::ROOM3A_PYRAMID_C_PUSHED, 1);
								c.s8(g_flags + flag::ROOM3A_PYRAMID_C_UP, 0);
							} else {
								say({0x00E6}); // "Die Pyramide ist blockiert."
							}
						} else {
							defaultResponse(c);
						}
					}
				} else {
					seqSetup1(c, {0x25, 0x18}, resource(9, 9210913), 0x6, 0x0, 0x1, {0x5F, 0x8A}, 0x9, resource(1, 3327350), 0x0, 0x0, 0x0, 0x0);
					defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x000E), 0x1A, 0x2, {0x61, 0x8B, 0x82, 0xAE}, 0x0, {0x0, 0x0}, 0x33); // "Pyramide"
					c.s8(g_flags + flag::ROOM3A_PYRAMID_A_PUSHED, 1);
					c.s8(g_flags + flag::ROOM3A_PYRAMID_A_UP, 0);
				}
			} else {
				if (c.g16(g_verb) == verb::TAKE) {
					if (c.g16(g_action) == 30) {
						if (c.g8(g_flags + flag::ROOM3A_HERO_LEDGE_POS) == 1) {
							if (c.g8(g_flags + flag::ROOM3A_GEM_REVEALED)) {
								heroUseAnim(c, codeStr(c, SEG, 0x004A), 0x4, resource(1, 3325268), {0x13E, 0x133}, 0x9, 0x1, item::TEMPLE_GEM_ROOM3A, 0x0);
								c.s8(g_flags + flag::ROOM3A_GEM_TAKEN, 1);
								setSoundCue(c, 0x1, 0x3, 0x6, 0x0, 0x0);
								c.s8(g_flags + flag::HAS_TEMPLE_GEM_ROOM3A, 1);
							} else {
								say({0x0102}); // "Da komme ich von hier aus nicht dran."
							}
						} else {
							say({0x0102}); // "Da komme ich von hier aus nicht dran."
						}
					} else {
						defaultResponse(c);
					}
				} else {
					defaultResponse(c);
				}
			}
		}
	}
}

// procedure Room3CbActionUnitInit   (8:18F5), derived by tools/derive_setup.py
void Room3CbActionUnitInit(Ctx &c) {
}

// procedure Room29ActionUnitInit   (8:1D35), derived by tools/derive_setup.py
void Room29ActionUnitInit(Ctx &c) {
}

// procedure Room2AActionUnitInit   (8:208F), derived by tools/derive_setup.py
void Room2AActionUnitInit(Ctx &c) {
}

// procedure Room2DActionUnitInit   (8:2537), derived by tools/derive_setup.py
void Room2DActionUnitInit(Ctx &c) {
}

// procedure Room1AActionUnitInit   (8:2818), derived by tools/derive_setup.py
void Room1AActionUnitInit(Ctx &c) {
}

// procedure Room19ActionUnitInit   (8:2C90), derived by tools/derive_setup.py
void Room19ActionUnitInit(Ctx &c) {
}

// procedure Room31ActionUnitInit   (8:3C3E), derived by tools/derive_setup.py
void Room31ActionUnitInit(Ctx &c) {
}

// procedure Room2CActionUnitInit   (9:0C4A), derived by tools/derive_setup.py
void Room2CActionUnitInit(Ctx &c) {
}

// procedure Room28bAction   (9:14E9), derived by tools/derive_setup.py
void Room28bAction(Ctx &c) {
	constexpr int SEG = 9;
	auto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x1050, l); };
	if (c.g16(g_verb) != verb::WALK) {
		if (c.g16(g_verb) == verb::onItem(verb::THROW_AT)) {
			if (c.g16(g_action) == 2020) {
				if (c.g8(g_flags + flag::ROOM28_DRAGON_PRESENT)) {
					if (c.g8(g_flags + flag::ROOM28_DRAGON_NOTICED)) {
						if (c.g8(g_flags + flag::DRAGON_KNOCKED_OUT)) {
							say({0x102D}); // "Der Flugdrache ist doch schon K.o."
						} else {
							seqSetup1(c, {0x141, 0x8F}, resource(6, 6163481), 0x5, 0x0, 0x1, {0x1D0, 0xA3}, 0x9, resource(1, 1759109), 0x0, 0xFFFF, 0x14, 0x1);
							setSoundCue(c, 0x1, 0x3, 0x35, 0x0, 0x0);
							c.s8(g_flags + flag::DRAGON_KNOCKED_OUT, 1);
							c.s8(g_flags + flag::DRAGON_KO_MARK_B1, 1);
							c.s8(g_flags + flag::DRAGON_KO_MARK_B2, 1);
							c.s8(g_flags + flag::ROOM28_THORN_HOTSPOT_ENABLED, 1);
							c.s8(g_flags + flag::HAS_GOLAA_NUT, 0);
							c.s8(g_flags + flag::ROOM28_THROWN_NUT_LYING, 1);
							c.s8(g_flags + flag::ROOM28_MUSHY_NUT_PRESENT, 0);
							defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x1051), 0x15, 0x1, {0x1D4, 0x113, 0x1E5, 0x121}, c.g8(g_flags + flag::DRAGON_KNOCKED_OUT), {0x166, 0x154}, 0x11); // "Maul"
							defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x1056), 0x16, 0x1, {0x1DF, 0x115, 0x1E5, 0x11A}, c.g8(g_flags + flag::ROOM28_THORN_HOTSPOT_ENABLED), {0x166, 0x154}, 0x11); // "Dorn"
							defineHotspot(c, {{verb::TAKE, 0x0}}, codeStr(c, SEG, 0x105B), 0x17, 0x1, {0x148, 0x121, 0x15A, 0x12E}, c.g8(g_flags + flag::ROOM28_THROWN_NUT_LYING), {0x166, 0x154}, 0x11); // "Golaanuss"
							defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x1065), 0x14, 0x1, {0x1D0, 0xF7, 0x27E, 0x127}, 0x1, {0x166, 0x154}, 0x11); // "Flugdrache"
							defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x1070), 0x18, 0x1, {0x226, 0xF9, 0x277, 0x122}, c.g8(g_flags + flag::DRAGON_KNOCKED_OUT), {0x166, 0x154}, 0x11); // "Schwingen"
							defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x107A), 0x1A, 0x1, {0x1ED, 0x117, 0x1F7, 0x121}, c.g8(g_flags + flag::ROOM28_MUSHY_NUT_PRESENT), {0x166, 0x154}, 0x11); // "Golanuss"
						}
					} else {
						defaultResponse(c);
					}
				} else {
					defaultResponse(c);
				}
			} else {
				defaultResponse(c);
			}
		} else {
			if (c.g16(g_verb) == verb::onItem(verb::USE_WITH)) {
				if (c.g16(g_action) == 2225) {
					if (c.g8(g_flags + flag::KNOWS_ABOUT_DRAGONFIRE)) {
						if (c.g8(g_flags + flag::ROOM28_FLAKES_USED_COUNT) < 2) {
							if (c.g8(g_flags + flag::ROOM28_THROWN_NUT_LYING)) {
								seqSetup1(c, {0xE1, 0xB0}, resource(9, 196482), 0x6, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x19, 0x0, 0x1);
							} else {
								seqSetup1(c, {0xE1, 0xB0}, resource(9, 159174), 0x6, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x19, 0x0, 0x1);
							}
							c.s8(g_flags + flag::ROOM28_FLAKES_USED_COUNT, (uint8_t)(c.g8(g_flags + flag::ROOM28_FLAKES_USED_COUNT) + 1));
							say({0x1083, 0x10AA}); // "Wer hätte gedacht, daß mir dieser olle"
						} else {
							say({0x10D5}); // "Ich glaube, jetzt habe ich genug davon."
						}
					} else {
						say({0x10FD}); // "Was soll ich mit den Flocken ?"
					}
				} else {
					if (c.g16(g_action) == 2322) {
						if (c.g8(g_flags + flag::ROOM28_THROWN_NUT_LYING)) {
							seqSetup2(c, {0x141, 0x8F}, {0x141, 0x8F}, resource(6, 7256600), resource(6, 7821512), 0x5, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x16, 0x18, 0x0, 0x1);
						} else {
							seqSetup2(c, {0x141, 0x8F}, {0x141, 0x8F}, resource(6, 7066074), resource(6, 7821512), 0x5, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x16, 0x18, 0x0, 0x1);
						}
						c.s8(g_flags + flag::DRAGON_THORN_REMOVED_AWAITING_FOOD, 1);
						c.s8(g_flags + flag::ROOM28_DRAGON_NOTICED, 0);
						c.s8(g_flags + flag::DRAGON_KO_MARK_B2, 0);
						c.s8(g_flags + flag::ROOM28_THORN_HOTSPOT_ENABLED, 0);
						c.s8(g_flags + flag::DRAGON_THORN_REMOVED, 1);
						c.s8(g_flags + flag::DRAGON_KNOCKED_OUT, 0);
						c.s8(g_flags + flag::ROOM28_MUSHY_NUT_PRESENT, 1);
						defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TALK_TO, 0x0}}, codeStr(c, SEG, 0x111C), 0x14, 0x1, {0x1E5, 0xA4, 0x27F, 0x123}, 0x1, {0x166, 0x154}, 0x11); // "Kreatur"
						defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x1051), 0x15, 0x1, {0x1D4, 0x113, 0x1E5, 0x121}, 0x0, {0x166, 0x154}, 0x11); // "Maul"
						defineHotspot(c, {{verb::EXAMINE, 0x0}, {verb::TAKE, 0x0}}, codeStr(c, SEG, 0x1056), 0x16, 0x1, {0x1DF, 0x115, 0x1E5, 0x11A}, 0x0, {0x166, 0x154}, 0x11); // "Dorn"
						defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x1070), 0x18, 0x1, {0x226, 0xF9, 0x277, 0x122}, 0x0, {0x166, 0x154}, 0x11); // "Schwingen"
						defineHotspot(c, {{verb::EXAMINE, 0x0}}, codeStr(c, SEG, 0x1124), 0x1A, 0x1, {0x1ED, 0x117, 0x1F7, 0x121}, c.g8(g_flags + flag::ROOM28_MUSHY_NUT_PRESENT), {0x166, 0x154}, 0x11); // "Golanuß"
						c.s8(itemOff(item::GOLAA_NUT) + item::VERBS + 2, 0);
						c.s8(itemOff(item::GOLAA_NUT) + item::VERB_ARGS + 2, 0);
						c.callFar(22, 0x0508, Args()); // HotspotsEnable
						startDialog(c, dlg::SUSI_FEEDING, 0x1, 0x6, 0x0, 0x0, 0x0, 0x0);
					} else {
						defaultResponse(c);
					}
				}
			} else {
				if (c.g16(g_verb) == verb::EXAMINE) {
					if (c.g16(g_action) != 18) {
						if (c.g16(g_action) == 20) {
							if (c.g8(g_flags + flag::ROOM28_DRAGON_LOOK_INIT_PENDING)) {
								c.s8(g_flags + flag::ROOM28_DRAGON_LOOK_INIT_PENDING, 0);
								c.s8(g_flags + flag::ROOM28_DRAGON_LOOKED_AB, 1);
								c.s8(g_flags + flag::ROOM28_DRAGON_LOOKED_AD, 1);
								c.s8(g_flags + flag::ROOM28_DRAGON_NOTICED, 1);
							}
							if (c.g8(g_flags + flag::ROOM28_DRAGON_PRESENT)) {
								if (c.g8(g_flags + flag::ROOM28_DRAGON_FIRST_LOOK_PENDING)) {
									say({0x1176, 0x1184}); // "Das ist ja..."
									c.s8(g_flags + flag::ROOM28_DRAGON_IDENTIFIED_YOUNG, 1);
									c.s8(g_flags + flag::ROOM28_DRAGON_FIRST_LOOK_PENDING, 0);
									c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1065)).p(c.ds(g_hotspotInfo + 0x3BC)).w(0x1E)); // SYS_StrStore "Flugdrache"
								} else {
									if (c.g8(g_flags + flag::ROOM28_DRAGON_IDENTIFIED_YOUNG)) {
										say({0x11B1, 0x11C0, 0x11F9}); // "Ein Jungtier !"
									}
								}
							}
							if (c.g8(g_flags + flag::DRAGON_KNOCKED_OUT)) {
								say({0x120E, 0x121D}); // "Klassisch K.o."
							}
						} else {
							if (c.g16(g_action) != 19) {
								if (c.g16(g_action) != 21) {
									if (c.g16(g_action) != 22) {
										if (c.g16(g_action) != 24) {
											if (c.g16(g_action) != 26) {
												if (c.g16(g_action) != 25) {
													defaultResponse(c);
												} else {
													if (c.g8(g_flags + flag::KNOWS_ABOUT_DRAGONFIRE)) {
														say({0x1401, 0x1423}); // "Das muß dieses Drachenfeuer sein,"
													} else {
														say({0x1450, 0x1469}); // "Hm... was mag das sein ?"
													}
												}
											} else {
												say({0x13E8}); // "Eine matschige Golanuss."
											}
										} else {
											say({0x1396, 0x13BF}); // "Eindeutig ein Jungdrachen. Die Schwingen"
										}
									} else {
										say({0x1348, 0x12DA, 0x136C}); // "Da steckt ein Pflanzendorn zwischen"
									}
								} else {
									say({0x128A, 0x12AE, 0x12DA, 0x12F0, 0x131C}); // "Aha ! Der Grund für die Krankheit !"
								}
							} else {
								say({0x124B, 0x1270}); // "Hätte gar nicht gedacht, daß es hier"
							}
						}
					} else {
						say({0x112C, 0x1152}); // "Freier, höhlenweltlerischer Luftraum."
					}
				} else {
					if (c.g16(g_verb) == verb::TALK_TO) {
						if (c.g16(g_action) == 20) {
							if (c.g8(g_flags + flag::DRAGON_FIRST_TALK_PENDING)) {
								c.s8(g_flags + flag::DRAGON_FIRST_TALK_PENDING, 0);
								c.s8(g_flags + flag::ROOM28_DRAGON_NOTICED, 1);
								startDialog(c, dlg::SUSI_FIRST_MEETING, 0x1, 0x0, 0x1, 0x2, 0x3, 0x0);
								c.s8(itemOff(item::GOLAA_NUT) + item::VERBS + 2, 17);
								c.s8(itemOff(item::GOLAA_NUT) + item::VERB_ARGS + 2, 1);
								c.callFar(22, 0x0508, Args()); // HotspotsEnable
							} else {
								if (c.g8(g_flags + flag::DRAGON_THORN_REMOVED_AWAITING_FOOD)) {
									if (c.g8(g_flags + flag::HAS_NUTS_FROM_LAKE)) {
										startDialog(c, dlg::SUSI_FEEDING, 0x1, 0xD, 0x0, 0x0, 0x0, 0x0);
									} else {
										startDialog(c, dlg::SUSI_FEEDING, 0x1, 0xC, 0x0, 0x0, 0x0, 0x0);
									}
								} else {
									if (c.g8(g_flags + flag::ROOM28_DRAGON_NOTICED)) {
										if (c.g8(g_flags + flag::DRAGON_EXPLAINED_PROBLEM)) {
											startDialog(c, dlg::SUSI_FIRST_MEETING, 0x1, 0x9, 0x0, 0x0, 0x0, 0x0);
										} else {
											startDialog(c, dlg::SUSI_FIRST_MEETING, 0x1, 0xB, 0x0, 0x0, 0x0, 0x0);
										}
									} else {
										startDialog(c, dlg::SUSI_FIRST_MEETING, 0x1, 0xB, 0x0, 0x0, 0x0, 0x0);
									}
								}
							}
						} else {
							defaultResponse(c);
						}
					} else {
						if (c.g16(g_verb) == verb::TAKE) {
							if (c.g16(g_action) != 22) {
								if (c.g16(g_action) != 25) {
									if (c.g16(g_action) != 23) {
										defaultResponse(c);
									} else {
										seqSetup1(c, {0x141, 0x8F}, resource(6, 7886425), 0x6, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x17, 0x14, 0x0, 0x1);
										c.s8(g_flags + flag::ROOM28_THROWN_NUT_LYING, 0);
										c.s8(g_flags + flag::HAS_GOLAA_NUT, 1);
									}
								} else {
									if (c.g8(g_flags + flag::ROOM28_THROWN_NUT_LYING)) {
										seqSetup1(c, {0xE1, 0xB0}, resource(9, 130887), 0x9, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x1);
									} else {
										seqSetup1(c, {0xE1, 0xB0}, resource(9, 102650), 0x9, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x1);
									}
									say({0x14C1}); // "Autsch !  Das Zeug brennt ja wie Feuer."
								}
							} else {
								if (c.g8(g_flags + flag::ROOM28_THROWN_NUT_LYING)) {
									seqSetup1(c, {0x141, 0x8F}, resource(6, 7447165), 0x5, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x1);
								} else {
									seqSetup1(c, {0x141, 0x8F}, resource(6, 7634357), 0x5, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x1);
								}
								say({0x147E, 0x14A4}); // "Verflixt. Das Ding steckt bombenfest."
							}
						} else {
							defaultResponse(c);
						}
					}
				}
			}
		}
	} else {
		if (c.g16(g_action) != 20) {
			if (c.g16(g_action) == 18) {
				seqSetup1(c, {0x55, 0x92}, resource(6, 9849577), 0x5, 0x0, 0x0, {0x0, 0x0}, 0x0, 0x0, 0x0, 0x0, 0x0, 0x1);
				c.s8(g_leaveRoom, 1);
				c.s8(g_room, room::R27_CAVE_BUSH);
			}
		} else {
			if (c.g8(g_flags + flag::ROOM28_DRAGON_LOOK_INIT_PENDING)) {
				c.s8(g_flags + flag::ROOM28_DRAGON_LOOK_INIT_PENDING, 0);
				c.s8(g_flags + flag::ROOM28_DRAGON_LOOKED_AB, 1);
				c.s8(g_flags + flag::ROOM28_DRAGON_LOOKED_AD, 1);
				c.s8(g_flags + flag::ROOM28_DRAGON_NOTICED, 1);
			}
		}
	}
}

// procedure Room23ActionUnitInit   (9:37A4), derived by tools/derive_setup.py
void Room23ActionUnitInit(Ctx &c) {
}

// procedure Room1EActionUnitInit   (10:0A36), derived by tools/derive_setup.py
void Room1EActionUnitInit(Ctx &c) {
}

// procedure Room1BActionUnitInit   (10:1F4B), derived by tools/derive_setup.py
void Room1BActionUnitInit(Ctx &c) {
}

// procedure Room16ActionUnitInit   (10:25BE), derived by tools/derive_setup.py
void Room16ActionUnitInit(Ctx &c) {
}

// procedure Room15ActionUnitInit   (10:29C5), derived by tools/derive_setup.py
void Room15ActionUnitInit(Ctx &c) {
}

// procedure Room14ActionUnitInit   (10:3101), derived by tools/derive_setup.py
void Room14ActionUnitInit(Ctx &c) {
}


// procedure Room0FaActionUnitInit   (11:146D), derived by tools/derive_setup.py
void Room0FaActionUnitInit(Ctx &c) {
}

// procedure Room09ActionUnitInit   (11:3958), derived by tools/derive_setup.py
void Room09ActionUnitInit(Ctx &c) {
}

// procedure Room0CActionUnitInit   (12:1789), derived by tools/derive_setup.py
void Room0CActionUnitInit(Ctx &c) {
}

// procedure Room6ActionUnitInit   (12:23BF), derived by tools/derive_setup.py
void Room6ActionUnitInit(Ctx &c) {
}

// procedure Room4ActionUnitInit   (12:2707), derived by tools/derive_setup.py
void Room4ActionUnitInit(Ctx &c) {
}

// procedure CaveOverviewActionUnitInit   (13:274E), derived by tools/derive_setup.py
void CaveOverviewActionUnitInit(Ctx &c) {
}

// procedure Room21ObjectsUnitInit   (14:0F58), derived by tools/derive_setup.py
void Room21ObjectsUnitInit(Ctx &c) {
}

// procedure Room36ObjectsUnitInit   (15:0B50), derived by tools/derive_setup.py
void Room36ObjectsUnitInit(Ctx &c) {
}

// procedure Room1AObjectsUnitInit   (15:2C9C), derived by tools/derive_setup.py
void Room1AObjectsUnitInit(Ctx &c) {
}

// procedure Room2BObjectsUnitInit   (16:1952), derived by tools/derive_setup.py
void Room2BObjectsUnitInit(Ctx &c) {
}

// procedure Room08ObjectsUnitInit   (18:26A1), derived by tools/derive_setup.py
void Room08ObjectsUnitInit(Ctx &c) {
}

// procedure Room04ObjectsUnitInit   (18:3293), derived by tools/derive_setup.py
void Room04ObjectsUnitInit(Ctx &c) {
}

// procedure FreeRoom   (22:17C2), derived by tools/derive_setup.py
void FreeRoom(Ctx &c) {
	c.callFar(5, 0x26A4, Args()); // MouseStateReset
	c.s8(g_lastSay, 0);
	c.s8(g_sampleLoop, 0);
	if (c.g8(g_hotspotNameShown)) {
		c.callFar(9, 0x3EF6, Args().w(c.g16(g_labelObj + obj::FRAMES + 6)).w(c.g16(g_labelObj + obj::FRAMES + 4))); // MemFree
	}
	c.s8(g_labelObj + obj::CHANGED, 0);
	c.s8(g_labelObj + obj::LAYER, 255);
	c.callFar(9, 0x3EF6, Args().w(c.g16(g_objects + 3 * obj::SIZE + obj::FRAMES + 6)).w(c.g16(g_objects + 3 * obj::SIZE + obj::FRAMES + 4))); // MemFree
}

// procedure ChapterScreen   (22:9720), derived by tools/derive_setup.py
void ChapterScreen(Ctx &c) {
	constexpr int SEG = 22;
	if (c.argB(6) != 2) {
		if (c.argB(6) != 3) {
			if (c.argB(6) != 4) {
				if (c.argB(6) != 5) {
					if (c.argB(6) != 6) {
						if (c.argB(6) != 7) {
							if (c.argB(6) != 8) {
								if (c.argB(6) != 9) {
									if (c.argB(6) != 10) {
										if (c.argB(6) != 11) {
											if (c.argB(6) != 12) {
												if (c.argB(6) != 13) {
													if (c.argB(6) != 14) {
														if (c.argB(6) != 15) {
															if (c.argB(6) == 16) {
																c.callFar(5, 0x1AEC, Args().w(0x52D).w(0xFB6E)); // LoadBackground
																c.callFar(5, 0x34CD, Args().p(codeStr(c, SEG, 0x971D)).w(0x8F1).w(0xE290)); // LoadFullscreenImage "HW"
																c.s8(g_chapter, (uint8_t)(c.g8(g_chapter) - 1));
															}
														} else {
															c.callFar(5, 0x1AEC, Args().w(0x52A).w(0xE2BB)); // LoadBackground
															c.callFar(5, 0x34CD, Args().p(codeStr(c, SEG, 0x971D)).w(0x8F1).w(0xDE8C)); // LoadFullscreenImage "HW"
														}
													} else {
														c.callFar(5, 0x1AEC, Args().w(0x527).w(0xDCE6)); // LoadBackground
														c.callFar(5, 0x34CD, Args().p(codeStr(c, SEG, 0x971D)).w(0x8F1).w(0xDA88)); // LoadFullscreenImage "HW"
													}
												} else {
													c.callFar(5, 0x1AEC, Args().w(0x524).w(0xEA08)); // LoadBackground
													c.callFar(5, 0x34CD, Args().p(codeStr(c, SEG, 0x971D)).w(0x8F1).w(0xD684)); // LoadFullscreenImage "HW"
												}
											} else {
												c.callFar(5, 0x1AEC, Args().w(0x521).w(0xCAAE)); // LoadBackground
												c.callFar(5, 0x34CD, Args().p(codeStr(c, SEG, 0x971D)).w(0x8F1).w(0xD280)); // LoadFullscreenImage "HW"
											}
										} else {
											c.callFar(5, 0x1AEC, Args().w(0x51F).w(0x4ACD)); // LoadBackground
											c.callFar(5, 0x34CD, Args().p(codeStr(c, SEG, 0x971D)).w(0x8F1).w(0xCE7C)); // LoadFullscreenImage "HW"
										}
									} else {
										c.callFar(5, 0x1AEC, Args().w(0x51C).w(0xC9D2)); // LoadBackground
										c.callFar(5, 0x34CD, Args().p(codeStr(c, SEG, 0x971D)).w(0x8F1).w(0xCA78)); // LoadFullscreenImage "HW"
									}
								} else {
									c.callFar(5, 0x1AEC, Args().w(0x519).w(0xB67E)); // LoadBackground
									c.callFar(5, 0x34CD, Args().p(codeStr(c, SEG, 0x971D)).w(0x8F1).w(0xC674)); // LoadFullscreenImage "HW"
								}
							} else {
								c.callFar(5, 0x1AEC, Args().w(0x516).w(0x2C50)); // LoadBackground
								c.callFar(5, 0x34CD, Args().p(codeStr(c, SEG, 0x971D)).w(0x8F1).w(0xC270)); // LoadFullscreenImage "HW"
							}
						} else {
							c.callFar(5, 0x1AEC, Args().w(0x512).w(0x9F24)); // LoadBackground
							c.callFar(5, 0x34CD, Args().p(codeStr(c, SEG, 0x971D)).w(0x8F1).w(0xBE6C)); // LoadFullscreenImage "HW"
						}
					} else {
						c.callFar(5, 0x1AEC, Args().w(0x50F).w(0x2870)); // LoadBackground
						c.callFar(5, 0x34CD, Args().p(codeStr(c, SEG, 0x971D)).w(0x8F1).w(0xBA68)); // LoadFullscreenImage "HW"
					}
				} else {
					c.callFar(5, 0x1AEC, Args().w(0x50B).w(0xACFC)); // LoadBackground
					c.callFar(5, 0x34CD, Args().p(codeStr(c, SEG, 0x971D)).w(0x8F1).w(0xB664)); // LoadFullscreenImage "HW"
				}
			} else {
				c.callFar(5, 0x1AEC, Args().w(0x508).w(0x5529)); // LoadBackground
				c.callFar(5, 0x34CD, Args().p(codeStr(c, SEG, 0x971D)).w(0x8F1).w(0xB260)); // LoadFullscreenImage "HW"
			}
		} else {
			c.callFar(5, 0x1AEC, Args().w(0x504).w(0xFBEE)); // LoadBackground
			c.callFar(5, 0x34CD, Args().p(codeStr(c, SEG, 0x971D)).w(0x8F1).w(0xAE5C)); // LoadFullscreenImage "HW"
		}
	} else {
		c.callFar(5, 0x1AEC, Args().w(0x501).w(0xA1ED)); // LoadBackground
		c.callFar(5, 0x34CD, Args().p(codeStr(c, SEG, 0x971D)).w(0x8F1).w(0xAA58)); // LoadFullscreenImage "HW"
	}
}

Register reg({
	{"Room22ActionUnitInit", 1, 0x238D, 0, FAR, Room22ActionUnitInit},
	{"Room1FActionUnitInit", 1, 0x2E61, 0, FAR, Room1FActionUnitInit},
	{"Room28aActionUnitInit", 1, 0x3253, 0, FAR, Room28aActionUnitInit},
	{"OverviewStep", 3, 0x56DB, 0, FAR, OverviewStep},
	{"Room3AAction", 7, 0x0128, 0, FAR, Room3AAction},
	{"Room3CbActionUnitInit", 8, 0x18F5, 0, FAR, Room3CbActionUnitInit},
	{"Room29ActionUnitInit", 8, 0x1D35, 0, FAR, Room29ActionUnitInit},
	{"Room2AActionUnitInit", 8, 0x208F, 0, FAR, Room2AActionUnitInit},
	{"Room2DActionUnitInit", 8, 0x2537, 0, FAR, Room2DActionUnitInit},
	{"Room1AActionUnitInit", 8, 0x2818, 0, FAR, Room1AActionUnitInit},
	{"Room19ActionUnitInit", 8, 0x2C90, 0, FAR, Room19ActionUnitInit},
	{"Room31ActionUnitInit", 8, 0x3C3E, 0, FAR, Room31ActionUnitInit},
	{"Room2CActionUnitInit", 9, 0x0C4A, 0, FAR, Room2CActionUnitInit},
	{"Room28bAction", 9, 0x14E9, 0, FAR, Room28bAction},
	{"Room23ActionUnitInit", 9, 0x37A4, 0, FAR, Room23ActionUnitInit},
	{"Room1EActionUnitInit", 10, 0x0A36, 0, FAR, Room1EActionUnitInit},
	{"Room1BActionUnitInit", 10, 0x1F4B, 0, FAR, Room1BActionUnitInit},
	{"Room16ActionUnitInit", 10, 0x25BE, 0, FAR, Room16ActionUnitInit},
	{"Room15ActionUnitInit", 10, 0x29C5, 0, FAR, Room15ActionUnitInit},
	{"Room14ActionUnitInit", 10, 0x3101, 0, FAR, Room14ActionUnitInit},
	{"Room0FaActionUnitInit", 11, 0x146D, 0, FAR, Room0FaActionUnitInit},
	{"Room09ActionUnitInit", 11, 0x3958, 0, FAR, Room09ActionUnitInit},
	{"Room0CActionUnitInit", 12, 0x1789, 0, FAR, Room0CActionUnitInit},
	{"Room6ActionUnitInit", 12, 0x23BF, 0, FAR, Room6ActionUnitInit},
	{"Room4ActionUnitInit", 12, 0x2707, 0, FAR, Room4ActionUnitInit},
	{"CaveOverviewActionUnitInit", 13, 0x274E, 0, FAR, CaveOverviewActionUnitInit},
	{"Room21ObjectsUnitInit", 14, 0x0F58, 0, FAR, Room21ObjectsUnitInit},
	{"Room36ObjectsUnitInit", 15, 0x0B50, 0, FAR, Room36ObjectsUnitInit},
	{"Room1AObjectsUnitInit", 15, 0x2C9C, 0, FAR, Room1AObjectsUnitInit},
	{"Room2BObjectsUnitInit", 16, 0x1952, 0, FAR, Room2BObjectsUnitInit},
	{"Room08ObjectsUnitInit", 18, 0x26A1, 0, FAR, Room08ObjectsUnitInit},
	{"Room04ObjectsUnitInit", 18, 0x3293, 0, FAR, Room04ObjectsUnitInit},
	{"FreeRoom", 22, 0x17C2, 0, FAR, FreeRoom},
	{"ChapterScreen", 22, 0x9720, 2, FAR, ChapterScreen},
	{"DialogEvents1", 19, 0x04B5, 4, NEAR, DialogEvents1},
	{"DialogEvents2", 19, 0x2589, 4, NEAR, DialogEvents2},
	{"DialogEvents3", 19, 0x3A52, 4, NEAR, DialogEvents3},
	{"Room3DActionUnitInit", 1, 0x1585, 0, FAR, Room3DActionUnitInit},
	{"Room21ActionUnitInit", 1, 0x26BB, 0, FAR, Room21ActionUnitInit},
	{"Room3AActionUnitInit", 7, 0x1B93, 0, FAR, Room3AActionUnitInit},
	{"Room37ActionUnitInit", 7, 0x2269, 0, FAR, Room37ActionUnitInit},
	{"Room36ActionUnitInit", 7, 0x3779, 0, FAR, Room36ActionUnitInit},
	{"Room30ActionUnitInit", 9, 0x05C0, 0, FAR, Room30ActionUnitInit},
	{"Room2BActionUnitInit", 9, 0x1028, 0, FAR, Room2BActionUnitInit},
	{"Room28bActionUnitInit", 9, 0x1E4D, 0, FAR, Room28bActionUnitInit},
	{"Room25cActionUnitInit", 9, 0x2B85, 0, FAR, Room25cActionUnitInit},
	{"Room24ActionUnitInit", 9, 0x33B4, 0, FAR, Room24ActionUnitInit},
	{"Room12ActionUnitInit", 11, 0x07BA, 0, FAR, Room12ActionUnitInit},
	{"Room0FbActionUnitInit", 11, 0x17DD, 0, FAR, Room0FbActionUnitInit},
	{"Room0EActionUnitInit", 11, 0x24C1, 0, FAR, Room0EActionUnitInit},
	{"Room20aObjects", 11, 0x3CFF, 2, FAR, Room20aObjects},
	{"Room7ActionUnitInit", 12, 0x1D25, 0, FAR, Room7ActionUnitInit},
	{"Room2ActionUnitInit", 12, 0x2AED, 0, FAR, Room2ActionUnitInit},
	{"Room3DObjects", 12, 0x3A58, 2, FAR, Room3DObjects},
	{"Room0AbObjects", 12, 0x3CDE, 2, FAR, Room0AbObjects},
	{"Room01Objects", 20, 0x0098, 2, FAR, Room01Objects},
	{"ResetGameState", 21, 0x0002, 0, FAR, ResetGameState},
	{"InitTables", 21, 0x1406, 0, FAR, InitTables},
});

} // namespace
} // namespace native

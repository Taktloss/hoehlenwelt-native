// Further procedures derived with tools/derive_setup.py --tables: game state
// reset and table setup (segment 21) and smaller straight-line helpers of
// other segments. Names from re/names.txt where known.
#include "dialogs.h"
#include "flags.h"
#include "globals.h"
#include "items.h"
#include "native.h"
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
		c.callFar(24, 0x401D, Args().p(c.ds(0x440F)).w(0xC8).w(0xF8B9).w(0x0)); // SpriteSetLoad
		c.callFar(24, 0x401D, Args().p(c.ds(0x4786)).w(0xC8).w(0xFBD8).w(0x0)); // SpriteSetLoad
		c.callFar(24, 0x401D, Args().p(c.ds(0x4AFD)).w(0xC9).w(0x4E8).w(0x0)); // SpriteSetLoad
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + 1, 1);
		} else {
			if (c.g8(g_prevRoom) == room::R20_SEKAMIDOOR) {
				c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0xAB).w(0x165).w(0x1).w(0x451F).w(0x55).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
				c.callFar(22, 0x0003, Args().w(0x7C).w(0xA8).w(0x6D5).w(0x7533).w(0x7).w(0x0).w(0x1).w(0x9C).w(0xE4).w(0x9).w(0xCB).w(0xAD6F).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
				c.callFar(22, 0x018C, Args().w(0x0).w(0x0).w(0x0).w(0xB1).w(0x164).w(0x77).w(0x1)); // SeqHeroExit
				c.callFar(19, 0x76DF, Args().w(dlg::DRAKKEN_AMBUSH).w(0x3).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
			}
		}
		c.callFar(24, 0x3CBB, Args().p(c.ds(0x440F)).w(0x155).w(0x105).w(0x0).w(0x0).w(0x1).w(0x9).w(0x4).w(0x0).w(0x1)); // ObjectInit
		c.callFar(24, 0x3CBB, Args().p(c.ds(0x4786)).w(0xED).w(0xFF).w(0x0).w(0x0).w(0x1).w(0x9).w(0x4).w(0x0).w(0x0)); // ObjectInit
		c.callFar(24, 0x3CBB, Args().p(c.ds(0x4AFD)).w(0xBE).w(0xE5).w(0x0).w(0x0).w(0x1).w(0x9).w(0x4).w(0x0).w(0x0)); // ObjectInit
		c.callFar(24, 0x4D3D, Args().p(c.ds(0x440F)).w(0x1).w(0xFFFF)); // ObjectSetLoopAnim
		c.callFar(24, 0x4D3D, Args().p(c.ds(0x4786)).w(0x1).w(0xFFFF)); // ObjectSetLoopAnim
		c.callFar(24, 0x4D3D, Args().p(c.ds(0x4AFD)).w(0x1).w(0xFFFF)); // ObjectSetLoopAnim
		c.s8(g_objects + 0xDDE, 255);
		c.s8(g_objects + 0x1155, 255);
		c.s8(g_objects + 0x14CC, 255);
		if (c.g8(g_firstRoom)) {
			if (c.g8(g_musicType) != 1) {
				if (c.g8(g_musicType) != 3) {
					if (c.g8(g_musicType) != 5) {
						if (c.g8(g_musicType) == 2) {
							c.callFar(23, 0x1AE2, Args().w(0x1).w(0x2FC).w(0x5A7F)); // MusicLoad
							c.callFar(23, 0x1AE2, Args().w(0x2).w(0x5F5).w(0xE0FF)); // MusicLoad
						} else {
							if (c.g8(g_musicType) == 4) {
								c.callFar(23, 0x1AE2, Args().w(0x1).w(0x2FC).w(0x5A7F)); // MusicLoad
								c.callFar(23, 0x1AE2, Args().w(0x2).w(0x5F5).w(0xE0FF)); // MusicLoad
							}
						}
					} else {
						c.callFar(23, 0x1AE2, Args().w(0x1).w(0x2FC).w(0x5A7F)); // MusicLoad
						c.callFar(23, 0x1AE2, Args().w(0x2).w(0x5F5).w(0xE0FF)); // MusicLoad
					}
				} else {
					c.callFar(23, 0x1AE2, Args().w(0x1).w(0x300).w(0xCC90)); // MusicLoad
					c.callFar(23, 0x1AE2, Args().w(0x2).w(0x5F5).w(0xE0FF)); // MusicLoad
				}
			} else {
				c.callFar(23, 0x1AE2, Args().w(0x1).w(0x30C).w(0x5F02)); // MusicLoad
				c.callFar(23, 0x1AE2, Args().w(0x2).w(0x5F5).w(0xE0FF)); // MusicLoad
			}
			c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
		} else {
			if (c.g8(g_justLoaded)) {
				if (c.g8(g_musicType) != 1) {
					if (c.g8(g_musicType) != 3) {
						if (c.g8(g_musicType) != 5) {
							if (c.g8(g_musicType) == 2) {
								c.callFar(23, 0x1AE2, Args().w(0x1).w(0x2FC).w(0x5A7F)); // MusicLoad
								c.callFar(23, 0x1AE2, Args().w(0x2).w(0x5F5).w(0xE0FF)); // MusicLoad
							} else {
								if (c.g8(g_musicType) == 4) {
									c.callFar(23, 0x1AE2, Args().w(0x1).w(0x2FC).w(0x5A7F)); // MusicLoad
									c.callFar(23, 0x1AE2, Args().w(0x2).w(0x5F5).w(0xE0FF)); // MusicLoad
								}
							}
						} else {
							c.callFar(23, 0x1AE2, Args().w(0x1).w(0x2FC).w(0x5A7F)); // MusicLoad
							c.callFar(23, 0x1AE2, Args().w(0x2).w(0x5F5).w(0xE0FF)); // MusicLoad
						}
					} else {
						c.callFar(23, 0x1AE2, Args().w(0x1).w(0x300).w(0xCC90)); // MusicLoad
						c.callFar(23, 0x1AE2, Args().w(0x2).w(0x5F5).w(0xE0FF)); // MusicLoad
					}
				} else {
					c.callFar(23, 0x1AE2, Args().w(0x1).w(0x30C).w(0x5F02)); // MusicLoad
					c.callFar(23, 0x1AE2, Args().w(0x2).w(0x5F5).w(0xE0FF)); // MusicLoad
				}
				c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
			}
		}
	}
	c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x3).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x3CF9)).w(0x22).w(0x1).w(0xD3).w(0xFF).w(0xF0).w(0x15F).w(c.g8(g_flags + flag::ARRIVED_IN_SEKAMIDOOR_WITH_MAOMI)).w(0x11B).w(0x166).w(0x77)); // DefineHotspot "Maomi"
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
		c.callFar(24, 0x401D, Args().p(c.ds(0x440F)).w(0xB6).w(0xAC2A).w(0x0)); // SpriteSetLoad
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + 1, 1);
		} else {
			if (c.g8(g_prevRoom) != room::R16_BARRACKS_YARD) {
				c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x27F).w(0x14D).w(0x1).w(0x451F).w(0x55).w(0x4).w(0x4).w(0x1).w(0x0)); // ObjectInit
				c.callFar(22, 0x737B, Args().w(0x25A).w(0x14D).w(0x55)); // SetHeroEntryWalk
			} else {
				c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x27F).w(0x14D).w(0x1).w(0x451F).w(0x55).w(0x4).w(0x4).w(0x1).w(0x0)); // ObjectInit
				c.callFar(22, 0x737B, Args().w(0x25A).w(0x14D).w(0x55)); // SetHeroEntryWalk
			}
		}
		c.callFar(24, 0x3CBB, Args().p(c.ds(0x440F)).w(0x1EF).w(0xB9).w(0x0).w(0x0).w(0x1).w(0x9).w(0x4).w(0x1).w(0x1)); // ObjectInit
		c.callFar(24, 0x4D3D, Args().p(c.ds(0x440F)).w(0x1).w(0xFFFF)); // ObjectSetLoopAnim
		c.s8(g_firstRoom, 1);
		if (c.g8(g_musicType) != 1) {
			if (c.g8(g_musicType) != 3) {
				if (c.g8(g_musicType) != 5) {
					if (c.g8(g_musicType) == 2) {
						c.callFar(23, 0x1AE2, Args().w(0x1).w(0x2FD).w(0x77D)); // MusicLoad
						c.callFar(23, 0x1AE2, Args().w(0x2).w(0x5F5).w(0xE0FF)); // MusicLoad
					} else {
						if (c.g8(g_musicType) == 4) {
							c.callFar(23, 0x1AE2, Args().w(0x1).w(0x2FD).w(0x77D)); // MusicLoad
							c.callFar(23, 0x1AE2, Args().w(0x2).w(0x5F5).w(0xE0FF)); // MusicLoad
						}
					}
				} else {
					c.callFar(23, 0x1AE2, Args().w(0x1).w(0x2FD).w(0x77D)); // MusicLoad
					c.callFar(23, 0x1AE2, Args().w(0x2).w(0x5F5).w(0xE0FF)); // MusicLoad
				}
			} else {
				c.callFar(23, 0x1AE2, Args().w(0x1).w(0x301).w(0x79B5)); // MusicLoad
				c.callFar(23, 0x1AE2, Args().w(0x2).w(0x5F5).w(0xE0FF)); // MusicLoad
			}
		} else {
			c.callFar(23, 0x1AE2, Args().w(0x1).w(0x30A).w(0x9FDA)); // MusicLoad
			c.callFar(23, 0x1AE2, Args().w(0x2).w(0x5F5).w(0xE0FF)); // MusicLoad
		}
		c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
	}
	c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x3A31)).w(0x12).w(0x1).w(0x258).w(0x32).w(0x27F).w(0x18F).w(0x1).w(0x27F).w(0x14D).w(0x11)); // DefineHotspot "Ausgang"
	c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x3A39)).w(0x13).w(0x1).w(0xB2).w(0xCA).w(0x1BC).w(0x143).w(0x1).w(0x189).w(0x140).w(0x66)); // DefineHotspot "Nüssehaufen"
	c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x3A45)).w(0x14).w(0x1).w(0x1F4).w(0xB9).w(0x209).w(0xD9).w(0x1).w(0x1D7).w(0x134).w(0xFF88)); // DefineHotspot "Sprechanlage"
	c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x7).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x3A52)).w(0x15).w(0x1).w(0x1FC).w(0xD1).w(0x200).w(0xD5).w(0x1).w(0x1D7).w(0x134).w(0xFF88)); // DefineHotspot "Knopf"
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
		c.callFar(24, 0x401D, Args().p(c.ds(0x440F)).w(0xB6).w(0x965C).w(0x0)); // SpriteSetLoad
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + 1, 1);
		} else {
			if (c.g8(g_prevRoom) != room::R1A_WAHRINGEN_GATE) {
				c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x52).w(0x129).w(0x1).w(0x451F).w(0x33).w(0x4).w(0x4).w(0x1).w(0x0)); // ObjectInit
			} else {
				c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x52).w(0x131).w(0x1).w(0x451F).w(0x33).w(0x4).w(0x4).w(0x1).w(0x0)); // ObjectInit
			}
		}
		c.callFar(24, 0x3CBB, Args().p(c.ds(0x440F)).w(0x16D).w(0xF8).w(0x0).w(0x0).w(0x1).w(0x9).w(0x4).w(0x1).w(0x1)); // ObjectInit
		c.callFar(24, 0x4D3D, Args().p(c.ds(0x440F)).w(0x1).w(0xFFFF)); // ObjectSetLoopAnim
		c.s8(g_firstRoom, 1);
		if (c.g8(g_musicType) != 1) {
			if (c.g8(g_musicType) != 3) {
				if (c.g8(g_musicType) != 5) {
					if (c.g8(g_musicType) == 2) {
						c.callFar(23, 0x1AE2, Args().w(0x1).w(0x2FC).w(0x136B)); // MusicLoad
						c.callFar(23, 0x1AE2, Args().w(0x2).w(0x5F5).w(0xE0FF)); // MusicLoad
					} else {
						if (c.g8(g_musicType) == 4) {
							c.callFar(23, 0x1AE2, Args().w(0x1).w(0x2FC).w(0x136B)); // MusicLoad
							c.callFar(23, 0x1AE2, Args().w(0x2).w(0x5F5).w(0xE0FF)); // MusicLoad
						}
					}
				} else {
					c.callFar(23, 0x1AE2, Args().w(0x1).w(0x2FC).w(0x136B)); // MusicLoad
					c.callFar(23, 0x1AE2, Args().w(0x2).w(0x5F5).w(0xE0FF)); // MusicLoad
				}
			} else {
				c.callFar(23, 0x1AE2, Args().w(0x1).w(0x300).w(0x88FB)); // MusicLoad
				c.callFar(23, 0x1AE2, Args().w(0x2).w(0x5F5).w(0xE0FF)); // MusicLoad
			}
		} else {
			c.callFar(23, 0x1AE2, Args().w(0x1).w(0x309).w(0xE714)); // MusicLoad
			c.callFar(23, 0x1AE2, Args().w(0x2).w(0x5F5).w(0xE0FF)); // MusicLoad
		}
		c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
		c.callFar(23, 0x2527, Args().w(0x1).w(0x317).w(0x26A3).w(0x2B67)); // SampleLoad
	}
	c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x3CBB)).w(0x12).w(0x1).w(0x38).w(0xE0).w(0x6E).w(0x133).w(0x1).w(0x52).w(0x131).w(0x77)); // DefineHotspot "Ausgang"
	c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x3).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x3CC3)).w(0x13).w(0x1).w(0x164).w(0xED).w(0x185).w(0x10E).w(0x1).w(0x13E).w(0x145).w(0xFF88)); // DefineHotspot "Wachleiter"
	c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x3).w(0x3).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x3CCE)).w(0x14).w(0x1).w(0x1BC).w(0x10A).w(0x1E8).w(0x15A).w(0x1).w(0x143).w(0x15E).w(0x22)); // DefineHotspot "Drakkenoffizier"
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
		c.callFar(24, 0x401D, Args().p(c.ds(0x440F)).w(0x9A).w(0xFAD9).w(0x0)); // SpriteSetLoad
		c.callFar(24, 0x401D, Args().p(c.ds(0x4786)).w(0x9B).w(0x10D).w(0x0)); // SpriteSetLoad
		c.callFar(24, 0x401D, Args().p(c.ds(0x4AFD)).w(0x9B).w(0x1AF1).w(0x0)); // SpriteSetLoad
		c.callFar(24, 0x401D, Args().p(c.ds(0x4E74)).w(0x9A).w(0xFA39).w(0x0)); // SpriteSetLoad
		if (c.g8(g_justLoaded)) {
			c.s8(g_hero + 1, 1);
		} else {
			if (c.g8(g_prevRoom) != 255) {
				c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x6C).w(0xF4).w(0x1).w(0x451F).w(0x22).w(0x4).w(0x4).w(0x1).w(0x0)); // ObjectInit
			} else {
				c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x6C).w(0xF4).w(0x1).w(0x451F).w(0x22).w(0x4).w(0x4).w(0x1).w(0x0)); // ObjectInit
				c.s8(g_firstRoom, 1);
			}
		}
		c.callFar(24, 0x3CBB, Args().p(c.ds(0x440F)).w(0x1BC).w(0xDD).w(0x0).w(0x0).w(0x1).w(0x9).w(0x4).w(0x0).w(0x1)); // ObjectInit
		c.callFar(24, 0x3CBB, Args().p(c.ds(0x4786)).w(0x1FD).w(0xC1).w(0x0).w(0x0).w(0x1).w(0x9).w(0x4).w(0x0).w(0x1)); // ObjectInit
		c.callFar(24, 0x3CBB, Args().p(c.ds(0x4AFD)).w(0x19B).w(0xB8).w(0x0).w(0x0).w(0x1).w(0x9).w(0x4).w(0x0).w(0x1)); // ObjectInit
		c.callFar(24, 0x3CBB, Args().p(c.ds(0x4E74)).w(0x1D3).w(0xCF).w(0x0).w(0x0).w(0x1).w(0x9).w(0x4).w(0x0).w(0x1)); // ObjectInit
		c.callFar(24, 0x4D6B, Args().p(c.ds(0x440F)).w(0x3).w(0x3)); // ObjectSetAnimMode8
		c.callFar(24, 0x4D6B, Args().p(c.ds(0x4786)).w(0x3).w(0x3)); // ObjectSetAnimMode8
		c.callFar(24, 0x4D6B, Args().p(c.ds(0x4AFD)).w(0x3).w(0x3)); // ObjectSetAnimMode8
		c.callFar(24, 0x4D6B, Args().p(c.ds(0x4E74)).w(0x1).w(0x3)); // ObjectSetAnimMode8
		if (c.g8(g_firstRoom)) {
			if (c.g8(g_musicType) != 1) {
				if (c.g8(g_musicType) != 3) {
					if (c.g8(g_musicType) != 5) {
						if (c.g8(g_musicType) == 2) {
							c.callFar(23, 0x1AE2, Args().w(0x1).w(0x2FA).w(0xF080)); // MusicLoad
							c.callFar(23, 0x1AE2, Args().w(0x2).w(0x2FF).w(0x60AD)); // MusicLoad
						} else {
							if (c.g8(g_musicType) == 4) {
								c.callFar(23, 0x1AE2, Args().w(0x1).w(0x2FA).w(0xF080)); // MusicLoad
								c.callFar(23, 0x1AE2, Args().w(0x2).w(0x2FF).w(0x60AD)); // MusicLoad
							}
						}
					} else {
						c.callFar(23, 0x1AE2, Args().w(0x1).w(0x2FA).w(0xF080)); // MusicLoad
						c.callFar(23, 0x1AE2, Args().w(0x2).w(0x2FF).w(0x60AD)); // MusicLoad
					}
				} else {
					c.callFar(23, 0x1AE2, Args().w(0x1).w(0x2FF).w(0x9156)); // MusicLoad
					c.callFar(23, 0x1AE2, Args().w(0x2).w(0x303).w(0xBDB8)); // MusicLoad
				}
			} else {
				c.callFar(23, 0x1AE2, Args().w(0x1).w(0x308).w(0x9B74)); // MusicLoad
				c.callFar(23, 0x1AE2, Args().w(0x2).w(0x30C).w(0xAE3C)); // MusicLoad
			}
			c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
		} else {
			if (c.g8(g_justLoaded)) {
				if (c.g8(g_musicType) != 1) {
					if (c.g8(g_musicType) != 3) {
						if (c.g8(g_musicType) != 5) {
							if (c.g8(g_musicType) == 2) {
								c.callFar(23, 0x1AE2, Args().w(0x1).w(0x2FA).w(0xF080)); // MusicLoad
								c.callFar(23, 0x1AE2, Args().w(0x2).w(0x2FF).w(0x60AD)); // MusicLoad
							} else {
								if (c.g8(g_musicType) == 4) {
									c.callFar(23, 0x1AE2, Args().w(0x1).w(0x2FA).w(0xF080)); // MusicLoad
									c.callFar(23, 0x1AE2, Args().w(0x2).w(0x2FF).w(0x60AD)); // MusicLoad
								}
							}
						} else {
							c.callFar(23, 0x1AE2, Args().w(0x1).w(0x2FA).w(0xF080)); // MusicLoad
							c.callFar(23, 0x1AE2, Args().w(0x2).w(0x2FF).w(0x60AD)); // MusicLoad
						}
					} else {
						c.callFar(23, 0x1AE2, Args().w(0x1).w(0x2FF).w(0x9156)); // MusicLoad
						c.callFar(23, 0x1AE2, Args().w(0x2).w(0x303).w(0xBDB8)); // MusicLoad
					}
				} else {
					c.callFar(23, 0x1AE2, Args().w(0x1).w(0x308).w(0x9B74)); // MusicLoad
					c.callFar(23, 0x1AE2, Args().w(0x2).w(0x30C).w(0xAE3C)); // MusicLoad
				}
				c.callFar(23, 0x1D97, Args().w(0x1).w(0x1)); // MusicPlay
			}
		}
		c.callFar(23, 0x2527, Args().w(0x1).w(0x30D).w(0x4F07).w(0x2B67)); // SampleLoad
		c.callFar(23, 0x2527, Args().w(0x2).w(0x30E).w(0x20CB).w(0x2B67)); // SampleLoad
		c.callFar(23, 0x2527, Args().w(0x3).w(0x30D).w(0x3FA2).w(0x2B67)); // SampleLoad
		c.callFar(23, 0x2527, Args().w(0x4).w(0x30E).w(0x8008).w(0x2B67)); // SampleLoad
		c.callFar(23, 0x2527, Args().w(0x5).w(0x30D).w(0x238).w(0x2B67)); // SampleLoad
		c.callFar(23, 0x2527, Args().w(0x6).w(0x30D).w(0x6045).w(0x2B67)); // SampleLoad
		c.callFar(23, 0x2527, Args().w(0x7).w(0x30F).w(0x51F2).w(0x2B67)); // SampleLoad
	}
	c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x12).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0002)).w(0x12).w(0x1).w(0x3A).w(0x71).w(0x72).w(0xED).w(0x1).w(0x58).w(0xF3).w(0x66)); // DefineHotspot 
	c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x7).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x000F)).w(0x13).w(0x1).w(0x76).w(0xB7).w(0x79).w(0xBB).w(0x1).w(0x89).w(0x10A).w(0x66)); // DefineHotspot "Knopf"
	c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x7).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0015)).w(0x14).w(0x1).w(0x76).w(0xAC).w(0x79).w(0xB1).w(0x1).w(0x5F).w(0xFF).w(0xFF88)); // DefineHotspot "Taste"
	c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x001B)).w(0x15).w(0x1).w(0xD4).w(0xC0).w(0xEC).w(0xCA).w(0x1).w(0xDE).w(0x109).w(0x77)); // DefineHotspot "Messuhr"
	c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0023)).w(0x16).w(0x1).w(0x50).w(0x89).w(0x60).w(0x96).w(0x0).w(0x6C).w(0xF4).w(0x66)); // DefineHotspot "Fensterchen"
	if (c.g8(g_flags + flag::ROOM1_LOCKER_CLOSED)) {
		c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x12).w(0x0).w(0x10).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x002F)).w(0x17).w(0x1).w(0x0).w(0x5E).w(0x38).w(0x103).w(0x1).w(0x2F).w(0x110).w(0x66)); // DefineHotspot "Blechschrank"
	} else {
		c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0xC).w(0x0).w(0x10).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x002F)).w(0x17).w(0x1).w(0x0).w(0x5E).w(0x38).w(0x103).w(0x1).w(0x2F).w(0x110).w(0x66)); // DefineHotspot "Blechschrank"
	}
	c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x5).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x003C)).w(0x18).w(0x1).w(0x149).w(0xE8).w(0x18C).w(0x13E).w(0x1).w(0x143).w(0x114).w(0x22)); // DefineHotspot "Pilotensessel"
	c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x5).w(0x2).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x004A)).w(0x19).w(0x1).w(0x196).w(0xC4).w(0x1EB).w(0xEC).w(0x1).w(0x1C8).w(0x11D).w(0x77)); // DefineHotspot "Konsolen"
	c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x7).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0053)).w(0x1A).w(0x1).w(0x1D1).w(0xCE).w(0x1E5).w(0xD7).w(0x1).w(0x1EC).w(0x123).w(0x66)); // DefineHotspot "Schalter"
	c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x005C)).w(0x1B).w(0x1).w(0x1CA).w(0xEF).w(0x1D5).w(0xFB).w((!c.g8(g_flags + flag::ROOM1_KEY_IN_SWITCH_LOCK))).w(0x1CF).w(0x11A).w(0x77)); // DefineHotspot "Sicherheitsschloß"
	c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x3).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x006E)).w(0x1C).w(0x1).w(0xAD).w(0x59).w(0x10D).w(0xBE).w(0x1).w(0x116).w(0x10A).w(0x66)); // DefineHotspot "Cal"
	if (c.g8(g_flags + flag::ROOM1_KEY_IN_SWITCH_LOCK)) {
		c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x6).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0072)).w(0x1D).w(0x1).w(0x1CA).w(0xEF).w(0x1D5).w(0xFB).w(0x1).w(0x1CF).w(0x11A).w(0x77)); // DefineHotspot "Masterkey"
	} else {
		c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x007C)).w(0x1D).w(0x1).w(0x1AA).w(0xCC).w(0x1B4).w(0xD2).w((!c.g8(g_flags + flag::ROOM1_KEY_TAKEN))).w(0x198).w(0x11E).w(0xFF88)); // DefineHotspot "Schlüssel"
	}
	c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0086)).w(0x1E).w(0x1).w(0x1D).w(0xAF).w(0x22).w(0xB5).w((!c.g8(g_flags + flag::ROOM1_LOCKER_CLOSED) && c.g8(g_flags + flag::ROOM1_OXYGEN_CARTRIDGE_IN_LOCKER))).w(0x2F).w(0x110).w(0x66)); // DefineHotspot "Sauerstoffpatrone"
	if (!c.g8(g_flags + flag::ROOM1_KEY_IN_SWITCH_LOCK)) {
		c.s8(g_objects + 0xDDE, 255);
		c.s8(g_objects + 0x1155, 255);
		c.s8(g_objects + 0x14CC, 255);
		c.s8(g_objects + 0x1843, 255);
	}
	c.s16(g_depthBands, 0x3E7);
	c.s16(g_depthBands + 4, 0x140);
	c.s16(g_depthBands + 8, 0x0);
	c.s16(g_scaleBands + 4, 0x0);
	c.s16(g_scaleBands + 2, 0x124);
	c.s16(g_scaleBands, 0x172);
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	if (c.g8(g_flags + flag::ROOM1_KEY_IN_SWITCH_LOCK)) {
		c.callFar(22, 0x7040, Args().w(0x1A7).w(0xCC).w(0x9).w(0x9A).w(0xF6D4).w(0x0)); // PlaceAnim
	} else {
		if (c.g8(g_flags + flag::ROOM1_KEY_TAKEN)) {
			c.callFar(22, 0x7040, Args().w(0x1A7).w(0xCC).w(0x9).w(0x9A).w(0xF6D4).w(0x0)); // PlaceAnim
		}
	}
	if (c.g8(g_flags + flag::ROOM1_KEY_IN_SWITCH_LOCK)) {
		c.callFar(22, 0x7040, Args().w(0x1C9).w(0xEC).w(0x9).w(0x9A).w(0xF75B).w(0x0)); // PlaceAnim
	}
	if (!c.g8(g_flags + flag::ROOM1_LOCKER_CLOSED)) {
		c.callFar(22, 0x7040, Args().w(0x12).w(0x62).w(0x9).w(0x9B).w(0x6486).w(0x0)); // PlaceAnim
	}
	if (!c.g8(g_flags + flag::ROOM1_LOCKER_CLOSED)) {
		if (!c.g8(g_flags + flag::ROOM1_OXYGEN_CARTRIDGE_IN_LOCKER)) {
			c.callFar(22, 0x7040, Args().w(0x1A).w(0xAD).w(0x9).w(0x9B).w(0x260B).w(0x0)); // PlaceAnim
		}
	}
	if (!c.g8(g_flags)) {
		c.callFar(22, 0x7040, Args().w(0x33).w(0x5E).w(0x9).w(0x9D).w(0x8666).w(0x0)); // PlaceAnim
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
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1066)).p(c.ds(0xE1CA)).w(0x14)); // SYS_StrStore "Untersuche "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1072)).p(c.ds(0xE1DF)).w(0x14)); // SYS_StrStore "Benutze "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x107B)).p(c.ds(0xE1F4)).w(0x14)); // SYS_StrStore "Sprich mit "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1087)).p(c.ds(0xE209)).w(0x14)); // SYS_StrStore "Nimm "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1072)).p(c.ds(0xE21E)).w(0x14)); // SYS_StrStore "Benutze "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x108D)).p(c.ds(0xE233)).w(0x14)); // SYS_StrStore "Drehe "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1094)).p(c.ds(0xE248)).w(0x14)); // SYS_StrStore "Drücke "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x109C)).p(c.ds(0xE25D)).w(0x14)); // SYS_StrStore "Grabe "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x10A3)).p(c.ds(0xE272)).w(0x14)); // SYS_StrStore "Klopfe "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x10AB)).p(c.ds(0xE287)).w(0x14)); // SYS_StrStore "Schlage ein "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x10B8)).p(c.ds(0xE29C)).w(0x14)); // SYS_StrStore "Schiebe "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x10C1)).p(c.ds(0xE2B1)).w(0x14)); // SYS_StrStore "Schließe "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x10CB)).p(c.ds(0xE2C6)).w(0x14)); // SYS_StrStore "Starte "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x10D3)).p(c.ds(0xE2DB)).w(0x14)); // SYS_StrStore "Stecke "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x10DB)).p(c.ds(0xE2F0)).w(0x14)); // SYS_StrStore "Steig ins "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x10E6)).p(c.ds(0xE305)).w(0x14)); // SYS_StrStore "Verschiebe "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x10F2)).p(c.ds(0xE31A)).w(0x14)); // SYS_StrStore "Wirf "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x10F8)).p(c.ds(0xE32F)).w(0x14)); // SYS_StrStore "Öffne "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x10FF)).p(c.ds(0xE344)).w(0x14)); // SYS_StrStore "Ziehe "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1106)).p(c.ds(0xE359)).w(0x14)); // SYS_StrStore "Fülle "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x109C)).p(c.ds(0xE36E)).w(0x14)); // SYS_StrStore "Grabe "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x110D)).p(c.ds(0xE383)).w(0x14)); // SYS_StrStore "Haue "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1113)).p(c.ds(0xE398)).w(0x14)); // SYS_StrStore "Ignoriere "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x111E)).p(c.ds(0xE3AD)).w(0x14)); // SYS_StrStore "Iß "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1122)).p(c.ds(0xE3C2)).w(0x14)); // SYS_StrStore "Leere "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1129)).p(c.ds(0xE3D7)).w(0x14)); // SYS_StrStore "Rieche "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1131)).p(c.ds(0xE3EC)).w(0x14)); // SYS_StrStore "Schmiere "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x113B)).p(c.ds(0xE401)).w(0x14)); // SYS_StrStore "Zerstöre "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1145)).p(c.ds(0xE416)).w(0x14)); // SYS_StrStore "Vernichte "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1150)).p(c.ds(0xE42B)).w(0x14)); // SYS_StrStore "Reiße "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x10A3)).p(c.ds(0xE440)).w(0x14)); // SYS_StrStore "Klopfe "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1157)).p(c.ds(0xE455)).w(0x14)); // SYS_StrStore "Verhaue "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1160)).p(c.ds(0xE46A)).w(0x14)); // SYS_StrStore "Steig auf "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x116B)).p(c.ds(0xE47F)).w(0x14)); // SYS_StrStore "Tauche in "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1176)).p(c.ds(0xE494)).w(0x14)); // SYS_StrStore "Zerlege "
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x117F)).p(c.ds(0xC428)).w(0x14)); // SYS_StrStore " "
	c.s8(g_itemNames + 0x15, 1);
	c.s8(g_itemNames + 0x16, 0);
	c.s8(g_itemNames + 0x1B, 0);
	c.s8(g_itemNames + 0x17, 0);
	c.s8(g_itemNames + 0x1C, 0);
	c.s8(g_itemNames + 0x18, 0);
	c.s8(g_itemNames + 0x1D, 0);
	c.s8(g_itemNames + 0x19, 0);
	c.s8(g_itemNames + 0x1E, 0);
	c.s8(g_itemNames + 0x1A, 0);
	c.s8(g_itemNames + 0x1F, 0);
	c.s8(g_itemNames + 0x20, 0);
	c.s8(g_itemNames + 0x21, 0);
	c.s8(g_itemNames + 0x22, 0);
	c.s8(g_itemNames + 0x23, 0);
	c.s8(g_itemNames + 0x24, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1181)).p(c.ds(0xC451)).w(0x14)); // SYS_StrStore "Masterkey"
	c.s8(g_itemNames + 0x3E, 1);
	c.s8(g_itemNames + 0x3F, 1);
	c.s8(g_itemNames + 0x44, 0);
	c.s8(g_itemNames + 0x40, 2);
	c.s8(g_itemNames + 0x45, 1);
	c.s8(g_itemNames + 0x41, 0);
	c.s8(g_itemNames + 0x46, 0);
	c.s8(g_itemNames + 0x42, 0);
	c.s8(g_itemNames + 0x47, 0);
	c.s8(g_itemNames + 0x43, 0);
	c.s8(g_itemNames + 0x48, 0);
	c.s8(g_itemNames + 0x49, 0);
	c.s8(g_itemNames + 0x4A, 0);
	c.s8(g_itemNames + 0x4B, 0);
	c.s8(g_itemNames + 0x4C, 0);
	c.s8(g_itemNames + 0x4D, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x118B)).p(c.ds(0xC47A)).w(0x14)); // SYS_StrStore "Sauerstoffpatrone"
	c.s8(g_itemNames + 0x67, 1);
	c.s8(g_itemNames + 0x68, 1);
	c.s8(g_itemNames + 0x6D, 0);
	c.s8(g_itemNames + 0x69, 2);
	c.s8(g_itemNames + 0x6E, 1);
	c.s8(g_itemNames + 0x6A, 0);
	c.s8(g_itemNames + 0x6F, 0);
	c.s8(g_itemNames + 0x6B, 0);
	c.s8(g_itemNames + 0x70, 0);
	c.s8(g_itemNames + 0x6C, 0);
	c.s8(g_itemNames + 0x71, 0);
	c.s8(g_itemNames + 0x72, 0);
	c.s8(g_itemNames + 0x73, 0);
	c.s8(g_itemNames + 0x74, 0);
	c.s8(g_itemNames + 0x75, 0);
	c.s8(g_itemNames + 0x76, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x119D)).p(c.ds(0xC4A3)).w(0x14)); // SYS_StrStore "Atemmaske"
	c.s8(g_itemNames + 0x90, 1);
	c.s8(g_itemNames + 0x91, 1);
	c.s8(g_itemNames + 0x96, 0);
	c.s8(g_itemNames + 0x92, 5);
	c.s8(g_itemNames + 0x97, 0);
	c.s8(g_itemNames + 0x93, 0);
	c.s8(g_itemNames + 0x98, 0);
	c.s8(g_itemNames + 0x94, 0);
	c.s8(g_itemNames + 0x99, 0);
	c.s8(g_itemNames + 0x95, 0);
	c.s8(g_itemNames + 0x9A, 0);
	c.s8(g_itemNames + 0x9B, 0);
	c.s8(g_itemNames + 0x9C, 0);
	c.s8(g_itemNames + 0x9D, 0);
	c.s8(g_itemNames + 0x9E, 0);
	c.s8(g_itemNames + 0x9F, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x11A7)).p(c.ds(0xC4CC)).w(0x14)); // SYS_StrStore "Kasten"
	c.s8(g_itemNames + 0xB9, 1);
	c.s8(g_itemNames + 0xBA, 1);
	c.s8(g_itemNames + 0xBF, 0);
	c.s8(g_itemNames + 0xBB, 2);
	c.s8(g_itemNames + 0xC0, 0);
	c.s8(g_itemNames + 0xBC, 0);
	c.s8(g_itemNames + 0xC1, 0);
	c.s8(g_itemNames + 0xBD, 0);
	c.s8(g_itemNames + 0xC2, 0);
	c.s8(g_itemNames + 0xBE, 0);
	c.s8(g_itemNames + 0xC3, 0);
	c.s8(g_itemNames + 0xC4, 0);
	c.s8(g_itemNames + 0xC5, 0);
	c.s8(g_itemNames + 0xC6, 0);
	c.s8(g_itemNames + 0xC7, 0);
	c.s8(g_itemNames + 0xC8, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x11AE)).p(c.ds(0xC4F5)).w(0x14)); // SYS_StrStore "Batterie"
	c.s8(g_itemNames + 0xE2, 1);
	c.s8(g_itemNames + 0xE3, 1);
	c.s8(g_itemNames + 0xE8, 0);
	c.s8(g_itemNames + 0xE4, 17);
	c.s8(g_itemNames + 0xE9, 1);
	c.s8(g_itemNames + 0xE5, 2);
	c.s8(g_itemNames + 0xEA, 1);
	c.s8(g_itemNames + 0xE6, 0);
	c.s8(g_itemNames + 0xEB, 0);
	c.s8(g_itemNames + 0xE7, 0);
	c.s8(g_itemNames + 0xEC, 0);
	c.s8(g_itemNames + 0xED, 0);
	c.s8(g_itemNames + 0xEE, 0);
	c.s8(g_itemNames + 0xEF, 0);
	c.s8(g_itemNames + 0xF0, 0);
	c.s8(g_itemNames + 0xF1, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x11B7)).p(c.ds(0xC51E)).w(0x14)); // SYS_StrStore "Klotz"
	c.s8(g_itemNames + 0x10B, 1);
	c.s8(g_itemNames + 0x10C, 1);
	c.s8(g_itemNames + 0x111, 0);
	c.s8(g_itemNames + 0x10D, 0);
	c.s8(g_itemNames + 0x112, 0);
	c.s8(g_itemNames + 0x10E, 0);
	c.s8(g_itemNames + 0x113, 0);
	c.s8(g_itemNames + 0x10F, 0);
	c.s8(g_itemNames + 0x114, 0);
	c.s8(g_itemNames + 0x110, 0);
	c.s8(g_itemNames + 0x115, 0);
	c.s8(g_itemNames + 0x116, 0);
	c.s8(g_itemNames + 0x117, 0);
	c.s8(g_itemNames + 0x118, 0);
	c.s8(g_itemNames + 0x119, 0);
	c.s8(g_itemNames + 0x11A, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x11BD)).p(c.ds(0xC547)).w(0x14)); // SYS_StrStore "Blume"
	c.s8(g_itemNames + 0x134, 1);
	c.s8(g_itemNames + 0x135, 1);
	c.s8(g_itemNames + 0x13A, 0);
	c.s8(g_itemNames + 0x136, 0);
	c.s8(g_itemNames + 0x13B, 0);
	c.s8(g_itemNames + 0x137, 0);
	c.s8(g_itemNames + 0x13C, 0);
	c.s8(g_itemNames + 0x138, 0);
	c.s8(g_itemNames + 0x13D, 0);
	c.s8(g_itemNames + 0x139, 0);
	c.s8(g_itemNames + 0x13E, 0);
	c.s8(g_itemNames + 0x13F, 0);
	c.s8(g_itemNames + 0x140, 0);
	c.s8(g_itemNames + 0x141, 0);
	c.s8(g_itemNames + 0x142, 0);
	c.s8(g_itemNames + 0x143, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x11C3)).p(c.ds(0xC570)).w(0x14)); // SYS_StrStore "Latte"
	c.s8(g_itemNames + 0x15D, 1);
	c.s8(g_itemNames + 0x15E, 1);
	c.s8(g_itemNames + 0x163, 0);
	c.s8(g_itemNames + 0x15F, 2);
	c.s8(g_itemNames + 0x164, 2);
	c.s8(g_itemNames + 0x160, 0);
	c.s8(g_itemNames + 0x165, 0);
	c.s8(g_itemNames + 0x161, 0);
	c.s8(g_itemNames + 0x166, 0);
	c.s8(g_itemNames + 0x162, 0);
	c.s8(g_itemNames + 0x167, 0);
	c.s8(g_itemNames + 0x168, 0);
	c.s8(g_itemNames + 0x169, 0);
	c.s8(g_itemNames + 0x16A, 0);
	c.s8(g_itemNames + 0x16B, 0);
	c.s8(g_itemNames + 0x16C, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x11C9)).p(c.ds(0xC599)).w(0x14)); // SYS_StrStore "Blechnapf"
	c.s8(g_itemNames + 0x186, 1);
	c.s8(g_itemNames + 0x187, 1);
	c.s8(g_itemNames + 0x18C, 0);
	c.s8(g_itemNames + 0x188, 17);
	c.s8(g_itemNames + 0x18D, 1);
	c.s8(g_itemNames + 0x189, 26);
	c.s8(g_itemNames + 0x18E, 1);
	c.s8(g_itemNames + 0x18A, 35);
	c.s8(g_itemNames + 0x18F, 0);
	c.s8(g_itemNames + 0x18B, 0);
	c.s8(g_itemNames + 0x190, 0);
	c.s8(g_itemNames + 0x191, 0);
	c.s8(g_itemNames + 0x192, 0);
	c.s8(g_itemNames + 0x193, 0);
	c.s8(g_itemNames + 0x194, 0);
	c.s8(g_itemNames + 0x195, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x11D3)).p(c.ds(0xC5C2)).w(0x14)); // SYS_StrStore "Hauptschlüssel"
	c.s8(g_itemNames + 0x1AF, 1);
	c.s8(g_itemNames + 0x1B0, 1);
	c.s8(g_itemNames + 0x1B5, 0);
	c.s8(g_itemNames + 0x1B1, 2);
	c.s8(g_itemNames + 0x1B6, 1);
	c.s8(g_itemNames + 0x1B2, 0);
	c.s8(g_itemNames + 0x1B7, 0);
	c.s8(g_itemNames + 0x1B3, 0);
	c.s8(g_itemNames + 0x1B8, 0);
	c.s8(g_itemNames + 0x1B4, 0);
	c.s8(g_itemNames + 0x1B9, 0);
	c.s8(g_itemNames + 0x1BA, 0);
	c.s8(g_itemNames + 0x1BB, 0);
	c.s8(g_itemNames + 0x1BC, 0);
	c.s8(g_itemNames + 0x1BD, 0);
	c.s8(g_itemNames + 0x1BE, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x119D)).p(c.ds(0xC5EB)).w(0x14)); // SYS_StrStore "Atemmaske"
	c.s8(g_itemNames + 0x1D8, 1);
	c.s8(g_itemNames + 0x1D9, 1);
	c.s8(g_itemNames + 0x1DE, 0);
	c.s8(g_itemNames + 0x1DA, 5);
	c.s8(g_itemNames + 0x1DF, 0);
	c.s8(g_itemNames + 0x1DB, 0);
	c.s8(g_itemNames + 0x1E0, 0);
	c.s8(g_itemNames + 0x1DC, 0);
	c.s8(g_itemNames + 0x1E1, 0);
	c.s8(g_itemNames + 0x1DD, 0);
	c.s8(g_itemNames + 0x1E2, 0);
	c.s8(g_itemNames + 0x1E3, 0);
	c.s8(g_itemNames + 0x1E4, 0);
	c.s8(g_itemNames + 0x1E5, 0);
	c.s8(g_itemNames + 0x1E6, 0);
	c.s8(g_itemNames + 0x1E7, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x11C9)).p(c.ds(0xC614)).w(0x14)); // SYS_StrStore "Blechnapf"
	c.s8(g_itemNames + 0x201, 1);
	c.s8(g_itemNames + 0x202, 1);
	c.s8(g_itemNames + 0x207, 0);
	c.s8(g_itemNames + 0x203, 2);
	c.s8(g_itemNames + 0x208, 2);
	c.s8(g_itemNames + 0x204, 0);
	c.s8(g_itemNames + 0x209, 0);
	c.s8(g_itemNames + 0x205, 0);
	c.s8(g_itemNames + 0x20A, 0);
	c.s8(g_itemNames + 0x206, 0);
	c.s8(g_itemNames + 0x20B, 0);
	c.s8(g_itemNames + 0x20C, 0);
	c.s8(g_itemNames + 0x20D, 0);
	c.s8(g_itemNames + 0x20E, 0);
	c.s8(g_itemNames + 0x20F, 0);
	c.s8(g_itemNames + 0x210, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x11E2)).p(c.ds(0xC63D)).w(0x14)); // SYS_StrStore "Brei"
	c.s8(g_itemNames + 0x22A, 1);
	c.s8(g_itemNames + 0x22B, 1);
	c.s8(g_itemNames + 0x230, 0);
	c.s8(g_itemNames + 0x22C, 2);
	c.s8(g_itemNames + 0x231, 1);
	c.s8(g_itemNames + 0x22D, 0);
	c.s8(g_itemNames + 0x232, 0);
	c.s8(g_itemNames + 0x22E, 0);
	c.s8(g_itemNames + 0x233, 0);
	c.s8(g_itemNames + 0x22F, 0);
	c.s8(g_itemNames + 0x234, 0);
	c.s8(g_itemNames + 0x235, 0);
	c.s8(g_itemNames + 0x236, 0);
	c.s8(g_itemNames + 0x237, 0);
	c.s8(g_itemNames + 0x238, 0);
	c.s8(g_itemNames + 0x239, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x11E7)).p(c.ds(0xC666)).w(0x14)); // SYS_StrStore "Löffel"
	c.s8(g_itemNames + 0x253, 1);
	c.s8(g_itemNames + 0x254, 1);
	c.s8(g_itemNames + 0x259, 0);
	c.s8(g_itemNames + 0x255, 2);
	c.s8(g_itemNames + 0x25A, 4);
	c.s8(g_itemNames + 0x256, 21);
	c.s8(g_itemNames + 0x25B, 1);
	c.s8(g_itemNames + 0x257, 0);
	c.s8(g_itemNames + 0x25C, 0);
	c.s8(g_itemNames + 0x258, 0);
	c.s8(g_itemNames + 0x25D, 0);
	c.s8(g_itemNames + 0x25E, 0);
	c.s8(g_itemNames + 0x25F, 0);
	c.s8(g_itemNames + 0x260, 0);
	c.s8(g_itemNames + 0x261, 0);
	c.s8(g_itemNames + 0x262, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x11EE)).p(c.ds(0xC68F)).w(0x14)); // SYS_StrStore "Buch"
	c.s8(g_itemNames + 0x27C, 1);
	c.s8(g_itemNames + 0x27D, 1);
	c.s8(g_itemNames + 0x282, 0);
	c.s8(g_itemNames + 0x27E, 0);
	c.s8(g_itemNames + 0x283, 0);
	c.s8(g_itemNames + 0x27F, 0);
	c.s8(g_itemNames + 0x284, 0);
	c.s8(g_itemNames + 0x280, 0);
	c.s8(g_itemNames + 0x285, 0);
	c.s8(g_itemNames + 0x281, 0);
	c.s8(g_itemNames + 0x286, 0);
	c.s8(g_itemNames + 0x287, 0);
	c.s8(g_itemNames + 0x288, 0);
	c.s8(g_itemNames + 0x289, 0);
	c.s8(g_itemNames + 0x28A, 0);
	c.s8(g_itemNames + 0x28B, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x11F3)).p(c.ds(0xC6B8)).w(0x14)); // SYS_StrStore "Breilatte"
	c.s8(g_itemNames + 0x2A5, 1);
	c.s8(g_itemNames + 0x2A6, 1);
	c.s8(g_itemNames + 0x2AB, 0);
	c.s8(g_itemNames + 0x2A7, 2);
	c.s8(g_itemNames + 0x2AC, 2);
	c.s8(g_itemNames + 0x2A8, 0);
	c.s8(g_itemNames + 0x2AD, 0);
	c.s8(g_itemNames + 0x2A9, 0);
	c.s8(g_itemNames + 0x2AE, 0);
	c.s8(g_itemNames + 0x2AA, 0);
	c.s8(g_itemNames + 0x2AF, 0);
	c.s8(g_itemNames + 0x2B0, 0);
	c.s8(g_itemNames + 0x2B1, 0);
	c.s8(g_itemNames + 0x2B2, 0);
	c.s8(g_itemNames + 0x2B3, 0);
	c.s8(g_itemNames + 0x2B4, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x11FD)).p(c.ds(0xC6E1)).w(0x14)); // SYS_StrStore "Passierschein"
	c.s8(g_itemNames + 0x2CE, 1);
	c.s8(g_itemNames + 0x2CF, 1);
	c.s8(g_itemNames + 0x2D4, 0);
	c.s8(g_itemNames + 0x2D0, 2);
	c.s8(g_itemNames + 0x2D5, 2);
	c.s8(g_itemNames + 0x2D1, 0);
	c.s8(g_itemNames + 0x2D6, 0);
	c.s8(g_itemNames + 0x2D2, 0);
	c.s8(g_itemNames + 0x2D7, 0);
	c.s8(g_itemNames + 0x2D3, 0);
	c.s8(g_itemNames + 0x2D8, 0);
	c.s8(g_itemNames + 0x2D9, 0);
	c.s8(g_itemNames + 0x2DA, 0);
	c.s8(g_itemNames + 0x2DB, 0);
	c.s8(g_itemNames + 0x2DC, 0);
	c.s8(g_itemNames + 0x2DD, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x120B)).p(c.ds(0xC70A)).w(0x14)); // SYS_StrStore "Polizeiabzeichen"
	c.s8(g_itemNames + 0x2F7, 1);
	c.s8(g_itemNames + 0x2F8, 1);
	c.s8(g_itemNames + 0x2FD, 0);
	c.s8(g_itemNames + 0x2F9, 0);
	c.s8(g_itemNames + 0x2FE, 0);
	c.s8(g_itemNames + 0x2FA, 0);
	c.s8(g_itemNames + 0x2FF, 0);
	c.s8(g_itemNames + 0x2FB, 0);
	c.s8(g_itemNames + 0x300, 0);
	c.s8(g_itemNames + 0x2FC, 0);
	c.s8(g_itemNames + 0x301, 0);
	c.s8(g_itemNames + 0x302, 0);
	c.s8(g_itemNames + 0x303, 0);
	c.s8(g_itemNames + 0x304, 0);
	c.s8(g_itemNames + 0x305, 0);
	c.s8(g_itemNames + 0x306, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x121C)).p(c.ds(0xC733)).w(0x14)); // SYS_StrStore "Golaanuß"
	c.s8(g_itemNames + 0x320, 1);
	c.s8(g_itemNames + 0x321, 1);
	c.s8(g_itemNames + 0x326, 0);
	c.s8(g_itemNames + 0x322, 2);
	c.s8(g_itemNames + 0x327, 2);
	c.s8(g_itemNames + 0x323, 0);
	c.s8(g_itemNames + 0x328, 0);
	c.s8(g_itemNames + 0x324, 0);
	c.s8(g_itemNames + 0x329, 0);
	c.s8(g_itemNames + 0x325, 0);
	c.s8(g_itemNames + 0x32A, 0);
	c.s8(g_itemNames + 0x32B, 0);
	c.s8(g_itemNames + 0x32C, 0);
	c.s8(g_itemNames + 0x32D, 0);
	c.s8(g_itemNames + 0x32E, 0);
	c.s8(g_itemNames + 0x32F, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1225)).p(c.ds(0xC75C)).w(0x14)); // SYS_StrStore "Golaanüsse"
	c.s8(g_itemNames + 0x349, 1);
	c.s8(g_itemNames + 0x34A, 1);
	c.s8(g_itemNames + 0x34F, 0);
	c.s8(g_itemNames + 0x34B, 2);
	c.s8(g_itemNames + 0x350, 0);
	c.s8(g_itemNames + 0x34C, 0);
	c.s8(g_itemNames + 0x351, 0);
	c.s8(g_itemNames + 0x34D, 0);
	c.s8(g_itemNames + 0x352, 0);
	c.s8(g_itemNames + 0x34E, 0);
	c.s8(g_itemNames + 0x353, 0);
	c.s8(g_itemNames + 0x354, 0);
	c.s8(g_itemNames + 0x355, 0);
	c.s8(g_itemNames + 0x356, 0);
	c.s8(g_itemNames + 0x357, 0);
	c.s8(g_itemNames + 0x358, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1230)).p(c.ds(0xC785)).w(0x14)); // SYS_StrStore "Handschuh"
	c.s8(g_itemNames + 0x372, 1);
	c.s8(g_itemNames + 0x373, 1);
	c.s8(g_itemNames + 0x378, 0);
	c.s8(g_itemNames + 0x374, 2);
	c.s8(g_itemNames + 0x379, 2);
	c.s8(g_itemNames + 0x375, 0);
	c.s8(g_itemNames + 0x37A, 0);
	c.s8(g_itemNames + 0x376, 0);
	c.s8(g_itemNames + 0x37B, 0);
	c.s8(g_itemNames + 0x377, 0);
	c.s8(g_itemNames + 0x37C, 0);
	c.s8(g_itemNames + 0x37D, 0);
	c.s8(g_itemNames + 0x37E, 0);
	c.s8(g_itemNames + 0x37F, 0);
	c.s8(g_itemNames + 0x380, 0);
	c.s8(g_itemNames + 0x381, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x123A)).p(c.ds(0xC7AE)).w(0x14)); // SYS_StrStore "Messer"
	c.s8(g_itemNames + 0x39B, 1);
	c.s8(g_itemNames + 0x39C, 1);
	c.s8(g_itemNames + 0x3A1, 0);
	c.s8(g_itemNames + 0x39D, 2);
	c.s8(g_itemNames + 0x3A2, 2);
	c.s8(g_itemNames + 0x39E, 0);
	c.s8(g_itemNames + 0x3A3, 0);
	c.s8(g_itemNames + 0x39F, 0);
	c.s8(g_itemNames + 0x3A4, 0);
	c.s8(g_itemNames + 0x3A0, 0);
	c.s8(g_itemNames + 0x3A5, 0);
	c.s8(g_itemNames + 0x3A6, 0);
	c.s8(g_itemNames + 0x3A7, 0);
	c.s8(g_itemNames + 0x3A8, 0);
	c.s8(g_itemNames + 0x3A9, 0);
	c.s8(g_itemNames + 0x3AA, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1241)).p(c.ds(0xC7D7)).w(0x14)); // SYS_StrStore "Dorn"
	c.s8(g_itemNames + 0x3C4, 1);
	c.s8(g_itemNames + 0x3C5, 1);
	c.s8(g_itemNames + 0x3CA, 0);
	c.s8(g_itemNames + 0x3C6, 2);
	c.s8(g_itemNames + 0x3CB, 2);
	c.s8(g_itemNames + 0x3C7, 0);
	c.s8(g_itemNames + 0x3CC, 0);
	c.s8(g_itemNames + 0x3C8, 0);
	c.s8(g_itemNames + 0x3CD, 0);
	c.s8(g_itemNames + 0x3C9, 0);
	c.s8(g_itemNames + 0x3CE, 0);
	c.s8(g_itemNames + 0x3CF, 0);
	c.s8(g_itemNames + 0x3D0, 0);
	c.s8(g_itemNames + 0x3D1, 0);
	c.s8(g_itemNames + 0x3D2, 0);
	c.s8(g_itemNames + 0x3D3, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1246)).p(c.ds(0xC800)).w(0x14)); // SYS_StrStore "Drachenfeuer"
	c.s8(g_itemNames + 0x3ED, 1);
	c.s8(g_itemNames + 0x3EE, 1);
	c.s8(g_itemNames + 0x3F3, 0);
	c.s8(g_itemNames + 0x3EF, 2);
	c.s8(g_itemNames + 0x3F4, 0);
	c.s8(g_itemNames + 0x3F0, 17);
	c.s8(g_itemNames + 0x3F5, 0);
	c.s8(g_itemNames + 0x3F1, 0);
	c.s8(g_itemNames + 0x3F6, 0);
	c.s8(g_itemNames + 0x3F2, 0);
	c.s8(g_itemNames + 0x3F7, 0);
	c.s8(g_itemNames + 0x3F8, 0);
	c.s8(g_itemNames + 0x3F9, 0);
	c.s8(g_itemNames + 0x3FA, 0);
	c.s8(g_itemNames + 0x3FB, 0);
	c.s8(g_itemNames + 0x3FC, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1253)).p(c.ds(0xC829)).w(0x14)); // SYS_StrStore "Stinkpilz"
	c.s8(g_itemNames + 0x416, 1);
	c.s8(g_itemNames + 0x417, 1);
	c.s8(g_itemNames + 0x41C, 0);
	c.s8(g_itemNames + 0x418, 17);
	c.s8(g_itemNames + 0x41D, 1);
	c.s8(g_itemNames + 0x419, 0);
	c.s8(g_itemNames + 0x41E, 0);
	c.s8(g_itemNames + 0x41A, 0);
	c.s8(g_itemNames + 0x41F, 0);
	c.s8(g_itemNames + 0x41B, 0);
	c.s8(g_itemNames + 0x420, 0);
	c.s8(g_itemNames + 0x421, 0);
	c.s8(g_itemNames + 0x422, 0);
	c.s8(g_itemNames + 0x423, 0);
	c.s8(g_itemNames + 0x424, 0);
	c.s8(g_itemNames + 0x425, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x121C)).p(c.ds(0xC852)).w(0x14)); // SYS_StrStore "Golaanuß"
	c.s8(g_itemNames + 0x43F, 1);
	c.s8(g_itemNames + 0x440, 1);
	c.s8(g_itemNames + 0x445, 0);
	c.s8(g_itemNames + 0x441, 2);
	c.s8(g_itemNames + 0x446, 2);
	c.s8(g_itemNames + 0x442, 0);
	c.s8(g_itemNames + 0x447, 0);
	c.s8(g_itemNames + 0x443, 0);
	c.s8(g_itemNames + 0x448, 0);
	c.s8(g_itemNames + 0x444, 0);
	c.s8(g_itemNames + 0x449, 0);
	c.s8(g_itemNames + 0x44A, 0);
	c.s8(g_itemNames + 0x44B, 0);
	c.s8(g_itemNames + 0x44C, 0);
	c.s8(g_itemNames + 0x44D, 0);
	c.s8(g_itemNames + 0x44E, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x125D)).p(c.ds(0xC87B)).w(0x14)); // SYS_StrStore "Ausrüstung"
	c.s8(g_itemNames + 0x468, 1);
	c.s8(g_itemNames + 0x469, 1);
	c.s8(g_itemNames + 0x46E, 0);
	c.s8(g_itemNames + 0x46A, 2);
	c.s8(g_itemNames + 0x46F, 2);
	c.s8(g_itemNames + 0x46B, 0);
	c.s8(g_itemNames + 0x470, 0);
	c.s8(g_itemNames + 0x46C, 0);
	c.s8(g_itemNames + 0x471, 0);
	c.s8(g_itemNames + 0x46D, 0);
	c.s8(g_itemNames + 0x472, 0);
	c.s8(g_itemNames + 0x473, 0);
	c.s8(g_itemNames + 0x474, 0);
	c.s8(g_itemNames + 0x475, 0);
	c.s8(g_itemNames + 0x476, 0);
	c.s8(g_itemNames + 0x477, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1268)).p(c.ds(0xC8A4)).w(0x14)); // SYS_StrStore "Geldbörse"
	c.s8(g_itemNames + 0x491, 1);
	c.s8(g_itemNames + 0x492, 1);
	c.s8(g_itemNames + 0x497, 0);
	c.s8(g_itemNames + 0x493, 0);
	c.s8(g_itemNames + 0x498, 0);
	c.s8(g_itemNames + 0x494, 0);
	c.s8(g_itemNames + 0x499, 0);
	c.s8(g_itemNames + 0x495, 0);
	c.s8(g_itemNames + 0x49A, 0);
	c.s8(g_itemNames + 0x496, 0);
	c.s8(g_itemNames + 0x49B, 0);
	c.s8(g_itemNames + 0x49C, 0);
	c.s8(g_itemNames + 0x49D, 0);
	c.s8(g_itemNames + 0x49E, 0);
	c.s8(g_itemNames + 0x49F, 0);
	c.s8(g_itemNames + 0x4A0, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1272)).p(c.ds(0xC8CD)).w(0x14)); // SYS_StrStore "Geld"
	c.s8(g_itemNames + 0x4BA, 1);
	c.s8(g_itemNames + 0x4BB, 0);
	c.s8(g_itemNames + 0x4C0, 0);
	c.s8(g_itemNames + 0x4BC, 0);
	c.s8(g_itemNames + 0x4C1, 0);
	c.s8(g_itemNames + 0x4BD, 0);
	c.s8(g_itemNames + 0x4C2, 0);
	c.s8(g_itemNames + 0x4BE, 0);
	c.s8(g_itemNames + 0x4C3, 0);
	c.s8(g_itemNames + 0x4BF, 0);
	c.s8(g_itemNames + 0x4C4, 0);
	c.s8(g_itemNames + 0x4C5, 0);
	c.s8(g_itemNames + 0x4C6, 0);
	c.s8(g_itemNames + 0x4C7, 0);
	c.s8(g_itemNames + 0x4C8, 0);
	c.s8(g_itemNames + 0x4C9, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1277)).p(c.ds(0xC8F6)).w(0x14)); // SYS_StrStore "Eintrittskarte"
	c.s8(g_itemNames + 0x4E3, 1);
	c.s8(g_itemNames + 0x4E4, 1);
	c.s8(g_itemNames + 0x4E9, 0);
	c.s8(g_itemNames + 0x4E5, 0);
	c.s8(g_itemNames + 0x4EA, 0);
	c.s8(g_itemNames + 0x4E6, 0);
	c.s8(g_itemNames + 0x4EB, 0);
	c.s8(g_itemNames + 0x4E7, 0);
	c.s8(g_itemNames + 0x4EC, 0);
	c.s8(g_itemNames + 0x4E8, 0);
	c.s8(g_itemNames + 0x4ED, 0);
	c.s8(g_itemNames + 0x4EE, 0);
	c.s8(g_itemNames + 0x4EF, 0);
	c.s8(g_itemNames + 0x4F0, 0);
	c.s8(g_itemNames + 0x4F1, 0);
	c.s8(g_itemNames + 0x4F2, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1286)).p(c.ds(0xC91F)).w(0x14)); // SYS_StrStore "Torte"
	c.s8(g_itemNames + 0x50C, 1);
	c.s8(g_itemNames + 0x50D, 1);
	c.s8(g_itemNames + 0x512, 0);
	c.s8(g_itemNames + 0x50E, 0);
	c.s8(g_itemNames + 0x513, 0);
	c.s8(g_itemNames + 0x50F, 0);
	c.s8(g_itemNames + 0x514, 0);
	c.s8(g_itemNames + 0x510, 0);
	c.s8(g_itemNames + 0x515, 0);
	c.s8(g_itemNames + 0x511, 0);
	c.s8(g_itemNames + 0x516, 0);
	c.s8(g_itemNames + 0x517, 0);
	c.s8(g_itemNames + 0x518, 0);
	c.s8(g_itemNames + 0x519, 0);
	c.s8(g_itemNames + 0x51A, 0);
	c.s8(g_itemNames + 0x51B, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1286)).p(c.ds(0xC948)).w(0x14)); // SYS_StrStore "Torte"
	c.s8(g_itemNames + 0x535, 1);
	c.s8(g_itemNames + 0x536, 1);
	c.s8(g_itemNames + 0x53B, 0);
	c.s8(g_itemNames + 0x537, 0);
	c.s8(g_itemNames + 0x53C, 0);
	c.s8(g_itemNames + 0x538, 0);
	c.s8(g_itemNames + 0x53D, 0);
	c.s8(g_itemNames + 0x539, 0);
	c.s8(g_itemNames + 0x53E, 0);
	c.s8(g_itemNames + 0x53A, 0);
	c.s8(g_itemNames + 0x53F, 0);
	c.s8(g_itemNames + 0x540, 0);
	c.s8(g_itemNames + 0x541, 0);
	c.s8(g_itemNames + 0x542, 0);
	c.s8(g_itemNames + 0x543, 0);
	c.s8(g_itemNames + 0x544, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x128C)).p(c.ds(0xC971)).w(0x14)); // SYS_StrStore "Bierdose"
	c.s8(g_itemNames + 0x55E, 1);
	c.s8(g_itemNames + 0x55F, 1);
	c.s8(g_itemNames + 0x564, 0);
	c.s8(g_itemNames + 0x560, 0);
	c.s8(g_itemNames + 0x565, 0);
	c.s8(g_itemNames + 0x561, 0);
	c.s8(g_itemNames + 0x566, 0);
	c.s8(g_itemNames + 0x562, 0);
	c.s8(g_itemNames + 0x567, 0);
	c.s8(g_itemNames + 0x563, 0);
	c.s8(g_itemNames + 0x568, 0);
	c.s8(g_itemNames + 0x569, 0);
	c.s8(g_itemNames + 0x56A, 0);
	c.s8(g_itemNames + 0x56B, 0);
	c.s8(g_itemNames + 0x56C, 0);
	c.s8(g_itemNames + 0x56D, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1295)).p(c.ds(0xC99A)).w(0x14)); // SYS_StrStore "Päckchen"
	c.s8(g_itemNames + 0x587, 1);
	c.s8(g_itemNames + 0x588, 1);
	c.s8(g_itemNames + 0x58D, 0);
	c.s8(g_itemNames + 0x589, 0);
	c.s8(g_itemNames + 0x58E, 0);
	c.s8(g_itemNames + 0x58A, 0);
	c.s8(g_itemNames + 0x58F, 0);
	c.s8(g_itemNames + 0x58B, 0);
	c.s8(g_itemNames + 0x590, 0);
	c.s8(g_itemNames + 0x58C, 0);
	c.s8(g_itemNames + 0x591, 0);
	c.s8(g_itemNames + 0x592, 0);
	c.s8(g_itemNames + 0x593, 0);
	c.s8(g_itemNames + 0x594, 0);
	c.s8(g_itemNames + 0x595, 0);
	c.s8(g_itemNames + 0x596, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x129E)).p(c.ds(0xC9C3)).w(0x14)); // SYS_StrStore "Karte NO"
	c.s8(g_itemNames + 0x5B0, 1);
	c.s8(g_itemNames + 0x5B1, 1);
	c.s8(g_itemNames + 0x5B6, 0);
	c.s8(g_itemNames + 0x5B2, 0);
	c.s8(g_itemNames + 0x5B7, 0);
	c.s8(g_itemNames + 0x5B3, 0);
	c.s8(g_itemNames + 0x5B8, 0);
	c.s8(g_itemNames + 0x5B4, 0);
	c.s8(g_itemNames + 0x5B9, 0);
	c.s8(g_itemNames + 0x5B5, 0);
	c.s8(g_itemNames + 0x5BA, 0);
	c.s8(g_itemNames + 0x5BB, 0);
	c.s8(g_itemNames + 0x5BC, 0);
	c.s8(g_itemNames + 0x5BD, 0);
	c.s8(g_itemNames + 0x5BE, 0);
	c.s8(g_itemNames + 0x5BF, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x12A7)).p(c.ds(0xC9EC)).w(0x14)); // SYS_StrStore "Karte NW"
	c.s8(g_itemNames + 0x5D9, 1);
	c.s8(g_itemNames + 0x5DA, 1);
	c.s8(g_itemNames + 0x5DF, 0);
	c.s8(g_itemNames + 0x5DB, 0);
	c.s8(g_itemNames + 0x5E0, 0);
	c.s8(g_itemNames + 0x5DC, 0);
	c.s8(g_itemNames + 0x5E1, 0);
	c.s8(g_itemNames + 0x5DD, 0);
	c.s8(g_itemNames + 0x5E2, 0);
	c.s8(g_itemNames + 0x5DE, 0);
	c.s8(g_itemNames + 0x5E3, 0);
	c.s8(g_itemNames + 0x5E4, 0);
	c.s8(g_itemNames + 0x5E5, 0);
	c.s8(g_itemNames + 0x5E6, 0);
	c.s8(g_itemNames + 0x5E7, 0);
	c.s8(g_itemNames + 0x5E8, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x12B0)).p(c.ds(0xCA15)).w(0x14)); // SYS_StrStore "Karte SO"
	c.s8(g_itemNames + 0x602, 1);
	c.s8(g_itemNames + 0x603, 1);
	c.s8(g_itemNames + 0x608, 0);
	c.s8(g_itemNames + 0x604, 0);
	c.s8(g_itemNames + 0x609, 0);
	c.s8(g_itemNames + 0x605, 0);
	c.s8(g_itemNames + 0x60A, 0);
	c.s8(g_itemNames + 0x606, 0);
	c.s8(g_itemNames + 0x60B, 0);
	c.s8(g_itemNames + 0x607, 0);
	c.s8(g_itemNames + 0x60C, 0);
	c.s8(g_itemNames + 0x60D, 0);
	c.s8(g_itemNames + 0x60E, 0);
	c.s8(g_itemNames + 0x60F, 0);
	c.s8(g_itemNames + 0x610, 0);
	c.s8(g_itemNames + 0x611, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x12B9)).p(c.ds(0xCA3E)).w(0x14)); // SYS_StrStore "Karte SW"
	c.s8(g_itemNames + 0x62B, 1);
	c.s8(g_itemNames + 0x62C, 1);
	c.s8(g_itemNames + 0x631, 0);
	c.s8(g_itemNames + 0x62D, 0);
	c.s8(g_itemNames + 0x632, 0);
	c.s8(g_itemNames + 0x62E, 0);
	c.s8(g_itemNames + 0x633, 0);
	c.s8(g_itemNames + 0x62F, 0);
	c.s8(g_itemNames + 0x634, 0);
	c.s8(g_itemNames + 0x630, 0);
	c.s8(g_itemNames + 0x635, 0);
	c.s8(g_itemNames + 0x636, 0);
	c.s8(g_itemNames + 0x637, 0);
	c.s8(g_itemNames + 0x638, 0);
	c.s8(g_itemNames + 0x639, 0);
	c.s8(g_itemNames + 0x63A, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x12C2)).p(c.ds(0xCA67)).w(0x14)); // SYS_StrStore "Schale"
	c.s8(g_itemNames + 0x654, 1);
	c.s8(g_itemNames + 0x655, 1);
	c.s8(g_itemNames + 0x65A, 0);
	c.s8(g_itemNames + 0x656, 0);
	c.s8(g_itemNames + 0x65B, 0);
	c.s8(g_itemNames + 0x657, 0);
	c.s8(g_itemNames + 0x65C, 0);
	c.s8(g_itemNames + 0x658, 0);
	c.s8(g_itemNames + 0x65D, 0);
	c.s8(g_itemNames + 0x659, 0);
	c.s8(g_itemNames + 0x65E, 0);
	c.s8(g_itemNames + 0x65F, 0);
	c.s8(g_itemNames + 0x660, 0);
	c.s8(g_itemNames + 0x661, 0);
	c.s8(g_itemNames + 0x662, 0);
	c.s8(g_itemNames + 0x663, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x12C9)).p(c.ds(0xCA90)).w(0x14)); // SYS_StrStore "Schlüssel"
	c.s8(g_itemNames + 0x67D, 1);
	c.s8(g_itemNames + 0x67E, 1);
	c.s8(g_itemNames + 0x683, 0);
	c.s8(g_itemNames + 0x67F, 2);
	c.s8(g_itemNames + 0x684, 0);
	c.s8(g_itemNames + 0x680, 0);
	c.s8(g_itemNames + 0x685, 0);
	c.s8(g_itemNames + 0x681, 0);
	c.s8(g_itemNames + 0x686, 0);
	c.s8(g_itemNames + 0x682, 0);
	c.s8(g_itemNames + 0x687, 0);
	c.s8(g_itemNames + 0x688, 0);
	c.s8(g_itemNames + 0x689, 0);
	c.s8(g_itemNames + 0x68A, 0);
	c.s8(g_itemNames + 0x68B, 0);
	c.s8(g_itemNames + 0x68C, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x12D3)).p(c.ds(0xCAB9)).w(0x14)); // SYS_StrStore "Stein von Lakkasoor"
	c.s8(g_itemNames + 0x6A6, 1);
	c.s8(g_itemNames + 0x6A7, 1);
	c.s8(g_itemNames + 0x6AC, 0);
	c.s8(g_itemNames + 0x6A8, 14);
	c.s8(g_itemNames + 0x6AD, 1);
	c.s8(g_itemNames + 0x6A9, 0);
	c.s8(g_itemNames + 0x6AE, 0);
	c.s8(g_itemNames + 0x6AA, 0);
	c.s8(g_itemNames + 0x6AF, 0);
	c.s8(g_itemNames + 0x6AB, 0);
	c.s8(g_itemNames + 0x6B0, 0);
	c.s8(g_itemNames + 0x6B1, 0);
	c.s8(g_itemNames + 0x6B2, 0);
	c.s8(g_itemNames + 0x6B3, 0);
	c.s8(g_itemNames + 0x6B4, 0);
	c.s8(g_itemNames + 0x6B5, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x12E7)).p(c.ds(0xCAE2)).w(0x14)); // SYS_StrStore "Kiste"
	c.s8(g_itemNames + 0x6CF, 1);
	c.s8(g_itemNames + 0x6D0, 1);
	c.s8(g_itemNames + 0x6D5, 0);
	c.s8(g_itemNames + 0x6D1, 2);
	c.s8(g_itemNames + 0x6D6, 2);
	c.s8(g_itemNames + 0x6D2, 0);
	c.s8(g_itemNames + 0x6D7, 0);
	c.s8(g_itemNames + 0x6D3, 0);
	c.s8(g_itemNames + 0x6D8, 0);
	c.s8(g_itemNames + 0x6D4, 0);
	c.s8(g_itemNames + 0x6D9, 0);
	c.s8(g_itemNames + 0x6DA, 0);
	c.s8(g_itemNames + 0x6DB, 0);
	c.s8(g_itemNames + 0x6DC, 0);
	c.s8(g_itemNames + 0x6DD, 0);
	c.s8(g_itemNames + 0x6DE, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x12ED)).p(c.ds(0xCB0B)).w(0x14)); // SYS_StrStore "Zertifikat"
	c.s8(g_itemNames + 0x6F8, 1);
	c.s8(g_itemNames + 0x6F9, 1);
	c.s8(g_itemNames + 0x6FE, 0);
	c.s8(g_itemNames + 0x6FA, 14);
	c.s8(g_itemNames + 0x6FF, 0);
	c.s8(g_itemNames + 0x6FB, 0);
	c.s8(g_itemNames + 0x700, 0);
	c.s8(g_itemNames + 0x6FC, 0);
	c.s8(g_itemNames + 0x701, 0);
	c.s8(g_itemNames + 0x6FD, 0);
	c.s8(g_itemNames + 0x702, 0);
	c.s8(g_itemNames + 0x703, 0);
	c.s8(g_itemNames + 0x704, 0);
	c.s8(g_itemNames + 0x705, 0);
	c.s8(g_itemNames + 0x706, 0);
	c.s8(g_itemNames + 0x707, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1277)).p(c.ds(0xCB34)).w(0x14)); // SYS_StrStore "Eintrittskarte"
	c.s8(g_itemNames + 0x721, 1);
	c.s8(g_itemNames + 0x722, 1);
	c.s8(g_itemNames + 0x727, 0);
	c.s8(g_itemNames + 0x723, 14);
	c.s8(g_itemNames + 0x728, 0);
	c.s8(g_itemNames + 0x724, 0);
	c.s8(g_itemNames + 0x729, 0);
	c.s8(g_itemNames + 0x725, 0);
	c.s8(g_itemNames + 0x72A, 0);
	c.s8(g_itemNames + 0x726, 0);
	c.s8(g_itemNames + 0x72B, 0);
	c.s8(g_itemNames + 0x72C, 0);
	c.s8(g_itemNames + 0x72D, 0);
	c.s8(g_itemNames + 0x72E, 0);
	c.s8(g_itemNames + 0x72F, 0);
	c.s8(g_itemNames + 0x730, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x12F8)).p(c.ds(0xCB5D)).w(0x14)); // SYS_StrStore "Golaakiste"
	c.s8(g_itemNames + 0x74A, 1);
	c.s8(g_itemNames + 0x74B, 1);
	c.s8(g_itemNames + 0x750, 0);
	c.s8(g_itemNames + 0x74C, 2);
	c.s8(g_itemNames + 0x751, 2);
	c.s8(g_itemNames + 0x74D, 0);
	c.s8(g_itemNames + 0x752, 0);
	c.s8(g_itemNames + 0x74E, 0);
	c.s8(g_itemNames + 0x753, 0);
	c.s8(g_itemNames + 0x74F, 0);
	c.s8(g_itemNames + 0x754, 0);
	c.s8(g_itemNames + 0x755, 0);
	c.s8(g_itemNames + 0x756, 0);
	c.s8(g_itemNames + 0x757, 0);
	c.s8(g_itemNames + 0x758, 0);
	c.s8(g_itemNames + 0x759, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1303)).p(c.ds(0xCB86)).w(0x14)); // SYS_StrStore "weißer Schlüssel"
	c.s8(g_itemNames + 0x773, 1);
	c.s8(g_itemNames + 0x774, 1);
	c.s8(g_itemNames + 0x779, 0);
	c.s8(g_itemNames + 0x775, 2);
	c.s8(g_itemNames + 0x77A, 2);
	c.s8(g_itemNames + 0x776, 0);
	c.s8(g_itemNames + 0x77B, 0);
	c.s8(g_itemNames + 0x777, 0);
	c.s8(g_itemNames + 0x77C, 0);
	c.s8(g_itemNames + 0x778, 0);
	c.s8(g_itemNames + 0x77D, 0);
	c.s8(g_itemNames + 0x77E, 0);
	c.s8(g_itemNames + 0x77F, 0);
	c.s8(g_itemNames + 0x780, 0);
	c.s8(g_itemNames + 0x781, 0);
	c.s8(g_itemNames + 0x782, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1314)).p(c.ds(0xCBAF)).w(0x14)); // SYS_StrStore "grüner Schlüssel"
	c.s8(g_itemNames + 0x79C, 1);
	c.s8(g_itemNames + 0x79D, 1);
	c.s8(g_itemNames + 0x7A2, 0);
	c.s8(g_itemNames + 0x79E, 2);
	c.s8(g_itemNames + 0x7A3, 2);
	c.s8(g_itemNames + 0x79F, 0);
	c.s8(g_itemNames + 0x7A4, 0);
	c.s8(g_itemNames + 0x7A0, 0);
	c.s8(g_itemNames + 0x7A5, 0);
	c.s8(g_itemNames + 0x7A1, 0);
	c.s8(g_itemNames + 0x7A6, 0);
	c.s8(g_itemNames + 0x7A7, 0);
	c.s8(g_itemNames + 0x7A8, 0);
	c.s8(g_itemNames + 0x7A9, 0);
	c.s8(g_itemNames + 0x7AA, 0);
	c.s8(g_itemNames + 0x7AB, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1325)).p(c.ds(0xCBD8)).w(0x14)); // SYS_StrStore "roter Schlüssel"
	c.s8(g_itemNames + 0x7C5, 1);
	c.s8(g_itemNames + 0x7C6, 1);
	c.s8(g_itemNames + 0x7CB, 0);
	c.s8(g_itemNames + 0x7C7, 2);
	c.s8(g_itemNames + 0x7CC, 2);
	c.s8(g_itemNames + 0x7C8, 0);
	c.s8(g_itemNames + 0x7CD, 0);
	c.s8(g_itemNames + 0x7C9, 0);
	c.s8(g_itemNames + 0x7CE, 0);
	c.s8(g_itemNames + 0x7CA, 0);
	c.s8(g_itemNames + 0x7CF, 0);
	c.s8(g_itemNames + 0x7D0, 0);
	c.s8(g_itemNames + 0x7D1, 0);
	c.s8(g_itemNames + 0x7D2, 0);
	c.s8(g_itemNames + 0x7D3, 0);
	c.s8(g_itemNames + 0x7D4, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1335)).p(c.ds(0xCC01)).w(0x14)); // SYS_StrStore "gelber Schlüssel"
	c.s8(g_itemNames + 0x7EE, 1);
	c.s8(g_itemNames + 0x7EF, 1);
	c.s8(g_itemNames + 0x7F4, 0);
	c.s8(g_itemNames + 0x7F0, 2);
	c.s8(g_itemNames + 0x7F5, 2);
	c.s8(g_itemNames + 0x7F1, 0);
	c.s8(g_itemNames + 0x7F6, 0);
	c.s8(g_itemNames + 0x7F2, 0);
	c.s8(g_itemNames + 0x7F7, 0);
	c.s8(g_itemNames + 0x7F3, 0);
	c.s8(g_itemNames + 0x7F8, 0);
	c.s8(g_itemNames + 0x7F9, 0);
	c.s8(g_itemNames + 0x7FA, 0);
	c.s8(g_itemNames + 0x7FB, 0);
	c.s8(g_itemNames + 0x7FC, 0);
	c.s8(g_itemNames + 0x7FD, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1346)).p(c.ds(0xCC2A)).w(0x14)); // SYS_StrStore "schwarzer Schlüssel"
	c.s8(g_itemNames + 0x817, 1);
	c.s8(g_itemNames + 0x818, 1);
	c.s8(g_itemNames + 0x81D, 0);
	c.s8(g_itemNames + 0x819, 2);
	c.s8(g_itemNames + 0x81E, 2);
	c.s8(g_itemNames + 0x81A, 0);
	c.s8(g_itemNames + 0x81F, 0);
	c.s8(g_itemNames + 0x81B, 0);
	c.s8(g_itemNames + 0x820, 0);
	c.s8(g_itemNames + 0x81C, 0);
	c.s8(g_itemNames + 0x821, 0);
	c.s8(g_itemNames + 0x822, 0);
	c.s8(g_itemNames + 0x823, 0);
	c.s8(g_itemNames + 0x824, 0);
	c.s8(g_itemNames + 0x825, 0);
	c.s8(g_itemNames + 0x826, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x135A)).p(c.ds(0xCC53)).w(0x14)); // SYS_StrStore "oranger Schlüssel"
	c.s8(g_itemNames + 0x840, 1);
	c.s8(g_itemNames + 0x841, 1);
	c.s8(g_itemNames + 0x846, 0);
	c.s8(g_itemNames + 0x842, 2);
	c.s8(g_itemNames + 0x847, 2);
	c.s8(g_itemNames + 0x843, 0);
	c.s8(g_itemNames + 0x848, 0);
	c.s8(g_itemNames + 0x844, 0);
	c.s8(g_itemNames + 0x849, 0);
	c.s8(g_itemNames + 0x845, 0);
	c.s8(g_itemNames + 0x84A, 0);
	c.s8(g_itemNames + 0x84B, 0);
	c.s8(g_itemNames + 0x84C, 0);
	c.s8(g_itemNames + 0x84D, 0);
	c.s8(g_itemNames + 0x84E, 0);
	c.s8(g_itemNames + 0x84F, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x136C)).p(c.ds(0xCC7C)).w(0x14)); // SYS_StrStore "brauner Schlüssel"
	c.s8(g_itemNames + 0x869, 1);
	c.s8(g_itemNames + 0x86A, 1);
	c.s8(g_itemNames + 0x86F, 0);
	c.s8(g_itemNames + 0x86B, 2);
	c.s8(g_itemNames + 0x870, 2);
	c.s8(g_itemNames + 0x86C, 0);
	c.s8(g_itemNames + 0x871, 0);
	c.s8(g_itemNames + 0x86D, 0);
	c.s8(g_itemNames + 0x872, 0);
	c.s8(g_itemNames + 0x86E, 0);
	c.s8(g_itemNames + 0x873, 0);
	c.s8(g_itemNames + 0x874, 0);
	c.s8(g_itemNames + 0x875, 0);
	c.s8(g_itemNames + 0x876, 0);
	c.s8(g_itemNames + 0x877, 0);
	c.s8(g_itemNames + 0x878, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x137E)).p(c.ds(0xCCA5)).w(0x14)); // SYS_StrStore "blauer Schlüssel"
	c.s8(g_itemNames + 0x892, 1);
	c.s8(g_itemNames + 0x893, 1);
	c.s8(g_itemNames + 0x898, 0);
	c.s8(g_itemNames + 0x894, 2);
	c.s8(g_itemNames + 0x899, 2);
	c.s8(g_itemNames + 0x895, 0);
	c.s8(g_itemNames + 0x89A, 0);
	c.s8(g_itemNames + 0x896, 0);
	c.s8(g_itemNames + 0x89B, 0);
	c.s8(g_itemNames + 0x897, 0);
	c.s8(g_itemNames + 0x89C, 0);
	c.s8(g_itemNames + 0x89D, 0);
	c.s8(g_itemNames + 0x89E, 0);
	c.s8(g_itemNames + 0x89F, 0);
	c.s8(g_itemNames + 0x8A0, 0);
	c.s8(g_itemNames + 0x8A1, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x138F)).p(c.ds(0xCCCE)).w(0x14)); // SYS_StrStore "grauer Schlüssel"
	c.s8(g_itemNames + 0x8BB, 1);
	c.s8(g_itemNames + 0x8BC, 1);
	c.s8(g_itemNames + 0x8C1, 0);
	c.s8(g_itemNames + 0x8BD, 2);
	c.s8(g_itemNames + 0x8C2, 2);
	c.s8(g_itemNames + 0x8BE, 0);
	c.s8(g_itemNames + 0x8C3, 0);
	c.s8(g_itemNames + 0x8BF, 0);
	c.s8(g_itemNames + 0x8C4, 0);
	c.s8(g_itemNames + 0x8C0, 0);
	c.s8(g_itemNames + 0x8C5, 0);
	c.s8(g_itemNames + 0x8C6, 0);
	c.s8(g_itemNames + 0x8C7, 0);
	c.s8(g_itemNames + 0x8C8, 0);
	c.s8(g_itemNames + 0x8C9, 0);
	c.s8(g_itemNames + 0x8CA, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x13A0)).p(c.ds(0xCCF7)).w(0x14)); // SYS_StrStore "Quel-Than"
	c.s8(g_itemNames + 0x8E4, 1);
	c.s8(g_itemNames + 0x8E5, 1);
	c.s8(g_itemNames + 0x8EA, 0);
	c.s8(g_itemNames + 0x8E6, 0);
	c.s8(g_itemNames + 0x8EB, 0);
	c.s8(g_itemNames + 0x8E7, 0);
	c.s8(g_itemNames + 0x8EC, 0);
	c.s8(g_itemNames + 0x8E8, 0);
	c.s8(g_itemNames + 0x8ED, 0);
	c.s8(g_itemNames + 0x8E9, 0);
	c.s8(g_itemNames + 0x8EE, 0);
	c.s8(g_itemNames + 0x8EF, 0);
	c.s8(g_itemNames + 0x8F0, 0);
	c.s8(g_itemNames + 0x8F1, 0);
	c.s8(g_itemNames + 0x8F2, 0);
	c.s8(g_itemNames + 0x8F3, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x13AA)).p(c.ds(0xCD20)).w(0x14)); // SYS_StrStore "Urlaubsschein"
	c.s8(g_itemNames + 0x90D, 1);
	c.s8(g_itemNames + 0x90E, 1);
	c.s8(g_itemNames + 0x913, 0);
	c.s8(g_itemNames + 0x90F, 0);
	c.s8(g_itemNames + 0x914, 0);
	c.s8(g_itemNames + 0x910, 0);
	c.s8(g_itemNames + 0x915, 0);
	c.s8(g_itemNames + 0x911, 0);
	c.s8(g_itemNames + 0x916, 0);
	c.s8(g_itemNames + 0x912, 0);
	c.s8(g_itemNames + 0x917, 0);
	c.s8(g_itemNames + 0x918, 0);
	c.s8(g_itemNames + 0x919, 0);
	c.s8(g_itemNames + 0x91A, 0);
	c.s8(g_itemNames + 0x91B, 0);
	c.s8(g_itemNames + 0x91C, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x13B8)).p(c.ds(0xCD49)).w(0x14)); // SYS_StrStore "Kügelchen"
	c.s8(g_itemNames + 0x936, 1);
	c.s8(g_itemNames + 0x937, 1);
	c.s8(g_itemNames + 0x93C, 0);
	c.s8(g_itemNames + 0x938, 0);
	c.s8(g_itemNames + 0x93D, 0);
	c.s8(g_itemNames + 0x939, 0);
	c.s8(g_itemNames + 0x93E, 0);
	c.s8(g_itemNames + 0x93A, 0);
	c.s8(g_itemNames + 0x93F, 0);
	c.s8(g_itemNames + 0x93B, 0);
	c.s8(g_itemNames + 0x940, 0);
	c.s8(g_itemNames + 0x941, 0);
	c.s8(g_itemNames + 0x942, 0);
	c.s8(g_itemNames + 0x943, 0);
	c.s8(g_itemNames + 0x944, 0);
	c.s8(g_itemNames + 0x945, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x13C2)).p(c.ds(0xCD72)).w(0x14)); // SYS_StrStore "Wurzel"
	c.s8(g_itemNames + 0x95F, 1);
	c.s8(g_itemNames + 0x960, 1);
	c.s8(g_itemNames + 0x965, 0);
	c.s8(g_itemNames + 0x961, 0);
	c.s8(g_itemNames + 0x966, 0);
	c.s8(g_itemNames + 0x962, 0);
	c.s8(g_itemNames + 0x967, 0);
	c.s8(g_itemNames + 0x963, 0);
	c.s8(g_itemNames + 0x968, 0);
	c.s8(g_itemNames + 0x964, 0);
	c.s8(g_itemNames + 0x969, 0);
	c.s8(g_itemNames + 0x96A, 0);
	c.s8(g_itemNames + 0x96B, 0);
	c.s8(g_itemNames + 0x96C, 0);
	c.s8(g_itemNames + 0x96D, 0);
	c.s8(g_itemNames + 0x96E, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x13C9)).p(c.ds(0xCD9B)).w(0x14)); // SYS_StrStore "Blüte"
	c.s8(g_itemNames + 0x988, 1);
	c.s8(g_itemNames + 0x989, 1);
	c.s8(g_itemNames + 0x98E, 0);
	c.s8(g_itemNames + 0x98A, 0);
	c.s8(g_itemNames + 0x98F, 0);
	c.s8(g_itemNames + 0x98B, 0);
	c.s8(g_itemNames + 0x990, 0);
	c.s8(g_itemNames + 0x98C, 0);
	c.s8(g_itemNames + 0x991, 0);
	c.s8(g_itemNames + 0x98D, 0);
	c.s8(g_itemNames + 0x992, 0);
	c.s8(g_itemNames + 0x993, 0);
	c.s8(g_itemNames + 0x994, 0);
	c.s8(g_itemNames + 0x995, 0);
	c.s8(g_itemNames + 0x996, 0);
	c.s8(g_itemNames + 0x997, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x13CF)).p(c.ds(0xCDC4)).w(0x14)); // SYS_StrStore "Stock"
	c.s8(g_itemNames + 0x9B1, 1);
	c.s8(g_itemNames + 0x9B2, 1);
	c.s8(g_itemNames + 0x9B7, 0);
	c.s8(g_itemNames + 0x9B3, 0);
	c.s8(g_itemNames + 0x9B8, 0);
	c.s8(g_itemNames + 0x9B4, 0);
	c.s8(g_itemNames + 0x9B9, 0);
	c.s8(g_itemNames + 0x9B5, 0);
	c.s8(g_itemNames + 0x9BA, 0);
	c.s8(g_itemNames + 0x9B6, 0);
	c.s8(g_itemNames + 0x9BB, 0);
	c.s8(g_itemNames + 0x9BC, 0);
	c.s8(g_itemNames + 0x9BD, 0);
	c.s8(g_itemNames + 0x9BE, 0);
	c.s8(g_itemNames + 0x9BF, 0);
	c.s8(g_itemNames + 0x9C0, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x13D5)).p(c.ds(0xCDED)).w(0x14)); // SYS_StrStore "Edelstein"
	c.s8(g_itemNames + 0x9DA, 1);
	c.s8(g_itemNames + 0x9DB, 1);
	c.s8(g_itemNames + 0x9E0, 0);
	c.s8(g_itemNames + 0x9DC, 14);
	c.s8(g_itemNames + 0x9E1, 1);
	c.s8(g_itemNames + 0x9DD, 0);
	c.s8(g_itemNames + 0x9E2, 0);
	c.s8(g_itemNames + 0x9DE, 0);
	c.s8(g_itemNames + 0x9E3, 0);
	c.s8(g_itemNames + 0x9DF, 0);
	c.s8(g_itemNames + 0x9E4, 0);
	c.s8(g_itemNames + 0x9E5, 0);
	c.s8(g_itemNames + 0x9E6, 0);
	c.s8(g_itemNames + 0x9E7, 0);
	c.s8(g_itemNames + 0x9E8, 0);
	c.s8(g_itemNames + 0x9E9, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x13D5)).p(c.ds(0xCE16)).w(0x14)); // SYS_StrStore "Edelstein"
	c.s8(g_itemNames + 0xA03, 1);
	c.s8(g_itemNames + 0xA04, 1);
	c.s8(g_itemNames + 0xA09, 0);
	c.s8(g_itemNames + 0xA05, 14);
	c.s8(g_itemNames + 0xA0A, 1);
	c.s8(g_itemNames + 0xA06, 0);
	c.s8(g_itemNames + 0xA0B, 0);
	c.s8(g_itemNames + 0xA07, 0);
	c.s8(g_itemNames + 0xA0C, 0);
	c.s8(g_itemNames + 0xA08, 0);
	c.s8(g_itemNames + 0xA0D, 0);
	c.s8(g_itemNames + 0xA0E, 0);
	c.s8(g_itemNames + 0xA0F, 0);
	c.s8(g_itemNames + 0xA10, 0);
	c.s8(g_itemNames + 0xA11, 0);
	c.s8(g_itemNames + 0xA12, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x13DF)).p(c.ds(0xCE3F)).w(0x14)); // SYS_StrStore "grauweißer Pilz"
	c.s8(g_itemNames + 0xA2C, 1);
	c.s8(g_itemNames + 0xA2D, 1);
	c.s8(g_itemNames + 0xA32, 0);
	c.s8(g_itemNames + 0xA2E, 0);
	c.s8(g_itemNames + 0xA33, 0);
	c.s8(g_itemNames + 0xA2F, 0);
	c.s8(g_itemNames + 0xA34, 0);
	c.s8(g_itemNames + 0xA30, 0);
	c.s8(g_itemNames + 0xA35, 0);
	c.s8(g_itemNames + 0xA31, 0);
	c.s8(g_itemNames + 0xA36, 0);
	c.s8(g_itemNames + 0xA37, 0);
	c.s8(g_itemNames + 0xA38, 0);
	c.s8(g_itemNames + 0xA39, 0);
	c.s8(g_itemNames + 0xA3A, 0);
	c.s8(g_itemNames + 0xA3B, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x13EF)).p(c.ds(0xCE68)).w(0x14)); // SYS_StrStore "Pokal"
	c.s8(g_itemNames + 0xA55, 1);
	c.s8(g_itemNames + 0xA56, 1);
	c.s8(g_itemNames + 0xA5B, 0);
	c.s8(g_itemNames + 0xA57, 0);
	c.s8(g_itemNames + 0xA5C, 0);
	c.s8(g_itemNames + 0xA58, 0);
	c.s8(g_itemNames + 0xA5D, 0);
	c.s8(g_itemNames + 0xA59, 0);
	c.s8(g_itemNames + 0xA5E, 0);
	c.s8(g_itemNames + 0xA5A, 0);
	c.s8(g_itemNames + 0xA5F, 0);
	c.s8(g_itemNames + 0xA60, 0);
	c.s8(g_itemNames + 0xA61, 0);
	c.s8(g_itemNames + 0xA62, 0);
	c.s8(g_itemNames + 0xA63, 0);
	c.s8(g_itemNames + 0xA64, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x13F5)).p(c.ds(0xCE91)).w(0x14)); // SYS_StrStore "Spiegel"
	c.s8(g_itemNames + 0xA7E, 1);
	c.s8(g_itemNames + 0xA7F, 1);
	c.s8(g_itemNames + 0xA84, 0);
	c.s8(g_itemNames + 0xA80, 0);
	c.s8(g_itemNames + 0xA85, 0);
	c.s8(g_itemNames + 0xA81, 0);
	c.s8(g_itemNames + 0xA86, 0);
	c.s8(g_itemNames + 0xA82, 0);
	c.s8(g_itemNames + 0xA87, 0);
	c.s8(g_itemNames + 0xA83, 0);
	c.s8(g_itemNames + 0xA88, 0);
	c.s8(g_itemNames + 0xA89, 0);
	c.s8(g_itemNames + 0xA8A, 0);
	c.s8(g_itemNames + 0xA8B, 0);
	c.s8(g_itemNames + 0xA8C, 0);
	c.s8(g_itemNames + 0xA8D, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x13FD)).p(c.ds(0xCEBA)).w(0x14)); // SYS_StrStore "Kristall"
	c.s8(g_itemNames + 0xAA7, 1);
	c.s8(g_itemNames + 0xAA8, 1);
	c.s8(g_itemNames + 0xAAD, 0);
	c.s8(g_itemNames + 0xAA9, 0);
	c.s8(g_itemNames + 0xAAE, 0);
	c.s8(g_itemNames + 0xAAA, 0);
	c.s8(g_itemNames + 0xAAF, 0);
	c.s8(g_itemNames + 0xAAB, 0);
	c.s8(g_itemNames + 0xAB0, 0);
	c.s8(g_itemNames + 0xAAC, 0);
	c.s8(g_itemNames + 0xAB1, 0);
	c.s8(g_itemNames + 0xAB2, 0);
	c.s8(g_itemNames + 0xAB3, 0);
	c.s8(g_itemNames + 0xAB4, 0);
	c.s8(g_itemNames + 0xAB5, 0);
	c.s8(g_itemNames + 0xAB6, 0);
}





// arguments of 8 calls in DialogEvents1 (SetHotspotState)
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
						c.callFar(22, 0x0003, Args().w(0x0).w(0xC8).w(0x3EB).w(0xC453).w(0x7).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0xFFFF).w(0x23).w(0x1)); // SeqSetup1
						for (const auto &e : kDialogEvents1Calls1)
							c.callFar(22, 0x941C, Args().w(e[0]).w(e[1]).w(e[2]).w(e[3]).w(e[4])); // SetHotspotState
						c.callFar(22, 0x01DA, Args().w(0x5).w(0x6).w(0x7).w(0x0).w(0x0).w(0x0).w(0x1).w(0x1).w(0x1)); // SetObjectStates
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
											c.callFar(22, 0x0003, Args().w(0x0).w(0x0).w(0x3C9).w(0x585B).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
											c.callFar(22, 0x01DA, Args().w(0x4).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0)); // SetObjectStates
											c.s8(g_leaveRoom, 1);
											c.s8(g_room, room::R16_BARRACKS_YARD);
											c.s8(g_flags + flag::ESCAPED_WITH_HELLAMI, 1);
											c.s8(g_flags + flag::ESCAPED_WITH_HELLAMI_2, 1);
											c.s8(g_flags + flag::ROOM16_ESCAPE_SEQ_PENDING, 1);
										}
									} else {
										c.callFar(22, 0x0003, Args().w(0x0).w(0x0).w(0x3C4).w(0xE6B1).w(0x6).w(0x0).w(0x1).w(0xB5).w(0xC4).w(0x9).w(0xAE).w(0x8C22).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
										c.callFar(22, 0x01DA, Args().w(0x4).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0)); // SetObjectStates
										c.callFar(22, 0x018C, Args().w(0x0).w(0x0).w(0x0).w(0x128).w(0x155).w(0x77).w(0x1)); // SeqHeroExit
									}
								} else {
									c.callFar(22, 0x0003, Args().w(0x0).w(0x0).w(0x3C4).w(0xC5E9).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
									c.callFar(22, 0x01DA, Args().w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0)); // SetObjectStates
									c.callFar(22, 0x0849, Args().w(item::MAIN_KEY)); // InventoryRemove
									c.callFar(22, 0x0508, Args()); // HotspotsEnable
									c.s8(g_flags + flag::CELL102_TIMER_DISABLED, 0);
								}
							} else {
								c.callFar(22, 0x0003, Args().w(0x0).w(0x0).w(0x3C3).w(0xCEA1).w(0x6).w(0x0).w(0x1).w(0x6A).w(0xD7).w(0x9).w(0xAE).w(0x40F1).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
								c.callFar(22, 0x01DA, Args().w(0x4).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0)); // SetObjectStates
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
															c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x037B)).w(0x14).w(0x2).w(0x170).w(0x49).w(0x1B6).w(0x8B).w(0x1).w(0x173).w(0x8B).w(0x11)); // DefineHotspot "Wirtshaus"
															c.s8(g_flags + flag::SUSI_IN_GINBART_STABLE, 1);
														}
													} else {
														c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x037B)).w(0x14).w(0x2).w(0x170).w(0x49).w(0x1B6).w(0x8B).w(0x1).w(0x173).w(0x8B).w(0x11)); // DefineHotspot "Wirtshaus"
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
																						c.callFar(22, 0x02DC, Args().w(c.g8(g_dialogNpcObj)).w(0x6).w(0x0).w(0x1).w(0x1).w(0x0)); // SeqAfterStates
																						c.s8(g_flags + flag::GULDONOR_SERVED_HERO, 1);
																						if (c.g8(g_flags + flag::INN_DRINK_ORDERED_KIND) != 1) {
																							c.callFar(22, 0x0003, Args().w(0x2E).w(0x9E).w(0x578).w(0xBE34).w(0x4).w(0x0).w(0x1).w(0x90).w(0xE8).w(0x2).w(0xB9).w(0x4D58).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
																						} else {
																							c.callFar(22, 0x0003, Args().w(0x2E).w(0x9E).w(0x579).w(0x3E70).w(0x4).w(0x0).w(0x1).w(0x90).w(0xE8).w(0x2).w(0xB9).w(0x4D58).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
																						}
																					} else {
																						if (c.argB(4) == 10) {
																							c.callFar(22, 0x02DC, Args().w(c.g8(g_dialogNpcObj)).w(0x6).w(0x0).w(0x1).w(0x1).w(0x0)); // SeqAfterStates
																							c.s8(g_flags + flag::GULDONOR_SERVED_HERO, 1);
																							if (c.g8(g_flags + flag::INN_DRINK_ORDERED_KIND) != 1) {
																								c.callFar(22, 0x0003, Args().w(0x2E).w(0x9E).w(0x578).w(0xBE34).w(0x4).w(0x0).w(0x1).w(0x90).w(0xE8).w(0x2).w(0xB9).w(0x4D58).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
																							} else {
																								c.callFar(22, 0x0003, Args().w(0x2E).w(0x9E).w(0x579).w(0x3E70).w(0x4).w(0x0).w(0x1).w(0x90).w(0xE8).w(0x2).w(0xB9).w(0x4D58).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
																							}
																						}
																					}
																				} else {
																					c.callFar(22, 0x02DC, Args().w(c.g8(g_dialogNpcObj)).w(0x6).w(0x0).w(0x1).w(0x1).w(0x0)); // SeqAfterStates
																					if (c.g8(g_flags + flag::INN_DRINK_ORDERED_KIND) != 1) {
																						c.callFar(22, 0x0003, Args().w(0x2E).w(0x9E).w(0x57A).w(0x49A6).w(0x4).w(0x0).w(0x1).w(0x90).w(0xE8).w(0x2).w(0xB9).w(0x4D58).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
																					} else {
																						c.callFar(22, 0x0003, Args().w(0x2E).w(0x9E).w(0x57A).w(0x8E58).w(0x4).w(0x0).w(0x1).w(0x90).w(0xE8).w(0x2).w(0xB9).w(0x4D58).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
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
																	c.callFar(22, 0x02DC, Args().w(c.g8(g_dialogNpcObj)).w(0x6).w(0x0).w(0x1).w(0x1).w(0x0)); // SeqAfterStates
																	c.callFar(22, 0x0003, Args().w(0x2E).w(0x9E).w(0x579).w(0xBEA8).w(0x4).w(0x0).w(0x1).w(0x90).w(0xE8).w(0x2).w(0xB9).w(0x4FB8).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
																	c.s8(g_flags + flag::INN_DRINK_ORDERED_KIND, 2);
																}
															} else {
																c.callFar(22, 0x02DC, Args().w(c.g8(g_dialogNpcObj)).w(0x6).w(0x0).w(0x1).w(0x1).w(0x0)); // SeqAfterStates
																c.callFar(22, 0x0003, Args().w(0x2E).w(0x9E).w(0x57A).w(0x427).w(0x4).w(0x0).w(0x1).w(0x90).w(0xE8).w(0x2).w(0xB9).w(0x4E88).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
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
																					c.callFar(22, 0x02DC, Args().w(c.g8(g_dialogNpcObj)).w(0x6).w(0x0).w(0x1).w(0x1).w(0x0)); // SeqAfterStates
																					if (c.g8(g_flags + flag::INN_DRINK_ORDERED_KIND) != 1) {
																						c.callFar(22, 0x0003, Args().w(0x2E).w(0x9E).w(0x578).w(0xBE34).w(0x4).w(0x0).w(0x1).w(0x90).w(0xE8).w(0x2).w(0xB9).w(0x4D58).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
																					} else {
																						c.callFar(22, 0x0003, Args().w(0x2E).w(0x9E).w(0x579).w(0x3E70).w(0x4).w(0x0).w(0x1).w(0x90).w(0xE8).w(0x2).w(0xB9).w(0x4D58).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
																					}
																				} else {
																					if (c.argB(4) != 7) {
																						if (c.argB(4) == 11) {
																							c.callFar(22, 0x02DC, Args().w(c.g8(g_dialogNpcObj)).w(0x6).w(0x0).w(0x1).w(0x1).w(0x0)); // SeqAfterStates
																							c.callFar(22, 0x0003, Args().w(0x2E).w(0x53).w(0x57D).w(0x631C).w(0x4).w(0x0).w(0x1).w(0x109).w(0x80).w(0x2).w(0xBA).w(0x465A).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
																						} else {
																							if (c.argB(4) != 9) {
																								if (c.argB(4) == 12) {
																									c.callFar(22, 0x31DB, Args().w(0x7B).w(0x6E).p(codeStr(c, SEG, 0x0385)).p(codeStr(c, SEG, 0x03A6)).p(codeStr(c, SEG, 0x03CF)).p(codeStr(c, SEG, 0x03E0)).p(codeStr(c, SEG, 0x03E0)).w(0x2).w(0x46).w(0x2D)); // SetTalkTarget "Maomi, was willst Du denn hier ?" "Los verschwinde wieder an Deinen Platz !" "Was sagtest Du ?"
																									c.callFar(22, 0x02DC, Args().w(c.g8(g_dialogNpcObj)).w(0x6).w(0x0).w(0x1).w(0x1).w(0x0)); // SeqAfterStates
																									c.callFar(22, 0x0003, Args().w(0x2E).w(0x53).w(0x57D).w(0x8EF2).w(0x4).w(0x0).w(0x1).w(0x109).w(0x80).w(0x2).w(0xBA).w(0x2727).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
																								} else {
																									if (c.argB(4) != 10) {
																										if (c.argB(4) != 13) {
																											if (c.argB(4) == 14) {
																												c.callFar(22, 0x31DB, Args().w(0xAA).w(0x46).p(codeStr(c, SEG, 0x03E1)).p(codeStr(c, SEG, 0x041D)).p(codeStr(c, SEG, 0x0450)).p(codeStr(c, SEG, 0x0482)).p(codeStr(c, SEG, 0x03E0)).w(0xA).w(0x96).w(0x3F)); // SetTalkTarget "...die altbayrischen Sitten wieder einzuführen, bla, bla..." "...und dann kam dieser Mann und sagte, bla, bla..." "...ich besuchte dann das Oktoberfest, bla, bla..." "...und nun bin ich hier ! Gut, nicht wahr ?"
																												c.callFar(22, 0x02DC, Args().w(c.g8(g_dialogNpcObj)).w(0x6).w(0x0).w(0x1).w(0x1).w(0x0)); // SeqAfterStates
																												c.callFar(22, 0x0003, Args().w(0x2E).w(0x53).w(0x57D).w(0xF028).w(0x2).w(0x0).w(0x1).w(0x109).w(0x80).w(0x2).w(0xBA).w(0x658D).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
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
																											c.callFar(22, 0x02DC, Args().w(c.g8(g_dialogNpcObj)).w(0x6).w(0x0).w(0x1).w(0x1).w(0x0)); // SeqAfterStates
																											c.callFar(22, 0x0003, Args().w(0x2E).w(0x53).w(0x57D).w(0xC554).w(0x4).w(0x0).w(0x1).w(0x109).w(0x80).w(0x2).w(0xBA).w(0x2727).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
																										}
																									} else {
																										c.callFar(22, 0x31DB, Args().w(0x7B).w(0x6E).p(codeStr(c, SEG, 0x0385)).p(codeStr(c, SEG, 0x03A6)).p(codeStr(c, SEG, 0x03CF)).p(codeStr(c, SEG, 0x03E0)).p(codeStr(c, SEG, 0x03E0)).w(0x2).w(0x46).w(0x2D)); // SetTalkTarget "Maomi, was willst Du denn hier ?" "Los verschwinde wieder an Deinen Platz !" "Was sagtest Du ?"
																										c.callFar(22, 0x02DC, Args().w(c.g8(g_dialogNpcObj)).w(0x6).w(0x0).w(0x1).w(0x1).w(0x0)); // SeqAfterStates
																										c.callFar(22, 0x0003, Args().w(0x2E).w(0x53).w(0x57D).w(0x8EF2).w(0x4).w(0x0).w(0x1).w(0x109).w(0x80).w(0x2).w(0xBA).w(0x2727).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
																									}
																								}
																							} else {
																								c.callFar(22, 0x02DC, Args().w(c.g8(g_dialogNpcObj)).w(0x6).w(0x0).w(0x1).w(0x1).w(0x0)); // SeqAfterStates
																								c.callFar(22, 0x0003, Args().w(0x2E).w(0x53).w(0x57D).w(0x631C).w(0x4).w(0x0).w(0x1).w(0x109).w(0x80).w(0x2).w(0xBA).w(0x465A).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
																							}
																						}
																					} else {
																						c.s8(g_flags + flag::GULDONOR_SERVED_HERO, 1);
																						c.callFar(22, 0x02DC, Args().w(c.g8(g_dialogNpcObj)).w(0x6).w(0x0).w(0x1).w(0x1).w(0x0)); // SeqAfterStates
																						if (c.g8(g_flags + flag::INN_DRINK_ORDERED_KIND) != 1) {
																							c.callFar(22, 0x0003, Args().w(0x2E).w(0x9E).w(0x578).w(0xBE34).w(0x4).w(0x0).w(0x1).w(0x90).w(0xE8).w(0x2).w(0xB9).w(0x4D58).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
																						} else {
																							c.callFar(22, 0x0003, Args().w(0x2E).w(0x9E).w(0x579).w(0x3E70).w(0x4).w(0x0).w(0x1).w(0x90).w(0xE8).w(0x2).w(0xB9).w(0x4D58).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
																						}
																					}
																				}
																			} else {
																				c.callFar(22, 0x02DC, Args().w(c.g8(g_dialogNpcObj)).w(0x6).w(0x0).w(0x1).w(0x1).w(0x0)); // SeqAfterStates
																				if (c.g8(g_flags + flag::INN_DRINK_ORDERED_KIND) != 1) {
																					c.callFar(22, 0x0003, Args().w(0x2E).w(0x9E).w(0x57A).w(0x49A6).w(0x4).w(0x0).w(0x1).w(0x90).w(0xE8).w(0x2).w(0xB9).w(0x4D58).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
																				} else {
																					c.callFar(22, 0x0003, Args().w(0x2E).w(0x9E).w(0x57A).w(0x8E58).w(0x4).w(0x0).w(0x1).w(0x90).w(0xE8).w(0x2).w(0xB9).w(0x4D58).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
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
																	c.callFar(22, 0x02DC, Args().w(c.g8(g_dialogNpcObj)).w(0x6).w(0x0).w(0x1).w(0x1).w(0x0)); // SeqAfterStates
																	c.callFar(22, 0x0003, Args().w(0x2E).w(0x9E).w(0x579).w(0xBEA8).w(0x4).w(0x0).w(0x1).w(0x90).w(0xE8).w(0x2).w(0xB9).w(0x4FB8).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
																	c.s8(g_flags + flag::INN_DRINK_ORDERED_KIND, 2);
																}
															} else {
																c.callFar(22, 0x02DC, Args().w(c.g8(g_dialogNpcObj)).w(0x6).w(0x0).w(0x1).w(0x1).w(0x0)); // SeqAfterStates
																c.callFar(22, 0x0003, Args().w(0x2E).w(0x9E).w(0x57A).w(0x427).w(0x4).w(0x0).w(0x1).w(0x90).w(0xE8).w(0x2).w(0xB9).w(0x4E88).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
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
																									c.callFar(22, 0x0003, Args().w(0x6E).w(0x6C).w(0x58A).w(0x3FBD).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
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
																												c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x3).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x04AE)).w(0x1F).w(0x1).w(0x14C).w(0xFC).w(0x178).w(0x15D).w(c.g8(g_flags + flag::GUSMAR_PRESENT)).w(0x11B).w(0x166).w(0x77)); // DefineHotspot "Gusmar"
																												c.callFar(22, 0x0003, Args().w(0x10B).w(0xDD).w(0x59E).w(0x5EF8).w(0x6).w(0x0).w(0x1).w(0x147).w(0xFA).w(0x3).w(0xB7).w(0xC97).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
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
																																c.callFar(22, 0x0003, Args().w(0xF).w(0x2B).w(0x3F3).w(0x1386).w(0x5).w(0x0).w(0x1).w(0x1C).w(0x60).w(0x9).w(0xB2).w(0x1DF1).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
																																c.callFar(22, 0x01DA, Args().w(0x8).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0)); // SetObjectStates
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
									c.callFar(22, 0x0003, Args().w(0x0).w(0x0).w(0x3CF).w(0x7C6E).w(0x0).w(0x2).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
									c.callFar(22, 0x01DA, Args().w(c.g8(g_dialogNpcObj)).w(0x8).w(0x9).w(0x1).w(0x1).w(0x1).w(0x1).w(0x1).w(0x1)); // SetObjectStates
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
											c.callFar(22, 0x0003, Args().w(0x0).w(0x0).w(0x398).w(0x841F).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
											c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x1).w(0x0).w(0x0)); // SetHotspotState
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
													c.callFar(22, 0x0003, Args().w(0xFF).w(0x47).w(0x68E).w(0x8480).w(0x6).w(0x0).w(0x1).w(0x1E4).w(0x5D).w(0x9).w(0xC4).w(0xEE06).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
													c.callFar(22, 0x018C, Args().w(0x0).w(0x0).w(0x0).w(0x213).w(0xDF).w(0x77).w(0x1)); // SeqHeroExit
													c.callFar(22, 0x01DA, Args().w(c.g8(g_dialogNpcObj)).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0)); // SetObjectStates
												}
											} else {
												c.callFar(22, 0x0003, Args().w(0xFF).w(0x47).w(0x5E9).w(0x8ED3).w(0x6).w(0x0).w(0x1).w(0x1E4).w(0x5D).w(0x9).w(0xC4).w(0xC0EE).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
												c.callFar(22, 0x018C, Args().w(0x0).w(0x0).w(0x0).w(0x213).w(0xDF).w(0x77).w(0x1)); // SeqHeroExit
												c.callFar(22, 0x01DA, Args().w(c.g8(g_dialogNpcObj)).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0)); // SetObjectStates
												c.s8(g_flags + flag::PROMISED_REBELS_RIOT_AT_KOMMANDANTUR, 1);
											}
										} else {
											c.callFar(22, 0x0003, Args().w(0xFF).w(0x47).w(0x5E9).w(0x8ED3).w(0x6).w(0x0).w(0x1).w(0x1E4).w(0x5D).w(0x9).w(0xC4).w(0xC0EE).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
											c.callFar(22, 0x018C, Args().w(0x0).w(0x0).w(0x0).w(0x213).w(0xDF).w(0x77).w(0x1)); // SeqHeroExit
											c.callFar(22, 0x01DA, Args().w(c.g8(g_dialogNpcObj)).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0)); // SetObjectStates
											c.s8(g_flags + flag::REBELS_RIOT_REFUSED, 1);
										}
									} else {
										c.callFar(22, 0x00BD, Args().w(0x127).w(0x1B).w(0x13F).w(0x0).w(0x5A1).w(0xB5F).w(0x5A3).w(0x545E).w(0x6).w(0x0).w(0x1).w(0x12B).w(0x5C).w(0x9).w(0xBD).w(0x65D1).w(0x12).w(0x0).w(0x0).w(0x0)); // SeqSetup2
										c.callFar(22, 0x01DA, Args().w(0x4).w(0x5).w(c.g8(g_dialogNpcObj)).w(0x1).w(0x1).w(0x1).w(0x1).w(0x1).w(0x1)); // SetObjectStates
										c.s8(g_flags + flag::ROOM2F_REBELS_GONE_THIS_VISIT, 1);
										c.s8(g_flags + flag::REBELS_AT_TAVERN_TABLE, 0);
									}
								} else {
									c.callFar(22, 0x0003, Args().w(0xFF).w(0x47).w(0x5E9).w(0x8ED3).w(0x6).w(0x0).w(0x1).w(0x1E4).w(0x5D).w(0x9).w(0xC4).w(0xC0EE).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
									c.callFar(22, 0x018C, Args().w(0x0).w(0x0).w(0x0).w(0x213).w(0xDF).w(0x77).w(0x1)); // SeqHeroExit
									c.callFar(22, 0x01DA, Args().w(c.g8(g_dialogNpcObj)).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0)); // SetObjectStates
									c.s8(g_flags + flag::TALKED_TO_REBELS_DLG10, 1);
								}
							} else {
								if (c.argB(6) == dlg::HUSBARUL_ARRIVAL) {
									if (c.argB(4) != 1) {
										if (c.argB(4) == 2) {
											c.callFar(22, 0x0003, Args().w(0x0).w(0x0).w(0x3A4).w(0x91DB).w(0x6).w(0x0).w(0x1).w(0xB).w(0xF3).w(0x0).w(0xA6).w(0x7989).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
											c.callFar(22, 0x01DA, Args().w(0x4).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0).w(0x1).w(0x1).w(0x0)); // SetObjectStates
										}
									} else {
										c.callFar(22, 0x0003, Args().w(0x0).w(0x0).w(0x3A5).w(0xC61E).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
										c.callFar(22, 0x01DA, Args().w(0x4).w(0x5).w(0x0).w(0x1).w(0x1).w(0x0).w(0x1).w(0x1).w(0x0)); // SetObjectStates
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
																			c.callFar(22, 0x0003, Args().w(0xFF).w(0x47).w(0x68E).w(0x8480).w(0x6).w(0x0).w(0x1).w(0x1E4).w(0x5D).w(0x9).w(0xC4).w(0xEE06).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
																			c.callFar(22, 0x018C, Args().w(0x0).w(0x0).w(0x0).w(0x213).w(0xDF).w(0x77).w(0x1)); // SeqHeroExit
																			c.callFar(22, 0x01DA, Args().w(c.g8(g_dialogNpcObj)).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0)); // SetObjectStates
																		}
																	} else {
																		c.s8(g_flags + flag::KNOWS_NAME_DOLMONAR, 1);
																		c.s8(g_flags + flag::REBELS_MENTIONED_DOLMONAR, 1);
																		c.callFar(22, 0x0003, Args().w(0xFF).w(0x47).w(0x68E).w(0x8480).w(0x6).w(0x0).w(0x1).w(0x1E4).w(0x5D).w(0x9).w(0xC4).w(0xEE06).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
																		c.callFar(22, 0x018C, Args().w(0x0).w(0x0).w(0x0).w(0x213).w(0xDF).w(0x77).w(0x1)); // SeqHeroExit
																		c.callFar(22, 0x01DA, Args().w(c.g8(g_dialogNpcObj)).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0)); // SetObjectStates
																	}
																} else {
																	c.callFar(22, 0x0003, Args().w(0xFF).w(0x47).w(0x68E).w(0x8480).w(0x6).w(0x0).w(0x1).w(0x1E4).w(0x5D).w(0x9).w(0xC4).w(0xEE06).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
																	c.callFar(22, 0x018C, Args().w(0x0).w(0x0).w(0x0).w(0x213).w(0xDF).w(0x77).w(0x1)); // SeqHeroExit
																	c.callFar(22, 0x01DA, Args().w(c.g8(g_dialogNpcObj)).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0)); // SetObjectStates
																}
															} else {
																c.s8(g_flags + flag::REBELS_THINK_ERIC_IS_SPY, 1);
																c.s8(g_flags + flag::REBELS_ANNOYED, 0);
																c.s8(g_flags + flag::REBELS_CHATTED_POLITELY, 0);
																c.callFar(22, 0x0003, Args().w(0xFF).w(0x47).w(0x5E9).w(0x8ED3).w(0x6).w(0x0).w(0x1).w(0x1E4).w(0x5D).w(0x9).w(0xC4).w(0xC0EE).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
																c.callFar(22, 0x018C, Args().w(0x0).w(0x0).w(0x0).w(0x213).w(0xDF).w(0x77).w(0x1)); // SeqHeroExit
																c.callFar(22, 0x01DA, Args().w(c.g8(g_dialogNpcObj)).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0)); // SetObjectStates
															}
														} else {
															c.s8(g_flags + flag::REBELS_CHATTED_POLITELY, 1);
															c.callFar(22, 0x0003, Args().w(0xFF).w(0x47).w(0x5E9).w(0x8ED3).w(0x6).w(0x0).w(0x1).w(0x1E4).w(0x5D).w(0x9).w(0xC4).w(0xC0EE).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
															c.callFar(22, 0x018C, Args().w(0x0).w(0x0).w(0x0).w(0x213).w(0xDF).w(0x77).w(0x1)); // SeqHeroExit
															c.callFar(22, 0x01DA, Args().w(c.g8(g_dialogNpcObj)).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0)); // SetObjectStates
														}
													} else {
														c.s8(g_flags + flag::REBELS_ANNOYED, 1);
														c.s8(g_flags + flag::REBELS_CHATTED_POLITELY, 0);
														c.callFar(22, 0x0003, Args().w(0xFF).w(0x47).w(0x5E9).w(0x8ED3).w(0x6).w(0x0).w(0x1).w(0x1E4).w(0x5D).w(0x9).w(0xC4).w(0xC0EE).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
														c.callFar(22, 0x018C, Args().w(0x0).w(0x0).w(0x0).w(0x213).w(0xDF).w(0x77).w(0x1)); // SeqHeroExit
														c.callFar(22, 0x01DA, Args().w(c.g8(g_dialogNpcObj)).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0)); // SetObjectStates
													}
												} else {
													c.callFar(22, 0x00BD, Args().w(0x127).w(0x1B).w(0x13F).w(0x0).w(0x5A1).w(0xB5F).w(0x5A3).w(0x545E).w(0x6).w(0x0).w(0x1).w(0x12B).w(0x5C).w(0x9).w(0xBD).w(0x65D1).w(0x12).w(0x0).w(0x0).w(0x0)); // SeqSetup2
													c.callFar(22, 0x01DA, Args().w(0x4).w(0x5).w(c.g8(g_dialogNpcObj)).w(0x1).w(0x1).w(0x1).w(0x1).w(0x1).w(0x1)); // SetObjectStates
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
											c.callFar(22, 0x0003, Args().w(0xFF).w(0x47).w(0x5E9).w(0x8ED3).w(0x6).w(0x0).w(0x1).w(0x1E4).w(0x5D).w(0x9).w(0xC4).w(0xC0EE).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
											c.callFar(22, 0x018C, Args().w(0x0).w(0x0).w(0x0).w(0x213).w(0xDF).w(0x77).w(0x1)); // SeqHeroExit
											c.callFar(22, 0x01DA, Args().w(c.g8(g_dialogNpcObj)).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0)); // SetObjectStates
										}
									} else {
										if (c.argB(6) == dlg::HUSBARUL_VISIT) {
											if (c.argB(4) != 1) {
												if (c.argB(4) != 2) {
													if (c.argB(4) != 3) {
														if (c.argB(4) != 4) {
															if (c.argB(4) == 5) {
																c.callFar(22, 0x0003, Args().w(0x0).w(0x0).w(0x5EA).w(0x155D).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
																c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0xF).w(0x1).w(0x0)); // SetHotspotState
																c.callFar(22, 0x02DC, Args().w(0x4).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0)); // SeqAfterStates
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
																	c.callFar(22, 0x0003, Args().w(0x120).w(0xAA).w(0x5E9).w(0x6F75).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
																	c.callFar(22, 0x02DC, Args().w(0x4).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0)); // SeqAfterStates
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
													c.callFar(22, 0x0003, Args().w(0x0).w(0x0).w(0x578).w(0x3CF4).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
													c.callFar(22, 0x018C, Args().w(0x52).w(0x131).w(0x77).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqHeroExit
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
														c.callFar(22, 0x0003, Args().w(0xFF).w(0x47).w(0x68E).w(0x8480).w(0x6).w(0x0).w(0x1).w(0x1E4).w(0x5D).w(0x9).w(0xC4).w(0xEE06).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
														c.callFar(22, 0x018C, Args().w(0x0).w(0x0).w(0x0).w(0x213).w(0xDF).w(0x77).w(0x1)); // SeqHeroExit
														c.callFar(22, 0x01DA, Args().w(c.g8(g_dialogNpcObj)).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0)); // SetObjectStates
													}
												} else {
													c.callFar(22, 0x00BD, Args().w(0x127).w(0x1B).w(0x13F).w(0x0).w(0x5A1).w(0xB5F).w(0x5A3).w(0x545E).w(0x6).w(0x0).w(0x1).w(0x12B).w(0x5C).w(0x9).w(0xBD).w(0x65D1).w(0x12).w(0x0).w(0x0).w(0x0)); // SeqSetup2
													c.callFar(22, 0x01DA, Args().w(0x4).w(0x5).w(c.g8(g_dialogNpcObj)).w(0x1).w(0x1).w(0x1).w(0x1).w(0x1).w(0x1)); // SetObjectStates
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
																				c.callFar(22, 0x0003, Args().w(0x156).w(0xBE).w(0x57F).w(0xE609).w(0x6).w(0x0).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
																				c.s8(g_leaveRoom, 1);
																				c.s8(g_room, room::R16_BARRACKS_YARD);
																				c.s8(g_flags + flag::ROOM1A_GUARD_NOT_YET_PASSED, 0);
																			}
																		} else {
																			c.callFar(22, 0x0003, Args().w(0x156).w(0xBE).w(0x57F).w(0x958F).w(0x6).w(0x0).w(0x1).w(0x18F).w(0xCF).w(0x9).w(0xAC).w(0xA80D).w(0x0).w(0xFFFF).w(0x12).w(0x1)); // SeqSetup1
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
																				c.callFar(22, 0x0003, Args().w(0x0).w(0x0).w(0x578).w(0x3CF4).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
																				c.callFar(22, 0x01DA, Args().w(0x9).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0)); // SetObjectStates
																				c.callFar(22, 0x018C, Args().w(0x15C).w(0x138).w(0x77).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqHeroExit
																				c.s8(g_hero + 2, 3);
																				c.callFar(24, 0x3D65, Args().p(c.ds((uint16_t)((uint16_t)(c.g8(g_dialogNpcObj) * 0x377) + 0x3633))).w(0x3)); // SpriteSetFree
																				c.callFar(24, 0x401D, Args().p(c.ds((uint16_t)((uint16_t)(c.g8(g_dialogNpcObj) * 0x377) + 0x3633))).w(0x138).w(0x8AE3).w(0x0)); // SpriteSetLoad
																				c.callFar(24, 0x3CBB, Args().p(c.ds((uint16_t)((uint16_t)(c.g8(g_dialogNpcObj) * 0x377) + 0x3633))).w(0x15C).w(0x138).w(0x1).w(0x451F).w(0x77).w(0x4).w(0x4).w(0x0).w(0x0)); // ObjectInit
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
																	c.callFar(22, 0x0003, Args().w(0xC3).w(0x6F).w(0x6C5).w(0x979F).w(0x7).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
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
				c.callFar(22, 0x0003, Args().w(0x0).w(0x0).w(0x399).w(0x87A5).w(0x0).w(0x2).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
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
											c.callFar(22, 0x0003, Args().w(0x141).w(0x6D).w(0x427).w(0x4869).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
										}
									} else {
										c.callFar(22, 0x0003, Args().w(0x141).w(0x6D).w(0x3FA).w(0xDFB3).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
										c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x4).w(0x0).w(0x0)); // SetHotspotState
									}
								} else {
									c.callFar(22, 0x0003, Args().w(0x141).w(0x6D).w(0x3F7).w(0x3A7E).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
									c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x4).w(0x0).w(0x0)); // SetHotspotState
								}
							} else {
								c.s8(g_flags + flag::DRAGON_NAMED_SUSI, 1);
							}
						} else {
							c.callFar(22, 0x0003, Args().w(0x141).w(0x6D).w(0x3FA).w(0x92E3).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
							c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x4).w(0x0).w(0x0)); // SetHotspotState
						}
					} else {
						c.callFar(22, 0x0003, Args().w(0x141).w(0x6D).w(0x3F8).w(0xF094).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
						c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x4).w(0x0).w(0x0)); // SetHotspotState
					}
				} else {
					c.callFar(22, 0x0003, Args().w(0x141).w(0x6D).w(0x3F5).w(0x8A74).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
					c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x4).w(0x0).w(0x0)); // SetHotspotState
					c.callFar(22, 0x941C, Args().w(0x2).w(0x2).w(0xA).w(0x0).w(0x0)); // SetHotspotState
				}
			} else {
				c.callFar(22, 0x0003, Args().w(0x141).w(0x6D).w(0x3F3).w(0x4F0C).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
				c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x4).w(0x0).w(0x0)); // SetHotspotState
				c.callFar(22, 0x941C, Args().w(0x2).w(0x2).w(0xA).w(0x0).w(0x0)); // SetHotspotState
			}
		} else {
			if (c.argB(6) == dlg::SUSI_FEEDING) {
				if (c.argB(4) == 3) {
					c.callFar(22, 0x0003, Args().w(0x7A).w(0x6A).w(0x582).w(0x7E11).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
				} else {
					if (c.argB(4) != 4) {
						if (c.argB(4) != 6) {
							if (c.argB(4) != 9) {
								if (c.argB(4) != 20) {
									if (c.argB(4) != 13) {
										if (c.argB(4) != 18) {
											if (c.argB(4) != 14) {
												if (c.argB(4) == 12) {
													c.callFar(22, 0x0003, Args().w(0x141).w(0x6D).w(0x3FA).w(0x92E3).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
													c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x4).w(0x0).w(0x0)); // SetHotspotState
												} else {
													if (c.argB(4) != 17) {
														if (c.argB(4) == 10) {
															c.callFar(22, 0x0003, Args().w(0x141).w(0x6D).w(0x3FA).w(0xDFB3).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
															c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x4).w(0x0).w(0x0)); // SetHotspotState
														} else {
															if (c.argB(4) != 16) {
																if (c.argB(4) == 19) {
																	if (c.g8(g_flags + flag::ROOM28_THROWN_NUT_LYING)) {
																		c.callFar(22, 0x00BD, Args().w(0x141).w(0x8F).w(0x141).w(0x6D).w(0x40C).w(0x6FA7).w(0x425).w(0xCED0).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0xFFFF).w(0x15).w(0x0)); // SeqSetup2
																	} else {
																		c.callFar(22, 0x00BD, Args().w(0x141).w(0x8F).w(0x141).w(0x6D).w(0x41E).w(0xFF5A).w(0x425).w(0xCED0).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0xFFFF).w(0x15).w(0x0)); // SeqSetup2
																	}
																	c.s8(g_flags + flag::HAS_NUTS_FROM_LAKE, 0);
																	c.s8(g_flags + flag::DRAGON_THORN_REMOVED_AWAITING_FOOD, 0);
																	c.s8(g_flags + flag::SUSI_FED_ROOM28, 1);
																	c.s8(g_leaveRoom, 1);
																	c.s8(g_chapter, 10);
																	c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x39F7)).w(0x14).w(0x1).w(0x1D0).w(0xF7).w(0x27E).w(0x127).w(0x0).w(0x166).w(0x154).w(0x11)); // DefineHotspot "Flugdrache"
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
																c.callFar(22, 0x0003, Args().w(0x141).w(0x6D).w(0x3FA).w(0xDFB3).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
																c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x4).w(0x0).w(0x0)); // SetHotspotState
															}
														}
													} else {
														c.callFar(22, 0x0003, Args().w(0x141).w(0x6D).w(0x3FA).w(0x92E3).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
														c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x4).w(0x0).w(0x0)); // SetHotspotState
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
								c.callFar(22, 0x0003, Args().w(0x141).w(0x8F).w(0x55D).w(0x4A80).w(0x5).w(0x0).w(0x1).w(0x1ED).w(0x118).w(0x9).w(0xB4).w(0x899A).w(0x1A).w(0x0).w(0x0).w(0x1)); // SeqSetup1
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x39EF)).w(0x1A).w(0x1).w(0x1ED).w(0x117).w(0x1F7).w(0x121).w(c.g8(g_flags + flag::ROOM28_MUSHY_NUT_PRESENT)).w(0x166).w(0x154).w(0x11)); // DefineHotspot "Golanuß"
							}
						} else {
							c.callFar(22, 0x0003, Args().w(0x71).w(0x77).w(0x582).w(0xD676).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
							c.s8(g_leaveRoom, 1);
							c.s8(g_chapter, 11);
							c.s8(g_room, room::R29_JUNGLE_PLATEAU);
							c.s8(g_flags + flag::SUSI_JOINED_HERO, 1);
						}
					} else {
						c.callFar(22, 0x0003, Args().w(0x7A).w(0x6A).w(0x582).w(0x7E11).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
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
												c.callFar(22, 0x0003, Args().w(0x0).w(0x0).w(0x6BD).w(0x4FDA).w(0xA).w(0x0).w(0x1).w(0x115).w(0x113).w(0x9).w(0xCB).w(0x6621).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
												c.callFar(22, 0x032E, Args().w(0x41).w(0x128).w(0x9).w(0xCB).w(0x6C4A).w(0x0)); // PlaceObject
												c.callFar(22, 0x032E, Args().w(0x1E3).w(0x127).w(0x9).w(0xCB).w(0x75A2).w(0x0)); // PlaceObject
												c.s8(g_flags + flag::KNOWS_QUELTHAN_QUEST, 0);
												c.callFar(5, 0x20CE, Args().w(0x858).w(0xEA90)); // LoadMask
												c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x3A02)).w(0x1C).w(0x1).w(0x44).w(0x12B).w(0x72).w(0x152).w(0x1).w(0x74).w(0x158).w(0x66)); // DefineHotspot "Steinquader"
												c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x3A02)).w(0x1D).w(0x1).w(0x1E4).w(0x127).w(0x214).w(0x152).w(0x1).w(0x1D0).w(0x14F).w(0x11)); // DefineHotspot "Steinquader"
												c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x3A02)).w(0x1E).w(0x1).w(0x125).w(0x120).w(0x13B).w(0x136).w(0x1).w(0x12D).w(0x137).w(0x77)); // DefineHotspot "Steinquader"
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
											c.callFar(22, 0x0003, Args().w(0x8B).w(0xB6).w(0x6BA).w(0x5F8A).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
											c.callFar(22, 0x02DC, Args().w(0x4).w(0x5).w(c.g8(g_dialogNpcObj)).w(0x1).w(0x1).w(0x1)); // SeqAfterStates
											c.s8(g_flags + flag::QUELTHAN_IN_TEMPLE_HOLE, 1);
											c.s8(g_flags + flag::ROOM20_STONE_BLOCKS_RAISED, 1);
											c.s8(g_flags + flag::ROOM20_QUELTHAN_SEQ_DONE, 1);
											c.s8(g_flags + flag::ROOM20_MIRROR_HOLLOWS_ACTIVE, 1);
										}
									} else {
										c.callFar(22, 0x0003, Args().w(0x8B).w(0xB6).w(0x6B7).w(0x2728).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
										c.callFar(22, 0x02DC, Args().w(0x4).w(0x5).w(c.g8(g_dialogNpcObj)).w(0x1).w(0x1).w(0x1)); // SeqAfterStates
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
														c.callFar(22, 0x0003, Args().w(0x4C).w(0xA9).w(0x6CD).w(0xC887).w(0x7).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0xFFFF).w(0x42).w(0x1)); // SeqSetup1
														c.s8(g_dlgNpcNode, 11);
														c.s8(g_flags + flag::HAS_MAGIC_MIRRORS, 0);
													}
												}
											} else {
												c.callFar(22, 0x00BD, Args().w(0x52).w(0xA7).w(0x10B).w(0xA6).w(0x6C5).w(0xD1B9).w(0x6C9).w(0x352).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup2
												c.callFar(22, 0x02DC, Args().w(0x4).w(0x5).w(c.g8(g_dialogNpcObj)).w(0x1).w(0x1).w(0x1)); // SeqAfterStates
											}
										} else {
											c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x1F))); // DialogAskForItem
											c.s16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W, (uint16_t)(c.g16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W) + 10));
											if (c.g8(g_dlgChosenItem) != item::MIRRORS) {
												c.s8(g_dlgNpcNode, 9);
											} else {
												c.callFar(22, 0x0003, Args().w(0x4C).w(0xA9).w(0x6CD).w(0xC887).w(0x7).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0xFFFF).w(0x42).w(0x1)); // SeqSetup1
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
														c.callFar(22, 0x0003, Args().w(0x23).w(0xC8).w(0x6D3).w(0xDE5B).w(0x6).w(0x0).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
														c.callFar(22, 0x02DC, Args().w(0x5).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0)); // SeqAfterStates
													}
												} else {
													c.callFar(22, 0x0003, Args().w(0x23).w(0xC8).w(0x6D2).w(0x30C1).w(0x6).w(0x0).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
													c.callFar(22, 0x02DC, Args().w(0x5).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0)); // SeqAfterStates
												}
											} else {
												c.callFar(22, 0x0003, Args().w(0x23).w(0xC8).w(0x6CE).w(0xA603).w(0x6).w(0x0).w(0x1).w(0x53).w(0xF8).w(0x9).w(0xCB).w(0x8E11).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
												c.callFar(22, 0x02DC, Args().w(0x4).w(0x5).w(0x0).w(0x1).w(0x1).w(0x0)); // SeqAfterStates
												c.callFar(22, 0x018C, Args().w(0x0).w(0x0).w(0x0).w(0xAB).w(0x165).w(0x55).w(0x0)); // SeqHeroExit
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
																			c.callFar(22, 0x0003, Args().w(0x126).w(0xB9).w(0x3E1).w(0xD27F).w(0x0).w(0x2).w(0x1).w(0x187).w(0x102).w(0x9).w(0xAD).w(0x387B).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
																			c.callFar(22, 0x01DA, Args().w(0x4).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0)); // SetObjectStates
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
																	c.callFar(22, 0x00BD, Args().w(0x186).w(0xBE).w(0x189).w(0x8D).w(0x3E1).w(0xE339).w(0x3E5).w(0x1CD6).w(0x6).w(0x0).w(0x1).w(0x1C9).w(0xE8).w(0x9).w(0xB0).w(0xEC82).w(0x13).w(0xFFFF).w(0x20).w(0x1)); // SeqSetup2
																	c.callFar(22, 0x941C, Args().w(0x1).w(0x3).w(0x43).w(0x0).w(0x0)); // SetHotspotState
																	c.callFar(22, 0x31DB, Args().w(0x1BE).w(0x96).p(codeStr(c, SEG, 0x3A0E)).p(codeStr(c, SEG, 0x3A32)).p(codeStr(c, SEG, 0x3A51)).p(codeStr(c, SEG, 0x3A51)).p(codeStr(c, SEG, 0x3A51)).w(0x69).w(0x8C).w(0x11)); // SetTalkTarget "Pfui Deibel ! So eine Gemeinheit..." "...wo ist die nächste Dusche ?"
																	c.callFar(22, 0x01DA, Args().w(0x4).w(0x7).w(0x0).w(0x1).w(0x1).w(0x0).w(0x1).w(0x1).w(0x0)); // SetObjectStates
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
																		c.callFar(22, 0x00BD, Args().w(0x186).w(0xBE).w(0x189).w(0x8D).w(0x3E1).w(0xE339).w(0x3E5).w(0x1CD6).w(0x6).w(0x0).w(0x1).w(0x1C9).w(0xE8).w(0x9).w(0xB0).w(0xEC82).w(0x13).w(0xFFFF).w(0x21).w(0x1)); // SeqSetup2
																		c.callFar(22, 0x941C, Args().w(0x1).w(0x3).w(0x43).w(0x0).w(0x0)); // SetHotspotState
																		c.callFar(22, 0x31DB, Args().w(0x1BE).w(0x96).p(codeStr(c, SEG, 0x3A0E)).p(codeStr(c, SEG, 0x3A32)).p(codeStr(c, SEG, 0x3A51)).p(codeStr(c, SEG, 0x3A51)).p(codeStr(c, SEG, 0x3A51)).w(0x69).w(0x8C).w(0x11)); // SetTalkTarget "Pfui Deibel ! So eine Gemeinheit..." "...wo ist die nächste Dusche ?"
																		c.callFar(22, 0x01DA, Args().w(0x4).w(0x7).w(0x0).w(0x1).w(0x1).w(0x0).w(0x1).w(0x1).w(0x0)); // SetObjectStates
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
																												c.callFar(22, 0x0003, Args().w(0x186).w(0xBE).w(0x3FD).w(0xDF0E).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0xFFFF).w(0x22).w(0x1)); // SeqSetup1
																												c.callFar(22, 0x02DC, Args().w(0x6).w(0x4).w(0x0).w(0x1).w(0x1).w(0x0)); // SeqAfterStates
																											} else {
																												c.callFar(22, 0x0003, Args().w(0x186).w(0xBE).w(0x3FC).w(0x6304).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0xFFFF).w(0x22).w(0x1)); // SeqSetup1
																												c.callFar(22, 0x02DC, Args().w(0x6).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0)); // SeqAfterStates
																											}
																											c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x92).w(0x1).w(0xFFAB)); // SetHotspotState
																											c.callFar(22, 0x941C, Args().w(0x2).w(0x2).w(0xAC).w(0x0).w(0x0)); // SetHotspotState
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
																															c.callFar(22, 0x0003, Args().w(0x186).w(0xBE).w(0x3F0).w(0x2B20).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
																															c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x2D).w(0x1).w(0x4B)); // SetHotspotState
																															c.callFar(22, 0x941C, Args().w(0x2).w(0x2).w(0x4C).w(0x0).w(0x0)); // SetHotspotState
																															if (c.g8(g_flags + flag::QUALBERT_IN_INN)) {
																																c.callFar(22, 0x02DC, Args().w(0x6).w(0x4).w(0x0).w(0x1).w(0x1).w(0x0)); // SeqAfterStates
																															} else {
																																c.callFar(22, 0x02DC, Args().w(0x6).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0)); // SeqAfterStates
																															}
																														}
																													} else {
																														c.callFar(22, 0x0003, Args().w(0x186).w(0xBE).w(0x3EE).w(0xBA42).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
																														c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x2D).w(0x1).w(0x4B)); // SetHotspotState
																														c.callFar(22, 0x941C, Args().w(0x2).w(0x2).w(0x4C).w(0x0).w(0x0)); // SetHotspotState
																														if (c.g8(g_flags + flag::QUALBERT_IN_INN)) {
																															c.callFar(22, 0x02DC, Args().w(0x6).w(0x4).w(0x0).w(0x1).w(0x1).w(0x0)); // SeqAfterStates
																														} else {
																															c.callFar(22, 0x02DC, Args().w(0x6).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0)); // SeqAfterStates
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
																				c.callFar(22, 0x0003, Args().w(0x186).w(0xBE).w(0x3FD).w(0xDF0E).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0xFFFF).w(0x22).w(0x1)); // SeqSetup1
																				c.callFar(22, 0x02DC, Args().w(0x6).w(0x4).w(0x0).w(0x1).w(0x1).w(0x0)); // SeqAfterStates
																			} else {
																				c.callFar(22, 0x0003, Args().w(0x186).w(0xBE).w(0x3FC).w(0x6304).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0xFFFF).w(0x22).w(0x1)); // SeqSetup1
																				c.callFar(22, 0x02DC, Args().w(0x6).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0)); // SeqAfterStates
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
																															c.callFar(22, 0x0003, Args().w(0x0).w(0x0).w(0x578).w(0x3CF4).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
																															c.callFar(22, 0x01DA, Args().w(0x9).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0)); // SetObjectStates
																															c.callFar(22, 0x018C, Args().w(0x1DA).w(0x100).w(0xFF88).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqHeroExit
																															c.s8(g_hero + 2, 3);
																															c.callFar(24, 0x3D65, Args().p(c.ds((uint16_t)((uint16_t)(c.g8(g_dialogNpcObj) * 0x377) + 0x3633))).w(0x1)); // SpriteSetFree
																															c.callFar(24, 0x401D, Args().p(c.ds((uint16_t)((uint16_t)(c.g8(g_dialogNpcObj) * 0x377) + 0x3633))).w(0x431).w(0x6435).w(0x0)); // SpriteSetLoad
																															c.callFar(24, 0x3CBB, Args().p(c.ds((uint16_t)((uint16_t)(c.g8(g_dialogNpcObj) * 0x377) + 0x3633))).w(0x1DA).w(0x100).w(0x1).w(0x451F).w(0xFF88).w(0x6).w(0x4).w(0x0).w(0x0)); // ObjectInit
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
																																		c.callFar(22, 0x0003, Args().w(0x144).w(0x78).w(0x578).w(0x4067).w(0x5).w(0x0).w(0x1).w(0x1F5).w(0x9D).w(0x9).w(0xB9).w(0x38F9).w(0x0).w(0xFFFF).w(0x20).w(0x1)); // SeqSetup1
																																	} else {
																																		if (c.g8(g_dlgChosenItem) != item::CREAM_PIE_2) {
																																			c.s8(g_dlgNpcNode, 27);
																																		} else {
																																			c.s8(g_dlgNpcNode, 26);
																																			c.s8(g_flags + flag::CREAM_PIE_2_CARRIED, 0);
																																			c.callFar(22, 0x0003, Args().w(0x144).w(0x78).w(0x578).w(0x4067).w(0x5).w(0x0).w(0x1).w(0x1F5).w(0x9D).w(0x9).w(0xB9).w(0x38F9).w(0x0).w(0xFFFF).w(0x21).w(0x1)); // SeqSetup1
																																		}
																																	}
																																} else {
																																	if (c.argB(4) != 16) {
																																		if (c.argB(4) != 17) {
																																			if (c.argB(4) != 18) {
																																				if (c.argB(4) != 19) {
																																					if (c.argB(4) != 20) {
																																						if (c.argB(4) == 21) {
																																							c.callFar(22, 0x0003, Args().w(0x0).w(0x0).w(0x578).w(0x3CF4).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
																																							c.callFar(22, 0x018C, Args().w(0xD2).w(0x153).w(0x66).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqHeroExit
																																							c.s8(g_hero + 2, 3);
																																							c.callFar(24, 0x3D65, Args().p(c.ds((uint16_t)((uint16_t)(c.g8(g_dialogNpcObj) * 0x377) + 0x3633))).w(0x1)); // SpriteSetFree
																																							c.callFar(24, 0x401D, Args().p(c.ds((uint16_t)((uint16_t)(c.g8(g_dialogNpcObj) * 0x377) + 0x3633))).w(0x137).w(0x64B3).w(0x0)); // SpriteSetLoad
																																							c.callFar(24, 0x3CBB, Args().p(c.ds((uint16_t)((uint16_t)(c.g8(g_dialogNpcObj) * 0x377) + 0x3633))).w(0xD2).w(0x153).w(0x1).w(0x451F).w(0x66).w(0x4).w(0x4).w(0x0).w(0x0)); // ObjectInit
																																							c.callFar(24, 0x4D6B, Args().p(c.ds((uint16_t)((uint16_t)(c.g8(g_dialogNpcObj) * 0x377) + 0x3633))).w(0x1).w(0x2)); // ObjectSetAnimMode8
																																							c.s8((uint16_t)((uint16_t)(c.g8(g_dialogNpcObj) * 0x377) + 0x3985), 0);
																																							c.s8((uint16_t)((uint16_t)(c.g8(g_dialogNpcObj) * 0x377) + 0x3635), 255);
																																						} else {
																																							if (c.argB(4) != 22) {
																																								if (c.argB(4) == 23) {
																																									c.s8(g_flags + flag::ASKED_LECTURER_ABOUT_WILD_DRAGONS, 1);
																																								}
																																							} else {
																																								c.callFar(22, 0x0003, Args().w(0xF).w(0x2B).w(0x57C).w(0x6DEB).w(0x6).w(0x0).w(0x1).w(0x80).w(0x61).w(0x9).w(0xB1).w(0x349D).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
																																								c.callFar(22, 0x01DA, Args().w(0x5).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0)); // SetObjectStates
																																							}
																																						}
																																					} else {
																																						c.callFar(22, 0x0003, Args().w(0xEA).w(0xBC).w(0x57C).w(0x198B).w(0x7).w(0x0).w(0x1).w(0xED).w(0xCC).w(0x3).w(0xB9).w(0xBC08).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
																																					}
																																				} else {
																																					c.callFar(22, 0x0003, Args().w(0x144).w(0x78).w(0x57A).w(0xD30A).w(0x6).w(0x0).w(0x1).w(0x1B9).w(0x8C).w(0x9).w(0xB9).w(0x131B).w(0x15).w(0x0).w(0x0).w(0x0)); // SeqSetup1
																																					c.callFar(22, 0x02CA, Args().w(0x7)); // SeqAfterHide
																																					c.callFar(22, 0x01DA, Args().w(0x9).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0)); // SetObjectStates
																																				}
																																			} else {
																																				c.callFar(22, 0x0003, Args().w(0xEA).w(0xBC).w(0x57B).w(0xC5E2).w(0x7).w(0x0).w(0x1).w(0xED).w(0xCC).w(0x3).w(0xB9).w(0x50E8).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
																																				c.callFar(22, 0x01DA, Args().w(0x8).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0)); // SetObjectStates
																																			}
																																		} else {
																																			c.callFar(22, 0x0003, Args().w(0x144).w(0x78).w(0x578).w(0x3CFD).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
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
																														c.callFar(22, 0x0003, Args().w(0x144).w(0x78).w(0x577).w(0x3172).w(0x6).w(0x0).w(0x1).w(0x1B9).w(0x8C).w(0x9).w(0xB8).w(0xED3D).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
																														c.callFar(22, 0x02CA, Args().w(0x7)); // SeqAfterHide
																													}
																												}
																											} else {
																												c.s8(g_flags + flag::HEARD_OF_LAKKASOOR, 1);
																											}
																										} else {
																											if (!c.g8(g_flags + flag::ROOM25B_MEETING_WARNING_SEQ_DONE)) {
																												c.callFar(22, 0x0003, Args().w(0x144).w(0x78).w(0x576).w(0x4EC9).w(0x6).w(0x0).w(0x1).w(0x1BD).w(0x94).w(0x9).w(0xB6).w(0xD5CD).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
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
											c.callFar(22, 0x0003, Args().w(0x23).w(0xC8).w(0x6D2).w(0x565).w(0x7).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
											c.callFar(22, 0x02DC, Args().w(c.g8(g_dialogNpcObj)).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0)); // SeqAfterStates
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
					c.callFar(24, 0x3DAB, Args().p(c.ds(0x3D21)).w(0xC1).w(0x14E)); // ObjectSetPos
					c.callFar(22, 0x0003, Args().w(0x0).w(0x0).w(0x578).w(0x3CF4).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
					c.callFar(22, 0x018C, Args().w(0x93).w(0x14E).w(0x55).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqHeroExit
					c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0002)).w(0x12).w(0x2).w(0xC6).w(0x2F).w(0x27F).w(0x18F).w(0x1).w(0x0).w(0x0).w(0x77)); // DefineHotspot 
					c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0002)).w(0x13).w(0x2).w(0x80).w(0x2F).w(0xC6).w(0x102).w(0x1).w(0x0).w(0x0).w(0x77)); // DefineHotspot 
					c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0002)).w(0x14).w(0x2).w(0x0).w(0x14F).w(0xC6).w(0x18F).w(0x1).w(0x0).w(0x0).w(0x77)); // DefineHotspot 
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0004)).w(0x15).w(0x2).w(0x0).w(0x136).w(0x32).w(0x17D).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot 
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0004)).w(0x16).w(0x2).w(0x24E).w(0xF1).w(0x27F).w(0x139).w(0x1).w(0x0).w(0x0).w(0xFF88)); // DefineHotspot 
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0004)).w(0x17).w(0x2).w(0x7F).w(0x113).w(0xB1).w(0x150).w(0x1).w(0xC0).w(0x14E).w(0x11)); // DefineHotspot 
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0004)).w(0x18).w(0x2).w(0x0).w(0xBE).w(0x33).w(0xF9).w(0x1).w(0x2D).w(0xF2).w(0x55)); // DefineHotspot 
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0004)).w(0x19).w(0x2).w(0x22E).w(0x94).w(0x262).w(0xD8).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot 
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x000E)).w(0x1A).w(0x2).w(0x61).w(0x8B).w(0x82).w(0xAE).w(c.g8(g_flags + flag::ROOM3A_PYRAMID_A_UP)).w(0x0).w(0x0).w(0x55)); // DefineHotspot "Pyramide"
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x000E)).w(0x1B).w(0x2).w(0x78).w(0x15D).w(0x9E).w(0x17B).w(c.g8(g_flags + flag::ROOM3A_PYRAMID_B_UP)).w(0x0).w(0x0).w(0x77)); // DefineHotspot "Pyramide"
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x000E)).w(0x1C).w(0x2).w(0x1A4).w(0x88).w(0x1C3).w(0xAC).w(c.g8(g_flags + flag::ROOM3A_PYRAMID_C_UP)).w(0x0).w(0x0).w(0x77)); // DefineHotspot "Pyramide"
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0004)).w(0x1D).w(0x2).w(0x97).w(0x89).w(0xBE).w(0xB0).w(0x1).w(0x0).w(0x0).w(0x77)); // DefineHotspot 
					if (c.g8(g_flags + flag::ROOM3A_GEM_REVEALED)) {
						c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0017)).w(0x1E).w(0x2).w(0x13C).w(0x130).w(0x144).w(0x138).w((!c.g8(g_flags + flag::ROOM3A_GEM_TAKEN))).w(0x0).w(0x0).w(0x77)); // DefineHotspot "Edelstein"
					} else {
						c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0017)).w(0x1E).w(0x2).w(0x113).w(0x82).w(0x11C).w(0x8D).w(0x1).w(0x0).w(0x0).w(0x77)); // DefineHotspot "Edelstein"
					}
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0021)).w(0x1F).w(0x2).w(0x229).w(0x1FE).w(0x27F).w(0x18F).w(0x1).w(0x0).w(0x0).w(0x33)); // DefineHotspot "Ausgang"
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
							c.callFar(24, 0x3DAB, Args().p(c.ds(0x3D21)).w(0x272).w(0xCA)); // ObjectSetPos
							c.callFar(22, 0x0003, Args().w(0x0).w(0x0).w(0x578).w(0x3CF4).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
							c.callFar(22, 0x018C, Args().w(0x251).w(0xCA).w(0x55).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqHeroExit
							c.callFar(22, 0x5638, Args().w(0xCA)); // HeroScaleByY
							c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0002)).w(0x12).w(0x2).w(0x0).w(0x2F).w(0x1C8).w(0x18F).w(0x1).w(0x0).w(0x0).w(0x33)); // DefineHotspot 
							c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0002)).w(0x13).w(0x2).w(0x1C8).w(0xF4).w(0x27F).w(0x18F).w(0x1).w(0x0).w(0x0).w(0x33)); // DefineHotspot 
							c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0002)).w(0x14).w(0x2).w(0x276).w(0x2F).w(0x27F).w(0x18F).w(0x1).w(0x0).w(0x0).w(0x33)); // DefineHotspot 
							c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0004)).w(0x15).w(0x2).w(0x0).w(0x136).w(0x32).w(0x17D).w(0x1).w(0x0).w(0x0).w(0x33)); // DefineHotspot 
							c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0004)).w(0x16).w(0x2).w(0x24E).w(0xF1).w(0x27F).w(0x139).w(0x1).w(0x0).w(0x0).w(0x33)); // DefineHotspot 
							c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0004)).w(0x17).w(0x2).w(0x7F).w(0x113).w(0xB1).w(0x150).w(0x1).w(0x0).w(0x0).w(0x33)); // DefineHotspot 
							c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0004)).w(0x18).w(0x2).w(0x0).w(0xBE).w(0x33).w(0xF9).w(0x1).w(0x0).w(0x0).w(0x33)); // DefineHotspot 
							c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0004)).w(0x19).w(0x2).w(0x22E).w(0x94).w(0x262).w(0xD8).w(0x1).w(0x26D).w(0xCA).w(0x11)); // DefineHotspot 
							c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x000E)).w(0x1A).w(0x2).w(0x61).w(0x8B).w(0x82).w(0xAE).w(c.g8(g_flags + flag::ROOM3A_PYRAMID_A_UP)).w(0x0).w(0x0).w(0x33)); // DefineHotspot "Pyramide"
							c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x000E)).w(0x1B).w(0x2).w(0x78).w(0x15D).w(0x9E).w(0x17B).w(c.g8(g_flags + flag::ROOM3A_PYRAMID_B_UP)).w(0x0).w(0x0).w(0x33)); // DefineHotspot "Pyramide"
							c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x7).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x000E)).w(0x1C).w(0x1).w(0x1A4).w(0x88).w(0x1C3).w(0xAC).w(c.g8(g_flags + flag::ROOM3A_PYRAMID_C_UP)).w(0x1C7).w(0xAE).w(0x55)); // DefineHotspot "Pyramide"
							c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0004)).w(0x1D).w(0x2).w(0x97).w(0x89).w(0xBE).w(0xB0).w(0x1).w(0x0).w(0x0).w(0x33)); // DefineHotspot 
							if (c.g8(g_flags + flag::ROOM3A_GEM_REVEALED)) {
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0017)).w(0x1E).w(0x2).w(0x13C).w(0x130).w(0x144).w(0x138).w((!c.g8(g_flags + flag::ROOM3A_GEM_TAKEN))).w(0x0).w(0x0).w(0x77)); // DefineHotspot "Edelstein"
							} else {
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0017)).w(0x1E).w(0x2).w(0x113).w(0x82).w(0x11C).w(0x8D).w(0x1).w(0x0).w(0x0).w(0x77)); // DefineHotspot "Edelstein"
							}
							c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0021)).w(0x1F).w(0x2).w(0x229).w(0x1FE).w(0x27F).w(0x18F).w(0x1).w(0x0).w(0x0).w(0x33)); // DefineHotspot "Ausgang"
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
										c.callFar(24, 0x3DAB, Args().p(c.ds(0x3D21)).w(0x29).w(0x179)); // ObjectSetPos
										c.callFar(22, 0x0003, Args().w(0x0).w(0x0).w(0x578).w(0x3CF4).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
										c.callFar(22, 0x018C, Args().w(0xE).w(0x179).w(0x55).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqHeroExit
										c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0002)).w(0x12).w(0x2).w(0x0).w(0x2F).w(0xCA).w(0x16C).w(0x1).w(0x0).w(0x0).w(0x77)); // DefineHotspot 
										c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0002)).w(0x13).w(0x2).w(0x1C2).w(0x2F).w(0x27F).w(0x18F).w(0x1).w(0x0).w(0x0).w(0x77)); // DefineHotspot 
										c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0002)).w(0x14).w(0x2).w(0x0).w(0x0).w(0x1).w(0x1).w(0x1).w(0x0).w(0x0).w(0x77)); // DefineHotspot 
										c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0004)).w(0x15).w(0x2).w(0x0).w(0x136).w(0x32).w(0x17D).w(0x1).w(0x29).w(0x179).w(0x11)); // DefineHotspot 
										c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0004)).w(0x16).w(0x2).w(0x24E).w(0xF1).w(0x27F).w(0x139).w(0x1).w(0x231).w(0x12D).w(0x55)); // DefineHotspot 
										c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0004)).w(0x17).w(0x2).w(0x7F).w(0x113).w(0xB1).w(0x150).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot 
										c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0004)).w(0x18).w(0x2).w(0x0).w(0xBE).w(0x33).w(0xF9).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot 
										c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0004)).w(0x19).w(0x2).w(0x22E).w(0x94).w(0x262).w(0xD8).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot 
										c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x000E)).w(0x1A).w(0x2).w(0x61).w(0x8B).w(0x82).w(0xAE).w(c.g8(g_flags + flag::ROOM3A_PYRAMID_A_UP)).w(0x0).w(0x0).w(0x55)); // DefineHotspot "Pyramide"
										c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x7).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x000E)).w(0x1B).w(0x1).w(0x78).w(0x15D).w(0x9E).w(0x17B).w(c.g8(g_flags + flag::ROOM3A_PYRAMID_B_UP)).w(0xA5).w(0x182).w(0x77)); // DefineHotspot "Pyramide"
										c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x000E)).w(0x1C).w(0x2).w(0x1A4).w(0x88).w(0x1C3).w(0xAC).w(c.g8(g_flags + flag::ROOM3A_PYRAMID_C_UP)).w(0x0).w(0x0).w(0x77)); // DefineHotspot "Pyramide"
										c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0004)).w(0x1D).w(0x2).w(0x97).w(0x89).w(0xBE).w(0xB0).w(0x1).w(0x0).w(0x0).w(0x77)); // DefineHotspot 
										if (c.g8(g_flags + flag::ROOM3A_GEM_REVEALED)) {
											c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0017)).w(0x1E).w(0x1).w(0x13C).w(0x130).w(0x144).w(0x138).w((!c.g8(g_flags + flag::ROOM3A_GEM_TAKEN))).w(0x136).w(0x136).w(0x77)); // DefineHotspot "Edelstein"
										} else {
											c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0017)).w(0x1E).w(0x2).w(0x113).w(0x82).w(0x11C).w(0x8D).w(0x1).w(0x0).w(0x0).w(0x77)); // DefineHotspot "Edelstein"
										}
										c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0021)).w(0x1F).w(0x2).w(0x229).w(0x136).w(0x27F).w(0x18F).w(0x1).w(0x27E).w(0x189).w(0x11)); // DefineHotspot "Ausgang"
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
											c.callFar(24, 0x3DAB, Args().p(c.ds(0x3D21)).w(0xB5).w(0xAF)); // ObjectSetPos
											c.callFar(22, 0x0003, Args().w(0x0).w(0x0).w(0x578).w(0x3CF4).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
											c.callFar(22, 0x018C, Args().w(0x90).w(0xAF).w(0x55).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqHeroExit
											c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0002)).w(0x12).w(0x2).w(0x0).w(0x2F).w(0x88).w(0x18F).w(0x1).w(0x0).w(0x0).w(0x77)); // DefineHotspot 
											c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0002)).w(0x13).w(0x2).w(0x88).w(0xF3).w(0xB4).w(0x18F).w(0x1).w(0x0).w(0x0).w(0x77)); // DefineHotspot 
											c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0002)).w(0x14).w(0x2).w(0xB4).w(0x2F).w(0x27F).w(0x18F).w(0x1).w(0x0).w(0x0).w(0x77)); // DefineHotspot 
											c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0004)).w(0x15).w(0x2).w(0x0).w(0x136).w(0x32).w(0x17D).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot 
											c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0004)).w(0x16).w(0x2).w(0x24E).w(0xF1).w(0x27F).w(0x139).w(0x1).w(0x0).w(0x0).w(0xFF88)); // DefineHotspot 
											c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0004)).w(0x17).w(0x2).w(0x7F).w(0x113).w(0xB1).w(0x150).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot 
											c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0004)).w(0x18).w(0x2).w(0x0).w(0xBE).w(0x33).w(0xF9).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot 
											c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0004)).w(0x19).w(0x2).w(0x22E).w(0x94).w(0x262).w(0xD8).w(0x1).w(0x0).w(0x0).w(0x55)); // DefineHotspot 
											c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x7).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x000E)).w(0x1A).w(0x1).w(0x61).w(0x8B).w(0x82).w(0xAE).w(c.g8(g_flags + flag::ROOM3A_PYRAMID_A_UP)).w(0x87).w(0xB0).w(0x55)); // DefineHotspot "Pyramide"
											c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x000E)).w(0x1B).w(0x2).w(0x78).w(0x15D).w(0x9E).w(0x17B).w(c.g8(g_flags + flag::ROOM3A_PYRAMID_B_UP)).w(0x0).w(0x0).w(0x77)); // DefineHotspot "Pyramide"
											c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x000E)).w(0x1C).w(0x2).w(0x1A4).w(0x88).w(0x1C3).w(0xAC).w(c.g8(g_flags + flag::ROOM3A_PYRAMID_C_UP)).w(0x0).w(0x0).w(0x77)); // DefineHotspot "Pyramide"
											c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0004)).w(0x1D).w(0x2).w(0x97).w(0x89).w(0xBE).w(0xB0).w(0x1).w(0xB2).w(0xAF).w(0x11)); // DefineHotspot 
											if (c.g8(g_flags + flag::ROOM3A_GEM_REVEALED)) {
												c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0017)).w(0x1E).w(0x2).w(0x13C).w(0x130).w(0x144).w(0x138).w((!c.g8(g_flags + flag::ROOM3A_GEM_TAKEN))).w(0x0).w(0x0).w(0x77)); // DefineHotspot "Edelstein"
											} else {
												c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0017)).w(0x1E).w(0x2).w(0x113).w(0x82).w(0x11C).w(0x8D).w(0x1).w(0x0).w(0x0).w(0x77)); // DefineHotspot "Edelstein"
											}
											c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0021)).w(0x1F).w(0x2).w(0x229).w(0x1FE).w(0x27F).w(0x18F).w(0x1).w(0x0).w(0x0).w(0x33)); // DefineHotspot "Ausgang"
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
												c.callFar(24, 0x3DAB, Args().p(c.ds(0x3D21)).w(0x2D).w(0xF2)); // ObjectSetPos
												c.callFar(22, 0x0003, Args().w(0x0).w(0x0).w(0x578).w(0x3CF4).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
												c.callFar(22, 0x018C, Args().w(0x19).w(0xF2).w(0x55).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqHeroExit
												c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0002)).w(0x12).w(0x2).w(0xC6).w(0x2F).w(0x27F).w(0x18F).w(0x1).w(0x0).w(0x0).w(0x77)); // DefineHotspot 
												c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0002)).w(0x13).w(0x2).w(0x80).w(0x2F).w(0xC6).w(0x102).w(0x1).w(0x0).w(0x0).w(0x77)); // DefineHotspot 
												c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0002)).w(0x14).w(0x2).w(0x0).w(0x14F).w(0xC6).w(0x18F).w(0x1).w(0x0).w(0x0).w(0x77)); // DefineHotspot 
												c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0004)).w(0x15).w(0x2).w(0x0).w(0x136).w(0x32).w(0x17D).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot 
												c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0004)).w(0x16).w(0x2).w(0x24E).w(0xF1).w(0x27F).w(0x139).w(0x1).w(0x0).w(0x0).w(0xFF88)); // DefineHotspot 
												c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0004)).w(0x17).w(0x2).w(0x7F).w(0x113).w(0xB1).w(0x150).w(0x1).w(0xC0).w(0x14E).w(0x11)); // DefineHotspot 
												c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0004)).w(0x18).w(0x2).w(0x0).w(0xBE).w(0x33).w(0xF9).w(0x1).w(0x2D).w(0xF2).w(0x55)); // DefineHotspot 
												c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0004)).w(0x19).w(0x2).w(0x22E).w(0x94).w(0x262).w(0xD8).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot 
												c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x000E)).w(0x1A).w(0x2).w(0x61).w(0x8B).w(0x82).w(0xAE).w(c.g8(g_flags + flag::ROOM3A_PYRAMID_A_UP)).w(0x0).w(0x0).w(0x55)); // DefineHotspot "Pyramide"
												c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x000E)).w(0x1B).w(0x2).w(0x78).w(0x15D).w(0x9E).w(0x17B).w(c.g8(g_flags + flag::ROOM3A_PYRAMID_B_UP)).w(0x0).w(0x0).w(0x77)); // DefineHotspot "Pyramide"
												c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x000E)).w(0x1C).w(0x2).w(0x1A4).w(0x88).w(0x1C3).w(0xAC).w(c.g8(g_flags + flag::ROOM3A_PYRAMID_C_UP)).w(0x0).w(0x0).w(0x77)); // DefineHotspot "Pyramide"
												c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0004)).w(0x1D).w(0x2).w(0x97).w(0x89).w(0xBE).w(0xB0).w(0x1).w(0x0).w(0x0).w(0x77)); // DefineHotspot 
												if (c.g8(g_flags + flag::ROOM3A_GEM_REVEALED)) {
													c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0017)).w(0x1E).w(0x2).w(0x13C).w(0x130).w(0x144).w(0x138).w((!c.g8(g_flags + flag::ROOM3A_GEM_TAKEN))).w(0x0).w(0x0).w(0x77)); // DefineHotspot "Edelstein"
												} else {
													c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0017)).w(0x1E).w(0x2).w(0x113).w(0x82).w(0x11C).w(0x8D).w(0x1).w(0x0).w(0x0).w(0x77)); // DefineHotspot "Edelstein"
												}
												c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0021)).w(0x1F).w(0x2).w(0x229).w(0x1FE).w(0x27F).w(0x18F).w(0x1).w(0x0).w(0x0).w(0x33)); // DefineHotspot "Ausgang"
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
												c.callFar(24, 0x3DAB, Args().p(c.ds(0x3D21)).w(0x22E).w(0x12D)); // ObjectSetPos
												c.callFar(22, 0x0003, Args().w(0x0).w(0x0).w(0x578).w(0x3CF4).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
												c.callFar(22, 0x018C, Args().w(0x25A).w(0x12D).w(0x11).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqHeroExit
												c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0002)).w(0x12).w(0x2).w(0x0).w(0x2F).w(0xCA).w(0x16C).w(0x1).w(0x0).w(0x0).w(0x33)); // DefineHotspot 
												c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0002)).w(0x13).w(0x2).w(0x1C2).w(0x2F).w(0x27F).w(0x131).w(0x1).w(0x0).w(0x0).w(0x33)); // DefineHotspot 
												c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0002)).w(0x14).w(0x2).w(0x0).w(0x0).w(0x1).w(0x1).w(0x1).w(0x0).w(0x0).w(0x33)); // DefineHotspot 
												c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0004)).w(0x15).w(0x2).w(0x0).w(0x136).w(0x32).w(0x17D).w(0x1).w(0x29).w(0x179).w(0x11)); // DefineHotspot 
												c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0004)).w(0x16).w(0x2).w(0x24E).w(0xF1).w(0x27F).w(0x139).w(0x1).w(0x231).w(0x12D).w(0x55)); // DefineHotspot 
												c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0004)).w(0x17).w(0x2).w(0x7F).w(0x113).w(0xB1).w(0x150).w(0x1).w(0x0).w(0x0).w(0x33)); // DefineHotspot 
												c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0004)).w(0x18).w(0x2).w(0x0).w(0xBE).w(0x33).w(0xF9).w(0x1).w(0x0).w(0x0).w(0x33)); // DefineHotspot 
												c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0004)).w(0x19).w(0x2).w(0x22E).w(0x94).w(0x262).w(0xD8).w(0x1).w(0x0).w(0x0).w(0x33)); // DefineHotspot 
												c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x000E)).w(0x1A).w(0x2).w(0x61).w(0x8B).w(0x82).w(0xAE).w(c.g8(g_flags + flag::ROOM3A_PYRAMID_A_UP)).w(0x0).w(0x0).w(0x33)); // DefineHotspot "Pyramide"
												c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x7).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x000E)).w(0x1B).w(0x1).w(0x78).w(0x15D).w(0x9E).w(0x17B).w(c.g8(g_flags + flag::ROOM3A_PYRAMID_B_UP)).w(0xA5).w(0x182).w(0x55)); // DefineHotspot "Pyramide"
												c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x000E)).w(0x1C).w(0x2).w(0x1A4).w(0x88).w(0x1C3).w(0xAC).w(c.g8(g_flags + flag::ROOM3A_PYRAMID_C_UP)).w(0x0).w(0x0).w(0x33)); // DefineHotspot "Pyramide"
												c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0004)).w(0x1D).w(0x2).w(0x97).w(0x89).w(0xBE).w(0xB0).w(0x1).w(0x0).w(0x0).w(0x33)); // DefineHotspot 
												if (c.g8(g_flags + flag::ROOM3A_GEM_REVEALED)) {
													c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0017)).w(0x1E).w(0x1).w(0x13C).w(0x130).w(0x144).w(0x138).w((!c.g8(g_flags + flag::ROOM3A_GEM_TAKEN))).w(0x136).w(0x136).w(0x77)); // DefineHotspot "Edelstein"
												} else {
													c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0017)).w(0x1E).w(0x2).w(0x113).w(0x82).w(0x11C).w(0x8D).w(0x1).w(0x0).w(0x0).w(0x77)); // DefineHotspot "Edelstein"
												}
												c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0021)).w(0x1F).w(0x2).w(0x229).w(0x1FE).w(0x27F).w(0x18F).w(0x1).w(0x27E).w(0x189).w(0x11)); // DefineHotspot "Ausgang"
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
							c.callFar(22, 0x00BD, Args().w(0x59).w(0xC5).w(0x108).w(0x78).w(0x5E9).w(0xF480).w(0x6B7).w(0x1C22).w(0x6).w(0x0).w(0x1).w(0x75).w(0x15B).w(0x9).w(0xCB).w(0x540A).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup2
							c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x7).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x000E)).w(0x1B).w(0x1).w(0x78).w(0x15D).w(0x9E).w(0x17B).w(0x0).w(0xA5).w(0x182).w(0x55)); // DefineHotspot "Pyramide"
							c.s8(g_flags + flag::ROOM3A_PYRAMID_B_UP, 0);
							c.s8(g_flags + flag::ROOM3A_GEM_REVEALED, 1);
							c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0017)).w(0x1E).w(0x1).w(0x13C).w(0x130).w(0x144).w(0x138).w(0x1).w(0x136).w(0x136).w(0x77)); // DefineHotspot "Edelstein"
						} else {
							say({0x00E6}); // "Die Pyramide ist blockiert."
						}
					} else {
						if (c.g16(g_action) == 28) {
							if (c.g8(g_flags + flag::ROOM3A_PYRAMID_A_PUSHED)) {
								c.callFar(22, 0x0003, Args().w(0xC3).w(0x57).w(0x6A8).w(0x5D12).w(0x6).w(0x0).w(0x1).w(0x1A2).w(0x88).w(0x9).w(0xCB).w(0x6155).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x000E)).w(0x1C).w(0x2).w(0x1A4).w(0x88).w(0x1C3).w(0xAC).w(0x0).w(0x0).w(0x0).w(0x33)); // DefineHotspot "Pyramide"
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
					c.callFar(22, 0x0003, Args().w(0x25).w(0x18).w(0x5E9).w(0xD6A1).w(0x6).w(0x0).w(0x1).w(0x5F).w(0x8A).w(0x9).w(0xCB).w(0x5BF6).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x000E)).w(0x1A).w(0x2).w(0x61).w(0x8B).w(0x82).w(0xAE).w(0x0).w(0x0).w(0x0).w(0x33)); // DefineHotspot "Pyramide"
					c.s8(g_flags + flag::ROOM3A_PYRAMID_A_PUSHED, 1);
					c.s8(g_flags + flag::ROOM3A_PYRAMID_A_UP, 0);
				}
			} else {
				if (c.g16(g_verb) == verb::TAKE) {
					if (c.g16(g_action) == 30) {
						if (c.g8(g_flags + flag::ROOM3A_HERO_LEDGE_POS) == 1) {
							if (c.g8(g_flags + flag::ROOM3A_GEM_REVEALED)) {
								c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x004A)).w(0x4).w(0xCB).w(0x53D4).w(0x13E).w(0x133).w(0x9).w(0x1).w(item::TEMPLE_GEM_ROOM3A).w(0x0)); // HeroUseAnim
								c.s8(g_flags + flag::ROOM3A_GEM_TAKEN, 1);
								c.callFar(22, 0x941C, Args().w(0x1).w(0x3).w(0x6).w(0x0).w(0x0)); // SetHotspotState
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
							c.callFar(22, 0x0003, Args().w(0x141).w(0x8F).w(0x3F1).w(0x9319).w(0x5).w(0x0).w(0x1).w(0x1D0).w(0xA3).w(0x9).w(0xB3).w(0x6E05).w(0x0).w(0xFFFF).w(0x14).w(0x1)); // SeqSetup1
							c.callFar(22, 0x941C, Args().w(0x1).w(0x3).w(0x35).w(0x0).w(0x0)); // SetHotspotState
							c.s8(g_flags + flag::DRAGON_KNOCKED_OUT, 1);
							c.s8(g_flags + flag::DRAGON_KO_MARK_B1, 1);
							c.s8(g_flags + flag::DRAGON_KO_MARK_B2, 1);
							c.s8(g_flags + flag::ROOM28_THORN_HOTSPOT_ENABLED, 1);
							c.s8(g_flags + flag::HAS_GOLAA_NUT, 0);
							c.s8(g_flags + flag::ROOM28_THROWN_NUT_LYING, 1);
							c.s8(g_flags + flag::ROOM28_MUSHY_NUT_PRESENT, 0);
							c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x1051)).w(0x15).w(0x1).w(0x1D4).w(0x113).w(0x1E5).w(0x121).w(c.g8(g_flags + flag::DRAGON_KNOCKED_OUT)).w(0x166).w(0x154).w(0x11)); // DefineHotspot "Maul"
							c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x1056)).w(0x16).w(0x1).w(0x1DF).w(0x115).w(0x1E5).w(0x11A).w(c.g8(g_flags + flag::ROOM28_THORN_HOTSPOT_ENABLED)).w(0x166).w(0x154).w(0x11)); // DefineHotspot "Dorn"
							c.callFar(22, 0x0A4F, Args().w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x105B)).w(0x17).w(0x1).w(0x148).w(0x121).w(0x15A).w(0x12E).w(c.g8(g_flags + flag::ROOM28_THROWN_NUT_LYING)).w(0x166).w(0x154).w(0x11)); // DefineHotspot "Golaanuss"
							c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x1065)).w(0x14).w(0x1).w(0x1D0).w(0xF7).w(0x27E).w(0x127).w(0x1).w(0x166).w(0x154).w(0x11)); // DefineHotspot "Flugdrache"
							c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x1070)).w(0x18).w(0x1).w(0x226).w(0xF9).w(0x277).w(0x122).w(c.g8(g_flags + flag::DRAGON_KNOCKED_OUT)).w(0x166).w(0x154).w(0x11)); // DefineHotspot "Schwingen"
							c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x107A)).w(0x1A).w(0x1).w(0x1ED).w(0x117).w(0x1F7).w(0x121).w(c.g8(g_flags + flag::ROOM28_MUSHY_NUT_PRESENT)).w(0x166).w(0x154).w(0x11)); // DefineHotspot "Golanuss"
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
								c.callFar(22, 0x0003, Args().w(0xE1).w(0xB0).w(0x560).w(0x4A02).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x19).w(0x0).w(0x1)); // SeqSetup1
							} else {
								c.callFar(22, 0x0003, Args().w(0xE1).w(0xB0).w(0x55F).w(0xB846).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x19).w(0x0).w(0x1)); // SeqSetup1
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
							c.callFar(22, 0x00BD, Args().w(0x141).w(0x8F).w(0x141).w(0x8F).w(0x402).w(0x4118).w(0x40A).w(0xDFC8).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x16).w(0x18).w(0x0).w(0x1)); // SeqSetup2
						} else {
							c.callFar(22, 0x00BD, Args().w(0x141).w(0x8F).w(0x141).w(0x8F).w(0x3FF).w(0x58DA).w(0x40A).w(0xDFC8).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x16).w(0x18).w(0x0).w(0x1)); // SeqSetup2
						}
						c.s8(g_flags + flag::DRAGON_THORN_REMOVED_AWAITING_FOOD, 1);
						c.s8(g_flags + flag::ROOM28_DRAGON_NOTICED, 0);
						c.s8(g_flags + flag::DRAGON_KO_MARK_B2, 0);
						c.s8(g_flags + flag::ROOM28_THORN_HOTSPOT_ENABLED, 0);
						c.s8(g_flags + flag::DRAGON_THORN_REMOVED, 1);
						c.s8(g_flags + flag::DRAGON_KNOCKED_OUT, 0);
						c.s8(g_flags + flag::ROOM28_MUSHY_NUT_PRESENT, 1);
						c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x3).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x111C)).w(0x14).w(0x1).w(0x1E5).w(0xA4).w(0x27F).w(0x123).w(0x1).w(0x166).w(0x154).w(0x11)); // DefineHotspot "Kreatur"
						c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x1051)).w(0x15).w(0x1).w(0x1D4).w(0x113).w(0x1E5).w(0x121).w(0x0).w(0x166).w(0x154).w(0x11)); // DefineHotspot "Maul"
						c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x1056)).w(0x16).w(0x1).w(0x1DF).w(0x115).w(0x1E5).w(0x11A).w(0x0).w(0x166).w(0x154).w(0x11)); // DefineHotspot "Dorn"
						c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x1070)).w(0x18).w(0x1).w(0x226).w(0xF9).w(0x277).w(0x122).w(0x0).w(0x166).w(0x154).w(0x11)); // DefineHotspot "Schwingen"
						c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x1124)).w(0x1A).w(0x1).w(0x1ED).w(0x117).w(0x1F7).w(0x121).w(c.g8(g_flags + flag::ROOM28_MUSHY_NUT_PRESENT)).w(0x166).w(0x154).w(0x11)); // DefineHotspot "Golanuß"
						c.s8(g_itemNames + 0x323, 0);
						c.s8(g_itemNames + 0x328, 0);
						c.callFar(22, 0x0508, Args()); // HotspotsEnable
						c.callFar(19, 0x76DF, Args().w(dlg::SUSI_FEEDING).w(0x1).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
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
									c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1065)).p(c.ds(0xD4B0)).w(0x1E)); // SYS_StrStore "Flugdrache"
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
								c.callFar(19, 0x76DF, Args().w(dlg::SUSI_FIRST_MEETING).w(0x1).w(0x0).w(0x1).w(0x2).w(0x3).w(0x0)); // StartDialog
								c.s8(g_itemNames + 0x323, 17);
								c.s8(g_itemNames + 0x328, 1);
								c.callFar(22, 0x0508, Args()); // HotspotsEnable
							} else {
								if (c.g8(g_flags + flag::DRAGON_THORN_REMOVED_AWAITING_FOOD)) {
									if (c.g8(g_flags + flag::HAS_NUTS_FROM_LAKE)) {
										c.callFar(19, 0x76DF, Args().w(dlg::SUSI_FEEDING).w(0x1).w(0xD).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
									} else {
										c.callFar(19, 0x76DF, Args().w(dlg::SUSI_FEEDING).w(0x1).w(0xC).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
									}
								} else {
									if (c.g8(g_flags + flag::ROOM28_DRAGON_NOTICED)) {
										if (c.g8(g_flags + flag::DRAGON_EXPLAINED_PROBLEM)) {
											c.callFar(19, 0x76DF, Args().w(dlg::SUSI_FIRST_MEETING).w(0x1).w(0x9).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
										} else {
											c.callFar(19, 0x76DF, Args().w(dlg::SUSI_FIRST_MEETING).w(0x1).w(0xB).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
										}
									} else {
										c.callFar(19, 0x76DF, Args().w(dlg::SUSI_FIRST_MEETING).w(0x1).w(0xB).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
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
										c.callFar(22, 0x0003, Args().w(0x141).w(0x8F).w(0x40B).w(0xDD59).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x17).w(0x14).w(0x0).w(0x1)); // SeqSetup1
										c.s8(g_flags + flag::ROOM28_THROWN_NUT_LYING, 0);
										c.s8(g_flags + flag::HAS_GOLAA_NUT, 1);
									}
								} else {
									if (c.g8(g_flags + flag::ROOM28_THROWN_NUT_LYING)) {
										c.callFar(22, 0x0003, Args().w(0xE1).w(0xB0).w(0x55F).w(0x49C7).w(0x9).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
									} else {
										c.callFar(22, 0x0003, Args().w(0xE1).w(0xB0).w(0x55E).w(0xDB7A).w(0x9).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
									}
									say({0x14C1}); // "Autsch !  Das Zeug brennt ja wie Feuer."
								}
							} else {
								if (c.g8(g_flags + flag::ROOM28_THROWN_NUT_LYING)) {
									c.callFar(22, 0x0003, Args().w(0x141).w(0x8F).w(0x405).w(0x297D).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
								} else {
									c.callFar(22, 0x0003, Args().w(0x141).w(0x8F).w(0x408).w(0x4B5).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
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
				c.callFar(22, 0x0003, Args().w(0x55).w(0x92).w(0x429).w(0xD1E9).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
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
		c.callFar(9, 0x3EF6, Args().w(c.g16(g_labelObj + 0x12)).w(c.g16(g_labelObj + 0x10))); // MemFree
	}
	c.s8(g_labelObj + 1, 0);
	c.s8(g_labelObj + 2, 255);
	c.callFar(9, 0x3EF6, Args().w(c.g16(g_objects + 0xA77)).w(c.g16(g_objects + 0xA75))); // MemFree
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

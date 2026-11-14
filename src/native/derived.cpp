// Further procedures derived with tools/derive_setup.py --tables: game state
// reset and table setup (segment 21) and smaller straight-line helpers of
// other segments. Names from re/names.txt where known.
#include "globals.h"
#include "native.h"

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
			c.s8(0x3D22, 1);
		} else {
			if (c.g8(g_prevRoom) == 32) {
				c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0xAB).w(0x165).w(0x1).w(0x451F).w(0x55).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
				c.callFar(22, 0x0003, Args().w(0x7C).w(0xA8).w(0x6D5).w(0x7533).w(0x7).w(0x0).w(0x1).w(0x9C).w(0xE4).w(0x9).w(0xCB).w(0xAD6F).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
				c.callFar(22, 0x018C, Args().w(0x0).w(0x0).w(0x0).w(0xB1).w(0x164).w(0x77).w(0x1)); // SeqHeroExit
				c.callFar(19, 0x76DF, Args().w(0x60).w(0x3).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
			}
		}
		c.callFar(24, 0x3CBB, Args().p(c.ds(0x440F)).w(0x155).w(0x105).w(0x0).w(0x0).w(0x1).w(0x9).w(0x4).w(0x0).w(0x1)); // ObjectInit
		c.callFar(24, 0x3CBB, Args().p(c.ds(0x4786)).w(0xED).w(0xFF).w(0x0).w(0x0).w(0x1).w(0x9).w(0x4).w(0x0).w(0x0)); // ObjectInit
		c.callFar(24, 0x3CBB, Args().p(c.ds(0x4AFD)).w(0xBE).w(0xE5).w(0x0).w(0x0).w(0x1).w(0x9).w(0x4).w(0x0).w(0x0)); // ObjectInit
		c.callFar(24, 0x4D3D, Args().p(c.ds(0x440F)).w(0x1).w(0xFFFF)); // ObjectSetLoopAnim
		c.callFar(24, 0x4D3D, Args().p(c.ds(0x4786)).w(0x1).w(0xFFFF)); // ObjectSetLoopAnim
		c.callFar(24, 0x4D3D, Args().p(c.ds(0x4AFD)).w(0x1).w(0xFFFF)); // ObjectSetLoopAnim
		c.s8(0x4411, 255);
		c.s8(0x4788, 255);
		c.s8(0x4AFF, 255);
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
	c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x3).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x3CF9)).w(0x22).w(0x1).w(0xD3).w(0xFF).w(0xF0).w(0x15F).w(c.g8(0x259F)).w(0x11B).w(0x166).w(0x77)); // DefineHotspot "Maomi"
	c.s16(0xE160, 0x3E7);
	c.s16(0xE164, 0x15C);
	c.s16(0xE168, 0x13F);
	c.s16(0xE16C, 0x0);
	c.s16(0xE17C, 0x0);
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
			c.s8(0x3D22, 1);
		} else {
			if (c.g8(g_prevRoom) != 22) {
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
	c.s16(0xE164, 0x3E7);
	c.s16(0xE168, 0x0);
	c.s16(0xE178, 0x0);
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	c.s8(g_drawMode, 3);
}

// procedure Room0AbObjects   (12:3CDE), derived by tools/derive_setup.py
void Room0AbObjects(Ctx &c) {
	constexpr int SEG = 12;
	if (c.argB(6)) {
		c.callFar(24, 0x401D, Args().p(c.ds(0x440F)).w(0xB6).w(0x965C).w(0x0)); // SpriteSetLoad
		if (c.g8(g_justLoaded)) {
			c.s8(0x3D22, 1);
		} else {
			if (c.g8(g_prevRoom) != 26) {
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
	c.s16(0xE164, 0x3E7);
	c.s16(0xE168, 0x0);
	c.s16(0xE182, 0x0);
	c.s16(0xE180, 0x12C);
	c.s16(0xE17E, 0x12D);
	c.s16(0xE17C, 0x144);
	c.s16(0xE17A, 0x146);
	c.s16(0xE178, 0x168);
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
			c.s8(0x3D22, 1);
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
	if (c.g8(0x23C5)) {
		c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x12).w(0x0).w(0x10).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x002F)).w(0x17).w(0x1).w(0x0).w(0x5E).w(0x38).w(0x103).w(0x1).w(0x2F).w(0x110).w(0x66)); // DefineHotspot "Blechschrank"
	} else {
		c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0xC).w(0x0).w(0x10).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x002F)).w(0x17).w(0x1).w(0x0).w(0x5E).w(0x38).w(0x103).w(0x1).w(0x2F).w(0x110).w(0x66)); // DefineHotspot "Blechschrank"
	}
	c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x5).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x003C)).w(0x18).w(0x1).w(0x149).w(0xE8).w(0x18C).w(0x13E).w(0x1).w(0x143).w(0x114).w(0x22)); // DefineHotspot "Pilotensessel"
	c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x5).w(0x2).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x004A)).w(0x19).w(0x1).w(0x196).w(0xC4).w(0x1EB).w(0xEC).w(0x1).w(0x1C8).w(0x11D).w(0x77)); // DefineHotspot "Konsolen"
	c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x7).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0053)).w(0x1A).w(0x1).w(0x1D1).w(0xCE).w(0x1E5).w(0xD7).w(0x1).w(0x1EC).w(0x123).w(0x66)); // DefineHotspot "Schalter"
	c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x005C)).w(0x1B).w(0x1).w(0x1CA).w(0xEF).w(0x1D5).w(0xFB).w((!c.g8(0x23C6))).w(0x1CF).w(0x11A).w(0x77)); // DefineHotspot "Sicherheitsschloß"
	c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x3).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x006E)).w(0x1C).w(0x1).w(0xAD).w(0x59).w(0x10D).w(0xBE).w(0x1).w(0x116).w(0x10A).w(0x66)); // DefineHotspot "Cal"
	if (c.g8(0x23C6)) {
		c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x6).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0072)).w(0x1D).w(0x1).w(0x1CA).w(0xEF).w(0x1D5).w(0xFB).w(0x1).w(0x1CF).w(0x11A).w(0x77)); // DefineHotspot "Masterkey"
	} else {
		c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x007C)).w(0x1D).w(0x1).w(0x1AA).w(0xCC).w(0x1B4).w(0xD2).w((!c.g8(0x23C7))).w(0x198).w(0x11E).w(0xFF88)); // DefineHotspot "Schlüssel"
	}
	c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0086)).w(0x1E).w(0x1).w(0x1D).w(0xAF).w(0x22).w(0xB5).w((!c.g8(0x23C5) && c.g8(0x23CA))).w(0x2F).w(0x110).w(0x66)); // DefineHotspot "Sauerstoffpatrone"
	if (!c.g8(0x23C6)) {
		c.s8(0x4411, 255);
		c.s8(0x4788, 255);
		c.s8(0x4AFF, 255);
		c.s8(0x4E76, 255);
	}
	c.s16(0xE160, 0x3E7);
	c.s16(0xE164, 0x140);
	c.s16(0xE168, 0x0);
	c.s16(0xE17C, 0x0);
	c.s16(0xE17A, 0x124);
	c.s16(0xE178, 0x172);
	c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
	if (c.g8(0x23C6)) {
		c.callFar(22, 0x7040, Args().w(0x1A7).w(0xCC).w(0x9).w(0x9A).w(0xF6D4).w(0x0)); // PlaceAnim
	} else {
		if (c.g8(0x23C7)) {
			c.callFar(22, 0x7040, Args().w(0x1A7).w(0xCC).w(0x9).w(0x9A).w(0xF6D4).w(0x0)); // PlaceAnim
		}
	}
	if (c.g8(0x23C6)) {
		c.callFar(22, 0x7040, Args().w(0x1C9).w(0xEC).w(0x9).w(0x9A).w(0xF75B).w(0x0)); // PlaceAnim
	}
	if (!c.g8(0x23C5)) {
		c.callFar(22, 0x7040, Args().w(0x12).w(0x62).w(0x9).w(0x9B).w(0x6486).w(0x0)); // PlaceAnim
	}
	if (!c.g8(0x23C5)) {
		if (!c.g8(0x23CA)) {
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
	c.s8(0x23C3, 1);
	c.s8(0x23C4, 0);
	c.s8(0x23C5, 1);
	c.s8(0x23C6, 0);
	c.s8(0x23C7, 0);
	c.s8(0x23C8, 1);
	c.s8(0x23C9, 0);
	c.s8(0x23CA, 1);
	c.s8(0x23CB, 0);
	c.s8(0x23CC, 0);
	c.s8(0x23CD, 0);
	c.s8(0x23CE, 0);
	c.s8(0x23CF, 1);
	c.s8(0x23D0, 0);
	c.s8(0x23D1, 1);
	c.s8(0x23D2, 0);
	c.s8(0x23D3, 0);
	c.s8(0x23D4, 0);
	c.s8(0x23D5, 0);
	c.s8(0x23D6, 0);
	c.s8(0x23D7, 0);
	c.s8(0x23D8, 0);
	c.s8(0x23D9, 0);
	c.s8(0x23DA, 0);
	c.s8(0x23DB, 0);
	c.s8(0x23DC, 0);
	c.s8(0x23DD, 0);
	c.s8(0x23DE, 0);
	c.s8(0x23DF, 0);
	c.s8(0x23E2, 0);
	c.s8(0x23E0, 0);
	c.s8(0x23E1, 0);
	c.s8(0x23E3, 0);
	c.s8(0x23E4, 0);
	c.s8(0x23E5, 0);
	c.s8(0x23E6, 1);
	c.s8(0x23E7, 1);
	c.s8(0x23E8, 1);
	c.s8(0x23E9, 0);
	c.s8(0x23EA, 0);
	c.s8(0x23EB, 0);
	c.s8(0x23EC, 0);
	c.s8(0x23ED, 0);
	c.s8(0x23EE, 0);
	c.s8(0x23EF, 0);
	c.s8(0x23F0, 0);
	c.s8(0x23F1, 0);
	c.s8(0x23F2, 0);
	c.s8(0x23F3, 0);
	c.s8(0x23F4, 1);
	c.s8(0x23F5, 0);
	c.s8(0x23F6, 0);
	c.s8(0x23F7, 0);
	c.s8(0x23F8, 0);
	c.s8(0x23F8, 0);
	c.s8(0x23F9, 1);
	c.s8(0x23FA, 0);
	c.s8(0x23FB, 0);
	c.s8(0x23FC, 1);
	c.s8(0x23FD, 1);
	c.s8(0x23FE, 0);
	c.s8(0x23FF, 0);
	c.s8(0x2400, 0);
	c.s8(0x2401, 0);
	c.s8(0x2402, 0);
	c.s8(0x2403, 0);
	c.s8(0x2404, 0);
	c.s8(0x2405, 0);
	c.s8(0x2406, 0);
	c.s8(0x2407, 1);
	c.s8(0x2408, 0);
	c.s8(0x2409, 0);
	c.s8(0x240A, 0);
	c.s8(0x240B, 0);
	c.s8(0x240C, 1);
	c.s8(0x240D, 0);
	c.s8(0x240D, 0);
	c.s8(0x240E, 0);
	c.s8(0x240F, 0);
	c.s8(0x2410, 0);
	c.s8(0x2411, 0);
	c.s8(0x2412, 0);
	c.s8(0x2413, 0);
	c.s8(0x2414, 1);
	c.s8(0x2415, 0);
	c.s8(0x2416, 0);
	c.s8(0x2417, 0);
	c.s8(0x2418, 1);
	c.s8(0x2419, 1);
	c.s8(0x241A, 0);
	c.s8(0x241B, 0);
	c.s8(0x241C, 0);
	c.s8(0x241D, 0);
	c.s8(0x241E, 0);
	c.s8(0x241F, 0);
	c.s8(0x2420, 1);
	c.s8(0x2421, 1);
	c.s8(0x2422, 0);
	c.s8(0x2423, 0);
	c.s8(0x2424, 1);
	c.s8(0x2425, 1);
	c.s8(0x2426, 1);
	c.s8(0x2427, 1);
	c.s8(0x2428, 0);
	c.s8(0x2429, 0);
	c.s8(0x242A, 1);
	c.s8(0x242B, 0);
	c.s8(0x242F, 0);
	c.s8(0x242D, 0);
	c.s8(0x242E, 1);
	c.s8(0x2430, 0);
	c.s8(0x2431, 0);
	c.s8(0x2432, 0);
	c.s8(0x2433, 0);
	c.s8(0x2434, 0);
	c.s8(0x2435, 0);
	c.s8(0x2436, 0);
	c.s8(0x2437, 0);
	c.s8(0x2438, 0);
	c.s8(0x2439, 1);
	c.s8(0x243A, 0);
	c.s8(0x243B, 0);
	c.s8(0x243C, 0);
	c.s8(0x243F, 0);
	c.s8(0x2440, 0);
	c.s8(0x2441, 0);
	c.s8(0x2442, 0);
	c.s8(0x2443, 0);
	c.s8(0x2444, 0);
	c.s8(0x2445, 0);
	c.s8(0x2446, 0);
	c.s8(0x2447, 0);
	c.s8(0x2448, 0);
	c.s8(0x2449, 0);
	c.s8(0x244A, 0);
	c.s8(0x244B, 0);
	c.s8(0x244C, 0);
	c.s8(0x244D, 0);
	c.s8(0x244E, 0);
	c.s8(0x243E, 0);
	c.s8(0x244F, 0);
	c.s8(0x2450, 0);
	c.s8(0x2448, 0);
	c.s8(0x2451, 0);
	c.s8(0x2452, 0);
	c.s8(0x2453, 0);
	c.s8(0x2454, 0);
	c.s8(0x2455, 0);
	c.s8(0x2456, 0);
	c.s8(0x2457, 0);
	c.s8(0x2458, 0);
	c.s8(0x2459, 0);
	c.s8(0x245A, 0);
	c.s8(0x245B, 0);
	c.s8(0x245C, 1);
	c.s8(0x245D, 0);
	c.s8(0x245E, 0);
	c.s8(0x245F, 0);
	c.s8(0x2460, 0);
	c.s8(0x2461, 0);
	c.s8(0x2462, 0);
	c.s8(0x2463, 1);
	c.s8(0x2464, 0);
	c.s8(0x2465, 0);
	c.s8(0x2466, 0);
	c.s8(0x2467, 0);
	c.s8(0x2468, 0);
	c.s8(0x2469, 1);
	c.s8(0x246A, 1);
	c.s8(0x246B, 0);
	c.s8(0x246C, 1);
	c.s8(0x246D, 0);
	c.s8(0x246E, 0);
	c.s8(0x246F, 0);
	c.s8(0x2470, 0);
	c.s8(0x2471, 0);
	c.s8(0x2472, 0);
	c.s8(0x2473, 0);
	c.s8(0x2474, 0);
	c.s8(0x2475, 0);
	c.s8(0x2476, 0);
	c.s8(0x2477, 1);
	c.s8(0x2478, 0);
	c.s8(0x2479, 0);
	c.s8(0x247A, 1);
	c.s8(0x247B, 0);
	c.s8(0x247C, 0);
	c.s8(0x2484, 0);
	c.s8(0x247D, 0);
	c.s8(0x247E, 0);
	c.s8(0x247F, 0);
	c.s8(0x2480, 0);
	c.s8(0x2481, 0);
	c.s8(0x2482, 1);
	c.s8(0x2483, 0);
	c.s8(0x2485, 0);
	c.s8(0x2486, 0);
	c.s8(0x2487, 1);
	c.s8(0x2488, 0);
	c.s8(0x2489, 0);
	c.s8(0x248A, 0);
	c.s8(0x248B, 1);
	c.s8(0x248C, 0);
	c.s8(0x248D, 0);
	c.s8(0x248E, 0);
	c.s8(0x248F, 0);
	c.s8(0x2490, 0);
	c.s8(0x2491, 0);
	c.s8(0x2492, 0);
	c.s8(0x2493, 0);
	c.s8(0x2494, 0);
	c.s8(0x2495, 0);
	c.s8(0x2496, 0);
	c.s8(0x2497, 0);
	c.s8(0x2498, 1);
	c.s8(0x2499, 0);
	c.s8(0x249A, 0);
	c.s8(0x249B, 0);
	c.s8(0x249C, 0);
	c.s8(0x249D, 0);
	c.s8(0x249F, 0);
	c.s8(0x249E, 0);
	c.s8(0x24DB, 0);
	c.s8(0x24A0, 0);
	c.s8(0x24A1, 0);
	c.s8(0x24A2, 0);
	c.s8(0x24A3, 0);
	c.s8(0x24A4, 0);
	c.s8(0x24A5, 0);
	c.s8(0x24A6, 0);
	c.s8(0x24A7, 0);
	c.s8(0x24A8, 0);
	c.s8(0x24A9, 0);
	c.s8(0x24AA, 0);
	c.s8(0x24AB, 0);
	c.s8(0x24AC, 0);
	c.s8(0x24AD, 0);
	c.s8(0x24B3, 0);
	c.s8(0x24AE, 0);
	c.s8(0x24AF, 0);
	c.s8(0x24B0, 0);
	c.s8(0x24B1, 0);
	c.s8(0x24B2, 0);
	c.s8(0x24B4, 0);
	c.s8(0x24B5, 0);
	c.s8(0x24B6, 0);
	c.s8(0x24B7, 0);
	c.s8(0x24B8, 1);
	c.s8(0x24B9, 1);
	c.s8(0x24BA, 1);
	c.s8(0x24BB, 1);
	c.s8(0x24BC, 0);
	c.s8(0x24BD, 0);
	c.s8(0x24BE, 0);
	c.s8(0x24C4, 0);
	c.s8(0x24C5, 1);
	c.s8(0x24C6, 0);
	c.s8(0x24C7, 0);
	c.s8(0x24C8, 0);
	c.s8(0x24C9, 0);
	c.s16(0x24CA, 0x0);
	c.s16(0x24CC, 0x0);
	c.s8(0x24CE, 0);
	c.s8(0x24CF, 0);
	c.s8(0x24D0, 0);
	c.s8(0x24D1, 0);
	c.s8(0x24D2, 0);
	c.s8(0x24D3, 0);
	c.s8(0x24D4, 0);
	c.s8(0x24D5, 0);
	c.s8(0x24D6, 0);
	c.s8(0x24D7, 0);
	c.s8(0x24D8, 0);
	c.s8(0x24D9, 0);
	c.s8(0x24DA, 0);
	c.s8(0x24DC, 0);
	c.s8(0x24DD, 0);
	c.s8(0x24DE, 0);
	c.s8(0x24DF, 0);
	c.s8(0x24E0, 0);
	c.s8(0x24E1, 0);
	c.s8(0x24E2, 0);
	c.s8(0x24E3, 0);
	c.s8(0x24E4, 0);
	c.s8(0x24E5, 0);
	c.s8(0x24E6, 0);
	c.s8(0x24E7, 0);
	c.s8(0x24E8, 0);
	c.s8(0x24E9, 0);
	c.s8(0x24EA, 0);
	c.s8(0x24EB, 0);
	c.s8(0x24EC, 0);
	c.s8(0x24ED, 0);
	c.s8(0x24EE, 0);
	c.s8(0x24EF, 0);
	c.s8(0x24F0, 0);
	c.s8(0x24F1, 0);
	c.s8(0x24F2, 0);
	c.s8(0x24F3, 0);
	c.s8(0x24F4, 0);
	c.s8(0x24F5, 0);
	c.s8(0x24F6, 0);
	c.s8(0x24F7, 0);
	c.s8(0x24F8, 0);
	c.s8(0x24F9, 0);
	c.s8(0x24FA, 0);
	c.s8(0x24FB, 0);
	c.s8(0x24FC, 0);
	c.s8(0x24FD, 0);
	c.s8(0x24FE, 0);
	c.s8(0x24FF, 0);
	c.s8(0x2500, 0);
	c.s8(0x2501, 0);
	c.s8(0x2502, 0);
	c.s8(0x2503, 0);
	c.s8(0x2504, 0);
	c.s8(0x2505, 0);
	c.s8(0x2506, 0);
	c.s8(0x2507, 0);
	c.s8(0x2508, 0);
	c.s8(0x250A, 0);
	c.s8(0x250B, 0);
	c.s8(0x250C, 0);
	c.s8(0x250D, 0);
	c.s8(0x250E, 0);
	c.s8(0x250F, 0);
	c.s8(0x2510, 0);
	c.s8(0x2511, 0);
	c.s8(0x2512, 1);
	c.s8(0x2513, 0);
	c.s8(0x2514, 0);
	c.s8(0x2515, 1);
	c.s8(0x2516, 0);
	c.s8(0x2517, 0);
	c.s8(0x2518, 0);
	c.s8(0x2519, 0);
	c.s8(0x251A, 0);
	c.s8(0x251B, 0);
	c.s8(0x251C, 0);
	c.s8(0x251D, 0);
	c.s8(0x251E, 0);
	c.s8(0x251F, 0);
	c.s8(0x2520, 0);
	c.s8(0x2521, 0);
	c.s8(0x2522, 0);
	c.s8(0x2523, 0);
	c.s8(0x2524, 0);
	c.s8(0x2525, 0);
	c.s8(0x2526, 0);
	c.s8(0x2527, 0);
	c.s8(0x2528, 0);
	c.s8(0x2529, 0);
	c.s8(0x252A, 0);
	c.s8(0x252B, 0);
	c.s8(0x252C, 0);
	c.s8(0x252D, 0);
	c.s8(0x252E, 0);
	c.s8(0x252F, 0);
	c.s8(0x2530, 0);
	c.s8(0x2531, 0);
	c.s8(0x2532, 0);
	c.s8(0x2533, 0);
	c.s8(0x2534, 0);
	c.s8(0x2535, 0);
	c.s8(0x2536, 0);
	c.s8(0x2537, 1);
	c.s8(0x2538, 0);
	c.s8(0x2539, 0);
	c.s8(0x253A, 0);
	c.s8(0x253B, 0);
	c.s8(0x253C, 0);
	c.s8(0x253D, 0);
	c.s8(0x253E, 0);
	c.s8(0x253F, 0);
	c.s8(0x2540, 0);
	c.s8(0x2541, 0);
	c.s8(0x2542, 0);
	c.s8(0x2543, 0);
	c.s8(0x2544, 0);
	c.s8(0x2545, 0);
	c.s8(0x2546, 0);
	c.s8(0x254B, 0);
	c.s8(0x254C, 1);
	c.s8(0x254D, 0);
	c.s8(0x2547, 0);
	c.s8(0x2548, 0);
	c.s8(0x2549, 0);
	c.s8(0x254A, 0);
	c.s8(0x254E, 0);
	c.s8(0x254F, 0);
	c.s8(0x2550, 0);
	c.s8(0x2551, 0);
	c.s8(0x2552, 0);
	c.s8(0x2553, 0);
	c.s8(0x2554, 0);
	c.s8(0x2555, 0);
	c.s8(0x2556, 0);
	c.s8(0x2557, 0);
	c.s8(0x2558, 0);
	c.s8(0x2559, 0);
	c.s8(0x255A, 0);
	c.s8(0x255B, 0);
	c.s8(0x255C, 0);
	c.s8(0x255D, 0);
	c.s8(0x255E, 0);
	c.s8(0x255F, 0);
	c.s8(0x2560, 0);
	c.s8(0x2561, 0);
	c.s8(0x2562, 0);
	c.s8(0x2563, 0);
	c.s8(0x2564, 0);
	c.s8(0x2565, 0);
	c.s8(0x2566, 0);
	c.s8(0x2567, 0);
	c.s8(0x2568, 0);
	c.s8(0x256E, 1);
	c.s8(0x256F, 3);
	c.s8(0x2570, 4);
	c.s8(0x2571, 2);
	c.s8(0x2572, 1);
	c.s8(0x2573, 3);
	c.s8(0x2574, 4);
	c.s8(0x2575, 3);
	c.s8(0x2576, 2);
	c.s8(0x2577, 1);
	c.s8(0x2578, 4);
	c.s8(0x2579, 3);
	c.s8(0x257A, 1);
	c.s8(0x257B, 0);
	c.s8(0x257C, 1);
	c.s8(0x257D, 0);
	c.s8(0x257E, 0);
	c.s8(0x257F, 0);
	c.s8(0x2580, 1);
	c.s8(0x2581, 0);
	c.s8(0x2582, 0);
	c.s8(0x2583, 1);
	c.s8(0x2584, 0);
	c.s8(0x2586, 0);
	c.s8(0x2587, 0);
	c.s8(0x2588, 0);
	c.s8(0x2589, 1);
	c.s8(0x258A, 1);
	c.s8(0x258B, 0);
	c.s8(0x258C, 0);
	c.s8(0x258D, 0);
	c.s8(0x258E, 0);
	c.s8(0x258F, 0);
	c.s8(0x2590, 0);
	c.s8(0x2591, 0);
	c.s8(0x2592, 1);
	c.s8(0x2593, 0);
	c.s8(0x2594, 0);
	c.s8(0x2595, 0);
	c.s8(0x2596, 0);
	c.s8(0x2597, 0);
	c.s8(0x2598, 0);
	c.s8(0x2599, 0);
	c.s8(0x259A, 0);
	c.s8(0xFBBA, 0);
	c.s8(0x259B, 1);
	c.s8(0x259C, 1);
	c.s8(0x259D, 0);
	c.s8(0x259E, 0);
	c.s8(0x259F, 0);
	c.s8(0x256B, 1);
	c.s8(0x25A0, 0);
	c.s8(0x25A1, 0);
	c.s8(0x25A2, 0);
	c.s8(0x25A3, 0);
	c.s8(0x25A4, 0);
	c.s8(0x25A5, 0);
	c.s8(0x25A6, 0);
	c.s8(0x25A7, 0);
	c.s8(0x25A8, 0);
	c.s8(0x25A9, 0);
	c.s8(0x25AA, 0);
	c.s8(0x25AB, 0);
	c.s8(0x25AC, 0);
	c.s8(0x25AD, 0);
	c.s8(0x25AE, 0);
	c.s8(0x25AF, 1);
	c.s8(0x25B0, 1);
	c.s8(0x25B1, 1);
	c.s8(0x25B2, 0);
	c.s8(0x25B3, 0);
	c.s8(0x25B4, 0);
	c.s8(0x25B5, 0);
	c.s8(0x25B6, 0);
	c.s8(0x25B7, 1);
	c.s8(0x25B8, 0);
	c.s8(0x25B9, 0);
	c.s8(0x25BA, 1);
	c.s8(0x25BB, 0);
	c.s8(0x25BC, 0);
	c.s8(0x25BD, 0);
	c.s8(0x25BE, 0);
	c.s8(0x25BF, 0);
	c.s8(0x25C0, 0);
	c.s8(0x25C1, 0);
	c.s8(0x25C2, 0);
	c.s8(0x25C3, 0);
	c.s8(0x25C4, 0);
	c.s8(0x25C5, 0);
	c.s8(0x25C6, 0);
	c.s8(0x25C7, 0);
	c.s8(0x25C8, 0);
	c.s8(0x25C9, 0);
	c.s8(0x25CA, 0);
	c.s8(0x25CB, 0);
	c.s8(0x25CC, 0);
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
	c.s16(0xE4DA, 0x83);
	c.s16(0xE4DC, 0x0);
	c.s16(0xE4DE, 0x1000);
	c.s16(0xE4E0, 0x9A82);
	c.s16(0xE4E2, 0x9999);
	c.s16(0xE4E4, 0x7999);
	c.s16(0xE4E6, 0xA82);
	c.s16(0xE4E8, 0xA3D7);
	c.s16(0xE4EA, 0x5D70);
	c.s16(0xE4EC, 0x9A82);
	c.s16(0xE4EE, 0x9999);
	c.s16(0xE4F0, 0x3999);
	c.s16(0xE4F2, 0x1482);
	c.s16(0xE4F4, 0x47AE);
	c.s16(0xE4F6, 0x1AE1);
	c.s16(0xE4F8, 0x3381);
	c.s16(0xE4FA, 0x3333);
	c.s16(0xE4FC, 0x7333);
	c.s16(0xE4FE, 0x3D81);
	c.s16(0xE500, 0xD70A);
	c.s16(0xE502, 0x30A3);
	c.s16(0xE504, 0x5280);
	c.s16(0xE506, 0x1EB8);
	c.s16(0xE508, 0x6B85);
	c.s16(0xE4AA, 0x6681);
	c.s16(0xE4AC, 0x6666);
	c.s16(0xE4AE, 0x6666);
	c.s16(0xE4B0, 0x5281);
	c.s16(0xE4B2, 0x1EB8);
	c.s16(0xE4B4, 0x4B85);
	c.s16(0xE4B6, 0x3D81);
	c.s16(0xE4B8, 0xD70A);
	c.s16(0xE4BA, 0x30A3);
	c.s16(0xE4BC, 0xA481);
	c.s16(0xE4BE, 0x3D70);
	c.s16(0xE4C0, 0x170A);
	c.s16(0xE4C2, 0x1F80);
	c.s16(0xE4C4, 0xEB85);
	c.s16(0xE4C6, 0x7851);
	c.s16(0xE4C8, 0xF680);
	c.s16(0xE4CA, 0x5C28);
	c.s16(0xE4CC, 0x428F);
	c.s16(0xE4CE, 0xCD80);
	c.s16(0xE4D0, 0xCCCC);
	c.s16(0xE4D2, 0xCCC);
	c.s16(0xE4D4, 0x337F);
	c.s16(0xE4D6, 0x3333);
	c.s16(0xE4D8, 0x3333);
	c.s16(0xE50A, 0x6681);
	c.s16(0xE50C, 0x6666);
	c.s16(0xE50E, 0x6666);
	c.s16(0xE510, 0x5281);
	c.s16(0xE512, 0x1EB8);
	c.s16(0xE514, 0x4B85);
	c.s16(0xE516, 0x3D81);
	c.s16(0xE518, 0xD70A);
	c.s16(0xE51A, 0x30A3);
	c.s16(0xE51C, 0xA481);
	c.s16(0xE51E, 0x3D70);
	c.s16(0xE520, 0x170A);
	c.s16(0xE522, 0x1F80);
	c.s16(0xE524, 0xEB85);
	c.s16(0xE526, 0x7851);
	c.s16(0xE528, 0xF680);
	c.s16(0xE52A, 0x5C28);
	c.s16(0xE52C, 0x428F);
	c.s16(0xE52E, 0xCD80);
	c.s16(0xE530, 0xCCCC);
	c.s16(0xE532, 0xCCC);
	c.s16(0xE534, 0x337F);
	c.s16(0xE536, 0x3333);
	c.s16(0xE538, 0x3333);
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
	c.s8(0xC43D, 1);
	c.s8(0xC43E, 0);
	c.s8(0xC443, 0);
	c.s8(0xC43F, 0);
	c.s8(0xC444, 0);
	c.s8(0xC440, 0);
	c.s8(0xC445, 0);
	c.s8(0xC441, 0);
	c.s8(0xC446, 0);
	c.s8(0xC442, 0);
	c.s8(0xC447, 0);
	c.s8(0xC448, 0);
	c.s8(0xC449, 0);
	c.s8(0xC44A, 0);
	c.s8(0xC44B, 0);
	c.s8(0xC44C, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1181)).p(c.ds(0xC451)).w(0x14)); // SYS_StrStore "Masterkey"
	c.s8(0xC466, 1);
	c.s8(0xC467, 1);
	c.s8(0xC46C, 0);
	c.s8(0xC468, 2);
	c.s8(0xC46D, 1);
	c.s8(0xC469, 0);
	c.s8(0xC46E, 0);
	c.s8(0xC46A, 0);
	c.s8(0xC46F, 0);
	c.s8(0xC46B, 0);
	c.s8(0xC470, 0);
	c.s8(0xC471, 0);
	c.s8(0xC472, 0);
	c.s8(0xC473, 0);
	c.s8(0xC474, 0);
	c.s8(0xC475, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x118B)).p(c.ds(0xC47A)).w(0x14)); // SYS_StrStore "Sauerstoffpatrone"
	c.s8(0xC48F, 1);
	c.s8(0xC490, 1);
	c.s8(0xC495, 0);
	c.s8(0xC491, 2);
	c.s8(0xC496, 1);
	c.s8(0xC492, 0);
	c.s8(0xC497, 0);
	c.s8(0xC493, 0);
	c.s8(0xC498, 0);
	c.s8(0xC494, 0);
	c.s8(0xC499, 0);
	c.s8(0xC49A, 0);
	c.s8(0xC49B, 0);
	c.s8(0xC49C, 0);
	c.s8(0xC49D, 0);
	c.s8(0xC49E, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x119D)).p(c.ds(0xC4A3)).w(0x14)); // SYS_StrStore "Atemmaske"
	c.s8(0xC4B8, 1);
	c.s8(0xC4B9, 1);
	c.s8(0xC4BE, 0);
	c.s8(0xC4BA, 5);
	c.s8(0xC4BF, 0);
	c.s8(0xC4BB, 0);
	c.s8(0xC4C0, 0);
	c.s8(0xC4BC, 0);
	c.s8(0xC4C1, 0);
	c.s8(0xC4BD, 0);
	c.s8(0xC4C2, 0);
	c.s8(0xC4C3, 0);
	c.s8(0xC4C4, 0);
	c.s8(0xC4C5, 0);
	c.s8(0xC4C6, 0);
	c.s8(0xC4C7, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x11A7)).p(c.ds(0xC4CC)).w(0x14)); // SYS_StrStore "Kasten"
	c.s8(0xC4E1, 1);
	c.s8(0xC4E2, 1);
	c.s8(0xC4E7, 0);
	c.s8(0xC4E3, 2);
	c.s8(0xC4E8, 0);
	c.s8(0xC4E4, 0);
	c.s8(0xC4E9, 0);
	c.s8(0xC4E5, 0);
	c.s8(0xC4EA, 0);
	c.s8(0xC4E6, 0);
	c.s8(0xC4EB, 0);
	c.s8(0xC4EC, 0);
	c.s8(0xC4ED, 0);
	c.s8(0xC4EE, 0);
	c.s8(0xC4EF, 0);
	c.s8(0xC4F0, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x11AE)).p(c.ds(0xC4F5)).w(0x14)); // SYS_StrStore "Batterie"
	c.s8(0xC50A, 1);
	c.s8(0xC50B, 1);
	c.s8(0xC510, 0);
	c.s8(0xC50C, 17);
	c.s8(0xC511, 1);
	c.s8(0xC50D, 2);
	c.s8(0xC512, 1);
	c.s8(0xC50E, 0);
	c.s8(0xC513, 0);
	c.s8(0xC50F, 0);
	c.s8(0xC514, 0);
	c.s8(0xC515, 0);
	c.s8(0xC516, 0);
	c.s8(0xC517, 0);
	c.s8(0xC518, 0);
	c.s8(0xC519, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x11B7)).p(c.ds(0xC51E)).w(0x14)); // SYS_StrStore "Klotz"
	c.s8(0xC533, 1);
	c.s8(0xC534, 1);
	c.s8(0xC539, 0);
	c.s8(0xC535, 0);
	c.s8(0xC53A, 0);
	c.s8(0xC536, 0);
	c.s8(0xC53B, 0);
	c.s8(0xC537, 0);
	c.s8(0xC53C, 0);
	c.s8(0xC538, 0);
	c.s8(0xC53D, 0);
	c.s8(0xC53E, 0);
	c.s8(0xC53F, 0);
	c.s8(0xC540, 0);
	c.s8(0xC541, 0);
	c.s8(0xC542, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x11BD)).p(c.ds(0xC547)).w(0x14)); // SYS_StrStore "Blume"
	c.s8(0xC55C, 1);
	c.s8(0xC55D, 1);
	c.s8(0xC562, 0);
	c.s8(0xC55E, 0);
	c.s8(0xC563, 0);
	c.s8(0xC55F, 0);
	c.s8(0xC564, 0);
	c.s8(0xC560, 0);
	c.s8(0xC565, 0);
	c.s8(0xC561, 0);
	c.s8(0xC566, 0);
	c.s8(0xC567, 0);
	c.s8(0xC568, 0);
	c.s8(0xC569, 0);
	c.s8(0xC56A, 0);
	c.s8(0xC56B, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x11C3)).p(c.ds(0xC570)).w(0x14)); // SYS_StrStore "Latte"
	c.s8(0xC585, 1);
	c.s8(0xC586, 1);
	c.s8(0xC58B, 0);
	c.s8(0xC587, 2);
	c.s8(0xC58C, 2);
	c.s8(0xC588, 0);
	c.s8(0xC58D, 0);
	c.s8(0xC589, 0);
	c.s8(0xC58E, 0);
	c.s8(0xC58A, 0);
	c.s8(0xC58F, 0);
	c.s8(0xC590, 0);
	c.s8(0xC591, 0);
	c.s8(0xC592, 0);
	c.s8(0xC593, 0);
	c.s8(0xC594, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x11C9)).p(c.ds(0xC599)).w(0x14)); // SYS_StrStore "Blechnapf"
	c.s8(0xC5AE, 1);
	c.s8(0xC5AF, 1);
	c.s8(0xC5B4, 0);
	c.s8(0xC5B0, 17);
	c.s8(0xC5B5, 1);
	c.s8(0xC5B1, 26);
	c.s8(0xC5B6, 1);
	c.s8(0xC5B2, 35);
	c.s8(0xC5B7, 0);
	c.s8(0xC5B3, 0);
	c.s8(0xC5B8, 0);
	c.s8(0xC5B9, 0);
	c.s8(0xC5BA, 0);
	c.s8(0xC5BB, 0);
	c.s8(0xC5BC, 0);
	c.s8(0xC5BD, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x11D3)).p(c.ds(0xC5C2)).w(0x14)); // SYS_StrStore "Hauptschlüssel"
	c.s8(0xC5D7, 1);
	c.s8(0xC5D8, 1);
	c.s8(0xC5DD, 0);
	c.s8(0xC5D9, 2);
	c.s8(0xC5DE, 1);
	c.s8(0xC5DA, 0);
	c.s8(0xC5DF, 0);
	c.s8(0xC5DB, 0);
	c.s8(0xC5E0, 0);
	c.s8(0xC5DC, 0);
	c.s8(0xC5E1, 0);
	c.s8(0xC5E2, 0);
	c.s8(0xC5E3, 0);
	c.s8(0xC5E4, 0);
	c.s8(0xC5E5, 0);
	c.s8(0xC5E6, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x119D)).p(c.ds(0xC5EB)).w(0x14)); // SYS_StrStore "Atemmaske"
	c.s8(0xC600, 1);
	c.s8(0xC601, 1);
	c.s8(0xC606, 0);
	c.s8(0xC602, 5);
	c.s8(0xC607, 0);
	c.s8(0xC603, 0);
	c.s8(0xC608, 0);
	c.s8(0xC604, 0);
	c.s8(0xC609, 0);
	c.s8(0xC605, 0);
	c.s8(0xC60A, 0);
	c.s8(0xC60B, 0);
	c.s8(0xC60C, 0);
	c.s8(0xC60D, 0);
	c.s8(0xC60E, 0);
	c.s8(0xC60F, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x11C9)).p(c.ds(0xC614)).w(0x14)); // SYS_StrStore "Blechnapf"
	c.s8(0xC629, 1);
	c.s8(0xC62A, 1);
	c.s8(0xC62F, 0);
	c.s8(0xC62B, 2);
	c.s8(0xC630, 2);
	c.s8(0xC62C, 0);
	c.s8(0xC631, 0);
	c.s8(0xC62D, 0);
	c.s8(0xC632, 0);
	c.s8(0xC62E, 0);
	c.s8(0xC633, 0);
	c.s8(0xC634, 0);
	c.s8(0xC635, 0);
	c.s8(0xC636, 0);
	c.s8(0xC637, 0);
	c.s8(0xC638, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x11E2)).p(c.ds(0xC63D)).w(0x14)); // SYS_StrStore "Brei"
	c.s8(0xC652, 1);
	c.s8(0xC653, 1);
	c.s8(0xC658, 0);
	c.s8(0xC654, 2);
	c.s8(0xC659, 1);
	c.s8(0xC655, 0);
	c.s8(0xC65A, 0);
	c.s8(0xC656, 0);
	c.s8(0xC65B, 0);
	c.s8(0xC657, 0);
	c.s8(0xC65C, 0);
	c.s8(0xC65D, 0);
	c.s8(0xC65E, 0);
	c.s8(0xC65F, 0);
	c.s8(0xC660, 0);
	c.s8(0xC661, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x11E7)).p(c.ds(0xC666)).w(0x14)); // SYS_StrStore "Löffel"
	c.s8(0xC67B, 1);
	c.s8(0xC67C, 1);
	c.s8(0xC681, 0);
	c.s8(0xC67D, 2);
	c.s8(0xC682, 4);
	c.s8(0xC67E, 21);
	c.s8(0xC683, 1);
	c.s8(0xC67F, 0);
	c.s8(0xC684, 0);
	c.s8(0xC680, 0);
	c.s8(0xC685, 0);
	c.s8(0xC686, 0);
	c.s8(0xC687, 0);
	c.s8(0xC688, 0);
	c.s8(0xC689, 0);
	c.s8(0xC68A, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x11EE)).p(c.ds(0xC68F)).w(0x14)); // SYS_StrStore "Buch"
	c.s8(0xC6A4, 1);
	c.s8(0xC6A5, 1);
	c.s8(0xC6AA, 0);
	c.s8(0xC6A6, 0);
	c.s8(0xC6AB, 0);
	c.s8(0xC6A7, 0);
	c.s8(0xC6AC, 0);
	c.s8(0xC6A8, 0);
	c.s8(0xC6AD, 0);
	c.s8(0xC6A9, 0);
	c.s8(0xC6AE, 0);
	c.s8(0xC6AF, 0);
	c.s8(0xC6B0, 0);
	c.s8(0xC6B1, 0);
	c.s8(0xC6B2, 0);
	c.s8(0xC6B3, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x11F3)).p(c.ds(0xC6B8)).w(0x14)); // SYS_StrStore "Breilatte"
	c.s8(0xC6CD, 1);
	c.s8(0xC6CE, 1);
	c.s8(0xC6D3, 0);
	c.s8(0xC6CF, 2);
	c.s8(0xC6D4, 2);
	c.s8(0xC6D0, 0);
	c.s8(0xC6D5, 0);
	c.s8(0xC6D1, 0);
	c.s8(0xC6D6, 0);
	c.s8(0xC6D2, 0);
	c.s8(0xC6D7, 0);
	c.s8(0xC6D8, 0);
	c.s8(0xC6D9, 0);
	c.s8(0xC6DA, 0);
	c.s8(0xC6DB, 0);
	c.s8(0xC6DC, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x11FD)).p(c.ds(0xC6E1)).w(0x14)); // SYS_StrStore "Passierschein"
	c.s8(0xC6F6, 1);
	c.s8(0xC6F7, 1);
	c.s8(0xC6FC, 0);
	c.s8(0xC6F8, 2);
	c.s8(0xC6FD, 2);
	c.s8(0xC6F9, 0);
	c.s8(0xC6FE, 0);
	c.s8(0xC6FA, 0);
	c.s8(0xC6FF, 0);
	c.s8(0xC6FB, 0);
	c.s8(0xC700, 0);
	c.s8(0xC701, 0);
	c.s8(0xC702, 0);
	c.s8(0xC703, 0);
	c.s8(0xC704, 0);
	c.s8(0xC705, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x120B)).p(c.ds(0xC70A)).w(0x14)); // SYS_StrStore "Polizeiabzeichen"
	c.s8(0xC71F, 1);
	c.s8(0xC720, 1);
	c.s8(0xC725, 0);
	c.s8(0xC721, 0);
	c.s8(0xC726, 0);
	c.s8(0xC722, 0);
	c.s8(0xC727, 0);
	c.s8(0xC723, 0);
	c.s8(0xC728, 0);
	c.s8(0xC724, 0);
	c.s8(0xC729, 0);
	c.s8(0xC72A, 0);
	c.s8(0xC72B, 0);
	c.s8(0xC72C, 0);
	c.s8(0xC72D, 0);
	c.s8(0xC72E, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x121C)).p(c.ds(0xC733)).w(0x14)); // SYS_StrStore "Golaanuß"
	c.s8(0xC748, 1);
	c.s8(0xC749, 1);
	c.s8(0xC74E, 0);
	c.s8(0xC74A, 2);
	c.s8(0xC74F, 2);
	c.s8(0xC74B, 0);
	c.s8(0xC750, 0);
	c.s8(0xC74C, 0);
	c.s8(0xC751, 0);
	c.s8(0xC74D, 0);
	c.s8(0xC752, 0);
	c.s8(0xC753, 0);
	c.s8(0xC754, 0);
	c.s8(0xC755, 0);
	c.s8(0xC756, 0);
	c.s8(0xC757, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1225)).p(c.ds(0xC75C)).w(0x14)); // SYS_StrStore "Golaanüsse"
	c.s8(0xC771, 1);
	c.s8(0xC772, 1);
	c.s8(0xC777, 0);
	c.s8(0xC773, 2);
	c.s8(0xC778, 0);
	c.s8(0xC774, 0);
	c.s8(0xC779, 0);
	c.s8(0xC775, 0);
	c.s8(0xC77A, 0);
	c.s8(0xC776, 0);
	c.s8(0xC77B, 0);
	c.s8(0xC77C, 0);
	c.s8(0xC77D, 0);
	c.s8(0xC77E, 0);
	c.s8(0xC77F, 0);
	c.s8(0xC780, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1230)).p(c.ds(0xC785)).w(0x14)); // SYS_StrStore "Handschuh"
	c.s8(0xC79A, 1);
	c.s8(0xC79B, 1);
	c.s8(0xC7A0, 0);
	c.s8(0xC79C, 2);
	c.s8(0xC7A1, 2);
	c.s8(0xC79D, 0);
	c.s8(0xC7A2, 0);
	c.s8(0xC79E, 0);
	c.s8(0xC7A3, 0);
	c.s8(0xC79F, 0);
	c.s8(0xC7A4, 0);
	c.s8(0xC7A5, 0);
	c.s8(0xC7A6, 0);
	c.s8(0xC7A7, 0);
	c.s8(0xC7A8, 0);
	c.s8(0xC7A9, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x123A)).p(c.ds(0xC7AE)).w(0x14)); // SYS_StrStore "Messer"
	c.s8(0xC7C3, 1);
	c.s8(0xC7C4, 1);
	c.s8(0xC7C9, 0);
	c.s8(0xC7C5, 2);
	c.s8(0xC7CA, 2);
	c.s8(0xC7C6, 0);
	c.s8(0xC7CB, 0);
	c.s8(0xC7C7, 0);
	c.s8(0xC7CC, 0);
	c.s8(0xC7C8, 0);
	c.s8(0xC7CD, 0);
	c.s8(0xC7CE, 0);
	c.s8(0xC7CF, 0);
	c.s8(0xC7D0, 0);
	c.s8(0xC7D1, 0);
	c.s8(0xC7D2, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1241)).p(c.ds(0xC7D7)).w(0x14)); // SYS_StrStore "Dorn"
	c.s8(0xC7EC, 1);
	c.s8(0xC7ED, 1);
	c.s8(0xC7F2, 0);
	c.s8(0xC7EE, 2);
	c.s8(0xC7F3, 2);
	c.s8(0xC7EF, 0);
	c.s8(0xC7F4, 0);
	c.s8(0xC7F0, 0);
	c.s8(0xC7F5, 0);
	c.s8(0xC7F1, 0);
	c.s8(0xC7F6, 0);
	c.s8(0xC7F7, 0);
	c.s8(0xC7F8, 0);
	c.s8(0xC7F9, 0);
	c.s8(0xC7FA, 0);
	c.s8(0xC7FB, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1246)).p(c.ds(0xC800)).w(0x14)); // SYS_StrStore "Drachenfeuer"
	c.s8(0xC815, 1);
	c.s8(0xC816, 1);
	c.s8(0xC81B, 0);
	c.s8(0xC817, 2);
	c.s8(0xC81C, 0);
	c.s8(0xC818, 17);
	c.s8(0xC81D, 0);
	c.s8(0xC819, 0);
	c.s8(0xC81E, 0);
	c.s8(0xC81A, 0);
	c.s8(0xC81F, 0);
	c.s8(0xC820, 0);
	c.s8(0xC821, 0);
	c.s8(0xC822, 0);
	c.s8(0xC823, 0);
	c.s8(0xC824, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1253)).p(c.ds(0xC829)).w(0x14)); // SYS_StrStore "Stinkpilz"
	c.s8(0xC83E, 1);
	c.s8(0xC83F, 1);
	c.s8(0xC844, 0);
	c.s8(0xC840, 17);
	c.s8(0xC845, 1);
	c.s8(0xC841, 0);
	c.s8(0xC846, 0);
	c.s8(0xC842, 0);
	c.s8(0xC847, 0);
	c.s8(0xC843, 0);
	c.s8(0xC848, 0);
	c.s8(0xC849, 0);
	c.s8(0xC84A, 0);
	c.s8(0xC84B, 0);
	c.s8(0xC84C, 0);
	c.s8(0xC84D, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x121C)).p(c.ds(0xC852)).w(0x14)); // SYS_StrStore "Golaanuß"
	c.s8(0xC867, 1);
	c.s8(0xC868, 1);
	c.s8(0xC86D, 0);
	c.s8(0xC869, 2);
	c.s8(0xC86E, 2);
	c.s8(0xC86A, 0);
	c.s8(0xC86F, 0);
	c.s8(0xC86B, 0);
	c.s8(0xC870, 0);
	c.s8(0xC86C, 0);
	c.s8(0xC871, 0);
	c.s8(0xC872, 0);
	c.s8(0xC873, 0);
	c.s8(0xC874, 0);
	c.s8(0xC875, 0);
	c.s8(0xC876, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x125D)).p(c.ds(0xC87B)).w(0x14)); // SYS_StrStore "Ausrüstung"
	c.s8(0xC890, 1);
	c.s8(0xC891, 1);
	c.s8(0xC896, 0);
	c.s8(0xC892, 2);
	c.s8(0xC897, 2);
	c.s8(0xC893, 0);
	c.s8(0xC898, 0);
	c.s8(0xC894, 0);
	c.s8(0xC899, 0);
	c.s8(0xC895, 0);
	c.s8(0xC89A, 0);
	c.s8(0xC89B, 0);
	c.s8(0xC89C, 0);
	c.s8(0xC89D, 0);
	c.s8(0xC89E, 0);
	c.s8(0xC89F, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1268)).p(c.ds(0xC8A4)).w(0x14)); // SYS_StrStore "Geldbörse"
	c.s8(0xC8B9, 1);
	c.s8(0xC8BA, 1);
	c.s8(0xC8BF, 0);
	c.s8(0xC8BB, 0);
	c.s8(0xC8C0, 0);
	c.s8(0xC8BC, 0);
	c.s8(0xC8C1, 0);
	c.s8(0xC8BD, 0);
	c.s8(0xC8C2, 0);
	c.s8(0xC8BE, 0);
	c.s8(0xC8C3, 0);
	c.s8(0xC8C4, 0);
	c.s8(0xC8C5, 0);
	c.s8(0xC8C6, 0);
	c.s8(0xC8C7, 0);
	c.s8(0xC8C8, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1272)).p(c.ds(0xC8CD)).w(0x14)); // SYS_StrStore "Geld"
	c.s8(0xC8E2, 1);
	c.s8(0xC8E3, 0);
	c.s8(0xC8E8, 0);
	c.s8(0xC8E4, 0);
	c.s8(0xC8E9, 0);
	c.s8(0xC8E5, 0);
	c.s8(0xC8EA, 0);
	c.s8(0xC8E6, 0);
	c.s8(0xC8EB, 0);
	c.s8(0xC8E7, 0);
	c.s8(0xC8EC, 0);
	c.s8(0xC8ED, 0);
	c.s8(0xC8EE, 0);
	c.s8(0xC8EF, 0);
	c.s8(0xC8F0, 0);
	c.s8(0xC8F1, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1277)).p(c.ds(0xC8F6)).w(0x14)); // SYS_StrStore "Eintrittskarte"
	c.s8(0xC90B, 1);
	c.s8(0xC90C, 1);
	c.s8(0xC911, 0);
	c.s8(0xC90D, 0);
	c.s8(0xC912, 0);
	c.s8(0xC90E, 0);
	c.s8(0xC913, 0);
	c.s8(0xC90F, 0);
	c.s8(0xC914, 0);
	c.s8(0xC910, 0);
	c.s8(0xC915, 0);
	c.s8(0xC916, 0);
	c.s8(0xC917, 0);
	c.s8(0xC918, 0);
	c.s8(0xC919, 0);
	c.s8(0xC91A, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1286)).p(c.ds(0xC91F)).w(0x14)); // SYS_StrStore "Torte"
	c.s8(0xC934, 1);
	c.s8(0xC935, 1);
	c.s8(0xC93A, 0);
	c.s8(0xC936, 0);
	c.s8(0xC93B, 0);
	c.s8(0xC937, 0);
	c.s8(0xC93C, 0);
	c.s8(0xC938, 0);
	c.s8(0xC93D, 0);
	c.s8(0xC939, 0);
	c.s8(0xC93E, 0);
	c.s8(0xC93F, 0);
	c.s8(0xC940, 0);
	c.s8(0xC941, 0);
	c.s8(0xC942, 0);
	c.s8(0xC943, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1286)).p(c.ds(0xC948)).w(0x14)); // SYS_StrStore "Torte"
	c.s8(0xC95D, 1);
	c.s8(0xC95E, 1);
	c.s8(0xC963, 0);
	c.s8(0xC95F, 0);
	c.s8(0xC964, 0);
	c.s8(0xC960, 0);
	c.s8(0xC965, 0);
	c.s8(0xC961, 0);
	c.s8(0xC966, 0);
	c.s8(0xC962, 0);
	c.s8(0xC967, 0);
	c.s8(0xC968, 0);
	c.s8(0xC969, 0);
	c.s8(0xC96A, 0);
	c.s8(0xC96B, 0);
	c.s8(0xC96C, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x128C)).p(c.ds(0xC971)).w(0x14)); // SYS_StrStore "Bierdose"
	c.s8(0xC986, 1);
	c.s8(0xC987, 1);
	c.s8(0xC98C, 0);
	c.s8(0xC988, 0);
	c.s8(0xC98D, 0);
	c.s8(0xC989, 0);
	c.s8(0xC98E, 0);
	c.s8(0xC98A, 0);
	c.s8(0xC98F, 0);
	c.s8(0xC98B, 0);
	c.s8(0xC990, 0);
	c.s8(0xC991, 0);
	c.s8(0xC992, 0);
	c.s8(0xC993, 0);
	c.s8(0xC994, 0);
	c.s8(0xC995, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1295)).p(c.ds(0xC99A)).w(0x14)); // SYS_StrStore "Päckchen"
	c.s8(0xC9AF, 1);
	c.s8(0xC9B0, 1);
	c.s8(0xC9B5, 0);
	c.s8(0xC9B1, 0);
	c.s8(0xC9B6, 0);
	c.s8(0xC9B2, 0);
	c.s8(0xC9B7, 0);
	c.s8(0xC9B3, 0);
	c.s8(0xC9B8, 0);
	c.s8(0xC9B4, 0);
	c.s8(0xC9B9, 0);
	c.s8(0xC9BA, 0);
	c.s8(0xC9BB, 0);
	c.s8(0xC9BC, 0);
	c.s8(0xC9BD, 0);
	c.s8(0xC9BE, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x129E)).p(c.ds(0xC9C3)).w(0x14)); // SYS_StrStore "Karte NO"
	c.s8(0xC9D8, 1);
	c.s8(0xC9D9, 1);
	c.s8(0xC9DE, 0);
	c.s8(0xC9DA, 0);
	c.s8(0xC9DF, 0);
	c.s8(0xC9DB, 0);
	c.s8(0xC9E0, 0);
	c.s8(0xC9DC, 0);
	c.s8(0xC9E1, 0);
	c.s8(0xC9DD, 0);
	c.s8(0xC9E2, 0);
	c.s8(0xC9E3, 0);
	c.s8(0xC9E4, 0);
	c.s8(0xC9E5, 0);
	c.s8(0xC9E6, 0);
	c.s8(0xC9E7, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x12A7)).p(c.ds(0xC9EC)).w(0x14)); // SYS_StrStore "Karte NW"
	c.s8(0xCA01, 1);
	c.s8(0xCA02, 1);
	c.s8(0xCA07, 0);
	c.s8(0xCA03, 0);
	c.s8(0xCA08, 0);
	c.s8(0xCA04, 0);
	c.s8(0xCA09, 0);
	c.s8(0xCA05, 0);
	c.s8(0xCA0A, 0);
	c.s8(0xCA06, 0);
	c.s8(0xCA0B, 0);
	c.s8(0xCA0C, 0);
	c.s8(0xCA0D, 0);
	c.s8(0xCA0E, 0);
	c.s8(0xCA0F, 0);
	c.s8(0xCA10, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x12B0)).p(c.ds(0xCA15)).w(0x14)); // SYS_StrStore "Karte SO"
	c.s8(0xCA2A, 1);
	c.s8(0xCA2B, 1);
	c.s8(0xCA30, 0);
	c.s8(0xCA2C, 0);
	c.s8(0xCA31, 0);
	c.s8(0xCA2D, 0);
	c.s8(0xCA32, 0);
	c.s8(0xCA2E, 0);
	c.s8(0xCA33, 0);
	c.s8(0xCA2F, 0);
	c.s8(0xCA34, 0);
	c.s8(0xCA35, 0);
	c.s8(0xCA36, 0);
	c.s8(0xCA37, 0);
	c.s8(0xCA38, 0);
	c.s8(0xCA39, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x12B9)).p(c.ds(0xCA3E)).w(0x14)); // SYS_StrStore "Karte SW"
	c.s8(0xCA53, 1);
	c.s8(0xCA54, 1);
	c.s8(0xCA59, 0);
	c.s8(0xCA55, 0);
	c.s8(0xCA5A, 0);
	c.s8(0xCA56, 0);
	c.s8(0xCA5B, 0);
	c.s8(0xCA57, 0);
	c.s8(0xCA5C, 0);
	c.s8(0xCA58, 0);
	c.s8(0xCA5D, 0);
	c.s8(0xCA5E, 0);
	c.s8(0xCA5F, 0);
	c.s8(0xCA60, 0);
	c.s8(0xCA61, 0);
	c.s8(0xCA62, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x12C2)).p(c.ds(0xCA67)).w(0x14)); // SYS_StrStore "Schale"
	c.s8(0xCA7C, 1);
	c.s8(0xCA7D, 1);
	c.s8(0xCA82, 0);
	c.s8(0xCA7E, 0);
	c.s8(0xCA83, 0);
	c.s8(0xCA7F, 0);
	c.s8(0xCA84, 0);
	c.s8(0xCA80, 0);
	c.s8(0xCA85, 0);
	c.s8(0xCA81, 0);
	c.s8(0xCA86, 0);
	c.s8(0xCA87, 0);
	c.s8(0xCA88, 0);
	c.s8(0xCA89, 0);
	c.s8(0xCA8A, 0);
	c.s8(0xCA8B, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x12C9)).p(c.ds(0xCA90)).w(0x14)); // SYS_StrStore "Schlüssel"
	c.s8(0xCAA5, 1);
	c.s8(0xCAA6, 1);
	c.s8(0xCAAB, 0);
	c.s8(0xCAA7, 2);
	c.s8(0xCAAC, 0);
	c.s8(0xCAA8, 0);
	c.s8(0xCAAD, 0);
	c.s8(0xCAA9, 0);
	c.s8(0xCAAE, 0);
	c.s8(0xCAAA, 0);
	c.s8(0xCAAF, 0);
	c.s8(0xCAB0, 0);
	c.s8(0xCAB1, 0);
	c.s8(0xCAB2, 0);
	c.s8(0xCAB3, 0);
	c.s8(0xCAB4, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x12D3)).p(c.ds(0xCAB9)).w(0x14)); // SYS_StrStore "Stein von Lakkasoor"
	c.s8(0xCACE, 1);
	c.s8(0xCACF, 1);
	c.s8(0xCAD4, 0);
	c.s8(0xCAD0, 14);
	c.s8(0xCAD5, 1);
	c.s8(0xCAD1, 0);
	c.s8(0xCAD6, 0);
	c.s8(0xCAD2, 0);
	c.s8(0xCAD7, 0);
	c.s8(0xCAD3, 0);
	c.s8(0xCAD8, 0);
	c.s8(0xCAD9, 0);
	c.s8(0xCADA, 0);
	c.s8(0xCADB, 0);
	c.s8(0xCADC, 0);
	c.s8(0xCADD, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x12E7)).p(c.ds(0xCAE2)).w(0x14)); // SYS_StrStore "Kiste"
	c.s8(0xCAF7, 1);
	c.s8(0xCAF8, 1);
	c.s8(0xCAFD, 0);
	c.s8(0xCAF9, 2);
	c.s8(0xCAFE, 2);
	c.s8(0xCAFA, 0);
	c.s8(0xCAFF, 0);
	c.s8(0xCAFB, 0);
	c.s8(0xCB00, 0);
	c.s8(0xCAFC, 0);
	c.s8(0xCB01, 0);
	c.s8(0xCB02, 0);
	c.s8(0xCB03, 0);
	c.s8(0xCB04, 0);
	c.s8(0xCB05, 0);
	c.s8(0xCB06, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x12ED)).p(c.ds(0xCB0B)).w(0x14)); // SYS_StrStore "Zertifikat"
	c.s8(0xCB20, 1);
	c.s8(0xCB21, 1);
	c.s8(0xCB26, 0);
	c.s8(0xCB22, 14);
	c.s8(0xCB27, 0);
	c.s8(0xCB23, 0);
	c.s8(0xCB28, 0);
	c.s8(0xCB24, 0);
	c.s8(0xCB29, 0);
	c.s8(0xCB25, 0);
	c.s8(0xCB2A, 0);
	c.s8(0xCB2B, 0);
	c.s8(0xCB2C, 0);
	c.s8(0xCB2D, 0);
	c.s8(0xCB2E, 0);
	c.s8(0xCB2F, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1277)).p(c.ds(0xCB34)).w(0x14)); // SYS_StrStore "Eintrittskarte"
	c.s8(0xCB49, 1);
	c.s8(0xCB4A, 1);
	c.s8(0xCB4F, 0);
	c.s8(0xCB4B, 14);
	c.s8(0xCB50, 0);
	c.s8(0xCB4C, 0);
	c.s8(0xCB51, 0);
	c.s8(0xCB4D, 0);
	c.s8(0xCB52, 0);
	c.s8(0xCB4E, 0);
	c.s8(0xCB53, 0);
	c.s8(0xCB54, 0);
	c.s8(0xCB55, 0);
	c.s8(0xCB56, 0);
	c.s8(0xCB57, 0);
	c.s8(0xCB58, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x12F8)).p(c.ds(0xCB5D)).w(0x14)); // SYS_StrStore "Golaakiste"
	c.s8(0xCB72, 1);
	c.s8(0xCB73, 1);
	c.s8(0xCB78, 0);
	c.s8(0xCB74, 2);
	c.s8(0xCB79, 2);
	c.s8(0xCB75, 0);
	c.s8(0xCB7A, 0);
	c.s8(0xCB76, 0);
	c.s8(0xCB7B, 0);
	c.s8(0xCB77, 0);
	c.s8(0xCB7C, 0);
	c.s8(0xCB7D, 0);
	c.s8(0xCB7E, 0);
	c.s8(0xCB7F, 0);
	c.s8(0xCB80, 0);
	c.s8(0xCB81, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1303)).p(c.ds(0xCB86)).w(0x14)); // SYS_StrStore "weißer Schlüssel"
	c.s8(0xCB9B, 1);
	c.s8(0xCB9C, 1);
	c.s8(0xCBA1, 0);
	c.s8(0xCB9D, 2);
	c.s8(0xCBA2, 2);
	c.s8(0xCB9E, 0);
	c.s8(0xCBA3, 0);
	c.s8(0xCB9F, 0);
	c.s8(0xCBA4, 0);
	c.s8(0xCBA0, 0);
	c.s8(0xCBA5, 0);
	c.s8(0xCBA6, 0);
	c.s8(0xCBA7, 0);
	c.s8(0xCBA8, 0);
	c.s8(0xCBA9, 0);
	c.s8(0xCBAA, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1314)).p(c.ds(0xCBAF)).w(0x14)); // SYS_StrStore "grüner Schlüssel"
	c.s8(0xCBC4, 1);
	c.s8(0xCBC5, 1);
	c.s8(0xCBCA, 0);
	c.s8(0xCBC6, 2);
	c.s8(0xCBCB, 2);
	c.s8(0xCBC7, 0);
	c.s8(0xCBCC, 0);
	c.s8(0xCBC8, 0);
	c.s8(0xCBCD, 0);
	c.s8(0xCBC9, 0);
	c.s8(0xCBCE, 0);
	c.s8(0xCBCF, 0);
	c.s8(0xCBD0, 0);
	c.s8(0xCBD1, 0);
	c.s8(0xCBD2, 0);
	c.s8(0xCBD3, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1325)).p(c.ds(0xCBD8)).w(0x14)); // SYS_StrStore "roter Schlüssel"
	c.s8(0xCBED, 1);
	c.s8(0xCBEE, 1);
	c.s8(0xCBF3, 0);
	c.s8(0xCBEF, 2);
	c.s8(0xCBF4, 2);
	c.s8(0xCBF0, 0);
	c.s8(0xCBF5, 0);
	c.s8(0xCBF1, 0);
	c.s8(0xCBF6, 0);
	c.s8(0xCBF2, 0);
	c.s8(0xCBF7, 0);
	c.s8(0xCBF8, 0);
	c.s8(0xCBF9, 0);
	c.s8(0xCBFA, 0);
	c.s8(0xCBFB, 0);
	c.s8(0xCBFC, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1335)).p(c.ds(0xCC01)).w(0x14)); // SYS_StrStore "gelber Schlüssel"
	c.s8(0xCC16, 1);
	c.s8(0xCC17, 1);
	c.s8(0xCC1C, 0);
	c.s8(0xCC18, 2);
	c.s8(0xCC1D, 2);
	c.s8(0xCC19, 0);
	c.s8(0xCC1E, 0);
	c.s8(0xCC1A, 0);
	c.s8(0xCC1F, 0);
	c.s8(0xCC1B, 0);
	c.s8(0xCC20, 0);
	c.s8(0xCC21, 0);
	c.s8(0xCC22, 0);
	c.s8(0xCC23, 0);
	c.s8(0xCC24, 0);
	c.s8(0xCC25, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1346)).p(c.ds(0xCC2A)).w(0x14)); // SYS_StrStore "schwarzer Schlüssel"
	c.s8(0xCC3F, 1);
	c.s8(0xCC40, 1);
	c.s8(0xCC45, 0);
	c.s8(0xCC41, 2);
	c.s8(0xCC46, 2);
	c.s8(0xCC42, 0);
	c.s8(0xCC47, 0);
	c.s8(0xCC43, 0);
	c.s8(0xCC48, 0);
	c.s8(0xCC44, 0);
	c.s8(0xCC49, 0);
	c.s8(0xCC4A, 0);
	c.s8(0xCC4B, 0);
	c.s8(0xCC4C, 0);
	c.s8(0xCC4D, 0);
	c.s8(0xCC4E, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x135A)).p(c.ds(0xCC53)).w(0x14)); // SYS_StrStore "oranger Schlüssel"
	c.s8(0xCC68, 1);
	c.s8(0xCC69, 1);
	c.s8(0xCC6E, 0);
	c.s8(0xCC6A, 2);
	c.s8(0xCC6F, 2);
	c.s8(0xCC6B, 0);
	c.s8(0xCC70, 0);
	c.s8(0xCC6C, 0);
	c.s8(0xCC71, 0);
	c.s8(0xCC6D, 0);
	c.s8(0xCC72, 0);
	c.s8(0xCC73, 0);
	c.s8(0xCC74, 0);
	c.s8(0xCC75, 0);
	c.s8(0xCC76, 0);
	c.s8(0xCC77, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x136C)).p(c.ds(0xCC7C)).w(0x14)); // SYS_StrStore "brauner Schlüssel"
	c.s8(0xCC91, 1);
	c.s8(0xCC92, 1);
	c.s8(0xCC97, 0);
	c.s8(0xCC93, 2);
	c.s8(0xCC98, 2);
	c.s8(0xCC94, 0);
	c.s8(0xCC99, 0);
	c.s8(0xCC95, 0);
	c.s8(0xCC9A, 0);
	c.s8(0xCC96, 0);
	c.s8(0xCC9B, 0);
	c.s8(0xCC9C, 0);
	c.s8(0xCC9D, 0);
	c.s8(0xCC9E, 0);
	c.s8(0xCC9F, 0);
	c.s8(0xCCA0, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x137E)).p(c.ds(0xCCA5)).w(0x14)); // SYS_StrStore "blauer Schlüssel"
	c.s8(0xCCBA, 1);
	c.s8(0xCCBB, 1);
	c.s8(0xCCC0, 0);
	c.s8(0xCCBC, 2);
	c.s8(0xCCC1, 2);
	c.s8(0xCCBD, 0);
	c.s8(0xCCC2, 0);
	c.s8(0xCCBE, 0);
	c.s8(0xCCC3, 0);
	c.s8(0xCCBF, 0);
	c.s8(0xCCC4, 0);
	c.s8(0xCCC5, 0);
	c.s8(0xCCC6, 0);
	c.s8(0xCCC7, 0);
	c.s8(0xCCC8, 0);
	c.s8(0xCCC9, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x138F)).p(c.ds(0xCCCE)).w(0x14)); // SYS_StrStore "grauer Schlüssel"
	c.s8(0xCCE3, 1);
	c.s8(0xCCE4, 1);
	c.s8(0xCCE9, 0);
	c.s8(0xCCE5, 2);
	c.s8(0xCCEA, 2);
	c.s8(0xCCE6, 0);
	c.s8(0xCCEB, 0);
	c.s8(0xCCE7, 0);
	c.s8(0xCCEC, 0);
	c.s8(0xCCE8, 0);
	c.s8(0xCCED, 0);
	c.s8(0xCCEE, 0);
	c.s8(0xCCEF, 0);
	c.s8(0xCCF0, 0);
	c.s8(0xCCF1, 0);
	c.s8(0xCCF2, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x13A0)).p(c.ds(0xCCF7)).w(0x14)); // SYS_StrStore "Quel-Than"
	c.s8(0xCD0C, 1);
	c.s8(0xCD0D, 1);
	c.s8(0xCD12, 0);
	c.s8(0xCD0E, 0);
	c.s8(0xCD13, 0);
	c.s8(0xCD0F, 0);
	c.s8(0xCD14, 0);
	c.s8(0xCD10, 0);
	c.s8(0xCD15, 0);
	c.s8(0xCD11, 0);
	c.s8(0xCD16, 0);
	c.s8(0xCD17, 0);
	c.s8(0xCD18, 0);
	c.s8(0xCD19, 0);
	c.s8(0xCD1A, 0);
	c.s8(0xCD1B, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x13AA)).p(c.ds(0xCD20)).w(0x14)); // SYS_StrStore "Urlaubsschein"
	c.s8(0xCD35, 1);
	c.s8(0xCD36, 1);
	c.s8(0xCD3B, 0);
	c.s8(0xCD37, 0);
	c.s8(0xCD3C, 0);
	c.s8(0xCD38, 0);
	c.s8(0xCD3D, 0);
	c.s8(0xCD39, 0);
	c.s8(0xCD3E, 0);
	c.s8(0xCD3A, 0);
	c.s8(0xCD3F, 0);
	c.s8(0xCD40, 0);
	c.s8(0xCD41, 0);
	c.s8(0xCD42, 0);
	c.s8(0xCD43, 0);
	c.s8(0xCD44, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x13B8)).p(c.ds(0xCD49)).w(0x14)); // SYS_StrStore "Kügelchen"
	c.s8(0xCD5E, 1);
	c.s8(0xCD5F, 1);
	c.s8(0xCD64, 0);
	c.s8(0xCD60, 0);
	c.s8(0xCD65, 0);
	c.s8(0xCD61, 0);
	c.s8(0xCD66, 0);
	c.s8(0xCD62, 0);
	c.s8(0xCD67, 0);
	c.s8(0xCD63, 0);
	c.s8(0xCD68, 0);
	c.s8(0xCD69, 0);
	c.s8(0xCD6A, 0);
	c.s8(0xCD6B, 0);
	c.s8(0xCD6C, 0);
	c.s8(0xCD6D, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x13C2)).p(c.ds(0xCD72)).w(0x14)); // SYS_StrStore "Wurzel"
	c.s8(0xCD87, 1);
	c.s8(0xCD88, 1);
	c.s8(0xCD8D, 0);
	c.s8(0xCD89, 0);
	c.s8(0xCD8E, 0);
	c.s8(0xCD8A, 0);
	c.s8(0xCD8F, 0);
	c.s8(0xCD8B, 0);
	c.s8(0xCD90, 0);
	c.s8(0xCD8C, 0);
	c.s8(0xCD91, 0);
	c.s8(0xCD92, 0);
	c.s8(0xCD93, 0);
	c.s8(0xCD94, 0);
	c.s8(0xCD95, 0);
	c.s8(0xCD96, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x13C9)).p(c.ds(0xCD9B)).w(0x14)); // SYS_StrStore "Blüte"
	c.s8(0xCDB0, 1);
	c.s8(0xCDB1, 1);
	c.s8(0xCDB6, 0);
	c.s8(0xCDB2, 0);
	c.s8(0xCDB7, 0);
	c.s8(0xCDB3, 0);
	c.s8(0xCDB8, 0);
	c.s8(0xCDB4, 0);
	c.s8(0xCDB9, 0);
	c.s8(0xCDB5, 0);
	c.s8(0xCDBA, 0);
	c.s8(0xCDBB, 0);
	c.s8(0xCDBC, 0);
	c.s8(0xCDBD, 0);
	c.s8(0xCDBE, 0);
	c.s8(0xCDBF, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x13CF)).p(c.ds(0xCDC4)).w(0x14)); // SYS_StrStore "Stock"
	c.s8(0xCDD9, 1);
	c.s8(0xCDDA, 1);
	c.s8(0xCDDF, 0);
	c.s8(0xCDDB, 0);
	c.s8(0xCDE0, 0);
	c.s8(0xCDDC, 0);
	c.s8(0xCDE1, 0);
	c.s8(0xCDDD, 0);
	c.s8(0xCDE2, 0);
	c.s8(0xCDDE, 0);
	c.s8(0xCDE3, 0);
	c.s8(0xCDE4, 0);
	c.s8(0xCDE5, 0);
	c.s8(0xCDE6, 0);
	c.s8(0xCDE7, 0);
	c.s8(0xCDE8, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x13D5)).p(c.ds(0xCDED)).w(0x14)); // SYS_StrStore "Edelstein"
	c.s8(0xCE02, 1);
	c.s8(0xCE03, 1);
	c.s8(0xCE08, 0);
	c.s8(0xCE04, 14);
	c.s8(0xCE09, 1);
	c.s8(0xCE05, 0);
	c.s8(0xCE0A, 0);
	c.s8(0xCE06, 0);
	c.s8(0xCE0B, 0);
	c.s8(0xCE07, 0);
	c.s8(0xCE0C, 0);
	c.s8(0xCE0D, 0);
	c.s8(0xCE0E, 0);
	c.s8(0xCE0F, 0);
	c.s8(0xCE10, 0);
	c.s8(0xCE11, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x13D5)).p(c.ds(0xCE16)).w(0x14)); // SYS_StrStore "Edelstein"
	c.s8(0xCE2B, 1);
	c.s8(0xCE2C, 1);
	c.s8(0xCE31, 0);
	c.s8(0xCE2D, 14);
	c.s8(0xCE32, 1);
	c.s8(0xCE2E, 0);
	c.s8(0xCE33, 0);
	c.s8(0xCE2F, 0);
	c.s8(0xCE34, 0);
	c.s8(0xCE30, 0);
	c.s8(0xCE35, 0);
	c.s8(0xCE36, 0);
	c.s8(0xCE37, 0);
	c.s8(0xCE38, 0);
	c.s8(0xCE39, 0);
	c.s8(0xCE3A, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x13DF)).p(c.ds(0xCE3F)).w(0x14)); // SYS_StrStore "grauweißer Pilz"
	c.s8(0xCE54, 1);
	c.s8(0xCE55, 1);
	c.s8(0xCE5A, 0);
	c.s8(0xCE56, 0);
	c.s8(0xCE5B, 0);
	c.s8(0xCE57, 0);
	c.s8(0xCE5C, 0);
	c.s8(0xCE58, 0);
	c.s8(0xCE5D, 0);
	c.s8(0xCE59, 0);
	c.s8(0xCE5E, 0);
	c.s8(0xCE5F, 0);
	c.s8(0xCE60, 0);
	c.s8(0xCE61, 0);
	c.s8(0xCE62, 0);
	c.s8(0xCE63, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x13EF)).p(c.ds(0xCE68)).w(0x14)); // SYS_StrStore "Pokal"
	c.s8(0xCE7D, 1);
	c.s8(0xCE7E, 1);
	c.s8(0xCE83, 0);
	c.s8(0xCE7F, 0);
	c.s8(0xCE84, 0);
	c.s8(0xCE80, 0);
	c.s8(0xCE85, 0);
	c.s8(0xCE81, 0);
	c.s8(0xCE86, 0);
	c.s8(0xCE82, 0);
	c.s8(0xCE87, 0);
	c.s8(0xCE88, 0);
	c.s8(0xCE89, 0);
	c.s8(0xCE8A, 0);
	c.s8(0xCE8B, 0);
	c.s8(0xCE8C, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x13F5)).p(c.ds(0xCE91)).w(0x14)); // SYS_StrStore "Spiegel"
	c.s8(0xCEA6, 1);
	c.s8(0xCEA7, 1);
	c.s8(0xCEAC, 0);
	c.s8(0xCEA8, 0);
	c.s8(0xCEAD, 0);
	c.s8(0xCEA9, 0);
	c.s8(0xCEAE, 0);
	c.s8(0xCEAA, 0);
	c.s8(0xCEAF, 0);
	c.s8(0xCEAB, 0);
	c.s8(0xCEB0, 0);
	c.s8(0xCEB1, 0);
	c.s8(0xCEB2, 0);
	c.s8(0xCEB3, 0);
	c.s8(0xCEB4, 0);
	c.s8(0xCEB5, 0);
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x13FD)).p(c.ds(0xCEBA)).w(0x14)); // SYS_StrStore "Kristall"
	c.s8(0xCECF, 1);
	c.s8(0xCED0, 1);
	c.s8(0xCED5, 0);
	c.s8(0xCED1, 0);
	c.s8(0xCED6, 0);
	c.s8(0xCED2, 0);
	c.s8(0xCED7, 0);
	c.s8(0xCED3, 0);
	c.s8(0xCED8, 0);
	c.s8(0xCED4, 0);
	c.s8(0xCED9, 0);
	c.s8(0xCEDA, 0);
	c.s8(0xCEDB, 0);
	c.s8(0xCEDC, 0);
	c.s8(0xCEDD, 0);
	c.s8(0xCEDE, 0);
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
	if (c.argB(6) == 40) {
		if (c.argB(4) != 1) {
			if (c.argB(4) == 2) {
				if (c.g8(0x2437)) {
					if (c.g8(0x25A0)) {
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
					if (c.g8(0x2438)) {
						if (c.g8(0x25A0)) {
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
						if (c.g8(0x25A0)) {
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
					if (c.g8(0x2437)) {
						if (c.g8(0x25A0)) {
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
						if (c.g8(0x2438)) {
							if (c.g8(0x25A0)) {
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
							if (c.g8(0x25A0)) {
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
											c.s8(0x24FB, 1);
										}
									} else {
										c.s8(0x247F, 0);
										c.s8(0x24FA, 1);
										c.s8(0x24F9, 0);
										c.s8(0x2450, (uint8_t)(c.g8(0x2450) - 3));
									}
								} else {
									c.callFar(19, 0x7503, Args().w(0x2D).w(0x8).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // DialogReceiveItem
									c.s8(0x2450, (uint8_t)(c.g8(0x2450) - 20));
									c.s8(0x24FE, 1);
									c.s8(0x25A0, 1);
									if (c.g8(0x24D4)) {
										c.s8(0x24FC, 1);
									}
								}
							} else {
								c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x15))); // DialogAskForItem
								if (c.g8(g_dlgChosenItem) != 30) {
									if (c.g8(g_dlgChosenItem) != 30) {
										c.s8(g_dlgNpcNode, 21);
									} else {
										if (c.g8(0x2450) >= 3) {
											c.s8(g_dlgNpcNode, 21);
										} else {
											c.s8(g_dlgNpcNode, 20);
										}
									}
								} else {
									if (c.g8(0x2450) <= 2) {
										c.s8(g_dlgNpcNode, 20);
									} else {
										c.s8(g_dlgNpcNode, 19);
									}
								}
							}
						} else {
							c.s8(0x24F9, 1);
							c.s8(0x247F, 1);
						}
					} else {
						c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x15))); // DialogAskForItem
						if (c.g8(g_dlgChosenItem) != 30) {
							if (c.g8(g_dlgChosenItem) != 30) {
								c.s8(g_dlgNpcNode, 14);
							} else {
								if (c.g8(0x2450) >= 20) {
									c.s8(g_dlgNpcNode, 14);
								} else {
									c.s8(g_dlgNpcNode, 13);
								}
							}
						} else {
							if (c.g8(0x2450) <= 19) {
								c.s8(g_dlgNpcNode, 13);
							} else {
								c.s8(g_dlgNpcNode, 12);
							}
						}
					}
				}
			}
		} else {
			if (c.g8(0x2437)) {
				c.s8(g_dlgOption1, 4);
				c.s8(g_dlgOption2, 8);
				c.s8(g_dlgOption3, 19);
			} else {
				if (c.g8(0x2438)) {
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
		if (c.argB(6) == 41) {
			if (c.argB(4) != 1) {
				if (c.argB(4) == 2) {
					c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x16))); // DialogAskForItem
					if (c.g8(g_dlgChosenItem) == 35) {
						c.s8(0x2447, 1);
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
							c.s8(0x2459, 1);
						}
					}
				}
			} else {
				c.s8(0x2454, 1);
			}
		} else {
			if (c.argB(6) != 42) {
				if (c.argB(6) != 43) {
					if (c.argB(6) != 44) {
						if (c.argB(6) == 46) {
							if (c.argB(4) != 1) {
								if (c.argB(4) != 2) {
									if (c.argB(4) != 3) {
										if (c.argB(4) == 4) {
											c.callFar(22, 0x0003, Args().w(0x0).w(0x0).w(0x3C9).w(0x585B).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
											c.callFar(22, 0x01DA, Args().w(0x4).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0)); // SetObjectStates
											c.s8(g_leaveRoom, 1);
											c.s8(g_room, 22);
											c.s8(0x2430, 1);
											c.s8(0x2431, 1);
											c.s8(0x2432, 1);
										}
									} else {
										c.callFar(22, 0x0003, Args().w(0x0).w(0x0).w(0x3C4).w(0xE6B1).w(0x6).w(0x0).w(0x1).w(0xB5).w(0xC4).w(0x9).w(0xAE).w(0x8C22).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
										c.callFar(22, 0x01DA, Args().w(0x4).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0)); // SetObjectStates
										c.callFar(22, 0x018C, Args().w(0x0).w(0x0).w(0x0).w(0x128).w(0x155).w(0x77).w(0x1)); // SeqHeroExit
									}
								} else {
									c.callFar(22, 0x0003, Args().w(0x0).w(0x0).w(0x3C4).w(0xC5E9).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
									c.callFar(22, 0x01DA, Args().w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0)); // SetObjectStates
									c.callFar(22, 0x0849, Args().w(0xB)); // InventoryRemove
									c.callFar(22, 0x0508, Args()); // HotspotsEnable
									c.s8(0x240B, 0);
								}
							} else {
								c.callFar(22, 0x0003, Args().w(0x0).w(0x0).w(0x3C3).w(0xCEA1).w(0x6).w(0x0).w(0x1).w(0x6A).w(0xD7).w(0x9).w(0xAE).w(0x40F1).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
								c.callFar(22, 0x01DA, Args().w(0x4).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0)); // SetObjectStates
							}
						} else {
							if (c.argB(6) != 48) {
								if (c.argB(6) != 50) {
									if (c.argB(6) != 53) {
										if (c.argB(6) == 56) {
											if (c.argB(4) != 1) {
												if (c.argB(4) != 2) {
													if (c.argB(4) != 3) {
														if (c.argB(4) != 4) {
															if (c.argB(4) == 5) {
																if (c.g8(0x257F)) {
																	c.s8(g_dlgNpcNode, 18);
																} else {
																	c.s8(g_dlgNpcNode, 17);
																}
															}
														} else {
															c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x037B)).w(0x14).w(0x2).w(0x170).w(0x49).w(0x1B6).w(0x8B).w(0x1).w(0x173).w(0x8B).w(0x11)); // DefineHotspot "Wirtshaus"
															c.s8(0x252C, 1);
														}
													} else {
														c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x037B)).w(0x14).w(0x2).w(0x170).w(0x49).w(0x1B6).w(0x8B).w(0x1).w(0x173).w(0x8B).w(0x11)); // DefineHotspot "Wirtshaus"
														c.s8(0x252C, 1);
													}
												} else {
													c.s8(0x257F, 1);
												}
											} else {
												c.s8(0x24DA, 1);
												c.s8(0x257F, 1);
											}
										} else {
											if (c.argB(6) != 57) {
												if (c.argB(6) == 59) {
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
																						c.s8(0x24AA, 1);
																						if (c.g8(0x2514) != 1) {
																							c.callFar(22, 0x0003, Args().w(0x2E).w(0x9E).w(0x578).w(0xBE34).w(0x4).w(0x0).w(0x1).w(0x90).w(0xE8).w(0x2).w(0xB9).w(0x4D58).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
																						} else {
																							c.callFar(22, 0x0003, Args().w(0x2E).w(0x9E).w(0x579).w(0x3E70).w(0x4).w(0x0).w(0x1).w(0x90).w(0xE8).w(0x2).w(0xB9).w(0x4D58).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
																						}
																					} else {
																						if (c.argB(4) == 10) {
																							c.callFar(22, 0x02DC, Args().w(c.g8(g_dialogNpcObj)).w(0x6).w(0x0).w(0x1).w(0x1).w(0x0)); // SeqAfterStates
																							c.s8(0x24AA, 1);
																							if (c.g8(0x2514) != 1) {
																								c.callFar(22, 0x0003, Args().w(0x2E).w(0x9E).w(0x578).w(0xBE34).w(0x4).w(0x0).w(0x1).w(0x90).w(0xE8).w(0x2).w(0xB9).w(0x4D58).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
																							} else {
																								c.callFar(22, 0x0003, Args().w(0x2E).w(0x9E).w(0x579).w(0x3E70).w(0x4).w(0x0).w(0x1).w(0x90).w(0xE8).w(0x2).w(0xB9).w(0x4D58).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
																							}
																						}
																					}
																				} else {
																					c.callFar(22, 0x02DC, Args().w(c.g8(g_dialogNpcObj)).w(0x6).w(0x0).w(0x1).w(0x1).w(0x0)); // SeqAfterStates
																					if (c.g8(0x2514) != 1) {
																						c.callFar(22, 0x0003, Args().w(0x2E).w(0x9E).w(0x57A).w(0x49A6).w(0x4).w(0x0).w(0x1).w(0x90).w(0xE8).w(0x2).w(0xB9).w(0x4D58).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
																					} else {
																						c.callFar(22, 0x0003, Args().w(0x2E).w(0x9E).w(0x57A).w(0x8E58).w(0x4).w(0x0).w(0x1).w(0x90).w(0xE8).w(0x2).w(0xB9).w(0x4D58).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
																					}
																				}
																			} else {
																				c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x15))); // DialogAskForItem
																				if (c.g8(g_dlgChosenItem) != 30) {
																					if (c.g8(g_dlgChosenItem) == 30) {
																						if (c.g8(0x2450) < 5) {
																							c.s8(g_dlgNpcNode, 30);
																						}
																					}
																					if (c.g8(g_dlgChosenItem) != 30) {
																						c.s8(g_dlgNpcNode, 31);
																					}
																				} else {
																					if (c.g8(0x2450) <= 4) {
																						c.s8(g_dlgNpcNode, 30);
																					} else {
																						c.s8(g_dlgNpcNode, 29);
																						c.s8(0x2450, (uint8_t)(c.g8(0x2450) - 5));
																					}
																				}
																			}
																		} else {
																			c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x15))); // DialogAskForItem
																			if (c.g8(g_dlgChosenItem) != 30) {
																				if (c.g8(g_dlgChosenItem) == 30) {
																					if (c.g8(0x2450) < 3) {
																						c.s8(g_dlgNpcNode, 26);
																					}
																				}
																				if (c.g8(g_dlgChosenItem) != 30) {
																					c.s8(g_dlgNpcNode, 27);
																				}
																			} else {
																				if (c.g8(0x2450) <= 2) {
																					c.s8(g_dlgNpcNode, 26);
																				} else {
																					c.s8(g_dlgNpcNode, 25);
																					c.s8(0x2450, (uint8_t)(c.g8(0x2450) - 3));
																				}
																			}
																		}
																	} else {
																		c.callFar(19, 0x7503, Args().w(0x29).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // DialogReceiveItem
																		c.s8(0x24A9, 1);
																	}
																} else {
																	c.callFar(22, 0x02DC, Args().w(c.g8(g_dialogNpcObj)).w(0x6).w(0x0).w(0x1).w(0x1).w(0x0)); // SeqAfterStates
																	c.callFar(22, 0x0003, Args().w(0x2E).w(0x9E).w(0x579).w(0xBEA8).w(0x4).w(0x0).w(0x1).w(0x90).w(0xE8).w(0x2).w(0xB9).w(0x4FB8).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
																	c.s8(0x2514, 2);
																}
															} else {
																c.callFar(22, 0x02DC, Args().w(c.g8(g_dialogNpcObj)).w(0x6).w(0x0).w(0x1).w(0x1).w(0x0)); // SeqAfterStates
																c.callFar(22, 0x0003, Args().w(0x2E).w(0x9E).w(0x57A).w(0x427).w(0x4).w(0x0).w(0x1).w(0x90).w(0xE8).w(0x2).w(0xB9).w(0x4E88).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
																c.s8(0x2514, 1);
															}
														} else {
															if (c.g8(0x24A9)) {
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
														c.s8(0x24A8, 1);
													}
												} else {
													if (c.argB(6) == 60) {
														if (c.argB(4) != 1) {
															if (c.argB(4) != 2) {
																if (c.argB(4) != 3) {
																	if (c.argB(4) != 4) {
																		if (c.argB(4) != 5) {
																			if (c.argB(4) != 6) {
																				if (c.argB(4) == 7) {
																					c.s8(0x24D6, 1);
																				}
																			} else {
																				c.s8(0x24D5, 1);
																			}
																		} else {
																			c.s8(0x24D4, 1);
																			if (c.g8(0x24FE)) {
																				c.s8(0x24FC, 1);
																			}
																		}
																	} else {
																		c.s8(g_dlgOption1, 13);
																		if (c.g8(0x24D1)) {
																			c.s8(g_dlgOption2, 19);
																		}
																		if (c.g8(0x24D3)) {
																			c.s8(g_dlgOption2, 17);
																		}
																		if (c.g8(0x24D2)) {
																			c.s8(g_dlgOption2, 20);
																		}
																	}
																} else {
																	c.s8(g_dlgOption1, 13);
																	if (c.g8(0x24CE)) {
																		c.s8(g_dlgOption2, 14);
																	}
																	if (c.g8(0x24CF)) {
																		c.s8(g_dlgOption2, 15);
																	}
																	if (c.g8(0x24D0)) {
																		c.s8(g_dlgOption2, 16);
																	}
																}
															} else {
																c.s8(0x24A6, 1);
																c.s8(0x24A5, 0);
															}
														} else {
															c.s8(0x24A5, 1);
														}
													} else {
														if (c.argB(6) == 61) {
															if (c.argB(4) != 1) {
																if (c.argB(4) != 2) {
																	if (c.argB(4) != 3) {
																		if (c.argB(4) != 4) {
																			if (c.argB(4) != 5) {
																				if (c.argB(4) == 6) {
																					c.s8(0x24AA, 1);
																					c.callFar(22, 0x02DC, Args().w(c.g8(g_dialogNpcObj)).w(0x6).w(0x0).w(0x1).w(0x1).w(0x0)); // SeqAfterStates
																					if (c.g8(0x2514) != 1) {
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
																												c.s8(0x2516, 1);
																												c.s8(0x2544, 1);
																												c.s8(0x250A, 1);
																												c.s8(0x2515, 0);
																											} else {
																												if (c.argB(4) == 15) {
																													c.s8(g_dlgOption1, 15);
																													if (c.g8(0x24AB)) {
																														if (c.g8(0x24AA)) {
																															if (!c.g8(0x2516)) {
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
																						c.s8(0x24AA, 1);
																						c.callFar(22, 0x02DC, Args().w(c.g8(g_dialogNpcObj)).w(0x6).w(0x0).w(0x1).w(0x1).w(0x0)); // SeqAfterStates
																						if (c.g8(0x2514) != 1) {
																							c.callFar(22, 0x0003, Args().w(0x2E).w(0x9E).w(0x578).w(0xBE34).w(0x4).w(0x0).w(0x1).w(0x90).w(0xE8).w(0x2).w(0xB9).w(0x4D58).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
																						} else {
																							c.callFar(22, 0x0003, Args().w(0x2E).w(0x9E).w(0x579).w(0x3E70).w(0x4).w(0x0).w(0x1).w(0x90).w(0xE8).w(0x2).w(0xB9).w(0x4D58).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
																						}
																					}
																				}
																			} else {
																				c.callFar(22, 0x02DC, Args().w(c.g8(g_dialogNpcObj)).w(0x6).w(0x0).w(0x1).w(0x1).w(0x0)); // SeqAfterStates
																				if (c.g8(0x2514) != 1) {
																					c.callFar(22, 0x0003, Args().w(0x2E).w(0x9E).w(0x57A).w(0x49A6).w(0x4).w(0x0).w(0x1).w(0x90).w(0xE8).w(0x2).w(0xB9).w(0x4D58).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
																				} else {
																					c.callFar(22, 0x0003, Args().w(0x2E).w(0x9E).w(0x57A).w(0x8E58).w(0x4).w(0x0).w(0x1).w(0x90).w(0xE8).w(0x2).w(0xB9).w(0x4D58).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
																				}
																			}
																		} else {
																			c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x15))); // DialogAskForItem
																			if (c.g8(g_dlgChosenItem) != 30) {
																				if (c.g8(g_dlgChosenItem) == 30) {
																					if (c.g8(0x2450) < 4) {
																						c.s8(g_dlgNpcNode, 12);
																					}
																				}
																				if (c.g8(g_dlgChosenItem) != 30) {
																					c.s8(g_dlgNpcNode, 13);
																				}
																			} else {
																				if (c.g8(0x2450) <= 3) {
																					c.s8(g_dlgNpcNode, 12);
																				} else {
																					c.s8(g_dlgNpcNode, 11);
																					c.s8(0x2450, (uint8_t)(c.g8(0x2450) - 4));
																				}
																			}
																		}
																	} else {
																		c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x15))); // DialogAskForItem
																		if (c.g8(g_dlgChosenItem) != 30) {
																			if (c.g8(g_dlgChosenItem) == 30) {
																				if (c.g8(0x2450) < 2) {
																					c.s8(g_dlgNpcNode, 8);
																				}
																			}
																			if (c.g8(g_dlgChosenItem) != 30) {
																				c.s8(g_dlgNpcNode, 9);
																			}
																		} else {
																			if (c.g8(0x2450) <= 1) {
																				c.s8(g_dlgNpcNode, 8);
																			} else {
																				c.s8(g_dlgNpcNode, 7);
																				c.s8(0x2450, (uint8_t)(c.g8(0x2450) - 2));
																			}
																		}
																	}
																} else {
																	c.callFar(22, 0x02DC, Args().w(c.g8(g_dialogNpcObj)).w(0x6).w(0x0).w(0x1).w(0x1).w(0x0)); // SeqAfterStates
																	c.callFar(22, 0x0003, Args().w(0x2E).w(0x9E).w(0x579).w(0xBEA8).w(0x4).w(0x0).w(0x1).w(0x90).w(0xE8).w(0x2).w(0xB9).w(0x4FB8).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
																	c.s8(0x2514, 2);
																}
															} else {
																c.callFar(22, 0x02DC, Args().w(c.g8(g_dialogNpcObj)).w(0x6).w(0x0).w(0x1).w(0x1).w(0x0)); // SeqAfterStates
																c.callFar(22, 0x0003, Args().w(0x2E).w(0x9E).w(0x57A).w(0x427).w(0x4).w(0x0).w(0x1).w(0x90).w(0xE8).w(0x2).w(0xB9).w(0x4E88).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
																c.s8(0x2514, 1);
															}
														} else {
															if (c.argB(6) == 62) {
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
																										c.s8(0x24AB, 1);
																									}
																								} else {
																									c.callFar(22, 0x0003, Args().w(0x6E).w(0x6C).w(0x58A).w(0x3FBD).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
																								}
																							} else {
																								c.s16(0x24CA, (uint16_t)(c.g16(0x24CA) + 10));
																								c.s8(0x24C8, 1);
																								if ((int16_t)c.g16(0x24CA) > 9) {
																									c.s16(0x24CC, (uint16_t)(c.g16(0x24CC) + 1));
																								}
																							}
																						} else {
																							if ((int16_t)c.g16(0x24CA) < 0) {
																								c.s16(0x24CC, (uint16_t)(c.g16(0x24CC) - 1));
																							}
																						}
																					} else {
																						if (c.g8(0x24C8)) {
																							c.s8(g_dlgOption1, 31);
																						} else {
																							c.s8(g_dlgOption1, 31);
																							c.s8(g_dlgOption2, 32);
																						}
																					}
																				} else {
																					c.s16(0x24CA, (uint16_t)(c.g16(0x24CA) + 10));
																					if ((int16_t)c.g16(0x24CA) > 4) {
																						c.s16(0x24CC, (uint16_t)(c.g16(0x24CC) + 1));
																					}
																					if ((int16_t)c.g16(0x24CA) < 0) {
																						c.s16(0x24CC, (uint16_t)(c.g16(0x24CC) - 1));
																					}
																				}
																			} else {
																				c.s16(0x24CA, (uint16_t)(c.g16(0x24CA) - 10));
																				if ((int16_t)c.g16(0x24CA) > 4) {
																					c.s16(0x24CC, (uint16_t)(c.g16(0x24CC) + 1));
																				}
																				if ((int16_t)c.g16(0x24CA) < 0) {
																					c.s16(0x24CC, (uint16_t)(c.g16(0x24CC) - 1));
																				}
																			}
																		} else {
																			c.s16(0x24CA, (uint16_t)(c.g16(0x24CA) + 5));
																			if ((int16_t)c.g16(0x24CA) > 4) {
																				c.s16(0x24CC, (uint16_t)(c.g16(0x24CC) + 1));
																			}
																			if ((int16_t)c.g16(0x24CA) < 0) {
																				c.s16(0x24CC, (uint16_t)(c.g16(0x24CC) - 1));
																			}
																		}
																	} else {
																		if ((int16_t)c.g16(0x24CA) > 4) {
																			c.s16(0x24CC, (uint16_t)(c.g16(0x24CC) + 1));
																		}
																		if ((int16_t)c.g16(0x24CA) < 0) {
																			c.s16(0x24CC, (uint16_t)(c.g16(0x24CC) - 1));
																		}
																	}
																} else {
																	c.s16(0x24CA, (uint16_t)(c.g16(0x24CA) - 10));
																}
															} else {
																if (c.argB(6) == 63) {
																	if (c.argB(4) != 1) {
																		if (c.argB(4) != 2) {
																			if (c.argB(4) != 3) {
																				if (c.argB(4) != 4) {
																					if (c.argB(4) != 5) {
																						if (c.argB(4) == 6) {
																							c.s8(0x24A2, 1);
																							c.s8(0x2585, 0);
																							c.callFar(19, 0x7503, Args().w(0x27).w(0x8).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // DialogReceiveItem
																						}
																					} else {
																						c.s8(0x24D1, 1);
																					}
																				} else {
																					c.s8(0x24D6, 1);
																				}
																			} else {
																				c.s8(0x2585, 1);
																			}
																		} else {
																			c.s8(g_dlgOption1, 7);
																			c.s8(g_dlgOption2, 8);
																			if (c.g8(0x2457)) {
																				c.s8(g_dlgOption3, 5);
																			}
																			if (c.g8(0x24D6)) {
																				if (!c.g8(0x24A2)) {
																					c.s8(g_dlgOption3, 6);
																				}
																			}
																		}
																	} else {
																		c.s8(g_dlgOption1, 1);
																		c.s8(g_dlgOption2, 2);
																		c.s8(g_dlgOption3, 3);
																		if (c.g8(0x2585)) {
																			c.s8(g_dlgOption4, 23);
																		}
																	}
																} else {
																	if (c.argB(6) == 65) {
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
																																			c.s8(0x2505, 0);
																																			c.s8(0x2504, 0);
																																			c.s8(0x2503, 0);
																																			c.s8(0x2594, 1);
																																			if ((int16_t)c.g16(0x24CA) < 25) {
																																				if ((int16_t)c.g16(0x24CA) >= 16) {
																																					c.s16(0x24CC, (uint16_t)(c.g16(0x24CC) + 1));
																																				}
																																			} else {
																																				if ((int16_t)c.g16(0x24CA) <= 10000) {
																																					c.s16(0x24CC, (uint16_t)(c.g16(0x24CC) + 2));
																																				}
																																			}
																																		}
																																	} else {
																																		c.s8(0x2505, 1);
																																	}
																																} else {
																																	if (c.g8(0x2504)) {
																																		c.s8(g_dlgOption1, 32);
																																	} else {
																																		c.s8(g_dlgOption1, 33);
																																	}
																																}
																															} else {
																																c.s8(0x2504, 0);
																																if ((int16_t)c.g16(0x24CA) < 25) {
																																	if ((int16_t)c.g16(0x24CA) >= 16) {
																																		c.s16(0x24CC, (uint16_t)(c.g16(0x24CC) + 1));
																																	}
																																} else {
																																	if ((int16_t)c.g16(0x24CA) <= 10000) {
																																		c.s16(0x24CC, (uint16_t)(c.g16(0x24CC) + 2));
																																	}
																																}
																															}
																														} else {
																															c.s8(0x2504, 0);
																														}
																													} else {
																														c.s16(0x24CA, (uint16_t)(c.g16(0x24CA) + 10));
																														c.s8(0x2504, 0);
																													}
																												} else {
																													c.s16(0x24CA, (uint16_t)(c.g16(0x24CA) - 10));
																													c.s8(0x2504, 0);
																												}
																											} else {
																												c.s8(0x2504, 1);
																											}
																										} else {
																											c.s16(0x24CA, (uint16_t)(c.g16(0x24CA) - 10));
																										}
																									} else {
																										c.s16(0x24CA, (uint16_t)(c.g16(0x24CA) + 10));
																									}
																								} else {
																									c.s16(0x24CA, (uint16_t)(c.g16(0x24CA) + 20));
																								}
																							} else {
																								c.s16(0x24CA, (uint16_t)(c.g16(0x24CA) - 20));
																							}
																						} else {
																							c.s16(0x24CA, (uint16_t)(c.g16(0x24CA) - 10));
																							c.s8(0x2503, 0);
																						}
																					} else {
																						c.s16(0x24CA, (uint16_t)(c.g16(0x24CA) + 10));
																						c.s8(0x2503, 0);
																					}
																				} else {
																					c.s8(0x2503, 1);
																				}
																			} else {
																				if (c.g8(0x2503)) {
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
																			c.s8(0x2502, 1);
																		}
																	} else {
																		if (c.argB(6) == 66) {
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
																																																if (c.g8(0x2594)) {
																																																	c.s8(g_dlgOption1, 44);
																																																	c.s8(g_dlgOption2, 45);
																																																} else {
																																																	c.s8(g_dlgOption1, 50);
																																																}
																																															}
																																														} else {
																																															c.s8(0x257F, 1);
																																															c.s8(0x252C, 0);
																																														}
																																													} else {
																																														c.s8(0x24E7, 1);
																																													}
																																												} else {
																																													c.s8(0x24E6, 1);
																																												}
																																											} else {
																																												c.callFar(19, 0x7503, Args().w(0x2C).w(0x7).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // DialogReceiveItem
																																												c.s8(0x24E5, 1);
																																											}
																																										} else {
																																											if (c.g8(0x24E3)) {
																																												c.s8(g_dlgOption1, 19);
																																											} else {
																																												c.s8(g_dlgOption1, 19);
																																												c.s8(g_dlgOption2, 20);
																																											}
																																										}
																																									} else {
																																										if (c.g8(0x24E4)) {
																																											c.s8(g_dlgOption1, 19);
																																										} else {
																																											c.s8(g_dlgOption1, 19);
																																											c.s8(g_dlgOption2, 21);
																																										}
																																									}
																																								} else {
																																									c.s8(0x24E3, 0);
																																									c.s8(0x24E4, 0);
																																								}
																																							} else {
																																								c.s8(0x24E4, 1);
																																							}
																																						} else {
																																							c.s8(0x24E3, 1);
																																						}
																																					} else {
																																						c.s8(0x24E2, 0);
																																						c.s8(0x24E1, 0);
																																					}
																																				} else {
																																					if (c.g8(0x24E1)) {
																																						c.s8(g_dlgOption1, 18);
																																					} else {
																																						c.s8(g_dlgOption1, 16);
																																						c.s8(g_dlgOption2, 18);
																																					}
																																				}
																																			} else {
																																				if (c.g8(0x24E2)) {
																																					c.s8(g_dlgOption1, 18);
																																				} else {
																																					c.s8(g_dlgOption1, 17);
																																					c.s8(g_dlgOption2, 18);
																																				}
																																			}
																																		} else {
																																			c.s8(0x24E2, 1);
																																		}
																																	} else {
																																		c.s8(0x24E1, 1);
																																	}
																																} else {
																																	if (c.g8(0x24DF)) {
																																		c.s8(g_dlgOption1, 13);
																																	} else {
																																		c.s8(g_dlgOption1, 11);
																																		c.s8(g_dlgOption2, 13);
																																	}
																																}
																															} else {
																																if (c.g8(0x24E0)) {
																																	c.s8(g_dlgOption1, 13);
																																} else {
																																	c.s8(g_dlgOption1, 12);
																																	c.s8(g_dlgOption2, 13);
																																}
																															}
																														} else {
																															c.s8(0x24E0, 1);
																														}
																													} else {
																														c.s8(0x24DF, 1);
																													}
																												} else {
																													c.s8(g_dlgOption1, 8);
																													if (c.g8(0x24DC)) {
																														c.s8(g_dlgOption2, 9);
																													}
																													if (c.g8(0x24DD)) {
																														c.s8(g_dlgOption2, 7);
																													}
																													if (!c.g8(0x24DC)) {
																														if (!c.g8(0x24DD)) {
																															c.s8(g_dlgOption2, 7);
																															c.s8(g_dlgOption3, 9);
																														}
																													}
																												}
																											} else {
																												c.s8(g_dlgOption1, 8);
																												if (c.g8(0x24DC)) {
																													c.s8(g_dlgOption2, 10);
																												}
																												if (c.g8(0x24DE)) {
																													c.s8(g_dlgOption2, 7);
																												}
																												if (!c.g8(0x24DC)) {
																													if (!c.g8(0x24DE)) {
																														c.s8(g_dlgOption2, 7);
																														c.s8(g_dlgOption3, 10);
																													}
																												}
																											}
																										} else {
																											c.s8(0x24DC, 0);
																											c.s8(0x24DD, 0);
																											c.s8(0x24DE, 0);
																										}
																									} else {
																										c.s8(g_dlgOption1, 8);
																										if (c.g8(0x24DD)) {
																											c.s8(g_dlgOption2, 10);
																										}
																										if (c.g8(0x24DE)) {
																											c.s8(g_dlgOption2, 9);
																										}
																										if (!c.g8(0x24DD)) {
																											if (!c.g8(0x24DE)) {
																												c.s8(g_dlgOption2, 9);
																												c.s8(g_dlgOption3, 10);
																											}
																										}
																									}
																								} else {
																									c.s8(0x24DE, 1);
																								}
																							} else {
																								c.s8(0x24DD, 1);
																							}
																						} else {
																							c.s8(0x24DC, 1);
																						}
																					} else {
																						c.s8(0x24D8, 1);
																						c.s8(0x24DA, 0);
																					}
																				} else {
																					if (c.g8(0x24E5)) {
																						c.s8(g_dlgNpcNode, 43);
																					} else {
																						c.s8(g_dlgNpcNode, 31);
																					}
																				}
																			} else {
																				c.s8(0x24D9, 1);
																			}
																		} else {
																			if (c.argB(6) == 67) {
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
																																			c.s8(0x252C, 0);
																																		}
																																	} else {
																																		if (c.g8(0x252C)) {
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
																																	c.s8(0x2457, 1);
																																}
																															} else {
																																c.s8(0x256B, 1);
																															}
																														} else {
																															c.s8(0x24ED, 1);
																														}
																													} else {
																														c.s8(0x24EB, 1);
																													}
																												} else {
																													if (c.g8(0x256B)) {
																														c.s8(g_dlgOption1, 28);
																														c.s8(g_dlgOption2, 29);
																														if (c.g8(0x25A8)) {
																															c.s8(g_dlgOption3, 31);
																														}
																													} else {
																														c.s8(g_dlgOption1, 28);
																														c.s8(g_dlgOption2, 29);
																														c.s8(g_dlgOption3, 30);
																														if (c.g8(0x25A8)) {
																															c.s8(g_dlgOption4, 31);
																														}
																													}
																												}
																											} else {
																												c.s8(g_dlgOption1, 11);
																												if (c.g8(0x24A4)) {
																													if (c.g8(0x24F0)) {
																														if (c.g8(0x24F2)) {
																															c.s8(g_dlgOption2, 25);
																														} else {
																															c.s8(g_dlgOption2, 26);
																														}
																													} else {
																														if (c.g8(0x24F2)) {
																															c.s8(g_dlgOption2, 26);
																														} else {
																															c.s8(g_dlgOption2, 27);
																														}
																													}
																												} else {
																													if (c.g8(0x24F2)) {
																														if (c.g8(0x24F0)) {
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
																											if (c.g8(0x24A4)) {
																												if (c.g8(0x24F0)) {
																													if (c.g8(0x24F2)) {
																														c.s8(g_dlgOption2, 22);
																													} else {
																														c.s8(g_dlgOption2, 23);
																													}
																												} else {
																													if (c.g8(0x24F2)) {
																														c.s8(g_dlgOption2, 23);
																													} else {
																														c.s8(g_dlgOption2, 24);
																													}
																												}
																											} else {
																												if (c.g8(0x24F2)) {
																													if (c.g8(0x24F0)) {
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
																										if (c.g8(0x24C4)) {
																											if (c.g8(0x24EF)) {
																												if (c.g8(0x24F1)) {
																													c.s8(g_dlgOption2, 19);
																												} else {
																													c.s8(g_dlgOption2, 20);
																												}
																											} else {
																												if (c.g8(0x24F1)) {
																													c.s8(g_dlgOption2, 20);
																												} else {
																													c.s8(g_dlgOption2, 21);
																												}
																											}
																										} else {
																											if (c.g8(0x24F1)) {
																												if (c.g8(0x24EF)) {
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
																									if (c.g8(0x24C4)) {
																										if (c.g8(0x24EF)) {
																											if (c.g8(0x24F1)) {
																												c.s8(g_dlgOption2, 16);
																											} else {
																												c.s8(g_dlgOption2, 17);
																											}
																										} else {
																											if (c.g8(0x24F1)) {
																												c.s8(g_dlgOption2, 17);
																											} else {
																												c.s8(g_dlgOption2, 18);
																											}
																										}
																									} else {
																										if (c.g8(0x24F1)) {
																											if (c.g8(0x24EF)) {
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
																								c.s8(0x24E9, 1);
																							}
																						} else {
																							c.s8(0x252C, 1);
																						}
																					} else {
																						c.s8(g_dlgOption1, 11);
																						if (c.g8(0x24E9)) {
																							c.s8(g_dlgOption2, 14);
																						} else {
																							if (c.g8(0x24EA)) {
																								c.s8(g_dlgOption2, 15);
																							} else {
																								if (c.g8(0x24EB)) {
																									c.s8(g_dlgOption2, 7);
																								} else {
																									if (c.g8(0x24EC)) {
																										c.s8(g_dlgOption2, 8);
																									} else {
																										if (c.g8(0x24ED)) {
																											c.s8(g_dlgOption2, 9);
																										} else {
																											if (c.g8(0x24EE)) {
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
																					c.s8(0x24E8, 1);
																					c.s8(0x24D8, 0);
																					if (c.g8(0x252C)) {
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
																				if (c.argB(6) != 69) {
																					if (c.argB(6) == 70) {
																						if (c.argB(4) != 1) {
																							if (c.argB(4) != 2) {
																								if (c.argB(4) != 3) {
																									if (c.argB(4) != 4) {
																										if (c.argB(4) != 5) {
																											if (c.argB(4) != 6) {
																												if (c.argB(4) != 7) {
																													if (c.argB(4) == 8) {
																														c.s8(0x2588, 1);
																													}
																												} else {
																													c.s8(0x2588, 0);
																												}
																											} else {
																												c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x17))); // DialogAskForItem
																												if (c.g8(g_dlgChosenItem) != 30) {
																													if (c.g8(g_dlgChosenItem) != 30) {
																														c.s8(g_dlgNpcNode, 26);
																													} else {
																														if (c.g8(0x2450) >= 7) {
																															c.s8(g_dlgNpcNode, 26);
																														} else {
																															c.s8(g_dlgNpcNode, 24);
																														}
																													}
																												} else {
																													if (c.g8(0x2450) <= 6) {
																														c.s8(g_dlgNpcNode, 24);
																													} else {
																														c.s8(g_dlgNpcNode, 25);
																														c.s8(0x2450, (uint8_t)(c.g8(0x2450) - 7));
																													}
																												}
																											}
																										} else {
																											c.s8(0x24C3, 1);
																										}
																									} else {
																										c.s8(0x24C2, 1);
																									}
																								} else {
																									c.s8(0x24C1, 1);
																								}
																							} else {
																								c.s8(0x24C0, 1);
																							}
																						} else {
																							c.s8(0x24BF, 1);
																						}
																					} else {
																						if (c.argB(6) == 72) {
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
																																							c.s8(0x249B, 1);
																																						}
																																					} else {
																																						c.s8(0x249A, 1);
																																					}
																																				} else {
																																					if (c.g8(0x2491)) {
																																						if (c.g8(0x248F)) {
																																							c.s8(g_dlgOption1, 29);
																																							c.s8(g_dlgOption2, 30);
																																						} else {
																																							c.s8(g_dlgOption1, 30);
																																						}
																																					} else {
																																						if (c.g8(0x248F)) {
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
																																				c.s8(0x2499, 1);
																																			}
																																		} else {
																																			c.s8(0x2494, 1);
																																			c.s8(0x2499, 1);
																																		}
																																	} else {
																																		if (c.g8(0x2495)) {
																																			c.s8(g_dlgNpcNode, 23);
																																		} else {
																																			c.s8(g_dlgNpcNode, 24);
																																		}
																																	}
																																} else {
																																	c.s8(0x2497, 1);
																																	c.s8(0x2498, 0);
																																}
																															} else {
																																if (c.g8(0x2495)) {
																																	c.s8(g_dlgNpcNode, 20);
																																} else {
																																	c.s8(g_dlgNpcNode, 21);
																																}
																															}
																														} else {
																															if (c.g8(0x2495)) {
																																c.s8(g_dlgNpcNode, 17);
																															} else {
																																c.s8(g_dlgNpcNode, 18);
																															}
																														}
																													} else {
																														c.s8(0x2496, 1);
																													}
																												} else {
																													c.s8(0x2495, 1);
																												}
																											} else {
																												if (c.g8(0x2494)) {
																													c.s8(g_dlgOption1, 6);
																												} else {
																													c.s8(g_dlgOption1, 6);
																													c.s8(g_dlgOption2, 7);
																												}
																											}
																										} else {
																											c.s8(0x2492, 1);
																											c.s8(0x2493, 1);
																										}
																									} else {
																										c.s8(0x2491, 1);
																									}
																								} else {
																									c.s8(0x2491, 0);
																								}
																							} else {
																								c.s8(0x248D, 1);
																							}
																						} else {
																							if (c.argB(6) == 73) {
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
																																					if (c.g8(0x24AF)) {
																																						c.s8(g_dlgOption1, 40);
																																					} else {
																																						c.s8(g_dlgOption1, 38);
																																						c.s8(g_dlgOption1, 40);
																																					}
																																				}
																																			} else {
																																				c.s8(0x255C, 1);
																																			}
																																		} else {
																																			c.callFar(19, 0x7503, Args().w(0x28).w(0x4).w(0x98).w(0xC1).w(0x9).w(0xAF).w(0xB7F0).w(0x0)); // DialogReceiveItem
																																			c.s8(0x24AF, 1);
																																			c.s8(0x2450, (uint8_t)(c.g8(0x2450) - 10));
																																		}
																																	} else {
																																		c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x15))); // DialogAskForItem
																																		if (c.g8(g_dlgChosenItem) != 30) {
																																			if (c.g8(g_dlgChosenItem) == 30) {
																																				if (c.g8(0x2450) < 10) {
																																					c.s8(g_dlgNpcNode, 37);
																																				}
																																			}
																																			if (c.g8(g_dlgChosenItem) != 30) {
																																				c.s8(g_dlgNpcNode, 38);
																																			}
																																		} else {
																																			if (c.g8(0x2450) <= 9) {
																																				c.s8(g_dlgNpcNode, 37);
																																			} else {
																																				c.s8(g_dlgNpcNode, 36);
																																			}
																																		}
																																	}
																																} else {
																																	c.s8(0x24B2, 1);
																																}
																															} else {
																																c.callFar(19, 0x7503, Args().w(0x25).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // DialogReceiveItem
																																c.s8(0x24A3, 1);
																															}
																														} else {
																															c.s8(0x24B1, 1);
																														}
																													} else {
																														if (c.g8(0x24A3)) {
																															c.s8(g_dlgOption1, 25);
																														} else {
																															if (c.g8(0x24B0)) {
																																c.s8(g_dlgOption1, 24);
																																c.s8(g_dlgOption2, 25);
																															} else {
																																c.s8(g_dlgOption1, 49);
																															}
																														}
																													}
																												} else {
																													c.s8(0x24B0, 1);
																												}
																											} else {
																												c.s8(0x24AE, 1);
																											}
																										} else {
																											if (c.g8(0x24AE)) {
																												if (c.g8(0x24AF)) {
																													c.s8(g_dlgOption1, 4);
																													c.s8(g_dlgOption2, 7);
																												} else {
																													c.s8(g_dlgOption1, 5);
																													c.s8(g_dlgOption2, 7);
																													c.s8(g_dlgOption3, 38);
																												}
																											} else {
																												if (c.g8(0x24AF)) {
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
																										c.s8(0x24AC, 0);
																										c.s8(0x24AD, 1);
																										if (c.g8(0x24AF)) {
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
																									c.s8(0x24AC, 1);
																								}
																							} else {
																								if (c.argB(6) == 74) {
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
																																										c.s8(0x24D3, 1);
																																									}
																																								} else {
																																									if (c.g8(0x2562)) {
																																										c.s8(g_dlgOption1, 37);
																																									} else {
																																										c.s8(g_dlgOption1, 9);
																																										c.s8(g_dlgOption2, 10);
																																									}
																																								}
																																							} else {
																																								c.s8(0x255B, 1);
																																							}
																																						} else {
																																							if (c.g8(0x2562)) {
																																								c.s8(g_dlgOption1, 36);
																																								c.s8(g_dlgOption2, 37);
																																							} else {
																																								c.s8(g_dlgOption1, 36);
																																							}
																																						}
																																					} else {
																																						if (c.g8(0x255C)) {
																																							c.s8(g_dlgOption1, 32);
																																							c.s8(g_dlgOption2, 33);
																																							c.s8(g_dlgOption3, 34);
																																							c.s8(g_dlgOption4, 35);
																																						} else {
																																							c.s8(g_dlgOption1, 32);
																																							c.s8(g_dlgOption2, 33);
																																							c.s8(g_dlgOption3, 35);
																																						}
																																						c.s8(0x2561, 1);
																																					}
																																				} else {
																																					if (c.g8(0x255C)) {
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
																																				c.callFar(19, 0x7503, Args().w(0x1E).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // DialogReceiveItem
																																				if (c.g8(0x255D)) {
																																					c.s8(0x2450, (uint8_t)(c.g8(0x2450) + 60));
																																				} else {
																																					if (c.g8(0x255E)) {
																																						c.s8(0x2450, (uint8_t)(c.g8(0x2450) + 80));
																																					} else {
																																						c.s8(0x2450, (uint8_t)(c.g8(0x2450) + 100));
																																					}
																																				}
																																				c.callFar(22, 0x0849, Args().w(0x41)); // InventoryRemove
																																				c.callFar(22, 0x0508, Args()); // HotspotsEnable
																																				c.s8(0x24C6, 0);
																																				c.s8(0x2560, 1);
																																			}
																																		} else {
																																			c.s8(0x255F, 1);
																																		}
																																	} else {
																																		c.s8(0x255E, 1);
																																	}
																																} else {
																																	c.s8(0x255D, 1);
																																}
																															} else {
																																c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x15))); // DialogAskForItem
																																if (c.g8(g_dlgChosenItem) != 65) {
																																	c.s8(g_dlgNpcNode, 18);
																																} else {
																																	c.s8(g_dlgNpcNode, 17);
																																}
																															}
																														} else {
																															if (c.g8(0x24C4)) {
																																c.s8(g_dlgOption1, 18);
																																c.s8(g_dlgOption2, 19);
																															} else {
																																c.s8(g_dlgOption1, 19);
																															}
																														}
																													} else {
																														if (c.g8(0x24C4)) {
																															c.s8(g_dlgOption1, 13);
																															c.s8(g_dlgOption2, 14);
																															c.s8(g_dlgOption3, 15);
																														} else {
																															c.s8(g_dlgOption1, 13);
																															c.s8(g_dlgOption2, 15);
																														}
																													}
																												} else {
																													if (c.g8(0x24A4)) {
																														c.s8(g_dlgOption1, 11);
																														c.s8(g_dlgOption2, 12);
																														c.s8(g_dlgOption3, 15);
																													} else {
																														c.s8(g_dlgOption1, 11);
																														c.s8(g_dlgOption2, 15);
																													}
																												}
																											} else {
																												if (c.g8(0x24A4)) {
																													c.s8(g_dlgOption1, 7);
																													c.s8(g_dlgOption2, 8);
																												} else {
																													c.s8(g_dlgOption1, 7);
																												}
																											}
																										} else {
																											if (c.g8(0x255B)) {
																												c.s8(g_dlgOption1, 51);
																												c.s8(g_dlgOption2, 52);
																											} else {
																												if (c.g8(0x255C)) {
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
																										c.s8(0x255A, 1);
																									}
																								} else {
																									if (c.argB(6) == 77) {
																										if (c.argB(4) != 1) {
																											if (c.argB(4) != 2) {
																												if (c.argB(4) != 3) {
																													if (c.argB(4) != 4) {
																														if (c.argB(4) != 5) {
																															if (c.argB(4) != 6) {
																																if (c.argB(4) != 7) {
																																	if (c.argB(4) != 8) {
																																		if (c.argB(4) == 9) {
																																			c.s8(0x2539, 1);
																																			c.s8(0x253A, 0);
																																		} else {
																																			if (c.argB(4) != 10) {
																																				if (c.argB(4) != 11) {
																																					if (c.argB(4) == 12) {
																																						if (c.g8(0x253C)) {
																																							c.s8(g_dlgOption1, 30);
																																						} else {
																																							c.s8(g_dlgOption1, 22);
																																							c.s8(g_dlgOption2, 23);
																																							c.s8(g_dlgOption3, 24);
																																							c.s8(g_dlgOption4, 25);
																																						}
																																					}
																																				} else {
																																					c.s8(0x2540, 1);
																																				}
																																			} else {
																																				c.s8(0x2539, 1);
																																				c.s8(0x253A, 0);
																																			}
																																		}
																																	} else {
																																		c.s8(0x253E, 0);
																																		c.s8(0x253F, 1);
																																	}
																																} else {
																																	c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x18))); // DialogAskForItem
																																	if (c.g8(g_dlgChosenItem) != 58) {
																																		c.s8(g_dlgNpcNode, 44);
																																	} else {
																																		c.s8(g_dlgNpcNode, 43);
																																	}
																																}
																															} else {
																																if (c.g8(0x253E)) {
																																	c.s8(g_dlgOption3, 53);
																																}
																																c.s8(g_dlgOption1, 51);
																																c.s8(g_dlgOption2, 52);
																															}
																														} else {
																															c.s8(0x253B, 1);
																															c.s8(0x253C, 0);
																														}
																													} else {
																														c.s8(0x253A, 1);
																													}
																												} else {
																													c.s8(0x2541, 1);
																												}
																											} else {
																												c.s8(g_dlgOption1, 2);
																												c.s8(g_dlgOption2, 3);
																												if (c.g8(0x2541)) {
																													if (c.g8(0x253C)) {
																														c.s8(g_dlgOption3, 30);
																													}
																												}
																											}
																										} else {
																											c.s8(0x253D, 1);
																										}
																									} else {
																										if (c.argB(6) == 90) {
																											if (c.argB(4) == 1) {
																												c.s8(0x2556, 1);
																												c.s8(0x2554, 1);
																												c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x3).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x04AE)).w(0x1F).w(0x1).w(0x14C).w(0xFC).w(0x178).w(0x15D).w(c.g8(0x2554)).w(0x11B).w(0x166).w(0x77)); // DefineHotspot "Gusmar"
																												c.callFar(22, 0x0003, Args().w(0x10B).w(0xDD).w(0x59E).w(0x5EF8).w(0x6).w(0x0).w(0x1).w(0x147).w(0xFA).w(0x3).w(0xB7).w(0xC97).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
																												c.callFar(5, 0x20CE, Args().w(0x858).w(0xC2DC)); // LoadMask
																											}
																										} else {
																											if (c.argB(6) == 93) {
																												if (c.argB(4) != 1) {
																													if (c.argB(4) != 2) {
																														if (c.argB(4) != 3) {
																															if (c.argB(4) != 4) {
																																if (c.argB(4) != 5) {
																																	if (c.argB(4) != 6) {
																																		if (c.argB(4) == 7) {
																																			c.s8(0x2591, 1);
																																			c.s8(0x2589, 0);
																																			c.s8(0x2590, 1);
																																		}
																																	} else {
																																		c.s8(0x258F, 0);
																																		c.s8(0x2590, 1);
																																	}
																																} else {
																																	if (c.g8(0x2590)) {
																																		c.s8(g_dlgNpcNode, 11);
																																	} else {
																																		if (c.g8(0x258F)) {
																																			c.s8(g_dlgNpcNode, 14);
																																		} else {
																																			c.s8(g_dlgNpcNode, 12);
																																			c.s8(0x258F, 1);
																																		}
																																	}
																																}
																															} else {
																																c.s8(0x258D, 0);
																																c.s8(0x258E, 1);
																															}
																														} else {
																															c.s8(0x258B, 0);
																															c.s8(0x258C, 1);
																														}
																													} else {
																														if (c.g8(0x258E)) {
																															c.s8(g_dlgNpcNode, 11);
																														} else {
																															if (c.g8(0x258D)) {
																																c.s8(g_dlgNpcNode, 13);
																															} else {
																																c.s8(g_dlgNpcNode, 12);
																																c.s8(0x258D, 1);
																															}
																														}
																													}
																												} else {
																													if (c.g8(0x258C)) {
																														c.s8(g_dlgNpcNode, 11);
																													} else {
																														if (c.g8(0x258B)) {
																															c.s8(g_dlgNpcNode, 10);
																														} else {
																															c.s8(g_dlgNpcNode, 9);
																															c.s8(0x258B, 1);
																														}
																													}
																												}
																											} else {
																												if (c.argB(6) != 95) {
																													if (c.argB(6) != 96) {
																														if (c.argB(6) == 99) {
																															if (c.argB(4) == 1) {
																																c.callFar(22, 0x0003, Args().w(0xF).w(0x2B).w(0x3F3).w(0x1386).w(0x5).w(0x0).w(0x1).w(0x1C).w(0x60).w(0x9).w(0xB2).w(0x1DF1).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
																																c.callFar(22, 0x01DA, Args().w(0x8).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0)); // SetObjectStates
																															}
																														}
																													} else {
																														if (c.argB(4) == 1) {
																															c.s8(g_leaveRoom, 1);
																															c.s8(0x25C7, 1);
																															c.s8(g_room, 34);
																														}
																													}
																												} else {
																													if (c.argB(4) == 1) {
																														c.s8(0x25C6, 1);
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
																							c.s8(g_room, 23);
																							c.s8(0x25CC, 1);
																						}
																					} else {
																						c.s8(g_leaveRoom, 1);
																						c.s8(g_room, 13);
																						c.s8(0x2485, 1);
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
															c.s8(0x252C, 1);
														}
													} else {
														c.s8(0x24DA, 0);
														c.s8(0x252C, 0);
													}
												} else {
													c.s8(0x257F, 1);
												}
											}
										}
									} else {
										if (c.argB(4) != 1) {
											if (c.argB(4) != 2) {
												if (c.argB(4) != 3) {
													if (c.argB(4) != 4) {
														if (c.argB(4) == 5) {
															c.s8(0x24CE, 1);
														}
													} else {
														c.callFar(19, 0x7503, Args().w(0x26).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // DialogReceiveItem
														c.s8(0x24A1, 1);
													}
												} else {
													c.s8(0x2508, 1);
													c.s8(0x2507, 0);
												}
											} else {
												c.s8(0x2507, 1);
											}
										} else {
											c.s8(0x24B4, 0);
											c.s8(0x2506, 1);
										}
									}
								} else {
									if (c.argB(4) == 1) {
										c.s8(g_leaveRoom, 1);
										c.s8(g_room, 13);
										c.s8(0x2485, 1);
										c.s8(g_chapter, 5);
									}
								}
							} else {
								if (c.argB(4) == 2) {
									c.s8(0x2489, 1);
									c.callFar(22, 0x0003, Args().w(0x0).w(0x0).w(0x3CF).w(0x7C6E).w(0x0).w(0x2).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
									c.callFar(22, 0x01DA, Args().w(c.g8(g_dialogNpcObj)).w(0x8).w(0x9).w(0x1).w(0x1).w(0x1).w(0x1).w(0x1).w(0x1)); // SetObjectStates
									c.s8(g_leaveRoom, 1);
									c.s8(g_room, 27);
									c.s8(0x2433, 1);
									c.s8(0x25CC, 0);
								}
							}
						}
					} else {
						if (c.argB(4) != 1) {
							if (c.argB(4) == 2) {
								c.callFar(19, 0x7503, Args().w(0x1E).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // DialogReceiveItem
								c.s8(0x2450, (uint8_t)(c.g8(0x2450) + 20));
								c.s8(0x2456, 1);
							}
						} else {
							c.callFar(19, 0x7503, Args().w(0x1E).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // DialogReceiveItem
							c.s8(0x2450, (uint8_t)(c.g8(0x2450) + 25));
							c.s8(0x2456, 1);
						}
					}
				} else {
					if (c.argB(4) != 1) {
						if (c.argB(4) == 2) {
							c.s8(0x2458, 1);
						}
					} else {
						c.callFar(19, 0x7503, Args().w(0x1E).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // DialogReceiveItem
						c.s8(0x2450, (uint8_t)(c.g8(0x2450) + 5));
					}
				}
			} else {
				if (c.argB(4) == 1) {
					c.s8(0x2442, 1);
				}
			}
		}
	}
}

// procedure DialogEvents2   (19:2589), derived by tools/derive_setup.py
void DialogEvents2(Ctx &c) {
	if (c.argB(6) != 1) {
		if (c.argB(6) != 2) {
			if (c.argB(6) == 3) {
				if (c.argB(4) != 1) {
					if (c.argB(4) != 2) {
						if (c.argB(4) != 3) {
							if (c.argB(4) != 4) {
								if (c.argB(4) != 5) {
									if (c.argB(4) != 6) {
										if (c.argB(4) != 7) {
											if (c.argB(4) == 8) {
												c.s8(0x23D7, 1);
												c.s8(0x23D9, 1);
												c.s8(0x23DA, 1);
											}
										} else {
											c.s8(0x23DE, 1);
											c.callFar(22, 0x0003, Args().w(0x0).w(0x0).w(0x398).w(0x841F).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
											c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x1).w(0x0).w(0x0)); // SetHotspotState
											c.s8(g_chapter, 15);
										}
									} else {
										c.s8(g_leaveRoom, 1);
										c.s8(g_room, 7);
										c.s8(0x23DB, 1);
										c.s8(0x23D9, 1);
										c.s8(0x23DA, 1);
									}
								} else {
									c.s8(0x23DC, 1);
								}
							} else {
								c.s8(0x23D8, 1);
							}
						} else {
							c.s8(0x23D7, 1);
						}
					} else {
						c.s8(g_leaveRoom, 1);
						c.s8(g_room, 7);
						c.s8(0x23DB, 1);
						c.s8(0x23D9, 1);
						c.s8(0x23DA, 1);
					}
				} else {
					c.s8(0x23D6, 1);
				}
			} else {
				if (c.argB(6) == 5) {
					if (c.argB(4) != 1) {
						if (c.argB(4) != 2) {
							if (c.argB(4) != 3) {
								if (c.argB(4) != 4) {
									if (c.argB(4) != 5) {
										if (c.argB(4) != 6) {
											if (c.argB(4) != 7) {
												if (c.argB(4) == 8) {
													if (c.g8(0x2400)) {
														if (c.g8(0x2401)) {
															if (c.g8(0x2402)) {
																c.s8(g_dlgOption1, 25);
															} else {
																c.s8(g_dlgOption1, 12);
															}
														} else {
															if (c.g8(0x2402)) {
																c.s8(g_dlgOption1, 11);
															} else {
																c.s8(g_dlgOption1, 11);
																c.s8(g_dlgOption2, 12);
															}
														}
													} else {
														if (c.g8(0x2401)) {
															if (c.g8(0x2402)) {
																c.s8(g_dlgOption1, 10);
															} else {
																c.s8(g_dlgOption1, 10);
																c.s8(g_dlgOption2, 12);
															}
														} else {
															if (c.g8(0x2402)) {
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
														if (c.g8(0x2404)) {
															if (c.g8(0x2400)) {
																if (c.g8(0x2401)) {
																	if (c.g8(0x2402)) {
																		c.s8(g_dlgOption1, 25);
																	} else {
																		c.s8(g_dlgOption1, 12);
																	}
																} else {
																	if (c.g8(0x2402)) {
																		c.s8(g_dlgOption1, 11);
																	} else {
																		c.s8(g_dlgOption1, 11);
																		c.s8(g_dlgOption2, 12);
																	}
																}
															} else {
																if (c.g8(0x2401)) {
																	if (c.g8(0x2402)) {
																		c.s8(g_dlgOption1, 10);
																	} else {
																		c.s8(g_dlgOption1, 10);
																		c.s8(g_dlgOption2, 12);
																	}
																} else {
																	if (c.g8(0x2402)) {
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
															if (c.g8(0x2404)) {
																if (c.g8(0x2400)) {
																	if (c.g8(0x2401)) {
																		if (c.g8(0x2402)) {
																			c.s8(g_dlgOption1, 25);
																		} else {
																			c.s8(g_dlgOption1, 12);
																		}
																	} else {
																		if (c.g8(0x2402)) {
																			c.s8(g_dlgOption1, 11);
																		} else {
																			c.s8(g_dlgOption1, 11);
																			c.s8(g_dlgOption2, 12);
																		}
																	}
																} else {
																	if (c.g8(0x2401)) {
																		if (c.g8(0x2402)) {
																			c.s8(g_dlgOption1, 10);
																		} else {
																			c.s8(g_dlgOption1, 10);
																			c.s8(g_dlgOption2, 12);
																		}
																	} else {
																		if (c.g8(0x2402)) {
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
																	c.s8(0x2405, 1);
																	c.s8(0x23FF, (uint8_t)(c.g8(0x23FF) + 1));
																	c.s8(g_chapter, 9);
																	c.s8(g_leaveRoom, 1);
																	c.s8(g_room, 10);
																}
															} else {
																c.s8(0x2405, 1);
																c.s8(g_leaveRoom, 1);
																c.s8(g_chapter, 9);
																c.s8(g_room, 10);
															}
														}
													}
												}
											} else {
												c.s8(0x2404, 1);
											}
										} else {
											c.s8(0x2403, 1);
										}
									} else {
										c.s8(0x2402, 1);
									}
								} else {
									c.s8(0x2401, 1);
								}
							} else {
								c.s8(0x2400, 1);
							}
						} else {
							c.s8(0x23FE, 1);
						}
					} else {
						c.s8(0x23FF, (uint8_t)(c.g8(0x23FF) + 1));
					}
				} else {
					if (c.argB(6) == 6) {
						if (c.argB(4) != 1) {
							if (c.argB(4) != 2) {
								if (c.argB(4) != 4) {
									if (c.argB(4) != 5) {
										if (c.argB(4) == 6) {
											c.s8(0x2450, (uint8_t)(c.g8(0x2450) - 3));
											c.s8(0x251B, 0);
											c.s8(0x251A, 1);
										}
									} else {
										c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x15))); // DialogAskForItem
										if (c.g8(g_dlgChosenItem) != 30) {
											if (c.g8(g_dlgChosenItem) != 30) {
												c.s8(g_dlgNpcNode, 9);
											} else {
												if (c.g8(0x2450) >= 3) {
													c.s8(g_dlgNpcNode, 9);
												} else {
													c.s8(g_dlgNpcNode, 8);
												}
											}
										} else {
											if (c.g8(0x2450) <= 2) {
												c.s8(g_dlgNpcNode, 8);
											} else {
												c.s8(g_dlgNpcNode, 7);
											}
										}
									}
								} else {
									c.s8(0x251A, 0);
									c.s8(0x251B, 1);
								}
							} else {
								c.s8(0x251C, 1);
							}
						} else {
							if (c.g8(0x251A)) {
								c.s8(g_dlgOption1, 5);
								c.s8(g_dlgOption2, 6);
							} else {
								if (c.g8(0x251B)) {
									c.s8(g_dlgOption1, 6);
									c.s8(g_dlgOption2, 7);
								} else {
									c.s8(g_dlgOption1, 6);
								}
							}
						}
					} else {
						if (c.argB(6) == 8) {
							if (c.argB(4) != 2) {
								if (c.argB(4) != 3) {
									if (c.argB(4) != 4) {
										if (c.argB(4) != 5) {
											if (c.argB(4) != 6) {
												if (c.argB(4) != 7) {
													if (c.argB(4) != 8) {
														if (c.argB(4) == 10) {
															c.s8(0x250F, 1);
															c.s8(0x250C, 0);
														}
													} else {
														c.callFar(22, 0x0849, Args().w(0x2B)); // InventoryRemove
														c.callFar(22, 0x0508, Args()); // HotspotsEnable
														c.callFar(19, 0x7503, Args().w(0x2E).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // DialogReceiveItem
														c.s8(0x2517, 1);
													}
												} else {
													c.s8(0x250D, 1);
												}
											} else {
												c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x1C))); // DialogAskForItem
												if (c.g8(g_dlgChosenItem) != 43) {
													c.s8(g_dlgNpcNode, 21);
												} else {
													c.s8(g_dlgNpcNode, 20);
													c.s8(0x250E, 0);
												}
											}
										} else {
											c.s8(0x250C, 1);
											c.s8(0x250D, 0);
											c.s8(0x2450, (uint8_t)(c.g8(0x2450) - 10));
										}
									} else {
										c.s8(0x250C, 1);
										c.s8(0x250D, 0);
									}
								} else {
									c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x1C))); // DialogAskForItem
									if (c.g8(g_dlgChosenItem) != 30) {
										if (c.g8(g_dlgChosenItem) != 30) {
											c.s8(g_dlgNpcNode, 19);
										} else {
											if (c.g8(0x2450) >= 10) {
												c.s8(g_dlgNpcNode, 19);
											} else {
												c.s8(g_dlgNpcNode, 15);
											}
										}
									} else {
										if (c.g8(0x2450) <= 9) {
											c.s8(g_dlgNpcNode, 15);
										} else {
											c.s8(g_dlgNpcNode, 14);
										}
									}
								}
							} else {
								c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x1C))); // DialogAskForItem
								if (c.g8(g_dlgChosenItem) != 30) {
									if (c.g8(g_dlgChosenItem) != 30) {
										c.s8(g_dlgNpcNode, 18);
									} else {
										if (c.g8(0x2450) >= 20) {
											c.s8(g_dlgNpcNode, 18);
										} else {
											c.s8(g_dlgNpcNode, 13);
										}
									}
								} else {
									if (c.g8(0x2450) <= 19) {
										c.s8(g_dlgNpcNode, 13);
									} else {
										c.s8(g_dlgNpcNode, 12);
									}
								}
							}
						} else {
							if (c.argB(6) == 10) {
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
												c.s8(0x2564, 1);
											}
										} else {
											c.callFar(22, 0x0003, Args().w(0xFF).w(0x47).w(0x5E9).w(0x8ED3).w(0x6).w(0x0).w(0x1).w(0x1E4).w(0x5D).w(0x9).w(0xC4).w(0xC0EE).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
											c.callFar(22, 0x018C, Args().w(0x0).w(0x0).w(0x0).w(0x213).w(0xDF).w(0x77).w(0x1)); // SeqHeroExit
											c.callFar(22, 0x01DA, Args().w(c.g8(g_dialogNpcObj)).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0)); // SetObjectStates
											c.s8(0x256A, 1);
										}
									} else {
										c.callFar(22, 0x00BD, Args().w(0x127).w(0x1B).w(0x13F).w(0x0).w(0x5A1).w(0xB5F).w(0x5A3).w(0x545E).w(0x6).w(0x0).w(0x1).w(0x12B).w(0x5C).w(0x9).w(0xBD).w(0x65D1).w(0x12).w(0x0).w(0x0).w(0x0)); // SeqSetup2
										c.callFar(22, 0x01DA, Args().w(0x4).w(0x5).w(c.g8(g_dialogNpcObj)).w(0x1).w(0x1).w(0x1).w(0x1).w(0x1).w(0x1)); // SetObjectStates
										c.s8(0x257D, 1);
										c.s8(0x256B, 0);
									}
								} else {
									c.callFar(22, 0x0003, Args().w(0xFF).w(0x47).w(0x5E9).w(0x8ED3).w(0x6).w(0x0).w(0x1).w(0x1E4).w(0x5D).w(0x9).w(0xC4).w(0xC0EE).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
									c.callFar(22, 0x018C, Args().w(0x0).w(0x0).w(0x0).w(0x213).w(0xDF).w(0x77).w(0x1)); // SeqHeroExit
									c.callFar(22, 0x01DA, Args().w(c.g8(g_dialogNpcObj)).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0)); // SetObjectStates
									c.s8(0x2565, 1);
								}
							} else {
								if (c.argB(6) == 11) {
									if (c.argB(4) != 1) {
										if (c.argB(4) == 2) {
											c.callFar(22, 0x0003, Args().w(0x0).w(0x0).w(0x3A4).w(0x91DB).w(0x6).w(0x0).w(0x1).w(0xB).w(0xF3).w(0x0).w(0xA6).w(0x7989).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
											c.callFar(22, 0x01DA, Args().w(0x4).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0).w(0x1).w(0x1).w(0x0)); // SetObjectStates
										}
									} else {
										c.callFar(22, 0x0003, Args().w(0x0).w(0x0).w(0x3A5).w(0xC61E).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
										c.callFar(22, 0x01DA, Args().w(0x4).w(0x5).w(0x0).w(0x1).w(0x1).w(0x0).w(0x1).w(0x1).w(0x0)); // SetObjectStates
										c.s8(g_leaveRoom, 1);
										c.s8(g_room, 12);
									}
								} else {
									if (c.argB(6) == 12) {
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
																		c.s8(0x24D0, 1);
																		c.s8(0x256C, 1);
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
																c.s8(0x2566, 1);
																c.s8(0x2567, 0);
																c.s8(0x2568, 0);
																c.callFar(22, 0x0003, Args().w(0xFF).w(0x47).w(0x5E9).w(0x8ED3).w(0x6).w(0x0).w(0x1).w(0x1E4).w(0x5D).w(0x9).w(0xC4).w(0xC0EE).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
																c.callFar(22, 0x018C, Args().w(0x0).w(0x0).w(0x0).w(0x213).w(0xDF).w(0x77).w(0x1)); // SeqHeroExit
																c.callFar(22, 0x01DA, Args().w(c.g8(g_dialogNpcObj)).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0)); // SetObjectStates
															}
														} else {
															c.s8(0x2568, 1);
															c.callFar(22, 0x0003, Args().w(0xFF).w(0x47).w(0x5E9).w(0x8ED3).w(0x6).w(0x0).w(0x1).w(0x1E4).w(0x5D).w(0x9).w(0xC4).w(0xC0EE).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
															c.callFar(22, 0x018C, Args().w(0x0).w(0x0).w(0x0).w(0x213).w(0xDF).w(0x77).w(0x1)); // SeqHeroExit
															c.callFar(22, 0x01DA, Args().w(c.g8(g_dialogNpcObj)).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0)); // SetObjectStates
														}
													} else {
														c.s8(0x2567, 1);
														c.s8(0x2568, 0);
														c.callFar(22, 0x0003, Args().w(0xFF).w(0x47).w(0x5E9).w(0x8ED3).w(0x6).w(0x0).w(0x1).w(0x1E4).w(0x5D).w(0x9).w(0xC4).w(0xC0EE).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
														c.callFar(22, 0x018C, Args().w(0x0).w(0x0).w(0x0).w(0x213).w(0xDF).w(0x77).w(0x1)); // SeqHeroExit
														c.callFar(22, 0x01DA, Args().w(c.g8(g_dialogNpcObj)).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0)); // SetObjectStates
													}
												} else {
													c.callFar(22, 0x00BD, Args().w(0x127).w(0x1B).w(0x13F).w(0x0).w(0x5A1).w(0xB5F).w(0x5A3).w(0x545E).w(0x6).w(0x0).w(0x1).w(0x12B).w(0x5C).w(0x9).w(0xBD).w(0x65D1).w(0x12).w(0x0).w(0x0).w(0x0)); // SeqSetup2
													c.callFar(22, 0x01DA, Args().w(0x4).w(0x5).w(c.g8(g_dialogNpcObj)).w(0x1).w(0x1).w(0x1).w(0x1).w(0x1).w(0x1)); // SetObjectStates
													c.s8(0x257D, 1);
													c.s8(0x256B, 0);
												}
											} else {
												if (c.g8(0x24E7)) {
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
											c.s8(0x2568, 1);
											c.callFar(22, 0x0003, Args().w(0xFF).w(0x47).w(0x5E9).w(0x8ED3).w(0x6).w(0x0).w(0x1).w(0x1E4).w(0x5D).w(0x9).w(0xC4).w(0xC0EE).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
											c.callFar(22, 0x018C, Args().w(0x0).w(0x0).w(0x0).w(0x213).w(0xDF).w(0x77).w(0x1)); // SeqHeroExit
											c.callFar(22, 0x01DA, Args().w(c.g8(g_dialogNpcObj)).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0)); // SetObjectStates
										}
									} else {
										if (c.argB(6) == 13) {
											if (c.argB(4) != 1) {
												if (c.argB(4) != 2) {
													if (c.argB(4) != 3) {
														if (c.argB(4) != 4) {
															if (c.argB(4) == 5) {
																c.callFar(22, 0x0003, Args().w(0x0).w(0x0).w(0x5EA).w(0x155D).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
																c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0xF).w(0x1).w(0x0)); // SetHotspotState
																c.callFar(22, 0x02DC, Args().w(0x4).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0)); // SeqAfterStates
																c.s8(0x259E, 1);
																if (c.g8(0x24BC)) {
																	c.callFar(22, 0x0849, Args().w(0x40)); // InventoryRemove
																	c.callFar(22, 0x0508, Args()); // HotspotsEnable
																	c.s8(0x24BC, 0);
																}
																if (c.g8(0x2488)) {
																	c.callFar(22, 0x0849, Args().w(0x1A)); // InventoryRemove
																	c.callFar(22, 0x0508, Args()); // HotspotsEnable
																	c.s8(0x2488, 0);
																}
																c.s8(0x2564, 0);
																c.s8(g_leaveRoom, 1);
																c.s8(g_room, 25);
																c.s8(g_chapter, 13);
															} else {
																if (c.argB(4) != 6) {
																	if (c.argB(4) != 7) {
																		if (c.argB(4) != 9) {
																			if (c.argB(4) == 10) {
																				c.s8(g_leaveRoom, 1);
																				c.s8(g_room, 13);
																				c.s8(0x2485, 1);
																				c.s8(g_chapter, 2);
																			}
																		} else {
																			c.callFar(19, 0x7503, Args().w(0x1E).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // DialogReceiveItem
																			c.s8(0x2450, (uint8_t)(c.g8(0x2450) + 50));
																			c.s8(0x259D, 1);
																		}
																	} else {
																		c.callFar(19, 0x7503, Args().w(0x12).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // DialogReceiveItem
																		c.s8(0x2510, 1);
																		c.s8(0x2586, 1);
																	}
																} else {
																	c.callFar(22, 0x0003, Args().w(0x120).w(0xAA).w(0x5E9).w(0x6F75).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
																	c.callFar(22, 0x02DC, Args().w(0x4).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0)); // SeqAfterStates
																}
															}
														} else {
															if (c.g8(0x2564)) {
																if (c.g8(0x2488)) {
																	if (c.g8(0x259D)) {
																		c.s8(g_dlgOption1, 9);
																		c.s8(g_dlgOption2, 11);
																	} else {
																		c.s8(g_dlgOption1, 9);
																		c.s8(g_dlgOption2, 10);
																		c.s8(g_dlgOption3, 11);
																	}
																} else {
																	if (c.g8(0x24BC)) {
																		if (c.g8(0x259D)) {
																			c.s8(g_dlgOption1, 9);
																			c.s8(g_dlgOption2, 11);
																		} else {
																			c.s8(g_dlgOption1, 9);
																			c.s8(g_dlgOption2, 10);
																			c.s8(g_dlgOption3, 11);
																		}
																	} else {
																		if (c.g8(0x259D)) {
																			c.s8(g_dlgOption1, 11);
																		} else {
																			c.s8(g_dlgOption1, 10);
																			c.s8(g_dlgOption2, 11);
																		}
																	}
																}
															} else {
																if (c.g8(0x259D)) {
																	c.s8(g_dlgOption1, 11);
																} else {
																	c.s8(g_dlgOption1, 10);
																	c.s8(g_dlgOption2, 11);
																}
															}
														}
													} else {
														if (c.g8(0x2517)) {
															c.s8(g_dlgOption1, 7);
															if (!c.g8(0x2586)) {
																c.s8(g_dlgOption2, 8);
															}
														} else {
															c.s8(g_dlgOption1, 7);
														}
													}
												} else {
													c.s8(0x2581, 1);
													c.callFar(22, 0x0003, Args().w(0x0).w(0x0).w(0x578).w(0x3CF4).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
													c.callFar(22, 0x018C, Args().w(0x52).w(0x131).w(0x77).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqHeroExit
													c.s8(g_leaveRoom, 1);
													c.s8(g_room, 26);
												}
											} else {
												c.s8(0x2581, 1);
											}
										} else {
											if (c.argB(6) == 14) {
												if (c.argB(4) != 1) {
													if (c.argB(4) == 2) {
														c.s8(0x256B, 0);
														c.s8(0x24D2, 1);
														c.s8(0x2582, 1);
														c.callFar(22, 0x0003, Args().w(0xFF).w(0x47).w(0x68E).w(0x8480).w(0x6).w(0x0).w(0x1).w(0x1E4).w(0x5D).w(0x9).w(0xC4).w(0xEE06).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
														c.callFar(22, 0x018C, Args().w(0x0).w(0x0).w(0x0).w(0x213).w(0xDF).w(0x77).w(0x1)); // SeqHeroExit
														c.callFar(22, 0x01DA, Args().w(c.g8(g_dialogNpcObj)).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0)); // SetObjectStates
													}
												} else {
													c.callFar(22, 0x00BD, Args().w(0x127).w(0x1B).w(0x13F).w(0x0).w(0x5A1).w(0xB5F).w(0x5A3).w(0x545E).w(0x6).w(0x0).w(0x1).w(0x12B).w(0x5C).w(0x9).w(0xBD).w(0x65D1).w(0x12).w(0x0).w(0x0).w(0x0)); // SeqSetup2
													c.callFar(22, 0x01DA, Args().w(0x4).w(0x5).w(c.g8(g_dialogNpcObj)).w(0x1).w(0x1).w(0x1).w(0x1).w(0x1).w(0x1)); // SetObjectStates
													c.s8(0x257D, 1);
												}
											} else {
												if (c.argB(6) == 15) {
													if (c.argB(4) != 1) {
														if (c.argB(4) != 2) {
															if (c.argB(4) != 3) {
																if (c.argB(4) != 4) {
																	if (c.argB(4) != 5) {
																		if (c.argB(4) != 6) {
																			if (c.argB(4) == 7) {
																				c.callFar(22, 0x0003, Args().w(0x156).w(0xBE).w(0x57F).w(0xE609).w(0x6).w(0x0).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
																				c.s8(g_leaveRoom, 1);
																				c.s8(g_room, 22);
																				c.s8(0x2512, 0);
																			}
																		} else {
																			c.callFar(22, 0x0003, Args().w(0x156).w(0xBE).w(0x57F).w(0x958F).w(0x6).w(0x0).w(0x1).w(0x18F).w(0xCF).w(0x9).w(0xAC).w(0xA80D).w(0x0).w(0xFFFF).w(0x12).w(0x1)); // SeqSetup1
																			c.s8(0x2510, 0);
																		}
																	} else {
																		if (c.g8(0x2510)) {
																			c.s8(g_dlgOption1, 12);
																			c.s8(g_dlgOption2, 13);
																		} else {
																			c.s8(g_dlgOption1, 13);
																		}
																	}
																} else {
																	c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x16))); // DialogAskForItem
																	if (c.g8(g_dlgChosenItem) != 18) {
																		c.s8(g_dlgNpcNode, 7);
																	} else {
																		c.s8(g_dlgNpcNode, 6);
																	}
																}
															} else {
																c.s8(0x2511, 1);
															}
														} else {
															if (c.g8(0x2510)) {
																if (c.g8(0x2511)) {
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
														if (c.g8(0x2510)) {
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
													if (c.argB(6) == 16) {
														if (c.argB(4) != 1) {
															if (c.argB(4) != 3) {
																if (c.argB(4) != 4) {
																	if (c.argB(4) != 5) {
																		if (c.argB(4) != 6) {
																			if (c.argB(4) != 7) {
																				if (c.argB(4) == 8) {
																					c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x15))); // DialogAskForItem
																					if (c.g8(g_dlgChosenItem) != 57) {
																						c.s8(g_dlgNpcNode, 16);
																					} else {
																						c.s8(g_dlgNpcNode, 15);
																						c.callFar(22, 0x0849, Args().w(0x39)); // InventoryRemove
																						c.callFar(22, 0x0508, Args()); // HotspotsEnable
																						c.s8(0x2538, 0);
																					}
																				}
																			} else {
																				if (c.g8(0x2511)) {
																					c.s8(g_dlgNpcNode, 9);
																				} else {
																					c.s8(g_dlgNpcNode, 10);
																				}
																			}
																		} else {
																			if (c.g8(0x251E)) {
																				c.s8(g_dlgNpcNode, 7);
																			} else {
																				c.s8(g_dlgNpcNode, 8);
																			}
																		}
																	} else {
																		c.s8(g_leaveRoom, 1);
																		c.s8(g_room, 26);
																	}
																} else {
																	c.s8(g_leaveRoom, 1);
																	c.s8(g_room, 13);
																	c.s8(0x2485, 1);
																	c.s8(g_chapter, 3);
																	c.callFar(22, 0x9AD0, Args()); // InventoryRemoveColoredKeys
																}
															}
														} else {
															c.s8(0x2533, 1);
														}
													} else {
														if (c.argB(6) == 17) {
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
																													if (c.g8(g_dlgChosenItem) != 47) {
																														c.s8(g_dlgNpcNode, 21);
																													} else {
																														c.s8(g_dlgNpcNode, 20);
																														c.s8(0x25A7, 1);
																														c.s8(0x251F, 0);
																														c.callFar(22, 0x0849, Args().w(0x2F)); // InventoryRemove
																														c.callFar(22, 0x0508, Args()); // HotspotsEnable
																														c.s8(0x251E, (uint8_t)(c.g8(0x251E) - 1));
																													}
																												}
																											} else {
																												if (c.g8(0x25A7)) {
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
																											c.callFar(19, 0x7503, Args().w(0x2F).w(0x4).w(0x1B5).w(0xCE).w(0x9).w(0xBB).w(0x3471).w(0x18)); // DialogReceiveItem
																											c.s8(0x251F, 1);
																											c.s8(0x251E, (uint8_t)(c.g8(0x251E) + 1));
																										}
																									} else {
																										if (c.g8(0x25A7)) {
																											c.s8(g_dlgNpcNode, 26);
																										} else {
																											c.s8(g_dlgNpcNode, 15);
																										}
																									}
																								} else {
																									c.s8(0x25A3, 0);
																									c.s8(0x25A4, 0);
																									c.s8(0x25A5, 0);
																									c.s8(0x25A2, 1);
																								}
																							} else {
																								if (c.g8(0x25A3)) {
																									if (c.g8(0x25A4)) {
																										if (c.g8(0x25A5)) {
																											if (c.g8(0x25A6)) {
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
																							if (c.g8(0x25A3)) {
																								if (c.g8(0x25A4)) {
																									if (c.g8(0x25A5)) {
																										if (c.g8(0x25A6)) {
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
																						if (c.g8(0x25A3)) {
																							if (c.g8(0x25A4)) {
																								if (c.g8(0x25A5)) {
																									if (c.g8(0x25A6)) {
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
																					if (c.g8(0x25A3)) {
																						if (c.g8(0x25A4)) {
																							if (c.g8(0x25A5)) {
																								if (c.g8(0x25A6)) {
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
																				if (c.g8(0x25A2)) {
																					c.s8(g_dlgNpcNode, 14);
																				} else {
																					c.s8(g_dlgNpcNode, 13);
																				}
																				c.s8(0x25A6, 1);
																			}
																		} else {
																			if (c.g8(0x25A2)) {
																				c.s8(g_dlgNpcNode, 12);
																			} else {
																				c.s8(g_dlgNpcNode, 11);
																			}
																			c.s8(0x25A5, 1);
																		}
																	} else {
																		if (c.g8(0x25A2)) {
																			c.s8(g_dlgNpcNode, 10);
																		} else {
																			c.s8(g_dlgNpcNode, 9);
																		}
																		c.s8(0x25A4, 1);
																	}
																} else {
																	if (c.g8(0x25A2)) {
																		c.s8(g_dlgNpcNode, 8);
																	} else {
																		c.s8(g_dlgNpcNode, 7);
																	}
																	c.s8(0x25A3, 1);
																}
															} else {
																c.s8(0x25A1, 1);
															}
														} else {
															if (c.argB(6) == 20) {
																if (c.argB(4) != 1) {
																	if (c.argB(4) != 2) {
																		if (c.argB(4) != 3) {
																			if (c.argB(4) == 4) {
																				c.callFar(22, 0x0003, Args().w(0x0).w(0x0).w(0x578).w(0x3CF4).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
																				c.callFar(22, 0x01DA, Args().w(0x9).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0)); // SetObjectStates
																				c.callFar(22, 0x018C, Args().w(0x15C).w(0x138).w(0x77).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqHeroExit
																				c.s8(0x3D23, 3);
																				c.callFar(24, 0x3D65, Args().p(c.ds((uint16_t)((uint16_t)(c.g8(g_dialogNpcObj) * 0x377) + 0x3633))).w(0x3)); // SpriteSetFree
																				c.callFar(24, 0x401D, Args().p(c.ds((uint16_t)((uint16_t)(c.g8(g_dialogNpcObj) * 0x377) + 0x3633))).w(0x138).w(0x8AE3).w(0x0)); // SpriteSetLoad
																				c.callFar(24, 0x3CBB, Args().p(c.ds((uint16_t)((uint16_t)(c.g8(g_dialogNpcObj) * 0x377) + 0x3633))).w(0x15C).w(0x138).w(0x1).w(0x451F).w(0x77).w(0x4).w(0x4).w(0x0).w(0x0)); // ObjectInit
																				c.callFar(24, 0x4D6B, Args().p(c.ds((uint16_t)((uint16_t)(c.g8(g_dialogNpcObj) * 0x377) + 0x3633))).w(0x1).w(0x2)); // ObjectSetAnimMode8
																				c.s8((uint16_t)((uint16_t)(c.g8(g_dialogNpcObj) * 0x377) + 0x3985), 0);
																				c.s8((uint16_t)((uint16_t)(c.g8(g_dialogNpcObj) * 0x377) + 0x3635), 255);
																			}
																		} else {
																			c.s8(g_leaveRoom, 1);
																			c.s8(g_room, 13);
																			c.s8(0x2485, 1);
																			c.s8(g_chapter, 5);
																		}
																	} else {
																		c.callFar(22, 0x0849, Args().w(0xB)); // InventoryRemove
																		c.callFar(22, 0x0508, Args()); // HotspotsEnable
																		c.s8(0x240B, 0);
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
				c.s8(g_room, 62);
			}
		}
	} else {
		c.s8(0x23EA, 1);
	}
}

// procedure DialogEvents3   (19:3A52), derived by tools/derive_setup.py
void DialogEvents3(Ctx &c) {
	constexpr int SEG = 19;
	if (c.argB(6) == 21) {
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
									c.s8(0x2468, 1);
								}
							}
						}
					} else {
						if (c.g8(0x243B)) {
							c.s8(g_dlgOption1, 10);
							c.s8(g_dlgOption2, 11);
							c.s8(g_dlgOption3, 45);
						} else {
							c.s8(g_dlgOption1, 10);
							c.s8(g_dlgOption2, 11);
						}
					}
				} else {
					if (c.g8(0x243B)) {
						c.s8(g_dlgOption1, 13);
						c.s8(g_dlgOption2, 14);
						c.s8(g_dlgOption3, 45);
					} else {
						c.s8(g_dlgOption1, 13);
						c.s8(g_dlgOption2, 14);
					}
				}
			} else {
				if (c.g8(0x243B)) {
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
			c.s8(0x243B, 1);
		}
	} else {
		if (c.argB(6) == 22) {
			if (c.argB(4) != 1) {
				if (c.argB(4) != 2) {
					if (c.argB(4) != 3) {
						if (c.argB(4) != 4) {
							if (c.argB(4) != 6) {
								if (c.argB(4) != 7) {
									if (c.argB(4) != 9) {
										if (c.argB(4) != 10) {
											if (c.argB(4) == 12) {
												c.s8(0x2471, 1);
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
								c.s8(0x247B, 1);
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
			if (c.argB(6) == 23) {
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
																	if (c.g8(0x2476)) {
																		c.callFar(22, 0x00BD, Args().w(0x141).w(0x8F).w(0x141).w(0x6D).w(0x40C).w(0x6FA7).w(0x425).w(0xCED0).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0xFFFF).w(0x15).w(0x0)); // SeqSetup2
																	} else {
																		c.callFar(22, 0x00BD, Args().w(0x141).w(0x8F).w(0x141).w(0x6D).w(0x41E).w(0xFF5A).w(0x425).w(0xCED0).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0xFFFF).w(0x15).w(0x0)); // SeqSetup2
																	}
																	c.s8(0x2466, 0);
																	c.s8(0x2470, 0);
																	c.s8(0x251D, 1);
																	c.s8(g_leaveRoom, 1);
																	c.s8(g_chapter, 10);
																	c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x39F7)).w(0x14).w(0x1).w(0x1D0).w(0xF7).w(0x27E).w(0x127).w(0x0).w(0x166).w(0x154).w(0x11)); // DefineHotspot "Flugdrache"
																} else {
																	if (c.argB(4) != 15) {
																		if (c.argB(4) == 2) {
																			c.s8(0x247C, 1);
																		}
																	} else {
																		c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x14))); // DialogAskForItem
																		if (c.g8(g_dlgChosenItem) != 21) {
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
												if (c.g8(0x2466)) {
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
								c.s8(0x2477, 0);
								c.callFar(22, 0x0003, Args().w(0x141).w(0x8F).w(0x55D).w(0x4A80).w(0x5).w(0x0).w(0x1).w(0x1ED).w(0x118).w(0x9).w(0xB4).w(0x899A).w(0x1A).w(0x0).w(0x0).w(0x1)); // SeqSetup1
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x39EF)).w(0x1A).w(0x1).w(0x1ED).w(0x117).w(0x1F7).w(0x121).w(c.g8(0x2477)).w(0x166).w(0x154).w(0x11)); // DefineHotspot "Golanuß"
							}
						} else {
							c.callFar(22, 0x0003, Args().w(0x71).w(0x77).w(0x582).w(0xD676).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
							c.s8(g_leaveRoom, 1);
							c.s8(g_chapter, 11);
							c.s8(g_room, 41);
							c.s8(0x249E, 1);
						}
					} else {
						c.callFar(22, 0x0003, Args().w(0x7A).w(0x6A).w(0x582).w(0x7E11).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
					}
				}
			} else {
				if (c.argB(6) == 24) {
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
																				if (c.g8(0x2436)) {
																					c.s8(g_dlgNpcNode, 0);
																				} else {
																					c.s8(g_dlgNpcNode, 54);
																				}
																			}
																		} else {
																			c.s8(0x2599, 1);
																		}
																	} else {
																		c.s8(0x259A, 1);
																	}
																} else {
																	if (c.g8(0x259A)) {
																		c.s8(g_dlgOption1, 90);
																		c.s8(g_dlgOption2, 91);
																		c.s8(g_dlgOption3, 92);
																	} else {
																		if (c.g8(0x2436)) {
																			c.s8(g_dlgOption1, 90);
																			c.s8(g_dlgOption2, 91);
																			c.s8(g_dlgOption3, 92);
																		} else {
																			if (c.g8(0x2599)) {
																				c.s8(g_dlgOption1, 93);
																				c.s8(g_dlgOption2, 94);
																				c.s8(g_dlgOption3, 95);
																			}
																		}
																	}
																}
															} else {
																c.s8(0x2597, 1);
																c.s8(0x2596, 0);
															}
														} else {
															c.s8(0x25B4, 1);
															c.s8(0x2518, 1);
															c.s8(0x2436, 1);
															c.s16(0x24CA, (uint16_t)(c.g16(0x24CA) - 10));
															c.s8(0x2596, 0);
															c.s8(0x2597, 0);
															c.s8(0x259A, 0);
															c.s8(0x2599, 0);
															if ((int16_t)c.g16(0x24CA) <= 5) {
																if ((int16_t)c.g16(0x24CA) < 0) {
																	c.s16(0x24CC, (uint16_t)(c.g16(0x24CC) - 1));
																}
															} else {
																c.s16(0x24CC, (uint16_t)(c.g16(0x24CC) + 1));
															}
														}
													} else {
														c.s8(0x25B4, 1);
														c.s8(0x2518, 1);
														c.s8(0x2436, 1);
														c.s8(0x2596, 0);
														c.s8(0x2597, 0);
														c.s8(0x259A, 0);
														c.s8(0x2599, 0);
														if ((int16_t)c.g16(0x24CA) <= 5) {
															if ((int16_t)c.g16(0x24CA) < 0) {
																c.s16(0x24CC, (uint16_t)(c.g16(0x24CC) - 1));
															}
														} else {
															c.s16(0x24CC, (uint16_t)(c.g16(0x24CC) + 1));
														}
													}
												} else {
													c.s8(0x25B4, 1);
													c.s8(0x2518, 1);
													c.s8(0x2436, 1);
													c.s16(0x24CA, (uint16_t)(c.g16(0x24CA) + 10));
													c.s8(0x2596, 0);
													c.s8(0x2597, 0);
													c.s8(0x259A, 0);
													c.s8(0x2599, 0);
													if ((int16_t)c.g16(0x24CA) <= 5) {
														if ((int16_t)c.g16(0x24CA) < 0) {
															c.s16(0x24CC, (uint16_t)(c.g16(0x24CC) - 1));
														}
													} else {
														c.s16(0x24CC, (uint16_t)(c.g16(0x24CC) + 1));
													}
												}
											} else {
												c.s8(0x25B4, 1);
												c.s8(0x2518, 1);
												c.s8(0x2436, 1);
												if ((int16_t)c.g16(0x24CA) > 5) {
													c.s16(0x24CC, (uint16_t)(c.g16(0x24CC) + 1));
												}
											}
										} else {
											c.s16(0x24CA, (uint16_t)(c.g16(0x24CA) - 10));
										}
									} else {
										c.s16(0x24CA, (uint16_t)(c.g16(0x24CA) + 10));
									}
								} else {
									c.s8(0x25B4, 1);
									c.s8(0x2518, 1);
									c.s8(0x2599, 1);
									c.s8(0x2436, 1);
									c.s8(0x259A, 0);
									c.s8(0x2596, 0);
									c.s8(0x2597, 0);
								}
							} else {
								c.s8(0x2596, 0);
								c.s8(0x2597, 0);
								c.s8(0x259A, 1);
							}
						} else {
							c.s8(0x2598, 1);
						}
					} else {
						if (c.g8(0x2596)) {
							c.s8(0x2596, 0);
							c.s8(0x2597, 1);
						} else {
							c.s8(0x2596, 1);
						}
					}
				} else {
					if (c.argB(6) == 25) {
						if (c.argB(4) != 1) {
							if (c.argB(4) != 2) {
								if (c.argB(4) != 3) {
									if (c.argB(4) != 4) {
										if (c.argB(4) != 5) {
											if (c.argB(4) == 6) {
												c.callFar(22, 0x0003, Args().w(0x0).w(0x0).w(0x6BD).w(0x4FDA).w(0xA).w(0x0).w(0x1).w(0x115).w(0x113).w(0x9).w(0xCB).w(0x6621).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
												c.callFar(22, 0x032E, Args().w(0x41).w(0x128).w(0x9).w(0xCB).w(0x6C4A).w(0x0)); // PlaceObject
												c.callFar(22, 0x032E, Args().w(0x1E3).w(0x127).w(0x9).w(0xCB).w(0x75A2).w(0x0)); // PlaceObject
												c.s8(0x2436, 0);
												c.callFar(5, 0x20CE, Args().w(0x858).w(0xEA90)); // LoadMask
												c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x3A02)).w(0x1C).w(0x1).w(0x44).w(0x12B).w(0x72).w(0x152).w(0x1).w(0x74).w(0x158).w(0x66)); // DefineHotspot "Steinquader"
												c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x3A02)).w(0x1D).w(0x1).w(0x1E4).w(0x127).w(0x214).w(0x152).w(0x1).w(0x1D0).w(0x14F).w(0x11)); // DefineHotspot "Steinquader"
												c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x3A02)).w(0x1E).w(0x1).w(0x125).w(0x120).w(0x13B).w(0x136).w(0x1).w(0x12D).w(0x137).w(0x77)); // DefineHotspot "Steinquader"
												if ((int16_t)c.g16(0x24CA) < 26) {
													if ((int16_t)c.g16(0x24CA) < 16) {
														if ((int16_t)c.g16(0x24CA) < -20) {
															if ((int16_t)c.g16(0x24CA) >= -10000) {
																c.s16(0x24CC, (uint16_t)(c.g16(0x24CC) - 2));
															}
														} else {
															if ((int16_t)c.g16(0x24CA) <= -1) {
																c.s16(0x24CC, (uint16_t)(c.g16(0x24CC) - 1));
															}
														}
													} else {
														c.s16(0x24CC, (uint16_t)(c.g16(0x24CC) + 1));
													}
												} else {
													if ((int16_t)c.g16(0x24CA) <= 10000) {
														c.s16(0x24CC, (uint16_t)(c.g16(0x24CC) + 2));
													}
												}
											}
										} else {
											c.callFar(22, 0x0003, Args().w(0x8B).w(0xB6).w(0x6BA).w(0x5F8A).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
											c.callFar(22, 0x02DC, Args().w(0x4).w(0x5).w(c.g8(g_dialogNpcObj)).w(0x1).w(0x1).w(0x1)); // SeqAfterStates
											c.s8(0x2555, 1);
											c.s8(0x2552, 1);
											c.s8(0x25B5, 1);
											c.s8(0x2550, 1);
										}
									} else {
										c.callFar(22, 0x0003, Args().w(0x8B).w(0xB6).w(0x6B7).w(0x2728).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
										c.callFar(22, 0x02DC, Args().w(0x4).w(0x5).w(c.g8(g_dialogNpcObj)).w(0x1).w(0x1).w(0x1)); // SeqAfterStates
									}
								} else {
									c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x22))); // DialogAskForItem
									if (c.g8(g_dlgChosenItem) != 56) {
										c.s8(g_dlgNpcNode, 16);
									} else {
										c.s8(g_dlgNpcNode, 12);
										c.callFar(22, 0x0849, Args().w(0x38)); // InventoryRemove
										c.callFar(22, 0x0508, Args()); // HotspotsEnable
										c.s8(0x2530, 0);
									}
								}
							} else {
								c.s16(0x24CA, (uint16_t)(c.g16(0x24CA) + 10));
							}
						} else {
							c.s16(0x24CA, (uint16_t)(c.g16(0x24CA) - 10));
						}
					} else {
						if (c.argB(6) == 26) {
							if (c.argB(4) != 1) {
								if (c.argB(4) != 2) {
									if (c.argB(4) != 3) {
										if (c.argB(4) != 4) {
											if (c.argB(4) != 5) {
												if (c.argB(4) != 6) {
													if (c.argB(4) != 7) {
														if (c.argB(4) != 8) {
															if (c.argB(4) == 9) {
																c.s8(0x25C0, 1);
															}
														} else {
															c.s8(0x25B4, 1);
														}
													} else {
														c.s8(0x25B4, 1);
														c.s8(0x25B3, 1);
														c.s8(0x2563, 1);
														c.s8(0x256B, 1);
														c.s16(0x24CA, (uint16_t)(c.g16(0x24CA) + 10));
														if ((int16_t)c.g16(0x24CA) < 26) {
															if ((int16_t)c.g16(0x24CA) < 16) {
																if ((int16_t)c.g16(0x24CA) < -15) {
																	if ((int16_t)c.g16(0x24CA) >= -10000) {
																		c.s16(0x24CC, (uint16_t)(c.g16(0x24CC) - 2));
																	}
																} else {
																	if ((int16_t)c.g16(0x24CA) <= -1) {
																		c.s16(0x24CC, (uint16_t)(c.g16(0x24CC) - 1));
																	}
																}
															} else {
																c.s16(0x24CC, (uint16_t)(c.g16(0x24CC) + 1));
															}
														} else {
															if ((int16_t)c.g16(0x24CA) <= 10000) {
																c.s16(0x24CC, (uint16_t)(c.g16(0x24CC) + 2));
															}
														}
													}
												} else {
													c.s8(0x25B4, 1);
													c.s8(0x25B3, 1);
													c.s8(0x2563, 1);
													c.s8(0x256B, 1);
													c.s16(0x24CA, (uint16_t)(c.g16(0x24CA) - 10));
													if ((int16_t)c.g16(0x24CA) < 26) {
														if ((int16_t)c.g16(0x24CA) < 16) {
															if ((int16_t)c.g16(0x24CA) < -15) {
																if ((int16_t)c.g16(0x24CA) >= -10000) {
																	c.s16(0x24CC, (uint16_t)(c.g16(0x24CC) - 2));
																}
															} else {
																if ((int16_t)c.g16(0x24CA) <= -1) {
																	c.s16(0x24CC, (uint16_t)(c.g16(0x24CC) - 1));
																}
															}
														} else {
															c.s16(0x24CC, (uint16_t)(c.g16(0x24CC) + 1));
														}
													} else {
														if ((int16_t)c.g16(0x24CA) <= 10000) {
															c.s16(0x24CC, (uint16_t)(c.g16(0x24CC) + 2));
														}
													}
												}
											} else {
												c.s8(0x25B4, 1);
												c.s8(0x25B3, 1);
												c.s8(0x2563, 1);
												c.s8(0x256B, 1);
												if ((int16_t)c.g16(0x24CA) < 26) {
													if ((int16_t)c.g16(0x24CA) < 16) {
														if ((int16_t)c.g16(0x24CA) < -15) {
															if ((int16_t)c.g16(0x24CA) >= -10000) {
																c.s16(0x24CC, (uint16_t)(c.g16(0x24CC) - 2));
															}
														} else {
															if ((int16_t)c.g16(0x24CA) <= -1) {
																c.s16(0x24CC, (uint16_t)(c.g16(0x24CC) - 1));
															}
														}
													} else {
														c.s16(0x24CC, (uint16_t)(c.g16(0x24CC) + 1));
													}
												} else {
													if ((int16_t)c.g16(0x24CA) <= 10000) {
														c.s16(0x24CC, (uint16_t)(c.g16(0x24CC) + 2));
													}
												}
											}
										} else {
											if (c.g8(0x25BF)) {
												c.s8(g_dlgOption1, 16);
												c.s8(g_dlgOption2, 17);
											} else {
												c.s8(g_dlgOption1, 14);
												c.s8(g_dlgOption2, 15);
											}
										}
									} else {
										c.s8(0x25BF, 1);
									}
								} else {
									c.s16(0x24CA, (uint16_t)(c.g16(0x24CA) + 10));
								}
							} else {
								c.s16(0x24CA, (uint16_t)(c.g16(0x24CA) - 10));
							}
						} else {
							if (c.argB(6) == 27) {
								if (c.argB(4) != 1) {
									if (c.argB(4) != 2) {
										if (c.argB(4) != 3) {
											if (c.argB(4) != 4) {
												if (c.argB(4) != 5) {
													if (c.argB(4) == 6) {
														c.s8(g_leaveRoom, 1);
														c.s8(g_room, 34);
														c.s8(0x25C5, 1);
														if ((int16_t)c.g16(0x24CA) < 26) {
															if ((int16_t)c.g16(0x24CA) < 16) {
																if ((int16_t)c.g16(0x24CA) < -15) {
																	if ((int16_t)c.g16(0x24CA) >= -10000) {
																		c.s16(0x24CC, (uint16_t)(c.g16(0x24CC) - 2));
																	}
																} else {
																	if ((int16_t)c.g16(0x24CA) <= -1) {
																		c.s16(0x24CC, (uint16_t)(c.g16(0x24CC) - 1));
																	}
																}
															} else {
																c.s16(0x24CC, (uint16_t)(c.g16(0x24CC) + 1));
															}
														} else {
															if ((int16_t)c.g16(0x24CA) <= 10000) {
																c.s16(0x24CC, (uint16_t)(c.g16(0x24CC) + 2));
															}
														}
													}
												} else {
													c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x1F))); // DialogAskForItem
													if (c.g8(g_dlgChosenItem) != 66) {
														c.s8(g_dlgNpcNode, 12);
													} else {
														c.callFar(22, 0x0003, Args().w(0x4C).w(0xA9).w(0x6CD).w(0xC887).w(0x7).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0xFFFF).w(0x42).w(0x1)); // SeqSetup1
														c.s8(g_dlgNpcNode, 11);
														c.s8(0x24EA, 0);
													}
												}
											} else {
												c.callFar(22, 0x00BD, Args().w(0x52).w(0xA7).w(0x10B).w(0xA6).w(0x6C5).w(0xD1B9).w(0x6C9).w(0x352).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup2
												c.callFar(22, 0x02DC, Args().w(0x4).w(0x5).w(c.g8(g_dialogNpcObj)).w(0x1).w(0x1).w(0x1)); // SeqAfterStates
											}
										} else {
											c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x1F))); // DialogAskForItem
											c.s16(0x24CA, (uint16_t)(c.g16(0x24CA) + 10));
											if (c.g8(g_dlgChosenItem) != 66) {
												c.s8(g_dlgNpcNode, 9);
											} else {
												c.callFar(22, 0x0003, Args().w(0x4C).w(0xA9).w(0x6CD).w(0xC887).w(0x7).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0xFFFF).w(0x42).w(0x1)); // SeqSetup1
												c.s8(g_dlgNpcNode, 8);
												c.s8(0x24EA, 0);
											}
										}
									} else {
										c.s16(0x24CA, (uint16_t)(c.g16(0x24CA) - 10));
									}
								} else {
									c.s16(0x24CA, (uint16_t)(c.g16(0x24CA) + 10));
								}
							} else {
								if (c.argB(6) == 28) {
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
												c.s8(0x25C4, 1);
											}
										} else {
											c.s16(0x24CC, (uint16_t)(c.g16(0x24CC) + 1));
											if ((int16_t)c.g16(0x24CC) < 9) {
												if ((int16_t)c.g16(0x24CC) < 5) {
													c.s8(g_dlgNpcNode, 4);
												} else {
													c.s8(g_dlgNpcNode, 5);
												}
											} else {
												if ((int16_t)c.g16(0x24CC) > 1000) {
													c.s8(g_dlgNpcNode, 4);
												} else {
													c.s8(g_dlgNpcNode, 6);
												}
											}
										}
									} else {
										c.s16(0x24CC, (uint16_t)(c.g16(0x24CC) - 1));
										if ((int16_t)c.g16(0x24CC) < 9) {
											if ((int16_t)c.g16(0x24CC) < 5) {
												c.s8(g_dlgNpcNode, 4);
											} else {
												c.s8(g_dlgNpcNode, 5);
											}
										} else {
											if ((int16_t)c.g16(0x24CC) > 1000) {
												c.s8(g_dlgNpcNode, 4);
											} else {
												c.s8(g_dlgNpcNode, 6);
											}
										}
									}
								} else {
									if (c.argB(6) != 29) {
										if (c.argB(6) == 30) {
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
																		c.s8(0x2435, 1);
																	}
																} else {
																	c.s8(0x2435, 1);
																	c.s8(0x2438, 1);
																}
															} else {
																c.s8(g_leaveRoom, 1);
																c.s8(g_room, 13);
																c.s8(0x2485, 1);
																c.s8(g_chapter, 6);
															}
														} else {
															c.s8(0x2437, 1);
														}
													} else {
														if (c.g8(0x2436)) {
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
													c.s8(0x2434, 1);
												}
											} else {
												c.s8(g_leaveRoom, 1);
												c.s8(g_room, 13);
												c.s8(0x2485, 1);
												c.s8(g_chapter, 6);
											}
										} else {
											if (c.argB(6) == 31) {
												if (c.argB(4) != 1) {
													if (c.argB(4) != 2) {
														if (c.argB(4) != 3) {
															if (c.argB(4) != 4) {
																if (c.argB(4) == 5) {
																	c.callFar(19, 0x7503, Args().w(0x23).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // DialogReceiveItem
																	c.s8(0x2448, 1);
																	c.s8(0x2453, 1);
																}
															} else {
																c.callFar(19, 0x7503, Args().w(0x23).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // DialogReceiveItem
																c.s8(0x2448, 1);
																c.s8(0x2452, 1);
															}
														} else {
															c.s8(0x2441, 0);
														}
													} else {
														c.callFar(19, 0x7503, Args().w(0x23).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // DialogReceiveItem
														c.s8(0x2448, 1);
														c.s8(0x2451, 1);
													}
												} else {
													c.s8(0x2441, 1);
												}
											} else {
												if (c.argB(6) == 32) {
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
																									if (c.g8(0x24B8)) {
																										c.s8(g_dlgOption1, 10);
																									} else {
																										if (c.g8(0x24B9)) {
																											c.s8(g_dlgOption1, 20);
																										} else {
																											if (c.g8(0x24BA)) {
																												if (c.g8(0x2488)) {
																													c.s8(g_dlgOption1, 23);
																													c.s8(g_dlgOption2, 32);
																													c.s8(g_dlgOption3, 33);
																												} else {
																													if (c.g8(0x24BC)) {
																														c.s8(g_dlgOption1, 23);
																														c.s8(g_dlgOption2, 32);
																														c.s8(g_dlgOption3, 33);
																													} else {
																														if (c.g8(0x24BD)) {
																															c.s8(g_dlgOption1, 23);
																															c.s8(g_dlgOption2, 32);
																															c.s8(g_dlgOption3, 33);
																														} else {
																															if (c.g8(0x24BE)) {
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
																												if (c.g8(0x24BB)) {
																													if (c.g8(0x2488)) {
																														c.s8(g_dlgOption1, 26);
																														c.s8(g_dlgOption2, 32);
																														c.s8(g_dlgOption3, 33);
																													} else {
																														if (c.g8(0x24BC)) {
																															c.s8(g_dlgOption1, 26);
																															c.s8(g_dlgOption2, 32);
																															c.s8(g_dlgOption3, 33);
																														} else {
																															if (c.g8(0x24BD)) {
																																c.s8(g_dlgOption1, 26);
																																c.s8(g_dlgOption2, 32);
																																c.s8(g_dlgOption3, 33);
																															} else {
																																if (c.g8(0x24BE)) {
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
																																		c.s8(0x2543, 1);
																																	}
																																} else {
																																	c.callFar(19, 0x7503, Args().w(0x1E).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // DialogReceiveItem
																																	c.s8(0x2450, (uint8_t)(c.g8(0x2450) + 70));
																																}
																															} else {
																																c.callFar(19, 0x7503, Args().w(0x1E).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // DialogReceiveItem
																																c.s8(0x2450, (uint8_t)(c.g8(0x2450) + 10));
																															}
																														} else {
																															c.callFar(22, 0x0849, Args().w(0x3B)); // InventoryRemove
																															c.callFar(22, 0x0508, Args()); // HotspotsEnable
																															c.s8(0x24BE, 0);
																														}
																													} else {
																														c.s8(0x24BE, 1);
																													}
																												} else {
																													c.callFar(22, 0x0849, Args().w(0x8)); // InventoryRemove
																													c.callFar(22, 0x0508, Args()); // HotspotsEnable
																													c.s8(0x24BD, 0);
																												}
																											} else {
																												c.s8(0x24BD, 1);
																											}
																										} else {
																											if (c.g8(0x24B7)) {
																												c.s8(g_dlgOption1, 7);
																												c.s8(g_dlgOption2, 8);
																											} else {
																												if (c.g8(0x24BA)) {
																													c.s8(g_dlgOption1, 23);
																												} else {
																													if (c.g8(0x24BB)) {
																														c.s8(g_dlgOption1, 26);
																													}
																												}
																											}
																										}
																									} else {
																										c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x12))); // DialogAskForItem
																										if (c.g8(g_dlgChosenItem) != 8) {
																											if (c.g8(g_dlgChosenItem) == 26) {
																												c.s8(g_dlgNpcNode, 23);
																											} else {
																												if (c.g8(g_dlgChosenItem) != 64) {
																													if (c.g8(g_dlgChosenItem) != 59) {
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
																								c.s8(0x24B7, 1);
																							}
																						} else {
																							if (c.g8(0x24B7)) {
																								c.s8(0x24BB, 0);
																							} else {
																								c.s8(0x24BB, 1);
																							}
																						}
																					} else {
																						c.s8(0x24BB, 0);
																					}
																				} else {
																					if (c.g8(0x24B7)) {
																						c.s8(0x24BA, 0);
																					} else {
																						c.s8(0x24BA, 1);
																					}
																				}
																			} else {
																				c.s8(0x24BA, 0);
																			}
																		} else {
																			c.s8(0x24B9, 1);
																		}
																	} else {
																		c.s8(0x24B9, 0);
																	}
																} else {
																	c.s8(0x248F, 1);
																}
															} else {
																c.s8(0x24B8, 1);
															}
														} else {
															c.s8(0x24B8, 0);
														}
													} else {
														c.s8(0x249C, 1);
													}
												} else {
													if (c.argB(6) == 33) {
														if (c.argB(4) != 1) {
															if (c.argB(4) != 2) {
																if (c.argB(4) != 3) {
																	if (c.argB(4) != 4) {
																		if (c.argB(4) == 5) {
																			c.s8(0x2443, 1);
																		}
																	} else {
																		c.callFar(19, 0x7503, Args().w(0x1E).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // DialogReceiveItem
																		c.s8(0x2450, (uint8_t)(c.g8(0x2450) + 35));
																	}
																} else {
																	c.callFar(19, 0x7503, Args().w(0x1E).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // DialogReceiveItem
																	c.s8(0x2450, (uint8_t)(c.g8(0x2450) + 25));
																}
															} else {
																c.callFar(19, 0x7503, Args().w(0x1E).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // DialogReceiveItem
																c.s8(0x2450, (uint8_t)(c.g8(0x2450) + 10));
															}
														} else {
															if (c.g8(0x2453)) {
																c.s8(g_dlgNpcNode, 7);
															} else {
																if (c.g8(0x2452)) {
																	c.s8(g_dlgNpcNode, 6);
																} else {
																	if (c.g8(0x2451)) {
																		c.s8(g_dlgNpcNode, 5);
																	}
																}
															}
														}
													} else {
														if (c.argB(6) == 35) {
															if (c.argB(4) == 1) {
																c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x13))); // DialogAskForItem
																if (c.g8(g_dlgChosenItem) == 32) {
																	c.s8(g_dlgNpcNode, 4);
																	c.s8(0x2444, 0);
																	c.s8(0x245B, 1);
																	c.s8(0x2455, 1);
																	c.s8(0x245C, 0);
																	if (c.g8(0x244B)) {
																		c.s8(0x249F, 1);
																	}
																	c.callFar(22, 0x00BD, Args().w(0x186).w(0xBE).w(0x189).w(0x8D).w(0x3E1).w(0xE339).w(0x3E5).w(0x1CD6).w(0x6).w(0x0).w(0x1).w(0x1C9).w(0xE8).w(0x9).w(0xB0).w(0xEC82).w(0x13).w(0xFFFF).w(0x20).w(0x1)); // SeqSetup2
																	c.callFar(22, 0x941C, Args().w(0x1).w(0x3).w(0x43).w(0x0).w(0x0)); // SetHotspotState
																	c.callFar(22, 0x31DB, Args().w(0x1BE).w(0x96).p(codeStr(c, SEG, 0x3A0E)).p(codeStr(c, SEG, 0x3A32)).p(codeStr(c, SEG, 0x3A51)).p(codeStr(c, SEG, 0x3A51)).p(codeStr(c, SEG, 0x3A51)).w(0x69).w(0x8C).w(0x11)); // SetTalkTarget "Pfui Deibel ! So eine Gemeinheit..." "...wo ist die nächste Dusche ?"
																	c.callFar(22, 0x01DA, Args().w(0x4).w(0x7).w(0x0).w(0x1).w(0x1).w(0x0).w(0x1).w(0x1).w(0x0)); // SetObjectStates
																} else {
																	if (c.g8(g_dlgChosenItem) == 33) {
																		c.s8(g_dlgNpcNode, 4);
																		c.s8(0x2445, 0);
																		c.s8(0x245B, 1);
																		c.s8(0x2455, 1);
																		c.s8(0x245C, 0);
																		if (c.g8(0x244B)) {
																			c.s8(0x249F, 1);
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
															if (c.argB(6) == 36) {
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
																										if (c.g8(g_dlgChosenItem) == 34) {
																											if (c.g8(0x245C)) {
																												c.callFar(22, 0x0003, Args().w(0x186).w(0xBE).w(0x3FD).w(0xDF0E).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0xFFFF).w(0x22).w(0x1)); // SeqSetup1
																												c.callFar(22, 0x02DC, Args().w(0x6).w(0x4).w(0x0).w(0x1).w(0x1).w(0x0)); // SeqAfterStates
																											} else {
																												c.callFar(22, 0x0003, Args().w(0x186).w(0xBE).w(0x3FC).w(0x6304).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0xFFFF).w(0x22).w(0x1)); // SeqSetup1
																												c.callFar(22, 0x02DC, Args().w(0x6).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0)); // SeqAfterStates
																											}
																											c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x92).w(0x1).w(0xFFAB)); // SetHotspotState
																											c.callFar(22, 0x941C, Args().w(0x2).w(0x2).w(0xAC).w(0x0).w(0x0)); // SetHotspotState
																											c.s8(g_dlgNpcNode, 21);
																											c.s8(0x244D, 0);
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
																															if (c.g8(0x245C)) {
																																c.callFar(22, 0x02DC, Args().w(0x6).w(0x4).w(0x0).w(0x1).w(0x1).w(0x0)); // SeqAfterStates
																															} else {
																																c.callFar(22, 0x02DC, Args().w(0x6).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0)); // SeqAfterStates
																															}
																														}
																													} else {
																														c.callFar(22, 0x0003, Args().w(0x186).w(0xBE).w(0x3EE).w(0xBA42).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
																														c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x2D).w(0x1).w(0x4B)); // SetHotspotState
																														c.callFar(22, 0x941C, Args().w(0x2).w(0x2).w(0x4C).w(0x0).w(0x0)); // SetHotspotState
																														if (c.g8(0x245C)) {
																															c.callFar(22, 0x02DC, Args().w(0x6).w(0x4).w(0x0).w(0x1).w(0x1).w(0x0)); // SeqAfterStates
																														} else {
																															c.callFar(22, 0x02DC, Args().w(0x6).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0)); // SeqAfterStates
																														}
																													}
																												} else {
																													c.s8(0x245D, 1);
																												}
																											} else {
																												c.callFar(19, 0x7503, Args().w(0x1E).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // DialogReceiveItem
																												c.s8(0x2450, (uint8_t)(c.g8(0x2450) + 25));
																											}
																										} else {
																											c.s8(0x245E, 1);
																										}
																									}
																								} else {
																									if (c.g8(0x2457)) {
																										c.s8(g_dlgOption1, 1);
																										c.s8(g_dlgOption2, 33);
																										c.s8(g_dlgOption3, 34);
																									} else {
																										if (c.g8(0x2462)) {
																											c.s8(g_dlgOption1, 1);
																											c.s8(g_dlgOption2, 33);
																										} else {
																											c.s8(g_dlgOption1, 1);
																										}
																									}
																								}
																							} else {
																								c.s8(0x245F, 1);
																							}
																						} else {
																							if (c.g8(0x244D)) {
																								c.s8(g_dlgOption1, 20);
																								c.s8(g_dlgOption2, 25);
																							} else {
																								c.s8(g_dlgOption1, 19);
																								c.s8(g_dlgOption2, 20);
																							}
																						}
																					} else {
																						c.s8(0x2460, 1);
																					}
																				} else {
																					c.s8(0x2460, 1);
																				}
																			} else {
																				c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x14))); // DialogAskForItem
																				if (c.g8(g_dlgChosenItem) != 30) {
																					if (c.g8(g_dlgChosenItem) != 30) {
																						c.s8(g_dlgNpcNode, 19);
																					} else {
																						if (c.g8(0x2450) >= 10) {
																							c.s8(g_dlgNpcNode, 19);
																						} else {
																							c.s8(g_dlgNpcNode, 10);
																						}
																					}
																				} else {
																					if (c.g8(0x2450) <= 9) {
																						c.s8(g_dlgNpcNode, 10);
																					} else {
																						c.s8(g_dlgNpcNode, 30);
																						c.s8(0x2450, (uint8_t)(c.g8(0x2450) - 10));
																					}
																				}
																			}
																		} else {
																			c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x14))); // DialogAskForItem
																			if (c.g8(g_dlgChosenItem) != 30) {
																				if (c.g8(g_dlgChosenItem) != 30) {
																					c.s8(g_dlgNpcNode, 18);
																				} else {
																					if (c.g8(0x2450) >= 2) {
																						c.s8(g_dlgNpcNode, 18);
																					} else {
																						c.s8(g_dlgNpcNode, 9);
																					}
																				}
																			} else {
																				if (c.g8(0x2450) <= 1) {
																					c.s8(g_dlgNpcNode, 9);
																				} else {
																					c.s8(g_dlgNpcNode, 8);
																					c.s8(0x2450, (uint8_t)(c.g8(0x2450) - 2));
																				}
																			}
																		}
																	} else {
																		c.s8(0x2461, 1);
																	}
																} else {
																	if (c.g8(0x2461)) {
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
																if (c.argB(6) == 37) {
																	if (c.argB(4) == 1) {
																		c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x14))); // DialogAskForItem
																		if (c.g8(g_dlgChosenItem) == 34) {
																			if (c.g8(0x245C)) {
																				c.callFar(22, 0x0003, Args().w(0x186).w(0xBE).w(0x3FD).w(0xDF0E).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0xFFFF).w(0x22).w(0x1)); // SeqSetup1
																				c.callFar(22, 0x02DC, Args().w(0x6).w(0x4).w(0x0).w(0x1).w(0x1).w(0x0)); // SeqAfterStates
																			} else {
																				c.callFar(22, 0x0003, Args().w(0x186).w(0xBE).w(0x3FC).w(0x6304).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0xFFFF).w(0x22).w(0x1)); // SeqSetup1
																				c.callFar(22, 0x02DC, Args().w(0x6).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0)); // SeqAfterStates
																			}
																			c.s8(g_dlgNpcNode, 2);
																			c.s8(0x244D, 0);
																		} else {
																			c.s8(g_dlgNpcNode, 4);
																		}
																	} else {
																		if (c.argB(4) != 2) {
																			if (c.argB(4) != 3) {
																				if (c.argB(4) != 4) {
																					if (c.argB(4) == 5) {
																						if (c.g8(0x2462)) {
																							c.s8(g_dlgOption1, 7);
																							c.s8(g_dlgOption2, 9);
																						} else {
																							if (c.g8(0x2457)) {
																								c.s8(g_dlgOption1, 7);
																								c.s8(g_dlgOption2, 8);
																								c.s8(g_dlgOption3, 9);
																							} else {
																								c.s8(g_dlgOption1, 9);
																							}
																						}
																					}
																				} else {
																					c.s8(0x245D, 1);
																				}
																			} else {
																				c.callFar(19, 0x7503, Args().w(0x1E).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // DialogReceiveItem
																				c.s8(0x2450, (uint8_t)(c.g8(0x2450) + 25));
																			}
																		} else {
																			if (c.g8(0x2462)) {
																				c.s8(g_dlgOption1, 5);
																				c.s8(g_dlgOption2, 7);
																			} else {
																				if (c.g8(0x2457)) {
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
																	if (c.argB(6) == 38) {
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
																															c.s8(0x3D23, 3);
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
																																	if (c.g8(g_dlgChosenItem) == 32) {
																																		c.s8(g_dlgNpcNode, 26);
																																		c.s8(0x2444, 0);
																																		c.callFar(22, 0x0003, Args().w(0x144).w(0x78).w(0x578).w(0x4067).w(0x5).w(0x0).w(0x1).w(0x1F5).w(0x9D).w(0x9).w(0xB9).w(0x38F9).w(0x0).w(0xFFFF).w(0x20).w(0x1)); // SeqSetup1
																																	} else {
																																		if (c.g8(g_dlgChosenItem) != 33) {
																																			c.s8(g_dlgNpcNode, 27);
																																		} else {
																																			c.s8(g_dlgNpcNode, 26);
																																			c.s8(0x2445, 0);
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
																																							c.s8(0x3D23, 3);
																																							c.callFar(24, 0x3D65, Args().p(c.ds((uint16_t)((uint16_t)(c.g8(g_dialogNpcObj) * 0x377) + 0x3633))).w(0x1)); // SpriteSetFree
																																							c.callFar(24, 0x401D, Args().p(c.ds((uint16_t)((uint16_t)(c.g8(g_dialogNpcObj) * 0x377) + 0x3633))).w(0x137).w(0x64B3).w(0x0)); // SpriteSetLoad
																																							c.callFar(24, 0x3CBB, Args().p(c.ds((uint16_t)((uint16_t)(c.g8(g_dialogNpcObj) * 0x377) + 0x3633))).w(0xD2).w(0x153).w(0x1).w(0x451F).w(0x66).w(0x4).w(0x4).w(0x0).w(0x0)); // ObjectInit
																																							c.callFar(24, 0x4D6B, Args().p(c.ds((uint16_t)((uint16_t)(c.g8(g_dialogNpcObj) * 0x377) + 0x3633))).w(0x1).w(0x2)); // ObjectSetAnimMode8
																																							c.s8((uint16_t)((uint16_t)(c.g8(g_dialogNpcObj) * 0x377) + 0x3985), 0);
																																							c.s8((uint16_t)((uint16_t)(c.g8(g_dialogNpcObj) * 0x377) + 0x3635), 255);
																																						} else {
																																							if (c.argB(4) != 22) {
																																								if (c.argB(4) == 23) {
																																									c.s8(0x25A8, 1);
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
																																			c.s8(g_room, 13);
																																			c.s8(0x2485, 1);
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
																												c.s8(0x2457, 1);
																											}
																										} else {
																											if (!c.g8(0x250B)) {
																												c.callFar(22, 0x0003, Args().w(0x144).w(0x78).w(0x576).w(0x4EC9).w(0x6).w(0x0).w(0x1).w(0x1BD).w(0x94).w(0x9).w(0xB6).w(0xD5CD).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
																												c.callFar(22, 0x02CA, Args().w(0x7)); // SeqAfterHide
																												c.s8(0x250B, 1);
																											}
																										}
																									} else {
																										c.s8(0x2501, 0);
																									}
																								} else {
																									c.s8(0x2501, 1);
																								}
																							} else {
																								if (c.g8(0x2501)) {
																									c.s8(g_dlgOption1, 16);
																									c.s8(g_dlgOption2, 17);
																								} else {
																									c.s8(g_dlgOption1, 16);
																									c.s8(g_dlgOption2, 17);
																									c.s8(g_dlgOption3, 18);
																								}
																							}
																						} else {
																							c.s8(0x24FF, 0);
																							c.s8(0x2500, 0);
																						}
																					} else {
																						if (c.g8(0x24FF)) {
																							c.s8(g_dlgOption1, 4);
																						} else {
																							c.s8(g_dlgOption1, 2);
																							c.s8(g_dlgOption2, 4);
																						}
																					}
																				} else {
																					if (c.g8(0x2500)) {
																						c.s8(g_dlgOption1, 4);
																					} else {
																						c.s8(g_dlgOption1, 3);
																						c.s8(g_dlgOption2, 4);
																					}
																				}
																			} else {
																				c.s8(0x2500, 1);
																			}
																		} else {
																			c.s8(0x24FF, 1);
																		}
																	} else {
																		if (c.argB(6) == 39) {
																			if (c.argB(4) != 1) {
																				if (c.argB(4) != 2) {
																					if (c.argB(4) != 3) {
																						if (c.argB(4) != 4) {
																							if (c.argB(4) == 5) {
																								if (c.g8(0x244E)) {
																									if (c.g8(0x243E)) {
																										if (c.g8(0x244F)) {
																											c.s8(g_dlgOption1, 10);
																										} else {
																											c.s8(g_dlgOption1, 10);
																											c.s8(g_dlgOption2, 11);
																										}
																									} else {
																										if (c.g8(0x244F)) {
																											c.s8(g_dlgOption1, 10);
																											c.s8(g_dlgOption2, 12);
																										} else {
																											c.s8(g_dlgOption1, 10);
																											c.s8(g_dlgOption2, 11);
																											c.s8(g_dlgOption3, 12);
																										}
																									}
																								} else {
																									if (c.g8(0x244F)) {
																										if (c.g8(0x243E)) {
																											c.s8(g_dlgOption1, 9);
																											c.s8(g_dlgOption2, 10);
																										} else {
																											c.s8(g_dlgOption1, 9);
																											c.s8(g_dlgOption2, 10);
																											c.s8(g_dlgOption3, 12);
																										}
																									} else {
																										if (c.g8(0x243E)) {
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
																																					if (c.g8(g_dlgChosenItem) != 30) {
																																						if (c.g8(g_dlgChosenItem) != 30) {
																																							c.s8(g_dlgNpcNode, 17);
																																						} else {
																																							if (c.g8(0x2450) >= 8) {
																																								c.s8(g_dlgNpcNode, 17);
																																							} else {
																																								c.s8(g_dlgNpcNode, 16);
																																							}
																																						}
																																					} else {
																																						if (c.g8(0x2450) <= 7) {
																																							c.s8(g_dlgNpcNode, 16);
																																						} else {
																																							c.s8(g_dlgNpcNode, 15);
																																						}
																																					}
																																				}
																																			} else {
																																				c.callFar(19, 0x7503, Args().w(0x22).w(0x4).w(0xF8).w(0xD2).w(0x9).w(0xB0).w(0xE017).w(0x16)); // DialogReceiveItem
																																				c.s8(0x2450, (uint8_t)(c.g8(0x2450) - 20));
																																				c.s8(0x244D, 1);
																																				c.s8(0x25C1, 1);
																																			}
																																		} else {
																																			c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x13))); // DialogAskForItem
																																			if (c.g8(g_dlgChosenItem) != 30) {
																																				if (c.g8(g_dlgChosenItem) != 30) {
																																					c.s8(g_dlgNpcNode, 17);
																																				} else {
																																					if (c.g8(0x2450) >= 10) {
																																						c.s8(g_dlgNpcNode, 17);
																																					} else {
																																						c.s8(g_dlgNpcNode, 34);
																																					}
																																				}
																																			} else {
																																				if (c.g8(0x2450) <= 9) {
																																					c.s8(g_dlgNpcNode, 34);
																																				} else {
																																					c.s8(g_dlgNpcNode, 35);
																																				}
																																			}
																																		}
																																	} else {
																																		c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x13))); // DialogAskForItem
																																		if (c.g8(g_dlgChosenItem) != 30) {
																																			if (c.g8(g_dlgChosenItem) != 30) {
																																				c.s8(g_dlgNpcNode, 17);
																																			} else {
																																				if (c.g8(0x2450) >= 20) {
																																					c.s8(g_dlgNpcNode, 17);
																																				} else {
																																					c.s8(g_dlgNpcNode, 33);
																																				}
																																			}
																																		} else {
																																			if (c.g8(0x2450) <= 19) {
																																				c.s8(g_dlgNpcNode, 33);
																																			} else {
																																				c.s8(g_dlgNpcNode, 32);
																																			}
																																		}
																																	}
																																} else {
																																	c.callFar(19, 0x7503, Args().w(0x1C).w(0x4).w(0x1DF).w(0x115).w(0x9).w(0xB0).w(0xE186).w(0x14)); // DialogReceiveItem
																																	c.s8(0x2450, (uint8_t)(c.g8(0x2450) - 12));
																																	c.s8(0x243E, 1);
																																}
																															} else {
																																c.callFar(19, 0x7503, Args().w(0x22).w(0x4).w(0xF8).w(0xD2).w(0x9).w(0xB0).w(0xE017).w(0x16)); // DialogReceiveItem
																																c.s8(0x2450, (uint8_t)(c.g8(0x2450) - 10));
																																c.s8(0x244D, 1);
																																c.s8(0x25C1, 1);
																															}
																														} else {
																															c.callFar(19, 0x7503, Args().w(0x17).w(0x4).w(0x97).w(0x162).w(0x9).w(0xB0).w(0xDD40).w(0x17)); // DialogReceiveItem
																															c.s8(0x2450, (uint8_t)(c.g8(0x2450) - 8));
																															c.s8(0x244E, 1);
																														}
																													} else {
																														c.callFar(19, 0x7503, Args().w(0x20).w(0x4).w(0x82).w(0xAE).w(0x9).w(0xB0).w(0xD94A).w(0x15)); // DialogReceiveItem
																														c.s8(0x2450, (uint8_t)(c.g8(0x2450) - 3));
																														c.s8(0x244C, 1);
																														c.s8(0x2444, 1);
																														c.s8(0x2445, 1);
																														c.s8(0x25C2, 1);
																													}
																												} else {
																													c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x13))); // DialogAskForItem
																													if (c.g8(g_dlgChosenItem) != 30) {
																														if (c.g8(g_dlgChosenItem) != 30) {
																															c.s8(g_dlgNpcNode, 17);
																														} else {
																															if (c.g8(0x2450) >= 12) {
																																c.s8(g_dlgNpcNode, 17);
																															} else {
																																c.s8(g_dlgNpcNode, 28);
																															}
																														}
																													} else {
																														if (c.g8(0x2450) <= 11) {
																															c.s8(g_dlgNpcNode, 28);
																														} else {
																															c.s8(g_dlgNpcNode, 27);
																														}
																													}
																												}
																											} else {
																												c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x13))); // DialogAskForItem
																												if (c.g8(g_dlgChosenItem) != 30) {
																													if (c.g8(g_dlgChosenItem) != 30) {
																														c.s8(g_dlgNpcNode, 17);
																													} else {
																														if (c.g8(0x2450) >= 15) {
																															c.s8(g_dlgNpcNode, 17);
																														} else {
																															c.s8(g_dlgNpcNode, 26);
																														}
																													}
																												} else {
																													if (c.g8(0x2450) <= 14) {
																														c.s8(g_dlgNpcNode, 26);
																													} else {
																														c.s8(g_dlgNpcNode, 25);
																													}
																												}
																											}
																										} else {
																											c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x13))); // DialogAskForItem
																											if (c.g8(g_dlgChosenItem) != 30) {
																												if (c.g8(g_dlgChosenItem) != 30) {
																													c.s8(g_dlgNpcNode, 17);
																												} else {
																													if (c.g8(0x2450) >= 8) {
																														c.s8(g_dlgNpcNode, 17);
																													} else {
																														c.s8(g_dlgNpcNode, 24);
																													}
																												}
																											} else {
																												if (c.g8(0x2450) <= 7) {
																													c.s8(g_dlgNpcNode, 24);
																												} else {
																													c.s8(g_dlgNpcNode, 23);
																												}
																											}
																										}
																									} else {
																										c.s8(g_dlgChosenItem, (uint8_t)c.callFar(19, 0x741C, Args().w(0x13))); // DialogAskForItem
																										if (c.g8(g_dlgChosenItem) != 30) {
																											if (c.g8(g_dlgChosenItem) != 30) {
																												c.s8(g_dlgNpcNode, 17);
																											} else {
																												if (c.g8(0x2450) >= 3) {
																													c.s8(g_dlgNpcNode, 17);
																												} else {
																													c.s8(g_dlgNpcNode, 20);
																												}
																											}
																										} else {
																											if (c.g8(0x2450) <= 2) {
																												c.s8(g_dlgNpcNode, 20);
																											} else {
																												c.s8(g_dlgNpcNode, 19);
																											}
																										}
																									}
																								} else {
																									c.callFar(19, 0x7503, Args().w(0x1F).w(0x4).w(0x154).w(0x114).w(0x9).w(0x9F).w(0x407B).w(0x18)); // DialogReceiveItem
																									c.s8(0x2450, (uint8_t)(c.g8(0x2450) - 8));
																									c.s8(0x244B, 1);
																									c.s8(0x25C3, 1);
																									if (!c.g8(0x245C)) {
																										c.s8(0x249F, 1);
																									}
																								}
																							}
																						} else {
																							if (c.g8(0x25C2)) {
																								if (c.g8(0x25C1)) {
																									c.s8(g_dlgOption1, 5);
																									c.s8(g_dlgOption2, 6);
																								} else {
																									c.s8(g_dlgOption1, 5);
																									c.s8(g_dlgOption2, 6);
																									c.s8(g_dlgOption3, 8);
																								}
																							} else {
																								if (c.g8(0x25C1)) {
																									c.s8(g_dlgOption1, 5);
																									c.s8(g_dlgOption2, 6);
																									c.s8(g_dlgOption3, 7);
																								} else {
																									if (c.g8(0x245D)) {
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
																						if (c.g8(0x25C3)) {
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
																					if (c.g8(0x25C3)) {
																						c.s8(g_dlgOption1, 1);
																						c.s8(g_dlgOption2, 2);
																						c.s8(g_dlgOption3, 4);
																					} else {
																						c.s8(g_dlgOption1, 1);
																						c.s8(g_dlgOption2, 2);
																						c.s8(g_dlgOption3, 3);
																						c.s8(g_dlgOption4, 4);
																					}
																					c.s8(0x244A, 1);
																				}
																			} else {
																				c.s8(0x244A, 1);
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
												c.s8(0x25CA, 1);
												c.s8(g_chapter, 7);
												c.s8(g_leaveRoom, 1);
												c.s8(g_room, 32);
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
	c.s16(0xE168, 0x0);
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
	if (c.g16(g_verb) == 99) {
		if (c.g16(g_action) != 31) {
			if (c.g16(g_action) == 21) {
				if (c.g8(0x2583) == 1) {
					c.s8(0x2583, 2);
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
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x000E)).w(0x1A).w(0x2).w(0x61).w(0x8B).w(0x82).w(0xAE).w(c.g8(0x25AF)).w(0x0).w(0x0).w(0x55)); // DefineHotspot "Pyramide"
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x000E)).w(0x1B).w(0x2).w(0x78).w(0x15D).w(0x9E).w(0x17B).w(c.g8(0x25B0)).w(0x0).w(0x0).w(0x77)); // DefineHotspot "Pyramide"
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x000E)).w(0x1C).w(0x2).w(0x1A4).w(0x88).w(0x1C3).w(0xAC).w(c.g8(0x25B1)).w(0x0).w(0x0).w(0x77)); // DefineHotspot "Pyramide"
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0004)).w(0x1D).w(0x2).w(0x97).w(0x89).w(0xBE).w(0xB0).w(0x1).w(0x0).w(0x0).w(0x77)); // DefineHotspot 
					if (c.g8(0x25AE)) {
						c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0017)).w(0x1E).w(0x2).w(0x13C).w(0x130).w(0x144).w(0x138).w((!c.g8(0x25B2))).w(0x0).w(0x0).w(0x77)); // DefineHotspot "Edelstein"
					} else {
						c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0017)).w(0x1E).w(0x2).w(0x113).w(0x82).w(0x11C).w(0x8D).w(0x1).w(0x0).w(0x0).w(0x77)); // DefineHotspot "Edelstein"
					}
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0021)).w(0x1F).w(0x2).w(0x229).w(0x1FE).w(0x27F).w(0x18F).w(0x1).w(0x0).w(0x0).w(0x33)); // DefineHotspot "Ausgang"
				} else {
					if (c.g8(0x2583) >= 2) {
						if (c.g8(0x2583) <= 4) {
							say({0x0029}); // "Da führt kein direkter Weg hin !"
						}
					}
				}
			} else {
				if (c.g16(g_action) == 22) {
					if (c.g8(0x2583) < 2) {
						if (c.g8(0x2583) == 1) {
							c.s8(0x2583, 4);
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
							c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x000E)).w(0x1A).w(0x2).w(0x61).w(0x8B).w(0x82).w(0xAE).w(c.g8(0x25AF)).w(0x0).w(0x0).w(0x33)); // DefineHotspot "Pyramide"
							c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x000E)).w(0x1B).w(0x2).w(0x78).w(0x15D).w(0x9E).w(0x17B).w(c.g8(0x25B0)).w(0x0).w(0x0).w(0x33)); // DefineHotspot "Pyramide"
							c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x7).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x000E)).w(0x1C).w(0x1).w(0x1A4).w(0x88).w(0x1C3).w(0xAC).w(c.g8(0x25B1)).w(0x1C7).w(0xAE).w(0x55)); // DefineHotspot "Pyramide"
							c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0004)).w(0x1D).w(0x2).w(0x97).w(0x89).w(0xBE).w(0xB0).w(0x1).w(0x0).w(0x0).w(0x33)); // DefineHotspot 
							if (c.g8(0x25AE)) {
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0017)).w(0x1E).w(0x2).w(0x13C).w(0x130).w(0x144).w(0x138).w((!c.g8(0x25B2))).w(0x0).w(0x0).w(0x77)); // DefineHotspot "Edelstein"
							} else {
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0017)).w(0x1E).w(0x2).w(0x113).w(0x82).w(0x11C).w(0x8D).w(0x1).w(0x0).w(0x0).w(0x77)); // DefineHotspot "Edelstein"
							}
							c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0021)).w(0x1F).w(0x2).w(0x229).w(0x1FE).w(0x27F).w(0x18F).w(0x1).w(0x0).w(0x0).w(0x33)); // DefineHotspot "Ausgang"
						}
					} else {
						if (c.g8(0x2583) <= 4) {
							say({0x0029}); // "Da führt kein direkter Weg hin !"
						}
					}
				} else {
					if (c.g16(g_action) == 23) {
						if (c.g8(0x2583) == 1) {
							say({0x0029}); // "Da führt kein direkter Weg hin !"
						} else {
							if (c.g8(0x2583) == 3) {
								say({0x0029}); // "Da führt kein direkter Weg hin !"
							} else {
								if (c.g8(0x2583) != 4) {
									if (c.g8(0x2583) == 2) {
										c.s8(0x2583, 1);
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
										c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x000E)).w(0x1A).w(0x2).w(0x61).w(0x8B).w(0x82).w(0xAE).w(c.g8(0x25AF)).w(0x0).w(0x0).w(0x55)); // DefineHotspot "Pyramide"
										c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x7).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x000E)).w(0x1B).w(0x1).w(0x78).w(0x15D).w(0x9E).w(0x17B).w(c.g8(0x25B0)).w(0xA5).w(0x182).w(0x77)); // DefineHotspot "Pyramide"
										c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x000E)).w(0x1C).w(0x2).w(0x1A4).w(0x88).w(0x1C3).w(0xAC).w(c.g8(0x25B1)).w(0x0).w(0x0).w(0x77)); // DefineHotspot "Pyramide"
										c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0004)).w(0x1D).w(0x2).w(0x97).w(0x89).w(0xBE).w(0xB0).w(0x1).w(0x0).w(0x0).w(0x77)); // DefineHotspot 
										if (c.g8(0x25AE)) {
											c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0017)).w(0x1E).w(0x1).w(0x13C).w(0x130).w(0x144).w(0x138).w((!c.g8(0x25B2))).w(0x136).w(0x136).w(0x77)); // DefineHotspot "Edelstein"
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
							if (c.g8(0x2583) == 1) {
								say({0x0029}); // "Da führt kein direkter Weg hin !"
							} else {
								if (c.g8(0x2583) == 3) {
									say({0x0029}); // "Da führt kein direkter Weg hin !"
								} else {
									if (c.g8(0x2583) != 4) {
										if (c.g8(0x2583) == 2) {
											c.s8(0x2583, 3);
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
											c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x7).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x000E)).w(0x1A).w(0x1).w(0x61).w(0x8B).w(0x82).w(0xAE).w(c.g8(0x25AF)).w(0x87).w(0xB0).w(0x55)); // DefineHotspot "Pyramide"
											c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x000E)).w(0x1B).w(0x2).w(0x78).w(0x15D).w(0x9E).w(0x17B).w(c.g8(0x25B0)).w(0x0).w(0x0).w(0x77)); // DefineHotspot "Pyramide"
											c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x000E)).w(0x1C).w(0x2).w(0x1A4).w(0x88).w(0x1C3).w(0xAC).w(c.g8(0x25B1)).w(0x0).w(0x0).w(0x77)); // DefineHotspot "Pyramide"
											c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0004)).w(0x1D).w(0x2).w(0x97).w(0x89).w(0xBE).w(0xB0).w(0x1).w(0xB2).w(0xAF).w(0x11)); // DefineHotspot 
											if (c.g8(0x25AE)) {
												c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0017)).w(0x1E).w(0x2).w(0x13C).w(0x130).w(0x144).w(0x138).w((!c.g8(0x25B2))).w(0x0).w(0x0).w(0x77)); // DefineHotspot "Edelstein"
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
								if (c.g8(0x2583) == 1) {
									say({0x0029}); // "Da führt kein direkter Weg hin !"
								} else {
									if (c.g8(0x2583) == 2) {
										say({0x0029}); // "Da führt kein direkter Weg hin !"
									} else {
										if (c.g8(0x2583) != 4) {
											if (c.g8(0x2583) == 3) {
												c.s8(0x2583, 2);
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
												c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x000E)).w(0x1A).w(0x2).w(0x61).w(0x8B).w(0x82).w(0xAE).w(c.g8(0x25AF)).w(0x0).w(0x0).w(0x55)); // DefineHotspot "Pyramide"
												c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x000E)).w(0x1B).w(0x2).w(0x78).w(0x15D).w(0x9E).w(0x17B).w(c.g8(0x25B0)).w(0x0).w(0x0).w(0x77)); // DefineHotspot "Pyramide"
												c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x000E)).w(0x1C).w(0x2).w(0x1A4).w(0x88).w(0x1C3).w(0xAC).w(c.g8(0x25B1)).w(0x0).w(0x0).w(0x77)); // DefineHotspot "Pyramide"
												c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0004)).w(0x1D).w(0x2).w(0x97).w(0x89).w(0xBE).w(0xB0).w(0x1).w(0x0).w(0x0).w(0x77)); // DefineHotspot 
												if (c.g8(0x25AE)) {
													c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0017)).w(0x1E).w(0x2).w(0x13C).w(0x130).w(0x144).w(0x138).w((!c.g8(0x25B2))).w(0x0).w(0x0).w(0x77)); // DefineHotspot "Edelstein"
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
									if (c.g8(0x2583) >= 1) {
										if (c.g8(0x2583) > 3) {
											if (c.g8(0x2583) == 4) {
												c.s8(0x2583, 1);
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
												c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x000E)).w(0x1A).w(0x2).w(0x61).w(0x8B).w(0x82).w(0xAE).w(c.g8(0x25AF)).w(0x0).w(0x0).w(0x33)); // DefineHotspot "Pyramide"
												c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x7).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x000E)).w(0x1B).w(0x1).w(0x78).w(0x15D).w(0x9E).w(0x17B).w(c.g8(0x25B0)).w(0xA5).w(0x182).w(0x55)); // DefineHotspot "Pyramide"
												c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x000E)).w(0x1C).w(0x2).w(0x1A4).w(0x88).w(0x1C3).w(0xAC).w(c.g8(0x25B1)).w(0x0).w(0x0).w(0x33)); // DefineHotspot "Pyramide"
												c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0004)).w(0x1D).w(0x2).w(0x97).w(0x89).w(0xBE).w(0xB0).w(0x1).w(0x0).w(0x0).w(0x33)); // DefineHotspot 
												if (c.g8(0x25AE)) {
													c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0017)).w(0x1E).w(0x1).w(0x13C).w(0x130).w(0x144).w(0x138).w((!c.g8(0x25B2))).w(0x136).w(0x136).w(0x77)); // DefineHotspot "Edelstein"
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
			c.s8(g_room, 57);
		}
	} else {
		if (c.g16(g_verb) == 1) {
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
						if (c.g8(0x25AE)) {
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
			if (c.g16(g_verb) == 7) {
				if (c.g16(g_action) != 26) {
					if (c.g16(g_action) == 27) {
						if (c.g8(0x25AD)) {
							c.callFar(22, 0x032E, Args().w(0x116).w(0x86).w(0x9).w(0xCB).w(0x53C1).w(0x0)); // PlaceObject
							c.callFar(22, 0x00BD, Args().w(0x59).w(0xC5).w(0x108).w(0x78).w(0x5E9).w(0xF480).w(0x6B7).w(0x1C22).w(0x6).w(0x0).w(0x1).w(0x75).w(0x15B).w(0x9).w(0xCB).w(0x540A).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup2
							c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x7).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x000E)).w(0x1B).w(0x1).w(0x78).w(0x15D).w(0x9E).w(0x17B).w(0x0).w(0xA5).w(0x182).w(0x55)); // DefineHotspot "Pyramide"
							c.s8(0x25B0, 0);
							c.s8(0x25AE, 1);
							c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0017)).w(0x1E).w(0x1).w(0x13C).w(0x130).w(0x144).w(0x138).w(0x1).w(0x136).w(0x136).w(0x77)); // DefineHotspot "Edelstein"
						} else {
							say({0x00E6}); // "Die Pyramide ist blockiert."
						}
					} else {
						if (c.g16(g_action) == 28) {
							if (c.g8(0x25AC)) {
								c.callFar(22, 0x0003, Args().w(0xC3).w(0x57).w(0x6A8).w(0x5D12).w(0x6).w(0x0).w(0x1).w(0x1A2).w(0x88).w(0x9).w(0xCB).w(0x6155).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x000E)).w(0x1C).w(0x2).w(0x1A4).w(0x88).w(0x1C3).w(0xAC).w(0x0).w(0x0).w(0x0).w(0x33)); // DefineHotspot "Pyramide"
								c.s8(0x25AD, 1);
								c.s8(0x25B1, 0);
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
					c.s8(0x25AC, 1);
					c.s8(0x25AF, 0);
				}
			} else {
				if (c.g16(g_verb) == 4) {
					if (c.g16(g_action) == 30) {
						if (c.g8(0x2583) == 1) {
							if (c.g8(0x25AE)) {
								c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x004A)).w(0x4).w(0xCB).w(0x53D4).w(0x13E).w(0x133).w(0x9).w(0x1).w(0x3F).w(0x0)); // HeroUseAnim
								c.s8(0x25B2, 1);
								c.callFar(22, 0x941C, Args().w(0x1).w(0x3).w(0x6).w(0x0).w(0x0)); // SetHotspotState
								c.s8(0x24EF, 1);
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
	if (c.g16(g_verb) != 99) {
		if (c.g16(g_verb) == 1700) {
			if (c.g16(g_action) == 2020) {
				if (c.g8(0x2469)) {
					if (c.g8(0x246E)) {
						if (c.g8(0x2472)) {
							say({0x102D}); // "Der Flugdrache ist doch schon K.o."
						} else {
							c.callFar(22, 0x0003, Args().w(0x141).w(0x8F).w(0x3F1).w(0x9319).w(0x5).w(0x0).w(0x1).w(0x1D0).w(0xA3).w(0x9).w(0xB3).w(0x6E05).w(0x0).w(0xFFFF).w(0x14).w(0x1)); // SeqSetup1
							c.callFar(22, 0x941C, Args().w(0x1).w(0x3).w(0x35).w(0x0).w(0x0)); // SetHotspotState
							c.s8(0x2472, 1);
							c.s8(0x2473, 1);
							c.s8(0x2474, 1);
							c.s8(0x2475, 1);
							c.s8(0x2465, 0);
							c.s8(0x2476, 1);
							c.s8(0x2477, 0);
							c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x1051)).w(0x15).w(0x1).w(0x1D4).w(0x113).w(0x1E5).w(0x121).w(c.g8(0x2472)).w(0x166).w(0x154).w(0x11)); // DefineHotspot "Maul"
							c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x1056)).w(0x16).w(0x1).w(0x1DF).w(0x115).w(0x1E5).w(0x11A).w(c.g8(0x2475)).w(0x166).w(0x154).w(0x11)); // DefineHotspot "Dorn"
							c.callFar(22, 0x0A4F, Args().w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x105B)).w(0x17).w(0x1).w(0x148).w(0x121).w(0x15A).w(0x12E).w(c.g8(0x2476)).w(0x166).w(0x154).w(0x11)); // DefineHotspot "Golaanuss"
							c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x1065)).w(0x14).w(0x1).w(0x1D0).w(0xF7).w(0x27E).w(0x127).w(0x1).w(0x166).w(0x154).w(0x11)); // DefineHotspot "Flugdrache"
							c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x1070)).w(0x18).w(0x1).w(0x226).w(0xF9).w(0x277).w(0x122).w(c.g8(0x2472)).w(0x166).w(0x154).w(0x11)); // DefineHotspot "Schwingen"
							c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x107A)).w(0x1A).w(0x1).w(0x1ED).w(0x117).w(0x1F7).w(0x121).w(c.g8(0x2477)).w(0x166).w(0x154).w(0x11)); // DefineHotspot "Golanuss"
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
			if (c.g16(g_verb) == 200) {
				if (c.g16(g_action) == 2225) {
					if (c.g8(0x2479)) {
						if (c.g8(0x24DB) < 2) {
							if (c.g8(0x2476)) {
								c.callFar(22, 0x0003, Args().w(0xE1).w(0xB0).w(0x560).w(0x4A02).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x19).w(0x0).w(0x1)); // SeqSetup1
							} else {
								c.callFar(22, 0x0003, Args().w(0xE1).w(0xB0).w(0x55F).w(0xB846).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x19).w(0x0).w(0x1)); // SeqSetup1
							}
							c.s8(0x24DB, (uint8_t)(c.g8(0x24DB) + 1));
							say({0x1083, 0x10AA}); // "Wer hätte gedacht, daß mir dieser olle"
						} else {
							say({0x10D5}); // "Ich glaube, jetzt habe ich genug davon."
						}
					} else {
						say({0x10FD}); // "Was soll ich mit den Flocken ?"
					}
				} else {
					if (c.g16(g_action) == 2322) {
						if (c.g8(0x2476)) {
							c.callFar(22, 0x00BD, Args().w(0x141).w(0x8F).w(0x141).w(0x8F).w(0x402).w(0x4118).w(0x40A).w(0xDFC8).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x16).w(0x18).w(0x0).w(0x1)); // SeqSetup2
						} else {
							c.callFar(22, 0x00BD, Args().w(0x141).w(0x8F).w(0x141).w(0x8F).w(0x3FF).w(0x58DA).w(0x40A).w(0xDFC8).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x16).w(0x18).w(0x0).w(0x1)); // SeqSetup2
						}
						c.s8(0x2470, 1);
						c.s8(0x246E, 0);
						c.s8(0x2474, 0);
						c.s8(0x2475, 0);
						c.s8(0x2484, 1);
						c.s8(0x2472, 0);
						c.s8(0x2477, 1);
						c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x3).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x111C)).w(0x14).w(0x1).w(0x1E5).w(0xA4).w(0x27F).w(0x123).w(0x1).w(0x166).w(0x154).w(0x11)); // DefineHotspot "Kreatur"
						c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x1051)).w(0x15).w(0x1).w(0x1D4).w(0x113).w(0x1E5).w(0x121).w(0x0).w(0x166).w(0x154).w(0x11)); // DefineHotspot "Maul"
						c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x1056)).w(0x16).w(0x1).w(0x1DF).w(0x115).w(0x1E5).w(0x11A).w(0x0).w(0x166).w(0x154).w(0x11)); // DefineHotspot "Dorn"
						c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x1070)).w(0x18).w(0x1).w(0x226).w(0xF9).w(0x277).w(0x122).w(0x0).w(0x166).w(0x154).w(0x11)); // DefineHotspot "Schwingen"
						c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x1124)).w(0x1A).w(0x1).w(0x1ED).w(0x117).w(0x1F7).w(0x121).w(c.g8(0x2477)).w(0x166).w(0x154).w(0x11)); // DefineHotspot "Golanuß"
						c.s8(0xC74B, 0);
						c.s8(0xC750, 0);
						c.callFar(22, 0x0508, Args()); // HotspotsEnable
						c.callFar(19, 0x76DF, Args().w(0x17).w(0x1).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
					} else {
						defaultResponse(c);
					}
				}
			} else {
				if (c.g16(g_verb) == 1) {
					if (c.g16(g_action) != 18) {
						if (c.g16(g_action) == 20) {
							if (c.g8(0x246C)) {
								c.s8(0x246C, 0);
								c.s8(0x246D, 1);
								c.s8(0x246F, 1);
								c.s8(0x246E, 1);
							}
							if (c.g8(0x2469)) {
								if (c.g8(0x246A)) {
									say({0x1176, 0x1184}); // "Das ist ja..."
									c.s8(0x246B, 1);
									c.s8(0x246A, 0);
									c.callFar(25, 0x0DCF, Args().p(codeStr(c, SEG, 0x1065)).p(c.ds(0xD4B0)).w(0x1E)); // SYS_StrStore "Flugdrache"
								} else {
									if (c.g8(0x246B)) {
										say({0x11B1, 0x11C0, 0x11F9}); // "Ein Jungtier !"
									}
								}
							}
							if (c.g8(0x2472)) {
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
													if (c.g8(0x2479)) {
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
					if (c.g16(g_verb) == 3) {
						if (c.g16(g_action) == 20) {
							if (c.g8(0x247A)) {
								c.s8(0x247A, 0);
								c.s8(0x246E, 1);
								c.callFar(19, 0x76DF, Args().w(0x16).w(0x1).w(0x0).w(0x1).w(0x2).w(0x3).w(0x0)); // StartDialog
								c.s8(0xC74B, 17);
								c.s8(0xC750, 1);
								c.callFar(22, 0x0508, Args()); // HotspotsEnable
							} else {
								if (c.g8(0x2470)) {
									if (c.g8(0x2466)) {
										c.callFar(19, 0x76DF, Args().w(0x17).w(0x1).w(0xD).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
									} else {
										c.callFar(19, 0x76DF, Args().w(0x17).w(0x1).w(0xC).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
									}
								} else {
									if (c.g8(0x246E)) {
										if (c.g8(0x2471)) {
											c.callFar(19, 0x76DF, Args().w(0x16).w(0x1).w(0x9).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
										} else {
											c.callFar(19, 0x76DF, Args().w(0x16).w(0x1).w(0xB).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
										}
									} else {
										c.callFar(19, 0x76DF, Args().w(0x16).w(0x1).w(0xB).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
									}
								}
							}
						} else {
							defaultResponse(c);
						}
					} else {
						if (c.g16(g_verb) == 4) {
							if (c.g16(g_action) != 22) {
								if (c.g16(g_action) != 25) {
									if (c.g16(g_action) != 23) {
										defaultResponse(c);
									} else {
										c.callFar(22, 0x0003, Args().w(0x141).w(0x8F).w(0x40B).w(0xDD59).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x17).w(0x14).w(0x0).w(0x1)); // SeqSetup1
										c.s8(0x2476, 0);
										c.s8(0x2465, 1);
									}
								} else {
									if (c.g8(0x2476)) {
										c.callFar(22, 0x0003, Args().w(0xE1).w(0xB0).w(0x55F).w(0x49C7).w(0x9).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
									} else {
										c.callFar(22, 0x0003, Args().w(0xE1).w(0xB0).w(0x55E).w(0xDB7A).w(0x9).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
									}
									say({0x14C1}); // "Autsch !  Das Zeug brennt ja wie Feuer."
								}
							} else {
								if (c.g8(0x2476)) {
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
				c.s8(g_room, 39);
			}
		} else {
			if (c.g8(0x246C)) {
				c.s8(0x246C, 0);
				c.s8(0x246D, 1);
				c.s8(0x246F, 1);
				c.s8(0x246E, 1);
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
		c.callFar(9, 0x3EF6, Args().w(c.g16(0x39BC)).w(c.g16(0x39BA))); // MemFree
	}
	c.s8(0x39AB, 0);
	c.s8(0x39AC, 255);
	c.callFar(9, 0x3EF6, Args().w(c.g16(0x40AA)).w(c.g16(0x40A8))); // MemFree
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

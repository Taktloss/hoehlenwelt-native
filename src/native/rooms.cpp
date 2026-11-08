// Room scripts (segment 13 and following): what happens when a verb is used
// on a hotspot in a particular room.
#include "native.h"

#include <initializer_list>
#include <string>

namespace native {
namespace {

Ptr codeStr(Ctx &c, int seg, uint16_t off) { return {off, c.m.segSel[seg]}; }

constexpr uint16_t G_VERB = 0xFB66, G_ACTION = 0xFB52, G_LEAVE_ROOM = 0xFBD9, G_ROOM = 0xFC0C;
constexpr uint16_t G_OVERVIEW_POS = 0xFC29, G_OVERVIEW_FROM = 0xFC2E;

void defaultResponse(Ctx &c) { c.callFar(22, 0x4773); }

void say(Ctx &c, int seg, uint16_t l1, uint16_t l2, uint16_t l3, uint16_t l4, uint16_t l5) {
	c.callFar(22, 0x32CB, Args().p(codeStr(c, seg, l1)).p(codeStr(c, seg, l2)).p(codeStr(c, seg, l3))
	                          .p(codeStr(c, seg, l4)).p(codeStr(c, seg, l5))); // Say
}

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

// Say with lines given as code offsets (seg 13); unused lines are the empty
// string at 13:277D.
void sayGI(Ctx &c, std::initializer_list<uint16_t> lines) { sayLines(c, 13, 0x277D, lines); }

// verb 0x64 (look at an inventory item): one remark per item, derived from
// the original's compare chain (13:34B0). Item 0x0A, 0x1D, 0x3A are special.
struct ItemLook { uint8_t item; std::initializer_list<uint16_t> lines; };
const ItemLook itemLooks[] = {
		{0x02, {0x2753}}, // "Das ist ein kleiner, silberner Schlüssel."
		{0x03, {0x277E, 0x27A6, 0x27CF}}, // "Eine Sauerstoffpatrone. Universalmodell"
		{0x04, {0x27ED}}, // "Hm. Wie`s scheint, ist das Ding momentan nicht mehr viel wert."
		{0x05, {0x282C, 0x284E}}, // "Ein kleiner, rechteckiger Kasten."
		{0x06, {0x286F}}, // "Eine frisch geladene Batterie. Wie praktisch."
		{0x07, {0x289D, 0x28AB}}, // "Was ist das ?"
		{0x08, {0x28D5}}, // "Ein zartes Blümchen. Wie lieb."
		{0x09, {0x28F4, 0x2915}}, // "Eine hübsche Holzlatte. Kann man"
		{0x0B, {0x2990, 0x29B6}}, // "Der Hauptschlüssel für diesen Laden !"
		{0x0C, {0x29D6, 0x29FE}}, // "Ein hilfreiches Utensil. Frisch gefüllt"
		{0x0D, {0x2A1B}}, // "Ich hab ihn von seiner Pein erlöst."
		{0x0E, {0x2A3F, 0x2A60, 0x2A7E}}, // "Igitt - was für ein Stinkezeug !"
		{0x0F, {0x2A9D}}, // "Ein gewöhnlicher Löffel."
		{0x10, {0x2AB6, 0x2ADE, 0x2B05, 0x2B2E, 0x2B51}}, // "Als ehrlicher Besitzer dieses Spiels..."
		{0x11, {0x2B70, 0x2B96}}, // "Hiermit ist ein neues Objekt geboren:"
		{0x12, {0x2BB7, 0x2BD9, 0x2C0B}}, // "Ein Passierschein. Berechtigt zum"
		{0x13, {0x2C17, 0x2C2D, 0x2C4D}}, // "Ein Polizeiabzeichen."
		{0x14, {0x2C6C, 0x2C80}}, // "Ein Prachtexemplar."
		{0x15, {0x2C98, 0x2CBC}}, // "Eine Portion matschiger Golaanüsse."
		{0x16, {0x2CCD, 0x2CE2, 0x2CFF}}, // "Ein alter Handschuh."
		{0x17, {0x2D17}}, // "Ein Messer bester höhlenweltlerischer Machart."
		{0x18, {0x2D46}}, // "Von diesem Ding habe ich Susi befreit."
		{0x19, {0x2D6D, 0x2D89}}, // "Eine Handvoll Drachenfeuer."
		{0x1A, {0x2DAA}}, // "Ein Pilz. Er riecht ein bißchen komisch."
		{0x1B, {0x2C6C, 0x2C80}}, // "Ein Prachtexemplar."
		{0x1C, {0x2DD3, 0x2E04, 0x2E31}}, // "Eine Garnitur... nun: of badly worn Kletterzeug,"
		{0x1F, {0x2EA0, 0x2EC8, 0x2EF1}}, // "Eine Eintrittkarte für einen Vortrag im"
		{0x20, {0x2F05}}, // "Eine Sahnetorte von bester Slapstick-Qualität."
		{0x21, {0x2F05}}, // "Eine Sahnetorte von bester Slapstick-Qualität."
		{0x22, {0x2F34, 0x2F5C, 0x2F76, 0x2F9D}}, // "Unfassbar - eine Dose irdisches Bier..."
		{0x23, {0x2FC3}}, // "Das soll ich den drei Brüdern bringen."
		{0x24, {0x2FEA, 0x301B}}, // "Hm, der Nordost-Teil einer Karte von irgendeinem"
		{0x25, {0x3040}}, // "Hm, der Nordwest-Teil einer Karte von Veldoor."
		{0x26, {0x306F}}, // "Hm, der Südost-Teil einer Karte von Veldoor."
		{0x27, {0x309C}}, // "Hm, der Südwest-Teil einer Karte von Veldoor."
		{0x28, {0x30CA}}, // "Offenbar ein altes Relikt."
		{0x2A, {0x30E5}}, // "Der Edelstein von Lakkasoor..."
		{0x2B, {0x3104}}, // "Eine große, leere Holzkiste."
		{0x2C, {0x3121}}, // "Ein Züchterzertifikat."
		{0x2D, {0x3138}}, // "Eine Eintrittskarte für die Züchtertagung."
		{0x2E, {0x3163}}, // "Eine große Holzkiste, gefüllt mit Golaanüssen."
		{0x38, {0x3192}}, // "Wau ! Der legendäre Quel-Than !"
		{0x39, {0x31B2, 0x31DE}}, // "Ein Urlaubsschein für kasernierte Soldaten."
		{0x3B, {0x328B, 0x32A4, 0x32D2}}, // "Eine verhutzelte Wurzel."
		{0x3C, {0x32F2}}, // "Eine kleine, lila Blüte. Wie hübsch."
		{0x3E, {0x3317}}, // "Das ist der kleine Edelstein von Lurgard..."
		{0x3F, {0x3343}}, // "Das ist der kleine Edelstein Mindhoor..."
		{0x41, {0x336C}}, // "Ein Goldpokal. Sicher eine Menge wert..."
};

// procedure GlobalItemActions   (13:34B0)
// Actions with inventory items that work in every room. FBD7 = 1 when the
// action was handled here, otherwise 0 and the room script runs.
void GlobalItemActions(Ctx &c) {
	c.s8(0xFBD7, 1);
	uint16_t verb = c.g16(G_VERB), act = c.g16(G_ACTION);
	auto unhandled = [&]() { c.s8(0xFBD7, 0); };
	auto refreshInventory = [&](uint16_t a, uint16_t b1, uint16_t b2) {
		c.callFar(22, 0x0849, Args().w(a));
		c.callFar(22, 0x08C5, Args().w(b1).w(b2));
		c.callFar(22, 0x0508); // HotspotsEnable
		c.callFar(22, 0x2E07, Args().w(c.g8(0xFBCC) ? 1 : 0));
	};
	switch (verb) {
	case 0x64: // look at
		for (const ItemLook &l : itemLooks)
			if (l.item == act) {
				sayGI(c, l.lines);
				return;
			}
		if (act == 0x0A) {
			if (c.g8(0x23FC))
				sayGI(c, {0x293A, 0x2958, 0x2977}); // "Ein Blechnapf - mit irgendwas" ...
		} else if (act == 0x1D) { // purse
			if (c.g8(0x2450) == 0) {
				sayGI(c, {0x2E52}); // "Tja. Leider bin ich zur Zeit absolut PLEITE."
				return;
			}
			std::string s = c.pstr(codeStr(c, 13, 0x2E81)) + std::to_string(c.g8(0x2450)) + c.pstr(codeStr(c, 13, 0x2E97));
			Machine &m = c.m;
			uint32_t savedSp = m.cpu.r[R_SP];
			m.cpu.r[R_SP] = (uint16_t)(m.cpu.sp() - 0x100);
			Ptr tmp{m.cpu.sp(), m.cpu.s[S_SS].sel};
			c.setPstr(tmp, s); // "Zur Zeit besitze ich " n " Folint."
			Ptr e = codeStr(c, 13, 0x277D);
			c.callFar(22, 0x32CB, Args().p(tmp).p(e).p(e).p(e).p(e)); // Say
			m.cpu.r[R_SP] = savedSp;
		} else if (act == 0x3A) {
			if (c.g8(0x253F))
				sayGI(c, {0x3240, 0x325C, 0x326D}); // "Eine wahrhaftige Luftbohne!" ...
			else
				sayGI(c, {0x320F}); // "Sein oder nicht sein, das ist hier die Frage...!"
		} else
			unhandled();
		return;
	case 0x27D8:
		if (act == 0x392) {
			refreshInventory(0x0E, 9, 0x11);
			c.s8(0x2411, 0);
			sayGI(c, {0x3395, 0x33BB}); // "Na gut. Jetzt hab ich eine Breilatte." ...
		} else if (act == 0x130) {
			c.s8(0x23CC, 1);
			c.s8(0x23CB, 0);
			refreshInventory(3, 4, 0x0C);
		} else
			unhandled();
		return;
	case 0x1F4: // use
		if (act == 4) {
			if (!c.g8(0x23CC))
				sayGI(c, {0x33D6, 0x33F2}); // "Das wird nicht viel nützen." "Sie ist leer."
		} else if (act == 0x0C) { // breathing mask
			if (!c.g8(0x23CD)) {
				c.callFar(22, 0x720B, Args().p(codeStr(c, 13, 0x3400)).w(0x0D).w(0).w(0).w(0).w(0).w(0).w(0).w(0).w(0)); // HeroUseAnim "MaskeAuf"
				c.s8(0x4061, 0x22); // hero frame
				c.s8(0x3D22, 1);
				c.s8(0xFBFC, 0x22);
				c.callFar(22, 0x5638, Args().w(c.g16(0x4069))); // HeroScaleByY(heroY)
				c.callFar(24, 0x384E); // RenderFrame
			} else
				sayGI(c, {0x3409}); // "Ich habe die Maske schon aufgesetzt !"
		} else
			unhandled();
		return;
	case 0xDAC:
		if (act == 0x0A)
			sayGI(c, {0x342F, 0x3449}); // "Puuh - dieses Klebzeug..." ...
		return;
	case 0xA28:
		if (act == 0x0A && c.g8(0x23FC))
			sayGI(c, {0x3473, 0x3495}); // "Ummpff... das ist kein Essen, das" ...
		else
			unhandled();
		return;
	default: // includes 0xC8
		unhandled();
	}
}

// procedure Room4Action   (12:258B, cave with the moon car)
void Room4Action(Ctx &c) {
	constexpr int SEG = 12;
	constexpr uint16_t EMPTY = 0x2420;
	uint16_t verb = c.g16(G_VERB), act = c.g16(G_ACTION);
	if (verb == 0x63) { // walk to
		if (act == 0x17) { // way on: cave overview, first position
			c.s8(G_LEAVE_ROOM, 1);
			c.s8(G_ROOM, 5);
			c.s8(G_OVERVIEW_FROM, 1);
			c.s8(G_OVERVIEW_POS, 1);
		} else if (act == 0x18)
			sayLines(c, SEG, EMPTY, {0x23C4, 0x23F1}); // "Ich schätze, ich sollte mich nicht rückwärts" ...
		else
			defaultResponse(c);
	} else if (verb == 1) { // look at
		switch (act) {
		case 0x12: sayLines(c, SEG, EMPTY, {0x2421}); break;                 // "Da geht`s ja ganz schön `runter..."
		case 0x13: sayLines(c, SEG, EMPTY, {0x2444}); break;                 // "Mein Mondauto."
		case 0x14: sayLines(c, SEG, EMPTY, {0x2453}); break;                 // "Eine hübsche Brücke. ..."
		case 0x15: sayLines(c, SEG, EMPTY, {0x2485, 0x24B8}); break;         // "Diese Sternenbilder ..."
		case 0x16: sayLines(c, SEG, EMPTY, {0x24E3, 0x2505, 0x252E}); break; // "Das sind ja seltsame Formationen." ...
		case 0x17: sayLines(c, SEG, EMPTY, {0x2557}); break;                 // "Wenn es das ist, was ich hoffe, ..."
		default: defaultResponse(c);
		}
	} else if (verb == 5) {
		if (act == 0x13)
			sayLines(c, SEG, EMPTY, {0x23C4, 0x23F1});
		else
			defaultResponse(c);
	}
}

// procedure CaveOverviewAction   (13:1A32, room 5)
// The cave overview is a network of positions (FC29). "Walk to" (verb 0x63)
// on a neighbouring cave (hotspot 0x12..0x17) leaves the room, which then is
// rebuilt for the new position; FC2E keeps the old one. The original is one
// long compare chain; the table was derived from it for every (position,
// verb, hotspot) combination. Positions not in the table do nothing, other
// verbs and hotspots get the default response, apart from the few specials.
void CaveOverviewAction(Ctx &c) {
	static const uint8_t moves[][3] = { // position, hotspot, new position
		{0x01, 0x12, 0x0A},	{0x01, 0x13, 0x02},	{0x02, 0x12, 0x01},	{0x02, 0x13, 0x03},	{0x03, 0x12, 0x02},
		{0x03, 0x13, 0x04},	{0x03, 0x14, 0x0B},	{0x03, 0x15, 0x08},	{0x04, 0x12, 0x03},	{0x04, 0x13, 0x05},
		{0x05, 0x12, 0x04},	{0x05, 0x13, 0x06},	{0x06, 0x12, 0x05},	{0x06, 0x13, 0x0E},	{0x07, 0x12, 0x08},
		{0x07, 0x13, 0x14},	{0x08, 0x12, 0x03},	{0x08, 0x13, 0x07},	{0x09, 0x12, 0x0A},	{0x09, 0x13, 0x0F},
		{0x09, 0x14, 0x0C},	{0x0A, 0x12, 0x01},	{0x0A, 0x13, 0x09},	{0x0B, 0x12, 0x03},	{0x0C, 0x12, 0x09},
		{0x0C, 0x13, 0x0D},	{0x0C, 0x14, 0xC0},	{0x0D, 0x12, 0x0C},	{0x0D, 0x13, 0xDE},	{0x0E, 0x12, 0xA1},
		{0x0E, 0x13, 0x06},	{0x0F, 0x12, 0xA2},	{0x0F, 0x13, 0x09},	{0x11, 0x12, 0x12},	{0x11, 0x13, 0xA2},
		{0x12, 0x12, 0xBF},	{0x12, 0x13, 0x11},	{0x14, 0x12, 0xDD},	{0x14, 0x13, 0x07},	{0x15, 0x12, 0xA3},
		{0x15, 0x13, 0x1C},	{0x17, 0x12, 0x18},	{0x17, 0x13, 0xDD},	{0x18, 0x12, 0xC0},	{0x18, 0x13, 0x17},
		{0x19, 0x12, 0xC0},	{0x19, 0x13, 0x1A},	{0x1A, 0x12, 0x19},	{0x1A, 0x13, 0xA4},	{0x1A, 0x14, 0x1B},
		{0x1B, 0x12, 0x1A},	{0x1B, 0x13, 0x1C},	{0x1C, 0x12, 0x1B},	{0x1C, 0x13, 0x1D},	{0x1C, 0x14, 0xEB},
		{0x1C, 0x15, 0x1E},	{0x1C, 0x16, 0x15},	{0x1C, 0x17, 0x87},	{0x1D, 0x12, 0x1C},	{0x1D, 0x13, 0xA4},
		{0x1E, 0x12, 0x1F},	{0x1E, 0x13, 0x1C},	{0x1F, 0x12, 0x21},	{0x1F, 0x13, 0x1E},	{0x21, 0x13, 0x1F},
		{0x24, 0x12, 0x87},	{0x87, 0x12, 0x24},	{0x87, 0x13, 0x1C},	{0xA1, 0x12, 0x0E},	{0xA2, 0x12, 0x11},
		{0xA2, 0x13, 0x0F},	{0xA3, 0x12, 0xBF},	{0xA3, 0x13, 0x15},	{0xA4, 0x12, 0x1A},	{0xA4, 0x13, 0x1D},
		{0xBF, 0x12, 0x12},	{0xBF, 0x13, 0xA3},	{0xC0, 0x12, 0x19},	{0xC0, 0x13, 0x0C},	{0xC0, 0x14, 0x18},
		{0xDD, 0x12, 0x17},	{0xDD, 0x13, 0x14},	{0xDE, 0x12, 0x0D},	{0xEB, 0x12, 0x1C},
	};
	uint8_t pos = c.g8(G_OVERVIEW_POS);
	uint16_t verb = c.g16(G_VERB), act = c.g16(G_ACTION);
	bool known = false;
	for (const auto &mv : moves) {
		if (mv[0] != pos)
			continue;
		known = true;
		if (verb == 0x63 && act == mv[1]) {
			c.s8(G_OVERVIEW_FROM, pos);
			c.s8(G_LEAVE_ROOM, 1);
			c.s8(G_OVERVIEW_POS, mv[2]);
			return;
		}
	}
	if (!known)
		return;
	if (pos == 0x0B && verb == 1 && act == 0x13) { // look at the book
		say(c, 13, 0x19CD, 0x19F3, 0x19F3, 0x19F3, 0x19F3); // "Da liegt etwas... ein kleines Buch..."
	} else if (pos == 0x0B && verb == 4 && act == 0x13) { // take the book
		c.callFar(22, 0x720B, Args().p(codeStr(c, 13, 0x19F3)).w(0x0E).w(0x00AC).w(0x7EDA).w(0x36).w(0x87).w(9).w(1).w(0x10).w(0)); // HeroUseAnim
		c.s8(0x2417, 1);
		c.s8(0x2418, 0);
		c.callFar(22, 0x941C, Args().w(1).w(1).w(6).w(0).w(0)); // SetHotspotState
	} else if (pos == 0x21 && verb == 0x63 && act == 0x12) { // way out to room 6
		c.s8(G_OVERVIEW_FROM, pos);
		c.s8(G_LEAVE_ROOM, 1);
		c.s8(0xFBDC, 1);
		c.s8(G_ROOM, 6);
	} else if (pos == 0x24 && verb == 1 && act == 0x13) {
		say(c, 13, 0x19F4, 0x1A18, 0x19F3, 0x19F3, 0x19F3); // "Sieh an... da hat ein netter Mensch" / "was für mich deponiert..."
	} else if (pos == 0x24 && verb == 4 && act == 0x14) {
		c.callFar(22, 0x720B, Args().p(codeStr(c, 13, 0x19F3)).w(0x0E).w(0x00AC).w(0x7F8B).w(0x64).w(0x17B).w(5).w(1).w(0x24).w(0)); // HeroUseAnim
		c.s8(0x2419, 0);
		c.s8(0x241A, 1);
		c.s8(0x24A0, 1);
		c.callFar(22, 0x941C, Args().w(1).w(1).w(6).w(0).w(0)); // SetHotspotState
	} else
		defaultResponse(c);
}

// procedure DispatchRoomAction   (2:34B2)
// After a verb was chosen: global item actions first (they may handle it,
// FBD7), otherwise the script of the current room. A few rooms have two
// scripts, chosen by a story flag.
void DispatchRoomAction(Ctx &c) {
	struct Script { uint8_t room, seg; uint16_t off; };
	static const Script scripts[] = {
		{0x01, 12, 0x30FE}, {0x02, 12, 0x28F1}, {0x03, 13, 0x0730}, {0x04, 12, 0x258B}, {0x05, 13, 0x1A32},
		{0x06, 12, 0x1EF4}, {0x07, 12, 0x1938}, {0x08, 11, 0x3B04}, {0x09, 11, 0x3845}, {0x0B, 11, 0x312A},
		{0x0C, 12, 0x0830}, {0x0D, 11, 0x286A}, {0x0E, 11, 0x1BE4}, {0x10, 9, 0x3D2B}, {0x11, 11, 0x0A39},
		{0x12, 11, 0x022C}, {0x13, 10, 0x35A8}, {0x14, 10, 0x2B0B}, {0x15, 10, 0x277D}, {0x16, 10, 0x21D0},
		{0x17, 9, 0x3BEA}, {0x18, 8, 0x2E25}, {0x19, 8, 0x2A53}, {0x1A, 8, 0x26C3}, {0x1B, 10, 0x0E1C},
		{0x1C, 9, 0x38F4}, {0x1D, 7, 0x3F2C}, {0x1E, 10, 0x03AE}, {0x1F, 1, 0x2D6E}, {0x21, 1, 0x24E5},
		{0x22, 1, 0x232C}, {0x23, 9, 0x35CE}, {0x24, 9, 0x2E78}, {0x26, 8, 0x3E0A}, {0x27, 9, 0x2018},
		{0x29, 8, 0x1AA8}, {0x2A, 8, 0x1EC0}, {0x2B, 9, 0x0DFD}, {0x2C, 9, 0x0811}, {0x2D, 8, 0x2299},
		{0x2E, 1, 0x3D20}, {0x2F, 1, 0x3E47}, {0x30, 9, 0x0222}, {0x31, 8, 0x39FD}, {0x32, 8, 0x374A},
		{0x33, 8, 0x352E}, {0x34, 8, 0x323E}, {0x35, 7, 0x3A30}, {0x36, 7, 0x25A6}, {0x37, 7, 0x1E1C},
		{0x39, 1, 0x3381}, {0x3A, 7, 0x0128}, {0x3D, 1, 0x13FD}, {0x3E, 8, 0x30B7},
	};
	c.s8(0xFC03, c.g8(G_ROOM)); // g_prevRoom
	c.s8(0xFBBD, 0);            // g_dialogActive
	c.s8(0xFBD8, 0);
	c.callFar(13, 0x34B0); // GlobalItemActions
	if (c.g8(0xFBD7))
		return;
	uint8_t room = c.g8(G_ROOM);
	for (const Script &s : scripts)
		if (s.room == room) {
			c.callFar(s.seg, s.off);
			return;
		}
	auto flag = [&](uint16_t a) { return c.g8(a) != 0; };
	switch (room) {
	case 0x0A: flag(0x2580) ? c.callFar(1, 0x3FF5) : c.callFar(1, 0x2216); break;
	case 0x0F: flag(0x2528) ? c.callFar(11, 0x11CA) : c.callFar(11, 0x15F9); break;
	case 0x20: flag(0x25CA) ? c.callFar(1, 0x12A1) : c.callFar(1, 0x299E); break;
	case 0x25:
		if (flag(0x2478) || flag(0x249D))
			c.callFar(9, 0x2536);
		else if (flag(0x24FC) || flag(0x24FD))
			c.callFar(9, 0x22FF);
		else
			c.callFar(9, 0x28D6);
		break;
	case 0x28: flag(0x251D) ? c.callFar(1, 0x301F) : c.callFar(9, 0x14E9); break;
	case 0x3C: flag(0x2589) ? c.callFar(1, 0x1BA1) : c.callFar(8, 0x072C); break;
	}
}

Register reg({
	{"DispatchRoomAction", 2, 0x34B2, 4, FAR, DispatchRoomAction},
	{"GlobalItemActions", 13, 0x34B0, 0, FAR, GlobalItemActions},
	{"Room4Action", 12, 0x258B, 0, FAR, Room4Action},
	{"CaveOverviewAction", 13, 0x1A32, 0, FAR, CaveOverviewAction},
});

} // namespace
} // namespace native

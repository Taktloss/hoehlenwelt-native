// Room scripts (segment 13 and following): what happens when a verb is used
// on a hotspot in a particular room.
#include "dialogs.h"
#include "flags.h"
#include "globals.h"
#include "items.h"
#include "native.h"
#include "rooms.h"
#include "verbs.h"

#include <initializer_list>
#include <string>

namespace native {
namespace {

Ptr codeStr(Ctx &c, int seg, uint16_t off) { return {off, c.m.segSel[seg]}; }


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
	c.s8(g_itemActionDone, 1);
	uint16_t verb = c.g16(g_verb), act = c.g16(g_action);
	auto unhandled = [&]() { c.s8(g_itemActionDone, 0); };
	auto refreshInventory = [&](uint16_t a, uint16_t b1, uint16_t b2) {
		c.callFar(22, 0x0849, Args().w(a));
		c.callFar(22, 0x08C5, Args().w(b1).w(b2));
		c.callFar(22, 0x0508); // HotspotsEnable
		c.callFar(22, 0x2E07, Args().w(c.g8(g_barOpen) ? 1 : 0));
	};
	switch (verb) {
	case verb::onItem(verb::EXAMINE): // look at
		for (const ItemLook &l : itemLooks)
			if (l.item == act) {
				sayGI(c, l.lines);
				return;
			}
		if (act == 0x0A) {
			if (c.g8(g_flags + flag::TIN_BOWL_HAS_PORRIDGE))
				sayGI(c, {0x293A, 0x2958, 0x2977}); // "Ein Blechnapf - mit irgendwas" ...
		} else if (act == 0x1D) { // purse
			if (c.g8(g_flags + flag::MONEY_FOLINT) == 0) {
				sayGI(c, {0x2E52}); // "Tja. Leider bin ich zur Zeit absolut PLEITE."
				return;
			}
			std::string s = c.pstr(codeStr(c, 13, 0x2E81)) + std::to_string(c.g8(g_flags + flag::MONEY_FOLINT)) + c.pstr(codeStr(c, 13, 0x2E97));
			Machine &m = c.m;
			uint32_t savedSp = m.cpu.r[R_SP];
			m.cpu.r[R_SP] = (uint16_t)(m.cpu.sp() - 0x100);
			Ptr tmp{m.cpu.sp(), m.cpu.s[S_SS].sel};
			c.setPstr(tmp, s); // "Zur Zeit besitze ich " n " Folint."
			Ptr e = codeStr(c, 13, 0x277D);
			c.callFar(22, 0x32CB, Args().p(tmp).p(e).p(e).p(e).p(e)); // Say
			m.cpu.r[R_SP] = savedSp;
		} else if (act == 0x3A) {
			if (c.g8(g_flags + flag::AIR_BEAN_IDENTIFIED))
				sayGI(c, {0x3240, 0x325C, 0x326D}); // "Eine wahrhaftige Luftbohne!" ...
			else
				sayGI(c, {0x320F}); // "Sein oder nicht sein, das ist hier die Frage...!"
		} else
			unhandled();
		return;
	case verb::onItems(verb::USE_WITH):
		if (act == 0x392) {
			refreshInventory(0x0E, 9, 0x11);
			c.s8(g_flags + flag::HAS_PORRIDGE, 0);
			sayGI(c, {0x3395, 0x33BB}); // "Na gut. Jetzt hab ich eine Breilatte." ...
		} else if (act == 0x130) {
			c.s8(g_flags + flag::MASK_HAS_OXYGEN_CARTRIDGE, 1);
			c.s8(g_flags + flag::HAS_OXYGEN_CARTRIDGE, 0);
			refreshInventory(3, 4, 0x0C);
		} else
			unhandled();
		return;
	case verb::onItem(verb::USE): // use
		if (act == 4) {
			if (!c.g8(g_flags + flag::MASK_HAS_OXYGEN_CARTRIDGE))
				sayGI(c, {0x33D6, 0x33F2}); // "Das wird nicht viel nützen." "Sie ist leer."
		} else if (act == 0x0C) { // breathing mask
			if (!c.g8(g_flags + flag::WEARING_BREATHING_MASK)) {
				c.callFar(22, 0x720B, Args().p(codeStr(c, 13, 0x3400)).w(0x0D).w(0).w(0).w(0).w(0).w(0).w(0).w(0).w(0)); // HeroUseAnim "MaskeAuf"
				c.s8(g_heroFrame, 0x22); // hero frame
				c.s8(g_hero + 1, 1);
				c.s8(g_heroFacing, 0x22);
				c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY(heroY)
				c.callFar(24, 0x384E); // RenderFrame
			} else
				sayGI(c, {0x3409}); // "Ich habe die Maske schon aufgesetzt !"
		} else
			unhandled();
		return;
	case verb::onItem(verb::DISASSEMBLE):
		if (act == 0x0A)
			sayGI(c, {0x342F, 0x3449}); // "Puuh - dieses Klebzeug..." ...
		return;
	case verb::onItem(verb::SMELL):
		if (act == 0x0A && c.g8(g_flags + flag::TIN_BOWL_HAS_PORRIDGE))
			sayGI(c, {0x3473, 0x3495}); // "Ummpff... das ist kein Essen, das" ...
		else
			unhandled();
		return;
	default: // includes 0xC8
		unhandled();
	}
}

// Room scripts generated by tools/derive_room.py; regenerate instead of editing.

// procedure Room1Action   (12:30FE), derived by tools/derive_room.py
void Room1Action(Ctx &c) {
	constexpr int SEG = 12;
	auto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x2B10, l); };
	uint16_t verb = c.g16(g_verb), act = c.g16(g_action);
	switch (verb) {
	case verb::EXAMINE:
		switch (act) {
		case 0x12:
			if (c.g8(g_flags)) {
				say({0x2AF2}); // "Ziemlich zu, würde ich sagen."
			} else {
				say({0x2B11}); // "Da gehts raus - auf die Oberfläche dieses Planeten."
			}
			break;
		case 0x13: // Knopf
			say({0x2B45, 0x2B69}); // "Ein roter Knopf. Das Zeichen darauf"
			break;
		case 0x14: // Taste
			say({0x2B8C}); // "Eine gelbe Taste - leider steht nichts drauf."
			break;
		case 0x15: // Messuhr
			if (c.g8(g_flags + flag::ROOM1_CABIN_PRESSURIZED)) {
				say({0x2BBA}); // "Eine Druck-Anzeige. Sie steht auf... 100 Prozent."
			} else {
				say({0x2BEC}); // "Der Druck ist sozusagen Null."
			}
			break;
		case 0x16: // Fensterchen
			if (c.g8(g_flags)) {
				say({0x2C0A}); // "Oha ! Da draußen sieht`s aus wie auf dem Mond !"
			}
			break;
		case 0x17: // Blechschrank
			say({0x2C3A, 0x2C61}); // "Ziemlich schmal. Meine große Garderobe"
			break;
		case 0x18: // Pilotensessel
			say({0x2C7D, 0x2C9D}); // "Ein Pilotensessel. Offenbar für"
			break;
		case 0x19: // Konsolen
			say({0x2CB3, 0x2CCD}); // "Schaltkonsolen, Armaturen"
			break;
		case 0x1A: // Schalter
			if (c.g8(g_flags + flag::ROOM1_GREEN_SWITCH_ACTIVE)) {
				say({0x2CE2, 0x2D05}); // "Ein Schalter, der grün leuchtet - "
			} else {
				say({0x2D26}); // "Ein einzelner, grüner Schalter."
			}
			break;
		case 0x1B: // Sicherheitsschloß
			say({0x2D46, 0x2D6F}); // "Das Ding ist klein und eher unauffällig."
			break;
		case 0x1C: // Cal
			say({0x2D9B}); // "Der schläft. Tief und fest. Wie schön für ihn."
			break;
		case 0x1D: // Masterkey / Schlüssel
			if (c.g8(g_flags + flag::ROOM1_KEY_IN_SWITCH_LOCK)) {
				say({0x2DCA, 0x2DEB}); // "Da steckt ein kleiner, silberner"
			} else {
				say({0x2E00, 0x2E22}); // "Sieh an. Ein kleiner Schlüssel..."
			}
			break;
		case 0x1E: // Sauerstoffpatrone
			say({0x2E4B, 0x2E6D}); // "Sieh an - Eine Sauerstoffpatrone."
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::TALK_TO:
		switch (act) {
		case 0x1C: // Cal
			say({0x2E8E, 0x2EA8}); // "Wie soll ich das machen ?"
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::TAKE:
		switch (act) {
		case 0x1D: // Masterkey / Schlüssel
			if (c.g8(g_flags + flag::ROOM1_KEY_IN_SWITCH_LOCK)) {
				c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x2ED4)).w(0x4).w(0x9A).w(0xF87A).w(0x1C9).w(0xEC).w(0x9).w(0x0).w(item::MASTERKEY).w(0x0)); // HeroUseAnim "R1LampenAus"
				c.callFar(22, 0x941C, Args().w(0x1).w(0x7).w(0x6).w(0x0).w(0x0)); // SetHotspotState
				c.s8(g_flags + flag::ROOM1_KEY_IN_SWITCH_LOCK, 0);
				c.s8(g_flags + flag::ROOM1_KEY_TAKEN, 1);
				c.s8(g_flags + flag::ROOM1_GREEN_SWITCH_ACTIVE, 0);
				c.s8(g_flags + flag::ROOM2_CARGO_HATCH_CLOSED, 1);
				c.s8(g_flags + flag::ROOM2_CARGO_HATCH_OPEN, 0);
			} else {
				if (!c.g8(g_flags + flag::ROOM1_KEY_TAKEN)) {
					c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x2B10)).w(0x5).w(0x9A).w(0xF6D4).w(0x1A7).w(0xCC).w(0x9).w(0x1).w(item::MASTERKEY).w(0x0)); // HeroUseAnim
					c.s8(g_flags + flag::ROOM1_KEY_TAKEN, 1);
					c.callFar(22, 0x941C, Args().w(0x1).w(0x3).w(0x6).w(0x0).w(0x0)); // SetHotspotState
				}
			}
			break;
		case 0x1E: // Sauerstoffpatrone
			c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x2B10)).w(0x3).w(0x9B).w(0x260B).w(0x1A).w(0xAD).w(0x9).w(0x1).w(item::OXYGEN_CARTRIDGE).w(0x0)); // HeroUseAnim
			c.callFar(22, 0x941C, Args().w(0x1).w(0x3).w(0x6).w(0x0).w(0x0)); // SetHotspotState
			c.s8(g_flags + flag::ROOM1_OXYGEN_CARTRIDGE_IN_LOCKER, 0);
			c.s8(g_flags + flag::HAS_OXYGEN_CARTRIDGE, 1);
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::PRESS:
		switch (act) {
		case 0x13: // Knopf
			if (c.g8(g_flags + flag::ROOM1_CABIN_PRESSURIZED)) {
				say({0x2EE0, 0x2F05}); // "Bevor ich da draufdrücke, sollte ich"
			} else {
				if (c.g8(g_flags)) {
					if (c.g8(g_flags + flag::ROOM1_LOCKER_CLOSED)) {
						c.s8(g_flags, 0);
						c.callFar(22, 0x0003, Args().w(0x0).w(0x0).w(0x393).w(0x8700).w(0x0).w(0x8).w(0x1).w(0x33).w(0x5E).w(0x9).w(0x9D).w(0x8666).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
						c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x0).w(0x0).w(0x0)); // SetHotspotState
						c.callFar(22, 0x941C, Args().w(0x2).w(0x2).w(0x1).w(0x0).w(0x0)); // SetHotspotState
						say({0x2F63}); // "Aha."
					} else {
						say({0x2F25, 0x2F51}); // "Ich sollte vorher die Schranktür schließen."
					}
				} else {
					if (c.g8(g_flags + flag::ROOM1_LOCKER_CLOSED)) {
						c.s8(g_flags, 1);
						c.callFar(22, 0x0003, Args().w(0x0).w(0x0).w(0x393).w(0xC95C).w(0x0).w(0x8).w(0x1).w(0x33).w(0x5E).w(0x9).w(0x9D).w(0xB8D1).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
						c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x0).w(0x0).w(0x0)); // SetHotspotState
						c.callFar(22, 0x941C, Args().w(0x2).w(0x2).w(0x1).w(0x0).w(0x0)); // SetHotspotState
						say({0x2F68}); // "Klappe zu, Affe tot."
					} else {
						say({0x2F25, 0x2F51}); // "Ich sollte vorher die Schranktür schließen."
					}
				}
			}
			break;
		case 0x14: // Taste
			if (c.g8(g_flags + flag::WEARING_BREATHING_MASK)) {
				if (c.g8(g_flags)) {
					c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x2B10)).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
					if (c.g8(g_flags + flag::ROOM1_CABIN_PRESSURIZED)) {
						c.s8(g_flags + flag::ROOM1_CABIN_PRESSURIZED, 0);
						c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x0).w(0x0).w(0x0)); // SetHotspotState
						c.callFar(22, 0x941C, Args().w(0x2).w(0x6).w(0x8).w(0x0).w(0x0)); // SetHotspotState
						say({0x2F93}); // "Sieh an ! Die Taste für den Druckausgleich."
					} else {
						c.s8(g_flags + flag::ROOM1_CABIN_PRESSURIZED, 1);
						c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x0).w(0x0).w(0x0)); // SetHotspotState
						c.callFar(22, 0x941C, Args().w(0x2).w(0x6).w(0x8).w(0x0).w(0x0)); // SetHotspotState
						say({0x2F93}); // "Sieh an ! Die Taste für den Druckausgleich."
					}
				} else {
					c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x2B10)).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
					say({0x2F7D}); // "Da passiert nichts..."
				}
			} else {
				say({0x2FBF, 0x2FE6}); // "Hm...ich glaube, das endet fatal, wenn"
			}
			break;
		case 0x1A: // Schalter
			if (c.g8(g_flags + flag::ROOM1_GREEN_SWITCH_ACTIVE)) {
				c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x2B10)).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
				say({0x301C}); // "Was war das denn für ein Geräusch ?"
				c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x0).w(0x0).w(0x0)); // SetHotspotState
				c.callFar(22, 0x941C, Args().w(0x2).w(0x4).w(0x7).w(0x0).w(0x0)); // SetHotspotState
				if (c.g8(g_flags + flag::ROOM2_CARGO_HATCH_CLOSED)) {
					c.s8(g_flags + flag::ROOM2_CARGO_HATCH_CLOSED, 0);
					c.s8(g_flags + flag::ROOM2_CARGO_HATCH_OPEN, 1);
				} else {
					c.s8(g_flags + flag::ROOM2_CARGO_HATCH_CLOSED, 1);
					c.s8(g_flags + flag::ROOM2_CARGO_HATCH_OPEN, 0);
				}
			} else {
				c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x2B10)).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
				say({0x3002}); // "Hm. Es passiert nichts..."
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::CLOSE:
		switch (act) {
		case 0x17: // Blechschrank
			c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x2B10)).w(0x5).w(0x9B).w(0x4394).w(0x12).w(0x62).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
			c.s8(g_flags + flag::ROOM1_LOCKER_CLOSED, 1);
			c.callFar(22, 0x941C, Args().w(0x1).w(0x5).w(0x6).w(0x0).w(0x0)); // SetHotspotState
			c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x12).w(0x0).w(0x10).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x3040)).w(0x17).w(0x1).w(0x0).w(0x5E).w(0x38).w(0x103).w(0x1).w(0x2F).w(0x110).w(0x66)); // DefineHotspot "Blechschrank"
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::OPEN:
		switch (act) {
		case 0x12:
			say({0x304D, 0x306D, 0x308C}); // "Das ist eine hydraulische Tür !"
			break;
		case 0x17: // Blechschrank
			if (c.g8(g_flags + flag::ROOM1_LOCKER_CLOSED)) {
				c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x2B10)).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
				say({0x30A9}); // "Hm... der ist abgesperrt..."
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::WALK:
		switch (act) {
		case 0x12:
			if (!c.g8(g_flags)) {
				c.s8(g_leaveRoom, 1);
				c.s8(g_room, room::R02_LANDING_SITE);
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::onItem(verb::USE_WITH):
		switch (act) {
		case 0xDF: // Masterkey + Blechschrank
			if (c.g8(g_flags + flag::ROOM1_OXYGEN_CARTRIDGE_IN_LOCKER)) {
				c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x2B10)).w(0x5).w(0x9B).w(0x6486).w(0x12).w(0x62).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
				c.s8(g_flags + flag::ROOM1_LOCKER_CLOSED, 0);
				c.callFar(22, 0x941C, Args().w(0x1).w(0x5).w(0x6).w(0x0).w(0x0)); // SetHotspotState
				c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0xC).w(0x0).w(0x10).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x3040)).w(0x17).w(0x1).w(0x0).w(0x5E).w(0x38).w(0x103).w(0x1).w(0x2F).w(0x110).w(0x66)); // DefineHotspot "Blechschrank"
				c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x30EC)).w(0x1E).w(0x1).w(0x1D).w(0xAF).w(0x22).w(0xB5).w(c.g8(g_flags + flag::ROOM1_OXYGEN_CARTRIDGE_IN_LOCKER)).w(0x2F).w(0x110).w(0x66)); // DefineHotspot "Sauerstoffpatrone"
			} else {
				say({0x30D0}); // "Wozu. Der ist sowieso leer."
			}
			break;
		case 0xE3: // Masterkey + Sicherheitsschloß
			c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x30C5)).w(0x4).w(0x9A).w(0xF75B).w(0x1C9).w(0xEC).w(0x9).w(0x0).w(0xFFFF).w(item::MASTERKEY)); // HeroUseAnim "R1LampenAn"
			c.s8(g_flags + flag::ROOM1_KEY_IN_SWITCH_LOCK, 1);
			c.s8(g_flags + flag::ROOM1_KEY_TAKEN, 0);
			c.s8(g_flags + flag::ROOM1_GREEN_SWITCH_ACTIVE, 1);
			c.callFar(22, 0x941C, Args().w(0x1).w(0x7).w(0x6).w(0x0).w(0x0)); // SetHotspotState
			break;
		default:
			defaultResponse(c);
		}
		break;
	default:
		defaultResponse(c);
	}
}


// room 4: cave with the moon car
// procedure Room4Action   (12:258B), derived by tools/derive_room.py
void Room4Action(Ctx &c) {
	constexpr int SEG = 12;
	auto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x2420, l); };
	uint16_t verb = c.g16(g_verb), act = c.g16(g_action);
	switch (verb) {
	case verb::EXAMINE:
		switch (act) {
		case 0x12: // Schlucht
			say({0x2421}); // "Da geht`s ja ganz schön `runter..."
			break;
		case 0x13: // Fahrzeug
			say({0x2444}); // "Mein Mondauto."
			break;
		case 0x14: // Felsbrücke
			say({0x2453}); // "Eine hübsche Brücke. Hoffentlich hält sie auch..."
			break;
		case 0x15: // Himmel
			say({0x2485, 0x24B8}); // "Diese Sternenbilder hab` ich noch nie gesehen. Muß"
			break;
		case 0x16: // Felsen
			say({0x24E3, 0x2505, 0x252E}); // "Das sind ja seltsame Formationen."
			break;
		case 0x17: // Tunnel
			say({0x2557}); // "Wenn es das ist, was ich hoffe, daß es ist, dann..."
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::USE:
		switch (act) {
		case 0x13: // Fahrzeug
			say({0x23C4, 0x23F1}); // "Ich schätze, ich sollte mich nicht rückwärts"
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::WALK:
		switch (act) {
		case 0x17: // Tunnel
			c.s8(g_leaveRoom, 1);
			c.s8(g_room, room::R05_CAVE_OVERVIEW);
			c.s8(g_overviewFrom, 1);
			c.s8(g_overviewPos, 1);
			break;
		case 0x18: // Tunnel
			say({0x23C4, 0x23F1}); // "Ich schätze, ich sollte mich nicht rückwärts"
			break;
		default:
			defaultResponse(c);
		}
		break;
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
	uint8_t pos = c.g8(g_overviewPos);
	uint16_t verb = c.g16(g_verb), act = c.g16(g_action);
	bool known = false;
	for (const auto &mv : moves) {
		if (mv[0] != pos)
			continue;
		known = true;
		if (verb == verb::WALK && act == mv[1]) {
			c.s8(g_overviewFrom, pos);
			c.s8(g_leaveRoom, 1);
			c.s8(g_overviewPos, mv[2]);
			return;
		}
	}
	if (!known)
		return;
	if (pos == 0x0B && verb == verb::EXAMINE && act == 0x13) { // look at the book
		say(c, 13, 0x19CD, 0x19F3, 0x19F3, 0x19F3, 0x19F3); // "Da liegt etwas... ein kleines Buch..."
	} else if (pos == 0x0B && verb == verb::TAKE && act == 0x13) { // take the book
		c.callFar(22, 0x720B, Args().p(codeStr(c, 13, 0x19F3)).w(0x0E).w(0x00AC).w(0x7EDA).w(0x36).w(0x87).w(9).w(1).w(item::BOOK).w(0)); // HeroUseAnim
		c.s8(g_flags + flag::HAS_BOOK, 1);
		c.s8(g_flags + flag::BOOK_IN_CAVE, 0);
		c.callFar(22, 0x941C, Args().w(1).w(1).w(6).w(0).w(0)); // SetHotspotState
	} else if (pos == 0x21 && verb == verb::WALK && act == 0x12) { // way out to room 6
		c.s8(g_overviewFrom, pos);
		c.s8(g_leaveRoom, 1);
		c.s8(g_overviewExit, 1);
		c.s8(g_room, room::R06_AIRLOCK);
	} else if (pos == 0x24 && verb == verb::EXAMINE && act == 0x13) {
		say(c, 13, 0x19F4, 0x1A18, 0x19F3, 0x19F3, 0x19F3); // "Sieh an... da hat ein netter Mensch" / "was für mich deponiert..."
	} else if (pos == 0x24 && verb == verb::TAKE && act == 0x14) {
		c.callFar(22, 0x720B, Args().p(codeStr(c, 13, 0x19F3)).w(0x0E).w(0x00AC).w(0x7F8B).w(0x64).w(0x17B).w(5).w(1).w(item::MAP_NE).w(0)); // HeroUseAnim
		c.s8(g_flags + flag::MAP_IN_CAVE, 0);
		c.s8(g_flags + flag::HAS_CAVE_MAP, 1);
		c.s8(g_flags + flag::TOOK_DEPOSITED_ITEM_CAVE, 1);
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
	c.s8(g_prevRoom, c.g8(g_room));
	c.s8(g_dialogActive, 0);
	c.s8(g_defaultResponseGiven, 0);
	c.callFar(13, 0x34B0); // GlobalItemActions
	if (c.g8(g_itemActionDone))
		return;
	uint8_t room = c.g8(g_room);
	for (const Script &s : scripts)
		if (s.room == room) {
			c.callFar(s.seg, s.off);
			return;
		}
	auto set = [&](uint16_t f) { return c.g8(g_flags + f) != 0; };
	switch (room) {
	case room::R0A_GUARD_CAPTAIN:
		set(flag::ROOM0A_FIRST_VISIT) ? c.callFar(1, 0x3FF5) /* Room0AaAction */ : c.callFar(1, 0x2216) /* Room0AbAction */;
		break;
	case room::R0F_PRISON_CORRIDOR_GUARD:
		set(flag::ROOM3C_REACHED) ? c.callFar(11, 0x11CA) /* Room0FaAction */ : c.callFar(11, 0x15F9) /* Room0FbAction */;
		break;
	case room::R20_SEKAMIDOOR:
		set(flag::CRYSTAL_DELIVERED_TO_CAL) ? c.callFar(1, 0x12A1) /* Room20aAction */ : c.callFar(1, 0x299E) /* Room20bAction */;
		break;
	case room::R25_INN:
		if (set(flag::LECTURE_STARTS_NEXT_INN_VISIT) || set(flag::INN_LECTURE_VARIANT_ACTIVE))
			c.callFar(9, 0x2536); // Room25aAction
		else if (set(flag::ROOM25B_GUILD_MEETING_PENDING) || set(flag::AT_GUILD_MEETING_ROOM25B))
			c.callFar(9, 0x22FF); // Room25bAction
		else
			c.callFar(9, 0x28D6); // Room25cAction
		break;
	case room::R28_DRAGON_CAVE:
		set(flag::SUSI_FED_ROOM28) ? c.callFar(1, 0x301F) /* Room28aAction */ : c.callFar(9, 0x14E9) /* Room28bAction */;
		break;
	case room::R3C_NOTICE_BOARD:
		set(flag::ROOM3C_OFFICER_AT_DESK) ? c.callFar(1, 0x1BA1) /* Room3CaAction */ : c.callFar(8, 0x072C) /* Room3CbAction */;
		break;
	}
}

// procedure Room2Action   (12:28F1), derived by tools/derive_room.py
void Room2Action(Ctx &c) {
	constexpr int SEG = 12;
	auto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x2763, l); };
	uint16_t verb = c.g16(g_verb), act = c.g16(g_action);
	switch (verb) {
	case verb::EXAMINE:
		switch (act) {
		case 0x12: // Luke / Laderaum
			if (c.g8(g_flags + flag::ROOM2_CARGO_HATCH_CLOSED)) {
				say({0x2764}); // "Sieh an ! Eine Ladeluke !"
			} else {
				say({0x277E}); // "Das muß eine Art Laderaum sein..."
			}
			break;
		case 0x13: // Luke
			say({0x27A0, 0x27C7}); // "Die Ladeluke ist offen. Dahinter liegt"
			break;
		case 0x14: // Raumschiff
			say({0x27E2, 0x2808, 0x2827}); // "Ein richtig altmodischer Raumdampfer."
			break;
		case 0x15: // Bergzinken
			say({0x283D, 0x2863}); // "Gut, daß ich da bei der Landung nicht"
			break;
		case 0x17: // Mondauto
			say({0x287A}); // "Jetzt müßte es nur noch anspringen."
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::USE:
		switch (act) {
		case 0x17: // Mondauto
			say({0x289E, 0x28CB}); // "Tja... da ist nicht viel los mit "benutzen"."
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::WALK:
		switch (act) {
		case 0x12: // Luke / Laderaum
			if (!c.g8(g_flags + flag::ROOM2_CARGO_HATCH_CLOSED)) {
				c.s8(g_leaveRoom, 1);
				c.s8(g_room, room::R03_CARGO_HOLD);
			}
			break;
		case 0x15: // Bergzinken
			say({0x270C, 0x2733}); // "Ziemlich weit weg. Laufen kann ich bis"
			break;
		case 0x16: // Tür
			c.s8(g_leaveRoom, 1);
			c.s8(g_room, room::R01_SPACESHIP_COCKPIT);
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::onItem(verb::USE_WITH):
		switch (act) {
		case 0xDF: // Masterkey + Mondauto
			c.callFar(22, 0x0003, Args().w(0x0).w(0x0).w(0x397).w(0xFEF9).w(0x0).w(0x3).w(0x0).w(0x21D).w(0x108).w(0x9).w(0x9E).w(0xEBAC).w(0x0).w(0xFFFF).w(0x2).w(0x0)); // SeqSetup1
			c.callFar(22, 0x941C, Args().w(0x1).w(0x2).w(0x11).w(0x0).w(0x0)); // SetHotspotState
			c.callFar(22, 0x941C, Args().w(0x2).w(0x1).w(0x13).w(0x0).w(0x0)); // SetHotspotState
			c.s8(g_leaveRoom, 1);
			c.s8(g_room, room::R04_GORGE_BRIDGE);
			break;
		default:
			defaultResponse(c);
		}
		break;
	default:
		defaultResponse(c);
	}
}
// procedure Room3Action   (13:0730), derived by tools/derive_room.py
void Room3Action(Ctx &c) {
	constexpr int SEG = 13;
	auto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x0026, l); };
	uint16_t verb = c.g16(g_verb), act = c.g16(g_action);
	switch (verb) {
	case verb::EXAMINE:
		switch (act) {
		case 0x12: // Regal
			say({0x0002}); // 
			break;
		case 0x13: // Hebel
			say({0x0027, 0x0051}); // "Ein Hebel. Irgendwas wird wohl passieren,"
			break;
		case 0x14: // Werkbank
			say({0x007D}); // "Eine Werkbank. Ziemlich ölverschmiert."
			break;
		case 0x15: // Kasten
			say({0x00A4}); // "Wohl eines von den mächtig vielen Ersatzteilen hier."
			break;
		case 0x16: // Aggregat
			if (c.g8(g_flags + flag::ROOM3_AGGREGATE_SEQ_SHOWN)) {
				say({0x00F7, 0x0114}); // "Irgendein größeres Aggregat."
			} else {
				if (c.g8(g_flags + flag::ROOM3_EMPTY_BATTERY_ON_BENCH)) {
					c.callFar(22, 0x0003, Args().w(0x0).w(0x0).w(0x3B6).w(0x27CB).w(0x0).w(0x1).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
					c.callFar(22, 0x018C, Args().w(0x83).w(0x102).w(0x66).w(0xA1).w(0x104).w(0x44).w(0x0)); // SeqHeroExit
					c.callFar(22, 0x941C, Args().w(0x1).w(0x6).w(0x1A).w(0x0).w(0x0)); // SetHotspotState
					say({0x00D9}); // "Das Abenteuer fängt ja gut an"
					c.s8(g_flags + flag::ROOM3_AGGREGATE_SEQ_SHOWN, 1);
				} else {
					if (c.g8(g_flags + flag::HAS_EMPTY_BATTERY)) {
						c.callFar(22, 0x0003, Args().w(0x33).w(0x4C).w(0x3BD).w(0x8DB).w(0x0).w(0x1).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
						c.callFar(22, 0x018C, Args().w(0x83).w(0x102).w(0x66).w(0xA1).w(0x104).w(0x44).w(0x0)); // SeqHeroExit
						c.callFar(22, 0x941C, Args().w(0x1).w(0x6).w(0x1A).w(0x0).w(0x0)); // SetHotspotState
						say({0x00D9}); // "Das Abenteuer fängt ja gut an"
						c.s8(g_flags + flag::ROOM3_AGGREGATE_SEQ_SHOWN, 1);
					} else {
						say({0x00F7, 0x0114}); // "Irgendein größeres Aggregat."
					}
				}
			}
			break;
		case 0x17: // Hohlraum / Batterie / Kasten
			if (c.g8(g_flags + flag::ROOM3_CHARGED_BATTERY_IN_CHARGER)) {
				say({0x0136, 0x014E}); // "Eine richtige Batterie."
			} else {
				if (c.g8(g_flags + flag::HAS_CHARGED_BATTERY)) {
					say({0x016F}); // "Da werden Batterien drin geladen."
				} else {
					if (c.g8(g_flags + flag::ROOM3_EMPTY_BATTERY_IN_CHARGER)) {
						say({0x0191}); // "Scheint genau dort hineinzupassen."
					} else {
						if (c.g8(g_flags + flag::ROOM3_AGGREGATE_SEQ_SHOWN)) {
							say({0x01B4}); // "Ein Hohlraum. Aber - wozu ist er gut ?"
						} else {
							if (c.g8(g_flags + flag::ROOM3_EMPTY_BATTERY_ON_BENCH)) {
								c.callFar(22, 0x0003, Args().w(0x0).w(0x0).w(0x3B6).w(0x27CB).w(0x0).w(0x1).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
								c.callFar(22, 0x018C, Args().w(0x83).w(0x102).w(0x66).w(0xA1).w(0x104).w(0x44).w(0x0)); // SeqHeroExit
								c.callFar(22, 0x941C, Args().w(0x1).w(0x6).w(0x1A).w(0x0).w(0x0)); // SetHotspotState
								c.s8(g_flags + flag::ROOM3_AGGREGATE_SEQ_SHOWN, 1);
							} else {
								if (c.g8(g_flags + flag::HAS_EMPTY_BATTERY)) {
									c.callFar(22, 0x0003, Args().w(0x33).w(0x4C).w(0x3BD).w(0x8DB).w(0x0).w(0x1).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
									c.callFar(22, 0x018C, Args().w(0x83).w(0x102).w(0x66).w(0xA1).w(0x104).w(0x44).w(0x0)); // SeqHeroExit
									c.callFar(22, 0x941C, Args().w(0x1).w(0x6).w(0x1A).w(0x0).w(0x0)); // SetHotspotState
									c.s8(g_flags + flag::ROOM3_AGGREGATE_SEQ_SHOWN, 1);
								} else {
									say({0x01B4}); // "Ein Hohlraum. Aber - wozu ist er gut ?"
								}
							}
						}
					}
				}
			}
			break;
		case 0x19: // Schalter
			say({0x01DB, 0x0205}); // "Der unvermeidliche, große, rote Schalter."
			break;
		case 0x1A: // Mondauto
			say({0x023F, 0x0263}); // "Ist wohl so was wie ein Mondauto..."
			break;
		case 0x1B: // Räder
			say({0x02A0}); // "Räder !!! Un-glaub-lich !!"
			break;
		case 0x1C: // Knopf
			say({0x02BB, 0x02E0}); // "Ein kleiner Knopf. Den wird man doch"
			break;
		case 0x1D: // Cockpit
			say({0x02FC}); // "Tja - wenn das Ding nicht fahren will..."
			break;
		case 0x1E: // Maschine
			say({0x0325, 0x0354}); // "12 Zylinder, Doppelvergaser... nicht schlecht."
			break;
		case 0x1F: // Klappe
			say({0x038B, 0x03A7}); // "Eine Klappe. Zum Zuklappen."
			break;
		case 0x20: // Schacht / Batterie / Kasten
			if (c.g8(g_flags + flag::ROOM3_SHAFT_HAS_CHARGED_BATTERY)) {
				say({0x03C5}); // "Da steckt eine Batterie im Schacht. Erfreulich."
			} else {
				if (c.g8(g_flags + flag::ROOM3_SHAFT_HAS_EMPTY_BATTERY)) {
					say({0x03F5, 0x041E}); // "Da steckt ein kleiner Kasten im Schacht."
				} else {
					say({0x0439, 0x045C}); // "Ein kleiner Schacht. Sieht so aus,"
				}
			}
			break;
		case 0x21: // Klotz
			say({0x048A, 0x04A3}); // "Was ist das ? Ein Art..."
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::TAKE:
		switch (act) {
		case 0x15: // Kasten
			c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x0026)).w(0x5).w(0x9B).w(0x2696).w(0x8F).w(0x97).w(0x9).w(0x1).w(item::BOX).w(0x0)); // HeroUseAnim
			c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x6).w(0x0).w(0x0)); // SetHotspotState
			c.s8(g_flags + flag::ROOM3_EMPTY_BATTERY_ON_BENCH, 0);
			c.s8(g_flags + flag::HAS_EMPTY_BATTERY, 1);
			break;
		case 0x17: // Hohlraum / Batterie / Kasten
			if (c.g8(g_flags + flag::ROOM3_CHARGED_BATTERY_IN_CHARGER)) {
				c.s8(g_flags + flag::ROOM3_CHARGED_BATTERY_IN_CHARGER, 0);
				c.s8(g_flags + flag::HAS_CHARGED_BATTERY, 1);
				c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x04E3)).w(0x5).w(0x9B).w(0xE4D0).w(0x5B).w(0x9C).w(0x9).w(0x0).w(item::BATTERY).w(0x0)); // HeroUseAnim "R3BatterieNehmen"
				c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x6).w(0x0).w(0x0)); // SetHotspotState
				c.callFar(22, 0x032E, Args().w(0x5B).w(0x9C).w(0x9).w(0x9B).w(0xE69E).w(0x0)); // PlaceObject
				c.callFar(22, 0x01DA, Args().w(0x7).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0).w(0x4).w(0x0).w(0x0)); // SetObjectStates
				c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x04F4)).w(0x17).w(0x1).w(0x5A).w(0x9B).w(0x66).w(0xAC).w(0x1).w(0x83).w(0x102).w(0x55)); // DefineHotspot "Hohlraum"
				say({0x04FD}); // "Ich schätze mal, die ist voll."
				if (c.g8(g_flags + flag::ROOM3_EMPTY_BATTERY_IN_CHARGER)) {
					c.s8(g_flags + flag::ROOM3_EMPTY_BATTERY_IN_CHARGER, 0);
					c.s8(g_flags + flag::HAS_EMPTY_BATTERY, 1);
					c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x0026)).w(0x5).w(0x9B).w(0xE4D0).w(0x5B).w(0x9C).w(0x9).w(0x0).w(item::BOX).w(0x0)); // HeroUseAnim
					c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x6).w(0x0).w(0x0)); // SetHotspotState
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x04F4)).w(0x17).w(0x1).w(0x5A).w(0x9B).w(0x66).w(0xAC).w(0x1).w(0x83).w(0x102).w(0x55)); // DefineHotspot "Hohlraum"
				}
			} else {
				if (c.g8(g_flags + flag::ROOM3_EMPTY_BATTERY_IN_CHARGER)) {
					c.s8(g_flags + flag::ROOM3_EMPTY_BATTERY_IN_CHARGER, 0);
					c.s8(g_flags + flag::HAS_EMPTY_BATTERY, 1);
					c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x0026)).w(0x5).w(0x9B).w(0xE4D0).w(0x5B).w(0x9C).w(0x9).w(0x0).w(item::BOX).w(0x0)); // HeroUseAnim
					c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x6).w(0x0).w(0x0)); // SetHotspotState
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x04F4)).w(0x17).w(0x1).w(0x5A).w(0x9B).w(0x66).w(0xAC).w(0x1).w(0x83).w(0x102).w(0x55)); // DefineHotspot "Hohlraum"
				}
			}
			break;
		case 0x20: // Schacht / Batterie / Kasten
			if (c.g8(g_flags + flag::ROOM3_SHAFT_HOTSPOT_SHOWS_CHARGED_BATTERY)) {
				c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x0026)).w(0x5).w(0x9E).w(0x9521).w(0x174).w(0xA1).w(0x3).w(0x0).w(item::BATTERY).w(0x0)); // HeroUseAnim
				c.s8(g_flags + flag::ROOM3_SHAFT_HAS_CHARGED_BATTERY, 0);
				c.s8(g_flags + flag::HAS_CHARGED_BATTERY, 1);
				c.s8(g_flags + flag::ROOM3_SHAFT_EMPTY, 1);
				c.s8(g_flags + flag::ROOM3_MOONCAR_POWERED, 0);
				c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x04DB)).w(0x20).w(0x1).w(0x1A4).w(0xDA).w(0x1BE).w(0xDE).w(0x1).w(0x1AF).w(0x127).w(0x77)); // DefineHotspot "Schacht"
				c.callFar(5, 0x20CE, Args().w(0x85F).w(0xD18D)); // LoadMask
				c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x6).w(0x0).w(0x0)); // SetHotspotState
			} else {
				c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x0026)).w(0x5).w(0x9E).w(0x9521).w(0x174).w(0xA1).w(0x3).w(0x0).w(item::BOX).w(0x0)); // HeroUseAnim
				c.s8(g_flags + flag::ROOM3_SHAFT_HAS_EMPTY_BATTERY, 0);
				c.s8(g_flags + flag::HAS_EMPTY_BATTERY, 1);
				c.s8(g_flags + flag::ROOM3_SHAFT_EMPTY, 1);
				c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x04DB)).w(0x20).w(0x1).w(0x1A4).w(0xDA).w(0x1BE).w(0xDE).w(0x1).w(0x1AF).w(0x127).w(0x77)); // DefineHotspot "Schacht"
				c.callFar(5, 0x20CE, Args().w(0x85F).w(0xD18D)); // LoadMask
				c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x6).w(0x0).w(0x0)); // SetHotspotState
			}
			break;
		case 0x21: // Klotz
			if (c.g8(g_flags + flag::ROOM3_BLOCKER_RELEASED)) {
				c.s8(g_flags + flag::ROOM3_MOONCAR_BLOCKED, 0);
				c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x0026)).w(0x4).w(0x9B).w(0x2841).w(0x132).w(0x111).w(0x3).w(0x1).w(item::BLOCK).w(0x0)); // HeroUseAnim
				c.callFar(22, 0x941C, Args().w(0x1).w(0x5).w(0x6).w(0x0).w(0x0)); // SetHotspotState
			} else {
				c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x0026)).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
				say({0x04C5}); // "Hm... klappt nicht..."
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::PRESS:
		switch (act) {
		case 0x19: // Schalter
			if (c.g8(g_flags + flag::ROOM3_EMPTY_BATTERY_IN_CHARGER)) {
				c.callFar(22, 0x72B4, Args().w(0x6).w(0x1).w(0x8).p(codeStr(c, SEG, 0x0026)).w(0x5).w(0x9B).w(0xE785).w(0x0).w(0x0).w(0x5B).w(0x9C).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnimWithObject
				c.s8(g_flags + flag::ROOM3_EMPTY_BATTERY_IN_CHARGER, 0);
				c.s8(g_flags + flag::ROOM3_CHARGED_BATTERY_IN_CHARGER, 1);
				c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x05A4)).w(0x17).w(0x1).w(0x5A).w(0x9B).w(0x66).w(0xAC).w(0x1).w(0x83).w(0x102).w(0x55)); // DefineHotspot "Batterie"
				say({0x05CC}); // "Sieh an - ist wohl eine Art Ladegerät."
				c.callFar(22, 0x941C, Args().w(0x1).w(0x4).w(0x0).w(0x0).w(0x0)); // SetHotspotState
				c.callFar(22, 0x941C, Args().w(0x2).w(0x3).w(0x5).w(0x1).w(0x1E)); // SetHotspotState
			} else {
				c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x0026)).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
				say({0x05F3}); // "Hm. Da passiert nichts..."
			}
			break;
		case 0x1C: // Knopf
			if (c.g8(g_flags + flag::ROOM3_MOONCAR_HOOD_OPEN)) {
				c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x0026)).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
				say({0x05B4}); // "Hm. Da passiert nichts."
			} else {
				if (c.g8(g_flags + flag::ROOM3_SHAFT_HAS_CHARGED_BATTERY)) {
					c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x0026)).w(0x5).w(0x9E).w(0xA95F).w(0x174).w(0xA1).w(0x3).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
					c.callFar(22, 0x941C, Args().w(0x1).w(0x5).w(0x6).w(0x0).w(0x0)); // SetHotspotState
					c.callFar(5, 0x20CE, Args().w(0x860).w(0x2B8B)); // LoadMask
					say({0x0563}); // "Sieh an... das war der Knopf für die Motorhaube."
					if (c.g8(g_flags + flag::ROOM3_SHAFT_HAS_CHARGED_BATTERY)) {
						c.s8(g_flags + flag::ROOM3_MOONCAR_HOOD_OPEN, 1);
						if (c.g8(g_flags + flag::ROOM3_SHAFT_HAS_EMPTY_BATTERY)) {
							c.s8(g_flags + flag::ROOM3_SHAFT_HOTSPOT_SHOWS_EMPTY_BATTERY, 1);
							c.s8(g_flags + flag::ROOM3_SHAFT_HOTSPOT_SHOWS_CHARGED_BATTERY, 1);
							c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0594)).w(0x1E).w(0x1).w(0x184).w(0xD6).w(0x1BA).w(0xE1).w(0x1).w(0x1E7).w(0x10D).w(0x55)); // DefineHotspot "Maschine"
							c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0xC).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x059D)).w(0x1F).w(0x1).w(0x175).w(0xBA).w(0x1B4).w(0xD7).w(0x1).w(0x191).w(0x129).w(0x77)); // DefineHotspot "Klappe"
							if (c.g8(g_flags + flag::ROOM3_SHAFT_HOTSPOT_SHOWS_CHARGED_BATTERY)) {
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x05A4)).w(0x20).w(0x1).w(0x1A4).w(0xD7).w(0x1BE).w(0xDE).w(0x1).w(0x1AF).w(0x127).w(0x77)); // DefineHotspot "Batterie"
							} else {
								if (c.g8(g_flags + flag::ROOM3_SHAFT_HOTSPOT_SHOWS_EMPTY_BATTERY)) {
									c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x05AD)).w(0x20).w(0x1).w(0x1A4).w(0xD7).w(0x1BE).w(0xDE).w(0x1).w(0x1AF).w(0x127).w(0x77)); // DefineHotspot "Kasten"
								} else {
									c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x04DB)).w(0x20).w(0x1).w(0x1A4).w(0xDA).w(0x1BE).w(0xDE).w(c.g8(g_flags + flag::ROOM3_MOONCAR_HOOD_OPEN)).w(0x1AF).w(0x127).w(0x77)); // DefineHotspot "Schacht"
								}
							}
						} else {
							c.s8(g_flags + flag::ROOM3_SHAFT_HOTSPOT_SHOWS_CHARGED_BATTERY, 1);
							c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0594)).w(0x1E).w(0x1).w(0x184).w(0xD6).w(0x1BA).w(0xE1).w(0x1).w(0x1E7).w(0x10D).w(0x55)); // DefineHotspot "Maschine"
							c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0xC).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x059D)).w(0x1F).w(0x1).w(0x175).w(0xBA).w(0x1B4).w(0xD7).w(0x1).w(0x191).w(0x129).w(0x77)); // DefineHotspot "Klappe"
							if (c.g8(g_flags + flag::ROOM3_SHAFT_HOTSPOT_SHOWS_CHARGED_BATTERY)) {
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x05A4)).w(0x20).w(0x1).w(0x1A4).w(0xD7).w(0x1BE).w(0xDE).w(0x1).w(0x1AF).w(0x127).w(0x77)); // DefineHotspot "Batterie"
							} else {
								if (c.g8(g_flags + flag::ROOM3_SHAFT_HOTSPOT_SHOWS_EMPTY_BATTERY)) {
									c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x05AD)).w(0x20).w(0x1).w(0x1A4).w(0xD7).w(0x1BE).w(0xDE).w(0x1).w(0x1AF).w(0x127).w(0x77)); // DefineHotspot "Kasten"
								} else {
									c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x04DB)).w(0x20).w(0x1).w(0x1A4).w(0xDA).w(0x1BE).w(0xDE).w(c.g8(g_flags + flag::ROOM3_MOONCAR_HOOD_OPEN)).w(0x1AF).w(0x127).w(0x77)); // DefineHotspot "Schacht"
								}
							}
						}
					} else {
						if (c.g8(g_flags + flag::ROOM3_SHAFT_HAS_EMPTY_BATTERY)) {
							c.s8(g_flags + flag::ROOM3_MOONCAR_HOOD_OPEN, 1);
							c.s8(g_flags + flag::ROOM3_SHAFT_HOTSPOT_SHOWS_EMPTY_BATTERY, 1);
							c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0594)).w(0x1E).w(0x1).w(0x184).w(0xD6).w(0x1BA).w(0xE1).w(0x1).w(0x1E7).w(0x10D).w(0x55)); // DefineHotspot "Maschine"
							c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0xC).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x059D)).w(0x1F).w(0x1).w(0x175).w(0xBA).w(0x1B4).w(0xD7).w(0x1).w(0x191).w(0x129).w(0x77)); // DefineHotspot "Klappe"
							if (c.g8(g_flags + flag::ROOM3_SHAFT_HOTSPOT_SHOWS_CHARGED_BATTERY)) {
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x05A4)).w(0x20).w(0x1).w(0x1A4).w(0xD7).w(0x1BE).w(0xDE).w(0x1).w(0x1AF).w(0x127).w(0x77)); // DefineHotspot "Batterie"
							} else {
								if (c.g8(g_flags + flag::ROOM3_SHAFT_HOTSPOT_SHOWS_EMPTY_BATTERY)) {
									c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x05AD)).w(0x20).w(0x1).w(0x1A4).w(0xD7).w(0x1BE).w(0xDE).w(0x1).w(0x1AF).w(0x127).w(0x77)); // DefineHotspot "Kasten"
								} else {
									c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x04DB)).w(0x20).w(0x1).w(0x1A4).w(0xDA).w(0x1BE).w(0xDE).w(c.g8(g_flags + flag::ROOM3_MOONCAR_HOOD_OPEN)).w(0x1AF).w(0x127).w(0x77)); // DefineHotspot "Schacht"
								}
							}
						} else {
							c.s8(g_flags + flag::ROOM3_SHAFT_EMPTY, 1);
							c.s8(g_flags + flag::ROOM3_MOONCAR_HOOD_OPEN, 1);
							c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0594)).w(0x1E).w(0x1).w(0x184).w(0xD6).w(0x1BA).w(0xE1).w(0x1).w(0x1E7).w(0x10D).w(0x55)); // DefineHotspot "Maschine"
							c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0xC).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x059D)).w(0x1F).w(0x1).w(0x175).w(0xBA).w(0x1B4).w(0xD7).w(0x1).w(0x191).w(0x129).w(0x77)); // DefineHotspot "Klappe"
							if (c.g8(g_flags + flag::ROOM3_SHAFT_HOTSPOT_SHOWS_CHARGED_BATTERY)) {
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x05A4)).w(0x20).w(0x1).w(0x1A4).w(0xD7).w(0x1BE).w(0xDE).w(0x1).w(0x1AF).w(0x127).w(0x77)); // DefineHotspot "Batterie"
							} else {
								if (c.g8(g_flags + flag::ROOM3_SHAFT_HOTSPOT_SHOWS_EMPTY_BATTERY)) {
									c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x05AD)).w(0x20).w(0x1).w(0x1A4).w(0xD7).w(0x1BE).w(0xDE).w(0x1).w(0x1AF).w(0x127).w(0x77)); // DefineHotspot "Kasten"
								} else {
									c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x04DB)).w(0x20).w(0x1).w(0x1A4).w(0xDA).w(0x1BE).w(0xDE).w(c.g8(g_flags + flag::ROOM3_MOONCAR_HOOD_OPEN)).w(0x1AF).w(0x127).w(0x77)); // DefineHotspot "Schacht"
								}
							}
						}
					}
				} else {
					if (c.g8(g_flags + flag::ROOM3_SHAFT_HAS_EMPTY_BATTERY)) {
						c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x0026)).w(0x5).w(0x9E).w(0xBD9D).w(0x174).w(0xA1).w(0x3).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
						c.callFar(22, 0x941C, Args().w(0x1).w(0x5).w(0x6).w(0x0).w(0x0)); // SetHotspotState
						c.callFar(5, 0x20CE, Args().w(0x85F).w(0xFE94)); // LoadMask
						say({0x0563}); // "Sieh an... das war der Knopf für die Motorhaube."
						if (c.g8(g_flags + flag::ROOM3_SHAFT_HAS_CHARGED_BATTERY)) {
							c.s8(g_flags + flag::ROOM3_MOONCAR_HOOD_OPEN, 1);
							if (c.g8(g_flags + flag::ROOM3_SHAFT_HAS_EMPTY_BATTERY)) {
								c.s8(g_flags + flag::ROOM3_SHAFT_HOTSPOT_SHOWS_EMPTY_BATTERY, 1);
								c.s8(g_flags + flag::ROOM3_SHAFT_HOTSPOT_SHOWS_CHARGED_BATTERY, 1);
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0594)).w(0x1E).w(0x1).w(0x184).w(0xD6).w(0x1BA).w(0xE1).w(0x1).w(0x1E7).w(0x10D).w(0x55)); // DefineHotspot "Maschine"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0xC).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x059D)).w(0x1F).w(0x1).w(0x175).w(0xBA).w(0x1B4).w(0xD7).w(0x1).w(0x191).w(0x129).w(0x77)); // DefineHotspot "Klappe"
								if (c.g8(g_flags + flag::ROOM3_SHAFT_HOTSPOT_SHOWS_CHARGED_BATTERY)) {
									c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x05A4)).w(0x20).w(0x1).w(0x1A4).w(0xD7).w(0x1BE).w(0xDE).w(0x1).w(0x1AF).w(0x127).w(0x77)); // DefineHotspot "Batterie"
								} else {
									if (c.g8(g_flags + flag::ROOM3_SHAFT_HOTSPOT_SHOWS_EMPTY_BATTERY)) {
										c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x05AD)).w(0x20).w(0x1).w(0x1A4).w(0xD7).w(0x1BE).w(0xDE).w(0x1).w(0x1AF).w(0x127).w(0x77)); // DefineHotspot "Kasten"
									} else {
										c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x04DB)).w(0x20).w(0x1).w(0x1A4).w(0xDA).w(0x1BE).w(0xDE).w(c.g8(g_flags + flag::ROOM3_MOONCAR_HOOD_OPEN)).w(0x1AF).w(0x127).w(0x77)); // DefineHotspot "Schacht"
									}
								}
							} else {
								c.s8(g_flags + flag::ROOM3_SHAFT_HOTSPOT_SHOWS_CHARGED_BATTERY, 1);
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0594)).w(0x1E).w(0x1).w(0x184).w(0xD6).w(0x1BA).w(0xE1).w(0x1).w(0x1E7).w(0x10D).w(0x55)); // DefineHotspot "Maschine"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0xC).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x059D)).w(0x1F).w(0x1).w(0x175).w(0xBA).w(0x1B4).w(0xD7).w(0x1).w(0x191).w(0x129).w(0x77)); // DefineHotspot "Klappe"
								if (c.g8(g_flags + flag::ROOM3_SHAFT_HOTSPOT_SHOWS_CHARGED_BATTERY)) {
									c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x05A4)).w(0x20).w(0x1).w(0x1A4).w(0xD7).w(0x1BE).w(0xDE).w(0x1).w(0x1AF).w(0x127).w(0x77)); // DefineHotspot "Batterie"
								} else {
									if (c.g8(g_flags + flag::ROOM3_SHAFT_HOTSPOT_SHOWS_EMPTY_BATTERY)) {
										c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x05AD)).w(0x20).w(0x1).w(0x1A4).w(0xD7).w(0x1BE).w(0xDE).w(0x1).w(0x1AF).w(0x127).w(0x77)); // DefineHotspot "Kasten"
									} else {
										c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x04DB)).w(0x20).w(0x1).w(0x1A4).w(0xDA).w(0x1BE).w(0xDE).w(c.g8(g_flags + flag::ROOM3_MOONCAR_HOOD_OPEN)).w(0x1AF).w(0x127).w(0x77)); // DefineHotspot "Schacht"
									}
								}
							}
						} else {
							if (c.g8(g_flags + flag::ROOM3_SHAFT_HAS_EMPTY_BATTERY)) {
								c.s8(g_flags + flag::ROOM3_MOONCAR_HOOD_OPEN, 1);
								c.s8(g_flags + flag::ROOM3_SHAFT_HOTSPOT_SHOWS_EMPTY_BATTERY, 1);
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0594)).w(0x1E).w(0x1).w(0x184).w(0xD6).w(0x1BA).w(0xE1).w(0x1).w(0x1E7).w(0x10D).w(0x55)); // DefineHotspot "Maschine"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0xC).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x059D)).w(0x1F).w(0x1).w(0x175).w(0xBA).w(0x1B4).w(0xD7).w(0x1).w(0x191).w(0x129).w(0x77)); // DefineHotspot "Klappe"
								if (c.g8(g_flags + flag::ROOM3_SHAFT_HOTSPOT_SHOWS_CHARGED_BATTERY)) {
									c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x05A4)).w(0x20).w(0x1).w(0x1A4).w(0xD7).w(0x1BE).w(0xDE).w(0x1).w(0x1AF).w(0x127).w(0x77)); // DefineHotspot "Batterie"
								} else {
									if (c.g8(g_flags + flag::ROOM3_SHAFT_HOTSPOT_SHOWS_EMPTY_BATTERY)) {
										c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x05AD)).w(0x20).w(0x1).w(0x1A4).w(0xD7).w(0x1BE).w(0xDE).w(0x1).w(0x1AF).w(0x127).w(0x77)); // DefineHotspot "Kasten"
									} else {
										c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x04DB)).w(0x20).w(0x1).w(0x1A4).w(0xDA).w(0x1BE).w(0xDE).w(c.g8(g_flags + flag::ROOM3_MOONCAR_HOOD_OPEN)).w(0x1AF).w(0x127).w(0x77)); // DefineHotspot "Schacht"
									}
								}
							} else {
								c.s8(g_flags + flag::ROOM3_SHAFT_EMPTY, 1);
								c.s8(g_flags + flag::ROOM3_MOONCAR_HOOD_OPEN, 1);
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0594)).w(0x1E).w(0x1).w(0x184).w(0xD6).w(0x1BA).w(0xE1).w(0x1).w(0x1E7).w(0x10D).w(0x55)); // DefineHotspot "Maschine"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0xC).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x059D)).w(0x1F).w(0x1).w(0x175).w(0xBA).w(0x1B4).w(0xD7).w(0x1).w(0x191).w(0x129).w(0x77)); // DefineHotspot "Klappe"
								if (c.g8(g_flags + flag::ROOM3_SHAFT_HOTSPOT_SHOWS_CHARGED_BATTERY)) {
									c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x05A4)).w(0x20).w(0x1).w(0x1A4).w(0xD7).w(0x1BE).w(0xDE).w(0x1).w(0x1AF).w(0x127).w(0x77)); // DefineHotspot "Batterie"
								} else {
									if (c.g8(g_flags + flag::ROOM3_SHAFT_HOTSPOT_SHOWS_EMPTY_BATTERY)) {
										c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x05AD)).w(0x20).w(0x1).w(0x1A4).w(0xD7).w(0x1BE).w(0xDE).w(0x1).w(0x1AF).w(0x127).w(0x77)); // DefineHotspot "Kasten"
									} else {
										c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x04DB)).w(0x20).w(0x1).w(0x1A4).w(0xDA).w(0x1BE).w(0xDE).w(c.g8(g_flags + flag::ROOM3_MOONCAR_HOOD_OPEN)).w(0x1AF).w(0x127).w(0x77)); // DefineHotspot "Schacht"
									}
								}
							}
						}
					} else {
						c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x0026)).w(0x5).w(0x9E).w(0x9521).w(0x174).w(0xA1).w(0x3).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
						c.callFar(22, 0x941C, Args().w(0x1).w(0x5).w(0x6).w(0x0).w(0x0)); // SetHotspotState
						c.callFar(5, 0x20CE, Args().w(0x85F).w(0xD18D)); // LoadMask
						say({0x0563}); // "Sieh an... das war der Knopf für die Motorhaube."
						if (c.g8(g_flags + flag::ROOM3_SHAFT_HAS_CHARGED_BATTERY)) {
							c.s8(g_flags + flag::ROOM3_MOONCAR_HOOD_OPEN, 1);
							if (c.g8(g_flags + flag::ROOM3_SHAFT_HAS_EMPTY_BATTERY)) {
								c.s8(g_flags + flag::ROOM3_SHAFT_HOTSPOT_SHOWS_EMPTY_BATTERY, 1);
								c.s8(g_flags + flag::ROOM3_SHAFT_HOTSPOT_SHOWS_CHARGED_BATTERY, 1);
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0594)).w(0x1E).w(0x1).w(0x184).w(0xD6).w(0x1BA).w(0xE1).w(0x1).w(0x1E7).w(0x10D).w(0x55)); // DefineHotspot "Maschine"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0xC).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x059D)).w(0x1F).w(0x1).w(0x175).w(0xBA).w(0x1B4).w(0xD7).w(0x1).w(0x191).w(0x129).w(0x77)); // DefineHotspot "Klappe"
								if (c.g8(g_flags + flag::ROOM3_SHAFT_HOTSPOT_SHOWS_CHARGED_BATTERY)) {
									c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x05A4)).w(0x20).w(0x1).w(0x1A4).w(0xD7).w(0x1BE).w(0xDE).w(0x1).w(0x1AF).w(0x127).w(0x77)); // DefineHotspot "Batterie"
								} else {
									if (c.g8(g_flags + flag::ROOM3_SHAFT_HOTSPOT_SHOWS_EMPTY_BATTERY)) {
										c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x05AD)).w(0x20).w(0x1).w(0x1A4).w(0xD7).w(0x1BE).w(0xDE).w(0x1).w(0x1AF).w(0x127).w(0x77)); // DefineHotspot "Kasten"
									} else {
										c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x04DB)).w(0x20).w(0x1).w(0x1A4).w(0xDA).w(0x1BE).w(0xDE).w(c.g8(g_flags + flag::ROOM3_MOONCAR_HOOD_OPEN)).w(0x1AF).w(0x127).w(0x77)); // DefineHotspot "Schacht"
									}
								}
							} else {
								c.s8(g_flags + flag::ROOM3_SHAFT_HOTSPOT_SHOWS_CHARGED_BATTERY, 1);
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0594)).w(0x1E).w(0x1).w(0x184).w(0xD6).w(0x1BA).w(0xE1).w(0x1).w(0x1E7).w(0x10D).w(0x55)); // DefineHotspot "Maschine"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0xC).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x059D)).w(0x1F).w(0x1).w(0x175).w(0xBA).w(0x1B4).w(0xD7).w(0x1).w(0x191).w(0x129).w(0x77)); // DefineHotspot "Klappe"
								if (c.g8(g_flags + flag::ROOM3_SHAFT_HOTSPOT_SHOWS_CHARGED_BATTERY)) {
									c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x05A4)).w(0x20).w(0x1).w(0x1A4).w(0xD7).w(0x1BE).w(0xDE).w(0x1).w(0x1AF).w(0x127).w(0x77)); // DefineHotspot "Batterie"
								} else {
									if (c.g8(g_flags + flag::ROOM3_SHAFT_HOTSPOT_SHOWS_EMPTY_BATTERY)) {
										c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x05AD)).w(0x20).w(0x1).w(0x1A4).w(0xD7).w(0x1BE).w(0xDE).w(0x1).w(0x1AF).w(0x127).w(0x77)); // DefineHotspot "Kasten"
									} else {
										c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x04DB)).w(0x20).w(0x1).w(0x1A4).w(0xDA).w(0x1BE).w(0xDE).w(c.g8(g_flags + flag::ROOM3_MOONCAR_HOOD_OPEN)).w(0x1AF).w(0x127).w(0x77)); // DefineHotspot "Schacht"
									}
								}
							}
						} else {
							if (c.g8(g_flags + flag::ROOM3_SHAFT_HAS_EMPTY_BATTERY)) {
								c.s8(g_flags + flag::ROOM3_MOONCAR_HOOD_OPEN, 1);
								c.s8(g_flags + flag::ROOM3_SHAFT_HOTSPOT_SHOWS_EMPTY_BATTERY, 1);
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0594)).w(0x1E).w(0x1).w(0x184).w(0xD6).w(0x1BA).w(0xE1).w(0x1).w(0x1E7).w(0x10D).w(0x55)); // DefineHotspot "Maschine"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0xC).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x059D)).w(0x1F).w(0x1).w(0x175).w(0xBA).w(0x1B4).w(0xD7).w(0x1).w(0x191).w(0x129).w(0x77)); // DefineHotspot "Klappe"
								if (c.g8(g_flags + flag::ROOM3_SHAFT_HOTSPOT_SHOWS_CHARGED_BATTERY)) {
									c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x05A4)).w(0x20).w(0x1).w(0x1A4).w(0xD7).w(0x1BE).w(0xDE).w(0x1).w(0x1AF).w(0x127).w(0x77)); // DefineHotspot "Batterie"
								} else {
									if (c.g8(g_flags + flag::ROOM3_SHAFT_HOTSPOT_SHOWS_EMPTY_BATTERY)) {
										c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x05AD)).w(0x20).w(0x1).w(0x1A4).w(0xD7).w(0x1BE).w(0xDE).w(0x1).w(0x1AF).w(0x127).w(0x77)); // DefineHotspot "Kasten"
									} else {
										c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x04DB)).w(0x20).w(0x1).w(0x1A4).w(0xDA).w(0x1BE).w(0xDE).w(c.g8(g_flags + flag::ROOM3_MOONCAR_HOOD_OPEN)).w(0x1AF).w(0x127).w(0x77)); // DefineHotspot "Schacht"
									}
								}
							} else {
								c.s8(g_flags + flag::ROOM3_SHAFT_EMPTY, 1);
								c.s8(g_flags + flag::ROOM3_MOONCAR_HOOD_OPEN, 1);
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0594)).w(0x1E).w(0x1).w(0x184).w(0xD6).w(0x1BA).w(0xE1).w(0x1).w(0x1E7).w(0x10D).w(0x55)); // DefineHotspot "Maschine"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0xC).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x059D)).w(0x1F).w(0x1).w(0x175).w(0xBA).w(0x1B4).w(0xD7).w(0x1).w(0x191).w(0x129).w(0x77)); // DefineHotspot "Klappe"
								if (c.g8(g_flags + flag::ROOM3_SHAFT_HOTSPOT_SHOWS_CHARGED_BATTERY)) {
									c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x05A4)).w(0x20).w(0x1).w(0x1A4).w(0xD7).w(0x1BE).w(0xDE).w(0x1).w(0x1AF).w(0x127).w(0x77)); // DefineHotspot "Batterie"
								} else {
									if (c.g8(g_flags + flag::ROOM3_SHAFT_HOTSPOT_SHOWS_EMPTY_BATTERY)) {
										c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x05AD)).w(0x20).w(0x1).w(0x1A4).w(0xD7).w(0x1BE).w(0xDE).w(0x1).w(0x1AF).w(0x127).w(0x77)); // DefineHotspot "Kasten"
									} else {
										c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x04DB)).w(0x20).w(0x1).w(0x1A4).w(0xDA).w(0x1BE).w(0xDE).w(c.g8(g_flags + flag::ROOM3_MOONCAR_HOOD_OPEN)).w(0x1AF).w(0x127).w(0x77)); // DefineHotspot "Schacht"
									}
								}
							}
						}
					}
				}
			}
			break;
		case 0x21: // Klotz
			if (c.g8(g_flags + flag::ROOM3_BLOCKER_RELEASED)) {
				c.s8(g_flags + flag::ROOM3_MOONCAR_BLOCKED, 0);
				c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x0026)).w(0x4).w(0x9B).w(0x2841).w(0x132).w(0x111).w(0x3).w(0x1).w(item::BLOCK).w(0x0)); // HeroUseAnim
				say({0x054C}); // "Na bitte - geht doch !"
				c.callFar(22, 0x941C, Args().w(0x1).w(0x5).w(0x6).w(0x0).w(0x0)); // SetHotspotState
			} else {
				c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x0026)).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
				say({0x051C}); // "Uff! Das verdammte Ding rührt sich kein Stück !"
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::SHOVE:
		switch (act) {
		case 0x1A: // Mondauto
			if (c.g8(g_flags + flag::ROOM3_MOONCAR_BLOCKED)) {
				say({0x060D}); // "Hm. Irgendwas hab` ich noch nicht..."
			} else {
				if (c.g8(g_flags + flag::ROOM3_MOONCAR_HOOD_OPEN)) {
					say({0x060D}); // "Hm. Irgendwas hab` ich noch nicht..."
				} else {
					if (c.g8(g_flags + flag::ROOM3_MOONCAR_POWERED)) {
						c.callFar(22, 0x0003, Args().w(0x0).w(0x0).w(0x394).w(0x14B4).w(0x0).w(0x5).w(0x1).w(0x258).w(0xC5).w(0x9).w(0x9B).w(0xA66A).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
						c.callFar(22, 0x018C, Args().w(0x0).w(0x0).w(0x0).w(0xAF).w(0x124).w(0x11).w(0x0)); // SeqHeroExit
						say({0x0632}); // "Wer sein Mondauto liebt, der schiebt."
						c.s8(g_flags + flag::MOONCAR_IN_CARGO_HOLD, 0);
						c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0xD).w(0x1).w(0xB).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0658)).w(0x1A).w(0x1).w(0xCC).w(0xC5).w(0x1BB).w(0x118).w(0x0).w(0xAF).w(0x123).w(0x11)); // DefineHotspot "Mondauto"
						c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0661)).w(0x1B).w(0x1).w(0xD2).w(0xEA).w(0x146).w(0x122).w(0x0).w(0xBF).w(0x12C).w(0x11)); // DefineHotspot "Räder"
						c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x7).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0667)).w(0x1C).w(0x1).w(0x174).w(0xDB).w(0x177).w(0xE1).w(0x0).w(0x168).w(0x12A).w(0x77)); // DefineHotspot "Knopf"
						c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x066D)).w(0x1D).w(0x1).w(0x154).w(0xCF).w(0x172).w(0xE0).w(0x0).w(0x168).w(0x12A).w(0x77)); // DefineHotspot "Cockpit"
						c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0594)).w(0x1E).w(0x1).w(0x184).w(0xD6).w(0x1BA).w(0xE1).w(0x0).w(0x1E7).w(0x10D).w(0x55)); // DefineHotspot "Maschine"
						c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0xC).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x059D)).w(0x1F).w(0x1).w(0x175).w(0xBA).w(0x1B4).w(0xD7).w(0x0).w(0x191).w(0x129).w(0x77)); // DefineHotspot "Klappe"
						c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x05A4)).w(0x20).w(0x1).w(0x1A4).w(0xD7).w(0x1BE).w(0xDE).w(0x0).w(0x1AF).w(0x127).w(0x77)); // DefineHotspot "Batterie"
					} else {
						say({0x060D}); // "Hm. Irgendwas hab` ich noch nicht..."
					}
				}
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::CLOSE:
		switch (act) {
		case 0x1F: // Klappe
			c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x0026)).w(0x5).w(0x9E).w(0x80E3).w(0x174).w(0xA1).w(0x3).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
			c.callFar(22, 0x941C, Args().w(0x1).w(0x5).w(0x6).w(0x0).w(0x0)); // SetHotspotState
			if (c.g8(g_flags + flag::ROOM3_MOONCAR_HOOD_OPEN)) {
				c.s8(g_flags + flag::ROOM3_MOONCAR_HOOD_OPEN, 0);
				c.s8(g_flags + flag::ROOM3_SHAFT_HOTSPOT_SHOWS_CHARGED_BATTERY, 0);
				c.s8(g_flags + flag::ROOM3_SHAFT_HOTSPOT_SHOWS_EMPTY_BATTERY, 0);
				c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0594)).w(0x1E).w(0x1).w(0x184).w(0xD6).w(0x1BA).w(0xE1).w(0x0).w(0x1E7).w(0x10D).w(0x55)); // DefineHotspot "Maschine"
				c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0xC).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x059D)).w(0x1F).w(0x1).w(0x175).w(0xBA).w(0x1B4).w(0xD7).w(0x0).w(0x191).w(0x129).w(0x77)); // DefineHotspot "Klappe"
				c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x04DB)).w(0x20).w(0x1).w(0x1A4).w(0xDA).w(0x1BE).w(0xDE).w(0x0).w(0x1AF).w(0x127).w(0x77)); // DefineHotspot "Schacht"
				c.callFar(5, 0x20CE, Args().w(0x85F).w(0x7C32)); // LoadMask
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::START:
		switch (act) {
		case 0x1A: // Mondauto
			say({0x0675, 0x068F}); // "Hat sich was mit starten."
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::PULL:
		switch (act) {
		case 0x13: // Hebel
			if (c.g8(g_flags + flag::ROOM3_LEVER_NOT_PULLED)) {
				c.s8(g_flags + flag::ROOM3_LEVER_NOT_PULLED, 0);
				c.s8(g_flags + flag::ROOM3_LEVER_PULLED, 1);
				c.s8(g_flags + flag::ROOM3_BLOCKER_RELEASED, 1);
				c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x0026)).w(0x3).w(0x9B).w(0xE22E).w(0x151).w(0x80).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
				c.callFar(22, 0x941C, Args().w(0x1).w(0x5).w(0x6).w(0x0).w(0x0)); // SetHotspotState
			} else {
				c.s8(g_flags + flag::ROOM3_LEVER_NOT_PULLED, 1);
				c.s8(g_flags + flag::ROOM3_LEVER_PULLED, 0);
				c.s8(g_flags + flag::ROOM3_BLOCKER_RELEASED, 0);
				c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x0026)).w(0x5).w(0x9B).w(0xDF8C).w(0x151).w(0x80).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
				c.callFar(22, 0x941C, Args().w(0x1).w(0x5).w(0x6).w(0x0).w(0x0)); // SetHotspotState
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::WALK:
		switch (act) {
		case 0x18: // Planetenoberfläche
			c.s8(g_leaveRoom, 1);
			c.s8(g_room, room::R02_LANDING_SITE);
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::onItem(verb::USE_WITH):
		switch (act) {
		case 0x20B: // Kasten + Hohlraum / Batterie / Kasten
			c.s8(g_flags + flag::ROOM3_EMPTY_BATTERY_IN_CHARGER, 1);
			c.s8(g_flags + flag::HAS_EMPTY_BATTERY, 0);
			c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x0026)).w(0x5).w(0x9B).w(0xE5B7).w(0x5B).w(0x9C).w(0x9).w(0x0).w(0xFFFF).w(item::BOX)); // HeroUseAnim
			c.callFar(22, 0x941C, Args().w(0x1).w(0x2).w(0x6).w(0x0).w(0x0)); // SetHotspotState
			say({0x06D5}); // "Na bitte, das passt ja..."
			c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x05AD)).w(0x17).w(0x1).w(0x5A).w(0x9B).w(0x66).w(0xAC).w(0x1).w(0x83).w(0x102).w(0x55)); // DefineHotspot "Kasten"
			break;
		case 0x214: // Kasten + Schacht / Batterie / Kasten
			c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x0026)).w(0x5).w(0x9E).w(0xBD9D).w(0x174).w(0xA1).w(0x3).w(0x0).w(0xFFFF).w(item::BOX)); // HeroUseAnim
			c.s8(g_flags + flag::HAS_EMPTY_BATTERY, 0);
			c.s8(g_flags + flag::ROOM3_SHAFT_HOTSPOT_SHOWS_EMPTY_BATTERY, 1);
			c.s8(g_flags + flag::ROOM3_SHAFT_EMPTY, 0);
			c.s8(g_flags + flag::ROOM3_SHAFT_HAS_EMPTY_BATTERY, 1);
			say({0x06EF}); // "Da fehlt wohl noch was..."
			c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x05AD)).w(0x20).w(0x1).w(0x1A4).w(0xD7).w(0x1BE).w(0xDE).w(0x1).w(0x1AF).w(0x127).w(0x77)); // DefineHotspot "Kasten"
			c.callFar(5, 0x20CE, Args().w(0x85F).w(0xFE94)); // LoadMask
			c.callFar(22, 0x941C, Args().w(0x1).w(0x5).w(0x6).w(0x0).w(0x0)); // SetHotspotState
			break;
		case 0x26F: // Batterie + Hohlraum / Batterie / Kasten
			say({0x06B0}); // "Das ist jetzt wohl nicht mehr nötig."
			break;
		case 0x278: // Batterie + Schacht / Batterie / Kasten
			c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x0026)).w(0x5).w(0x9E).w(0xA95F).w(0x174).w(0xA1).w(0x3).w(0x0).w(0xFFFF).w(item::BATTERY)); // HeroUseAnim
			c.s8(g_flags + flag::HAS_CHARGED_BATTERY, 0);
			c.s8(g_flags + flag::ROOM3_SHAFT_HOTSPOT_SHOWS_CHARGED_BATTERY, 1);
			c.s8(g_flags + flag::ROOM3_SHAFT_EMPTY, 0);
			c.s8(g_flags + flag::ROOM3_SHAFT_HAS_CHARGED_BATTERY, 1);
			c.s8(g_flags + flag::ROOM3_MOONCAR_POWERED, 1);
			say({0x0709}); // "Na, das sieht doch schon ganz gut aus."
			c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x05A4)).w(0x20).w(0x1).w(0x1A4).w(0xD7).w(0x1BE).w(0xDE).w(0x1).w(0x1AF).w(0x127).w(0x77)); // DefineHotspot "Batterie"
			c.callFar(5, 0x20CE, Args().w(0x860).w(0x2B8B)); // LoadMask
			c.callFar(22, 0x941C, Args().w(0x1).w(0x5).w(0x6).w(0x0).w(0x0)); // SetHotspotState
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::onItem(verb::INSERT_INTO):
		switch (act) {
		case 0x26F: // Batterie + Hohlraum / Batterie / Kasten
			say({0x06B0}); // "Das ist jetzt wohl nicht mehr nötig."
			break;
		default:
			defaultResponse(c);
		}
		break;
	default:
		defaultResponse(c);
	}
}
// procedure Room6Action   (12:1EF4), derived by tools/derive_room.py
void Room6Action(Ctx &c) {
	constexpr int SEG = 12;
	auto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x1D79, l); };
	uint16_t verb = c.g16(g_verb), act = c.g16(g_action);
	switch (verb) {
	case verb::EXAMINE:
		switch (act) {
		case 0x12: // Innentür
			say({0x1D32, 0x1D5F}); // "Das ist die Innentür - wenn man das hier als"
			break;
		case 0x13: // Außentür
			say({0x1D7A, 0x1D9B}); // "Wenn das hier eine Schleuse ist,"
			break;
		case 0x14: // Rad
			say({0x1DB6, 0x1DCA, 0x1DE4}); // "Ein Riesen-Handrad."
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::TURN:
		switch (act) {
		case 0x14: // Rad
			if (c.g8(g_flags + flag::ROOM6_OUTER_AIRLOCK_DOOR_OPEN)) {
				c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x1D79)).w(0x3).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
				say({0x1DF8}); // "Das Ding rührt sich kein Stück."
			} else {
				if (c.g8(g_flags + flag::ROOM6_INNER_AIRLOCK_DOOR_OPEN)) {
					c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x1D79)).w(0x3).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
					say({0x1DF8}); // "Das Ding rührt sich kein Stück."
				} else {
					if (c.g8(g_flags + flag::ROOM6_WHEEL_TURNED)) {
						c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x1D79)).w(0x3).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
						say({0x1DF8}); // "Das Ding rührt sich kein Stück."
					} else {
						if (!c.g8(g_flags + flag::ROOM6_AIRLOCK_PRESSURIZED)) {
							c.s8(g_flags + flag::ROOM6_AIRLOCK_PRESSURIZED, 1);
							c.s8(g_flags + flag::ROOM6_WHEEL_TURNED, 1);
							c.s8(g_flags + flag::ROOM6_WHEEL_TURNED_2, 1);
							c.callFar(22, 0x72B4, Args().w(0x6).w(0x1).w(0x5).p(codeStr(c, SEG, 0x1D79)).w(0x3).w(0xA0).w(0x666C).w(0x0).w(0x0).w(0x10C).w(0x6B).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnimWithObject
							c.callFar(22, 0x941C, Args().w(0x1).w(0x2).w(0x6).w(0x1).w(0x14)); // SetHotspotState
							c.callFar(22, 0x941C, Args().w(0x2).w(0x4).w(0x15).w(0x0).w(0x0)); // SetHotspotState
							say({0x1E18}); // "Na bitte - jetzt strömt Luft herein."
						}
					}
				}
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::CLOSE:
		switch (act) {
		case 0x12: // Innentür
			if (c.g8(g_flags + flag::ROOM6_INNER_AIRLOCK_DOOR_OPEN)) {
				c.s8(g_flags + flag::ROOM6_INNER_AIRLOCK_DOOR_OPEN, 0);
				c.callFar(22, 0x72B4, Args().w(0x6).w(0x2).w(0x5).p(codeStr(c, SEG, 0x1D79)).w(0x5).w(0xA0).w(0x1224).w(0x0).w(0x0).w(0x48).w(0x96).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnimWithObject
				c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x12).w(0x3).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x1E3D)).w(0x12).w(0x1).w(0x4C).w(0x9B).w(0x7B).w(0xF4).w(0x1).w(0x74).w(0xFB).w(0x66)); // DefineHotspot "Innentür"
				c.callFar(22, 0x941C, Args().w(0x1).w(0x3).w(0x6).w(0x0).w(0x0)); // SetHotspotState
			}
			break;
		case 0x13: // Außentür
			if (c.g8(g_flags + flag::ROOM6_OUTER_AIRLOCK_DOOR_OPEN)) {
				if (c.g8(g_flags + flag::HAS_CAVE_MAP)) {
					if (c.g8(g_flags + flag::HAS_BOOK)) {
						c.s8(g_flags + flag::ROOM6_OUTER_AIRLOCK_DOOR_OPEN, 0);
						c.callFar(22, 0x72B4, Args().w(0x6).w(0x2).w(0x5).p(codeStr(c, SEG, 0x1D79)).w(0x5).w(0x9F).w(0xC294).w(0x0).w(0x0).w(0x1DE).w(0x55).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnimWithObject
						c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x12).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x1E46)).w(0x13).w(0x1).w(0x1E0).w(0x5C).w(0x20D).w(0xAE).w(0x1).w(0x1CC).w(0xB9).w(0xFF88)); // DefineHotspot "Außentür"
						c.callFar(22, 0x941C, Args().w(0x1).w(0x3).w(0x6).w(0x0).w(0x0)); // SetHotspotState
					} else {
						say({0x1E4F, 0x1E74}); // "Ich glaube, ich habe etwas wichtiges"
					}
				} else {
					say({0x1E4F, 0x1E74}); // "Ich glaube, ich habe etwas wichtiges"
				}
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::OPEN:
		switch (act) {
		case 0x12: // Innentür
			if (!c.g8(g_flags + flag::ROOM6_INNER_AIRLOCK_DOOR_OPEN)) {
				if (c.g8(g_flags + flag::ROOM6_AIRLOCK_PRESSURIZED)) {
					c.s8(g_flags + flag::ROOM6_INNER_AIRLOCK_DOOR_OPEN, 1);
					c.callFar(22, 0x72B4, Args().w(0x6).w(0x1).w(0x7).p(codeStr(c, SEG, 0x1D79)).w(0x5).w(0xA0).w(0x1224).w(0x0).w(0x0).w(0x48).w(0x96).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnimWithObject
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0xC).w(0x2).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x1E3D)).w(0x12).w(0x1).w(0x4C).w(0x9B).w(0x7B).w(0xF4).w(0x1).w(0x74).w(0xFB).w(0x66)); // DefineHotspot "Innentür"
					c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x6).w(0x0).w(0x0)); // SetHotspotState
				} else {
					say({0x1E8D, 0x1EBA}); // "Die geht jetzt nicht auf. Der Druck hält sie"
				}
			}
			break;
		case 0x13: // Außentür
			if (!c.g8(g_flags + flag::ROOM6_OUTER_AIRLOCK_DOOR_OPEN)) {
				if (c.g8(g_flags + flag::ROOM6_AIRLOCK_PRESSURIZED)) {
					say({0x1EC7, 0x1EBA}); // "Das wird nicht gehen. Der Luftdruck hält sie"
				} else {
					c.s8(g_flags + flag::ROOM6_OUTER_AIRLOCK_DOOR_OPEN, 1);
					c.callFar(22, 0x72B4, Args().w(0x6).w(0x1).w(0x7).p(codeStr(c, SEG, 0x1D79)).w(0x5).w(0x9F).w(0xC294).w(0x0).w(0x0).w(0x1DE).w(0x55).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnimWithObject
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0xC).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x1E46)).w(0x13).w(0x1).w(0x1E0).w(0x5C).w(0x20D).w(0xAE).w(0x1).w(0x1CC).w(0xB9).w(0xFF88)); // DefineHotspot "Außentür"
					c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x6).w(0x0).w(0x0)); // SetHotspotState
				}
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::WALK:
		switch (act) {
		case 0x12: // Innentür
			if (c.g8(g_flags + flag::ROOM6_INNER_AIRLOCK_DOOR_OPEN)) {
				if (c.g8(g_flags + flag::WEARING_BREATHING_MASK)) {
					c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x1D2A)).w(0xF).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0xFFFF).w(item::BREATHING_MASK_WORN)); // HeroUseAnim "MaskeAb"
					c.s8(g_heroFrame, 34);
					c.s8(g_hero + 1, 1);
					c.s8(g_heroFacing, 34);
					c.callFar(22, 0x5638, Args().w(c.g16(g_heroY))); // HeroScaleByY
					c.callFar(24, 0x384E, Args()); // RenderFrame
				} else {
					c.s8(g_leaveRoom, 1);
					c.s8(g_room, room::R07_GUARD_HUT_PLATFORM);
				}
			}
			break;
		case 0x13: // Außentür
			if (c.g8(g_flags + flag::ROOM6_OUTER_AIRLOCK_DOOR_OPEN)) {
				c.s8(g_leaveRoom, 1);
				c.s8(g_room, room::R05_CAVE_OVERVIEW);
				c.s8(g_overviewPos, 33);
				c.s8(g_overviewFrom, 34);
			}
			break;
		}
		break;
	default:
		defaultResponse(c);
	}
}
// procedure Room7Action   (12:1938), derived by tools/derive_room.py
void Room7Action(Ctx &c) {
	constexpr int SEG = 12;
	auto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x17DC, l); };
	uint16_t verb = c.g16(g_verb), act = c.g16(g_action);
	switch (verb) {
	case verb::EXAMINE:
		switch (act) {
		case 0x12: // Gang
			say({0x178E, 0x17B1}); // "Da geht`s tief in den Fels hinein."
			break;
		case 0x13: // Häuschen
			say({0x17DD}); // "Sieht aus wie eine Wachhütte oder so."
			break;
		case 0x14: // Drachen / Plattform
			say({0x1803}); // "Eine riesige Plattform - wozu die wohl gut ist ?"
			break;
		case 0x15: // Tür
			say({0x1834}); // "Eine stabile Holztür."
			break;
		case 0x16: // Tal
			say({0x184A}); // "Huiii... Da geht`s aber ein paar Meter `runter..."
			break;
		case 0x17: // Blümchen
			say({0x187C}); // "Ein zartes Blümchen. Wie lieb."
			break;
		case 0x18: // Skulptur
			say({0x189B}); // "Eine Art Drachenskulptur...?"
			break;
		case 0x19: // Wachmann
			say({0x18B8}); // "Der Typ sieht ziemlich ungemütlich aus."
			break;
		case 0x1A: // Stützpfeiler
			say({0x18E0}); // "Die riesigen Stützpfeiler ragen bis in den Himmel."
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::TALK_TO:
		switch (act) {
		case 0x19: // Wachmann
			if (c.g8(g_flags + flag::TALKED_TO_ROOM7_GUARD)) {
				c.callFar(19, 0x76DF, Args().w(dlg::PLATFORM_GUARD).w(0x7).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
			} else {
				c.callFar(19, 0x76DF, Args().w(dlg::PLATFORM_GUARD).w(0x7).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
				c.s8(g_flags + flag::TALKED_TO_ROOM7_GUARD, 1);
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::TAKE:
		switch (act) {
		case 0x17: // Blümchen
			if (c.g8(g_flags + flag::ROOM7_FLOWER_HESITATED)) {
				c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x17DC)).w(0x4).w(0x9B).w(0x2AA0).w(0x169).w(0x109).w(0x9).w(0x1).w(item::FLOWER).w(0x0)); // HeroUseAnim
				c.s8(g_flags + flag::ROOM7_FLOWER_PICKED, 1);
				c.s8(g_flags + flag::HAS_FLOWER_TO_SELL, 1);
				c.callFar(22, 0x941C, Args().w(0x1).w(0x3).w(0x6).w(0x0).w(0x0)); // SetHotspotState
			} else {
				say({0x1913}); // "Oje. Soll ich das wirklich tun ?"
				c.s8(g_flags + flag::ROOM7_FLOWER_HESITATED, 1);
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::CLOSE:
		switch (act) {
		case 0x15: // Tür
			if (c.g8(g_flags + flag::ROOM7_DOOR_OPEN)) {
				c.callFar(22, 0x72B4, Args().w(0x6).w(0x2).w(0x4).p(codeStr(c, SEG, 0x17DC)).w(0x5).w(0x9F).w(0x4174).w(0x0).w(0x0).w(0x1FD).w(0xD9).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnimWithObject
				c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x12).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x1934)).w(0x15).w(0x1).w(0x1FF).w(0xE4).w(0x241).w(0x14C).w(0x1).w(0x21D).w(0x156).w(0x77)); // DefineHotspot "Tür"
				c.s8(g_flags + flag::ROOM7_DOOR_OPEN, 0);
				c.callFar(22, 0x941C, Args().w(0x1).w(0x2).w(0x6).w(0x0).w(0x0)); // SetHotspotState
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::OPEN:
		switch (act) {
		case 0x15: // Tür
			if (!c.g8(g_flags + flag::ROOM7_DOOR_OPEN)) {
				c.callFar(22, 0x72B4, Args().w(0x6).w(0x1).w(0x4).p(codeStr(c, SEG, 0x17DC)).w(0x5).w(0x9F).w(0x4174).w(0x0).w(0x0).w(0x1FD).w(0xD9).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnimWithObject
				c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0xC).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x1934)).w(0x15).w(0x1).w(0x1FF).w(0xE4).w(0x241).w(0x14C).w(0x1).w(0x21D).w(0x156).w(0x77)); // DefineHotspot "Tür"
				c.s8(g_flags + flag::ROOM7_DOOR_OPEN, 1);
				c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x6).w(0x0).w(0x0)); // SetHotspotState
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::WALK:
		switch (act) {
		case 0x12: // Gang
			c.callFar(19, 0x76DF, Args().w(dlg::PLATFORM_GUARD).w(0x7).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
			break;
		case 0x14: // Drachen / Plattform
			if (c.g8(g_flags + flag::DRAGON_AT_PLATFORM)) {
				c.callFar(22, 0x0003, Args().w(0x0).w(0x0).w(0x3AC).w(0x510E).w(0x7).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
				c.s8(g_leaveRoom, 1);
				c.s8(g_room, room::R09_DRAGON_FLIGHT);
			}
			break;
		case 0x15: // Tür
			if (c.g8(g_flags + flag::ROOM7_DOOR_OPEN)) {
				c.s8(g_leaveRoom, 1);
				c.s8(g_room, room::R08_COMMANDER_OFFICE);
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	default:
		defaultResponse(c);
	}
}
// procedure Room8Action   (11:3B04), derived by tools/derive_room.py
void Room8Action(Ctx &c) {
	constexpr int SEG = 11;
	auto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x398C, l); };
	uint16_t verb = c.g16(g_verb), act = c.g16(g_action);
	switch (verb) {
	case verb::EXAMINE:
		switch (act) {
		case 0x12: // Drakken
			say({0x395D}); // "Mit dem ist sicher nicht gut Kirschen essen..."
			break;
		case 0x13: // Portrait
			say({0x398D, 0x39AC}); // "Das wird der Kommandeur dieser"
			break;
		case 0x14: // Mädchen
			say({0x39D7, 0x39EF}); // "So ein hübsches Ding..."
			break;
		case 0x15: // Tür
			say({0x3A17, 0x3A3C}); // "Eine schöne Tür. Besonders, weil man"
			break;
		case 0x16: // Lasergewehr
			say({0x3A66}); // "Genau das Richtige um Elefanten zu schießen."
			break;
		case 0x17: // Laserpistole
			say({0x3A93}); // "Ich sollte vorsichtig sein. Der Kerl ist bewaffnet !"
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::TALK_TO:
		switch (act) {
		case 0x12: // Drakken
			if (c.g8(g_flags + flag::DRAKKEN_OFFICER_INSULTED)) {
				c.callFar(19, 0x76DF, Args().w(dlg::DRAKKEN_OFFICER).w(0x6).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
			} else {
				if (c.g8(g_flags + flag::DRAKKEN_OFFICER_PROVOKED_ONCE)) {
					c.callFar(19, 0x76DF, Args().w(dlg::DRAKKEN_OFFICER).w(0x6).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
				} else {
					if (c.g8(g_flags + flag::DRAKKEN_OFFICER_MET)) {
						c.callFar(19, 0x76DF, Args().w(dlg::DRAKKEN_OFFICER).w(0x6).w(0x3).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
					} else {
						c.callFar(19, 0x76DF, Args().w(dlg::DRAKKEN_OFFICER).w(0x6).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
					}
				}
			}
			break;
		case 0x14: // Mädchen
			c.callFar(19, 0x76DF, Args().w(dlg::DRAKKEN_OFFICER).w(0x6).w(0x2).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::TAKE:
		switch (act) {
		case 0x16: // Lasergewehr
			say({0x3AC8, 0x3AE7}); // "Ich bin doch nicht lebensmüde."
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::WALK:
		switch (act) {
		case 0x15: // Tür
			c.s8(g_leaveRoom, 1);
			c.s8(g_room, room::R07_GUARD_HUT_PLATFORM);
			break;
		default:
			defaultResponse(c);
		}
		break;
	default:
		defaultResponse(c);
	}
}

// procedure Room09Action   (11:3845), derived by tools/derive_room.py
void Room09Action(Ctx &c) {
	constexpr int SEG = 11;
	auto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x37AE, l); };
	uint16_t verb = c.g16(g_verb), act = c.g16(g_action);
	switch (verb) {
	case verb::EXAMINE:
		switch (act) {
		case 0x12: // Flugdrache
			if (c.g8(g_hotspotStateIdx + 1)) {
				c.s8(g_hotspotStateIdx + 1, (uint8_t)(c.g8(g_hotspotStateIdx + 1) - 1));
				if (c.g8(g_hotspotStateIdx + 1)) {
					say({0x377F}); // "Erstaunlich, daß das Tier so friedlich ist...?"
				} else {
					c.callFar(22, 0x0003, Args().w(0x0).w(0x0).w(0x399).w(0x63C6).w(0x0).w(0x3).w(0x1).w(0xB6).w(0x0).w(0x9).w(0x9F).w(0x622).w(0x15).w(0x0).w(0x0).w(0x1)); // SeqSetup1
					c.s8(g_flags + flag::ROOM9_DRAGON_PILOT_APPEARED, 1);
					c.callFar(19, 0x76DF, Args().w(dlg::BALKOPP).w(0xC).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
					say({0x377F}); // "Erstaunlich, daß das Tier so friedlich ist...?"
				}
			} else {
				say({0x377F}); // "Erstaunlich, daß das Tier so friedlich ist...?"
			}
			break;
		case 0x13: // Aufbau
			if (c.g8(g_hotspotStateIdx + 1)) {
				c.s8(g_hotspotStateIdx + 1, (uint8_t)(c.g8(g_hotspotStateIdx + 1) - 1));
				if (c.g8(g_hotspotStateIdx + 1)) {
					say({0x37AF}); // "Das ist wohl eine Art Frachtraum."
				} else {
					c.callFar(22, 0x0003, Args().w(0x0).w(0x0).w(0x399).w(0x63C6).w(0x0).w(0x3).w(0x1).w(0xB6).w(0x0).w(0x9).w(0x9F).w(0x622).w(0x15).w(0x0).w(0x0).w(0x1)); // SeqSetup1
					c.s8(g_flags + flag::ROOM9_DRAGON_PILOT_APPEARED, 1);
					c.callFar(19, 0x76DF, Args().w(dlg::BALKOPP).w(0xC).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
					say({0x37AF}); // "Das ist wohl eine Art Frachtraum."
				}
			} else {
				say({0x37AF}); // "Das ist wohl eine Art Frachtraum."
			}
			break;
		case 0x14: // Leute
		case 0x16: // Leute
			if (c.g8(g_hotspotStateIdx + 1)) {
				c.s8(g_hotspotStateIdx + 1, (uint8_t)(c.g8(g_hotspotStateIdx + 1) - 1));
				if (c.g8(g_hotspotStateIdx + 1)) {
					say({0x37D1, 0x37F4}); // "Von denen scheint keiner besondere"
				} else {
					c.callFar(22, 0x0003, Args().w(0x0).w(0x0).w(0x399).w(0x63C6).w(0x0).w(0x3).w(0x1).w(0xB6).w(0x0).w(0x9).w(0x9F).w(0x622).w(0x15).w(0x0).w(0x0).w(0x1)); // SeqSetup1
					c.s8(g_flags + flag::ROOM9_DRAGON_PILOT_APPEARED, 1);
					c.callFar(19, 0x76DF, Args().w(dlg::BALKOPP).w(0xC).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
					say({0x37D1, 0x37F4}); // "Von denen scheint keiner besondere"
				}
			} else {
				say({0x37D1, 0x37F4}); // "Von denen scheint keiner besondere"
			}
			break;
		case 0x15: // Pilot
			if (c.g8(g_hotspotStateIdx + 1)) {
				c.s8(g_hotspotStateIdx + 1, (uint8_t)(c.g8(g_hotspotStateIdx + 1) - 1));
				if (c.g8(g_hotspotStateIdx + 1)) {
					say({0x3806, 0x3824}); // "Aha, das Herrchen. Ich hoffe,"
				} else {
					c.callFar(22, 0x0003, Args().w(0x0).w(0x0).w(0x399).w(0x63C6).w(0x0).w(0x3).w(0x1).w(0xB6).w(0x0).w(0x9).w(0x9F).w(0x622).w(0x15).w(0x0).w(0x0).w(0x1)); // SeqSetup1
					c.s8(g_flags + flag::ROOM9_DRAGON_PILOT_APPEARED, 1);
					c.callFar(19, 0x76DF, Args().w(dlg::BALKOPP).w(0xC).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
					say({0x3806, 0x3824}); // "Aha, das Herrchen. Ich hoffe,"
				}
			} else {
				say({0x3806, 0x3824}); // "Aha, das Herrchen. Ich hoffe,"
			}
			break;
		default:
			if (c.g8(g_hotspotStateIdx + 1)) {
				c.s8(g_hotspotStateIdx + 1, (uint8_t)(c.g8(g_hotspotStateIdx + 1) - 1));
				if (c.g8(g_hotspotStateIdx + 1)) {
					defaultResponse(c);
				} else {
					c.callFar(22, 0x0003, Args().w(0x0).w(0x0).w(0x399).w(0x63C6).w(0x0).w(0x3).w(0x1).w(0xB6).w(0x0).w(0x9).w(0x9F).w(0x622).w(0x15).w(0x0).w(0x0).w(0x1)); // SeqSetup1
					c.s8(g_flags + flag::ROOM9_DRAGON_PILOT_APPEARED, 1);
					c.callFar(19, 0x76DF, Args().w(dlg::BALKOPP).w(0xC).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
					defaultResponse(c);
				}
			} else {
				defaultResponse(c);
			}
		}
		break;
	case verb::WALK:
		if (c.g8(g_hotspotStateIdx + 1)) {
			defaultResponse(c);
		} else {
			defaultResponse(c);
		}
		break;
	default:
		if (c.g8(g_hotspotStateIdx + 1)) {
			c.s8(g_hotspotStateIdx + 1, (uint8_t)(c.g8(g_hotspotStateIdx + 1) - 1));
			if (c.g8(g_hotspotStateIdx + 1)) {
				defaultResponse(c);
			} else {
				c.callFar(22, 0x0003, Args().w(0x0).w(0x0).w(0x399).w(0x63C6).w(0x0).w(0x3).w(0x1).w(0xB6).w(0x0).w(0x9).w(0x9F).w(0x622).w(0x15).w(0x0).w(0x0).w(0x1)); // SeqSetup1
				c.s8(g_flags + flag::ROOM9_DRAGON_PILOT_APPEARED, 1);
				c.callFar(19, 0x76DF, Args().w(dlg::BALKOPP).w(0xC).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
				defaultResponse(c);
			}
		} else {
			defaultResponse(c);
		}
	}
}
// procedure Room0BAction   (11:312A), derived by tools/derive_room.py
void Room0BAction(Ctx &c) {
	constexpr int SEG = 11;
	auto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x2FF1, l); };
	uint16_t verb = c.g16(g_verb), act = c.g16(g_action);
	switch (verb) {
	case verb::EXAMINE:
		switch (act) {
		case 0x12: // Zellentür
			say({0x2FF2}); // "Zelle 101... die hat mich nicht halten können."
			break;
		case 0x13: // Zellentür
			say({0x3021}); // "Zelle 102... Ob da auch jemand drin schmort ?"
			break;
		case 0x14: // Gang
			say({0x304F}); // "Aha... da scheint ein Gang abzuzweigen."
			break;
		case 0x15: // Amtsstube
			say({0x3077}); // "Dort führt eine Treppe zur Amtsstube."
			break;
		case 0x16: // Zellentür
			say({0x309D}); // "Noch eine Tür... Zelle 103."
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::CLOSE:
		switch (act) {
		case 0x12: // Zellentür
			c.callFar(22, 0x72B4, Args().w(0x6).w(0x2).w(0x5).p(codeStr(c, SEG, 0x2FF1)).w(0x5).w(0xA6).w(0xA7B).w(0x0).w(0x0).w(0x193).w(0x91).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnimWithObject
			c.s8(g_flags + flag::CELL101_DOOR_CLOSED, 1);
			c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x30B9)).w(0x12).w(0x1).w(0x193).w(0x94).w(0x1BA).w(0x131).w(0x1).w(0x190).w(0x133).w(0xFF88)); // DefineHotspot "Zellentür"
			c.callFar(22, 0x941C, Args().w(0x1).w(0x2).w(0x6).w(0x0).w(0x0)); // SetHotspotState
			break;
		case 0x13: // Zellentür
			c.callFar(22, 0x72B4, Args().w(0x6).w(0x2).w(0x5).p(codeStr(c, SEG, 0x2FF1)).w(0x5).w(0xA5).w(0xC2D1).w(0x0).w(0x0).w(0xC2).w(0x91).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnimWithObject
			c.s8(g_flags + flag::CELL102_DOOR_CLOSED, 1);
			c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x30B9)).w(0x13).w(0x1).w(0xC7).w(0x94).w(0xEA).w(0x131).w(0x1).w(0xEB).w(0x133).w(0x66)); // DefineHotspot "Zellentür"
			c.callFar(22, 0x941C, Args().w(0x1).w(0x2).w(0x6).w(0x0).w(0x0)); // SetHotspotState
			break;
		case 0x16: // Zellentür
			c.callFar(22, 0x72B4, Args().w(0x6).w(0x2).w(0x7).p(codeStr(c, SEG, 0x2FF1)).w(0x5).w(0x9B).w(0x2F7D).w(0x0).w(0x0).w(0x134).w(0xAF).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnimWithObject
			c.s8(g_flags + flag::CELL103_DOOR_CLOSED, 1);
			c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x30B9)).w(0x16).w(0x1).w(0x136).w(0xB2).w(0x148).w(0xD7).w(0x1).w(0x13D).w(0xD8).w(0x77)); // DefineHotspot "Zellentür"
			c.callFar(22, 0x941C, Args().w(0x1).w(0x2).w(0x6).w(0x0).w(0x0)); // SetHotspotState
			break;
		}
		break;
	case verb::WALK:
		switch (act) {
		case 0x12: // Zellentür
			if (!c.g8(g_flags + flag::CELL101_DOOR_CLOSED)) {
				c.s8(g_leaveRoom, 1);
				c.s8(g_room, room::R0C_CELL_101);
			}
			break;
		case 0x13: // Zellentür
			if (!c.g8(g_flags + flag::CELL102_DOOR_CLOSED)) {
				c.s8(g_leaveRoom, 1);
				c.s8(g_room, room::R0D_CELL_102);
			}
			break;
		case 0x14: // Gang
			c.callFar(22, 0x7399, Args().w(0x172).w(0xDD).w(0x11)); // SetHeroExitWalk
			c.s8(g_leaveRoom, 1);
			c.s8(g_room, room::R0F_PRISON_CORRIDOR_GUARD);
			break;
		case 0x15: // Amtsstube
			if (c.g8(g_flags + flag::ROOM3C_REACHED)) {
				c.s8(g_leaveRoom, 1);
				c.s8(g_room, room::R3C_NOTICE_BOARD);
			} else {
				say({0x2FC6}); // "Lieber nicht. Das wäre viel zu gefährlich."
			}
			break;
		case 0x16: // Zellentür
			if (!c.g8(g_flags + flag::CELL103_DOOR_CLOSED)) {
				c.s8(g_leaveRoom, 1);
				c.s8(g_room, room::R0E_CELL_103);
			}
			break;
		}
		break;
	case verb::onItem(verb::USE_WITH):
		switch (act) {
		case 0x45E: // Hauptschlüssel + Zellentür
		case 0x1336: // roter Schlüssel + Zellentür
			if (c.g8(g_flags + flag::CELL101_DOOR_CLOSED)) {
				c.callFar(22, 0x72B4, Args().w(0x6).w(0x1).w(0x5).p(codeStr(c, SEG, 0x2FF1)).w(0x5).w(0xA6).w(0xA7B).w(0x0).w(0x0).w(0x193).w(0x91).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnimWithObject
				c.s8(g_flags + flag::CELL101_DOOR_CLOSED, 0);
				c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0xC).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x30B9)).w(0x12).w(0x1).w(0x193).w(0x94).w(0x1BA).w(0x131).w(0x1).w(0x190).w(0x133).w(0xFF88)); // DefineHotspot "Zellentür"
				c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x6).w(0x0).w(0x0)); // SetHotspotState
			} else {
				say({0x30EE}); // "Offene Türen aufschließen ? Nein soweit bin ich noch nicht."
			}
			break;
		case 0x45F: // Hauptschlüssel + Zellentür
		case 0x1337: // roter Schlüssel + Zellentür
			if (c.g8(g_flags + flag::CELL102_DOOR_CLOSED)) {
				c.callFar(22, 0x72B4, Args().w(0x6).w(0x1).w(0x5).p(codeStr(c, SEG, 0x2FF1)).w(0x5).w(0xA5).w(0xC2D1).w(0x0).w(0x0).w(0xC2).w(0x91).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnimWithObject
				c.s8(g_flags + flag::CELL102_DOOR_CLOSED, 0);
				c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0xC).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x30B9)).w(0x13).w(0x1).w(0xC7).w(0x94).w(0xEA).w(0x131).w(0x1).w(0xEB).w(0x133).w(0x66)); // DefineHotspot "Zellentür"
				c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x6).w(0x0).w(0x0)); // SetHotspotState
			} else {
				say({0x30EE}); // "Offene Türen aufschließen ? Nein soweit bin ich noch nicht."
			}
			break;
		case 0x462: // Hauptschlüssel + Zellentür
		case 0x133A: // roter Schlüssel + Zellentür
			if (c.g8(g_flags + flag::CELL103_DOOR_CLOSED)) {
				c.callFar(22, 0x72B4, Args().w(0x6).w(0x1).w(0x8).p(codeStr(c, SEG, 0x2FF1)).w(0x5).w(0x9B).w(0x2F7D).w(0x0).w(0x0).w(0x134).w(0xAF).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnimWithObject
				c.s8(g_flags + flag::CELL103_DOOR_CLOSED, 0);
				c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0xC).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x30B9)).w(0x16).w(0x1).w(0x136).w(0xB2).w(0x148).w(0xD7).w(0x1).w(0x13D).w(0xD8).w(0x77)); // DefineHotspot "Zellentür"
				c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x6).w(0x0).w(0x0)); // SetHotspotState
			} else {
				say({0x30EE}); // "Offene Türen aufschließen ? Nein soweit bin ich noch nicht."
			}
			break;
		case 0x126E: // weißer Schlüssel + Zellentür
		case 0x126F: // weißer Schlüssel + Zellentür
		case 0x1272: // weißer Schlüssel + Zellentür
		case 0x12D2: // grüner Schlüssel + Zellentür
		case 0x12D3: // grüner Schlüssel + Zellentür
		case 0x12D6: // grüner Schlüssel + Zellentür
		case 0x139A: // gelber Schlüssel + Zellentür
		case 0x139B: // gelber Schlüssel + Zellentür
		case 0x139E: // gelber Schlüssel + Zellentür
		case 0x13FE: // schwarzer Schlüssel + Zellentür
		case 0x13FF: // schwarzer Schlüssel + Zellentür
		case 0x1402: // schwarzer Schlüssel + Zellentür
		case 0x1462: // oranger Schlüssel + Zellentür
		case 0x1463: // oranger Schlüssel + Zellentür
		case 0x1466: // oranger Schlüssel + Zellentür
		case 0x14C6: // brauner Schlüssel + Zellentür
		case 0x14C7: // brauner Schlüssel + Zellentür
		case 0x14CA: // brauner Schlüssel + Zellentür
		case 0x152A: // blauer Schlüssel + Zellentür
		case 0x152B: // blauer Schlüssel + Zellentür
		case 0x152E: // blauer Schlüssel + Zellentür
		case 0x158E: // grauer Schlüssel + Zellentür
		case 0x158F: // grauer Schlüssel + Zellentür
		case 0x1592: // grauer Schlüssel + Zellentür
			c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x2FF1)).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
			say({0x30C3}); // "Hm. Dieser Schlüssel passt offenbar nicht."
			break;
		default:
			defaultResponse(c);
		}
		break;
	default:
		defaultResponse(c);
	}
}
// procedure Room0CAction   (12:0830), derived by tools/derive_room.py
void Room0CAction(Ctx &c) {
	constexpr int SEG = 12;
	auto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x004D, l); };
	uint16_t verb = c.g16(g_verb), act = c.g16(g_action);
	switch (verb) {
	case verb::EXAMINE:
		switch (act) {
		case 0x12: // Boden
			say({0x0002, 0x001B, 0x0035}); // 
			break;
		case 0x13: // Zellentür
			say({0x004E, 0x0075}); // "Das ist mal eine richtige hübsche Tür."
			break;
		case 0x14: // Wand
			say({0x008C, 0x00AC}); // "Solide Wand - da werd` ich mich"
			break;
		case 0x15: // Wand
			say({0x00C4}); // "Granit reinsten Wassers..."
			break;
		case 0x16: // Wand
			say({0x00DF, 0x00F4}); // "Ein echtes Bollwerk."
			break;
		case 0x17: // Pritsche
			if (c.g8(g_flags + flag::ROOM0C_BUNK_BROKEN)) {
				say({0x01F4, 0x0220}); // "Die ist den Weg alles Irdischen gegangen..."
			} else {
				if (c.g8(g_flags + flag::ROOM0C_BUNK_MOVE_COUNT) > 1) {
					if (c.g8(g_flags + flag::ROOM0C_BUNK_MOVE_COUNT) > 3) {
						if (c.g8(g_flags + flag::ROOM0C_BUNK_MOVE_COUNT) <= 5) {
							say({0x01AD, 0x01D0}); // "Noch ein paar mal hoch und runter,"
						}
					} else {
						say({0x016D, 0x0191}); // "Du lieber Himmel - das Ding scheint"
					}
				} else {
					say({0x010B, 0x013C}); // "Eine wahrlich karge Bettstatt. Da war es in Frau"
				}
			}
			break;
		case 0x18: // Latte
			say({0x0249, 0x026C}); // "Eine einzelne, brauchbare Latte..."
			break;
		case 0x19: // Blechnapf
			say({0x0293}); // "Das soll wohl die Verpflegung sein..."
			break;
		case 0x1A: // Löffel
			say({0x02B9}); // "Ein Löffel zum löffeln von Brei."
			break;
		case 0x1B: // Blechnapf
			say({0x02DA}); // "Der Napf ist leer..."
			break;
		case 0x1C: // Brei
			say({0x02EF}); // "Kleebrigrr, kluumpigrr Rrreis..."
			break;
		case 0x1D: // Mauerstein / Loch
			if (c.g8(g_flags + flag::ROOM0C_LOOSE_STONE_FOUND)) {
				say({0x0310, 0x033B}); // "Sieh an ! Ein lockerer Mauerstein. Da wird"
			} else {
				c.s8(g_leaveRoom, 1);
				c.s8(g_room, room::R15_GUARD_ROOM);
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::TAKE:
		switch (act) {
		case 0x18: // Latte
			c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x004D)).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x1).w(item::PLANK).w(0x0)); // HeroUseAnim
			c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x6).w(0x0).w(0x0)); // SetHotspotState
			c.s8(g_flags + flag::HAS_PLANK, 1);
			c.s8(g_flags + flag::ROOM0C_PLANK_ON_FLOOR, 0);
			break;
		case 0x19: // Blechnapf
			c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x004D)).w(0x4).w(0x9B).w(0x2CCF).w(0x15A).w(0x121).w(0x9).w(0x1).w(item::TIN_BOWL_WITH_FOOD).w(0x0)); // HeroUseAnim
			c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x6).w(0x0).w(0x0)); // SetHotspotState
			c.s8(g_flags + flag::ROOM0C_FOOD_BOWL_DELIVERED, 0);
			c.s8(g_flags + flag::HAS_TIN_BOWL, 1);
			break;
		case 0x1A: // Löffel
			c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x004D)).w(0x4).w(0x9F).w(0x3F7).w(0x1B3).w(0x139).w(0x9).w(0x1).w(item::SPOON).w(0x0)); // HeroUseAnim
			c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x6).w(0x0).w(0x0)); // SetHotspotState
			c.s8(g_flags + flag::HAS_SPOON, 1);
			c.s8(g_flags + flag::ROOM0C_SPOON_ON_FLOOR, 0);
			break;
		case 0x1B: // Blechnapf
			c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x004D)).w(0x4).w(0x9F).w(0x2AB).w(0x1B0).w(0x14D).w(0x9).w(0x1).w(item::TIN_BOWL).w(0x0)); // HeroUseAnim
			c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x6).w(0x0).w(0x0)); // SetHotspotState
			c.s8(g_flags + flag::HAS_TIN_BOWL, 1);
			c.s8(g_flags + flag::ROOM0C_BOWL_ON_FLOOR, 0);
			break;
		case 0x1C: // Brei
			c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x004D)).w(0x4).w(0x9F).w(0x4C2).w(0x1DA).w(0x140).w(0x9).w(0x1).w(item::PORRIDGE).w(0x0)); // HeroUseAnim
			c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x6).w(0x0).w(0x0)); // SetHotspotState
			c.s8(g_flags + flag::ROOM0C_PORRIDGE_ON_FLOOR, 0);
			c.s8(g_flags + flag::HAS_PORRIDGE, 1);
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::USE:
		switch (act) {
		case 0x17: // Pritsche
			if (!c.g8(g_flags + flag::ROOM0C_BUNK_BROKEN)) {
				say({0x0367, 0x0391}); // "Jetzt schlafen ? Jetzt, wo hier (ähem...)"
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::PRESS:
		switch (act) {
		case 0x17: // Pritsche
			if (!c.g8(g_flags + flag::ROOM0C_BUNK_FOLDED_UP)) {
				if (c.g8(g_flags + flag::ROOM0C_BUNK_MOVE_COUNT)) {
					if (c.g8(g_flags + flag::ROOM0C_BUNK_MOVE_COUNT) != 2) {
						if (c.g8(g_flags + flag::ROOM0C_BUNK_MOVE_COUNT) != 4) {
							c.s8(g_flags + flag::ROOM0C_BUNK_FOLDED_UP, 1);
							c.callFar(22, 0x72B4, Args().w(0x6).w(0x1).w(0x4).p(codeStr(c, SEG, 0x004D)).w(0x4).w(0xA0).w(0xD0D4).w(0x0).w(0x0).w(0x3A).w(0x107).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnimWithObject
							c.s8(g_flags + flag::ROOM0C_BUNK_MOVE_COUNT, (uint8_t)(c.g8(g_flags + flag::ROOM0C_BUNK_MOVE_COUNT) + 1));
							c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x5).w(0x0).w(0x13).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x03CD)).w(0x17).w(0x1).w(0x3C).w(0x108).w(0x9C).w(0x149).w(0x1).w(0xA3).w(0x158).w(0x55)); // DefineHotspot "Pritsche"
							c.callFar(22, 0x941C, Args().w(0x1).w(0x4).w(0xC).w(0x0).w(0x0)); // SetHotspotState
						} else {
							say({0x01AD, 0x01D0}); // "Noch ein paar mal hoch und runter,"
							c.s8(g_flags + flag::ROOM0C_BUNK_FOLDED_UP, 1);
							c.callFar(22, 0x72B4, Args().w(0x6).w(0x1).w(0x4).p(codeStr(c, SEG, 0x004D)).w(0x4).w(0xA0).w(0xD0D4).w(0x0).w(0x0).w(0x3A).w(0x107).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnimWithObject
							c.s8(g_flags + flag::ROOM0C_BUNK_MOVE_COUNT, (uint8_t)(c.g8(g_flags + flag::ROOM0C_BUNK_MOVE_COUNT) + 1));
							c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x5).w(0x0).w(0x13).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x03CD)).w(0x17).w(0x1).w(0x3C).w(0x108).w(0x9C).w(0x149).w(0x1).w(0xA3).w(0x158).w(0x55)); // DefineHotspot "Pritsche"
							c.callFar(22, 0x941C, Args().w(0x1).w(0x4).w(0xC).w(0x0).w(0x0)); // SetHotspotState
						}
					} else {
						say({0x016D, 0x0191}); // "Du lieber Himmel - das Ding scheint"
						c.s8(g_flags + flag::ROOM0C_BUNK_FOLDED_UP, 1);
						c.callFar(22, 0x72B4, Args().w(0x6).w(0x1).w(0x4).p(codeStr(c, SEG, 0x004D)).w(0x4).w(0xA0).w(0xD0D4).w(0x0).w(0x0).w(0x3A).w(0x107).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnimWithObject
						c.s8(g_flags + flag::ROOM0C_BUNK_MOVE_COUNT, (uint8_t)(c.g8(g_flags + flag::ROOM0C_BUNK_MOVE_COUNT) + 1));
						c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x5).w(0x0).w(0x13).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x03CD)).w(0x17).w(0x1).w(0x3C).w(0x108).w(0x9C).w(0x149).w(0x1).w(0xA3).w(0x158).w(0x55)); // DefineHotspot "Pritsche"
						c.callFar(22, 0x941C, Args().w(0x1).w(0x4).w(0xC).w(0x0).w(0x0)); // SetHotspotState
					}
				} else {
					say({0x010B, 0x013C}); // "Eine wahrlich karge Bettstatt. Da war es in Frau"
					c.s8(g_flags + flag::ROOM0C_BUNK_FOLDED_UP, 1);
					c.callFar(22, 0x72B4, Args().w(0x6).w(0x1).w(0x4).p(codeStr(c, SEG, 0x004D)).w(0x4).w(0xA0).w(0xD0D4).w(0x0).w(0x0).w(0x3A).w(0x107).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnimWithObject
					c.s8(g_flags + flag::ROOM0C_BUNK_MOVE_COUNT, (uint8_t)(c.g8(g_flags + flag::ROOM0C_BUNK_MOVE_COUNT) + 1));
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x5).w(0x0).w(0x13).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x03CD)).w(0x17).w(0x1).w(0x3C).w(0x108).w(0x9C).w(0x149).w(0x1).w(0xA3).w(0x158).w(0x55)); // DefineHotspot "Pritsche"
					c.callFar(22, 0x941C, Args().w(0x1).w(0x4).w(0xC).w(0x0).w(0x0)); // SetHotspotState
				}
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::SMASH:
		switch (act) {
		case 0x13: // Zellentür
			if (c.g8(g_flags + flag::CELL101_DOOR_CLOSED)) {
				say({0x03D6, 0x03F9, 0x041B, 0x0441, 0x0463}); // "Ich hab mal in einen Film gesehen,"
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::CLOSE:
		switch (act) {
		case 0x13: // Zellentür
			c.callFar(22, 0x72B4, Args().w(0x6).w(0x2).w(0x4).p(codeStr(c, SEG, 0x004D)).w(0x5).w(0xA2).w(0xBEFA).w(0x0).w(0x0).w(0x16F).w(0xAA).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnimWithObject
			c.s8(g_flags + flag::CELL101_DOOR_CLOSED, 1);
			c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x12).w(0x5).w(0xA).w(0x1).w(0x1F).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0485)).w(0x13).w(0x1).w(0x173).w(0xB8).w(0x1AB).w(0x129).w(0x1).w(0x18F).w(0x131).w(0x77)); // DefineHotspot "Zellentür"
			c.callFar(22, 0x941C, Args().w(0x1).w(0x3).w(0x6).w(0x0).w(0x0)); // SetHotspotState
			break;
		}
		break;
	case verb::PULL:
		switch (act) {
		case 0x17: // Pritsche
			if (c.g8(g_flags + flag::ROOM0C_BUNK_FOLDED_UP)) {
				if (c.g8(g_flags + flag::ROOM0C_BUNK_MOVE_COUNT) < 5) {
					if (c.g8(g_flags + flag::ROOM0C_BUNK_MOVE_COUNT)) {
						if (c.g8(g_flags + flag::ROOM0C_BUNK_MOVE_COUNT) != 2) {
							if (c.g8(g_flags + flag::ROOM0C_BUNK_MOVE_COUNT) != 4) {
								c.s8(g_flags + flag::ROOM0C_BUNK_FOLDED_UP, 0);
								c.callFar(22, 0x72B4, Args().w(0x6).w(0x2).w(0x3).p(codeStr(c, SEG, 0x004D)).w(0x5).w(0xA0).w(0xD0D4).w(0x0).w(0x0).w(0x3A).w(0x107).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnimWithObject
								c.s8(g_flags + flag::ROOM0C_BUNK_MOVE_COUNT, (uint8_t)(c.g8(g_flags + flag::ROOM0C_BUNK_MOVE_COUNT) + 1));
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x5).w(0x0).w(0x7).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x03CD)).w(0x17).w(0x1).w(0x3E).w(0x129).w(0xAB).w(0x14B).w(0x1).w(0xA3).w(0x158).w(0x55)); // DefineHotspot "Pritsche"
								c.callFar(22, 0x941C, Args().w(0x1).w(0x4).w(0xA).w(0x0).w(0x0)); // SetHotspotState
							} else {
								say({0x01AD, 0x01D0}); // "Noch ein paar mal hoch und runter,"
								c.s8(g_flags + flag::ROOM0C_BUNK_FOLDED_UP, 0);
								c.callFar(22, 0x72B4, Args().w(0x6).w(0x2).w(0x3).p(codeStr(c, SEG, 0x004D)).w(0x5).w(0xA0).w(0xD0D4).w(0x0).w(0x0).w(0x3A).w(0x107).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnimWithObject
								c.s8(g_flags + flag::ROOM0C_BUNK_MOVE_COUNT, (uint8_t)(c.g8(g_flags + flag::ROOM0C_BUNK_MOVE_COUNT) + 1));
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x5).w(0x0).w(0x7).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x03CD)).w(0x17).w(0x1).w(0x3E).w(0x129).w(0xAB).w(0x14B).w(0x1).w(0xA3).w(0x158).w(0x55)); // DefineHotspot "Pritsche"
								c.callFar(22, 0x941C, Args().w(0x1).w(0x4).w(0xA).w(0x0).w(0x0)); // SetHotspotState
							}
						} else {
							say({0x016D, 0x0191}); // "Du lieber Himmel - das Ding scheint"
							c.s8(g_flags + flag::ROOM0C_BUNK_FOLDED_UP, 0);
							c.callFar(22, 0x72B4, Args().w(0x6).w(0x2).w(0x3).p(codeStr(c, SEG, 0x004D)).w(0x5).w(0xA0).w(0xD0D4).w(0x0).w(0x0).w(0x3A).w(0x107).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnimWithObject
							c.s8(g_flags + flag::ROOM0C_BUNK_MOVE_COUNT, (uint8_t)(c.g8(g_flags + flag::ROOM0C_BUNK_MOVE_COUNT) + 1));
							c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x5).w(0x0).w(0x7).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x03CD)).w(0x17).w(0x1).w(0x3E).w(0x129).w(0xAB).w(0x14B).w(0x1).w(0xA3).w(0x158).w(0x55)); // DefineHotspot "Pritsche"
							c.callFar(22, 0x941C, Args().w(0x1).w(0x4).w(0xA).w(0x0).w(0x0)); // SetHotspotState
						}
					} else {
						say({0x010B, 0x013C}); // "Eine wahrlich karge Bettstatt. Da war es in Frau"
						c.s8(g_flags + flag::ROOM0C_BUNK_FOLDED_UP, 0);
						c.callFar(22, 0x72B4, Args().w(0x6).w(0x2).w(0x3).p(codeStr(c, SEG, 0x004D)).w(0x5).w(0xA0).w(0xD0D4).w(0x0).w(0x0).w(0x3A).w(0x107).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnimWithObject
						c.s8(g_flags + flag::ROOM0C_BUNK_MOVE_COUNT, (uint8_t)(c.g8(g_flags + flag::ROOM0C_BUNK_MOVE_COUNT) + 1));
						c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x5).w(0x0).w(0x7).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x03CD)).w(0x17).w(0x1).w(0x3E).w(0x129).w(0xAB).w(0x14B).w(0x1).w(0xA3).w(0x158).w(0x55)); // DefineHotspot "Pritsche"
						c.callFar(22, 0x941C, Args().w(0x1).w(0x4).w(0xA).w(0x0).w(0x0)); // SetHotspotState
					}
				} else {
					c.s8(g_flags + flag::ROOM0C_BUNK_FOLDED_UP, 0);
					c.s8(g_flags + flag::ROOM0C_BUNK_BROKEN, 1);
					c.s8(g_flags + flag::ROOM0C_PLANK_ON_FLOOR, 1);
					c.callFar(22, 0x72B4, Args().w(0x6).w(0x1).w(0x3).p(codeStr(c, SEG, 0x004D)).w(0x5).w(0xA1).w(0x9DEA).w(0xA2).w(0x2E72).w(0x33).w(0x107).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnimWithObject
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x03CD)).w(0x17).w(0x1).w(0x48).w(0x13E).w(0xA4).w(0x186).w(0x1).w(0xB4).w(0x158).w(0x55)); // DefineHotspot "Pritsche"
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x048F)).w(0x18).w(0x1).w(0x61).w(0x169).w(0x98).w(0x177).w(0x1).w(0xA3).w(0x158).w(0x55)); // DefineHotspot "Latte"
					c.callFar(22, 0x941C, Args().w(0x1).w(0x5).w(0xB).w(0x0).w(0x0)); // SetHotspotState
				}
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::DESTROY:
		switch (act) {
		case 0x14: // Wand
		case 0x15: // Wand
		case 0x16: // Wand
			say({0x0495, 0x04C3}); // "Dazu bräuchte man mindestens einen Zerstörer."
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::ANNIHILATE:
		switch (act) {
		case 0x14: // Wand
		case 0x15: // Wand
		case 0x16: // Wand
			say({0x04EA, 0x0515}); // "Ich versuchs`s mal mit einem vernichtenden"
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::TEAR:
		switch (act) {
		case 0x14: // Wand
		case 0x15: // Wand
		case 0x16: // Wand
			say({0x053B, 0x0564, 0x058C}); // "Vom Aufreißen hab` ich schon mal gehört."
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::KNOCK_2:
		switch (act) {
		case 0x13: // Zellentür
			if (c.g8(g_flags + flag::CELL101_DOOR_CLOSED)) {
				c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x004D)).w(0x9).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
				c.callFar(22, 0x941C, Args().w(0x1).w(0x9).w(0x1).w(0x0).w(0x0)); // SetHotspotState
				c.callFar(22, 0x941C, Args().w(0x2).w(0x9).w(0x6).w(0x0).w(0x0)); // SetHotspotState
				say({0x059F}); // "Der Etagenkellner hat heut` wohl frei..."
			}
			break;
		case 0x14: // Wand
			c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x004D)).w(0x8).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
			c.callFar(22, 0x941C, Args().w(0x1).w(0xA).w(0x4).w(0x0).w(0x0)); // SetHotspotState
			c.callFar(22, 0x941C, Args().w(0x2).w(0xA).w(0xB).w(0x0).w(0x0)); // SetHotspotState
			say({0x05C8}); // "Hört sich ziemlich solide an."
			c.s8(g_flags + flag::ROOM0C_KNOCKED_WALL_14, 1);
			if (c.g8(g_flags + flag::ROOM0C_KNOCKED_WALL_15)) {
				if (c.g8(g_flags + flag::ROOM0C_KNOCKED_WALL_16)) {
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x1C).w(0x0).w(0x1D).w(0x0).w(0x1E).w(0x0).w(0x1F).w(0x0).p(codeStr(c, SEG, 0x05E6)).w(0x15).w(0x1).w(0x1DD).w(0x69).w(0x27F).w(0x134).w(0x1).w(0x1E9).w(0x158).w(0x11)); // DefineHotspot "Wand"
				}
			}
			break;
		case 0x15: // Wand
			if (c.g8(g_flags + flag::ROOM0C_FOOD_BOWL_DELIVERED)) {
				c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x004D)).w(0x8).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
				c.callFar(22, 0x941C, Args().w(0x1).w(0xA).w(0x4).w(0x0).w(0x0)); // SetHotspotState
				c.callFar(22, 0x941C, Args().w(0x2).w(0xA).w(0xB).w(0x0).w(0x0)); // SetHotspotState
				c.s8(g_flags + flag::ROOM0C_KNOCKED_WALL_15, 1);
				if (c.g8(g_flags + flag::ROOM0C_KNOCKED_WALL_14)) {
					if (c.g8(g_flags + flag::ROOM0C_KNOCKED_WALL_16)) {
						say({0x05F8, 0x0621}); // "He... was war das ? Das klingt ja hohl !"
						c.s8(g_flags + flag::ROOM0C_LOOSE_STONE_FOUND, 1);
						c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0641)).w(0x1D).w(0x1).w(0x21B).w(0x124).w(0x244).w(0x150).w(c.g8(g_flags + flag::ROOM0C_LOOSE_STONE_FOUND)).w(0x1DE).w(0x158).w(0x11)); // DefineHotspot "Mauerstein"
					} else {
						say({0x064C}); // "Eine Riesenwand. Dick und riesig..."
					}
				} else {
					say({0x064C}); // "Eine Riesenwand. Dick und riesig..."
				}
			} else {
				if (c.g8(g_flags + flag::HAS_TIN_BOWL)) {
					c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x004D)).w(0x8).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
					c.callFar(22, 0x941C, Args().w(0x1).w(0xA).w(0x4).w(0x0).w(0x0)); // SetHotspotState
					c.callFar(22, 0x941C, Args().w(0x2).w(0xA).w(0xB).w(0x0).w(0x0)); // SetHotspotState
					c.s8(g_flags + flag::ROOM0C_KNOCKED_WALL_15, 1);
					if (c.g8(g_flags + flag::ROOM0C_KNOCKED_WALL_14)) {
						if (c.g8(g_flags + flag::ROOM0C_KNOCKED_WALL_16)) {
							say({0x05F8, 0x0621}); // "He... was war das ? Das klingt ja hohl !"
							c.s8(g_flags + flag::ROOM0C_LOOSE_STONE_FOUND, 1);
							c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0641)).w(0x1D).w(0x1).w(0x21B).w(0x124).w(0x244).w(0x150).w(c.g8(g_flags + flag::ROOM0C_LOOSE_STONE_FOUND)).w(0x1DE).w(0x158).w(0x11)); // DefineHotspot "Mauerstein"
						} else {
							say({0x064C}); // "Eine Riesenwand. Dick und riesig..."
						}
					} else {
						say({0x064C}); // "Eine Riesenwand. Dick und riesig..."
					}
				} else {
					if (c.g8(g_flags + flag::ROOM0C_BOWL_ON_FLOOR)) {
						c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x004D)).w(0x8).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
						c.callFar(22, 0x941C, Args().w(0x1).w(0xA).w(0x4).w(0x0).w(0x0)); // SetHotspotState
						c.callFar(22, 0x941C, Args().w(0x2).w(0xA).w(0xB).w(0x0).w(0x0)); // SetHotspotState
						c.s8(g_flags + flag::ROOM0C_KNOCKED_WALL_15, 1);
						if (c.g8(g_flags + flag::ROOM0C_KNOCKED_WALL_14)) {
							if (c.g8(g_flags + flag::ROOM0C_KNOCKED_WALL_16)) {
								say({0x05F8, 0x0621}); // "He... was war das ? Das klingt ja hohl !"
								c.s8(g_flags + flag::ROOM0C_LOOSE_STONE_FOUND, 1);
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0641)).w(0x1D).w(0x1).w(0x21B).w(0x124).w(0x244).w(0x150).w(c.g8(g_flags + flag::ROOM0C_LOOSE_STONE_FOUND)).w(0x1DE).w(0x158).w(0x11)); // DefineHotspot "Mauerstein"
							} else {
								say({0x064C}); // "Eine Riesenwand. Dick und riesig..."
							}
						} else {
							say({0x064C}); // "Eine Riesenwand. Dick und riesig..."
						}
					} else {
						c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x05EB)).w(0x8).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim "Essenbringen"
						c.callFar(22, 0x941C, Args().w(0x1).w(0xA).w(0x4).w(0x0).w(0x0)); // SetHotspotState
						c.callFar(22, 0x941C, Args().w(0x2).w(0xA).w(0xB).w(0x0).w(0x0)); // SetHotspotState
						c.s8(g_flags + flag::ROOM0C_KNOCKED_WALL_15, 1);
						if (c.g8(g_flags + flag::ROOM0C_KNOCKED_WALL_14)) {
							if (c.g8(g_flags + flag::ROOM0C_KNOCKED_WALL_16)) {
								say({0x05F8, 0x0621}); // "He... was war das ? Das klingt ja hohl !"
								c.s8(g_flags + flag::ROOM0C_LOOSE_STONE_FOUND, 1);
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0641)).w(0x1D).w(0x1).w(0x21B).w(0x124).w(0x244).w(0x150).w(c.g8(g_flags + flag::ROOM0C_LOOSE_STONE_FOUND)).w(0x1DE).w(0x158).w(0x11)); // DefineHotspot "Mauerstein"
							} else {
								say({0x064C}); // "Eine Riesenwand. Dick und riesig..."
							}
						} else {
							say({0x064C}); // "Eine Riesenwand. Dick und riesig..."
						}
					}
				}
			}
			break;
		case 0x16: // Wand
			c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x004D)).w(0x9).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
			c.callFar(22, 0x941C, Args().w(0x1).w(0xA).w(0x1).w(0x0).w(0x0)); // SetHotspotState
			c.callFar(22, 0x941C, Args().w(0x2).w(0xA).w(0x6).w(0x0).w(0x0)); // SetHotspotState
			say({0x0670}); // "Hallooo...? Jemand zuhause ?"
			c.s8(g_flags + flag::ROOM0C_KNOCKED_WALL_16, 1);
			if (c.g8(g_flags + flag::ROOM0C_KNOCKED_WALL_14)) {
				if (c.g8(g_flags + flag::ROOM0C_KNOCKED_WALL_15)) {
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x1C).w(0x0).w(0x1D).w(0x0).w(0x1E).w(0x0).w(0x1F).w(0x0).p(codeStr(c, SEG, 0x05E6)).w(0x15).w(0x1).w(0x1DD).w(0x69).w(0x27F).w(0x134).w(0x1).w(0x1E9).w(0x158).w(0x11)); // DefineHotspot "Wand"
				}
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::WALK:
		switch (act) {
		case 0x13: // Zellentür
			if (!c.g8(g_flags + flag::CELL101_DOOR_CLOSED)) {
				c.s8(g_leaveRoom, 1);
				c.s8(g_room, room::R0B_PRISON_CORRIDOR_FRONT);
			}
			break;
		}
		break;
	case verb::onItem(verb::USE_WITH):
		switch (act) {
		case 0x45F: // Hauptschlüssel + Zellentür
		case 0x1337: // roter Schlüssel + Zellentür
			if (c.g8(g_flags + flag::CELL101_DOOR_CLOSED)) {
				say({0x077B, 0x0785}); // "Na bitte."
				c.callFar(22, 0x72B4, Args().w(0x6).w(0x1).w(0x5).p(codeStr(c, SEG, 0x004D)).w(0x5).w(0xA2).w(0xBEFA).w(0x0).w(0x0).w(0x16F).w(0xAA).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnimWithObject
				c.callFar(22, 0x941C, Args().w(0x1).w(0x2).w(0x7).w(0x0).w(0x0)); // SetHotspotState
				c.s8(g_flags + flag::CELL101_DOOR_CLOSED, 0);
				c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0xC).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0485)).w(0x13).w(0x1).w(0x173).w(0xB8).w(0x1AB).w(0x129).w(0x1).w(0x18F).w(0x131).w(0x77)); // DefineHotspot "Zellentür"
			} else {
				say({0x079E}); // "Offene Türen aufschließen ? Nein soweit bin ich noch nicht."
			}
			break;
		case 0x526: // Blechnapf + Boden
			say({0x0730, 0x074E}); // "Der Boden ist hier steinhart."
			break;
		case 0x5F9: // Löffel + Mauerstein / Loch
			if (c.g8(g_flags + flag::ROOM0C_LOOSE_STONE_FOUND)) {
				if (c.g8(g_flags + flag::ROOM0C_PORRIDGE_ON_FLOOR)) {
					say({0x07DA, 0x0809}); // "Ich sollte vorher das Zeug vom Boden aufheben."
				} else {
					if (c.g8(g_flags + flag::ROOM0C_BOWL_ON_FLOOR)) {
						say({0x07DA, 0x0809}); // "Ich sollte vorher das Zeug vom Boden aufheben."
					} else {
						c.callFar(22, 0x0003, Args().w(0x0).w(0x0).w(0x39A).w(0xA5DB).w(0x0).w(0x1).w(0x1).w(0x1DC).w(0x11E).w(0x1).w(0xAC).w(0x81A6).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
						c.callFar(22, 0x018C, Args().w(0x0).w(0x0).w(0x0).w(0x1E0).w(0x158).w(0x22).w(0x1)); // SeqHeroExit
						c.callFar(22, 0x941C, Args().w(0x1).w(0x6).w(0xD0).w(0x0).w(0x0)); // SetHotspotState
						c.callFar(22, 0x941C, Args().w(0x2).w(0x7).w(0x1A).w(0x1).w(0xFF8A)); // SetHotspotState
						c.callFar(5, 0x20CE, Args().w(0x85E).w(0xCCA0)); // LoadMask
						c.s8(g_flags + flag::ROOM0C_WALL_INTACT, 0);
						c.s8(g_flags + flag::ROOM0C_HOLE_BROKEN_GFX, 1);
						c.s8(g_flags + flag::ROOM0C_HOLE_HOTSPOT, 1);
						c.s8(g_flags + flag::ROOM0C_LOOSE_STONE_FOUND, 0);
						c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x082B)).w(0x1D).w(0x1).w(0x21B).w(0x124).w(0x244).w(0x150).w(0x1).w(0x1DE).w(0x158).w(0x11)); // DefineHotspot "Loch"
					}
				}
			}
			break;
		case 0x126F: // weißer Schlüssel + Zellentür
		case 0x12D3: // grüner Schlüssel + Zellentür
		case 0x139B: // gelber Schlüssel + Zellentür
		case 0x13FF: // schwarzer Schlüssel + Zellentür
		case 0x1463: // oranger Schlüssel + Zellentür
		case 0x14C7: // brauner Schlüssel + Zellentür
		case 0x152B: // blauer Schlüssel + Zellentür
		case 0x158F: // grauer Schlüssel + Zellentür
			c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x004D)).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
			say({0x0705}); // "Hm. Dieser Schlüssel passt offenbar nicht."
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::onItem(verb::THROW_AT):
		switch (act) {
		case 0x3FC: // Blechnapf + Wand
		case 0x3FE: // Blechnapf + Wand
			say({0x06C0, 0x06DC}); // "Gute Idee, aber ich glaube,"
			break;
		case 0x3FD: // Blechnapf + Wand
			c.callFar(22, 0x0003, Args().w(0x0).w(0x0).w(0x398).w(0xEBE9).w(0x0).w(0x1).w(0x1).w(0x1B0).w(0x139).w(0x9).w(0x9B).w(0x37ED).w(0x0).w(0xFFFF).w(0xA).w(0x1)); // SeqSetup1
			c.callFar(22, 0x941C, Args().w(0x1).w(0x8).w(0x3A).w(0x0).w(0x0)); // SetHotspotState
			c.callFar(22, 0x018C, Args().w(0x18C).w(0x158).w(0x11).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqHeroExit
			say({0x068D}); // "Sieh an ! Es hat geklappt..."
			c.s8(g_flags + flag::ROOM0C_BOWL_ON_FLOOR, 1);
			c.s8(g_flags + flag::TIN_BOWL_HAS_PORRIDGE, 0);
			c.s8(g_flags + flag::ROOM0C_SPOON_IN_BOWL, 0);
			c.s8(g_flags + flag::ROOM0C_PORRIDGE_ON_FLOOR, 1);
			c.s8(g_flags + flag::ROOM0C_SPOON_ON_FLOOR, 1);
			c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x06AA)).w(0x1A).w(0x1).w(0x1B5).w(0x13B).w(0x1BE).w(0x144).w(c.g8(g_flags + flag::ROOM0C_SPOON_ON_FLOOR)).w(0x19A).w(0x158).w(0xFF88)); // DefineHotspot "Löffel"
			c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x06B1)).w(0x1B).w(0x1).w(0x1B2).w(0x14F).w(0x1C6).w(0x157).w(c.g8(g_flags + flag::ROOM0C_BOWL_ON_FLOOR)).w(0x190).w(0x158).w(0x11)); // DefineHotspot "Blechnapf"
			c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x06BB)).w(0x1C).w(0x1).w(0x1DC).w(0x142).w(0x1EE).w(0x14C).w(c.g8(g_flags + flag::ROOM0C_PORRIDGE_ON_FLOOR)).w(0x1E6).w(0x156).w(0x77)); // DefineHotspot "Brei"
			break;
		default:
			defaultResponse(c);
		}
		break;
	default:
		defaultResponse(c);
	}
}
// procedure Room0DAction   (11:286A), derived by tools/derive_room.py
void Room0DAction(Ctx &c) {
	constexpr int SEG = 11;
	auto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x24E6, l); };
	uint16_t verb = c.g16(g_verb), act = c.g16(g_action);
	switch (verb) {
	case verb::EXAMINE:
		switch (act) {
		case 0x12: // Boden
			if (c.g8(g_flags + flag::ROOM0D_EXECUTION_COUNTDOWN)) {
				c.s8(g_hotspotStateIdx + 1, (uint8_t)(c.g8(g_hotspotStateIdx + 1) - 1));
				if (c.g8(g_hotspotStateIdx + 1)) {
					say({0x24C6}); // "Ein Boden aus gestampfter Erde."
				} else {
					c.s8(g_flags + flag::GAME_OVER, 1);
					c.s8(g_chapter, 4);
					say({0x24C6}); // "Ein Boden aus gestampfter Erde."
				}
			} else {
				say({0x24C6}); // "Ein Boden aus gestampfter Erde."
			}
			break;
		case 0x13: // Zellentür
			if (c.g8(g_flags + flag::ROOM0D_EXECUTION_COUNTDOWN)) {
				c.s8(g_hotspotStateIdx + 1, (uint8_t)(c.g8(g_hotspotStateIdx + 1) - 1));
				if (c.g8(g_hotspotStateIdx + 1)) {
					say({0x24E7, 0x2507}); // "Das einzige, was hier von guter"
				} else {
					c.s8(g_flags + flag::GAME_OVER, 1);
					c.s8(g_chapter, 4);
					say({0x24E7, 0x2507}); // "Das einzige, was hier von guter"
				}
			} else {
				say({0x24E7, 0x2507}); // "Das einzige, was hier von guter"
			}
			break;
		case 0x14: // Wand
			if (c.g8(g_flags + flag::ROOM0D_EXECUTION_COUNTDOWN)) {
				c.s8(g_hotspotStateIdx + 1, (uint8_t)(c.g8(g_hotspotStateIdx + 1) - 1));
				if (c.g8(g_hotspotStateIdx + 1)) {
					say({0x2527}); // "Solide Wand - zu hart für meine dritten Zähne..."
				} else {
					c.s8(g_flags + flag::GAME_OVER, 1);
					c.s8(g_chapter, 4);
					say({0x2527}); // "Solide Wand - zu hart für meine dritten Zähne..."
				}
			} else {
				say({0x2527}); // "Solide Wand - zu hart für meine dritten Zähne..."
			}
			break;
		case 0x15: // Wand
			if (c.g8(g_flags + flag::ROOM0D_EXECUTION_COUNTDOWN)) {
				c.s8(g_hotspotStateIdx + 1, (uint8_t)(c.g8(g_hotspotStateIdx + 1) - 1));
				if (c.g8(g_hotspotStateIdx + 1)) {
					say({0x2558}); // "Granit reinsten Wassers..."
				} else {
					c.s8(g_flags + flag::GAME_OVER, 1);
					c.s8(g_chapter, 4);
					say({0x2558}); // "Granit reinsten Wassers..."
				}
			} else {
				say({0x2558}); // "Granit reinsten Wassers..."
			}
			break;
		case 0x16: // Wand
			if (c.g8(g_flags + flag::ROOM0D_EXECUTION_COUNTDOWN)) {
				c.s8(g_hotspotStateIdx + 1, (uint8_t)(c.g8(g_hotspotStateIdx + 1) - 1));
				if (c.g8(g_hotspotStateIdx + 1)) {
					say({0x2573, 0x2588}); // "Ein echtes Bollwerk."
				} else {
					c.s8(g_flags + flag::GAME_OVER, 1);
					c.s8(g_chapter, 4);
					say({0x2573, 0x2588}); // "Ein echtes Bollwerk."
				}
			} else {
				say({0x2573, 0x2588}); // "Ein echtes Bollwerk."
			}
			break;
		case 0x17: // Pritsche
			if (c.g8(g_flags + flag::ROOM0D_EXECUTION_COUNTDOWN)) {
				c.s8(g_hotspotStateIdx + 1, (uint8_t)(c.g8(g_hotspotStateIdx + 1) - 1));
				if (c.g8(g_hotspotStateIdx + 1)) {
					say({0x259F}); // "Noch so eine ungemütliche Pritsche..."
				} else {
					c.s8(g_flags + flag::GAME_OVER, 1);
					c.s8(g_chapter, 4);
					say({0x259F}); // "Noch so eine ungemütliche Pritsche..."
				}
			} else {
				say({0x259F}); // "Noch so eine ungemütliche Pritsche..."
			}
			break;
		case 0x18: // Fenster
			if (c.g8(g_flags + flag::ROOM0D_EXECUTION_COUNTDOWN)) {
				c.s8(g_hotspotStateIdx + 1, (uint8_t)(c.g8(g_hotspotStateIdx + 1) - 1));
				if (c.g8(g_hotspotStateIdx + 1)) {
					say({0x25C5}); // "Freiheit, süße Freiheit..."
				} else {
					c.s8(g_flags + flag::GAME_OVER, 1);
					c.s8(g_chapter, 4);
					say({0x25C5}); // "Freiheit, süße Freiheit..."
				}
			} else {
				say({0x25C5}); // "Freiheit, süße Freiheit..."
			}
			break;
		default:
			if (c.g8(g_flags + flag::ROOM0D_EXECUTION_COUNTDOWN)) {
				c.s8(g_hotspotStateIdx + 1, (uint8_t)(c.g8(g_hotspotStateIdx + 1) - 1));
				if (c.g8(g_hotspotStateIdx + 1)) {
					defaultResponse(c);
				} else {
					c.s8(g_flags + flag::GAME_OVER, 1);
					c.s8(g_chapter, 4);
					defaultResponse(c);
				}
			} else {
				defaultResponse(c);
			}
		}
		break;
	case verb::USE:
		switch (act) {
		case 0x17: // Pritsche
			if (c.g8(g_flags + flag::ROOM0D_EXECUTION_COUNTDOWN)) {
				c.s8(g_hotspotStateIdx + 1, (uint8_t)(c.g8(g_hotspotStateIdx + 1) - 1));
				if (c.g8(g_hotspotStateIdx + 1)) {
					say({0x25E0}); // "Zum Schlafen habe ich keine Zeit..."
				} else {
					c.s8(g_flags + flag::GAME_OVER, 1);
					c.s8(g_chapter, 4);
					say({0x25E0}); // "Zum Schlafen habe ich keine Zeit..."
				}
			} else {
				say({0x25E0}); // "Zum Schlafen habe ich keine Zeit..."
			}
			break;
		default:
			if (c.g8(g_flags + flag::ROOM0D_EXECUTION_COUNTDOWN)) {
				c.s8(g_hotspotStateIdx + 1, (uint8_t)(c.g8(g_hotspotStateIdx + 1) - 1));
				if (c.g8(g_hotspotStateIdx + 1)) {
					defaultResponse(c);
				} else {
					c.s8(g_flags + flag::GAME_OVER, 1);
					c.s8(g_chapter, 4);
					defaultResponse(c);
				}
			} else {
				defaultResponse(c);
			}
		}
		break;
	case verb::PRESS:
		switch (act) {
		case 0x17: // Pritsche
			if (c.g8(g_flags + flag::ROOM0D_EXECUTION_COUNTDOWN)) {
				c.s8(g_hotspotStateIdx + 1, (uint8_t)(c.g8(g_hotspotStateIdx + 1) - 1));
				if (c.g8(g_hotspotStateIdx + 1)) {
					if (!c.g8(g_flags + flag::ROOM0D_BUNK_FOLDED_UP)) {
						c.s8(g_flags + flag::ROOM0D_BUNK_FOLDED_UP, 1);
						c.callFar(22, 0x72B4, Args().w(0x6).w(0x1).w(0x4).p(codeStr(c, SEG, 0x24E6)).w(0x4).w(0xA1).w(0x35EE).w(0x0).w(0x0).w(0x1C6).w(0x107).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnimWithObject
						c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x5).w(0x0).w(0x13).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2604)).w(0x17).w(0x1).w(0x1E3).w(0x107).w(0x243).w(0x146).w(0x1).w(0x1DA).w(0x15E).w(0x11)); // DefineHotspot "Pritsche"
						c.callFar(22, 0x941C, Args().w(0x1).w(0x3).w(0xC).w(0x0).w(0x0)); // SetHotspotState
					}
				} else {
					c.s8(g_flags + flag::GAME_OVER, 1);
					c.s8(g_chapter, 4);
					if (!c.g8(g_flags + flag::ROOM0D_BUNK_FOLDED_UP)) {
						c.s8(g_flags + flag::ROOM0D_BUNK_FOLDED_UP, 1);
						c.callFar(22, 0x72B4, Args().w(0x6).w(0x1).w(0x4).p(codeStr(c, SEG, 0x24E6)).w(0x4).w(0xA1).w(0x35EE).w(0x0).w(0x0).w(0x1C6).w(0x107).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnimWithObject
						c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x5).w(0x0).w(0x13).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2604)).w(0x17).w(0x1).w(0x1E3).w(0x107).w(0x243).w(0x146).w(0x1).w(0x1DA).w(0x15E).w(0x11)); // DefineHotspot "Pritsche"
						c.callFar(22, 0x941C, Args().w(0x1).w(0x3).w(0xC).w(0x0).w(0x0)); // SetHotspotState
					}
				}
			} else {
				if (!c.g8(g_flags + flag::ROOM0D_BUNK_FOLDED_UP)) {
					c.s8(g_flags + flag::ROOM0D_BUNK_FOLDED_UP, 1);
					c.callFar(22, 0x72B4, Args().w(0x6).w(0x1).w(0x4).p(codeStr(c, SEG, 0x24E6)).w(0x4).w(0xA1).w(0x35EE).w(0x0).w(0x0).w(0x1C6).w(0x107).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnimWithObject
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x5).w(0x0).w(0x13).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2604)).w(0x17).w(0x1).w(0x1E3).w(0x107).w(0x243).w(0x146).w(0x1).w(0x1DA).w(0x15E).w(0x11)); // DefineHotspot "Pritsche"
					c.callFar(22, 0x941C, Args().w(0x1).w(0x3).w(0xC).w(0x0).w(0x0)); // SetHotspotState
				}
			}
			break;
		default:
			if (c.g8(g_flags + flag::ROOM0D_EXECUTION_COUNTDOWN)) {
				c.s8(g_hotspotStateIdx + 1, (uint8_t)(c.g8(g_hotspotStateIdx + 1) - 1));
				if (c.g8(g_hotspotStateIdx + 1)) {
					defaultResponse(c);
				} else {
					c.s8(g_flags + flag::GAME_OVER, 1);
					c.s8(g_chapter, 4);
					defaultResponse(c);
				}
			} else {
				defaultResponse(c);
			}
		}
		break;
	case verb::SMASH:
		switch (act) {
		case 0x13: // Zellentür
			if (c.g8(g_flags + flag::ROOM0D_EXECUTION_COUNTDOWN)) {
				c.s8(g_hotspotStateIdx + 1, (uint8_t)(c.g8(g_hotspotStateIdx + 1) - 1));
				if (c.g8(g_hotspotStateIdx + 1)) {
					if (c.g8(g_flags + flag::CELL102_DOOR_CLOSED)) {
						say({0x260D, 0x261B}); // "Lieber nicht."
					}
				} else {
					c.s8(g_flags + flag::GAME_OVER, 1);
					c.s8(g_chapter, 4);
					if (c.g8(g_flags + flag::CELL102_DOOR_CLOSED)) {
						say({0x260D, 0x261B}); // "Lieber nicht."
					}
				}
			} else {
				if (c.g8(g_flags + flag::CELL102_DOOR_CLOSED)) {
					say({0x260D, 0x261B}); // "Lieber nicht."
				}
			}
			break;
		default:
			if (c.g8(g_flags + flag::ROOM0D_EXECUTION_COUNTDOWN)) {
				c.s8(g_hotspotStateIdx + 1, (uint8_t)(c.g8(g_hotspotStateIdx + 1) - 1));
				if (c.g8(g_hotspotStateIdx + 1)) {
					defaultResponse(c);
				} else {
					c.s8(g_flags + flag::GAME_OVER, 1);
					c.s8(g_chapter, 4);
					defaultResponse(c);
				}
			} else {
				defaultResponse(c);
			}
		}
		break;
	case verb::CLOSE:
		switch (act) {
		case 0x13: // Zellentür
			if (c.g8(g_flags + flag::ROOM0D_EXECUTION_COUNTDOWN)) {
				c.s8(g_hotspotStateIdx + 1, (uint8_t)(c.g8(g_hotspotStateIdx + 1) - 1));
				if (c.g8(g_hotspotStateIdx + 1)) {
					c.callFar(22, 0x72B4, Args().w(0x6).w(0x2).w(0x4).p(codeStr(c, SEG, 0x24E6)).w(0x5).w(0xA3).w(0x5DDA).w(0x0).w(0x0).w(0x120).w(0xAA).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnimWithObject
					c.s8(g_flags + flag::CELL102_DOOR_CLOSED, 1);
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x12).w(0x5).w(0xA).w(0x1).w(0x1F).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x263D)).w(0x13).w(0x1).w(0x122).w(0xAC).w(0x15E).w(0x12B).w(0x1).w(0x13D).w(0x12E).w(0x77)); // DefineHotspot "Zellentür"
					c.callFar(22, 0x941C, Args().w(0x1).w(0x2).w(0x6).w(0x0).w(0x0)); // SetHotspotState
				} else {
					c.s8(g_flags + flag::GAME_OVER, 1);
					c.s8(g_chapter, 4);
					c.callFar(22, 0x72B4, Args().w(0x6).w(0x2).w(0x4).p(codeStr(c, SEG, 0x24E6)).w(0x5).w(0xA3).w(0x5DDA).w(0x0).w(0x0).w(0x120).w(0xAA).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnimWithObject
					c.s8(g_flags + flag::CELL102_DOOR_CLOSED, 1);
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x12).w(0x5).w(0xA).w(0x1).w(0x1F).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x263D)).w(0x13).w(0x1).w(0x122).w(0xAC).w(0x15E).w(0x12B).w(0x1).w(0x13D).w(0x12E).w(0x77)); // DefineHotspot "Zellentür"
					c.callFar(22, 0x941C, Args().w(0x1).w(0x2).w(0x6).w(0x0).w(0x0)); // SetHotspotState
				}
			} else {
				c.callFar(22, 0x72B4, Args().w(0x6).w(0x2).w(0x4).p(codeStr(c, SEG, 0x24E6)).w(0x5).w(0xA3).w(0x5DDA).w(0x0).w(0x0).w(0x120).w(0xAA).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnimWithObject
				c.s8(g_flags + flag::CELL102_DOOR_CLOSED, 1);
				c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x12).w(0x5).w(0xA).w(0x1).w(0x1F).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x263D)).w(0x13).w(0x1).w(0x122).w(0xAC).w(0x15E).w(0x12B).w(0x1).w(0x13D).w(0x12E).w(0x77)); // DefineHotspot "Zellentür"
				c.callFar(22, 0x941C, Args().w(0x1).w(0x2).w(0x6).w(0x0).w(0x0)); // SetHotspotState
			}
			break;
		default:
			if (c.g8(g_flags + flag::ROOM0D_EXECUTION_COUNTDOWN)) {
				c.s8(g_hotspotStateIdx + 1, (uint8_t)(c.g8(g_hotspotStateIdx + 1) - 1));
				if (!c.g8(g_hotspotStateIdx + 1)) {
					c.s8(g_flags + flag::GAME_OVER, 1);
					c.s8(g_chapter, 4);
				}
			}
		}
		break;
	case verb::PULL:
		switch (act) {
		case 0x17: // Pritsche
			if (c.g8(g_flags + flag::ROOM0D_EXECUTION_COUNTDOWN)) {
				c.s8(g_hotspotStateIdx + 1, (uint8_t)(c.g8(g_hotspotStateIdx + 1) - 1));
				if (c.g8(g_hotspotStateIdx + 1)) {
					if (c.g8(g_flags + flag::ROOM0D_BUNK_FOLDED_UP)) {
						c.s8(g_flags + flag::ROOM0D_BUNK_FOLDED_UP, 0);
						c.callFar(22, 0x72B4, Args().w(0x6).w(0x2).w(0x3).p(codeStr(c, SEG, 0x24E6)).w(0x5).w(0xA1).w(0x35EE).w(0x0).w(0x0).w(0x1C6).w(0x107).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnimWithObject
						c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x5).w(0x0).w(0x7).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2604)).w(0x17).w(0x1).w(0x1C8).w(0x126).w(0x244).w(0x14E).w(0x1).w(0x1DA).w(0x15E).w(0x11)); // DefineHotspot "Pritsche"
						c.callFar(22, 0x941C, Args().w(0x1).w(0x3).w(0xA).w(0x0).w(0x0)); // SetHotspotState
					}
				} else {
					c.s8(g_flags + flag::GAME_OVER, 1);
					c.s8(g_chapter, 4);
					if (c.g8(g_flags + flag::ROOM0D_BUNK_FOLDED_UP)) {
						c.s8(g_flags + flag::ROOM0D_BUNK_FOLDED_UP, 0);
						c.callFar(22, 0x72B4, Args().w(0x6).w(0x2).w(0x3).p(codeStr(c, SEG, 0x24E6)).w(0x5).w(0xA1).w(0x35EE).w(0x0).w(0x0).w(0x1C6).w(0x107).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnimWithObject
						c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x5).w(0x0).w(0x7).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2604)).w(0x17).w(0x1).w(0x1C8).w(0x126).w(0x244).w(0x14E).w(0x1).w(0x1DA).w(0x15E).w(0x11)); // DefineHotspot "Pritsche"
						c.callFar(22, 0x941C, Args().w(0x1).w(0x3).w(0xA).w(0x0).w(0x0)); // SetHotspotState
					}
				}
			} else {
				if (c.g8(g_flags + flag::ROOM0D_BUNK_FOLDED_UP)) {
					c.s8(g_flags + flag::ROOM0D_BUNK_FOLDED_UP, 0);
					c.callFar(22, 0x72B4, Args().w(0x6).w(0x2).w(0x3).p(codeStr(c, SEG, 0x24E6)).w(0x5).w(0xA1).w(0x35EE).w(0x0).w(0x0).w(0x1C6).w(0x107).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnimWithObject
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x5).w(0x0).w(0x7).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2604)).w(0x17).w(0x1).w(0x1C8).w(0x126).w(0x244).w(0x14E).w(0x1).w(0x1DA).w(0x15E).w(0x11)); // DefineHotspot "Pritsche"
					c.callFar(22, 0x941C, Args().w(0x1).w(0x3).w(0xA).w(0x0).w(0x0)); // SetHotspotState
				}
			}
			break;
		default:
			if (c.g8(g_flags + flag::ROOM0D_EXECUTION_COUNTDOWN)) {
				c.s8(g_hotspotStateIdx + 1, (uint8_t)(c.g8(g_hotspotStateIdx + 1) - 1));
				if (c.g8(g_hotspotStateIdx + 1)) {
					defaultResponse(c);
				} else {
					c.s8(g_flags + flag::GAME_OVER, 1);
					c.s8(g_chapter, 4);
					defaultResponse(c);
				}
			} else {
				defaultResponse(c);
			}
		}
		break;
	case verb::DESTROY:
		switch (act) {
		case 0x14: // Wand
		case 0x15: // Wand
		case 0x16: // Wand
			if (c.g8(g_flags + flag::ROOM0D_EXECUTION_COUNTDOWN)) {
				c.s8(g_hotspotStateIdx + 1, (uint8_t)(c.g8(g_hotspotStateIdx + 1) - 1));
				if (c.g8(g_hotspotStateIdx + 1)) {
					say({0x2647, 0x2675}); // "Dazu bräuchte man mindestens einen Zerstörer."
				} else {
					c.s8(g_flags + flag::GAME_OVER, 1);
					c.s8(g_chapter, 4);
					say({0x2647, 0x2675}); // "Dazu bräuchte man mindestens einen Zerstörer."
				}
			} else {
				say({0x2647, 0x2675}); // "Dazu bräuchte man mindestens einen Zerstörer."
			}
			break;
		default:
			if (c.g8(g_flags + flag::ROOM0D_EXECUTION_COUNTDOWN)) {
				c.s8(g_hotspotStateIdx + 1, (uint8_t)(c.g8(g_hotspotStateIdx + 1) - 1));
				if (c.g8(g_hotspotStateIdx + 1)) {
					defaultResponse(c);
				} else {
					c.s8(g_flags + flag::GAME_OVER, 1);
					c.s8(g_chapter, 4);
					defaultResponse(c);
				}
			} else {
				defaultResponse(c);
			}
		}
		break;
	case verb::ANNIHILATE:
		switch (act) {
		case 0x14: // Wand
		case 0x15: // Wand
		case 0x16: // Wand
			if (c.g8(g_flags + flag::ROOM0D_EXECUTION_COUNTDOWN)) {
				c.s8(g_hotspotStateIdx + 1, (uint8_t)(c.g8(g_hotspotStateIdx + 1) - 1));
				if (c.g8(g_hotspotStateIdx + 1)) {
					say({0x269C, 0x26B7}); // "Wie ging das gleich wieder"
				} else {
					c.s8(g_flags + flag::GAME_OVER, 1);
					c.s8(g_chapter, 4);
					say({0x269C, 0x26B7}); // "Wie ging das gleich wieder"
				}
			} else {
				say({0x269C, 0x26B7}); // "Wie ging das gleich wieder"
			}
			break;
		default:
			if (c.g8(g_flags + flag::ROOM0D_EXECUTION_COUNTDOWN)) {
				c.s8(g_hotspotStateIdx + 1, (uint8_t)(c.g8(g_hotspotStateIdx + 1) - 1));
				if (c.g8(g_hotspotStateIdx + 1)) {
					defaultResponse(c);
				} else {
					c.s8(g_flags + flag::GAME_OVER, 1);
					c.s8(g_chapter, 4);
					defaultResponse(c);
				}
			} else {
				defaultResponse(c);
			}
		}
		break;
	case verb::TEAR:
		switch (act) {
		case 0x14: // Wand
		case 0x15: // Wand
		case 0x16: // Wand
			if (c.g8(g_flags + flag::ROOM0D_EXECUTION_COUNTDOWN)) {
				c.s8(g_hotspotStateIdx + 1, (uint8_t)(c.g8(g_hotspotStateIdx + 1) - 1));
				if (c.g8(g_hotspotStateIdx + 1)) {
					say({0x26CE, 0x26DB, 0x26F7}); // "Ähem.. also:"
				} else {
					c.s8(g_flags + flag::GAME_OVER, 1);
					c.s8(g_chapter, 4);
					say({0x26CE, 0x26DB, 0x26F7}); // "Ähem.. also:"
				}
			} else {
				say({0x26CE, 0x26DB, 0x26F7}); // "Ähem.. also:"
			}
			break;
		default:
			if (c.g8(g_flags + flag::ROOM0D_EXECUTION_COUNTDOWN)) {
				c.s8(g_hotspotStateIdx + 1, (uint8_t)(c.g8(g_hotspotStateIdx + 1) - 1));
				if (c.g8(g_hotspotStateIdx + 1)) {
					defaultResponse(c);
				} else {
					c.s8(g_flags + flag::GAME_OVER, 1);
					c.s8(g_chapter, 4);
					defaultResponse(c);
				}
			} else {
				defaultResponse(c);
			}
		}
		break;
	case verb::KNOCK_2:
		switch (act) {
		case 0x13: // Zellentür
			if (c.g8(g_flags + flag::ROOM0D_EXECUTION_COUNTDOWN)) {
				c.s8(g_hotspotStateIdx + 1, (uint8_t)(c.g8(g_hotspotStateIdx + 1) - 1));
				if (c.g8(g_hotspotStateIdx + 1)) {
					if (c.g8(g_flags + flag::CELL102_DOOR_CLOSED)) {
						c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x24E6)).w(0x9).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
						c.callFar(22, 0x941C, Args().w(0x1).w(0x4).w(0x1).w(0x0).w(0x0)); // SetHotspotState
						c.callFar(22, 0x941C, Args().w(0x2).w(0x4).w(0x6).w(0x0).w(0x0)); // SetHotspotState
						say({0x2718}); // "Niemand zuhause...?"
					}
				} else {
					c.s8(g_flags + flag::GAME_OVER, 1);
					c.s8(g_chapter, 4);
					if (c.g8(g_flags + flag::CELL102_DOOR_CLOSED)) {
						c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x24E6)).w(0x9).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
						c.callFar(22, 0x941C, Args().w(0x1).w(0x4).w(0x1).w(0x0).w(0x0)); // SetHotspotState
						c.callFar(22, 0x941C, Args().w(0x2).w(0x4).w(0x6).w(0x0).w(0x0)); // SetHotspotState
						say({0x2718}); // "Niemand zuhause...?"
					}
				}
			} else {
				if (c.g8(g_flags + flag::CELL102_DOOR_CLOSED)) {
					c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x24E6)).w(0x9).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
					c.callFar(22, 0x941C, Args().w(0x1).w(0x4).w(0x1).w(0x0).w(0x0)); // SetHotspotState
					c.callFar(22, 0x941C, Args().w(0x2).w(0x4).w(0x6).w(0x0).w(0x0)); // SetHotspotState
					say({0x2718}); // "Niemand zuhause...?"
				}
			}
			break;
		case 0x14: // Wand
			if (c.g8(g_flags + flag::ROOM0D_EXECUTION_COUNTDOWN)) {
				c.s8(g_hotspotStateIdx + 1, (uint8_t)(c.g8(g_hotspotStateIdx + 1) - 1));
				if (c.g8(g_hotspotStateIdx + 1)) {
					c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x24E6)).w(0x8).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
					c.callFar(22, 0x941C, Args().w(0x1).w(0x5).w(0x4).w(0x0).w(0x0)); // SetHotspotState
					c.callFar(22, 0x941C, Args().w(0x2).w(0x5).w(0xB).w(0x0).w(0x0)); // SetHotspotState
					say({0x272C}); // "Hört sich ziemlich solide an."
				} else {
					c.s8(g_flags + flag::GAME_OVER, 1);
					c.s8(g_chapter, 4);
					c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x24E6)).w(0x8).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
					c.callFar(22, 0x941C, Args().w(0x1).w(0x5).w(0x4).w(0x0).w(0x0)); // SetHotspotState
					c.callFar(22, 0x941C, Args().w(0x2).w(0x5).w(0xB).w(0x0).w(0x0)); // SetHotspotState
					say({0x272C}); // "Hört sich ziemlich solide an."
				}
			} else {
				c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x24E6)).w(0x8).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
				c.callFar(22, 0x941C, Args().w(0x1).w(0x5).w(0x4).w(0x0).w(0x0)); // SetHotspotState
				c.callFar(22, 0x941C, Args().w(0x2).w(0x5).w(0xB).w(0x0).w(0x0)); // SetHotspotState
				say({0x272C}); // "Hört sich ziemlich solide an."
			}
			break;
		case 0x15: // Wand
			if (c.g8(g_flags + flag::ROOM0D_EXECUTION_COUNTDOWN)) {
				c.s8(g_hotspotStateIdx + 1, (uint8_t)(c.g8(g_hotspotStateIdx + 1) - 1));
				if (c.g8(g_hotspotStateIdx + 1)) {
					c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x24E6)).w(0x8).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
					c.callFar(22, 0x941C, Args().w(0x1).w(0x5).w(0x4).w(0x0).w(0x0)); // SetHotspotState
					c.callFar(22, 0x941C, Args().w(0x2).w(0x5).w(0xB).w(0x0).w(0x0)); // SetHotspotState
					say({0x274A}); // "Hallooo...? Jemand zuhause ?"
				} else {
					c.s8(g_flags + flag::GAME_OVER, 1);
					c.s8(g_chapter, 4);
					c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x24E6)).w(0x8).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
					c.callFar(22, 0x941C, Args().w(0x1).w(0x5).w(0x4).w(0x0).w(0x0)); // SetHotspotState
					c.callFar(22, 0x941C, Args().w(0x2).w(0x5).w(0xB).w(0x0).w(0x0)); // SetHotspotState
					say({0x274A}); // "Hallooo...? Jemand zuhause ?"
				}
			} else {
				c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x24E6)).w(0x8).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
				c.callFar(22, 0x941C, Args().w(0x1).w(0x5).w(0x4).w(0x0).w(0x0)); // SetHotspotState
				c.callFar(22, 0x941C, Args().w(0x2).w(0x5).w(0xB).w(0x0).w(0x0)); // SetHotspotState
				say({0x274A}); // "Hallooo...? Jemand zuhause ?"
			}
			break;
		case 0x16: // Wand
			if (c.g8(g_flags + flag::ROOM0D_EXECUTION_COUNTDOWN)) {
				c.s8(g_hotspotStateIdx + 1, (uint8_t)(c.g8(g_hotspotStateIdx + 1) - 1));
				if (c.g8(g_hotspotStateIdx + 1)) {
					c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x24E6)).w(0x9).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
					c.callFar(22, 0x941C, Args().w(0x1).w(0x5).w(0x1).w(0x0).w(0x0)); // SetHotspotState
					c.callFar(22, 0x941C, Args().w(0x2).w(0x5).w(0x6).w(0x0).w(0x0)); // SetHotspotState
					say({0x2767}); // "Eine Riesenwand. Dick und riesig..."
				} else {
					c.s8(g_flags + flag::GAME_OVER, 1);
					c.s8(g_chapter, 4);
					c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x24E6)).w(0x9).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
					c.callFar(22, 0x941C, Args().w(0x1).w(0x5).w(0x1).w(0x0).w(0x0)); // SetHotspotState
					c.callFar(22, 0x941C, Args().w(0x2).w(0x5).w(0x6).w(0x0).w(0x0)); // SetHotspotState
					say({0x2767}); // "Eine Riesenwand. Dick und riesig..."
				}
			} else {
				c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x24E6)).w(0x9).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
				c.callFar(22, 0x941C, Args().w(0x1).w(0x5).w(0x1).w(0x0).w(0x0)); // SetHotspotState
				c.callFar(22, 0x941C, Args().w(0x2).w(0x5).w(0x6).w(0x0).w(0x0)); // SetHotspotState
				say({0x2767}); // "Eine Riesenwand. Dick und riesig..."
			}
			break;
		default:
			if (c.g8(g_flags + flag::ROOM0D_EXECUTION_COUNTDOWN)) {
				c.s8(g_hotspotStateIdx + 1, (uint8_t)(c.g8(g_hotspotStateIdx + 1) - 1));
				if (c.g8(g_hotspotStateIdx + 1)) {
					defaultResponse(c);
				} else {
					c.s8(g_flags + flag::GAME_OVER, 1);
					c.s8(g_chapter, 4);
					defaultResponse(c);
				}
			} else {
				defaultResponse(c);
			}
		}
		break;
	case verb::WALK:
		switch (act) {
		case 0x13: // Zellentür
			if (c.g8(g_flags + flag::ROOM0D_EXECUTION_COUNTDOWN)) {
				if (c.g8(g_hotspotStateIdx + 1)) {
					if (!c.g8(g_flags + flag::CELL102_DOOR_CLOSED)) {
						c.s8(g_leaveRoom, 1);
						c.s8(g_room, room::R0B_PRISON_CORRIDOR_FRONT);
					}
				} else {
					c.s8(g_flags + flag::GAME_OVER, 1);
					c.s8(g_chapter, 4);
					if (!c.g8(g_flags + flag::CELL102_DOOR_CLOSED)) {
						c.s8(g_leaveRoom, 1);
						c.s8(g_room, room::R0B_PRISON_CORRIDOR_FRONT);
					}
				}
			} else {
				if (!c.g8(g_flags + flag::CELL102_DOOR_CLOSED)) {
					c.s8(g_leaveRoom, 1);
					c.s8(g_room, room::R0B_PRISON_CORRIDOR_FRONT);
				}
			}
			break;
		default:
			if (c.g8(g_flags + flag::ROOM0D_EXECUTION_COUNTDOWN)) {
				if (!c.g8(g_hotspotStateIdx + 1)) {
					c.s8(g_flags + flag::GAME_OVER, 1);
					c.s8(g_chapter, 4);
				}
			}
		}
		break;
	case verb::onItem(verb::USE_WITH):
		switch (act) {
		case 0x45F: // Hauptschlüssel + Zellentür
		case 0x1337: // roter Schlüssel + Zellentür
			if (c.g8(g_flags + flag::ROOM0D_EXECUTION_COUNTDOWN)) {
				c.s8(g_hotspotStateIdx + 1, (uint8_t)(c.g8(g_hotspotStateIdx + 1) - 1));
				if (c.g8(g_hotspotStateIdx + 1)) {
					if (c.g8(g_flags + flag::CELL102_DOOR_CLOSED)) {
						say({0x2801, 0x280A}); // "Soooo..."
						c.callFar(22, 0x72B4, Args().w(0x6).w(0x1).w(0x5).p(codeStr(c, SEG, 0x24E6)).w(0x5).w(0xA3).w(0x5DDA).w(0x0).w(0x0).w(0x120).w(0xAA).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnimWithObject
						c.s8(g_flags + flag::CELL102_DOOR_CLOSED, 0);
						c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0xC).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x263D)).w(0x13).w(0x1).w(0x122).w(0xAC).w(0x15E).w(0x12B).w(0x1).w(0x13D).w(0x12E).w(0x77)); // DefineHotspot "Zellentür"
						c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x7).w(0x0).w(0x0)); // SetHotspotState
					} else {
						say({0x282E}); // "Offene Türen aufschließen ? Nein soweit bin ich noch nicht."
					}
				} else {
					c.s8(g_flags + flag::GAME_OVER, 1);
					c.s8(g_chapter, 4);
					if (c.g8(g_flags + flag::CELL102_DOOR_CLOSED)) {
						say({0x2801, 0x280A}); // "Soooo..."
						c.callFar(22, 0x72B4, Args().w(0x6).w(0x1).w(0x5).p(codeStr(c, SEG, 0x24E6)).w(0x5).w(0xA3).w(0x5DDA).w(0x0).w(0x0).w(0x120).w(0xAA).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnimWithObject
						c.s8(g_flags + flag::CELL102_DOOR_CLOSED, 0);
						c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0xC).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x263D)).w(0x13).w(0x1).w(0x122).w(0xAC).w(0x15E).w(0x12B).w(0x1).w(0x13D).w(0x12E).w(0x77)); // DefineHotspot "Zellentür"
						c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x7).w(0x0).w(0x0)); // SetHotspotState
					} else {
						say({0x282E}); // "Offene Türen aufschließen ? Nein soweit bin ich noch nicht."
					}
				}
			} else {
				if (c.g8(g_flags + flag::CELL102_DOOR_CLOSED)) {
					say({0x2801, 0x280A}); // "Soooo..."
					c.callFar(22, 0x72B4, Args().w(0x6).w(0x1).w(0x5).p(codeStr(c, SEG, 0x24E6)).w(0x5).w(0xA3).w(0x5DDA).w(0x0).w(0x0).w(0x120).w(0xAA).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnimWithObject
					c.s8(g_flags + flag::CELL102_DOOR_CLOSED, 0);
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0xC).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x263D)).w(0x13).w(0x1).w(0x122).w(0xAC).w(0x15E).w(0x12B).w(0x1).w(0x13D).w(0x12E).w(0x77)); // DefineHotspot "Zellentür"
					c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x7).w(0x0).w(0x0)); // SetHotspotState
				} else {
					say({0x282E}); // "Offene Türen aufschließen ? Nein soweit bin ich noch nicht."
				}
			}
			break;
		case 0x526: // Blechnapf + Boden
			if (c.g8(g_flags + flag::ROOM0D_EXECUTION_COUNTDOWN)) {
				c.s8(g_hotspotStateIdx + 1, (uint8_t)(c.g8(g_hotspotStateIdx + 1) - 1));
				if (c.g8(g_hotspotStateIdx + 1)) {
					say({0x27B6, 0x27D4}); // "Der Boden ist hier steinhart."
				} else {
					c.s8(g_flags + flag::GAME_OVER, 1);
					c.s8(g_chapter, 4);
					say({0x27B6, 0x27D4}); // "Der Boden ist hier steinhart."
				}
			} else {
				say({0x27B6, 0x27D4}); // "Der Boden ist hier steinhart."
			}
			break;
		case 0x126F: // weißer Schlüssel + Zellentür
		case 0x12D3: // grüner Schlüssel + Zellentür
		case 0x139B: // gelber Schlüssel + Zellentür
		case 0x13FF: // schwarzer Schlüssel + Zellentür
		case 0x1463: // oranger Schlüssel + Zellentür
		case 0x14C7: // brauner Schlüssel + Zellentür
		case 0x152B: // blauer Schlüssel + Zellentür
		case 0x158F: // grauer Schlüssel + Zellentür
			if (c.g8(g_flags + flag::ROOM0D_EXECUTION_COUNTDOWN)) {
				c.s8(g_hotspotStateIdx + 1, (uint8_t)(c.g8(g_hotspotStateIdx + 1) - 1));
				if (c.g8(g_hotspotStateIdx + 1)) {
					c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x24E6)).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
					say({0x278B}); // "Hm. Dieser Schlüssel passt offenbar nicht."
				} else {
					c.s8(g_flags + flag::GAME_OVER, 1);
					c.s8(g_chapter, 4);
					c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x24E6)).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
					say({0x278B}); // "Hm. Dieser Schlüssel passt offenbar nicht."
				}
			} else {
				c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x24E6)).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
				say({0x278B}); // "Hm. Dieser Schlüssel passt offenbar nicht."
			}
			break;
		default:
			if (c.g8(g_flags + flag::ROOM0D_EXECUTION_COUNTDOWN)) {
				c.s8(g_hotspotStateIdx + 1, (uint8_t)(c.g8(g_hotspotStateIdx + 1) - 1));
				if (c.g8(g_hotspotStateIdx + 1)) {
					defaultResponse(c);
				} else {
					c.s8(g_flags + flag::GAME_OVER, 1);
					c.s8(g_chapter, 4);
					defaultResponse(c);
				}
			} else {
				defaultResponse(c);
			}
		}
		break;
	default:
		if (c.g8(g_flags + flag::ROOM0D_EXECUTION_COUNTDOWN)) {
			c.s8(g_hotspotStateIdx + 1, (uint8_t)(c.g8(g_hotspotStateIdx + 1) - 1));
			if (c.g8(g_hotspotStateIdx + 1)) {
				defaultResponse(c);
			} else {
				c.s8(g_flags + flag::GAME_OVER, 1);
				c.s8(g_chapter, 4);
				defaultResponse(c);
			}
		} else {
			defaultResponse(c);
		}
	}
}
// procedure Room0EAction   (11:1BE4), derived by tools/derive_room.py
void Room0EAction(Ctx &c) {
	constexpr int SEG = 11;
	auto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x1813, l); };
	uint16_t verb = c.g16(g_verb), act = c.g16(g_action);
	switch (verb) {
	case verb::EXAMINE:
		switch (act) {
		case 0x12: // Boden
			say({0x17E2, 0x17F5}); // "Gestampfte Erde..."
			break;
		case 0x13: // Zellentür
			say({0x1814}); // "Solide Handwerksarbeit..."
			break;
		case 0x14: // Wand
			say({0x182E, 0x184E}); // "Solide Wand - ob man wenigstens"
			break;
		case 0x15: // Wand
			say({0x1865}); // "Bester Höhlenwelt-Fels..."
			break;
		case 0x16: // Wand
			say({0x187F, 0x1899}); // "Wer hier mal festsitzt..."
			break;
		case 0x17: // Pritsche
			say({0x18B8}); // "Die Pritschen sind hier alle gleich."
			break;
		case 0x18: // noch mehr Boden
			say({0x18DD}); // "Hm... was ist denn da los...?"
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::USE:
		switch (act) {
		case 0x17: // Pritsche
			say({0x18FB}); // "Nein, Nein. Ich bin überhaupt nicht müde."
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::PRESS:
		switch (act) {
		case 0x17: // Pritsche
			if (!c.g8(g_flags + flag::ROOM0E_BUNK_FOLDED_UP)) {
				c.s8(g_flags + flag::ROOM0E_BUNK_FOLDED_UP, 1);
				c.callFar(22, 0x72B4, Args().w(0x6).w(0x1).w(0x4).p(codeStr(c, SEG, 0x1813)).w(0x4).w(0xA0).w(0xD0D4).w(0x0).w(0x0).w(0x3A).w(0x107).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnimWithObject
				c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x5).w(0x0).w(0x13).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x1925)).w(0x17).w(0x1).w(0x3C).w(0x108).w(0x9C).w(0x149).w(0x1).w(0xA3).w(0x158).w(0x55)); // DefineHotspot "Pritsche"
				if (c.g8(g_flags + flag::ROOM0E_SECRET_PASSAGE_DUG)) {
					c.s8(g_flags + flag::ROOM0E_SECRET_PASSAGE_VISIBLE, 1);
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x192E)).w(0x18).w(0x1).w(0x77).w(0x13A).w(0xAC).w(0x160).w(c.g8(g_flags + flag::ROOM0E_FLOOR_PATCH_VISIBLE)).w(0xBA).w(0x158).w(0x44)); // DefineHotspot "noch mehr Boden"
					c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x193E)).w(0x19).w(0x1).w(0x9E).w(0x145).w(0xE1).w(0x158).w(c.g8(g_flags + flag::ROOM0E_SECRET_PASSAGE_VISIBLE)).w(0xCB).w(0x158).w(0x77)); // DefineHotspot "Geheimgang"
					c.callFar(22, 0x941C, Args().w(0x1).w(0x3).w(0xC).w(0x0).w(0x0)); // SetHotspotState
				} else {
					c.s8(g_flags + flag::ROOM0E_FLOOR_PATCH_VISIBLE, 1);
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x192E)).w(0x18).w(0x1).w(0x77).w(0x13A).w(0xAC).w(0x160).w(c.g8(g_flags + flag::ROOM0E_FLOOR_PATCH_VISIBLE)).w(0xBA).w(0x158).w(0x44)); // DefineHotspot "noch mehr Boden"
					c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x193E)).w(0x19).w(0x1).w(0x9E).w(0x145).w(0xE1).w(0x158).w(c.g8(g_flags + flag::ROOM0E_SECRET_PASSAGE_VISIBLE)).w(0xCB).w(0x158).w(0x77)); // DefineHotspot "Geheimgang"
					c.callFar(22, 0x941C, Args().w(0x1).w(0x3).w(0xC).w(0x0).w(0x0)); // SetHotspotState
				}
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::SMASH:
		switch (act) {
		case 0x13: // Zellentür
			if (c.g8(g_flags + flag::CELL103_DOOR_CLOSED)) {
				say({0x1949, 0x1957}); // "Lieber nicht."
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::CLOSE:
		switch (act) {
		case 0x13: // Zellentür
			c.callFar(22, 0x72B4, Args().w(0x6).w(0x2).w(0x4).p(codeStr(c, SEG, 0x1813)).w(0x5).w(0xA2).w(0xBEFA).w(0x0).w(0x0).w(0x16F).w(0xAA).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnimWithObject
			c.s8(g_flags + flag::CELL103_DOOR_CLOSED, 1);
			c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x12).w(0x5).w(0xA).w(0x1).w(0x1F).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x1979)).w(0x13).w(0x1).w(0x173).w(0xB8).w(0x1AB).w(0x129).w(0x1).w(0x18F).w(0x131).w(0x77)); // DefineHotspot "Zellentür"
			c.callFar(22, 0x941C, Args().w(0x1).w(0x2).w(0x6).w(0x0).w(0x0)); // SetHotspotState
			break;
		}
		break;
	case verb::PULL:
		switch (act) {
		case 0x17: // Pritsche
			if (c.g8(g_flags + flag::ROOM0E_BUNK_FOLDED_UP)) {
				c.s8(g_flags + flag::ROOM0E_BUNK_FOLDED_UP, 0);
				c.callFar(22, 0x72B4, Args().w(0x6).w(0x2).w(0x3).p(codeStr(c, SEG, 0x1813)).w(0x5).w(0xA0).w(0xD0D4).w(0x0).w(0x0).w(0x3A).w(0x107).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnimWithObject
				c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x5).w(0x0).w(0x7).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x1925)).w(0x17).w(0x1).w(0x3E).w(0x129).w(0xAB).w(0x14B).w(0x1).w(0xA3).w(0x158).w(0x55)); // DefineHotspot "Pritsche"
				c.s8(g_flags + flag::ROOM0E_SECRET_PASSAGE_VISIBLE, 0);
				c.s8(g_flags + flag::ROOM0E_FLOOR_PATCH_VISIBLE, 0);
				c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x192E)).w(0x18).w(0x1).w(0x77).w(0x13A).w(0xAC).w(0x160).w(c.g8(g_flags + flag::ROOM0E_FLOOR_PATCH_VISIBLE)).w(0xBA).w(0x158).w(0x44)); // DefineHotspot "noch mehr Boden"
				c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x193E)).w(0x19).w(0x1).w(0x9E).w(0x145).w(0xE1).w(0x158).w(c.g8(g_flags + flag::ROOM0E_SECRET_PASSAGE_VISIBLE)).w(0xCB).w(0x158).w(0x77)); // DefineHotspot "Geheimgang"
				c.callFar(22, 0x941C, Args().w(0x1).w(0x3).w(0xA).w(0x0).w(0x0)); // SetHotspotState
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::DESTROY:
		switch (act) {
		case 0x14: // Wand
		case 0x15: // Wand
		case 0x16: // Wand
			say({0x1983, 0x19B1}); // "Dazu bräuchte man mindestens einen Zerstörer."
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::ANNIHILATE:
		switch (act) {
		case 0x14: // Wand
		case 0x15: // Wand
		case 0x16: // Wand
			say({0x19D8, 0x1A03}); // "Ich versuchs`s mal mit einem vernichtenden"
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::TEAR:
		switch (act) {
		case 0x14: // Wand
		case 0x15: // Wand
		case 0x16: // Wand
			say({0x1A29, 0x1A52, 0x1A7A}); // "Vom Aufreißen hab` ich schon mal gehört."
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::KNOCK_2:
		switch (act) {
		case 0x13: // Zellentür
			if (c.g8(g_flags + flag::CELL103_DOOR_CLOSED)) {
				c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x1813)).w(0x9).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
				c.callFar(22, 0x941C, Args().w(0x1).w(0x4).w(0x1).w(0x0).w(0x0)); // SetHotspotState
				c.callFar(22, 0x941C, Args().w(0x2).w(0x4).w(0x6).w(0x0).w(0x0)); // SetHotspotState
				say({0x1A8D}); // "Klopffestigkeit... 98 Oktan."
			}
			break;
		case 0x14: // Wand
			c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x1813)).w(0x8).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
			c.callFar(22, 0x941C, Args().w(0x1).w(0x5).w(0x4).w(0x0).w(0x0)); // SetHotspotState
			c.callFar(22, 0x941C, Args().w(0x2).w(0x5).w(0xB).w(0x0).w(0x0)); // SetHotspotState
			say({0x1AAA}); // "Klingt wie Fels."
			break;
		case 0x15: // Wand
			c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x1813)).w(0x8).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
			c.callFar(22, 0x941C, Args().w(0x1).w(0x5).w(0x4).w(0x0).w(0x0)); // SetHotspotState
			c.callFar(22, 0x941C, Args().w(0x2).w(0x5).w(0xB).w(0x0).w(0x0)); // SetHotspotState
			say({0x1ABB}); // "Wie kann man nur so zugemauert sein ?"
			break;
		case 0x16: // Wand
			c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x1813)).w(0x9).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
			c.callFar(22, 0x941C, Args().w(0x1).w(0x5).w(0x1).w(0x0).w(0x0)); // SetHotspotState
			c.callFar(22, 0x941C, Args().w(0x2).w(0x5).w(0x6).w(0x0).w(0x0)); // SetHotspotState
			say({0x1AE1}); // "Eine Riesenwand. Dick und riesig..."
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::WALK:
		switch (act) {
		case 0x13: // Zellentür
			if (!c.g8(g_flags + flag::CELL103_DOOR_CLOSED)) {
				c.s8(g_leaveRoom, 1);
				c.s8(g_room, room::R0B_PRISON_CORRIDOR_FRONT);
			}
			break;
		case 0x19: // Geheimgang
			c.callFar(22, 0x0003, Args().w(0x4F).w(0xAE).w(0x3DF).w(0xB83F).w(0x0).w(0x2).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
			c.s8(g_leaveRoom, 1);
			c.s8(g_room, room::R11_CELL_201);
			break;
		}
		break;
	case verb::onItem(verb::USE_WITH):
		switch (act) {
		case 0x45F: // Hauptschlüssel + Zellentür
		case 0x1337: // roter Schlüssel + Zellentür
			if (c.g8(g_flags + flag::CELL103_DOOR_CLOSED)) {
				say({0x1B7B, 0x1B84}); // "Pssst..."
				c.callFar(22, 0x72B4, Args().w(0x6).w(0x1).w(0x5).p(codeStr(c, SEG, 0x1813)).w(0x5).w(0xA2).w(0xBEFA).w(0x0).w(0x0).w(0x16F).w(0xAA).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnimWithObject
				c.s8(g_flags + flag::CELL103_DOOR_CLOSED, 0);
				c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0xC).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x1979)).w(0x13).w(0x1).w(0x173).w(0xB8).w(0x1AB).w(0x129).w(0x1).w(0x18F).w(0x131).w(0x77)); // DefineHotspot "Zellentür"
				c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x7).w(0x0).w(0x0)); // SetHotspotState
			} else {
				say({0x1BA8}); // "Offene Türen aufschließen ? Nein soweit bin ich noch nicht."
			}
			break;
		case 0x526: // Blechnapf + Boden
			say({0x1B05, 0x1B23}); // "Der Boden ist hier steinhart."
			break;
		case 0x52C: // Blechnapf + noch mehr Boden
			c.callFar(22, 0x0003, Args().w(0x0).w(0x0).w(0x39D).w(0x492F).w(0x0).w(0x2).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
			c.callFar(22, 0x941C, Args().w(0x1).w(0x6).w(0x64).w(0x0).w(0x0)); // SetHotspotState
			c.callFar(22, 0x941C, Args().w(0x2).w(0x7).w(0x78).w(0x0).w(0x0)); // SetHotspotState
			c.s8(g_flags + flag::ROOM0E_SECRET_PASSAGE_DUG, 1);
			c.s8(g_flags + flag::ROOM0E_SECRET_PASSAGE_VISIBLE, 1);
			c.s8(g_flags + flag::ROOM0E_HOLE_DUG_GFX, 1);
			c.s8(g_leaveRoom, 1);
			c.s8(g_room, room::R10_SECRET_PASSAGE);
			break;
		case 0x126F: // weißer Schlüssel + Zellentür
		case 0x12D3: // grüner Schlüssel + Zellentür
		case 0x139B: // gelber Schlüssel + Zellentür
		case 0x13FF: // schwarzer Schlüssel + Zellentür
		case 0x1463: // oranger Schlüssel + Zellentür
		case 0x14C7: // brauner Schlüssel + Zellentür
		case 0x152B: // blauer Schlüssel + Zellentür
		case 0x158F: // grauer Schlüssel + Zellentür
			c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x1813)).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
			say({0x1B50}); // "Hm. Dieser Schlüssel passt offenbar nicht."
			break;
		default:
			defaultResponse(c);
		}
		break;
	default:
		defaultResponse(c);
	}
}
// procedure Room10Action   (9:3D2B), derived by tools/derive_room.py
void Room10Action(Ctx &c) {
	constexpr int SEG = 9;
	auto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x3CB6, l); };
	uint16_t verb = c.g16(g_verb), act = c.g16(g_action);
	switch (verb) {
	case verb::EXAMINE:
		switch (act) {
		case 0x12: // Geheimgang
			say({0x3C85, 0x3CA7}); // "Ein uralter, geheimer Geheimgang."
			break;
		case 0x13: // Zelle 103
			say({0x3CB7}); // "Da geht`s zurück nach Zelle 103..."
			break;
		case 0x14: // Ende des Geheimgangs
			if (c.g8(g_flags + flag::SECRET_PASSAGE_TO_CELL201_KNOWN)) {
				say({0x3CDA}); // "Da geht`s nach Zelle 201."
			} else {
				say({0x3CF4, 0x3D0B}); // "Jetzt wird`s spannend."
			}
			break;
		}
		break;
	case verb::WALK:
		switch (act) {
		case 0x13: // Zelle 103
			c.callFar(22, 0x0003, Args().w(0x0).w(0x0).w(0x3A3).w(0x90DC).w(0x0).w(0x2).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
			c.s8(g_leaveRoom, 1);
			c.s8(g_room, room::R0E_CELL_103);
			break;
		case 0x14: // Ende des Geheimgangs
			c.callFar(22, 0x0003, Args().w(0x0).w(0x0).w(0x39E).w(0xE2B0).w(0x0).w(0x2).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
			c.s8(g_leaveRoom, 1);
			c.s8(g_room, room::R11_CELL_201);
			break;
		default:
			defaultResponse(c);
		}
		break;
	default:
		defaultResponse(c);
	}
}
// procedure Room11Action   (11:0A39), derived by tools/derive_room.py
void Room11Action(Ctx &c) {
	constexpr int SEG = 11;
	auto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x07F0, l); };
	uint16_t verb = c.g16(g_verb), act = c.g16(g_action);
	switch (verb) {
	case verb::EXAMINE:
		switch (act) {
		case 0x12: // Boden
			say({0x07BF, 0x07D2}); // "Gestampfte Erde..."
			break;
		case 0x13: // Zellentür
			say({0x07F1}); // "Solide Handwerksarbeit..."
			break;
		case 0x14: // Wand
			say({0x080B, 0x082B}); // "Solide Wand - ob man wenigstens"
			break;
		case 0x15: // Wand
			say({0x0842}); // "Bester Höhlenwelt-Fels..."
			break;
		case 0x16: // Wand
			say({0x085C, 0x0876}); // "Wer hier mal festsitzt..."
			break;
		case 0x17: // Pritsche
			say({0x0895}); // "Die Pritschen sind hier alle gleich."
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::USE:
		switch (act) {
		case 0x17: // Pritsche
			say({0x08BA}); // "Für ein Nickerchen fehlt mir leider die Zeit."
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::PRESS:
		switch (act) {
		case 0x17: // Pritsche
			if (!c.g8(g_flags + flag::ROOM11_BUNK_FOLDED_UP)) {
				c.s8(g_flags + flag::ROOM11_BUNK_FOLDED_UP, 1);
				c.callFar(22, 0x72B4, Args().w(0x6).w(0x1).w(0x4).p(codeStr(c, SEG, 0x07F0)).w(0x4).w(0xA1).w(0x35EE).w(0x0).w(0x0).w(0x1C6).w(0x108).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnimWithObject
				c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x5).w(0x0).w(0x13).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x08E8)).w(0x17).w(0x1).w(0x1E3).w(0x107).w(0x243).w(0x146).w(0x1).w(0x1DA).w(0x15E).w(0x11)); // DefineHotspot "Pritsche"
				c.callFar(22, 0x941C, Args().w(0x1).w(0x3).w(0xC).w(0x0).w(0x0)); // SetHotspotState
				c.s8(g_flags + flag::ROOM11_SECRET_PASSAGE_VISIBLE, 1);
				c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x08F1)).w(0x18).w(0x1).w(0x18D).w(0x13D).w(0x1DD).w(0x15F).w(c.g8(g_flags + flag::ROOM11_SECRET_PASSAGE_VISIBLE)).w(0x1A3).w(0x160).w(0xFF88)); // DefineHotspot "Geheimgang"
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::CLOSE:
		switch (act) {
		case 0x13: // Zellentür
			c.callFar(22, 0x72B4, Args().w(0x6).w(0x2).w(0x4).p(codeStr(c, SEG, 0x07F0)).w(0x5).w(0xA4).w(0x2475).w(0x0).w(0x0).w(0xC4).w(0xAA).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnimWithObject
			c.s8(g_flags + flag::CELL201_DOOR_CLOSED, 1);
			c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x12).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x08FC)).w(0x13).w(0x1).w(0xD3).w(0xAE).w(0x110).w(0x12B).w(0x1).w(0xEF).w(0x12E).w(0x77)); // DefineHotspot "Zellentür"
			c.callFar(22, 0x941C, Args().w(0x1).w(0x2).w(0x6).w(0x0).w(0x0)); // SetHotspotState
			break;
		}
		break;
	case verb::PULL:
		switch (act) {
		case 0x17: // Pritsche
			if (c.g8(g_flags + flag::ROOM11_BUNK_FOLDED_UP)) {
				c.s8(g_flags + flag::ROOM11_BUNK_FOLDED_UP, 0);
				c.callFar(22, 0x72B4, Args().w(0x6).w(0x2).w(0x3).p(codeStr(c, SEG, 0x07F0)).w(0x5).w(0xA1).w(0x35EE).w(0x0).w(0x0).w(0x1C6).w(0x108).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnimWithObject
				c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x5).w(0x0).w(0x7).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x08E8)).w(0x17).w(0x1).w(0x1C8).w(0x126).w(0x244).w(0x14E).w(0x1).w(0x1DA).w(0x15E).w(0x11)); // DefineHotspot "Pritsche"
				c.callFar(22, 0x941C, Args().w(0x1).w(0x3).w(0xA).w(0x0).w(0x0)); // SetHotspotState
				c.s8(g_flags + flag::ROOM11_SECRET_PASSAGE_VISIBLE, 0);
				c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x08F1)).w(0x18).w(0x1).w(0x18D).w(0x13D).w(0x1DD).w(0x15F).w(c.g8(g_flags + flag::ROOM11_SECRET_PASSAGE_VISIBLE)).w(0x1A3).w(0x160).w(0xFF88)); // DefineHotspot "Geheimgang"
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::KNOCK_2:
		switch (act) {
		case 0x14: // Wand
			c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x07F0)).w(0x8).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
			c.callFar(22, 0x941C, Args().w(0x1).w(0x4).w(0x4).w(0x0).w(0x0)); // SetHotspotState
			c.callFar(22, 0x941C, Args().w(0x2).w(0x4).w(0xB).w(0x0).w(0x0)); // SetHotspotState
			say({0x0906}); // "Aua. Ziemlich hart, das Zeug."
			break;
		case 0x15: // Wand
			c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x07F0)).w(0x8).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
			c.callFar(22, 0x941C, Args().w(0x1).w(0x4).w(0x4).w(0x0).w(0x0)); // SetHotspotState
			c.callFar(22, 0x941C, Args().w(0x2).w(0x4).w(0xB).w(0x0).w(0x0)); // SetHotspotState
			say({0x0924}); // "Hier führt auch kein Geheimgang weiter."
			break;
		case 0x16: // Wand
			c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x07F0)).w(0x9).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
			c.callFar(22, 0x941C, Args().w(0x1).w(0x4).w(0x1).w(0x0).w(0x0)); // SetHotspotState
			c.callFar(22, 0x941C, Args().w(0x2).w(0x4).w(0x6).w(0x0).w(0x0)); // SetHotspotState
			say({0x094C}); // "Nein. Alles kompakt."
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::WALK:
		switch (act) {
		case 0x13: // Zellentür
			if (!c.g8(g_flags + flag::CELL201_DOOR_CLOSED)) {
				if (c.g8(g_flags + flag::ROOM3C_REACHED)) {
					c.s8(g_leaveRoom, 1);
					c.s8(g_room, room::R0F_PRISON_CORRIDOR_GUARD);
				} else {
					c.s8(g_leaveRoom, 1);
					c.s8(g_room, room::R14_PRISON_CORRIDOR_REAR);
				}
			}
			break;
		case 0x18: // Geheimgang
			c.callFar(22, 0x0003, Args().w(0x162).w(0xC8).w(0x3E0).w(0xB3E2).w(0x0).w(0x2).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
			c.s8(g_leaveRoom, 1);
			c.s8(g_room, room::R0E_CELL_103);
			break;
		}
		break;
	case verb::onItem(verb::USE_WITH):
		switch (act) {
		case 0x45F: // Hauptschlüssel + Zellentür
		case 0x14C7: // brauner Schlüssel + Zellentür
			if (c.g8(g_flags + flag::CELL201_DOOR_CLOSED)) {
				say({0x09D7, 0x09E0}); // "Pssst..."
				c.callFar(22, 0x72B4, Args().w(0x6).w(0x1).w(0x5).p(codeStr(c, SEG, 0x07F0)).w(0x5).w(0xA4).w(0x2475).w(0x0).w(0x0).w(0xC4).w(0xAA).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnimWithObject
				c.s8(g_flags + flag::CELL201_DOOR_CLOSED, 0);
				c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0xC).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x08FC)).w(0x13).w(0x1).w(0xD3).w(0xAE).w(0x110).w(0x12B).w(0x1).w(0xEF).w(0x12E).w(0x77)); // DefineHotspot "Zellentür"
				c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x7).w(0x0).w(0x0)); // SetHotspotState
			} else {
				say({0x09FD}); // "Offene Türen aufschließen ? Nein soweit bin ich noch nicht."
			}
			break;
		case 0x526: // Blechnapf + Boden
			say({0x098C, 0x09AA}); // "Der Boden ist hier steinhart."
			break;
		case 0x126F: // weißer Schlüssel + Zellentür
		case 0x12D3: // grüner Schlüssel + Zellentür
		case 0x1337: // roter Schlüssel + Zellentür
		case 0x139B: // gelber Schlüssel + Zellentür
		case 0x13FF: // schwarzer Schlüssel + Zellentür
		case 0x1463: // oranger Schlüssel + Zellentür
		case 0x152B: // blauer Schlüssel + Zellentür
		case 0x158F: // grauer Schlüssel + Zellentür
			c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x07F0)).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
			say({0x0961}); // "Hm. Dieser Schlüssel passt offenbar nicht."
			break;
		default:
			defaultResponse(c);
		}
		break;
	default:
		defaultResponse(c);
	}
}

// procedure Room14Action   (10:2B0B), derived by tools/derive_room.py
void Room14Action(Ctx &c) {
	constexpr int SEG = 10;
	auto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x29F8, l); };
	uint16_t verb = c.g16(g_verb), act = c.g16(g_action);
	switch (verb) {
	case verb::EXAMINE:
		switch (act) {
		case 0x12: // Zellentür
			say({0x29CA}); // "Zelle 202... Ob da auch jemand drin schmort ?"
			break;
		case 0x13: // Zellentür
			say({0x29F9}); // "Noch eine Tür... Zelle 203."
			break;
		case 0x16: // Ausgangstür
			say({0x2A15}); // "Das muß der hintere Ausgang sein."
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::CLOSE:
		switch (act) {
		case 0x12: // Zellentür
			c.callFar(22, 0x72B4, Args().w(0x6).w(0x2).w(0x5).p(codeStr(c, SEG, 0x29F8)).w(0x5).w(0xA6).w(0x65D7).w(0x0).w(0x0).w(0x16A).w(0xAD).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnimWithObject
			c.s8(g_flags + flag::CELL202_DOOR_CLOSED, 1);
			c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2A37)).w(0x12).w(0x1).w(0x16B).w(0xB0).w(0x17D).w(0xFE).w(0x1).w(0x160).w(0xF7).w(0x11)); // DefineHotspot "Zellentür"
			c.callFar(22, 0x941C, Args().w(0x1).w(0x2).w(0x6).w(0x0).w(0x0)); // SetHotspotState
			break;
		case 0x13: // Zellentür
			c.callFar(22, 0x72B4, Args().w(0x6).w(0x2).w(0x5).p(codeStr(c, SEG, 0x29F8)).w(0x5).w(0xA5).w(0xC2D1).w(0x0).w(0x0).w(0xC2).w(0x91).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnimWithObject
			c.s8(g_flags + flag::CELL203_DOOR_CLOSED, 1);
			c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2A37)).w(0x13).w(0x1).w(0xC7).w(0x94).w(0xEA).w(0x131).w(0x1).w(0xEB).w(0x133).w(0x66)); // DefineHotspot "Zellentür"
			c.callFar(22, 0x941C, Args().w(0x1).w(0x2).w(0x6).w(0x0).w(0x0)); // SetHotspotState
			break;
		case 0x16: // Ausgangstür
			c.callFar(22, 0x72B4, Args().w(0x6).w(0x2).w(0x7).p(codeStr(c, SEG, 0x29F8)).w(0x5).w(0x9B).w(0x2F7D).w(0x0).w(0x0).w(0x134).w(0xAF).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnimWithObject
			c.s8(g_flags + flag::BLOCK2_EXIT_DOOR_CLOSED, 1);
			c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2A41)).w(0x16).w(0x1).w(0x136).w(0xB2).w(0x148).w(0xD7).w(0x1).w(0x13D).w(0xD8).w(0x77)); // DefineHotspot "Ausgangstür"
			c.callFar(22, 0x941C, Args().w(0x1).w(0x2).w(0x6).w(0x0).w(0x0)); // SetHotspotState
			break;
		}
		break;
	case verb::WALK:
		switch (act) {
		case 0x12: // Zellentür
			if (!c.g8(g_flags + flag::CELL202_DOOR_CLOSED)) {
				c.s8(g_leaveRoom, 1);
				c.s8(g_room, room::R12_CELL_202);
			}
			break;
		case 0x13: // Zellentür
			if (!c.g8(g_flags + flag::CELL203_DOOR_CLOSED)) {
				c.s8(g_leaveRoom, 1);
				c.s8(g_room, room::R13_CELL_203);
			}
			break;
		case 0x14: // Gang / Zelle 201
			if (c.g8(g_flags + flag::ROOM3C_REACHED)) {
				c.s8(g_leaveRoom, 1);
				c.s8(g_room, room::R0F_PRISON_CORRIDOR_GUARD);
			} else {
				c.s8(g_leaveRoom, 1);
				c.s8(g_room, room::R11_CELL_201);
			}
			break;
		case 0x16: // Ausgangstür
			if (!c.g8(g_flags + flag::BLOCK2_EXIT_DOOR_CLOSED)) {
				c.s8(g_leaveRoom, 1);
				c.s8(g_room, room::R16_BARRACKS_YARD);
			}
			break;
		}
		break;
	case verb::onItem(verb::USE_WITH):
		switch (act) {
		case 0x45E: // Hauptschlüssel + Zellentür
		case 0x14C6: // brauner Schlüssel + Zellentür
			if (c.g8(g_flags + flag::CELL202_DOOR_CLOSED)) {
				c.callFar(22, 0x72B4, Args().w(0x6).w(0x1).w(0x5).p(codeStr(c, SEG, 0x29F8)).w(0x5).w(0xA6).w(0x65D7).w(0x0).w(0x0).w(0x16A).w(0xAD).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnimWithObject
				c.s8(g_flags + flag::CELL202_DOOR_CLOSED, 0);
				c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0xC).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2A37)).w(0x12).w(0x1).w(0x16B).w(0xB0).w(0x17D).w(0xFE).w(0x1).w(0x160).w(0xF7).w(0x11)); // DefineHotspot "Zellentür"
				c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x6).w(0x0).w(0x0)); // SetHotspotState
			} else {
				say({0x2A78}); // "Offene Türen aufschließen ? Nein soweit bin ich noch nicht."
			}
			break;
		case 0x45F: // Hauptschlüssel + Zellentür
		case 0x14C7: // brauner Schlüssel + Zellentür
			if (c.g8(g_flags + flag::CELL203_DOOR_CLOSED)) {
				c.callFar(22, 0x72B4, Args().w(0x6).w(0x1).w(0x5).p(codeStr(c, SEG, 0x29F8)).w(0x5).w(0xA5).w(0xC2D1).w(0x0).w(0x0).w(0xC2).w(0x91).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnimWithObject
				c.s8(g_flags + flag::CELL203_DOOR_CLOSED, 0);
				c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0xC).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2A37)).w(0x13).w(0x1).w(0xC7).w(0x94).w(0xEA).w(0x131).w(0x1).w(0xEB).w(0x133).w(0x66)); // DefineHotspot "Zellentür"
				c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x6).w(0x0).w(0x0)); // SetHotspotState
			} else {
				say({0x2A78}); // "Offene Türen aufschließen ? Nein soweit bin ich noch nicht."
			}
			break;
		case 0x462: // Hauptschlüssel + Ausgangstür
		case 0x152E: // blauer Schlüssel + Ausgangstür
			if (c.g8(g_flags + flag::BLOCK2_EXIT_DOOR_CLOSED)) {
				if (c.g8(g_flags + flag::HELLAMI_CELL_NOT_VISITED)) {
					say({0x2AB4, 0x2AD6, 0x2AF1}); // "Hatte ich da nicht einer hübschen"
				} else {
					c.callFar(22, 0x72B4, Args().w(0x6).w(0x1).w(0x8).p(codeStr(c, SEG, 0x29F8)).w(0x5).w(0x9B).w(0x2F7D).w(0x0).w(0x0).w(0x134).w(0xAF).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnimWithObject
					c.s8(g_flags + flag::BLOCK2_EXIT_DOOR_CLOSED, 0);
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0xC).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2A41)).w(0x16).w(0x1).w(0x136).w(0xB2).w(0x148).w(0xD7).w(0x1).w(0x13D).w(0xD8).w(0x77)); // DefineHotspot "Ausgangstür"
					c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x6).w(0x0).w(0x0)); // SetHotspotState
				}
			} else {
				say({0x2A78}); // "Offene Türen aufschließen ? Nein soweit bin ich noch nicht."
			}
			break;
		case 0x126E: // weißer Schlüssel + Zellentür
		case 0x126F: // weißer Schlüssel + Zellentür
		case 0x1272: // weißer Schlüssel + Ausgangstür
		case 0x12D2: // grüner Schlüssel + Zellentür
		case 0x12D3: // grüner Schlüssel + Zellentür
		case 0x12D6: // grüner Schlüssel + Ausgangstür
		case 0x1336: // roter Schlüssel + Zellentür
		case 0x1337: // roter Schlüssel + Zellentür
		case 0x133A: // roter Schlüssel + Ausgangstür
		case 0x139A: // gelber Schlüssel + Zellentür
		case 0x139B: // gelber Schlüssel + Zellentür
		case 0x139E: // gelber Schlüssel + Ausgangstür
		case 0x13FE: // schwarzer Schlüssel + Zellentür
		case 0x13FF: // schwarzer Schlüssel + Zellentür
		case 0x1402: // schwarzer Schlüssel + Ausgangstür
		case 0x1462: // oranger Schlüssel + Zellentür
		case 0x1463: // oranger Schlüssel + Zellentür
		case 0x1466: // oranger Schlüssel + Ausgangstür
		case 0x14CA: // brauner Schlüssel + Ausgangstür
		case 0x152A: // blauer Schlüssel + Zellentür
		case 0x152B: // blauer Schlüssel + Zellentür
		case 0x158E: // grauer Schlüssel + Zellentür
		case 0x158F: // grauer Schlüssel + Zellentür
		case 0x1592: // grauer Schlüssel + Ausgangstür
			c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x29F8)).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
			say({0x2A4D}); // "Hm. Dieser Schlüssel passt offenbar nicht."
			break;
		default:
			defaultResponse(c);
		}
		break;
	default:
		defaultResponse(c);
	}
}

// procedure Room15Action   (10:277D), derived by tools/derive_room.py
void Room15Action(Ctx &c) {
	constexpr int SEG = 10;
	auto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x2601, l); };
	uint16_t verb = c.g16(g_verb), act = c.g16(g_action);
	switch (verb) {
	case verb::EXAMINE:
		switch (act) {
		case 0x12: // Wächter / Mann
			if (c.g8(g_flags + flag::ROOM15_SLEEPING_GUARD_NOTICED)) {
				say({0x25C3, 0x25E6}); // "Der Bursche schläft wie ein Stein."
			} else {
				say({0x2602, 0x2621, 0x2643}); // "Hoppla ! Da schläft ja einer !"
				c.s8(g_flags + flag::ROOM15_SLEEPING_GUARD_NOTICED, 1);
				c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2665)).w(0x12).w(0x1).w(0x186).w(0x8D).w(0x1D4).w(0xF3).w(0x1).w(0x13C).w(0xE2).w(0x11)); // DefineHotspot "Wächter"
			}
			break;
		case 0x13: // Tisch
			say({0x266D}); // "Das ist mal ein richtig schöner Tisch !"
			break;
		case 0x14: // Hauptschlüssel / Objekt der Begierde
			if (c.g8(g_flags + flag::ROOM15_MASTER_KEY_NOTICED)) {
				say({0x26EF, 0x2704}); // "Der Hauptschlüssel !"
			} else {
				say({0x2695, 0x26BE}); // "Holla ! Wenn das mal nicht die Schlüssel"
				c.s8(g_flags + flag::ROOM15_MASTER_KEY_NOTICED, 1);
				c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x5).w(0x17).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x26E0)).w(0x14).w(0x1).w(0x146).w(0xE3).w(0x166).w(0xEF).w(0x1).w(0x13C).w(0xE2).w(0x11)); // DefineHotspot "Hauptschlüssel"
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::WALK:
		switch (act) {
		case 0x15: // Zelle
			c.s8(g_leaveRoom, 1);
			c.s8(g_room, room::R0C_CELL_101);
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::onItem(verb::USE_WITH):
		switch (act) {
		case 0x398: // Latte + Hauptschlüssel / Objekt der Begierde
			say({0x2729}); // "Mist ! Ich krieg` ihn nicht zu fassen."
			break;
		case 0x6B8: // Breilatte + Hauptschlüssel / Objekt der Begierde
			c.callFar(22, 0x0003, Args().w(0x0).w(0x0).w(0x578).w(0x3CF4).w(0x6).w(0x0).w(0x1).w(0x143).w(0xDF).w(0x9).w(0x9C).w(0x2173).w(0x0).w(0xB).w(0x0).w(0x0)); // SeqSetup1
			c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x5).w(0x17).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x26E0)).w(0x14).w(0x1).w(0x146).w(0xE3).w(0x166).w(0xEF).w(0x0).w(0x13C).w(0xE2).w(0x11)); // DefineHotspot "Hauptschlüssel"
			say({0x2750}); // "Er hat ihn schon, meine Damen und Herren...!"
			c.s8(g_flags + flag::MASTER_KEY_ON_TABLE, 0);
			break;
		default:
			defaultResponse(c);
		}
		break;
	default:
		defaultResponse(c);
	}
}

// procedure Room16Action   (10:21D0), derived by tools/derive_room.py
void Room16Action(Ctx &c) {
	constexpr int SEG = 10;
	auto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x1F8B, l); };
	uint16_t verb = c.g16(g_verb), act = c.g16(g_action);
	switch (verb) {
	case verb::EXAMINE:
		switch (act) {
		case 0x12: // Gelände
			say({0x1F8C, 0x1F9E}); // "Eine Landebahn..."
			break;
		case 0x13: // Stabsgebäude
			say({0x1FBE}); // "Die Kommandantur der Kaserne."
			break;
		case 0x14: // Unterkünfte
			say({0x1FDC}); // "Das sind wohl die Unterkünfte der Soldaten."
			break;
		case 0x15: // Wachsoldat
			say({0x2008, 0x2027}); // "Ein Wachsoldat. Hier wird wohl"
			break;
		case 0x16: // Ufo
			say({0x2045, 0x206E}); // "Das muß eins dieser Drakkenschiffe sein."
			break;
		case 0x17: // Schuppen
			say({0x2091}); // "Ein Schuppen. Wie schön."
			break;
		case 0x18: // Bunker
			say({0x20AA, 0x20CC}); // "Sieht wie ein Munitionslager aus."
			break;
		case 0x19: // Schuppentür
			if (c.g8(g_flags + flag::ROOM16_SHED_DOOR_LOCKED)) {
				say({0x20FF, 0x2117}); // "Die Tür ist abgesperrt."
			} else {
				say({0x212D}); // "Die Schuppentür ist offen."
			}
			break;
		case 0x1A: // Eingang
			say({0x2148}); // "Das ist die Eingangstür zum hinteren Gefängnistrakt."
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::TALK_TO:
		switch (act) {
		case 0x15: // Wachsoldat
			if (c.g8(g_flags + flag::TALKED_TO_ROOM16_GUARD)) {
				c.callFar(19, 0x76DF, Args().w(dlg::BARRACKS_GUARD).w(0x13).w(0xE).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
			} else {
				c.callFar(19, 0x76DF, Args().w(dlg::BARRACKS_GUARD).w(0x13).w(0xD).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::CLOSE:
		switch (act) {
		case 0x19: // Schuppentür
			c.callFar(22, 0x0003, Args().w(0x0).w(0x0).w(0x578).w(0x3CF4).w(0x6).w(0x0).w(0x1).w(0x15E).w(0x103).w(0x9).w(0xB6).w(0xC7F6).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
			c.s8(g_flags + flag::ROOM16_SHED_DOOR_LOCKED, 1);
			c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x12).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x217D)).w(0x19).w(0x1).w(0x161).w(0x106).w(0x16E).w(0x11A).w(0x1).w(0x164).w(0x11A).w(0xFF88)); // DefineHotspot "Schuppentür"
			break;
		}
		break;
	case verb::WALK:
		switch (act) {
		case 0x13: // Stabsgebäude
			c.s8(g_leaveRoom, 1);
			c.s8(g_room, room::R3C_NOTICE_BOARD);
			break;
		case 0x17: // Schuppen
		case 0x19: // Schuppentür
			if (!c.g8(g_flags + flag::ROOM16_SHED_DOOR_LOCKED)) {
				c.s8(g_leaveRoom, 1);
				c.s8(g_room, room::R3D_NUT_STORE);
			}
			break;
		case 0x1A: // Eingang
			if (c.g8(g_flags + flag::BLOCK2_EXIT_DOOR_CLOSED)) {
				say({0x1F50, 0x1F68}); // "Dies ist ein Gefängnis."
			} else {
				c.s8(g_leaveRoom, 1);
				c.s8(g_room, room::R14_PRISON_CORRIDOR_REAR);
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::onItem(verb::USE_WITH):
		switch (act) {
		case 0x1273: // weißer Schlüssel + Schuppen
		case 0x1275: // weißer Schlüssel + Schuppentür
			if (c.g8(g_flags + flag::ROOM16_SHED_DOOR_LOCKED)) {
				c.callFar(22, 0x0003, Args().w(0x0).w(0x0).w(0x578).w(0x3CF4).w(0x6).w(0x0).w(0x1).w(0x15E).w(0x103).w(0x9).w(0xB6).w(0xC935).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
				c.s8(g_flags + flag::ROOM16_SHED_DOOR_LOCKED, 0);
				c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0xC).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x217D)).w(0x19).w(0x1).w(0x161).w(0x106).w(0x16E).w(0x11A).w(0x1).w(0x164).w(0x11A).w(0xFF88)); // DefineHotspot "Schuppentür"
			} else {
				say({0x21B4}); // "Die Tür ist doch schon auf."
			}
			break;
		case 0x12D9: // grüner Schlüssel + Schuppentür
		case 0x133D: // roter Schlüssel + Schuppentür
		case 0x13A1: // gelber Schlüssel + Schuppentür
		case 0x1405: // schwarzer Schlüssel + Schuppentür
		case 0x1469: // oranger Schlüssel + Schuppentür
		case 0x14CD: // brauner Schlüssel + Schuppentür
		case 0x1531: // blauer Schlüssel + Schuppentür
		case 0x1595: // grauer Schlüssel + Schuppentür
			if (c.g8(g_flags + flag::ROOM16_SHED_DOOR_LOCKED)) {
				say({0x21B4}); // "Die Tür ist doch schon auf."
			} else {
				say({0x2189}); // "Hm. Dieser Schlüssel passt offenbar nicht."
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	default:
		defaultResponse(c);
	}
}

// procedure Room17Action   (9:3BEA), derived by tools/derive_room.py
void Room17Action(Ctx &c) {
	constexpr int SEG = 9;
	auto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x3BB9, l); };
	uint16_t verb = c.g16(g_verb), act = c.g16(g_action);
	switch (verb) {
	case verb::EXAMINE:
		switch (act) {
		case 0x12: // Drakken
			say({0x3B95}); // "Den sollte ich lieber nicht reizen."
			break;
		case 0x13: // Soldaten
			say({0x3BBA}); // "Die fliegen bestimmt zu ihrem nächsten Einsatz."
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::TALK_TO:
		switch (act) {
		case 0x12: // Drakken
			if (!c.g8(g_flags + flag::ROOM17_ARRESTED_SCENE_PENDING)) {
				c.callFar(19, 0x76DF, Args().w(dlg::DRAKKEN_MARCHING_ORDERS).w(0x12).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	default:
		defaultResponse(c);
	}
}

// procedure Room18Action   (8:2E25), derived by tools/derive_room.py
void Room18Action(Ctx &c) {
	constexpr int SEG = 8;
	auto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x2CD6, l); };
	uint16_t verb = c.g16(g_verb), act = c.g16(g_action);
	switch (verb) {
	case verb::EXAMINE:
		switch (act) {
		case 0x12: // Stallungen
			say({0x2CD7, 0x2CF1, 0x2D0E}); // "Die hieseigen Stallungen."
			break;
		case 0x13: // Frachtgut
			say({0x2D2A, 0x2D47, 0x2D5D}); // "Fässer, Kisten und Kästen..."
			break;
		case 0x14: // Marktplatz
			say({0x2D78}); // "Da geht`s in die Stadt hinein."
			break;
		case 0x15: // Stallmeister
			say({0x2D97, 0x2DB7}); // "Das ist wohl derjenige, dem die"
			break;
		case 0x16: // Susi
			say({0x2DD7}); // "Gutes, altes Mädchen."
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::TALK_TO:
		switch (act) {
		case 0x15: // Stallmeister
			if (c.g8(g_flags + flag::ROOM18_STABLEKEEPER_MET)) {
				c.callFar(19, 0x76DF, Args().w(dlg::STABLE_MASTER).w(0xB).w(0xC).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
			} else {
				c.callFar(19, 0x76DF, Args().w(dlg::STABLE_MASTER).w(0xB).w(0xB).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::CLIMB_ONTO:
		switch (act) {
		case 0x16: // Susi
			if (c.g8(g_flags + flag::ROOM18_SUSI_IN_STABLE_UNPAID)) {
				say({0x2DED, 0x2E09}); // "Ich muß erst meine Schulden"
			} else {
				c.callFar(22, 0x0003, Args().w(0x34).w(0xCE).w(0x572).w(0x6AF6).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
				c.callFar(22, 0x02DC, Args().w(0x5).w(0x6).w(0x2).w(0x1).w(0x1).w(0x0)); // SeqAfterStates
				c.s8(g_flags + flag::FLYING_ON_SUSI, 1);
				c.s8(g_seqNoCursor, 1);
			}
			break;
		}
		break;
	case verb::WALK:
		switch (act) {
		case 0x14: // Marktplatz
			if (c.g8(g_flags + flag::ROOM18_SUSI_WAITING_OUTSIDE)) {
				say({0x2C95, 0x2CB7}); // "Ich glaub`, ich sollte Susi nicht"
			} else {
				c.s8(g_leaveRoom, 1);
				c.s8(g_room, room::R19_MARKET_SQUARE);
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	default:
		defaultResponse(c);
	}
}

// procedure Room19Action   (8:2A53), derived by tools/derive_room.py
void Room19Action(Ctx &c) {
	constexpr int SEG = 8;
	auto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x2850, l); };
	uint16_t verb = c.g16(g_verb), act = c.g16(g_action);
	switch (verb) {
	case verb::EXAMINE:
		switch (act) {
		case 0x14: // Wirtshaus
			say({0x281D, 0x283F}); // "Eine Institution gegen den Durst."
			break;
		case 0x16: // Warenstand
			say({0x2851, 0x2878, 0x2899}); // "Eine Gemüsehändlerin. Da gibt`s alles,"
			break;
		case 0x17: // Schweinsbohnen
		case 0x19: // Bullerkohl
		case 0x1A: // Dapfsalat
			say({0x28BB, 0x28DA}); // "Ziemlich ungewöhnliche Sachen."
			break;
		case 0x18: // Golaanüsse
			say({0x2904, 0x2938}); // "Das sind die hierzulande wohlbekannten Golaanüsse -"
			break;
		case 0x1B: // Holzkiste
			say({0x295E, 0x2983, 0x299C}); // "Eine Holzkiste. Kräftig und solide -"
			break;
		case 0x1C: // Magolia
			say({0x29B2, 0x29D6, 0x2A0A}); // "Die gute Frau guckt ziemlich streng"
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::TALK_TO:
		switch (act) {
		case 0x1C: // Magolia
			if (c.g8(g_flags + flag::MARKET_NUTS_DEAL_DONE)) {
				c.callFar(19, 0x76DF, Args().w(dlg::MAGOLIA).w(0xB).w(0x11).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
			} else {
				if (c.g8(g_flags + flag::MARKET_NUTS_BOUGHT_NEED_CONTAINER)) {
					c.callFar(19, 0x76DF, Args().w(dlg::MAGOLIA).w(0xB).w(0x16).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
				} else {
					if (c.g8(g_flags + flag::MARKETWOMAN_GREETED)) {
						c.callFar(19, 0x76DF, Args().w(dlg::MAGOLIA).w(0xB).w(0x11).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
					} else {
						c.callFar(19, 0x76DF, Args().w(dlg::MAGOLIA).w(0xB).w(0x10).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
					}
				}
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::TAKE:
		switch (act) {
		case 0x1B: // Holzkiste
			if (c.g8(g_flags + flag::ROOM19_CRATE_OWNER_WARNED)) {
				c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x2850)).w(0x4).w(0xB6).w(0xE546).w(0x1D).w(0x138).w(0x9).w(0x1).w(item::CRATE).w(0x0)); // HeroUseAnim
				c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x6).w(0x0).w(0x0)); // SetHotspotState
				c.s8(g_flags + flag::ROOM19_CRATE_HIDDEN, 0);
				c.s8(g_flags + flag::HAS_MARKET_CRATE, 1);
			} else {
				say({0x2A2B}); // "Hm - vielleicht gehört sie jemanden...?"
				c.s8(g_flags + flag::ROOM19_CRATE_OWNER_WARNED, 1);
			}
			break;
		}
		break;
	case verb::WALK:
		switch (act) {
		case 0x12: // Flugplatz
			c.s8(g_leaveRoom, 1);
			c.s8(g_room, room::R18_STABLES);
			break;
		case 0x13: // Ausgang
			c.s8(g_leaveRoom, 1);
			c.s8(g_room, room::R1A_WAHRINGEN_GATE);
			break;
		case 0x15: // Eingang
			c.s8(g_leaveRoom, 1);
			c.s8(g_room, room::R2F_SHADY_MEN);
			break;
		default:
			defaultResponse(c);
		}
		break;
	default:
		defaultResponse(c);
	}
}

// procedure Room1AAction   (8:26C3), derived by tools/derive_room.py
void Room1AAction(Ctx &c) {
	constexpr int SEG = 8;
	auto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x2583, l); };
	uint16_t verb = c.g16(g_verb), act = c.g16(g_action);
	switch (verb) {
	case verb::EXAMINE:
		switch (act) {
		case 0x12: // Wahringen
			say({0x253C, 0x2561}); // "Ein hübsches Städtchen. Und ohne die"
			break;
		case 0x13: // Mauer
			say({0x2584, 0x25B2, 0x25EC}); // "Vielleicht sollte ich die Drakken mal fragen,"
			break;
		case 0x14: // Häuschen
			say({0x2615}); // "Ein Wachhäuschen. Wie nett."
			break;
		case 0x15: // Kasernentor
			say({0x2631, 0x264B, 0x266E}); // "Ein ziemlich solides Tor."
			break;
		case 0x16: // Wachsoldat
			say({0x2697, 0x26A3}); // "Ein Soldat."
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::TALK_TO:
		switch (act) {
		case 0x16: // Wachsoldat
			if (c.g8(g_flags + flag::ROOM1A_GUARD_TALKED)) {
				c.callFar(19, 0x76DF, Args().w(dlg::GATE_GUARD).w(0xB).w(0x2).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
				c.s8(g_flags + flag::ROOM1A_GUARD_TALKED, 1);
			} else {
				c.callFar(19, 0x76DF, Args().w(dlg::GATE_GUARD).w(0xB).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
				c.s8(g_flags + flag::ROOM1A_GUARD_TALKED, 1);
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::WALK:
		switch (act) {
		case 0x17: // Marktplatz
			c.s8(g_leaveRoom, 1);
			c.s8(g_room, room::R19_MARKET_SQUARE);
			break;
		case 0x18: // Eingang
			c.s8(g_leaveRoom, 1);
			c.s8(g_room, room::R0A_GUARD_CAPTAIN);
			break;
		default:
			defaultResponse(c);
		}
		break;
	default:
		defaultResponse(c);
	}
}

// procedure Room13Action   (10:35A8), derived by tools/derive_room.py
void Room13Action(Ctx &c) {
	constexpr int SEG = 10;
	auto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x313A, l); };
	uint16_t verb = c.g16(g_verb), act = c.g16(g_action);
	switch (verb) {
	case verb::EXAMINE:
		switch (act) {
		case 0x12: // Boden
			say({0x3106, 0x3120}); // "Der Boden ist der gleiche"
			break;
		case 0x13: // Zellentür
			if (c.g8(g_flags + flag::CELL203_DOOR_CLOSED)) {
				say({0x313B, 0x3158}); // "Langweiliges Ding. Hilft mir"
			} else {
				say({0x316B}); // "Zellentür einfach, Standardmodell..."
			}
			break;
		case 0x14: // Wand
			say({0x3190}); // "Tja, wo soll`s hier was geben...?"
			break;
		case 0x15: // Wand
			say({0x31B2}); // "Dick, stark und wasserdicht."
			break;
		case 0x16: // Wand
			say({0x31CF, 0x31EB}); // "Ich war mal wo, da war`n..."
			break;
		case 0x17: // Pritsche
			say({0x3202}); // "Die gleiche Pritsche wie in den anderen Zellen."
			break;
		case 0x18: // Stift / Quel-Than
			if (c.g8(g_flags + flag::ROOM13_QUELTHAN_TAKEN_FROM_HINGE)) {
				say({0x3232}); // "Eine Türangel. Ganz normal."
			} else {
				if (c.g8(g_flags + flag::ROOM13_HINGE_LOOK_COUNT)) {
					if (c.g8(g_flags + flag::ROOM13_HINGE_LOOK_COUNT) != 1) {
						if (c.g8(g_flags + flag::ROOM13_HINGE_LOOK_COUNT) != 2) {
							if (c.g8(g_flags + flag::ROOM13_HINGE_LOOK_COUNT) != 3) {
								if (c.g8(g_flags + flag::ROOM13_HINGE_LOOK_COUNT) != 4) {
									if (c.g8(g_flags + flag::ROOM13_HINGE_LOOK_COUNT) != 5) {
										if (c.g8(g_flags + flag::ROOM13_HINGE_LOOK_COUNT) != 6) {
											if (c.g8(g_flags + flag::ROOM13_HINGE_LOOK_COUNT) != 7) {
												if (c.g8(g_flags + flag::ROOM13_HINGE_LOOK_COUNT) != 8) {
													if (c.g8(g_flags + flag::ROOM13_HINGE_LOOK_COUNT) != 9) {
														if (c.g8(g_flags + flag::ROOM13_HINGE_LOOK_COUNT) != 10) {
															if (c.g8(g_flags + flag::ROOM13_HINGE_LOOK_COUNT) != 11) {
																if (c.g8(g_flags + flag::ROOM13_HINGE_LOOK_COUNT) == 12) {
																	say({0x3450}); // "Also: da ist der Quel-Than..."
																	if (c.g8(g_flags + flag::ROOM13_HINGE_LOOK_COUNT) < 12) {
																		c.s8(g_flags + flag::ROOM13_HINGE_LOOK_COUNT, (uint8_t)(c.g8(g_flags + flag::ROOM13_HINGE_LOOK_COUNT) + 1));
																	}
																}
															} else {
																say({0x33E3, 0x3405, 0x342F}); // "Ich glaube, ich handle mir ernste"
																if (c.g8(g_flags + flag::ROOM13_HINGE_LOOK_COUNT) < 12) {
																	c.s8(g_flags + flag::ROOM13_HINGE_LOOK_COUNT, (uint8_t)(c.g8(g_flags + flag::ROOM13_HINGE_LOOK_COUNT) + 1));
																}
															}
														} else {
															say({0x33B2}); // "Man könnte jedoch noch etwas genauer hinsehen..."
															if (c.g8(g_flags + flag::ROOM13_HINGE_LOOK_COUNT) < 12) {
																c.s8(g_flags + flag::ROOM13_HINGE_LOOK_COUNT, (uint8_t)(c.g8(g_flags + flag::ROOM13_HINGE_LOOK_COUNT) + 1));
															}
														}
													} else {
														say({0x3395}); // "Ein ganz normaler Quel-Than."
														if (c.g8(g_flags + flag::ROOM13_HINGE_LOOK_COUNT) < 12) {
															c.s8(g_flags + flag::ROOM13_HINGE_LOOK_COUNT, (uint8_t)(c.g8(g_flags + flag::ROOM13_HINGE_LOOK_COUNT) + 1));
														}
													}
												} else {
													c.callFar(19, 0x76DF, Args().w(dlg::QUEL_THAN_RANT).w(0x3).w(0x0).w(0x1).w(0x0).w(0x0).w(0x0)); // StartDialog
													c.s8(g_flags + flag::ROOM13_HINGE_SHOWN_AS_PIN, 0);
													c.s8(g_flags + flag::ROOM13_QUELTHAN_IN_HINGE_VISIBLE, 1);
													c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x338B)).w(0x18).w(0x1).w(0xD7).w(0xD1).w(0xEA).w(0xDB).w((c.g8(g_flags + flag::KNOWS_QUELTHAN_QUEST) && c.g8(g_flags + flag::CELL203_DOOR_CLOSED))).w(0xD7).w(0x12E).w(0x77)); // DefineHotspot "Quel-Than"
													if (c.g8(g_flags + flag::ROOM13_HINGE_LOOK_COUNT) < 12) {
														c.s8(g_flags + flag::ROOM13_HINGE_LOOK_COUNT, (uint8_t)(c.g8(g_flags + flag::ROOM13_HINGE_LOOK_COUNT) + 1));
													}
												}
											} else {
												say({0x3363}); // "Wenn man allerdings genauer hinsieht..."
												if (c.g8(g_flags + flag::ROOM13_HINGE_LOOK_COUNT) < 12) {
													c.s8(g_flags + flag::ROOM13_HINGE_LOOK_COUNT, (uint8_t)(c.g8(g_flags + flag::ROOM13_HINGE_LOOK_COUNT) + 1));
												}
											}
										} else {
											say({0x332D, 0x334B}); // "Das ist ein Stift, wie es ihn"
											if (c.g8(g_flags + flag::ROOM13_HINGE_LOOK_COUNT) < 12) {
												c.s8(g_flags + flag::ROOM13_HINGE_LOOK_COUNT, (uint8_t)(c.g8(g_flags + flag::ROOM13_HINGE_LOOK_COUNT) + 1));
											}
										}
									} else {
										say({0x3307}); // "Oder ist da etwa DOCH etwas...?"
										c.s8(g_flags + flag::ROOM13_HINGE_SHOWN_AS_HINGE, 0);
										c.s8(g_flags + flag::ROOM13_HINGE_SHOWN_AS_PIN, 1);
										c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x3327)).w(0x18).w(0x1).w(0xD7).w(0xD1).w(0xEA).w(0xDB).w((c.g8(g_flags + flag::KNOWS_QUELTHAN_QUEST) && c.g8(g_flags + flag::CELL203_DOOR_CLOSED))).w(0xD7).w(0x12E).w(0x77)); // DefineHotspot "Stift"
										if (c.g8(g_flags + flag::ROOM13_HINGE_LOOK_COUNT) < 12) {
											c.s8(g_flags + flag::ROOM13_HINGE_LOOK_COUNT, (uint8_t)(c.g8(g_flags + flag::ROOM13_HINGE_LOOK_COUNT) + 1));
										}
									}
								} else {
									say({0x32D1, 0x32F0}); // "Dann ist da beim besten Willen"
									if (c.g8(g_flags + flag::ROOM13_HINGE_LOOK_COUNT) < 12) {
										c.s8(g_flags + flag::ROOM13_HINGE_LOOK_COUNT, (uint8_t)(c.g8(g_flags + flag::ROOM13_HINGE_LOOK_COUNT) + 1));
									}
								}
							} else {
								say({0x32A5, 0x32B6}); // "So genau, daß es"
								if (c.g8(g_flags + flag::ROOM13_HINGE_LOOK_COUNT) < 12) {
									c.s8(g_flags + flag::ROOM13_HINGE_LOOK_COUNT, (uint8_t)(c.g8(g_flags + flag::ROOM13_HINGE_LOOK_COUNT) + 1));
								}
							}
						} else {
							say({0x3271, 0x328E}); // "Ich meine, wenn man wirklich"
							if (c.g8(g_flags + flag::ROOM13_HINGE_LOOK_COUNT) < 12) {
								c.s8(g_flags + flag::ROOM13_HINGE_LOOK_COUNT, (uint8_t)(c.g8(g_flags + flag::ROOM13_HINGE_LOOK_COUNT) + 1));
							}
						}
					} else {
						say({0x324E}); // "Hm... wenn man genauer hinsieht..."
						if (c.g8(g_flags + flag::ROOM13_HINGE_LOOK_COUNT) < 12) {
							c.s8(g_flags + flag::ROOM13_HINGE_LOOK_COUNT, (uint8_t)(c.g8(g_flags + flag::ROOM13_HINGE_LOOK_COUNT) + 1));
						}
					}
				} else {
					say({0x3232}); // "Eine Türangel. Ganz normal."
					if (c.g8(g_flags + flag::ROOM13_HINGE_LOOK_COUNT) < 12) {
						c.s8(g_flags + flag::ROOM13_HINGE_LOOK_COUNT, (uint8_t)(c.g8(g_flags + flag::ROOM13_HINGE_LOOK_COUNT) + 1));
					}
				}
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::TAKE:
		switch (act) {
		case 0x18: // Stift / Quel-Than
			c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x313A)).w(0x3).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(item::QUEL_THAN).w(0x0)); // HeroUseAnim
			c.callFar(22, 0x941C, Args().w(0x1).w(0x4).w(0x6).w(0x0).w(0x0)); // SetHotspotState
			c.s8(g_flags + flag::ROOM13_QUELTHAN_IN_HINGE_VISIBLE, 0);
			c.s8(g_flags + flag::HAS_QUELTHAN_FROM_CELL, 1);
			c.s8(g_flags + flag::ROOM13_QUELTHAN_TAKEN_FROM_HINGE, 1);
			c.callFar(22, 0x99D2, Args()); // DefineHotspot18
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::USE:
		switch (act) {
		case 0x17: // Pritsche
			say({0x346E}); // "Nein, Nein. Ich bin überhaupt nicht müde."
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::PRESS:
		switch (act) {
		case 0x17: // Pritsche
			if (!c.g8(g_flags + flag::ROOM13_BUNK_FOLDED_UP)) {
				c.s8(g_flags + flag::ROOM13_BUNK_FOLDED_UP, 1);
				c.callFar(22, 0x72B4, Args().w(0x6).w(0x1).w(0x4).p(codeStr(c, SEG, 0x313A)).w(0x4).w(0xA0).w(0xD0D4).w(0x0).w(0x0).w(0x3A).w(0x107).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnimWithObject
				c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x5).w(0x0).w(0x13).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x3498)).w(0x17).w(0x1).w(0x3C).w(0x108).w(0x9C).w(0x149).w(0x1).w(0xA3).w(0x158).w(0x55)); // DefineHotspot "Pritsche"
				c.callFar(22, 0x941C, Args().w(0x1).w(0x3).w(0xC).w(0x0).w(0x0)); // SetHotspotState
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::CLOSE:
		switch (act) {
		case 0x13: // Zellentür
			c.callFar(22, 0x72B4, Args().w(0x6).w(0x2).w(0x4).p(codeStr(c, SEG, 0x313A)).w(0x5).w(0xA4).w(0x2475).w(0x0).w(0x0).w(0xC4).w(0xAA).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnimWithObject
			c.s8(g_flags + flag::CELL203_DOOR_CLOSED, 1);
			c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x12).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x34A1)).w(0x13).w(0x1).w(0xD3).w(0xAE).w(0x110).w(0x12B).w(0x1).w(0xEF).w(0x12E).w(0x77)); // DefineHotspot "Zellentür"
			c.callFar(22, 0x99D2, Args()); // DefineHotspot18
			c.callFar(22, 0x941C, Args().w(0x1).w(0x2).w(0x6).w(0x0).w(0x0)); // SetHotspotState
			break;
		}
		break;
	case verb::PULL:
		switch (act) {
		case 0x17: // Pritsche
			if (c.g8(g_flags + flag::ROOM13_BUNK_FOLDED_UP)) {
				c.s8(g_flags + flag::ROOM13_BUNK_FOLDED_UP, 0);
				c.callFar(22, 0x72B4, Args().w(0x6).w(0x2).w(0x3).p(codeStr(c, SEG, 0x313A)).w(0x5).w(0xA0).w(0xD0D4).w(0x0).w(0x0).w(0x3A).w(0x107).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnimWithObject
				c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x5).w(0x0).w(0x7).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x3498)).w(0x17).w(0x1).w(0x3E).w(0x129).w(0xAB).w(0x14B).w(0x1).w(0xA3).w(0x158).w(0x55)); // DefineHotspot "Pritsche"
				c.callFar(22, 0x941C, Args().w(0x1).w(0x3).w(0xA).w(0x0).w(0x0)); // SetHotspotState
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::KNOCK_2:
		switch (act) {
		case 0x14: // Wand
			c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x313A)).w(0x8).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
			c.callFar(22, 0x941C, Args().w(0x1).w(0x5).w(0x4).w(0x0).w(0x0)); // SetHotspotState
			c.callFar(22, 0x941C, Args().w(0x2).w(0x5).w(0xB).w(0x0).w(0x0)); // SetHotspotState
			say({0x34AB}); // "Nichts als steinerner Stein."
			break;
		case 0x15: // Wand
			c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x313A)).w(0x8).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
			c.callFar(22, 0x941C, Args().w(0x1).w(0x5).w(0x4).w(0x0).w(0x0)); // SetHotspotState
			c.callFar(22, 0x941C, Args().w(0x2).w(0x5).w(0xB).w(0x0).w(0x0)); // SetHotspotState
			say({0x34C8}); // "Tja. Da ist rein gar nichts."
			break;
		case 0x16: // Wand
			c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x313A)).w(0x9).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
			c.callFar(22, 0x941C, Args().w(0x1).w(0x5).w(0x1).w(0x0).w(0x0)); // SetHotspotState
			c.callFar(22, 0x941C, Args().w(0x2).w(0x5).w(0x6).w(0x0).w(0x0)); // SetHotspotState
			say({0x34E5}); // "Hier ist nichts."
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::WALK:
		switch (act) {
		case 0x13: // Zellentür
			if (!c.g8(g_flags + flag::CELL203_DOOR_CLOSED)) {
				c.s8(g_leaveRoom, 1);
				c.s8(g_room, room::R14_PRISON_CORRIDOR_REAR);
			}
			break;
		}
		break;
	case verb::onItem(verb::USE_WITH):
		switch (act) {
		case 0x45F: // Hauptschlüssel + Zellentür
		case 0x14C7: // brauner Schlüssel + Zellentür
			if (c.g8(g_flags + flag::CELL203_DOOR_CLOSED)) {
				c.callFar(22, 0x72B4, Args().w(0x6).w(0x1).w(0x4).p(codeStr(c, SEG, 0x313A)).w(0x5).w(0xA4).w(0x2475).w(0x0).w(0x0).w(0xC4).w(0xAA).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnimWithObject
				c.s8(g_flags + flag::CELL203_DOOR_CLOSED, 0);
				c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0xC).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x34A1)).w(0x13).w(0x1).w(0xD3).w(0xAE).w(0x110).w(0x12B).w(0x1).w(0xEF).w(0x12E).w(0x77)); // DefineHotspot "Zellentür"
				c.callFar(22, 0x99D2, Args()); // DefineHotspot18
				c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x7).w(0x0).w(0x0)); // SetHotspotState
			} else {
				say({0x356C}); // "Offene Türen aufschließen ? Nein soweit bin ich noch nicht."
			}
			break;
		case 0x526: // Blechnapf + Boden
			say({0x3521, 0x353F}); // "Der Boden ist hier steinhart."
			break;
		case 0x126F: // weißer Schlüssel + Zellentür
		case 0x12D3: // grüner Schlüssel + Zellentür
		case 0x1337: // roter Schlüssel + Zellentür
		case 0x139B: // gelber Schlüssel + Zellentür
		case 0x13FF: // schwarzer Schlüssel + Zellentür
		case 0x1463: // oranger Schlüssel + Zellentür
		case 0x152B: // blauer Schlüssel + Zellentür
		case 0x158F: // grauer Schlüssel + Zellentür
			c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x313A)).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
			say({0x34F6}); // "Hm. Dieser Schlüssel passt offenbar nicht."
			break;
		default:
			defaultResponse(c);
		}
		break;
	default:
		defaultResponse(c);
	}
}

// procedure Room1BAction   (10:0E1C), derived by tools/derive_room.py
void Room1BAction(Ctx &c) {
	constexpr int SEG = 10;
	auto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x0A92, l); };
	uint16_t verb = c.g16(g_verb), act = c.g16(g_action);
	switch (verb) {
	case verb::EXAMINE:
		switch (act) {
		case 0x12: // Pfad
		case 0x13: // Pfad
			say({0x0B11, 0x0B1B}); // "Sieh an !"
			break;
		case 0x14: // Weg
			say({0x0B3D}); // "Da führt ein Weg hangabwärts ins Tal hinunter."
			break;
		case 0x15: // See / Ufer
			say({0x0B6C, 0x0B91}); // "Hübsche Gegend hier. Und vor allem :"
			break;
		case 0x16: // Baum
			say({0x0D3F}); // "Das ist wohl ein Golaabaum."
			break;
		case 0x17: // Nüsse
			if (c.g8(g_flags + flag::ROOM1B_NUTS_ON_TREE)) {
				say({0x0D5B, 0x0D7F, 0x0DAE}); // "Golaanüsse - groß, rund und saftig."
			} else {
				if (c.g8(g_flags + flag::ROOM1B_NUTS_FLOATING_IN_LAKE)) {
					say({0x0DC2, 0x0DEE}); // "Da schwimmen ein paar Golaanüsse im Wasser."
				}
			}
			break;
		case 0x18: // Schatten
			say({0x0C53, 0x0C7E, 0x0CBB, 0x0CE8, 0x0D18}); // "Hm - Da scheint es irgendeinen unbekannten"
			break;
		case 0x1A: // Nuss
			say({0x0BAE, 0x0BBD}); // "Eine Golaanuß."
			break;
		case 0x1B: // Pilz
			say({0x0BDF, 0x0BF3, 0x0C16, 0x0C3E}); // "Ein Pilz, ein Pilz."
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::TALK_TO:
		switch (act) {
		case 0x19: // Hellami
			if (c.g8(g_flags + flag::TALKED_TO_HELLAMI_AT_LAKE)) {
				c.callFar(19, 0x76DF, Args().w(dlg::HELLAMI_MOUNTAIN_LAKE).w(0x11).w(0x22).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
			} else {
				c.callFar(19, 0x76DF, Args().w(dlg::HELLAMI_MOUNTAIN_LAKE).w(0x11).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::TAKE:
		switch (act) {
		case 0x17: // Nüsse
			if (c.g8(g_flags + flag::ROOM1B_SWIM_STATE) == 2) {
				if (c.g8(g_flags + flag::ROOM1B_LAKE_SHADOW_PRESENT)) {
					c.callFar(22, 0x0003, Args().w(0x99).w(0x93).w(0x3DA).w(0x8032).w(0x7).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
					c.callFar(22, 0x01DA, Args().w(0x5).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0)); // SetObjectStates
					c.s8(g_flags + flag::ROOM1B_SWIM_STATE, 0);
					c.s8(g_flags + flag::GAME_OVER, 1);
					c.s8(g_chapter, 14);
				} else {
					c.s8(g_flags + flag::ROOM1B_NUTS_FLOATING_IN_LAKE, 0);
					c.s8(g_flags + flag::HAS_NUTS_FROM_LAKE, 1);
					c.callFar(22, 0x0003, Args().w(0x99).w(0x93).w(0x3DC).w(0x43B0).w(0x7).w(0x0).w(0x1).w(0x153).w(0xFB).w(0x9).w(0xB1).w(0x276F).w(0x17).w(0x15).w(0x0).w(0x1)); // SeqSetup1
					c.callFar(22, 0x01DA, Args().w(0x5).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0)); // SetObjectStates
					c.s8(g_flags + flag::ROOM1B_SWIM_STATE, 0);
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A3B)).w(0x12).w(0x2).w(0x3E).w(0x67).w(0x8B).w(0xDA).w(0x1).w(0x6D).w(0xBA).w(0x11)); // DefineHotspot "Pfad"
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A3B)).w(0x13).w(0x2).w(0x8C).w(0xB6).w(0xB0).w(0xCE).w(0x1).w(0x6D).w(0xBA).w(0x11)); // DefineHotspot "Pfad"
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A40)).w(0x14).w(0x2).w(0x6).w(0x12F).w(0x56).w(0x15D).w(0x1).w(0xA).w(0x156).w(0x55)); // DefineHotspot "Weg"
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A44)).w(0x15).w(0x1).w(0x8C).w(0xF8).w(0x1A7).w(0x129).w(0x1).w(0xCC).w(0x141).w(0xFF88)); // DefineHotspot "See"
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A48)).w(0x16).w(0x2).w(0x183).w(0xA4).w(0x1ED).w(0xEF).w(0x1).w(0x1D6).w(0xFF).w(0x55)); // DefineHotspot "Baum"
					if (c.g8(g_flags + flag::ROOM1B_NUTS_ON_TREE)) {
						c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A4D)).w(0x17).w(0x2).w(0x193).w(0xD3).w(0x1A1).w(0xE4).w(0x1).w(0x1D6).w(0xFF).w(0x55)); // DefineHotspot "Nüsse"
						if (c.g8(g_flags + flag::ROOM1B_NUTS_FLOATING_IN_LAKE)) {
							c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A4D)).w(0x17).w(0x2).w(0x18F).w(0x109).w(0x1A1).w(0x112).w(0x1).w(0xCC).w(0x141).w(0xFF88)); // DefineHotspot "Nüsse"
							if (c.g8(g_flags + flag::HAS_NUTS_FROM_LAKE)) {
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A4D)).w(0x17).w(0x2).w(0x18F).w(0x109).w(0x1A1).w(0x112).w(0x0).w(0xCC).w(0x141).w(0xFF88)); // DefineHotspot "Nüsse"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A53)).w(0x18).w(0x2).w(0x157).w(0x10F).w(0x190).w(0x118).w(c.g8(g_flags + flag::ROOM1B_LAKE_SHADOW_PRESENT)).w(0x1D6).w(0xFF).w(0x55)); // DefineHotspot "Schatten"
								c.callFar(22, 0x0A4F, Args().w(0x3).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A5C)).w(0x19).w(0x1).w(0x148).w(0x105).w(0x16D).w(0x147).w((!c.g8(g_flags + flag::HELLAMI_LEFT_LAKE))).w(0xB9).w(0x142).w(0x22)); // DefineHotspot "Hellami"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A64)).w(0x1A).w(0x2).w(0x1E2).w(0xF9).w(0x1EC).w(0x101).w(c.g8(g_flags + flag::ROOM1B_SINGLE_NUT_PRESENT)).w(0x1F9).w(0xFF).w(0x55)); // DefineHotspot "Nuss"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A69)).w(0x1B).w(0x1).w(0xAD).w(0x143).w(0xB9).w(0x154).w(c.g8(g_flags + flag::ROOM1B_MUSHROOM_PRESENT)).w(0x96).w(0x158).w(0x11)); // DefineHotspot "Pilz"
								say({0x0A6E}); // "Warmes Wasser ist irgendwie anders."
							} else {
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A53)).w(0x18).w(0x2).w(0x157).w(0x10F).w(0x190).w(0x118).w(c.g8(g_flags + flag::ROOM1B_LAKE_SHADOW_PRESENT)).w(0x1D6).w(0xFF).w(0x55)); // DefineHotspot "Schatten"
								c.callFar(22, 0x0A4F, Args().w(0x3).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A5C)).w(0x19).w(0x1).w(0x148).w(0x105).w(0x16D).w(0x147).w((!c.g8(g_flags + flag::HELLAMI_LEFT_LAKE))).w(0xB9).w(0x142).w(0x22)); // DefineHotspot "Hellami"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A64)).w(0x1A).w(0x2).w(0x1E2).w(0xF9).w(0x1EC).w(0x101).w(c.g8(g_flags + flag::ROOM1B_SINGLE_NUT_PRESENT)).w(0x1F9).w(0xFF).w(0x55)); // DefineHotspot "Nuss"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A69)).w(0x1B).w(0x1).w(0xAD).w(0x143).w(0xB9).w(0x154).w(c.g8(g_flags + flag::ROOM1B_MUSHROOM_PRESENT)).w(0x96).w(0x158).w(0x11)); // DefineHotspot "Pilz"
								say({0x0A6E}); // "Warmes Wasser ist irgendwie anders."
							}
						} else {
							if (c.g8(g_flags + flag::HAS_NUTS_FROM_LAKE)) {
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A4D)).w(0x17).w(0x2).w(0x18F).w(0x109).w(0x1A1).w(0x112).w(0x0).w(0xCC).w(0x141).w(0xFF88)); // DefineHotspot "Nüsse"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A53)).w(0x18).w(0x2).w(0x157).w(0x10F).w(0x190).w(0x118).w(c.g8(g_flags + flag::ROOM1B_LAKE_SHADOW_PRESENT)).w(0x1D6).w(0xFF).w(0x55)); // DefineHotspot "Schatten"
								c.callFar(22, 0x0A4F, Args().w(0x3).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A5C)).w(0x19).w(0x1).w(0x148).w(0x105).w(0x16D).w(0x147).w((!c.g8(g_flags + flag::HELLAMI_LEFT_LAKE))).w(0xB9).w(0x142).w(0x22)); // DefineHotspot "Hellami"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A64)).w(0x1A).w(0x2).w(0x1E2).w(0xF9).w(0x1EC).w(0x101).w(c.g8(g_flags + flag::ROOM1B_SINGLE_NUT_PRESENT)).w(0x1F9).w(0xFF).w(0x55)); // DefineHotspot "Nuss"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A69)).w(0x1B).w(0x1).w(0xAD).w(0x143).w(0xB9).w(0x154).w(c.g8(g_flags + flag::ROOM1B_MUSHROOM_PRESENT)).w(0x96).w(0x158).w(0x11)); // DefineHotspot "Pilz"
								say({0x0A6E}); // "Warmes Wasser ist irgendwie anders."
							} else {
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A53)).w(0x18).w(0x2).w(0x157).w(0x10F).w(0x190).w(0x118).w(c.g8(g_flags + flag::ROOM1B_LAKE_SHADOW_PRESENT)).w(0x1D6).w(0xFF).w(0x55)); // DefineHotspot "Schatten"
								c.callFar(22, 0x0A4F, Args().w(0x3).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A5C)).w(0x19).w(0x1).w(0x148).w(0x105).w(0x16D).w(0x147).w((!c.g8(g_flags + flag::HELLAMI_LEFT_LAKE))).w(0xB9).w(0x142).w(0x22)); // DefineHotspot "Hellami"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A64)).w(0x1A).w(0x2).w(0x1E2).w(0xF9).w(0x1EC).w(0x101).w(c.g8(g_flags + flag::ROOM1B_SINGLE_NUT_PRESENT)).w(0x1F9).w(0xFF).w(0x55)); // DefineHotspot "Nuss"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A69)).w(0x1B).w(0x1).w(0xAD).w(0x143).w(0xB9).w(0x154).w(c.g8(g_flags + flag::ROOM1B_MUSHROOM_PRESENT)).w(0x96).w(0x158).w(0x11)); // DefineHotspot "Pilz"
								say({0x0A6E}); // "Warmes Wasser ist irgendwie anders."
							}
						}
					} else {
						if (c.g8(g_flags + flag::ROOM1B_NUTS_FLOATING_IN_LAKE)) {
							c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A4D)).w(0x17).w(0x2).w(0x18F).w(0x109).w(0x1A1).w(0x112).w(0x1).w(0xCC).w(0x141).w(0xFF88)); // DefineHotspot "Nüsse"
							if (c.g8(g_flags + flag::HAS_NUTS_FROM_LAKE)) {
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A4D)).w(0x17).w(0x2).w(0x18F).w(0x109).w(0x1A1).w(0x112).w(0x0).w(0xCC).w(0x141).w(0xFF88)); // DefineHotspot "Nüsse"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A53)).w(0x18).w(0x2).w(0x157).w(0x10F).w(0x190).w(0x118).w(c.g8(g_flags + flag::ROOM1B_LAKE_SHADOW_PRESENT)).w(0x1D6).w(0xFF).w(0x55)); // DefineHotspot "Schatten"
								c.callFar(22, 0x0A4F, Args().w(0x3).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A5C)).w(0x19).w(0x1).w(0x148).w(0x105).w(0x16D).w(0x147).w((!c.g8(g_flags + flag::HELLAMI_LEFT_LAKE))).w(0xB9).w(0x142).w(0x22)); // DefineHotspot "Hellami"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A64)).w(0x1A).w(0x2).w(0x1E2).w(0xF9).w(0x1EC).w(0x101).w(c.g8(g_flags + flag::ROOM1B_SINGLE_NUT_PRESENT)).w(0x1F9).w(0xFF).w(0x55)); // DefineHotspot "Nuss"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A69)).w(0x1B).w(0x1).w(0xAD).w(0x143).w(0xB9).w(0x154).w(c.g8(g_flags + flag::ROOM1B_MUSHROOM_PRESENT)).w(0x96).w(0x158).w(0x11)); // DefineHotspot "Pilz"
								say({0x0A6E}); // "Warmes Wasser ist irgendwie anders."
							} else {
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A53)).w(0x18).w(0x2).w(0x157).w(0x10F).w(0x190).w(0x118).w(c.g8(g_flags + flag::ROOM1B_LAKE_SHADOW_PRESENT)).w(0x1D6).w(0xFF).w(0x55)); // DefineHotspot "Schatten"
								c.callFar(22, 0x0A4F, Args().w(0x3).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A5C)).w(0x19).w(0x1).w(0x148).w(0x105).w(0x16D).w(0x147).w((!c.g8(g_flags + flag::HELLAMI_LEFT_LAKE))).w(0xB9).w(0x142).w(0x22)); // DefineHotspot "Hellami"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A64)).w(0x1A).w(0x2).w(0x1E2).w(0xF9).w(0x1EC).w(0x101).w(c.g8(g_flags + flag::ROOM1B_SINGLE_NUT_PRESENT)).w(0x1F9).w(0xFF).w(0x55)); // DefineHotspot "Nuss"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A69)).w(0x1B).w(0x1).w(0xAD).w(0x143).w(0xB9).w(0x154).w(c.g8(g_flags + flag::ROOM1B_MUSHROOM_PRESENT)).w(0x96).w(0x158).w(0x11)); // DefineHotspot "Pilz"
								say({0x0A6E}); // "Warmes Wasser ist irgendwie anders."
							}
						} else {
							if (c.g8(g_flags + flag::HAS_NUTS_FROM_LAKE)) {
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A4D)).w(0x17).w(0x2).w(0x18F).w(0x109).w(0x1A1).w(0x112).w(0x0).w(0xCC).w(0x141).w(0xFF88)); // DefineHotspot "Nüsse"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A53)).w(0x18).w(0x2).w(0x157).w(0x10F).w(0x190).w(0x118).w(c.g8(g_flags + flag::ROOM1B_LAKE_SHADOW_PRESENT)).w(0x1D6).w(0xFF).w(0x55)); // DefineHotspot "Schatten"
								c.callFar(22, 0x0A4F, Args().w(0x3).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A5C)).w(0x19).w(0x1).w(0x148).w(0x105).w(0x16D).w(0x147).w((!c.g8(g_flags + flag::HELLAMI_LEFT_LAKE))).w(0xB9).w(0x142).w(0x22)); // DefineHotspot "Hellami"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A64)).w(0x1A).w(0x2).w(0x1E2).w(0xF9).w(0x1EC).w(0x101).w(c.g8(g_flags + flag::ROOM1B_SINGLE_NUT_PRESENT)).w(0x1F9).w(0xFF).w(0x55)); // DefineHotspot "Nuss"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A69)).w(0x1B).w(0x1).w(0xAD).w(0x143).w(0xB9).w(0x154).w(c.g8(g_flags + flag::ROOM1B_MUSHROOM_PRESENT)).w(0x96).w(0x158).w(0x11)); // DefineHotspot "Pilz"
								say({0x0A6E}); // "Warmes Wasser ist irgendwie anders."
							} else {
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A53)).w(0x18).w(0x2).w(0x157).w(0x10F).w(0x190).w(0x118).w(c.g8(g_flags + flag::ROOM1B_LAKE_SHADOW_PRESENT)).w(0x1D6).w(0xFF).w(0x55)); // DefineHotspot "Schatten"
								c.callFar(22, 0x0A4F, Args().w(0x3).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A5C)).w(0x19).w(0x1).w(0x148).w(0x105).w(0x16D).w(0x147).w((!c.g8(g_flags + flag::HELLAMI_LEFT_LAKE))).w(0xB9).w(0x142).w(0x22)); // DefineHotspot "Hellami"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A64)).w(0x1A).w(0x2).w(0x1E2).w(0xF9).w(0x1EC).w(0x101).w(c.g8(g_flags + flag::ROOM1B_SINGLE_NUT_PRESENT)).w(0x1F9).w(0xFF).w(0x55)); // DefineHotspot "Nuss"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A69)).w(0x1B).w(0x1).w(0xAD).w(0x143).w(0xB9).w(0x154).w(c.g8(g_flags + flag::ROOM1B_MUSHROOM_PRESENT)).w(0x96).w(0x158).w(0x11)); // DefineHotspot "Pilz"
								say({0x0A6E}); // "Warmes Wasser ist irgendwie anders."
							}
						}
					}
				}
			}
			break;
		case 0x1A: // Nuss
			c.callFar(22, 0x0003, Args().w(0x1A7).w(0x96).w(0x426).w(0xD721).w(0x5).w(0x0).w(0x1).w(0x1DE).w(0xF5).w(0x9).w(0xB4).w(0x5123).w(0x1A).w(0x14).w(0x0).w(0x1)); // SeqSetup1
			c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x13).w(0x0).w(0x0)); // SetHotspotState
			c.s8(g_flags + flag::ROOM1B_SINGLE_NUT_PRESENT, 0);
			c.s8(g_flags + flag::HAS_GOLAA_NUT, 1);
			break;
		case 0x1B: // Pilz
			c.callFar(22, 0x0003, Args().w(0x38).w(0xA3).w(0x426).w(0xE92E).w(0x5).w(0x0).w(0x1).w(0xAE).w(0x144).w(0x9).w(0xB4).w(0x506C).w(0x1B).w(0x1A).w(0x0).w(0x1)); // SeqSetup1
			c.s8(g_flags + flag::ROOM1B_MUSHROOM_PRESENT, 0);
			c.s8(g_flags + flag::HAS_STINKPILZ, 1);
			c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x29).w(0x0).w(0x0)); // SetHotspotState
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::WALK:
		switch (act) {
		case 0x12: // Pfad
		case 0x13: // Pfad
			c.s8(g_leaveRoom, 1);
			c.s8(g_room, room::R1C_CLIFF_PATH);
			if (c.g8(g_flags + flag::HELLAMI_DIALOG_COMPLETE)) {
				c.s8(g_flags + flag::HELLAMI_LEFT_LAKE, 1);
			}
			break;
		case 0x14: // Weg
			if (c.g8(g_flags + flag::ROOM1B_SWIM_STATE) != 2) {
				c.s8(g_leaveRoom, 1);
				c.s8(g_room, room::R1D_FORK_IN_THE_ROAD);
				if (c.g8(g_flags + flag::HELLAMI_DIALOG_COMPLETE)) {
					c.s8(g_flags + flag::HELLAMI_LEFT_LAKE, 1);
				}
			}
			break;
		case 0x15: // See / Ufer
			if (c.g8(g_flags + flag::ROOM1B_SWIM_STATE)) {
				if (c.g8(g_flags + flag::ROOM1B_SWIM_STATE) == 1) {
					c.callFar(22, 0x0003, Args().w(0x99).w(0x93).w(0x3D7).w(0xA3BF).w(0x7).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A3B)).w(0x12).w(0x2).w(0x3E).w(0x67).w(0x8B).w(0xDA).w(0x0).w(0x6D).w(0xBA).w(0x11)); // DefineHotspot "Pfad"
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A3B)).w(0x13).w(0x2).w(0x8C).w(0xB6).w(0xB0).w(0xCE).w(0x0).w(0x6D).w(0xBA).w(0x11)); // DefineHotspot "Pfad"
					c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0B0A)).w(0x14).w(0x2).w(0x0).w(0x0).w(0x27F).w(0x18F).w(0x1).w(0xCC).w(0x141).w(0xFF88)); // DefineHotspot " "
					c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0B0C)).w(0x15).w(0x2).w(0x0).w(0x122).w(0x280).w(0x18F).w(0x1).w(0xCC).w(0x141).w(0xFF88)); // DefineHotspot "Ufer"
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A48)).w(0x16).w(0x2).w(0x183).w(0xA4).w(0x1ED).w(0xEF).w(0x0).w(0x1D6).w(0xFF).w(0x55)); // DefineHotspot "Baum"
					if (c.g8(g_flags + flag::ROOM1B_NUTS_ON_TREE)) {
						c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A4D)).w(0x17).w(0x2).w(0x193).w(0xD3).w(0x1A1).w(0xE4).w(0x0).w(0x1D6).w(0xFF).w(0x55)); // DefineHotspot "Nüsse"
						if (c.g8(g_flags + flag::ROOM1B_NUTS_FLOATING_IN_LAKE)) {
							c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A4D)).w(0x17).w(0x2).w(0x18F).w(0x109).w(0x1A1).w(0x112).w(0x1).w(0xCC).w(0x141).w(0xFF88)); // DefineHotspot "Nüsse"
							if (c.g8(g_flags + flag::HAS_NUTS_FROM_LAKE)) {
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A4D)).w(0x17).w(0x2).w(0x18F).w(0x109).w(0x1A1).w(0x112).w(0x0).w(0xCC).w(0x141).w(0xFF88)); // DefineHotspot "Nüsse"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A53)).w(0x18).w(0x2).w(0x157).w(0x10F).w(0x190).w(0x118).w(c.g8(g_flags + flag::ROOM1B_LAKE_SHADOW_PRESENT)).w(0xCC).w(0x141).w(0xFF88)); // DefineHotspot "Schatten"
								c.callFar(22, 0x0A4F, Args().w(0x3).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A5C)).w(0x19).w(0x1).w(0x148).w(0x105).w(0x16D).w(0x147).w(0x0).w(0xB9).w(0x142).w(0x22)); // DefineHotspot "Hellami"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A64)).w(0x1A).w(0x2).w(0x1E2).w(0xF9).w(0x1EC).w(0x101).w(0x0).w(0x1F9).w(0xFF).w(0x55)); // DefineHotspot "Nuss"
								c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A69)).w(0x1B).w(0x1).w(0xAD).w(0x143).w(0xB9).w(0x154).w(0x0).w(0x96).w(0x158).w(0x11)); // DefineHotspot "Pilz"
								c.s8(g_flags + flag::ROOM1B_SWIM_STATE, 2);
							} else {
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A53)).w(0x18).w(0x2).w(0x157).w(0x10F).w(0x190).w(0x118).w(c.g8(g_flags + flag::ROOM1B_LAKE_SHADOW_PRESENT)).w(0xCC).w(0x141).w(0xFF88)); // DefineHotspot "Schatten"
								c.callFar(22, 0x0A4F, Args().w(0x3).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A5C)).w(0x19).w(0x1).w(0x148).w(0x105).w(0x16D).w(0x147).w(0x0).w(0xB9).w(0x142).w(0x22)); // DefineHotspot "Hellami"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A64)).w(0x1A).w(0x2).w(0x1E2).w(0xF9).w(0x1EC).w(0x101).w(0x0).w(0x1F9).w(0xFF).w(0x55)); // DefineHotspot "Nuss"
								c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A69)).w(0x1B).w(0x1).w(0xAD).w(0x143).w(0xB9).w(0x154).w(0x0).w(0x96).w(0x158).w(0x11)); // DefineHotspot "Pilz"
								c.s8(g_flags + flag::ROOM1B_SWIM_STATE, 2);
							}
						} else {
							if (c.g8(g_flags + flag::HAS_NUTS_FROM_LAKE)) {
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A4D)).w(0x17).w(0x2).w(0x18F).w(0x109).w(0x1A1).w(0x112).w(0x0).w(0xCC).w(0x141).w(0xFF88)); // DefineHotspot "Nüsse"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A53)).w(0x18).w(0x2).w(0x157).w(0x10F).w(0x190).w(0x118).w(c.g8(g_flags + flag::ROOM1B_LAKE_SHADOW_PRESENT)).w(0xCC).w(0x141).w(0xFF88)); // DefineHotspot "Schatten"
								c.callFar(22, 0x0A4F, Args().w(0x3).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A5C)).w(0x19).w(0x1).w(0x148).w(0x105).w(0x16D).w(0x147).w(0x0).w(0xB9).w(0x142).w(0x22)); // DefineHotspot "Hellami"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A64)).w(0x1A).w(0x2).w(0x1E2).w(0xF9).w(0x1EC).w(0x101).w(0x0).w(0x1F9).w(0xFF).w(0x55)); // DefineHotspot "Nuss"
								c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A69)).w(0x1B).w(0x1).w(0xAD).w(0x143).w(0xB9).w(0x154).w(0x0).w(0x96).w(0x158).w(0x11)); // DefineHotspot "Pilz"
								c.s8(g_flags + flag::ROOM1B_SWIM_STATE, 2);
							} else {
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A53)).w(0x18).w(0x2).w(0x157).w(0x10F).w(0x190).w(0x118).w(c.g8(g_flags + flag::ROOM1B_LAKE_SHADOW_PRESENT)).w(0xCC).w(0x141).w(0xFF88)); // DefineHotspot "Schatten"
								c.callFar(22, 0x0A4F, Args().w(0x3).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A5C)).w(0x19).w(0x1).w(0x148).w(0x105).w(0x16D).w(0x147).w(0x0).w(0xB9).w(0x142).w(0x22)); // DefineHotspot "Hellami"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A64)).w(0x1A).w(0x2).w(0x1E2).w(0xF9).w(0x1EC).w(0x101).w(0x0).w(0x1F9).w(0xFF).w(0x55)); // DefineHotspot "Nuss"
								c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A69)).w(0x1B).w(0x1).w(0xAD).w(0x143).w(0xB9).w(0x154).w(0x0).w(0x96).w(0x158).w(0x11)); // DefineHotspot "Pilz"
								c.s8(g_flags + flag::ROOM1B_SWIM_STATE, 2);
							}
						}
					} else {
						if (c.g8(g_flags + flag::ROOM1B_NUTS_FLOATING_IN_LAKE)) {
							c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A4D)).w(0x17).w(0x2).w(0x18F).w(0x109).w(0x1A1).w(0x112).w(0x1).w(0xCC).w(0x141).w(0xFF88)); // DefineHotspot "Nüsse"
							if (c.g8(g_flags + flag::HAS_NUTS_FROM_LAKE)) {
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A4D)).w(0x17).w(0x2).w(0x18F).w(0x109).w(0x1A1).w(0x112).w(0x0).w(0xCC).w(0x141).w(0xFF88)); // DefineHotspot "Nüsse"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A53)).w(0x18).w(0x2).w(0x157).w(0x10F).w(0x190).w(0x118).w(c.g8(g_flags + flag::ROOM1B_LAKE_SHADOW_PRESENT)).w(0xCC).w(0x141).w(0xFF88)); // DefineHotspot "Schatten"
								c.callFar(22, 0x0A4F, Args().w(0x3).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A5C)).w(0x19).w(0x1).w(0x148).w(0x105).w(0x16D).w(0x147).w(0x0).w(0xB9).w(0x142).w(0x22)); // DefineHotspot "Hellami"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A64)).w(0x1A).w(0x2).w(0x1E2).w(0xF9).w(0x1EC).w(0x101).w(0x0).w(0x1F9).w(0xFF).w(0x55)); // DefineHotspot "Nuss"
								c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A69)).w(0x1B).w(0x1).w(0xAD).w(0x143).w(0xB9).w(0x154).w(0x0).w(0x96).w(0x158).w(0x11)); // DefineHotspot "Pilz"
								c.s8(g_flags + flag::ROOM1B_SWIM_STATE, 2);
							} else {
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A53)).w(0x18).w(0x2).w(0x157).w(0x10F).w(0x190).w(0x118).w(c.g8(g_flags + flag::ROOM1B_LAKE_SHADOW_PRESENT)).w(0xCC).w(0x141).w(0xFF88)); // DefineHotspot "Schatten"
								c.callFar(22, 0x0A4F, Args().w(0x3).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A5C)).w(0x19).w(0x1).w(0x148).w(0x105).w(0x16D).w(0x147).w(0x0).w(0xB9).w(0x142).w(0x22)); // DefineHotspot "Hellami"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A64)).w(0x1A).w(0x2).w(0x1E2).w(0xF9).w(0x1EC).w(0x101).w(0x0).w(0x1F9).w(0xFF).w(0x55)); // DefineHotspot "Nuss"
								c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A69)).w(0x1B).w(0x1).w(0xAD).w(0x143).w(0xB9).w(0x154).w(0x0).w(0x96).w(0x158).w(0x11)); // DefineHotspot "Pilz"
								c.s8(g_flags + flag::ROOM1B_SWIM_STATE, 2);
							}
						} else {
							if (c.g8(g_flags + flag::HAS_NUTS_FROM_LAKE)) {
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A4D)).w(0x17).w(0x2).w(0x18F).w(0x109).w(0x1A1).w(0x112).w(0x0).w(0xCC).w(0x141).w(0xFF88)); // DefineHotspot "Nüsse"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A53)).w(0x18).w(0x2).w(0x157).w(0x10F).w(0x190).w(0x118).w(c.g8(g_flags + flag::ROOM1B_LAKE_SHADOW_PRESENT)).w(0xCC).w(0x141).w(0xFF88)); // DefineHotspot "Schatten"
								c.callFar(22, 0x0A4F, Args().w(0x3).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A5C)).w(0x19).w(0x1).w(0x148).w(0x105).w(0x16D).w(0x147).w(0x0).w(0xB9).w(0x142).w(0x22)); // DefineHotspot "Hellami"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A64)).w(0x1A).w(0x2).w(0x1E2).w(0xF9).w(0x1EC).w(0x101).w(0x0).w(0x1F9).w(0xFF).w(0x55)); // DefineHotspot "Nuss"
								c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A69)).w(0x1B).w(0x1).w(0xAD).w(0x143).w(0xB9).w(0x154).w(0x0).w(0x96).w(0x158).w(0x11)); // DefineHotspot "Pilz"
								c.s8(g_flags + flag::ROOM1B_SWIM_STATE, 2);
							} else {
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A53)).w(0x18).w(0x2).w(0x157).w(0x10F).w(0x190).w(0x118).w(c.g8(g_flags + flag::ROOM1B_LAKE_SHADOW_PRESENT)).w(0xCC).w(0x141).w(0xFF88)); // DefineHotspot "Schatten"
								c.callFar(22, 0x0A4F, Args().w(0x3).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A5C)).w(0x19).w(0x1).w(0x148).w(0x105).w(0x16D).w(0x147).w(0x0).w(0xB9).w(0x142).w(0x22)); // DefineHotspot "Hellami"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A64)).w(0x1A).w(0x2).w(0x1E2).w(0xF9).w(0x1EC).w(0x101).w(0x0).w(0x1F9).w(0xFF).w(0x55)); // DefineHotspot "Nuss"
								c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A69)).w(0x1B).w(0x1).w(0xAD).w(0x143).w(0xB9).w(0x154).w(0x0).w(0x96).w(0x158).w(0x11)); // DefineHotspot "Pilz"
								c.s8(g_flags + flag::ROOM1B_SWIM_STATE, 2);
							}
						}
					}
				} else {
					if (c.g8(g_flags + flag::ROOM1B_SWIM_STATE) == 2) {
						c.callFar(22, 0x0003, Args().w(0x99).w(0x93).w(0x3D8).w(0xD1DE).w(0x7).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
						c.callFar(22, 0x01DA, Args().w(0x5).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0)); // SetObjectStates
						c.s8(g_flags + flag::ROOM1B_SWIM_STATE, 0);
						c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A3B)).w(0x12).w(0x2).w(0x3E).w(0x67).w(0x8B).w(0xDA).w(0x1).w(0x6D).w(0xBA).w(0x11)); // DefineHotspot "Pfad"
						c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A3B)).w(0x13).w(0x2).w(0x8C).w(0xB6).w(0xB0).w(0xCE).w(0x1).w(0x6D).w(0xBA).w(0x11)); // DefineHotspot "Pfad"
						c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A40)).w(0x14).w(0x2).w(0x6).w(0x12F).w(0x56).w(0x15D).w(0x1).w(0xA).w(0x156).w(0x55)); // DefineHotspot "Weg"
						c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A44)).w(0x15).w(0x1).w(0x8C).w(0xF8).w(0x1A7).w(0x129).w(0x1).w(0xCC).w(0x141).w(0xFF88)); // DefineHotspot "See"
						c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A48)).w(0x16).w(0x2).w(0x183).w(0xA4).w(0x1ED).w(0xEF).w(0x1).w(0x1D6).w(0xFF).w(0x55)); // DefineHotspot "Baum"
						if (c.g8(g_flags + flag::ROOM1B_NUTS_ON_TREE)) {
							c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A4D)).w(0x17).w(0x2).w(0x193).w(0xD3).w(0x1A1).w(0xE4).w(0x1).w(0x1D6).w(0xFF).w(0x55)); // DefineHotspot "Nüsse"
							if (c.g8(g_flags + flag::ROOM1B_NUTS_FLOATING_IN_LAKE)) {
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A4D)).w(0x17).w(0x2).w(0x18F).w(0x109).w(0x1A1).w(0x112).w(0x1).w(0xCC).w(0x141).w(0xFF88)); // DefineHotspot "Nüsse"
								if (c.g8(g_flags + flag::HAS_NUTS_FROM_LAKE)) {
									c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A4D)).w(0x17).w(0x2).w(0x18F).w(0x109).w(0x1A1).w(0x112).w(0x0).w(0xCC).w(0x141).w(0xFF88)); // DefineHotspot "Nüsse"
									c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A53)).w(0x18).w(0x2).w(0x157).w(0x10F).w(0x190).w(0x118).w(c.g8(g_flags + flag::ROOM1B_LAKE_SHADOW_PRESENT)).w(0x1D6).w(0xFF).w(0x55)); // DefineHotspot "Schatten"
									c.callFar(22, 0x0A4F, Args().w(0x3).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A5C)).w(0x19).w(0x1).w(0x148).w(0x105).w(0x16D).w(0x147).w((!c.g8(g_flags + flag::HELLAMI_LEFT_LAKE))).w(0xB9).w(0x142).w(0x22)); // DefineHotspot "Hellami"
									c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A64)).w(0x1A).w(0x2).w(0x1E2).w(0xF9).w(0x1EC).w(0x101).w(c.g8(g_flags + flag::ROOM1B_SINGLE_NUT_PRESENT)).w(0x1F9).w(0xFF).w(0x55)); // DefineHotspot "Nuss"
									c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A69)).w(0x1B).w(0x1).w(0xAD).w(0x143).w(0xB9).w(0x154).w(c.g8(g_flags + flag::ROOM1B_MUSHROOM_PRESENT)).w(0x96).w(0x158).w(0x11)); // DefineHotspot "Pilz"
									say({0x0A6E}); // "Warmes Wasser ist irgendwie anders."
								} else {
									c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A53)).w(0x18).w(0x2).w(0x157).w(0x10F).w(0x190).w(0x118).w(c.g8(g_flags + flag::ROOM1B_LAKE_SHADOW_PRESENT)).w(0x1D6).w(0xFF).w(0x55)); // DefineHotspot "Schatten"
									c.callFar(22, 0x0A4F, Args().w(0x3).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A5C)).w(0x19).w(0x1).w(0x148).w(0x105).w(0x16D).w(0x147).w((!c.g8(g_flags + flag::HELLAMI_LEFT_LAKE))).w(0xB9).w(0x142).w(0x22)); // DefineHotspot "Hellami"
									c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A64)).w(0x1A).w(0x2).w(0x1E2).w(0xF9).w(0x1EC).w(0x101).w(c.g8(g_flags + flag::ROOM1B_SINGLE_NUT_PRESENT)).w(0x1F9).w(0xFF).w(0x55)); // DefineHotspot "Nuss"
									c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A69)).w(0x1B).w(0x1).w(0xAD).w(0x143).w(0xB9).w(0x154).w(c.g8(g_flags + flag::ROOM1B_MUSHROOM_PRESENT)).w(0x96).w(0x158).w(0x11)); // DefineHotspot "Pilz"
									say({0x0A6E}); // "Warmes Wasser ist irgendwie anders."
								}
							} else {
								if (c.g8(g_flags + flag::HAS_NUTS_FROM_LAKE)) {
									c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A4D)).w(0x17).w(0x2).w(0x18F).w(0x109).w(0x1A1).w(0x112).w(0x0).w(0xCC).w(0x141).w(0xFF88)); // DefineHotspot "Nüsse"
									c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A53)).w(0x18).w(0x2).w(0x157).w(0x10F).w(0x190).w(0x118).w(c.g8(g_flags + flag::ROOM1B_LAKE_SHADOW_PRESENT)).w(0x1D6).w(0xFF).w(0x55)); // DefineHotspot "Schatten"
									c.callFar(22, 0x0A4F, Args().w(0x3).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A5C)).w(0x19).w(0x1).w(0x148).w(0x105).w(0x16D).w(0x147).w((!c.g8(g_flags + flag::HELLAMI_LEFT_LAKE))).w(0xB9).w(0x142).w(0x22)); // DefineHotspot "Hellami"
									c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A64)).w(0x1A).w(0x2).w(0x1E2).w(0xF9).w(0x1EC).w(0x101).w(c.g8(g_flags + flag::ROOM1B_SINGLE_NUT_PRESENT)).w(0x1F9).w(0xFF).w(0x55)); // DefineHotspot "Nuss"
									c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A69)).w(0x1B).w(0x1).w(0xAD).w(0x143).w(0xB9).w(0x154).w(c.g8(g_flags + flag::ROOM1B_MUSHROOM_PRESENT)).w(0x96).w(0x158).w(0x11)); // DefineHotspot "Pilz"
									say({0x0A6E}); // "Warmes Wasser ist irgendwie anders."
								} else {
									c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A53)).w(0x18).w(0x2).w(0x157).w(0x10F).w(0x190).w(0x118).w(c.g8(g_flags + flag::ROOM1B_LAKE_SHADOW_PRESENT)).w(0x1D6).w(0xFF).w(0x55)); // DefineHotspot "Schatten"
									c.callFar(22, 0x0A4F, Args().w(0x3).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A5C)).w(0x19).w(0x1).w(0x148).w(0x105).w(0x16D).w(0x147).w((!c.g8(g_flags + flag::HELLAMI_LEFT_LAKE))).w(0xB9).w(0x142).w(0x22)); // DefineHotspot "Hellami"
									c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A64)).w(0x1A).w(0x2).w(0x1E2).w(0xF9).w(0x1EC).w(0x101).w(c.g8(g_flags + flag::ROOM1B_SINGLE_NUT_PRESENT)).w(0x1F9).w(0xFF).w(0x55)); // DefineHotspot "Nuss"
									c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A69)).w(0x1B).w(0x1).w(0xAD).w(0x143).w(0xB9).w(0x154).w(c.g8(g_flags + flag::ROOM1B_MUSHROOM_PRESENT)).w(0x96).w(0x158).w(0x11)); // DefineHotspot "Pilz"
									say({0x0A6E}); // "Warmes Wasser ist irgendwie anders."
								}
							}
						} else {
							if (c.g8(g_flags + flag::ROOM1B_NUTS_FLOATING_IN_LAKE)) {
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A4D)).w(0x17).w(0x2).w(0x18F).w(0x109).w(0x1A1).w(0x112).w(0x1).w(0xCC).w(0x141).w(0xFF88)); // DefineHotspot "Nüsse"
								if (c.g8(g_flags + flag::HAS_NUTS_FROM_LAKE)) {
									c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A4D)).w(0x17).w(0x2).w(0x18F).w(0x109).w(0x1A1).w(0x112).w(0x0).w(0xCC).w(0x141).w(0xFF88)); // DefineHotspot "Nüsse"
									c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A53)).w(0x18).w(0x2).w(0x157).w(0x10F).w(0x190).w(0x118).w(c.g8(g_flags + flag::ROOM1B_LAKE_SHADOW_PRESENT)).w(0x1D6).w(0xFF).w(0x55)); // DefineHotspot "Schatten"
									c.callFar(22, 0x0A4F, Args().w(0x3).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A5C)).w(0x19).w(0x1).w(0x148).w(0x105).w(0x16D).w(0x147).w((!c.g8(g_flags + flag::HELLAMI_LEFT_LAKE))).w(0xB9).w(0x142).w(0x22)); // DefineHotspot "Hellami"
									c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A64)).w(0x1A).w(0x2).w(0x1E2).w(0xF9).w(0x1EC).w(0x101).w(c.g8(g_flags + flag::ROOM1B_SINGLE_NUT_PRESENT)).w(0x1F9).w(0xFF).w(0x55)); // DefineHotspot "Nuss"
									c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A69)).w(0x1B).w(0x1).w(0xAD).w(0x143).w(0xB9).w(0x154).w(c.g8(g_flags + flag::ROOM1B_MUSHROOM_PRESENT)).w(0x96).w(0x158).w(0x11)); // DefineHotspot "Pilz"
									say({0x0A6E}); // "Warmes Wasser ist irgendwie anders."
								} else {
									c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A53)).w(0x18).w(0x2).w(0x157).w(0x10F).w(0x190).w(0x118).w(c.g8(g_flags + flag::ROOM1B_LAKE_SHADOW_PRESENT)).w(0x1D6).w(0xFF).w(0x55)); // DefineHotspot "Schatten"
									c.callFar(22, 0x0A4F, Args().w(0x3).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A5C)).w(0x19).w(0x1).w(0x148).w(0x105).w(0x16D).w(0x147).w((!c.g8(g_flags + flag::HELLAMI_LEFT_LAKE))).w(0xB9).w(0x142).w(0x22)); // DefineHotspot "Hellami"
									c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A64)).w(0x1A).w(0x2).w(0x1E2).w(0xF9).w(0x1EC).w(0x101).w(c.g8(g_flags + flag::ROOM1B_SINGLE_NUT_PRESENT)).w(0x1F9).w(0xFF).w(0x55)); // DefineHotspot "Nuss"
									c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A69)).w(0x1B).w(0x1).w(0xAD).w(0x143).w(0xB9).w(0x154).w(c.g8(g_flags + flag::ROOM1B_MUSHROOM_PRESENT)).w(0x96).w(0x158).w(0x11)); // DefineHotspot "Pilz"
									say({0x0A6E}); // "Warmes Wasser ist irgendwie anders."
								}
							} else {
								if (c.g8(g_flags + flag::HAS_NUTS_FROM_LAKE)) {
									c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A4D)).w(0x17).w(0x2).w(0x18F).w(0x109).w(0x1A1).w(0x112).w(0x0).w(0xCC).w(0x141).w(0xFF88)); // DefineHotspot "Nüsse"
									c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A53)).w(0x18).w(0x2).w(0x157).w(0x10F).w(0x190).w(0x118).w(c.g8(g_flags + flag::ROOM1B_LAKE_SHADOW_PRESENT)).w(0x1D6).w(0xFF).w(0x55)); // DefineHotspot "Schatten"
									c.callFar(22, 0x0A4F, Args().w(0x3).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A5C)).w(0x19).w(0x1).w(0x148).w(0x105).w(0x16D).w(0x147).w((!c.g8(g_flags + flag::HELLAMI_LEFT_LAKE))).w(0xB9).w(0x142).w(0x22)); // DefineHotspot "Hellami"
									c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A64)).w(0x1A).w(0x2).w(0x1E2).w(0xF9).w(0x1EC).w(0x101).w(c.g8(g_flags + flag::ROOM1B_SINGLE_NUT_PRESENT)).w(0x1F9).w(0xFF).w(0x55)); // DefineHotspot "Nuss"
									c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A69)).w(0x1B).w(0x1).w(0xAD).w(0x143).w(0xB9).w(0x154).w(c.g8(g_flags + flag::ROOM1B_MUSHROOM_PRESENT)).w(0x96).w(0x158).w(0x11)); // DefineHotspot "Pilz"
									say({0x0A6E}); // "Warmes Wasser ist irgendwie anders."
								} else {
									c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A53)).w(0x18).w(0x2).w(0x157).w(0x10F).w(0x190).w(0x118).w(c.g8(g_flags + flag::ROOM1B_LAKE_SHADOW_PRESENT)).w(0x1D6).w(0xFF).w(0x55)); // DefineHotspot "Schatten"
									c.callFar(22, 0x0A4F, Args().w(0x3).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A5C)).w(0x19).w(0x1).w(0x148).w(0x105).w(0x16D).w(0x147).w((!c.g8(g_flags + flag::HELLAMI_LEFT_LAKE))).w(0xB9).w(0x142).w(0x22)); // DefineHotspot "Hellami"
									c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A64)).w(0x1A).w(0x2).w(0x1E2).w(0xF9).w(0x1EC).w(0x101).w(c.g8(g_flags + flag::ROOM1B_SINGLE_NUT_PRESENT)).w(0x1F9).w(0xFF).w(0x55)); // DefineHotspot "Nuss"
									c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A69)).w(0x1B).w(0x1).w(0xAD).w(0x143).w(0xB9).w(0x154).w(c.g8(g_flags + flag::ROOM1B_MUSHROOM_PRESENT)).w(0x96).w(0x158).w(0x11)); // DefineHotspot "Pilz"
									say({0x0A6E}); // "Warmes Wasser ist irgendwie anders."
								}
							}
						}
					}
				}
			} else {
				c.s8(g_flags + flag::ROOM1B_SWIM_STATE, 1);
				if (c.g8(g_flags + flag::ROOM1B_LAKE_SHADOW_PRESENT)) {
					say({0x0AD8}); // "Ich weiß nicht... dieser Schatten da im Wasser..."
				} else {
					say({0x0A93, 0x0AB2}); // "In dieses eiskalte Wasser... ?"
				}
			}
			break;
		case 0x17: // Nüsse
			if (c.g8(g_flags + flag::ROOM1B_SWIM_STATE) == 2) {
				if (c.g8(g_flags + flag::ROOM1B_LAKE_SHADOW_PRESENT)) {
					c.callFar(22, 0x0003, Args().w(0x99).w(0x93).w(0x3DA).w(0x8032).w(0x7).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
					c.callFar(22, 0x01DA, Args().w(0x5).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0)); // SetObjectStates
					c.s8(g_flags + flag::ROOM1B_SWIM_STATE, 0);
					c.s8(g_flags + flag::GAME_OVER, 1);
					c.s8(g_chapter, 14);
				} else {
					c.s8(g_flags + flag::ROOM1B_NUTS_FLOATING_IN_LAKE, 0);
					c.s8(g_flags + flag::HAS_NUTS_FROM_LAKE, 1);
					c.callFar(22, 0x0003, Args().w(0x99).w(0x93).w(0x3DC).w(0x43B0).w(0x7).w(0x0).w(0x1).w(0x153).w(0xFB).w(0x9).w(0xB1).w(0x276F).w(0x17).w(0x15).w(0x0).w(0x1)); // SeqSetup1
					c.callFar(22, 0x01DA, Args().w(0x5).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0)); // SetObjectStates
					c.s8(g_flags + flag::ROOM1B_SWIM_STATE, 0);
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A3B)).w(0x12).w(0x2).w(0x3E).w(0x67).w(0x8B).w(0xDA).w(0x1).w(0x6D).w(0xBA).w(0x11)); // DefineHotspot "Pfad"
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A3B)).w(0x13).w(0x2).w(0x8C).w(0xB6).w(0xB0).w(0xCE).w(0x1).w(0x6D).w(0xBA).w(0x11)); // DefineHotspot "Pfad"
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A40)).w(0x14).w(0x2).w(0x6).w(0x12F).w(0x56).w(0x15D).w(0x1).w(0xA).w(0x156).w(0x55)); // DefineHotspot "Weg"
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A44)).w(0x15).w(0x1).w(0x8C).w(0xF8).w(0x1A7).w(0x129).w(0x1).w(0xCC).w(0x141).w(0xFF88)); // DefineHotspot "See"
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A48)).w(0x16).w(0x2).w(0x183).w(0xA4).w(0x1ED).w(0xEF).w(0x1).w(0x1D6).w(0xFF).w(0x55)); // DefineHotspot "Baum"
					if (c.g8(g_flags + flag::ROOM1B_NUTS_ON_TREE)) {
						c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A4D)).w(0x17).w(0x2).w(0x193).w(0xD3).w(0x1A1).w(0xE4).w(0x1).w(0x1D6).w(0xFF).w(0x55)); // DefineHotspot "Nüsse"
						if (c.g8(g_flags + flag::ROOM1B_NUTS_FLOATING_IN_LAKE)) {
							c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A4D)).w(0x17).w(0x2).w(0x18F).w(0x109).w(0x1A1).w(0x112).w(0x1).w(0xCC).w(0x141).w(0xFF88)); // DefineHotspot "Nüsse"
							if (c.g8(g_flags + flag::HAS_NUTS_FROM_LAKE)) {
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A4D)).w(0x17).w(0x2).w(0x18F).w(0x109).w(0x1A1).w(0x112).w(0x0).w(0xCC).w(0x141).w(0xFF88)); // DefineHotspot "Nüsse"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A53)).w(0x18).w(0x2).w(0x157).w(0x10F).w(0x190).w(0x118).w(c.g8(g_flags + flag::ROOM1B_LAKE_SHADOW_PRESENT)).w(0x1D6).w(0xFF).w(0x55)); // DefineHotspot "Schatten"
								c.callFar(22, 0x0A4F, Args().w(0x3).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A5C)).w(0x19).w(0x1).w(0x148).w(0x105).w(0x16D).w(0x147).w((!c.g8(g_flags + flag::HELLAMI_LEFT_LAKE))).w(0xB9).w(0x142).w(0x22)); // DefineHotspot "Hellami"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A64)).w(0x1A).w(0x2).w(0x1E2).w(0xF9).w(0x1EC).w(0x101).w(c.g8(g_flags + flag::ROOM1B_SINGLE_NUT_PRESENT)).w(0x1F9).w(0xFF).w(0x55)); // DefineHotspot "Nuss"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A69)).w(0x1B).w(0x1).w(0xAD).w(0x143).w(0xB9).w(0x154).w(c.g8(g_flags + flag::ROOM1B_MUSHROOM_PRESENT)).w(0x96).w(0x158).w(0x11)); // DefineHotspot "Pilz"
								say({0x0A6E}); // "Warmes Wasser ist irgendwie anders."
							} else {
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A53)).w(0x18).w(0x2).w(0x157).w(0x10F).w(0x190).w(0x118).w(c.g8(g_flags + flag::ROOM1B_LAKE_SHADOW_PRESENT)).w(0x1D6).w(0xFF).w(0x55)); // DefineHotspot "Schatten"
								c.callFar(22, 0x0A4F, Args().w(0x3).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A5C)).w(0x19).w(0x1).w(0x148).w(0x105).w(0x16D).w(0x147).w((!c.g8(g_flags + flag::HELLAMI_LEFT_LAKE))).w(0xB9).w(0x142).w(0x22)); // DefineHotspot "Hellami"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A64)).w(0x1A).w(0x2).w(0x1E2).w(0xF9).w(0x1EC).w(0x101).w(c.g8(g_flags + flag::ROOM1B_SINGLE_NUT_PRESENT)).w(0x1F9).w(0xFF).w(0x55)); // DefineHotspot "Nuss"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A69)).w(0x1B).w(0x1).w(0xAD).w(0x143).w(0xB9).w(0x154).w(c.g8(g_flags + flag::ROOM1B_MUSHROOM_PRESENT)).w(0x96).w(0x158).w(0x11)); // DefineHotspot "Pilz"
								say({0x0A6E}); // "Warmes Wasser ist irgendwie anders."
							}
						} else {
							if (c.g8(g_flags + flag::HAS_NUTS_FROM_LAKE)) {
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A4D)).w(0x17).w(0x2).w(0x18F).w(0x109).w(0x1A1).w(0x112).w(0x0).w(0xCC).w(0x141).w(0xFF88)); // DefineHotspot "Nüsse"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A53)).w(0x18).w(0x2).w(0x157).w(0x10F).w(0x190).w(0x118).w(c.g8(g_flags + flag::ROOM1B_LAKE_SHADOW_PRESENT)).w(0x1D6).w(0xFF).w(0x55)); // DefineHotspot "Schatten"
								c.callFar(22, 0x0A4F, Args().w(0x3).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A5C)).w(0x19).w(0x1).w(0x148).w(0x105).w(0x16D).w(0x147).w((!c.g8(g_flags + flag::HELLAMI_LEFT_LAKE))).w(0xB9).w(0x142).w(0x22)); // DefineHotspot "Hellami"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A64)).w(0x1A).w(0x2).w(0x1E2).w(0xF9).w(0x1EC).w(0x101).w(c.g8(g_flags + flag::ROOM1B_SINGLE_NUT_PRESENT)).w(0x1F9).w(0xFF).w(0x55)); // DefineHotspot "Nuss"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A69)).w(0x1B).w(0x1).w(0xAD).w(0x143).w(0xB9).w(0x154).w(c.g8(g_flags + flag::ROOM1B_MUSHROOM_PRESENT)).w(0x96).w(0x158).w(0x11)); // DefineHotspot "Pilz"
								say({0x0A6E}); // "Warmes Wasser ist irgendwie anders."
							} else {
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A53)).w(0x18).w(0x2).w(0x157).w(0x10F).w(0x190).w(0x118).w(c.g8(g_flags + flag::ROOM1B_LAKE_SHADOW_PRESENT)).w(0x1D6).w(0xFF).w(0x55)); // DefineHotspot "Schatten"
								c.callFar(22, 0x0A4F, Args().w(0x3).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A5C)).w(0x19).w(0x1).w(0x148).w(0x105).w(0x16D).w(0x147).w((!c.g8(g_flags + flag::HELLAMI_LEFT_LAKE))).w(0xB9).w(0x142).w(0x22)); // DefineHotspot "Hellami"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A64)).w(0x1A).w(0x2).w(0x1E2).w(0xF9).w(0x1EC).w(0x101).w(c.g8(g_flags + flag::ROOM1B_SINGLE_NUT_PRESENT)).w(0x1F9).w(0xFF).w(0x55)); // DefineHotspot "Nuss"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A69)).w(0x1B).w(0x1).w(0xAD).w(0x143).w(0xB9).w(0x154).w(c.g8(g_flags + flag::ROOM1B_MUSHROOM_PRESENT)).w(0x96).w(0x158).w(0x11)); // DefineHotspot "Pilz"
								say({0x0A6E}); // "Warmes Wasser ist irgendwie anders."
							}
						}
					} else {
						if (c.g8(g_flags + flag::ROOM1B_NUTS_FLOATING_IN_LAKE)) {
							c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A4D)).w(0x17).w(0x2).w(0x18F).w(0x109).w(0x1A1).w(0x112).w(0x1).w(0xCC).w(0x141).w(0xFF88)); // DefineHotspot "Nüsse"
							if (c.g8(g_flags + flag::HAS_NUTS_FROM_LAKE)) {
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A4D)).w(0x17).w(0x2).w(0x18F).w(0x109).w(0x1A1).w(0x112).w(0x0).w(0xCC).w(0x141).w(0xFF88)); // DefineHotspot "Nüsse"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A53)).w(0x18).w(0x2).w(0x157).w(0x10F).w(0x190).w(0x118).w(c.g8(g_flags + flag::ROOM1B_LAKE_SHADOW_PRESENT)).w(0x1D6).w(0xFF).w(0x55)); // DefineHotspot "Schatten"
								c.callFar(22, 0x0A4F, Args().w(0x3).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A5C)).w(0x19).w(0x1).w(0x148).w(0x105).w(0x16D).w(0x147).w((!c.g8(g_flags + flag::HELLAMI_LEFT_LAKE))).w(0xB9).w(0x142).w(0x22)); // DefineHotspot "Hellami"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A64)).w(0x1A).w(0x2).w(0x1E2).w(0xF9).w(0x1EC).w(0x101).w(c.g8(g_flags + flag::ROOM1B_SINGLE_NUT_PRESENT)).w(0x1F9).w(0xFF).w(0x55)); // DefineHotspot "Nuss"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A69)).w(0x1B).w(0x1).w(0xAD).w(0x143).w(0xB9).w(0x154).w(c.g8(g_flags + flag::ROOM1B_MUSHROOM_PRESENT)).w(0x96).w(0x158).w(0x11)); // DefineHotspot "Pilz"
								say({0x0A6E}); // "Warmes Wasser ist irgendwie anders."
							} else {
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A53)).w(0x18).w(0x2).w(0x157).w(0x10F).w(0x190).w(0x118).w(c.g8(g_flags + flag::ROOM1B_LAKE_SHADOW_PRESENT)).w(0x1D6).w(0xFF).w(0x55)); // DefineHotspot "Schatten"
								c.callFar(22, 0x0A4F, Args().w(0x3).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A5C)).w(0x19).w(0x1).w(0x148).w(0x105).w(0x16D).w(0x147).w((!c.g8(g_flags + flag::HELLAMI_LEFT_LAKE))).w(0xB9).w(0x142).w(0x22)); // DefineHotspot "Hellami"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A64)).w(0x1A).w(0x2).w(0x1E2).w(0xF9).w(0x1EC).w(0x101).w(c.g8(g_flags + flag::ROOM1B_SINGLE_NUT_PRESENT)).w(0x1F9).w(0xFF).w(0x55)); // DefineHotspot "Nuss"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A69)).w(0x1B).w(0x1).w(0xAD).w(0x143).w(0xB9).w(0x154).w(c.g8(g_flags + flag::ROOM1B_MUSHROOM_PRESENT)).w(0x96).w(0x158).w(0x11)); // DefineHotspot "Pilz"
								say({0x0A6E}); // "Warmes Wasser ist irgendwie anders."
							}
						} else {
							if (c.g8(g_flags + flag::HAS_NUTS_FROM_LAKE)) {
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A4D)).w(0x17).w(0x2).w(0x18F).w(0x109).w(0x1A1).w(0x112).w(0x0).w(0xCC).w(0x141).w(0xFF88)); // DefineHotspot "Nüsse"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A53)).w(0x18).w(0x2).w(0x157).w(0x10F).w(0x190).w(0x118).w(c.g8(g_flags + flag::ROOM1B_LAKE_SHADOW_PRESENT)).w(0x1D6).w(0xFF).w(0x55)); // DefineHotspot "Schatten"
								c.callFar(22, 0x0A4F, Args().w(0x3).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A5C)).w(0x19).w(0x1).w(0x148).w(0x105).w(0x16D).w(0x147).w((!c.g8(g_flags + flag::HELLAMI_LEFT_LAKE))).w(0xB9).w(0x142).w(0x22)); // DefineHotspot "Hellami"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A64)).w(0x1A).w(0x2).w(0x1E2).w(0xF9).w(0x1EC).w(0x101).w(c.g8(g_flags + flag::ROOM1B_SINGLE_NUT_PRESENT)).w(0x1F9).w(0xFF).w(0x55)); // DefineHotspot "Nuss"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A69)).w(0x1B).w(0x1).w(0xAD).w(0x143).w(0xB9).w(0x154).w(c.g8(g_flags + flag::ROOM1B_MUSHROOM_PRESENT)).w(0x96).w(0x158).w(0x11)); // DefineHotspot "Pilz"
								say({0x0A6E}); // "Warmes Wasser ist irgendwie anders."
							} else {
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A53)).w(0x18).w(0x2).w(0x157).w(0x10F).w(0x190).w(0x118).w(c.g8(g_flags + flag::ROOM1B_LAKE_SHADOW_PRESENT)).w(0x1D6).w(0xFF).w(0x55)); // DefineHotspot "Schatten"
								c.callFar(22, 0x0A4F, Args().w(0x3).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A5C)).w(0x19).w(0x1).w(0x148).w(0x105).w(0x16D).w(0x147).w((!c.g8(g_flags + flag::HELLAMI_LEFT_LAKE))).w(0xB9).w(0x142).w(0x22)); // DefineHotspot "Hellami"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A64)).w(0x1A).w(0x2).w(0x1E2).w(0xF9).w(0x1EC).w(0x101).w(c.g8(g_flags + flag::ROOM1B_SINGLE_NUT_PRESENT)).w(0x1F9).w(0xFF).w(0x55)); // DefineHotspot "Nuss"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0A69)).w(0x1B).w(0x1).w(0xAD).w(0x143).w(0xB9).w(0x154).w(c.g8(g_flags + flag::ROOM1B_MUSHROOM_PRESENT)).w(0x96).w(0x158).w(0x11)); // DefineHotspot "Pilz"
								say({0x0A6E}); // "Warmes Wasser ist irgendwie anders."
							}
						}
					}
				}
			}
			break;
		case 0x18: // Schatten
			if (c.g8(g_flags + flag::ROOM1B_SWIM_STATE) == 2) {
				c.callFar(22, 0x0003, Args().w(0x99).w(0x93).w(0x3DA).w(0x8032).w(0x7).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
				c.callFar(22, 0x01DA, Args().w(0x5).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0)); // SetObjectStates
				c.s8(g_flags + flag::ROOM1B_SWIM_STATE, 0);
				c.s8(g_flags + flag::GAME_OVER, 1);
				c.s8(g_chapter, 14);
			}
			break;
		}
		break;
	case verb::onItem(verb::THROW_AT):
		switch (act) {
		case 0x9DC: // Drachenfeuer + Schatten
			c.s8(g_flags + flag::ROOM1B_LAKE_SHADOW_PRESENT, 0);
			c.callFar(22, 0x0003, Args().w(0x14E).w(0x92).w(0x3DF).w(0x3BAE).w(0x0).w(0x2).w(0x1).w(0x153).w(0xFB).w(0x9).w(0xB1).w(0x1A41).w(0x18).w(0xFFFF).w(0x19).w(0x1)); // SeqSetup1
			say({0x0E13}); // "Treffer."
			break;
		default:
			defaultResponse(c);
		}
		break;
	default:
		defaultResponse(c);
	}
}

// procedure Room1CAction   (9:38F4), derived by tools/derive_room.py
void Room1CAction(Ctx &c) {
	constexpr int SEG = 9;
	auto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x37D9, l); };
	uint16_t verb = c.g16(g_verb), act = c.g16(g_action);
	switch (verb) {
	case verb::EXAMINE:
		switch (act) {
		case 0x12: // Felswand
			say({0x3879, 0x38A6}); // "Ohne eine passende Ausrüstung kommt man dort"
			break;
		case 0x13: // Pfad
			say({0x38B4}); // "Da gehts runter in Richtung des Bergsees."
			break;
		case 0x18: // Objekt
			say({0x38DE}); // "Was ist denn das... ?"
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::TAKE:
		switch (act) {
		case 0x14: // Stein
		case 0x15: // Stein
		case 0x16: // Stein
		case 0x17: // Stein
			say({0x381B, 0x3838}); // "Der Stein ist ziemlich groß."
			break;
		case 0x18: // Objekt
			c.callFar(22, 0x0003, Args().w(0x2F).w(0xB2).w(0x429).w(0x3195).w(0x5).w(0x0).w(0x1).w(0x3D).w(0x139).w(0x9).w(0xB4).w(0x8230).w(0x18).w(0x13).w(0x0).w(0x1)); // SeqSetup1
			say({0x3858}); // "Sieh an ! Ein Polizeiabzeichen !"
			c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x2D).w(0x0).w(0x0)); // SetHotspotState
			c.s8(g_flags + flag::ROOM1C_BADGE_TAKEN, 1);
			c.s8(g_flags + flag::ROOM1C_BADGE_REVEALED, 0);
			break;
		}
		break;
	case verb::SHOVE:
		switch (act) {
		case 0x14: // Stein
			c.callFar(22, 0x0003, Args().w(0x2F).w(0xB2).w(0x428).w(0x72A1).w(0x5).w(0x0).w(0x1).w(0x3D).w(0x139).w(0x9).w(0xB4).w(0x7B30).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
			c.s8(g_flags + flag::ROOM1C_STONE_UNMOVED, 0);
			c.s8(g_flags + flag::ROOM1C_BADGE_REVEALED, 1);
			c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0xB).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x37DA)).w(0x14).w(0x1).w(0x52).w(0x13C).w(0x6D).w(0x156).w(0x0).w(0x8F).w(0x163).w(0x66)); // DefineHotspot "Stein"
			c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x37E0)).w(0x18).w(0x1).w(0x46).w(0x143).w(0x70).w(0x15C).w(c.g8(g_flags + flag::ROOM1C_BADGE_REVEALED)).w(0x8F).w(0x163).w(0x66)); // DefineHotspot "Objekt"
			break;
		case 0x15: // Stein
		case 0x16: // Stein
		case 0x17: // Stein
			say({0x37E7, 0x3809}); // "Den Stein kann ich nicht bewegen."
			break;
		}
		break;
	case verb::WALK:
		switch (act) {
		case 0x12: // Felswand
			if (!c.g8(g_flags + flag::BOUGHT_CLIMBING_GEAR)) {
				say({0x37A9}); // "Ohne Kletterausrüstung komme ich da nicht hoch."
			}
			break;
		case 0x13: // Pfad
			c.s8(g_leaveRoom, 1);
			c.s8(g_room, room::R1B_MOUNTAIN_LAKE);
			break;
		}
		break;
	case verb::onItem(verb::USE_WITH):
		switch (act) {
		case 0xB02: // Ausrüstung + Felswand
			c.callFar(22, 0x0003, Args().w(0xFF).w(0x0).w(0x3E9).w(0x9F66).w(0x0).w(0x2).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
			c.s8(g_leaveRoom, 1);
			c.s8(g_room, room::R27_CAVE_BUSH);
			break;
		default:
			defaultResponse(c);
		}
		break;
	default:
		defaultResponse(c);
	}
}

// procedure Room1DAction   (7:3F2C), derived by tools/derive_room.py
void Room1DAction(Ctx &c) {
	uint16_t verb = c.g16(g_verb), act = c.g16(g_action);
	switch (verb) {
	case verb::WALK:
		switch (act) {
		case 0x12: // Ortschaft
			if (c.g8(g_flags + flag::ROOM1E_VISITED)) {
				c.s8(g_leaveRoom, 1);
				c.s8(g_room, room::R23_GROCERY_STREET);
			} else {
				c.s8(g_leaveRoom, 1);
				c.s8(g_room, room::R1E_DRAGON_FACE_STATUE);
			}
			break;
		case 0x13: // Wegabzweigung
			c.s8(g_leaveRoom, 1);
			c.s8(g_room, room::R1E_DRAGON_FACE_STATUE);
			break;
		case 0x14: // Weg
			c.s8(g_leaveRoom, 1);
			c.s8(g_room, room::R1B_MOUNTAIN_LAKE);
			break;
		default:
			defaultResponse(c);
		}
		break;
	default:
		defaultResponse(c);
	}
}

// procedure Room1EAction   (10:03AE), derived by tools/derive_room.py
void Room1EAction(Ctx &c) {
	constexpr int SEG = 10;
	auto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x0028, l); };
	uint16_t verb = c.g16(g_verb), act = c.g16(g_action);
	switch (verb) {
	case verb::EXAMINE:
		switch (act) {
		case 0x12: // Weg
			say({0x0029}); // "Da führt ein Weg weiter..."
			break;
		case 0x13: // Bergpfad
			say({0x0044}); // "Das ist der Pfad hinauf in die Berge."
			break;
		case 0x14: // Statue
			say({0x006A, 0x0080, 0x00A2}); // "Eine Drachenstatue..."
			break;
		case 0x15: // Drachengesicht
			say({0x00D2, 0x00ED}); // "Vielleicht das Wahrzeichen"
			break;
		case 0x16: // linkes Auge
			if (c.g8(g_flags + flag::ROOM1E_GEM_IN_LEFT_EYE)) {
				say({0x0103, 0x012E}); // "Da steckt ein Edelstein in der Augenhöhle."
			} else {
				say({0x014D, 0x0164}); // "Eine leere Augenhöhle."
			}
			break;
		case 0x17: // rechtes Auge
			if (c.g8(g_flags + flag::ROOM1E_GEM_IN_RIGHT_EYE)) {
				say({0x0172, 0x0195}); // "Da ist der Edelstein, den ich dort"
			} else {
				say({0x014D, 0x0164}); // "Eine leere Augenhöhle."
			}
			break;
		case 0x18: // Vertiefung
			if (c.g8(g_flags + flag::ROOM1E_GEM_HORN_IN_FOREHEAD)) {
				say({0x01AA, 0x01D3}); // "Da steckt ein kleines Horn aus Edelstein"
			} else {
				say({0x01E6, 0x0200}); // "Da ist eine Vertiefung..."
			}
			break;
		case 0x19: // Maul
			say({0x0205, 0x0229, 0x0244, 0x0264}); // "Soweit ich weiß, speien die Drachen"
			break;
		case 0x1A: // Schlucht
			say({0x0286, 0x0297, 0x02B8}); // "Ganz schön tief."
			break;
		case 0x1B: // Weg
			say({0x02DE, 0x0300}); // "Tja... wohin es da drüben geht..."
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::WALK:
		switch (act) {
		case 0x12: // Weg
		case 0x13: // Bergpfad
			c.s8(g_leaveRoom, 1);
			c.s8(g_room, room::R1D_FORK_IN_THE_ROAD);
			break;
		case 0x1B: // Weg
			if (c.g8(g_flags + flag::ROOM1E_STATUE_COMPLETE)) {
				c.s8(g_leaveRoom, 1);
				c.s8(g_room, room::R1F_RUINED_CITY_VIEW);
			} else {
				say({0x0002}); // 
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::onItem(verb::INSERT_INTO):
		switch (act) {
		case 0x107E: // Stein von Lakkasoor + linkes Auge
			if (c.g8(g_flags + flag::ROOM1E_GEM_IN_RIGHT_EYE)) {
				if (c.g8(g_flags + flag::ROOM1E_GEM_HORN_IN_FOREHEAD)) {
					c.s8(g_flags + flag::ROOM1E_STATUE_COMPLETE, 1);
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0324)).w(0x1A).w(0x1).w(0x14A).w(0x2F).w(0x27F).w(0x18F).w(0x0).w(0x163).w(0xC7).w(0xFF88)); // DefineHotspot "Schlucht"
					c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x032D)).w(0x1B).w(0x1).w(0x1FD).w(0x37).w(0x27F).w(0x89).w(0x1).w(0x1E0).w(0x8B).w(0xFF88)); // DefineHotspot "Weg"
					if (c.g8(g_flags + flag::ROOM1E_STATUE_COMPLETE)) {
						c.callFar(22, 0x00BD, Args().w(0x37).w(0xBF).w(0x10C).w(0x65).w(0x5AB).w(0x3235).w(0x69E).w(0x3730).w(0x6).w(0x0).w(0x1).w(0x97).w(0xDF).w(0x9).w(0xB6).w(0x99F7).w(0x0).w(0xFFFF).w(0x2A).w(0x1)); // SeqSetup2
						c.s8(g_flags + flag::HAS_STONE_OF_LAKKASOOR, 0);
						c.s8(g_flags + flag::ROOM1E_GEM_IN_LEFT_EYE, 1);
						say({0x0331}); // "Sitzt, passt, wackelt und hat Luft."
						c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0xF).w(0x0).w(0x0)); // SetHotspotState
					} else {
						c.callFar(22, 0x0003, Args().w(0x37).w(0xBF).w(0x5AB).w(0x3235).w(0x6).w(0x0).w(0x1).w(0x97).w(0xDF).w(0x9).w(0xB6).w(0x99F7).w(0x0).w(0xFFFF).w(0x2A).w(0x1)); // SeqSetup1
						c.s8(g_flags + flag::HAS_STONE_OF_LAKKASOOR, 0);
						c.s8(g_flags + flag::ROOM1E_GEM_IN_LEFT_EYE, 1);
						say({0x0331}); // "Sitzt, passt, wackelt und hat Luft."
						c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0xF).w(0x0).w(0x0)); // SetHotspotState
					}
				} else {
					if (c.g8(g_flags + flag::ROOM1E_STATUE_COMPLETE)) {
						c.callFar(22, 0x00BD, Args().w(0x37).w(0xBF).w(0x10C).w(0x65).w(0x5AB).w(0x3235).w(0x69E).w(0x3730).w(0x6).w(0x0).w(0x1).w(0x97).w(0xDF).w(0x9).w(0xB6).w(0x99F7).w(0x0).w(0xFFFF).w(0x2A).w(0x1)); // SeqSetup2
						c.s8(g_flags + flag::HAS_STONE_OF_LAKKASOOR, 0);
						c.s8(g_flags + flag::ROOM1E_GEM_IN_LEFT_EYE, 1);
						say({0x0331}); // "Sitzt, passt, wackelt und hat Luft."
						c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0xF).w(0x0).w(0x0)); // SetHotspotState
					} else {
						c.callFar(22, 0x0003, Args().w(0x37).w(0xBF).w(0x5AB).w(0x3235).w(0x6).w(0x0).w(0x1).w(0x97).w(0xDF).w(0x9).w(0xB6).w(0x99F7).w(0x0).w(0xFFFF).w(0x2A).w(0x1)); // SeqSetup1
						c.s8(g_flags + flag::HAS_STONE_OF_LAKKASOOR, 0);
						c.s8(g_flags + flag::ROOM1E_GEM_IN_LEFT_EYE, 1);
						say({0x0331}); // "Sitzt, passt, wackelt und hat Luft."
						c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0xF).w(0x0).w(0x0)); // SetHotspotState
					}
				}
			} else {
				if (c.g8(g_flags + flag::ROOM1E_STATUE_COMPLETE)) {
					c.callFar(22, 0x00BD, Args().w(0x37).w(0xBF).w(0x10C).w(0x65).w(0x5AB).w(0x3235).w(0x69E).w(0x3730).w(0x6).w(0x0).w(0x1).w(0x97).w(0xDF).w(0x9).w(0xB6).w(0x99F7).w(0x0).w(0xFFFF).w(0x2A).w(0x1)); // SeqSetup2
					c.s8(g_flags + flag::HAS_STONE_OF_LAKKASOOR, 0);
					c.s8(g_flags + flag::ROOM1E_GEM_IN_LEFT_EYE, 1);
					say({0x0331}); // "Sitzt, passt, wackelt und hat Luft."
					c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0xF).w(0x0).w(0x0)); // SetHotspotState
				} else {
					c.callFar(22, 0x0003, Args().w(0x37).w(0xBF).w(0x5AB).w(0x3235).w(0x6).w(0x0).w(0x1).w(0x97).w(0xDF).w(0x9).w(0xB6).w(0x99F7).w(0x0).w(0xFFFF).w(0x2A).w(0x1)); // SeqSetup1
					c.s8(g_flags + flag::HAS_STONE_OF_LAKKASOOR, 0);
					c.s8(g_flags + flag::ROOM1E_GEM_IN_LEFT_EYE, 1);
					say({0x0331}); // "Sitzt, passt, wackelt und hat Luft."
					c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0xF).w(0x0).w(0x0)); // SetHotspotState
				}
			}
			break;
		case 0x107F: // Stein von Lakkasoor + rechtes Auge
		case 0x1080: // Stein von Lakkasoor + Vertiefung
		case 0x184E: // Edelstein + linkes Auge
		case 0x1850: // Edelstein + Vertiefung
		case 0x18B2: // Edelstein + linkes Auge
		case 0x18B3: // Edelstein + rechtes Auge
			say({0x0380}); // "Ich glaube, DORT paßt der Stein nicht hinein."
			break;
		case 0x184F: // Edelstein + rechtes Auge
			if (c.g8(g_flags + flag::ROOM1E_GEM_IN_LEFT_EYE)) {
				if (c.g8(g_flags + flag::ROOM1E_GEM_HORN_IN_FOREHEAD)) {
					c.s8(g_flags + flag::ROOM1E_STATUE_COMPLETE, 1);
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0324)).w(0x1A).w(0x1).w(0x14A).w(0x2F).w(0x27F).w(0x18F).w(0x0).w(0x163).w(0xC7).w(0xFF88)); // DefineHotspot "Schlucht"
					c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x032D)).w(0x1B).w(0x1).w(0x1FD).w(0x37).w(0x27F).w(0x89).w(0x1).w(0x1E0).w(0x8B).w(0xFF88)); // DefineHotspot "Weg"
					if (c.g8(g_flags + flag::ROOM1E_STATUE_COMPLETE)) {
						c.callFar(22, 0x00BD, Args().w(0x37).w(0xBF).w(0x10C).w(0x65).w(0x5AB).w(0x1F60).w(0x69E).w(0x3730).w(0x6).w(0x0).w(0x1).w(0xA7).w(0xE1).w(0x9).w(0xB6).w(0x9A5E).w(0x0).w(0xFFFF).w(0x3E).w(0x1)); // SeqSetup2
						c.s8(g_flags + flag::HAS_TEMPLE_GEM_ROOM2B, 0);
						c.s8(g_flags + flag::ROOM1E_GEM_IN_RIGHT_EYE, 1);
						say({0x0355}); // "Hm. Der scheint dorthin zu gehören."
						c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x15).w(0x0).w(0x0)); // SetHotspotState
					} else {
						c.callFar(22, 0x0003, Args().w(0x37).w(0xBF).w(0x5AB).w(0x1F60).w(0x6).w(0x0).w(0x1).w(0xA7).w(0xE1).w(0x9).w(0xB6).w(0x9A5E).w(0x0).w(0xFFFF).w(0x3E).w(0x1)); // SeqSetup1
						c.s8(g_flags + flag::HAS_TEMPLE_GEM_ROOM2B, 0);
						c.s8(g_flags + flag::ROOM1E_GEM_IN_RIGHT_EYE, 1);
						say({0x0355}); // "Hm. Der scheint dorthin zu gehören."
						c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x15).w(0x0).w(0x0)); // SetHotspotState
					}
				} else {
					if (c.g8(g_flags + flag::ROOM1E_STATUE_COMPLETE)) {
						c.callFar(22, 0x00BD, Args().w(0x37).w(0xBF).w(0x10C).w(0x65).w(0x5AB).w(0x1F60).w(0x69E).w(0x3730).w(0x6).w(0x0).w(0x1).w(0xA7).w(0xE1).w(0x9).w(0xB6).w(0x9A5E).w(0x0).w(0xFFFF).w(0x3E).w(0x1)); // SeqSetup2
						c.s8(g_flags + flag::HAS_TEMPLE_GEM_ROOM2B, 0);
						c.s8(g_flags + flag::ROOM1E_GEM_IN_RIGHT_EYE, 1);
						say({0x0355}); // "Hm. Der scheint dorthin zu gehören."
						c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x15).w(0x0).w(0x0)); // SetHotspotState
					} else {
						c.callFar(22, 0x0003, Args().w(0x37).w(0xBF).w(0x5AB).w(0x1F60).w(0x6).w(0x0).w(0x1).w(0xA7).w(0xE1).w(0x9).w(0xB6).w(0x9A5E).w(0x0).w(0xFFFF).w(0x3E).w(0x1)); // SeqSetup1
						c.s8(g_flags + flag::HAS_TEMPLE_GEM_ROOM2B, 0);
						c.s8(g_flags + flag::ROOM1E_GEM_IN_RIGHT_EYE, 1);
						say({0x0355}); // "Hm. Der scheint dorthin zu gehören."
						c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x15).w(0x0).w(0x0)); // SetHotspotState
					}
				}
			} else {
				if (c.g8(g_flags + flag::ROOM1E_STATUE_COMPLETE)) {
					c.callFar(22, 0x00BD, Args().w(0x37).w(0xBF).w(0x10C).w(0x65).w(0x5AB).w(0x1F60).w(0x69E).w(0x3730).w(0x6).w(0x0).w(0x1).w(0xA7).w(0xE1).w(0x9).w(0xB6).w(0x9A5E).w(0x0).w(0xFFFF).w(0x3E).w(0x1)); // SeqSetup2
					c.s8(g_flags + flag::HAS_TEMPLE_GEM_ROOM2B, 0);
					c.s8(g_flags + flag::ROOM1E_GEM_IN_RIGHT_EYE, 1);
					say({0x0355}); // "Hm. Der scheint dorthin zu gehören."
					c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x15).w(0x0).w(0x0)); // SetHotspotState
				} else {
					c.callFar(22, 0x0003, Args().w(0x37).w(0xBF).w(0x5AB).w(0x1F60).w(0x6).w(0x0).w(0x1).w(0xA7).w(0xE1).w(0x9).w(0xB6).w(0x9A5E).w(0x0).w(0xFFFF).w(0x3E).w(0x1)); // SeqSetup1
					c.s8(g_flags + flag::HAS_TEMPLE_GEM_ROOM2B, 0);
					c.s8(g_flags + flag::ROOM1E_GEM_IN_RIGHT_EYE, 1);
					say({0x0355}); // "Hm. Der scheint dorthin zu gehören."
					c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x15).w(0x0).w(0x0)); // SetHotspotState
				}
			}
			break;
		case 0x18B4: // Edelstein + Vertiefung
			if (c.g8(g_flags + flag::ROOM1E_GEM_IN_LEFT_EYE)) {
				if (c.g8(g_flags + flag::ROOM1E_GEM_IN_RIGHT_EYE)) {
					c.s8(g_flags + flag::ROOM1E_STATUE_COMPLETE, 1);
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0324)).w(0x1A).w(0x1).w(0x14A).w(0x2F).w(0x27F).w(0x18F).w(0x0).w(0x163).w(0xC7).w(0xFF88)); // DefineHotspot "Schlucht"
					c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x032D)).w(0x1B).w(0x1).w(0x1FD).w(0x37).w(0x27F).w(0x89).w(0x1).w(0x1E0).w(0x8B).w(0xFF88)); // DefineHotspot "Weg"
					if (c.g8(g_flags + flag::ROOM1E_GEM_IN_LEFT_EYE)) {
						if (c.g8(g_flags + flag::ROOM1E_STATUE_COMPLETE)) {
							c.callFar(22, 0x00BD, Args().w(0x37).w(0xBF).w(0x10C).w(0x65).w(0x5AB).w(0x414B).w(0x69E).w(0x3730).w(0x6).w(0x0).w(0x1).w(0x9D).w(0xD6).w(0x9).w(0xB6).w(0x9AC5).w(0x0).w(0xFFFF).w(0x3F).w(0x1)); // SeqSetup2
							c.s8(g_flags + flag::HAS_TEMPLE_GEM_ROOM3A, 0);
							c.s8(g_flags + flag::ROOM1E_GEM_HORN_IN_FOREHEAD, 1);
							say({0x0379}); // "Passt."
							c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x11).w(0x0).w(0x0)); // SetHotspotState
						} else {
							c.callFar(22, 0x0003, Args().w(0x37).w(0xBF).w(0x5AB).w(0x414B).w(0x6).w(0x0).w(0x1).w(0x9D).w(0xD6).w(0x9).w(0xB6).w(0x9AC5).w(0x0).w(0xFFFF).w(0x3F).w(0x1)); // SeqSetup1
							c.s8(g_flags + flag::HAS_TEMPLE_GEM_ROOM3A, 0);
							c.s8(g_flags + flag::ROOM1E_GEM_HORN_IN_FOREHEAD, 1);
							say({0x0379}); // "Passt."
							c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x11).w(0x0).w(0x0)); // SetHotspotState
						}
					} else {
						c.callFar(22, 0x0003, Args().w(0x37).w(0xBF).w(0x5AB).w(0x587D).w(0x6).w(0x0).w(0x1).w(0x9D).w(0xD6).w(0x9).w(0xB6).w(0x9AC5).w(0x0).w(0xFFFF).w(0x3F).w(0x1)); // SeqSetup1
						c.s8(g_flags + flag::HAS_TEMPLE_GEM_ROOM3A, 0);
						c.s8(g_flags + flag::ROOM1E_GEM_HORN_IN_FOREHEAD, 1);
						say({0x0379}); // "Passt."
						c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x11).w(0x0).w(0x0)); // SetHotspotState
					}
				} else {
					if (c.g8(g_flags + flag::ROOM1E_STATUE_COMPLETE)) {
						c.callFar(22, 0x00BD, Args().w(0x37).w(0xBF).w(0x10C).w(0x65).w(0x5AB).w(0x414B).w(0x69E).w(0x3730).w(0x6).w(0x0).w(0x1).w(0x9D).w(0xD6).w(0x9).w(0xB6).w(0x9AC5).w(0x0).w(0xFFFF).w(0x3F).w(0x1)); // SeqSetup2
						c.s8(g_flags + flag::HAS_TEMPLE_GEM_ROOM3A, 0);
						c.s8(g_flags + flag::ROOM1E_GEM_HORN_IN_FOREHEAD, 1);
						say({0x0379}); // "Passt."
						c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x11).w(0x0).w(0x0)); // SetHotspotState
					} else {
						c.callFar(22, 0x0003, Args().w(0x37).w(0xBF).w(0x5AB).w(0x414B).w(0x6).w(0x0).w(0x1).w(0x9D).w(0xD6).w(0x9).w(0xB6).w(0x9AC5).w(0x0).w(0xFFFF).w(0x3F).w(0x1)); // SeqSetup1
						c.s8(g_flags + flag::HAS_TEMPLE_GEM_ROOM3A, 0);
						c.s8(g_flags + flag::ROOM1E_GEM_HORN_IN_FOREHEAD, 1);
						say({0x0379}); // "Passt."
						c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x11).w(0x0).w(0x0)); // SetHotspotState
					}
				}
			} else {
				c.callFar(22, 0x0003, Args().w(0x37).w(0xBF).w(0x5AB).w(0x587D).w(0x6).w(0x0).w(0x1).w(0x9D).w(0xD6).w(0x9).w(0xB6).w(0x9AC5).w(0x0).w(0xFFFF).w(0x3F).w(0x1)); // SeqSetup1
				c.s8(g_flags + flag::HAS_TEMPLE_GEM_ROOM3A, 0);
				c.s8(g_flags + flag::ROOM1E_GEM_HORN_IN_FOREHEAD, 1);
				say({0x0379}); // "Passt."
				c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x11).w(0x0).w(0x0)); // SetHotspotState
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	default:
		defaultResponse(c);
	}
}

// procedure Room1FAction   (1:2D6E), derived by tools/derive_room.py
void Room1FAction(Ctx &c) {
	constexpr int SEG = 1;
	auto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x2C9C, l); };
	uint16_t verb = c.g16(g_verb), act = c.g16(g_action);
	switch (verb) {
	case verb::EXAMINE:
		switch (act) {
		case 0x13: // Ruinenstadt
			if (c.g8(g_flags + flag::VISITED_SEKAMIDOOR)) {
				say({0x2C59, 0x2C7D}); // "Da liegt das sagenhafte Sekamidoor."
			} else {
				if (c.g8(g_flags + flag::ROOM1F_SAW_RUINS)) {
					say({0x2CF5}); // "Eine alte, verfallene Tempelstadt."
				} else {
					say({0x2C9D, 0x2CC1}); // "Hey ! Das ist ja eine Entdeckung..."
					c.s8(g_flags + flag::ROOM1F_SAW_RUINS, 1);
				}
			}
			break;
		case 0x14: // Fluß
			say({0x2D18, 0x2D42}); // "Eine echt abenteuerliche Landschaft hier."
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::WALK:
		switch (act) {
		case 0x12: // Weg
			c.s8(g_leaveRoom, 1);
			c.s8(g_room, room::R1E_DRAGON_FACE_STATUE);
			break;
		case 0x13: // Ruinenstadt
			c.s8(g_leaveRoom, 1);
			c.s8(g_room, room::R20_SEKAMIDOOR);
			c.s8(g_flags + flag::VISITED_SEKAMIDOOR, 1);
			break;
		default:
			defaultResponse(c);
		}
		break;
	default:
		defaultResponse(c);
	}
}

// procedure Room21Action   (1:24E5), derived by tools/derive_room.py
void Room21Action(Ctx &c) {
	constexpr int SEG = 1;
	auto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x23D0, l); };
	uint16_t verb = c.g16(g_verb), act = c.g16(g_action);
	switch (verb) {
	case verb::EXAMINE:
		switch (act) {
		case 0x12: // Statue
			say({0x2392, 0x23A6}); // "Eine kleine Statue."
			break;
		case 0x13: // Maul
			if (c.g8(g_flags + flag::ROOM21_CRYSTAL_IN_STATUE_MOUTH)) {
				say({0x23D1}); // "Das wird doch nicht DER Kristall sein...!?"
			} else {
				say({0x23FC}); // "Ein Drachenmaul. Tja."
			}
			break;
		case 0x14: // Hauptschlüssel / funkelndes Etwas
			say({0x23D1}); // "Das wird doch nicht DER Kristall sein...!?"
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::TAKE:
		switch (act) {
		case 0x14: // Hauptschlüssel / funkelndes Etwas
			c.callFar(22, 0x0003, Args().w(0x0).w(0x0).w(0x578).w(0x3CF4).w(0x6).w(0x0).w(0x1).w(0x128).w(0x50).w(0x9).w(0xC9).w(0x13AC).w(0x14).w(0x43).w(0x0).w(0x0)); // SeqSetup1
			c.s8(g_flags + flag::TOOK_CRYSTAL_FROM_STATUE, 1);
			c.s8(g_flags + flag::ROOM21_CRYSTAL_IN_STATUE_MOUTH, 0);
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::WALK:
		switch (act) {
		case 0x15: // Sekamidoor
			c.s8(g_leaveRoom, 1);
			c.s8(g_room, room::R20_SEKAMIDOOR);
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::onItem(verb::USE_WITH):
		switch (act) {
		case 0x398: // Latte + Hauptschlüssel / funkelndes Etwas
			say({0x2412}); // "Mist ! Ich krieg` ihn nicht zu fassen."
			break;
		case 0x6B8: // Breilatte + Hauptschlüssel / funkelndes Etwas
			c.callFar(22, 0x081C, Args().w(item::MAIN_KEY)); // InventoryAdd
			c.callFar(22, 0x0508, Args()); // HotspotsEnable
			if (c.g8(g_barOpen)) {
				c.callFar(22, 0x2E07, Args().w(0x1)); // InventoryDraw
				c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x5).w(0x17).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2439)).w(0x14).w(0x1).w(0x146).w(0xE3).w(0x166).w(0xEF).w(0x0).w(0x13C).w(0xE2).w(0x11)); // DefineHotspot "Hauptschlüssel"
				say({0x2448, 0x2475, 0x24AC, 0x24D8}); // "Eigentlich müßte der Schlüssel nun weg sein."
				c.s8(g_flags + flag::MASTER_KEY_ON_TABLE, 0);
			} else {
				c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x5).w(0x17).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2439)).w(0x14).w(0x1).w(0x146).w(0xE3).w(0x166).w(0xEF).w(0x0).w(0x13C).w(0xE2).w(0x11)); // DefineHotspot "Hauptschlüssel"
				say({0x2448, 0x2475, 0x24AC, 0x24D8}); // "Eigentlich müßte der Schlüssel nun weg sein."
				c.s8(g_flags + flag::MASTER_KEY_ON_TABLE, 0);
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	default:
		defaultResponse(c);
	}
}

// procedure Room22Action   (1:232C), derived by tools/derive_room.py
void Room22Action(Ctx &c) {
	constexpr int SEG = 1;
	auto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x232B, l); };
	uint16_t verb = c.g16(g_verb), act = c.g16(g_action);
	switch (verb) {
	case verb::EXAMINE:
		switch (act) {
		case 0x13:
			say({0x2303}); // "Das ist mal ein richtig schöner Tisch !"
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::WALK:
		switch (act) {
		case 0x15:
			c.s8(g_leaveRoom, 1);
			c.s8(g_room, room::R0C_CELL_101);
			break;
		default:
			defaultResponse(c);
		}
		break;
	default:
		defaultResponse(c);
	}
}

// procedure Room23Action   (9:35CE), derived by tools/derive_room.py
void Room23Action(Ctx &c) {
	constexpr int SEG = 9;
	auto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x33F4, l); };
	uint16_t verb = c.g16(g_verb), act = c.g16(g_action);
	switch (verb) {
	case verb::EXAMINE:
		switch (act) {
		case 0x12:
			say({0x33B9, 0x33D9}); // "Eine Durst-Bekämpfungs-Anstalt."
			break;
		case 0x13: // Krämerladen
			say({0x33F5, 0x3419}); // "Da kann ich mir vielleicht ein paar"
			break;
		case 0x16: // Polizist
			if (c.g8(g_flags + flag::MET_TAVERN_KOLLIE)) {
				say({0x3434, 0x345A}); // "Das ist dieser miese Kollie von einem"
			} else {
				say({0x3479, 0x34A2}); // "Ein Höhlenweltler im Dienst der Drakken."
			}
			break;
		case 0x17: // Plakat
			if (c.g8(g_flags + flag::ROOM23_NOTICE_SHOWS_LECTURE)) {
				say({0x34C5, 0x34ED, 0x3517, 0x353F}); // "Soso. Heute ist ein allgemeiner Vortrag"
			} else {
				say({0x3558, 0x3583}); // "Man heißt die Gäste der 250. Zusammenkunft"
			}
			break;
		case 0x19: // Weg
			say({0x35A7}); // "Da gehts zum Pfad hinauf in die Berge."
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::TALK_TO:
		switch (act) {
		case 0x16: // Polizist
			if (c.g8(g_flags + flag::TAVERN_KOLLIE_INTIMIDATED)) {
				c.callFar(19, 0x76DF, Args().w(dlg::POLICEMAN).w(0xB).w(0x23).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
			} else {
				if (c.g8(g_flags + flag::MET_TAVERN_KOLLIE)) {
					c.callFar(19, 0x76DF, Args().w(dlg::POLICEMAN).w(0xB).w(0xA).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
				} else {
					c.callFar(19, 0x76DF, Args().w(dlg::POLICEMAN).w(0xB).w(0x9).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
				}
			}
			break;
		}
		break;
	case verb::WALK:
		switch (act) {
		case 0x14: // Eingang
			c.s8(g_leaveRoom, 1);
			c.s8(g_room, room::R25_INN);
			break;
		case 0x15: // Flugplatz
			c.s8(g_leaveRoom, 1);
			c.s8(g_room, room::R24_VILLAGE_AIRFIELD);
			break;
		case 0x18: // Eingang
			c.s8(g_leaveRoom, 1);
			c.s8(g_room, room::R26_OSTHOR_SHOP);
			break;
		case 0x19: // Weg
			c.s8(g_leaveRoom, 1);
			c.s8(g_room, room::R1D_FORK_IN_THE_ROAD);
			break;
		default:
			defaultResponse(c);
		}
		break;
	default:
		defaultResponse(c);
	}
}

// procedure Room24Action   (9:2E78), derived by tools/derive_room.py
void Room24Action(Ctx &c) {
	constexpr int SEG = 9;
	auto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x2BD0, l); };
	uint16_t verb = c.g16(g_verb), act = c.g16(g_action);
	switch (verb) {
	case verb::EXAMINE:
		switch (act) {
		case 0x13: // Berge
			say({0x2BD1, 0x2BF5}); // "Das sind die Berge von Ost-Veldoor."
			break;
		case 0x14: // Stallungen
			say({0x2C20, 0x2C45, 0x2C6D}); // "Das sind die Stallungen von Gremgor."
			break;
		case 0x15: // Stallmeister
			say({0x2C86}); // "Das ist Gremgor, der Stallmeister von Wiesen-Sulzthal."
			break;
		case 0x16: // drei Brüder
			if (c.g8(g_flags + flag::GOT_PACKAGE_FROM_QUALBERT)) {
				if (c.g8(g_flags + flag::MET_THREE_BROTHERS)) {
					say({0x2D32, 0x2D4D}); // "Holbor, Malmon und Janbar."
				} else {
					say({0x2CEF, 0x2D12}); // "Das müssen diese drei Brüder sein,"
				}
			} else {
				if (c.g8(g_flags + flag::MET_THREE_BROTHERS)) {
					say({0x2D32, 0x2D4D}); // "Holbor, Malmon und Janbar."
				} else {
					say({0x2CBD}); // "Drei Männer. Die scheinen nichts zu tun zu haben."
				}
			}
			break;
		case 0x17: // Fetzen
			say({0x2D7E, 0x2D93}); // "Ein alter Handschuh."
			break;
		case 0x18: // Landebahn
			say({0x2DBF}); // "Von hier starten die Flugdrachen."
			break;
		case 0x19: // Susi
			say({0x2DE1, 0x2DF3}); // "Meine treue Susi."
			break;
		case 0x1A: // Turm
			say({0x2E0F}); // "Sieht aus wie ein Beobachtungsposten der Drakken."
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::TALK_TO:
		switch (act) {
		case 0x15: // Stallmeister
			if (c.g8(g_flags + flag::GREMGOR_UNUSED_BB)) {
				c.callFar(19, 0x76DF, Args().w(dlg::GREMGOR).w(0xB).w(0x25).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
				c.s8(g_flags + flag::TALKED_TO_GREMGOR, 1);
			} else {
				if (c.g8(g_flags + flag::GREMGOR_UNUSED_BC)) {
					c.callFar(19, 0x76DF, Args().w(dlg::GREMGOR).w(0xB).w(0x24).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
					c.s8(g_flags + flag::TALKED_TO_GREMGOR, 1);
				} else {
					if (c.g8(g_flags + flag::SUSI_IN_GREMGOR_STABLE)) {
						if (c.g8(g_flags + flag::TALKED_TO_GREMGOR)) {
							c.callFar(19, 0x76DF, Args().w(dlg::GREMGOR).w(0xB).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
							c.s8(g_flags + flag::TALKED_TO_GREMGOR, 1);
						} else {
							if (c.g8(g_flags + flag::ROOM24_ARRIVED_BY_DRAGON)) {
								c.callFar(19, 0x76DF, Args().w(dlg::GREMGOR).w(0xB).w(0x3).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
								c.s8(g_flags + flag::TALKED_TO_GREMGOR, 1);
							} else {
								c.callFar(19, 0x76DF, Args().w(dlg::GREMGOR).w(0xB).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
								c.s8(g_flags + flag::TALKED_TO_GREMGOR, 1);
							}
						}
					} else {
						if (c.g8(g_flags + flag::ROOM24_ARRIVED_BY_DRAGON)) {
							if (c.g8(g_flags + flag::TALKED_TO_GREMGOR)) {
								c.callFar(19, 0x76DF, Args().w(dlg::GREMGOR).w(0xB).w(0x3).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
								c.s8(g_flags + flag::TALKED_TO_GREMGOR, 1);
							} else {
								c.callFar(19, 0x76DF, Args().w(dlg::GREMGOR).w(0xB).w(0x3).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
								c.s8(g_flags + flag::TALKED_TO_GREMGOR, 1);
							}
						} else {
							if (c.g8(g_flags + flag::TALKED_TO_GREMGOR)) {
								c.callFar(19, 0x76DF, Args().w(dlg::GREMGOR).w(0xB).w(0x2).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
								c.s8(g_flags + flag::TALKED_TO_GREMGOR, 1);
							} else {
								c.callFar(19, 0x76DF, Args().w(dlg::GREMGOR).w(0xB).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
								c.s8(g_flags + flag::TALKED_TO_GREMGOR, 1);
							}
						}
					}
				}
			}
			break;
		case 0x16: // drei Brüder
			if (c.g8(g_flags + flag::QUALBERT_HIT_WITH_PIE)) {
				if (c.g8(g_flags + flag::BROTHERS_PAID_PIE_REWARD)) {
					if (c.g8(g_flags + flag::HEARD_OF_LAKKASOOR)) {
						c.callFar(19, 0x76DF, Args().w(dlg::THREE_BROTHERS_AFTERWARDS).w(0x7).w(0x3).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
					} else {
						c.callFar(19, 0x76DF, Args().w(dlg::THREE_BROTHERS_AFTERWARDS).w(0x7).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
					}
				} else {
					if (c.g8(g_flags + flag::BROTHERS_GAVE_PIE_ADVANCE)) {
						c.callFar(19, 0x76DF, Args().w(dlg::THREE_BROTHERS_REWARD).w(0x7).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
					} else {
						c.callFar(19, 0x76DF, Args().w(dlg::THREE_BROTHERS_REWARD).w(0x7).w(0x3).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
					}
				}
			} else {
				if (c.g8(g_flags + flag::BROTHERS_GAVE_PIE_ADVANCE)) {
					c.callFar(19, 0x76DF, Args().w(dlg::THREE_BROTHERS_REWARD).w(0x7).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
				} else {
					if (c.g8(g_flags + flag::BROTHERS_HIRED_HERO_VS_QUALBERT)) {
						c.callFar(19, 0x76DF, Args().w(dlg::THREE_BROTHERS_PROGRESS).w(0x7).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
					} else {
						if (c.g8(g_flags + flag::PACKAGE_DELIVERED_TO_BROTHERS)) {
							c.callFar(19, 0x76DF, Args().w(dlg::THREE_BROTHERS_QUALBERT).w(0x7).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
						} else {
							if (c.g8(g_flags + flag::GOT_PACKAGE_FROM_QUALBERT)) {
								if (c.g8(g_flags + flag::MET_THREE_BROTHERS)) {
									c.callFar(19, 0x76DF, Args().w(dlg::THREE_BROTHERS_FIRST_MEETING).w(0x7).w(0x3).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
								} else {
									c.callFar(19, 0x76DF, Args().w(dlg::THREE_BROTHERS_FIRST_MEETING).w(0x7).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
								}
							} else {
								if (c.g8(g_flags + flag::MET_THREE_BROTHERS)) {
									c.callFar(19, 0x76DF, Args().w(dlg::THREE_BROTHERS_FIRST_MEETING).w(0x7).w(0x2).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
								} else {
									c.callFar(19, 0x76DF, Args().w(dlg::THREE_BROTHERS_FIRST_MEETING).w(0x7).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
								}
							}
						}
					}
				}
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::TAKE:
		switch (act) {
		case 0x17: // Fetzen
			c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x2BD0)).w(0x5).w(0xB2).w(0x32BC).w(0x78).w(0x132).w(0x9).w(0x1).w(item::GLOVE).w(0x0)); // HeroUseAnim
			c.s8(g_flags + flag::ROOM24_GLOVE_PRESENT, 0);
			c.s8(g_flags + flag::TOOK_GLOVE_ROOM24, 1);
			c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x6).w(0x0).w(0x0)); // SetHotspotState
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::CLIMB_ONTO:
		switch (act) {
		case 0x19: // Susi
			if (c.g8(g_flags + flag::SUSI_IN_GREMGOR_STABLE_137)) {
				say({0x2E41}); // "Ich muß erst noch meine Schulden bei Gremgor bezahlen."
			} else {
				if (c.g8(g_flags + flag::SUSI_IN_GREMGOR_STABLE)) {
					say({0x2E41}); // "Ich muß erst noch meine Schulden bei Gremgor bezahlen."
				} else {
					c.callFar(22, 0x0003, Args().w(0xB9).w(0x83).w(0x573).w(0x496D).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
					c.callFar(22, 0x02CA, Args().w(0x9)); // SeqAfterHide
					c.s8(g_flags + flag::FLYING_ON_SUSI, 1);
					c.s8(g_seqNoCursor, 1);
				}
			}
			break;
		}
		break;
	case verb::WALK:
		switch (act) {
		case 0x12: // Dorf
			if (c.g8(g_flags + flag::SUSI_JOINED_HERO)) {
				if (c.g8(g_flags + flag::SUSI_IN_GREMGOR_STABLE_137)) {
					c.s8(g_leaveRoom, 1);
					c.s8(g_room, room::R23_GROCERY_STREET);
				} else {
					say({0x2B8A, 0x2BAF}); // "Ich glaube, ich sollte Susi nicht so"
				}
			} else {
				c.s8(g_leaveRoom, 1);
				c.s8(g_room, room::R23_GROCERY_STREET);
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	default:
		defaultResponse(c);
	}
}

// procedure Room26Action   (8:3E0A), derived by tools/derive_room.py
void Room26Action(Ctx &c) {
	constexpr int SEG = 8;
	auto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x3C75, l); };
	uint16_t verb = c.g16(g_verb), act = c.g16(g_action);
	switch (verb) {
	case verb::EXAMINE:
		switch (act) {
		case 0x13: // Osthor
			say({0x3C43}); // "Das ist Osthor, der Besitzer dieses Krämerladens."
			break;
		case 0x14: // Bündel
			say({0x3C76, 0x3C96, 0x3CAF}); // "Sieht so aus wie die Ausrüstung"
			break;
		case 0x15: // Sahnetorten
			if (c.g8(g_flags + flag::BROTHERS_HIRED_HERO_VS_QUALBERT)) {
				say({0x3D13, 0x3D33}); // "Sahnetorten. Wie geschaffen für"
			} else {
				say({0x3CD0, 0x3CF9}); // "Unglaublich ! Hier gibt es Sahnetorten -"
			}
			break;
		case 0x16: // Dose
			say({0x3D54}); // "Diese Dose erinnern mich an was..."
			break;
		case 0x17: // Messer
			say({0x3D77}); // "Das ist mal ein richtig schönes Messer..."
			break;
		case 0x18: // Karte
			say({0x3DA1, 0x3DDA}); // "Aha, eine Eintrittskarte. Wahrscheinlich für eine dieser"
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::TALK_TO:
		switch (act) {
		case 0x13: // Osthor
			if (c.g8(g_flags + flag::OSTHOR_UNUSED_87)) {
				if (c.g8(g_flags + flag::OSTHOR_GREETED_THIS_VISIT)) {
					c.callFar(19, 0x76DF, Args().w(dlg::OSTHOR).w(0xB).w(0x3).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
				} else {
					c.callFar(19, 0x76DF, Args().w(dlg::OSTHOR).w(0xB).w(0x2).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
				}
			} else {
				c.callFar(19, 0x76DF, Args().w(dlg::OSTHOR).w(0xB).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::WALK:
		switch (act) {
		case 0x12: // Ausgang
			c.s8(g_leaveRoom, 1);
			c.s8(g_room, room::R23_GROCERY_STREET);
			c.s8(g_flags + flag::OSTHOR_GREETED_THIS_VISIT, 0);
			if (c.g8(g_flags + flag::LECTURE_PENDING)) {
				c.s8(g_flags + flag::LECTURE_STARTS_NEXT_INN_VISIT, 1);
				c.s8(g_flags + flag::LECTURE_PENDING, 0);
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	default:
		defaultResponse(c);
	}
}

// procedure Room29Action   (8:1AA8), derived by tools/derive_room.py
void Room29Action(Ctx &c) {
	constexpr int SEG = 8;
	auto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x1945, l); };
	uint16_t verb = c.g16(g_verb), act = c.g16(g_action);
	switch (verb) {
	case verb::EXAMINE:
		switch (act) {
		case 0x12: // Urwald
		case 0x13: // Urwald
			say({0x18FA, 0x1926}); // "Dichter Urwald, abgelegen... wie geschaffen"
			break;
		case 0x14: // Felswand
		case 0x15: // Felswand
		case 0x16: // Felswand
			say({0x1946, 0x195D}); // "Hier kommt man absolut"
			break;
		case 0x17: // Pfad
			say({0x1976}); // "Da führt ein Pfad zu einer Lichtung."
			break;
		case 0x18: // Susi
			say({0x199B, 0x19AD}); // "Meine treue Susi."
			break;
		case 0x19: // Plateau
			say({0x19C9}); // "Hier droben soll also dieser Josbaol leben...?"
			break;
		case 0x1A: // Stengel / Blüte
			if (c.g8(g_flags + flag::ROOM29_BLOSSOM_PRESENT)) {
				say({0x19F8}); // "Eine kleine lila Blüte. Wie hübsch."
			} else {
				say({0x1A1C, 0x1A42}); // "Da steht noch der Stengel der kleinen"
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::TAKE:
		switch (act) {
		case 0x1A: // Stengel / Blüte
			if (c.g8(g_flags + flag::ROOM29_BLOSSOM_PRESENT)) {
				c.callFar(22, 0x0003, Args().w(0x188).w(0xA3).w(0x59E).w(0x2462).w(0x6).w(0x0).w(0x1).w(0x1CE).w(0x13A).w(0x5).w(0xBC).w(0xA960).w(0x0).w(0x3C).w(0x0).w(0x1)); // SeqSetup1
				c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x1A61)).w(0x1A).w(0x1).w(0x1CF).w(0x13F).w(0x1D7).w(0x146).w(0x1).w(0x1DE).w(0x13D).w(0x44)); // DefineHotspot "Stengel"
				c.s8(g_flags + flag::GOT_LILAC_BLOSSOM, 1);
				c.s8(g_flags + flag::ROOM29_BLOSSOM_PRESENT, 0);
				c.s8(g_flags + flag::ROOM29_STEM_LEFT_AFTER_BLOSSOM, 1);
			} else {
				c.callFar(22, 0x0003, Args().w(0x188).w(0xA3).w(0x59E).w(0x418F).w(0x6).w(0x0).w(0x1).w(0x1CE).w(0x13A).w(0x5).w(0xBC).w(0xA9D9).w(0x1A).w(0x3B).w(0x0).w(0x1)); // SeqSetup1
				say({0x1A69, 0x1A90}); // "Sieh an - da ist eine ganz verhutzelte"
				c.s8(g_flags + flag::HAS_ROOT_TO_SELL, 1);
				c.s8(g_flags + flag::ROOM29_STEM_LEFT_AFTER_BLOSSOM, 0);
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::CLIMB_ONTO:
		switch (act) {
		case 0x18: // Susi
			c.callFar(22, 0x0003, Args().w(0x116).w(0x82).w(0x575).w(0x48E).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
			c.callFar(22, 0x02DC, Args().w(0x4).w(0x2).w(0x0).w(0x1).w(0x0).w(0x0)); // SeqAfterStates
			c.s8(g_flags + flag::FLYING_ON_SUSI, 1);
			c.s8(g_seqNoCursor, 1);
			break;
		}
		break;
	case verb::WALK:
		switch (act) {
		case 0x17: // Pfad
			c.s8(g_leaveRoom, 1);
			c.s8(g_room, room::R2A_TEMPLE_PORTAL);
			break;
		}
		break;
	default:
		defaultResponse(c);
	}
}

// procedure Room2AAction   (8:1EC0), derived by tools/derive_room.py
void Room2AAction(Ctx &c) {
	constexpr int SEG = 8;
	auto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x1D84, l); };
	uint16_t verb = c.g16(g_verb), act = c.g16(g_action);
	switch (verb) {
	case verb::EXAMINE:
		switch (act) {
		case 0x12: // Tempel
			say({0x1D85, 0x1DB2}); // "Daß es hier oben einen alten Tempel gibt...?"
			break;
		case 0x13: // Tempelportal
			say({0x1D3A, 0x1D5D}); // "Da geht es in den Tempel hinein..."
			break;
		case 0x14: // Urwaldpfad
			say({0x1DD2}); // "Da gehts zurück zu Susi..."
			break;
		case 0x15: // Josbaol
			if (c.g8(g_flags + flag::MET_JOSBAOL)) {
				say({0x1DED, 0x1E21}); // "Das ist Josbaol, der Einsiedler, der hier oben lebt"
			} else {
				say({0x1E4A}); // "Der einzige Mensch hier - weit und breit."
			}
			break;
		case 0x16: // Felswand
			say({0x1E74, 0x1E97}); // "Wie es scheint, sind es immer noch"
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::TALK_TO:
		switch (act) {
		case 0x15: // Josbaol
			if (c.g8(g_flags + flag::MET_JOSBAOL)) {
				if (c.g8(g_flags + flag::JOSBAOL_TOLD_ABOUT_MAOMI)) {
					c.callFar(19, 0x76DF, Args().w(dlg::JOSBAOL).w(0x7).w(0x26).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
				} else {
					if (c.g8(g_flags + flag::JOSBAOL_LEFT_LATER)) {
						c.callFar(19, 0x76DF, Args().w(dlg::JOSBAOL).w(0x7).w(0x19).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
					} else {
						if (c.g8(g_flags + flag::JOSBAOL_LEFT_EARLY)) {
							c.callFar(19, 0x76DF, Args().w(dlg::JOSBAOL).w(0x7).w(0x18).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
						} else {
							c.callFar(19, 0x76DF, Args().w(dlg::JOSBAOL).w(0x7).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
						}
					}
				}
			} else {
				c.callFar(19, 0x76DF, Args().w(dlg::JOSBAOL).w(0x7).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
			}
			break;
		}
		break;
	case verb::WALK:
		switch (act) {
		case 0x13: // Tempelportal
			c.s8(g_leaveRoom, 1);
			c.s8(g_flags + flag::ROOM2A_JOSBAOL_PRESENT, 0);
			c.s8(g_flags + flag::ROOM2A_JOSBAOL_ARRIVAL_PENDING, 0);
			c.s8(g_room, room::R2B_DRAGON_STATUE_HALL);
			break;
		case 0x14: // Urwaldpfad
			c.s8(g_leaveRoom, 1);
			c.s8(g_flags + flag::ROOM2A_JOSBAOL_PRESENT, 0);
			c.s8(g_flags + flag::ROOM2A_JOSBAOL_ARRIVAL_PENDING, 0);
			c.s8(g_room, room::R29_JUNGLE_PLATEAU);
			break;
		}
		break;
	default:
		defaultResponse(c);
	}
}

// procedure Room2BAction   (9:0DFD), derived by tools/derive_room.py
void Room2BAction(Ctx &c) {
	constexpr int SEG = 9;
	auto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x0CB2, l); };
	uint16_t verb = c.g16(g_verb), act = c.g16(g_action);
	switch (verb) {
	case verb::EXAMINE:
		switch (act) {
		case 0x12: // Drachenstatue
		case 0x13: // Drachenstatue
			say({0x0C4F, 0x0C84}); // "Ein altes Heiligtum der Höhlenwelt, würde ich sagen."
			break;
		case 0x14: // Horn
			say({0x0CB3}); // "Der Drache trägt ein kleines Horn auf der Stirn."
			break;
		case 0x15: // Auge
			if (c.g8(g_flags + flag::ROOM2B_STATUE_GEM_PRESENT)) {
				say({0x0D27, 0x0D4F, 0x0D6C}); // "He ! Da steckt ja ein kleiner Edelstein"
				c.s8(g_flags + flag::ROOM2B_STATUE_GEM_SPOTTED, 1);
				c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0D91)).w(0x17).w(0x1).w(0x15C).w(0x27).w(0x166).w(0x2E).w(c.g8(g_flags + flag::ROOM2B_STATUE_GEM_SPOTTED)).w(0x139).w(0xDE).w(0xFF88)); // DefineHotspot "Edelstein"
			} else {
				say({0x0CE4, 0x0CFC}); // "Zwei blicklose Augen..."
			}
			break;
		case 0x17: // Edelstein
			say({0x0D9B}); // "Ein kleiner Edelstein, möglicherweise sehr kostbar."
			break;
		case 0x18: // Spiegel
			say({0x0DCF}); // "Das werden doch wohl nicht DIE Spiegel sein ?"
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::TAKE:
		switch (act) {
		case 0x17: // Edelstein
			c.callFar(22, 0x0003, Args().w(0xFC).w(0x1E).w(0x590).w(0xC3CB).w(0x5).w(0x0).w(0x1).w(0x15B).w(0x28).w(0x5).w(0xBC).w(0x1AD2).w(0x17).w(0x3E).w(0x0).w(0x0)); // SeqSetup1
			c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0D91)).w(0x17).w(0x1).w(0x15C).w(0x27).w(0x166).w(0x2E).w(0x0).w(0x139).w(0xDE).w(0xFF88)); // DefineHotspot "Edelstein"
			c.s8(g_flags + flag::ROOM2B_STATUE_GEM_SPOTTED, 0);
			c.s8(g_flags + flag::HAS_TEMPLE_GEM_ROOM2B, 1);
			c.s8(g_flags + flag::ROOM2B_GEM_TAKEN_FROM_STATUE_EYE, 1);
			c.s8(g_flags + flag::ROOM2B_STATUE_GEM_PRESENT, 0);
			break;
		case 0x18: // Spiegel
			c.callFar(22, 0x0003, Args().w(0xE1).w(0x32).w(0x6C5).w(0xA6A5).w(0x5).w(0x0).w(0x1).w(0x140).w(0x6A).w(0x9).w(0xC3).w(0x9C47).w(0x18).w(0x42).w(0x0).w(0x0)); // SeqSetup1
			c.s8(g_flags + flag::HAS_MAGIC_MIRRORS, 1);
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::WALK:
		switch (act) {
		case 0x16: // Ausgang
			c.s8(g_leaveRoom, 1);
			c.s8(g_room, room::R2A_TEMPLE_PORTAL);
			c.s8(g_flags + flag::ROOM2A_ENTERED_FROM_TEMPLE, 1);
			break;
		}
		break;
	default:
		defaultResponse(c);
	}
}

// procedure Room2CAction   (9:0811), derived by tools/derive_room.py
void Room2CAction(Ctx &c) {
	constexpr int SEG = 9;
	auto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x0606, l); };
	uint16_t verb = c.g16(g_verb), act = c.g16(g_action);
	switch (verb) {
	case verb::EXAMINE:
		switch (act) {
		case 0x12: // Landeplatz
			say({0x0607, 0x0632, 0x065D}); // "Ein Start- und Landeplatz - allerdings nur"
			break;
		case 0x13: // Stallungen
			say({0x066D, 0x0691}); // "Die Stallungen von Berg-Wolkenheim."
			break;
		case 0x14: // Wirtshaus
			say({0x06B3, 0x06C2}); // "Das Wirtshaus."
			break;
		case 0x15: // Susi
			say({0x06E7, 0x06F9}); // "Meine treue Susi."
			break;
		case 0x18: // Stallmeister
			say({0x0715, 0x073E}); // "Das ist Ginbart - der Stallmeister hier."
			break;
		case 0x19: // Graubart
			if (c.g8(g_flags + flag::GRAUBART_INTRODUCED)) {
				if (c.g8(g_flags + flag::GRAUBART_RETURN_VISIT)) {
					say({0x07A8, 0x07C0}); // "Der alte Graubart sitzt"
				} else {
					say({0x075C, 0x0789}); // "Da sitzt irgendein alter Knopf und paßt auf,"
				}
			} else {
				say({0x075C, 0x0789}); // "Da sitzt irgendein alter Knopf und paßt auf,"
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::TALK_TO:
		switch (act) {
		case 0x18: // Stallmeister
			if (c.g8(g_flags + flag::GINBART_DLG67_GREETED)) {
				if (c.g8(g_flags + flag::GINBART_GAVE_TIP)) {
					c.callFar(19, 0x76DF, Args().w(dlg::GINBART_AFTER_TIP).w(0xB).w(0x2).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
				} else {
					if (c.g8(g_flags + flag::MAOMI_RESCUED_FROM_GULDONOR)) {
						if (c.g8(g_flags + flag::GINBART_ASKED_SUSI_ORIGIN)) {
							c.callFar(19, 0x76DF, Args().w(dlg::GINBART_WITH_MAOMI).w(0xB).w(0x26).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
						} else {
							if (c.g8(g_flags + flag::GINBART_DLG66_ENDED)) {
								c.callFar(19, 0x76DF, Args().w(dlg::GINBART_WITH_MAOMI).w(0xB).w(0x26).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
							} else {
								if (c.g8(g_flags + flag::GINBART_MET_WITH_MAOMI)) {
									c.callFar(19, 0x76DF, Args().w(dlg::GINBART_WITH_MAOMI).w(0xB).w(0x21).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
								} else {
									c.callFar(19, 0x76DF, Args().w(dlg::GINBART_WITH_MAOMI).w(0xB).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
								}
							}
						}
					} else {
						if (c.g8(g_flags + flag::SUSI_IN_GINBART_STABLE)) {
							if (c.g8(g_flags + flag::STALLMASTER_GREETED)) {
								c.callFar(19, 0x76DF, Args().w(dlg::GINBART_RETURN).w(0xB).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
							} else {
								c.callFar(19, 0x76DF, Args().w(dlg::GINBART_FIRST_MEETING).w(0xB).w(0xF).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
							}
						} else {
							if (c.g8(g_flags + flag::GINBART_MET_WITH_MAOMI)) {
								c.callFar(19, 0x76DF, Args().w(dlg::GINBART_FIRST_MEETING).w(0xB).w(0x10).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
							} else {
								if (c.g8(g_flags + flag::STALLMASTER_GREETED)) {
									c.callFar(19, 0x76DF, Args().w(dlg::GINBART_FIRST_MEETING).w(0xB).w(0x10).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
								} else {
									c.callFar(19, 0x76DF, Args().w(dlg::GINBART_FIRST_MEETING).w(0xB).w(0xF).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
								}
							}
						}
					}
				}
			} else {
				if (c.g8(g_flags + flag::GINBART_GAVE_TIP)) {
					c.callFar(19, 0x76DF, Args().w(dlg::GINBART_AFTER_TIP).w(0xB).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
				} else {
					if (c.g8(g_flags + flag::MAOMI_RESCUED_FROM_GULDONOR)) {
						if (c.g8(g_flags + flag::GINBART_ASKED_SUSI_ORIGIN)) {
							c.callFar(19, 0x76DF, Args().w(dlg::GINBART_WITH_MAOMI).w(0xB).w(0x26).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
						} else {
							if (c.g8(g_flags + flag::GINBART_DLG66_ENDED)) {
								c.callFar(19, 0x76DF, Args().w(dlg::GINBART_WITH_MAOMI).w(0xB).w(0x26).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
							} else {
								if (c.g8(g_flags + flag::GINBART_MET_WITH_MAOMI)) {
									c.callFar(19, 0x76DF, Args().w(dlg::GINBART_WITH_MAOMI).w(0xB).w(0x21).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
								} else {
									c.callFar(19, 0x76DF, Args().w(dlg::GINBART_WITH_MAOMI).w(0xB).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
								}
							}
						}
					} else {
						if (c.g8(g_flags + flag::SUSI_IN_GINBART_STABLE)) {
							if (c.g8(g_flags + flag::STALLMASTER_GREETED)) {
								c.callFar(19, 0x76DF, Args().w(dlg::GINBART_RETURN).w(0xB).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
							} else {
								c.callFar(19, 0x76DF, Args().w(dlg::GINBART_FIRST_MEETING).w(0xB).w(0xF).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
							}
						} else {
							if (c.g8(g_flags + flag::GINBART_MET_WITH_MAOMI)) {
								c.callFar(19, 0x76DF, Args().w(dlg::GINBART_FIRST_MEETING).w(0xB).w(0x10).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
							} else {
								if (c.g8(g_flags + flag::STALLMASTER_GREETED)) {
									c.callFar(19, 0x76DF, Args().w(dlg::GINBART_FIRST_MEETING).w(0xB).w(0x10).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
								} else {
									c.callFar(19, 0x76DF, Args().w(dlg::GINBART_FIRST_MEETING).w(0xB).w(0xF).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
								}
							}
						}
					}
				}
			}
			break;
		case 0x19: // Graubart
			if (c.g8(g_flags + flag::GRAUBART_RETURN_VISIT)) {
				c.callFar(19, 0x76DF, Args().w(dlg::GRAUBART).w(0x2).w(0x3).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
			} else {
				if (c.g8(g_flags + flag::GRAUBART_INTRODUCED)) {
					c.callFar(19, 0x76DF, Args().w(dlg::GRAUBART).w(0x2).w(0x2).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
				} else {
					c.callFar(19, 0x76DF, Args().w(dlg::GRAUBART).w(0x2).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
				}
			}
			break;
		case 0x1A: // Maomi
			if (c.g8(g_flags + flag::MAOMI_FETCHING_SW_MAP)) {
				c.callFar(19, 0x76DF, Args().w(dlg::MAOMI_LAKKASOOR).w(0x7).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
			} else {
				if (c.g8(g_flags + flag::HEARD_OF_LAKKASOOR)) {
					c.callFar(19, 0x76DF, Args().w(dlg::MAOMI_LAKKASOOR).w(0x7).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
				} else {
					if (c.g8(g_flags + flag::MAOMI_TOLD_ABOUT_GULDONOR)) {
						c.callFar(19, 0x76DF, Args().w(dlg::MAOMI_FREED).w(0x7).w(0x18).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
					} else {
						if (c.g8(g_flags + flag::MAOMI_POST_RESCUE_RESUME_PLAN)) {
							c.callFar(19, 0x76DF, Args().w(dlg::MAOMI_FREED).w(0x7).w(0x18).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
						} else {
							if (c.g8(g_flags + flag::MAOMI_POST_RESCUE_GREETED)) {
								c.callFar(19, 0x76DF, Args().w(dlg::MAOMI_FREED).w(0x7).w(0x2).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
							} else {
								c.callFar(19, 0x76DF, Args().w(dlg::MAOMI_FREED).w(0x7).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
							}
						}
					}
				}
			}
			break;
		}
		break;
	case verb::CLIMB_ONTO:
		switch (act) {
		case 0x15: // Susi
			if (c.g8(g_flags + flag::SUSI_IN_GINBART_STABLE)) {
				if (c.g8(g_flags + flag::GINBART_STABLE_FEE_SETTLED)) {
					c.callFar(22, 0x0003, Args().w(0x131).w(0xBE).w(0x561).w(0xB749).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
					c.callFar(22, 0x02DC, Args().w(0x4).w(0x5).w(0x2).w(0x0).w(0x0).w(0x0)); // SeqAfterStates
					c.s8(g_flags + flag::FLYING_ON_SUSI, 1);
					c.s8(g_seqNoCursor, 1);
				} else {
					say({0x07D9, 0x07F5}); // "Ich muß erst meine Schulden"
				}
			} else {
				c.callFar(22, 0x0003, Args().w(0x131).w(0xBE).w(0x561).w(0xB749).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
				c.callFar(22, 0x02DC, Args().w(0x4).w(0x5).w(0x2).w(0x0).w(0x0).w(0x0)); // SeqAfterStates
				c.s8(g_flags + flag::FLYING_ON_SUSI, 1);
				c.s8(g_seqNoCursor, 1);
			}
			break;
		}
		break;
	case verb::WALK:
		switch (act) {
		case 0x14: // Wirtshaus
		case 0x1B:
			if (c.g8(g_flags + flag::GINBART_STABLE_FEE_SETTLED)) {
				c.s8(g_leaveRoom, 1);
				c.s8(g_room, room::R2D_WOLKENHEIM_INN);
			} else {
				if (c.g8(g_flags + flag::SUSI_IN_GINBART_STABLE)) {
					c.s8(g_leaveRoom, 1);
					c.s8(g_room, room::R2D_WOLKENHEIM_INN);
				} else {
					say({0x05C5, 0x05E7}); // "Ich glaub`, ich sollte Susi nicht"
				}
			}
			break;
		}
		break;
	default:
		defaultResponse(c);
	}
}

// procedure Room2DAction   (8:2299), derived by tools/derive_room.py
void Room2DAction(Ctx &c) {
	constexpr int SEG = 8;
	auto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x20BD, l); };
	uint16_t verb = c.g16(g_verb), act = c.g16(g_action);
	switch (verb) {
	case verb::EXAMINE:
		switch (act) {
		case 0x12: // Ausgang
			say({0x20BE}); // "Dort geht es zurück nach Berg-Wolkenheim."
			break;
		case 0x13: // Hintertür
			say({0x20E8, 0x20F2, 0x2129}); // "Eine Tür."
			break;
		case 0x14: // Leute
			say({0x212D, 0x214E, 0x216A, 0x2190}); // "Die Berg-Wolkenheimer müssen ein"
			break;
		case 0x15: // Wirt
			if (c.g8(g_flags + flag::MET_GULDONOR)) {
				say({0x2220, 0x2234}); // "Der doofe Guldonor."
			} else {
				say({0x21B9, 0x21C3, 0x21F3}); // "Der Wirt."
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::TALK_TO:
		switch (act) {
		case 0x14: // Leute
			say({0x2094}); // "Ich glaube, die beachten mich gar nicht."
			break;
		case 0x15: // Wirt
			if (c.g8(g_flags + flag::GULDONOR_SERVED_HERO)) {
				if (c.g8(g_flags + flag::ROOM2E_MAOMI_REUNION_DONE)) {
					c.callFar(19, 0x76DF, Args().w(dlg::GULDONOR_RETURN).w(0x7).w(0x39).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
				} else {
					if (c.g8(g_flags + flag::MAOMI_PLAN_TIE_UP_GULDONOR)) {
						c.callFar(19, 0x76DF, Args().w(dlg::GULDONOR_RETURN).w(0x7).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
					} else {
						if (c.g8(g_flags + flag::MET_GULDONOR)) {
							c.callFar(19, 0x76DF, Args().w(dlg::GULDONOR_FIRST_MEETING).w(0x7).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
						} else {
							c.callFar(19, 0x76DF, Args().w(dlg::GULDONOR_FIRST_MEETING).w(0x7).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
						}
					}
				}
			} else {
				if (c.g8(g_flags + flag::MAOMI_PLAN_TIE_UP_GULDONOR)) {
					c.callFar(19, 0x76DF, Args().w(dlg::GULDONOR_RETURN).w(0x7).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
				} else {
					if (c.g8(g_flags + flag::MET_GULDONOR)) {
						c.callFar(19, 0x76DF, Args().w(dlg::GULDONOR_FIRST_MEETING).w(0x7).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
					} else {
						c.callFar(19, 0x76DF, Args().w(dlg::GULDONOR_FIRST_MEETING).w(0x7).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
					}
				}
			}
			break;
		}
		break;
	case verb::OPEN:
		switch (act) {
		case 0x13: // Hintertür
			if (c.g8(g_flags + flag::ROOM2D_BACKDOOR_OPEN)) {
				say({0x2263}); // "Die Tür ist schon auf !"
			} else {
				say({0x227B}); // "Pech ! Die ist abgeschlossen."
			}
			break;
		}
		break;
	case verb::WALK:
		switch (act) {
		case 0x12: // Ausgang
			c.s8(g_leaveRoom, 1);
			c.s8(g_room, room::R2C_BERG_WOLKENHEIM);
			break;
		case 0x13: // Hintertür
			if (c.g8(g_flags + flag::ROOM2D_BACKDOOR_OPEN)) {
				c.callFar(22, 0x0003, Args().w(0xC4).w(0x57).w(0x58B).w(0xC9C2).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
				c.s8(g_leaveRoom, 1);
				c.s8(g_room, room::R2E_INN_BACK_ROOM);
			}
			break;
		}
		break;
	case verb::onItem(verb::USE_WITH):
		switch (act) {
		case 0x1017: // Schlüssel + Hintertür
			if (c.g8(g_flags + flag::ROOM2D_BACKDOOR_OPEN)) {
				say({0x2263}); // "Die Tür ist schon auf !"
			} else {
				c.callFar(22, 0x0003, Args().w(0xC4).w(0x57).w(0x58B).w(0x26FD).w(0x5).w(0x0).w(0x1).w(0x109).w(0x80).w(0x5).w(0xBA).w(0x658D).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
				c.s8(g_flags + flag::ROOM2D_BACKDOOR_OPEN, 1);
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	default:
		defaultResponse(c);
	}
}

// procedure Room2FAction   (1:3E47), derived by tools/derive_room.py
void Room2FAction(Ctx &c) {
	constexpr int SEG = 1;
	auto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x3E11, l); };
	uint16_t verb = c.g16(g_verb), act = c.g16(g_action);
	switch (verb) {
	case verb::EXAMINE:
		switch (act) {
		case 0x12: // Männer
			say({0x3DEC}); // "Das sind ziemlich finstere Gesellen."
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::TALK_TO:
		switch (act) {
		case 0x12: // Männer
			c.s8(g_flags + flag::ROOM2F_REBEL_TALK_SEQ_PLAYED, 1);
			c.callFar(22, 0x0003, Args().w(0x1A1).w(0x4C).w(0x59F).w(0xA834).w(0x6).w(0x0).w(0x1).w(0x1E4).w(0x93).w(0x9).w(0xBD).w(0x3643).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
			if (c.g8(g_flags + flag::ROOM2F_REBELS_DOLMONAR_STAGE)) {
				if (c.g8(g_flags + flag::PROMISED_REBELS_RIOT_AT_KOMMANDANTUR)) {
					c.callFar(19, 0x76DF, Args().w(dlg::REBELS_DOLMONAR).w(0x14).w(0x16).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
				} else {
					if (c.g8(g_flags + flag::TALKED_TO_REBELS_DLG10)) {
						c.callFar(19, 0x76DF, Args().w(dlg::REBELS_DOLMONAR).w(0x14).w(0x2).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
					} else {
						c.callFar(19, 0x76DF, Args().w(dlg::REBELS_DOLMONAR).w(0x14).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
						c.s8(g_flags + flag::TALKED_TO_REBELS_DLG10, 1);
					}
				}
			} else {
				if (c.g8(g_flags + flag::REBELS_THINK_ERIC_IS_SPY)) {
					c.callFar(19, 0x76DF, Args().w(dlg::REBELS_FIRST_MEETING).w(0x14).w(0x19).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
				} else {
					if (c.g8(g_flags + flag::REBELS_ANNOYED)) {
						c.callFar(19, 0x76DF, Args().w(dlg::REBELS_FIRST_MEETING).w(0x14).w(0xA).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
					} else {
						if (c.g8(g_flags + flag::REBELS_CHATTED_POLITELY)) {
							c.callFar(19, 0x76DF, Args().w(dlg::REBELS_FIRST_MEETING).w(0x14).w(0x2).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
						} else {
							c.callFar(19, 0x76DF, Args().w(dlg::REBELS_FIRST_MEETING).w(0x14).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
						}
					}
				}
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::WALK:
		switch (act) {
		case 0x13: // Ausgang
			c.s8(g_leaveRoom, 1);
			c.s8(g_room, room::R19_MARKET_SQUARE);
			c.s8(g_flags + flag::ROOM2F_REBELS_GONE_THIS_VISIT, 0);
			break;
		default:
			defaultResponse(c);
		}
		break;
	default:
		defaultResponse(c);
	}
}

// procedure Room30Action   (9:0222), derived by tools/derive_room.py
void Room30Action(Ctx &c) {
	constexpr int SEG = 9;
	auto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x0048, l); };
	uint16_t verb = c.g16(g_verb), act = c.g16(g_action);
	switch (verb) {
	case verb::EXAMINE:
		switch (act) {
		case 0x13: // Felspfeiler
			say({0x0049}); // "In der Wüste gibt es ungezählte riesige Felspfeiler."
			break;
		case 0x14: // Mullooh-Verleih
			say({0x007E, 0x00A3}); // "Der Mullooh-Verleih von Südmeerfleck"
			break;
		case 0x15: // Baracke
			say({0x00C2, 0x00E3}); // "Die Stallungen von Südmeerfleck."
			break;
		case 0x16: // Susi
			say({0x0110, 0x0122}); // "Meine treue Susi."
			break;
		case 0x17: // Remgur
			say({0x013E, 0x014E}); // "Das ist Remgur."
			break;
		case 0x18: // Alina
			if (c.g8(g_flags + flag::MET_ALINA)) {
				say({0x0167, 0x0179, 0x019B}); // "Die schöne Alina."
			} else {
				say({0x01B7, 0x01D7}); // "Das ist offenbar die Besitzerin"
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::TALK_TO:
		switch (act) {
		case 0x17: // Remgur
			if (c.g8(g_flags + flag::SUSI_LEFT_WITH_REMGUR)) {
				c.callFar(19, 0x76DF, Args().w(dlg::REMGUR).w(0xB).w(0x16).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
			} else {
				if (c.g8(g_flags + flag::ROOM30_KEEPER_QUARRELED)) {
					c.callFar(19, 0x76DF, Args().w(dlg::REMGUR).w(0xB).w(0xE).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
				} else {
					if (c.g8(g_flags + flag::ROOM30_ARRIVED_BY_DRAGON)) {
						if (c.g8(g_flags + flag::ROOM30_KEEPER_GREETED)) {
							c.callFar(19, 0x76DF, Args().w(dlg::REMGUR).w(0xB).w(0x2).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
						} else {
							c.callFar(19, 0x76DF, Args().w(dlg::REMGUR).w(0xB).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
						}
					} else {
						if (c.g8(g_flags + flag::ROOM30_KEEPER_GREETED)) {
							c.callFar(19, 0x76DF, Args().w(dlg::REMGUR).w(0xB).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
						} else {
							if (c.g8(g_flags + flag::ROOM30_KEEPER_GREETED_WITH_DRAGON)) {
								c.callFar(19, 0x76DF, Args().w(dlg::REMGUR).w(0x1).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
							} else {
								c.callFar(19, 0x76DF, Args().w(dlg::REMGUR).w(0x1).w(0x3).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
							}
						}
					}
				}
			}
			break;
		case 0x18: // Alina
			if (c.g8(g_flags + flag::MET_ALINA)) {
				if (c.g8(g_flags + flag::ALINA_TEMPLE_NEWS_READY)) {
					c.callFar(19, 0x76DF, Args().w(dlg::ALINA).w(0x1).w(0x1E).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
				} else {
					if (c.g8(g_flags + flag::HEARD_ALINA_SICK_MULLOOH_STORY)) {
						c.callFar(19, 0x76DF, Args().w(dlg::ALINA).w(0x1).w(0x19).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
					} else {
						if (c.g8(g_flags + flag::ALINA_UNUSED_CE)) {
							c.callFar(19, 0x76DF, Args().w(dlg::ALINA).w(0x1).w(0x19).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
						} else {
							if (c.g8(g_flags + flag::ALINA_COMPLIMENTED)) {
								c.callFar(19, 0x76DF, Args().w(dlg::ALINA).w(0x1).w(0x2).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
							} else {
								c.callFar(19, 0x76DF, Args().w(dlg::ALINA).w(0x1).w(0x19).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
							}
						}
					}
				}
			} else {
				c.callFar(19, 0x76DF, Args().w(dlg::ALINA).w(0x1).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::CLIMB_ONTO:
		switch (act) {
		case 0x16: // Susi
			if (c.g8(g_flags + flag::SUSI_LEFT_WITH_REMGUR)) {
				say({0x01EC}); // "Ich muß erst noch meine Schulden bei Remgur bezahlen."
			} else {
				c.callFar(22, 0x0003, Args().w(0xD).w(0x87).w(0x574).w(0x2733).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
				c.callFar(22, 0x02DC, Args().w(0x7).w(0x8).w(0x2).w(0x1).w(0x1).w(0x0)); // SeqAfterStates
				c.s8(g_flags + flag::FLYING_ON_SUSI, 1);
				c.s8(g_seqNoCursor, 1);
			}
			break;
		}
		break;
	case verb::WALK:
		switch (act) {
		case 0x12: // Südmeerfleck
			if (c.g8(g_flags + flag::SUSI_LEFT_WITH_REMGUR)) {
				c.s8(g_leaveRoom, 1);
				c.s8(g_room, room::R31_SOUTH_SEA_HARBOUR);
			} else {
				say({0x0002, 0x0027}); // 
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	default:
		defaultResponse(c);
	}
}

// procedure Room31Action   (8:39FD), derived by tools/derive_room.py
void Room31Action(Ctx &c) {
	constexpr int SEG = 8;
	auto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x38E6, l); };
	uint16_t verb = c.g16(g_verb), act = c.g16(g_action);
	switch (verb) {
	case verb::EXAMINE:
		switch (act) {
		case 0x12: // Mann
			if (c.g8(g_flags + flag::MET_DIKTOR)) {
				say({0x38C3}); // "Da sitzt ja immer noch der Diktor."
			} else {
				say({0x38E7}); // "Ein Müßiggänger..."
			}
			break;
		case 0x13: // Südmeerfleck
			say({0x38FA}); // "Die Metropole von Süd-Veldoor."
			break;
		case 0x14: // Warenstand
			say({0x3919, 0x393C}); // "Da hat eine Händlerin ihren Stand."
			break;
		case 0x15: // Majulie
			say({0x3969, 0x398A}); // "Die Gute sieht aus, als wäre sie"
			break;
		case 0x16: // Hafen
			say({0x39A9}); // "Hier möchte ich mal eine Kreuzfahrt starten..."
			break;
		case 0x17: // Straße
			say({0x39D8}); // "Da gehts zum Flugplatz. Und zu Susi."
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::TALK_TO:
		switch (act) {
		case 0x12: // Mann
			if (c.g8(g_flags + flag::ROOM31_DIKTOR_TALK_COMPLETE)) {
				c.callFar(19, 0x76DF, Args().w(dlg::DIKTOR).w(0x7).w(0x2).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
			} else {
				if (c.g8(g_flags + flag::MET_DIKTOR)) {
					c.callFar(19, 0x76DF, Args().w(dlg::DIKTOR).w(0x7).w(0x15).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
				} else {
					c.callFar(19, 0x76DF, Args().w(dlg::DIKTOR).w(0x7).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
				}
			}
			break;
		case 0x15: // Majulie
			if (c.g8(g_flags + flag::FOUND_MANYANA_TEMPLE)) {
				if (c.g8(g_flags + flag::ROOM31_SCHOLAR_REVISIT_UNSET)) {
					c.callFar(19, 0x76DF, Args().w(dlg::MAJULIE_LAKKASOOR).w(0x3).w(0x2).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
				} else {
					c.callFar(19, 0x76DF, Args().w(dlg::MAJULIE_LAKKASOOR).w(0x3).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
				}
			} else {
				if (c.g8(g_flags + flag::HAENDLERIN_KNOWS_NAME)) {
					c.callFar(19, 0x76DF, Args().w(dlg::MAJULIE_FIRST_MEETING).w(0x3).w(0x3).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
				} else {
					if (c.g8(g_flags + flag::HAENDLERIN_MET_AS_STRANGER)) {
						c.callFar(19, 0x76DF, Args().w(dlg::MAJULIE_FIRST_MEETING).w(0x3).w(0x2).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
					} else {
						c.callFar(19, 0x76DF, Args().w(dlg::MAJULIE_FIRST_MEETING).w(0x3).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
					}
				}
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::WALK:
		switch (act) {
		case 0x17: // Straße
			c.s8(g_leaveRoom, 1);
			c.s8(g_room, room::R30_MULLOOH_RENTAL);
			break;
		default:
			defaultResponse(c);
		}
		break;
	default:
		defaultResponse(c);
	}
}

// procedure Room32Action   (8:374A), derived by tools/derive_room.py
void Room32Action(Ctx &c) {
	constexpr int SEG = 8;
	auto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x369C, l); };
	uint16_t verb = c.g16(g_verb), act = c.g16(g_action);
	switch (verb) {
	case verb::EXAMINE:
		switch (act) {
		case 0x12:
			say({0x3687}); // "Eine uralte Ruine..."
			break;
		case 0x13:
			say({0x369D}); // "Da beginnt die Wüste von Süd-Veldoor..."
			break;
		case 0x14: // Stein
			say({0x36C5, 0x36F5}); // "Das muß irgendein Relikt aus alten Zeiten sein."
			break;
		case 0x15: // Mullooh
			say({0x3718, 0x3732}); // "Ein einsames Mullooh...!?"
			c.s8(g_flags + flag::LOOKED_AT_LONELY_MULLOOH, 1);
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::CLIMB_ONTO:
		switch (act) {
		case 0x15: // Mullooh
			c.callFar(22, 0x0003, Args().w(0x4B).w(0xB7).w(0x571).w(0xD43).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
			c.callFar(22, 0x01DA, Args().w(0x4).w(0x5).w(0x0).w(0x1).w(0x1).w(0x0).w(0x1).w(0x1).w(0x0)); // SetObjectStates
			c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x2C).w(0x0).w(0x0)); // SetHotspotState
			c.s8(g_flags + flag::MULLOOH_RIDE_IN_PROGRESS, 1);
			c.s8(g_seqNoCursor, 1);
			if (!c.g8(g_flags + flag::FIRST_MULLOOH_RIDE_DONE)) {
				c.s8(g_chapter, 12);
				c.s8(g_flags + flag::FIRST_MULLOOH_RIDE_DONE, 1);
			}
			break;
		case 0x16: // Susi
			c.callFar(22, 0x0003, Args().w(0x136).w(0x61).w(0x586).w(0x70FB).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
			c.s8(g_flags + flag::FLYING_ON_SUSI, 1);
			c.s8(g_seqNoCursor, 1);
			break;
		default:
			defaultResponse(c);
		}
		break;
	default:
		defaultResponse(c);
	}
}

// procedure Room33Action   (8:352E), derived by tools/derive_room.py
void Room33Action(Ctx &c) {
	constexpr int SEG = 8;
	auto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x3442, l); };
	uint16_t verb = c.g16(g_verb), act = c.g16(g_action);
	switch (verb) {
	case verb::EXAMINE:
		switch (act) {
		case 0x12: // Wüste
			say({0x33EE, 0x340D}); // "Das ist die Sorte von Wüste..."
			break;
		case 0x13: // Tempel
			say({0x3443, 0x3451, 0x3474}); // "Mann-o-Mann !"
			break;
		case 0x14: // Mulloh
			say({0x34A4, 0x34BC, 0x34E4}); // "Das gute, alte Mullooh."
			break;
		case 0x15: // Eingang
			say({0x3503}); // "Der Eingang - ins Reich der Vergangenheit."
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::CLIMB_ONTO:
		switch (act) {
		case 0x14: // Mulloh
			c.callFar(22, 0x0003, Args().w(0x58).w(0xEA).w(0x588).w(0xFEAE).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
			c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x1A).w(0x0).w(0x0)); // SetHotspotState
			c.s8(g_flags + flag::MULLOOH_RIDE_IN_PROGRESS, 1);
			c.s8(g_seqNoCursor, 1);
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::WALK:
		switch (act) {
		case 0x15: // Eingang
			c.callFar(22, 0x0003, Args().w(0x104).w(0xA3).w(0x567).w(0xAADF).w(0x6).w(0x0).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
			c.s8(g_leaveRoom, 1);
			c.s8(g_room, room::R34_TEMPLE_INTERIOR);
			break;
		default:
			defaultResponse(c);
		}
		break;
	default:
		defaultResponse(c);
	}
}

// procedure Room34Action   (8:323E), derived by tools/derive_room.py
void Room34Action(Ctx &c) {
	constexpr int SEG = 8;
	auto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x31E0, l); };
	uint16_t verb = c.g16(g_verb), act = c.g16(g_action);
	switch (verb) {
	case verb::EXAMINE:
		switch (act) {
		case 0x12: // Statue
			say({0x31B4}); // "Diese Drachenstatuen kehren immer wieder..."
			break;
		case 0x13: // Edelstein
			say({0x31E1}); // "Ein kleiner Edelstein !"
			break;
		case 0x14: // rätselhaftes Objekt
			say({0x31F9}); // "Sieh an - ein altes Relikt..."
			break;
		case 0x15: // Ausgang
			say({0x3217}); // "Da gehts wieder hinaus aus dem Tempel."
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::TAKE:
		switch (act) {
		case 0x13: // Edelstein
			c.callFar(22, 0x0003, Args().w(0xE6).w(0x3C).w(0x570).w(0x3EAC).w(0x6).w(0x0).w(0x1).w(0x128).w(0x42).w(0x9).w(0xB4).w(0x4EB7).w(0x13).w(0x2A).w(0x0).w(0x1)); // SeqSetup1
			c.callFar(22, 0x018C, Args().w(0x15A).w(0xE7).w(0x66).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqHeroExit
			c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x43).w(0x0).w(0x0)); // SetHotspotState
			c.s8(g_flags + flag::HAS_STONE_OF_LAKKASOOR, 1);
			c.s8(g_flags + flag::ROOM34_STONE_IN_PLACE, 0);
			break;
		case 0x14: // rätselhaftes Objekt
			c.callFar(22, 0x0003, Args().w(0xEE).w(0x3A).w(0x5A0).w(0xA2AF).w(0x6).w(0x0).w(0x1).w(0x18A).w(0xC2).w(0x9).w(0xB6).w(0xECD4).w(0x14).w(0x41).w(0x0).w(0x1)); // SeqSetup1
			c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x1E).w(0x0).w(0x0)); // SetHotspotState
			c.s8(g_flags + flag::ROOM34_GOLD_CUP_PRESENT, 0);
			c.s8(g_flags + flag::HAS_TEMPLE_RELIC_CHALICE, 1);
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::WALK:
		switch (act) {
		case 0x15: // Ausgang
			c.s8(g_leaveRoom, 1);
			c.s8(g_room, room::R33_DESERT_TEMPLE);
			c.s8(g_flags + flag::FOUND_MANYANA_TEMPLE, 1);
			if (c.g8(g_flags + flag::HAS_STONE_OF_LAKKASOOR)) {
				if (c.g8(g_flags + flag::HAS_TEMPLE_RELIC_CHALICE)) {
					c.s8(g_flags + flag::ALINA_TEMPLE_NEWS_READY, 1);
				}
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	default:
		defaultResponse(c);
	}
}

// procedure Room35Action   (7:3A30), derived by tools/derive_room.py
void Room35Action(Ctx &c) {
	constexpr int SEG = 7;
	auto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x37AC, l); };
	uint16_t verb = c.g16(g_verb), act = c.g16(g_action);
	switch (verb) {
	case verb::EXAMINE:
		switch (act) {
		case 0x12: // Susi
			say({0x377E, 0x3790}); // "Meine treue Susi."
			break;
		case 0x13: // Wasserfall
			say({0x37AD}); // "Nett. Hier läßt sich`s aushalten."
			break;
		case 0x14: // See
			say({0x37CF}); // "Eindeutig zu kalt für ein Bad."
			break;
		case 0x15: // Schwemmholz
			say({0x37EE}); // "Ein Haufen Schwemmholz."
			break;
		case 0x16: // Ufer
			say({0x3806, 0x382B}); // "Ein gemütlicher Platz für eine Rast."
			break;
		case 0x17: // Hütte
			say({0x3853, 0x3876, 0x3899}); // "Die Hütte von Zep, dem Einsiedler."
			break;
		case 0x18: // Zep
			if (c.g8(g_flags + flag::MET_ZEP)) {
				say({0x3905, 0x391A}); // "Zep, der Einsiedler."
			} else {
				say({0x3938, 0x3952}); // "Dem Burschen scheint`s ja"
			}
			break;
		case 0x19: // Pyramide
			if (c.g8(g_flags + flag::ROOM35_LOOKED_AT_PYRAMID)) {
				say({0x38CB, 0x38E4}); // "Eine Pyramide aus Stein."
			} else {
				say({0x38AE, 0x38C3}); // "Was ist denn das...?"
				c.s8(g_flags + flag::ROOM35_LOOKED_AT_PYRAMID, 1);
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::TALK_TO:
		switch (act) {
		case 0x18: // Zep
			if (c.g8(g_flags + flag::ZEP_SENT_HERO_TO_SEARCH)) {
				c.callFar(19, 0x76DF, Args().w(dlg::ZEP).w(0xB).w(0x30).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
			} else {
				if (c.g8(g_flags + flag::ZEP_MENTIONED_AIR_BEAN)) {
					c.callFar(19, 0x76DF, Args().w(dlg::ZEP).w(0xB).w(0x31).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
				} else {
					if (c.g8(g_flags + flag::ZEP_TOLD_OF_SECRET_TRICK)) {
						c.callFar(19, 0x76DF, Args().w(dlg::ZEP).w(0xB).w(0x26).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
					} else {
						if (c.g8(g_flags + flag::SURFACED_FROM_LAKE_DIVE)) {
							if (c.g8(g_flags + flag::MET_ZEP)) {
								c.callFar(19, 0x76DF, Args().w(dlg::ZEP).w(0xB).w(0x2).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
							} else {
								c.callFar(19, 0x76DF, Args().w(dlg::ZEP).w(0xB).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
							}
						} else {
							if (c.g8(g_flags + flag::MET_ZEP)) {
								c.callFar(19, 0x76DF, Args().w(dlg::ZEP).w(0xB).w(0x2).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
							} else {
								c.callFar(19, 0x76DF, Args().w(dlg::ZEP).w(0xB).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
							}
						}
					}
				}
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::PRESS:
		switch (act) {
		case 0x19: // Pyramide
			if (c.g8(g_flags + flag::ROOM36_PYRAMID1_PRESSED)) {
				c.callFar(22, 0x02DC, Args().w(0x5).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0)); // SeqAfterStates
				c.s8(g_flags + flag::ROOM35_PYRAMID_PRESSED, 1);
				c.s8(g_flags + flag::ROOM35_PYRAMID_UP, 0);
				c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x6).w(0x7).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x39FF)).w(0x19).w(0x1).w(0x19).w(0x139).w(0x3B).w(0x163).w(0x0).w(0x3E).w(0x15B).w(0x55)); // DefineHotspot "Pyramide"
				c.callFar(22, 0x0003, Args().w(0xE).w(0xCE).w(0x6BE).w(0x7F80).w(0x5).w(0x0).w(0x1).w(0x1B).w(0x13C).w(0x9).w(0xCB).w(0x7EFA).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
				say({0x3A08}); // "Holla ! Jetzt passiert endlich was... !"
			} else {
				say({0x39D6}); // "Hm. Drücken geht nicht, wie`s scheint..."
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::CLIMB_ONTO:
		switch (act) {
		case 0x12: // Susi
			c.callFar(22, 0x0003, Args().w(0xF).w(0xD3).w(0x584).w(0xE7EA).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
			c.callFar(22, 0x02DC, Args().w(0x5).w(0x6).w(0x2).w(0x1).w(0x0).w(0x0)); // SeqAfterStates
			c.s8(g_itemNames + 0x938, 0);
			c.s8(g_itemNames + 0x93D, 0);
			c.callFar(22, 0x0508, Args()); // HotspotsEnable
			c.s8(g_flags + flag::FLYING_ON_SUSI, 1);
			c.s8(g_seqNoCursor, 1);
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::WALK:
		switch (act) {
		case 0x14: // See
			c.callFar(22, 0x00BD, Args().w(0xDB).w(0xC6).w(0x141).w(0xC8).w(0x592).w(0x5F1).w(0x593).w(0x2D6A).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup2
			c.s8(g_itemNames + 0x938, 0);
			c.s8(g_itemNames + 0x93D, 0);
			c.callFar(22, 0x0508, Args()); // HotspotsEnable
			c.s8(g_leaveRoom, 1);
			c.s8(g_room, room::R36_LAKE_SHORE);
			break;
		}
		break;
	case verb::onItem(verb::USE):
		switch (act) {
		case 0x3A: // Kügelchen
			if (c.g8(g_flags + flag::ROOM35_ASK_ZEP_WARNING_2)) {
				c.callFar(22, 0x01DA, Args().w(0x4).w(0x5).w(0x6).w(0x1).w(0x1).w(0x1).w(0x1).w(0x1).w(0x1)); // SetObjectStates
				c.callFar(22, 0x0003, Args().w(0x14).w(0xB1).w(0x6BE).w(0xA672).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
				c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x103).w(0x0).w(0x0)); // SetHotspotState
				c.callFar(22, 0x018C, Args().w(0x7F).w(0x160).w(0xFF88).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqHeroExit
				c.s8(g_flags + flag::GAME_OVER, 1);
				c.s8(g_chapter, 16);
			} else {
				if (c.g8(g_flags + flag::ZEP_SAID_TRY_AIR_BEAN)) {
					c.callFar(22, 0x01DA, Args().w(0x4).w(0x5).w(0x6).w(0x1).w(0x1).w(0x1).w(0x1).w(0x1).w(0x1)); // SetObjectStates
					c.callFar(22, 0x0003, Args().w(0x14).w(0xB1).w(0x6BE).w(0xA672).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
					c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x103).w(0x0).w(0x0)); // SetHotspotState
					c.callFar(22, 0x018C, Args().w(0x7F).w(0x160).w(0xFF88).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqHeroExit
					c.s8(g_flags + flag::GAME_OVER, 1);
					c.s8(g_chapter, 16);
				} else {
					if (c.g8(g_flags + flag::ROOM35_ASK_ZEP_WARNING_1)) {
						say({0x3968}); // "Vielleicht sollte ich WIRKLICH Zep lieber fragen...! ?"
						c.s8(g_flags + flag::ROOM35_ASK_ZEP_WARNING_2, 1);
						c.s8(g_flags + flag::ROOM35_ASK_ZEP_WARNING_1, 0);
					} else {
						say({0x399F}); // "Hm. Vielleicht sollte ich vorher Zep lieber fragen...?"
						c.s8(g_flags + flag::ROOM35_ASK_ZEP_WARNING_1, 1);
					}
				}
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	default:
		defaultResponse(c);
	}
}

// procedure Room36Action   (7:25A6), derived by tools/derive_room.py
void Room36Action(Ctx &c) {
	constexpr int SEG = 7;
	auto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x230D, l); };
	uint16_t verb = c.g16(g_verb), act = c.g16(g_action);
	switch (verb) {
	case verb::EXAMINE:
		switch (act) {
		case 0x15: // See
		case 0x16: // See
			say({0x2372}); // "Eindeutig zu kalt für ein Bad."
			break;
		case 0x17: // Schwemmholz
			say({0x2391}); // "Ein Haufen Schwemmholz."
			break;
		case 0x18: // Baum
			say({0x248C, 0x24B6}); // "Das ist, wenn mich nicht alles täuscht..."
			break;
		case 0x19: // Büsche
			if (c.g8(g_flags + flag::ROOM36_NOTICED_SOMETHING_IN_BUSHES)) {
				say({0x23E0, 0x23E6}); // "Hm..."
				c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x1E).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x228A)).w(0x19).w(0x1).w(0x9A).w(0xF5).w(0xF0).w(0x120).w(0x1).w(0xD6).w(0x119).w(0x66)); // DefineHotspot "Büsche"
			} else {
				say({0x23A9, 0x23C4}); // "Hier sieht man das Gebüsch"
				if (c.g8(g_flags + flag::ROOM36_HERO_ON_FAR_SHORE)) {
					c.s8(g_flags + flag::ROOM36_NOTICED_SOMETHING_IN_BUSHES, 1);
				}
			}
			break;
		case 0x1B: // Pilz
			say({0x2408, 0x2421, 0x244B, 0x2468}); // "Ein Pilz, ein Pilz. Tja."
			break;
		case 0x1C: // Pyramide
			say({0x230E, 0x2329}); // "Eine dritte Steinpyramide."
			break;
		case 0x1D: // Pyramide
			say({0x2359}); // "Noch so eine Pyramide..."
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::TAKE:
		switch (act) {
		case 0x1B: // Pilz
			c.s8(g_flags + flag::ROOM36_MUSHROOM_PRESENT, 0);
			c.s8(g_flags + flag::HAS_GREYWHITE_MUSHROOM, 1);
			c.callFar(22, 0x0003, Args().w(0xA8).w(0xB7).w(0x68E).w(0xCC58).w(0x5).w(0x0).w(0x1).w(0x121).w(0xFF).w(0x9).w(0xC8).w(0xDDF1).w(0x1B).w(0x40).w(0x0).w(0x0)); // SeqSetup1
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::PRESS:
		switch (act) {
		case 0x1C: // Pyramide
			c.callFar(22, 0x0003, Args().w(0x83).w(0xA6).w(0x6B2).w(0xA31D).w(0x5).w(0x0).w(0x1).w(0xC0).w(0xFB).w(0x9).w(0xCB).w(0x4B4A).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
			c.s8(g_flags + flag::ROOM36_PYRAMID1_REVEALED, 0);
			c.callFar(22, 0x018C, Args().w(0x0).w(0x0).w(0x0).w(0xD9).w(0x11A).w(0x11).w(0x1)); // SeqHeroExit
			c.s8(g_flags + flag::ROOM36_PYRAMID1_PRESSED, 1);
			say({0x2533}); // "Na bitte...!"
			c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x7).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2296)).w(0x1C).w(0x2).w(0xC6).w(0x100).w(0xD4).w(0x112).w(0x0).w(0xD6).w(0x119).w(0x66)); // DefineHotspot "Pyramide"
			break;
		case 0x1D: // Pyramide
			if (c.g8(g_flags + flag::ROOM35_PYRAMID_PRESSED)) {
				c.callFar(22, 0x0003, Args().w(0x136).w(0xB1).w(0x6BD).w(0xA678).w(0x5).w(0x0).w(0x1).w(0x23F).w(0x13B).w(0x9).w(0xCB).w(0x83BA).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
				say({0x2540}); // "Na bitte..."
				c.s8(g_flags + flag::ROOM36_PYRAMID2_UP, 0);
				c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2296)).w(0x1D).w(0x2).w(0x23D).w(0x139).w(0x26F).w(0x171).w(0x0).w(0xDB).w(0x119).w(0x33)); // DefineHotspot "Pyramide"
				c.s8(g_flags + flag::ROOM37_TUNNEL_ROCK_MOVED, 1);
			} else {
				say({0x254C}); // "Hm. Drücken geht nicht, wie`s scheint..."
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::TEAR:
		switch (act) {
		case 0x19: // Büsche
			say({0x2575, 0x258B}); // "Das Zeug ist zu hart."
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::DIVE_INTO:
		switch (act) {
		case 0x15: // See
		case 0x16: // See
			c.callFar(22, 0x0003, Args().w(0x93).w(0xC3).w(0x59D).w(0xAE9E).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
			c.callFar(22, 0x01DA, Args().w(0x4).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0)); // SetObjectStates
			c.s8(g_leaveRoom, 1);
			c.s8(g_room, room::R37_UNDERWATER_TUNNEL);
			break;
		}
		break;
	case verb::WALK:
		switch (act) {
		case 0x13: // Ufer
			if (!c.g8(g_flags + flag::ROOM36_HERO_IN_LAKE)) {
				if (!c.g8(g_flags + flag::ROOM36_HERO_ON_FAR_SHORE)) {
					c.s8(g_itemNames + 0x3F0, 0);
					c.s8(g_itemNames + 0x3F5, 0);
					c.callFar(22, 0x0508, Args()); // HotspotsEnable
					if (c.g8(g_flags + flag::ROOM36_BUSHES_CLEARED)) {
						c.callFar(22, 0x00BD, Args().w(0x107).w(0xCB).w(0x1).w(0xC6).w(0x6AB).w(0xF1F2).w(0x6B2).w(0xB2AF).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup2
						c.s8(g_leaveRoom, 1);
						c.s8(g_room, room::R35_WATERFALL);
					} else {
						c.callFar(22, 0x00BD, Args().w(0x107).w(0xCB).w(0x1).w(0xC6).w(0x6AB).w(0xF1F2).w(0x6AE).w(0x27BB).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup2
						c.s8(g_leaveRoom, 1);
						c.s8(g_room, room::R35_WATERFALL);
					}
				}
			}
			break;
		case 0x14: // Ufer
			if (c.g8(g_flags + flag::ROOM36_HERO_IN_LAKE)) {
				if (!c.g8(g_flags + flag::ROOM36_HERO_ON_FAR_SHORE)) {
					c.callFar(22, 0x0003, Args().w(0x93).w(0xC3).w(0x59B).w(0xA393).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
					c.callFar(22, 0x01DA, Args().w(0x4).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0)); // SetObjectStates
					c.s8(g_itemNames + 0x3F0, 17);
					c.s8(g_itemNames + 0x3F5, 0);
					c.callFar(22, 0x0508, Args()); // HotspotsEnable
					c.s8(g_flags + flag::ROOM36_HERO_IN_LAKE, 0);
					c.s8(g_flags + flag::ROOM36_HERO_ON_FAR_SHORE, 0);
					c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x226E)).w(0x12).w(0x1).w(0xCD).w(0x2F).w(0x117).w(0x17C).w(0x1).w(0x0).w(0x0).w(0x66)); // DefineHotspot " "
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2270)).w(0x13).w(0x1).w(0x0).w(0x65).w(0x64).w(0x18F).w(0x1).w(0x1B9).w(0x16E).w(0x66)); // DefineHotspot "Ufer"
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2270)).w(0x14).w(0x1).w(0x1EB).w(0x135).w(0x27F).w(0x18F).w(0x1).w(0x1B9).w(0x16E).w(0x66)); // DefineHotspot "Ufer"
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2275)).w(0x15).w(0x1).w(0x63).w(0x121).w(0x125).w(0x18E).w(0x1).w(0x1B9).w(0x16E).w(0x66)); // DefineHotspot "See"
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2275)).w(0x16).w(0x1).w(0x125).w(0x137).w(0x1EB).w(0x163).w(0x1).w(0x1B9).w(0x16E).w(0x66)); // DefineHotspot "See"
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2279)).w(0x17).w(0x1).w(0x66).w(0x161).w(0xA0).w(0x178).w(0x1).w(0x144).w(0x17D).w(0x66)); // DefineHotspot "Schwemmholz"
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2285)).w(0x18).w(0x1).w(0x9D).w(0x9D).w(0xE8).w(0xEC).w(0x1).w(0x144).w(0x17D).w(0x66)); // DefineHotspot "Baum"
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x228A)).w(0x19).w(0x2).w(0x9A).w(0xF5).w(0xF0).w(0x120).w(0x1).w(0x144).w(0x17D).w(0x66)); // DefineHotspot "Büsche"
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2270)).w(0x1A).w(0x2).w(0xC6).w(0x10E).w(0x124).w(0x123).w(0x1).w(0x1B9).w(0x16E).w(0x66)); // DefineHotspot "Ufer"
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2291)).w(0x1B).w(0x2).w(0x121).w(0xFE).w(0x12B).w(0x10B).w(c.g8(g_flags + flag::ROOM36_MUSHROOM_PRESENT)).w(0x144).w(0x17D).w(0x66)); // DefineHotspot "Pilz"
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2296)).w(0x1C).w(0x2).w(0xC6).w(0x100).w(0xD4).w(0x112).w(c.g8(g_flags + flag::ROOM36_BUSHES_CLEARED)).w(0x144).w(0x17D).w(0x66)); // DefineHotspot "Pyramide"
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x7).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2296)).w(0x1D).w(0x1).w(0x23D).w(0x139).w(0x26F).w(0x171).w(c.g8(g_flags + flag::ROOM36_PYRAMID2_UP)).w(0x231).w(0x16D).w(0x11)); // DefineHotspot "Pyramide"
				}
			}
			break;
		case 0x15: // See
		case 0x16: // See
			if (c.g8(g_flags + flag::ROOM36_LAKE_REFUSED_ONCE)) {
				if (!c.g8(g_flags + flag::ROOM36_HERO_IN_LAKE)) {
					if (c.g8(g_flags + flag::ROOM36_HERO_ON_FAR_SHORE)) {
						c.callFar(22, 0x0003, Args().w(0xA8).w(0xB7).w(0x5AA).w(0x4F64).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
						c.s8(g_flags + flag::ROOM36_HERO_IN_LAKE, 1);
						c.s8(g_itemNames + 0x3F0, 0);
						c.s8(g_itemNames + 0x3F5, 0);
						c.callFar(22, 0x0508, Args()); // HotspotsEnable
						c.s8(g_flags + flag::ROOM36_HERO_ON_FAR_SHORE, 0);
						c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x226E)).w(0x12).w(0x1).w(0xCD).w(0x2D).w(0x117).w(0x17C).w(0x1).w(0x0).w(0x0).w(0x66)); // DefineHotspot " "
						c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2270)).w(0x13).w(0x2).w(0x0).w(0x33).w(0x64).w(0x18F).w(0x1).w(0xDB).w(0x119).w(0x33)); // DefineHotspot "Ufer"
						c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2270)).w(0x14).w(0x2).w(0x1EB).w(0x135).w(0x27F).w(0x18F).w(0x1).w(0xDB).w(0x119).w(0x33)); // DefineHotspot "Ufer"
						c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x22).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2275)).w(0x15).w(0x2).w(0x63).w(0x121).w(0x125).w(0x18E).w(0x1).w(0xDB).w(0x119).w(0x33)); // DefineHotspot "See"
						c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x22).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2275)).w(0x16).w(0x2).w(0x125).w(0x137).w(0x1EB).w(0x163).w(0x1).w(0xDB).w(0x119).w(0x33)); // DefineHotspot "See"
						c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2279)).w(0x17).w(0x2).w(0x66).w(0x161).w(0xA0).w(0x178).w(0x1).w(0xDB).w(0x119).w(0x33)); // DefineHotspot "Schwemmholz"
						c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2285)).w(0x18).w(0x2).w(0x9D).w(0x9D).w(0xE8).w(0xEC).w(0x1).w(0xDB).w(0x119).w(0x33)); // DefineHotspot "Baum"
						c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x228A)).w(0x19).w(0x2).w(0x9A).w(0xF5).w(0xF0).w(0x120).w(0x1).w(0x0).w(0x0).w(0x66)); // DefineHotspot "Büsche"
						c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2270)).w(0x1A).w(0x2).w(0xC6).w(0x10E).w(0x124).w(0x123).w(0x1).w(0xDB).w(0x119).w(0x33)); // DefineHotspot "Ufer"
						c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2291)).w(0x1B).w(0x2).w(0x121).w(0xFE).w(0x12B).w(0x10B).w(c.g8(g_flags + flag::ROOM36_MUSHROOM_PRESENT)).w(0x0).w(0x0).w(0x66)); // DefineHotspot "Pilz"
						c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2296)).w(0x1C).w(0x2).w(0xC6).w(0x100).w(0xD4).w(0x112).w(c.g8(g_flags + flag::ROOM36_BUSHES_CLEARED)).w(0x0).w(0x0).w(0x66)); // DefineHotspot "Pyramide"
					} else {
						c.callFar(22, 0x0003, Args().w(0x93).w(0xC3).w(0x598).w(0xF535).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
						c.s8(g_itemNames + 0x3F0, 0);
						c.s8(g_itemNames + 0x3F5, 0);
						c.callFar(22, 0x0508, Args()); // HotspotsEnable
						c.s8(g_flags + flag::ROOM36_HERO_IN_LAKE, 1);
						c.s8(g_flags + flag::ROOM36_HERO_ON_FAR_SHORE, 0);
						c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x226E)).w(0x12).w(0x2).w(0x0).w(0x2D).w(0x280).w(0x190).w(0x1).w(0x0).w(0x0).w(0x66)); // DefineHotspot " "
						c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2270)).w(0x13).w(0x2).w(0x0).w(0x33).w(0x64).w(0x18F).w(0x1).w(0x0).w(0x0).w(0x66)); // DefineHotspot "Ufer"
						c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2270)).w(0x14).w(0x2).w(0x1EB).w(0x135).w(0x27F).w(0x18F).w(0x1).w(0x0).w(0x0).w(0x66)); // DefineHotspot "Ufer"
						c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x22).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2275)).w(0x15).w(0x2).w(0x63).w(0x121).w(0x125).w(0x18E).w(0x1).w(0x0).w(0x0).w(0x66)); // DefineHotspot "See"
						c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x22).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2275)).w(0x16).w(0x2).w(0x125).w(0x137).w(0x1EB).w(0x163).w(0x1).w(0x0).w(0x0).w(0x66)); // DefineHotspot "See"
						c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2279)).w(0x17).w(0x2).w(0x66).w(0x161).w(0xA0).w(0x178).w(0x1).w(0x0).w(0x0).w(0x66)); // DefineHotspot "Schwemmholz"
						c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2285)).w(0x18).w(0x2).w(0x9D).w(0x9D).w(0xE8).w(0xEC).w(0x1).w(0x0).w(0x0).w(0x66)); // DefineHotspot "Baum"
						c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x228A)).w(0x19).w(0x2).w(0x9A).w(0xF5).w(0xF0).w(0x120).w(0x1).w(0x0).w(0x0).w(0x66)); // DefineHotspot "Büsche"
						c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2270)).w(0x1A).w(0x2).w(0xC6).w(0x10E).w(0x124).w(0x123).w(0x1).w(0x0).w(0x0).w(0x66)); // DefineHotspot "Ufer"
						c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2291)).w(0x1B).w(0x2).w(0x121).w(0xFE).w(0x12B).w(0x10B).w(c.g8(g_flags + flag::ROOM36_MUSHROOM_PRESENT)).w(0x0).w(0x0).w(0x66)); // DefineHotspot "Pilz"
						c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2296)).w(0x1C).w(0x2).w(0xC6).w(0x100).w(0xD4).w(0x112).w(c.g8(g_flags + flag::ROOM36_BUSHES_CLEARED)).w(0x0).w(0x0).w(0x66)); // DefineHotspot "Pyramide"
						if (!c.g8(g_flags + flag::ROOM36_HERO_IN_LAKE)) {
							if (c.g8(g_flags + flag::ROOM36_HERO_ON_FAR_SHORE)) {
								c.callFar(22, 0x0003, Args().w(0xA8).w(0xB7).w(0x5AA).w(0x4F64).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
								c.s8(g_flags + flag::ROOM36_HERO_IN_LAKE, 1);
								c.s8(g_itemNames + 0x3F0, 0);
								c.s8(g_itemNames + 0x3F5, 0);
								c.callFar(22, 0x0508, Args()); // HotspotsEnable
								c.s8(g_flags + flag::ROOM36_HERO_ON_FAR_SHORE, 0);
								c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x226E)).w(0x12).w(0x1).w(0xCD).w(0x2D).w(0x117).w(0x17C).w(0x1).w(0x0).w(0x0).w(0x66)); // DefineHotspot " "
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2270)).w(0x13).w(0x2).w(0x0).w(0x33).w(0x64).w(0x18F).w(0x1).w(0xDB).w(0x119).w(0x33)); // DefineHotspot "Ufer"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2270)).w(0x14).w(0x2).w(0x1EB).w(0x135).w(0x27F).w(0x18F).w(0x1).w(0xDB).w(0x119).w(0x33)); // DefineHotspot "Ufer"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x22).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2275)).w(0x15).w(0x2).w(0x63).w(0x121).w(0x125).w(0x18E).w(0x1).w(0xDB).w(0x119).w(0x33)); // DefineHotspot "See"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x22).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2275)).w(0x16).w(0x2).w(0x125).w(0x137).w(0x1EB).w(0x163).w(0x1).w(0xDB).w(0x119).w(0x33)); // DefineHotspot "See"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2279)).w(0x17).w(0x2).w(0x66).w(0x161).w(0xA0).w(0x178).w(0x1).w(0xDB).w(0x119).w(0x33)); // DefineHotspot "Schwemmholz"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2285)).w(0x18).w(0x2).w(0x9D).w(0x9D).w(0xE8).w(0xEC).w(0x1).w(0xDB).w(0x119).w(0x33)); // DefineHotspot "Baum"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x228A)).w(0x19).w(0x2).w(0x9A).w(0xF5).w(0xF0).w(0x120).w(0x1).w(0x0).w(0x0).w(0x66)); // DefineHotspot "Büsche"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2270)).w(0x1A).w(0x2).w(0xC6).w(0x10E).w(0x124).w(0x123).w(0x1).w(0xDB).w(0x119).w(0x33)); // DefineHotspot "Ufer"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2291)).w(0x1B).w(0x2).w(0x121).w(0xFE).w(0x12B).w(0x10B).w(c.g8(g_flags + flag::ROOM36_MUSHROOM_PRESENT)).w(0x0).w(0x0).w(0x66)); // DefineHotspot "Pilz"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2296)).w(0x1C).w(0x2).w(0xC6).w(0x100).w(0xD4).w(0x112).w(c.g8(g_flags + flag::ROOM36_BUSHES_CLEARED)).w(0x0).w(0x0).w(0x66)); // DefineHotspot "Pyramide"
							}
						}
					}
				}
			} else {
				c.s8(g_flags + flag::ROOM36_LAKE_REFUSED_ONCE, 1);
				say({0x229F, 0x22AB, 0x22D0, 0x22F0}); // "Daaa rein ?"
			}
			break;
		case 0x1A: // Ufer
			if (c.g8(g_flags + flag::ROOM36_HERO_IN_LAKE)) {
				c.callFar(22, 0x0003, Args().w(0xA8).w(0xB7).w(0x5A9).w(0x87B2).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
				c.callFar(22, 0x018C, Args().w(0x0).w(0x0).w(0x0).w(0xDB).w(0x119).w(0x33).w(0x1)); // SeqHeroExit
				c.s8(g_itemNames + 0x3F0, 0);
				c.s8(g_itemNames + 0x3F5, 0);
				c.callFar(22, 0x0508, Args()); // HotspotsEnable
				c.callFar(22, 0x5638, Args().w(0x119)); // HeroScaleByY
				c.callFar(22, 0x01DA, Args().w(0x4).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0)); // SetObjectStates
				c.s8(g_flags + flag::ROOM36_HERO_IN_LAKE, 0);
				c.s8(g_flags + flag::ROOM36_HERO_ON_FAR_SHORE, 1);
				c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x226E)).w(0x12).w(0x2).w(0x114).w(0x2D).w(0x27F).w(0x180).w(0x1).w(0x0).w(0x0).w(0x33)); // DefineHotspot " "
				c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2270)).w(0x13).w(0x2).w(0x0).w(0x33).w(0x64).w(0x18F).w(0x1).w(0xDB).w(0x119).w(0x33)); // DefineHotspot "Ufer"
				c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2270)).w(0x14).w(0x2).w(0x1EB).w(0x135).w(0x27F).w(0x18F).w(0x1).w(0xDB).w(0x119).w(0x33)); // DefineHotspot "Ufer"
				c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2275)).w(0x15).w(0x2).w(0x63).w(0x121).w(0x125).w(0x18E).w(0x1).w(0xDB).w(0x119).w(0x33)); // DefineHotspot "See"
				c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2275)).w(0x16).w(0x2).w(0x125).w(0x137).w(0x1EB).w(0x163).w(0x1).w(0xDB).w(0x119).w(0x33)); // DefineHotspot "See"
				c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2279)).w(0x17).w(0x2).w(0x66).w(0x161).w(0xA0).w(0x178).w(0x1).w(0xDB).w(0x119).w(0x33)); // DefineHotspot "Schwemmholz"
				c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2285)).w(0x18).w(0x2).w(0x9D).w(0x9D).w(0xE8).w(0xEC).w(0x1).w(0xF3).w(0x102).w(0x66)); // DefineHotspot "Baum"
				if (c.g8(g_flags + flag::ROOM36_NOTICED_SOMETHING_IN_BUSHES)) {
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x1E).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x228A)).w(0x19).w(0x1).w(0x9A).w(0xF5).w(0xF0).w(0x120).w(0x1).w(0xD6).w(0x119).w(0x66)); // DefineHotspot "Büsche"
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2270)).w(0x1A).w(0x2).w(0xC6).w(0x10E).w(0x124).w(0x123).w(0x1).w(0xDB).w(0x119).w(0x33)); // DefineHotspot "Ufer"
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2291)).w(0x1B).w(0x2).w(0x121).w(0xFE).w(0x12B).w(0x10B).w(c.g8(g_flags + flag::ROOM36_MUSHROOM_PRESENT)).w(0x10F).w(0x110).w(0xFF88)); // DefineHotspot "Pilz"
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x7).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2296)).w(0x1C).w(0x2).w(0xC6).w(0x100).w(0xD4).w(0x112).w(c.g8(g_flags + flag::ROOM36_BUSHES_CLEARED)).w(0xD6).w(0x119).w(0x66)); // DefineHotspot "Pyramide"
				} else {
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x228A)).w(0x19).w(0x1).w(0x9A).w(0xF5).w(0xF0).w(0x120).w(0x1).w(0xD6).w(0x119).w(0x66)); // DefineHotspot "Büsche"
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2270)).w(0x1A).w(0x2).w(0xC6).w(0x10E).w(0x124).w(0x123).w(0x1).w(0xDB).w(0x119).w(0x33)); // DefineHotspot "Ufer"
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2291)).w(0x1B).w(0x2).w(0x121).w(0xFE).w(0x12B).w(0x10B).w(c.g8(g_flags + flag::ROOM36_MUSHROOM_PRESENT)).w(0x10F).w(0x110).w(0xFF88)); // DefineHotspot "Pilz"
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x7).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2296)).w(0x1C).w(0x2).w(0xC6).w(0x100).w(0xD4).w(0x112).w(c.g8(g_flags + flag::ROOM36_BUSHES_CLEARED)).w(0xD6).w(0x119).w(0x66)); // DefineHotspot "Pyramide"
				}
			}
			break;
		}
		break;
	case verb::onItem(verb::USE_WITH):
		switch (act) {
		case 0x915: // Messer + Büsche
			if (c.g8(g_flags + flag::ROOM36_NOTICED_SOMETHING_IN_BUSHES)) {
				if (c.g8(g_flags + flag::ROOM36_BUSHES_CLEARED)) {
					say({0x2518}); // "Dazu gibt es keinen Grund."
				} else {
					c.callFar(22, 0x0003, Args().w(0x83).w(0xA6).w(0x6B2).w(0x90EA).w(0x5).w(0x0).w(0x1).w(0xC0).w(0xFB).w(0x9).w(0xCB).w(0x42D3).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x7).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x2296)).w(0x1C).w(0x2).w(0xC6).w(0x100).w(0xD4).w(0x112).w(0x1).w(0xD6).w(0x119).w(0x66)); // DefineHotspot "Pyramide"
					say({0x24F4}); // "Hei ! Was erblickt da mein Auge...?"
					c.s8(g_flags + flag::ROOM36_BUSHES_CLEARED, 1);
					c.s8(g_flags + flag::ROOM36_PYRAMID1_REVEALED, 1);
				}
			} else {
				say({0x2518}); // "Dazu gibt es keinen Grund."
			}
			break;
		}
		break;
	case verb::onItem(verb::THROW_AT):
		switch (act) {
		case 0x9D9: // Drachenfeuer + See
		case 0x9DA: // Drachenfeuer + See
			if (c.g8(g_flags + flag::SNARE_PLANT_STUNNED)) {
				say({0x24C8}); // "Ich habe die Schlingpflanze schon betäubt !"
			} else {
				c.callFar(22, 0x0003, Args().w(0xA8).w(0xB7).w(0x5A8).w(0x4F99).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0xFFFF).w(0x19).w(0x0)); // SeqSetup1
				c.s8(g_flags + flag::SNARE_PLANT_STUNNED, 1);
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	default:
		defaultResponse(c);
	}
}

// procedure Room39Action   (1:3381), derived by tools/derive_room.py
void Room39Action(Ctx &c) {
	constexpr int SEG = 1;
	auto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x3275, l); };
	uint16_t verb = c.g16(g_verb), act = c.g16(g_action);
	switch (verb) {
	case verb::EXAMINE:
		switch (act) {
		case 0x12: // Becken
			say({0x3276}); // "Da gehts zurück in die Welt der Lebenden..."
			break;
		case 0x13: // Portal
			say({0x32A2, 0x32B6}); // "Ein solides Portal."
			break;
		case 0x14: // Pyramide
		case 0x15: // Pyramide
			say({0x32E0, 0x3301}); // "Steinpyramiden gibt`s hier genug"
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::PRESS:
		switch (act) {
		case 0x14: // Pyramide
			if (c.g8((uint16_t)(0x256D + c.g8(g_flags + flag::ROOM39_PYRAMID_SEQ_STEP))) != 1) {
				say({0x333F}); // "Die Pyramide ist blockiert."
				if (c.g8(g_flags + flag::ROOM39_RIGHT_PYRAMID_AT_REST)) {
					c.s8(g_flags + flag::ROOM39_RIGHT_PYRAMID_AT_REST, 1);
					c.s8(g_flags + flag::ROOM39_PYRAMID_SEQ_STEP, 1);
					c.s8(g_seqPlaceAnimObj, 1);
					c.s16(g_animObjectRes, 0xC618);
					c.s16(g_animObjectRes + 2, 0xCA);
				} else {
					c.callFar(22, 0x0003, Args().w(0xE3).w(0x8C).w(0x6A5).w(0x2D48).w(0x4).w(0x0).w(0x1).w(0x1CA).w(0xEB).w(0x9).w(0xC4).w(0x8E66).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x7).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x3336)).w(0x15).w(0x1).w(0x1CF).w(0xED).w(0x20A).w(0x141).w(0x1).w(0x1B7).w(0x146).w(0x11)); // DefineHotspot "Pyramide"
					c.s8(g_flags + flag::ROOM39_RIGHT_PYRAMID_AT_REST, 1);
					c.s8(g_flags + flag::ROOM39_PYRAMID_SEQ_STEP, 1);
					c.s8(g_seqPlaceAnimObj, 1);
					c.s16(g_animObjectRes, 0xC618);
					c.s16(g_animObjectRes + 2, 0xCA);
				}
			} else {
				c.s8(g_flags + flag::ROOM39_PYRAMID_SEQ_STEP, (uint8_t)(c.g8(g_flags + flag::ROOM39_PYRAMID_SEQ_STEP) + 1));
				c.s8(g_flags + flag::ROOM39_LEFT_PYRAMID_AT_REST, 0);
				c.callFar(22, 0x0003, Args().w(0x5B).w(0x9B).w(0x5DC).w(0x689B).w(0x4).w(0x0).w(0x1).w(0x5F).w(0xED).w(0x9).w(0xC4).w(0x7522).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
				c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x13).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x3336)).w(0x14).w(0x1).w(0x67).w(0xEF).w(0x9E).w(0x141).w(0x1).w(0xB6).w(0x147).w(0x55)); // DefineHotspot "Pyramide"
			}
			break;
		case 0x15: // Pyramide
			if (c.g8((uint16_t)(0x256D + c.g8(g_flags + flag::ROOM39_PYRAMID_SEQ_STEP))) == 3) {
				c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x13).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x3336)).w(0x15).w(0x1).w(0x1CF).w(0xED).w(0x20A).w(0x141).w(0x1).w(0x1B7).w(0x146).w(0x11)); // DefineHotspot "Pyramide"
				c.callFar(22, 0x0003, Args().w(0xE3).w(0x8C).w(0x5E3).w(0x8C7C).w(0x4).w(0x0).w(0x1).w(0x1CA).w(0xEB).w(0x9).w(0xC4).w(0xA7AA).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
				c.s8(g_flags + flag::ROOM39_RIGHT_PYRAMID_AT_REST, 0);
				if (c.g8(g_flags + flag::ROOM39_PYRAMID_SEQ_STEP) != 3) {
					if (c.g8(g_flags + flag::ROOM39_PYRAMID_SEQ_STEP) != 7) {
						if (c.g8(g_flags + flag::ROOM39_PYRAMID_SEQ_STEP) != 8) {
							if (c.g8(g_flags + flag::ROOM39_PYRAMID_SEQ_STEP) != 12) {
								c.s8(g_flags + flag::ROOM39_PYRAMID_SEQ_STEP, (uint8_t)(c.g8(g_flags + flag::ROOM39_PYRAMID_SEQ_STEP) + 1));
								if (c.g8(g_flags + flag::ROOM39_PYRAMID_SEQ_STEP) == 13) {
									c.callFar(22, 0x0003, Args().w(0xE3).w(0x8C).w(0x5E3).w(0x8C7C).w(0x4).w(0x0).w(0x1).w(0x1CA).w(0xEB).w(0x9).w(0xC4).w(0xA7AA).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
									say({0x335B, 0x3361}); // "Wow !"
									c.s8(g_flags + flag::ROOM39_PYRAMID_SEQ_STEP, 1);
									c.s8(g_flags + flag::ROOM39_PYRAMID_SEQ_1_OR_SOLVED, 5);
									c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x3336)).w(0x15).w(0x1).w(0x1CF).w(0xED).w(0x20A).w(0x141).w(0x1).w(0x1B7).w(0x146).w(0x11)); // DefineHotspot "Pyramide"
									c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x3336)).w(0x14).w(0x1).w(0x67).w(0xEF).w(0x9E).w(0x141).w(0x1).w(0xB6).w(0x147).w(0x55)); // DefineHotspot "Pyramide"
								}
							} else {
								c.s8(g_seqPlaceAnimObj, 1);
								c.s16(g_animObjectRes, 0x298C);
								c.s16(g_animObjectRes + 2, 0xCB);
								c.s8(g_flags + flag::ROOM39_PYRAMID_SEQ_STEP, (uint8_t)(c.g8(g_flags + flag::ROOM39_PYRAMID_SEQ_STEP) + 1));
								if (c.g8(g_flags + flag::ROOM39_PYRAMID_SEQ_STEP) == 13) {
									c.callFar(22, 0x0003, Args().w(0xE3).w(0x8C).w(0x5E3).w(0x8C7C).w(0x4).w(0x0).w(0x1).w(0x1CA).w(0xEB).w(0x9).w(0xC4).w(0xA7AA).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
									say({0x335B, 0x3361}); // "Wow !"
									c.s8(g_flags + flag::ROOM39_PYRAMID_SEQ_STEP, 1);
									c.s8(g_flags + flag::ROOM39_PYRAMID_SEQ_1_OR_SOLVED, 5);
									c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x3336)).w(0x15).w(0x1).w(0x1CF).w(0xED).w(0x20A).w(0x141).w(0x1).w(0x1B7).w(0x146).w(0x11)); // DefineHotspot "Pyramide"
									c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x3336)).w(0x14).w(0x1).w(0x67).w(0xEF).w(0x9E).w(0x141).w(0x1).w(0xB6).w(0x147).w(0x55)); // DefineHotspot "Pyramide"
								}
							}
						} else {
							c.s8(g_seqPlaceAnimObj, 1);
							c.s16(g_animObjectRes, 0x10AF);
							c.s16(g_animObjectRes + 2, 0xCB);
							c.s8(g_flags + flag::ROOM39_PYRAMID_SEQ_STEP, (uint8_t)(c.g8(g_flags + flag::ROOM39_PYRAMID_SEQ_STEP) + 1));
							if (c.g8(g_flags + flag::ROOM39_PYRAMID_SEQ_STEP) == 13) {
								c.callFar(22, 0x0003, Args().w(0xE3).w(0x8C).w(0x5E3).w(0x8C7C).w(0x4).w(0x0).w(0x1).w(0x1CA).w(0xEB).w(0x9).w(0xC4).w(0xA7AA).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
								say({0x335B, 0x3361}); // "Wow !"
								c.s8(g_flags + flag::ROOM39_PYRAMID_SEQ_STEP, 1);
								c.s8(g_flags + flag::ROOM39_PYRAMID_SEQ_1_OR_SOLVED, 5);
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x3336)).w(0x15).w(0x1).w(0x1CF).w(0xED).w(0x20A).w(0x141).w(0x1).w(0x1B7).w(0x146).w(0x11)); // DefineHotspot "Pyramide"
								c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x3336)).w(0x14).w(0x1).w(0x67).w(0xEF).w(0x9E).w(0x141).w(0x1).w(0xB6).w(0x147).w(0x55)); // DefineHotspot "Pyramide"
							}
						}
					} else {
						c.s8(g_seqPlaceAnimObj, 1);
						c.s16(g_animObjectRes, 0xF7D2);
						c.s16(g_animObjectRes + 2, 0xCA);
						c.s8(g_flags + flag::ROOM39_PYRAMID_SEQ_STEP, (uint8_t)(c.g8(g_flags + flag::ROOM39_PYRAMID_SEQ_STEP) + 1));
						if (c.g8(g_flags + flag::ROOM39_PYRAMID_SEQ_STEP) == 13) {
							c.callFar(22, 0x0003, Args().w(0xE3).w(0x8C).w(0x5E3).w(0x8C7C).w(0x4).w(0x0).w(0x1).w(0x1CA).w(0xEB).w(0x9).w(0xC4).w(0xA7AA).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
							say({0x335B, 0x3361}); // "Wow !"
							c.s8(g_flags + flag::ROOM39_PYRAMID_SEQ_STEP, 1);
							c.s8(g_flags + flag::ROOM39_PYRAMID_SEQ_1_OR_SOLVED, 5);
							c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x3336)).w(0x15).w(0x1).w(0x1CF).w(0xED).w(0x20A).w(0x141).w(0x1).w(0x1B7).w(0x146).w(0x11)); // DefineHotspot "Pyramide"
							c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x3336)).w(0x14).w(0x1).w(0x67).w(0xEF).w(0x9E).w(0x141).w(0x1).w(0xB6).w(0x147).w(0x55)); // DefineHotspot "Pyramide"
						}
					}
				} else {
					c.s8(g_seqPlaceAnimObj, 1);
					c.s16(g_animObjectRes, 0xDEF5);
					c.s16(g_animObjectRes + 2, 0xCA);
					c.s8(g_flags + flag::ROOM39_PYRAMID_SEQ_STEP, (uint8_t)(c.g8(g_flags + flag::ROOM39_PYRAMID_SEQ_STEP) + 1));
					if (c.g8(g_flags + flag::ROOM39_PYRAMID_SEQ_STEP) == 13) {
						c.callFar(22, 0x0003, Args().w(0xE3).w(0x8C).w(0x5E3).w(0x8C7C).w(0x4).w(0x0).w(0x1).w(0x1CA).w(0xEB).w(0x9).w(0xC4).w(0xA7AA).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
						say({0x335B, 0x3361}); // "Wow !"
						c.s8(g_flags + flag::ROOM39_PYRAMID_SEQ_STEP, 1);
						c.s8(g_flags + flag::ROOM39_PYRAMID_SEQ_1_OR_SOLVED, 5);
						c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x3336)).w(0x15).w(0x1).w(0x1CF).w(0xED).w(0x20A).w(0x141).w(0x1).w(0x1B7).w(0x146).w(0x11)); // DefineHotspot "Pyramide"
						c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x3336)).w(0x14).w(0x1).w(0x67).w(0xEF).w(0x9E).w(0x141).w(0x1).w(0xB6).w(0x147).w(0x55)); // DefineHotspot "Pyramide"
					}
				}
			} else {
				say({0x333F}); // "Die Pyramide ist blockiert."
				if (c.g8(g_flags + flag::ROOM39_LEFT_PYRAMID_AT_REST)) {
					c.s8(g_flags + flag::ROOM39_LEFT_PYRAMID_AT_REST, 1);
					c.s8(g_flags + flag::ROOM39_PYRAMID_SEQ_STEP, 1);
					c.s8(g_seqPlaceAnimObj, 1);
					c.s16(g_animObjectRes, 0xC618);
					c.s16(g_animObjectRes + 2, 0xCA);
				} else {
					c.callFar(22, 0x0003, Args().w(0x5B).w(0x9B).w(0x6A1).w(0xFCB8).w(0x4).w(0x0).w(0x1).w(0x5F).w(0xED).w(0x9).w(0xC4).w(0x5BDE).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x7).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x3336)).w(0x14).w(0x1).w(0x67).w(0xEF).w(0x9E).w(0x141).w(0x1).w(0xB6).w(0x147).w(0x55)); // DefineHotspot "Pyramide"
					c.s8(g_flags + flag::ROOM39_LEFT_PYRAMID_AT_REST, 1);
					c.s8(g_flags + flag::ROOM39_PYRAMID_SEQ_STEP, 1);
					c.s8(g_seqPlaceAnimObj, 1);
					c.s16(g_animObjectRes, 0xC618);
					c.s16(g_animObjectRes + 2, 0xCA);
				}
			}
			break;
		}
		break;
	case verb::OPEN:
		if (c.g8(g_flags + flag::ROOM39_PYRAMID_SEQ_1_OR_SOLVED) == 5) {
			c.callFar(22, 0x0003, Args().w(0x0).w(0x0).w(0x691).w(0xD37D).w(0x4).w(0x0).w(0x1).w(0xCF).w(0xB4).w(0x9).w(0xCA).w(0x8F6).w(0x0).w(0x0).w(0x0).w(0x0)); // SeqSetup1
			c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x332F)).w(0x13).w(0x1).w(0xD4).w(0x36).w(0x1B0).w(0x137).w(0x1).w(0x138).w(0x146).w(0x77)); // DefineHotspot "Portal"
			c.s8(g_flags + flag::ROOM39_PORTAL_OPEN, 1);
		} else {
			say({0x3313}); // "Das Portal ist verriegelt !"
		}
		break;
	case verb::PULL:
		switch (act) {
		case 0x14: // Pyramide
			if (c.g8((uint16_t)(0x256D + c.g8(g_flags + flag::ROOM39_PYRAMID_SEQ_STEP))) != 2) {
				c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x7).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x3336)).w(0x14).w(0x1).w(0x67).w(0xEF).w(0x9E).w(0x141).w(0x1).w(0xB6).w(0x147).w(0x55)); // DefineHotspot "Pyramide"
				if (c.g8(g_flags + flag::ROOM39_RIGHT_PYRAMID_AT_REST)) {
					c.callFar(22, 0x0003, Args().w(0x5B).w(0x9B).w(0x5D8).w(0xB3C6).w(0x4).w(0x0).w(0x1).w(0x5F).w(0xED).w(0x9).w(0xC4).w(0x5BDE).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
					c.s8(g_flags + flag::ROOM39_LEFT_PYRAMID_AT_REST, 1);
					c.s8(g_flags + flag::ROOM39_RIGHT_PYRAMID_AT_REST, 1);
					c.s8(g_flags + flag::ROOM39_PYRAMID_SEQ_STEP, 1);
					c.s8(g_seqPlaceAnimObj, 1);
					c.s16(g_animObjectRes, 0xC618);
					c.s16(g_animObjectRes + 2, 0xCA);
				} else {
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x7).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x3336)).w(0x15).w(0x1).w(0x1CF).w(0xED).w(0x20A).w(0x141).w(0x1).w(0x1B7).w(0x146).w(0x11)); // DefineHotspot "Pyramide"
					c.callFar(22, 0x032E, Args().w(0x1CA).w(0xEB).w(0x9).w(0xC4).w(0x8E66).w(0x0)); // PlaceObject
					c.callFar(22, 0x00BD, Args().w(0x5B).w(0x9B).w(0xE3).w(0x8C).w(0x5D8).w(0xB3C6).w(0x6A5).w(0x2D48).w(0x4).w(0x0).w(0x1).w(0x5F).w(0xED).w(0x9).w(0xC4).w(0x5BDE).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup2
					c.s8(g_flags + flag::ROOM39_LEFT_PYRAMID_AT_REST, 1);
					c.s8(g_flags + flag::ROOM39_RIGHT_PYRAMID_AT_REST, 1);
					c.s8(g_flags + flag::ROOM39_PYRAMID_SEQ_STEP, 1);
					c.s8(g_seqPlaceAnimObj, 1);
					c.s16(g_animObjectRes, 0xC618);
					c.s16(g_animObjectRes + 2, 0xCA);
				}
			} else {
				c.callFar(22, 0x0003, Args().w(0x5B).w(0x9B).w(0x5D8).w(0xB3C6).w(0x4).w(0x0).w(0x1).w(0x5F).w(0xED).w(0x9).w(0xC4).w(0x5BDE).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
				c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x7).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x3336)).w(0x14).w(0x1).w(0x67).w(0xEF).w(0x9E).w(0x141).w(0x1).w(0xB6).w(0x147).w(0x55)); // DefineHotspot "Pyramide"
				c.s8(g_flags + flag::ROOM39_PYRAMID_SEQ_STEP, (uint8_t)(c.g8(g_flags + flag::ROOM39_PYRAMID_SEQ_STEP) + 1));
				c.s8(g_flags + flag::ROOM39_LEFT_PYRAMID_AT_REST, 1);
			}
			break;
		case 0x15: // Pyramide
			if (c.g8((uint16_t)(0x256D + c.g8(g_flags + flag::ROOM39_PYRAMID_SEQ_STEP))) == 4) {
				c.s8(g_flags + flag::ROOM39_RIGHT_PYRAMID_AT_REST, 1);
				c.callFar(22, 0x0003, Args().w(0xE3).w(0x8C).w(0x5DF).w(0xD8D9).w(0x4).w(0x0).w(0x1).w(0x1CA).w(0xEB).w(0x9).w(0xC4).w(0x8E66).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
				c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x7).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x3336)).w(0x15).w(0x1).w(0x1CF).w(0xED).w(0x20A).w(0x141).w(0x1).w(0x1B7).w(0x146).w(0x11)); // DefineHotspot "Pyramide"
				if (c.g8(g_flags + flag::ROOM39_PYRAMID_SEQ_STEP) != 3) {
					if (c.g8(g_flags + flag::ROOM39_PYRAMID_SEQ_STEP) != 7) {
						if (c.g8(g_flags + flag::ROOM39_PYRAMID_SEQ_STEP) != 8) {
							if (c.g8(g_flags + flag::ROOM39_PYRAMID_SEQ_STEP) != 12) {
								c.s8(g_flags + flag::ROOM39_PYRAMID_SEQ_STEP, (uint8_t)(c.g8(g_flags + flag::ROOM39_PYRAMID_SEQ_STEP) + 1));
							} else {
								c.s8(g_seqPlaceAnimObj, 1);
								c.s16(g_animObjectRes, 0x298C);
								c.s16(g_animObjectRes + 2, 0xCB);
								c.s8(g_flags + flag::ROOM39_PYRAMID_SEQ_STEP, (uint8_t)(c.g8(g_flags + flag::ROOM39_PYRAMID_SEQ_STEP) + 1));
							}
						} else {
							c.s8(g_seqPlaceAnimObj, 1);
							c.s16(g_animObjectRes, 0x10AF);
							c.s16(g_animObjectRes + 2, 0xCB);
							c.s8(g_flags + flag::ROOM39_PYRAMID_SEQ_STEP, (uint8_t)(c.g8(g_flags + flag::ROOM39_PYRAMID_SEQ_STEP) + 1));
						}
					} else {
						c.s8(g_seqPlaceAnimObj, 1);
						c.s16(g_animObjectRes, 0xF7D2);
						c.s16(g_animObjectRes + 2, 0xCA);
						c.s8(g_flags + flag::ROOM39_PYRAMID_SEQ_STEP, (uint8_t)(c.g8(g_flags + flag::ROOM39_PYRAMID_SEQ_STEP) + 1));
					}
				} else {
					c.s8(g_seqPlaceAnimObj, 1);
					c.s16(g_animObjectRes, 0xDEF5);
					c.s16(g_animObjectRes + 2, 0xCA);
					c.s8(g_flags + flag::ROOM39_PYRAMID_SEQ_STEP, (uint8_t)(c.g8(g_flags + flag::ROOM39_PYRAMID_SEQ_STEP) + 1));
				}
			} else {
				c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x7).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x3336)).w(0x15).w(0x1).w(0x1CF).w(0xED).w(0x20A).w(0x141).w(0x1).w(0x1B7).w(0x146).w(0x11)); // DefineHotspot "Pyramide"
				if (c.g8(g_flags + flag::ROOM39_LEFT_PYRAMID_AT_REST)) {
					c.callFar(22, 0x0003, Args().w(0xE3).w(0x8C).w(0x5DF).w(0xD8D9).w(0x4).w(0x0).w(0x1).w(0x1CA).w(0xEB).w(0x9).w(0xC4).w(0x8E66).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
					c.s8(g_flags + flag::ROOM39_LEFT_PYRAMID_AT_REST, 1);
					c.s8(g_flags + flag::ROOM39_RIGHT_PYRAMID_AT_REST, 1);
					c.s8(g_flags + flag::ROOM39_PYRAMID_SEQ_STEP, 1);
					c.s8(g_seqPlaceAnimObj, 1);
					c.s16(g_animObjectRes, 0xC618);
					c.s16(g_animObjectRes + 2, 0xCA);
				} else {
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x7).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x3336)).w(0x14).w(0x1).w(0x67).w(0xEF).w(0x9E).w(0x141).w(0x1).w(0xB6).w(0x147).w(0x55)); // DefineHotspot "Pyramide"
					c.callFar(22, 0x032E, Args().w(0x5F).w(0xED).w(0x9).w(0xC4).w(0x5BDE).w(0x0)); // PlaceObject
					c.callFar(22, 0x00BD, Args().w(0xE3).w(0x8C).w(0x5B).w(0x9B).w(0x5DF).w(0xD8D9).w(0x6A1).w(0xFCB8).w(0x4).w(0x0).w(0x1).w(0x1CA).w(0xEB).w(0x9).w(0xC4).w(0x8E66).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup2
					c.s8(g_flags + flag::ROOM39_LEFT_PYRAMID_AT_REST, 1);
					c.s8(g_flags + flag::ROOM39_RIGHT_PYRAMID_AT_REST, 1);
					c.s8(g_flags + flag::ROOM39_PYRAMID_SEQ_STEP, 1);
					c.s8(g_seqPlaceAnimObj, 1);
					c.s16(g_animObjectRes, 0xC618);
					c.s16(g_animObjectRes + 2, 0xCA);
				}
			}
			break;
		}
		break;
	case verb::WALK:
		switch (act) {
		case 0x12: // Becken
			if (c.g8(g_flags + flag::ROOM39_PORTAL_OPEN)) {
				c.callFar(22, 0x0003, Args().w(0xA0).w(0xC2).w(0x695).w(0xD4F3).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
				c.s8(g_leaveRoom, 1);
				c.s8(g_room, room::R37_UNDERWATER_TUNNEL);
			} else {
				c.callFar(22, 0x0003, Args().w(0xA0).w(0xC2).w(0x5B1).w(0xA94B).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
				c.s8(g_leaveRoom, 1);
				c.s8(g_room, room::R37_UNDERWATER_TUNNEL);
			}
			break;
		case 0x13: // Portal
			if (c.g8(g_flags + flag::ROOM39_PORTAL_OPEN)) {
				c.s8(g_leaveRoom, 1);
				c.s8(g_room, room::R3A_PYRAMID_HALL);
			} else {
				say({0x3258}); // "Das Portal ist verschlossen."
			}
			break;
		}
		break;
	default:
		defaultResponse(c);
	}
}

// procedure Room3DAction   (1:13FD), derived by tools/derive_room.py
void Room3DAction(Ctx &c) {
	constexpr int SEG = 1;
	auto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x1306, l); };
	uint16_t verb = c.g16(g_verb), act = c.g16(g_action);
	switch (verb) {
	case verb::EXAMINE:
		switch (act) {
		case 0x13: // Nüssehaufen
			say({0x12AB, 0x12C2, 0x12E1}); // "Jede Menge Golaanüsse."
			break;
		case 0x14: // Sprechanlage
			say({0x1307}); // "Hm. Wozu ist dieses Ding denn gut ?"
			break;
		case 0x15: // Knopf
			say({0x132B}); // "Das ist ein Knopf. Wie spannend !"
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::TAKE:
		switch (act) {
		case 0x13: // Nüssehaufen
			say({0x134D}); // "Ich glaube, die laß` ich lieber hier."
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::PRESS:
		switch (act) {
		case 0x15: // Knopf
			if (c.g8(g_flags + flag::FUEL_LEAK_ALARM_RAISED)) {
				say({0x1373, 0x139B}); // "Ich sollte nun wirklich keine Zeit mehr"
			} else {
				c.callFar(22, 0x0003, Args().w(0xD6).w(0xAD).w(0x68E).w(0x7780).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
				c.callFar(19, 0x76DF, Args().w(dlg::INTERCOM).w(0xB).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::WALK:
		switch (act) {
		case 0x12: // Ausgang
			c.s8(g_leaveRoom, 1);
			c.s8(g_room, room::R16_BARRACKS_YARD);
			break;
		}
		break;
	case verb::onItem(verb::USE_WITH):
		switch (act) {
		case 0x120B: // Golaakiste + Nüssehaufen
			say({0x13BE}); // "Ich bin doch nicht blöd. Die Nüsse werd` ich einfach behalten."
			break;
		default:
			defaultResponse(c);
		}
		break;
	default:
		defaultResponse(c);
	}
}

// procedure Room3EAction   (8:30B7), derived by tools/derive_room.py
void Room3EAction(Ctx &c) {
	constexpr int SEG = 8;
	auto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x301D, l); };
	uint16_t verb = c.g16(g_verb), act = c.g16(g_action);
	switch (verb) {
	case verb::EXAMINE:
		switch (act) {
		case 0x12: // Laderaum
			say({0x300A}); // "Ziemlich eng hier."
			break;
		case 0x13: // Tür
			say({0x301E}); // "Die ist verriegelt und verrammelt."
			break;
		case 0x14: // Holzkisten
			say({0x3041, 0x306B}); // "Kisten, Kästen, Tonnen, Fässer und Säcke."
			break;
		case 0x15: // Mädchen
			say({0x308E}); // "Das ist das Mädchen aus der Wachhütte..."
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::TALK_TO:
		switch (act) {
		case 0x15: // Mädchen
			if (c.g8(g_flags + flag::HELLAMI_SNUBBED_HERO)) {
				c.callFar(19, 0x76DF, Args().w(dlg::HELLAMI_SHIP_HOLD).w(0xA).w(0x2).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
			} else {
				c.callFar(19, 0x76DF, Args().w(dlg::HELLAMI_SHIP_HOLD).w(0xA).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	default:
		defaultResponse(c);
	}
}

// procedure Room0AbAction   (1:2216), derived by tools/derive_room.py
void Room0AbAction(Ctx &c) {
	constexpr int SEG = 1;
	auto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x21A6, l); };
	uint16_t verb = c.g16(g_verb), act = c.g16(g_action);
	switch (verb) {
	case verb::EXAMINE:
		switch (act) {
		case 0x13: // Wachleiter
			say({0x2171}); // "Ein Höhlenweltler... offenbar im Dienst der Drakken."
			break;
		case 0x14: // Drakkenoffizier
			say({0x21A7, 0x21CB, 0x21F2}); // "Puuh... ein echt ungemütlicher Typ."
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::TALK_TO:
		switch (act) {
		case 0x13: // Wachleiter
			if (c.g8(g_flags + flag::REBELS_SUMMONED_TO_HALANTOOR)) {
				c.callFar(19, 0x76DF, Args().w(dlg::HUSBARUL_VISIT).w(0xB).w(0xC).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
			} else {
				if (c.g8(g_flags + flag::STINK_MUSHROOM_PRANK_PENDING)) {
					c.callFar(19, 0x76DF, Args().w(dlg::HUSBARUL_VISIT).w(0xB).w(0xC).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
				} else {
					if (c.g8(g_flags + flag::TALKED_TO_WACHLEITER)) {
						c.callFar(19, 0x76DF, Args().w(dlg::HUSBARUL_VISIT).w(0xB).w(0xB).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
					} else {
						c.callFar(19, 0x76DF, Args().w(dlg::HUSBARUL_VISIT).w(0xB).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
					}
				}
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::WALK:
		switch (act) {
		case 0x12: // Ausgang / Gang
			c.s8(g_leaveRoom, 1);
			c.s8(g_room, room::R1A_WAHRINGEN_GATE);
			break;
		}
		break;
	default:
		defaultResponse(c);
	}
}

// procedure Room0FaAction   (11:11CA), derived by tools/derive_room.py
void Room0FaAction(Ctx &c) {
	constexpr int SEG = 11;
	auto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x10F4, l); };
	uint16_t verb = c.g16(g_verb), act = c.g16(g_action);
	switch (verb) {
	case verb::EXAMINE:
		switch (act) {
		case 0x12: // Gang
			say({0x10BD, 0x10D4}); // "Das ist der Zugang zum"
			break;
		case 0x13: // Gang
			say({0x10F5}); // "Dort geht es zum vorderen Gefängnisgang."
			break;
		case 0x14: // Tisch
			say({0x111E}); // "Den Tisch kenne ich auch..."
			break;
		case 0x16: // Zellentür
			say({0x113A}); // "Da geht es in die Zelle 201..."
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::CLOSE:
		switch (act) {
		case 0x16: // Zellentür
			c.callFar(22, 0x72B4, Args().w(0x6).w(0x2).w(0x5).p(codeStr(c, SEG, 0x10F4)).w(0x5).w(0xA6).w(0x5225).w(0x0).w(0x0).w(0x100).w(0xAD).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnimWithObject
			c.s8(g_flags + flag::CELL201_DOOR_CLOSED, 1);
			c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x1159)).w(0x16).w(0x1).w(0x103).w(0xAF).w(0x115).w(0xFE).w(0x1).w(0x122).w(0xFD).w(0x55)); // DefineHotspot "Zellentür"
			c.callFar(22, 0x941C, Args().w(0x1).w(0x2).w(0x6).w(0x0).w(0x0)); // SetHotspotState
			break;
		}
		break;
	case verb::WALK:
		switch (act) {
		case 0x12: // Gang
			c.s8(g_leaveRoom, 1);
			c.s8(g_room, room::R14_PRISON_CORRIDOR_REAR);
			break;
		case 0x13: // Gang
			c.s8(g_leaveRoom, 1);
			c.s8(g_room, room::R0B_PRISON_CORRIDOR_FRONT);
			break;
		case 0x16: // Zellentür
			if (!c.g8(g_flags + flag::CELL201_DOOR_CLOSED)) {
				c.s8(g_leaveRoom, 1);
				c.s8(g_room, room::R11_CELL_201);
			}
			break;
		}
		break;
	case verb::onItem(verb::USE_WITH):
		switch (act) {
		case 0x462: // Hauptschlüssel + Zellentür
		case 0x14CA: // brauner Schlüssel + Zellentür
			if (c.g8(g_flags + flag::CELL201_DOOR_CLOSED)) {
				c.callFar(22, 0x72B4, Args().w(0x6).w(0x1).w(0x5).p(codeStr(c, SEG, 0x10F4)).w(0x5).w(0xA6).w(0x5225).w(0x0).w(0x0).w(0x100).w(0xAD).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnimWithObject
				c.s8(g_flags + flag::CELL201_DOOR_CLOSED, 0);
				c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0xC).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x1159)).w(0x16).w(0x1).w(0x103).w(0xAF).w(0x115).w(0xFE).w(0x1).w(0x122).w(0xFD).w(0x55)); // DefineHotspot "Zellentür"
				c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x6).w(0x0).w(0x0)); // SetHotspotState
			} else {
				say({0x118E}); // "Offene Türen aufschließen ? Nein soweit bin ich noch nicht."
			}
			break;
		case 0x1272: // weißer Schlüssel + Zellentür
		case 0x12D6: // grüner Schlüssel + Zellentür
		case 0x133A: // roter Schlüssel + Zellentür
		case 0x139E: // gelber Schlüssel + Zellentür
		case 0x1402: // schwarzer Schlüssel + Zellentür
		case 0x1466: // oranger Schlüssel + Zellentür
		case 0x152E: // blauer Schlüssel + Zellentür
		case 0x1592: // grauer Schlüssel + Zellentür
			c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x10F4)).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x1).w(0x0).w(0x0)); // HeroUseAnim
			say({0x1163}); // "Hm. Dieser Schlüssel passt offenbar nicht."
			break;
		default:
			defaultResponse(c);
		}
		break;
	default:
		defaultResponse(c);
	}
}

// procedure Room0FbAction   (11:15F9), derived by tools/derive_room.py
void Room0FbAction(Ctx &c) {
	constexpr int SEG = 11;
	auto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x14AD, l); };
	uint16_t verb = c.g16(g_verb), act = c.g16(g_action);
	switch (verb) {
	case verb::EXAMINE:
		switch (act) {
		case 0x12: // Gang
			say({0x14BD, 0x14D4}); // "Das ist der Zugang zum"
			break;
		case 0x13: // Gang
			say({0x14F4}); // "Dort geht es zum vorderen Gefängnisgang."
			break;
		case 0x14: // Tisch
			say({0x151D}); // "Den Tisch kenne ich auch..."
			break;
		case 0x15: // Wächter
			say({0x1539, 0x1550}); // "Da ist ja mein Spezi !"
			break;
		case 0x16: // Zellentür
			say({0x157E}); // "Da geht es in die Zelle 201..."
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::BEAT_UP:
		switch (act) {
		case 0x15: // Wächter
			say({0x159D, 0x15CE}); // "Ich weiß nicht, ob ich dem Kerl gewachsen bin..."
			break;
		}
		break;
	case verb::WALK:
		switch (act) {
		case 0x12: // Gang
		case 0x16: // Zellentür
			if (c.g8(g_flags + flag::ROOM0F_GUARD_WARNING_GIVEN)) {
				c.callFar(19, 0x76DF, Args().w(dlg::PRISON_GUARD_CAUGHT).w(0x11).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
			} else {
				say({0x1472, 0x148E}); // "Das ist nicht ungefährlich."
				c.s8(g_flags + flag::ROOM0F_GUARD_WARNING_GIVEN, 1);
				c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x14AE)).w(0x12).w(0x1).w(0x12B).w(0xB0).w(0x18B).w(0xE2).w(0x1).w(0x112).w(0x115).w(0x22)); // DefineHotspot "Gang"
				c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x14B3)).w(0x16).w(0x1).w(0x103).w(0xAF).w(0x115).w(0xFE).w(0x1).w(0x112).w(0x115).w(0x22)); // DefineHotspot "Zellentür"
			}
			break;
		case 0x13: // Gang
			c.s8(g_leaveRoom, 1);
			c.s8(g_room, room::R0B_PRISON_CORRIDOR_FRONT);
			break;
		}
		break;
	default:
		defaultResponse(c);
	}
}

// procedure Room20aAction   (1:12A1), derived by tools/derive_room.py
void Room20aAction(Ctx &c) {
	uint16_t verb = c.g16(g_verb);
	switch (verb) {
	}
}

// procedure Room20bAction   (1:299E), derived by tools/derive_room.py
void Room20bAction(Ctx &c) {
	constexpr int SEG = 1;
	auto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x2701, l); };
	uint16_t verb = c.g16(g_verb), act = c.g16(g_action);
	switch (verb) {
	case verb::EXAMINE:
		switch (act) {
		case 0x13: // Tempelstadt
			say({0x26C0, 0x26DE}); // "Das sagenumwobene Sekamidoor."
			break;
		case 0x14: // Statue
			c.s8(g_leaveRoom, 1);
			c.s8(g_room, room::R21_SEKAMIDOOR_STATUE);
			break;
		case 0x15: // Stein
			say({0x2702, 0x272B}); // "Das muß der Stein der Äonen sein. Er hat"
			break;
		case 0x16: // Turm
		case 0x17: // Turm
		case 0x18: // Turm
			say({0x274F, 0x2769, 0x2781, 0x27A9, 0x27CA}); // "Das muß das Geheimnis der"
			break;
		case 0x19: // Lichtstrahl
		case 0x1A: // Lichtstrahl
		case 0x1B: // Lichtstrahl
			say({0x27FB, 0x2822, 0x2846}); // "Erstaunlich. Fast wie ein Laserstrahl."
			break;
		case 0x1C: // Steinquader
		case 0x1D: // Steinquader
		case 0x1E: // Steinquader
			say({0x286E, 0x2886, 0x28A3}); // "Drei große Steinquader."
			break;
		case 0x1F: // Gusmar
			say({0x28BD}); // "Das ist Gusmar, der Wächter von Sekamidoor."
			break;
		case 0x20: // Loch
			if (c.g8(g_flags + flag::QUELTHAN_IN_TEMPLE_HOLE)) {
				say({0x28E9}); // "Da steckt der Quel-Than drin."
			} else {
				say({0x2907, 0x292A, 0x2952}); // "Hm. Da ist ein kleines Loch in der"
			}
			break;
		case 0x21: // Vertiefung
			say({0x2965, 0x2981}); // "Da sind ovale Vertiefungen."
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::TALK_TO:
		switch (act) {
		case 0x1F: // Gusmar
		case 0x22: // Maomi
			c.s16(g_flags + flag::MAOMI_DLG_MOOD_SCORE_W, 0x0);
			if (c.g8(g_flags + flag::ROOM20_LIGHT_TOWERS_ACTIVE)) {
				c.callFar(19, 0x76DF, Args().w(dlg::SEKAMIDOOR_LIGHT_BEAM).w(0x3).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
			} else {
				if (c.g8(g_flags + flag::ROOM20_STONE_BLOCKS_RAISED)) {
					if (c.g8(g_flags + flag::MAOMI_STAYS_WITH_GUSMAR)) {
						c.callFar(19, 0x76DF, Args().w(dlg::MAOMI_MIRROR_LEGEND).w(0x3).w(0xC).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
					} else {
						c.callFar(19, 0x76DF, Args().w(dlg::MAOMI_MIRROR_LEGEND).w(0x3).w(0xA).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
					}
				} else {
					if (c.g8(g_flags + flag::GUSMAR_FRIENDLY_BRIEF)) {
						c.callFar(19, 0x76DF, Args().w(dlg::GUSMAR).w(0x3).w(0x3F).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
					} else {
						if (c.g8(g_flags + flag::GUSMAR_FRIENDLY_FULL)) {
							c.callFar(19, 0x76DF, Args().w(dlg::GUSMAR).w(0x3).w(0x3F).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
						} else {
							if (c.g8(g_flags + flag::KNOWS_QUELTHAN_QUEST)) {
								c.callFar(19, 0x76DF, Args().w(dlg::GUSMAR).w(0x3).w(0x3F).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
							} else {
								if (c.g8(g_flags + flag::GUSMAR_SENT_HERO_AWAY_TWICE)) {
									c.callFar(19, 0x76DF, Args().w(dlg::GUSMAR).w(0x3).w(0x3C).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
								} else {
									if (c.g8(g_flags + flag::GUSMAR_SENT_HERO_AWAY_ONCE)) {
										c.callFar(19, 0x76DF, Args().w(dlg::GUSMAR).w(0x3).w(0x3B).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
									} else {
										c.callFar(19, 0x76DF, Args().w(dlg::GUSMAR).w(0x3).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
									}
								}
							}
						}
					}
				}
			}
			break;
		}
		break;
	case verb::WALK:
		switch (act) {
		case 0x12: // Weg
			c.s8(g_leaveRoom, 1);
			c.s8(g_room, room::R1F_RUINED_CITY_VIEW);
			break;
		default:
			defaultResponse(c);
		}
		break;
	default:
		defaultResponse(c);
	}
}

// procedure Room25aAction   (9:2536), derived by tools/derive_room.py
void Room25aAction(Ctx &c) {
	constexpr int SEG = 9;
	auto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x247F, l); };
	uint16_t verb = c.g16(g_verb), act = c.g16(g_action);
	switch (verb) {
	case verb::EXAMINE:
		switch (act) {
		case 0x13: // Gast
			if (c.g8(g_flags + flag::QUALBERT_MET_OFFER_DECLINED)) {
				say({0x243E, 0x245A}); // "Qualbert ist noch immer da."
			} else {
				say({0x2480, 0x24B3}); // "Ein einsamer Gast - wohl einer von denen, die sich"
			}
			break;
		case 0x14: // Wirt
			say({0x24E4}); // "Das scheint der Wirt dieses Gasthauses zu sein."
			break;
		case 0x15: // Drakken / Frau
			say({0x2514}); // "Eine Frau weiblichen Geschlechts."
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::TALK_TO:
		switch (act) {
		case 0x13: // Gast
			if (c.g8(g_flags + flag::BROTHERS_HIRED_HERO_VS_QUALBERT)) {
				if (c.g8(g_flags + flag::QUALBERT_PAID_DELIVERY_REWARD)) {
					if (c.g8(g_flags + flag::CREAM_PIE_1_CARRIED)) {
						c.callFar(19, 0x76DF, Args().w(dlg::QUALBERT_PIE).w(0x11).w(0x9).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
					} else {
						if (c.g8(g_flags + flag::CREAM_PIE_2_CARRIED)) {
							c.callFar(19, 0x76DF, Args().w(dlg::QUALBERT_PIE).w(0x11).w(0x9).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
						} else {
							if (c.g8(g_flags + flag::QUALBERT_UNUSED_84)) {
								if (c.g8(g_flags + flag::PACKAGE_DELIVERED_TO_BROTHERS)) {
									c.callFar(19, 0x76DF, Args().w(dlg::QUALBERT_PACKAGE_OFFER).w(0x11).w(0x13).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
								} else {
									if (c.g8(g_flags + flag::GOT_PACKAGE_FROM_QUALBERT)) {
										c.callFar(19, 0x76DF, Args().w(dlg::QUALBERT_PACKAGE_OFFER).w(0x11).w(0x13).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
									} else {
										if (c.g8(g_flags + flag::QUALBERT_MET_OFFER_DECLINED)) {
											c.callFar(19, 0x76DF, Args().w(dlg::QUALBERT_PACKAGE_OFFER).w(0x11).w(0x12).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
										} else {
											c.callFar(19, 0x76DF, Args().w(dlg::QUALBERT_PACKAGE_OFFER).w(0x11).w(0x11).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
										}
									}
								}
							} else {
								if (c.g8(g_flags + flag::PACKAGE_DELIVERED_TO_BROTHERS)) {
									c.callFar(19, 0x76DF, Args().w(dlg::QUALBERT_PACKAGE_OFFER).w(0x11).w(0x13).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
								} else {
									if (c.g8(g_flags + flag::GOT_PACKAGE_FROM_QUALBERT)) {
										c.callFar(19, 0x76DF, Args().w(dlg::QUALBERT_PACKAGE_OFFER).w(0x11).w(0x13).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
									} else {
										if (c.g8(g_flags + flag::QUALBERT_MET_OFFER_DECLINED)) {
											c.callFar(19, 0x76DF, Args().w(dlg::QUALBERT_PACKAGE_OFFER).w(0x11).w(0x12).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
										} else {
											c.callFar(19, 0x76DF, Args().w(dlg::QUALBERT_PACKAGE_OFFER).w(0x11).w(0x11).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
										}
									}
								}
							}
						}
					}
				} else {
					if (c.g8(g_flags + flag::QUALBERT_UNUSED_84)) {
						if (c.g8(g_flags + flag::CREAM_PIE_1_CARRIED)) {
							c.callFar(19, 0x76DF, Args().w(dlg::QUALBERT_PIE).w(0x11).w(0xA).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
						} else {
							if (c.g8(g_flags + flag::CREAM_PIE_2_CARRIED)) {
								c.callFar(19, 0x76DF, Args().w(dlg::QUALBERT_PIE).w(0x11).w(0xA).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
							} else {
								if (c.g8(g_flags + flag::PACKAGE_DELIVERED_TO_BROTHERS)) {
									c.callFar(19, 0x76DF, Args().w(dlg::QUALBERT_PAYMENT).w(0x11).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
								} else {
									if (c.g8(g_flags + flag::GOT_PACKAGE_FROM_QUALBERT)) {
										c.callFar(19, 0x76DF, Args().w(dlg::QUALBERT_PACKAGE_OFFER).w(0x11).w(0x13).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
									} else {
										if (c.g8(g_flags + flag::QUALBERT_MET_OFFER_DECLINED)) {
											c.callFar(19, 0x76DF, Args().w(dlg::QUALBERT_PACKAGE_OFFER).w(0x11).w(0x12).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
										} else {
											c.callFar(19, 0x76DF, Args().w(dlg::QUALBERT_PACKAGE_OFFER).w(0x11).w(0x11).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
										}
									}
								}
							}
						}
					} else {
						if (c.g8(g_flags + flag::PACKAGE_DELIVERED_TO_BROTHERS)) {
							c.callFar(19, 0x76DF, Args().w(dlg::QUALBERT_PAYMENT).w(0x11).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
						} else {
							if (c.g8(g_flags + flag::GOT_PACKAGE_FROM_QUALBERT)) {
								c.callFar(19, 0x76DF, Args().w(dlg::QUALBERT_PACKAGE_OFFER).w(0x11).w(0x13).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
							} else {
								if (c.g8(g_flags + flag::QUALBERT_MET_OFFER_DECLINED)) {
									c.callFar(19, 0x76DF, Args().w(dlg::QUALBERT_PACKAGE_OFFER).w(0x11).w(0x12).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
								} else {
									c.callFar(19, 0x76DF, Args().w(dlg::QUALBERT_PACKAGE_OFFER).w(0x11).w(0x11).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
								}
							}
						}
					}
				}
			} else {
				if (c.g8(g_flags + flag::PACKAGE_DELIVERED_TO_BROTHERS)) {
					if (c.g8(g_flags + flag::QUALBERT_PAID_DELIVERY_REWARD)) {
						c.callFar(19, 0x76DF, Args().w(dlg::QUALBERT_PACKAGE_OFFER).w(0x11).w(0x13).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
					} else {
						c.callFar(19, 0x76DF, Args().w(dlg::QUALBERT_PAYMENT).w(0x11).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
					}
				} else {
					if (c.g8(g_flags + flag::GOT_PACKAGE_FROM_QUALBERT)) {
						c.callFar(19, 0x76DF, Args().w(dlg::QUALBERT_PACKAGE_OFFER).w(0x11).w(0x13).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
					} else {
						if (c.g8(g_flags + flag::QUALBERT_MET_OFFER_DECLINED)) {
							c.callFar(19, 0x76DF, Args().w(dlg::QUALBERT_PACKAGE_OFFER).w(0x11).w(0x12).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
						} else {
							c.callFar(19, 0x76DF, Args().w(dlg::QUALBERT_PACKAGE_OFFER).w(0x11).w(0x11).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
						}
					}
				}
			}
			break;
		case 0x14: // Wirt
			if (c.g8(g_flags + flag::WIRT_BOUGHT_BEER_RECIPE)) {
				c.callFar(19, 0x76DF, Args().w(dlg::INN_KEEPER_BEER_RECIPE).w(0x11).w(0x9).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
			} else {
				if (c.g8(g_flags + flag::WIRT_RECIPE_PRICE_DECLINED)) {
					if (c.g8(g_flags + flag::HAS_BEER_CAN)) {
						c.callFar(19, 0x76DF, Args().w(dlg::INN_KEEPER_BEER_RECIPE).w(0x11).w(0x8).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
					} else {
						if (c.g8(g_flags + flag::WIRT_WANTS_BEER_RECIPE)) {
							if (c.g8(g_flags + flag::TALKED_TO_WIRT)) {
								c.callFar(19, 0x76DF, Args().w(dlg::INN_KEEPER_DRINKS).w(0x11).w(0x11).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
							} else {
								c.callFar(19, 0x76DF, Args().w(dlg::INN_KEEPER_DRINKS).w(0x11).w(0x10).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
							}
						} else {
							if (c.g8(g_flags + flag::TALKED_TO_WIRT)) {
								c.callFar(19, 0x76DF, Args().w(dlg::INN_KEEPER_DRINKS).w(0x11).w(0x11).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
							} else {
								c.callFar(19, 0x76DF, Args().w(dlg::INN_KEEPER_DRINKS).w(0x11).w(0x10).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
							}
						}
					}
				} else {
					if (c.g8(g_flags + flag::WIRT_WANTS_BEER_RECIPE)) {
						if (c.g8(g_flags + flag::HAS_BEER_CAN)) {
							c.callFar(19, 0x76DF, Args().w(dlg::INN_KEEPER_BEER_RECIPE).w(0x11).w(0x7).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
						} else {
							if (c.g8(g_flags + flag::TALKED_TO_WIRT)) {
								c.callFar(19, 0x76DF, Args().w(dlg::INN_KEEPER_DRINKS).w(0x11).w(0x11).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
							} else {
								c.callFar(19, 0x76DF, Args().w(dlg::INN_KEEPER_DRINKS).w(0x11).w(0x10).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
							}
						}
					} else {
						if (c.g8(g_flags + flag::TALKED_TO_WIRT)) {
							c.callFar(19, 0x76DF, Args().w(dlg::INN_KEEPER_DRINKS).w(0x11).w(0x11).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
						} else {
							c.callFar(19, 0x76DF, Args().w(dlg::INN_KEEPER_DRINKS).w(0x11).w(0x10).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
						}
					}
				}
			}
			break;
		case 0x15: // Drakken / Frau
			c.callFar(19, 0x76DF, Args().w(dlg::INN_WOMAN).w(0x3).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::WALK:
		switch (act) {
		case 0x12: // Ausgang
			c.s8(g_leaveRoom, 1);
			c.s8(g_room, room::R23_GROCERY_STREET);
			c.s8(g_flags + flag::INN_LECTURE_VARIANT_ACTIVE, 0);
			break;
		default:
			defaultResponse(c);
		}
		break;
	default:
		defaultResponse(c);
	}
}

// procedure Room25bAction   (9:22FF), derived by tools/derive_room.py
void Room25bAction(Ctx &c) {
	constexpr int SEG = 9;
	auto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x22DC, l); };
	uint16_t verb = c.g16(g_verb), act = c.g16(g_action);
	switch (verb) {
	case verb::EXAMINE:
		switch (act) {
		case 0x14: // Wirt
			say({0x22AC}); // "Das scheint der Wirt dieses Gasthauses zu sein."
			break;
		case 0x16: // Frau
			say({0x22DD}); // "Eine Frau weiblichen Geschlechts."
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::TALK_TO:
		switch (act) {
		case 0x14: // Wirt
			if (c.g8(g_flags + flag::WIRT_BOUGHT_BEER_RECIPE)) {
				c.callFar(19, 0x76DF, Args().w(dlg::INN_KEEPER_BEER_RECIPE).w(0x11).w(0x9).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
			} else {
				if (c.g8(g_flags + flag::WIRT_RECIPE_PRICE_DECLINED)) {
					if (c.g8(g_flags + flag::HAS_BEER_CAN)) {
						c.callFar(19, 0x76DF, Args().w(dlg::INN_KEEPER_BEER_RECIPE).w(0x11).w(0x8).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
					} else {
						if (c.g8(g_flags + flag::WIRT_WANTS_BEER_RECIPE)) {
							if (c.g8(g_flags + flag::TALKED_TO_WIRT)) {
								c.callFar(19, 0x76DF, Args().w(dlg::INN_KEEPER_DRINKS).w(0x11).w(0x11).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
							} else {
								c.callFar(19, 0x76DF, Args().w(dlg::INN_KEEPER_DRINKS).w(0x11).w(0x10).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
							}
						} else {
							if (c.g8(g_flags + flag::TALKED_TO_WIRT)) {
								c.callFar(19, 0x76DF, Args().w(dlg::INN_KEEPER_DRINKS).w(0x11).w(0x11).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
							} else {
								c.callFar(19, 0x76DF, Args().w(dlg::INN_KEEPER_DRINKS).w(0x11).w(0x10).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
							}
						}
					}
				} else {
					if (c.g8(g_flags + flag::WIRT_WANTS_BEER_RECIPE)) {
						if (c.g8(g_flags + flag::HAS_BEER_CAN)) {
							c.callFar(19, 0x76DF, Args().w(dlg::INN_KEEPER_BEER_RECIPE).w(0x11).w(0x7).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
						} else {
							if (c.g8(g_flags + flag::TALKED_TO_WIRT)) {
								c.callFar(19, 0x76DF, Args().w(dlg::INN_KEEPER_DRINKS).w(0x11).w(0x11).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
							} else {
								c.callFar(19, 0x76DF, Args().w(dlg::INN_KEEPER_DRINKS).w(0x11).w(0x10).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
							}
						}
					} else {
						if (c.g8(g_flags + flag::TALKED_TO_WIRT)) {
							c.callFar(19, 0x76DF, Args().w(dlg::INN_KEEPER_DRINKS).w(0x11).w(0x11).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
						} else {
							c.callFar(19, 0x76DF, Args().w(dlg::INN_KEEPER_DRINKS).w(0x11).w(0x10).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
						}
					}
				}
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::WALK:
		switch (act) {
		case 0x12: // Ausgang
			c.s8(g_leaveRoom, 1);
			c.s8(g_room, room::R23_GROCERY_STREET);
			c.s8(g_flags + flag::AT_GUILD_MEETING_ROOM25B, 0);
			break;
		default:
			defaultResponse(c);
		}
		break;
	default:
		defaultResponse(c);
	}
}

// procedure Room25cAction   (9:28D6), derived by tools/derive_room.py
void Room25cAction(Ctx &c) {
	constexpr int SEG = 9;
	auto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x281F, l); };
	uint16_t verb = c.g16(g_verb), act = c.g16(g_action);
	switch (verb) {
	case verb::EXAMINE:
		switch (act) {
		case 0x13: // Gast
			if (c.g8(g_flags + flag::QUALBERT_MET_OFFER_DECLINED)) {
				say({0x27DE, 0x27FA}); // "Qualbert ist noch immer da."
			} else {
				say({0x2820, 0x2853}); // "Ein einsamer Gast - wohl einer von denen, die sich"
			}
			break;
		case 0x14: // Wirt
			say({0x2884}); // "Das scheint der Wirt dieses Gasthauses zu sein."
			break;
		case 0x15: // Drakken / Frau
			say({0x28B4}); // "Eine Frau weiblichen Geschlechts."
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::TALK_TO:
		switch (act) {
		case 0x13: // Gast
			if (c.g8(g_flags + flag::PACKAGE_DELIVERED_TO_BROTHERS)) {
				if (c.g8(g_flags + flag::QUALBERT_PAID_DELIVERY_REWARD)) {
					if (c.g8(g_flags + flag::BROTHERS_HIRED_HERO_VS_QUALBERT)) {
						if (c.g8(g_flags + flag::CREAM_PIE_1_CARRIED)) {
							c.callFar(19, 0x76DF, Args().w(dlg::QUALBERT_PIE).w(0x11).w(0x9).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
						} else {
							if (c.g8(g_flags + flag::CREAM_PIE_2_CARRIED)) {
								c.callFar(19, 0x76DF, Args().w(dlg::QUALBERT_PIE).w(0x11).w(0x9).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
							} else {
								if (c.g8(g_flags + flag::QUALBERT_UNUSED_84)) {
									c.callFar(19, 0x76DF, Args().w(dlg::QUALBERT_PACKAGE_OFFER).w(0x11).w(0x13).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
								} else {
									c.callFar(19, 0x76DF, Args().w(dlg::QUALBERT_PACKAGE_OFFER).w(0x11).w(0x13).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
								}
							}
						}
					} else {
						c.callFar(19, 0x76DF, Args().w(dlg::QUALBERT_PACKAGE_OFFER).w(0x11).w(0x13).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
					}
				} else {
					c.callFar(19, 0x76DF, Args().w(dlg::QUALBERT_PAYMENT).w(0x11).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
				}
			} else {
				if (c.g8(g_flags + flag::BROTHERS_HIRED_HERO_VS_QUALBERT)) {
					if (c.g8(g_flags + flag::QUALBERT_PAID_DELIVERY_REWARD)) {
						if (c.g8(g_flags + flag::CREAM_PIE_1_CARRIED)) {
							c.callFar(19, 0x76DF, Args().w(dlg::QUALBERT_PIE).w(0x11).w(0x9).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
						} else {
							if (c.g8(g_flags + flag::CREAM_PIE_2_CARRIED)) {
								c.callFar(19, 0x76DF, Args().w(dlg::QUALBERT_PIE).w(0x11).w(0x9).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
							} else {
								if (c.g8(g_flags + flag::QUALBERT_UNUSED_84)) {
									if (c.g8(g_flags + flag::GOT_PACKAGE_FROM_QUALBERT)) {
										c.callFar(19, 0x76DF, Args().w(dlg::QUALBERT_PACKAGE_OFFER).w(0x11).w(0x13).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
									} else {
										if (c.g8(g_flags + flag::QUALBERT_MET_OFFER_DECLINED)) {
											c.callFar(19, 0x76DF, Args().w(dlg::QUALBERT_PACKAGE_OFFER).w(0x11).w(0x12).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
										} else {
											c.callFar(19, 0x76DF, Args().w(dlg::QUALBERT_PACKAGE_OFFER).w(0x11).w(0x11).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
										}
									}
								} else {
									if (c.g8(g_flags + flag::GOT_PACKAGE_FROM_QUALBERT)) {
										c.callFar(19, 0x76DF, Args().w(dlg::QUALBERT_PACKAGE_OFFER).w(0x11).w(0x13).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
									} else {
										if (c.g8(g_flags + flag::QUALBERT_MET_OFFER_DECLINED)) {
											c.callFar(19, 0x76DF, Args().w(dlg::QUALBERT_PACKAGE_OFFER).w(0x11).w(0x12).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
										} else {
											c.callFar(19, 0x76DF, Args().w(dlg::QUALBERT_PACKAGE_OFFER).w(0x11).w(0x11).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
										}
									}
								}
							}
						}
					} else {
						if (c.g8(g_flags + flag::QUALBERT_UNUSED_84)) {
							if (c.g8(g_flags + flag::CREAM_PIE_1_CARRIED)) {
								c.callFar(19, 0x76DF, Args().w(dlg::QUALBERT_PIE).w(0x11).w(0xA).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
							} else {
								if (c.g8(g_flags + flag::CREAM_PIE_2_CARRIED)) {
									c.callFar(19, 0x76DF, Args().w(dlg::QUALBERT_PIE).w(0x11).w(0xA).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
								} else {
									if (c.g8(g_flags + flag::GOT_PACKAGE_FROM_QUALBERT)) {
										c.callFar(19, 0x76DF, Args().w(dlg::QUALBERT_PACKAGE_OFFER).w(0x11).w(0x13).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
									} else {
										if (c.g8(g_flags + flag::QUALBERT_MET_OFFER_DECLINED)) {
											c.callFar(19, 0x76DF, Args().w(dlg::QUALBERT_PACKAGE_OFFER).w(0x11).w(0x12).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
										} else {
											c.callFar(19, 0x76DF, Args().w(dlg::QUALBERT_PACKAGE_OFFER).w(0x11).w(0x11).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
										}
									}
								}
							}
						} else {
							if (c.g8(g_flags + flag::GOT_PACKAGE_FROM_QUALBERT)) {
								c.callFar(19, 0x76DF, Args().w(dlg::QUALBERT_PACKAGE_OFFER).w(0x11).w(0x13).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
							} else {
								if (c.g8(g_flags + flag::QUALBERT_MET_OFFER_DECLINED)) {
									c.callFar(19, 0x76DF, Args().w(dlg::QUALBERT_PACKAGE_OFFER).w(0x11).w(0x12).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
								} else {
									c.callFar(19, 0x76DF, Args().w(dlg::QUALBERT_PACKAGE_OFFER).w(0x11).w(0x11).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
								}
							}
						}
					}
				} else {
					if (c.g8(g_flags + flag::GOT_PACKAGE_FROM_QUALBERT)) {
						c.callFar(19, 0x76DF, Args().w(dlg::QUALBERT_PACKAGE_OFFER).w(0x11).w(0x13).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
					} else {
						if (c.g8(g_flags + flag::QUALBERT_MET_OFFER_DECLINED)) {
							c.callFar(19, 0x76DF, Args().w(dlg::QUALBERT_PACKAGE_OFFER).w(0x11).w(0x12).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
						} else {
							c.callFar(19, 0x76DF, Args().w(dlg::QUALBERT_PACKAGE_OFFER).w(0x11).w(0x11).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
						}
					}
				}
			}
			break;
		case 0x14: // Wirt
			if (c.g8(g_flags + flag::WIRT_BOUGHT_BEER_RECIPE)) {
				c.callFar(19, 0x76DF, Args().w(dlg::INN_KEEPER_BEER_RECIPE).w(0x11).w(0x9).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
			} else {
				if (c.g8(g_flags + flag::WIRT_RECIPE_PRICE_DECLINED)) {
					if (c.g8(g_flags + flag::HAS_BEER_CAN)) {
						c.callFar(19, 0x76DF, Args().w(dlg::INN_KEEPER_BEER_RECIPE).w(0x11).w(0x8).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
					} else {
						if (c.g8(g_flags + flag::WIRT_WANTS_BEER_RECIPE)) {
							if (c.g8(g_flags + flag::TALKED_TO_WIRT)) {
								c.callFar(19, 0x76DF, Args().w(dlg::INN_KEEPER_DRINKS).w(0x11).w(0x11).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
							} else {
								c.callFar(19, 0x76DF, Args().w(dlg::INN_KEEPER_DRINKS).w(0x11).w(0x10).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
							}
						} else {
							if (c.g8(g_flags + flag::TALKED_TO_WIRT)) {
								c.callFar(19, 0x76DF, Args().w(dlg::INN_KEEPER_DRINKS).w(0x11).w(0x11).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
							} else {
								c.callFar(19, 0x76DF, Args().w(dlg::INN_KEEPER_DRINKS).w(0x11).w(0x10).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
							}
						}
					}
				} else {
					if (c.g8(g_flags + flag::WIRT_WANTS_BEER_RECIPE)) {
						if (c.g8(g_flags + flag::HAS_BEER_CAN)) {
							c.callFar(19, 0x76DF, Args().w(dlg::INN_KEEPER_BEER_RECIPE).w(0x11).w(0x7).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
						} else {
							if (c.g8(g_flags + flag::TALKED_TO_WIRT)) {
								c.callFar(19, 0x76DF, Args().w(dlg::INN_KEEPER_DRINKS).w(0x11).w(0x11).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
							} else {
								c.callFar(19, 0x76DF, Args().w(dlg::INN_KEEPER_DRINKS).w(0x11).w(0x10).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
							}
						}
					} else {
						if (c.g8(g_flags + flag::TALKED_TO_WIRT)) {
							c.callFar(19, 0x76DF, Args().w(dlg::INN_KEEPER_DRINKS).w(0x11).w(0x11).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
						} else {
							c.callFar(19, 0x76DF, Args().w(dlg::INN_KEEPER_DRINKS).w(0x11).w(0x10).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
						}
					}
				}
			}
			break;
		case 0x15: // Drakken / Frau
			c.callFar(19, 0x76DF, Args().w(dlg::INN_WOMAN).w(0x3).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::WALK:
		switch (act) {
		case 0x12: // Ausgang
			c.s8(g_leaveRoom, 1);
			c.s8(g_room, room::R23_GROCERY_STREET);
			if (c.g8(g_flags + flag::LECTURE_PENDING)) {
				c.s8(g_flags + flag::LECTURE_STARTS_NEXT_INN_VISIT, 1);
				c.s8(g_flags + flag::LECTURE_PENDING, 0);
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	default:
		defaultResponse(c);
	}
}

// procedure Room28aAction   (1:301F), derived by tools/derive_room.py
void Room28aAction(Ctx &c) {
	constexpr int SEG = 1;
	auto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x2EB8, l); };
	uint16_t verb = c.g16(g_verb), act = c.g16(g_action);
	switch (verb) {
	case verb::EXAMINE:
		switch (act) {
		case 0x12: // Ausgang
			say({0x2F00, 0x2F26}); // "Freier, höhlenweltlerischer Luftraum."
			break;
		case 0x13: // Höhle
			say({0x2F4A, 0x2F6F}); // "Hätte gar nicht gedacht, daß es hier"
			break;
		case 0x19: // Flocken
			if (c.g8(g_flags + flag::KNOWS_ABOUT_DRAGONFIRE)) {
				say({0x2FA2, 0x2FC4}); // "Das muß dieses Drachenfeuer sein,"
			} else {
				say({0x2FF1, 0x300A}); // "Hm... was mag das sein ?"
			}
			break;
		case 0x1A: // Golanuss / Golanuß / Golaanuss
			say({0x2F89}); // "Eine matschige Golanuss."
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::TALK_TO:
		switch (act) {
		case 0x14: // Flugdrache / Kreatur / Susi
			c.callFar(19, 0x76DF, Args().w(dlg::SUSI_FEEDING).w(0x2).w(0x0).w(0x1).w(0x0).w(0x0).w(0x0)); // StartDialog
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::WALK:
		switch (act) {
		case 0x12: // Ausgang
			c.callFar(22, 0x0003, Args().w(0x55).w(0x92).w(0x429).w(0xD1E9).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
			c.s8(g_leaveRoom, 1);
			c.s8(g_room, room::R27_CAVE_BUSH);
			break;
		}
		break;
	case verb::onItem(verb::USE_WITH):
		switch (act) {
		case 0x8B1: // Handschuh + Flocken
			if (c.g8(g_flags + flag::KNOWS_ABOUT_DRAGONFIRE)) {
				if (c.g8(g_flags + flag::ROOM28_FLAKES_USED_COUNT) < 2) {
					if (c.g8(g_flags + flag::ROOM28_THROWN_NUT_LYING)) {
						c.callFar(22, 0x0003, Args().w(0xE1).w(0xB0).w(0x560).w(0x4A02).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x19).w(0x0).w(0x1)); // SeqSetup1
						c.s8(g_flags + flag::ROOM28_FLAKES_USED_COUNT, (uint8_t)(c.g8(g_flags + flag::ROOM28_FLAKES_USED_COUNT) + 1));
						say({0x2E66, 0x2E8D}); // "Wer hätte gedacht, daß mir dieser olle"
					} else {
						c.callFar(22, 0x0003, Args().w(0xE1).w(0xB0).w(0x55F).w(0xB846).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x19).w(0x0).w(0x1)); // SeqSetup1
						c.s8(g_flags + flag::ROOM28_FLAKES_USED_COUNT, (uint8_t)(c.g8(g_flags + flag::ROOM28_FLAKES_USED_COUNT) + 1));
						say({0x2E66, 0x2E8D}); // "Wer hätte gedacht, daß mir dieser olle"
					}
				} else {
					say({0x2EB9}); // "Ich glaube, jetzt habe ich genug davon."
				}
			} else {
				say({0x2EE1}); // "Was soll ich mit den Flocken ?"
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	default:
		defaultResponse(c);
	}
}

// procedure Room3CaAction   (1:1BA1), derived by tools/derive_room.py
void Room3CaAction(Ctx &c) {
	constexpr int SEG = 1;
	auto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x15CA, l); };
	uint16_t verb = c.g16(g_verb), act = c.g16(g_action);
	switch (verb) {
	case verb::EXAMINE:
		switch (act) {
		case 0x12: // Anschlagebrett
			say({0x15CB, 0x15F6, 0x1634, 0x165D}); // "Da sind alle möglichen Papiere ausgehängt:"
			break;
		case 0x13: // Dienstplan
			say({0x167B, 0x16AC}); // "Da steht, daß heute der Drakkenoffizier Kimbhuur"
			break;
		case 0x14: // Urlaubsplan
			say({0x16DE, 0x170B}); // "Der Urlaub ist derzeit für alle gestrichen !"
			break;
		case 0x15: // Zellenbelegungsplan
			say({0x1726, 0x1750, 0x1776, 0x179E, 0x17C7}); // "Da ist nur ein einziger Mann eingesperrt,"
			break;
		case 0x16: // Schlüsselkasten
			say({0x17EE, 0x1821}); // "Ein Schlüsselkasten. Mit vielen bunten Schlüsseln."
			break;
		case 0x17: // Frachtpläne
			say({0x184B, 0x1873, 0x189B, 0x18BF}); // "Da steht, daß heute ein Posten Werkzeug"
			break;
		case 0x18: // weißer Schlüssel
			say({0x18D4}); // "Ein Schlüssel mit weißem Anhänger."
			break;
		case 0x19: // grüner Schlüssel
			say({0x18F7}); // "Ein Schlüssel mit grünem Anhänger."
			break;
		case 0x1A: // roter Schlüssel
			say({0x191A}); // "Ein Schlüssel mit einem roten Anhänger."
			break;
		case 0x1B: // gelber Schlüssel
			say({0x1942}); // "Ein Schlüssel mit einem gelben Anhänger."
			break;
		case 0x1C: // schwarzer Schlüssel
			say({0x196B}); // "Ein Schlüssel mit schwarzem Anhänger."
			break;
		case 0x1D: // oranger Schlüssel
			say({0x1991}); // "Ein Schlüssel mit orangem Anhänger."
			break;
		case 0x1E: // brauner Schlüssel
			say({0x19B5}); // "Ein Schlüssel mit einem braunen Anhänger."
			break;
		case 0x1F: // blauer Schlüssel
			say({0x19DF}); // "Ein Schlüssel mit blauem Anhänger."
			break;
		case 0x20: // grauer Schlüssel
			say({0x1A02}); // "Ein Schlüssel mit einem grauen Anhänger."
			break;
		case 0x21: // Schublade
			if (c.g8(g_flags + flag::ROOM3C_DRAWER1_OPEN)) {
				say({0x1A2B}); // "Schade. Die ist leer."
			} else {
				say({0x1A41, 0x1A69}); // "Eine Schublade. Wahrscheinlich sind nur"
			}
			break;
		case 0x22: // Schublade
			if (c.g8(g_flags + flag::ROOM3C_DRAWER2_OPEN)) {
				say({0x1A84}); // "Tja. Das war wohl nichts."
			} else {
				say({0x1A41, 0x1A69}); // "Eine Schublade. Wahrscheinlich sind nur"
			}
			break;
		case 0x23: // Schublade
			if (c.g8(g_flags + flag::ROOM3C_DRAWER3_OPEN)) {
				if (c.g8(g_flags + flag::ROOM3C_LEAVE_PASS_IN_DRAWER)) {
					say({0x1A9E}); // "Da liegen einige Formulare in der Schublade."
				} else {
					say({0x1ACB, 0x1AF2}); // "Ich kann nichts Nützliches mehr in der"
				}
			} else {
				say({0x1A41, 0x1A69}); // "Eine Schublade. Wahrscheinlich sind nur"
			}
			break;
		case 0x24: // Urlaubsschein
			say({0x1B04, 0x1B28}); // "Oh. Das sind ja... Urlaubsscheine !"
			break;
		case 0x25: // Drakkenoffzier / Drakkenoffizier
			say({0x1B5A}); // "Der Bursche sieht nicht ganz so finster aus."
			break;
		case 0x26: // Soldat
			say({0x1B87}); // "Ein Höhlenweltler-Soldat."
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::TALK_TO:
		switch (act) {
		case 0x25: // Drakkenoffzier / Drakkenoffizier
			if (c.g8(g_flags + flag::RETURNED_KEY_TO_OFFICER)) {
				c.callFar(19, 0x76DF, Args().w(dlg::KEY_BOX_OFFICER).w(0xB).w(0x2).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
			} else {
				if (c.g8(g_flags + flag::HAS_KEY_WHITE)) {
					c.callFar(19, 0x76DF, Args().w(dlg::KEY_BOX_OFFICER).w(0xB).w(0x3).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
				} else {
					if (c.g8(g_flags + flag::MET_DRAKKEN_OFFICER)) {
						c.callFar(19, 0x76DF, Args().w(dlg::KEY_BOX_OFFICER).w(0xB).w(0x2).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
					} else {
						c.callFar(19, 0x76DF, Args().w(dlg::KEY_BOX_OFFICER).w(0xB).w(0x1).w(0x0).w(0x0).w(0x0).w(0x0)); // StartDialog
					}
				}
			}
			break;
		}
		break;
	case verb::TAKE:
		switch (act) {
		case 0x18: // weißer Schlüssel
		case 0x19: // grüner Schlüssel
		case 0x1A: // roter Schlüssel
		case 0x1B: // gelber Schlüssel
		case 0x1C: // schwarzer Schlüssel
		case 0x1D: // oranger Schlüssel
		case 0x1E: // brauner Schlüssel
		case 0x1F: // blauer Schlüssel
		case 0x20: // grauer Schlüssel
			say({0x158A, 0x15B1}); // "Das sollte ich lieber nicht versuchen,"
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::OPEN:
		switch (act) {
		case 0x21: // Schublade
		case 0x22: // Schublade
		case 0x23: // Schublade
			say({0x158A, 0x15B1}); // "Das sollte ich lieber nicht versuchen,"
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::WALK:
		switch (act) {
		case 0x27: // Ausgang
			c.s8(g_leaveRoom, 1);
			c.s8(g_room, room::R16_BARRACKS_YARD);
			break;
		case 0x28: // Keller
			say({0x158A, 0x15B1}); // "Das sollte ich lieber nicht versuchen,"
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::onItem(verb::USE_WITH):
		switch (act) {
		case 0x127D: // weißer Schlüssel + Schublade
		case 0x127E: // weißer Schlüssel + Schublade
		case 0x127F: // weißer Schlüssel + Schublade
		case 0x12E1: // grüner Schlüssel + Schublade
		case 0x12E2: // grüner Schlüssel + Schublade
		case 0x12E3: // grüner Schlüssel + Schublade
		case 0x1345: // roter Schlüssel + Schublade
		case 0x1346: // roter Schlüssel + Schublade
		case 0x1347: // roter Schlüssel + Schublade
		case 0x13A9: // gelber Schlüssel + Schublade
		case 0x13AA: // gelber Schlüssel + Schublade
		case 0x13AB: // gelber Schlüssel + Schublade
		case 0x140D: // schwarzer Schlüssel + Schublade
		case 0x140E: // schwarzer Schlüssel + Schublade
		case 0x140F: // schwarzer Schlüssel + Schublade
		case 0x1471: // oranger Schlüssel + Schublade
		case 0x1472: // oranger Schlüssel + Schublade
		case 0x1473: // oranger Schlüssel + Schublade
		case 0x14D5: // brauner Schlüssel + Schublade
		case 0x14D6: // brauner Schlüssel + Schublade
		case 0x14D7: // brauner Schlüssel + Schublade
		case 0x1539: // blauer Schlüssel + Schublade
		case 0x153A: // blauer Schlüssel + Schublade
		case 0x153B: // blauer Schlüssel + Schublade
		case 0x159D: // grauer Schlüssel + Schublade
		case 0x159E: // grauer Schlüssel + Schublade
		case 0x159F: // grauer Schlüssel + Schublade
			say({0x158A, 0x15B1}); // "Das sollte ich lieber nicht versuchen,"
			break;
		default:
			defaultResponse(c);
		}
		break;
	default:
		defaultResponse(c);
	}
}

// procedure Room3CbAction   (8:072C), derived by tools/derive_room.py
void Room3CbAction(Ctx &c) {
	constexpr int SEG = 8;
	auto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x00B2, l); };
	uint16_t verb = c.g16(g_verb), act = c.g16(g_action);
	switch (verb) {
	case verb::EXAMINE:
		switch (act) {
		case 0x12: // Anschlagebrett
			say({0x0002, 0x002D, 0x006B, 0x0094}); // 
			break;
		case 0x13: // Dienstplan
			say({0x00B3, 0x00E4}); // "Da steht, daß heute der Drakkenoffizier Kimbhuur"
			break;
		case 0x14: // Urlaubsplan
			say({0x0116, 0x0143}); // "Der Urlaub ist derzeit für alle gestrichen !"
			break;
		case 0x15: // Zellenbelegungsplan
			say({0x015E, 0x0188, 0x01AE, 0x01D6, 0x01FF}); // "Da ist nur ein einziger Mann eingesperrt,"
			break;
		case 0x16: // Schlüsselkasten
			say({0x0226, 0x0259}); // "Ein Schlüsselkasten. Mit vielen bunten Schlüsseln."
			break;
		case 0x17: // Frachtpläne
			say({0x0283, 0x02AB, 0x02D3, 0x02F7}); // "Da steht, daß heute ein Posten Werkzeug"
			break;
		case 0x18: // weißer Schlüssel
			say({0x030C}); // "Ein Schlüssel mit weißem Anhänger."
			break;
		case 0x19: // grüner Schlüssel
			say({0x032F}); // "Ein Schlüssel mit grünem Anhänger."
			break;
		case 0x1A: // roter Schlüssel
			say({0x0352}); // "Ein Schlüssel mit einem roten Anhänger."
			break;
		case 0x1B: // gelber Schlüssel
			say({0x037A}); // "Ein Schlüssel mit einem gelben Anhänger."
			break;
		case 0x1C: // schwarzer Schlüssel
			say({0x03A3}); // "Ein Schlüssel mit schwarzem Anhänger."
			break;
		case 0x1D: // oranger Schlüssel
			say({0x03C9}); // "Ein Schlüssel mit orangem Anhänger."
			break;
		case 0x1E: // brauner Schlüssel
			say({0x03ED}); // "Ein Schlüssel mit einem braunen Anhänger."
			break;
		case 0x1F: // blauer Schlüssel
			say({0x0417}); // "Ein Schlüssel mit blauem Anhänger."
			break;
		case 0x20: // grauer Schlüssel
			say({0x043A}); // "Ein Schlüssel mit einem grauen Anhänger."
			break;
		case 0x21: // Schublade
			if (c.g8(g_flags + flag::ROOM3C_DRAWER1_OPEN)) {
				say({0x0463}); // "Schade. Die ist leer."
			} else {
				say({0x0479, 0x04A1}); // "Eine Schublade. Wahrscheinlich sind nur"
			}
			break;
		case 0x22: // Schublade
			if (c.g8(g_flags + flag::ROOM3C_DRAWER2_OPEN)) {
				say({0x04BC}); // "Tja. Das war wohl nichts."
			} else {
				say({0x0479, 0x04A1}); // "Eine Schublade. Wahrscheinlich sind nur"
			}
			break;
		case 0x23: // Schublade
			if (c.g8(g_flags + flag::ROOM3C_DRAWER3_OPEN)) {
				if (c.g8(g_flags + flag::ROOM3C_LEAVE_PASS_IN_DRAWER)) {
					say({0x04D6}); // "Da liegen einige Formulare in der Schublade."
				} else {
					say({0x0503, 0x052A}); // "Ich kann nichts Nützliches mehr in der"
				}
			} else {
				say({0x0479, 0x04A1}); // "Eine Schublade. Wahrscheinlich sind nur"
			}
			break;
		case 0x24: // Urlaubsschein
			say({0x053C, 0x0560}); // "Oh. Das sind ja... Urlaubsscheine !"
			break;
		case 0x25: // Drakkenoffzier / Drakkenoffizier
			say({0x0592}); // "Der Bursche sieht nicht ganz so finster aus."
			break;
		case 0x26: // Soldat
			say({0x05BF}); // "Ein Höhlenweltler-Soldat."
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::TAKE:
		switch (act) {
		case 0x18: // weißer Schlüssel
			if (c.g8(g_flags + flag::ROOM3C_KEYS_CARRIED_COUNT) < 2) {
				c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x00B2)).w(0x5).w(0xBB).w(0x3471).w(0x1B5).w(0xCE).w(0x9).w(0x1).w(item::WHITE_KEY).w(0x0)); // HeroUseAnim
				c.s8(g_flags + flag::HAS_KEY_WHITE, 1);
				c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x6).w(0x0).w(0x0)); // SetHotspotState
				c.s8(g_flags + flag::ROOM3C_KEYS_CARRIED_COUNT, (uint8_t)(c.g8(g_flags + flag::ROOM3C_KEYS_CARRIED_COUNT) + 1));
			} else {
				c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x00B2)).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
				say({0x05E7, 0x060A}); // "Lieber nicht. Ich hab` schon zwei."
			}
			break;
		case 0x19: // grüner Schlüssel
			if (c.g8(g_flags + flag::ROOM3C_KEYS_CARRIED_COUNT) < 2) {
				c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x00B2)).w(0x5).w(0xBB).w(0x35BF).w(0x1C0).w(0xCD).w(0x9).w(0x1).w(item::GREEN_KEY).w(0x0)); // HeroUseAnim
				c.s8(g_flags + flag::HAS_KEY_GREEN, 1);
				c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x6).w(0x0).w(0x0)); // SetHotspotState
				c.s8(g_flags + flag::ROOM3C_KEYS_CARRIED_COUNT, (uint8_t)(c.g8(g_flags + flag::ROOM3C_KEYS_CARRIED_COUNT) + 1));
			} else {
				c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x00B2)).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
				say({0x05E7, 0x060A}); // "Lieber nicht. Ich hab` schon zwei."
			}
			break;
		case 0x1A: // roter Schlüssel
			if (c.g8(g_flags + flag::ROOM3C_KEYS_CARRIED_COUNT) < 2) {
				c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x00B2)).w(0x5).w(0xBB).w(0x370D).w(0x1CA).w(0xCD).w(0x9).w(0x1).w(item::RED_KEY).w(0x0)); // HeroUseAnim
				c.s8(g_flags + flag::HAS_KEY_RED, 1);
				c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x6).w(0x0).w(0x0)); // SetHotspotState
				c.s8(g_flags + flag::ROOM3C_KEYS_CARRIED_COUNT, (uint8_t)(c.g8(g_flags + flag::ROOM3C_KEYS_CARRIED_COUNT) + 1));
			} else {
				c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x00B2)).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
				say({0x05E7, 0x060A}); // "Lieber nicht. Ich hab` schon zwei."
			}
			break;
		case 0x1B: // gelber Schlüssel
			if (c.g8(g_flags + flag::ROOM3C_KEYS_CARRIED_COUNT) < 2) {
				c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x00B2)).w(0x5).w(0xBB).w(0x385B).w(0x1B4).w(0xDD).w(0x9).w(0x1).w(item::YELLOW_KEY).w(0x0)); // HeroUseAnim
				c.s8(g_flags + flag::HAS_KEY_YELLOW, 1);
				c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x6).w(0x0).w(0x0)); // SetHotspotState
				c.s8(g_flags + flag::ROOM3C_KEYS_CARRIED_COUNT, (uint8_t)(c.g8(g_flags + flag::ROOM3C_KEYS_CARRIED_COUNT) + 1));
			} else {
				c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x00B2)).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
				say({0x05E7, 0x060A}); // "Lieber nicht. Ich hab` schon zwei."
			}
			break;
		case 0x1C: // schwarzer Schlüssel
			if (c.g8(g_flags + flag::ROOM3C_KEYS_CARRIED_COUNT) < 2) {
				c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x00B2)).w(0x5).w(0xBB).w(0x39A9).w(0x1BF).w(0xDD).w(0x9).w(0x1).w(item::BLACK_KEY).w(0x0)); // HeroUseAnim
				c.s8(g_flags + flag::HAS_KEY_BLACK, 1);
				c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x6).w(0x0).w(0x0)); // SetHotspotState
				c.s8(g_flags + flag::ROOM3C_KEYS_CARRIED_COUNT, (uint8_t)(c.g8(g_flags + flag::ROOM3C_KEYS_CARRIED_COUNT) + 1));
			} else {
				c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x00B2)).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
				say({0x05E7, 0x060A}); // "Lieber nicht. Ich hab` schon zwei."
			}
			break;
		case 0x1D: // oranger Schlüssel
			if (c.g8(g_flags + flag::ROOM3C_KEYS_CARRIED_COUNT) < 2) {
				c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x00B2)).w(0x5).w(0xBB).w(0x3AF7).w(0x1CB).w(0xDD).w(0x9).w(0x1).w(item::ORANGE_KEY).w(0x0)); // HeroUseAnim
				c.s8(g_flags + flag::HAS_KEY_ORANGE, 1);
				c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x6).w(0x0).w(0x0)); // SetHotspotState
				c.s8(g_flags + flag::ROOM3C_KEYS_CARRIED_COUNT, (uint8_t)(c.g8(g_flags + flag::ROOM3C_KEYS_CARRIED_COUNT) + 1));
			} else {
				c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x00B2)).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
				say({0x05E7, 0x060A}); // "Lieber nicht. Ich hab` schon zwei."
			}
			break;
		case 0x1E: // brauner Schlüssel
			if (c.g8(g_flags + flag::ROOM3C_KEYS_CARRIED_COUNT) < 2) {
				c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x00B2)).w(0x5).w(0xBB).w(0x3C45).w(0x1B4).w(0xEC).w(0x9).w(0x1).w(item::BROWN_KEY).w(0x0)); // HeroUseAnim
				c.s8(g_flags + flag::HAS_KEY_BROWN, 1);
				c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x6).w(0x0).w(0x0)); // SetHotspotState
				c.s8(g_flags + flag::ROOM3C_KEYS_CARRIED_COUNT, (uint8_t)(c.g8(g_flags + flag::ROOM3C_KEYS_CARRIED_COUNT) + 1));
			} else {
				c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x00B2)).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
				say({0x05E7, 0x060A}); // "Lieber nicht. Ich hab` schon zwei."
			}
			break;
		case 0x1F: // blauer Schlüssel
			if (c.g8(g_flags + flag::ROOM3C_KEYS_CARRIED_COUNT) < 2) {
				c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x00B2)).w(0x5).w(0xBB).w(0x3D93).w(0x1C0).w(0xEC).w(0x9).w(0x1).w(item::BLUE_KEY).w(0x0)); // HeroUseAnim
				c.s8(g_flags + flag::HAS_KEY_BLUE, 1);
				c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x6).w(0x0).w(0x0)); // SetHotspotState
				c.s8(g_flags + flag::ROOM3C_KEYS_CARRIED_COUNT, (uint8_t)(c.g8(g_flags + flag::ROOM3C_KEYS_CARRIED_COUNT) + 1));
			} else {
				c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x00B2)).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
				say({0x05E7, 0x060A}); // "Lieber nicht. Ich hab` schon zwei."
			}
			break;
		case 0x20: // grauer Schlüssel
			if (c.g8(g_flags + flag::ROOM3C_KEYS_CARRIED_COUNT) < 2) {
				c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x00B2)).w(0x5).w(0xBB).w(0x3EE1).w(0x1CB).w(0xEC).w(0x9).w(0x1).w(item::GREY_KEY).w(0x0)); // HeroUseAnim
				c.s8(g_flags + flag::HAS_KEY_GREY, 1);
				c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x6).w(0x0).w(0x0)); // SetHotspotState
				c.s8(g_flags + flag::ROOM3C_KEYS_CARRIED_COUNT, (uint8_t)(c.g8(g_flags + flag::ROOM3C_KEYS_CARRIED_COUNT) + 1));
			} else {
				c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x00B2)).w(0x5).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
				say({0x05E7, 0x060A}); // "Lieber nicht. Ich hab` schon zwei."
			}
			break;
		case 0x24: // Urlaubsschein
			c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x00B2)).w(0x4).w(0xBB).w(0x4B73).w(0x19C).w(0x126).w(0x9).w(0x1).w(item::LEAVE_PERMIT).w(0x0)); // HeroUseAnim
			c.s8(g_flags + flag::HAS_LEAVE_PASS, 1);
			c.s8(g_flags + flag::ROOM3C_LEAVE_PASS_IN_DRAWER, 0);
			c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x05D9)).w(0x24).w(0x1).w(0x1BE).w(0x12C).w(0x1CE).w(0x130).w(0x0).w(0x1BD).w(0x145).w(0x77)); // DefineHotspot "Urlaubsschein"
			c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x6).w(0x0).w(0x0)); // SetHotspotState
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::CLOSE:
		switch (act) {
		case 0x21: // Schublade
			c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x00B2)).w(0x4).w(0xBB).w(0x5B7D).w(0x19C).w(0xFC).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
			c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x12).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x061F)).w(0x21).w(0x1).w(0x1AB).w(0xFC).w(0x1CF).w(0x111).w(0x1).w(0x1BD).w(0x145).w(0x77)); // DefineHotspot "Schublade"
			c.s8(g_flags + flag::ROOM3C_DRAWER1_OPEN, 0);
			c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x6).w(0x0).w(0x0)); // SetHotspotState
			break;
		case 0x22: // Schublade
			c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x00B2)).w(0x4).w(0xBB).w(0x50FC).w(0x19C).w(0x10F).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
			c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x12).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x061F)).w(0x22).w(0x1).w(0x1AB).w(0x112).w(0x1CF).w(0x128).w(0x1).w(0x1BD).w(0x145).w(0x77)); // DefineHotspot "Schublade"
			c.s8(g_flags + flag::ROOM3C_DRAWER2_OPEN, 0);
			c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x6).w(0x0).w(0x0)); // SetHotspotState
			break;
		case 0x23: // Schublade
			c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x00B2)).w(0x4).w(0xBB).w(0x4061).w(0x19C).w(0x126).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
			c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x12).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x061F)).w(0x23).w(0x1).w(0x1AB).w(0x128).w(0x1CF).w(0x13E).w(0x1).w(0x1BD).w(0x145).w(0x77)); // DefineHotspot "Schublade"
			c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x05D9)).w(0x24).w(0x1).w(0x1BE).w(0x12C).w(0x1CE).w(0x130).w(0x0).w(0x1BD).w(0x145).w(0x77)); // DefineHotspot "Urlaubsschein"
			c.s8(g_flags + flag::ROOM3C_DRAWER3_OPEN, 0);
			c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x6).w(0x0).w(0x0)); // SetHotspotState
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::OPEN:
		switch (act) {
		case 0x21: // Schublade
			if (c.g8(g_flags + flag::ROOM3C_DRAWER1_OPEN)) {
				say({0x0646}); // "Wozu. Die Schublade ist doch schon offen."
			} else {
				c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x00B2)).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
				say({0x0629}); // "Pech. Die ist abgeschlossen."
			}
			break;
		case 0x22: // Schublade
			if (c.g8(g_flags + flag::ROOM3C_DRAWER2_OPEN)) {
				say({0x0646}); // "Wozu. Die Schublade ist doch schon offen."
			} else {
				c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x00B2)).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
				say({0x0629}); // "Pech. Die ist abgeschlossen."
			}
			break;
		case 0x23: // Schublade
			if (c.g8(g_flags + flag::ROOM3C_DRAWER3_OPEN)) {
				say({0x0646}); // "Wozu. Die Schublade ist doch schon offen."
			} else {
				c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x00B2)).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
				say({0x0629}); // "Pech. Die ist abgeschlossen."
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::WALK:
		switch (act) {
		case 0x27: // Ausgang
			c.s8(g_leaveRoom, 1);
			c.s8(g_room, room::R16_BARRACKS_YARD);
			break;
		case 0x28: // Keller
			c.callFar(22, 0x0003, Args().w(0x108).w(0x94).w(0x5AB).w(0x6FB7).w(0x6).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x1)); // SeqSetup1
			c.s8(g_leaveRoom, 1);
			c.s8(g_room, room::R0B_PRISON_CORRIDOR_FRONT);
			c.s8(g_flags + flag::FUEL_LEAK_ALARM_RAISED, 0);
			c.s8(g_flags + flag::ROOM3C_OFFICER_AT_DESK, 1);
			break;
		default:
			defaultResponse(c);
		}
		break;
	case verb::onItem(verb::USE_WITH):
		switch (act) {
		case 0x1272: // weißer Schlüssel + Schlüsselkasten
			c.s8(g_flags + flag::ROOM3C_KEYS_CARRIED_COUNT, (uint8_t)(c.g8(g_flags + flag::ROOM3C_KEYS_CARRIED_COUNT) - 1));
			c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x00B2)).w(0x5).w(0xBB).w(0x33CA).w(0x1B5).w(0xCE).w(0x9).w(0x0).w(0xFFFF).w(item::WHITE_KEY)); // HeroUseAnim
			c.s8(g_flags + flag::HAS_KEY_WHITE, 0);
			c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x068F)).w(0x18).w(0x1).w(0x1B6).w(0xD0).w(0x1BD).w(0xDC).w(0x1).w(0x1BD).w(0x145).w(0x77)); // DefineHotspot "weißer Schlüssel"
			c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x6).w(0x0).w(0x0)); // SetHotspotState
			break;
		case 0x127D: // weißer Schlüssel + Schublade
		case 0x12E1: // grüner Schlüssel + Schublade
		case 0x1345: // roter Schlüssel + Schublade
		case 0x13A9: // gelber Schlüssel + Schublade
		case 0x140D: // schwarzer Schlüssel + Schublade
		case 0x1471: // oranger Schlüssel + Schublade
		case 0x14D5: // brauner Schlüssel + Schublade
		case 0x1539: // blauer Schlüssel + Schublade
			if (c.g8(g_flags + flag::ROOM3C_DRAWER1_OPEN)) {
				say({0x0646}); // "Wozu. Die Schublade ist doch schon offen."
			} else {
				c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x00B2)).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
				say({0x0670}); // "Hm. Der Schlüssel passt nicht."
			}
			break;
		case 0x127E: // weißer Schlüssel + Schublade
		case 0x12E2: // grüner Schlüssel + Schublade
		case 0x1346: // roter Schlüssel + Schublade
		case 0x13AA: // gelber Schlüssel + Schublade
		case 0x140E: // schwarzer Schlüssel + Schublade
		case 0x1472: // oranger Schlüssel + Schublade
		case 0x14D6: // brauner Schlüssel + Schublade
		case 0x153A: // blauer Schlüssel + Schublade
			if (c.g8(g_flags + flag::ROOM3C_DRAWER2_OPEN)) {
				say({0x0646}); // "Wozu. Die Schublade ist doch schon offen."
			} else {
				c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x00B2)).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
				say({0x0670}); // "Hm. Der Schlüssel passt nicht."
			}
			break;
		case 0x127F: // weißer Schlüssel + Schublade
		case 0x12E3: // grüner Schlüssel + Schublade
		case 0x1347: // roter Schlüssel + Schublade
		case 0x13AB: // gelber Schlüssel + Schublade
		case 0x140F: // schwarzer Schlüssel + Schublade
		case 0x1473: // oranger Schlüssel + Schublade
		case 0x14D7: // brauner Schlüssel + Schublade
		case 0x153B: // blauer Schlüssel + Schublade
			if (c.g8(g_flags + flag::ROOM3C_DRAWER3_OPEN)) {
				say({0x0646}); // "Wozu. Die Schublade ist doch schon offen."
			} else {
				c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x00B2)).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
				say({0x0670}); // "Hm. Der Schlüssel passt nicht."
			}
			break;
		case 0x12D6: // grüner Schlüssel + Schlüsselkasten
			c.s8(g_flags + flag::ROOM3C_KEYS_CARRIED_COUNT, (uint8_t)(c.g8(g_flags + flag::ROOM3C_KEYS_CARRIED_COUNT) - 1));
			c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x00B2)).w(0x5).w(0xBB).w(0x3518).w(0x1C0).w(0xCD).w(0x9).w(0x0).w(0xFFFF).w(item::GREEN_KEY)); // HeroUseAnim
			c.s8(g_flags + flag::HAS_KEY_GREEN, 0);
			c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x06A0)).w(0x19).w(0x1).w(0x1C0).w(0xCE).w(0x1BD).w(0xDB).w(0x1).w(0x1BD).w(0x145).w(0x77)); // DefineHotspot "grüner Schlüssel"
			c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x6).w(0x0).w(0x0)); // SetHotspotState
			break;
		case 0x133A: // roter Schlüssel + Schlüsselkasten
			c.s8(g_flags + flag::ROOM3C_KEYS_CARRIED_COUNT, (uint8_t)(c.g8(g_flags + flag::ROOM3C_KEYS_CARRIED_COUNT) - 1));
			c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x00B2)).w(0x5).w(0xBB).w(0x3666).w(0x1CA).w(0xCD).w(0x9).w(0x0).w(0xFFFF).w(item::RED_KEY)); // HeroUseAnim
			c.s8(g_flags + flag::HAS_KEY_RED, 0);
			c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x06B1)).w(0x1A).w(0x1).w(0x1CB).w(0xCD).w(0x1D2).w(0xDA).w(0x1).w(0x1BD).w(0x145).w(0x77)); // DefineHotspot "roter Schlüssel"
			c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x6).w(0x0).w(0x0)); // SetHotspotState
			break;
		case 0x139E: // gelber Schlüssel + Schlüsselkasten
			c.s8(g_flags + flag::ROOM3C_KEYS_CARRIED_COUNT, (uint8_t)(c.g8(g_flags + flag::ROOM3C_KEYS_CARRIED_COUNT) - 1));
			c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x00B2)).w(0x5).w(0xBB).w(0x37B4).w(0x1B4).w(0xDD).w(0x9).w(0x0).w(0xFFFF).w(item::YELLOW_KEY)); // HeroUseAnim
			c.s8(g_flags + flag::HAS_KEY_YELLOW, 0);
			c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x06C1)).w(0x1B).w(0x1).w(0x1B5).w(0xDF).w(0x1BC).w(0xEB).w(0x1).w(0x1BD).w(0x145).w(0x77)); // DefineHotspot "gelber Schlüssel"
			c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x6).w(0x0).w(0x0)); // SetHotspotState
			break;
		case 0x1402: // schwarzer Schlüssel + Schlüsselkasten
			c.s8(g_flags + flag::ROOM3C_KEYS_CARRIED_COUNT, (uint8_t)(c.g8(g_flags + flag::ROOM3C_KEYS_CARRIED_COUNT) - 1));
			c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x00B2)).w(0x5).w(0xBB).w(0x3902).w(0x1BF).w(0xDD).w(0x9).w(0x0).w(0xFFFF).w(item::BLACK_KEY)); // HeroUseAnim
			c.s8(g_flags + flag::HAS_KEY_BLACK, 0);
			c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x06D2)).w(0x1C).w(0x1).w(0x1C0).w(0xDE).w(0x1C7).w(0xEB).w(0x1).w(0x1BD).w(0x145).w(0x77)); // DefineHotspot "schwarzer Schlüssel"
			c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x6).w(0x0).w(0x0)); // SetHotspotState
			break;
		case 0x1466: // oranger Schlüssel + Schlüsselkasten
			c.s8(g_flags + flag::ROOM3C_KEYS_CARRIED_COUNT, (uint8_t)(c.g8(g_flags + flag::ROOM3C_KEYS_CARRIED_COUNT) - 1));
			c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x00B2)).w(0x5).w(0xBB).w(0x3A50).w(0x1CB).w(0xDD).w(0x9).w(0x0).w(0xFFFF).w(item::ORANGE_KEY)); // HeroUseAnim
			c.s8(g_flags + flag::HAS_KEY_ORANGE, 0);
			c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x06E6)).w(0x1D).w(0x1).w(0x1CC).w(0xDF).w(0x1D3).w(0xEB).w(0x1).w(0x1BD).w(0x145).w(0x77)); // DefineHotspot "oranger Schlüssel"
			c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x6).w(0x0).w(0x0)); // SetHotspotState
			break;
		case 0x14CA: // brauner Schlüssel + Schlüsselkasten
			c.s8(g_flags + flag::ROOM3C_KEYS_CARRIED_COUNT, (uint8_t)(c.g8(g_flags + flag::ROOM3C_KEYS_CARRIED_COUNT) - 1));
			c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x00B2)).w(0x5).w(0xBB).w(0x3B9E).w(0x1B4).w(0xEC).w(0x9).w(0x0).w(0xFFFF).w(item::BROWN_KEY)); // HeroUseAnim
			c.s8(g_flags + flag::HAS_KEY_BROWN, 0);
			c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x06F8)).w(0x1E).w(0x1).w(0x1B6).w(0xEE).w(0x1BC).w(0xFA).w(0x1).w(0x1BD).w(0x145).w(0x77)); // DefineHotspot "brauner Schlüssel"
			c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x6).w(0x0).w(0x0)); // SetHotspotState
			break;
		case 0x152E: // blauer Schlüssel + Schlüsselkasten
			c.s8(g_flags + flag::ROOM3C_KEYS_CARRIED_COUNT, (uint8_t)(c.g8(g_flags + flag::ROOM3C_KEYS_CARRIED_COUNT) - 1));
			c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x00B2)).w(0x5).w(0xBB).w(0x3CEC).w(0x1C0).w(0xEC).w(0x9).w(0x0).w(0xFFFF).w(item::BLUE_KEY)); // HeroUseAnim
			c.s8(g_flags + flag::HAS_KEY_BLUE, 0);
			c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x070A)).w(0x1F).w(0x1).w(0x1C0).w(0xEE).w(0x1C7).w(0xFA).w(0x1).w(0x1BD).w(0x145).w(0x77)); // DefineHotspot "blauer Schlüssel"
			c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x6).w(0x0).w(0x0)); // SetHotspotState
			break;
		case 0x1592: // grauer Schlüssel + Schlüsselkasten
			c.s8(g_flags + flag::ROOM3C_KEYS_CARRIED_COUNT, (uint8_t)(c.g8(g_flags + flag::ROOM3C_KEYS_CARRIED_COUNT) - 1));
			c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x00B2)).w(0x5).w(0xBB).w(0x3E3A).w(0x1CB).w(0xEC).w(0x9).w(0x0).w(0xFFFF).w(item::GREY_KEY)); // HeroUseAnim
			c.s8(g_flags + flag::HAS_KEY_GREY, 0);
			c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x071B)).w(0x20).w(0x1).w(0x1CB).w(0xEE).w(0x1D2).w(0xFA).w(0x1).w(0x1BD).w(0x145).w(0x77)); // DefineHotspot "grauer Schlüssel"
			c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x6).w(0x0).w(0x0)); // SetHotspotState
			break;
		case 0x159D: // grauer Schlüssel + Schublade
			if (c.g8(g_flags + flag::ROOM3C_DRAWER1_OPEN)) {
				say({0x0646}); // "Wozu. Die Schublade ist doch schon offen."
			} else {
				c.s8(g_flags + flag::ROOM3C_DRAWER1_OPEN, 1);
				c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x00B2)).w(0x4).w(0xBB).w(0x6051).w(0x19C).w(0xFC).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
				c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0xC).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x061F)).w(0x21).w(0x1).w(0x1AB).w(0xFC).w(0x1CF).w(0x111).w(0x1).w(0x1BD).w(0x145).w(0x77)); // DefineHotspot "Schublade"
				c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x6).w(0x0).w(0x0)); // SetHotspotState
			}
			break;
		case 0x159E: // grauer Schlüssel + Schublade
			if (c.g8(g_flags + flag::ROOM3C_DRAWER2_OPEN)) {
				say({0x0646}); // "Wozu. Die Schublade ist doch schon offen."
			} else {
				c.s8(g_flags + flag::ROOM3C_DRAWER2_OPEN, 1);
				c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x00B2)).w(0x4).w(0xBB).w(0x564F).w(0x19C).w(0x10F).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
				c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0xC).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x061F)).w(0x22).w(0x1).w(0x1AB).w(0x112).w(0x1CF).w(0x128).w(0x1).w(0x1BD).w(0x145).w(0x77)); // DefineHotspot "Schublade"
				c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x6).w(0x0).w(0x0)); // SetHotspotState
			}
			break;
		case 0x159F: // grauer Schlüssel + Schublade
			if (c.g8(g_flags + flag::ROOM3C_DRAWER3_OPEN)) {
				say({0x0646}); // "Wozu. Die Schublade ist doch schon offen."
			} else {
				c.s8(g_flags + flag::ROOM3C_DRAWER3_OPEN, 1);
				if (c.g8(g_flags + flag::ROOM3C_LEAVE_PASS_IN_DRAWER)) {
					c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x00B2)).w(0x4).w(0xBB).w(0x45EA).w(0x19C).w(0x126).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0xC).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x061F)).w(0x23).w(0x1).w(0x1AB).w(0x128).w(0x1CF).w(0x13E).w(0x1).w(0x1BD).w(0x145).w(0x77)); // DefineHotspot "Schublade"
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x05D9)).w(0x24).w(0x1).w(0x1BE).w(0x12C).w(0x1CE).w(0x130).w(0x1).w(0x1BD).w(0x145).w(0x77)); // DefineHotspot "Urlaubsschein"
					c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x6).w(0x0).w(0x0)); // SetHotspotState
				} else {
					c.callFar(22, 0x720B, Args().p(codeStr(c, SEG, 0x00B2)).w(0x4).w(0xBB).w(0x4B73).w(0x19C).w(0x126).w(0x9).w(0x0).w(0x0).w(0x0)); // HeroUseAnim
					c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0xC).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x061F)).w(0x23).w(0x1).w(0x1AB).w(0x128).w(0x1CF).w(0x13E).w(0x1).w(0x1BD).w(0x145).w(0x77)); // DefineHotspot "Schublade"
					c.callFar(22, 0x941C, Args().w(0x1).w(0x1).w(0x6).w(0x0).w(0x0)); // SetHotspotState
				}
			}
			break;
		default:
			defaultResponse(c);
		}
		break;
	default:
		defaultResponse(c);
	}
}

// procedure DefaultResponse   (22:4773), derived by tools/derive_room.py (then "kind" factored out)
void DefaultResponseNative(Ctx &c) {
	constexpr int SEG = 22;
	auto say = [&](std::initializer_list<uint16_t> l) { sayLines(c, SEG, 0x3E58, l); };
	uint16_t verb = c.g16(g_verb);
	// why the action makes no sense, from the verb record of the target
	// (DS:D0F4 + 0x2F * FC21, byte FC20 + 4); read once, nothing below
	// changes it before it is used
	const uint8_t kind = c.g8((uint16_t)(0xD0F8 + c.g8(0xFC21) * 0x2F + c.g8(g_dialogMode + 1)));
	switch (verb) {
	case verb::EXAMINE:
		c.s8(g_defaultResponseGiven, 1);
		say({0x3E33}); // "Ich erkenne nichts Besonderes daran."
		break;
	case verb::USE_WITH:
		c.s8(g_defaultResponseGiven, 1);
		if (kind != 1) {
			if (kind != 2) {
				if (kind != 3) {
					if (kind != 4) {
						say({0x3F23}); // "Das funktioniert nicht."
					} else {
						say({0x3EEB}); // "Nein, nein - das wäre nun wirklich albern, nicht wahr ?"
					}
				} else {
					say({0x3EAF}); // "Offene Türen aufschließen ? Nein soweit bin ich noch nicht."
				}
			} else {
				say({0x3E88}); // "Hm. Das ergibt eigentlich keinen Sinn."
			}
		} else {
			say({0x3E59}); // "Hm. Diese Sachen passen wohl nicht zueinander."
		}
		break;
	case verb::TALK_TO:
		c.s8(g_defaultResponseGiven, 1);
		if (kind != 1) {
			if (kind != 2) {
				if (kind != 3) {
					say({0x3FBE}); // "Damit kann man nicht sprechen."
				} else {
					say({0x3F98}); // "Ohweh... das würde nur Ärger geben..."
				}
			} else {
				say({0x3F61}); // "Hm. Bin wohl nicht weiter interessant für so jemanden."
			}
		} else {
			say({0x3F3B}); // "Niemand interessiert sich für mich..."
		}
		break;
	case verb::TAKE:
		c.s8(g_defaultResponseGiven, 1);
		if (kind != 1) {
			if (kind != 2) {
				if (kind != 3) {
					if (kind != 4) {
						if (kind != 5) {
							if (kind != 6) {
								say({0x40F2}); // "Hier gibt es nichts zum mitnehmen."
							} else {
								say({0x40C2}); // "Das ist viel zu schwer - das schaff` ich nicht."
							}
						} else {
							say({0x408F}); // "Verflixt... zu weit weg ! Da komm ich nicht `ran !"
						}
					} else {
						say({0x4054}); // "Lieber nicht. Das wird mir nur Schwierigkeiten einbringen."
					}
				} else {
					say({0x4035}); // "Ummpf... das Ding will nicht !"
				}
			} else {
				say({0x4004}); // "Hab ich doch schon. Noch mehr nehmen geht nicht."
			}
		} else {
			say({0x3FDD}); // "Nein, nein. Das ist nichts zum nehmen."
		}
		break;
	case verb::USE:
		c.s8(g_defaultResponseGiven, 1);
		if (kind != 1) {
			if (kind != 2) {
				if (kind != 3) {
					if (kind != 4) {
						say({0x3F23}); // "Das funktioniert nicht."
					} else {
						say({0x4171}); // "Das ist jetzt noch zu früh. Lieber später..."
					}
				} else {
					say({0x3E88}); // "Hm. Das ergibt eigentlich keinen Sinn."
				}
			} else {
				say({0x4143}); // "Lieber nicht. Damit kenne ich mich nicht aus."
			}
		} else {
			say({0x4115}); // "Dafür hab ich jetzt nun wirklich keine Zeit !"
		}
		break;
	case verb::TURN:
		c.s8(g_defaultResponseGiven, 1);
		if (kind == 1) {
			say({0x419E}); // "Hm. Geht nicht."
		}
		break;
	case verb::PRESS:
		c.s8(g_defaultResponseGiven, 1);
		if (kind != 1) {
			if (kind == 2) {
				say({0x41DE}); // "Hm... da gibts nicht viel zum drücken..."
			}
		} else {
			say({0x41AE}); // "Uff! Das verdammte Ding rührt sich kein Stück !"
		}
		break;
	case verb::DIG:
		c.s8(g_defaultResponseGiven, 1);
		if (kind == 1) {
			say({0x4207}); // "Mit bloßen Händen ? Was würde da meine Maniküre sagen ?"
		}
		break;
	case verb::KNOCK:
		c.s8(g_defaultResponseGiven, 1);
		if (kind != 1) {
			if (kind == 2) {
				say({0x424E, 0x4268}); // "An offene Türen klopfen ?"
			}
		} else {
			say({0x423F}); // "Keine Antwort."
		}
		break;
	case verb::SMASH:
		c.s8(g_defaultResponseGiven, 1);
		if (kind == 1) {
			say({0x4293}); // "Ist doch offen ! Was soll ich da um mich hauen ?"
		}
		break;
	case verb::SHOVE:
		c.s8(g_defaultResponseGiven, 1);
		if (kind != 1) {
			if (kind == 2) {
				say({0x42F4}); // "Da gibts nicht viel zum schieben..."
			}
		} else {
			say({0x42C4}); // "Ziemlich mühselig. Und auch ziemlich fruchtlos."
		}
		break;
	case verb::CLOSE:
		c.s8(g_defaultResponseGiven, 1);
		if (kind != 1) {
			if (kind == 2) {
				say({0x434D}); // "Ist schon zu. Noch mehr zu geht nicht."
			}
		} else {
			say({0x4318}); // "Sieht so aus, als gäbe es da nichts zum schließen..."
		}
		break;
	case verb::START:
		c.s8(g_defaultResponseGiven, 1);
		if (kind == 1) {
			say({0x4374}); // "Da rührt sich rein gar nichts."
		}
		break;
	case verb::INSERT_INTO:
		c.s8(g_defaultResponseGiven, 1);
		if (kind == 1) {
			say({0x4393}); // "Na - das hat wohl nicht allzuviel Sinn."
		}
		break;
	case verb::CLIMB_INTO:
		c.s8(g_defaultResponseGiven, 1);
		if (kind == 1) {
			say({0x43BB}); // "Das wird mein Problem leider auch nicht lösen."
		}
		break;
	case verb::MOVE:
		c.s8(g_defaultResponseGiven, 1);
		if (kind == 1) {
			say({0x43EA}); // "Lohnt sich nicht. Was soll da schon sein ?"
		}
		break;
	case verb::THROW_AT:
		c.s8(g_defaultResponseGiven, 1);
		if (kind == 1) {
			say({0x4415}); // "Lieber nicht. Zielloses Kaputtmachen ist doof."
		}
		break;
	case verb::OPEN:
		c.s8(g_defaultResponseGiven, 1);
		if (kind != 1) {
			if (kind != 2) {
				if (kind != 3) {
					if (kind != 4) {
						if (kind == 5) {
							say({0x44E7}); // "Das ist `ne Zellentür ! Die geht nicht so einfach auf !"
						}
					} else {
						say({0x44C1}); // "Keine Chance. Ist nicht aufzukriegen."
					}
				} else {
					say({0x4499}); // "Ist schon offen. Noch aufer geht nicht."
				}
			} else {
				say({0x446A}); // "Hm. Da scheint nichts zum Aufmachen zu sein..."
			}
		} else {
			say({0x4444}); // "Hm. So leicht wird das nicht gehen..."
		}
		break;
	case verb::PULL:
		c.s8(g_defaultResponseGiven, 1);
		if (kind != 1) {
			if (kind == 2) {
				say({0x4549}); // "Hm. Ich glaube, da gibt`s nicht viel zum ziehen..."
			}
		} else {
			say({0x451F}); // "Ich glaub, ich laß` das Ding lieber hier."
		}
		break;
	case verb::FILL:
		c.s8(g_defaultResponseGiven, 1);
		if (kind == 1) {
			say({0x457C}); // "Hm. Das wird mir wohl kaum weiterhelfen."
		}
		break;
	case verb::DIG_2:
		c.s8(g_defaultResponseGiven, 1);
		if (kind == 1) {
			say({0x3EEB}); // "Nein, nein - das wäre nun wirklich albern, nicht wahr ?"
		}
		break;
	case verb::HIT:
		c.s8(g_defaultResponseGiven, 1);
		if (kind == 1) {
			say({0x45A5, 0x45D9}); // "Ein grandiose Idee. Ich verpasse dem Kerl eins, und"
		}
		break;
	case verb::IGNORE:
		c.s8(g_defaultResponseGiven, 1);
		if (kind == 1) {
			say({0x460B, 0x4640}); // "Au ja ! Ich bleibe am besten hier sitzen bis zum Tag"
		}
		break;
	case verb::EAT:
		c.s8(g_defaultResponseGiven, 1);
		if (kind == 1) {
			say({0x4658}); // "Um Himmels Willen... ich bin doch nicht lebensmüde !"
		}
		break;
	case verb::EMPTY:
		c.s8(g_defaultResponseGiven, 1);
		if (kind == 1) {
			say({0x468D}); // "Ist doch schon leer. Noch leerer geht nicht."
		}
		break;
	case verb::SMELL:
		c.s8(g_defaultResponseGiven, 1);
		if (kind != 1) {
			if (kind == 2) {
				say({0x46F1}); // "Das Zeug riecht wie bester, klebriger Straßen-Teer."
			}
		} else {
			say({0x46BA}); // "Puuh - das riecht nach dem, was vorher mal drin war..."
		}
		break;
	case verb::SMEAR:
		c.s8(g_defaultResponseGiven, 1);
		if (kind == 1) {
			say({0x4725}); // "Nein - das würde mir wohl nicht viel nützen..."
		}
		break;
	case verb::KNOCK_2:
		c.s8(g_defaultResponseGiven, 1);
		if (kind == 1) {
			say({0x4754}); // "Das hat sowieso keinen Sinn..."
		}
		break;
	case verb::onItem(verb::EXAMINE):
		c.s8(g_defaultResponseGiven, 1);
		say({0x3E33}); // "Ich erkenne nichts Besonderes daran."
		break;
	case verb::onItem(verb::USE_WITH):
		c.s8(g_defaultResponseGiven, 1);
		if (kind != 1) {
			if (kind != 2) {
				if (kind != 3) {
					if (kind != 4) {
						say({0x3F23}); // "Das funktioniert nicht."
					} else {
						say({0x3EEB}); // "Nein, nein - das wäre nun wirklich albern, nicht wahr ?"
					}
				} else {
					say({0x3EAF}); // "Offene Türen aufschließen ? Nein soweit bin ich noch nicht."
				}
			} else {
				say({0x3E88}); // "Hm. Das ergibt eigentlich keinen Sinn."
			}
		} else {
			say({0x3E59}); // "Hm. Diese Sachen passen wohl nicht zueinander."
		}
		break;
	case verb::onItem(verb::TALK_TO):
		c.s8(g_defaultResponseGiven, 1);
		if (kind != 1) {
			if (kind != 2) {
				if (kind != 3) {
					say({0x3FBE}); // "Damit kann man nicht sprechen."
				} else {
					say({0x3F98}); // "Ohweh... das würde nur Ärger geben..."
				}
			} else {
				say({0x3F61}); // "Hm. Bin wohl nicht weiter interessant für so jemanden."
			}
		} else {
			say({0x3F3B}); // "Niemand interessiert sich für mich..."
		}
		break;
	case verb::onItem(verb::TAKE):
		c.s8(g_defaultResponseGiven, 1);
		if (kind != 1) {
			if (kind != 2) {
				if (kind != 3) {
					if (kind != 4) {
						if (kind != 5) {
							if (kind != 6) {
								say({0x40F2}); // "Hier gibt es nichts zum mitnehmen."
							} else {
								say({0x40C2}); // "Das ist viel zu schwer - das schaff` ich nicht."
							}
						} else {
							say({0x408F}); // "Verflixt... zu weit weg ! Da komm ich nicht `ran !"
						}
					} else {
						say({0x4054}); // "Lieber nicht. Das wird mir nur Schwierigkeiten einbringen."
					}
				} else {
					say({0x4035}); // "Ummpf... das Ding will nicht !"
				}
			} else {
				say({0x4004}); // "Hab ich doch schon. Noch mehr nehmen geht nicht."
			}
		} else {
			say({0x3FDD}); // "Nein, nein. Das ist nichts zum nehmen."
		}
		break;
	case verb::onItem(verb::USE):
		c.s8(g_defaultResponseGiven, 1);
		if (kind != 1) {
			if (kind != 2) {
				if (kind != 3) {
					if (kind != 4) {
						say({0x3F23}); // "Das funktioniert nicht."
					} else {
						say({0x4171}); // "Das ist jetzt noch zu früh. Lieber später..."
					}
				} else {
					say({0x3E88}); // "Hm. Das ergibt eigentlich keinen Sinn."
				}
			} else {
				say({0x4143}); // "Lieber nicht. Damit kenne ich mich nicht aus."
			}
		} else {
			say({0x4115}); // "Dafür hab ich jetzt nun wirklich keine Zeit !"
		}
		break;
	case verb::onItem(verb::TURN):
		c.s8(g_defaultResponseGiven, 1);
		if (kind == 1) {
			say({0x419E}); // "Hm. Geht nicht."
		}
		break;
	case verb::onItem(verb::PRESS):
		c.s8(g_defaultResponseGiven, 1);
		if (kind != 1) {
			if (kind == 2) {
				say({0x41DE}); // "Hm... da gibts nicht viel zum drücken..."
			}
		} else {
			say({0x41AE}); // "Uff! Das verdammte Ding rührt sich kein Stück !"
		}
		break;
	case verb::onItem(verb::DIG):
		c.s8(g_defaultResponseGiven, 1);
		if (kind == 1) {
			say({0x4207}); // "Mit bloßen Händen ? Was würde da meine Maniküre sagen ?"
		}
		break;
	case verb::onItem(verb::KNOCK):
		c.s8(g_defaultResponseGiven, 1);
		if (kind != 1) {
			if (kind == 2) {
				say({0x424E, 0x4268}); // "An offene Türen klopfen ?"
			}
		} else {
			say({0x423F}); // "Keine Antwort."
		}
		break;
	case verb::onItem(verb::SMASH):
		c.s8(g_defaultResponseGiven, 1);
		if (kind == 1) {
			say({0x4293}); // "Ist doch offen ! Was soll ich da um mich hauen ?"
		}
		break;
	case verb::onItem(verb::SHOVE):
		c.s8(g_defaultResponseGiven, 1);
		if (kind != 1) {
			if (kind == 2) {
				say({0x42F4}); // "Da gibts nicht viel zum schieben..."
			}
		} else {
			say({0x42C4}); // "Ziemlich mühselig. Und auch ziemlich fruchtlos."
		}
		break;
	case verb::onItem(verb::CLOSE):
		c.s8(g_defaultResponseGiven, 1);
		if (kind != 1) {
			if (kind == 2) {
				say({0x434D}); // "Ist schon zu. Noch mehr zu geht nicht."
			}
		} else {
			say({0x4318}); // "Sieht so aus, als gäbe es da nichts zum schließen..."
		}
		break;
	case verb::onItem(verb::START):
		c.s8(g_defaultResponseGiven, 1);
		if (kind == 1) {
			say({0x4374}); // "Da rührt sich rein gar nichts."
		}
		break;
	case verb::onItem(verb::INSERT_INTO):
		c.s8(g_defaultResponseGiven, 1);
		if (kind == 1) {
			say({0x4393}); // "Na - das hat wohl nicht allzuviel Sinn."
		}
		break;
	case verb::onItem(verb::CLIMB_INTO):
		c.s8(g_defaultResponseGiven, 1);
		if (kind == 1) {
			say({0x43BB}); // "Das wird mein Problem leider auch nicht lösen."
		}
		break;
	case verb::onItem(verb::MOVE):
		c.s8(g_defaultResponseGiven, 1);
		if (kind == 1) {
			say({0x43EA}); // "Lohnt sich nicht. Was soll da schon sein ?"
		}
		break;
	case verb::onItem(verb::THROW_AT):
		c.s8(g_defaultResponseGiven, 1);
		if (kind == 1) {
			say({0x4415}); // "Lieber nicht. Zielloses Kaputtmachen ist doof."
		}
		break;
	case verb::onItem(verb::OPEN):
		c.s8(g_defaultResponseGiven, 1);
		if (kind != 1) {
			if (kind != 2) {
				if (kind != 3) {
					if (kind != 4) {
						if (kind == 5) {
							say({0x44E7}); // "Das ist `ne Zellentür ! Die geht nicht so einfach auf !"
						}
					} else {
						say({0x44C1}); // "Keine Chance. Ist nicht aufzukriegen."
					}
				} else {
					say({0x4499}); // "Ist schon offen. Noch aufer geht nicht."
				}
			} else {
				say({0x446A}); // "Hm. Da scheint nichts zum Aufmachen zu sein..."
			}
		} else {
			say({0x4444}); // "Hm. So leicht wird das nicht gehen..."
		}
		break;
	case verb::onItem(verb::PULL):
		c.s8(g_defaultResponseGiven, 1);
		if (kind != 1) {
			if (kind == 2) {
				say({0x4549}); // "Hm. Ich glaube, da gibt`s nicht viel zum ziehen..."
			}
		} else {
			say({0x451F}); // "Ich glaub, ich laß` das Ding lieber hier."
		}
		break;
	case verb::onItem(verb::FILL):
		c.s8(g_defaultResponseGiven, 1);
		if (kind == 1) {
			say({0x457C}); // "Hm. Das wird mir wohl kaum weiterhelfen."
		}
		break;
	case verb::onItem(verb::DIG_2):
		c.s8(g_defaultResponseGiven, 1);
		if (kind == 1) {
			say({0x3EEB}); // "Nein, nein - das wäre nun wirklich albern, nicht wahr ?"
		}
		break;
	case verb::onItem(verb::HIT):
		c.s8(g_defaultResponseGiven, 1);
		if (kind == 1) {
			say({0x45A5, 0x45D9}); // "Ein grandiose Idee. Ich verpasse dem Kerl eins, und"
		}
		break;
	case verb::onItem(verb::IGNORE):
		c.s8(g_defaultResponseGiven, 1);
		if (kind == 1) {
			say({0x460B, 0x4640}); // "Au ja ! Ich bleibe am besten hier sitzen bis zum Tag"
		}
		break;
	case verb::onItem(verb::EAT):
		c.s8(g_defaultResponseGiven, 1);
		if (kind == 1) {
			say({0x4658}); // "Um Himmels Willen... ich bin doch nicht lebensmüde !"
		}
		break;
	case verb::onItem(verb::EMPTY):
		c.s8(g_defaultResponseGiven, 1);
		if (kind == 1) {
			say({0x468D}); // "Ist doch schon leer. Noch leerer geht nicht."
		}
		break;
	case verb::onItem(verb::SMELL):
		c.s8(g_defaultResponseGiven, 1);
		if (kind != 1) {
			if (kind == 2) {
				say({0x46F1}); // "Das Zeug riecht wie bester, klebriger Straßen-Teer."
			}
		} else {
			say({0x46BA}); // "Puuh - das riecht nach dem, was vorher mal drin war..."
		}
		break;
	case verb::onItem(verb::SMEAR):
		c.s8(g_defaultResponseGiven, 1);
		if (kind == 1) {
			say({0x4725}); // "Nein - das würde mir wohl nicht viel nützen..."
		}
		break;
	case verb::onItem(verb::KNOCK_2):
		c.s8(g_defaultResponseGiven, 1);
		if (kind == 1) {
			say({0x4754}); // "Das hat sowieso keinen Sinn..."
		}
		break;
	case verb::onItems(verb::USE_WITH):
		c.s8(g_defaultResponseGiven, 1);
		if (kind != 1) {
			if (kind != 2) {
				if (kind != 3) {
					if (kind != 4) {
						say({0x3F23}); // "Das funktioniert nicht."
					} else {
						say({0x3EEB}); // "Nein, nein - das wäre nun wirklich albern, nicht wahr ?"
					}
				} else {
					say({0x3EAF}); // "Offene Türen aufschließen ? Nein soweit bin ich noch nicht."
				}
			} else {
				say({0x3E88}); // "Hm. Das ergibt eigentlich keinen Sinn."
			}
		} else {
			say({0x3E59}); // "Hm. Diese Sachen passen wohl nicht zueinander."
		}
		break;
	case verb::onItems(verb::THROW_AT):
		c.s8(g_defaultResponseGiven, 1);
		if (kind == 1) {
			say({0x4415}); // "Lieber nicht. Zielloses Kaputtmachen ist doof."
		}
		break;
	case verb::onItems(verb::DIG_2):
		c.s8(g_defaultResponseGiven, 1);
		if (kind == 1) {
			say({0x3EEB}); // "Nein, nein - das wäre nun wirklich albern, nicht wahr ?"
		}
		break;
	case verb::onItems(verb::HIT):
		c.s8(g_defaultResponseGiven, 1);
		if (kind == 1) {
			say({0x45A5, 0x45D9}); // "Ein grandiose Idee. Ich verpasse dem Kerl eins, und"
		}
		break;
	case verb::onItems(verb::SMEAR):
		c.s8(g_defaultResponseGiven, 1);
		if (kind == 1) {
			say({0x4725}); // "Nein - das würde mir wohl nicht viel nützen..."
		}
		break;
	case verb::onItems(verb::KNOCK_2):
		c.s8(g_defaultResponseGiven, 1);
		if (kind == 1) {
			say({0x4754}); // "Das hat sowieso keinen Sinn..."
		}
		break;
	default:
		c.s8(g_defaultResponseGiven, 1);
	}
}

// procedure RoomLoop(n)   (4:1F4A)
// Runs a room until it is left. Not ported: the hook only marks the end of
// every room setup for the verifier (BOUNDARY).
void RoomLoopHook(Ctx &c) { c.callOriginal(); }

// procedure OverviewSetupA   (3:0458), derived by tools/derive_setup.py
void OverviewSetupA(Ctx &c) {
	constexpr int SEG = 3;
	if (c.g8(g_overviewPos) == 1) {
		c.callFar(5, 0x20CE, Args().w(0x860).w(0xA831)); // LoadMask
		if (c.g8(g_overviewFrom) != 1) {
			if (c.g8(g_overviewFrom) != 2) {
				if (c.g8(g_overviewFrom) == 10) {
					c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x15).w(0x23).w(0x0).w(0x2F86).w(0x11).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
					c.s8(g_autoWalkPending, 1);
					c.s16(g_autoWalkX, 0x48);
					c.s16(g_autoWalkY, 0x23);
					c.callFar(22, 0x9482, Args().w(0x2).w(0x10).w(0x31).w(0x0).w(0xA8).w(0xC151).w(0x0)); // PlaceBackgroundObject
				}
			} else {
				c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0xC8).w(0x2C).w(0x0).w(0x2F86).w(0x55).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
				c.s8(g_autoWalkPending, 1);
				c.s16(g_autoWalkX, 0x84);
				c.s16(g_autoWalkY, 0x2C);
				c.callFar(22, 0x9482, Args().w(0x2).w(0xD6).w(0x11).w(0x0).w(0xA8).w(0x2879).w(0x0)); // PlaceBackgroundObject
			}
		} else {
			c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x69).w(0x22).w(0x0).w(0x2F86).w(0x33).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
		}
		c.s8(g_numWaypoints, 5);
		c.s16(g_waypoints, 0x7D);
		c.s16(g_waypoints + 2, 0x25);
		c.s16(g_waypoints + 4, 0x69);
		c.s16(g_waypoints + 6, 0x20);
		c.s16(g_waypoints + 8, 0x69);
		c.s16(g_waypoints + 0xA, 0x26);
		c.s16(g_depthBands + 4, 0x3E7);
		c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0441)).w(0x12).w(0x1).w(0x19).w(0x18).w(0x4A).w(0x3D).w(0x1).w(0x16).w(0x23).w(0x55)); // DefineHotspot " "
		c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0441)).w(0x13).w(0x1).w(0xA3).w(0x22).w(0xBE).w(0x33).w(0x1).w(0xC8).w(0x29).w(0x11)); // DefineHotspot " "
		c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0443)).w(0x14).w(0x1).w(0x37).w(0x88).w(0x41).w(0x92).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Buch"
		c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0448)).w(0x15).w(0x1).w(0x64).w(0x17C).w(0x72).w(0x187).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Karte"
		c.callFar(22, 0x9482, Args().w(0x1).w(0x32).w(0x1).w(0x0).w(0xA8).w(0x9ED).w(0x0)); // PlaceBackgroundObject
		if (!c.g8(g_flags + flag::BOOK_IN_CAVE)) {
			c.callFar(22, 0x7040, Args().w(0x36).w(0x87).w(0x0).w(0xAC).w(0x7EDA).w(0x14)); // PlaceAnim
		}
		if (!c.g8(g_flags + flag::MAP_IN_CAVE)) {
			c.callFar(22, 0x7040, Args().w(0x64).w(0x17B).w(0x0).w(0xAC).w(0x7F8B).w(0x15)); // PlaceAnim
		}
		c.callFar(4, 0x1F4A, Args().w(0x4)); // RoomLoop
	} else {
		if (c.g8(g_overviewPos) == 2) {
			c.callFar(5, 0x20CE, Args().w(0x860).w(0xC804)); // LoadMask
			if (c.g8(g_overviewFrom) != 1) {
				if (c.g8(g_overviewFrom) == 3) {
					c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x13A).w(0x2C).w(0x0).w(0x2F86).w(0x55).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
					c.s8(g_autoWalkPending, 1);
					c.s16(g_autoWalkX, 0x11C);
					c.s16(g_autoWalkY, 0x2C);
					c.callFar(22, 0x9482, Args().w(0x2).w(0x14A).w(0x8).w(0x0).w(0xA8).w(0x372F).w(0x0)); // PlaceBackgroundObject
				}
			} else {
				c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0xC9).w(0x2C).w(0x0).w(0x2F86).w(0x11).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
				c.s8(g_autoWalkPending, 1);
				c.s16(g_autoWalkX, 0xE6);
				c.s16(g_autoWalkY, 0x2C);
				c.callFar(22, 0x9482, Args().w(0x2).w(0x32).w(0x1).w(0x0).w(0xA8).w(0x9ED).w(0x0)); // PlaceBackgroundObject
			}
			c.s8(g_numWaypoints, 2);
			c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0441)).w(0x12).w(0x1).w(0xC8).w(0x16).w(0xE7).w(0x39).w(0x1).w(0xC9).w(0x2C).w(0x55)); // DefineHotspot " "
			c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0441)).w(0x13).w(0x1).w(0x123).w(0x16).w(0x13D).w(0x39).w(0x1).w(0x13A).w(0x2C).w(0x11)); // DefineHotspot " "
			c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0443)).w(0x14).w(0x1).w(0x37).w(0x88).w(0x41).w(0x92).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Buch"
			c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0448)).w(0x15).w(0x1).w(0x64).w(0x17C).w(0x72).w(0x187).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Karte"
			c.s16(g_depthBands + 4, 0x3E7);
			c.callFar(22, 0x9482, Args().w(0x1).w(0xD6).w(0x11).w(0x0).w(0xA8).w(0x2879).w(0x0)); // PlaceBackgroundObject
			if (!c.g8(g_flags + flag::BOOK_IN_CAVE)) {
				c.callFar(22, 0x7040, Args().w(0x36).w(0x87).w(0x0).w(0xAC).w(0x7EDA).w(0x14)); // PlaceAnim
			}
			if (!c.g8(g_flags + flag::MAP_IN_CAVE)) {
				c.callFar(22, 0x7040, Args().w(0x64).w(0x17B).w(0x0).w(0xAC).w(0x7F8B).w(0x15)); // PlaceAnim
			}
			c.callFar(4, 0x1F4A, Args().w(0x4)); // RoomLoop
		} else {
			if (c.g8(g_overviewPos) == 3) {
				c.callFar(5, 0x20CE, Args().w(0x860).w(0xE7B6)); // LoadMask
				if (c.g8(g_overviewFrom) != 2) {
					if (c.g8(g_overviewFrom) != 11) {
						if (c.g8(g_overviewFrom) != 8) {
							if (c.g8(g_overviewFrom) == 4) {
								c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x1AA).w(0x32).w(0x0).w(0x2F86).w(0x55).w(0x4).w(0x4).w(0x1).w(0x0)); // ObjectInit
								c.s8(g_autoWalkPending, 1);
								c.s16(g_autoWalkX, 0x192);
								c.s16(g_autoWalkY, 0x32);
								c.callFar(22, 0x9482, Args().w(0x2).w(0x1B4).w(0x1F).w(0x0).w(0xA8).w(0x6393).w(0x0)); // PlaceBackgroundObject
							}
						} else {
							c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x1AA).w(0x55).w(0x0).w(0x2F86).w(0x55).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
							c.s8(g_autoWalkPending, 1);
							c.s16(g_autoWalkX, 0x18B);
							c.s16(g_autoWalkY, 0x55);
							c.callFar(22, 0x9482, Args().w(0x2).w(0x1BE).w(0x49).w(0x0).w(0xA8).w(0x9BE9).w(0x0)); // PlaceBackgroundObject
						}
					} else {
						c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x141).w(0x54).w(0x0).w(0x2F86).w(0x11).w(0x4).w(0x4).w(0x1).w(0x0)); // ObjectInit
						c.s8(g_autoWalkPending, 1);
						c.s16(g_autoWalkX, 0x159);
						c.s16(g_autoWalkY, 0x54);
						c.callFar(22, 0x9482, Args().w(0x2).w(0x27).w(0x67).w(0x0).w(0xA8).w(0xC9A5).w(0x0)); // PlaceBackgroundObject
					}
				} else {
					c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x141).w(0x32).w(0x0).w(0x2F86).w(0x11).w(0x4).w(0x4).w(0x1).w(0x0)); // ObjectInit
					c.s8(g_autoWalkPending, 1);
					c.s16(g_autoWalkX, 0x163);
					c.s16(g_autoWalkY, 0x32);
					c.callFar(22, 0x9482, Args().w(0x2).w(0xD6).w(0x11).w(0x0).w(0xA8).w(0x2879).w(0x0)); // PlaceBackgroundObject
				}
				c.s8(g_numWaypoints, 9);
				c.s16(g_waypoints, 0x172);
				c.s16(g_waypoints + 2, 0x32);
				c.s16(g_waypoints + 4, 0x18C);
				c.s16(g_waypoints + 6, 0x32);
				c.s16(g_waypoints + 8, 0x172);
				c.s16(g_waypoints + 0xA, 0x3D);
				c.s16(g_waypoints + 0xC, 0x15D);
				c.s16(g_waypoints + 0xE, 0x52);
				c.s16(g_waypoints + 0x10, 0x16C);
				c.s16(g_waypoints + 0x12, 0x52);
				c.s16(g_waypoints + 0x14, 0x173);
				c.s16(g_waypoints + 0x16, 0x54);
				c.s16(g_waypoints + 0x18, 0x176);
				c.s16(g_waypoints + 0x1A, 0x54);
				c.s16(g_depthBands, 0x3E7);
				c.s16(g_depthBands + 4, 0x51);
				c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0441)).w(0x12).w(0x1).w(0x150).w(0x17).w(0x16E).w(0x35).w(0x1).w(0x141).w(0x32).w(0x55)); // DefineHotspot " "
				c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0441)).w(0x13).w(0x1).w(0x18D).w(0x17).w(0x1AA).w(0x35).w(0x1).w(0x1AA).w(0x32).w(0x11)); // DefineHotspot " "
				c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0441)).w(0x14).w(0x1).w(0x158).w(0x3E).w(0x173).w(0x64).w(0x1).w(0x141).w(0x54).w(0x55)); // DefineHotspot " "
				c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0441)).w(0x15).w(0x1).w(0x17D).w(0x3F).w(0x1A1).w(0x59).w(0x1).w(0x1AA).w(0x55).w(0x11)); // DefineHotspot " "
				c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0443)).w(0x16).w(0x1).w(0x37).w(0x88).w(0x41).w(0x92).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Buch"
				c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0448)).w(0x17).w(0x1).w(0x64).w(0x17C).w(0x72).w(0x187).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Karte"
				c.callFar(22, 0x9482, Args().w(0x1).w(0x14A).w(0x8).w(0x0).w(0xA8).w(0x372F).w(0x0)); // PlaceBackgroundObject
				if (!c.g8(g_flags + flag::BOOK_IN_CAVE)) {
					c.callFar(22, 0x7040, Args().w(0x36).w(0x87).w(0x0).w(0xAC).w(0x7EDA).w(0x16)); // PlaceAnim
				}
				if (!c.g8(g_flags + flag::MAP_IN_CAVE)) {
					c.callFar(22, 0x7040, Args().w(0x64).w(0x17B).w(0x0).w(0xAC).w(0x7F8B).w(0x17)); // PlaceAnim
				}
				c.callFar(4, 0x1F4A, Args().w(0x6)); // RoomLoop
			} else {
				if (c.g8(g_overviewPos) == 4) {
					c.callFar(5, 0x20CE, Args().w(0x861).w(0x816)); // LoadMask
					if (c.g8(g_overviewFrom) != 3) {
						if (c.g8(g_overviewFrom) == 5) {
							c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x1DF).w(0x31).w(0x0).w(0x2F86).w(0x11).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
							c.s8(g_autoWalkPending, 1);
							c.s16(g_autoWalkX, 0x1D0);
							c.s16(g_autoWalkY, 0x31);
							c.callFar(22, 0x9482, Args().w(0x2).w(0x1E2).w(0x1B).w(0x0).w(0xA8).w(0x6A63).w(0x0)); // PlaceBackgroundObject
						}
					} else {
						c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x1AF).w(0x31).w(0x0).w(0x2F86).w(0x11).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
						c.s8(g_autoWalkPending, 1);
						c.s16(g_autoWalkX, 0x1BB);
						c.s16(g_autoWalkY, 0x31);
						c.callFar(22, 0x9482, Args().w(0x2).w(0x14A).w(0x8).w(0x0).w(0xA8).w(0x372F).w(0x0)); // PlaceBackgroundObject
					}
					c.s8(g_numWaypoints, 3);
					c.s16(g_waypoints, 0x1D0);
					c.s16(g_waypoints + 2, 0x31);
					c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0441)).w(0x12).w(0x1).w(0x1AA).w(0x22).w(0x1BA).w(0x39).w(0x1).w(0x1AF).w(0x31).w(0x55)); // DefineHotspot " "
					c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0441)).w(0x13).w(0x1).w(0x1D3).w(0x22).w(0x1E2).w(0x39).w(0x1).w(0x1DF).w(0x31).w(0x11)); // DefineHotspot " "
					c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0443)).w(0x14).w(0x1).w(0x37).w(0x88).w(0x41).w(0x92).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Buch"
					c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0448)).w(0x15).w(0x1).w(0x64).w(0x17C).w(0x72).w(0x187).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Karte"
					c.s16(g_depthBands + 4, 0x3E7);
					c.callFar(22, 0x9482, Args().w(0x1).w(0x1B4).w(0x1F).w(0x0).w(0xA8).w(0x6393).w(0x0)); // PlaceBackgroundObject
					if (!c.g8(g_flags + flag::BOOK_IN_CAVE)) {
						c.callFar(22, 0x7040, Args().w(0x36).w(0x87).w(0x0).w(0xAC).w(0x7EDA).w(0x14)); // PlaceAnim
					}
					if (!c.g8(g_flags + flag::MAP_IN_CAVE)) {
						c.callFar(22, 0x7040, Args().w(0x64).w(0x17B).w(0x0).w(0xAC).w(0x7F8B).w(0x15)); // PlaceAnim
					}
					c.callFar(4, 0x1F4A, Args().w(0x4)); // RoomLoop
				} else {
					if (c.g8(g_overviewPos) == 5) {
						c.callFar(5, 0x20CE, Args().w(0x861).w(0x26E8)); // LoadMask
						if (c.g8(g_overviewFrom) != 4) {
							if (c.g8(g_overviewFrom) == 6) {
								c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x238).w(0x31).w(0x0).w(0x2F86).w(0x55).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
								c.s8(g_autoWalkPending, 1);
								c.s16(g_autoWalkX, 0x226);
								c.s16(g_autoWalkY, 0x31);
								c.callFar(22, 0x9482, Args().w(0x2).w(0x23E).w(0x1B).w(0x0).w(0xA8).w(0x78C5).w(0x0)); // PlaceBackgroundObject
							}
						} else {
							c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x1E0).w(0x31).w(0x0).w(0x2F86).w(0x11).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
							c.s8(g_autoWalkPending, 1);
							c.s16(g_autoWalkX, 0x1F1);
							c.s16(g_autoWalkY, 0x31);
							c.callFar(22, 0x9482, Args().w(0x2).w(0x1B4).w(0x1F).w(0x0).w(0xA8).w(0x6393).w(0x0)); // PlaceBackgroundObject
						}
						c.s8(g_numWaypoints, 2);
						c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0441)).w(0x12).w(0x1).w(0x1DE).w(0x20).w(0x1F0).w(0x36).w(0x1).w(0x1E0).w(0x31).w(0x55)); // DefineHotspot " "
						c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0441)).w(0x13).w(0x1).w(0x229).w(0x20).w(0x23B).w(0x36).w(0x1).w(0x238).w(0x31).w(0x11)); // DefineHotspot " "
						c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0443)).w(0x14).w(0x1).w(0x37).w(0x88).w(0x41).w(0x92).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Buch"
						c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0448)).w(0x15).w(0x1).w(0x64).w(0x17C).w(0x72).w(0x187).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Karte"
						c.s16(g_depthBands + 4, 0x3E7);
						c.callFar(22, 0x9482, Args().w(0x1).w(0x1E2).w(0x1B).w(0x0).w(0xA8).w(0x6A63).w(0x0)); // PlaceBackgroundObject
						if (!c.g8(g_flags + flag::BOOK_IN_CAVE)) {
							c.callFar(22, 0x7040, Args().w(0x36).w(0x87).w(0x0).w(0xAC).w(0x7EDA).w(0x14)); // PlaceAnim
						}
						if (!c.g8(g_flags + flag::MAP_IN_CAVE)) {
							c.callFar(22, 0x7040, Args().w(0x64).w(0x17B).w(0x0).w(0xAC).w(0x7F8B).w(0x15)); // PlaceAnim
						}
						c.callFar(4, 0x1F4A, Args().w(0x4)); // RoomLoop
					} else {
						if (c.g8(g_overviewPos) == 6) {
							c.callFar(5, 0x20CE, Args().w(0x861).w(0x4614)); // LoadMask
							if (c.g8(g_overviewFrom) != 5) {
								if (c.g8(g_overviewFrom) == 14) {
									c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x252).w(0x7C).w(0x0).w(0x2F86).w(0x77).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
									c.s8(g_autoWalkPending, 1);
									c.s16(g_autoWalkX, 0x252);
									c.s16(g_autoWalkY, 0x60);
									c.callFar(22, 0x9482, Args().w(0x2).w(0x1AC).w(0x75).w(0x0).w(0xA9).w(0x2091).w(0x0)); // PlaceBackgroundObject
								}
							} else {
								c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x248).w(0x40).w(0x0).w(0x2F86).w(0x77).w(0x4).w(0x4).w(0x1).w(0x0)); // ObjectInit
								c.s8(g_autoWalkPending, 1);
								c.s16(g_autoWalkX, 0x258);
								c.s16(g_autoWalkY, 0x40);
								c.callFar(22, 0x9482, Args().w(0x2).w(0x1E2).w(0x1B).w(0x0).w(0xA8).w(0x6A63).w(0x0)); // PlaceBackgroundObject
							}
							c.s8(g_numWaypoints, 7);
							c.s16(g_waypoints, 0x254);
							c.s16(g_waypoints + 2, 0x40);
							c.s16(g_waypoints + 4, 0x254);
							c.s16(g_waypoints + 6, 0x53);
							c.s16(g_waypoints + 8, 0x25D);
							c.s16(g_waypoints + 0xA, 0x53);
							c.s16(g_waypoints + 0xC, 0x252);
							c.s16(g_waypoints + 0xE, 0x60);
							c.s16(g_waypoints + 0x10, 0x253);
							c.s16(g_waypoints + 0x12, 0x60);
							c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0441)).w(0x12).w(0x1).w(0x247).w(0x26).w(0x25B).w(0x3F).w(0x1).w(0x248).w(0x40).w(0x11)); // DefineHotspot " "
							c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0441)).w(0x13).w(0x1).w(0x24D).w(0x59).w(0x262).w(0x76).w(0x1).w(0x252).w(0x7C).w(0x77)); // DefineHotspot " "
							c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0443)).w(0x14).w(0x1).w(0x37).w(0x88).w(0x41).w(0x92).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Buch"
							c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0448)).w(0x15).w(0x1).w(0x64).w(0x17C).w(0x72).w(0x187).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Karte"
							c.s16(g_depthBands, 0x3E7);
							c.s16(g_depthBands + 4, 0x41);
							c.callFar(22, 0x9482, Args().w(0x1).w(0x23E).w(0x1B).w(0x0).w(0xA8).w(0x78C5).w(0x0)); // PlaceBackgroundObject
							if (!c.g8(g_flags + flag::BOOK_IN_CAVE)) {
								c.callFar(22, 0x7040, Args().w(0x36).w(0x87).w(0x0).w(0xAC).w(0x7EDA).w(0x14)); // PlaceAnim
							}
							if (!c.g8(g_flags + flag::MAP_IN_CAVE)) {
								c.callFar(22, 0x7040, Args().w(0x64).w(0x17B).w(0x0).w(0xAC).w(0x7F8B).w(0x15)); // PlaceAnim
							}
							c.callFar(4, 0x1F4A, Args().w(0x4)); // RoomLoop
						} else {
							if (c.g8(g_overviewPos) == 7) {
								c.callFar(5, 0x20CE, Args().w(0x861).w(0x65E0)); // LoadMask
								if (c.g8(g_overviewFrom) != 8) {
									if (c.g8(g_overviewFrom) == 20) {
										c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x232).w(0x57).w(0x0).w(0x2F86).w(0x44).w(0x4).w(0x4).w(0x1).w(0x0)); // ObjectInit
										c.s8(g_autoWalkPending, 1);
										c.s16(g_autoWalkX, 0x21A);
										c.s16(g_autoWalkY, 0x66);
										c.callFar(22, 0x9482, Args().w(0x2).w(0x1F9).w(0xB2).w(0x0).w(0xA9).w(0xD791).w(0x0)); // PlaceBackgroundObject
									}
								} else {
									c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x1F8).w(0x66).w(0x0).w(0x2F86).w(0x11).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
									c.s8(g_autoWalkPending, 1);
									c.s16(g_autoWalkX, 0x20D);
									c.s16(g_autoWalkY, 0x67);
									c.callFar(22, 0x9482, Args().w(0x2).w(0x1BE).w(0x49).w(0x0).w(0xA8).w(0x9BE9).w(0x0)); // PlaceBackgroundObject
								}
								c.s8(g_numWaypoints, 4);
								c.s16(g_waypoints, 0x21A);
								c.s16(g_waypoints + 2, 0x66);
								c.s16(g_waypoints + 4, 0x229);
								c.s16(g_waypoints + 6, 0x57);
								c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0441)).w(0x12).w(0x1).w(0x1F6).w(0x58).w(0x20D).w(0x6B).w(0x1).w(0x1F8).w(0x66).w(0x11)); // DefineHotspot " "
								c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0441)).w(0x13).w(0x1).w(0x214).w(0x52).w(0x224).w(0x68).w(0x1).w(0x232).w(0x57).w(0x33)); // DefineHotspot " "
								c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0443)).w(0x14).w(0x1).w(0x37).w(0x88).w(0x41).w(0x92).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Buch"
								c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0448)).w(0x15).w(0x1).w(0x64).w(0x17C).w(0x72).w(0x187).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Karte"
								c.s16(g_depthBands, 0x3E7);
								c.s16(g_depthBands + 4, 0x65);
								c.callFar(22, 0x9482, Args().w(0x1).w(0x1FF).w(0x49).w(0x0).w(0xA8).w(0x8FDB).w(0x0)); // PlaceBackgroundObject
								if (!c.g8(g_flags + flag::BOOK_IN_CAVE)) {
									c.callFar(22, 0x7040, Args().w(0x36).w(0x87).w(0x0).w(0xAC).w(0x7EDA).w(0x14)); // PlaceAnim
								}
								if (!c.g8(g_flags + flag::MAP_IN_CAVE)) {
									c.callFar(22, 0x7040, Args().w(0x64).w(0x17B).w(0x0).w(0xAC).w(0x7F8B).w(0x15)); // PlaceAnim
								}
								c.callFar(4, 0x1F4A, Args().w(0x4)); // RoomLoop
							} else {
								if (c.g8(g_overviewPos) == 8) {
									c.callFar(5, 0x20CE, Args().w(0x861).w(0x8512)); // LoadMask
									if (c.g8(g_overviewFrom) != 3) {
										if (c.g8(g_overviewFrom) == 7) {
											c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x203).w(0x61).w(0x0).w(0x2F86).w(0x55).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
											c.s8(g_autoWalkPending, 1);
											c.s16(g_autoWalkX, 0x1F2);
											c.s16(g_autoWalkY, 0x61);
											c.callFar(22, 0x9482, Args().w(0x2).w(0x1FF).w(0x49).w(0x0).w(0xA8).w(0x8FDB).w(0x0)); // PlaceBackgroundObject
										}
									} else {
										c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x1B6).w(0x5E).w(0x0).w(0x2F86).w(0x11).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
										c.s8(g_autoWalkPending, 1);
										c.s16(g_autoWalkX, 0x1CC);
										c.s16(g_autoWalkY, 0x5E);
										c.callFar(22, 0x9482, Args().w(0x2).w(0x14A).w(0x8).w(0x0).w(0xA8).w(0x372F).w(0x0)); // PlaceBackgroundObject
									}
									c.s8(g_numWaypoints, 3);
									c.s16(g_waypoints, 0x1DB);
									c.s16(g_waypoints + 2, 0x5E);
									c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0441)).w(0x12).w(0x1).w(0x1B4).w(0x4A).w(0x1CB).w(0x5F).w(0x1).w(0x1B6).w(0x5E).w(0x55)); // DefineHotspot " "
									c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0441)).w(0x13).w(0x1).w(0x1F5).w(0x4D).w(0x20B).w(0x63).w(0x1).w(0x203).w(0x61).w(0x11)); // DefineHotspot " "
									c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0443)).w(0x14).w(0x1).w(0x37).w(0x88).w(0x41).w(0x92).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Buch"
									c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0448)).w(0x15).w(0x1).w(0x64).w(0x17C).w(0x72).w(0x187).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Karte"
									c.s16(g_depthBands + 4, 0x3E7);
									c.callFar(22, 0x9482, Args().w(0x1).w(0x1BE).w(0x49).w(0x0).w(0xA8).w(0x9BE9).w(0x0)); // PlaceBackgroundObject
									if (!c.g8(g_flags + flag::BOOK_IN_CAVE)) {
										c.callFar(22, 0x7040, Args().w(0x36).w(0x87).w(0x0).w(0xAC).w(0x7EDA).w(0x14)); // PlaceAnim
									}
									if (!c.g8(g_flags + flag::MAP_IN_CAVE)) {
										c.callFar(22, 0x7040, Args().w(0x64).w(0x17B).w(0x0).w(0xAC).w(0x7F8B).w(0x15)); // PlaceAnim
									}
									c.callFar(4, 0x1F4A, Args().w(0x3)); // RoomLoop
								} else {
									if (c.g8(g_overviewPos) == 9) {
										c.callFar(5, 0x20CE, Args().w(0x861).w(0xA4FC)); // LoadMask
										if (c.g8(g_overviewFrom) != 10) {
											if (c.g8(g_overviewFrom) != 12) {
												if (c.g8(g_overviewFrom) == 15) {
													c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x8A).w(0x46).w(0x0).w(0x2F86).w(0x44).w(0x4).w(0x4).w(0x1).w(0x0)); // ObjectInit
													c.s8(g_autoWalkPending, 1);
													c.s16(g_autoWalkX, 0x6D);
													c.s16(g_autoWalkY, 0x60);
													c.callFar(22, 0x9482, Args().w(0x2).w(0x238).w(0x8F).w(0x0).w(0xA9).w(0x3FF1).w(0x0)); // PlaceBackgroundObject
												}
											} else {
												c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0xBC).w(0x65).w(0x0).w(0x2F86).w(0x55).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
												c.s8(g_autoWalkPending, 1);
												c.s16(g_autoWalkX, 0x98);
												c.s16(g_autoWalkY, 0x65);
												c.callFar(22, 0x9482, Args().w(0x2).w(0xBF).w(0x5A).w(0x0).w(0xA8).w(0xEEFD).w(0x0)); // PlaceBackgroundObject
											}
										} else {
											c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x36).w(0x5A).w(0x0).w(0x2F86).w(0x11).w(0x4).w(0x4).w(0x1).w(0x0)); // ObjectInit
											c.s8(g_autoWalkPending, 1);
											c.s16(g_autoWalkX, 0x4A);
											c.s16(g_autoWalkY, 0x5A);
											c.callFar(22, 0x9482, Args().w(0x2).w(0x10).w(0x31).w(0x0).w(0xA8).w(0xC151).w(0x0)); // PlaceBackgroundObject
										}
										c.s8(g_numWaypoints, 11);
										c.s16(g_waypoints, 0x56);
										c.s16(g_waypoints + 2, 0x5A);
										c.s16(g_waypoints + 4, 0x64);
										c.s16(g_waypoints + 6, 0x5D);
										c.s16(g_waypoints + 8, 0x65);
										c.s16(g_waypoints + 0xA, 0x5E);
										c.s16(g_waypoints + 0xC, 0x6B);
										c.s16(g_waypoints + 0xE, 0x62);
										c.s16(g_waypoints + 0x10, 0x6B);
										c.s16(g_waypoints + 0x12, 0x60);
										c.s16(g_waypoints + 0x14, 0x70);
										c.s16(g_waypoints + 0x16, 0x60);
										c.s16(g_waypoints + 0x18, 0x83);
										c.s16(g_waypoints + 0x1A, 0x63);
										c.s16(g_waypoints + 0x1C, 0x5B);
										c.s16(g_waypoints + 0x1E, 0x5D);
										c.s16(g_waypoints + 0x20, 0x7B);
										c.s16(g_waypoints + 0x22, 0x63);
										c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0441)).w(0x12).w(0x1).w(0x34).w(0x46).w(0x4B).w(0x64).w(0x1).w(0x36).w(0x5A).w(0x55)); // DefineHotspot " "
										c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0441)).w(0x13).w(0x1).w(0x66).w(0x43).w(0x7D).w(0x60).w(0x1).w(0x8A).w(0x46).w(0x11)); // DefineHotspot " "
										c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0441)).w(0x14).w(0x1).w(0x8B).w(0x54).w(0xAF).w(0x6F).w(0x1).w(0xBC).w(0x65).w(0x11)); // DefineHotspot " "
										c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0443)).w(0x15).w(0x1).w(0x37).w(0x88).w(0x41).w(0x92).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Buch"
										c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0448)).w(0x16).w(0x1).w(0x64).w(0x17C).w(0x72).w(0x187).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Karte"
										c.s16(g_depthBands, 0x3E7);
										c.s16(g_depthBands + 4, 0x5D);
										c.callFar(22, 0x9482, Args().w(0x1).w(0x3B).w(0x3E).w(0x0).w(0xA8).w(0xA7DF).w(0x0)); // PlaceBackgroundObject
										if (!c.g8(g_flags + flag::BOOK_IN_CAVE)) {
											c.callFar(22, 0x7040, Args().w(0x36).w(0x87).w(0x0).w(0xAC).w(0x7EDA).w(0x15)); // PlaceAnim
										}
										if (!c.g8(g_flags + flag::MAP_IN_CAVE)) {
											c.callFar(22, 0x7040, Args().w(0x64).w(0x17B).w(0x0).w(0xAC).w(0x7F8B).w(0x16)); // PlaceAnim
										}
										c.callFar(4, 0x1F4A, Args().w(0x5)); // RoomLoop
									} else {
										if (c.g8(g_overviewPos) == 10) {
											c.callFar(5, 0x20CE, Args().w(0x861).w(0xC4CC)); // LoadMask
											if (c.g8(g_overviewFrom) != 1) {
												if (c.g8(g_overviewFrom) == 9) {
													c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x4A).w(0x44).w(0x0).w(0x2F86).w(0x55).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
													c.s8(g_autoWalkPending, 1);
													c.s16(g_autoWalkX, 0x32);
													c.s16(g_autoWalkY, 0x44);
													c.callFar(22, 0x9482, Args().w(0x2).w(0x3B).w(0x3E).w(0x0).w(0xA8).w(0xA7DF).w(0x0)); // PlaceBackgroundObject
												}
											} else {
												c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x3).w(0x44).w(0x0).w(0x2F86).w(0x11).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
												c.s8(g_autoWalkPending, 1);
												c.s16(g_autoWalkX, 0x1C);
												c.s16(g_autoWalkY, 0x44);
												c.callFar(22, 0x9482, Args().w(0x2).w(0x32).w(0x1).w(0x0).w(0xA8).w(0x9ED).w(0x0)); // PlaceBackgroundObject
											}
											c.s8(g_numWaypoints, 2);
											c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0441)).w(0x12).w(0x1).w(0x2).w(0x2F).w(0x1A).w(0x4F).w(0x1).w(0x5).w(0x44).w(0x55)); // DefineHotspot " "
											c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0441)).w(0x13).w(0x1).w(0x37).w(0x2F).w(0x50).w(0x4F).w(0x1).w(0x49).w(0x44).w(0x11)); // DefineHotspot " "
											c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0443)).w(0x14).w(0x1).w(0x37).w(0x88).w(0x41).w(0x92).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Buch"
											c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0448)).w(0x15).w(0x1).w(0x64).w(0x17C).w(0x72).w(0x187).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Karte"
											c.s16(g_depthBands + 4, 0x3E7);
											c.callFar(22, 0x9482, Args().w(0x1).w(0x10).w(0x31).w(0x0).w(0xA8).w(0xC151).w(0x0)); // PlaceBackgroundObject
											if (!c.g8(g_flags + flag::BOOK_IN_CAVE)) {
												c.callFar(22, 0x7040, Args().w(0x36).w(0x87).w(0x0).w(0xAC).w(0x7EDA).w(0x14)); // PlaceAnim
											}
											if (!c.g8(g_flags + flag::MAP_IN_CAVE)) {
												c.callFar(22, 0x7040, Args().w(0x64).w(0x17B).w(0x0).w(0xAC).w(0x7F8B).w(0x15)); // PlaceAnim
											}
											c.callFar(4, 0x1F4A, Args().w(0x4)); // RoomLoop
										} else {
											if (c.g8(g_overviewPos) == 11) {
												c.callFar(5, 0x20CE, Args().w(0x861).w(0xE416)); // LoadMask
												if (c.g8(g_overviewFrom) == 3) {
													c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x74).w(0x8C).w(0x0).w(0x2F86).w(0x55).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
													c.s8(g_autoWalkPending, 1);
													c.s16(g_autoWalkX, 0x5A);
													c.s16(g_autoWalkY, 0x8C);
													c.callFar(22, 0x9482, Args().w(0x2).w(0x14A).w(0x8).w(0x0).w(0xA8).w(0x372F).w(0x0)); // PlaceBackgroundObject
												}
												c.s8(g_numWaypoints, 2);
												c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0441)).w(0x12).w(0x1).w(0x5B).w(0x7A).w(0x78).w(0x98).w(0x1).w(0x74).w(0x8C).w(0x11)); // DefineHotspot " "
												c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0443)).w(0x13).w(0x1).w(0x37).w(0x88).w(0x41).w(0x92).w(0x1).w(0x41).w(0x8C).w(0x11)); // DefineHotspot "Buch"
												c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x044E)).w(0x14).w(0x1).w(0x64).w(0x17C).w(0x72).w(0x187).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Landkarte"
												c.s16(g_depthBands + 4, 0x3E7);
												c.callFar(22, 0x9482, Args().w(0x1).w(0x27).w(0x67).w(0x0).w(0xA8).w(0xC9A5).w(0x0)); // PlaceBackgroundObject
												if (!c.g8(g_flags + flag::BOOK_IN_CAVE)) {
													c.callFar(22, 0x7040, Args().w(0x36).w(0x87).w(0x0).w(0xAC).w(0x7EDA).w(0x13)); // PlaceAnim
												}
												if (!c.g8(g_flags + flag::MAP_IN_CAVE)) {
													c.callFar(22, 0x7040, Args().w(0x64).w(0x17B).w(0x0).w(0xAC).w(0x7F8B).w(0x14)); // PlaceAnim
												}
												c.callFar(4, 0x1F4A, Args().w(0x3)); // RoomLoop
											} else {
												if (c.g8(g_overviewPos) == 12) {
													c.callFar(5, 0x20CE, Args().w(0x862).w(0x352)); // LoadMask
													if (c.g8(g_overviewFrom) != 9) {
														if (c.g8(g_overviewFrom) != 192) {
															if (c.g8(g_overviewFrom) == 13) {
																c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x105).w(0x79).w(0x0).w(0x2F86).w(0x55).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
																c.s8(g_autoWalkPending, 1);
																c.s16(g_autoWalkX, 0xF3);
																c.s16(g_autoWalkY, 0x79);
																c.callFar(22, 0x9482, Args().w(0x2).w(0x115).w(0x5C).w(0x0).w(0xA9).w(0xB2B).w(0x0)); // PlaceBackgroundObject
															}
														} else {
															c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0xC8).w(0xB0).w(0x0).w(0x2F86).w(0xFF88).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
															c.s8(g_autoWalkPending, 1);
															c.s16(g_autoWalkX, 0xDB);
															c.s16(g_autoWalkY, 0x9D);
															c.callFar(22, 0x9482, Args().w(0x2).w(0x4D).w(0xB2).w(0x0).w(0xA9).w(0xA999).w(0x0)); // PlaceBackgroundObject
														}
													} else {
														c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0xC5).w(0x79).w(0x0).w(0x2F86).w(0x11).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
														c.s8(g_autoWalkPending, 1);
														c.s16(g_autoWalkX, 0xD5);
														c.s16(g_autoWalkY, 0x79);
														c.callFar(22, 0x9482, Args().w(0x2).w(0x3B).w(0x3E).w(0x0).w(0xA8).w(0xA7DF).w(0x0)); // PlaceBackgroundObject
													}
													c.s8(g_numWaypoints, 7);
													c.s16(g_waypoints, 0xDB);
													c.s16(g_waypoints + 2, 0x9D);
													c.s16(g_waypoints + 0x10, 0xDF);
													c.s16(g_waypoints + 0x12, 0x79);
													c.s16(g_waypoints + 4, 0xE4);
													c.s16(g_waypoints + 6, 0x79);
													c.s16(g_waypoints + 8, 0xE4);
													c.s16(g_waypoints + 0xA, 0x9D);
													c.s16(g_waypoints + 0xC, 0xDF);
													c.s16(g_waypoints + 0xE, 0x9D);
													c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0441)).w(0x12).w(0x1).w(0xC9).w(0x61).w(0xDE).w(0x7B).w(0x1).w(0xC5).w(0x79).w(0x55)); // DefineHotspot " "
													c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0441)).w(0x13).w(0x1).w(0xED).w(0x61).w(0x102).w(0x7B).w(0x1).w(0x105).w(0x79).w(0x11)); // DefineHotspot " "
													c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0441)).w(0x14).w(0x1).w(0xD7).w(0x8E).w(0xE9).w(0xAF).w(0x1).w(0xC8).w(0xB0).w(0x44)); // DefineHotspot " "
													c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0443)).w(0x15).w(0x1).w(0x37).w(0x88).w(0x41).w(0x92).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Buch"
													c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x044E)).w(0x16).w(0x1).w(0x64).w(0x17C).w(0x72).w(0x187).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Landkarte"
													c.s16(g_depthBands + 4, 0x3E7);
													c.callFar(22, 0x9482, Args().w(0x1).w(0xBF).w(0x5A).w(0x0).w(0xA8).w(0xEEFD).w(0x0)); // PlaceBackgroundObject
													if (!c.g8(g_flags + flag::BOOK_IN_CAVE)) {
														c.callFar(22, 0x7040, Args().w(0x36).w(0x87).w(0x0).w(0xAC).w(0x7EDA).w(0x15)); // PlaceAnim
													}
													if (!c.g8(g_flags + flag::MAP_IN_CAVE)) {
														c.callFar(22, 0x7040, Args().w(0x64).w(0x17B).w(0x0).w(0xAC).w(0x7F8B).w(0x16)); // PlaceAnim
													}
													c.callFar(4, 0x1F4A, Args().w(0x5)); // RoomLoop
												} else {
													if (c.g8(g_overviewPos) == 13) {
														c.callFar(5, 0x20CE, Args().w(0x862).w(0x23CE)); // LoadMask
														if (c.g8(g_overviewFrom) != 12) {
															if (c.g8(g_overviewFrom) == 222) {
																c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x17C).w(0x81).w(0x0).w(0x2F86).w(0x55).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
																c.s8(g_autoWalkPending, 1);
																c.s16(g_autoWalkX, 0x169);
																c.s16(g_autoWalkY, 0x81);
																c.callFar(22, 0x9482, Args().w(0x2).w(0x1A0).w(0xF2).w(0x0).w(0xA9).w(0xFB93).w(0x0)); // PlaceBackgroundObject
															}
														} else {
															c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x110).w(0x7C).w(0x0).w(0x2F86).w(0x11).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
															c.s8(g_autoWalkPending, 1);
															c.s16(g_autoWalkX, 0x132);
															c.s16(g_autoWalkY, 0x7C);
															c.callFar(22, 0x9482, Args().w(0x2).w(0xBF).w(0x5A).w(0x0).w(0xA8).w(0xEEFD).w(0x0)); // PlaceBackgroundObject
														}
														c.s8(g_numWaypoints, 6);
														c.s16(g_waypoints, 0x14E);
														c.s16(g_waypoints + 2, 0x7A);
														c.s16(g_waypoints + 4, 0x14F);
														c.s16(g_waypoints + 6, 0x7C);
														c.s16(g_waypoints + 8, 0x153);
														c.s16(g_waypoints + 0xA, 0x80);
														c.s16(g_waypoints + 0xC, 0x159);
														c.s16(g_waypoints + 0xE, 0x7F);
														c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0441)).w(0x12).w(0x1).w(0x115).w(0x67).w(0x130).w(0x7E).w(0x1).w(0x110).w(0x7C).w(0x55)); // DefineHotspot " "
														c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0441)).w(0x13).w(0x1).w(0x163).w(0x6B).w(0x17E).w(0x82).w(0x1).w(0x17C).w(0x81).w(0x11)); // DefineHotspot " "
														c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0443)).w(0x14).w(0x1).w(0x37).w(0x88).w(0x41).w(0x92).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Buch"
														c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x044E)).w(0x15).w(0x1).w(0x64).w(0x17C).w(0x72).w(0x187).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Landkarte"
														c.s16(g_depthBands + 4, 0x3E7);
														c.callFar(22, 0x9482, Args().w(0x1).w(0x115).w(0x5C).w(0x0).w(0xA9).w(0xB2B).w(0x0)); // PlaceBackgroundObject
														if (!c.g8(g_flags + flag::BOOK_IN_CAVE)) {
															c.callFar(22, 0x7040, Args().w(0x36).w(0x87).w(0x0).w(0xAC).w(0x7EDA).w(0x14)); // PlaceAnim
														}
														if (!c.g8(g_flags + flag::MAP_IN_CAVE)) {
															c.callFar(22, 0x7040, Args().w(0x64).w(0x17B).w(0x0).w(0xAC).w(0x7F8B).w(0x15)); // PlaceAnim
														}
														c.callFar(4, 0x1F4A, Args().w(0x4)); // RoomLoop
													} else {
														if (c.g8(g_overviewPos) == 14) {
															c.callFar(5, 0x20CE, Args().w(0x862).w(0x4310)); // LoadMask
															if (c.g8(g_overviewFrom) != 6) {
																if (c.g8(g_overviewFrom) == 161) {
																	c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x19E).w(0x9F).w(0x0).w(0x2F86).w(0x11).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
																	c.s8(g_autoWalkPending, 1);
																	c.s16(g_autoWalkX, 0x1BD);
																	c.s16(g_autoWalkY, 0x9F);
																	c.callFar(22, 0x9482, Args().w(0x2).w(0x12B).w(0x89).w(0x0).w(0xA9).w(0x4CFB).w(0x0)); // PlaceBackgroundObject
																}
															} else {
																c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x222).w(0x77).w(0x0).w(0x2F86).w(0x44).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
																c.s8(g_autoWalkPending, 1);
																c.s16(g_autoWalkX, 0x20B);
																c.s16(g_autoWalkY, 0x8E);
																c.callFar(22, 0x9482, Args().w(0x2).w(0x23E).w(0x1B).w(0x0).w(0xA8).w(0x78C5).w(0x0)); // PlaceBackgroundObject
															}
															c.s8(g_numWaypoints, 3);
															c.s16(g_waypoints, 0x1FA);
															c.s16(g_waypoints + 2, 0x9F);
															c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0441)).w(0x12).w(0x1).w(0x1AC).w(0x89).w(0x1CB).w(0xAC).w(0x1).w(0x19E).w(0x9F).w(0x55)); // DefineHotspot " "
															c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0441)).w(0x13).w(0x1).w(0x203).w(0x71).w(0x223).w(0x90).w(0x1).w(0x222).w(0x77).w(0x11)); // DefineHotspot " "
															c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0443)).w(0x14).w(0x1).w(0x37).w(0x88).w(0x41).w(0x92).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Buch"
															c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x044E)).w(0x15).w(0x1).w(0x64).w(0x17C).w(0x72).w(0x187).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Landkarte"
															c.s16(g_depthBands + 4, 0x3E7);
															c.callFar(22, 0x9482, Args().w(0x1).w(0x1AC).w(0x75).w(0x0).w(0xA9).w(0x2091).w(0x0)); // PlaceBackgroundObject
															if (!c.g8(g_flags + flag::BOOK_IN_CAVE)) {
																c.callFar(22, 0x7040, Args().w(0x36).w(0x87).w(0x0).w(0xAC).w(0x7EDA).w(0x14)); // PlaceAnim
															}
															if (!c.g8(g_flags + flag::MAP_IN_CAVE)) {
																c.callFar(22, 0x7040, Args().w(0x64).w(0x17B).w(0x0).w(0xAC).w(0x7F8B).w(0x15)); // PlaceAnim
															}
															c.callFar(4, 0x1F4A, Args().w(0x4)); // RoomLoop
														} else {
															if (c.g8(g_overviewPos) == 15) {
																c.callFar(5, 0x20CE, Args().w(0x862).w(0x62DD)); // LoadMask
																if (c.g8(g_overviewFrom) != 9) {
																	if (c.g8(g_overviewFrom) == 162) {
																		c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x235).w(0xB4).w(0x0).w(0x2F86).w(0x11).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
																		c.s8(g_autoWalkPending, 1);
																		c.s16(g_autoWalkX, 0x248);
																		c.s16(g_autoWalkY, 0xB4);
																		c.callFar(22, 0x9482, Args().w(0x2).w(0x12B).w(0x89).w(0x0).w(0xA9).w(0x4CFB).w(0x0)); // PlaceBackgroundObject
																	}
																} else {
																	c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x262).w(0xA6).w(0x0).w(0x2F86).w(0x44).w(0x4).w(0x4).w(0x1).w(0x0)); // ObjectInit
																	c.s8(g_autoWalkPending, 1);
																	c.s16(g_autoWalkX, 0x256);
																	c.s16(g_autoWalkY, 0xB2);
																	c.callFar(22, 0x9482, Args().w(0x2).w(0x3B).w(0x3E).w(0x0).w(0xA8).w(0xA7DF).w(0x0)); // PlaceBackgroundObject
																}
																c.s8(g_numWaypoints, 3);
																c.s16(g_waypoints, 0x254);
																c.s16(g_waypoints + 2, 0xB4);
																c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0441)).w(0x12).w(0x1).w(0x238).w(0xAA).w(0x248).w(0xB7).w(0x1).w(0x235).w(0xB4).w(0x44)); // DefineHotspot " "
																c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0441)).w(0x13).w(0x1).w(0x252).w(0xA0).w(0x263).w(0xAB).w(0x1).w(0x262).w(0xA6).w(0x11)); // DefineHotspot " "
																c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x0443)).w(0x14).w(0x1).w(0x37).w(0x88).w(0x41).w(0x92).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Buch"
																c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x044E)).w(0x15).w(0x1).w(0x64).w(0x17C).w(0x72).w(0x187).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Landkarte"
																c.s16(g_depthBands, 0x3E7);
																c.s16(g_depthBands + 4, 0xB4);
																c.callFar(22, 0x9482, Args().w(0x1).w(0x238).w(0x8F).w(0x0).w(0xA9).w(0x3FF1).w(0x0)); // PlaceBackgroundObject
																if (!c.g8(g_flags + flag::BOOK_IN_CAVE)) {
																	c.callFar(22, 0x7040, Args().w(0x36).w(0x87).w(0x0).w(0xAC).w(0x7EDA).w(0x14)); // PlaceAnim
																}
																if (!c.g8(g_flags + flag::MAP_IN_CAVE)) {
																	c.callFar(22, 0x7040, Args().w(0x64).w(0x17B).w(0x0).w(0xAC).w(0x7F8B).w(0x15)); // PlaceAnim
																}
																c.callFar(4, 0x1F4A, Args().w(0x4)); // RoomLoop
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
	}
}

// procedure OverviewSetupB   (3:23E8), derived by tools/derive_setup.py
void OverviewSetupB(Ctx &c) {
	constexpr int SEG = 3;
	if (c.g8(g_overviewPos) == 161) {
		c.callFar(5, 0x20CE, Args().w(0x862).w(0x82EC)); // LoadMask
		if (c.g8(g_overviewFrom) == 14) {
			c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x19C).w(0xA1).w(0x0).w(0x2F86).w(0x44).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
			c.s8(g_autoWalkPending, 1);
			c.s16(g_autoWalkX, 0x188);
			c.s16(g_autoWalkY, 0xA1);
			c.callFar(22, 0x9482, Args().w(0x2).w(0x1AC).w(0x75).w(0x0).w(0xA9).w(0x2091).w(0x0)); // PlaceBackgroundObject
		}
		c.s8(g_numWaypoints, 2);
		c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D7)).w(0x12).w(0x1).w(0x188).w(0x8D).w(0x19D).w(0xA2).w(0x1).w(0x19C).w(0xA1).w(0x11)); // DefineHotspot " "
		c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D9)).w(0x13).w(0x1).w(0x37).w(0x88).w(0x41).w(0x92).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Buch"
		c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23DE)).w(0x14).w(0x1).w(0x64).w(0x17C).w(0x72).w(0x187).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Landkarte"
		c.s16(g_depthBands + 4, 0x3E7);
		c.callFar(22, 0x9482, Args().w(0x1).w(0x12B).w(0x89).w(0x0).w(0xA9).w(0x4CFB).w(0x0)); // PlaceBackgroundObject
		if (!c.g8(g_flags + flag::BOOK_IN_CAVE)) {
			c.callFar(22, 0x7040, Args().w(0x36).w(0x87).w(0x0).w(0xAC).w(0x7EDA).w(0x13)); // PlaceAnim
		}
		if (!c.g8(g_flags + flag::MAP_IN_CAVE)) {
			c.callFar(22, 0x7040, Args().w(0x64).w(0x17B).w(0x0).w(0xAC).w(0x7F8B).w(0x14)); // PlaceAnim
		}
		c.callFar(4, 0x1F4A, Args().w(0x3)); // RoomLoop
	} else {
		if (c.g8(g_overviewPos) == 162) {
			c.callFar(5, 0x20CE, Args().w(0x862).w(0xA204)); // LoadMask
			if (c.g8(g_overviewFrom) != 15) {
				if (c.g8(g_overviewFrom) == 17) {
					c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x122).w(0xBF).w(0x0).w(0x2F86).w(0x11).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
					c.s8(g_autoWalkPending, 1);
					c.s16(g_autoWalkX, 0x13F);
					c.s16(g_autoWalkY, 0xBF);
					c.callFar(22, 0x9482, Args().w(0x2).w(0x90).w(0x95).w(0x0).w(0xA9).w(0x8FF3).w(0x0)); // PlaceBackgroundObject
				}
			} else {
				c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x18D).w(0xBF).w(0x0).w(0x2F86).w(0x55).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
				c.s8(g_autoWalkPending, 1);
				c.s16(g_autoWalkX, 0x16E);
				c.s16(g_autoWalkY, 0xBF);
				c.callFar(22, 0x9482, Args().w(0x2).w(0x238).w(0x8F).w(0x0).w(0xA9).w(0x3FF1).w(0x0)); // PlaceBackgroundObject
			}
			c.s8(g_numWaypoints, 2);
			c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D7)).w(0x12).w(0x1).w(0x12C).w(0xA4).w(0x14C).w(0xBF).w(0x1).w(0x122).w(0xBF).w(0x55)); // DefineHotspot " "
			c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D7)).w(0x13).w(0x1).w(0x16F).w(0xA5).w(0x185).w(0xBF).w(0x1).w(0x18D).w(0xBF).w(0x11)); // DefineHotspot " "
			c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D9)).w(0x14).w(0x1).w(0x37).w(0x88).w(0x41).w(0x92).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Buch"
			c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23DE)).w(0x15).w(0x1).w(0x64).w(0x17C).w(0x72).w(0x187).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Landkarte"
			c.s16(g_depthBands + 4, 0x3E7);
			c.callFar(22, 0x9482, Args().w(0x1).w(0x12B).w(0x89).w(0x0).w(0xA9).w(0x4CFB).w(0x0)); // PlaceBackgroundObject
			if (!c.g8(g_flags + flag::BOOK_IN_CAVE)) {
				c.callFar(22, 0x7040, Args().w(0x36).w(0x87).w(0x0).w(0xAC).w(0x7EDA).w(0x14)); // PlaceAnim
			}
			if (!c.g8(g_flags + flag::MAP_IN_CAVE)) {
				c.callFar(22, 0x7040, Args().w(0x64).w(0x17B).w(0x0).w(0xAC).w(0x7F8B).w(0x15)); // PlaceAnim
			}
			c.callFar(4, 0x1F4A, Args().w(0x4)); // RoomLoop
		} else {
			if (c.g8(g_overviewPos) == 163) {
				c.callFar(5, 0x20CE, Args().w(0x862).w(0xC116)); // LoadMask
				if (c.g8(g_overviewFrom) != 191) {
					if (c.g8(g_overviewFrom) == 21) {
						c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x194).w(0xC6).w(0x0).w(0x2F86).w(0x11).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
						c.s8(g_autoWalkPending, 1);
						c.s16(g_autoWalkX, 0x184);
						c.s16(g_autoWalkY, 0xD8);
						c.callFar(22, 0x9482, Args().w(0x2).w(0x226).w(0xD6).w(0x0).w(0xA9).w(0xEB5F).w(0x0)); // PlaceBackgroundObject
					}
				} else {
					c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x120).w(0xD8).w(0x0).w(0x2F86).w(0x11).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
					c.s8(g_autoWalkPending, 1);
					c.s16(g_autoWalkX, 0x13B);
					c.s16(g_autoWalkY, 0xD8);
					c.callFar(22, 0x9482, Args().w(0x2).w(0x4D).w(0xB2).w(0x0).w(0xA9).w(0xA999).w(0x0)); // PlaceBackgroundObject
				}
				c.s8(g_numWaypoints, 3);
				c.s16(g_waypoints, 0x184);
				c.s16(g_waypoints + 2, 0xD6);
				c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D7)).w(0x12).w(0x1).w(0x124).w(0xC2).w(0x13A).w(0xD8).w(0x1).w(0x120).w(0xD8).w(0x11)); // DefineHotspot " "
				c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D7)).w(0x13).w(0x1).w(0x185).w(0xC0).w(0x19C).w(0xD8).w(0x1).w(0x194).w(0xC6).w(0x55)); // DefineHotspot " "
				c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D9)).w(0x14).w(0x1).w(0x37).w(0x88).w(0x41).w(0x92).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Buch"
				c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23DE)).w(0x15).w(0x1).w(0x64).w(0x17C).w(0x72).w(0x187).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Landkarte"
				c.s16(g_depthBands + 4, 0x3E7);
				c.callFar(22, 0x9482, Args().w(0x1).w(0x12B).w(0x89).w(0x0).w(0xA9).w(0x4CFB).w(0x0)); // PlaceBackgroundObject
				if (!c.g8(g_flags + flag::BOOK_IN_CAVE)) {
					c.callFar(22, 0x7040, Args().w(0x36).w(0x87).w(0x0).w(0xAC).w(0x7EDA).w(0x14)); // PlaceAnim
				}
				if (!c.g8(g_flags + flag::MAP_IN_CAVE)) {
					c.callFar(22, 0x7040, Args().w(0x64).w(0x17B).w(0x0).w(0xAC).w(0x7F8B).w(0x15)); // PlaceAnim
				}
				c.callFar(4, 0x1F4A, Args().w(0x4)); // RoomLoop
			} else {
				if (c.g8(g_overviewPos) == 164) {
					c.callFar(5, 0x20CE, Args().w(0x862).w(0xE10C)); // LoadMask
					if (c.g8(g_overviewFrom) != 26) {
						if (c.g8(g_overviewFrom) == 29) {
							c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x1BE).w(0xEB).w(0x0).w(0x2F86).w(0x11).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
							c.s8(g_autoWalkPending, 1);
							c.s16(g_autoWalkX, 0x17F);
							c.s16(g_autoWalkY, 0xEB);
							c.callFar(22, 0x9482, Args().w(0x2).w(0x22D).w(0x106).w(0x0).w(0xAA).w(0x85E3).w(0x0)); // PlaceBackgroundObject
						}
					} else {
						c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x125).w(0xEB).w(0x0).w(0x2F86).w(0x11).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
						c.s8(g_autoWalkPending, 1);
						c.s16(g_autoWalkX, 0x14C);
						c.s16(g_autoWalkY, 0xEB);
						c.callFar(22, 0x9482, Args().w(0x2).w(0xAB).w(0x105).w(0x0).w(0xAA).w(0x37E9).w(0x0)); // PlaceBackgroundObject
					}
					c.s8(g_numWaypoints, 2);
					c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D7)).w(0x12).w(0x1).w(0x126).w(0xD9).w(0x14E).w(0xEF).w(0x1).w(0x125).w(0xEB).w(0x11)); // DefineHotspot " "
					c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D7)).w(0x13).w(0x1).w(0x17B).w(0xD9).w(0x1AD).w(0xEE).w(0x1).w(0x1BE).w(0xEB).w(0x55)); // DefineHotspot " "
					c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D9)).w(0x14).w(0x1).w(0x37).w(0x88).w(0x41).w(0x92).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Buch"
					c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23DE)).w(0x15).w(0x1).w(0x64).w(0x17C).w(0x72).w(0x187).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Landkarte"
					c.s16(g_depthBands + 4, 0x3E7);
					c.callFar(22, 0x9482, Args().w(0x1).w(0x12B).w(0x89).w(0x0).w(0xA9).w(0x4CFB).w(0x0)); // PlaceBackgroundObject
					if (!c.g8(g_flags + flag::BOOK_IN_CAVE)) {
						c.callFar(22, 0x7040, Args().w(0x36).w(0x87).w(0x0).w(0xAC).w(0x7EDA).w(0x14)); // PlaceAnim
					}
					if (!c.g8(g_flags + flag::MAP_IN_CAVE)) {
						c.callFar(22, 0x7040, Args().w(0x64).w(0x17B).w(0x0).w(0xAC).w(0x7F8B).w(0x15)); // PlaceAnim
					}
					c.callFar(4, 0x1F4A, Args().w(0x4)); // RoomLoop
				} else {
					if (c.g8(g_overviewPos) == 17) {
						c.callFar(5, 0x20CE, Args().w(0x863).w(0x88)); // LoadMask
						if (c.g8(g_overviewFrom) != 162) {
							if (c.g8(g_overviewFrom) == 18) {
								c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x8A).w(0xAF).w(0x0).w(0x2F86).w(0x11).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
								c.s8(g_autoWalkPending, 1);
								c.s16(g_autoWalkX, 0x99);
								c.s16(g_autoWalkY, 0xAF);
								c.callFar(22, 0x9482, Args().w(0x2).w(0xC).w(0x9F).w(0x0).w(0xA9).w(0x9999).w(0x0)); // PlaceBackgroundObject
							}
						} else {
							c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0xC4).w(0xAF).w(0x0).w(0x2F86).w(0x55).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
							c.s8(g_autoWalkPending, 1);
							c.s16(g_autoWalkX, 0xB6);
							c.s16(g_autoWalkY, 0xAF);
							c.callFar(22, 0x9482, Args().w(0x2).w(0x12B).w(0x89).w(0x0).w(0xA9).w(0x4CFB).w(0x0)); // PlaceBackgroundObject
						}
						c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D7)).w(0x12).w(0x1).w(0x88).w(0xA1).w(0x98).w(0xB0).w(0x1).w(0x8A).w(0xAF).w(0x55)); // DefineHotspot " "
						c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D7)).w(0x13).w(0x1).w(0xB7).w(0xA1).w(0xC6).w(0xB0).w(0x1).w(0xC4).w(0xAF).w(0x11)); // DefineHotspot " "
						c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D9)).w(0x14).w(0x1).w(0x37).w(0x88).w(0x41).w(0x92).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Buch"
						c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23DE)).w(0x15).w(0x1).w(0x64).w(0x17C).w(0x72).w(0x187).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Landkarte"
						c.s16(g_depthBands + 4, 0x3E7);
						c.callFar(22, 0x9482, Args().w(0x1).w(0x90).w(0x95).w(0x0).w(0xA9).w(0x8FF3).w(0x0)); // PlaceBackgroundObject
						if (!c.g8(g_flags + flag::BOOK_IN_CAVE)) {
							c.callFar(22, 0x7040, Args().w(0x36).w(0x87).w(0x0).w(0xAC).w(0x7EDA).w(0x14)); // PlaceAnim
						}
						if (!c.g8(g_flags + flag::MAP_IN_CAVE)) {
							c.callFar(22, 0x7040, Args().w(0x64).w(0x17B).w(0x0).w(0xAC).w(0x7F8B).w(0x15)); // PlaceAnim
						}
						c.callFar(4, 0x1F4A, Args().w(0x4)); // RoomLoop
					} else {
						if (c.g8(g_overviewPos) == 18) {
							c.callFar(5, 0x20CE, Args().w(0x863).w(0x1FAE)); // LoadMask
							if (c.g8(g_overviewFrom) != 17) {
								if (c.g8(g_overviewFrom) == 191) {
									c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x9).w(0xB7).w(0x0).w(0x2F86).w(0x55).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
									c.s8(g_autoWalkPending, 1);
									c.s16(g_autoWalkX, 0x16);
									c.s16(g_autoWalkY, 0xB7);
									c.callFar(22, 0x9482, Args().w(0x2).w(0x4D).w(0xB2).w(0x0).w(0xA9).w(0xA999).w(0x0)); // PlaceBackgroundObject
								}
							} else {
								c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x4D).w(0xB7).w(0x0).w(0x2F86).w(0x55).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
								c.s8(g_autoWalkPending, 1);
								c.s16(g_autoWalkX, 0x3A);
								c.s16(g_autoWalkY, 0xB7);
								c.callFar(22, 0x9482, Args().w(0x2).w(0x90).w(0x95).w(0x0).w(0xA9).w(0x8FF3).w(0x0)); // PlaceBackgroundObject
							}
							c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D7)).w(0x12).w(0x1).w(0x8).w(0xA6).w(0x17).w(0xB7).w(0x1).w(0x9).w(0xB7).w(0x55)); // DefineHotspot " "
							c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D7)).w(0x13).w(0x1).w(0x3A).w(0xA6).w(0x4B).w(0xB7).w(0x1).w(0x4D).w(0xB7).w(0x11)); // DefineHotspot " "
							c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D9)).w(0x14).w(0x1).w(0x37).w(0x88).w(0x41).w(0x92).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Buch"
							c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23DE)).w(0x15).w(0x1).w(0x64).w(0x17C).w(0x72).w(0x187).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Landkarte"
							c.s16(g_depthBands + 4, 0x3E7);
							c.callFar(22, 0x9482, Args().w(0x1).w(0xC).w(0x9F).w(0x0).w(0xA9).w(0x9999).w(0x0)); // PlaceBackgroundObject
							if (!c.g8(g_flags + flag::BOOK_IN_CAVE)) {
								c.callFar(22, 0x7040, Args().w(0x36).w(0x87).w(0x0).w(0xAC).w(0x7EDA).w(0x14)); // PlaceAnim
							}
							if (!c.g8(g_flags + flag::MAP_IN_CAVE)) {
								c.callFar(22, 0x7040, Args().w(0x64).w(0x17B).w(0x0).w(0xAC).w(0x7F8B).w(0x15)); // PlaceAnim
							}
							c.callFar(4, 0x1F4A, Args().w(0x4)); // RoomLoop
						} else {
							if (c.g8(g_overviewPos) == 191) {
								c.callFar(5, 0x20CE, Args().w(0x863).w(0x3F22)); // LoadMask
								if (c.g8(g_overviewFrom) != 18) {
									if (c.g8(g_overviewFrom) == 163) {
										c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0xB1).w(0xD4).w(0x0).w(0x2F86).w(0x55).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
										c.s8(g_autoWalkPending, 1);
										c.s16(g_autoWalkX, 0xA6);
										c.s16(g_autoWalkY, 0xD4);
										c.callFar(22, 0x9482, Args().w(0x2).w(0x12B).w(0x89).w(0x0).w(0xA9).w(0x4CFB).w(0x0)); // PlaceBackgroundObject
									}
								} else {
									c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x5A).w(0xCD).w(0x0).w(0x2F86).w(0x11).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
									c.s8(g_autoWalkPending, 1);
									c.s16(g_autoWalkX, 0x76);
									c.s16(g_autoWalkY, 0xCD);
									c.callFar(22, 0x9482, Args().w(0x2).w(0xC).w(0x9F).w(0x0).w(0xA9).w(0x9999).w(0x0)); // PlaceBackgroundObject
								}
								c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D7)).w(0x12).w(0x1).w(0x5E).w(0xC0).w(0x72).w(0xCF).w(0x1).w(0x5A).w(0xCD).w(0x55)); // DefineHotspot " "
								c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D7)).w(0x13).w(0x1).w(0x9B).w(0xB8).w(0xC0).w(0xD4).w(0x1).w(0xB1).w(0xD4).w(0x11)); // DefineHotspot " "
								c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D9)).w(0x14).w(0x1).w(0x37).w(0x88).w(0x41).w(0x92).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Buch"
								c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23DE)).w(0x15).w(0x1).w(0x64).w(0x17C).w(0x72).w(0x187).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Landkarte"
								c.s8(g_numWaypoints, 8);
								c.s16(g_waypoints, 0x7F);
								c.s16(g_waypoints + 2, 0xCD);
								c.s16(g_waypoints + 4, 0x82);
								c.s16(g_waypoints + 6, 0xD0);
								c.s16(g_waypoints + 8, 0x8E);
								c.s16(g_waypoints + 0xA, 0xD0);
								c.s16(g_waypoints + 0xC, 0x90);
								c.s16(g_waypoints + 0xE, 0xD2);
								c.s16(g_waypoints + 0x10, 0x9E);
								c.s16(g_waypoints + 0x12, 0xD2);
								c.s16(g_waypoints + 0x14, 0xA0);
								c.s16(g_waypoints + 0x16, 0xD4);
								c.s16(g_depthBands + 4, 0x3E7);
								c.callFar(22, 0x9482, Args().w(0x1).w(0x4D).w(0xB2).w(0x0).w(0xA9).w(0xA999).w(0x0)); // PlaceBackgroundObject
								if (!c.g8(g_flags + flag::BOOK_IN_CAVE)) {
									c.callFar(22, 0x7040, Args().w(0x36).w(0x87).w(0x0).w(0xAC).w(0x7EDA).w(0x14)); // PlaceAnim
								}
								if (!c.g8(g_flags + flag::MAP_IN_CAVE)) {
									c.callFar(22, 0x7040, Args().w(0x64).w(0x17B).w(0x0).w(0xAC).w(0x7F8B).w(0x15)); // PlaceAnim
								}
								c.callFar(4, 0x1F4A, Args().w(0x4)); // RoomLoop
							} else {
								if (c.g8(g_overviewPos) == 192) {
									c.callFar(5, 0x20CE, Args().w(0x863).w(0x5EB0)); // LoadMask
									if (c.g8(g_overviewFrom) != 12) {
										if (c.g8(g_overviewFrom) != 24) {
											if (c.g8(g_overviewFrom) == 25) {
												c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x4A).w(0xF4).w(0x0).w(0x2F86).w(0x11).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
												c.s8(g_autoWalkPending, 1);
												c.s16(g_autoWalkX, 0x63);
												c.s16(g_autoWalkY, 0xF4);
												c.callFar(22, 0x9482, Args().w(0x2).w(0x11).w(0xEB).w(0x0).w(0xAA).w(0x26C7).w(0x0)); // PlaceBackgroundObject
											}
										} else {
											c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0xC0).w(0xF9).w(0x0).w(0x2F86).w(0x55).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
											c.s8(g_autoWalkPending, 1);
											c.s16(g_autoWalkX, 0xAA);
											c.s16(g_autoWalkY, 0xF9);
											c.callFar(22, 0x9482, Args().w(0x2).w(0xBC).w(0xE9).w(0x0).w(0xAA).w(0x1E3D).w(0x0)); // PlaceBackgroundObject
										}
									} else {
										c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0xB5).w(0xDE).w(0x0).w(0x2F86).w(0x44).w(0x4).w(0x4).w(0x1).w(0x0)); // ObjectInit
										c.s8(g_autoWalkPending, 1);
										c.s16(g_autoWalkX, 0x9A);
										c.s16(g_autoWalkY, 0xF9);
										c.callFar(22, 0x9482, Args().w(0x2).w(0xBF).w(0x5A).w(0x0).w(0xA8).w(0xEEFD).w(0x0)); // PlaceBackgroundObject
									}
									c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D7)).w(0x12).w(0x1).w(0x56).w(0xE4).w(0x69).w(0xF5).w(0x1).w(0x4A).w(0xF4).w(0x55)); // DefineHotspot " "
									c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D7)).w(0x13).w(0x1).w(0x8E).w(0xE2).w(0xA3).w(0xF7).w(0x1).w(0xB5).w(0xDE).w(0xFF88)); // DefineHotspot " "
									c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D7)).w(0x14).w(0x1).w(0xAB).w(0xE8).w(0xC2).w(0xFA).w(0x1).w(0xC0).w(0xF9).w(0x11)); // DefineHotspot " "
									c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D9)).w(0x15).w(0x1).w(0x37).w(0x88).w(0x41).w(0x92).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Buch"
									c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23DE)).w(0x16).w(0x1).w(0x64).w(0x17C).w(0x72).w(0x187).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Landkarte"
									c.s8(g_numWaypoints, 5);
									c.s16(g_waypoints, 0x74);
									c.s16(g_waypoints + 2, 0xF4);
									c.s16(g_waypoints + 4, 0x78);
									c.s16(g_waypoints + 6, 0xF8);
									c.s16(g_waypoints + 8, 0x9B);
									c.s16(g_waypoints + 0xA, 0xF8);
									c.s16(g_depthBands, 0x3E7);
									c.s16(g_depthBands + 4, 0xF7);
									c.callFar(22, 0x9482, Args().w(0x1).w(0x4D).w(0xB2).w(0x0).w(0xA9).w(0xA999).w(0x0)); // PlaceBackgroundObject
									if (!c.g8(g_flags + flag::BOOK_IN_CAVE)) {
										c.callFar(22, 0x7040, Args().w(0x36).w(0x87).w(0x0).w(0xAC).w(0x7EDA).w(0x15)); // PlaceAnim
									}
									if (!c.g8(g_flags + flag::MAP_IN_CAVE)) {
										c.callFar(22, 0x7040, Args().w(0x64).w(0x17B).w(0x0).w(0xAC).w(0x7F8B).w(0x16)); // PlaceAnim
									}
									c.callFar(4, 0x1F4A, Args().w(0x5)); // RoomLoop
								} else {
									if (c.g8(g_overviewPos) == 20) {
										c.callFar(5, 0x20CE, Args().w(0x863).w(0x7F2B)); // LoadMask
										if (c.g8(g_overviewFrom) != 7) {
											if (c.g8(g_overviewFrom) == 221) {
												c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x1F6).w(0xED).w(0x0).w(0x2F86).w(0x11).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
												c.s8(g_autoWalkPending, 1);
												c.s16(g_autoWalkX, 0x201);
												c.s16(g_autoWalkY, 0xED);
												c.callFar(22, 0x9482, Args().w(0x2).w(0x1A0).w(0xF2).w(0x0).w(0xA9).w(0xFB93).w(0x0)); // PlaceBackgroundObject
											}
										} else {
											c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x23D).w(0xBD).w(0x0).w(0x2F86).w(0x44).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
											c.s8(g_autoWalkPending, 1);
											c.s16(g_autoWalkX, 0x232);
											c.s16(g_autoWalkY, 0xC8);
											c.callFar(22, 0x9482, Args().w(0x2).w(0x1FF).w(0x49).w(0x0).w(0xA8).w(0x8FDB).w(0x0)); // PlaceBackgroundObject
										}
										c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D7)).w(0x12).w(0x1).w(0x1F4).w(0xDF).w(0x206).w(0xEE).w(0x1).w(0x1F6).w(0xED).w(0x55)); // DefineHotspot " "
										c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D7)).w(0x13).w(0x1).w(0x230).w(0xB4).w(0x242).w(0xC7).w(0x1).w(0x23D).w(0xBD).w(0xFF88)); // DefineHotspot " "
										c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D9)).w(0x14).w(0x1).w(0x37).w(0x88).w(0x41).w(0x92).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Buch"
										c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23DE)).w(0x15).w(0x1).w(0x64).w(0x17C).w(0x72).w(0x187).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Landkarte"
										c.s8(g_numWaypoints, 9);
										c.s16(g_waypoints, 0x208);
										c.s16(g_waypoints + 2, 0xED);
										c.s16(g_waypoints + 4, 0x210);
										c.s16(g_waypoints + 6, 0xE5);
										c.s16(g_waypoints + 8, 0x214);
										c.s16(g_waypoints + 0xA, 0xE5);
										c.s16(g_waypoints + 0xC, 0x21B);
										c.s16(g_waypoints + 0xE, 0xDE);
										c.s16(g_waypoints + 0x10, 0x21F);
										c.s16(g_waypoints + 0x12, 0xDE);
										c.s16(g_waypoints + 0x14, 0x227);
										c.s16(g_waypoints + 0x16, 0xD6);
										c.s16(g_waypoints + 0x18, 0x227);
										c.s16(g_waypoints + 0x1A, 0xD3);
										c.s16(g_depthBands + 4, 0x3E7);
										c.callFar(22, 0x9482, Args().w(0x1).w(0x1F9).w(0xB2).w(0x0).w(0xA9).w(0xD791).w(0x0)); // PlaceBackgroundObject
										if (!c.g8(g_flags + flag::BOOK_IN_CAVE)) {
											c.callFar(22, 0x7040, Args().w(0x36).w(0x87).w(0x0).w(0xAC).w(0x7EDA).w(0x14)); // PlaceAnim
										}
										if (!c.g8(g_flags + flag::MAP_IN_CAVE)) {
											c.callFar(22, 0x7040, Args().w(0x64).w(0x17B).w(0x0).w(0xAC).w(0x7F8B).w(0x15)); // PlaceAnim
										}
										c.callFar(4, 0x1F4A, Args().w(0x4)); // RoomLoop
									} else {
										if (c.g8(g_overviewPos) == 21) {
											c.callFar(5, 0x20CE, Args().w(0x863).w(0x9EAB)); // LoadMask
											if (c.g8(g_overviewFrom) != 163) {
												if (c.g8(g_overviewFrom) == 28) {
													c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x223).w(0x100).w(0x0).w(0x2F86).w(0x11).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
													c.s8(g_autoWalkPending, 1);
													c.s16(g_autoWalkX, 0x237);
													c.s16(g_autoWalkY, 0x100);
													c.callFar(22, 0x9482, Args().w(0x2).w(0x16A).w(0x11C).w(0x0).w(0xAA).w(0x5027).w(0x0)); // PlaceBackgroundObject
												}
											} else {
												c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x225).w(0xDC).w(0x0).w(0x2F86).w(0x22).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
												c.s8(g_autoWalkPending, 1);
												c.s16(g_autoWalkX, 0x233);
												c.s16(g_autoWalkY, 0xEA);
												c.callFar(22, 0x9482, Args().w(0x2).w(0x12B).w(0x89).w(0x0).w(0xA9).w(0x4CFB).w(0x0)); // PlaceBackgroundObject
											}
											c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D7)).w(0x12).w(0x1).w(0x222).w(0xD5).w(0x239).w(0xED).w(0x1).w(0x225).w(0xDC).w(0x55)); // DefineHotspot " "
											c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D7)).w(0x13).w(0x1).w(0x222).w(0xF7).w(0x240).w(0x10A).w(0x1).w(0x223).w(0x100).w(0x55)); // DefineHotspot " "
											c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D9)).w(0x14).w(0x1).w(0x37).w(0x88).w(0x41).w(0x92).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Buch"
											c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23DE)).w(0x15).w(0x1).w(0x64).w(0x17C).w(0x72).w(0x187).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Landkarte"
											c.s8(g_numWaypoints, 4);
											c.s16(g_waypoints, 0x236);
											c.s16(g_waypoints + 2, 0xED);
											c.s16(g_waypoints + 4, 0x241);
											c.s16(g_waypoints + 6, 0xFC);
											c.s16(g_depthBands + 4, 0x3E7);
											c.callFar(22, 0x9482, Args().w(0x1).w(0x226).w(0xD6).w(0x0).w(0xA9).w(0xEB5F).w(0x0)); // PlaceBackgroundObject
											if (!c.g8(g_flags + flag::BOOK_IN_CAVE)) {
												c.callFar(22, 0x7040, Args().w(0x36).w(0x87).w(0x0).w(0xAC).w(0x7EDA).w(0x14)); // PlaceAnim
											}
											if (!c.g8(g_flags + flag::MAP_IN_CAVE)) {
												c.callFar(22, 0x7040, Args().w(0x64).w(0x17B).w(0x0).w(0xAC).w(0x7F8B).w(0x15)); // PlaceAnim
											}
											c.callFar(4, 0x1F4A, Args().w(0x4)); // RoomLoop
										} else {
											if (c.g8(g_overviewPos) == 221) {
												c.callFar(5, 0x20CE, Args().w(0x863).w(0xBEFE)); // LoadMask
												if (c.g8(g_overviewFrom) != 20) {
													if (c.g8(g_overviewFrom) == 23) {
														c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x19F).w(0x10C).w(0x0).w(0x2F86).w(0x11).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
														c.s8(g_autoWalkPending, 1);
														c.s16(g_autoWalkX, 0x1AD);
														c.s16(g_autoWalkY, 0x10C);
														c.callFar(22, 0x9482, Args().w(0x2).w(0x111).w(0xF2).w(0x0).w(0xAA).w(0x767).w(0x0)); // PlaceBackgroundObject
													}
												} else {
													c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x1D1).w(0x10C).w(0x0).w(0x2F86).w(0x55).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
													c.s8(g_autoWalkPending, 1);
													c.s16(g_autoWalkX, 0x1BE);
													c.s16(g_autoWalkY, 0x10C);
													c.callFar(22, 0x9482, Args().w(0x2).w(0x1F9).w(0xB2).w(0x0).w(0xA9).w(0xD791).w(0x0)); // PlaceBackgroundObject
												}
												c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D7)).w(0x12).w(0x1).w(0x19E).w(0xFB).w(0x1AD).w(0x10D).w(0x1).w(0x19F).w(0x10C).w(0x55)); // DefineHotspot " "
												c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D7)).w(0x13).w(0x1).w(0x1BD).w(0xFB).w(0x1CC).w(0x10D).w(0x1).w(0x1D1).w(0x10C).w(0x11)); // DefineHotspot " "
												c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D9)).w(0x14).w(0x1).w(0x37).w(0x88).w(0x41).w(0x92).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Buch"
												c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23DE)).w(0x15).w(0x1).w(0x64).w(0x17C).w(0x72).w(0x187).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Landkarte"
												c.s8(g_numWaypoints, 2);
												c.s16(g_depthBands + 4, 0x3E7);
												c.callFar(22, 0x9482, Args().w(0x1).w(0x1A0).w(0xF2).w(0x0).w(0xA9).w(0xFB93).w(0x0)); // PlaceBackgroundObject
												if (!c.g8(g_flags + flag::BOOK_IN_CAVE)) {
													c.callFar(22, 0x7040, Args().w(0x36).w(0x87).w(0x0).w(0xAC).w(0x7EDA).w(0x14)); // PlaceAnim
												}
												if (!c.g8(g_flags + flag::MAP_IN_CAVE)) {
													c.callFar(22, 0x7040, Args().w(0x64).w(0x17B).w(0x0).w(0xAC).w(0x7F8B).w(0x15)); // PlaceAnim
												}
												c.callFar(4, 0x1F4A, Args().w(0x4)); // RoomLoop
											} else {
												if (c.g8(g_overviewPos) == 222) {
													c.callFar(5, 0x20CE, Args().w(0x863).w(0xDE7A)); // LoadMask
													if (c.g8(g_overviewFrom) == 13) {
														c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x1C9).w(0x120).w(0x0).w(0x2F86).w(0x55).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
														c.s8(g_autoWalkPending, 1);
														c.s16(g_autoWalkX, 0x1BE);
														c.s16(g_autoWalkY, 0x120);
														c.callFar(22, 0x9482, Args().w(0x2).w(0x115).w(0x5C).w(0x0).w(0xA9).w(0xB2B).w(0x0)); // PlaceBackgroundObject
													}
													c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D7)).w(0x12).w(0x1).w(0x1BE).w(0x111).w(0x1CC).w(0x120).w(0x1).w(0x1C9).w(0x120).w(0x11)); // DefineHotspot " "
													c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D9)).w(0x13).w(0x1).w(0x37).w(0x88).w(0x41).w(0x92).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Buch"
													c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23DE)).w(0x14).w(0x1).w(0x64).w(0x17C).w(0x72).w(0x187).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Landkarte"
													c.s8(g_numWaypoints, 2);
													c.s16(g_depthBands + 4, 0x3E7);
													c.callFar(22, 0x9482, Args().w(0x1).w(0x1A0).w(0xF2).w(0x0).w(0xA9).w(0xFB93).w(0x0)); // PlaceBackgroundObject
													if (!c.g8(g_flags + flag::BOOK_IN_CAVE)) {
														c.callFar(22, 0x7040, Args().w(0x36).w(0x87).w(0x0).w(0xAC).w(0x7EDA).w(0x13)); // PlaceAnim
													}
													if (!c.g8(g_flags + flag::MAP_IN_CAVE)) {
														c.callFar(22, 0x7040, Args().w(0x64).w(0x17B).w(0x0).w(0xAC).w(0x7F8B).w(0x14)); // PlaceAnim
													}
													c.callFar(4, 0x1F4A, Args().w(0x3)); // RoomLoop
												} else {
													if (c.g8(g_overviewPos) == 23) {
														c.callFar(5, 0x20CE, Args().w(0x863).w(0xFE2C)); // LoadMask
														if (c.g8(g_overviewFrom) != 221) {
															if (c.g8(g_overviewFrom) == 24) {
																c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x10B).w(0x108).w(0x0).w(0x2F86).w(0x11).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
																c.s8(g_autoWalkPending, 1);
																c.s16(g_autoWalkX, 0x11D);
																c.s16(g_autoWalkY, 0x108);
																c.callFar(22, 0x9482, Args().w(0x2).w(0xBC).w(0xE9).w(0x0).w(0xAA).w(0x1E3D).w(0x0)); // PlaceBackgroundObject
															}
														} else {
															c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x187).w(0x115).w(0x0).w(0x2F86).w(0x55).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
															c.s8(g_autoWalkPending, 1);
															c.s16(g_autoWalkX, 0x17B);
															c.s16(g_autoWalkY, 0x115);
															c.callFar(22, 0x9482, Args().w(0x2).w(0x1A0).w(0xF2).w(0x0).w(0xA9).w(0xFB93).w(0x0)); // PlaceBackgroundObject
														}
														c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D7)).w(0x12).w(0x1).w(0x10E).w(0xF7).w(0x121).w(0x109).w(0x1).w(0x10B).w(0x108).w(0x55)); // DefineHotspot " "
														c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D7)).w(0x13).w(0x1).w(0x172).w(0x104).w(0x188).w(0x116).w(0x1).w(0x187).w(0x115).w(0x11)); // DefineHotspot " "
														c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D9)).w(0x14).w(0x1).w(0x37).w(0x88).w(0x41).w(0x92).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Buch"
														c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23DE)).w(0x15).w(0x1).w(0x64).w(0x17C).w(0x72).w(0x187).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Landkarte"
														c.s8(g_numWaypoints, 12);
														c.s16(g_waypoints, 0x134);
														c.s16(g_waypoints + 2, 0x108);
														c.s16(g_waypoints + 4, 0x138);
														c.s16(g_waypoints + 6, 0x10C);
														c.s16(g_waypoints + 8, 0x148);
														c.s16(g_waypoints + 0xA, 0x10C);
														c.s16(g_waypoints + 0xC, 0x149);
														c.s16(g_waypoints + 0xE, 0x10D);
														c.s16(g_waypoints + 0x10, 0x151);
														c.s16(g_waypoints + 0x12, 0x10D);
														c.s16(g_waypoints + 0x14, 0x154);
														c.s16(g_waypoints + 0x16, 0x110);
														c.s16(g_waypoints + 0x18, 0x163);
														c.s16(g_waypoints + 0x1A, 0x110);
														c.s16(g_waypoints + 0x1C, 0x165);
														c.s16(g_waypoints + 0x1E, 0x112);
														c.s16(g_waypoints + 0x20, 0x16F);
														c.s16(g_waypoints + 0x22, 0x112);
														c.s16(g_waypoints + 0x24, 0x172);
														c.s16(g_waypoints + 0x26, 0x115);
														c.s16(g_depthBands + 4, 0x3E7);
														c.callFar(22, 0x9482, Args().w(0x1).w(0x111).w(0xF2).w(0x0).w(0xAA).w(0x767).w(0x0)); // PlaceBackgroundObject
														if (!c.g8(g_flags + flag::BOOK_IN_CAVE)) {
															c.callFar(22, 0x7040, Args().w(0x36).w(0x87).w(0x0).w(0xAC).w(0x7EDA).w(0x14)); // PlaceAnim
														}
														if (!c.g8(g_flags + flag::MAP_IN_CAVE)) {
															c.callFar(22, 0x7040, Args().w(0x64).w(0x17B).w(0x0).w(0xAC).w(0x7F8B).w(0x15)); // PlaceAnim
														}
														c.callFar(4, 0x1F4A, Args().w(0x4)); // RoomLoop
													} else {
														if (c.g8(g_overviewPos) == 24) {
															c.callFar(5, 0x20CE, Args().w(0x864).w(0x1DE4)); // LoadMask
															if (c.g8(g_overviewFrom) != 23) {
																if (c.g8(g_overviewFrom) == 192) {
																	c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0xBA).w(0xFF).w(0x0).w(0x2F86).w(0x11).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
																	c.s8(g_autoWalkPending, 1);
																	c.s16(g_autoWalkX, 0xC8);
																	c.s16(g_autoWalkY, 0xFF);
																	c.callFar(22, 0x9482, Args().w(0x2).w(0x4D).w(0xB2).w(0x0).w(0xA9).w(0xA999).w(0x0)); // PlaceBackgroundObject
																}
															} else {
																c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0xF9).w(0x100).w(0x0).w(0x2F86).w(0x55).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
																c.s8(g_autoWalkPending, 1);
																c.s16(g_autoWalkX, 0xED);
																c.s16(g_autoWalkY, 0x100);
																c.callFar(22, 0x9482, Args().w(0x2).w(0x111).w(0xF2).w(0x0).w(0xAA).w(0x767).w(0x0)); // PlaceBackgroundObject
															}
															c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D7)).w(0x12).w(0x1).w(0xBC).w(0xF0).w(0xCB).w(0x100).w(0x1).w(0xBA).w(0xFF).w(0x55)); // DefineHotspot " "
															c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D7)).w(0x13).w(0x1).w(0xE8).w(0xEF).w(0xFA).w(0x101).w(0x1).w(0xF9).w(0x100).w(0x11)); // DefineHotspot " "
															c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D9)).w(0x14).w(0x1).w(0x37).w(0x88).w(0x41).w(0x92).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Buch"
															c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23DE)).w(0x15).w(0x1).w(0x64).w(0x17C).w(0x72).w(0x187).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Landkarte"
															c.s8(g_numWaypoints, 4);
															c.s16(g_waypoints, 0xD5);
															c.s16(g_waypoints + 2, 0xFF);
															c.s16(g_waypoints + 4, 0xDB);
															c.s16(g_waypoints + 6, 0x100);
															c.s16(g_depthBands + 4, 0x3E7);
															c.callFar(22, 0x9482, Args().w(0x1).w(0xBC).w(0xE9).w(0x0).w(0xAA).w(0x1E3D).w(0x0)); // PlaceBackgroundObject
															if (!c.g8(g_flags + flag::BOOK_IN_CAVE)) {
																c.callFar(22, 0x7040, Args().w(0x36).w(0x87).w(0x0).w(0xAC).w(0x7EDA).w(0x14)); // PlaceAnim
															}
															if (!c.g8(g_flags + flag::MAP_IN_CAVE)) {
																c.callFar(22, 0x7040, Args().w(0x64).w(0x17B).w(0x0).w(0xAC).w(0x7F8B).w(0x15)); // PlaceAnim
															}
															c.callFar(4, 0x1F4A, Args().w(0x4)); // RoomLoop
														} else {
															if (c.g8(g_overviewPos) == 25) {
																c.callFar(5, 0x20CE, Args().w(0x864).w(0x3D7A)); // LoadMask
																if (c.g8(g_overviewFrom) != 192) {
																	if (c.g8(g_overviewFrom) == 26) {
																		c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x5D).w(0x115).w(0x0).w(0x2F86).w(0x55).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
																		c.s8(g_autoWalkPending, 1);
																		c.s16(g_autoWalkX, 0x4D);
																		c.s16(g_autoWalkY, 0x115);
																		c.callFar(22, 0x9482, Args().w(0x2).w(0xAB).w(0x105).w(0x0).w(0xAA).w(0x37E9).w(0x0)); // PlaceBackgroundObject
																	}
																} else {
																	c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0xE).w(0x100).w(0x0).w(0x2F86).w(0x11).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
																	c.s8(g_autoWalkPending, 1);
																	c.s16(g_autoWalkX, 0x1B);
																	c.s16(g_autoWalkY, 0x100);
																	c.callFar(22, 0x9482, Args().w(0x2).w(0x4D).w(0xB2).w(0x0).w(0xA9).w(0xA999).w(0x0)); // PlaceBackgroundObject
																}
																c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D7)).w(0x12).w(0x1).w(0x9).w(0xEC).w(0x2C).w(0xFE).w(0x1).w(0xE).w(0x100).w(0x55)); // DefineHotspot " "
																c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D7)).w(0x13).w(0x1).w(0x47).w(0x108).w(0x5B).w(0x116).w(0x1).w(0x5D).w(0x115).w(0x11)); // DefineHotspot " "
																c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D9)).w(0x14).w(0x1).w(0x37).w(0x88).w(0x41).w(0x92).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Buch"
																c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23DE)).w(0x15).w(0x1).w(0x64).w(0x17C).w(0x72).w(0x187).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Landkarte"
																c.s8(g_numWaypoints, 4);
																c.s16(g_waypoints, 0x22);
																c.s16(g_waypoints + 2, 0x100);
																c.s16(g_waypoints + 4, 0x25);
																c.s16(g_waypoints + 6, 0x113);
																c.s16(g_depthBands + 4, 0x3E7);
																c.callFar(22, 0x9482, Args().w(0x1).w(0x11).w(0xEB).w(0x0).w(0xAA).w(0x26C7).w(0x0)); // PlaceBackgroundObject
																if (!c.g8(g_flags + flag::BOOK_IN_CAVE)) {
																	c.callFar(22, 0x7040, Args().w(0x36).w(0x87).w(0x0).w(0xAC).w(0x7EDA).w(0x14)); // PlaceAnim
																}
																if (!c.g8(g_flags + flag::MAP_IN_CAVE)) {
																	c.callFar(22, 0x7040, Args().w(0x64).w(0x17B).w(0x0).w(0xAC).w(0x7F8B).w(0x15)); // PlaceAnim
																}
																c.callFar(4, 0x1F4A, Args().w(0x4)); // RoomLoop
															} else {
																if (c.g8(g_overviewPos) == 26) {
																	c.callFar(5, 0x20CE, Args().w(0x864).w(0x5CE4)); // LoadMask
																	if (c.g8(g_overviewFrom) != 25) {
																		if (c.g8(g_overviewFrom) != 27) {
																			if (c.g8(g_overviewFrom) == 164) {
																				c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0xE5).w(0x108).w(0x0).w(0x2F86).w(0x44).w(0x4).w(0x4).w(0x1).w(0x0)); // ObjectInit
																				c.s8(g_autoWalkPending, 1);
																				c.s16(g_autoWalkX, 0xCD);
																				c.s16(g_autoWalkY, 0x120);
																				c.callFar(22, 0x9482, Args().w(0x2).w(0x12B).w(0x89).w(0x0).w(0xA9).w(0x4CFB).w(0x0)); // PlaceBackgroundObject
																			}
																		} else {
																			c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0xFB).w(0x123).w(0x0).w(0x2F86).w(0x55).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
																			c.s8(g_autoWalkPending, 1);
																			c.s16(g_autoWalkX, 0xE8);
																			c.s16(g_autoWalkY, 0x123);
																			c.callFar(22, 0x9482, Args().w(0x2).w(0x13C).w(0x114).w(0x0).w(0xAA).w(0x46B5).w(0x0)); // PlaceBackgroundObject
																		}
																	} else {
																		c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0xA7).w(0x122).w(0x0).w(0x2F86).w(0x11).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
																		c.s8(g_autoWalkPending, 1);
																		c.s16(g_autoWalkX, 0xB6);
																		c.s16(g_autoWalkY, 0x122);
																		c.callFar(22, 0x9482, Args().w(0x2).w(0x11).w(0xEB).w(0x0).w(0xAA).w(0x26C7).w(0x0)); // PlaceBackgroundObject
																	}
																	c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D7)).w(0x12).w(0x1).w(0xA6).w(0x113).w(0xB6).w(0x123).w(0x1).w(0xA7).w(0x122).w(0x55)); // DefineHotspot " "
																	c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D7)).w(0x13).w(0x1).w(0xC6).w(0x10F).w(0xD9).w(0x124).w(0x1).w(0xE5).w(0x108).w(0xFF88)); // DefineHotspot " "
																	c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D7)).w(0x14).w(0x1).w(0xE7).w(0x114).w(0xF7).w(0x124).w(0x1).w(0xFB).w(0x123).w(0x11)); // DefineHotspot " "
																	c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D9)).w(0x15).w(0x1).w(0x37).w(0x88).w(0x41).w(0x92).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Buch"
																	c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23DE)).w(0x16).w(0x1).w(0x64).w(0x17C).w(0x72).w(0x187).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Landkarte"
																	c.s8(g_numWaypoints, 4);
																	c.s16(g_waypoints, 0xCB);
																	c.s16(g_waypoints + 2, 0x122);
																	c.s16(g_waypoints + 4, 0xCB);
																	c.s16(g_waypoints + 6, 0x123);
																	c.s16(g_depthBands, 0x3E7);
																	c.s16(g_depthBands + 4, 0x120);
																	c.callFar(22, 0x9482, Args().w(0x1).w(0xAB).w(0x105).w(0x0).w(0xAA).w(0x37E9).w(0x0)); // PlaceBackgroundObject
																	if (!c.g8(g_flags + flag::BOOK_IN_CAVE)) {
																		c.callFar(22, 0x7040, Args().w(0x36).w(0x87).w(0x0).w(0xAC).w(0x7EDA).w(0x15)); // PlaceAnim
																	}
																	if (!c.g8(g_flags + flag::MAP_IN_CAVE)) {
																		c.callFar(22, 0x7040, Args().w(0x64).w(0x17B).w(0x0).w(0xAC).w(0x7F8B).w(0x16)); // PlaceAnim
																	}
																	c.callFar(4, 0x1F4A, Args().w(0x5)); // RoomLoop
																} else {
																	if (c.g8(g_overviewPos) == 27) {
																		c.callFar(5, 0x20CE, Args().w(0x864).w(0x7CDE)); // LoadMask
																		if (c.g8(g_overviewFrom) != 26) {
																			if (c.g8(g_overviewFrom) == 28) {
																				c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x16C).w(0x12A).w(0x0).w(0x2F86).w(0x55).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
																				c.s8(g_autoWalkPending, 1);
																				c.s16(g_autoWalkX, 0x161);
																				c.s16(g_autoWalkY, 0x12A);
																				c.callFar(22, 0x9482, Args().w(0x2).w(0x16A).w(0x11C).w(0x0).w(0xAA).w(0x5027).w(0x0)); // PlaceBackgroundObject
																			}
																		} else {
																			c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x137).w(0x12A).w(0x0).w(0x2F86).w(0x11).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
																			c.s8(g_autoWalkPending, 1);
																			c.s16(g_autoWalkX, 0x147);
																			c.s16(g_autoWalkY, 0x12A);
																			c.callFar(22, 0x9482, Args().w(0x2).w(0xAB).w(0x105).w(0x0).w(0xAA).w(0x37E9).w(0x0)); // PlaceBackgroundObject
																		}
																		c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D7)).w(0x12).w(0x1).w(0x135).w(0x11B).w(0x147).w(0x12B).w(0x1).w(0x137).w(0x12A).w(0x55)); // DefineHotspot " "
																		c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D7)).w(0x13).w(0x1).w(0x15D).w(0x11B).w(0x16F).w(0x12B).w(0x1).w(0x16C).w(0x12A).w(0x11)); // DefineHotspot " "
																		c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D9)).w(0x14).w(0x1).w(0x37).w(0x88).w(0x41).w(0x92).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Buch"
																		c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23DE)).w(0x15).w(0x1).w(0x64).w(0x17C).w(0x72).w(0x187).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Landkarte"
																		c.s8(g_numWaypoints, 2);
																		c.s16(g_depthBands + 4, 0x3E7);
																		c.callFar(22, 0x9482, Args().w(0x1).w(0x13C).w(0x114).w(0x0).w(0xAA).w(0x46B5).w(0x0)); // PlaceBackgroundObject
																		if (!c.g8(g_flags + flag::BOOK_IN_CAVE)) {
																			c.callFar(22, 0x7040, Args().w(0x36).w(0x87).w(0x0).w(0xAC).w(0x7EDA).w(0x14)); // PlaceAnim
																		}
																		if (!c.g8(g_flags + flag::MAP_IN_CAVE)) {
																			c.callFar(22, 0x7040, Args().w(0x64).w(0x17B).w(0x0).w(0xAC).w(0x7F8B).w(0x15)); // PlaceAnim
																		}
																		c.callFar(4, 0x1F4A, Args().w(0x4)); // RoomLoop
																	} else {
																		if (c.g8(g_overviewPos) == 28) {
																			c.callFar(5, 0x20CE, Args().w(0x864).w(0x9BEA)); // LoadMask
																			if (c.g8(g_overviewFrom) != 135) {
																				if (c.g8(g_overviewFrom) != 235) {
																					if (c.g8(g_overviewFrom) != 27) {
																						if (c.g8(g_overviewFrom) != 30) {
																							if (c.g8(g_overviewFrom) != 29) {
																								if (c.g8(g_overviewFrom) == 21) {
																									c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x203).w(0x11A).w(0x0).w(0x2F86).w(0x44).w(0x6).w(0x4).w(0x1).w(0x0)); // ObjectInit
																									c.s8(g_autoWalkPending, 1);
																									c.s16(g_autoWalkX, 0x1E7);
																									c.s16(g_autoWalkY, 0x136);
																									c.callFar(22, 0x9482, Args().w(0x2).w(0x226).w(0xD6).w(0x0).w(0xA9).w(0xEB5F).w(0x0)); // PlaceBackgroundObject
																								}
																							} else {
																								c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x215).w(0x13D).w(0x0).w(0x2F86).w(0x55).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
																								c.s8(g_autoWalkPending, 1);
																								c.s16(g_autoWalkX, 0x200);
																								c.s16(g_autoWalkY, 0x13D);
																								c.callFar(22, 0x9482, Args().w(0x2).w(0x22D).w(0x106).w(0x0).w(0xAA).w(0x85E3).w(0x0)); // PlaceBackgroundObject
																							}
																						} else {
																							c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x219).w(0x157).w(0x0).w(0x2F86).w(0x55).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
																							c.s8(g_autoWalkPending, 1);
																							c.s16(g_autoWalkX, 0x202);
																							c.s16(g_autoWalkY, 0x157);
																							c.callFar(22, 0x9482, Args().w(0x2).w(0x22B).w(0x14A).w(0x0).w(0xAA).w(0x9671).w(0x0)); // PlaceBackgroundObject
																						}
																					} else {
																						c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x1B2).w(0x13D).w(0x0).w(0x2F86).w(0x11).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
																						c.s8(g_autoWalkPending, 1);
																						c.s16(g_autoWalkX, 0x1C4);
																						c.s16(g_autoWalkY, 0x13D);
																						c.callFar(22, 0x9482, Args().w(0x2).w(0x13C).w(0x114).w(0x0).w(0xAA).w(0x46B5).w(0x0)); // PlaceBackgroundObject
																					}
																				} else {
																					c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x169).w(0x155).w(0x0).w(0x2F86).w(0x11).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
																					c.s8(g_autoWalkPending, 1);
																					c.s16(g_autoWalkX, 0x178);
																					c.s16(g_autoWalkY, 0x155);
																					c.callFar(22, 0x9482, Args().w(0x2).w(0xCF).w(0x148).w(0x0).w(0xAA).w(0xC7D3).w(0x0)); // PlaceBackgroundObject
																				}
																			} else {
																				c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x19D).w(0x138).w(0x0).w(0x2F86).w(0x55).w(0x4).w(0x4).w(0x1).w(0x0)); // ObjectInit
																				c.s8(g_autoWalkPending, 1);
																				c.s16(g_autoWalkX, 0x189);
																				c.s16(g_autoWalkY, 0x14C);
																				c.callFar(22, 0x9482, Args().w(0x2).w(0xCF).w(0x148).w(0x0).w(0xAA).w(0xC7D3).w(0x0)); // PlaceBackgroundObject
																			}
																			c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D7)).w(0x12).w(0x1).w(0x1B6).w(0x12D).w(0x1C7).w(0x13D).w(0x1).w(0x1B2).w(0x13D).w(0x55)); // DefineHotspot " "
																			c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D7)).w(0x13).w(0x1).w(0x201).w(0x12D).w(0x216).w(0x13D).w(0x1).w(0x215).w(0x13D).w(0x11)); // DefineHotspot " "
																			c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D7)).w(0x15).w(0x1).w(0x201).w(0x148).w(0x216).w(0x157).w(0x1).w(0x219).w(0x157).w(0x11)); // DefineHotspot " "
																			c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D7)).w(0x16).w(0x1).w(0x1DB).w(0x12B).w(0x1ED).w(0x13B).w(0x1).w(0x203).w(0x11A).w(0xFF88)); // DefineHotspot " "
																			c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D7)).w(0x14).w(0x1).w(0x165).w(0x13F).w(0x178).w(0x157).w(0x1).w(0x169).w(0x155).w(0x55)); // DefineHotspot " "
																			c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D7)).w(0x17).w(0x1).w(0x17E).w(0x13D).w(0x191).w(0x153).w(0x1).w(0x19D).w(0x138).w(0x66)); // DefineHotspot " "
																			c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D9)).w(0x18).w(0x1).w(0x37).w(0x88).w(0x41).w(0x92).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Buch"
																			c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23DE)).w(0x19).w(0x1).w(0x64).w(0x17C).w(0x72).w(0x187).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Landkarte"
																			c.s8(g_numWaypoints, 10);
																			c.s16(g_waypoints, 0x1DC);
																			c.s16(g_waypoints + 2, 0x13D);
																			c.s16(g_waypoints + 4, 0x1EB);
																			c.s16(g_waypoints + 6, 0x13D);
																			c.s16(g_waypoints + 8, 0x1DC);
																			c.s16(g_waypoints + 0xA, 0x155);
																			c.s16(g_waypoints + 0xC, 0x1EB);
																			c.s16(g_waypoints + 0xE, 0x155);
																			c.s16(g_waypoints + 0x10, 0x1E1);
																			c.s16(g_waypoints + 0x12, 0x13C);
																			c.s16(g_waypoints + 0x14, 0x1BD);
																			c.s16(g_waypoints + 0x16, 0x155);
																			c.s16(g_waypoints + 0x18, 0x1C7);
																			c.s16(g_waypoints + 0x1A, 0x155);
																			c.s16(g_waypoints + 0x1C, 0x181);
																			c.s16(g_waypoints + 0x1E, 0x154);
																			c.s16(g_depthBands, 0x3E7);
																			c.s16(g_depthBands + 4, 0x152);
																			c.s16(g_depthBands + 8, 0x13A);
																			c.s16(g_depthBands + 0xC, 0x0);
																			c.callFar(22, 0x9482, Args().w(0x1).w(0x16A).w(0x11C).w(0x0).w(0xAA).w(0x5027).w(0x0)); // PlaceBackgroundObject
																			if (!c.g8(g_flags + flag::BOOK_IN_CAVE)) {
																				c.callFar(22, 0x7040, Args().w(0x36).w(0x87).w(0x0).w(0xAC).w(0x7EDA).w(0x18)); // PlaceAnim
																			}
																			if (!c.g8(g_flags + flag::MAP_IN_CAVE)) {
																				c.callFar(22, 0x7040, Args().w(0x64).w(0x17B).w(0x0).w(0xAC).w(0x7F8B).w(0x19)); // PlaceAnim
																			}
																			c.callFar(4, 0x1F4A, Args().w(0x8)); // RoomLoop
																		} else {
																			if (c.g8(g_overviewPos) == 29) {
																				c.callFar(5, 0x20CE, Args().w(0x864).w(0xBE28)); // LoadMask
																				if (c.g8(g_overviewFrom) != 28) {
																					if (c.g8(g_overviewFrom) == 164) {
																						c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x272).w(0x10A).w(0x0).w(0x2F86).w(0x22).w(0x4).w(0x4).w(0x1).w(0x0)); // ObjectInit
																						c.s8(g_autoWalkPending, 1);
																						c.s16(g_autoWalkX, 0x255);
																						c.s16(g_autoWalkY, 0x127);
																						c.callFar(22, 0x9482, Args().w(0x2).w(0x12B).w(0x89).w(0x0).w(0xA9).w(0x4CFB).w(0x0)); // PlaceBackgroundObject
																					}
																				} else {
																					c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x228).w(0x12E).w(0x0).w(0x2F86).w(0x11).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
																					c.s8(g_autoWalkPending, 1);
																					c.s16(g_autoWalkX, 0x237);
																					c.s16(g_autoWalkY, 0x12E);
																					c.callFar(22, 0x9482, Args().w(0x2).w(0x16A).w(0x11C).w(0x0).w(0xAA).w(0x5027).w(0x0)); // PlaceBackgroundObject
																				}
																				c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D7)).w(0x12).w(0x1).w(0x22E).w(0x117).w(0x240).w(0x12D).w(0x1).w(0x228).w(0x12E).w(0x55)); // DefineHotspot " "
																				c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D7)).w(0x13).w(0x1).w(0x24B).w(0x116).w(0x25E).w(0x12E).w(0x1).w(0x272).w(0x10A).w(0x11)); // DefineHotspot " "
																				c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D9)).w(0x14).w(0x1).w(0x37).w(0x88).w(0x41).w(0x92).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Buch"
																				c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23DE)).w(0x15).w(0x1).w(0x64).w(0x17C).w(0x72).w(0x187).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Landkarte"
																				c.s8(g_numWaypoints, 3);
																				c.s16(g_waypoints, 0x24F);
																				c.s16(g_waypoints + 2, 0x12D);
																				c.s16(g_depthBands, 0x3E7);
																				c.s16(g_depthBands + 4, 0x12B);
																				c.callFar(22, 0x9482, Args().w(0x1).w(0x22D).w(0x106).w(0x0).w(0xAA).w(0x85E3).w(0x0)); // PlaceBackgroundObject
																				if (!c.g8(g_flags + flag::BOOK_IN_CAVE)) {
																					c.callFar(22, 0x7040, Args().w(0x36).w(0x87).w(0x0).w(0xAC).w(0x7EDA).w(0x14)); // PlaceAnim
																				}
																				if (!c.g8(g_flags + flag::MAP_IN_CAVE)) {
																					c.callFar(22, 0x7040, Args().w(0x64).w(0x17B).w(0x0).w(0xAC).w(0x7F8B).w(0x15)); // PlaceAnim
																				}
																				c.callFar(4, 0x1F4A, Args().w(0x4)); // RoomLoop
																			} else {
																				if (c.g8(g_overviewPos) == 30) {
																					c.callFar(5, 0x20CE, Args().w(0x864).w(0xDDFE)); // LoadMask
																					if (c.g8(g_overviewFrom) != 28) {
																						if (c.g8(g_overviewFrom) == 31) {
																							c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x226).w(0x171).w(0x0).w(0x2F86).w(0x11).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
																							c.s8(g_autoWalkPending, 1);
																							c.s16(g_autoWalkX, 0x23B);
																							c.s16(g_autoWalkY, 0x171);
																							c.callFar(22, 0x9482, Args().w(0x2).w(0x1AC).w(0x160).w(0x0).w(0xAA).w(0xA7DD).w(0x0)); // PlaceBackgroundObject
																						}
																					} else {
																						c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x231).w(0x159).w(0x0).w(0x2F86).w(0x11).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
																						c.s8(g_autoWalkPending, 1);
																						c.s16(g_autoWalkX, 0x241);
																						c.s16(g_autoWalkY, 0x159);
																						c.callFar(22, 0x9482, Args().w(0x2).w(0x16A).w(0x11C).w(0x0).w(0xAA).w(0x5027).w(0x0)); // PlaceBackgroundObject
																					}
																					c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D7)).w(0x12).w(0x1).w(0x22B).w(0x167).w(0x246).w(0x17B).w(0x1).w(0x226).w(0x171).w(0x55)); // DefineHotspot " "
																					c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D7)).w(0x13).w(0x1).w(0x235).w(0x14D).w(0x246).w(0x15A).w(0x1).w(0x231).w(0x159).w(0x55)); // DefineHotspot " "
																					c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D9)).w(0x14).w(0x1).w(0x37).w(0x88).w(0x41).w(0x92).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Buch"
																					c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23DE)).w(0x15).w(0x1).w(0x64).w(0x17C).w(0x72).w(0x187).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Landkarte"
																					c.s8(g_numWaypoints, 7);
																					c.s16(g_waypoints, 0x245);
																					c.s16(g_waypoints + 2, 0x159);
																					c.s16(g_waypoints + 4, 0x24B);
																					c.s16(g_waypoints + 6, 0x15F);
																					c.s16(g_waypoints + 8, 0x250);
																					c.s16(g_waypoints + 0xA, 0x15F);
																					c.s16(g_waypoints + 0xC, 0x25A);
																					c.s16(g_waypoints + 0xE, 0x169);
																					c.s16(g_waypoints + 0x10, 0x254);
																					c.s16(g_waypoints + 0x12, 0x16F);
																					c.s16(g_depthBands + 4, 0x3E7);
																					c.callFar(22, 0x9482, Args().w(0x1).w(0x22B).w(0x14A).w(0x0).w(0xAA).w(0x9671).w(0x0)); // PlaceBackgroundObject
																					if (!c.g8(g_flags + flag::BOOK_IN_CAVE)) {
																						c.callFar(22, 0x7040, Args().w(0x36).w(0x87).w(0x0).w(0xAC).w(0x7EDA).w(0x14)); // PlaceAnim
																					}
																					if (!c.g8(g_flags + flag::MAP_IN_CAVE)) {
																						c.callFar(22, 0x7040, Args().w(0x64).w(0x17B).w(0x0).w(0xAC).w(0x7F8B).w(0x15)); // PlaceAnim
																					}
																					c.callFar(4, 0x1F4A, Args().w(0x4)); // RoomLoop
																				} else {
																					if (c.g8(g_overviewPos) == 31) {
																						c.callFar(5, 0x20CE, Args().w(0x864).w(0xFE33)); // LoadMask
																						if (c.g8(g_overviewFrom) != 30) {
																							if (c.g8(g_overviewFrom) == 33) {
																								c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x1AA).w(0x176).w(0x0).w(0x2F86).w(0x11).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
																								c.s8(g_autoWalkPending, 1);
																								c.s16(g_autoWalkX, 0x1BD);
																								c.s16(g_autoWalkY, 0x176);
																								c.callFar(22, 0x9482, Args().w(0x2).w(0x130).w(0x136).w(0x0).w(0xAA).w(0xBBCD).w(0x0)); // PlaceBackgroundObject
																							}
																						} else {
																							c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x209).w(0x176).w(0x0).w(0x2F86).w(0x55).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
																							c.s8(g_autoWalkPending, 1);
																							c.s16(g_autoWalkX, 0x1F8);
																							c.s16(g_autoWalkY, 0x176);
																							c.callFar(22, 0x9482, Args().w(0x2).w(0x22B).w(0x14A).w(0x0).w(0xAA).w(0x9671).w(0x0)); // PlaceBackgroundObject
																						}
																						c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D7)).w(0x12).w(0x1).w(0x1AC).w(0x162).w(0x1BE).w(0x177).w(0x1).w(0x1AA).w(0x176).w(0x55)); // DefineHotspot " "
																						c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D7)).w(0x13).w(0x1).w(0x1F7).w(0x162).w(0x20D).w(0x178).w(0x1).w(0x209).w(0x176).w(0x11)); // DefineHotspot " "
																						c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D9)).w(0x14).w(0x1).w(0x37).w(0x88).w(0x41).w(0x92).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Buch"
																						c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23DE)).w(0x15).w(0x1).w(0x64).w(0x17C).w(0x72).w(0x187).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Landkarte"
																						c.s8(g_numWaypoints, 2);
																						c.s16(g_depthBands + 4, 0x3E7);
																						c.callFar(22, 0x9482, Args().w(0x1).w(0x1AC).w(0x160).w(0x0).w(0xAA).w(0xA7DD).w(0x0)); // PlaceBackgroundObject
																						if (!c.g8(g_flags + flag::BOOK_IN_CAVE)) {
																							c.callFar(22, 0x7040, Args().w(0x36).w(0x87).w(0x0).w(0xAC).w(0x7EDA).w(0x14)); // PlaceAnim
																						}
																						if (!c.g8(g_flags + flag::MAP_IN_CAVE)) {
																							c.callFar(22, 0x7040, Args().w(0x64).w(0x17B).w(0x0).w(0xAC).w(0x7F8B).w(0x15)); // PlaceAnim
																						}
																						c.callFar(4, 0x1F4A, Args().w(0x4)); // RoomLoop
																					} else {
																						if (c.g8(g_overviewPos) == 33) {
																							c.callFar(5, 0x20CE, Args().w(0x865).w(0x1DE5)); // LoadMask
																							if (c.g8(g_overviewFrom) != 31) {
																								if (c.g8(g_overviewFrom) == 34) {
																									c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x12E).w(0x153).w(0x0).w(0x2F86).w(0x11).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
																									c.s8(g_autoWalkPending, 1);
																									c.s16(g_autoWalkX, 0x13E);
																									c.s16(g_autoWalkY, 0x153);
																								}
																							} else {
																								c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x169).w(0x161).w(0x0).w(0x2F86).w(0x55).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
																								c.s8(g_autoWalkPending, 1);
																								c.s16(g_autoWalkX, 0x15B);
																								c.s16(g_autoWalkY, 0x153);
																								c.callFar(22, 0x9482, Args().w(0x2).w(0x1AC).w(0x160).w(0x0).w(0xAA).w(0xA7DD).w(0x0)); // PlaceBackgroundObject
																							}
																							c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D7)).w(0x12).w(0x1).w(0x131).w(0x143).w(0x13E).w(0x154).w(0x1).w(0x12F).w(0x153).w(0x55)); // DefineHotspot " "
																							c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D7)).w(0x13).w(0x1).w(0x156).w(0x143).w(0x168).w(0x154).w(0x1).w(0x169).w(0x161).w(0x11)); // DefineHotspot " "
																							c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D9)).w(0x14).w(0x1).w(0x37).w(0x88).w(0x41).w(0x92).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Buch"
																							c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23DE)).w(0x15).w(0x1).w(0x64).w(0x17C).w(0x72).w(0x187).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Landkarte"
																							c.s8(g_numWaypoints, 3);
																							c.s16(g_waypoints, 0x15B);
																							c.s16(g_waypoints + 2, 0x153);
																							c.s16(g_depthBands + 4, 0x3E7);
																							c.callFar(22, 0x9482, Args().w(0x1).w(0x130).w(0x136).w(0x0).w(0xAA).w(0xBBCD).w(0x0)); // PlaceBackgroundObject
																							if (!c.g8(g_flags + flag::BOOK_IN_CAVE)) {
																								c.callFar(22, 0x7040, Args().w(0x36).w(0x87).w(0x0).w(0xAC).w(0x7EDA).w(0x14)); // PlaceAnim
																							}
																							if (!c.g8(g_flags + flag::MAP_IN_CAVE)) {
																								c.callFar(22, 0x7040, Args().w(0x64).w(0x17B).w(0x0).w(0xAC).w(0x7F8B).w(0x15)); // PlaceAnim
																							}
																							c.callFar(4, 0x1F4A, Args().w(0x4)); // RoomLoop
																						} else {
																							if (c.g8(g_overviewPos) == 135) {
																								c.callFar(5, 0x20CE, Args().w(0x865).w(0x3DC0)); // LoadMask
																								if (c.g8(g_overviewFrom) != 28) {
																									if (c.g8(g_overviewFrom) == 36) {
																										c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0xD6).w(0x162).w(0x0).w(0x2F86).w(0x11).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
																										c.s8(g_autoWalkPending, 1);
																										c.s16(g_autoWalkX, 0xE8);
																										c.s16(g_autoWalkY, 0x162);
																										c.callFar(22, 0x9482, Args().w(0x2).w(0x53).w(0x158).w(0x0).w(0xAA).w(0xDED3).w(0x0)); // PlaceBackgroundObject
																									}
																								} else {
																									c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x119).w(0x162).w(0x0).w(0x2F86).w(0x55).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
																									c.s8(g_autoWalkPending, 1);
																									c.s16(g_autoWalkX, 0x10A);
																									c.s16(g_autoWalkY, 0x161);
																									c.callFar(22, 0x9482, Args().w(0x2).w(0x16A).w(0x11C).w(0x0).w(0xAA).w(0x5027).w(0x0)); // PlaceBackgroundObject
																								}
																								c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D7)).w(0x12).w(0x1).w(0xD9).w(0x14E).w(0xE8).w(0x162).w(0x1).w(0xD6).w(0x162).w(0x55)); // DefineHotspot " "
																								c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D7)).w(0x13).w(0x1).w(0x106).w(0x14E).w(0x116).w(0x162).w(0x1).w(0x119).w(0x162).w(0x11)); // DefineHotspot " "
																								c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D9)).w(0x14).w(0x1).w(0x37).w(0x88).w(0x41).w(0x92).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Buch"
																								c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23DE)).w(0x15).w(0x1).w(0x64).w(0x17C).w(0x72).w(0x187).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Landkarte"
																								c.s8(g_numWaypoints, 2);
																								c.s16(g_depthBands + 4, 0x3E7);
																								c.callFar(22, 0x9482, Args().w(0x1).w(0xCF).w(0x148).w(0x0).w(0xAA).w(0xC7D3).w(0x0)); // PlaceBackgroundObject
																								if (!c.g8(g_flags + flag::BOOK_IN_CAVE)) {
																									c.callFar(22, 0x7040, Args().w(0x36).w(0x87).w(0x0).w(0xAC).w(0x7EDA).w(0x14)); // PlaceAnim
																								}
																								if (!c.g8(g_flags + flag::MAP_IN_CAVE)) {
																									c.callFar(22, 0x7040, Args().w(0x64).w(0x17B).w(0x0).w(0xAC).w(0x7F8B).w(0x15)); // PlaceAnim
																								}
																								c.callFar(4, 0x1F4A, Args().w(0x4)); // RoomLoop
																							} else {
																								if (c.g8(g_overviewPos) == 235) {
																									c.callFar(5, 0x20CE, Args().w(0x865).w(0x5D56)); // LoadMask
																									if (c.g8(g_overviewFrom) == 28) {
																										c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0x120).w(0x17A).w(0x0).w(0x2F86).w(0x55).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
																										c.s8(g_autoWalkPending, 1);
																										c.s16(g_autoWalkX, 0x115);
																										c.s16(g_autoWalkY, 0x17A);
																										c.callFar(22, 0x9482, Args().w(0x2).w(0x16A).w(0x11C).w(0x0).w(0xAA).w(0x5027).w(0x0)); // PlaceBackgroundObject
																									}
																									c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D7)).w(0x12).w(0x1).w(0x10F).w(0x16A).w(0x123).w(0x17A).w(0x1).w(0x120).w(0x17A).w(0x55)); // DefineHotspot " "
																									c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D9)).w(0x13).w(0x1).w(0x37).w(0x88).w(0x41).w(0x92).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Buch"
																									c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23DE)).w(0x14).w(0x1).w(0x64).w(0x17C).w(0x72).w(0x187).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Landkarte"
																									c.s8(g_numWaypoints, 3);
																									c.s16(g_waypoints, 0xEC);
																									c.s16(g_waypoints + 2, 0x179);
																									c.s16(g_depthBands, 0x3E7);
																									c.s16(g_depthBands + 4, 0x178);
																									c.callFar(22, 0x9482, Args().w(0x1).w(0xCF).w(0x148).w(0x0).w(0xAA).w(0xC7D3).w(0x0)); // PlaceBackgroundObject
																									if (!c.g8(g_flags + flag::BOOK_IN_CAVE)) {
																										c.callFar(22, 0x7040, Args().w(0x36).w(0x87).w(0x0).w(0xAC).w(0x7EDA).w(0x13)); // PlaceAnim
																									}
																									if (!c.g8(g_flags + flag::MAP_IN_CAVE)) {
																										c.callFar(22, 0x7040, Args().w(0x64).w(0x17B).w(0x0).w(0xAC).w(0x7F8B).w(0x14)); // PlaceAnim
																									}
																									c.callFar(4, 0x1F4A, Args().w(0x3)); // RoomLoop
																								} else {
																									if (c.g8(g_overviewPos) == 36) {
																										c.callFar(5, 0x20CE, Args().w(0x865).w(0x7CFA)); // LoadMask
																										if (c.g8(g_overviewFrom) == 135) {
																											c.callFar(24, 0x3CBB, Args().p(c.ds(0x3D21)).w(0xBF).w(0x158).w(0x0).w(0x2F86).w(0x55).w(0x2).w(0x4).w(0x1).w(0x0)); // ObjectInit
																											c.s8(g_autoWalkPending, 1);
																											c.s16(g_autoWalkX, 0xA4);
																											c.s16(g_autoWalkY, 0x173);
																											c.callFar(22, 0x9482, Args().w(0x2).w(0xCF).w(0x148).w(0x0).w(0xAA).w(0xC7D3).w(0x0)); // PlaceBackgroundObject
																										}
																										c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D7)).w(0x12).w(0x1).w(0xA2).w(0x154).w(0xBD).w(0x171).w(0x1).w(0xBF).w(0x158).w(0x55)); // DefineHotspot " "
																										c.callFar(22, 0x0A4F, Args().w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23D9)).w(0x13).w(0x1).w(0x37).w(0x88).w(0x41).w(0x92).w(0x1).w(0x0).w(0x0).w(0x11)); // DefineHotspot "Buch"
																										c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x23DE)).w(0x14).w(0x1).w(0x64).w(0x17C).w(0x72).w(0x187).w(0x1).w(0x72).w(0x180).w(0x11)); // DefineHotspot "Landkarte"
																										c.s8(g_numWaypoints, 3);
																										c.s16(g_waypoints, 0x98);
																										c.s16(g_waypoints + 2, 0x17F);
																										c.s16(g_depthBands + 4, 0x3E7);
																										c.callFar(22, 0x9482, Args().w(0x1).w(0x53).w(0x158).w(0x0).w(0xAA).w(0xDED3).w(0x0)); // PlaceBackgroundObject
																										if (!c.g8(g_flags + flag::BOOK_IN_CAVE)) {
																											c.callFar(22, 0x7040, Args().w(0x36).w(0x87).w(0x0).w(0xAC).w(0x7EDA).w(0x13)); // PlaceAnim
																										}
																										if (!c.g8(g_flags + flag::MAP_IN_CAVE)) {
																											c.callFar(22, 0x7040, Args().w(0x64).w(0x17B).w(0x0).w(0xAC).w(0x7F8B).w(0x14)); // PlaceAnim
																										}
																										c.callFar(4, 0x1F4A, Args().w(0x3)); // RoomLoop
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

// Room entry procedures called by RunCurrentRoom (2:317A): waypoints,
// LoadRoom, RoomLoop (verifier boundary) and freeing the room resources.

// procedure Room01Enter   (2:0002), derived by tools/derive_setup.py
void Room01Enter(Ctx &c) {
	c.s8(g_numWaypoints, 9);
	c.s16(g_waypoints, 0xAD);
	c.s16(g_waypoints + 2, 0x105);
	c.s16(g_waypoints + 4, 0x133);
	c.s16(g_waypoints + 6, 0x11E);
	c.s16(g_waypoints + 8, 0x133);
	c.s16(g_waypoints + 0xA, 0x147);
	c.s16(g_waypoints + 0xC, 0x1AE);
	c.s16(g_waypoints + 0xE, 0x147);
	c.s16(g_waypoints + 0x10, 0x1AE);
	c.s16(g_waypoints + 0x12, 0x11E);
	c.s16(g_waypoints + 0x14, 0x191);
	c.s16(g_waypoints + 0x16, 0x118);
	c.s16(g_waypoints + 0x18, 0x58);
	c.s16(g_waypoints + 0x1A, 0x104);
	c.s8(g_numObjects, 7);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	c.callFar(2, 0x3818, Args().w(0x1).w(0x262).w(0x5A00).w(0x860).w(0x7AFD).w(0x8F0).w(0xD180)); // LoadRoom
	c.callFar(4, 0x1F4A, Args().w(0xD)); // RoomLoop
	c.callFar(22, 0x17C2, Args()); // FreeRoom
	c.callFar(23, 0x2BE7, Args().w(0x1)); // SampleFree
	c.callFar(23, 0x2BE7, Args().w(0x2)); // SampleFree
	c.callFar(23, 0x2BE7, Args().w(0x3)); // SampleFree
	c.callFar(23, 0x2BE7, Args().w(0x4)); // SampleFree
	c.callFar(23, 0x2BE7, Args().w(0x5)); // SampleFree
	c.callFar(23, 0x2BE7, Args().w(0x6)); // SampleFree
	c.callFar(23, 0x2BE7, Args().w(0x7)); // SampleFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x440F)).w(0x3)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4786)).w(0x3)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4AFD)).w(0x3)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4E74)).w(0x1)); // SpriteSetFree
}

// procedure Room02Enter   (2:00F0), derived by tools/derive_setup.py
void Room02Enter(Ctx &c) {
	c.s8(g_numWaypoints, 12);
	c.s16(g_waypoints, 0x1DB);
	c.s16(g_waypoints + 2, 0x16C);
	c.s16(g_waypoints + 4, 0x203);
	c.s16(g_waypoints + 6, 0x143);
	c.s16(g_waypoints + 8, 0x1E7);
	c.s16(g_waypoints + 0xA, 0x126);
	c.s16(g_waypoints + 0xC, 0x21E);
	c.s16(g_waypoints + 0xE, 0x143);
	c.s16(g_waypoints + 0x10, 0x1C5);
	c.s16(g_waypoints + 0x12, 0x16C);
	c.s16(g_waypoints + 0x14, 0x1B9);
	c.s16(g_waypoints + 0x16, 0x16C);
	c.s16(g_waypoints + 0x18, 0x1A8);
	c.s16(g_waypoints + 0x1A, 0x14F);
	c.s16(g_waypoints + 0x1C, 0x1A2);
	c.s16(g_waypoints + 0x1E, 0x14D);
	c.s16(g_waypoints + 0x20, 0x19C);
	c.s16(g_waypoints + 0x22, 0x13C);
	c.s16(g_waypoints + 0x24, 0x196);
	c.s16(g_waypoints + 0x26, 0x13B);
	c.s8(g_numObjects, 3);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	c.callFar(2, 0x3818, Args().w(0x2).w(0x264).w(0xFD9E).w(0x860).w(0x5886).w(0x8F0).w(0xD584)); // LoadRoom
	c.callFar(4, 0x1F4A, Args().w(0x6)); // RoomLoop
	c.callFar(22, 0x17C2, Args()); // FreeRoom
	c.callFar(23, 0x2BE7, Args().w(0x1)); // SampleFree
	c.callFar(23, 0x2BE7, Args().w(0x2)); // SampleFree
}

// procedure Room03Enter   (2:01AF), derived by tools/derive_setup.py
void Room03Enter(Ctx &c) {
	c.s8(g_numWaypoints, 8);
	c.s16(g_waypoints, 0x75);
	c.s16(g_waypoints + 2, 0x110);
	c.s16(g_waypoints + 4, 0xB0);
	c.s16(g_waypoints + 6, 0x126);
	c.s16(g_waypoints + 8, 0xB0);
	c.s16(g_waypoints + 0xA, 0xFD);
	c.s16(g_waypoints + 0xC, 0xB7);
	c.s16(g_waypoints + 0xE, 0xF7);
	c.s16(g_waypoints + 0x10, 0x1DA);
	c.s16(g_waypoints + 0x12, 0xFD);
	c.s16(g_waypoints + 0x14, 0x1DA);
	c.s16(g_waypoints + 0x16, 0x126);
	c.s8(g_numObjects, 6);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	if (c.g8(g_flags + flag::MOONCAR_IN_CARGO_HOLD)) {
		if (c.g8(g_flags + flag::ROOM3_MOONCAR_HOOD_OPEN)) {
			if (c.g8(g_flags + flag::ROOM3_SHAFT_HAS_CHARGED_BATTERY)) {
				c.callFar(2, 0x3818, Args().w(0x3).w(0x268).w(0x47C).w(0x860).w(0x2B8B).w(0x8F0).w(0xD988)); // LoadRoom
			} else {
				if (c.g8(g_flags + flag::ROOM3_SHAFT_HAS_EMPTY_BATTERY)) {
					c.callFar(2, 0x3818, Args().w(0x3).w(0x268).w(0x47C).w(0x85F).w(0xFE94).w(0x8F0).w(0xD988)); // LoadRoom
				} else {
					c.callFar(2, 0x3818, Args().w(0x3).w(0x268).w(0x47C).w(0x85F).w(0xD18D).w(0x8F0).w(0xD988)); // LoadRoom
				}
			}
		} else {
			c.callFar(2, 0x3818, Args().w(0x3).w(0x268).w(0x47C).w(0x85F).w(0x7C32).w(0x8F0).w(0xD988)); // LoadRoom
		}
	} else {
		c.callFar(2, 0x3818, Args().w(0x3).w(0x26B).w(0x2282).w(0x85F).w(0xA8B1).w(0x8F0).w(0xD988)); // LoadRoom
	}
	c.callFar(4, 0x1F4A, Args().w(0x10)); // RoomLoop
	c.callFar(22, 0x17C2, Args()); // FreeRoom
	c.callFar(23, 0x2BE7, Args().w(0x1)); // SampleFree
	c.callFar(23, 0x2BE7, Args().w(0x2)); // SampleFree
	c.callFar(23, 0x2BE7, Args().w(0x3)); // SampleFree
	c.callFar(23, 0x2BE7, Args().w(0x4)); // SampleFree
	c.callFar(23, 0x2BE7, Args().w(0x5)); // SampleFree
	c.callFar(23, 0x2BE7, Args().w(0x6)); // SampleFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x440F)).w(0x2)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4786)).w(0x2)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4AFD)).w(0x2)); // SpriteSetFree
}

// procedure Room04Enter   (2:0309), derived by tools/derive_setup.py
void Room04Enter(Ctx &c) {
	c.s8(g_numWaypoints, 6);
	c.s16(g_waypoints, 0xC);
	c.s16(g_waypoints + 2, 0x139);
	c.s16(g_waypoints + 4, 0xC);
	c.s16(g_waypoints + 6, 0xD6);
	c.s16(g_waypoints + 8, 0x20D);
	c.s16(g_waypoints + 0xA, 0x139);
	c.s16(g_waypoints + 0xC, 0x264);
	c.s16(g_waypoints + 0xE, 0x139);
	c.s8(g_numObjects, 3);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	c.callFar(2, 0x3818, Args().w(0x4).w(0x26E).w(0x32B0).w(0x85F).w(0x564A).w(0x8F0).w(0xDD8C)); // LoadRoom
	c.callFar(4, 0x1F4A, Args().w(0x7)); // RoomLoop
	c.callFar(22, 0x17C2, Args()); // FreeRoom
}

// procedure Room06Enter   (2:06E0), derived by tools/derive_setup.py
void Room06Enter(Ctx &c) {
	c.s8(g_numWaypoints, 6);
	c.s16(g_waypoints, 0x1B5);
	c.s16(g_waypoints + 2, 0xEA);
	c.s16(g_waypoints + 4, 0x101);
	c.s16(g_waypoints + 6, 0xEA);
	c.s16(g_waypoints + 8, 0xBF);
	c.s16(g_waypoints + 0xA, 0xF9);
	c.s16(g_waypoints + 0xC, 0x1B5);
	c.s16(g_waypoints + 0xE, 0xD0);
	c.s8(g_numObjects, 3);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	c.callFar(2, 0x3818, Args().w(0x6).w(0x272).w(0xE12A).w(0x85F).w(0x34E4).w(0x8F0).w(0xE594)); // LoadRoom
	c.callFar(4, 0x1F4A, Args().w(0x3)); // RoomLoop
	c.callFar(22, 0x17C2, Args()); // FreeRoom
	c.callFar(23, 0x2BE7, Args().w(0x1)); // SampleFree
	c.callFar(23, 0x2BE7, Args().w(0x2)); // SampleFree
	c.callFar(23, 0x2BE7, Args().w(0x3)); // SampleFree
	c.callFar(23, 0x2BE7, Args().w(0x4)); // SampleFree
}

// procedure Room07Enter   (2:0765), derived by tools/derive_setup.py
void Room07Enter(Ctx &c) {
	c.s8(g_numWaypoints, 10);
	c.s16(g_waypoints, 0x73);
	c.s16(g_waypoints + 2, 0x128);
	c.s16(g_waypoints + 4, 0x188);
	c.s16(g_waypoints + 6, 0x145);
	c.s16(g_waypoints + 8, 0x1E4);
	c.s16(g_waypoints + 0xA, 0x163);
	c.s16(g_waypoints + 0xC, 0x210);
	c.s16(g_waypoints + 0xE, 0x163);
	c.s16(g_waypoints + 0x10, 0x22D);
	c.s16(g_waypoints + 0x12, 0x167);
	c.s16(g_waypoints + 0x14, 0x1B9);
	c.s16(g_waypoints + 0x16, 0x15D);
	c.s16(g_waypoints + 0x18, 0x73);
	c.s16(g_waypoints + 0x1A, 0xF8);
	c.s16(g_waypoints + 0x1C, 0x95);
	c.s16(g_waypoints + 0x1E, 0xF8);
	c.s8(g_numObjects, 4);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	c.callFar(2, 0x3818, Args().w(0x7).w(0x274).w(0x9B1F).w(0x85F).w(0xEF6).w(0x8F0).w(0xE998)); // LoadRoom
	c.callFar(4, 0x1F4A, Args().w(0x9)); // RoomLoop
	c.callFar(22, 0x17C2, Args()); // FreeRoom
	c.callFar(23, 0x2BE7, Args().w(0x1)); // SampleFree
	c.callFar(23, 0x2BE7, Args().w(0x2)); // SampleFree
	c.callFar(23, 0x2BE7, Args().w(0x3)); // SampleFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x440F)).w(0x1)); // SpriteSetFree
}

// procedure Room08Enter   (2:081F), derived by tools/derive_setup.py
void Room08Enter(Ctx &c) {
	c.s8(g_numWaypoints, 2);
	c.s8(g_numObjects, 5);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	c.callFar(2, 0x3818, Args().w(0x8).w(0x278).w(0x11B4).w(0x858).w(0x3B00).w(0x8F0).w(0xED9C)); // LoadRoom
	c.callFar(4, 0x1F4A, Args().w(0x6)); // RoomLoop
	c.callFar(22, 0x17C2, Args()); // FreeRoom
	c.callFar(23, 0x2BE7, Args().w(0x1)); // SampleFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x440F)).w(0x3)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4786)).w(0x6)); // SpriteSetFree
}

// procedure Room09Enter   (2:0877), derived by tools/derive_setup.py
void Room09Enter(Ctx &c) {
	c.s8(g_numWaypoints, 2);
	c.s8(g_numObjects, 10);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	c.callFar(2, 0x3818, Args().w(0x9).w(0x27B).w(0x4890).w(0x858).w(0x3B00).w(0x8F0).w(0xF1A0)); // LoadRoom
	c.callFar(4, 0x1F4A, Args().w(0x5)); // RoomLoop
	c.callFar(22, 0x17C2, Args()); // FreeRoom
	c.callFar(24, 0x3D65, Args().p(c.ds(0x440F)).w(0x1)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4786)).w(0x10)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4AFD)).w(0x8)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4E74)).w(0x2)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x51EB)).w(0x7)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x5562)).w(0x3)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x58D9)).w(0x3)); // SpriteSetFree
}

// procedure Room0AaEnter   (2:0904), derived by tools/derive_setup.py
void Room0AaEnter(Ctx &c) {
	c.s8(g_numWaypoints, 2);
	c.s8(g_numObjects, 5);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	c.callFar(2, 0x3818, Args().w(0xA).w(0x27E).w(0x78BC).w(0x858).w(0x3B00).w(0x8F0).w(0xF5A4)); // LoadRoom
	c.callFar(4, 0x1F4A, Args().w(0x0)); // RoomLoop
	c.callFar(22, 0x17C2, Args()); // FreeRoom
	c.callFar(24, 0x3D65, Args().p(c.ds(0x440F)).w(0x1)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4786)).w(0x1)); // SpriteSetFree
}

// procedure Room0AbEnter   (2:0955), derived by tools/derive_setup.py
void Room0AbEnter(Ctx &c) {
	c.s8(g_numWaypoints, 4);
	c.s16(g_waypoints, 0x52);
	c.s16(g_waypoints + 2, 0x137);
	c.s16(g_waypoints + 4, 0x11A);
	c.s16(g_waypoints + 6, 0x13F);
	c.s8(g_numObjects, 4);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	c.callFar(2, 0x3818, Args().w(0xA).w(0x4C4).w(0xB400).w(0x85C).w(0x3AAA).w(0x8F0).w(0xF5A4)); // LoadRoom
	c.callFar(4, 0x1F4A, Args().w(0x3)); // RoomLoop
	c.callFar(22, 0x17C2, Args()); // FreeRoom
	c.callFar(23, 0x2BE7, Args().w(0x1)); // SampleFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x440F)).w(0x1)); // SpriteSetFree
}

// procedure Room0BEnter   (2:09B9), derived by tools/derive_setup.py
void Room0BEnter(Ctx &c) {
	c.s8(g_numWaypoints, 3);
	c.s16(g_waypoints, 0x14D);
	c.s16(g_waypoints + 2, 0xDF);
	c.s8(g_numObjects, 8);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	c.callFar(2, 0x3818, Args().w(0xB).w(0x281).w(0xA7ED).w(0x85E).w(0xEC02).w(0x8F0).w(0xF9A8)); // LoadRoom
	c.callFar(4, 0x1F4A, Args().w(0x5)); // RoomLoop
	c.callFar(22, 0x17C2, Args()); // FreeRoom
	c.callFar(24, 0x3D65, Args().p(c.ds(0x440F)).w(0x4)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4786)).w(0x4)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4AFD)).w(0x4)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4E74)).w(0x4)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x51EB)).w(0x4)); // SpriteSetFree
	c.callFar(23, 0x2BE7, Args().w(0x1)); // SampleFree
	c.callFar(23, 0x2BE7, Args().w(0x2)); // SampleFree
}

// procedure Room0CEnter   (2:0A48), derived by tools/derive_setup.py
void Room0CEnter(Ctx &c) {
	c.s8(g_numWaypoints, 4);
	c.s16(g_waypoints, 0x1BF);
	c.s16(g_waypoints + 2, 0x13D);
	c.s16(g_waypoints + 4, 0xC1);
	c.s16(g_waypoints + 6, 0x143);
	c.s8(g_numObjects, 3);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	c.callFar(2, 0x3818, Args().w(0xC).w(0x285).w(0x2B24).w(0x85E).w(0xAD92).w(0x8F0).w(0xFDAC)); // LoadRoom
	c.callFar(4, 0x1F4A, Args().w(0xC)); // RoomLoop
	c.callFar(22, 0x17C2, Args()); // FreeRoom
	c.callFar(23, 0x2BE7, Args().w(0x1)); // SampleFree
	c.callFar(23, 0x2BE7, Args().w(0x2)); // SampleFree
	c.callFar(23, 0x2BE7, Args().w(0x3)); // SampleFree
	c.callFar(23, 0x2BE7, Args().w(0x4)); // SampleFree
	c.callFar(23, 0x2BE7, Args().w(0x5)); // SampleFree
	c.callFar(23, 0x2BE7, Args().w(0x6)); // SampleFree
	c.callFar(23, 0x2BE7, Args().w(0x7)); // SampleFree
	c.callFar(23, 0x2BE7, Args().w(0x8)); // SampleFree
	c.callFar(23, 0x2BE7, Args().w(0x9)); // SampleFree
	c.callFar(23, 0x2BE7, Args().w(0xA)); // SampleFree
}

// procedure Room0DEnter   (2:0ADF), derived by tools/derive_setup.py
void Room0DEnter(Ctx &c) {
	c.s8(g_numWaypoints, 4);
	c.s16(g_waypoints, 0xAC);
	c.s16(g_waypoints + 2, 0x141);
	c.s16(g_waypoints + 4, 0x1AA);
	c.s16(g_waypoints + 6, 0x13B);
	c.s8(g_numObjects, 3);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	c.callFar(2, 0x3818, Args().w(0xD).w(0x288).w(0xA1AA).w(0x85E).w(0x8E2E).w(0x8F0).w(0xFDAC)); // LoadRoom
	c.callFar(4, 0x1F4A, Args().w(0x7)); // RoomLoop
	c.callFar(22, 0x17C2, Args()); // FreeRoom
	c.callFar(23, 0x2BE7, Args().w(0x1)); // SampleFree
	c.callFar(23, 0x2BE7, Args().w(0x2)); // SampleFree
	c.callFar(23, 0x2BE7, Args().w(0x3)); // SampleFree
	c.callFar(23, 0x2BE7, Args().w(0x4)); // SampleFree
	c.callFar(23, 0x2BE7, Args().w(0x5)); // SampleFree
}

// procedure Room0EEnter   (2:0B53), derived by tools/derive_setup.py
void Room0EEnter(Ctx &c) {
	if (c.g8(g_flags + flag::ROOM0E_HOLE_DUG_GFX)) {
		c.s8(g_numWaypoints, 6);
		c.s16(g_waypoints, 0x1BF);
		c.s16(g_waypoints + 2, 0x13D);
		c.s16(g_waypoints + 4, 0xE3);
		c.s16(g_waypoints + 6, 0x143);
		c.s16(g_waypoints + 8, 0xE3);
		c.s16(g_waypoints + 0xA, 0x157);
		c.s16(g_waypoints + 0xC, 0xC0);
		c.s16(g_waypoints + 0xE, 0x143);
	} else {
		c.s8(g_numWaypoints, 4);
		c.s16(g_waypoints, 0x1BF);
		c.s16(g_waypoints + 2, 0x13D);
		c.s16(g_waypoints + 4, 0xC1);
		c.s16(g_waypoints + 6, 0x143);
	}
	c.s8(g_numObjects, 3);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	if (c.g8(g_flags + flag::ROOM0E_HOLE_DUG_GFX)) {
		c.callFar(2, 0x3818, Args().w(0xE).w(0x28C).w(0x1930).w(0x85E).w(0x6F20).w(0x8F0).w(0xFDAC)); // LoadRoom
	} else {
		c.callFar(2, 0x3818, Args().w(0xE).w(0x28C).w(0x1930).w(0x85E).w(0xAD92).w(0x8F0).w(0xFDAC)); // LoadRoom
	}
	c.callFar(4, 0x1F4A, Args().w(0x8)); // RoomLoop
	c.callFar(22, 0x17C2, Args()); // FreeRoom
	c.callFar(23, 0x2BE7, Args().w(0x1)); // SampleFree
	c.callFar(23, 0x2BE7, Args().w(0x2)); // SampleFree
	c.callFar(23, 0x2BE7, Args().w(0x3)); // SampleFree
	c.callFar(23, 0x2BE7, Args().w(0x4)); // SampleFree
	c.callFar(23, 0x2BE7, Args().w(0x5)); // SampleFree
	c.callFar(23, 0x2BE7, Args().w(0x6)); // SampleFree
	c.callFar(23, 0x2BE7, Args().w(0x7)); // SampleFree
}

// procedure Room0FaEnter   (2:0CC2), derived by tools/derive_setup.py
void Room0FaEnter(Ctx &c) {
	c.s8(g_numWaypoints, 3);
	c.s16(g_waypoints, 0xFA);
	c.s16(g_waypoints + 2, 0x132);
	c.s8(g_numObjects, 8);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	c.callFar(2, 0x3818, Args().w(0xF).w(0x535).w(0x3441).w(0x859).w(0x349A).w(0x8F0).w(0xF9A8)); // LoadRoom
	c.callFar(4, 0x1F4A, Args().w(0x5)); // RoomLoop
	c.callFar(22, 0x17C2, Args()); // FreeRoom
	c.callFar(23, 0x2BE7, Args().w(0x1)); // SampleFree
	c.callFar(23, 0x2BE7, Args().w(0x2)); // SampleFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x440F)).w(0x4)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4786)).w(0x4)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4AFD)).w(0x4)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4E74)).w(0x4)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x51EB)).w(0x4)); // SpriteSetFree
}

// procedure Room0FbEnter   (2:0C35), derived by tools/derive_setup.py
void Room0FbEnter(Ctx &c) {
	c.s8(g_numWaypoints, 3);
	c.s16(g_waypoints, 0xFA);
	c.s16(g_waypoints + 2, 0x132);
	c.s8(g_numObjects, 9);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	c.callFar(2, 0x3818, Args().w(0xF).w(0x28F).w(0x9134).w(0x85E).w(0x4F2E).w(0x8F0).w(0xF9A8)); // LoadRoom
	c.callFar(4, 0x1F4A, Args().w(0x5)); // RoomLoop
	c.callFar(22, 0x17C2, Args()); // FreeRoom
	c.callFar(24, 0x3D65, Args().p(c.ds(0x440F)).w(0x4)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4786)).w(0x4)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4AFD)).w(0x4)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4E74)).w(0x4)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x51EB)).w(0x4)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x5562)).w(0x1)); // SpriteSetFree
}

// procedure Room10Enter   (2:0D51), derived by tools/derive_setup.py
void Room10Enter(Ctx &c) {
	c.s8(g_numWaypoints, 2);
	c.s8(g_numObjects, 3);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	c.callFar(2, 0x3818, Args().w(0x10).w(0x293).w(0xD9A).w(0x858).w(0x3B00).w(0x8F1).w(0x1B0)); // LoadRoom
	c.callFar(4, 0x1F4A, Args().w(0x3)); // RoomLoop
	c.callFar(22, 0x17C2, Args()); // FreeRoom
}

// procedure Room11Enter   (2:0D8A), derived by tools/derive_setup.py
void Room11Enter(Ctx &c) {
	c.s8(g_numWaypoints, 4);
	c.s16(g_waypoints, 0xAC);
	c.s16(g_waypoints + 2, 0x141);
	c.s16(g_waypoints + 4, 0x189);
	c.s16(g_waypoints + 6, 0x15A);
	c.s8(g_numObjects, 3);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	c.callFar(2, 0x3818, Args().w(0x11).w(0x294).w(0x122B).w(0x85E).w(0x2FC4).w(0x8F0).w(0xFDAC)); // LoadRoom
	c.callFar(4, 0x1F4A, Args().w(0x7)); // RoomLoop
	c.callFar(22, 0x17C2, Args()); // FreeRoom
	c.callFar(23, 0x2BE7, Args().w(0x1)); // SampleFree
	c.callFar(23, 0x2BE7, Args().w(0x2)); // SampleFree
	c.callFar(23, 0x2BE7, Args().w(0x3)); // SampleFree
	c.callFar(23, 0x2BE7, Args().w(0x4)); // SampleFree
}

// procedure Room12Enter   (2:0DF7), derived by tools/derive_setup.py
void Room12Enter(Ctx &c) {
	c.s8(g_numWaypoints, 4);
	c.s16(g_waypoints, 0x1BF);
	c.s16(g_waypoints + 2, 0x13D);
	c.s16(g_waypoints + 4, 0xC1);
	c.s16(g_waypoints + 6, 0x143);
	c.s8(g_numObjects, 4);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	c.callFar(2, 0x3818, Args().w(0x12).w(0x297).w(0x85A0).w(0x85E).w(0xAD92).w(0x8F0).w(0xFDAC)); // LoadRoom
	c.callFar(4, 0x1F4A, Args().w(0x6)); // RoomLoop
	c.callFar(22, 0x17C2, Args()); // FreeRoom
	c.callFar(24, 0x3D65, Args().p(c.ds(0x440F)).w(0x1)); // SpriteSetFree
	c.callFar(23, 0x2BE7, Args().w(0x1)); // SampleFree
	c.callFar(23, 0x2BE7, Args().w(0x2)); // SampleFree
	c.callFar(23, 0x2BE7, Args().w(0x3)); // SampleFree
	c.callFar(23, 0x2BE7, Args().w(0x4)); // SampleFree
}

// procedure Room13Enter   (2:0E70), derived by tools/derive_setup.py
void Room13Enter(Ctx &c) {
	c.s8(g_numWaypoints, 4);
	c.s16(g_waypoints, 0x1BF);
	c.s16(g_waypoints + 2, 0x13D);
	c.s16(g_waypoints + 4, 0xC1);
	c.s16(g_waypoints + 6, 0x143);
	c.s8(g_numObjects, 4);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	c.callFar(2, 0x3818, Args().w(0x13).w(0x29A).w(0xFF37).w(0x85E).w(0xAD92).w(0x8F0).w(0xFDAC)); // LoadRoom
	c.callFar(4, 0x1F4A, Args().w(0x7)); // RoomLoop
	c.callFar(22, 0x17C2, Args()); // FreeRoom
	c.callFar(23, 0x2BE7, Args().w(0x1)); // SampleFree
	c.callFar(23, 0x2BE7, Args().w(0x2)); // SampleFree
	c.callFar(23, 0x2BE7, Args().w(0x3)); // SampleFree
	c.callFar(23, 0x2BE7, Args().w(0x4)); // SampleFree
	c.callFar(23, 0x2BE7, Args().w(0x5)); // SampleFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x440F)).w(0x1)); // SpriteSetFree
}

// procedure Room14Enter   (2:0EF0), derived by tools/derive_setup.py
void Room14Enter(Ctx &c) {
	c.s8(g_numWaypoints, 2);
	c.s8(g_numObjects, 9);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	c.callFar(2, 0x3818, Args().w(0x14).w(0x29E).w(0x7668).w(0x85E).w(0x106C).w(0x8F0).w(0xF9A8)); // LoadRoom
	c.callFar(4, 0x1F4A, Args().w(0x5)); // RoomLoop
	c.callFar(22, 0x17C2, Args()); // FreeRoom
	c.callFar(24, 0x3D65, Args().p(c.ds(0x440F)).w(0x4)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4786)).w(0x4)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4AFD)).w(0x4)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4E74)).w(0x4)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x51EB)).w(0x4)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x5562)).w(0x4)); // SpriteSetFree
	c.callFar(23, 0x2BE7, Args().w(0x1)); // SampleFree
	c.callFar(23, 0x2BE7, Args().w(0x2)); // SampleFree
}

// procedure Room15Enter   (2:0F7F), derived by tools/derive_setup.py
void Room15Enter(Ctx &c) {
	c.s8(g_numWaypoints, 2);
	c.s8(g_numObjects, 4);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	c.callFar(2, 0x3818, Args().w(0x15).w(0x2A1).w(0xF903).w(0x858).w(0x3B00).w(0x8F1).w(0x5B4)); // LoadRoom
	c.callFar(4, 0x1F4A, Args().w(0x4)); // RoomLoop
	c.callFar(22, 0x17C2, Args()); // FreeRoom
	c.callFar(24, 0x3D65, Args().p(c.ds(0x440F)).w(0x2)); // SpriteSetFree
}

// procedure Room16Enter   (2:0FC4), derived by tools/derive_setup.py
void Room16Enter(Ctx &c) {
	c.s8(g_numWaypoints, 10);
	c.s16(g_waypoints, 0x115);
	c.s16(g_waypoints + 2, 0x140);
	c.s16(g_waypoints + 4, 0x115);
	c.s16(g_waypoints + 6, 0x11A);
	c.s16(g_waypoints + 8, 0x152);
	c.s16(g_waypoints + 0xA, 0x122);
	c.s16(g_waypoints + 0xC, 0x102);
	c.s16(g_waypoints + 0xE, 0x10B);
	c.s16(g_waypoints + 0x10, 0x115);
	c.s16(g_waypoints + 0x12, 0xFF);
	c.s16(g_waypoints + 0x14, 0xEB);
	c.s16(g_waypoints + 0x16, 0xF4);
	c.s16(g_waypoints + 0x18, 0xD7);
	c.s16(g_waypoints + 0x1A, 0xF1);
	c.s16(g_waypoints + 0x1C, 0x136);
	c.s16(g_waypoints + 0x1E, 0xF1);
	c.s8(g_numObjects, 5);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	c.callFar(2, 0x3818, Args().w(0x16).w(0x2A4).w(0xE532).w(0x85C).w(0x193C).w(0x8F1).w(0x9B8)); // LoadRoom
	c.callFar(4, 0x1F4A, Args().w(0x9)); // RoomLoop
	c.callFar(22, 0x17C2, Args()); // FreeRoom
	c.callFar(24, 0x3D65, Args().p(c.ds(0x440F)).w(0x1)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4786)).w(0x14)); // SpriteSetFree
}

// procedure Room17Enter   (2:1075), derived by tools/derive_setup.py
void Room17Enter(Ctx &c) {
	c.s8(g_numWaypoints, 2);
	c.s8(g_numObjects, 9);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	c.callFar(2, 0x3818, Args().w(0x17).w(0x2A7).w(0xBA1F).w(0x858).w(0x3B00).w(0x8F1).w(0xDBC)); // LoadRoom
	c.callFar(4, 0x1F4A, Args().w(0x2)); // RoomLoop
	c.callFar(22, 0x17C2, Args()); // FreeRoom
	c.callFar(24, 0x3D65, Args().p(c.ds(0x440F)).w(0x4)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4786)).w(0x8)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4AFD)).w(0x7)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4E74)).w(0x2)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x51EB)).w(0x1)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x5562)).w(0x1)); // SpriteSetFree
}

// procedure Room18Enter   (2:10F6), derived by tools/derive_setup.py
void Room18Enter(Ctx &c) {
	c.s8(g_numWaypoints, 11);
	c.s16(g_waypoints, 0x97);
	c.s16(g_waypoints + 2, 0x186);
	c.s16(g_waypoints + 4, 0x97);
	c.s16(g_waypoints + 6, 0x164);
	c.s16(g_waypoints + 8, 0x128);
	c.s16(g_waypoints + 0xA, 0x17A);
	c.s16(g_waypoints + 0xC, 0x128);
	c.s16(g_waypoints + 0xE, 0x15C);
	c.s16(g_waypoints + 0x10, 0x1A2);
	c.s16(g_waypoints + 0x12, 0x17A);
	c.s16(g_waypoints + 0x14, 0x202);
	c.s16(g_waypoints + 0x16, 0x175);
	c.s16(g_waypoints + 0x18, 0x261);
	c.s16(g_waypoints + 0x1A, 0x186);
	c.s16(g_waypoints + 0x1C, 0x23F);
	c.s16(g_waypoints + 0x1E, 0x16B);
	c.s16(g_waypoints + 0x20, 0x261);
	c.s16(g_waypoints + 0x22, 0x14C);
	c.s8(g_numObjects, 7);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	c.callFar(2, 0x3818, Args().w(0x18).w(0x4C7).w(0xE1C9).w(0x85B).w(0xF51A).w(0x8F1).w(0x11C0)); // LoadRoom
	c.callFar(4, 0x1F4A, Args().w(0x5)); // RoomLoop
	c.callFar(22, 0x17C2, Args()); // FreeRoom
	c.callFar(24, 0x3D65, Args().p(c.ds(0x440F)).w(0x4)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4786)).w(0x5)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4AFD)).w(0xE)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4E74)).w(0x1)); // SpriteSetFree
}

// procedure Room19Enter   (2:11CB), derived by tools/derive_setup.py
void Room19Enter(Ctx &c) {
	c.s8(g_numWaypoints, 10);
	c.s16(g_waypoints, 0x76);
	c.s16(g_waypoints + 2, 0x15F);
	c.s16(g_waypoints + 4, 0x121);
	c.s16(g_waypoints + 6, 0x168);
	c.s16(g_waypoints + 8, 0x121);
	c.s16(g_waypoints + 0xA, 0x141);
	c.s16(g_waypoints + 0xC, 0x1B3);
	c.s16(g_waypoints + 0xE, 0x13D);
	c.s16(g_waypoints + 0x10, 0x20F);
	c.s16(g_waypoints + 0x12, 0x12B);
	c.s16(g_waypoints + 0x14, 0x21E);
	c.s16(g_waypoints + 0x16, 0x11C);
	c.s16(g_waypoints + 0x18, 0x78);
	c.s16(g_waypoints + 0x1A, 0x15F);
	c.s16(g_waypoints + 0x1C, 0x56);
	c.s16(g_waypoints + 0x1E, 0x13D);
	c.s8(g_numObjects, 4);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	c.callFar(2, 0x3818, Args().w(0x19).w(0x4CA).w(0xF86B).w(0x85B).w(0xCDE5).w(0x8F1).w(0x15C4)); // LoadRoom
	c.callFar(4, 0x1F4A, Args().w(0xB)); // RoomLoop
	c.callFar(22, 0x17C2, Args()); // FreeRoom
	c.callFar(23, 0x2BE7, Args().w(0x1)); // SampleFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x440F)).w(0x1)); // SpriteSetFree
}

// procedure Room1AEnter   (2:1277), derived by tools/derive_setup.py
void Room1AEnter(Ctx &c) {
	c.s8(g_numWaypoints, 4);
	c.s16(g_waypoints, 0xBC);
	c.s16(g_waypoints + 2, 0x184);
	c.s16(g_waypoints + 4, 0xBC);
	c.s16(g_waypoints + 6, 0x172);
	c.s8(g_numObjects, 4);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	c.callFar(2, 0x3818, Args().w(0x1A).w(0x4CE).w(0x43AB).w(0x85B).w(0xAD2A).w(0x8F1).w(0x19C8)); // LoadRoom
	c.callFar(4, 0x1F4A, Args().w(0x7)); // RoomLoop
	c.callFar(22, 0x17C2, Args()); // FreeRoom
	c.callFar(24, 0x3D65, Args().p(c.ds(0x440F)).w(0x1)); // SpriteSetFree
}

// procedure Room1BEnter   (2:12D4), derived by tools/derive_setup.py
void Room1BEnter(Ctx &c) {
	c.s8(g_numWaypoints, 16);
	c.s16(g_waypoints, 0xA8);
	c.s16(g_waypoints + 2, 0xBA);
	c.s16(g_waypoints + 4, 0x97);
	c.s16(g_waypoints + 6, 0xCB);
	c.s16(g_waypoints + 8, 0x84);
	c.s16(g_waypoints + 0xA, 0xCB);
	c.s16(g_waypoints + 0xC, 0x7C);
	c.s16(g_waypoints + 0xE, 0xD3);
	c.s16(g_waypoints + 0x10, 0x67);
	c.s16(g_waypoints + 0x12, 0xD3);
	c.s16(g_waypoints + 0x14, 0x63);
	c.s16(g_waypoints + 0x16, 0xD7);
	c.s16(g_waypoints + 0x18, 0xA);
	c.s16(g_waypoints + 0x1A, 0xD7);
	c.s16(g_waypoints + 0x1C, 0xA);
	c.s16(g_waypoints + 0x1E, 0x13D);
	c.s16(g_waypoints + 0x20, 0x79);
	c.s16(g_waypoints + 0x22, 0x159);
	c.s16(g_waypoints + 0x24, 0xCE);
	c.s16(g_waypoints + 0x26, 0x15F);
	c.s16(g_waypoints + 0x28, 0x1B4);
	c.s16(g_waypoints + 0x2A, 0x15F);
	c.s16(g_waypoints + 0x2C, 0x276);
	c.s16(g_waypoints + 0x2E, 0x13B);
	c.s16(g_waypoints + 0x30, 0x276);
	c.s16(g_waypoints + 0x32, 0xFF);
	c.s16(g_waypoints + 0x34, 0x21C);
	c.s16(g_waypoints + 0x36, 0xFF);
	c.s8(g_numObjects, 5);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	c.callFar(2, 0x3818, Args().w(0x1B).w(0x2AA).w(0xD7B9).w(0x85D).w(0xE640).w(0x8F1).w(0x1DCC)); // LoadRoom
	c.callFar(4, 0x1F4A, Args().w(0xA)); // RoomLoop
	c.callFar(24, 0x3D65, Args().p(c.ds(0x440F)).w(0x1)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4786)).w(0x4)); // SpriteSetFree
	c.callFar(23, 0x2BE7, Args().w(0x1)); // SampleFree
	c.callFar(23, 0x2BE7, Args().w(0x2)); // SampleFree
	c.callFar(22, 0x17C2, Args()); // FreeRoom
}

// procedure Room1CEnter   (2:13DB), derived by tools/derive_setup.py
void Room1CEnter(Ctx &c) {
	c.s8(g_numWaypoints, 8);
	c.s16(g_waypoints, 0xB9);
	c.s16(g_waypoints + 2, 0x164);
	c.s16(g_waypoints + 4, 0x10D);
	c.s16(g_waypoints + 6, 0x164);
	c.s16(g_waypoints + 8, 0x11C);
	c.s16(g_waypoints + 0xA, 0x155);
	c.s16(g_waypoints + 0xC, 0x132);
	c.s16(g_waypoints + 0xE, 0x11E);
	c.s16(g_waypoints + 0x10, 0x1B3);
	c.s16(g_waypoints + 0x12, 0x9D);
	c.s16(g_waypoints + 0x14, 0x8F);
	c.s16(g_waypoints + 0x16, 0x164);
	c.s8(g_numObjects, 3);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	c.callFar(2, 0x3818, Args().w(0x1C).w(0x2AD).w(0xE1F8).w(0x85D).w(0xC215).w(0x8F1).w(0x21D0)); // LoadRoom
	c.callFar(4, 0x1F4A, Args().w(0x7)); // RoomLoop
	c.callFar(23, 0x2BE7, Args().w(0x1)); // SampleFree
	c.callFar(22, 0x17C2, Args()); // FreeRoom
}

// procedure Room1DEnter   (2:1463), derived by tools/derive_setup.py
void Room1DEnter(Ctx &c) {
	c.s8(g_numWaypoints, 12);
	c.s16(g_waypoints, 0x86);
	c.s16(g_waypoints + 2, 0x15D);
	c.s16(g_waypoints + 4, 0xFF);
	c.s16(g_waypoints + 6, 0x148);
	c.s16(g_waypoints + 8, 0xFF);
	c.s16(g_waypoints + 0xA, 0x121);
	c.s16(g_waypoints + 0xC, 0x7E);
	c.s16(g_waypoints + 0xE, 0x118);
	c.s16(g_waypoints + 0x10, 0x58);
	c.s16(g_waypoints + 0x12, 0x118);
	c.s16(g_waypoints + 0x14, 0x44);
	c.s16(g_waypoints + 0x16, 0x104);
	c.s16(g_waypoints + 0x18, 0x7E);
	c.s16(g_waypoints + 0x1A, 0xCA);
	c.s16(g_waypoints + 0x1C, 0xBF);
	c.s16(g_waypoints + 0x1E, 0xB0);
	c.s16(g_waypoints + 0x20, 0xC9);
	c.s16(g_waypoints + 0x22, 0xA6);
	c.s16(g_waypoints + 0x24, 0xC3);
	c.s16(g_waypoints + 0x26, 0xA0);
	c.s8(g_numObjects, 3);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	c.callFar(2, 0x3818, Args().w(0x1D).w(0x2B1).w(0xA5FA).w(0x85D).w(0x9C83).w(0x8F1).w(0x25D4)); // LoadRoom
	c.callFar(4, 0x1F4A, Args().w(0x3)); // RoomLoop
	c.callFar(22, 0x17C2, Args()); // FreeRoom
}

// procedure Room1EEnter   (2:1514), derived by tools/derive_setup.py
void Room1EEnter(Ctx &c) {
	c.s8(g_numWaypoints, 12);
	c.s16(g_waypoints, 0x49);
	c.s16(g_waypoints + 2, 0x134);
	c.s16(g_waypoints + 4, 0x5C);
	c.s16(g_waypoints + 6, 0xE2);
	c.s16(g_waypoints + 8, 0x5C);
	c.s16(g_waypoints + 0xA, 0xC3);
	c.s16(g_waypoints + 0xC, 0x9E);
	c.s16(g_waypoints + 0xE, 0xDE);
	c.s16(g_waypoints + 0x10, 0x9F);
	c.s16(g_waypoints + 0x12, 0xD0);
	c.s16(g_waypoints + 0x14, 0x129);
	c.s16(g_waypoints + 0x16, 0xD0);
	c.s16(g_waypoints + 0x18, 0x87);
	c.s16(g_waypoints + 0x1A, 0x172);
	c.s16(g_waypoints + 0x1C, 0x168);
	c.s16(g_waypoints + 0x1E, 0xC4);
	c.s16(g_waypoints + 0x20, 0x19A);
	c.s16(g_waypoints + 0x22, 0xA9);
	c.s16(g_waypoints + 0x24, 0x1C6);
	c.s16(g_waypoints + 0x26, 0x97);
	c.s8(g_numObjects, 3);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	c.callFar(2, 0x3818, Args().w(0x1E).w(0x2B5).w(0x3A61).w(0x85D).w(0x7791).w(0x8F1).w(0x29D8)); // LoadRoom
	c.callFar(4, 0x1F4A, Args().w(0xA)); // RoomLoop
	c.callFar(22, 0x17C2, Args()); // FreeRoom
	c.callFar(23, 0x2BE7, Args().w(0x1)); // SampleFree
}

// procedure Room1FEnter   (2:15CC), derived by tools/derive_setup.py
void Room1FEnter(Ctx &c) {
	c.s8(g_numWaypoints, 9);
	c.s16(g_waypoints, 0x29);
	c.s16(g_waypoints + 2, 0x16E);
	c.s16(g_waypoints + 4, 0x88);
	c.s16(g_waypoints + 6, 0x157);
	c.s16(g_waypoints + 8, 0xA8);
	c.s16(g_waypoints + 0xA, 0x143);
	c.s16(g_waypoints + 0xC, 0xA8);
	c.s16(g_waypoints + 0xE, 0x137);
	c.s16(g_waypoints + 0x10, 0x9B);
	c.s16(g_waypoints + 0x12, 0x12C);
	c.s16(g_waypoints + 0x14, 0x88);
	c.s16(g_waypoints + 0x16, 0x138);
	c.s16(g_waypoints + 0x18, 0x80);
	c.s16(g_waypoints + 0x1A, 0x130);
	c.s8(g_numObjects, 3);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	c.callFar(2, 0x3818, Args().w(0x1F).w(0x538).w(0xAFF5).w(0x859).w(0x126E).w(0x8F1).w(0x2DDC)); // LoadRoom
	c.callFar(4, 0x1F4A, Args().w(0x3)); // RoomLoop
	c.callFar(22, 0x17C2, Args()); // FreeRoom
}

// procedure Room20aEnter   (2:17A4), derived by tools/derive_setup.py
void Room20aEnter(Ctx &c) {
	c.s8(g_numWaypoints, 2);
	c.s8(g_numObjects, 6);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	c.callFar(2, 0x3818, Args().w(0x20).w(0x2E8).w(0xEBA1).w(0x858).w(0x3B00).w(0x8F1).w(0x31E0)); // LoadRoom
	c.callFar(4, 0x1F4A, Args().w(0x0)); // RoomLoop
	c.callFar(22, 0x17C2, Args()); // FreeRoom
	c.callFar(24, 0x3D65, Args().p(c.ds(0x440F)).w(0x1)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4786)).w(0x1)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4AFD)).w(0x1)); // SpriteSetFree
}

// procedure Room20bEnter   (2:1659), derived by tools/derive_setup.py
void Room20bEnter(Ctx &c) {
	c.s8(g_numWaypoints, 19);
	c.s16(g_waypoints, 0x14F);
	c.s16(g_waypoints + 2, 0x15D);
	c.s16(g_waypoints + 4, 0xF9);
	c.s16(g_waypoints + 6, 0x142);
	c.s16(g_waypoints + 8, 0xFB);
	c.s16(g_waypoints + 0xA, 0x142);
	c.s16(g_waypoints + 0xC, 0xFB);
	c.s16(g_waypoints + 0xE, 0x139);
	c.s16(g_waypoints + 0x10, 0x166);
	c.s16(g_waypoints + 0x12, 0x139);
	c.s16(g_waypoints + 0x14, 0x166);
	c.s16(g_waypoints + 0x16, 0x142);
	c.s16(g_waypoints + 0x18, 0x16A);
	c.s16(g_waypoints + 0x1A, 0x142);
	c.s16(g_waypoints + 0x1C, 0x189);
	c.s16(g_waypoints + 0x1E, 0x154);
	c.s16(g_waypoints + 0x20, 0x189);
	c.s16(g_waypoints + 0x22, 0x15F);
	c.s16(g_waypoints + 0x24, 0x133);
	c.s16(g_waypoints + 0x26, 0x154);
	c.s16(g_waypoints + 0x28, 0x133);
	c.s16(g_waypoints + 0x2A, 0x15F);
	c.s16(g_waypoints + 0x2C, 0xB9);
	c.s16(g_waypoints + 0x2E, 0x154);
	c.s16(g_waypoints + 0x30, 0xB9);
	c.s16(g_waypoints + 0x32, 0x164);
	c.s16(g_waypoints + 0x34, 0x10E);
	c.s16(g_waypoints + 0x36, 0x154);
	c.s16(g_waypoints + 0x38, 0x10E);
	c.s16(g_waypoints + 0x3A, 0x164);
	c.s16(g_waypoints + 0x3C, 0x28);
	c.s16(g_waypoints + 0x3E, 0x157);
	c.s16(g_waypoints + 0x40, 0x90);
	c.s16(g_waypoints + 0x42, 0x157);
	c.s8(g_numObjects, 6);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	if (c.g8(g_flags + flag::ROOM20_LIGHT_TOWERS_ACTIVE)) {
		c.callFar(2, 0x3818, Args().w(0x20).w(0x540).w(0x1705).w(0x858).w(0x7A1E).w(0x8F1).w(0x31E0)); // LoadRoom
	} else {
		c.callFar(2, 0x3818, Args().w(0x20).w(0x53C).w(0x71A8).w(0x858).w(0x7A1E).w(0x8F1).w(0x31E0)); // LoadRoom
	}
	c.callFar(4, 0x1F4A, Args().w(0x11)); // RoomLoop
	c.callFar(22, 0x17C2, Args()); // FreeRoom
	c.callFar(24, 0x3D65, Args().p(c.ds(0x440F)).w(0x1)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4786)).w(0x1)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4AFD)).w(0x1)); // SpriteSetFree
}

// procedure Room21Enter   (2:1801), derived by tools/derive_setup.py
void Room21Enter(Ctx &c) {
	c.s8(g_numWaypoints, 2);
	c.s8(g_numObjects, 3);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	c.callFar(2, 0x3818, Args().w(0x21).w(0x4D1).w(0x2C55).w(0x858).w(0x3B00).w(0x8F1).w(0x35E4)); // LoadRoom
	c.callFar(4, 0x1F4A, Args().w(0x4)); // RoomLoop
	c.callFar(22, 0x17C2, Args()); // FreeRoom
}

// procedure Room22Enter   (2:183A), derived by tools/derive_setup.py
void Room22Enter(Ctx &c) {
	c.s8(g_numWaypoints, 2);
	c.s8(g_numObjects, 3);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	if (c.g8(g_flags + flag::ROOM22_ESCAPE_CUTSCENE_PENDING)) {
		c.callFar(2, 0x3818, Args().w(0x22).w(0x2EC).w(0x80C7).w(0x858).w(0x3B00).w(0x8F1).w(0x39E8)); // LoadRoom
	} else {
		c.callFar(2, 0x3818, Args().w(0x22).w(0x4D4).w(0xEB3A).w(0x858).w(0x3B00).w(0x8F1).w(0x39E8)); // LoadRoom
	}
	c.callFar(4, 0x1F4A, Args().w(0x0)); // RoomLoop
	c.callFar(22, 0x17C2, Args()); // FreeRoom
	c.callFar(23, 0x2BE7, Args().w(0x1)); // SampleFree
}

// procedure Room23Enter   (2:189C), derived by tools/derive_setup.py
void Room23Enter(Ctx &c) {
	c.s8(g_numWaypoints, 16);
	c.s16(g_waypoints, 0x3B);
	c.s16(g_waypoints + 2, 0x188);
	c.s16(g_waypoints + 4, 0xB0);
	c.s16(g_waypoints + 6, 0x14F);
	c.s16(g_waypoints + 8, 0xF7);
	c.s16(g_waypoints + 0xA, 0x136);
	c.s16(g_waypoints + 0xC, 0xF7);
	c.s16(g_waypoints + 0xE, 0x11E);
	c.s16(g_waypoints + 0x10, 0x137);
	c.s16(g_waypoints + 0x12, 0x14F);
	c.s16(g_waypoints + 0x14, 0x1DD);
	c.s16(g_waypoints + 0x16, 0x14F);
	c.s16(g_waypoints + 0x18, 0x1FB);
	c.s16(g_waypoints + 0x1A, 0x131);
	c.s16(g_waypoints + 0x1C, 0x1FB);
	c.s16(g_waypoints + 0x1E, 0x11B);
	c.s16(g_waypoints + 0x20, 0x1F5);
	c.s16(g_waypoints + 0x22, 0x145);
	c.s16(g_waypoints + 0x24, 0x1E5);
	c.s16(g_waypoints + 0x26, 0x105);
	c.s16(g_waypoints + 0x28, 0x1F5);
	c.s16(g_waypoints + 0x2A, 0x16D);
	c.s16(g_waypoints + 0x2C, 0x20C);
	c.s16(g_waypoints + 0x2E, 0x184);
	c.s16(g_waypoints + 0x30, 0x24A);
	c.s16(g_waypoints + 0x32, 0x184);
	c.s16(g_waypoints + 0x34, 0x275);
	c.s16(g_waypoints + 0x36, 0x15F);
	c.s8(g_numObjects, 6);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	c.callFar(2, 0x3818, Args().w(0x23).w(0x2B8).w(0x9B5B).w(0x85D).w(0x53F7).w(0x8F1).w(0x3DEC)); // LoadRoom
	c.callFar(4, 0x1F4A, Args().w(0x8)); // RoomLoop
	c.callFar(22, 0x17C2, Args()); // FreeRoom
	c.callFar(24, 0x3D65, Args().p(c.ds(0x440F)).w(0x2)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4786)).w(0x1)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4AFD)).w(0x7)); // SpriteSetFree
}

// procedure Room24Enter   (2:19A1), derived by tools/derive_setup.py
void Room24Enter(Ctx &c) {
	c.s8(g_numWaypoints, 5);
	c.s16(g_waypoints, 0x10C);
	c.s16(g_waypoints + 2, 0x155);
	c.s16(g_waypoints + 4, 0x10C);
	c.s16(g_waypoints + 6, 0x18D);
	c.s16(g_waypoints + 8, 0x19C);
	c.s16(g_waypoints + 0xA, 0x121);
	c.s8(g_numObjects, 9);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	c.callFar(2, 0x3818, Args().w(0x24).w(0x2BB).w(0xBF1C).w(0x85D).w(0x3329).w(0x8F1).w(0x41F0)); // LoadRoom
	c.callFar(4, 0x1F4A, Args().w(0x9)); // RoomLoop
	c.callFar(22, 0x17C2, Args()); // FreeRoom
	c.callFar(23, 0x2BE7, Args().w(0x1)); // SampleFree
	c.callFar(23, 0x2BE7, Args().w(0x2)); // SampleFree
	c.callFar(23, 0x2BE7, Args().w(0x3)); // SampleFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x440F)).w(0x6)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4786)).w(0x2)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4AFD)).w(0x2)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4E74)).w(0x2)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x51EB)).w(0x1)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x5562)).w(0xD)); // SpriteSetFree
}

// procedure Room25aEnter   (2:1B5D), derived by tools/derive_setup.py
void Room25aEnter(Ctx &c) {
	c.s8(g_numWaypoints, 13);
	c.s16(g_waypoints, 0x1DA);
	c.s16(g_waypoints + 2, 0xF9);
	c.s16(g_waypoints + 4, 0x158);
	c.s16(g_waypoints + 6, 0xF9);
	c.s16(g_waypoints + 8, 0x112);
	c.s16(g_waypoints + 0xA, 0x10B);
	c.s16(g_waypoints + 0xC, 0xEE);
	c.s16(g_waypoints + 0xE, 0x114);
	c.s16(g_waypoints + 0x10, 0x173);
	c.s16(g_waypoints + 0x12, 0x114);
	c.s16(g_waypoints + 0x14, 0x184);
	c.s16(g_waypoints + 0x16, 0x125);
	c.s16(g_waypoints + 0x18, 0x18A);
	c.s16(g_waypoints + 0x1A, 0x12B);
	c.s16(g_waypoints + 0x1C, 0x1C6);
	c.s16(g_waypoints + 0x1E, 0x125);
	c.s16(g_waypoints + 0x20, 0xDD);
	c.s16(g_waypoints + 0x22, 0x125);
	c.s16(g_waypoints + 0x24, 0x1DA);
	c.s16(g_waypoints + 0x26, 0x111);
	c.s16(g_waypoints + 0x28, 0x1EE);
	c.s16(g_waypoints + 0x2A, 0x124);
	c.s8(g_numObjects, 10);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	c.callFar(2, 0x3818, Args().w(0x25).w(0x2C2).w(0x1FE).w(0x85D).w(0x656).w(0x8F1).w(0x45F4)); // LoadRoom
	c.callFar(4, 0x1F4A, Args().w(0x4)); // RoomLoop
	c.callFar(22, 0x17C2, Args()); // FreeRoom
	c.callFar(23, 0x2BE7, Args().w(0x1)); // SampleFree
	c.callFar(23, 0x2BE7, Args().w(0x2)); // SampleFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x440F)).w(0x1)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4786)).w(0x9)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4AFD)).w(0x2)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4E74)).w(0x1)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x51EB)).w(0x1)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x5562)).w(0xB)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x58D9)).w(0x6)); // SpriteSetFree
}

// procedure Room25bEnter   (2:1C7C), derived by tools/derive_setup.py
void Room25bEnter(Ctx &c) {
	c.s8(g_numWaypoints, 13);
	c.s16(g_waypoints, 0x1DA);
	c.s16(g_waypoints + 2, 0xF9);
	c.s16(g_waypoints + 4, 0x158);
	c.s16(g_waypoints + 6, 0xF9);
	c.s16(g_waypoints + 8, 0x112);
	c.s16(g_waypoints + 0xA, 0x10B);
	c.s16(g_waypoints + 0xC, 0xEE);
	c.s16(g_waypoints + 0xE, 0x114);
	c.s16(g_waypoints + 0x10, 0x173);
	c.s16(g_waypoints + 0x12, 0x114);
	c.s16(g_waypoints + 0x14, 0x184);
	c.s16(g_waypoints + 0x16, 0x125);
	c.s16(g_waypoints + 0x18, 0x18A);
	c.s16(g_waypoints + 0x1A, 0x12B);
	c.s16(g_waypoints + 0x1C, 0x1C6);
	c.s16(g_waypoints + 0x1E, 0x125);
	c.s16(g_waypoints + 0x20, 0xDD);
	c.s16(g_waypoints + 0x22, 0x125);
	c.s16(g_waypoints + 0x24, 0x1DA);
	c.s16(g_waypoints + 0x26, 0x111);
	c.s16(g_waypoints + 0x28, 0x1EE);
	c.s16(g_waypoints + 0x2A, 0x124);
	c.s8(g_numObjects, 9);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	c.callFar(2, 0x3818, Args().w(0x25).w(0x4D8).w(0x91C9).w(0x85D).w(0x656).w(0x8F1).w(0x45F4)); // LoadRoom
	c.callFar(4, 0x1F4A, Args().w(0x5)); // RoomLoop
	c.callFar(22, 0x17C2, Args()); // FreeRoom
	c.callFar(23, 0x2BE7, Args().w(0x1)); // SampleFree
	c.callFar(23, 0x2BE7, Args().w(0x2)); // SampleFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x440F)).w(0x9)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4786)).w(0x1)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4AFD)).w(0x2)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4E74)).w(0xB)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x51EB)).w(0x6)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x5562)).w(0x1)); // SpriteSetFree
}

// procedure Room25cEnter   (2:1A5B), derived by tools/derive_setup.py
void Room25cEnter(Ctx &c) {
	c.s8(g_numWaypoints, 13);
	c.s16(g_waypoints, 0x1DA);
	c.s16(g_waypoints + 2, 0xF9);
	c.s16(g_waypoints + 4, 0x158);
	c.s16(g_waypoints + 6, 0xF9);
	c.s16(g_waypoints + 8, 0x112);
	c.s16(g_waypoints + 0xA, 0x10B);
	c.s16(g_waypoints + 0xC, 0xEE);
	c.s16(g_waypoints + 0xE, 0x114);
	c.s16(g_waypoints + 0x10, 0x173);
	c.s16(g_waypoints + 0x12, 0x114);
	c.s16(g_waypoints + 0x14, 0x184);
	c.s16(g_waypoints + 0x16, 0x125);
	c.s16(g_waypoints + 0x18, 0x18A);
	c.s16(g_waypoints + 0x1A, 0x12B);
	c.s16(g_waypoints + 0x1C, 0x1C6);
	c.s16(g_waypoints + 0x1E, 0x125);
	c.s16(g_waypoints + 0x20, 0xDD);
	c.s16(g_waypoints + 0x22, 0x125);
	c.s16(g_waypoints + 0x24, 0x1DA);
	c.s16(g_waypoints + 0x26, 0x111);
	c.s16(g_waypoints + 0x28, 0x1EE);
	c.s16(g_waypoints + 0x2A, 0x124);
	c.s8(g_numObjects, 7);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	c.callFar(2, 0x3818, Args().w(0x25).w(0x2BE).w(0xF75D).w(0x85D).w(0x656).w(0x8F1).w(0x45F4)); // LoadRoom
	c.callFar(4, 0x1F4A, Args().w(0x4)); // RoomLoop
	c.callFar(22, 0x17C2, Args()); // FreeRoom
	c.callFar(23, 0x2BE7, Args().w(0x1)); // SampleFree
	c.callFar(23, 0x2BE7, Args().w(0x2)); // SampleFree
	c.callFar(23, 0x2BE7, Args().w(0x3)); // SampleFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x440F)).w(0x1)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4786)).w(0x9)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4AFD)).w(0x2)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4E74)).w(0x1)); // SpriteSetFree
}

// procedure Room26Enter   (2:1D8F), derived by tools/derive_setup.py
void Room26Enter(Ctx &c) {
	c.s8(g_numWaypoints, 10);
	c.s16(g_waypoints, 0x76);
	c.s16(g_waypoints + 2, 0x137);
	c.s16(g_waypoints + 4, 0xA2);
	c.s16(g_waypoints + 6, 0x14E);
	c.s16(g_waypoints + 8, 0xAC);
	c.s16(g_waypoints + 0xA, 0x158);
	c.s16(g_waypoints + 0xC, 0xE8);
	c.s16(g_waypoints + 0xE, 0x15E);
	c.s16(g_waypoints + 0x10, 0x121);
	c.s16(g_waypoints + 0x12, 0x164);
	c.s16(g_waypoints + 0x14, 0x149);
	c.s16(g_waypoints + 0x16, 0x16A);
	c.s16(g_waypoints + 0x18, 0x1B8);
	c.s16(g_waypoints + 0x1A, 0x16A);
	c.s16(g_waypoints + 0x1C, 0x25C);
	c.s16(g_waypoints + 0x1E, 0x14E);
	c.s8(g_numObjects, 4);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	c.callFar(2, 0x3818, Args().w(0x26).w(0x2C5).w(0x1085).w(0x85C).w(0xE3E6).w(0x8F1).w(0x49F8)); // LoadRoom
	c.callFar(4, 0x1F4A, Args().w(0x7)); // RoomLoop
	c.callFar(24, 0x3D65, Args().p(c.ds(0x440F)).w(0x1)); // SpriteSetFree
	c.callFar(22, 0x17C2, Args()); // FreeRoom
}

// procedure Room28Enter   (2:231E), derived by tools/derive_setup.py
void Room28Enter(Ctx &c) {
	c.s8(g_numWaypoints, 6);
	if (c.g8(g_flags + flag::SUSI_FED_ROOM28)) {
		if (c.g8(g_flags + flag::SUSI_JOINED_HERO)) {
			c.s16(g_waypoints, 0xE9);
			c.s16(g_waypoints + 2, 0x148);
			c.s16(g_waypoints + 4, 0xAF);
			c.s16(g_waypoints + 6, 0x11B);
			c.s16(g_waypoints + 8, 0xA9);
			c.s16(g_waypoints + 0xA, 0xF9);
			c.s16(g_waypoints + 0xC, 0xE9);
			c.s16(g_waypoints + 0xE, 0xFA);
		} else {
			c.s16(g_waypoints, 0xE9);
			c.s16(g_waypoints + 2, 0x148);
			c.s16(g_waypoints + 4, 0xE9);
			c.s16(g_waypoints + 6, 0x106);
			c.s16(g_waypoints + 8, 0xE9);
			c.s16(g_waypoints + 0xA, 0x11C);
			c.s16(g_waypoints + 0xC, 0xF5);
			c.s16(g_waypoints + 0xE, 0xFA);
		}
	} else {
		c.s16(g_waypoints, 0xE9);
		c.s16(g_waypoints + 2, 0x148);
		c.s16(g_waypoints + 4, 0xAF);
		c.s16(g_waypoints + 6, 0x11B);
		c.s16(g_waypoints + 8, 0xA9);
		c.s16(g_waypoints + 0xA, 0xF9);
		c.s16(g_waypoints + 0xC, 0xE9);
		c.s16(g_waypoints + 0xE, 0xFA);
	}
	c.s8(g_numObjects, 4);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	if (c.g8(g_flags + flag::SUSI_FED_ROOM28)) {
		if (c.g8(g_flags + flag::SUSI_JOINED_HERO)) {
			c.callFar(2, 0x3818, Args().w(0x28).w(0x2CD).w(0xDFAF).w(0x85C).w(0xA124).w(0x8F1).w(0x5200)); // LoadRoom
		} else {
			c.callFar(2, 0x3818, Args().w(0x28).w(0x2CD).w(0xDFAF).w(0x85B).w(0x1A2A).w(0x8F1).w(0x5200)); // LoadRoom
		}
	} else {
		c.callFar(2, 0x3818, Args().w(0x28).w(0x2CD).w(0xDFAF).w(0x85C).w(0xA124).w(0x8F1).w(0x5200)); // LoadRoom
	}
	if (!c.g8(g_flags + flag::DRAGON_FIRST_TALK_PENDING)) {
		c.s8(g_itemNames + 0x323, 17);
		c.s8(g_itemNames + 0x328, 1);
	}
	c.callFar(4, 0x1F4A, Args().w(0x9)); // RoomLoop
	c.s8(g_itemNames + 0x323, 0);
	c.s8(g_itemNames + 0x328, 0);
	c.callFar(24, 0x3D65, Args().p(c.ds(0x440F)).w(0x1)); // SpriteSetFree
	c.callFar(23, 0x2BE7, Args().w(0x1)); // SampleFree
	c.callFar(23, 0x2BE7, Args().w(0x2)); // SampleFree
	c.callFar(23, 0x2BE7, Args().w(0x3)); // SampleFree
	c.callFar(23, 0x2BE7, Args().w(0x4)); // SampleFree
	c.callFar(22, 0x17C2, Args()); // FreeRoom
}

// procedure Room29Enter   (2:2433), derived by tools/derive_setup.py
void Room29Enter(Ctx &c) {
	c.s8(g_numWaypoints, 13);
	c.s16(g_waypoints, 0x21F);
	c.s16(g_waypoints + 2, 0x145);
	c.s16(g_waypoints + 4, 0x1FA);
	c.s16(g_waypoints + 6, 0x132);
	c.s16(g_waypoints + 8, 0x224);
	c.s16(g_waypoints + 0xA, 0x108);
	c.s16(g_waypoints + 0xC, 0x242);
	c.s16(g_waypoints + 0xE, 0x137);
	c.s16(g_waypoints + 0x10, 0x1D7);
	c.s16(g_waypoints + 0x12, 0x138);
	c.s16(g_waypoints + 0x14, 0x1E5);
	c.s16(g_waypoints + 0x16, 0x145);
	c.s16(g_waypoints + 0x18, 0x1E1);
	c.s16(g_waypoints + 0x1A, 0x140);
	c.s16(g_waypoints + 0x1C, 0x1E1);
	c.s16(g_waypoints + 0x1E, 0x142);
	c.s16(g_waypoints + 0x20, 0x247);
	c.s16(g_waypoints + 0x22, 0x140);
	c.s16(g_waypoints + 0x24, 0x247);
	c.s16(g_waypoints + 0x26, 0x142);
	c.s16(g_waypoints + 0x28, 0x1DD);
	c.s16(g_waypoints + 0x2A, 0x13E);
	c.s8(g_numObjects, 5);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	c.callFar(2, 0x3818, Args().w(0x29).w(0x2D0).w(0x4293).w(0x85A).w(0xF8B4).w(0x8F1).w(0x5604)); // LoadRoom
	c.callFar(4, 0x1F4A, Args().w(0x9)); // RoomLoop
	c.callFar(24, 0x3D65, Args().p(c.ds(0x440F)).w(0x12)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4786)).w(0x1)); // SpriteSetFree
	c.callFar(22, 0x17C2, Args()); // FreeRoom
}

// procedure Room2AEnter   (2:2508), derived by tools/derive_setup.py
void Room2AEnter(Ctx &c) {
	c.s8(g_numWaypoints, 8);
	c.s16(g_waypoints, 0xE4);
	c.s16(g_waypoints + 2, 0x175);
	c.s16(g_waypoints + 4, 0x14C);
	c.s16(g_waypoints + 6, 0x16C);
	c.s16(g_waypoints + 8, 0x9B);
	c.s16(g_waypoints + 0xA, 0x184);
	c.s16(g_waypoints + 0xC, 0x9B);
	c.s16(g_waypoints + 0xE, 0x186);
	c.s16(g_waypoints + 0x10, 0xEA);
	c.s16(g_waypoints + 0x12, 0x184);
	c.s16(g_waypoints + 0x14, 0xEA);
	c.s16(g_waypoints + 0x16, 0x186);
	c.s8(g_numObjects, 4);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	c.callFar(2, 0x3818, Args().w(0x2A).w(0x2D3).w(0xA2EE).w(0x859).w(0x5606).w(0x8F1).w(0x5A08)); // LoadRoom
	c.callFar(4, 0x1F4A, Args().w(0x5)); // RoomLoop
	c.callFar(24, 0x3D65, Args().p(c.ds(0x440F)).w(0x1)); // SpriteSetFree
	c.callFar(22, 0x17C2, Args()); // FreeRoom
}

// procedure Room2BEnter   (2:2595), derived by tools/derive_setup.py
void Room2BEnter(Ctx &c) {
	c.s8(g_numWaypoints, 4);
	c.s16(g_waypoints, 0x16E);
	c.s16(g_waypoints + 2, 0xDE);
	c.s16(g_waypoints + 4, 0x20F);
	c.s16(g_waypoints + 6, 0x17F);
	c.s8(g_numObjects, 3);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	c.callFar(2, 0x3818, Args().w(0x2B).w(0x2D6).w(0xB9F8).w(0x85C).w(0x7FC0).w(0x8F1).w(0x5E0C)); // LoadRoom
	c.callFar(4, 0x1F4A, Args().w(0x7)); // RoomLoop
	c.callFar(22, 0x17C2, Args()); // FreeRoom
}

// procedure Room2CEnter   (2:25E6), derived by tools/derive_setup.py
void Room2CEnter(Ctx &c) {
	c.s8(g_numWaypoints, 14);
	c.s16(g_waypoints, 0x147);
	c.s16(g_waypoints + 2, 0x8B);
	c.s16(g_waypoints + 4, 0x147);
	c.s16(g_waypoints + 6, 0xEF);
	c.s16(g_waypoints + 8, 0x156);
	c.s16(g_waypoints + 0xA, 0xFE);
	c.s16(g_waypoints + 0xC, 0x170);
	c.s16(g_waypoints + 0xE, 0x118);
	c.s16(g_waypoints + 0x10, 0x176);
	c.s16(g_waypoints + 0x12, 0x129);
	c.s16(g_waypoints + 0x14, 0x17F);
	c.s16(g_waypoints + 0x16, 0x132);
	c.s16(g_waypoints + 0x18, 0x188);
	c.s16(g_waypoints + 0x1A, 0x145);
	c.s16(g_waypoints + 0x1C, 0x19F);
	c.s16(g_waypoints + 0x1E, 0x161);
	c.s16(g_waypoints + 0x20, 0x188);
	c.s16(g_waypoints + 0x22, 0x158);
	c.s16(g_waypoints + 0x24, 0x188);
	c.s16(g_waypoints + 0x26, 0x150);
	c.s16(g_waypoints + 0x28, 0x190);
	c.s16(g_waypoints + 0x2A, 0x158);
	c.s16(g_waypoints + 0x2C, 0x1FD);
	c.s16(g_waypoints + 0x2E, 0x16A);
	c.s8(g_numObjects, 8);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	c.s16(g_walkSpeeds + 0x54, 0xF081);
	c.s16(g_walkSpeeds + 0x56, 0xC6A7);
	c.s16(g_walkSpeeds + 0x58, 0x774B);
	c.s16(g_walkSpeeds + 0x24, 0xEC80);
	c.s16(g_walkSpeeds + 0x26, 0xB851);
	c.s16(g_walkSpeeds + 0x28, 0x451E);
	c.s16(g_walkSpeeds + 0x84, 0xEC80);
	c.s16(g_walkSpeeds + 0x86, 0xB851);
	c.s16(g_walkSpeeds + 0x88, 0x451E);
	c.s16(g_walkSpeeds + 0x5A, 0x6481);
	c.s16(g_walkSpeeds + 0x5C, 0xDF3B);
	c.s16(g_walkSpeeds + 0x5E, 0xD4F);
	c.s16(g_walkSpeeds + 0x2A, 0x5C80);
	c.s16(g_walkSpeeds + 0x2C, 0xC28F);
	c.s16(g_walkSpeeds + 0x2E, 0x28F5);
	c.s16(g_walkSpeeds + 0x8A, 0x5C80);
	c.s16(g_walkSpeeds + 0x8C, 0xC28F);
	c.s16(g_walkSpeeds + 0x8E, 0x28F5);
	c.callFar(2, 0x3818, Args().w(0x2C).w(0x2D9).w(0x706).w(0x85B).w(0x3C4A).w(0x8F1).w(0x6210)); // LoadRoom
	c.callFar(4, 0x1F4A, Args().w(0xA)); // RoomLoop
	c.s16(g_walkSpeeds + 0x54, 0x3D81);
	c.s16(g_walkSpeeds + 0x56, 0xD70A);
	c.s16(g_walkSpeeds + 0x58, 0x30A3);
	c.s16(g_walkSpeeds + 0x24, 0xCD80);
	c.s16(g_walkSpeeds + 0x26, 0xCCCC);
	c.s16(g_walkSpeeds + 0x28, 0xCCC);
	c.s16(g_walkSpeeds + 0x84, 0xCD80);
	c.s16(g_walkSpeeds + 0x86, 0xCCCC);
	c.s16(g_walkSpeeds + 0x88, 0xCCC);
	c.s16(g_walkSpeeds + 0x5A, 0x5280);
	c.s16(g_walkSpeeds + 0x5C, 0x1EB8);
	c.s16(g_walkSpeeds + 0x5E, 0x6B85);
	c.s16(g_walkSpeeds + 0x2A, 0x337F);
	c.s16(g_walkSpeeds + 0x2C, 0x3333);
	c.s16(g_walkSpeeds + 0x2E, 0x3333);
	c.s16(g_walkSpeeds + 0x8A, 0x337F);
	c.s16(g_walkSpeeds + 0x8C, 0x3333);
	c.s16(g_walkSpeeds + 0x8E, 0x3333);
	c.callFar(24, 0x3D65, Args().p(c.ds(0x440F)).w(0xE)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4786)).w(0x5)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4AFD)).w(0x1)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4E74)).w(0x1)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x51EB)).w(0x1)); // SpriteSetFree
	c.callFar(22, 0x17C2, Args()); // FreeRoom
}

// procedure Room2DEnter   (2:27C3), derived by tools/derive_setup.py
void Room2DEnter(Ctx &c) {
	c.s8(g_numWaypoints, 9);
	c.s16(g_waypoints, 0x62);
	c.s16(g_waypoints + 2, 0xD9);
	c.s16(g_waypoints + 4, 0x96);
	c.s16(g_waypoints + 6, 0x10D);
	c.s16(g_waypoints + 8, 0xF9);
	c.s16(g_waypoints + 0xA, 0x10D);
	c.s16(g_waypoints + 0xC, 0x105);
	c.s16(g_waypoints + 0xE, 0x119);
	c.s16(g_waypoints + 0x10, 0x149);
	c.s16(g_waypoints + 0x12, 0x119);
	c.s16(g_waypoints + 0x14, 0x149);
	c.s16(g_waypoints + 0x16, 0x146);
	c.s16(g_waypoints + 0x18, 0x10F);
	c.s16(g_waypoints + 0x1A, 0x14F);
	c.s8(g_numObjects, 6);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	c.callFar(2, 0x3818, Args().w(0x2D).w(0x2DB).w(0xFD8C).w(0x85B).w(0x5FBD).w(0x8F1).w(0x6614)); // LoadRoom
	c.callFar(4, 0x1F4A, Args().w(0x4)); // RoomLoop
	c.callFar(24, 0x3D65, Args().p(c.ds(0x440F)).w(0x6)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4786)).w(0x10)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4AFD)).w(0x1)); // SpriteSetFree
	c.callFar(22, 0x17C2, Args()); // FreeRoom
}

// procedure Room2EEnter   (2:2874), derived by tools/derive_setup.py
void Room2EEnter(Ctx &c) {
	c.s8(g_numWaypoints, 7);
	c.s16(g_waypoints, 0x12A);
	c.s16(g_waypoints + 2, 0x133);
	c.s16(g_waypoints + 4, 0x14F);
	c.s16(g_waypoints + 6, 0x114);
	c.s16(g_waypoints + 8, 0x1A7);
	c.s16(g_waypoints + 0xA, 0x114);
	c.s16(g_waypoints + 0xC, 0x22F);
	c.s16(g_waypoints + 0xE, 0x11F);
	c.s16(g_waypoints + 0x10, 0x117);
	c.s16(g_waypoints + 0x12, 0x122);
	c.s8(g_numObjects, 4);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	c.callFar(2, 0x3818, Args().w(0x2E).w(0x2DF).w(0x25BD).w(0x85B).w(0x87FF).w(0x8F1).w(0x6A18)); // LoadRoom
	c.callFar(4, 0x1F4A, Args().w(0x3)); // RoomLoop
	c.callFar(24, 0x3D65, Args().p(c.ds(0x440F)).w(0x1)); // SpriteSetFree
	c.callFar(22, 0x17C2, Args()); // FreeRoom
}

// procedure Room2FEnter   (2:28F5), derived by tools/derive_setup.py
void Room2FEnter(Ctx &c) {
	c.s8(g_numWaypoints, 3);
	c.s16(g_waypoints, 0x237);
	c.s16(g_waypoints + 2, 0xDF);
	c.s8(g_numObjects, 5);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	c.callFar(2, 0x3818, Args().w(0x2F).w(0x4DB).w(0xA05D).w(0x85A).w(0xD74C).w(0x8F1).w(0x6E1C)); // LoadRoom
	c.callFar(4, 0x1F4A, Args().w(0x3)); // RoomLoop
	c.callFar(22, 0x17C2, Args()); // FreeRoom
	c.callFar(24, 0x3D65, Args().p(c.ds(0x440F)).w(0x1)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4786)).w(0x1)); // SpriteSetFree
}

// procedure Room30Enter   (2:2952), derived by tools/derive_setup.py
void Room30Enter(Ctx &c) {
	c.s8(g_numWaypoints, 13);
	c.s16(g_waypoints, 0xE6);
	c.s16(g_waypoints + 2, 0x130);
	c.s16(g_waypoints + 4, 0xE6);
	c.s16(g_waypoints + 6, 0x122);
	c.s16(g_waypoints + 8, 0x140);
	c.s16(g_waypoints + 0xA, 0x122);
	c.s16(g_waypoints + 0xC, 0x140);
	c.s16(g_waypoints + 0xE, 0x130);
	c.s16(g_waypoints + 0x10, 0x141);
	c.s16(g_waypoints + 0x12, 0x174);
	c.s16(g_waypoints + 0x14, 0x141);
	c.s16(g_waypoints + 0x16, 0x164);
	c.s16(g_waypoints + 0x18, 0x15F);
	c.s16(g_waypoints + 0x1A, 0x149);
	c.s16(g_waypoints + 0x1C, 0x18A);
	c.s16(g_waypoints + 0x1E, 0x164);
	c.s16(g_waypoints + 0x20, 0x19A);
	c.s16(g_waypoints + 0x22, 0x156);
	c.s16(g_waypoints + 0x24, 0x1EA);
	c.s16(g_waypoints + 0x26, 0x15F);
	c.s16(g_waypoints + 0x28, 0x216);
	c.s16(g_waypoints + 0x2A, 0x166);
	c.s8(g_numObjects, 9);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	c.callFar(2, 0x3818, Args().w(0x30).w(0x2E1).w(0x9E14).w(0x85C).w(0x5A70).w(0x8F1).w(0x7220)); // LoadRoom
	c.callFar(4, 0x1F4A, Args().w(0x7)); // RoomLoop
	c.callFar(24, 0x3D65, Args().p(c.ds(0x440F)).w(0xD)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4786)).w(0x1)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4AFD)).w(0x8)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4E74)).w(0xD)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x51EB)).w(0x4)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x5562)).w(0x1)); // SpriteSetFree
	c.callFar(22, 0x17C2, Args()); // FreeRoom
}

// procedure Room31Enter   (2:2A57), derived by tools/derive_setup.py
void Room31Enter(Ctx &c) {
	c.s8(g_numWaypoints, 7);
	c.s16(g_waypoints, 0x196);
	c.s16(g_waypoints + 2, 0x17F);
	c.s16(g_waypoints + 4, 0x196);
	c.s16(g_waypoints + 6, 0x17D);
	c.s16(g_waypoints + 8, 0x1E5);
	c.s16(g_waypoints + 0xA, 0x18D);
	c.s16(g_waypoints + 0xC, 0x207);
	c.s16(g_waypoints + 0xE, 0x18D);
	c.s16(g_waypoints + 0x10, 0x26C);
	c.s16(g_waypoints + 0x12, 0x128);
	c.s8(g_numObjects, 5);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	c.callFar(2, 0x3818, Args().w(0x31).w(0x4DF).w(0x2BD8).w(0x85A).w(0xB4F2).w(0x8F1).w(0x7624)); // LoadRoom
	c.callFar(4, 0x1F4A, Args().w(0x6)); // RoomLoop
	c.callFar(24, 0x3D65, Args().p(c.ds(0x440F)).w(0x5)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4786)).w(0x1)); // SpriteSetFree
	c.callFar(22, 0x17C2, Args()); // FreeRoom
}

// procedure Room32Enter   (2:2AE4), derived by tools/derive_setup.py
void Room32Enter(Ctx &c) {
	c.s8(g_numWaypoints, 11);
	c.s16(g_waypoints, 0x103);
	c.s16(g_waypoints + 2, 0x132);
	c.s16(g_waypoints + 4, 0x103);
	c.s16(g_waypoints + 6, 0x113);
	c.s16(g_waypoints + 8, 0x110);
	c.s16(g_waypoints + 0xA, 0x113);
	c.s16(g_waypoints + 0xC, 0x131);
	c.s16(g_waypoints + 0xE, 0x10C);
	c.s16(g_waypoints + 0x10, 0x232);
	c.s16(g_waypoints + 0x12, 0x132);
	c.s16(g_waypoints + 0x14, 0x241);
	c.s16(g_waypoints + 0x16, 0x123);
	c.s16(g_waypoints + 0x18, 0x264);
	c.s16(g_waypoints + 0x1A, 0x132);
	c.s16(g_waypoints + 0x1C, 0x241);
	c.s16(g_waypoints + 0x1E, 0xDF);
	c.s16(g_waypoints + 0x20, 0x236);
	c.s16(g_waypoints + 0x22, 0xD4);
	c.s8(g_numObjects, 5);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	c.callFar(2, 0x3818, Args().w(0x32).w(0x4E1).w(0xC173).w(0x85A).w(0x8C2C).w(0x8F1).w(0x7A28)); // LoadRoom
	c.callFar(4, 0x1F4A, Args().w(0x5)); // RoomLoop
	c.callFar(22, 0x17C2, Args()); // FreeRoom
	c.callFar(23, 0x2BE7, Args().w(0x1)); // SampleFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x440F)).w(0x5)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4786)).w(0x5)); // SpriteSetFree
}

// procedure Room33Enter   (2:2BA8), derived by tools/derive_setup.py
void Room33Enter(Ctx &c) {
	c.s8(g_numWaypoints, 4);
	c.s16(g_waypoints, 0x70);
	c.s16(g_waypoints + 2, 0x176);
	c.s16(g_waypoints + 4, 0xEE);
	c.s16(g_waypoints + 6, 0x176);
	c.s8(g_numObjects, 3);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	c.callFar(2, 0x3818, Args().w(0x33).w(0x4E5).w(0x5E6).w(0x85A).w(0x6B82).w(0x8F1).w(0x7E2C)); // LoadRoom
	c.callFar(4, 0x1F4A, Args().w(0x4)); // RoomLoop
	c.callFar(22, 0x17C2, Args()); // FreeRoom
	c.callFar(23, 0x2BE7, Args().w(0x1)); // SampleFree
}

// procedure Room34Enter   (2:2C00), derived by tools/derive_setup.py
void Room34Enter(Ctx &c) {
	c.s8(g_numWaypoints, 6);
	c.s16(g_waypoints, 0x87);
	c.s16(g_waypoints + 2, 0x18A);
	c.s16(g_waypoints + 4, 0x51);
	c.s16(g_waypoints + 6, 0x173);
	c.s16(g_waypoints + 8, 0x12A);
	c.s16(g_waypoints + 0xA, 0xE7);
	c.s16(g_waypoints + 0xC, 0x11C);
	c.s16(g_waypoints + 0xE, 0xF5);
	c.s8(g_numObjects, 3);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	c.callFar(2, 0x3818, Args().w(0x34).w(0x4E8).w(0x265F).w(0x859).w(0xE93A).w(0x8F1).w(0x8230)); // LoadRoom
	c.callFar(4, 0x1F4A, Args().w(0x4)); // RoomLoop
	c.callFar(22, 0x17C2, Args()); // FreeRoom
	c.callFar(23, 0x2BE7, Args().w(0x1)); // SampleFree
}

// procedure Room35Enter   (2:2C70), derived by tools/derive_setup.py
void Room35Enter(Ctx &c) {
	c.s8(g_numWaypoints, 8);
	c.s16(g_waypoints, 0x8F);
	c.s16(g_waypoints + 2, 0x15A);
	c.s16(g_waypoints + 4, 0x8F);
	c.s16(g_waypoints + 6, 0x185);
	c.s16(g_waypoints + 8, 0x45);
	c.s16(g_waypoints + 0xA, 0x156);
	c.s16(g_waypoints + 0xC, 0x45);
	c.s16(g_waypoints + 0xE, 0x163);
	c.s16(g_waypoints + 0x10, 0x3E);
	c.s16(g_waypoints + 0x12, 0x163);
	c.s16(g_waypoints + 0x14, 0x45);
	c.s16(g_waypoints + 0x16, 0x15B);
	c.s8(g_numObjects, 6);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	c.callFar(2, 0x3818, Args().w(0x35).w(0x4EB).w(0x905E).w(0x85A).w(0x4ABE).w(0x8F1).w(0x8634)); // LoadRoom
	c.callFar(4, 0x1F4A, Args().w(0x8)); // RoomLoop
	c.callFar(24, 0x3D65, Args().p(c.ds(0x440F)).w(0x7)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4786)).w(0xD)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4AFD)).w(0x5)); // SpriteSetFree
	c.callFar(22, 0x17C2, Args()); // FreeRoom
	c.callFar(23, 0x2BE7, Args().w(0x1)); // SampleFree
}

// procedure Room36Enter   (2:2D1C), derived by tools/derive_setup.py
void Room36Enter(Ctx &c) {
	c.s8(g_numWaypoints, 7);
	c.s16(g_waypoints, 0xF3);
	c.s16(g_waypoints + 2, 0x116);
	c.s16(g_waypoints + 4, 0x10C);
	c.s16(g_waypoints + 6, 0x110);
	c.s16(g_waypoints + 8, 0x115);
	c.s16(g_waypoints + 0xA, 0x110);
	c.s16(g_waypoints + 0xC, 0x115);
	c.s16(g_waypoints + 0xE, 0x17D);
	c.s16(g_waypoints + 0x10, 0x1B9);
	c.s16(g_waypoints + 0x12, 0x17D);
	c.s8(g_numObjects, 4);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	c.callFar(2, 0x3818, Args().w(0x36).w(0x4EE).w(0x520D).w(0x85A).w(0x2996).w(0x8F1).w(0x8A38)); // LoadRoom
	c.callFar(4, 0x1F4A, Args().w(0xC)); // RoomLoop
	c.callFar(24, 0x3D65, Args().p(c.ds(0x440F)).w(0xC)); // SpriteSetFree
	c.callFar(22, 0x17C2, Args()); // FreeRoom
}

// procedure Room37Enter   (2:2D9D), derived by tools/derive_setup.py
void Room37Enter(Ctx &c) {
	c.s8(g_numWaypoints, 2);
	c.s8(g_numObjects, 6);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	c.callFar(2, 0x3818, Args().w(0x37).w(0x4F1).w(0x6B93).w(0x858).w(0x3B00).w(0x8F1).w(0x8E3C)); // LoadRoom
	c.callFar(4, 0x1F4A, Args().w(0x6)); // RoomLoop
	c.callFar(24, 0x3D65, Args().p(c.ds(0x440F)).w(0xE)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4786)).w(0xE)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4AFD)).w(0x1)); // SpriteSetFree
	c.callFar(22, 0x17C2, Args()); // FreeRoom
}

// procedure Room39Enter   (2:2DFA), derived by tools/derive_setup.py
void Room39Enter(Ctx &c) {
	c.s8(g_numWaypoints, 3);
	c.s16(g_waypoints, 0xB6);
	c.s16(g_waypoints + 2, 0x146);
	c.s8(g_numObjects, 3);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	c.callFar(2, 0x3818, Args().w(0x39).w(0x4F4).w(0xDB04).w(0x85A).w(0x974).w(0x8F1).w(0x9240)); // LoadRoom
	c.callFar(4, 0x1F4A, Args().w(0x4)); // RoomLoop
	c.callFar(22, 0x17C2, Args()); // FreeRoom
}

// procedure Room3AEnter   (2:2E3F), derived by tools/derive_setup.py
void Room3AEnter(Ctx &c) {
	c.s8(g_numWaypoints, 16);
	c.s16(g_waypoints, 0x251);
	c.s16(g_waypoints + 2, 0xCA);
	c.s16(g_waypoints + 4, 0x240);
	c.s16(g_waypoints + 6, 0xDB);
	c.s16(g_waypoints + 8, 0x1DD);
	c.s16(g_waypoints + 0xA, 0xAE);
	c.s16(g_waypoints + 0xC, 0x20A);
	c.s16(g_waypoints + 0xE, 0xDB);
	c.s16(g_waypoints + 0x10, 0x260);
	c.s16(g_waypoints + 0x12, 0x12D);
	c.s16(g_waypoints + 0x14, 0x204);
	c.s16(g_waypoints + 0x16, 0x189);
	c.s16(g_waypoints + 0x18, 0x1E9);
	c.s16(g_waypoints + 0x1A, 0x189);
	c.s16(g_waypoints + 0x1C, 0x122);
	c.s16(g_waypoints + 0x1E, 0x182);
	c.s16(g_waypoints + 0x20, 0x122);
	c.s16(g_waypoints + 0x22, 0x136);
	c.s16(g_waypoints + 0x24, 0xA5);
	c.s16(g_waypoints + 0x26, 0x189);
	c.s16(g_waypoints + 0x28, 0xB);
	c.s16(g_waypoints + 0x2A, 0x189);
	c.s16(g_waypoints + 0x2C, 0xB);
	c.s16(g_waypoints + 0x2E, 0x179);
	c.s16(g_waypoints + 0x30, 0x6A);
	c.s16(g_waypoints + 0x32, 0x14E);
	c.s16(g_waypoints + 0x34, 0xE);
	c.s16(g_waypoints + 0x36, 0xF2);
	c.s8(g_numObjects, 3);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	c.callFar(2, 0x3818, Args().w(0x3A).w(0x4F8).w(0x40E1).w(0x859).w(0xC256).w(0x8F1).w(0x9644)); // LoadRoom
	c.s16(g_walkSpeeds + 0x54, 0x82);
	c.s16(g_walkSpeeds + 0x56, 0x0);
	c.s16(g_walkSpeeds + 0x58, 0x0);
	c.s16(g_walkSpeeds + 0x24, 0x81);
	c.s16(g_walkSpeeds + 0x26, 0x0);
	c.s16(g_walkSpeeds + 0x28, 0x0);
	c.s16(g_walkSpeeds + 0x84, 0x81);
	c.s16(g_walkSpeeds + 0x86, 0x0);
	c.s16(g_walkSpeeds + 0x88, 0x0);
	c.s16(g_walkSpeeds + 0x5A, 0x3381);
	c.s16(g_walkSpeeds + 0x5C, 0x3333);
	c.s16(g_walkSpeeds + 0x5E, 0x3333);
	c.s16(g_walkSpeeds + 0x2A, 0x81);
	c.s16(g_walkSpeeds + 0x2C, 0x0);
	c.s16(g_walkSpeeds + 0x2E, 0x0);
	c.s16(g_walkSpeeds + 0x8A, 0x81);
	c.s16(g_walkSpeeds + 0x8C, 0x0);
	c.s16(g_walkSpeeds + 0x8E, 0x0);
	c.callFar(4, 0x1F4A, Args().w(0xE)); // RoomLoop
	c.s16(g_walkSpeeds + 0x54, 0x3D81);
	c.s16(g_walkSpeeds + 0x56, 0xD70A);
	c.s16(g_walkSpeeds + 0x58, 0x30A3);
	c.s16(g_walkSpeeds + 0x24, 0xCD80);
	c.s16(g_walkSpeeds + 0x26, 0xCCCC);
	c.s16(g_walkSpeeds + 0x28, 0xCCC);
	c.s16(g_walkSpeeds + 0x84, 0xCD80);
	c.s16(g_walkSpeeds + 0x86, 0xCCCC);
	c.s16(g_walkSpeeds + 0x88, 0xCCC);
	c.s16(g_walkSpeeds + 0x5A, 0x5280);
	c.s16(g_walkSpeeds + 0x5C, 0x1EB8);
	c.s16(g_walkSpeeds + 0x5E, 0x6B85);
	c.s16(g_walkSpeeds + 0x2A, 0xCD80);
	c.s16(g_walkSpeeds + 0x2C, 0xCCCC);
	c.s16(g_walkSpeeds + 0x2E, 0xCCC);
	c.s16(g_walkSpeeds + 0x8A, 0xCD80);
	c.s16(g_walkSpeeds + 0x8C, 0xCCCC);
	c.s16(g_walkSpeeds + 0x8E, 0xCCC);
	c.callFar(22, 0x17C2, Args()); // FreeRoom
}

// procedure Room3CaEnter   (2:305C), derived by tools/derive_setup.py
void Room3CaEnter(Ctx &c) {
	c.s8(g_numWaypoints, 5);
	c.s16(g_waypoints, 0x88);
	c.s16(g_waypoints + 2, 0x13D);
	c.s16(g_waypoints + 4, 0x121);
	c.s16(g_waypoints + 6, 0x132);
	c.s16(g_waypoints + 8, 0x183);
	c.s16(g_waypoints + 0xA, 0x144);
	c.s8(g_numObjects, 5);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	c.callFar(2, 0x3818, Args().w(0x3C).w(0x4FE).w(0xBAC1).w(0x859).w(0xA2A8).w(0x8F1).w(0x9A48)); // LoadRoom
	c.callFar(4, 0x1F4A, Args().w(0x17)); // RoomLoop
	c.callFar(22, 0x17C2, Args()); // FreeRoom
	c.callFar(23, 0x2BE7, Args().w(0x1)); // SampleFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x440F)).w(0x1)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(0x4786)).w(0x1)); // SpriteSetFree
}

// procedure Room3CbEnter   (2:2FF8), derived by tools/derive_setup.py
void Room3CbEnter(Ctx &c) {
	c.s8(g_numWaypoints, 5);
	c.s16(g_waypoints, 0x88);
	c.s16(g_waypoints + 2, 0x13D);
	c.s16(g_waypoints + 4, 0x121);
	c.s16(g_waypoints + 6, 0x132);
	c.s16(g_waypoints + 8, 0x183);
	c.s16(g_waypoints + 0xA, 0x144);
	c.s8(g_numObjects, 3);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	c.callFar(2, 0x3818, Args().w(0x3C).w(0x4FB).w(0xD51C).w(0x859).w(0xA2A8).w(0x8F1).w(0x9A48)); // LoadRoom
	c.callFar(4, 0x1F4A, Args().w(0x17)); // RoomLoop
	c.callFar(22, 0x17C2, Args()); // FreeRoom
	c.callFar(23, 0x2BE7, Args().w(0x1)); // SampleFree
}

// procedure Room3DEnter   (2:30D8), derived by tools/derive_setup.py
void Room3DEnter(Ctx &c) {
	c.s8(g_numWaypoints, 4);
	c.s16(g_waypoints, 0x1C7);
	c.s16(g_waypoints + 2, 0x13A);
	c.s16(g_waypoints + 4, 0x22D);
	c.s16(g_waypoints + 6, 0x13A);
	c.s8(g_numObjects, 4);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	c.callFar(2, 0x3818, Args().w(0x3D).w(0x543).w(0xA89D).w(0x858).w(0x5A5A).w(0x8F1).w(0x9E4C)); // LoadRoom
	c.callFar(4, 0x1F4A, Args().w(0x4)); // RoomLoop
	c.callFar(24, 0x3D65, Args().p(c.ds(0x440F)).w(0x1)); // SpriteSetFree
	c.callFar(22, 0x17C2, Args()); // FreeRoom
}

// procedure Room3EEnter   (2:3135), derived by tools/derive_setup.py
void Room3EEnter(Ctx &c) {
	c.s8(g_numWaypoints, 2);
	c.s8(g_numObjects, 4);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	c.callFar(2, 0x3818, Args().w(0x3E).w(0x2C7).w(0xD439).w(0x858).w(0x3B00).w(0x8F1).w(0xA250)); // LoadRoom
	c.callFar(4, 0x1F4A, Args().w(0x4)); // RoomLoop
	c.callFar(22, 0x17C2, Args()); // FreeRoom
	c.callFar(24, 0x3D65, Args().p(c.ds(0x440F)).w(0x3)); // SpriteSetFree
}

// procedure Room27Enter   (2:1E34), derived by tools/derive_setup.py
void Room27Enter(Ctx &c) {
	c.callFar(24, 0x3D65, Args().p(c.ds(0x3633)).w(0xFF88)); // SpriteSetFree
	c.callFar(24, 0x401D, Args().p(c.ds(0x3633)).w(0xAE).w(0x185).w(0x0)); // SpriteSetLoad
	c.callFar(24, 0x401D, Args().p(c.ds(0x3633)).w(0xAE).w(0x1A09).w(0x11)); // SpriteSetLoad
	c.callFar(24, 0x401D, Args().p(c.ds(0x3633)).w(0xAE).w(0x339E).w(0x22)); // SpriteSetLoad
	c.callFar(24, 0x401D, Args().p(c.ds(0x3633)).w(0xAD).w(0xF543).w(0x33)); // SpriteSetLoad
	c.callFar(24, 0x401D, Args().p(c.ds(0x3633)).w(0xAD).w(0xDCBF).w(0x44)); // SpriteSetLoad
	c.callFar(24, 0x401D, Args().p(c.ds(0x3633)).w(0xAD).w(0xE901).w(0x55)); // SpriteSetLoad
	c.callFar(24, 0x401D, Args().p(c.ds(0x3633)).w(0xAE).w(0x264B).w(0x66)); // SpriteSetLoad
	c.callFar(24, 0x401D, Args().p(c.ds(0x3633)).w(0xAE).w(0xDC7).w(0x77)); // SpriteSetLoad
	for (int i = 0x1; i <= 0x88; i++) // far pointers
		c.s32(0x3D2D + 4 * i, c.g32(0x363F + 4 * i));
	c.s16(g_heroWidth, c.g16(g_objects + 0x343));
	c.s8(g_hero + 0x345, c.g8(g_objects + 0x345));
	c.s8(g_hero + 0x35C, 1);
	c.s8(g_hero + 3, 255);
	c.s8(g_heroNumFrames, c.g8(g_objects + 0x341));
	c.s8(g_hero + 2, 3);
	c.s8(g_numWaypoints, 5);
	c.s16(g_waypoints, 0x1B0);
	c.s16(g_waypoints + 2, 0xDE);
	c.s16(g_waypoints + 4, 0x175);
	c.s16(g_waypoints + 6, 0x10A);
	c.s16(g_waypoints + 8, 0x10D);
	c.s16(g_waypoints + 0xA, 0x122);
	c.s8(g_numObjects, 3);
	c.callFar(22, 0x0C11, Args()); // DefineGlobalHotspots
	c.callFar(2, 0x3818, Args().w(0x27).w(0x2CA).w(0x30FC).w(0x85C).w(0xC316).w(0x8F1).w(0x4DFC)); // LoadRoom
	c.s16(g_walkSpeeds + 0x54, 0x80);
	c.s16(g_walkSpeeds + 0x56, 0x0);
	c.s16(g_walkSpeeds + 0x58, 0x4000);
	c.s16(g_walkSpeeds + 0x24, 0x80);
	c.s16(g_walkSpeeds + 0x26, 0x0);
	c.s16(g_walkSpeeds + 0x28, 0x4000);
	c.s16(g_walkSpeeds + 0x84, 0x80);
	c.s16(g_walkSpeeds + 0x86, 0x0);
	c.s16(g_walkSpeeds + 0x88, 0x4000);
	c.callFar(4, 0x1F4A, Args().w(0xC)); // RoomLoop
	c.s16(g_walkSpeeds + 0x54, 0x5280);
	c.s16(g_walkSpeeds + 0x56, 0x1EB8);
	c.s16(g_walkSpeeds + 0x58, 0x6B85);
	c.s16(g_walkSpeeds + 0x24, 0x337F);
	c.s16(g_walkSpeeds + 0x26, 0x3333);
	c.s16(g_walkSpeeds + 0x28, 0x3333);
	c.s16(g_walkSpeeds + 0x84, 0x337F);
	c.s16(g_walkSpeeds + 0x86, 0x3333);
	c.s16(g_walkSpeeds + 0x88, 0x3333);
	c.callFar(24, 0x3D65, Args().p(c.ds(0x3633)).w(0xFF88)); // SpriteSetFree
	c.callFar(24, 0x401D, Args().p(c.ds(0x3633)).w(0x434).w(0x6EB2).w(0x0)); // SpriteSetLoad
	c.callFar(24, 0x401D, Args().p(c.ds(0x3633)).w(0x434).w(0x78EE).w(0x4)); // SpriteSetLoad
	c.callFar(24, 0x401D, Args().p(c.ds(0x3633)).w(0x434).w(0x8376).w(0x8)); // SpriteSetLoad
	c.callFar(24, 0x401D, Args().p(c.ds(0x3633)).w(0x434).w(0x8DCC).w(0xC)); // SpriteSetLoad
	c.callFar(24, 0x401D, Args().p(c.ds(0x3633)).w(0x434).w(0x9877).w(0x10)); // SpriteSetLoad
	c.callFar(24, 0x401D, Args().p(c.ds(0x3633)).w(0x434).w(0x9B03).w(0x11)); // SpriteSetLoad
	c.callFar(24, 0x401D, Args().p(c.ds(0x3633)).w(0x434).w(0xA63F).w(0x15)); // SpriteSetLoad
	c.callFar(24, 0x401D, Args().p(c.ds(0x3633)).w(0x434).w(0xB14C).w(0x19)); // SpriteSetLoad
	c.callFar(24, 0x401D, Args().p(c.ds(0x3633)).w(0x434).w(0xBC2C).w(0x1D)); // SpriteSetLoad
	c.callFar(24, 0x401D, Args().p(c.ds(0x3633)).w(0x434).w(0xC729).w(0x21)); // SpriteSetLoad
	c.callFar(24, 0x401D, Args().p(c.ds(0x3633)).w(0x434).w(0xCA33).w(0x22)); // SpriteSetLoad
	c.callFar(24, 0x401D, Args().p(c.ds(0x3633)).w(0x434).w(0xD52D).w(0x26)); // SpriteSetLoad
	c.callFar(24, 0x401D, Args().p(c.ds(0x3633)).w(0x434).w(0xE072).w(0x2A)); // SpriteSetLoad
	c.callFar(24, 0x401D, Args().p(c.ds(0x3633)).w(0x434).w(0xEBC9).w(0x2E)); // SpriteSetLoad
	c.callFar(24, 0x401D, Args().p(c.ds(0x3633)).w(0x434).w(0xF6D3).w(0x32)); // SpriteSetLoad
	c.callFar(24, 0x401D, Args().p(c.ds(0x3633)).w(0x434).w(0xF9E7).w(0x33)); // SpriteSetLoad
	c.callFar(24, 0x401D, Args().p(c.ds(0x3633)).w(0x435).w(0x523).w(0x37)); // SpriteSetLoad
	c.callFar(24, 0x401D, Args().p(c.ds(0x3633)).w(0x435).w(0x1030).w(0x3B)); // SpriteSetLoad
	c.callFar(24, 0x401D, Args().p(c.ds(0x3633)).w(0x435).w(0x1B10).w(0x3F)); // SpriteSetLoad
	c.callFar(24, 0x401D, Args().p(c.ds(0x3633)).w(0x435).w(0x260D).w(0x43)); // SpriteSetLoad
	c.callFar(24, 0x401D, Args().p(c.ds(0x3633)).w(0x435).w(0x2917).w(0x44)); // SpriteSetLoad
	c.callFar(24, 0x401D, Args().p(c.ds(0x3633)).w(0x435).w(0x3353).w(0x48)); // SpriteSetLoad
	c.callFar(24, 0x401D, Args().p(c.ds(0x3633)).w(0x435).w(0x3DDB).w(0x4C)); // SpriteSetLoad
	c.callFar(24, 0x401D, Args().p(c.ds(0x3633)).w(0x435).w(0x4831).w(0x50)); // SpriteSetLoad
	c.callFar(24, 0x401D, Args().p(c.ds(0x3633)).w(0x435).w(0x52DC).w(0x54)); // SpriteSetLoad
	c.callFar(24, 0x401D, Args().p(c.ds(0x3633)).w(0x435).w(0x5568).w(0x55)); // SpriteSetLoad
	c.callFar(24, 0x401D, Args().p(c.ds(0x3633)).w(0x435).w(0x6021).w(0x59)); // SpriteSetLoad
	c.callFar(24, 0x401D, Args().p(c.ds(0x3633)).w(0x435).w(0x6A53).w(0x5D)); // SpriteSetLoad
	c.callFar(24, 0x401D, Args().p(c.ds(0x3633)).w(0x435).w(0x74C5).w(0x61)); // SpriteSetLoad
	c.callFar(24, 0x401D, Args().p(c.ds(0x3633)).w(0x435).w(0x7F58).w(0x65)); // SpriteSetLoad
	c.callFar(24, 0x401D, Args().p(c.ds(0x3633)).w(0x435).w(0x824C).w(0x66)); // SpriteSetLoad
	c.callFar(24, 0x401D, Args().p(c.ds(0x3633)).w(0x435).w(0x8D6A).w(0x6A)); // SpriteSetLoad
	c.callFar(24, 0x401D, Args().p(c.ds(0x3633)).w(0x435).w(0x98E4).w(0x6E)); // SpriteSetLoad
	c.callFar(24, 0x401D, Args().p(c.ds(0x3633)).w(0x435).w(0xA43F).w(0x72)); // SpriteSetLoad
	c.callFar(24, 0x401D, Args().p(c.ds(0x3633)).w(0x435).w(0xAF5E).w(0x76)); // SpriteSetLoad
	c.callFar(24, 0x401D, Args().p(c.ds(0x3633)).w(0x435).w(0xB272).w(0x77)); // SpriteSetLoad
	c.callFar(24, 0x401D, Args().p(c.ds(0x3633)).w(0x435).w(0xBD2B).w(0x7B)); // SpriteSetLoad
	c.callFar(24, 0x401D, Args().p(c.ds(0x3633)).w(0x435).w(0xC75D).w(0x7F)); // SpriteSetLoad
	c.callFar(24, 0x401D, Args().p(c.ds(0x3633)).w(0x435).w(0xD1CF).w(0xFF83)); // SpriteSetLoad
	c.callFar(24, 0x401D, Args().p(c.ds(0x3633)).w(0x435).w(0xDC62).w(0xFF87)); // SpriteSetLoad
	for (int i = 0x1; i <= 0x88; i++) // far pointers
		c.s32(0x3D2D + 4 * i, c.g32(0x363F + 4 * i));
	c.s16(g_heroWidth, c.g16(g_objects + 0x343));
	c.s8(g_hero + 0x345, c.g8(g_objects + 0x345));
	c.s8(g_hero + 0x35C, 1);
	c.s8(g_hero + 3, 255);
	c.s8(g_heroNumFrames, c.g8(g_objects + 0x341));
	c.s8(g_hero + 2, 3);
	c.callFar(22, 0x17C2, Args()); // FreeRoom
}

// procedure RunCurrentRoom   (2:317A)
// Enters the room g_room (FC0C); 0A 0F 20 25 3C have flag-dependent variants.
void RunCurrentRoom(Ctx &c) {
	uint8_t room = c.g8(g_room);
	c.s8(0xFC08, room); // last room entered
	switch (room) {
	case room::R01_SPACESHIP_COCKPIT:
		c.callFar(2, 0x0002);
		break;
	case room::R02_LANDING_SITE:
		c.callFar(2, 0x00F0);
		break;
	case room::R03_CARGO_HOLD:
		c.callFar(2, 0x01AF);
		break;
	case room::R04_GORGE_BRIDGE:
		c.callFar(2, 0x0309);
		break;
	case room::R05_CAVE_OVERVIEW:
		c.callFar(2, 0x0372);
		break;
	case room::R06_AIRLOCK:
		c.callFar(2, 0x06E0);
		break;
	case room::R07_GUARD_HUT_PLATFORM:
		c.callFar(2, 0x0765);
		break;
	case room::R08_COMMANDER_OFFICE:
		c.callFar(2, 0x081F);
		break;
	case room::R09_DRAGON_FLIGHT:
		c.callFar(2, 0x0877);
		break;
	case room::R0A_GUARD_CAPTAIN:
		if (c.g8(g_flags + flag::ROOM0A_FIRST_VISIT) != 0) {
			c.callFar(2, 0x0904);
		} else {
			c.callFar(2, 0x0955);
		}
		break;
	case room::R0B_PRISON_CORRIDOR_FRONT:
		c.callFar(2, 0x09B9);
		break;
	case room::R0C_CELL_101:
		c.callFar(2, 0x0A48);
		break;
	case room::R0D_CELL_102:
		c.callFar(2, 0x0ADF);
		break;
	case room::R0E_CELL_103:
		c.callFar(2, 0x0B53);
		break;
	case room::R0F_PRISON_CORRIDOR_GUARD:
		if (c.g8(g_flags + flag::ROOM3C_REACHED) != 0) {
			c.callFar(2, 0x0CC2);
		} else {
			c.callFar(2, 0x0C35);
		}
		break;
	case room::R10_SECRET_PASSAGE:
		c.callFar(2, 0x0D51);
		break;
	case room::R11_CELL_201:
		c.callFar(2, 0x0D8A);
		break;
	case room::R12_CELL_202:
		c.callFar(2, 0x0DF7);
		break;
	case room::R13_CELL_203:
		c.callFar(2, 0x0E70);
		break;
	case room::R14_PRISON_CORRIDOR_REAR:
		c.callFar(2, 0x0EF0);
		break;
	case room::R15_GUARD_ROOM:
		c.callFar(2, 0x0F7F);
		break;
	case room::R16_BARRACKS_YARD:
		c.callFar(2, 0x0FC4);
		break;
	case room::R17_SOLDIERS_DEPARTURE:
		c.callFar(2, 0x1075);
		break;
	case room::R18_STABLES:
		c.callFar(2, 0x10F6);
		break;
	case room::R19_MARKET_SQUARE:
		c.callFar(2, 0x11CB);
		break;
	case room::R1A_WAHRINGEN_GATE:
		c.callFar(2, 0x1277);
		break;
	case room::R1B_MOUNTAIN_LAKE:
		c.callFar(2, 0x12D4);
		break;
	case room::R1C_CLIFF_PATH:
		c.callFar(2, 0x13DB);
		break;
	case room::R1D_FORK_IN_THE_ROAD:
		c.callFar(2, 0x1463);
		break;
	case room::R1E_DRAGON_FACE_STATUE:
		c.callFar(2, 0x1514);
		break;
	case room::R1F_RUINED_CITY_VIEW:
		c.callFar(2, 0x15CC);
		break;
	case room::R20_SEKAMIDOOR:
		if (c.g8(g_flags + flag::CRYSTAL_DELIVERED_TO_CAL) != 0) {
			c.callFar(2, 0x17A4);
		} else {
			c.callFar(2, 0x1659);
		}
		break;
	case room::R21_SEKAMIDOOR_STATUE:
		c.callFar(2, 0x1801);
		break;
	case room::R22_MAN_AT_TABLE:
		c.callFar(2, 0x183A);
		break;
	case room::R23_GROCERY_STREET:
		c.callFar(2, 0x189C);
		break;
	case room::R24_VILLAGE_AIRFIELD:
		c.callFar(2, 0x19A1);
		break;
	case room::R25_INN:
		if (c.g8(g_flags + flag::LECTURE_STARTS_NEXT_INN_VISIT) != 0 || c.g8(g_flags + flag::INN_LECTURE_VARIANT_ACTIVE) != 0) {
			c.callFar(2, 0x1B5D);
		} else if (c.g8(g_flags + flag::ROOM25B_GUILD_MEETING_PENDING) != 0 || c.g8(g_flags + flag::AT_GUILD_MEETING_ROOM25B) != 0) {
			c.callFar(2, 0x1C7C);
		} else {
			c.callFar(2, 0x1A5B);
		}
		break;
	case room::R26_OSTHOR_SHOP:
		c.callFar(2, 0x1D8F);
		break;
	case room::R27_CAVE_BUSH:
		c.callFar(2, 0x1E34);
		break;
	case room::R28_DRAGON_CAVE:
		c.callFar(2, 0x231E);
		break;
	case room::R29_JUNGLE_PLATEAU:
		c.callFar(2, 0x2433);
		break;
	case room::R2A_TEMPLE_PORTAL:
		c.callFar(2, 0x2508);
		break;
	case room::R2B_DRAGON_STATUE_HALL:
		c.callFar(2, 0x2595);
		break;
	case room::R2C_BERG_WOLKENHEIM:
		c.callFar(2, 0x25E6);
		break;
	case room::R2D_WOLKENHEIM_INN:
		c.callFar(2, 0x27C3);
		break;
	case room::R2E_INN_BACK_ROOM:
		c.callFar(2, 0x2874);
		break;
	case room::R2F_SHADY_MEN:
		c.callFar(2, 0x28F5);
		break;
	case room::R30_MULLOOH_RENTAL:
		c.callFar(2, 0x2952);
		break;
	case room::R31_SOUTH_SEA_HARBOUR:
		c.callFar(2, 0x2A57);
		break;
	case room::R32_DESERT_RUIN:
		c.callFar(2, 0x2AE4);
		break;
	case room::R33_DESERT_TEMPLE:
		c.callFar(2, 0x2BA8);
		break;
	case room::R34_TEMPLE_INTERIOR:
		c.callFar(2, 0x2C00);
		break;
	case room::R35_WATERFALL:
		c.callFar(2, 0x2C70);
		break;
	case room::R36_LAKE_SHORE:
		c.callFar(2, 0x2D1C);
		break;
	case room::R37_UNDERWATER_TUNNEL:
		c.callFar(2, 0x2D9D);
		break;
	case room::R39_PYRAMID_PORTAL:
		c.callFar(2, 0x2DFA);
		break;
	case room::R3A_PYRAMID_HALL:
		c.callFar(2, 0x2E3F);
		break;
	case room::R3C_NOTICE_BOARD:
		if (c.g8(g_flags + flag::ROOM3C_OFFICER_AT_DESK) != 0) {
			c.callFar(2, 0x305C);
		} else {
			c.callFar(2, 0x2FF8);
		}
		break;
	case room::R3D_NUT_STORE:
		c.callFar(2, 0x30D8);
		break;
	case room::R3E_SHIP_HOLD:
		c.callFar(2, 0x3135);
		break;
	}
}

Register reg({
	{"DispatchRoomAction", 2, 0x34B2, 4, FAR, DispatchRoomAction},
	{"GlobalItemActions", 13, 0x34B0, 0, FAR, GlobalItemActions},
	{"Room1Action", 12, 0x30FE, 0, FAR, Room1Action},
	{"Room4Action", 12, 0x258B, 0, FAR, Room4Action},
	{"Room2Action", 12, 0x28F1, 0, FAR, Room2Action},
	{"Room3Action", 13, 0x0730, 0, FAR, Room3Action},
	{"Room6Action", 12, 0x1EF4, 0, FAR, Room6Action},
	{"Room7Action", 12, 0x1938, 0, FAR, Room7Action},
	{"Room8Action", 11, 0x3B04, 0, FAR, Room8Action},
	{"Room09Action", 11, 0x3845, 0, FAR, Room09Action},
	{"Room0BAction", 11, 0x312A, 0, FAR, Room0BAction},
	{"Room0CAction", 12, 0x0830, 0, FAR, Room0CAction},
	{"Room0DAction", 11, 0x286A, 0, FAR, Room0DAction},
	{"Room0EAction", 11, 0x1BE4, 0, FAR, Room0EAction},
	{"Room10Action", 9, 0x3D2B, 0, FAR, Room10Action},
	{"Room11Action", 11, 0x0A39, 0, FAR, Room11Action},
	{"Room14Action", 10, 0x2B0B, 0, FAR, Room14Action},
	{"Room15Action", 10, 0x277D, 0, FAR, Room15Action},
	{"Room16Action", 10, 0x21D0, 0, FAR, Room16Action},
	{"Room17Action", 9, 0x3BEA, 0, FAR, Room17Action},
	{"Room18Action", 8, 0x2E25, 0, FAR, Room18Action},
	{"Room19Action", 8, 0x2A53, 0, FAR, Room19Action},
	{"Room1AAction", 8, 0x26C3, 0, FAR, Room1AAction},
	{"Room13Action", 10, 0x35A8, 0, FAR, Room13Action},
	{"Room1BAction", 10, 0x0E1C, 0, FAR, Room1BAction},
	{"Room1CAction", 9, 0x38F4, 0, FAR, Room1CAction},
	{"Room1DAction", 7, 0x3F2C, 0, FAR, Room1DAction},
	{"Room1EAction", 10, 0x03AE, 0, FAR, Room1EAction},
	{"Room1FAction", 1, 0x2D6E, 0, FAR, Room1FAction},
	{"Room21Action", 1, 0x24E5, 0, FAR, Room21Action},
	{"Room22Action", 1, 0x232C, 0, FAR, Room22Action},
	{"Room23Action", 9, 0x35CE, 0, FAR, Room23Action},
	{"Room24Action", 9, 0x2E78, 0, FAR, Room24Action},
	{"Room26Action", 8, 0x3E0A, 0, FAR, Room26Action},
	{"Room29Action", 8, 0x1AA8, 0, FAR, Room29Action},
	{"Room2AAction", 8, 0x1EC0, 0, FAR, Room2AAction},
	{"Room2BAction", 9, 0x0DFD, 0, FAR, Room2BAction},
	{"Room2CAction", 9, 0x0811, 0, FAR, Room2CAction},
	{"Room2DAction", 8, 0x2299, 0, FAR, Room2DAction},
	{"Room2FAction", 1, 0x3E47, 0, FAR, Room2FAction},
	{"Room30Action", 9, 0x0222, 0, FAR, Room30Action},
	{"Room31Action", 8, 0x39FD, 0, FAR, Room31Action},
	{"Room32Action", 8, 0x374A, 0, FAR, Room32Action},
	{"Room33Action", 8, 0x352E, 0, FAR, Room33Action},
	{"Room34Action", 8, 0x323E, 0, FAR, Room34Action},
	{"Room35Action", 7, 0x3A30, 0, FAR, Room35Action},
	{"Room36Action", 7, 0x25A6, 0, FAR, Room36Action},
	{"Room39Action", 1, 0x3381, 0, FAR, Room39Action},
	{"Room3DAction", 1, 0x13FD, 0, FAR, Room3DAction},
	{"Room3EAction", 8, 0x30B7, 0, FAR, Room3EAction},
	{"Room0AbAction", 1, 0x2216, 0, FAR, Room0AbAction},
	{"Room0FaAction", 11, 0x11CA, 0, FAR, Room0FaAction},
	{"Room0FbAction", 11, 0x15F9, 0, FAR, Room0FbAction},
	{"Room20aAction", 1, 0x12A1, 0, FAR, Room20aAction},
	{"Room20bAction", 1, 0x299E, 0, FAR, Room20bAction},
	{"Room25aAction", 9, 0x2536, 0, FAR, Room25aAction},
	{"Room25bAction", 9, 0x22FF, 0, FAR, Room25bAction},
	{"Room25cAction", 9, 0x28D6, 0, FAR, Room25cAction},
	{"Room28aAction", 1, 0x301F, 0, FAR, Room28aAction},
	{"Room3CaAction", 1, 0x1BA1, 0, FAR, Room3CaAction},
	{"Room3CbAction", 8, 0x072C, 0, FAR, Room3CbAction},
	{"DefaultResponse", 22, 0x4773, 0, FAR, DefaultResponseNative},
	{"RoomLoop", 4, 0x1F4A, 2, FAR | NO_VERIFY | BOUNDARY, RoomLoopHook},
	{"OverviewSetupA", 3, 0x0458, 0, FAR, OverviewSetupA},
	{"OverviewSetupB", 3, 0x23E8, 0, FAR, OverviewSetupB},
	{"CaveOverviewAction", 13, 0x1A32, 0, FAR, CaveOverviewAction},
	{"Room01Enter", 2, 0x0002, 0, FAR, Room01Enter},
	{"Room02Enter", 2, 0x00F0, 0, FAR, Room02Enter},
	{"Room03Enter", 2, 0x01AF, 0, FAR, Room03Enter},
	{"Room04Enter", 2, 0x0309, 0, FAR, Room04Enter},
	{"Room06Enter", 2, 0x06E0, 0, FAR, Room06Enter},
	{"Room07Enter", 2, 0x0765, 0, FAR, Room07Enter},
	{"Room08Enter", 2, 0x081F, 0, FAR, Room08Enter},
	{"Room09Enter", 2, 0x0877, 0, FAR, Room09Enter},
	{"Room0AaEnter", 2, 0x0904, 0, FAR, Room0AaEnter},
	{"Room0AbEnter", 2, 0x0955, 0, FAR, Room0AbEnter},
	{"Room0BEnter", 2, 0x09B9, 0, FAR, Room0BEnter},
	{"Room0CEnter", 2, 0x0A48, 0, FAR, Room0CEnter},
	{"Room0DEnter", 2, 0x0ADF, 0, FAR, Room0DEnter},
	{"Room0EEnter", 2, 0x0B53, 0, FAR, Room0EEnter},
	{"Room0FaEnter", 2, 0x0CC2, 0, FAR, Room0FaEnter},
	{"Room0FbEnter", 2, 0x0C35, 0, FAR, Room0FbEnter},
	{"Room10Enter", 2, 0x0D51, 0, FAR, Room10Enter},
	{"Room11Enter", 2, 0x0D8A, 0, FAR, Room11Enter},
	{"Room12Enter", 2, 0x0DF7, 0, FAR, Room12Enter},
	{"Room13Enter", 2, 0x0E70, 0, FAR, Room13Enter},
	{"Room14Enter", 2, 0x0EF0, 0, FAR, Room14Enter},
	{"Room15Enter", 2, 0x0F7F, 0, FAR, Room15Enter},
	{"Room16Enter", 2, 0x0FC4, 0, FAR, Room16Enter},
	{"Room17Enter", 2, 0x1075, 0, FAR, Room17Enter},
	{"Room18Enter", 2, 0x10F6, 0, FAR, Room18Enter},
	{"Room19Enter", 2, 0x11CB, 0, FAR, Room19Enter},
	{"Room1AEnter", 2, 0x1277, 0, FAR, Room1AEnter},
	{"Room1BEnter", 2, 0x12D4, 0, FAR, Room1BEnter},
	{"Room1CEnter", 2, 0x13DB, 0, FAR, Room1CEnter},
	{"Room1DEnter", 2, 0x1463, 0, FAR, Room1DEnter},
	{"Room1EEnter", 2, 0x1514, 0, FAR, Room1EEnter},
	{"Room1FEnter", 2, 0x15CC, 0, FAR, Room1FEnter},
	{"Room20aEnter", 2, 0x17A4, 0, FAR, Room20aEnter},
	{"Room20bEnter", 2, 0x1659, 0, FAR, Room20bEnter},
	{"Room21Enter", 2, 0x1801, 0, FAR, Room21Enter},
	{"Room22Enter", 2, 0x183A, 0, FAR, Room22Enter},
	{"Room23Enter", 2, 0x189C, 0, FAR, Room23Enter},
	{"Room24Enter", 2, 0x19A1, 0, FAR, Room24Enter},
	{"Room25aEnter", 2, 0x1B5D, 0, FAR, Room25aEnter},
	{"Room25bEnter", 2, 0x1C7C, 0, FAR, Room25bEnter},
	{"Room25cEnter", 2, 0x1A5B, 0, FAR, Room25cEnter},
	{"Room26Enter", 2, 0x1D8F, 0, FAR, Room26Enter},
	{"Room28Enter", 2, 0x231E, 0, FAR, Room28Enter},
	{"Room29Enter", 2, 0x2433, 0, FAR, Room29Enter},
	{"Room2AEnter", 2, 0x2508, 0, FAR, Room2AEnter},
	{"Room2BEnter", 2, 0x2595, 0, FAR, Room2BEnter},
	{"Room2CEnter", 2, 0x25E6, 0, FAR, Room2CEnter},
	{"Room2DEnter", 2, 0x27C3, 0, FAR, Room2DEnter},
	{"Room2EEnter", 2, 0x2874, 0, FAR, Room2EEnter},
	{"Room2FEnter", 2, 0x28F5, 0, FAR, Room2FEnter},
	{"Room30Enter", 2, 0x2952, 0, FAR, Room30Enter},
	{"Room31Enter", 2, 0x2A57, 0, FAR, Room31Enter},
	{"Room32Enter", 2, 0x2AE4, 0, FAR, Room32Enter},
	{"Room33Enter", 2, 0x2BA8, 0, FAR, Room33Enter},
	{"Room34Enter", 2, 0x2C00, 0, FAR, Room34Enter},
	{"Room35Enter", 2, 0x2C70, 0, FAR, Room35Enter},
	{"Room36Enter", 2, 0x2D1C, 0, FAR, Room36Enter},
	{"Room37Enter", 2, 0x2D9D, 0, FAR, Room37Enter},
	{"Room39Enter", 2, 0x2DFA, 0, FAR, Room39Enter},
	{"Room3AEnter", 2, 0x2E3F, 0, FAR, Room3AEnter},
	{"Room3CaEnter", 2, 0x305C, 0, FAR, Room3CaEnter},
	{"Room3CbEnter", 2, 0x2FF8, 0, FAR, Room3CbEnter},
	{"Room3DEnter", 2, 0x30D8, 0, FAR, Room3DEnter},
	{"Room3EEnter", 2, 0x3135, 0, FAR, Room3EEnter},
	{"Room27Enter", 2, 0x1E34, 0, FAR, Room27Enter},
	{"RunCurrentRoom", 2, 0x317A, 0, FAR, RunCurrentRoom},
});

} // namespace
} // namespace native

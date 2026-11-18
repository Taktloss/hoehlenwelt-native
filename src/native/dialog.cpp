// The dialog participants (g_dlgActors): DialogActorSetup's table.
#include "calls.h"
#include "dialogs.h"
#include "flags.h"
#include "game.h"
#include "globals.h"
#include "items.h"
#include "rooms.h"
#include "native.h"

#include <initializer_list>

namespace native {
namespace {

// A dialog participant record (0x72 bytes, g_dlgActors[1..5]):
//   +0     the colour of its text lines (RenderTextLine)
//   +1     its object slot (0: none)
//   +2     anims: array[0..6] of 16 bytes: the sprites (Longint resource),
//          two more resources, the position (x, y); slot 0 the still sprites,
//          1 the talk sprites (DialogLoadTalkSprites), 3.. the animations of
//          DialogNpcSetTalkAnim
namespace actor {
constexpr int COLOUR = 0, OBJ = 1, ANIMS = 2, ANIM_SIZE = 0x10;
}

struct ActorAnim {
	int slot;
	uint32_t sprites, res2 = 0, res3 = 0;
	bool hasPos = false; // the position is written (else left as it is)
	uint16_t x = 0, y = 0;
};
struct ActorDef {
	uint8_t id, colour, obj;
	std::initializer_list<ActorAnim> anims; // the slots written; the others stay
};

// clang-format off
const ActorDef kActors[] = {
	{0x01, 255, 2, {}},
	{0x02, 54, 5, {{0, resource(1, 232966), resource(1, 262616), 0}, {1, resource(1, 292266)}}},
	{0x03, 15, 4, {{0, resource(1, 410454)}, {1, resource(1, 410454)}}},
	{0x04, 54, 4, {{0, resource(1, 916394)}, {1, resource(1, 933174)}}},
	{0x05, 30, 9, {{0, resource(1, 969562)}, {1, resource(1, 975711)}, {4, resource(1, 994150)}}},
	{0x06, 60, 4, {{0, resource(1, 427576)}, {1, resource(1, 427751)}, {4, 0}}},
	{0x07, 60, 4, {{0, resource(1, 1265069)}, {1, resource(1, 1265444)}, {4, 0}}},
	{0x08, 30, 5, {{0, resource(1, 1267200)}, {1, resource(1, 1268931)}, {4, 0}}},
	{0x09, 54, 4, {{0, resource(1, 436388)}, {1, resource(1, 436459)}, {4, resource(1, 1437521), 0, 0, true, 196, 217}, {5, resource(1, 1438974), 0, 0, true, 318, 211}}},
	{0x0A, 17, 9, {{0, resource(1, 3384178)}, {1, resource(1, 3384913)}, {4, 0}, {5, 0}}},
	{0x0B, 54, 8, {{0, resource(1, 3380515)}, {1, resource(1, 3381250)}, {4, 0}, {5, 0}}},
	{0x0C, 60, 5, {{0, resource(1, 1490029)}, {1, resource(1, 1490190)}, {4, 0}, {5, 0}}},
	{0x0D, 240, 4, {{0, resource(1, 1500843)}, {1, resource(1, 1501270)}}},
	{0x0E, 17, 4, {{0, resource(1, 1480708)}, {1, resource(1, 1482354)}}},
	{0x0F, 54, 4, {{0, resource(1, 1539448)}, {1, resource(1, 1542818)}}},
	{0x10, 15, 5, {{0, resource(1, 1615096)}, {1, resource(1, 1616294)}}},
	{0x11, 15, 6, {{0, resource(1, 1619880)}, {1, resource(1, 1621078)}}},
	{0x12, 15, 7, {{0, resource(1, 1624067)}, {1, resource(1, 1625265)}}},
	{0x13, 30, 6, {{0, resource(1, 1582108)}, {1, resource(1, 1628851)}}},
	{0x14, 40, 4, {{0, resource(1, 1726432)}, {1, resource(1, 1726455)}}},
	{0x15, 4, 8, {{0, resource(1, 1640630)}, {1, resource(1, 1640630)}, {4, resource(1, 1644237)}, {5, resource(1, 1651447)}, {6, resource(1, 1665863)}}},
	{0x16, 54, 8, {{0, resource(1, 1678120)}, {1, resource(1, 1678191)}}},
	{0x17, 31, 4, {{0, resource(1, 1840874)}, {1, resource(1, 1871513)}}},
	{0x18, 15, 4, {{0, resource(1, 408411)}, {1, resource(1, 409340)}}},
	{0x19, 45, 6, {{0, resource(1, 1979838)}, {1, resource(1, 1979380)}}},
	{0x1A, 45, 5, {{0, resource(1, 1980069)}, {1, resource(1, 1980356)}}},
	{0x1B, 45, 4, {{0, resource(1, 2053574)}, {1, resource(1, 2051014)}}},
	{0x1C, 45, 6, {{0, resource(1, 2116238)}, {1, resource(1, 2116323)}}},
	{0x1D, 45, 7, {{0, resource(1, 2116894)}, {1, resource(1, 2116978)}}},
	{0x1E, 60, 9, {{0, resource(1, 1816781)}, {1, resource(1, 1816878)}}},
	{0x1F, 45, 4, {{0, resource(1, 2140336)}, {1, resource(1, 2140563)}}},
	{0x20, 45, 8, {{0, resource(1, 2142574)}, {1, resource(1, 2142606)}}},
	{0x21, 30, 5, {{0, resource(1, 1981492)}, {1, resource(1, 1981653)}}},
	{0x22, 59, 4, {{0, resource(1, 1517873)}, {1, resource(1, 1532808)}}},
	{0x23, 53, 7, {{0, resource(1, 1678835)}, {1, resource(1, 1702799)}}},
	{0x24, 54, 9, {{0, resource(1, 1985563)}, {1, resource(1, 1985702)}}},
	{0x25, 54, 4, {{0, resource(1, 1964951)}, {1, resource(1, 1965093)}}},
	{0x26, 30, 4, {{0, resource(1, 1965511)}, {1, resource(1, 1965599)}}},
	{0x27, 30, 7, {{0, resource(1, 1965855)}, {1, resource(1, 1965918)}}},
	{0x28, 30, 4, {{0, resource(1, 2271496)}, {1, resource(1, 2271496)}}},
	{0x29, 30, 4, {{0, resource(1, 2271686)}, {1, resource(1, 2271686)}}},
	{0x2A, 30, 4, {{0, resource(1, 2300779)}, {1, resource(1, 2306404)}}},
	{0x2B, 4, 4, {{0, resource(1, 1973210)}, {1, resource(1, 1973608)}}},
	{0x2C, 30, 5, {{0, resource(1, 1975976)}, {1, resource(1, 1976374)}}},
	{0x2D, 30, 4, {{0, resource(1, 1966044)}, {1, resource(1, 1966231)}}},
	{0x2E, 54, 4, {{0, resource(1, 1967276)}, {1, resource(1, 1967674)}}},
	{0x2F, 30, 5, {{0, resource(1, 1969254)}, {1, resource(1, 1969652)}}},
	{0x30, 29, 4, {{0, resource(1, 1971626)}, {1, resource(1, 1972024)}}},
	{0x31, 59, 5, {{0, resource(1, 1517873)}, {1, resource(1, 1532808)}}},
	{0x32, 30, 4, {{0, resource(1, 3170873)}, {1, resource(1, 3170990)}}},
	{0x33, 61, 5, {{0, resource(1, 3171672)}, {1, resource(1, 3172045)}, {4, resource(1, 3172787)}}},
	{0x34, 29, 6, {{0, resource(1, 3176394)}, {1, resource(1, 3176511)}}},
	{0x35, 61, 5, {{0, resource(1, 3173589)}, {1, resource(1, 3173589)}}},
	{0x36, 54, 6, {{0, resource(1, 3173992)}, {1, resource(1, 3174395)}}},
};
// clang-format on

// procedure StartDialog(id, mode, npcNode, opt1, opt2, opt3, opt4: Byte)
//   (19:76DF)
// Sets up a dialogue (DialogRun runs it): the state, the participants
// (1: the hero, 2..: the NPCs, DialogActorSetup) and the record in HW.003.
// Starts with the NPC's node, or with the hero's options when it is 0.
// Exit: AX, CX, DI from the last DialogActorSetup (no such dialogue: AX =
// id, CX as at entry, DI at participant 5), ES = DS.
struct DialogDef {
	uint8_t id, record;
	std::initializer_list<uint8_t> npcs; // participants 2.. (DialogActorSetup ids)
};
// clang-format off
const DialogDef kDialogs[] = {
	{0x01, 0x00, {0x03}},
	{0x02, 0x01, {0x06}},
	{0x03, 0x02, {0x02}},
	{0x05, 0x03, {0x04}},
	{0x06, 0x05, {0x27}},
	{0x08, 0x12, {0x25}},
	{0x0A, 0x36, {0x2B, 0x2C}},
	{0x0B, 0x04, {0x08, 0x07}},
	{0x0C, 0x35, {0x2B, 0x2C}},
	{0x0D, 0x10, {0x2D}},
	{0x0E, 0x0F, {0x2B, 0x2C}},
	{0x0F, 0x0E, {0x26}},
	{0x10, 0x0D, {0x29}},
	{0x11, 0x3A, {0x2E, 0x2F}},
	{0x14, 0x0A, {0x05}},
	{0x15, 0x09, {0x0D}},
	{0x16, 0x13, {0x14}},
	{0x17, 0x14, {0x14}},
	{0x18, 0x00, {0x32, 0x33}},
	{0x19, 0x3D, {0x33, 0x32}},
	{0x1A, 0x3E, {0x32, 0x33}},
	{0x1B, 0x3F, {0x33, 0x32}},
	{0x1C, 0x40, {0x33}},
	{0x1D, 0x43, {0x34, 0x32, 0x33}},
	{0x1E, 0x15, {0x0C}},
	{0x1F, 0x17, {0x0E}},
	{0x20, 0x29, {0x1A}},
	{0x21, 0x21, {0x0E}},
	{0x23, 0x18, {0x0E}},
	{0x24, 0x22, {0x13}},
	{0x25, 0x25, {0x13}},
	{0x26, 0x31, {0x21, 0x22, 0x23, 0x24}},
	{0x27, 0x16, {0x0F}},
	{0x28, 0x24, {0x16}},
	{0x29, 0x1C, {0x10, 0x11, 0x12}},
	{0x2A, 0x1D, {0x10, 0x11, 0x12}},
	{0x2B, 0x1E, {0x10, 0x11, 0x12}},
	{0x2C, 0x1F, {0x10, 0x11, 0x12}},
	{0x2D, 0x20, {0x10, 0x11, 0x12}},
	{0x2E, 0x08, {0x09}},
	{0x30, 0x07, {0x0B}},
	{0x32, 0x3B, {0x2E}},
	{0x35, 0x2F, {0x1F}},
	{0x38, 0x1A, {0x1D}},
	{0x39, 0x19, {0x1D}},
	{0x3B, 0x1B, {0x19}},
	{0x3C, 0x2C, {0x1C}},
	{0x3D, 0x27, {0x19}},
	{0x3E, 0x2B, {0x1B}},
	{0x3F, 0x37, {0x20}},
	{0x41, 0x30, {0x20}},
	{0x42, 0x2D, {0x1D}},
	{0x43, 0x2E, {0x1D}},
	{0x45, 0x06, {0x0A, 0x0B}},
	{0x46, 0x2A, {0x17, 0x1E}},
	{0x48, 0x26, {0x17}},
	{0x49, 0x28, {0x18}},
	{0x4A, 0x34, {0x18}},
	{0x4D, 0x33, {0x2A}},
	{0x5A, 0x39, {0x33}},
	{0x5D, 0x38, {0x30}},
	{0x5E, 0x3C, {0x31}},
	{0x5F, 0x41, {0x33, 0x32}},
	{0x60, 0x42, {0x35, 0x36, 0x32}},
	{0x62, 0x32, {0x28}},
	{0x63, 0x23, {0x15}},
};
// clang-format on

void StartDialog(Ctx &c) {
	uint8_t id = c.argB(18);
	c.s8(g_dialogActive, 1);
	c.s8(g_dialogId, id);
	c.s8(g_dialogMode, c.argB(16));
	c.s8(g_dlgNpcNode, c.argB(14));
	c.s8(g_dlgOption1, c.argB(12));
	c.s8(g_dlgOption2, c.argB(10));
	c.s8(g_dlgOption3, c.argB(8));
	c.s8(g_dlgOption4, c.argB(6));
	auto actor = [&](int i) { return c.ds((uint16_t)(g_dlgActors + (i - 1) * 0x72)); };
	for (int i = 1; i <= 5; i++) { // no object; the positions of anim slots 1, 4, 5, 6 cleared
		Ptr a = actor(i);
		c.wb(a, actor::OBJ, 0);
		for (int slot : {1, 4, 5, 6})
			c.wd(a, actor::ANIMS + slot * actor::ANIM_SIZE + 12, 0);
	}
	uint16_t ax = id, cx = (uint16_t)c.entryR[R_CX], di = actor(5).off;
	for (const DialogDef &d : kDialogs) {
		if (d.id != id)
			continue;
		c.callFar(19, 0x5D0C, Args().p(actor(1)).w(1)); // DialogActorSetup: the hero
		int i = 2;
		for (uint8_t npc : d.npcs)
			c.callFar(19, 0x5D0C, Args().p(actor(i++)).w(npc)); // DialogActorSetup
		ax = (uint16_t)c.cpu.r[R_AX];
		cx = (uint16_t)c.cpu.r[R_CX];
		di = (uint16_t)c.cpu.r[R_DI];
		c.s8(g_dialogRecord, d.record);
		break;
	}
	c.cpu.set16(R_AX, ax);
	c.cpu.set16(R_CX, cx);
	c.cpu.set16(R_DI, di);
	c.cpu.loadSeg(S_ES, c.m.segSel[26]);
}

// procedure DialogActorSetup(var actor; id: Byte)   (19:5D0C)
void DialogActorSetup(Ctx &c) {
	Ptr rec = c.argP(8);
	uint8_t id = c.argB(6);
	uint16_t ax = (uint16_t)((c.entryR[R_AX] & 0xFF00) | id), di = rec.off;
	for (const ActorDef &a : kActors) {
		if (a.id != id)
			continue;
		c.wb(rec, actor::COLOUR, a.colour);
		c.wb(rec, actor::OBJ, a.obj);
		for (const ActorAnim &s : a.anims) {
			int o = actor::ANIMS + s.slot * actor::ANIM_SIZE;
			c.wd(rec, o, s.sprites);
			c.wd(rec, o + 4, s.res2);
			c.wd(rec, o + 8, s.res3);
			if (s.hasPos) {
				c.ww(rec, o + 12, s.x);
				c.ww(rec, o + 14, s.y);
			}
			di = (uint16_t)(rec.off + o);
		}
		// exit registers: the original's with statements leave DI at the last
		// slot (ids 1..0C go through all seven); AX is 0 after a slot
		if (id <= 0x0C)
			di = (uint16_t)(rec.off + actor::ANIMS + 6 * actor::ANIM_SIZE);
		if (id != 1)
			ax = 0;
		break;
	}
	c.cpu.set16(R_AX, ax);
	c.cpu.set16(R_DI, di);
	c.cpu.loadSeg(S_ES, rec.sel);
}

// ---- the two copies of the dialog engine in segment 19: HW003 for all
// dialogues but Gusmar's (0x18, HW010; RoomLoop picks DialogRun010). They
// differ in the layout of DialogRun's frame, which their nested procedures
// reach through the parent's BP, and in the addresses of those procedures.
// Offsets are from that BP (16-bit, the frames are bigger than 32K).
// Lines are Pascal strings of lineSize bytes; hero option i (1..), line j
// (1..4) at heroLine0 + i * heroSize + j * lineSize, NPC node i, line j
// (1..npcLines) at npcLine0 + i * npcSize + j * lineSize.
struct DialogLayout {
	uint16_t heroSize, heroNext; // hero option records: the NPC node after it
	uint16_t npcSize, npcOptions; // NPC node records: the four hero options
	uint16_t line;               // byte: the line to speak next, 0xFF: done
	uint16_t speaker;            // byte: the dialog actor that speaks (0: none)
	uint16_t event;              // byte: the line's "#NN" (DialogEvents1/2/3)
	uint16_t anim;               // byte: the NPC line's talk animation ("#N")
	uint16_t choice;             // byte: the option the hero chose
	uint16_t lineSize, heroLine0, npcLine0, npcLines;
	uint16_t records, recordSize; // the record read from the file
	int heroOptions, npcNodes;    // decrypted by DialogLoadHw
	uint16_t frameSize;           // DialogRun's
	uint16_t fileName, hashStr, spaceStr; // strings in segment 19: "HW.0xx", "#", " "
	struct {                      // the nested procedures (segment 19)
		uint16_t loadHw, lineSkipsChoice, parseLine, afterHeroLine, afterNpcLine, speakHero,
		    npcSetTalkAnim, speakNpc, showOptions, optionsSetup, optionHighlight, shadeOptionPanel,
		    chooseOption, loadTalkSprites, restoreActors;
	} fn;
};
// clang-format off
constexpr DialogLayout HW003 = {
	0xFE, 0x214A, 0x274, 0x73A2, 0x214F, 0x214C, 0x214D, 0x214B, 0x214E,
	0x3E, 0x2014, 0x70F8, 10, 0x2150, 0xDE2E, 0x53, 0x39, 0xDEBC, 0x820A, 0x843C, 0x91C9,
	{0x8211, 0x8402, 0x843E, 0x8579, 0x85CD, 0x864B, 0x8995, 0x8BC3, 0x91CB, 0x9371, 0x9520, 0x9601,
	 0x9857, 0x9C38, 0xA6E7}};
constexpr DialogLayout HW010 = {
	0x116, 0x2E04, 0x15C, 0x9EF2, 0x2E09, 0x2E06, 0x2E07, 0x2E05, 0x2E08,
	0x44, 0x2CB0, 0x9D5A, 5, 0x2E0A, 0xD174, 0x68, 0x47, 0xD202, 0xAE9B, 0xB0CD, 0xBE5A,
	{0xAEA2, 0xB093, 0xB0CF, 0xB20A, 0xB25E, 0xB2DC, 0xB626, 0xB854, 0xBE5C, 0xC002, 0xC1B1, 0xC292,
	 0xC49C, 0xC87D, 0xD2D3}};
// clang-format on

Ptr parentVar(Ctx &c, uint16_t off) { return c.ss((uint16_t)(c.argW(4) + off)); }

// Pascal string runtime (segment 25) on frame strings
void sysCopy(Ctx &c, Ptr dst, Ptr src, uint16_t index, uint16_t count) {
	c.callFar(25, 0x0DF3, Args().p(dst).p(src).w(index).w(count)); // dst := Copy(src, index, count)
}
void sysStrStore(Ctx &c, Ptr src, Ptr dst, uint16_t max) {
	c.callFar(25, 0x0DCF, Args().p(src).p(dst).w(max)); // dst := src
}
uint16_t sysPos(Ctx &c, Ptr sub, Ptr s) { return (uint16_t)c.callFar(25, 0x0E60, Args().p(sub).p(s)); }

// procedure DialogLoadHw003(record: Byte)   (19:8211, HW010 19:AEA2)
// Reads the dialogue's record from HW.003 (HW.010) into DialogRun's frame
// and decrypts its lines in place: the characters (not the length byte) of
// the hero options' lines XOR 0x97, of the NPC nodes' lines XOR 0xB9.
// Exit: CX = the last decrypted character index (else SYS_Close's), ES = SS.
constexpr uint16_t DIALOG_FILE = (uint16_t)-0x82; // DialogRun's file variable

void dialogLoadHw(Ctx &c, const DialogLayout &l) {
	uint16_t bp = c.frame(0x104).off;
	Ptr name = c.ss(bp - 0x104), file = parentVar(c, DIALOG_FILE);
	Ptr recs = parentVar(c, l.records);
	c.callFar(25, 0x0DB5, Args().p(name).p(c.ds(g_cdPath)));                // SYS_StrLoad
	c.callFar(25, 0x0E34, Args().p(name).p(P(c.m.segSel[19], l.fileName))); // SYS_StrConcat "HW.0xx"
	c.callFar(25, 0x0ACA, Args().p(file).p(name));                          // SYS_Assign
	Regs r = c.entryRegs();
	r.bx = (uint16_t)c.cpu.r[R_BX];
	r.si = (uint16_t)c.cpu.r[R_SI];
	r.di = file.off;
	c.callRegs(25, 0x0B05, true, r, Args().p(file).w(l.recordSize)); // SYS_Reset
	c.callFar(25, 0x0C58, Args().p(file).w(0).w(c.argB(6)));         // SYS_Seek
	c.callFar(25, 0x0BBA, Args().p(file).p(recs));                   // SYS_ReadRec
	c.callFar(25, 0x0B86, Args().p(file));                           // SYS_Close
	uint16_t cx = (uint16_t)c.cpu.r[R_CX];
	auto decrypt = [&](uint16_t off, uint8_t key) {
		Ptr line = parentVar(c, off);
		uint8_t len = c.rb(line);
		for (int k = 1; k <= len; k++)
			c.wb(line, k, c.rb(line, k) ^ key);
		if (len)
			cx = len;
	};
	for (int i = 1; i <= l.heroOptions; i++)
		for (int j = 1; j <= 4; j++)
			decrypt((uint16_t)(l.heroLine0 + i * l.heroSize + j * l.lineSize), 0x97);
	for (int i = 1; i <= l.npcNodes; i++)
		for (int j = 1; j <= l.npcLines; j++)
			decrypt((uint16_t)(l.npcLine0 + i * l.npcSize + j * l.lineSize), 0xB9);
	c.cpu.set16(R_CX, cx);
	c.cpu.loadSeg(S_ES, recs.sel);
}
void DialogLoadHw003(Ctx &c) { dialogLoadHw(c, HW003); }
void DialogLoadHw010(Ctx &c) { dialogLoadHw(c, HW010); }

// function DialogParseLine(line: String): String   (19:843E, HW010 19:B0CF
// DialogStripMarkers; the result
// string is at [bp+10], pushed by the caller)
// The line without its markers: a leading '&' or '+' (1 character), '='
// (2) or '#' (3), each checked in turn; a "#NN" in the line sets the event
// number and drops the last three characters.
// Exit: AX, CX from SYS_StrStore.
void dialogParseLine(Ctx &c, const DialogLayout &l) {
	uint16_t bp = c.frame(0x202).off;
	Ptr line = c.ss(bp - 0x100), tmp = c.ss(bp - 0x202), code = c.ss(bp - 0x102);
	Ptr src = c.argP(6), hash = P(c.m.segSel[19], l.hashStr); // "#"
	uint8_t n = c.rb(src);
	for (int i = 0; i <= n; i++) // the value parameter's copy
		c.wb(line, i, c.rb(src, i));
	auto dropFront = [&](uint16_t from) { // line := Copy(line, from, Length(line))
		sysCopy(c, tmp, line, from, c.rb(line));
		sysStrStore(c, tmp, line, 0xFF);
	};
	if (c.rb(line, 1) == '&' || c.rb(line, 1) == '+')
		dropFront(2);
	if (c.rb(line, 1) == '=')
		dropFront(3);
	if (c.rb(line, 1) == '#')
		dropFront(4);
	if ((int16_t)sysPos(c, hash, line) > 0) {
		uint16_t at = sysPos(c, hash, line);
		sysCopy(c, tmp, line, at + 1, 2);
		uint16_t event = (uint16_t)c.callFar(25, 0x1BB7, Args().p(tmp).p(code)); // SYS_Val
		c.wb(parentVar(c, l.event), 0, (uint8_t)event);
		sysCopy(c, tmp, line, 1, c.rb(line) - 3);
		sysStrStore(c, tmp, line, 0xFF);
	}
	sysStrStore(c, line, c.argP(10), 0xFF);
}
void DialogParseLine(Ctx &c) { dialogParseLine(c, HW003); }
void DialogStripMarkers(Ctx &c) { dialogParseLine(c, HW010); }

// procedure DialogAfterHeroLine(option: Byte)   (19:8579, HW010 19:B20A)
// After the hero's line: the NPC answers with the option's node next (none:
// the dialog ends); the line counter starts again.
// Exit: AX = high byte of option * record size | the node.
void dialogAfterHeroLine(Ctx &c, const DialogLayout &l) {
	uint16_t rec = (uint16_t)(c.argB(6) * l.heroSize);
	uint8_t node = c.rb(parentVar(c, rec), l.heroNext);
	c.s8(g_dlgNpcNode, node);
	c.s8(g_dlgOption1, 0);
	c.s8(g_dlgOption2, 0);
	c.s8(g_dlgOption3, 0);
	c.s8(g_dlgOption4, 0);
	c.wb(parentVar(c, l.line), 0, 1);
	c.s8(g_dialogHeroTurn, 0);
	if (!c.g8(g_dlgNpcNode))
		c.s8(g_dialogActive, 0);
	c.wb(parentVar(c, l.speaker), 0, 0);
	c.cpu.set16(R_AX, (uint16_t)((rec & 0xFF00) | node));
}
void DialogAfterHeroLine(Ctx &c) { dialogAfterHeroLine(c, HW003); }
void DialogAfterHeroLine010(Ctx &c) { dialogAfterHeroLine(c, HW010); }

// procedure DialogAfterNpcLine(node: Byte)   (19:85CD, HW010 19:B25E)
// After the NPC's line: the hero chooses from the node's options (none:
// the dialog ends).
// Exit: AX = high byte of node * record size | option 4.
void dialogAfterNpcLine(Ctx &c, const DialogLayout &l) {
	uint16_t rec = (uint16_t)(c.argB(6) * l.npcSize);
	Ptr opts = parentVar(c, rec);
	c.s8(g_dlgNpcNode, 0);
	c.s8(g_dlgOption1, c.rb(opts, l.npcOptions));
	c.s8(g_dlgOption2, c.rb(opts, l.npcOptions + 1));
	c.s8(g_dlgOption3, c.rb(opts, l.npcOptions + 2));
	uint8_t opt4 = c.rb(opts, l.npcOptions + 3);
	c.s8(g_dlgOption4, opt4);
	c.wb(parentVar(c, l.line), 0, 1);
	c.s8(g_dialogHeroTurn, 1);
	if (!c.g8(g_dlgOption1))
		c.s8(g_dialogActive, 0);
	c.cpu.set16(R_AX, (uint16_t)((rec & 0xFF00) | opt4));
}
void DialogAfterNpcLine(Ctx &c) { dialogAfterNpcLine(c, HW003); }
void DialogAfterNpcLine010(Ctx &c) { dialogAfterNpcLine(c, HW010); }

// function DialogLineSkipsChoice(line: String): Boolean   (19:8402, HW010
// 19:B093, identical)
// True when the hero says the line without a choice: it starts with '&' or
// there is only one option. The string is a value parameter: copied into
// the frame first, as in the original.
// Exit: AL = the result, AH from the CX at entry, CX = 0, ES = SS.
void DialogLineSkipsChoice(Ctx &c) {
	uint16_t bp = c.frame(0x102).off;
	Ptr line = c.ss(bp - 0x102), result = c.ss(bp - 1), src = c.argP(6);
	uint8_t n = c.rb(src);
	for (int i = 0; i <= n; i++)
		c.wb(line, i, c.rb(src, i));
	c.wb(result, 0, c.rb(line, 1) == '&' || !c.g8(g_dlgOption2));
	uint8_t r = c.rb(result);
	c.cpu.set16(R_AX, (uint16_t)((c.entryR[R_CX] & 0xFF00) | r));
	c.cpu.set16(R_CX, 0);
	c.cpu.loadSeg(S_ES, line.sel);
	c.retB(r);
}

// procedure DialogRestoreActors   (19:A6E7, HW010 19:D2D3)
// After a dialogue: frees the NPC's talk sprites, gives every other
// participant (2..5) its still sprites back and restores its object from the
// copy DialogRun saved in object slot 15 + participant. Objects that were
// hidden for the dialogue are drawn once more into the background (shown,
// RenderFrame, hidden again; not in HW010's copy).
// Exit: AX = RenderFrame's high byte | the dialogue id, CX from RenderFrame,
// ES = DS.
struct ShownObjects {
	bool (*when)(Ctx &c);
	std::initializer_list<int> objs;
};
bool dlgIs(Ctx &c, uint8_t id) { return c.g8(g_dialogId) == id; }
// clang-format off
const ShownObjects kShownAfterDialog[] = {
	{[](Ctx &c) { return !c.g8(g_flags + flag::QUALBERT_IN_INN) && dlgIs(c, dlg::QUALBERT_PIE); }, {4, 7}},
	{[](Ctx &c) { return dlgIs(c, dlg::DOLMONAR_LECTURE); }, {8}},
	{[](Ctx &c) { return dlgIs(c, dlg::DRAKKEN_MARCHING_ORDERS); }, {8, 9}},
	{[](Ctx &c) { return dlgIs(c, dlg::HUSBARUL_ARRIVAL); }, {4, 5}},
	{[](Ctx &c) { return dlgIs(c, dlg::HELLAMI_CELL); }, {4}},
	{[](Ctx &c) { return dlgIs(c, dlg::DOLMONAR_LECTURE_QUESTIONS); }, {5}},
	{[](Ctx &c) {
		 return (dlgIs(c, dlg::REBELS_DOLMONAR) || dlgIs(c, dlg::REBELS_FIRST_MEETING) || dlgIs(c, dlg::REBELS_AFTER_PRANK)) &&
		        c.g8(g_flags + flag::ROOM2F_REBELS_GONE_THIS_VISIT);
	 }, {4, 5}},
	{[](Ctx &c) { return dlgIs(c, dlg::HELLAMI_ESCAPE_TRICK); }, {8}},
};
// clang-format on

void dialogRestoreActors(Ctx &c, bool redraw) {
	Ptr npc = gameObject(c, c.g8(g_dialogNpcObj));
	uint8_t mode = c.g8(g_dialogMode);
	uint16_t frames = mode == 0xA || mode == 0x12 ? 4 : mode == 0xC ? 6 : c.rb(npc, obj::NUM_FRAMES);
	c.callFar(24, 0x3D65, Args().p(npc).w(frames)); // SpriteSetFree
	if (mode != 6 && mode != 0xA && mode != 0xC && mode != 0x12 && mode != 0x14)
		c.s8(g_hero + obj::LAYER, 3);
	c.s8(g_numObjects, (uint8_t)(c.g8(g_numObjects) - 1));
	c.s8(g_textFirstObj, (uint8_t)(c.g8(g_textFirstObj) - 1));

	uint16_t ax = 5;
	for (int i = 2; i <= 5; i++) {
		Ptr a = c.ds((uint16_t)(g_dlgActors + (i - 1) * 0x72));
		ax = (uint16_t)i;
		if (!c.rb(a, actor::OBJ))
			continue;
		auto o = [&]() { return gameObject(c, c.rb(a, actor::OBJ)); };
		Ptr still = a + actor::ANIMS; // slot 0: sprites, res2, res3
		c.callFar(24, 0x3D65, Args().p(o()).w(c.rb(o(), obj::NUM_FRAMES))); // SpriteSetFree
		c.callFar(24, 0x401D, Args().p(o()).d(c.rd(still)).w(0));           // SpriteSetLoad
		c.s8(g_dialogNpcFrames, c.rb(o(), obj::NUM_FRAMES));
		for (int k = 1; k <= 2; k++)
			if (c.rd(still, 4 * k)) {
				c.callFar(24, 0x401D, Args().p(o()).d(c.rd(still, 4 * k)).w(c.g8(g_dialogNpcFrames))); // SpriteSetLoad
				c.s8(g_dialogNpcFrames, (uint8_t)(c.g8(g_dialogNpcFrames) + c.rb(o(), obj::NUM_FRAMES)));
			}
		Ptr dst = o(), saved = gameObject(c, 15 + i);
		for (uint16_t f : {obj::X, obj::Y})
			c.ww(dst, f, c.rw(saved, f));
		c.wd(dst, obj::POS, c.rd(saved, obj::POS));
		c.ww(dst, 4, c.rw(saved, 4));
		c.wb(dst, obj::MASKED, c.rb(saved, obj::MASKED));
		c.ww(dst, 6, c.rw(saved, 6));
		c.wd(dst, obj::FRAMES, c.rd(saved, obj::FRAMES));
		c.wd(dst, obj::ORIGIN, c.rd(saved, obj::ORIGIN));
		for (uint16_t f : {obj::MODE, obj::LAYER, obj::NUM_FRAMES, obj::DEPTH})
			c.wb(dst, f, c.rb(saved, f));
		for (uint16_t f : {obj::PERIOD, obj::CHANCE})
			c.ww(dst, f, c.rw(saved, f));
		for (uint16_t f : {obj::RUNNING, obj::EXTRA, obj::FRAME})
			c.wb(dst, f, c.rb(saved, f));
		c.wb(dst, obj::CHANGED, 1);
		ax = c.rb(saved, obj::FRAME);
	}
	if (!redraw) { // HW010
		c.cpu.set16(R_AX, ax);
		c.cpu.loadSeg(S_ES, c.m.segSel[26]);
		return;
	}

	// (the conditions are on different dialogues: the order does not matter)
	auto setLayer = [&](int n, uint8_t layer) { c.s8(g_objects + n * obj::SIZE + obj::LAYER, layer); };
	for (const ShownObjects &s : kShownAfterDialog)
		if (s.when(c))
			for (int n : s.objs) {
				setLayer(n, 1);
				c.s8(g_objects + n * obj::SIZE + obj::CHANGED, 1);
			}
	if (dlgIs(c, dlg::DRAKKEN_OFFICER) && c.g8(g_flags + flag::GAME_OVER))
		for (int n : {4, 5}) { // the game is over: the soldiers stay hidden
			setLayer(n, 0xFF);
			c.s8(g_objects + n * obj::SIZE + obj::CHANGED, 0);
		}
	c.s8(g_hero + obj::CHANGED, 1);
	c.callFar(24, 0x384E); // RenderFrame
	for (const ShownObjects &s : kShownAfterDialog)
		if (s.when(c))
			for (int n : s.objs)
				setLayer(n, 0xFF);
	c.cpu.set16(R_AX, (uint16_t)((c.cpu.r[R_AX] & 0xFF00) | c.g8(g_dialogId)));
	c.cpu.loadSeg(S_ES, c.m.segSel[26]);
}
void DialogRestoreActors(Ctx &c) { dialogRestoreActors(c, true); }
void DialogRestoreActors010(Ctx &c) { dialogRestoreActors(c, false); }

// ---- the option panel (procedures nested in DialogChooseOption, whose
// frame holds: [+6..+0xC] options 4..1, [-6..-3] the screen lines of
// options 1..4, [-7], [-0x13] the hotspot of option 1's first line,
// [-0x14] the last option's hotspot)
constexpr int16_t OPT_ARGS = 0xC;  // option 1; option k at 0xC - 2k
constexpr int16_t OPT_LINES = -6;  // option 1's line count; option k at -6 + k
constexpr int16_t OPT_FIRST_HOTSPOT = -0x13, OPT_LAST_HOTSPOT = -0x14;
constexpr uint16_t PANEL_TOP = 0x136, PANEL_LEFT = 5, PANEL_RIGHT = 0x27B, PANEL_BOTTOM = 0x18C;
constexpr uint16_t BAND_SIZE = 0xFA00, SCREEN_W = 640;

// procedure DialogShowOptions2(y: Word; option: Byte; var lines: Byte)
//   (19:91CB, HW010 19:BE5C DialogShowOptions)
// One option in the panel: its lines (while the next starts with '+') as
// text objects at (8, y + 15 per line) in colour 0x3F, slots after the
// lines so far ([-7]), and a hotspot over the whole width (id: the parent's
// [-0x14]) that grows with every line. Counts its lines (and g_sayLines).
void dialogShowOptions(Ctx &c, const DialogLayout &l) {
	Ptr buf = c.ss((uint16_t)(c.frame(0x102).off - 0x102));
	Ptr lines = c.argP(6), shown = parentVar(c, -7);
	uint16_t run = c.rw(parentVar(c, 4)); // DialogRun's BP (DialogChooseOption's parent)
	uint16_t y0 = c.argW(12);
	auto src = [&](int i) { return c.ss((uint16_t)(run + c.argB(10) * l.heroSize + i * l.lineSize + l.heroLine0)); };
	uint8_t hotspot = c.rb(parentVar(c, OPT_LAST_HOTSPOT));
	for (int i = 1;; i++) {
		uint16_t y = (uint16_t)((i - 1) * 0xF + y0);
		Args parse = Args().p(buf).p(src(i)).w(run); // DialogParseLine(line) into buf
		c.callNear(19, l.fn.parseLine, parse);
		c.callFar(24, 0x494C, Args().w((uint16_t)(c.rb(shown) + i)).w(8).w(y).p(buf).w(0x3F)); // RenderText
		if (i == 1)
			defineHotspot(c, {}, P(c.m.segSel[19], l.spaceStr), hotspot, 1, {0, y, 0x27F, (uint16_t)(y + 0xF)}, 1, {0, 0}, 0);
		c.callFar(24, 0x4C84, Args().p(gameObject(c, c.g8(g_numObjects)))); // ObjectSetAnimModeE
		c.wb(lines, 0, (uint8_t)(c.rb(lines) + 1));
		c.s8(g_sayLines, (uint8_t)(c.g8(g_sayLines) + 1));
		if (i > 1) // the hotspot's bottom
			c.s16((uint16_t)(g_hotspotGeom + hotspot * 0xF + 8), (uint16_t)(c.g16((uint16_t)(g_hotspotGeom + hotspot * 0xF + 8)) + 0xF));
		if (c.rb(src(i + 1), 1) != '+')
			break;
	}
	c.wb(shown, 0, (uint8_t)(c.rb(shown) + c.rb(lines)));
}
void DialogShowOptions2(Ctx &c) { dialogShowOptions(c, HW003); }
void DialogShowOptions(Ctx &c) { dialogShowOptions(c, HW010); }

// procedure DialogOptionsSetup   (19:9371, HW010 19:C002)
// Shows the hero's options as text lines below each other (DialogShowOptions2:
// 15 pixels per line, 3 between options) and adds the panel object behind
// them: 0x27F x 0x5A at (0, 0x136), hidden until drawn, depth 9.
// Exit: ES = DS.
void dialogOptionsSetup(Ctx &c, const DialogLayout &l) {
	uint16_t bp = c.frame(6).off;
	for (int k = 1; k <= 4; k++)
		c.wb(parentVar(c, OPT_LINES - 1 + k), 0, 0);
	c.wb(c.ss(bp), -1, 4); // the loop counter as the original leaves it
	c.wb(parentVar(c, -7), 0, 0);
	c.s8(g_sayLines, 0);
	uint16_t first = (uint16_t)(c.g8(g_numHotspots) + 0x12);
	c.wb(parentVar(c, OPT_FIRST_HOTSPOT), 0, (uint8_t)first);
	c.wb(parentVar(c, OPT_LAST_HOTSPOT), 0, (uint8_t)first);
	uint16_t lines = 0, hi = first & 0xFF00; // AH of the option argument
	for (int k = 0; k < 4; k++) {
		uint8_t opt = c.rb(parentVar(c, OPT_ARGS - 2 * k));
		if (k)
			lines += c.rb(parentVar(c, OPT_LINES + k - 1));
		uint16_t y = (uint16_t)(0x13B + 3 * k + lines * 0xF);
		if (k)
			hi = y & 0xFF00;
		if (opt) {
			c.callNear(19, l.fn.showOptions, Args().w(y).w(hi | opt).p(parentVar(c, OPT_LINES + k)).w(c.argW(4))); // DialogShowOptions2
			c.wb(parentVar(c, OPT_LAST_HOTSPOT), 0, (uint8_t)(c.rb(parentVar(c, OPT_LAST_HOTSPOT)) + 1));
		}
	}
	c.s8(g_numObjects, (uint8_t)(c.g8(g_numObjects) + 1));
	Ptr o = gameObject(c, c.g8(g_numObjects));
	c.callFar(24, 0x3DAB, Args().p(o).w(0).w(PANEL_TOP)); // ObjectSetPos
	c.ww(o, obj::CLIP_LEFT, 0);
	c.ww(o, obj::CLIP_RIGHT, 0);
	c.ww(o, obj::WIDTH, 0x27F);
	c.wb(o, obj::HEIGHT, 0x5A);
	c.wb(o, obj::MASKED, 0);
	c.wb(o, obj::FRAME, 1);
	c.wb(o, obj::LAYER, 0xFF);
	c.wd(o, obj::FRAMES, c.rd(o, obj::POS)); // frame 1: the position (drawn as a rectangle)
	c.wd(o, obj::ORIGIN, 0);
	c.ww(o, obj::CHANCE, 0);
	c.wb(o, obj::MODE, 0xFF);
	c.wb(o, obj::DEPTH, 9);
	c.wb(parentVar(c, OPT_LAST_HOTSPOT), 0, (uint8_t)(c.rb(parentVar(c, OPT_LAST_HOTSPOT)) - 1));
	c.cpu.loadSeg(S_ES, o.sel);
}
void DialogOptionsSetup(Ctx &c) { dialogOptionsSetup(c, HW003); }
void DialogOptionsSetup010(Ctx &c) { dialogOptionsSetup(c, HW010); }

// CursorShow after a screen update: it sets AX..DX itself; SI, DI and ES
// reach DrawCursor as the caller leaves them
uint16_t cursorShow(Ctx &c, uint16_t si, uint16_t di, uint16_t es) {
	Regs r = c.entryRegs();
	r.si = si;
	r.di = di;
	r.es = es;
	c.callRegs(5, 0x2D83, true, r); // CursorShow
	return r.es;
}

// procedure DialogOptionHighlight(pos: Longint; lines: Word; from, to: Byte)
//   (19:9520, HW010 19:C1B1 DialogOptionHighlight2, identical)
// Recolours the option at screen offset pos (lines * 18 rows): pixels of
// colour `from` become `to`, in the back buffer and the background, and
// copies the rows to the screen.
// The original's search (repne scasb) would never end on a match in the
// last byte; the panel's text never reaches it.
// Exit: ES from CursorShow.
void DialogOptionHighlight(Ctx &c) {
	uint32_t pos = c.argD(12), win = c.g32(g_winSize32M1) + 1;
	uint16_t lines = c.argW(10);
	uint8_t from = c.argB(8), to = c.argB(6);
	uint16_t off = (uint16_t)(pos % BAND_SIZE), band = (uint16_t)((pos / BAND_SIZE) << 2);
	uint16_t winOff = (uint16_t)(pos % win), bank = (uint16_t)(pos / win);
	c.callFar(5, 0x2DB6);                                             // CursorHide
	c.callFar(5, 0x1A82, Args().w(bank).w(c.g16(g_vesaWriteWin))); // VesaSetBank
	uint16_t n = (uint16_t)(0x2D00 * lines); // 18 rows of 640 per text line
	Ptr back = c.gp(g_backBands + band) + off;
	Ptr bg = P(c.g16(g_bgBands + band + 2), back.off);              // the background at the same offset
	for (uint16_t i = 0; i < n; i++)
		if (c.rb(back, i) == from) {
			c.wb(back, i, to);
			c.wb(bg, i, to);
		}
	Ptr scr = c.gp(g_window) + winOff;
	for (uint16_t i = 0; i < n / 2; i++)
		c.ww(scr, 2 * i, c.rw(back, 2 * i));
	c.cpu.loadSeg(S_ES, cursorShow(c, (uint16_t)(back.off + (n & ~1)), (uint16_t)(scr.off + (n & ~1)), scr.sel));
}

// procedure DialogShadeOptionPanel   (19:9601, HW010 19:C292)
// Darkens the panel's area (PANEL_LEFT..RIGHT x TOP..BOTTOM) through g_remap
// in the background and the back buffer, redraws the participants and the
// NPC over it (not in the dragon cave, and only those shown; HW010: all)
// and the option texts inset, and copies
// 90 rows from y = 0x136 + 10 to the screen.
// Exit: ES from CursorShow.
void dialogShadeOptionPanel(Ctx &c, bool hw003) {
	Ptr loc = c.ss(c.frame(0x20).off);
	uint32_t pos = (uint32_t)PANEL_TOP * SCREEN_W + PANEL_LEFT;
	uint16_t off = (uint16_t)(pos % BAND_SIZE), band = (uint16_t)((pos / BAND_SIZE) << 2);
	uint16_t width = PANEL_RIGHT - PANEL_LEFT;
	uint8_t height = (uint8_t)(PANEL_BOTTOM - PANEL_TOP);
	// the locals as the original leaves them
	c.ww(loc, -0x18, PANEL_LEFT);
	c.ww(loc, -0x1A, PANEL_RIGHT);
	c.ww(loc, -0x1C, PANEL_TOP);
	c.ww(loc, -0x1E, PANEL_BOTTOM);
	c.ww(loc, -6, off);
	c.ww(loc, -0xA, band);
	c.ww(loc, -0x10, width);
	c.wb(loc, -0x11, height);
	c.callFar(5, 0x2DB6); // CursorHide
	c.ww(loc, -0x16, g_remap);
	c.ww(loc, -0x14, c.m.segSel[26]);

	Ptr bg = c.gp(g_bgBands + band) + off;
	Ptr back = P(c.g16(g_backBands + band + 2), bg.off); // at the background's offset
	for (int y = 0; y < height; y++)
		for (int x = 0; x < width; x++) {
			int i = y * SCREEN_W + x;
			uint8_t v = c.g8((uint16_t)(g_remap + c.rb(bg, i)));
			c.wb(back, i, v);
			c.wb(bg, i, v);
		}

	uint32_t screen = (uint32_t)PANEL_TOP * SCREEN_W, win = c.g32(g_winSize32M1) + 1;
	c.wd(loc, -4, screen);
	uint16_t winOff = (uint16_t)(screen % win), bank = (uint16_t)(screen / win);
	c.ww(loc, -0xC, winOff);
	c.ww(loc, -0xE, bank);
	if (!hw003 || c.g8(g_room) != room::R28_DRAGON_CAVE) {
		for (int i = 2; i <= 5; i++) {
			uint8_t n = c.g8((uint16_t)(g_dlgActors + (i - 1) * 0x72 + actor::OBJ));
			uint8_t layer = c.rb(gameObject(c, n), obj::LAYER);
			if (n && (!hw003 || (layer != 0xFF && layer != 1)))
				c.callFar(24, 0x17EA, Args().p(gameObject(c, n))); // DrawObject
		}
		c.wb(loc, -0x1F, 5);
		Ptr npc = gameObject(c, c.g8(g_dialogNpcObj));
		if (!hw003 || c.rb(npc, obj::LAYER) != 0xFF)
			c.callFar(24, 0x17EA, Args().p(npc)); // DrawObject
		// the option texts: the last objects, one per screen line
		uint8_t last = (uint8_t)(c.g8(g_numObjects) - 1), first = (uint8_t)(last + 1);
		for (int k = 0; k < 4; k++)
			first -= c.rb(parentVar(c, OPT_LINES + k));
		c.wb(loc, -0x20, last);
		if (first <= last) {
			for (int k = first; k <= last; k++)
				c.callFar(24, 0x1BB5, Args().p(gameObject(c, k))); // DrawObjectInset
			c.wb(loc, -0x1F, last);
		}
	}
	c.callFar(5, 0x1A82, Args().w(bank).w(c.g16(g_vesaWriteWin))); // VesaSetBank
	c.callFar(9, 0x3F19, Args().p(c.gp(g_backBands + 0xC) + 0x1900).w(c.g16(g_windowSel)).w(winOff).w(0xE100)); // MemMove
	c.cpu.loadSeg(S_ES, cursorShow(c, (uint16_t)c.cpu.r[R_SI], (uint16_t)c.cpu.r[R_DI], bg.sel));
}
void DialogShadeOptionPanel(Ctx &c) { dialogShadeOptionPanel(c, true); }
void DialogShadeOptionPanel010(Ctx &c) { dialogShadeOptionPanel(c, false); }

// ---- speaking a line: the text objects of the say lines are the last
// objects, line i (1..g_sayLines) is object numObjects - (sayLines - i)
Ptr sayLineObj(Ctx &c, int i) { return gameObject(c, c.g8(g_numObjects) - (c.g8(g_sayLines) - i)); }

// Renders the hero's or NPC's lines starting at *line while the next one
// starts with '+' (up to `last`); then *line = 0xFF when the dialogue
// part ends (past `last`, or the next line starts with '~'). Returns the
// text length of every screen line (lens[1..]).
struct SpeakLines {
	const DialogLayout &l;
	Ptr speaker;   // the object the text is placed at
	uint8_t colour;
	uint16_t base; // offset of the record's line 0 from the parent's BP
	int last;      // the record's last line
};
void speakLines(Ctx &c, const SpeakLines &s, Ptr buf, uint16_t *lens) {
	Ptr line = c.argP(6);
	auto src = [&]() { return parentVar(c, (uint16_t)(s.base + c.rb(line) * s.l.lineSize)); };
	int i = 1;
	for (;;) {
		Args parse = Args().p(buf).p(src()).w(c.argW(4)); // DialogParseLine(src) into buf
		c.callNear(19, s.l.fn.parseLine, parse);
		c.callFar(22, 0x52C2, Args().w(i).p(s.speaker).p(buf).w(s.colour)); // RenderTextLine
		c.callNear(19, s.l.fn.parseLine, parse);
		lens[i] = c.rb(buf);
		c.wb(line, 0, (uint8_t)(c.rb(line) + 1));
		if (c.rb(line) > s.last || c.rb(src(), 1) != '+')
			break;
		i++;
	}
}
void endSpeakLines(Ctx &c, const SpeakLines &s) {
	Ptr line = c.argP(6);
	if (c.rb(line) > s.last || c.rb(parentVar(c, (uint16_t)(s.base + c.rb(line) * s.l.lineSize)), 1) == '~')
		c.wb(line, 0, 0xFF);
}

// text cut at the screen edge (RenderTextLine): flush left, or flush right
// by its length
void clipSayLines(Ctx &c, const uint16_t *lens) {
	int n = c.g8(g_sayLines);
	if (c.g8(g_clippedLeft))
		for (int i = 1; i <= n; i++)
			c.ww(sayLineObj(c, i), obj::X, 0);
	if (c.g8(g_clippedRight))
		for (int i = 1; i <= n; i++) {
			Ptr o = sayLineObj(c, i);
			uint16_t w = (uint16_t)(c.rw(o, obj::WIDTH) - (uint16_t)((lens[i] - 1) << 1));
			c.ww(o, obj::X, (uint16_t)(0x27F - w));
		}
}

// the object at (X, Y): POS and frame 1 (the text bitmap's screen position)
// Exit as the original: AX = the position's low word, CX from SYS_LongMul.
uint16_t placeSayLine(Ctx &c, Ptr o) {
	int32_t pos = (int32_t)(int16_t)c.rw(o, obj::Y) * 640 + (int16_t)c.rw(o, obj::X);
	c.wd(o, obj::POS, (uint32_t)pos);
	c.wd(o, obj::FRAMES, (uint32_t)pos);
	return (uint16_t)pos;
}

// procedure DialogSpeakHero(option: Byte; var line: Byte)   (19:864B, HW010
// 19:B2DC)
// The hero says the option's line(s) (lines 1..4), the text above the hero:
// 0xA4 above his feet, 15 pixels per line, lower for the smaller scales.
// Exit: AX = the first line's position (low word), CX = 0x280, ES = DS.
void dialogSpeakHero(Ctx &c, const DialogLayout &l) {
	Ptr buf = c.ss((uint16_t)(c.frame(0x10C).off - 0x10C));
	c.s8(g_sayLines, 1);
	c.s8(g_clippedRight, 0);
	c.s8(g_clippedLeft, 0);
	SpeakLines s{l, c.ds(g_hero), 0x3F, (uint16_t)(c.argB(10) * l.heroSize + l.heroLine0), 4};
	uint16_t lens[6] = {};
	speakLines(c, s, buf, lens);
	c.wb(gameObject(c, c.g8(g_dialogNpcObj)), obj::RUNNING, 1);
	endSpeakLines(c, s);
	clipSayLines(c, lens);
	int n = c.g8(g_sayLines);
	uint16_t ax = (uint16_t)n;
	uint8_t scale = c.g8(g_heroScale);
	uint16_t drop = scale == 3 || scale == 4 ? 0x1E : scale == 5 || scale == 6 ? 0x3C : scale == 7 || scale == 8 ? 0x5A : 0;
	for (int i = n; i >= 1; i--) {
		Ptr o = sayLineObj(c, i);
		c.ww(o, obj::Y, (uint16_t)(c.g16(g_heroY) - 0xA4 - (n - i) * 0xF + drop));
		ax = placeSayLine(c, o);
	}
	c.cpu.set16(R_AX, ax);
	if (n >= 1)
		c.cpu.set16(R_CX, 0x280);
	c.cpu.loadSeg(S_ES, c.m.segSel[26]);
}

void DialogSpeakHero(Ctx &c) { dialogSpeakHero(c, HW003); }
void DialogSpeakHero010(Ctx &c) { dialogSpeakHero(c, HW010); }

// procedure DialogSpeakNpc(node: Byte; var line: Byte)   (19:8BC3, HW010
// 19:B854)
// The NPC says the node's line(s) (lines 1..10). Markers: "=N" first: the
// speaker is participant N + 1 (the previous one stops talking; without it
// participant 2, or the one before); then "#N": its talk animation N
// (DialogNpcSetTalkAnim). The text is 40 pixels above the speaker (in the
// dragon flight 15 below), 15 pixels per line. Lines 1..npcLines.
// Exit: AX = the last line's position (low word), CX = 0x280, ES = DS.
void dialogSpeakNpc(Ctx &c, const DialogLayout &l) {
	uint16_t bp = c.frame(0x11A).off;
	Ptr buf = c.ss(bp - 0x11A), code = c.ss(bp - 4);
	c.s8(g_sayLines, 1);
	uint16_t base = (uint16_t)(c.argB(10) * l.npcSize + l.npcLine0);
	Ptr spk = parentVar(c, l.speaker), anim = parentVar(c, l.anim);
	auto lineStr = [&]() { return parentVar(c, (uint16_t)(base + c.rb(c.argP(6)) * l.lineSize)); };
	auto actorObj = [&]() { return gameObject(c, c.g8((uint16_t)(g_dlgActors + (c.rb(spk) - 1) * 0x72 + actor::OBJ))); };
	auto digit = [&](uint16_t at) { // Val(Copy(line, at, 1))
		sysCopy(c, buf, lineStr(), at, 1);
		return (uint8_t)c.callFar(25, 0x1BB7, Args().p(buf).p(code)); // SYS_Val
	};
	bool newSpeaker = c.rb(lineStr(), 1) == '=';
	if (newSpeaker) {
		if (c.rb(spk)) {
			Ptr o = actorObj();
			c.wb(o, obj::RUNNING, 0);
			c.wb(o, obj::FRAME, 1);
			c.wb(o, obj::CHANGED, 1);
		}
		c.wb(spk, 0, (uint8_t)(digit(2) + 1));
	} else if (!c.rb(spk)) {
		c.wb(spk, 0, 2);
	}
	c.wb(anim, 0, 0);
	if (c.rb(lineStr(), newSpeaker ? 3 : 1) == '#')
		c.wb(anim, 0, digit(newSpeaker ? 5 : 3));
	if (c.rb(anim))
		c.callNear(19, l.fn.npcSetTalkAnim, Args().w(c.rb(anim)).w(c.rb(spk)).w(c.argW(4))); // DialogNpcSetTalkAnim
	c.s8(g_clippedRight, 0);
	c.s8(g_clippedLeft, 0);

	Ptr a = c.ds((uint16_t)(g_dlgActors + (c.rb(spk) - 1) * 0x72));
	SpeakLines s{l, actorObj(), c.rb(a, actor::COLOUR), base, l.npcLines};
	uint16_t lens[12] = {};
	speakLines(c, s, buf, lens);
	c.wb(actorObj(), obj::RUNNING, 1);
	endSpeakLines(c, s);
	clipSayLines(c, lens);
	int n = c.g8(g_sayLines);
	uint16_t ax = (uint16_t)n;
	for (int i = 1; i <= n; i++) {
		Ptr o = sayLineObj(c, i);
		uint16_t y;
		if (i != 1)
			y = (uint16_t)(c.rw(sayLineObj(c, 1), obj::Y) + (i - 1) * 0xF);
		else {
			uint16_t sy = c.rw(actorObj(), obj::Y);
			y = c.g8(g_room) != room::R09_DRAGON_FLIGHT ? (uint16_t)(sy - 0x28 - (n - 1) * 0xF) : (uint16_t)(sy + 0xF);
			if ((int16_t)y < 0)
				y = 0;
		}
		c.ww(o, obj::Y, y);
		ax = placeSayLine(c, o);
	}
	c.cpu.set16(R_AX, ax);
	if (n >= 1)
		c.cpu.set16(R_CX, 0x280);
	c.cpu.loadSeg(S_ES, c.m.segSel[26]);
}
void DialogSpeakNpc(Ctx &c) { dialogSpeakNpc(c, HW003); }
void DialogSpeakNpc010(Ctx &c) { dialogSpeakNpc(c, HW010); }

// procedure DialogNpcSetTalkAnim(actor, anim: Byte)   (19:8995, HW010
// 19:B626, identical)
// Gives the participant's object the animation `anim` (actor slot anim + 3)
// in place of its sprites: up to three sprite banks (the 2nd and 3rd only
// if the talk slot has them), animation mode 8 over all frames, the
// running state kept, at the slot's position (0, 0: where it was).
// Exit: AX from ObjectSetPos (the participant if it has no object).
void DialogNpcSetTalkAnim(Ctx &c) {
	Ptr a = c.ds((uint16_t)(g_dlgActors + (c.argB(6) - 1) * 0x72));
	Ptr slot = a + (uint16_t)(actor::ANIMS + (c.argB(8) + 3) * actor::ANIM_SIZE);
	uint16_t hi = (uint16_t)(c.argB(8) << 4) & 0xFF00; // AH of the frame argument
	uint16_t ax = c.argB(6);
	if (c.rb(a, actor::OBJ)) {
		auto o = [&]() { return gameObject(c, c.rb(a, actor::OBJ)); };
		c.callFar(25, 0x0C88, Args().p(o()).p(c.ds(g_tempObj)).w(obj::SIZE)); // SYS_Move
		c.callFar(24, 0x3D65, Args().p(o()).w(c.rb(o(), obj::NUM_FRAMES)));  // SpriteSetFree
		c.callFar(24, 0x401D, Args().p(o()).d(c.rd(slot)).w(0));             // SpriteSetLoad
		c.s8(g_dialogNpcFrames, c.rb(o(), obj::NUM_FRAMES));
		for (int k = 1; k <= 2; k++) // more banks if the talk slot (1) has them
			if (c.rd(a, actor::ANIMS + actor::ANIM_SIZE + 4 * k)) {
				c.callFar(24, 0x401D, Args().p(o()).d(c.rd(slot, 4 * k)).w(hi | c.g8(g_dialogNpcFrames))); // SpriteSetLoad
				c.s8(g_dialogNpcFrames, (uint8_t)(c.g8(g_dialogNpcFrames) + c.rb(o(), obj::NUM_FRAMES)));
			}
		c.wb(o(), obj::NUM_FRAMES, c.g8(g_dialogNpcFrames));
		c.wb(o(), obj::FRAME, 1);
		c.callFar(24, 0x4D6B, Args().p(o()).w(c.g8(g_dialogNpcFrames)).w(2)); // ObjectSetAnimMode8
		c.wb(o(), obj::RUNNING, c.g8(g_tempObj + obj::RUNNING));
		uint16_t x = c.rw(slot, 12), y = c.rw(slot, 14);
		if (!x && !y) {
			x = c.g16(g_tempObj + obj::X);
			y = c.g16(g_tempObj + obj::Y);
		}
		ax = (uint16_t)c.callFar(24, 0x3DAB, Args().p(o()).w(x).w(y)); // ObjectSetPos
	}
	c.cpu.set16(R_AX, ax);
}

// procedure DialogLoadTalkSprites   (19:9C38, HW010 19:C87D)
// Before a dialogue: a new object for the dialogue's talk animation (by
// g_dialogMode: at a fixed place, or the hero's talk sprites for his scale
// at his position; the hero hidden, except in mode 0x13), and every other
// participant (2..5) gets its talk sprites (actor slot 1), its object saved
// in object slot 15 + participant first.
// Exit: AX from the last ObjectSetPos (5 if participant 5 has no object),
// ES = DS.
struct TalkSprites {
	uint8_t mode;
	uint8_t scale;     // hero talk sprites: the scale pair (1: 1/2, 3: 3/4, ...); 0: fixed place
	uint32_t sprites;
	uint8_t frames;
	uint16_t x = 0, y = 0; // the fixed place
	uint8_t copies = 3;    // 1: HW003's engine only, 2: HW010's only
};
// clang-format off
const TalkSprites kTalkSprites[] = {
	{0x14, 0, resource(1, 1965981), 1, 0x1ED, 0x9E},
	{0x06, 0, resource(1, 221232), 4, 0x83, 0xAB},
	{0x13, 0, resource(1, 2271659), 1, 0x111, 0x152},
	{0x0A, 0, resource(1, 949954), 3, 0xA6, 0xA2},
	{0x0C, 0, resource(1, 428952), 5, 0x12F, 0x32},
	{0x12, 0, resource(1, 3377587), 4, 0xE9, 0x85, 1},
	{0x12, 0, resource(1, 3377587), 2, 0xE9, 0x85, 2},
	{0x01, 1, resource(1, 1744648), 4}, {0x01, 3, resource(1, 1726478), 4},
	{0x02, 1, resource(1, 2281125), 4}, {0x02, 3, resource(1, 1735563), 4, 0, 0, 1},
	{0x02, 7, resource(1, 2117302), 2}, {0x02, 5, resource(1, 2295589), 4},
	{0x07, 1, resource(2, 407475), 1}, {0x07, 3, resource(7, 257040), 1}, {0x07, 7, resource(7, 614872), 1},
	{0x0B, 1, resource(2, 548852), 1}, {0x0B, 3, resource(7, 345781), 1},
	{0x0B, 5, resource(7, 543487), 1}, {0x0B, 7, resource(1, 2118601), 1},
	{0x03, 1, resource(2, 482787), 1}, {0x03, 3, resource(7, 304169), 1},
	{0x11, 1, resource(1, 1368694), 3}, {0x11, 3, resource(1, 1382495), 3},
	{0x10, 1, resource(1, 1354893), 3},
};
// clang-format on
constexpr uint32_t HERO_TALK_ORIGIN = 0x1451F;

void dialogLoadTalkSprites(Ctx &c, int copy) {
	uint8_t mode = c.g8(g_dialogMode);
	c.s8(g_hero + obj::LAYER, mode == 0x13 ? 3 : 0xFF);
	c.s8(g_numObjects, (uint8_t)(c.g8(g_numObjects) + 1));
	c.s8(g_textFirstObj, (uint8_t)(c.g8(g_textFirstObj) + 1));
	c.s8(g_dialogNpcObj, c.g8(g_numObjects));
	c.s8(g_dialogNpcFrames, 0);
	Ptr npc = gameObject(c, c.g8(g_dialogNpcObj));
	uint8_t pair = (uint8_t)((c.g8(g_heroScale) - 1) | 1); // 1, 2 -> 1; 3, 4 -> 3; ...
	for (const TalkSprites &t : kTalkSprites) {
		if (!(t.copies & copy) || t.mode != mode || (t.scale && (c.g8(g_heroScale) < 1 || t.scale != pair)))
			continue;
		spriteSetLoad(c, npc, t.sprites, 0);
		if (t.scale)
			objectInit(c, npc, {c.g16(g_heroX), c.g16(g_heroY)}, HERO_TALK_ORIGIN, 1, c.g8(g_heroDepth), 4, 1, 0);
		else
			objectInit(c, npc, {t.x, t.y}, 0, 1, 9, 4, 1, 1);
		c.s8(g_dialogNpcFrames, t.frames);
		break;
	}
	if (c.g8(g_dialogNpcFrames)) {
		c.callFar(24, 0x4D6B, Args().p(npc).w(c.g8(g_dialogNpcFrames)).w(2)); // ObjectSetAnimMode8
		c.wb(npc, obj::RUNNING, 0);
		c.wb(npc, obj::LAYER, 3);
	}

	uint16_t ax = 0;
	for (int i = 2; i <= 5; i++) {
		Ptr a = c.ds((uint16_t)(g_dlgActors + (i - 1) * 0x72));
		ax = (uint16_t)i;
		if (!c.rb(a, actor::OBJ))
			continue;
		auto o = [&]() { return gameObject(c, c.rb(a, actor::OBJ)); };
		Ptr talk = a + actor::ANIMS + actor::ANIM_SIZE; // slot 1: sprites, res2, res3
		c.callFar(25, 0x0C88, Args().p(o()).p(c.ds(g_tempObj)).w(obj::SIZE));         // SYS_Move
		c.callFar(25, 0x0C88, Args().p(o()).p(gameObject(c, 15 + i)).w(obj::SIZE));   // SYS_Move
		c.callFar(24, 0x3D65, Args().p(o()).w(c.rb(o(), obj::NUM_FRAMES)));           // SpriteSetFree
		c.callFar(24, 0x401D, Args().p(o()).d(c.rd(talk)).w(0));                     // SpriteSetLoad
		c.s8(g_dialogNpcFrames, c.rb(o(), obj::NUM_FRAMES));
		for (int k = 1; k <= 2; k++)
			if (c.rd(talk, 4 * k)) {
				c.callFar(24, 0x401D, Args().p(o()).d(c.rd(talk, 4 * k)).w(c.g8(g_dialogNpcFrames))); // SpriteSetLoad
				c.s8(g_dialogNpcFrames, (uint8_t)(c.g8(g_dialogNpcFrames) + c.rb(o(), obj::NUM_FRAMES)));
			}
		c.wb(o(), obj::NUM_FRAMES, c.g8(g_dialogNpcFrames));
		c.wb(o(), obj::FRAME, 1);
		c.callFar(24, 0x4D6B, Args().p(o()).w(c.g8(g_dialogNpcFrames)).w(2)); // ObjectSetAnimMode8
		c.wb(o(), obj::RUNNING, 0);
		ax = (uint16_t)c.callFar(24, 0x3DAB, Args().p(o()).w(c.g16(g_tempObj + obj::X)).w(c.g16(g_tempObj + obj::Y))); // ObjectSetPos
	}
	if (c.g8(g_dialogId) == dlg::DOLMONAR_LECTURE_QUESTIONS)
		c.s8(g_objects + 9 * obj::SIZE + obj::LAYER, 0xFF);
	c.cpu.set16(R_AX, ax);
	c.cpu.loadSeg(S_ES, c.m.segSel[26]);
}
void DialogLoadTalkSprites(Ctx &c) { dialogLoadTalkSprites(c, 1); }
void DialogLoadTalkSprites010(Ctx &c) { dialogLoadTalkSprites(c, 2); }

// function DialogChooseOption(opt1, opt2, opt3, opt4: Byte): Byte   (19:9857,
// HW010 19:C49C)
// The hero's choice: shows the options in the panel (the text drawn into
// the background, band 3 of the background and the mask saved meanwhile),
// highlights the one under the pointer (colour 0x3F -> 0x10) and waits for
// a left click on one. Returns its option id.
void dialogChooseOption(Ctx &c, const DialogLayout &l) {
	Ptr loc = c.ss(c.frame(0x1E).off); // the nested procedures' variables
	uint32_t mask = c.callFar(9, 0x3E99, Args().w(c.g8(g_allocFlag)).w(0).w(BAND_SIZE)); // MemAlloc
	uint32_t bg = c.callFar(9, 0x3E99, Args().w(c.g8(g_allocFlag)).w(0).w(BAND_SIZE));   // MemAlloc
	auto memMove = [&](uint32_t src, uint32_t dst) {
		c.callFar(9, 0x3F19, Args().d(src).d(dst).w(BAND_SIZE)); // MemMove
	};
	memMove(c.g32(g_maskBands + 0xC), mask); // band 3: y 300..399
	memMove(c.g32(g_bgBands + 0xC), bg);
	Args self = Args().w(loc.off);
	c.callNear(19, l.fn.optionsSetup, self); // DialogOptionsSetup
	c.wb(parentVar(c, l.event), 0, 0);
	c.s8(g_remapOn, 1);
	c.callNear(19, l.fn.shadeOptionPanel, self); // DialogShadeOptionPanel

	auto first = [&]() { return c.rb(loc, OPT_FIRST_HOTSPOT); };
	auto last = [&]() { return c.rb(loc, OPT_LAST_HOTSPOT); };
	auto optLines = [&](uint8_t h) { return c.rb(loc, OPT_LINES + (h - first())); };
	auto highlight = [&](uint8_t h, uint8_t from, uint8_t to) { // the option of hotspot h
		uint32_t pos = (uint32_t)c.g16((uint16_t)(g_hotspotGeom + h * 0xF + 4)) * SCREEN_W; // its top
		c.callNear(19, l.fn.optionHighlight, Args().d(pos).w(optLines(h)).w(from).w(to).w(loc.off)); // DialogOptionHighlight
	};
	auto isOption = [&](uint8_t h) { return h >= first() && h <= last(); };
	uint8_t prev = 0, cur = first();
	bool textDrawn = false, chosen = false;
	while (!chosen) {
		c.callFar(22, 0x33DA); // AnimateObjects
		c.callFar(24, 0x384E); // RenderFrame
		if (!textDrawn) { // the option texts (the last objects) into the background
			textDrawn = true;
			uint8_t lastObj = (uint8_t)(c.g8(g_numObjects) - 1), firstObj = (uint8_t)(lastObj + 1);
			for (int k = 0; k < 4; k++)
				firstObj -= c.rb(loc, OPT_LINES + k);
			if (firstObj <= lastObj)
				for (int k = firstObj; k <= lastObj; k++) {
					c.s8((uint16_t)(g_objects + k * obj::SIZE + obj::LAYER), 0xFF);
					c.callFar(24, 0x21B1, Args().p(gameObject(c, k))); // ClearMaskUnderObject
					c.callFar(24, 0x22BB, Args().p(gameObject(c, k))); // DrawObjectToBackgroundRaw
				}
		}
		cur = (uint8_t)c.callFar(22, 0x0423, Args().w(last())); // HotspotAtCursor
		if (cur && cur >= first() && cur != prev) {
			if (isOption(prev))
				highlight(prev, 0x10, 0x3F);
			highlight(cur, 0x3F, 0x10);
			prev = cur;
		}
		if (prev != cur && cur < first()) { // the pointer left the options
			if (isOption(prev))
				highlight(prev, 0x10, 0x3F);
			prev = cur;
		}
		c.s16(g_frameCounter, c.g16(g_frameCounter) + 1);
		c.callFar(22, 0x339D); // EndFrame
		c.s8(g_frameDone, 1);
		while (!c.g8(g_frameFlag))
			c.poll();
		c.s8(g_frameDone, 0);
		c.s8(g_frameFlag, 0);
		uint8_t k = (uint8_t)(cur - first() + 1);
		if (cur && first() <= cur && c.g8(g_mouseButton) == 1 && k >= 1 && k <= 4)
			chosen = true;
	}

	c.s8(g_remapOn, 0);
	memMove(mask, c.g32(g_maskBands + 0xC));
	memMove(bg, c.g32(g_bgBands + 0xC));
	c.callFar(9, 0x3EF6, Args().d(mask)); // MemFree
	c.callFar(9, 0x3EF6, Args().d(bg));   // MemFree
	Ptr panel = gameObject(c, c.g8(g_numObjects));
	c.wb(panel, obj::LAYER, 1);
	c.wb(panel, obj::CHANGED, 1);
	c.callFar(24, 0x384E); // RenderFrame
	c.s8(g_numObjects, (uint8_t)(c.g8(g_numObjects) - 1));
	for (int i = c.g8(g_sayLines); i >= 1; i--) { // the text lines' bitmaps (frame 1)
		Ptr o = gameObject(c, c.g8((uint16_t)(g_textSlots + i * 3 + 2)));
		c.callFar(9, 0x3EF6, Args().d(c.rd(o, obj::FRAMES + 4))); // MemFree
	}
	c.s8(g_numObjects, (uint8_t)(c.g8(g_numObjects) - c.g8(g_sayLines)));
	c.s8(g_sayTextShown, 0);
	c.s8(g_sayActive, 0);
	c.s8(g_lastSay, 0);
	uint8_t opt = c.argB(OPT_ARGS - 2 * (cur - first())); // option k: [bp + 0xC - 2(k-1)]
	c.cpu.set16(R_AX, opt);
	c.retB(opt);
}
void DialogChooseOption(Ctx &c) { dialogChooseOption(c, HW003); }
void DialogChooseOption010(Ctx &c) { dialogChooseOption(c, HW010); }

// procedure DialogRun   (19:ABBA, HW010 19:D62A DialogRun010)
// Runs the dialogue StartDialog set up: the participants' talk sprites, the
// record from HW.003, then frame by frame the hero's and the NPC's lines
// (the hero's choice when the option has more than one line and does not
// start with '&'), the "#NN" events (DialogEvents1/2/3 by dialogue id),
// until the last text is gone and the dialogue ended. Afterwards the
// participants are restored.
// Its frame holds the records and the state the nested procedures reach
// through BP (DialogLayout). HW010's copy sets g_dialogRunning meanwhile.
// Exit: AX, CX from DialogRestoreActors.
void dialogRun(Ctx &c, const DialogLayout &l) {
	uint16_t bp = c.frame(l.frameSize).off;
	bool hw010 = &l == &HW010;
	if (hw010)
		c.s8(g_dialogRunning, 1);
	auto var = [&](uint16_t off) { return c.ss((uint16_t)(bp + off)); };
	Ptr line = var(l.line), speaker = var(l.speaker), event = var(l.event);
	Ptr choice = var(l.choice);
	auto speakerObj = [&]() { return gameObject(c, c.g8((uint16_t)(g_dlgActors + (c.rb(speaker) - 1) * 0x72 + actor::OBJ))); };
	Args self = Args().w(bp);

	if (c.g8(g_barOpen))
		c.callFar(22, 0x2CA6); // HideHotspotName
	if (c.g8(g_sayTextShown))
		c.callFar(24, 0x5351); // RemoveSayText
	c.callFar(22, 0x3068);     // ClearStatusLine
	if (c.g8(g_hotspotNameShown)) {
		c.s8(g_hotspotNameShown, 0);
		c.s8(g_freePending, 1);
		c.s8(g_labelObj + obj::LAYER, 1);
		c.s8(g_labelObj + obj::CHANGED, 1);
	}
	c.callFar(22, 0x9926, Args().w(c.g8(g_dlgActors + 0x72 + actor::OBJ))); // RunFrame(participant 2's object)
	c.callNear(19, l.fn.loadTalkSprites, self);                                        // DialogLoadTalkSprites
	c.callNear(19, l.fn.loadHw, Args().w(c.g8(g_dialogRecord)).w(bp));          // DialogLoadHw003
	bool npcFirst = c.g8(g_dlgNpcNode) != 0;
	c.s8(g_dialogHeroTurn, !npcFirst);
	c.wb(line, 0, 1);
	c.s16(g_sayTime, 0);
	if (npcFirst)
		c.wb(speaker, 0, 0);

	for (;;) {
		c.wb(event, 0, 0);
		if (!c.g8(g_sayTextShown)) {
			if (c.g8(g_dialogHeroTurn)) {
				if (c.rb(speaker)) { // the NPC stops talking
					Ptr o = speakerObj();
					c.wb(o, obj::RUNNING, 0);
					c.wb(o, obj::FRAME, 1);
					c.wb(o, obj::CHANGED, 1);
				}
				uint8_t opt1 = c.g8(g_dlgOption1);
				Ptr first = var((uint16_t)(opt1 * l.heroSize + c.rb(line) * l.lineSize + l.heroLine0));
				c.callNear(19, l.fn.lineSkipsChoice, Args().p(first).w(bp)); // DialogLineSkipsChoice
				if (!(c.cpu.r[R_AX] & 0xFF)) {
					c.callNear(19, l.fn.chooseOption, Args().w(opt1).w(c.g8(g_dlgOption2)).w(c.g8(g_dlgOption3)).w(c.g8(g_dlgOption4)).w(bp)); // DialogChooseOption
					c.wb(choice, 0, (uint8_t)c.cpu.r[R_AX]);
					c.callNear(19, l.fn.speakHero, Args().w(c.rb(choice)).p(line).w(bp)); // DialogSpeakHero
					c.callNear(19, l.fn.afterHeroLine, Args().w(c.rb(choice)).w(bp));         // DialogAfterHeroLine
				} else {
					c.callNear(19, l.fn.speakHero, Args().w(opt1).p(line).w(bp)); // DialogSpeakHero
					if (c.rb(line) == 0xFF)
						c.callNear(19, l.fn.afterHeroLine, Args().w(c.g8(g_dlgOption1)).w(bp)); // DialogAfterHeroLine
				}
			} else {
				Ptr npc = gameObject(c, c.g8(g_dialogNpcObj));
				c.wb(npc, obj::RUNNING, 0);
				c.wb(npc, obj::FRAME, 1);
				c.wb(npc, obj::CHANGED, 1);
				c.callNear(19, l.fn.speakNpc, Args().w(c.g8(g_dlgNpcNode)).p(line).w(bp)); // DialogSpeakNpc
				if (c.rb(line) == 0xFF)
					c.callNear(19, l.fn.afterNpcLine, Args().w(c.g8(g_dlgNpcNode)).w(bp)); // DialogAfterNpcLine
			}
		}
		if (uint8_t ev = c.rb(event)) {
			uint8_t id = c.g8(g_dialogId);
			uint16_t events = id < 0x15 ? 0x2589 : id >= 0x28 ? 0x04B5 : 0x3A52; // DialogEvents2, 1, 3
			c.callNear(19, events, Args().w(id).w(ev));
			c.wb(event, 0, 0);
		}
		c.callFar(22, 0x33DA); // AnimateObjects
		c.callFar(24, 0x384E); // RenderFrame
		c.s16(g_frameCounter, c.g16(g_frameCounter) + 1);
		c.callFar(22, 0x339D); // EndFrame
		if (!c.g8(g_leaveRoom) && c.g8(g_sequenceActive) && !c.g8(g_sayTextShown)) {
			if (c.g8(g_dialogHeroTurn)) {
				Ptr o = speakerObj();
				c.wb(o, obj::RUNNING, 0);
				c.wb(o, obj::CHANGED, 0);
			}
			Regs r = c.entryRegs();
			r.ax = (uint16_t)c.cpu.r[R_AX];
			r.bx = (uint16_t)c.cpu.r[R_BX];
			r.cx = (uint16_t)c.cpu.r[R_CX];
			r.dx = (uint16_t)c.cpu.r[R_DX];
			r.si = (uint16_t)c.cpu.r[R_SI];
			r.di = (uint16_t)c.cpu.r[R_DI];
			c.callRegs(22, 0x8174, true, r); // RunSequence
		}
		if (c.g8(g_musicType) == 4 && c.g16(g_frameCounter) % 15 == 0)
			c.callFar(23, 0x2E7F); // CdMusicRestartIfDone
		c.s8(g_frameDone, 1);
		while (!c.g8(g_frameFlag))
			c.poll();
		c.s8(g_frameDone, 0);
		c.s8(g_frameFlag, 0);
		if (!c.g8(g_sayTextShown) && !c.g8(g_dialogActive))
			break;
	}
	uint8_t mode = c.g8(g_dialogMode);
	if (mode == 0xA || mode == 0xC) { // the NPC's last frame
		Ptr npc = gameObject(c, c.g8(g_dialogNpcObj));
		c.wb(npc, obj::FRAME, mode == 0xA ? 4 : 6);
		c.wb(npc, obj::CHANGED, 1);
		c.callFar(24, 0x384E); // RenderFrame
	}
	c.callNear(19, l.fn.restoreActors, self); // DialogRestoreActors
	if (hw010)
		c.s8(g_dialogRunning, 0);
}
void DialogRun(Ctx &c) { dialogRun(c, HW003); }
void DialogRun010(Ctx &c) { dialogRun(c, HW010); }

// ------------------------------------------------------------------ items

// SetItemCursor(item; show)   (22:3BFC): an item as the mouse cursor (0:
// the normal cursor)
void setItemCursor(Ctx &c, uint8_t item) { c.callFar(22, 0x3BFC, Args().w(item).w(1)); }

// the cursor while the NPC asks for an item
constexpr uint8_t ASK_CURSOR = 0x44;

// the end of a frame of the item loops: objects animated and drawn, then
// the next frame awaited
void itemLoopFrame(Ctx &c) {
	c.callFar(22, 0x33DA); // AnimateObjects
	c.callFar(24, 0x384E); // RenderFrame
	c.s16(g_frameCounter, (uint16_t)(c.g16(g_frameCounter) + 1));
	c.callFar(22, 0x339D); // EndFrame
	frameWait(c);
}

// the NPC stands still (frame 1) while nobody speaks
void npcStill(Ctx &c, uint8_t npc) {
	if (c.g8(g_sayTextShown))
		return;
	Ptr o = gameObject(c, npc);
	c.wb(o, obj::RUNNING, 0);
	c.wb(o, obj::FRAME, 1);
	c.wb(o, obj::CHANGED, 1);
}

// function DialogAskForItem(hotspot: Byte): Byte   (19:741C)
// The NPC wants an item: the player picks one from the inventory bar
// (DialogInventoryBarInput, which puts it in g_dlgChosenItem and as the
// cursor) and clicks it on the hotspot (the NPC). Returns the item.
void DialogAskForItem(Ctx &c) {
	uint8_t hotspot = c.argB(6);
	c.s8(g_dlgChosenItem, 0);
	setItemCursor(c, ASK_CURSOR);
	bool given = false;
	while (!given) {
		c.s8(g_dlgHotspot, (uint8_t)c.callFar(22, 0x0423, Args().w(c.g8(g_numHotspots) + 0x11))); // HotspotAtCursor
		c.callFar(22, 0x932A, Args().p(c.ds(g_dlgHotspot))); // UpdateStatusLine
		c.callFar(19, 0x0002, Args().w(1)); // DialogInventoryBarInput (choosing)
		npcStill(c, c.g8(g_dialogNpcObj));
		if (c.g8(g_mouseButton) == 1 && c.g8(g_dlgHotspot) == hotspot && c.g8(g_dlgChosenItem))
			given = true;
		itemLoopFrame(c);
	}
	if (c.g8(g_hotspotNameShown)) {
		c.s8(g_hotspotNameShown, 0);
		c.s8(g_freePending, 1);
		c.s8(g_labelObj + obj::LAYER, 1);
		c.s8(g_labelObj + obj::CHANGED, 1);
	}
	uint8_t item = c.g8(g_dlgChosenItem);
	setItemCursor(c, 0);
	c.retB(item);
}

// procedure DialogInventoryBarInput(choose: Boolean)   (19:0002)
// The inventory bar during a dialog (the room's HandleInput without the
// menu, the map and the verb menus), for g_dlgHotspot under the pointer:
// opens when the pointer reaches the top strip (not under a speech text
// up there), scrolls with the arrows. With choose, a click on a slot takes
// its item as the cursor and g_dlgChosenItem; the purse gives money (MONEY)
// if there are Folint.
void DialogInventoryBarInput(Ctx &c) {
	bool choose = c.argB(6) != 0;
	auto setCursorShape = [&](uint16_t cursor) { c.callFar(22, 0x39BD, Args().w(cursor).w(0)); };
	auto textY = [&]() { return (int16_t)c.rw(gameObject(c, c.g8(g_textFirstObj)), obj::Y); };

	if (!c.g8(g_barOpen) && c.g8(g_dlgHotspot) == inv::HOTSPOT_BAR) {
		if (c.g8(g_sayTextShown) && textY() < 0x32)
			return;
		inventoryBarOpen(c, c.g8(g_numObjects));
	}
	if (!c.g8(g_barOpen))
		return;

	if (c.g8(g_dlgHotspot) > inv::HOTSPOT_RIGHT) { // left the bar
		if (!c.g8(g_sayActive) || textY() > 0x32)
			c.callFar(22, 0x2CA6); // HideHotspotName
	}
	uint8_t h = c.g8(g_dlgHotspot);
	if (choose && h >= inv::HOTSPOT_SLOT1 && h < inv::HOTSPOT_SLOT1 + inv::VISIBLE && c.g8(g_mouseButton) == 1) {
		uint8_t it = slotItem(c, h - 1);
		if (it == item::PURSE && c.g8(g_flags + flag::MONEY_FOLINT)) {
			setItemCursor(c, item::MONEY);
			c.s8(g_dlgChosenItem, item::MONEY);
		} else if (it != item::NONE) {
			setItemCursor(c, it);
			c.s8(g_dlgChosenItem, it);
		}
	}
	h = c.g8(g_dlgHotspot);
	if (h == 0) {
		setCursorShape(c.g8(g_defaultCursor));
		if (!c.g8(g_sayActive) || textY() > 0x32)
			c.callFar(22, 0x2CA6); // HideHotspotName
	} else if (h == inv::HOTSPOT_LEFT || h == inv::HOTSPOT_RIGHT) {
		inventoryBarScroll(c, h);
	} else {
		setCursorShape(c.g8(g_defaultCursor));
	}
	inventoryBarReleaseArrows(c);
}

// procedure DialogReceiveItem(item, npc: Byte; x, y; depth; sprites:
// resource; hotspot: Byte)   (19:7503)
// The NPC hands the player an item: it is the cursor until clicked on an
// inventory slot (hotspots 2..0xD), then added (money only counted by its
// flag; the cream pie comes as two) and the bar closed. With sprites, the
// NPC's object first loses the item: its picture without it (frame 1 of
// sprites at x, y) is drawn into the background, and the hotspot `hotspot`
// (if any) is cleared. The NPC (an object, 0: none) stands still meanwhile.
void DialogReceiveItem(Ctx &c) {
	uint8_t item = c.argB(20), npc = c.argB(18);
	uint16_t x = c.argW(16), y = c.argW(14);
	uint8_t depth = c.argB(12);
	uint32_t sprites = c.argD(8);
	uint8_t hotspot = c.argB(6);

	setItemCursor(c, item);
	if (sprites) {
		// a temporary object after the room's
		c.s8(g_numObjects, (uint8_t)(c.g8(g_numObjects) + 1));
		Ptr o = gameObject(c, c.g8(g_numObjects));
		spriteSetLoad(c, o, sprites, 0);
		objectInit(c, o, {x, y}, 0, 1, depth, 1, 0, 0);
		c.ww(o, 6, c.rw(o, 4));
		c.callFar(24, 0x1A46, Args().p(o)); // DrawObjectToBackground
		c.wb(o, obj::CHANGED, 1);
		c.callFar(24, 0x384E); // RenderFrame
		c.callFar(24, 0x3D65, Args().p(o).w(1)); // SpriteSetFree
		c.s8(g_numObjects, (uint8_t)(c.g8(g_numObjects) - 1));
		if (hotspot)
			defineHotspot(c, {}, P(c.m.segSel[19], 0x7502) /* "" */, hotspot, 1, {0, 0, 0, 0}, 0, {0, 0}, 0);
	}
	bool holding = true;
	for (;;) {
		c.s8(g_dlgHotspot, (uint8_t)c.callFar(22, 0x0423, Args().w(0x11))); // HotspotAtCursor
		c.callFar(19, 0x0002, Args().w(0)); // DialogInventoryBarInput
		if (npc)
			npcStill(c, npc);
		uint8_t h = c.g8(g_dlgHotspot);
		if (c.g8(g_mouseButton) == 1 && h >= 2 && h <= 0xD && holding) {
			if (item != item::MONEY)
				c.callFar(22, 0x081C, Args().w(item)); // InventoryAdd
			if (item == item::CREAM_PIE)
				c.callFar(22, 0x081C, Args().w(item::CREAM_PIE_2)); // InventoryAdd
			c.callFar(22, 0x0508); // HotspotsEnable
			if (c.g8(g_barOpen))
				c.callFar(22, 0x2E07, Args().w(1)); // InventoryDraw
			setItemCursor(c, 0);
			holding = false;
		}
		itemLoopFrame(c);
		if (!holding && !c.g8(g_barOpen))
			break;
	}
}

Register reg({
	{"DialogInventoryBarInput", 19, 0x0002, 2, FAR, DialogInventoryBarInput},
	{"DialogAskForItem", 19, 0x741C, 2, FAR | RET_AL, DialogAskForItem},
	{"DialogReceiveItem", 19, 0x7503, 16, FAR, DialogReceiveItem},
	{"DialogActorSetup", 19, 0x5D0C, 6, FAR, DialogActorSetup},
	{"StartDialog", 19, 0x76DF, 14, FAR, StartDialog},
	{"DialogChooseOption", 19, 0x9857, 10, NEAR | RET_AL, DialogChooseOption},
	{"DialogChooseOption010", 19, 0xC49C, 10, NEAR | RET_AL, DialogChooseOption010},
	{"DialogAfterHeroLine010", 19, 0xB20A, 4, NEAR, DialogAfterHeroLine010},
	{"DialogAfterNpcLine010", 19, 0xB25E, 4, NEAR, DialogAfterNpcLine010},
	{"DialogLineSkipsChoice010", 19, 0xB093, 6, NEAR | RET_AL, DialogLineSkipsChoice},
	{"DialogLoadHw010", 19, 0xAEA2, 4, NEAR, DialogLoadHw010},
	{"DialogStripMarkers", 19, 0xB0CF, 6, NEAR, DialogStripMarkers},
	{"DialogOptionsSetup010", 19, 0xC002, 2, NEAR, DialogOptionsSetup010},
	{"DialogOptionHighlight2", 19, 0xC1B1, 12, NEAR, DialogOptionHighlight},
	{"DialogSpeakHero010", 19, 0xB2DC, 8, NEAR, DialogSpeakHero010},
	{"DialogSpeakNpc010", 19, 0xB854, 8, NEAR, DialogSpeakNpc010},
	{"DialogLoadTalkSprites010", 19, 0xC87D, 2, NEAR, DialogLoadTalkSprites010},
	{"DialogRestoreActors010", 19, 0xD2D3, 2, NEAR, DialogRestoreActors010},
	{"DialogShadeOptionPanel010", 19, 0xC292, 2, NEAR, DialogShadeOptionPanel010},
	{"DialogRun", 19, 0xABBA, 0, FAR, DialogRun},
	{"DialogRun010", 19, 0xD62A, 0, FAR, DialogRun010},
	{"DialogNpcSetTalkAnim", 19, 0x8995, 6, NEAR, DialogNpcSetTalkAnim},
	{"DialogNpcSetTalkAnim010", 19, 0xB626, 6, NEAR, DialogNpcSetTalkAnim},
	{"DialogShowOptions2", 19, 0x91CB, 10, NEAR, DialogShowOptions2},
	{"DialogShowOptions", 19, 0xBE5C, 10, NEAR, DialogShowOptions},
	{"DialogAfterHeroLine", 19, 0x8579, 4, NEAR, DialogAfterHeroLine},
	{"DialogAfterNpcLine", 19, 0x85CD, 4, NEAR, DialogAfterNpcLine},
	{"DialogLineSkipsChoice", 19, 0x8402, 6, NEAR | RET_AL, DialogLineSkipsChoice},
	{"DialogLoadHw003", 19, 0x8211, 4, NEAR, DialogLoadHw003},
	{"DialogParseLine", 19, 0x843E, 6, NEAR, DialogParseLine},
	{"DialogRestoreActors", 19, 0xA6E7, 2, NEAR, DialogRestoreActors},
	{"DialogOptionsSetup", 19, 0x9371, 2, NEAR, DialogOptionsSetup},
	{"DialogOptionHighlight", 19, 0x9520, 12, NEAR, DialogOptionHighlight},
	{"DialogShadeOptionPanel", 19, 0x9601, 2, NEAR, DialogShadeOptionPanel},
	{"DialogSpeakHero", 19, 0x864B, 8, NEAR, DialogSpeakHero},
	{"DialogSpeakNpc", 19, 0x8BC3, 8, NEAR, DialogSpeakNpc},
	{"DialogLoadTalkSprites", 19, 0x9C38, 2, NEAR, DialogLoadTalkSprites},
});

} // namespace
} // namespace native

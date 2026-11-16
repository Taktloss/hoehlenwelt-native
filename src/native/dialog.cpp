// The dialog participants (g_dlgActors): DialogActorSetup's table.
#include "calls.h"
#include "game.h"
#include "globals.h"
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

// ---- the two copies of the dialog engine in segment 19 (dialogs of
// HW003 and HW010) differ only in the layout of DialogRun's frame, which
// their nested procedures reach through the parent's BP. Offsets are from
// that BP (16-bit, the frames are bigger than 32K).
struct DialogLayout {
	uint16_t heroSize, heroNext; // hero option records: the NPC node after it
	uint16_t npcSize, npcOptions; // NPC node records: the four hero options
	uint16_t line;               // byte: the line to speak next, 0xFF: done
	uint16_t speaker;            // byte: the dialog actor that speaks (0: none)
};
constexpr DialogLayout HW003 = {0xFE, 0x214A, 0x274, 0x73A2, 0x214F, 0x214C};
// HW010: {0x116, 0x2E04, 0x15C, 0x9EF2, 0x2E09, 0x2E06}; its copies (19:B20A,
// 19:B25E) stay generated until a scenario reaches an HW010 dialog

Ptr parentVar(Ctx &c, uint16_t off) { return c.ss((uint16_t)(c.argW(4) + off)); }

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

Register reg({
	{"DialogActorSetup", 19, 0x5D0C, 6, FAR, DialogActorSetup},
	{"DialogAfterHeroLine", 19, 0x8579, 4, NEAR, DialogAfterHeroLine},
	{"DialogAfterNpcLine", 19, 0x85CD, 4, NEAR, DialogAfterNpcLine},
	{"DialogLineSkipsChoice", 19, 0x8402, 6, NEAR | RET_AL, DialogLineSkipsChoice},
});

} // namespace
} // namespace native

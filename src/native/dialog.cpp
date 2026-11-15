// The dialog participants (g_dlgActors): DialogActorSetup's table.
#include "calls.h"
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

Register reg({
	{"DialogActorSetup", 19, 0x5D0C, 6, FAR, DialogActorSetup},
});

} // namespace
} // namespace native

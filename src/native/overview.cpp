// The cave overview (segment 3): its set-up.
#include "calls.h"
#include "flags.h"
#include "game.h"
#include "globals.h"
#include "native.h"

namespace native {
namespace {

constexpr uint16_t SEG = 3;
constexpr uint8_t MUSIC_ADLIB = 1, MUSIC_GM = 2, MUSIC_MT32 = 3, MUSIC_CD = 4, MUSIC_SOUND_CANVAS = 5;

// procedure OverviewInit   (3:0015)
// The overview's sprites (the map's figures in object 0 from 11h, cursors
// 1..4), music (with a game just loaded: the original clears g_firstRoom
// before testing it), the hero's frames from object 0, the background and
// palette, one hotspot over the top line, the book and the map where they
// lie in the cave.
void OverviewInit(Ctx &c) {
	c.s8(g_cursorVisible, 0);
	c.s8(g_numObjects, 3);
	c.s8(g_unusedFC2B, 0);
	c.s8(g_unusedFC2C, 0);
	c.callFar(24, 0x3D65, Args().p(c.ds(g_objects)).w(0xFF88)); // SpriteSetFree
	spriteSetLoad(c, c.ds(g_objects), resource(7, 1239259), 0);
	spriteSetLoad(c, c.ds(g_cursorObj), resource(1, 321916), 1);
	spriteSetLoad(c, c.ds(g_cursorObj), resource(1, 322242), 2);
	spriteSetLoad(c, c.ds(g_cursorObj), resource(1, 322580), 3);
	spriteSetLoad(c, c.ds(g_cursorObj), resource(1, 322906), 4);
	spriteSetLoad(c, c.ds(g_objects), resource(7, 1244943), 0x11);
	spriteSetLoad(c, c.ds(g_objects), resource(7, 1251023), 0x22);
	spriteSetLoad(c, c.ds(g_objects), resource(7, 1236204), 0x33);
	spriteSetLoad(c, c.ds(g_objects), resource(7, 1230489), 0x44);
	spriteSetLoad(c, c.ds(g_objects), resource(7, 1233327), 0x55);
	spriteSetLoad(c, c.ds(g_objects), resource(7, 1248001), 0x66);
	spriteSetLoad(c, c.ds(g_objects), resource(7, 1242088), 0x77);
	c.s8(g_firstRoom, 0);
	if (c.g8(g_firstRoom) || c.g8(g_justLoaded)) {
		switch (c.g8(g_musicType)) {
		case MUSIC_ADLIB:
			musicLoad(c, 1, resource(5, 1027930));
			musicLoad(c, 2, resource(5, 1093576));
			break;
		case MUSIC_MT32:
			musicLoad(c, 1, resource(5, 428341));
			musicLoad(c, 2, resource(5, 540982));
			break;
		case MUSIC_SOUND_CANVAS:
		case MUSIC_GM:
		case MUSIC_CD:
			musicLoad(c, 1, resource(5, 136957));
			musicLoad(c, 2, resource(5, 255023));
			break;
		}
		c.callFar(23, 0x1D97, Args().w(1).w(1)); // MusicPlay
	}
	sampleLoad(c, 1, resource(5, 1199906), 0x2B67);
	for (int k = 1; k <= 0x88; k++) // the hero's frames: object 0's
		c.s32((uint16_t)(g_hero + obj::FRAMES + k * 4), c.g32((uint16_t)(g_objects + obj::FRAMES + k * 4)));
	c.s16(g_heroWidth, c.g16(g_objects + obj::WIDTH));
	c.s8(g_hero + obj::HEIGHT, c.g8(g_objects + obj::HEIGHT));
	c.s8(g_hero + obj::MASKED, 1);
	c.s8(g_hero + obj::MODE, 0xFF);
	c.s8(g_heroNumFrames, c.g8(g_objects + obj::NUM_FRAMES));
	c.s8(g_hero + obj::LAYER, 3);
	c.s8(g_autoWalkPending, 0);
	c.s32(g_roomBgRes, resource(4, 982554));
	c.s32(g_roomMaskRes, resource(14, 552241));
	c.s32(g_roomPalRes, resource(15, 4112));
	c.callFar(5, 0x3744, Args().w(3).w(0)); // FadeOut
	c.callFar(5, 0x1AEC, Args().d(resource(4, 982554))); // LoadBackground
	c.callFar(24, 0x5593); // SaveScreen
	c.callFar(9, 0x3F19, Args().d(c.g32(g_backBands)).d(c.g32(g_barSave)).w(0x7800)); // MemMove
	c.s8(g_hotspot, 0);
	c.s8(g_prevHotspot, 0);
	c.callFar(25, 0x0DCF, Args().p(P(c.m.segSel[SEG], 2)).p(c.ds(g_hotspotName)).w(0x14)); // SYS_StrStore ""
	c.callFar(25, 0x0DCF, Args().p(P(c.m.segSel[SEG], 2)).p(c.ds(g_statusLine)).w(0x46));
	c.s16(g_verb, 0);
	c.s16(g_object1, 0);
	c.s16(g_object2, 0);
	c.s16(g_action, 0);
	c.s8(g_unusedFC07, 0);
	c.s8(g_unusedFBC7, 0);
	c.s8(g_sequenceActive, 0);
	c.s8(g_unusedFC06, 0);
	c.s8(g_firstRoom, 0);
	c.s8(g_barOpen, 0);
	c.s8(g_statusDrawn, 0);
	c.s8(g_leaveRoom, 0);
	c.s8(g_heroScale, 1);
	c.s8(g_loadedScale, 0xFF);
	c.s8(g_useAnimPending, 0);
	c.s8(g_cursorHotX, 0x10);
	c.s8(g_cursorHotY, 0x10);
	c.s8(g_cursorLabelDY, 8);
	c.s8(g_textFirstObj, (uint8_t)(c.g8(g_numObjects) + 1));
	for (int o = 1; o <= 0xF; o++) // the objects' extra bytes and sounds
		for (int k = 1; k <= 4; k++) {
			c.s8((uint16_t)(g_objects + o * obj::SIZE + k + obj::EXTRA), 0);
			c.s8((uint16_t)(g_objects + o * obj::SIZE + k + obj::SOUNDS + 3), 0);
		}
	for (int k = 0; k < 0xC; k++)
		c.s16((uint16_t)(g_depthBands + k * 2), 0xA);
	for (int k = 0; k < 8; k++)
		c.s16((uint16_t)(g_scaleBands + k * 2), 999);
	c.s16(g_scaleBands + 0xC, 0);
	c.s8(g_unusedFC2C + 1, 1);
	defineHotspot(c, {}, P(c.m.segSel[SEG], 4), 1, 1, {0, 0, 0x280, 0x10}, 1, {0, 0}, 0);
	c.callFar(24, 0x470A, Args().p(c.ds(g_statusLine)).w(2)); // TextToObjects
	c.callFar(24, 0x44FD, Args().p(c.ds(g_statusLine)).w(2)); // DrawStatusLine
	c.s8(g_drawMode, 0);
	c.callFar(22, 0x5638, Args().w(0x25)); // HeroScaleByY
	c.callFar(5, 0x2ED0, Args().p(P(c.m.segSel[SEG], 0x12)).d(resource(15, 4112))); // LoadPalette "HW"
	if (!c.g8(g_flags + flag::BOOK_IN_CAVE))
		placeAnim(c, {0x36, 0x87}, 0, resource(1, 1304666), 0x14);
	if (!c.g8(g_flags + flag::MAP_IN_CAVE))
		placeAnim(c, {0x64, 0x17B}, 0, resource(1, 1304843), 0x15);
	c.callFar(5, 0x382A, Args().p(c.ds(g_palette)).w(3).w(0)); // FadeIn
}

Register reg({
	{"OverviewInit", 3, 0x0015, 0, FAR, OverviewInit},
});

} // namespace
} // namespace native

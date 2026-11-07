// Room engine: per-frame bookkeeping, hotspots, status line (segments 5, 22).
#include "native.h"

namespace native {
namespace {

constexpr uint16_t G_NUM_OBJECTS = 0xFC04;
constexpr uint16_t G_HERO_WALKING = 0xFBCA;
constexpr uint16_t HERO = 0x3D21; // object 2
constexpr uint16_t G_MOUSE_X = 0xFB86, G_MOUSE_Y = 0xFB88;
constexpr uint16_t G_HOTSPOTS = 0xC118; // 15 bytes each: +0 enabled, +2 x1, +4 y1, +6 x2, +8 y2
constexpr uint16_t G_STATUS_TEXT = 0xF6FA;
constexpr uint16_t G_VESA_WRITE_WIN = 0xFB72;
constexpr uint16_t G_WINDOW_SEL = 0x012E;

Ptr object(Ctx &c, int n) { return c.ds((uint16_t)(0x3633 + n * 0x377)); }
Ptr codeStr(Ctx &c, int seg, uint16_t off) { return {off, c.m.segSel[seg]}; }

void memMove(Ctx &c, Ptr src, Ptr dst, uint16_t n) { c.callFar(9, 0x3F19, Args().p(src).p(dst).w(n)); }
void cursorHide(Ctx &c) { c.callFar(5, 0x2DB6); }
void cursorShow(Ctx &c) { c.callFar(5, 0x2D83); }

// procedure EndFrame   (22:339D)
// marks all objects from 3 on as unchanged, the hero too unless walking
void EndFrame(Ctx &c) {
	if (c.g8(G_HERO_WALKING) == 0)
		c.wb(c.ds(HERO), 1, 0);
	uint8_t n = c.g8(G_NUM_OBJECTS);
	for (int i = 3; i <= n; i++)
		c.wb(object(c, i), 1, 0);
}

// procedure CursorHide   (5:2DB6)
void CursorHide(Ctx &c) {
	c.s8(0xFBC4, 0); // g_cursorVisible
	c.s16(0xFB92, (uint16_t)(c.g16(G_MOUSE_X) << 3));
	c.s16(0xFB94, (uint16_t)(c.g16(G_MOUSE_Y) << 3));
}

// function HotspotAtCursor(count: Byte): Byte   (22:0423)
// last enabled hotspot under the mouse, 0 if none
void HotspotAtCursor(Ctx &c) {
	int16_t hx = (int16_t)(c.g8(0xFC26) + c.g16(G_MOUSE_X));
	int16_t hy = (int16_t)(c.g8(0xFC27) + c.g16(G_MOUSE_Y));
	c.s16(0xFB82, (uint16_t)hx);
	c.s16(0xFB84, (uint16_t)hy);
	uint8_t n = c.argB(6), found = 0;
	for (int i = 1; i <= n; i++) {
		uint16_t h = (uint16_t)(G_HOTSPOTS + i * 15);
		if (c.g16((uint16_t)(h + 2)) <= hx && c.g16((uint16_t)(h + 6)) >= hx && c.g16((uint16_t)(h + 4)) <= hy &&
		    c.g16((uint16_t)(h + 8)) >= hy && c.g8(h) != 0)
			found = (uint8_t)i;
	}
	c.retB(found);
}

// procedure HideHotspotName   (22:2CA6)
// restores the top 48 lines (name label / inventory bar) from the saved copy
// and puts the object states back
void HideHotspotName(Ctx &c) {
	cursorHide(c);
	memMove(c, c.gp(0xF6BE), c.gp(0xF696), 0x7800);
	if (c.g8(0xFC0C) == 5) { // g_room 5: menu hotspot over the whole top bar
		Args a;
		for (int i = 0; i < 10; i++)
			a.w(0);
		a.p(codeStr(c, 22, 0x2C98)); // "Globales Menu"
		a.w(1).w(1).w(0).w(0).w(0x280).w(0x10).w(1).w(0).w(0).w(0);
		c.callFar(22, 0x0A4F, a); // DefineHotspot
		c.wb(c.ds(HERO), 1, 1);
		c.callFar(24, 0x17EA, Args().p(c.ds(HERO))); // DrawObject
	}
	c.s8(0xFBD2, 0);
	c.s8(0xFBD3, 0);
	c.callFar(5, 0x1A82, Args().w(0).w(c.g16(G_VESA_WRITE_WIN))); // VesaSetBank
	memMove(c, c.gp(0xF6BE), Ptr{0, c.g16(G_WINDOW_SEL)}, 0x7800);
	cursorShow(c);
	c.s8(0xFBCC, 0);
	for (int i = 2; i <= 0x11; i++)
		c.s8((uint16_t)(G_HOTSPOTS + i * 15), 0);
	for (int i = 4; i <= 0x10; i++)
		c.wb(object(c, i), 2, c.g8((uint16_t)(0xDD8F + i)));
	c.s8(0xFBF9, 0xFF); // g_mouseButton
}

// procedure ClearStatusLine   (22:3068)
// takes the status line text off the screen (bottom 21 lines) and resets the
// pending action
void ClearStatusLine(Ctx &c) {
	if (c.pstr(c.ds(G_STATUS_TEXT)) == " ")
		return;
	if (c.g8(0xFBD1)) {
		cursorHide(c);
		int32_t win = (int32_t)(c.g32(0x0032) + 1);
		uint16_t off = (uint16_t)(0x3B380 % win), bank = (uint16_t)(0x3B380 / win);
		c.s8(0xFBD1, 0);
		c.callFar(5, 0x1A82, Args().w(bank).w(c.g16(G_VESA_WRITE_WIN)));
		c.wb(c.ds(HERO), 1, 1);
		auto minus = [&](uint16_t g) {
			Ptr p = c.gp(g);
			p.off = (uint16_t)(p.off - 0x3A80);
			return p;
		};
		memMove(c, c.gp(0xF6CA), minus(0xF6A2), 0x3480);
		uint8_t room = c.g8(0xFC0C);
		bool noHero = (room >= 8 && room <= 10) || room == 0x10 || room == 0x15 || room == 0x17 ||
		              room == 0x21 || room == 0x2F || room == 0x37 || room == 0x3E;
		if (!noHero)
			c.callFar(24, 0x17EA, Args().p(c.ds(HERO))); // DrawObject
		memMove(c, c.gp(0xF6CA), minus(0xF682), 0x3480);
		memMove(c, minus(0xF6A2), Ptr{off, c.g16(G_WINDOW_SEL)}, 0x3480);
		cursorShow(c);
	}
	c.setPstr(c.ds(G_STATUS_TEXT), " ", 0x46);
	c.s8(0xFBD0, 0);
	c.callFar(24, 0x44FD, Args().p(c.ds(G_STATUS_TEXT)).w(2)); // DrawStatusLine
	c.s8(0xFBCF, 0);
	c.s16(0xFB52, 0); // g_action
	c.s8(0xFBBC, 0);  // g_actionPending
	c.s16(0xFB68, 0); // g_object1
	c.s16(0xFB6A, 0); // g_object2
	c.s16(0xFB54, 0); // g_lastAction
	c.s8(0xFC12, 0);  // g_useState
	c.callFar(22, 0x39BD, Args().w(0).w(1));
}

// procedure AnimateObjects   (22:33DA)
// Advances the object animations, last object first. Mode (+3):
//   5  play frames forward once     10  play frames backward once
//   15 sequence from table 0xE539   8   random frame
//   1  loop with sounds             2   loop started at random, with sounds
//   17 sequence (table 0xDB5F + n*0x50) started at random
//   4  speech text: count down the display time, then remove it
// Fields: +0x340 frame, +0x341 frames, +0x34E period (in frames),
// +0x350 start chance (per 10000), +0x352 running, +0x354.. sounds,
// +0x358.. frames that trigger them, +0x367 sequence position,
// +0x376 sequence table.
void AnimateObjects(Ctx &c) {
	uint8_t n = c.g8(G_NUM_OBJECTS);
	for (int i = n; i >= 1; i--) {
		uint8_t mode = c.rb(object(c, i), 3);
		if ((mode == 1 || mode == 2 || mode == 5 || mode == 8 || mode == 10 || mode == 15 || mode == 17) &&
		    c.rw(object(c, i), 0x34E) == 0) {
			c.callOriginal(); // division by zero in the original
			return;
		}
	}
	uint16_t frameCounter = c.g16(0xFB36);
	auto random = [&](uint16_t m) { return (uint16_t)c.callFar(25, 0x19E7, Args().w(m)); };
	auto sounds = [&](Ptr o) {
		for (int k = 1; k <= 4; k++)
			if (c.rb(o, 0x340) == c.rb(o, 0x357 + k))
				c.callFar(23, 0x2789, Args().b(c.rb(o, 0x353 + k)).w(0)); // SamplePlay
	};
	for (int i = n; i >= 1; i--) {
		Ptr o = object(c, i);
		uint8_t mode = c.rb(o, 3);
		auto due = [&]() { return frameCounter % c.rw(o, 0x34E) == 0; };
		bool running = c.rb(o, 0x352) != 0;
		auto frame = [&]() { return c.rb(o, 0x340); };
		auto setFrame = [&](uint8_t f) { c.wb(o, 0x340, f); };
		auto dirty = [&]() { c.wb(o, 1, 1); };
		switch (mode) {
		case 5:
			if (due() && running) {
				dirty();
				setFrame((uint8_t)(frame() + 1));
				if (frame() > c.rb(o, 0x341)) {
					setFrame((uint8_t)(frame() - 1));
					c.wb(o, 0x352, 0);
				}
			}
			break;
		case 10:
			if (due() && running) {
				dirty();
				setFrame((uint8_t)(frame() - 1));
				if (frame() == 0) {
					setFrame(1);
					c.wb(o, 0x352, 0);
				}
			}
			break;
		case 15:
			if (due() && running) {
				dirty();
				uint8_t pos = (uint8_t)(c.rb(o, 0x367) + 1);
				c.wb(o, 0x367, pos);
				uint8_t v = c.g8((uint16_t)(0xE539 + pos));
				if (v == 0)
					c.wb(o, 0x352, 0);
				else
					setFrame(v);
			}
			break;
		case 8:
			if (due() && running) {
				dirty();
				setFrame((uint8_t)(random(c.rb(o, 0x341)) + 1));
			}
			break;
		case 1:
			if (due() && running && c.rb(o, 2) != 0xFF) {
				dirty();
				sounds(o);
				setFrame((uint8_t)(frame() + 1));
				if (frame() > c.rb(o, 0x341))
					setFrame(1);
			}
			break;
		case 2:
			if (!due())
				break;
			if (running && c.rb(o, 2) != 0xFF) {
				dirty();
				setFrame((uint8_t)(frame() + 1));
				sounds(o);
				if (frame() > c.rb(o, 0x341)) {
					setFrame(1);
					c.wb(o, 0x352, 0);
				}
			} else if (c.rw(o, 0x350) > random(10000)) {
				c.wb(o, 0x352, 1);
				setFrame(1);
				dirty();
			}
			break;
		case 17: {
			if (!due())
				break;
			uint16_t table = (uint16_t)(0xDB5F + c.rb(o, 0x376) * 0x50);
			if (running && c.rb(o, 2) != 0xFF) {
				dirty();
				uint8_t pos = (uint8_t)(c.rb(o, 0x367) + 1);
				c.wb(o, 0x367, pos);
				uint8_t v = c.g8((uint16_t)(table + pos));
				if (v == 0)
					c.wb(o, 0x352, 0);
				else
					setFrame(v);
			} else if (c.rw(o, 0x350) > random(10000)) {
				c.wb(o, 0x352, 1);
				c.wb(o, 0x367, 1);
				dirty();
				setFrame(c.g8((uint16_t)(table + 1)));
			}
			break;
		}
		case 4:
			if (c.g8(0xFBD5) == 0)
				break;
			if (i == c.g8(G_NUM_OBJECTS))
				c.s16(0xFB96, (uint16_t)(c.g16(0xFB96) - 1));
			if ((int16_t)c.g16(0xFB96) <= 0) {
				dirty();
				c.callFar(24, 0x5351); // RemoveSayText
				c.wb(o, 1, 0);
				c.s8(0xFA5A, 0); // g_lastSay
			}
			break;
		}
	}
}

Register reg({
	{"AnimateObjects", 22, 0x33DA, 0, FAR, AnimateObjects},
	{"EndFrame", 22, 0x339D, 0, FAR, EndFrame},
	{"CursorHide", 5, 0x2DB6, 0, FAR, CursorHide},
	{"HotspotAtCursor", 22, 0x0423, 2, FAR | RET_AL, HotspotAtCursor},
	{"HideHotspotName", 22, 0x2CA6, 0, FAR, HideHotspotName},
	{"ClearStatusLine", 22, 0x3068, 0, FAR, ClearStatusLine},
});

} // namespace
} // namespace native

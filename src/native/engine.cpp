#include <algorithm>
#include <cstring>
#include <vector>
// Room engine: per-frame bookkeeping, hotspots, status line (segments 5, 22).
#include "flags.h"
#include "game.h"
#include "native.h"
#include "rooms.h"
#include "verbs.h"
#include "real.h"

namespace native {
namespace {

constexpr uint16_t G_NUM_OBJECTS = 0xFC04;
constexpr uint16_t G_HERO_WALKING = 0xFBCA;
constexpr uint16_t HERO = 0x3D21; // object 2
constexpr uint16_t G_MOUSE_X = 0xFB86, G_MOUSE_Y = 0xFB88;
constexpr uint16_t G_HOTSPOTS = 0xC118; // 15 bytes each: +0 enabled, +2 x1, +4 y1, +6 x2, +8 y2
constexpr uint16_t G_STATUS_TEXT = 0xF6FA;
constexpr uint16_t G_VESA_WRITE_WIN = 0xFB72, G_WIN_SIZE_M1 = 0x0030;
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
	c.s8(g_cursorVisible, 0); // g_cursorVisible
	c.s16(g_mouseSaveX, (uint16_t)(c.g16(G_MOUSE_X) << 3));
	c.s16(g_mouseSaveY, (uint16_t)(c.g16(G_MOUSE_Y) << 3));
}

// function HotspotAtCursor(count: Byte): Byte   (22:0423)
// last enabled hotspot under the mouse, 0 if none
void HotspotAtCursor(Ctx &c) {
	int16_t hx = (int16_t)(c.g8(g_cursorHotX) + c.g16(G_MOUSE_X));
	int16_t hy = (int16_t)(c.g8(g_cursorHotY) + c.g16(G_MOUSE_Y));
	c.s16(g_pointerX, (uint16_t)hx);
	c.s16(g_pointerY, (uint16_t)hy);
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
	if (c.g8(g_room) == room::R05_CAVE_OVERVIEW) { // g_room 5: menu hotspot over the whole top bar
		Args a;
		for (int i = 0; i < 10; i++)
			a.w(0);
		a.p(codeStr(c, 22, 0x2C98)); // "Globales Menu"
		a.w(1).w(1).w(0).w(0).w(0x280).w(0x10).w(1).w(0).w(0).w(0);
		c.callFar(22, 0x0A4F, a); // DefineHotspot
		c.wb(c.ds(HERO), 1, 1);
		c.callFar(24, 0x17EA, Args().p(c.ds(HERO))); // DrawObject
	}
	c.s8(g_leftPressed, 0);
	c.s8(g_rightPressed, 0);
	c.callFar(5, 0x1A82, Args().w(0).w(c.g16(G_VESA_WRITE_WIN))); // VesaSetBank
	memMove(c, c.gp(0xF6BE), Ptr{0, c.g16(G_WINDOW_SEL)}, 0x7800);
	cursorShow(c);
	c.s8(g_barOpen, 0);
	for (int i = 2; i <= 0x11; i++)
		c.s8((uint16_t)(G_HOTSPOTS + i * 15), 0);
	for (int i = 4; i <= 0x10; i++)
		c.wb(object(c, i), 2, c.g8((uint16_t)(0xDD8F + i)));
	c.s8(g_mouseButton, 0xFF); // g_mouseButton
}

// procedure ClearStatusLine   (22:3068)
// takes the status line text off the screen (bottom 21 lines) and resets the
// pending action
void ClearStatusLine(Ctx &c) {
	if (c.pstr(c.ds(G_STATUS_TEXT)) == " ")
		return;
	if (c.g8(g_statusDrawn)) {
		cursorHide(c);
		int32_t win = (int32_t)(c.g32(g_winSize32M1) + 1);
		uint16_t off = (uint16_t)(0x3B380 % win), bank = (uint16_t)(0x3B380 / win);
		c.s8(g_statusDrawn, 0);
		c.callFar(5, 0x1A82, Args().w(bank).w(c.g16(G_VESA_WRITE_WIN)));
		c.wb(c.ds(HERO), 1, 1);
		auto minus = [&](uint16_t g) {
			Ptr p = c.gp(g);
			p.off = (uint16_t)(p.off - 0x3A80);
			return p;
		};
		memMove(c, c.gp(0xF6CA), minus(0xF6A2), 0x3480);
		uint8_t room = c.g8(g_room);
		bool noHero = (room >= 8 && room <= 10) || room == 0x10 || room == 0x15 || room == 0x17 ||
		              room == 0x21 || room == 0x2F || room == 0x37 || room == 0x3E;
		if (!noHero)
			c.callFar(24, 0x17EA, Args().p(c.ds(HERO))); // DrawObject
		memMove(c, c.gp(0xF6CA), minus(0xF682), 0x3480);
		memMove(c, minus(0xF6A2), Ptr{off, c.g16(G_WINDOW_SEL)}, 0x3480);
		cursorShow(c);
	}
	c.setPstr(c.ds(G_STATUS_TEXT), " ", 0x46);
	c.s8(g_statusPending, 0);
	c.callFar(24, 0x44FD, Args().p(c.ds(G_STATUS_TEXT)).w(2)); // DrawStatusLine
	c.s8(g_freePending + 1, 0);
	c.s16(g_action, 0); // g_action
	c.s8(g_actionPending, 0);  // g_actionPending
	c.s16(g_object1, 0); // g_object1
	c.s16(g_object2, 0); // g_object2
	c.s16(g_lastAction, 0); // g_lastAction
	c.s8(g_useState, 0);  // g_useState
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
	uint16_t frameCounter = c.g16(g_frameCounter);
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
			if (c.g8(g_sayTextShown) == 0)
				break;
			if (i == c.g8(G_NUM_OBJECTS))
				c.s16(g_sayTime, (uint16_t)(c.g16(g_sayTime) - 1));
			if ((int16_t)c.g16(g_sayTime) <= 0) {
				dirty();
				c.callFar(24, 0x5351); // RemoveSayText
				c.wb(o, 1, 0);
				c.s8(g_lastSay, 0); // g_lastSay
			}
			break;
		}
	}
}

constexpr uint16_t G_HERO_X = 0x4067, G_HERO_Y = 0x4069, G_TO_X = 0x4089, G_TO_Y = 0x408B;
constexpr uint16_t G_FROM_X = 0x408D, G_FROM_Y = 0x408F, G_DIR = 0x4092, G_DIR_CLASS = 0x0196;
constexpr uint16_t G_WAYPOINT = 0xFBFF, G_PATH_POS = 0xFC00, G_NUM_WAYPOINTS = 0xFBF7;

// walking direction for the segment walkFrom -> walkTo: the angle in
// degrees selects one of eight hero directions and the step table class
// (1 sideways, 2 straight, 3 diagonal)
void chooseDirection(Ctx &c) {
	Real48 dy = realFromLong(c, (int16_t)(c.g16(G_FROM_Y) - c.g16(G_TO_Y)));
	Real48 dx = realFromLong(c, (int16_t)(c.g16(G_FROM_X) - c.g16(G_TO_X)));
	if (realCmp(c, dy, Real48{}) == 0)
		dy = Real48{0x717A, 0x0A3D, 0xA3D7}; // tiny value instead of 0
	bool up = realCmp(c, dy, Real48{}) > 0;
	// angle in degrees: arctan(dx/dy) / 2 / (pi/4) * 90
	Real48 a = realArcTan(c, realDiv(c, dx, dy));
	a = realDiv(c, a, Real48{0x0082, 0, 0});
	a = realDiv(c, a, Real48{0x2182, 0xDAA2, 0x490F});
	a = realMul(c, a, Real48{0x0089, 0, 0x3400});
	uint16_t angle = (uint16_t)(realRound(c, a) + (up ? 0x5A : 0x10E));
	struct Range {
		uint16_t from, to;
		uint8_t dir, cls;
	};
	static const Range upRanges[] = {
	    {0x00, 0x13, 0x00, 1}, {0x14, 0x3A, 0x77, 3}, {0x3B, 0x78, 0x66, 2},
	    {0x79, 0xA0, 0x55, 3}, {0xA1, 0xB5, 0x44, 1}};
	static const Range downRanges[] = {
	    {0xB4, 0xCA, 0x44, 1}, {0xCB, 0xEE, 0x33, 3}, {0xEF, 0x12C, 0x22, 2},
	    {0x12D, 0x154, 0x11, 3}, {0x155, 0x169, 0x00, 1}};
	for (const Range &r : up ? upRanges : downRanges)
		if (angle >= r.from && angle <= r.to) {
			c.s8(G_DIR, r.dir);
			c.s8(G_DIR_CLASS, r.cls);
			break;
		}
}

// procedure HeroLoadScale(scale: Byte)   (22:718B)
// copies the 136 frame pointers of the sprite set for this scale (two
// scales share one set; sets are stored as objects at DS:2863 + n*0x377)
void heroLoadScale(Ctx &c, uint8_t scale) {
	if (scale < 1 || scale > 8) { // the original then reads an uninitialised local
		c.callOriginal();
		return;
	}
	uint8_t set = (uint8_t)((scale + 1) / 2);
	for (int i = 1; i <= 0x88; i++) {
		uint16_t src = (uint16_t)(set * 0x377 + i * 4 + 0x2863);
		c.s16((uint16_t)(0x3D2D + i * 4), c.g16(src));
		c.s16((uint16_t)(0x3D2F + i * 4), c.g16((uint16_t)(src + 2)));
	}
}

void HeroLoadScale(Ctx &c) { heroLoadScale(c, c.argB(6)); }

// procedure HeroScaleByY(y: Integer)   (22:5638)
// Picks the hero scale (1..8) from the y thresholds at DS:E178, loads the
// matching sprite set when it changes, and for the even (intermediate)
// scales sets up the drop counters used by DrawObjectScaled.
void HeroScaleByY(Ctx &c) {
	constexpr uint16_t G_SCALE = 0xFBFD, G_LOADED_SCALE = 0xFBFE, G_SCALE_Y = g_scaleBands - 2; // index from 1
	int32_t y = (int16_t)c.argW(6);
	uint8_t scale = 8;
	for (uint8_t k = 1; k <= 7; k++)
		if (y > (int32_t)c.g16((uint16_t)(G_SCALE_Y + k * 2))) {
			scale = k;
			break;
		}
	c.s8(G_SCALE, scale);
	if (scale != c.g8(G_LOADED_SCALE)) {
		heroLoadScale(c, scale);
		c.s8(G_LOADED_SCALE, c.g8(G_SCALE));
	}
	if (scale & 1) {
		c.s16(g_hero + 0x361, 0);
		c.s16(g_hero + 0x363, 0);
		c.s8(g_hero + 0x365, 0);
		c.s8(g_hero + 0x366, 0);
		return;
	}
	auto ylim = [&](int k) { return c.g16((uint16_t)(G_SCALE_Y + k * 2)); };
	uint16_t span = (uint16_t)(ylim(scale - 1) - ylim(scale));
	Real48 r = realDiv(c, Real48{0x0085, 0, 0x7000}, realFromLong(c, span)); // 30 / span
	int32_t into = (int32_t)ylim(scale - 1) - y;
	c.s8(g_hero + 0x366, (uint8_t)realRound(c, realMul(c, realFromLong(c, into), r)));
	// per-scale divisors (Real48 constants of the original)
	static const Real48 hdiv[9] = {{}, {}, {0x9B81, 0xCFC4, 0x7128}, {}, {0x5881, 0xDAE5, 0x3981},
	                               {}, {0x3B81, 0xE608, 0x01DA}, {}, {0xA480, 0xE24D, 0x1467}};
	static const Real48 vnum[9] = {{}, {}, {0x0088, 0, 0x0200}, {}, {0x0087, 0, 0x4800},
	                               {}, {0x0087, 0, 0x0C00}, {}, {0x0086, 0, 0x2000}};
	const Real48 hundred{0x0087, 0, 0x4800};
	c.s8(g_hero + 0x365, (uint8_t)realRound(c, realDiv(c, realFromLong(c, c.g8(g_hero + 0x366)), hdiv[scale])));
	c.s16(g_hero + 0x361, (uint16_t)realRound(c, realMul(c, realDiv(c, Real48{0x0087, 0, 0x0A00},
	                                                         realFromLong(c, c.g8(g_hero + 0x365) + 1)), hundred)));
	c.s16(g_hero + 0x363, (uint16_t)realRound(c, realMul(c, realDiv(c, vnum[scale],
	                                                         realFromLong(c, c.g8(g_hero + 0x366) + 1)), hundred)));
}

// procedure StepTowards(var obj: TObject)   (22:24AF)
// one pixel along the line walkFrom (+0x36C) -> walkTo (+0x368), stepping
// the longer axis and computing the other from the slope
void stepTowards(Ctx &c, Ptr o) {
	auto w = [&](int off) { return (int16_t)c.rw(o, off); };
	int16_t dx = (int16_t)(w(0x368) - w(0x36C)), dy = (int16_t)(w(0x36A) - w(0x36E));
	Real48 m{};
	if (dx != 0)
		m = realDiv(c, realFromLong(c, dy), realFromLong(c, dx));
	int16_t adx = dx < 0 ? (int16_t)-dx : dx, ady = dy < 0 ? (int16_t)-dy : dy;
	if (adx > ady) {
		c.ww(o, 0x346, (uint16_t)(w(0x346) + (w(0x368) < w(0x36C) ? -1 : 1)));
		Real48 y = realAdd(c, realMul(c, realFromLong(c, (int16_t)(w(0x346) - w(0x36C))), m), realFromLong(c, w(0x36E)));
		c.ww(o, 0x348, (uint16_t)realRound(c, y));
	} else {
		c.ww(o, 0x348, (uint16_t)(w(0x348) + (w(0x36A) < w(0x36E) ? -1 : 1)));
		if (realCmp(c, m, Real48{}) != 0) {
			Real48 x = realAdd(c, realDiv(c, realFromLong(c, (int16_t)(w(0x348) - w(0x36E))), m), realFromLong(c, w(0x36C)));
			c.ww(o, 0x346, (uint16_t)realRound(c, x));
		}
	}
}

void StepTowards(Ctx &c) { stepTowards(c, c.argP(4)); }

// procedure HeroStep(period: Byte; speed: Real)   (22:26C1, nested in HeroWalkUpdate)
// Moves the hero by the integer part of acc+speed pixels (the fraction is
// carried in the accumulator at DS:FAEE), keeps the depth band in step with
// y and advances the walk animation every period frames.
void heroStep(Ctx &c, uint8_t period, Real48 speed) {
	constexpr uint16_t G_ACC = 0xFAEE, G_DEPTH = 0x4063, G_DEPTH_TABLE = g_depthBands - 2; // index from 1
	Ptr hero = c.ds(HERO);
	auto acc = [&]() { return Real48{c.g16(G_ACC), c.g16(G_ACC + 2), c.g16(G_ACC + 4)}; };
	auto bound = [&](int d) { return (int32_t)c.g16((uint16_t)(G_DEPTH_TABLE + (uint16_t)((c.g8(G_DEPTH) + d) * 2))); };
	uint8_t n = (uint8_t)realTrunc(c, realAdd(c, acc(), speed));
	do {
		if (n >= 1)
			stepTowards(c, hero);
		int32_t y = (int16_t)c.g16(G_HERO_Y);
		if (c.g16(g_hero + 0x34A) | c.g16(g_hero + 0x34C)) {
			if (y < bound(1))
				c.s8(G_DEPTH, (uint8_t)(c.g8(G_DEPTH) + 2));
			if (y > bound(-1))
				c.s8(G_DEPTH, (uint8_t)(c.g8(G_DEPTH) - 2));
		} else {
			int32_t v = y + (int32_t)((c.g16(g_heroDir + 1) | (uint32_t)c.g16(g_hero + 0x374) << 16)) / 640;
			if (bound(1) > v)
				c.s8(G_DEPTH, (uint8_t)(c.g8(G_DEPTH) + 2));
			if (bound(-1) < v)
				c.s8(G_DEPTH, (uint8_t)(c.g8(G_DEPTH) - 2));
		}
		if (n >= 1)
			n--;
	} while (n != 0 && (c.g16(G_HERO_X) != c.g16(G_TO_X) || c.g16(G_HERO_Y) != c.g16(G_TO_Y)));
	Real48 a = realAdd(c, acc(), speed);
	if (realCmp(c, a, Real48{0x0081, 0, 0}) >= 0)
		a = realSub(c, a, realFromLong(c, realTrunc(c, a)));
	c.s16(G_ACC, a.lo);
	c.s16(G_ACC + 2, a.mid);
	c.s16(G_ACC + 4, a.hi);
	c.callFar(22, 0x5638, Args().w(c.g16(G_HERO_Y))); // HeroScaleByY (has other callers)
	c.callFar(24, 0x3DAB, Args().p(hero).w(c.g16(G_HERO_X)).w(c.g16(G_HERO_Y))); // ObjectSetPos
	if (period && c.g16(g_frameCounter) % period == 0) // g_frameCounter
		c.s8(g_walkStep, (uint8_t)(c.g8(g_walkStep) + 1));
	if (c.g8(g_walkStep) >= 0x11)
		c.s8(g_walkStep, 1);
	c.s8(g_heroFrame, (uint8_t)(c.g8(G_DIR) + c.g8(g_walkStep)));
}

void HeroStep(Ctx &c) { heroStep(c, c.argB(4), Real48{c.argW(6), c.argW(8), c.argW(0xA)}); }

// procedure HeroWalkUpdate   (22:28BB)
// Moves the hero along the waypoint path: at a waypoint the next one is
// taken and the walking direction is chosen from the angle of the segment;
// then one step is made with the step table of the direction class
// (1 sideways, 2 straight, 3 diagonal) and the hero's scale.
void HeroWalkUpdate(Ctx &c) {
	c.s8(0xFBC9, 0);
	if (c.g8(G_HERO_WALKING) == 0)
		return;
	c.wb(c.ds(HERO), 1, 1);
	if (c.g16(G_HERO_X) == c.g16(G_TO_X) && c.g16(G_HERO_Y) == c.g16(G_TO_Y)) {
		if (c.g8(G_WAYPOINT) == 2) { // arrived
			c.s8(G_HERO_WALKING, 0);
			c.s8(0xFBC9, 1);
			if (c.g8(g_heroWalking + 1)) {
				c.s8(0xFBC8, 1);
				if (c.g8(g_arriveFrame) == 0)
					c.s8(g_arriveFrame, (uint8_t)(c.g8(G_DIR) + 0x11));
				c.s8(g_heroFrame, c.g8(g_arriveFrame)); // g_heroFrame
				c.s8(g_heroFacing, c.g8(g_arriveFrame));
			} else {
				c.s8(g_heroFrame, (uint8_t)(c.g8(G_DIR) + 0x11));
				c.s8(g_heroFacing, (uint8_t)(c.g8(G_DIR) + 1));
			}
		} else {
			uint8_t pos = (uint8_t)(c.g8(G_PATH_POS) + 1);
			c.s8(G_PATH_POS, pos);
			c.s16(G_FROM_X, c.g16(G_TO_X));
			c.s16(G_FROM_Y, c.g16(G_TO_Y));
			uint8_t wp = c.g8((uint16_t)(0xC102 + pos + 1));
			c.s8(G_WAYPOINT, wp);
			c.s16(G_TO_X, c.g16((uint16_t)(0xE10C + wp * 4)));
			c.s16(G_TO_Y, c.g16((uint16_t)(0xE10E + wp * 4)));
			chooseDirection(c);
		}
	}
	if (c.g8(G_HERO_WALKING) == 0)
		return;
	static const uint16_t stepTables[4] = {0, 0xE4D4, 0xE4A4, 0xE504};
	for (int cls = 1; cls <= 3; cls++)
		if (c.g8(G_DIR_CLASS) == cls) {
			uint16_t t = (uint16_t)(stepTables[cls] + c.g8(g_heroScale) * 6); // g_heroScale
			heroStep(c, 1, Real48{c.g16(t), c.g16((uint16_t)(t + 2)), c.g16((uint16_t)(t + 4))});
		}
}

// procedure VerbIconClass(slot: Byte; var rec: TVerbRecord; verb: Byte)   (22:091F)
// rec[9+slot] := icon class of the verb (which icon the verb menu shows)
void verbIconClass(Ctx &c, uint8_t slot, Ptr rec, uint8_t verb) {
	int cls;
	switch (verb) {
	case 0: cls = 0; break;
	case verb::CLOSE: case verb::OPEN: cls = 1; break;
	case verb::USE_WITH: case verb::USE: case verb::DIG: case verb::KNOCK: case verb::START: case verb::INSERT_INTO: case verb::CLIMB_INTO:
	case verb::EAT: case verb::KNOCK_2: case verb::IGNORE: case verb::CLIMB_ONTO: case verb::DIVE_INTO: case verb::SMELL: cls = 2; break;
	case verb::TALK_TO: cls = 3; break;
	case verb::DESTROY: case verb::DIG_2: case verb::DISASSEMBLE: cls = 4; break;
	case verb::TAKE: cls = 5; break;
	case verb::EXAMINE: cls = 6; break;
	case verb::TURN: case verb::PRESS: case verb::SHOVE: case verb::MOVE: case verb::PULL: case verb::TEAR: cls = 7; break;
	case verb::SMASH: case verb::HIT: case verb::ANNIHILATE: case verb::THROW_AT: case verb::BEAT_UP: cls = 8; break;
	default: return;
	}
	c.wb(rec, 9 + slot, (uint8_t)cls);
}

void VerbIconClass(Ctx &c) { verbIconClass(c, c.argB(0xC), c.argP(8), c.argB(6)); }

// procedure DefineHotspot(v1, t1, v2, t2, ... v5, t5: Byte; name: String;
//   index, kind: Byte; x1, y1, x2, y2: Integer; enabled: Byte;
//   walkX, walkY: Integer; dir: Byte)   (22:0A4F)
// hotspot rectangle and walk target at DS:C118 + i*15, verb record (name,
// five verbs with their targets and icon classes) at DS:D0F4 + i*0x2F
void DefineHotspot(Ctx &c) {
	uint8_t idx = c.argB(0x18);
	uint16_t h = (uint16_t)(G_HOTSPOTS + idx * 15);
	c.s8((uint16_t)(h + 1), c.argB(0x16));
	c.s16((uint16_t)(h + 2), c.argW(0x14));
	c.s16((uint16_t)(h + 4), c.argW(0x12));
	c.s16((uint16_t)(h + 6), c.argW(0x10));
	c.s16((uint16_t)(h + 8), c.argW(0xE));
	c.s16((uint16_t)(h + 0xA), c.argW(0xA));
	c.s16((uint16_t)(h + 0xC), c.argW(8));
	c.s8((uint16_t)(h + 0xE), c.argB(6));
	c.s8(h, c.argB(0xC));
	Ptr rec = c.ds((uint16_t)(0xD0F4 + idx * 0x2F)), name = c.argP(0x1A);
	uint8_t len = std::min<uint8_t>(c.rb(name), 0x1E);
	c.wb(rec, 0x10, len);
	for (int k = 1; k <= len; k++)
		c.wb(rec, 0x10 + k, c.rb(name, k));
	for (int k = 0; k < 5; k++) {
		c.wb(rec, k, c.argB(0x30 - k * 4));
		c.wb(rec, 5 + k, c.argB(0x2E - k * 4));
	}
	for (int k = 0; k < 5; k++)
		verbIconClass(c, (uint8_t)(k + 1), rec, c.rb(rec, k));
}

// procedure HeroUseAnim(name: String; obj: Byte; spr: Pointer; x, y: Integer;
//                       dir: Byte; hotspot: Boolean; a, b: Byte)   (22:720B)
// Starts a "use" animation of the hero: animation name (max 20 chars) to
// F6CE, sprite set, target position and parameters into globals. With
// hotspot set and an action <= 0x2D it adds an empty hotspot for the action.
void HeroUseAnim(Ctx &c) {
	Ptr name = c.argP(0x18);
	uint8_t n = std::min<uint8_t>(c.rb(name), 0x14);
	c.wb(c.ds(0xF6CE), 0, n);
	for (int i = 1; i <= n; i++)
		c.wb(c.ds(0xF6CE), i, c.rb(name, i));
	c.s8(g_useAnimPending, 1);
	c.s8(g_useAnimKind, c.argB(0x16));
	c.s16(g_seqSpriteRes, c.argW(0x12));
	c.s16(g_seqSpriteRes + 2, c.argW(0x14));
	c.s16(g_seqObjX, c.argW(0x10));
	c.s16(g_seqObjY, c.argW(0xE));
	c.s8(g_seqObjDepth, c.argB(0xC));
	c.s8(g_seqGiveItem, c.argB(8));
	c.s8(g_seqTakeItem, c.argB(6));
	if (c.argB(0xA) && c.g16(g_action) <= 0x2D) { // g_action
		Args a;
		for (int i = 0; i < 10; i++)
			a.w(0);
		a.p(codeStr(c, 22, 0x720A)); // ""
		a.w(c.g8(g_action)).w(1);
		for (int i = 0; i < 8; i++)
			a.w(0);
		c.callFar(22, 0x0A4F, a); // DefineHotspot
	}
}

// procedure SetHotspotState(idx: Byte; b1: Byte; w: Word; b2, b3: Byte)   (22:941C)
// fills entry idx of the 5-byte table at 7EEF (+2 word, +4/+5/+6 bytes)
// and remembers idx in FC36
void SetHotspotState(Ctx &c) {
	uint8_t idx = c.argB(0xE);
	c.s8(g_hotspotStateIdx, idx);
	uint16_t e = (uint16_t)(0x7EEF + idx * 5);
	c.s16((uint16_t)(e + 2), c.argW(0xA));
	c.s8((uint16_t)(e + 4), c.argB(0xC));
	c.s8((uint16_t)(e + 5), c.argB(8));
	c.s8((uint16_t)(e + 6), c.argB(6));
}

// Mouse cursor sprite (22:39BD, 22:7546): the 32x32 background at linear
// screen offset lin is saved from the back buffer, the cursor sprite
// (G_CURSOR_SPRITE, RLE, 0 + count = skip) is laid over it and the block goes
// out to the screen through the VESA window.
constexpr uint16_t G_CURSOR_SPRITE = 0x7F38, G_VRAM_BAND = 0xFB6C, G_BANK = 0xFB6E, G_WIN_M1 = 0xFB5A;

static void cursorSaveBackground(Ctx &c, uint32_t lin, uint8_t *buf) {
	Machine &m = c.m;
	uint16_t band = (uint16_t)((lin / 64000) << 2);
	c.s16(G_VRAM_BAND, band);
	Ptr src = c.gp((uint16_t)(0xF696 + band));
	uint32_t sBase = m.selBase(src.sel);
	uint16_t si = (uint16_t)(src.off + lin % 64000);
	for (int row = 0, di = 0; row < 32; row++) {
		for (int i = 0; i < 32; i++)
			buf[di++] = m.read8(sBase + (uint16_t)(si + i));
		si = (uint16_t)(si + 640);
		if (si > 0xF9FF) {
			c.s16(G_VRAM_BAND, (uint16_t)(c.g16(G_VRAM_BAND) + 4));
			sBase = m.selBase(c.g16((uint16_t)(0xF698 + c.g16(G_VRAM_BAND))));
			si = (uint16_t)(si - 64000);
		}
	}
}

static void cursorSetSprite(Ctx &c, uint16_t table) {
	c.s16(G_CURSOR_SPRITE, c.g16(table));
	c.s16(G_CURSOR_SPRITE + 2, c.g16((uint16_t)(table + 2)));
	c.s16(g_cursorWidth, 0x20);
	c.s8(g_cursorHeight, 0x20);
	c.s8(g_cursorHotX, 0x10);
	c.s8(g_cursorHotY, 0x10);
	c.s8(g_cursorFrame, 1);
	c.s8(g_cursorLabelDY, 8);
}

static void cursorBlitAndShow(Ctx &c, uint32_t lin, uint8_t *buf) {
	Machine &m = c.m;
	// sprite onto the saved background
	Ptr spr = c.gp(G_CURSOR_SPRITE);
	uint32_t pBase = m.selBase(spr.sel);
	uint16_t sp = spr.off, di = 0;
	uint16_t width = c.g8(g_cursorWidth), skip = (uint16_t)(0x20 - c.g16(g_cursorWidth));
	uint8_t rows = c.g8(g_cursorHeight);
	do {
		uint16_t cx = width;
		do {
			uint8_t b = m.read8(pBase + sp);
			if (b != 0) {
				buf[di & 0x3FF] = b;
				di++;
				sp++;
			} else {
				uint16_t n = (uint8_t)(m.read8(pBase + sp + 1u) - 1); // lodsw: no 16-bit wrap of the high byte; dec al
				sp = (uint16_t)(sp + 2);
				di = (uint16_t)(di + n + 1);
				cx = (uint16_t)(cx - n);
			}
		} while (--cx != 0);
		di = (uint16_t)(di + skip);
	} while (--rows != 0);

	// out to the screen
	uint16_t m1 = c.g16(G_WIN_SIZE_M1);
	c.s16(G_WIN_M1, m1);
	uint16_t off;
	if ((uint16_t)(m1 + 1) == 0) {
		c.s16(G_BANK, (uint16_t)(lin >> 16));
		off = (uint16_t)lin;
	} else {
		c.s16(G_BANK, (uint16_t)(lin / (uint32_t)(m1 + 1)));
		off = (uint16_t)(lin % (uint32_t)(m1 + 1));
	}
	m.setBank(c.g16(G_BANK));
	auto nextBank = [&]() {
		c.s16(G_BANK, (uint16_t)(c.g16(G_BANK) + 0x10000u / c.g16(G_WIN_M1)));
		m.setBank(c.g16(G_BANK));
	};
	Ptr win = c.gp(0xF6AE);
	uint32_t wBase = m.selBase(win.sel);
	uint16_t wd = (uint16_t)(win.off + off);
	int bi = 0;
	for (int row = 0; row < 32; row++) {
		uint16_t cx = 32;
		uint32_t end = (uint32_t)wd + cx;
		if (end > 0xFFFF) {
			uint16_t rest = (uint16_t)end;
			for (uint16_t i = 0; i < (uint16_t)(cx - rest); i++)
				m.write8(wBase + wd++, buf[bi++]);
			cx = rest;
			nextBank();
		}
		for (uint16_t i = 0; i < cx; i++)
			m.write8(wBase + wd++, buf[bi++]);
		if ((uint32_t)wd + 0x260 > 0xFFFF)
			nextBank();
		wd = (uint16_t)(wd + 0x260);
	}
	c.s8(g_cursorVisible, 1); // g_cursorVisible
}

// procedure SetDirectionCursor(dir: Byte; remember: Boolean)   (22:7546,
// "ScrollInventory" in functions.tsv)
// Cursor for the cave overview: dir 0 = plain crosshair, 1.. = direction
// arrows from the table at 7F34. Does nothing while an item cursor is active.
void SetDirectionCursor(Ctx &c) {
	if (c.g8(g_itemCursor))
		return;
	uint8_t dir = c.argB(8);
	if (c.argB(6))
		c.s8(0xFC2C, dir);
	uint8_t buf[0x400];
	c.s8(g_cursorVisible, 0);
	uint32_t lin = (uint32_t)c.g16(g_mouseY) * 640u + c.g16(g_mouseX); // g_mouseY, g_mouseX
	cursorSaveBackground(c, lin, buf);
	if (dir == 0) {
		c.s8(g_itemCursor, 0);
		cursorSetSprite(c, 0xF6C2);
	} else
		cursorSetSprite(c, (uint16_t)(0x7F34 + dir * 4));
	cursorBlitAndShow(c, lin, buf);
}

// procedure OverviewCursor   (22:7769)
// Cave overview (room 5): when the hotspot under the mouse changes, the
// cursor shows the walking direction to the neighbouring cave. Which hotspot
// (0x12..0x17) points where depends on the overview position FC29; hotspot 0
// gets the plain cursor. The original is a long chain of compares; the table
// was derived from it for every (position, hotspot) pair.
void OverviewCursor(Ctx &c) {
	struct Row { uint8_t d12, d13, d14, d15, d16, d17; }; // 0xFF = no change
	static const Row R_42{4, 2, 0xFF, 0xFF, 0xFF, 0xFF}, R_3{4, 2, 4, 2, 0xFF, 0xFF}, R_6{4, 3, 0xFF, 0xFF, 0xFF, 0xFF},
	    R_45{4, 5, 0xFF, 0xFF, 0xFF, 0xFF}, R_452{4, 5, 2, 0xFF, 0xFF, 0xFF}, R_2{2, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF},
	    R_C{4, 2, 3, 0xFF, 0xFF, 0xFF}, R_44{4, 4, 0xFF, 0xFF, 0xFF, 0xFF}, R_1C{4, 2, 4, 2, 5, 5};
	const Row *r = nullptr;
	switch (c.g8(g_overviewPos)) {
	case 0x01: case 0x02: case 0x04: case 0x05: case 0x08: case 0x0A: case 0x0D: case 0x0E:
	case 0x11: case 0x12: case 0x17: case 0x18: case 0x19: case 0x1B: case 0x1F: case 0x21:
	case 0x87: case 0xA2: case 0xA3: case 0xA4: case 0xBF: case 0xDD:
		r = &R_42; break;
	case 0x03: r = &R_3; break;
	case 0x06: r = &R_6; break;
	case 0x07: case 0x0F: case 0x14: case 0x1D: r = &R_45; break;
	case 0x09: case 0x1A: case 0xC0: r = &R_452; break;
	case 0x0B: case 0x24: case 0xA1: case 0xDE: case 0xEB: r = &R_2; break;
	case 0x0C: r = &R_C; break;
	case 0x15: case 0x1E: r = &R_44; break;
	case 0x1C: r = &R_1C; break;
	default: return;
	}
	uint8_t h = c.g8(g_hotspot), dir = 0xFF;
	if (h == 0)
		dir = 0;
	else if (h >= 0x12 && h <= 0x17)
		dir = (&r->d12)[h - 0x12];
	if (dir != 0xFF)
		c.callFar(22, 0x7546, Args().w(dir).w(1)); // SetDirectionCursor
}

// procedure InventoryRefresh   (22:0508; "HotspotsEnable" in functions.tsv)
// Fills the 12 visible inventory slots from the item list, starting at the
// scroll position: the slot object shows the item's sprite, the slot's
// hotspot gets the item's name and verbs.
void InventoryRefresh(Ctx &c) {
	for (int s = 1; s <= inv::VISIBLE; s++) {
		uint8_t id = slotItem(c, s);
		Ptr o = slotObject(c, s);
		c.ww(o, obj::FRAMES + 4, c.g16((uint16_t)(g_itemSprites + id * 4))); // frame 1
		c.ww(o, obj::FRAMES + 6, c.g16((uint16_t)(g_itemSprites + 2 + id * 4)));
		c.ww(o, obj::WIDTH, c.g16(g_slotIconWidth));
		c.wb(o, obj::HEIGHT, c.g8(g_slotIconHeight));
		c.wb(o, obj::FRAME, 1);
		c.wb(o, obj::ACTIVE, 1);
		c.wb(o, obj::MASKED, id == item::NONE ? 0 : 1);
		c.ww(o, obj::HOTSPOT_ID, c.g16((uint16_t)(g_itemHotspotIds + id * 2)));
		Ptr info = hotspotInfo(c, inv::HOTSPOT_SLOT1 + s - 1);
		Ptr it = itemRec(c, id);
		uint8_t len = std::min<uint8_t>(c.rb(it, item::NAME), hsinfo::NAME_LEN); // name := item name
		c.wb(info, hsinfo::NAME, len);
		for (int k = 1; k <= len; k++)
			c.wb(info, hsinfo::NAME + k, c.rb(it, item::NAME + k));
		for (int k = 0; k < 5; k++) {
			c.wb(info, hsinfo::VERBS + k, c.rb(it, item::VERBS + k));
			c.wb(info, hsinfo::VERB_ARGS + k, c.rb(it, item::VERB_ARGS + k));
			verbIconClass(c, (uint8_t)(k + 1), info, c.rb(info, hsinfo::VERBS + k));
		}
	}
}

// procedure DefineGlobalHotspots   (22:0C11)
// The hotspots and objects present in every room: the global menu strip,
// the 12 visible inventory slots (their verbs come from the item records),
// game menu, map, the two scroll arrows, and the slot objects.
void DefineGlobalHotspots(Ctx &c) {
	// DefineHotspot(verbs and arguments, name, id, cursor, x1, y1, x2, y2,
	// enabled, walkX, walkY, faceDir)
	auto hotspot = [&](std::initializer_list<uint16_t> verbs, Ptr name, uint8_t id, uint16_t x1, uint16_t y1,
	                   uint16_t x2, uint16_t y2, bool enabled) {
		Args a;
		for (uint16_t w : verbs)
			a.w(w);
		for (size_t k = verbs.size(); k < 10; k++)
			a.w(0);
		a.p(name).w(id).w(1).w(x1).w(y1).w(x2).w(y2).w(enabled).w(0).w(0).w(0);
		c.callFar(22, 0x0A4F, a); // DefineHotspot
	};
	hotspot({}, codeStr(c, 22, 0x0BDA), inv::HOTSPOT_BAR, 0, 0, 0x280, 0x2E, true); // "Globales Menu"
	for (int s = 1; s <= inv::VISIBLE; s++) {
		uint8_t id = slotItem(c, s);
		Ptr it = itemRec(c, id);
		uint16_t x = (uint16_t)(inv::SLOT_X + (s - 1) * inv::SLOT_DX);
		hotspot({c.rb(it, item::VERBS), c.rb(it, item::VERBS + 1), c.rb(it, item::VERBS + 2),
		         c.rb(it, item::VERBS + 3), c.rb(it, item::VERBS + 4)},
		        it, (uint8_t)(inv::HOTSPOT_SLOT1 + s - 1), x, 8, (uint16_t)(x + 0x1F), 0x27, false);
	}
	hotspot({}, codeStr(c, 22, 0x0BE8), inv::HOTSPOT_MENU, 0x13, 0x10, 0x3A, 0x38, false);    // "Hauptmenu"
	hotspot({}, codeStr(c, 22, 0x0BF2), inv::HOTSPOT_MAP, 0x248, 0x0F, 0x26C, 0x37, false);   // "Karte"
	hotspot({}, codeStr(c, 22, 0x0BF8), inv::HOTSPOT_LEFT, 0x4E, 2, 0x60, 0x2A, false);       // "Pfeillinks"
	hotspot({}, codeStr(c, 22, 0x0C03), inv::HOTSPOT_RIGHT, 0x222, 2, 0x230, 0x2A, false);    // "Pfeilrechts"
	// ObjectInit(object, x, y, 0, 0, frame set, 0, 0, 1, mode)
	auto objectInit = [&](uint16_t o, uint16_t x, uint16_t y, uint16_t frameSet) {
		c.callFar(24, 0x3CBB, Args().p(c.ds(o)).w(x).w(y).w(0).w(0).w(frameSet).w(0).w(0).w(1).w(1));
	};
	objectInit(uiObjectOff(UI_ARROW_LEFT), 0x46, 0x0A, 2);
	objectInit(uiObjectOff(UI_ARROW_RIGHT), 0x219, 9, 2);
	for (int s = 1; s <= inv::VISIBLE; s++)
		objectInit(uiObjectOff(1 + s), (uint16_t)(inv::SLOT_X + (s - 1) * inv::SLOT_DX), 8, slotItem(c, s));
	c.callFar(22, 0x0508); // InventoryRefresh
	c.callFar(25, 0x0DCF, Args().p(codeStr(c, 22, 0x0C0F)).p(hotspotInfo(c, 0) + hsinfo::NAME).w(0x1E)); // name of hotspot 0 := " "
	c.s8(g_textFirstObj, (uint8_t)(c.g8(g_numObjects) + 1));
}

// procedure HandleInput   (4:0C4A)
// Nested in RoomLoop (frame link at [bp+6], passed on to VerbMenu). Opens
// the inventory bar when the mouse reaches the top edge, handles clicks on
// its buttons (menu, map, scroll left/right) and right clicks on items.
void HandleInput(Ctx &c) {
	constexpr uint16_t G_HOTSPOT = g_hotspot, G_MOUSE_BUTTON = g_mouseButton, G_SCROLL = g_inventoryScroll;
	constexpr uint16_t G_BAR_OPEN = g_barOpen, G_LEFT_PRESSED = g_leftPressed, G_RIGHT_PRESSED = g_rightPressed;
	constexpr uint16_t G_PRESS_TIME = g_pressTime;
	const uint16_t BTN_LEFT = uiObjectOff(UI_ARROW_LEFT), BTN_RIGHT = uiObjectOff(UI_ARROW_RIGHT);
	auto setArrowFrame = [&](int k, uint8_t f) { c.wb(uiObject(c, k), obj::FRAME, f); };
	uint16_t link = c.argW(6);
	auto setCursorShape = [&](uint16_t cursor, uint16_t remember) { c.callFar(22, 0x39BD, Args().w(cursor).w(remember)); }; // SetCursorShape
	auto uiSprite = [&](uint16_t obj) { c.callFar(24, 0x3B16, Args().p(c.ds(obj)).w(3)); };
	auto textY = [&]() { return (int16_t)c.rw(gameObject(c, c.g8(g_textFirstObj)), obj::Y); };

	if (c.g8(G_BAR_OPEN) == 0 && c.g8(G_HOTSPOT) == inv::HOTSPOT_BAR) {
		// the mouse is in the top strip: open the bar unless the hero or a
		// speech text is up there
		int32_t heroTop = (int32_t)(int16_t)c.g16(g_heroY) - (int32_t)c.g32(g_heroY + 2) / 640;
		if (heroTop <= 0x32)
			return;
		if (c.g8(g_sayTextShown) && textY() < 0x32)
			return;
		if (c.g8(g_room) == room::R05_CAVE_OVERVIEW) { // cave overview
			c.callFar(22, 0x7546, Args().w(0).w(1)); // ScrollInventory
			if (c.g8(G_HERO_WALKING))
				return;
			Args a;
			for (int i = 0; i < 10; i++)
				a.w(0);
			a.p(codeStr(c, 4, 0x0C3C)); // "Globales Menu"
			a.w(1).w(1).w(0).w(0).w(0x280).w(0x28).w(1).w(0).w(0).w(0);
			c.callFar(22, 0x0A4F, a); // DefineHotspot
		}
		cursorHide(c);
		c.s8(G_LEFT_PRESSED, 0);
		c.s8(G_RIGHT_PRESSED, 0);
		for (int i = 4; i <= 0x10; i++) {
			Ptr o = gameObject(c, i);
			c.s8((uint16_t)(g_savedState + i), c.rb(o, obj::LAYER));
			if ((int16_t)c.rw(o, obj::Y) < 0x32)
				c.wb(o, obj::LAYER, 0xFF); // hide objects under the bar
		}
		c.callFar(22, 0x2C39);
		c.callFar(22, 0x2E07, Args().w(0));
		c.s8(g_cursorVisible, 0);
		c.callFar(5, 0x1A82, Args().w(0).w(c.g16(G_VESA_WRITE_WIN))); // VesaSetBank
		Ptr win = c.gp(g_window), back = c.gp(g_backBands);
		for (uint16_t i = 0; i < 0x7800; i += 4)
			c.wd(win, i, c.rd(back, i));
		cursorShow(c);
		c.s8(G_BAR_OPEN, 1);
		c.s8(g_sayLines + 1, 0x1E);
		for (int i = inv::HOTSPOT_SLOT1; i <= inv::HOTSPOT_RIGHT; i++)
			c.s8((uint16_t)(G_HOTSPOTS + i * 15), 1); // enable the bar's hotspots
		c.s8(G_MOUSE_BUTTON, 0xFF);
	}
	if (c.g8(G_BAR_OPEN) == 0)
		return;

	uint8_t h = c.g8(G_HOTSPOT);
	if (h > inv::HOTSPOT_RIGHT) { // left the bar
		if (c.g8(g_sayActive) == 0 || textY() > 0x32)
			c.callFar(22, 0x2CA6); // HideHotspotName
	}
	h = c.g8(G_HOTSPOT);
	if (h >= inv::HOTSPOT_SLOT1 && h < inv::HOTSPOT_SLOT1 + inv::VISIBLE && c.g8(G_MOUSE_BUTTON) == 2) {
		// right click on an inventory item: name and verb menu below the slot
		int slot = h - inv::HOTSPOT_SLOT1 + 1;
		c.setPstr(c.ds(g_hotspotName), c.pstr(itemRec(c, slotItem(c, slot))), item::NAME_LEN);
		c.callFar(24, 0x42A9, Args().p(c.ds(g_hotspotName)).b(0x3F)); // DrawHotspotName
		Ptr so = slotObject(c, slot), menu = gameObject(c, 1);
		c.callFar(24, 0x3DAB, Args().p(menu).w(c.rw(so, obj::X)).w((uint16_t)(c.rw(so, obj::Y) + 0x2E))); // ObjectSetPos
		c.wd(menu, obj::FRAMES, c.rd(menu, obj::POS));
		c.s8(g_hotspotNameShown, 1);
		c.callFar(4, 0x0447, Args().b(c.g8(G_HOTSPOT)).w(link)); // VerbMenu
	}
	h = c.g8(G_HOTSPOT);
	auto menuCursor = [&]() {
		c.s8(g_itemCursor, 0);
		c.s32(g_cursorSprite, c.g32(g_crosshairSprite));
	};
	if (h == 0) {
		setCursorShape(c.g8(g_defaultCursor), 0);
		if (c.g8(g_sayActive) == 0 || textY() > 0x32)
			c.callFar(22, 0x2CA6); // HideHotspotName
	} else if (h == inv::HOTSPOT_MENU) {
		setCursorShape(0, 0);
		if (c.g8(g_room) == room::R05_CAVE_OVERVIEW)
			setCursorShape(0, 0);
		if (c.g8(G_MOUSE_BUTTON) == 1) {
			menuCursor();
			c.callFar(6, 0x3D29); // GameMenu
		}
	} else if (h == inv::HOTSPOT_MAP) {
		setCursorShape(0, 0);
		if (c.g8(G_MOUSE_BUTTON) == 1 && c.g8(g_flags + flag::HAS_CAVE_MAP)) {
			menuCursor();
			c.callFar(5, 0x0C3C); // MapScreen
		}
	} else if (h == inv::HOTSPOT_LEFT) {
		setCursorShape(0, 0);
		if (c.g8(G_MOUSE_BUTTON) == 1) {
			setArrowFrame(UI_ARROW_LEFT, 1); // pressed
			uiSprite(BTN_LEFT);
			if (c.g8(G_RIGHT_PRESSED)) {
				setArrowFrame(UI_ARROW_RIGHT, 2);
				uiSprite(BTN_RIGHT);
				c.s8(G_RIGHT_PRESSED, 0);
			}
			c.s8(G_PRESS_TIME, 4);
			c.s8(G_LEFT_PRESSED, 1);
			if (c.g8(G_SCROLL) > 1) {
				c.s8(G_SCROLL, (uint8_t)(c.g8(G_SCROLL) - 1));
				InventoryRefresh(c);
				c.callFar(22, 0x2E07, Args().w(1));
			}
		}
	} else if (h == inv::HOTSPOT_RIGHT) {
		setCursorShape(0, 0);
		if (c.g8(G_MOUSE_BUTTON) == 1) {
			setArrowFrame(UI_ARROW_RIGHT, 1);
			uiSprite(BTN_RIGHT);
			if (c.g8(G_LEFT_PRESSED)) {
				setArrowFrame(UI_ARROW_RIGHT, 2); // (sic) the original releases the right arrow here
				uiSprite(BTN_RIGHT);
				c.s8(G_LEFT_PRESSED, 0);
			}
			c.s8(G_PRESS_TIME, 5);
			c.s8(G_RIGHT_PRESSED, 1);
			if (slotItem(c, inv::VISIBLE + 1) != item::NONE) {
				c.s8(G_SCROLL, (uint8_t)(c.g8(G_SCROLL) + 1));
				InventoryRefresh(c);
				c.callFar(22, 0x2E07, Args().w(1));
			}
		}
	} else {
		setCursorShape(c.g8(g_defaultCursor), 0);
	}
	// release the pressed scroll button after a few frames
	if (c.g8(G_LEFT_PRESSED) || c.g8(G_RIGHT_PRESSED))
		c.s8(G_PRESS_TIME, (uint8_t)(c.g8(G_PRESS_TIME) - 1));
	if (c.g8(G_LEFT_PRESSED) && c.g8(G_PRESS_TIME) == 0) {
		setArrowFrame(UI_ARROW_LEFT, 2);
		uiSprite(BTN_LEFT);
		c.s8(G_LEFT_PRESSED, 0);
	}
	if (c.g8(G_RIGHT_PRESSED) && c.g8(G_PRESS_TIME) == 0) {
		setArrowFrame(UI_ARROW_RIGHT, 2);
		uiSprite(BTN_RIGHT);
		c.s8(G_RIGHT_PRESSED, 0);
	}
}

// function IsWalkable(x, y: Integer): Boolean   (22:1F97, nested in WalkTo)
// mask byte >= 0x80: the hero may stand there
bool isWalkable(Ctx &c, uint16_t x, uint16_t y) {
	uint32_t lin = (uint32_t)y * 640 + x;
	uint16_t band = (uint16_t)((lin / 64000) << 2);
	Ptr p = c.gp((uint16_t)(0xF686 + band));
	p.off = (uint16_t)(p.off + lin % 64000);
	return c.rb(p, 0) >= 0x80;
}

// function LineOfSight(x1, y1, x2, y2: Integer; var dist: Word): Boolean   (22:1838)
// Walks the straight line between two points through the walk mask; dist
// receives the rounded length. The line is sampled along its longer axis.
void LineOfSight(Ctx &c) {
	int16_t x1 = (int16_t)c.argW(0x10), y1 = (int16_t)c.argW(0xE);
	int16_t x2 = (int16_t)c.argW(0xC), y2 = (int16_t)c.argW(0xA);
	Ptr dist = c.argP(6);
	auto ret = [&](bool v) { c.retB(v ? 1 : 0); };
	c.ww(dist, 0, 0);
	int32_t ddx = (int32_t)x2 - x1, ddy = (int32_t)y2 - y1;
	int32_t sq = (int32_t)((uint32_t)(ddy * ddy) + (uint32_t)(ddx * ddx));
	c.ww(dist, 0, (uint16_t)realRound(c, realSqrt(c, realFromLong(c, sq))));
	int16_t dx = (int16_t)(x2 - x1), dy = (int16_t)(y2 - y1);
	Real48 m{};
	if (dx != 0)
		m = realDiv(c, realFromLong(c, dy), realFromLong(c, dx));
	auto walk = [&](int16_t x, int16_t y) { return isWalkable(c, (uint16_t)x, (uint16_t)y); };
	int16_t adx = dx < 0 ? (int16_t)-dx : dx, ady = dy < 0 ? (int16_t)-dy : dy;
	if (adx > ady) {
		// y as a function of x
		Real48 y;
		int16_t from, to;
		if (x2 < x1) {
			y = realFromLong(c, y2);
			from = x2, to = x1;
		} else {
			y = realAdd(c, realFromLong(c, y2), realMul(c, realFromLong(c, (int16_t)(x1 - x2)), m));
			from = x1, to = x2;
		}
		for (int32_t i = from; i <= to; i++) {
			if (!walk((int16_t)i, (int16_t)realRound(c, y)))
				return ret(false);
			y = realAdd(c, y, m);
		}
	} else {
		// x as a function of y
		Real48 b = realSub(c, realMul(c, realFromLong(c, x2), m), realFromLong(c, y2));
		int16_t from = y2 < y1 ? y2 : y1, to = y2 < y1 ? y1 : y2;
		for (int32_t i = from; i <= to; i++) {
			bool ok;
			if (realCmp(c, m, Real48{}) == 0)
				ok = walk(x1, (int16_t)i);
			else
				ok = walk((int16_t)realRound(c, realDiv(c, realAdd(c, realFromLong(c, (int16_t)i), b), m)), (int16_t)i);
			if (!ok)
				return ret(false);
		}
	}
	ret(true);
}

// procedure PathSearch(node: Byte; cost: Word; path: TPath; visited: TVisited)
// (22:1D97, nested in FindPath; inline assembler)
// Depth-first search over the waypoint distance matrix for the cheapest
// path to the target waypoint. Path and visited set are value parameters;
// path[0] is the next free index. The best path goes to DS:C102.
void pathSearch(Ctx &c, uint8_t node, uint16_t cost, const uint8_t *pathIn, const uint8_t *visIn) {
	constexpr uint16_t G_BEST = 0x015E, G_TARGET = 0x015C, G_SCRATCH = 0x0164, G_MATRIX = 0xDDA0;
	uint8_t path[256] = {}, vis[256] = {};
	memcpy(path, pathIn, 22);
	memcpy(vis, visIn, 20);
	c.s16(0x017E, G_SCRATCH);
	c.s16(0x017A, G_MATRIX);
	c.s16(g_palIndex, 0xC102);
	uint8_t n = 0;
	do {
		n++;
		if (n == node || vis[(uint8_t)(n - 1)])
			continue;
		uint16_t idx = (uint16_t)(0x28 * node - 0x28 + (uint8_t)((n - 1) << 1));
		uint16_t d = c.g16((uint16_t)(G_MATRIX + idx));
		if (d == 0)
			continue;
		if (n == c.g8(G_TARGET)) {
			cost = (uint16_t)(cost + d);
			vis[(uint8_t)(n - 1)] = 1;
			path[path[0]] = n;
			if (cost < c.g16(G_BEST)) {
				c.s16(G_BEST, cost);
				for (int i = 0; i < 22; i++)
					c.s8((uint16_t)(0xC102 + i), path[i]);
			}
			return;
		}
		uint16_t t = (uint16_t)(d + cost);
		if (t >= c.g16(G_BEST))
			continue;
		c.s16(0x0162, t);
		vis[(uint8_t)(n - 1)] = 1;
		uint8_t scr[256] = {};
		memcpy(scr, path, 22);
		uint8_t len = scr[0];
		scr[0] = (uint8_t)(len + 1);
		scr[len] = n;
		for (int i = 0; i < 22; i++)
			c.s8((uint16_t)(G_SCRATCH + i), scr[i]);
		pathSearch(c, n, t, scr, vis);
	} while (n != c.g8(G_NUM_WAYPOINTS));
}

void PathSearch(Ctx &c) {
	uint8_t path[22], vis[20];
	Ptr pp = c.argP(0xA), vp = c.argP(6);
	for (int i = 0; i < 22; i++)
		path[i] = c.rb(pp, i);
	for (int i = 0; i < 20; i++)
		vis[i] = c.rb(vp, i);
	pathSearch(c, c.argB(0x10), c.argW(0xE), path, vis);
}

// distance between waypoints a and b into the matrix at DS:DD76 (20x20
// words, 0 = no line of sight), mirrored to [b][a]
void linkWaypoints(Ctx &c, uint8_t a, uint8_t b) {
	uint16_t ab = (uint16_t)(0xDD76 + a * 0x28 + b * 2), ba = (uint16_t)(0xDD76 + b * 0x28 + a * 2);
	uint8_t ok = (uint8_t)c.callFar(22, 0x1838, // LineOfSight
	                                Args().w(c.g16((uint16_t)(0xE10C + a * 4))).w(c.g16((uint16_t)(0xE10E + a * 4)))
	                                    .w(c.g16((uint16_t)(0xE10C + b * 4))).w(c.g16((uint16_t)(0xE10E + b * 4)))
	                                    .p(c.ds(ab)));
	if (!ok)
		c.s16(ab, 0);
	c.s16(ba, c.g16(ab));
}

// procedure BuildWaypointGraph   (22:1BC6)
// links the room's fixed waypoints (3..n) with each other
void BuildWaypointGraph(Ctx &c) {
	uint8_t n = c.g8(G_NUM_WAYPOINTS);
	for (uint8_t a = 3; a <= n && a >= 3; a++) {
		uint8_t m = c.g8(G_NUM_WAYPOINTS);
		for (uint8_t b = a; b <= m && b >= a; b++)
			linkWaypoints(c, a, b);
	}
}

// procedure LinkStartEnd   (22:1CBB)
// links waypoint 1 (hero) and 2 (target) with every waypoint
void LinkStartEnd(Ctx &c) {
	for (uint8_t a = 1; a <= 2; a++) {
		uint8_t n = c.g8(G_NUM_WAYPOINTS);
		for (uint8_t b = 1; b <= n && b != 0; b++)
			linkWaypoints(c, a, b);
	}
}

// procedure FindPath   (22:1EF8, nested in WalkTo)
// cheapest route from waypoint 1 (start) to waypoint 2 (target)
void FindPath(Ctx &c) {
	c.s8(g_target, 2);
	c.s8(g_target + 1, 1);
	c.s16(g_best, 0xFFFF);
	c.s8(g_path, 2);
	c.s8(g_path + 1, 1);
	for (int i = 2; i <= 0x15; i++)
		c.s8((uint16_t)(0xC102 + i), 0);
	c.s16(0x0160, 0);
	c.s16(0x0194, 0);
	for (int i = 1; i <= 0x14; i++)
		c.s8((uint16_t)(0x017F + i), 0);
	c.s8(0x0180, 1);
	uint8_t direct = (uint8_t)c.callFar(22, 0x1838, // LineOfSight
	                                    Args().w(c.g16(g_pathStart)).w(c.g16(0xE112)).w(c.g16(g_pathEnd))
	                                        .w(c.g16(0xE116)).p(c.ds(0x0160)));
	if (direct) {
		c.s8(g_path, 3);
		c.s8(g_path + 2, 2);
		return;
	}
	uint8_t path[22], vis[20];
	for (int i = 0; i < 22; i++)
		path[i] = c.g8((uint16_t)(0xC102 + i));
	for (int i = 0; i < 20; i++)
		vis[i] = c.g8((uint16_t)(0x0180 + i));
	pathSearch(c, c.g8(g_target + 1), c.g16(0x0160), path, vis);
}

// procedure WalkTo   (22:1FCE)
// After a click: find a walkable target near the mouse (or the hotspot's
// walk position), plan the path and start walking.
void WalkTo(Ctx &c) {
	constexpr uint16_t G_MOUSE_BUTTON = 0xFBF9, G_HOTSPOT = 0xFBF6;
	uint8_t mb = c.g8(G_MOUSE_BUTTON);
	if (mb != 1 && mb != 2)
		return;
	if (mb == 1)
		c.s8(G_MOUSE_BUTTON, 0xFF);
	int16_t x, y;
	if (c.g8(g_autoWalkPending)) {
		x = (int16_t)c.g16(G_MOUSE_X);
		y = (int16_t)c.g16(G_MOUSE_Y);
	} else {
		x = (int16_t)(c.g8(g_cursorHotX) + c.g16(G_MOUSE_X));
		y = (int16_t)(c.g8(g_cursorHotY) + c.g16(G_MOUSE_Y));
	}
	auto walk = [&](int16_t px, int16_t py) { return isWalkable(c, (uint16_t)px, (uint16_t)py); };
	if (!walk(x, y) && y < 400 && y > 0) {
		// nearest walkable point straight above or below
		int16_t up = 1, dn = 1;
		while (!walk(x, (int16_t)(y - up)) && y > up)
			up++;
		while (!walk(x, (int16_t)(y + dn)) && (int16_t)(y + dn) < 400)
			dn++;
		bool okUp = walk(x, (int16_t)(y - up)), okDn = walk(x, (int16_t)(y + dn));
		if (okUp && okDn)
			y = up < dn ? (int16_t)(y - up) : (int16_t)(y + dn);
		else if (okUp)
			y = (int16_t)(y - up);
		else if (okDn)
			y = (int16_t)(y + dn);
	}
	uint8_t h = c.g8(G_HOTSPOT);
	if (!(walk(x, y) && y > 0 && y < 400) && h == 0)
		return;
	c.s16(G_FROM_X, c.g16(G_HERO_X));
	c.s16(G_FROM_Y, c.g16(G_HERO_Y));
	if (h == 0) {
		c.s16(G_TO_X, (uint16_t)x);
		c.s16(G_TO_Y, (uint16_t)y);
		c.s8(g_heroWalking + 1, 0);
		c.callFar(22, 0x3068); // ClearStatusLine
	} else {
		uint16_t hs = (uint16_t)(G_HOTSPOTS + h * 15);
		if (c.g8((uint16_t)(hs + 1)) == 2 && c.g16(g_verb) == verb::EXAMINE) { // g_verb
			c.s8(g_arriveFrame, (uint8_t)(c.g8(G_DIR) + 0x11));
			return;
		}
		if (c.g16((uint16_t)(hs + 0xA)))
			c.s16(G_TO_X, c.g16((uint16_t)(hs + 0xA)));
		if (c.g16((uint16_t)(hs + 0xC)))
			c.s16(G_TO_Y, c.g16((uint16_t)(hs + 0xC)));
		c.s8(g_arriveFrame, c.g8((uint16_t)(hs + 0xE)));
		c.s8(g_arriveFrame + 1, h);
		c.s8(g_heroWalking + 1, 1);
		if (h != c.g8(g_selectedHotspot) && c.g8(g_useState) == 0) // g_selectedHotspot, g_useState
			c.callFar(22, 0x3068); // ClearStatusLine
	}
	if (!walk((int16_t)c.g16(G_FROM_X), (int16_t)c.g16(G_FROM_Y)) ||
	    !walk((int16_t)c.g16(G_TO_X), (int16_t)c.g16(G_TO_Y)))
		return;
	c.s16(g_pathStart, c.g16(G_FROM_X));
	c.s16(0xE112, c.g16(G_FROM_Y));
	c.s16(g_pathEnd, c.g16(G_TO_X));
	c.s16(0xE116, c.g16(G_TO_Y));
	uint8_t direct = (uint8_t)c.callFar(22, 0x1838, // LineOfSight
	                                    Args().w(c.g16(G_FROM_X)).w(c.g16(G_FROM_Y)).w(c.g16(G_TO_X))
	                                        .w(c.g16(G_TO_Y)).p(c.ds(0x017A)));
	if (direct) {
		c.s8(g_path, 3); // path: start, end
		c.s8(g_path + 1, 1);
		c.s8(g_path + 2, 2);
	} else {
		LinkStartEnd(c);
		FindPath(c);
	}
	c.wb(c.ds(HERO), 1, 1);
	c.s8(G_HERO_WALKING, 1);
	c.s8(G_PATH_POS, 1);
	uint8_t wp = c.g8(g_path + 2);
	c.s8(G_WAYPOINT, wp);
	c.s16(G_TO_X, c.g16((uint16_t)(0xE10C + wp * 4)));
	c.s16(G_TO_Y, c.g16((uint16_t)(0xE10E + wp * 4)));
	chooseDirection(c);
}

// RegisterHeroSprites: sprite set (DS offset), resource ref high/low word,
// first frame slot (as pushed, sign-extended) for every SpriteSetLoad call
const uint16_t kHeroSpritesMask[][4] = {
	{0x2BCE, 0x139, 0x9E95, 0x0}, {0x2BCE, 0x139, 0xD73D, 0x4}, {0x2BCE, 0x13A, 0x1211, 0x8},
	{0x2BCE, 0x13A, 0x4C94, 0xC}, {0x2BCE, 0x13A, 0x88A0, 0x10}, {0x2BCE, 0x13A, 0x96C9, 0x11},
	{0x2BCE, 0x13A, 0xD92D, 0x15}, {0x2BCE, 0x13B, 0x19F9, 0x19}, {0x2BCE, 0x13B, 0x5B5F, 0x1D},
	{0x2BCE, 0x13B, 0x9D55, 0x21}, {0x2BCE, 0x13B, 0xAF50, 0x22}, {0x2BCE, 0x13B, 0xF447, 0x26},
	{0x2BCE, 0x13C, 0x3951, 0x2A}, {0x2BCE, 0x13C, 0x7EA9, 0x2E}, {0x2BCE, 0x13C, 0xC47B, 0x32},
	{0x2BCE, 0x13C, 0xD6AB, 0x33}, {0x2BCE, 0x13D, 0x190F, 0x37}, {0x2BCE, 0x13D, 0x59DB, 0x3B},
	{0x2BCE, 0x13D, 0x9B41, 0x3F}, {0x2BCE, 0x13D, 0xDD37, 0x43}, {0x2BCE, 0x13D, 0xEF32, 0x44},
	{0x2BCE, 0x13E, 0x27DA, 0x48}, {0x2BCE, 0x13E, 0x62AE, 0x4C}, {0x2BCE, 0x13E, 0x9D31, 0x50},
	{0x2BCE, 0x13E, 0xD93D, 0x54}, {0x2BCE, 0x13E, 0xE766, 0x55}, {0x2BCE, 0x13F, 0x2544, 0x59},
	{0x2BCE, 0x13F, 0x5F17, 0x5D}, {0x2BCE, 0x13F, 0x9AD0, 0x61}, {0x2BCE, 0x13F, 0xD772, 0x65},
	{0x2BCE, 0x137, 0x7654, 0x66}, {0x2BCE, 0x137, 0xBB99, 0x6A}, {0x2BCE, 0x138, 0x016C, 0x6E},
	{0x2BCE, 0x138, 0x46D9, 0x72}, {0x2BCE, 0x138, 0x8AE3, 0x76}, {0x2BCE, 0x13F, 0xE91A, 0x77},
	{0x2BCE, 0x140, 0x26F8, 0x7B}, {0x2BCE, 0x140, 0x60CB, 0x7F}, {0x2BCE, 0x140, 0x9C84, 0xFF83},
	{0x2BCE, 0x140, 0xD926, 0xFF87}, {0x2F45, 0x436, 0x64E5, 0x0}, {0x2F45, 0x436, 0x8921, 0x4},
	{0x2F45, 0x436, 0xAEC5, 0x8}, {0x2F45, 0x436, 0xD402, 0xC}, {0x2F45, 0x436, 0xFA29, 0x10},
	{0x2F45, 0x437, 0x030F, 0x11}, {0x2F45, 0x437, 0x2CDD, 0x15}, {0x2F45, 0x437, 0x55E4, 0x19},
	{0x2F45, 0x437, 0x7ECB, 0x1D}, {0x2F45, 0x437, 0xA7DF, 0x21}, {0x2F45, 0x437, 0xB302, 0x22},
	{0x2F45, 0x437, 0xDE09, 0x26}, {0x2F45, 0x438, 0x096D, 0x2A}, {0x2F45, 0x438, 0x34A2, 0x2E},
	{0x2F45, 0x438, 0x608F, 0x32}, {0x2F45, 0x438, 0x6C19, 0x33}, {0x2F45, 0x438, 0x95E7, 0x37},
	{0x2F45, 0x438, 0xBEEE, 0x3B}, {0x2F45, 0x438, 0xE7D5, 0x3F}, {0x2F45, 0x439, 0x10E9, 0x43},
	{0x2F45, 0x439, 0x1C0C, 0x44}, {0x2F45, 0x439, 0x4048, 0x48}, {0x2F45, 0x439, 0x65CF, 0x4C},
	{0x2F45, 0x439, 0x8B0C, 0x50}, {0x2F45, 0x439, 0xB133, 0x54}, {0x2F45, 0x439, 0xBA19, 0x55},
	{0x2F45, 0x439, 0xE0FE, 0x59}, {0x2F45, 0x43A, 0x055A, 0x5D}, {0x2F45, 0x43A, 0x2AF3, 0x61},
	{0x2F45, 0x43A, 0x5138, 0x65}, {0x2F45, 0x430, 0x14A0, 0x66}, {0x2F45, 0x430, 0x3FDD, 0x6A},
	{0x2F45, 0x430, 0x6BD2, 0x6E}, {0x2F45, 0x430, 0x9723, 0x72}, {0x2F45, 0x430, 0xC1A9, 0x76},
	{0x2F45, 0x43A, 0x5C46, 0x77}, {0x2F45, 0x43A, 0x832B, 0x7B}, {0x2F45, 0x43A, 0xA787, 0x7F},
	{0x2F45, 0x43A, 0xCD20, 0xFF83}, {0x2F45, 0x43A, 0xF365, 0xFF87}, {0x32BC, 0x431, 0x6F45, 0x0},
	{0x32BC, 0x431, 0x83F5, 0x4}, {0x32BC, 0x431, 0x9972, 0x8}, {0x32BC, 0x431, 0xAE96, 0xC},
	{0x32BC, 0x431, 0xC44A, 0x10}, {0x32BC, 0x431, 0xC95F, 0x11}, {0x32BC, 0x431, 0xE0BA, 0x15},
	{0x32BC, 0x431, 0xF7B0, 0x19}, {0x32BC, 0x432, 0x0E8F, 0x1D}, {0x32BC, 0x432, 0x25C7, 0x21},
	{0x32BC, 0x432, 0x2C0E, 0x22}, {0x32BC, 0x432, 0x43B1, 0x26}, {0x32BC, 0x432, 0x5BE6, 0x2A},
	{0x32BC, 0x432, 0x740B, 0x2E}, {0x32BC, 0x432, 0x8C92, 0x32}, {0x32BC, 0x432, 0x9311, 0x33},
	{0x32BC, 0x432, 0xAA6C, 0x37}, {0x32BC, 0x432, 0xC162, 0x3B}, {0x32BC, 0x432, 0xD841, 0x3F},
	{0x32BC, 0x432, 0xEF79, 0x43}, {0x32BC, 0x432, 0xF5C0, 0x44}, {0x32BC, 0x433, 0x0A70, 0x48},
	{0x32BC, 0x433, 0x1FED, 0x4C}, {0x32BC, 0x433, 0x3511, 0x50}, {0x32BC, 0x433, 0x4AC5, 0x54},
	{0x32BC, 0x433, 0x4FDA, 0x55}, {0x32BC, 0x433, 0x65E5, 0x59}, {0x32BC, 0x433, 0x7A96, 0x5D},
	{0x32BC, 0x433, 0x9017, 0x61}, {0x32BC, 0x433, 0xA5BF, 0x65}, {0x32BC, 0x433, 0xABF2, 0x66},
	{0x32BC, 0x433, 0xC3C5, 0x6A}, {0x32BC, 0x433, 0xDC48, 0x6E}, {0x32BC, 0x433, 0xF491, 0x72},
	{0x32BC, 0x434, 0x0C1B, 0x76}, {0x32BC, 0x434, 0x129A, 0x77}, {0x32BC, 0x434, 0x28A5, 0x7B},
	{0x32BC, 0x434, 0x3D56, 0x7F}, {0x32BC, 0x434, 0x52D7, 0xFF83}, {0x32BC, 0x434, 0x687F, 0xFF87},
	{0x3633, 0x434, 0x6EB2, 0x0}, {0x3633, 0x434, 0x78EE, 0x4}, {0x3633, 0x434, 0x8376, 0x8},
	{0x3633, 0x434, 0x8DCC, 0xC}, {0x3633, 0x434, 0x9877, 0x10}, {0x3633, 0x434, 0x9B03, 0x11},
	{0x3633, 0x434, 0xA63F, 0x15}, {0x3633, 0x434, 0xB14C, 0x19}, {0x3633, 0x434, 0xBC2C, 0x1D},
	{0x3633, 0x434, 0xC729, 0x21}, {0x3633, 0x434, 0xCA33, 0x22}, {0x3633, 0x434, 0xD52D, 0x26},
	{0x3633, 0x434, 0xE072, 0x2A}, {0x3633, 0x434, 0xEBC9, 0x2E}, {0x3633, 0x434, 0xF6D3, 0x32},
	{0x3633, 0x434, 0xF9E7, 0x33}, {0x3633, 0x435, 0x0523, 0x37}, {0x3633, 0x435, 0x1030, 0x3B},
	{0x3633, 0x435, 0x1B10, 0x3F}, {0x3633, 0x435, 0x260D, 0x43}, {0x3633, 0x435, 0x2917, 0x44},
	{0x3633, 0x435, 0x3353, 0x48}, {0x3633, 0x435, 0x3DDB, 0x4C}, {0x3633, 0x435, 0x4831, 0x50},
	{0x3633, 0x435, 0x52DC, 0x54}, {0x3633, 0x435, 0x5568, 0x55}, {0x3633, 0x435, 0x6021, 0x59},
	{0x3633, 0x435, 0x6A53, 0x5D}, {0x3633, 0x435, 0x74C5, 0x61}, {0x3633, 0x435, 0x7F58, 0x65},
	{0x3633, 0x435, 0x824C, 0x66}, {0x3633, 0x435, 0x8D6A, 0x6A}, {0x3633, 0x435, 0x98E4, 0x6E},
	{0x3633, 0x435, 0xA43F, 0x72}, {0x3633, 0x435, 0xAF5E, 0x76}, {0x3633, 0x435, 0xB272, 0x77},
	{0x3633, 0x435, 0xBD2B, 0x7B}, {0x3633, 0x435, 0xC75D, 0x7F}, {0x3633, 0x435, 0xD1CF, 0xFF83},
	{0x3633, 0x435, 0xDC62, 0xFF87},
};
const uint16_t kHeroSpritesPlain[][4] = {
	{0x2BCE, 0x131, 0x2D00, 0x0}, {0x2BCE, 0x131, 0x6590, 0x4}, {0x2BCE, 0x131, 0xA04C, 0x8},
	{0x2BCE, 0x131, 0xDAB7, 0xC}, {0x2BCE, 0x132, 0x16AB, 0x10}, {0x2BCE, 0x132, 0x24CE, 0x11},
	{0x2BCE, 0x132, 0x6735, 0x15}, {0x2BCE, 0x132, 0xA801, 0x19}, {0x2BCE, 0x132, 0xE967, 0x1D},
	{0x2BCE, 0x133, 0x2B5D, 0x21}, {0x2BCE, 0x133, 0x3D58, 0x22}, {0x2BCE, 0x133, 0x824F, 0x26},
	{0x2BCE, 0x133, 0xC759, 0x2A}, {0x2BCE, 0x134, 0x0CB1, 0x2E}, {0x2BCE, 0x134, 0x5283, 0x32},
	{0x2BCE, 0x134, 0x64BF, 0x33}, {0x2BCE, 0x134, 0xA726, 0x37}, {0x2BCE, 0x134, 0xE7F2, 0x3B},
	{0x2BCE, 0x135, 0x2958, 0x3F}, {0x2BCE, 0x135, 0x6B4E, 0x43}, {0x2BCE, 0x135, 0x7D49, 0x44},
	{0x2BCE, 0x135, 0xB5D9, 0x48}, {0x2BCE, 0x135, 0xF095, 0x4C}, {0x2BCE, 0x136, 0x2B00, 0x50},
	{0x2BCE, 0x136, 0x66F4, 0x54}, {0x2BCE, 0x136, 0x7517, 0x55}, {0x2BCE, 0x136, 0xB2D9, 0x59},
	{0x2BCE, 0x136, 0xEC90, 0x5D}, {0x2BCE, 0x137, 0x282D, 0x61}, {0x2BCE, 0x137, 0x64B3, 0x65},
	{0x2BCE, 0x137, 0x7654, 0x66}, {0x2BCE, 0x137, 0xBB99, 0x6A}, {0x2BCE, 0x138, 0x016C, 0x6E},
	{0x2BCE, 0x138, 0x46D9, 0x72}, {0x2BCE, 0x138, 0x8AE3, 0x76}, {0x2BCE, 0x138, 0x9D58, 0x77},
	{0x2BCE, 0x138, 0xDB1A, 0x7B}, {0x2BCE, 0x139, 0x14D1, 0x7F}, {0x2BCE, 0x139, 0x506E, 0xFF83},
	{0x2BCE, 0x139, 0x8CF4, 0xFF87}, {0x2F45, 0x42C, 0x1D80, 0x0}, {0x2F45, 0x42C, 0x41B4, 0x4},
	{0x2F45, 0x42C, 0x6750, 0x8}, {0x2F45, 0x42C, 0x8C86, 0xC}, {0x2F45, 0x42C, 0xB2A5, 0x10},
	{0x2F45, 0x42C, 0xBB88, 0x11}, {0x2F45, 0x42C, 0xE556, 0x15}, {0x2F45, 0x42D, 0x0E5D, 0x19},
	{0x2F45, 0x42D, 0x3744, 0x1D}, {0x2F45, 0x42D, 0x6058, 0x21}, {0x2F45, 0x42D, 0x6B7B, 0x22},
	{0x2F45, 0x42D, 0x9682, 0x26}, {0x2F45, 0x42D, 0xC1E6, 0x2A}, {0x2F45, 0x42D, 0xED1B, 0x2E},
	{0x2F45, 0x42E, 0x1908, 0x32}, {0x2F45, 0x42E, 0x2493, 0x33}, {0x2F45, 0x42E, 0x4E61, 0x37},
	{0x2F45, 0x42E, 0x7768, 0x3B}, {0x2F45, 0x42E, 0xA04F, 0x3F}, {0x2F45, 0x42E, 0xC963, 0x43},
	{0x2F45, 0x42E, 0xD486, 0x44}, {0x2F45, 0x42E, 0xF8BA, 0x48}, {0x2F45, 0x42F, 0x1E39, 0x4C},
	{0x2F45, 0x42F, 0x436F, 0x50}, {0x2F45, 0x42F, 0x698E, 0x54}, {0x2F45, 0x42F, 0x7271, 0x55},
	{0x2F45, 0x42F, 0x9956, 0x59}, {0x2F45, 0x42F, 0xBDB2, 0x5D}, {0x2F45, 0x42F, 0xE34B, 0x61},
	{0x2F45, 0x430, 0x0990, 0x65}, {0x2F45, 0x430, 0x14A0, 0x66}, {0x2F45, 0x430, 0x3FDD, 0x6A},
	{0x2F45, 0x430, 0x6BD2, 0x6E}, {0x2F45, 0x430, 0x9723, 0x72}, {0x2F45, 0x430, 0xC1A9, 0x76},
	{0x2F45, 0x430, 0xCD16, 0x77}, {0x2F45, 0x430, 0xF3FB, 0x7B}, {0x2F45, 0x431, 0x1857, 0x7F},
	{0x2F45, 0x431, 0x3DF0, 0xFF83}, {0x2F45, 0x431, 0x6435, 0xFF87}, {0x32BC, 0x431, 0x6F45, 0x0},
	{0x32BC, 0x431, 0x83F5, 0x4}, {0x32BC, 0x431, 0x9972, 0x8}, {0x32BC, 0x431, 0xAE96, 0xC},
	{0x32BC, 0x431, 0xC44A, 0x10}, {0x32BC, 0x431, 0xC95F, 0x11}, {0x32BC, 0x431, 0xE0BA, 0x15},
	{0x32BC, 0x431, 0xF7B0, 0x19}, {0x32BC, 0x432, 0x0E8F, 0x1D}, {0x32BC, 0x432, 0x25C7, 0x21},
	{0x32BC, 0x432, 0x2C0E, 0x22}, {0x32BC, 0x432, 0x43B1, 0x26}, {0x32BC, 0x432, 0x5BE6, 0x2A},
	{0x32BC, 0x432, 0x740B, 0x2E}, {0x32BC, 0x432, 0x8C92, 0x32}, {0x32BC, 0x432, 0x9311, 0x33},
	{0x32BC, 0x432, 0xAA6C, 0x37}, {0x32BC, 0x432, 0xC162, 0x3B}, {0x32BC, 0x432, 0xD841, 0x3F},
	{0x32BC, 0x432, 0xEF79, 0x43}, {0x32BC, 0x432, 0xF5C0, 0x44}, {0x32BC, 0x433, 0x0A70, 0x48},
	{0x32BC, 0x433, 0x1FED, 0x4C}, {0x32BC, 0x433, 0x3511, 0x50}, {0x32BC, 0x433, 0x4AC5, 0x54},
	{0x32BC, 0x433, 0x4FDA, 0x55}, {0x32BC, 0x433, 0x65E5, 0x59}, {0x32BC, 0x433, 0x7A96, 0x5D},
	{0x32BC, 0x433, 0x9017, 0x61}, {0x32BC, 0x433, 0xA5BF, 0x65}, {0x32BC, 0x433, 0xABF2, 0x66},
	{0x32BC, 0x433, 0xC3C5, 0x6A}, {0x32BC, 0x433, 0xDC48, 0x6E}, {0x32BC, 0x433, 0xF491, 0x72},
	{0x32BC, 0x434, 0x0C1B, 0x76}, {0x32BC, 0x434, 0x129A, 0x77}, {0x32BC, 0x434, 0x28A5, 0x7B},
	{0x32BC, 0x434, 0x3D56, 0x7F}, {0x32BC, 0x434, 0x52D7, 0xFF83}, {0x32BC, 0x434, 0x687F, 0xFF87},
	{0x3633, 0x434, 0x6EB2, 0x0}, {0x3633, 0x434, 0x78EE, 0x4}, {0x3633, 0x434, 0x8376, 0x8},
	{0x3633, 0x434, 0x8DCC, 0xC}, {0x3633, 0x434, 0x9877, 0x10}, {0x3633, 0x434, 0x9B03, 0x11},
	{0x3633, 0x434, 0xA63F, 0x15}, {0x3633, 0x434, 0xB14C, 0x19}, {0x3633, 0x434, 0xBC2C, 0x1D},
	{0x3633, 0x434, 0xC729, 0x21}, {0x3633, 0x434, 0xCA33, 0x22}, {0x3633, 0x434, 0xD52D, 0x26},
	{0x3633, 0x434, 0xE072, 0x2A}, {0x3633, 0x434, 0xEBC9, 0x2E}, {0x3633, 0x434, 0xF6D3, 0x32},
	{0x3633, 0x434, 0xF9E7, 0x33}, {0x3633, 0x435, 0x0523, 0x37}, {0x3633, 0x435, 0x1030, 0x3B},
	{0x3633, 0x435, 0x1B10, 0x3F}, {0x3633, 0x435, 0x260D, 0x43}, {0x3633, 0x435, 0x2917, 0x44},
	{0x3633, 0x435, 0x3353, 0x48}, {0x3633, 0x435, 0x3DDB, 0x4C}, {0x3633, 0x435, 0x4831, 0x50},
	{0x3633, 0x435, 0x52DC, 0x54}, {0x3633, 0x435, 0x5568, 0x55}, {0x3633, 0x435, 0x6021, 0x59},
	{0x3633, 0x435, 0x6A53, 0x5D}, {0x3633, 0x435, 0x74C5, 0x61}, {0x3633, 0x435, 0x7F58, 0x65},
	{0x3633, 0x435, 0x824C, 0x66}, {0x3633, 0x435, 0x8D6A, 0x6A}, {0x3633, 0x435, 0x98E4, 0x6E},
	{0x3633, 0x435, 0xA43F, 0x72}, {0x3633, 0x435, 0xAF5E, 0x76}, {0x3633, 0x435, 0xB272, 0x77},
	{0x3633, 0x435, 0xBD2B, 0x7B}, {0x3633, 0x435, 0xC75D, 0x7F}, {0x3633, 0x435, 0xD1CF, 0xFF83},
	{0x3633, 0x435, 0xDC62, 0xFF87},
};

// procedure RegisterHeroSprites(mask: Boolean)   (22:598B), derived by
// tools/derive_setup.py: loads the hero sprite sets (160 SpriteSetLoad calls),
// with or without the breathing mask (DS:23CD, set by "MaskeAuf" 4:1997),
// and copies the walk parameters
void RegisterHeroSprites(Ctx &c) {
	const auto &tab = c.argB(6) ? kHeroSpritesMask : kHeroSpritesPlain;
	for (const auto &e : tab)
		c.callFar(24, 0x401D, Args().p(c.ds(e[0])).w(e[1]).w(e[2]).w(e[3])); // SpriteSetLoad
	c.s16(g_heroWidth, c.g16(0x2F11));
	c.s8(g_hero + 0x345, c.g8(0x2F13));
	c.s8(g_hero + 0x35C, 1);
	c.s8(g_hero + 3, 255);
	c.s8(g_heroNumFrames, c.g8(0x2F0F));
	c.s8(g_hero + 2, 3);
}



// procedure DefineHotspot18   (22:99D2), derived by tools/derive_setup.py
void DefineHotspot18(Ctx &c) {
	constexpr int SEG = 22;
	if (c.g8(g_flags + flag::ROOM13_QUELTHAN_IN_HINGE_VISIBLE)) {
		c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x4).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x99B9)).w(0x18).w(0x1).w(0xD7).w(0xD1).w(0xEA).w(0xDB).w((c.g8(g_flags + flag::KNOWS_QUELTHAN_QUEST) && c.g8(g_flags + flag::CELL203_DOOR_CLOSED))).w(0xD7).w(0x12E).w(0x77)); // DefineHotspot "Quel-Than"
	} else {
		if (c.g8(g_flags + flag::ROOM13_HINGE_SHOWN_AS_PIN)) {
			c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x99C3)).w(0x18).w(0x1).w(0xD7).w(0xD1).w(0xEA).w(0xDB).w((c.g8(g_flags + flag::KNOWS_QUELTHAN_QUEST) && c.g8(g_flags + flag::CELL203_DOOR_CLOSED))).w(0xD7).w(0x12E).w(0x77)); // DefineHotspot "Stift"
		} else {
			c.s8(g_flags + flag::ROOM13_HINGE_SHOWN_AS_HINGE, 1);
			c.callFar(22, 0x0A4F, Args().w(0x1).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).w(0x0).p(codeStr(c, SEG, 0x99C9)).w(0x18).w(0x1).w(0xD7).w(0xD1).w(0xEA).w(0xDB).w((c.g8(g_flags + flag::KNOWS_QUELTHAN_QUEST) && c.g8(g_flags + flag::CELL203_DOOR_CLOSED))).w(0xD7).w(0x12E).w(0x77)); // DefineHotspot "Türangel"
		}
	}
}


// Sequence setup helpers (22:0003..22:032A), called by the room scripts
// before RunSequence. Pascal pushes the arguments left to right, so the
// first parameter has the highest [bp+N].

// the optional hotspot several setup helpers define: number (low byte of
// ax; the original pushes AX with AH left over), empty name at code string
// 22:name
static void defineEmptyHotspot(Ctx &c, uint16_t name, uint16_t ax) {
	Args a;
	for (int i = 0; i < 10; i++)
		a.w(0);
	a.p(codeStr(c, 22, name)).w(ax).w(1);
	for (int i = 0; i < 8; i++)
		a.w(0);
	c.callFar(22, 0x0A4F, a); // DefineHotspot
}

// Loads a sprite set into obj, draws its first frame into the background
// once and frees it again (static decoration); optionally defines an empty
// hotspot with the given number. Shared by PlaceObject and PlaceAnim.
static void placeStatic(Ctx &c, Ptr o, bool present) {
	Ptr name = c.argP(8);
	c.callFar(24, 0x401D, Args().p(o).p(name).w(0)); // SpriteSetLoad
	c.callFar(24, 0x3CBB, Args().p(o).w(c.argW(0x10)).w(c.argW(0xE)).w(0).w(0).w(1).w(c.argB(0xC)).w(1).w(0).w(0)); // ObjectInit
	c.ww(o, 6, c.rw(o, 4));
	c.callFar(24, 0x1A46, Args().p(o));
	c.callFar(24, 0x17EA, Args().p(o)); // DrawObject
	if (present)
		c.callFar(24, 0x041E, Args().p(o)); // PresentObjectRect
	else
		c.wb(o, 1, 1);
	c.callFar(24, 0x3D65, Args().p(o).w(1)); // SpriteSetFree
}

// procedure PlaceAnim(x, y: Integer; depth: Byte; name: PChar; hotspot: Byte)   (22:7040)
// the same through the fixed slot at DS:8D08, copied to the screen at once
void PlaceAnim(Ctx &c) {
	placeStatic(c, c.ds(0x8D08), true);
	if (c.argB(6))
		defineEmptyHotspot(c, 0x703F, c.argB(6));
}


// procedure SeqSetup1(...)   (22:0003), 16 parameter words
void SeqSetup1(Ctx &c) {
	c.s16(g_seqAnimX, c.argW(0x24));
	c.s16(g_seqAnimY, c.argW(0x22));
	c.s8(g_sayLine1, 0); // g_sayLine1
	c.s8(g_sayActive, 0); // g_sayActive
	c.s8(g_sequenceActive, 1); // g_sequenceActive
	c.s32(g_seqAnimRes, c.argD(0x1E)); // sequence resource
	c.s32(g_seqAnimRes2, 0);
	c.s8(g_animBuf + 1, 0);
	c.s8(g_seqFrameDelay, c.argB(0x1C));
	c.s8(g_drawMode + 1, c.argB(0x1A));
	c.s8(0xFBE2, c.argB(0x18));
	c.s8(0xFBE3, c.argB(6));
	c.s32(g_seqSpriteRes, c.argD(0xE));
	c.s16(g_seqObjX, c.argW(0x16));
	c.s16(g_seqObjY, c.argW(0x14));
	c.s8(g_seqObjDepth, c.argB(0x12));
	c.s8(g_seqGiveItem, c.argB(0xA));
	c.s8(g_seqTakeItem, c.argB(8));
	if (c.argB(0xC))
		defineEmptyHotspot(c, 0x0002, (c.argW(0x14) & 0xFF00) | c.argB(0xC));
}

// procedure SeqSetup2(...)   (22:00BD), 20 parameter words: SeqSetup1 with a
// second resource (FB1C) and two more words (FBB0, FBB4)
void SeqSetup2(Ctx &c) {
	c.s16(g_seqAnimX, c.argW(0x2C));
	c.s16(g_seqAnimY, c.argW(0x2A));
	c.s16(g_seqAnimX2, c.argW(0x28));
	c.s16(g_seqAnimY2, c.argW(0x26));
	c.s8(g_sayLine1, 0); // g_sayLine1
	c.s8(g_sayActive, 0); // g_sayActive
	c.s8(g_sequenceActive, 1); // g_sequenceActive
	c.s32(g_seqAnimRes, c.argD(0x22));
	c.s32(g_seqAnimRes2, c.argD(0x1E));
	c.s8(g_animBuf + 1, 0);
	c.s8(g_animBuf + 2, 0);
	c.s8(g_drawMode + 1, c.argB(0x1A));
	c.s8(g_seqFrameDelay, c.argB(0x1C));
	c.s8(0xFBE2, c.argB(0x18));
	c.s8(0xFBE3, c.argB(6));
	c.s32(g_seqSpriteRes, c.argD(0xE));
	c.s16(g_seqObjX, c.argW(0x16));
	c.s16(g_seqObjY, c.argW(0x14));
	c.s8(g_seqObjDepth, c.argB(0x12));
	c.s8(g_seqGiveItem, c.argB(0xA));
	c.s8(g_seqTakeItem, c.argB(8));
	if (c.argB(0xC))
		defineEmptyHotspot(c, 0x00BC, (c.argW(0x14) & 0xFF00) | c.argB(0xC));
}

// procedure SeqHeroExit(...)   (22:018C), 7 parameter words
void SeqHeroExit(Ctx &c) {
	if (c.argW(0x12))
		c.s8(g_seqHeroWalk, 1);
	c.s8(g_seqAnimateWalk, c.argB(6));
	c.s16(g_seqHeroWalkX, c.argW(0x12));
	c.s16(g_seqHeroWalkY, c.argW(0x10));
	c.s8(g_seqHeroWalkFrame, c.argB(0xE));
	c.s8(g_seqHeroPlace, c.argW(0xC) != 0);
	c.s16(g_seqHeroPlaceX, c.argW(0xC));
	c.s16(g_seqHeroPlaceY, c.argW(0xA));
	c.s8(g_seqHeroPlaceFrame, c.argB(8));
}

// procedure SeqAfterStates(...)   (22:02DC), 6 parameter words
void SeqAfterStates(Ctx &c) {
	c.s8(g_seqAfterPending, 1);
	c.s8(g_seqAfterObj1, 0);
	c.s8(g_seqAfterObj2, 0);
	c.s8(g_seqAfterObj3, 0);
	if (c.argB(0x10)) {
		c.s8(g_seqAfterObj1, c.argB(0x10));
		c.s8(g_seqAfterFrame1, c.argB(0xA));
	}
	if (c.argB(0xE)) {
		c.s8(g_seqAfterObj2, c.argB(0xE));
		c.s8(g_seqAfterFrame2, c.argB(8));
	}
	if (c.argB(0xC)) {
		c.s8(g_seqAfterObj3, c.argB(0xC));
		c.s8(g_seqAfterFrame3, c.argB(6));
	}
}

// Copies rows between a host buffer and the back buffer bands (64000 bytes
// each, ptr [F696 + band]) starting at linear offset lin, like the
// original's band-switching loops (22:9594, 22:969C): only the selector
// changes at a band switch, the offset continues minus 0xFA00.
static void backBlock(Ctx &c, uint32_t lin, uint8_t *buf, bool toBack) {
	Machine &m = c.m;
	uint16_t band = (uint16_t)((lin / 64000) << 2);
	c.s16(g_vramBank, band);
	Ptr p = c.gp((uint16_t)(0xF696 + band));
	uint32_t base = m.selBase(p.sel);
	uint16_t o = (uint16_t)(p.off + lin % 64000);
	uint8_t w = c.g8(g_cursorWidth), rows = c.g8(g_cursorHeight);
	uint16_t skip = (uint16_t)(640 - c.g16(g_cursorWidth));
	int bi = 0;
	do {
		for (int i = 0; i < w; i++, o++)
			if (toBack)
				m.write8(base + o, buf[bi++]);
			else
				buf[bi++] = m.read8(base + o);
		o = (uint16_t)(o + skip);
		if (o > 0xF9FF) {
			c.s16(g_vramBank, (uint16_t)(c.g16(g_vramBank) + 4));
			base = m.selBase(c.g16((uint16_t)(0xF698 + c.g16(g_vramBank))));
			o = (uint16_t)(o - 0xFA00);
		}
	} while (--rows != 0);
}

// procedure PlaceBackgroundObject(a: Byte; x, y: Word; b: Byte; res: Pointer;
// hotspot: Byte)   (22:9482), a, x, y, b go to ObjectInit: loads a sprite set into the object at 8D08, draws it into the
// background for good and shows its rectangle on the screen; the mouse
// cursor (sprite 7F38 at FB8A/FB8C) is laid into the back buffer meanwhile
// so that the update contains it. Two resources are replaced by others
// while flags 2418/2419 are clear. Optionally defines an empty hotspot.
void PlaceBackgroundObject(Ctx &c) {
	Machine &m = c.m;
	c.s16(0xFBAA, c.argW(0x10));
	c.s16(0xFBAC, c.argW(0xE));
	c.s32(g_bgObjectRes, c.argD(8));
	if (c.argD(8) == 0xA8C9A5 && !c.g8(g_flags + flag::BOOK_IN_CAVE))
		c.setArgW(8, 0xDC51);
	if (c.argD(8) == 0xAADED3 && !c.g8(g_flags + flag::MAP_IN_CAVE))
		c.setArgW(8, 0xFDF1);
	c.callFar(24, 0x401D, Args().p(c.ds(0x8D08)).w(c.argW(0xA)).w(c.argW(8)).w(0)); // SpriteSetLoad
	c.callFar(24, 0x3CBB, Args().p(c.ds(0x8D08)).w(c.argW(0x10)).w(c.argW(0xE)).w(0).w(0)
	                          .w(c.argB(0x12)).w(c.argB(0xC)).w(1).w(0).w(0)); // ObjectInit
	c.s16(g_tempObj + 6, c.g16(g_tempObj + 4));
	c.s8(g_cursorVisible, 0); // g_cursorVisible
	c.callFar(24, 0x1A46, Args().p(c.ds(0x8D08))); // DrawObjectToBackground
	c.callFar(24, 0x17EA, Args().p(c.ds(0x8D08))); // DrawObject

	uint32_t lin = (uint32_t)c.g16(g_cursorY) * 640 + c.g16(g_cursorX);
	std::vector<uint8_t> saved((size_t)c.g8(g_cursorWidth) * (c.g8(g_cursorHeight) ? c.g8(g_cursorHeight) : 256));
	backBlock(c, lin, saved.data(), false);

	// the cursor sprite (RLE: 0, n = skip n) into the back buffer
	Ptr spr = c.gp(0x7F38);
	uint32_t sBase = m.selBase(spr.sel);
	uint16_t si = spr.off;
	uint16_t band = (uint16_t)((lin / 64000) << 2);
	c.s16(g_vramBank, band);
	Ptr p = c.gp((uint16_t)(0xF696 + band));
	uint32_t base = m.selBase(p.sel);
	uint16_t di = (uint16_t)(p.off + lin % 64000);
	uint8_t w = c.g8(g_cursorWidth), rows = c.g8(g_cursorHeight);
	uint16_t skip = (uint16_t)(640 - c.g16(g_cursorWidth));
	do {
		uint16_t cx = w;
		do {
			uint8_t b = m.read8(sBase + si);
			if (b != 0) {
				m.write8(base + di, b);
				si++;
				di++;
			} else {
				uint16_t n = m.read8(sBase + (uint16_t)(si + 1));
				si = (uint16_t)(si + 2);
				di = (uint16_t)(di + n);
				cx = (uint16_t)(cx - n + 1);
			}
		} while (--cx != 0);
		di = (uint16_t)(di + skip);
		if (di > 0xF9FF) {
			c.s16(g_vramBank, (uint16_t)(c.g16(g_vramBank) + 4));
			base = m.selBase(c.g16((uint16_t)(0xF698 + c.g16(g_vramBank))));
			di = (uint16_t)(di - 0xFA00);
		}
	} while (--rows != 0);

	c.callFar(24, 0x041E, Args().p(c.ds(0x8D08))); // PresentObjectRect
	backBlock(c, lin, saved.data(), true);
	c.s8(g_cursorVisible, 1); // g_cursorVisible
	c.callFar(24, 0x3D65, Args().p(c.ds(0x8D08)).w(c.g8(g_tempObj + 0x341))); // SpriteSetFree
	if (c.argB(6))
		defineEmptyHotspot(c, 0x9481, c.argB(6));
}

// procedure PlaceAnimObject(a: Byte; x, y: Word; b: Byte; res: Pointer;
// hotspot: Byte)   (22:70E4): PlaceAnim with ObjectInit's a and b given and
// the sprite set freed with the count at 9049
void PlaceAnimObject(Ctx &c) {
	Ptr o = c.ds(0x8D08);
	c.callFar(24, 0x401D, Args().p(o).w(c.argW(0xA)).w(c.argW(8)).w(0)); // SpriteSetLoad
	c.callFar(24, 0x3CBB, Args().p(o).w(c.argW(0x10)).w(c.argW(0xE)).w(0).w(0)
	                          .w(c.argB(0x12)).w(c.argB(0xC)).w(1).w(0).w(0)); // ObjectInit
	c.s16(g_tempObj + 6, c.g16(g_tempObj + 4));
	c.callFar(24, 0x1A46, Args().p(o)); // DrawObjectToBackground
	c.callFar(24, 0x17EA, Args().p(o)); // DrawObject
	c.callFar(24, 0x041E, Args().p(o)); // PresentObjectRect
	c.callFar(24, 0x3D65, Args().p(o).w(c.g8(g_tempObj + 0x341))); // SpriteSetFree
	if (c.argB(6))
		defineEmptyHotspot(c, 0x70E3, c.argB(6));
}


Register reg({
	{"PlaceAnimObject", 22, 0x70E4, 0xE, FAR, PlaceAnimObject},
	{"PlaceAnim", 22, 0x7040, 0xC, FAR, PlaceAnim},
	{"PlaceBackgroundObject", 22, 0x9482, 0xE, FAR, PlaceBackgroundObject},
	{"SeqSetup1", 22, 0x0003, 0x20, FAR, SeqSetup1},
	{"SeqSetup2", 22, 0x00BD, 0x28, FAR, SeqSetup2},
	{"SeqHeroExit", 22, 0x018C, 0xE, FAR, SeqHeroExit},
	{"SeqAfterStates", 22, 0x02DC, 0xC, FAR, SeqAfterStates},
	{"DefineHotspot18", 22, 0x99D2, 0, FAR, DefineHotspot18},
	{"RegisterHeroSprites", 22, 0x598B, 2, FAR, RegisterHeroSprites},
	{"WalkTo", 22, 0x1FCE, 0, FAR, WalkTo},
	{"LineOfSight", 22, 0x1838, 0xC, FAR | RET_AL, LineOfSight},
	{"StepTowards", 22, 0x24AF, 4, NEAR, StepTowards},
	{"HeroScaleByY", 22, 0x5638, 2, FAR, HeroScaleByY},
	{"HeroLoadScale", 22, 0x718B, 2, FAR, HeroLoadScale},
	{"HeroStep", 22, 0x26C1, 8, NEAR, HeroStep},
	{"PathSearch", 22, 0x1D97, 0xE, NEAR, PathSearch},
	{"FindPath", 22, 0x1EF8, 0, NEAR, FindPath},
	{"LinkStartEnd", 22, 0x1CBB, 0, FAR, LinkStartEnd},
	{"BuildWaypointGraph", 22, 0x1BC6, 0, FAR, BuildWaypointGraph},
	{"HandleInput", 4, 0x0C4A, 2, FAR, HandleInput},
	{"VerbIconClass", 22, 0x091F, 8, FAR, VerbIconClass},
	{"InventoryRefresh", 22, 0x0508, 0, FAR, InventoryRefresh},
	{"DefineHotspot", 22, 0x0A4F, 0x2C, FAR, DefineHotspot},
	{"DefineGlobalHotspots", 22, 0x0C11, 0, FAR, DefineGlobalHotspots},
	{"HeroUseAnim", 22, 0x720B, 0x16, FAR, HeroUseAnim},
	{"SetHotspotState", 22, 0x941C, 0xA, FAR, SetHotspotState},
	{"OverviewCursor", 22, 0x7769, 0, FAR, OverviewCursor},
	{"SetDirectionCursor", 22, 0x7546, 4, FAR, SetDirectionCursor},
	{"HeroWalkUpdate", 22, 0x28BB, 0, FAR, HeroWalkUpdate},
	{"AnimateObjects", 22, 0x33DA, 0, FAR, AnimateObjects},
	{"EndFrame", 22, 0x339D, 0, FAR, EndFrame},
	{"CursorHide", 5, 0x2DB6, 0, FAR, CursorHide},
	{"HotspotAtCursor", 22, 0x0423, 2, FAR | RET_AL, HotspotAtCursor},
	{"HideHotspotName", 22, 0x2CA6, 0, FAR, HideHotspotName},
	{"ClearStatusLine", 22, 0x3068, 0, FAR, ClearStatusLine},
});

} // namespace
} // namespace native

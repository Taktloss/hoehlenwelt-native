// The intro (segment 21): fading the credit texts of the cockpit scene.
#include "calls.h"
#include "game.h"
#include "globals.h"
#include "native.h"

namespace native {
namespace {

constexpr uint8_t FADE_STEP = 6, FULL = 0x3F;

// colour k (1..3) of palette entry e, scaled to the fade level: the entry's
// colour in the fade palette, as the original computes it (16-bit product,
// signed division by 63)
void fadeColour(Ctx &c, uint8_t e, int k) {
	uint16_t v = c.g8((uint16_t)(g_palette + e * 3 + k - 1));
	int16_t p = (int16_t)(uint16_t)(v * c.g8(g_introFadeLevel));
	c.s8((uint16_t)(g_fadePal + e * 3 + k - 1), (uint8_t)(p / (int16_t)FULL));
}

// procedure IntroFadeInObject(entry: Byte)   (21:3B6D)
// One step of fading in the credit text that uses palette entry `entry`
// (0xF8.., the text object is entry - 0xF7). When it is fully faded in,
// counts frames: after 11 the intro goes on (step 9).
// Exit: CX from DrawObjectToScreen (or as at entry), ES as at entry.
void IntroFadeInObject(Ctx &c) {
	uint16_t cx = (uint16_t)c.entryR[R_CX], es = c.cpu.s[S_ES].sel;
	uint8_t e = c.argB(6);
	if (c.g8(g_introFading)) {
		if ((int16_t)(c.g8(g_introFadeLevel) + FADE_STEP) >= FULL) {
			c.s8(g_introFading, 0);
			c.s8(g_introFadeLevel, FULL);
		} else {
			c.s8(g_introFadeLevel, (uint8_t)(c.g8(g_introFadeLevel) + FADE_STEP));
		}
		for (int k = 1; k <= 3; k++)
			fadeColour(c, e, k);
		c.callFar(5, 0x36A9, Args().p(c.ds(g_fadePal))); // SetDacPalette
		c.callFar(24, 0x16D0, Args().p(gameObject(c, (uint8_t)(e - 0xF7)))); // DrawObjectToScreen
		cx = (uint16_t)c.cpu.r[R_CX];
	} else {
		c.s16(g_frameCounter, (uint16_t)(c.g16(g_frameCounter) + 1));
		if (c.g8(g_introStep) == 6)
			c.s8(g_introStep, 7);
		if (c.g16(g_frameCounter) == 11) {
			c.s8(g_introStep, 9);
			c.s16(g_frameCounter, 0);
		}
	}
	c.cpu.set16(R_CX, cx);
	c.cpu.loadSeg(S_ES, es);
}

// procedure IntroFadeOutObjects   (21:3C37)
// One step of fading out both credit texts (palette entries 0xF8, 0xF9);
// at the end they are drawn once more and the intro goes on (step 10).
// Exit: CX from SetDacPalette (or as at entry), ES as at entry.
void IntroFadeOutObjects(Ctx &c) {
	uint16_t cx = (uint16_t)c.entryR[R_CX], es = c.cpu.s[S_ES].sel;
	if (c.g8(g_introFading)) {
		if (c.g8(g_introFadeLevel) < FADE_STEP) {
			c.callFar(24, 0x16D0, Args().p(gameObject(c, 4))); // DrawObjectToScreen
			c.callFar(24, 0x16D0, Args().p(gameObject(c, 5))); // DrawObjectToScreen
			c.s8(g_introFading, 0);
			c.s8(g_introFadeLevel, 0);
			c.s8(g_introStep, 10);
		} else {
			c.s8(g_introFadeLevel, (uint8_t)(c.g8(g_introFadeLevel) - FADE_STEP));
		}
		for (int k = 1; k <= 3; k++) {
			fadeColour(c, 0xF8, k);
			fadeColour(c, 0xF9, k);
		}
		c.callFar(5, 0x36A9, Args().p(c.ds(g_fadePal))); // SetDacPalette
		cx = (uint16_t)c.cpu.r[R_CX];
	}
	c.cpu.set16(R_CX, cx);
	c.cpu.loadSeg(S_ES, es);
}

// The animated titles of the intro's flights: a set of 18 sprites
// (resources first + i * stride) and where the title shows.
struct IntroTitle {
	uint32_t first, stride;
	call::Point at;
	uint16_t timeout; // g_timerTicks after which it goes away
};

// One frame of an intro title (the object g_labelObj, g_introStep the state):
//  1..18:  frame step - 1 loaded; 19: the object placed; then counting up to
//  20:     drawn while it plays forward (frame + 1 each frame) to frame 17,
//  21:     where it stays (drawn) until the time is up,
//  22:     then backward (frame - 1); at frame 0 the last frame is drawn once
//          more, the sprites freed, the scene left (step 0xFF: done).
// Exit: CX from the last call (or as at entry), ES as at entry.
void introTitle(Ctx &c, const IntroTitle &t) {
	uint16_t cx = (uint16_t)c.entryR[R_CX], es = c.cpu.s[S_ES].sel;
	const Ptr label = c.ds(g_labelObj);
	auto step = [&]() { return c.g8(g_introStep); };
	auto frame = [&]() { return c.g8(g_labelObj + obj::FRAME); };
	auto setFrame = [&](uint8_t f) { c.s8(g_labelObj + obj::FRAME, f); };
	auto draw = [&]() { c.callFar(24, 0x16D0, Args().p(label)); }; // DrawObjectToScreen
	auto reloadCx = [&]() { cx = (uint16_t)c.cpu.r[R_CX]; };
	uint8_t s = step();
	if (s >= 1 && s <= 18) {
		spriteSetLoad(c, label, t.first + (s - 1) * t.stride, (uint16_t)(s - 1));
		reloadCx();
	} else if (s == 19) {
		objectInit(c, label, t.at, 0x0, 1, 4, 4, 1, 0);
		reloadCx();
	}
	if (s != 0xFF) {
		if (step() < 20)
			c.s8(g_introStep, (uint8_t)(step() + 1));
		if (step() >= 20) {
			draw();
			reloadCx();
			if (step() == 20)
				setFrame((uint8_t)(frame() + 1));
			if (step() == 22)
				setFrame((uint8_t)(frame() - 1));
			if (!frame()) {
				setFrame(0x12);
				draw();
				c.s8(g_introStep, 0xFF);
				c.callFar(24, 0x3D65, Args().p(label).w(0x12)); // SpriteSetFree
				reloadCx();
				c.s8(g_leaveRoom, 1);
			}
			if (frame() == 0x11) {
				c.s8(g_introStep, 21);
				setFrame(0x11);
			}
			if (c.g16(g_timerTicks) > t.timeout && step() != 0xFF)
				c.s8(g_introStep, 22);
		}
	}
	c.cpu.set16(R_CX, cx);
	c.cpu.loadSeg(S_ES, es);
}

// procedure IntroAnimPhase1/2/3/5   (21:31A1, 21:3414, 21:3687, 21:38FA)
void IntroAnimPhase1(Ctx &c) { introTitle(c, {resource(2, 1977680), 26878, {0x1CB, 0}, 0x531}); }
void IntroAnimPhase2(Ctx &c) { introTitle(c, {resource(2, 2461484), 27412, {0x1B0, 9}, 0x713}); }
void IntroAnimPhase3(Ctx &c) { introTitle(c, {resource(2, 2954900), 28583, {0x1B7, 1}, 0x9E4}); }
void IntroAnimPhase5(Ctx &c) { introTitle(c, {resource(2, 1442108), 29754, {0x1AE, 0}, 0xF3A}); }

// IntroScene/IntroFrame(text1, text2: resource; x1, y1, x2, y2): the two
// credit texts of a scene (objects 1 and 2: g_labelObj, g_hero) loaded and
// placed in steps 1..4, then counting up to step 5. Returns false at step
// 0xFF (done). cx: the CX the original carries on with.
bool introPlaceTexts(Ctx &c, uint16_t &cx) {
	const Ptr text1 = c.ds(g_labelObj), text2 = c.ds(g_hero);
	switch (c.g8(g_introStep)) {
	case 1: spriteSetLoad(c, text1, c.argD(18), 0); break;
	case 2: objectInit(c, text1, {c.argW(12), c.argW(10)}, 0x0, 1, 4, 4, 1, 0); break;
	case 3: spriteSetLoad(c, text2, c.argD(14), 0); break;
	case 4: objectInit(c, text2, {c.argW(8), c.argW(6)}, 0x0, 1, 4, 4, 1, 0); break;
	case 0xFF: return false;
	default: break;
	}
	if (c.g8(g_introStep) >= 1 && c.g8(g_introStep) <= 4)
		cx = (uint16_t)c.cpu.r[R_CX];
	if (c.g8(g_introStep) < 5)
		c.s8(g_introStep, (uint8_t)(c.g8(g_introStep) + 1));
	return true;
}

// the fade palette from the current one, a fade starting
void introFadeStart(Ctx &c, uint16_t &cx) {
	c.callFar(25, 0x0C88, Args().p(c.ds(g_palette)).p(c.ds(g_fadePal)).w(0x300)); // SYS_Move
	cx = (uint16_t)c.cpu.r[R_CX];
}

void freeTexts(Ctx &c, uint16_t &cx) {
	c.callFar(24, 0x3D65, Args().p(c.ds(g_labelObj)).w(1)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(c.ds(g_hero)).w(1));     // SpriteSetFree
	cx = (uint16_t)c.cpu.r[R_CX];
}

// procedure IntroScene(text1, text2: resource; x1, y1, x2, y2)   (21:3CE3)
// A credit scene: the two texts (palette entries 0xF8, 0xF9 set to orange
// first) faded in one after the other, held, faded out together; then the
// scene is left.
// Exit: CX from the last call (or as at entry), ES as at entry.
void IntroScene(Ctx &c) {
	uint16_t cx = (uint16_t)c.entryR[R_CX], es = c.cpu.s[S_ES].sel;
	auto orange = [&]() { // palette entry 0xF9 := (59, 28, 0)
		c.s8(g_palette + 0x2EB, 0x3B);
		c.s8(g_palette + 0x2EC, 0x1C);
		c.s8(g_palette + 0x2ED, 0);
		c.callFar(5, 0x36A9, Args().p(c.ds(g_palette))); // SetDacPalette
	};
	if (introPlaceTexts(c, cx)) {
		switch (c.g8(g_introStep)) {
		case 5:
			orange();
			introFadeStart(c, cx);
			c.s8(g_introFading, 1);
			c.s8(g_introFadeLevel, 0);
			c.s8(g_introStep, 6);
			break;
		case 6:
			c.callFar(21, 0x3B6D, Args().w(0xFFF8)); // IntroFadeInObject(0xF8)
			cx = (uint16_t)c.cpu.r[R_CX];
			break;
		case 7:
			c.s8(g_introFading, 1);
			c.s8(g_introFadeLevel, 0);
			orange();
			introFadeStart(c, cx);
			c.s8(g_introStep, 8);
			break;
		case 8:
			c.callFar(21, 0x3B6D, Args().w(0xFFF9)); // IntroFadeInObject(0xF9)
			cx = (uint16_t)c.cpu.r[R_CX];
			break;
		case 9:
			c.s8(g_introFading, 1);
			c.callFar(21, 0x3C37); // IntroFadeOutObjects
			cx = (uint16_t)c.cpu.r[R_CX];
			break;
		case 10:
			freeTexts(c, cx);
			c.s8(g_leaveRoom, 1);
			c.s8(g_introStep, 0xFF);
			break;
		}
	}
	c.cpu.set16(R_CX, cx);
	c.cpu.loadSeg(S_ES, es);
}

// procedure IntroFrame(text1, text2: resource; x1, y1, x2, y2)   (21:3E4D)
// A scene with two still pictures (no fading): drawn, held for 31 frames,
// the credit texts (objects 4, 5) drawn; then the scene is left with the
// timer 1000 ticks on.
// Exit: CX from the last call (or as at entry), ES as at entry.
void IntroFrame(Ctx &c) {
	uint16_t cx = (uint16_t)c.entryR[R_CX], es = c.cpu.s[S_ES].sel;
	auto draw = [&](Ptr o) { c.callFar(24, 0x16D0, Args().p(o)); }; // DrawObjectToScreen
	if (introPlaceTexts(c, cx)) {
		switch (c.g8(g_introStep)) {
		case 5:
			introFadeStart(c, cx);
			c.s8(g_introFading, 1);
			c.s8(g_introFadeLevel, 0);
			c.s8(g_introStep, 6);
			break;
		case 6:
			draw(c.ds(g_labelObj));
			draw(c.ds(g_hero));
			cx = (uint16_t)c.cpu.r[R_CX];
			c.s8(g_introStep, 7);
			break;
		case 7:
			c.s8(g_introFading, 1);
			c.s8(g_introFadeLevel, 0);
			introFadeStart(c, cx);
			c.s8(g_introStep, 8);
			break;
		case 8:
			c.s16(g_frameCounter, (uint16_t)(c.g16(g_frameCounter) + 1));
			if (c.g16(g_frameCounter) == 0x1F)
				c.s8(g_introStep, 9);
			break;
		case 9:
			c.s8(g_introFading, 1);
			draw(gameObject(c, 4));
			draw(gameObject(c, 5));
			cx = (uint16_t)c.cpu.r[R_CX];
			c.s8(g_introStep, 10);
			break;
		case 10:
			freeTexts(c, cx);
			c.s16(g_timerTicks, (uint16_t)(c.g16(g_timerTicks) + 1000));
			c.s8(g_leaveRoom, 1);
			c.s8(g_introStep, 0xFF);
			break;
		}
	}
	c.cpu.set16(R_CX, cx);
	c.cpu.loadSeg(S_ES, es);
}

Register reg({
	{"IntroScene", 21, 0x3CE3, 16, FAR, IntroScene},
	{"IntroFrame", 21, 0x3E4D, 16, FAR, IntroFrame},
	{"IntroAnimPhase1", 21, 0x31A1, 0, FAR, IntroAnimPhase1},
	{"IntroAnimPhase2", 21, 0x3414, 0, FAR, IntroAnimPhase2},
	{"IntroAnimPhase3", 21, 0x3687, 0, FAR, IntroAnimPhase3},
	{"IntroAnimPhase5", 21, 0x38FA, 0, FAR, IntroAnimPhase5},
	{"IntroFadeInObject", 21, 0x3B6D, 2, FAR, IntroFadeInObject},
	{"IntroFadeOutObjects", 21, 0x3C37, 0, FAR, IntroFadeOutObjects},
});

} // namespace
} // namespace native

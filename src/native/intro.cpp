// The intro (segment 21): fading the credit texts of the cockpit scene.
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

Register reg({
	{"IntroFadeInObject", 21, 0x3B6D, 2, FAR, IntroFadeInObject},
	{"IntroFadeOutObjects", 21, 0x3C37, 0, FAR, IntroFadeOutObjects},
});

} // namespace
} // namespace native

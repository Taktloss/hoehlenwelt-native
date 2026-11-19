// The intro (segment 21): fading the credit texts of the cockpit scene.
#include <algorithm>
#include <iterator>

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

// ---- Intro ------------------------------------------------------------------

// the credit scenes over the cockpit (IntroScene) and the pictures of the
// last part (IntroFrame): two texts/pictures and where they go
struct IntroPair {
	uint32_t res1, res2;
	uint16_t x1, y1, x2, y2;
};
const IntroPair INTRO_SCENES[8] = { // scenes 7..14
    {resource(2, 1043689), resource(2, 1048643), 0x1F, 0x156, 0x1D6, 0x163}, {resource(2, 1050846), resource(2, 1052741), 0x13, 0x165, 0x1C8, 0x163},
    {resource(2, 1055484), resource(2, 1095030), 4, 0x164, 0x1C2, 0x14D},     {resource(2, 1105469), resource(2, 1107300), 0x14, 0x165, 0x1CE, 0x164},
    {resource(2, 1109563), resource(2, 1048643), 8, 0x164, 0x1D6, 0x163},     {resource(2, 1111882), resource(2, 1115473), 0x17, 0x15E, 0x1C6, 0x14E},
    {resource(2, 1125182), resource(2, 1131309), 0x13, 0x156, 0x1CD, 0x14E}, {resource(2, 1225044), resource(2, 1140283), 0xC, 0x156, 0x1BD, 0x163},
};
const IntroPair INTRO_FRAMES[7] = { // pictures 1..7
    {resource(2, 1143368), resource(2, 1146175), 0xF, 0xDD, 0x1A, 0x14F},  {resource(2, 1152794), resource(2, 1160705), 0x25, 0xDD, 0x27, 0x14F},
    {resource(2, 1163652), resource(2, 1168675), 0x25, 0xDC, 0x44, 0x14F}, {resource(2, 1170212), resource(2, 1172004), 0x3B, 0xDD, 0x23, 0x102},
    {resource(2, 1192185), resource(2, 1231783), 0x38, 0xDC, 0x17, 0x129}, {resource(2, 1222373), resource(2, 1197206), 0x26, 0xDD, 0x1F, 0xF1},
    {resource(2, 1241726), resource(2, 1194079), 0x22, 0xDD, 0x23, 0xF2},
};
// the part to play from g_timerTicks on (the first that is exceeded)
struct IntroCue {
	uint16_t after;
	uint8_t part;
};
// the cockpit: credit scenes 7..14, flights 1, 2, 3, 5 (6: the end)
const IntroCue COCKPIT_CUES[] = {{0xF9B, 6}, {0xE6B, 5}, {0xDAC, 0xE}, {0xC3A, 0xD}, {0xA97, 0xC},
                                 {0x885, 3}, {0x802, 0xB}, {0x740, 0xA}, {0x63F, 2},  {0x578, 9},
                                 {0x42D, 1}, {0x370, 8},   {0x2D8, 7}};

// the ending: g_timerTicks windows. Which picture is shown (objects 1..11;
// the first matching window, else object 5; the window for object 6 lies
// inside object 4's and never shows) and when speaker A (slot 1) or B
// (slot 2) talks.
struct TickWindow {
	uint16_t from, to;
	uint8_t obj = 0;
};
const TickWindow ENDING_PICTURES[] = {
    {0x3B2, 0x5D4, 1},   {0x5F8, 0x6D3, 2},   {0x6F7, 0x779, 3},    {0x789, 0xAE0, 4},    {0x888, 0xAE0, 6},
    {0xB05, 0xC3A, 9},   {0xC5E, 0xCF0, 7},   {0xD27, 0xD94, 10},   {0xDA6, 0xE93, 11},   {0xEC9, 0x1090, 1},
    {0x10B5, 0x13FA, 2}, {0x141E, 0x1578, 8}, {0x159C, 0x1652, 7},
};
const TickWindow A_TALKS[] = {
    {0x72E, 0x749},   {0x75B, 0x789},   {0x888, 0x89A},   {0x8B5, 0x8D0},   {0x950, 0x962},   {0xABC, 0xAF2},
    {0xC28, 0xC4C},   {0xCCC, 0xD14},   {0xE80, 0xEDB},   {0x1011, 0x1023}, {0x103E, 0x10AB}, {0x11A1, 0x11AA},
    {0x11BC, 0x11D8}, {0x1221, 0x122A}, {0x123C, 0x124E}, {0x12C4, 0x12E9}, {0x130D, 0x1332}, {0x138D, 0x13D5},
    {0x13E8, 0x140C}, {0x1566, 0x15AF}, {0x16AD, 0x16B6}, {0x16C9, 0x16D2}, {0x16ED, 0x1708}, {0x1887, 0x188F},
    {0x1973, 0x197C}, {0x198E, 0x19CE}, {0x1BA7, 0x1BBA},
};
const TickWindow B_TALKS[] = { // (0x128E..0x124E: empty in the original)
    {0x3BA, 0x41F},   {0x431, 0x49F},   {0x4BA, 0x539},   {0x55E, 0x5C2},   {0x5F8, 0x641},   {0x65C, 0x69C},
    {0x6AE, 0x71C},   {0x789, 0x792},   {0x7A4, 0x7ED},   {0x811, 0x875},   {0x8E3, 0x8F5},   {0x919, 0x92B},
    {0x9AB, 0xA0F},   {0xA2A, 0xAAA},   {0xB05, 0xB0E},   {0xB29, 0xB44},   {0xB60, 0xB7B},   {0xB8D, 0xBF1},
    {0xC5E, 0xC7A},   {0xC8C, 0xCB9},   {0xD27, 0xD82},   {0xD9D, 0xE13},   {0xF00, 0xF49},   {0xF64, 0xFC8},
    {0x10B5, 0x10D0}, {0x10E2, 0x1110}, {0x1122, 0x117D}, {0x11EA, 0x11F3}, {0x1205, 0x120E}, {0x1269, 0x127C},
    {0x128E, 0x124E}, {0x1344, 0x137A}, {0x141E, 0x150B}, {0x159C, 0x1652}, {0x171B, 0x172D}, {0x1751, 0x182C},
    {0x1899, 0x194F}, {0x19E0, 0x19F3}, {0x1A29, 0x1AD6}, {0x1AF1, 0x1B1F}, {0x1B3A, 0x1B43}, {0x1B5F, 0x1B7A},
};
// the ending's speaker pictures (objects 1..13) and where they go
const struct {
	uint32_t res;
	call::Point at;
} ENDING_OBJECTS[13] = {
    {resource(2, 1284026), {0x161, 0x1B}}, {resource(2, 1306769), {0x163, 0x1D}}, {resource(2, 1328892), {0x163, 0x1D}},
    {resource(2, 1351439), {0x161, 0x1C}}, {resource(2, 1374101), {0x15F, 0x1A}}, {resource(2, 3469394), {0x161, 0x1D}},
    {resource(2, 3491941), {0x162, 0x1D}}, {resource(2, 3514178), {0x162, 0x1E}}, {resource(2, 3536025), {0x162, 0x1E}},
    {resource(2, 3557677), {0x162, 0x1E}}, {resource(2, 3579719), {0x162, 0x1D}}, {resource(2, 1399118), {5, 0x12}},
    {resource(2, 1420613), {0x1F4, 0xD5}},
};

// procedure Intro   (21:3FBD)
// The intro, each part skipped after ESC: the publisher's and the
// studio's logos, the title; the cockpit with the credit scenes and the
// four flights with their titles (the parts by g_timerTicks); a picture;
// the planet with the pictures of the last credits (three animations, the
// parts by g_timerTicks); three more animations; the ending, a dialogue of
// two speakers in pictures (CD track 14), and its last picture. Then the
// animation buffers are freed, the CD stopped and the timer back at 100 Hz.
// The registers flow through the calls as in the original (Regs r).
// Exit: ES as the calls leave it.
void Intro(Ctx &c) {
	constexpr int SEG = 21;
	Regs r = c.entryRegs();
	const Ptr hw = P(c.m.segSel[SEG], 0x3FBA); // "HW"
	auto reload = [&](std::initializer_list<int> regs) {
		for (int k : regs)
			(k == R_AX ? r.ax : k == R_BX ? r.bx : k == R_CX ? r.cx : k == R_DX ? r.dx : k == R_SI ? r.si : r.di) =
			    (uint16_t)c.cpu.r[k];
	};
	auto esc = [&]() { return c.g8(g_escPressed) != 0; };
	auto fadeOut = [&]() { c.callFar(5, 0x3744, Args().w(3).w(0)); };
	auto fadeIn = [&]() { c.callFar(5, 0x382A, Args().p(c.ds(g_palette)).w(3).w(0)); };
	auto fadeTo = [&]() { c.callFar(5, 0x393E, Args().p(c.ds(g_palette)).w(1).w(1).w(0x12)); }; // colour 0x12
	auto picture = [&](uint32_t bg, uint32_t pal) {
		c.callRegs(5, 0x1AEC, true, r, Args().d(bg));            // LoadBackground
		c.callRegs(5, 0x34CD, true, r, Args().p(hw).d(pal));     // LoadFullscreenImage
	};
	auto animLoad = [&](uint16_t slot, uint32_t res) { return c.callFar(4, 0x2765, Args().w(slot).d(res)); };
	auto animFree = [&](uint16_t slot, uint32_t res) { c.callFar(4, 0x379B, Args().w(slot).d(res)); };
	auto decode = [&](uint16_t slot, uint16_t vsyncs) { // AnimDecodeFrame: AL = 1 at the end
		c.callRegs(4, 0x2C36, true, r, Args().w(slot).w(1).w(vsyncs));
		return (uint8_t)r.ax != 0;
	};
	auto play = [&](uint16_t slot, uint16_t vsyncs, call::Point at) { // AnimPlayFrames
		return (uint8_t)c.callFar(4, 0x3001, Args().w(slot).w(1).w(vsyncs).w(at.x).w(at.y)) != 0;
	};
	auto obj = [&](int n) { return gameObject(c, n); };
	auto draw = [&](Ptr o) { c.callFar(24, 0x16D0, Args().p(o)); }; // DrawObjectToScreen
	auto spriteFree = [&](Ptr o) { c.callFar(24, 0x3D65, Args().p(o).w(1)); };
	auto place = [&](int n, uint32_t res, call::Point at) {
		spriteSetLoad(c, obj(n), res, 0);
		objectInit(c, obj(n), at, 0x0, 1, 4, 4, 1, 0);
	};
	auto wait = [&](uint16_t ticks) {
		while (c.g16(g_timerTicks) <= ticks && !esc())
			c.poll();
	};
	auto clearAnimBufs = [&]() {
		for (int i = 1; i <= 3; i++)
			c.s8((uint16_t)(g_animBuf + i), 0);
	};
	auto cueFrom = [&](const IntroCue *cues, size_t n, uint8_t part) {
		for (size_t i = 0; i < n; i++)
			if (c.g16(g_timerTicks) > cues[i].after)
				return cues[i].part;
		return part;
	};
	auto pairArgs = [&](const IntroPair &p) { return Args().d(p.res1).d(p.res2).w(p.x1).w(p.y1).w(p.x2).w(p.y2); };
	bool started[16] = {};
	// part `part` begins (its state from step 1) on the first frame
	auto begin = [&](uint8_t part, bool resetFrames) {
		if (started[part])
			return;
		c.s8(g_leaveRoom, 0);
		if (resetFrames)
			c.s16(g_frameCounter, 0);
		started[part] = true;
		c.s8(g_introStep, 1);
	};
	auto frameStep = [&](uint8_t part) { // the pictures of the last credits
		begin(part, true);
		c.callFar(21, 0x3E4D, pairArgs(INTRO_FRAMES[part - 1])); // IntroFrame
		reload({R_AX, R_CX, R_SI});
	};

	// the publisher's logo animation (CD track 13, the timer at 18.2 Hz)
	fadeOut();
	reload({R_CX, R_SI, R_DI});
	c.callRegs(5, 0x1AEC, true, r, Args().d(resource(12, 392279))); // LoadBackground
	clearAnimBufs();
	animLoad(1, resource(13, 371641));
	uint32_t res = animLoad(2, resource(13, 1129079));
	r.ax = (uint16_t)res;
	r.dx = (uint16_t)(res >> 16);
	c.callRegs(23, 0x1A24, true, r); // MusicStop
	c.out8(0x43, 0x36); // PIT channel 0: divisor 0 (65536)
	c.out8(0x40, 0);
	c.out8(0x40, 0);
	c.callFar(23, 0x3165, Args().w(0xD)); // CdPlayTrack
	reload({R_CX, R_SI, R_DI});
	r.ax = 0;
	c.s16(g_timerTicks, 0);
	picture(resource(12, 1419419), resource(15, 79156));
	fadeIn();
	reload({R_AX, R_CX, R_SI});
	while (!decode(1, 2)) {
	}
	while (!decode(2, 2)) {
	}
	animFree(1, resource(13, 371641));
	animFree(2, resource(13, 1129079));
	wait(0x92);
	fadeOut();
	reload({R_AX, R_CX, R_SI, R_DI});

	if (!esc()) { // the studio's logo, colour 0x12 faded in
		picture(resource(12, 1419419), resource(15, 0));
		place(1, resource(2, 1041582), {0x10E, 0xBE});
		draw(obj(1));
		fadeTo();
		wait(0xED);
		spriteFree(obj(1));
		fadeOut();
		reload({R_AX, R_CX, R_SI, R_DI});
	}
	if (!esc()) { // the second logo
		place(2, resource(2, 1031630), {0xF3, 0xA7});
		reload({R_AX, R_CX, R_SI, R_DI});
		picture(resource(12, 1419419), resource(15, 0));
		draw(obj(2));
		fadeTo();
		wait(0x147);
		spriteFree(obj(2));
		fadeOut();
		reload({R_AX, R_CX, R_SI, R_DI});
	}
	if (!esc()) { // the title (the time it shows not counted)
		picture(resource(12, 1427615), resource(15, 70932));
		fadeIn();
		uint16_t saved = c.g16(g_timerTicks);
		c.s16(g_timerTicks, 0);
		wait(0x49);
		fadeOut();
		reload({R_CX, R_SI, R_DI});
		r.ax = (uint16_t)(saved + c.g16(g_timerTicks));
		c.s16(g_timerTicks, r.ax);
	}

	uint8_t part = 0; // the part of the cockpit and of the last credits
	if (!esc()) { // the cockpit: credit scenes and flights
		clearAnimBufs();
		animLoad(3, resource(13, 1704678));
		spriteSetLoad(c, obj(4), resource(2, 1058391), 0);
		spriteSetLoad(c, obj(5), resource(2, 1070944), 0);
		objectInit(c, obj(4), {1, 0x13D}, 0x0, 1, 4, 4, 1, 0);
		objectInit(c, obj(5), {0x1B8, 0x116}, 0x0, 1, 4, 4, 1, 0);
		reload({R_AX, R_CX, R_SI, R_DI});
		picture(resource(12, 392279), resource(15, 72988));
		std::fill(std::begin(started), std::end(started), false);
		fadeIn();
		reload({R_AX, R_CX, R_SI});
		part = 0;
		c.s8(g_leaveRoom, 1);
		do {
			if (decode(3, 7)) { // the loop again
				c.s16(g_frameCount, 0);
				decode(3, 7);
			}
			r.ax = part;
			if (part == 1 || part == 2 || part == 3 || part == 5) { // a flight and its title
				begin(part, false);
				static const uint16_t phase[] = {0, 0x31A1, 0x3414, 0x3687, 0, 0x38FA};
				c.callFar(21, phase[part]); // IntroAnimPhase1/2/3/5
				reload({R_AX, R_CX, R_SI});
			} else if (part >= 7 && part <= 0xE) { // a credit scene
				begin(part, true);
				c.callFar(21, 0x3CE3, pairArgs(INTRO_SCENES[part - 7])); // IntroScene
				reload({R_AX, R_CX, R_SI});
			}
			part = cueFrom(COCKPIT_CUES, std::size(COCKPIT_CUES), part);
		} while (c.g16(g_timerTicks) <= 0xFF0 && !(esc() && c.g8(g_leaveRoom)));
		c.s8(g_leaveRoom, 0);
		spriteFree(obj(4));
		spriteFree(obj(5));
		fadeOut();
		animFree(3, resource(13, 1704678));
		reload({R_AX, R_CX, R_SI, R_DI});
	}
	if (!esc()) { // the title again
		picture(resource(12, 1427615), resource(15, 70932));
		fadeIn();
		c.s16(g_timerTicks, 0);
		wait(0x37);
		fadeOut();
	}
	if (!esc()) { // the planet: the last credits as pictures (IntroFrame)
		clearAnimBufs();
		animLoad(1, resource(13, 2471427));
		animLoad(2, resource(13, 2665908));
		animLoad(3, resource(13, 3378256));
		spriteSetLoad(c, obj(4), resource(2, 1242345), 0);
		spriteSetLoad(c, obj(5), resource(2, 1273307), 0);
		objectInit(c, obj(4), {9, 0xF7}, 0x0, 1, 4, 4, 1, 0);
		objectInit(c, obj(5), {0xB, 0xD8}, 0x0, 1, 4, 4, 1, 0);
		reload({R_AX, R_CX, R_SI, R_DI});
		picture(resource(12, 864400), resource(15, 77100));
		c.s8(g_palette + 0x2FD, 0x26); // colour 0xFF
		c.s8(g_palette + 0x2FE, 0x1E);
		c.s8(g_palette + 0x2FF, 0x1F);
		std::fill(std::begin(started), std::end(started), false);
		fadeIn();
		reload({R_CX, R_SI});
		c.s16(g_timerTicks, 0);
		// three animations (slots 1, 2, 3) with the pictures by the timer
		// (part keeps the cockpit's last value until the timer runs)
		bool done;
		do {
			r.ax = part;
			if (part == 1)
				frameStep(part);
			done = decode(1, 7);
			if (c.g16(g_timerTicks) > 0)
				part = 1;
		} while (!done);
		if (!esc()) {
			static const IntroCue cues[] = {{0xBB8, 4}, {0x7D0, 3}, {0x3E8, 2}, {0, 1}};
			do {
				r.ax = part;
				if (part >= 1 && part <= 3)
					frameStep(part);
				done = decode(2, 7);
				part = cueFrom(cues, std::size(cues), part);
			} while (!done);
		}
		if (!esc()) {
			static const IntroCue cues[] = {{0x1388, 6}, {0xFA0, 5}, {0xBB8, 4}, {0x7D0, 3}, {0x3E8, 2}};
			do {
				r.ax = part;
				if (part >= 2 && part <= 6)
					frameStep(part);
				done = decode(3, 7);
				part = cueFrom(cues, std::size(cues), part);
			} while (!done);
		}
		animFree(3, resource(13, 3378256));
		c.s8(g_animBuf + 3, 0);
		if (!esc()) { // a fourth animation in slot 3
			animLoad(3, resource(13, 4375228));
			reload({R_CX, R_SI});
			static const IntroCue cues[] = {{0x1770, 7}, {0x1388, 6}, {0xFA0, 5}};
			do {
				r.ax = part;
				if (part >= 5 && part <= 7)
					frameStep(part);
				done = decode(3, 7);
				part = cueFrom(cues, std::size(cues), part);
			} while (!done);
			animFree(3, resource(13, 4375228));
		}
		spriteFree(obj(4));
		spriteFree(obj(5));
		animFree(1, resource(13, 2471427));
		animFree(2, resource(13, 2665908));
		fadeOut();
	}
	// three animations on their own (the first one cannot be cut short)
	auto animation = [&](uint32_t anim, uint32_t bg, uint32_t pal, uint16_t vsyncs, bool escapable) {
		c.s8(g_animBuf + 3, 0);
		animLoad(3, anim);
		reload({R_AX, R_CX, R_SI, R_DI});
		picture(bg, pal);
		fadeIn();
		reload({R_AX, R_CX, R_SI});
		while (!decode(3, vsyncs) && !(escapable && esc())) {
		}
		animFree(3, anim);
		fadeOut();
	};
	if (!esc())
		animation(resource(13, 4428460), resource(12, 1335812), resource(15, 78128), 5, false);
	if (!esc())
		animation(resource(13, 4617149), resource(12, 0), resource(15, 71960), 4, true);
	if (!esc())
		animation(resource(13, 4675449), resource(12, 198908), resource(15, 71960), 7, true);
	c.s8(g_leaveRoom, 0);
	res = c.callFar(23, 0x31B0); // CdStop
	r.ax = (uint16_t)res;
	r.dx = (uint16_t)(res >> 16);

	if (!esc()) { // the ending (CD track 14)
		c.callRegs(23, 0x1A24, true, r); // MusicStop
		c.callFar(23, 0x3165, Args().w(0xE)); // CdPlayTrack
		c.s8(g_animBuf + 1, 0);
		animLoad(1, resource(13, 4901935));
		for (int n = 1; n <= 13; n++)
			spriteSetLoad(c, obj(n), ENDING_OBJECTS[n - 1].res, 0);
		for (int n = 1; n <= 13; n++)
			objectInit(c, obj(n), ENDING_OBJECTS[n - 1].at, 0x0, 1, 4, 4, 1, 0);
		reload({R_CX, R_SI, R_DI});
		r.ax = 0;
		c.s16(g_timerTicks, 0);
		picture(resource(12, 697109), resource(15, 76072));
		fadeIn();
		reload({R_AX, R_CX, R_SI});
		while (!decode(1, 5) && !esc()) {
		}
		animFree(1, resource(13, 4901935));
		if (!esc()) { // the dialogue: while one speaker talks (its animation), the
			// other's still picture is drawn (A: object 13, B: object 12);
			// when it stops, its own
			clearAnimBufs();
			bool aTalks = false, bTalks = false, first = true;
			animLoad(1, resource(13, 244844));
			c.s16(g_timerTicks, (uint16_t)(c.g16(g_timerTicks) + 10));
			animLoad(2, resource(13, 7119));
			animLoad(3, resource(13, 5479798));
			auto in = [](const TickWindow *w, size_t n, uint16_t t) {
				for (size_t i = 0; i < n; i++)
					if (t >= w[i].from && t <= w[i].to)
						return &w[i];
				return (const TickWindow *)nullptr;
			};
			do {
				if (first) { // the scene drawn once
					while (!play(3, 5, {0xB1, 0x66})) {
					}
					draw(obj(12));
					draw(obj(13));
					first = false;
				}
				if (aTalks) {
					bTalks = false;
					draw(obj(13));
					if (play(1, 5, {0, 0})) {
						c.s16(g_frameCount, 0);
						play(1, 5, {0, 0});
					}
				}
				if (bTalks) {
					aTalks = false;
					draw(obj(12));
					if (play(2, 7, {0x13E, 0xAD})) {
						c.s16(g_frameCount, 0);
						play(2, 7, {0x13E, 0xAD});
					}
				}
				uint16_t t = c.g16(g_timerTicks);
				const TickWindow *pic = in(ENDING_PICTURES, std::size(ENDING_PICTURES), t);
				draw(obj(pic ? pic->obj : 5));
				if (in(A_TALKS, std::size(A_TALKS), t)) {
					aTalks = true;
				} else {
					if (aTalks)
						draw(obj(12));
					aTalks = false;
				}
				if (in(B_TALKS, std::size(B_TALKS), t)) {
					bTalks = true;
				} else {
					if (bTalks)
						draw(obj(13));
					bTalks = false;
				}
			} while (c.g16(g_timerTicks) <= 0x1C20 && !esc());
			animFree(1, resource(13, 244844));
			animFree(2, resource(13, 7119));
			animFree(3, resource(13, 5479798));
		}
		for (int n = 1; n <= 13; n++)
			spriteFree(obj(n));
	}
	if (!esc()) { // the last picture
		spriteSetLoad(c, obj(1), resource(2, 3601761), 0);
		spriteSetLoad(c, obj(2), resource(2, 3623256), 0);
		objectInit(c, obj(1), {5, 0x12}, 0x0, 1, 4, 4, 1, 0);
		objectInit(c, obj(2), {0x1F4, 0xD5}, 0x0, 1, 4, 4, 1, 0);
		draw(obj(1));
		draw(obj(2));
		c.s8(g_animBuf + 1, 0);
		animLoad(1, resource(13, 5485768));
		reload({R_AX, R_CX, R_SI});
		while (!decode(1, 7) && !esc()) {
		}
		animFree(1, resource(13, 5485768));
		spriteFree(obj(1));
		spriteFree(obj(2));
	}
	fadeOut();
	// every chunk of the animation slots 1..3 freed (the counters are
	// g_frameCounter and g_subtitleColor, as in the original)
	for (c.s16(g_frameCounter, 1);; c.s16(g_frameCounter, (uint16_t)(c.g16(g_frameCounter) + 1))) {
		for (c.s8(g_subtitleColor, 1);; c.s8(g_subtitleColor, (uint8_t)(c.g8(g_subtitleColor) + 1))) {
			uint16_t at = (uint16_t)(g_animBuffers + c.g16(g_frameCounter) * 0x50 + c.g8(g_subtitleColor) * 4 - 0x54);
			c.callFar(9, 0x3EF6, Args().d(c.g32(at))); // MemFree
			if (c.g8(g_subtitleColor) == 0x14)
				break;
		}
		if (c.g16(g_frameCounter) == 3)
			break;
	}
	c.callFar(23, 0x31B0); // CdStop
	c.out8(0x43, 0x36); // PIT channel 0 back to 100 Hz (divisor 0x2E7C)
	c.out8(0x40, 0x7C);
	c.out8(0x40, 0x2E);
	c.s8(g_escPressed, 0);
	c.cpu.loadSeg(S_ES, r.es);
}

Register reg({
	{"Intro", 21, 0x3FBD, 0, FAR, Intro},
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

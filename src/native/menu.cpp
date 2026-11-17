// The options menu (segment 6).
#include <cmath>
#include <string>
#include <utility>

#include "game.h"
#include "globals.h"
#include "native.h"

namespace native {
namespace {

// MenuScreen's locals, as offsets from its BP
constexpr uint16_t MENU_SAVE_FILE = 0x7FAC;   // file record (bp - 0x8054)
constexpr uint16_t MENU_SAVE_COUNT = 0x6BBA;  // word (bp - 0x9446)
constexpr uint16_t SAVE_RECORD_SIZE = 0x4D22; // one save file

// GameMenu's locals, as offsets from its BP (passed to the nested procedures)
//   button i (1..): 15 bytes at -0x7B3B + i*15: +0 enabled, +1 cursor,
//   +2 x1, +4 y1, +6 x2, +8 y2 (words), +0xA, +0xC words, +0xE byte
//   slider k (1 music, 2 effects, 3 speed): object at -0xDE1 + k*0x377
//   byte -0x7ECA: the music volume last set
// Buttons 2..4 are the slider knobs, 5..7 left of them, 8..10 right.
constexpr int16_t MENU_BUTTONS = -0x7B3B, MENU_SLIDERS = -0xDE1, MENU_LAST_MUSIC = -0x7ECA;
constexpr uint16_t BTN_SIZE = 15;
constexpr uint16_t BTN_X1 = 2, BTN_Y1 = 4, BTN_X2 = 6, BTN_Y2 = 8;
constexpr int16_t SLIDER_MIN = 0x1AC, SLIDER_MAX = 0x225; // knob x: 428..549

Ptr menuButton(Ctx &c, uint16_t menuBp, int i) {
	return c.ss((uint16_t)(menuBp + MENU_BUTTONS + i * BTN_SIZE));
}
Ptr menuSlider(Ctx &c, uint16_t menuBp, int k) {
	return c.ss((uint16_t)(menuBp + MENU_SLIDERS + k * obj::SIZE));
}

constexpr int16_t MENU_OBJECTS = -0x78D7; // menu object k at -0x78D7 + k*0x377
Ptr menuObject(Ctx &c, uint16_t menuBp, int k) {
	return c.ss((uint16_t)(menuBp + MENU_OBJECTS + k * obj::SIZE));
}

void cursorHide(Ctx &c) { c.callFar(5, 0x2DB6); }
void cursorShow(Ctx &c) { c.callFar(5, 0x2D83); }

void vesaBank(Ctx &c, uint16_t bank) {
	Regs r = c.entryRegs();
	r.ax = 0x4F05;
	r.bx = 0;
	r.dx = bank;
	c.intRegs(0x10, r);
}

// `rows` lines of `n` zero bytes at sel:off, lines 640 apart
void clearBox(Ctx &c, uint16_t sel, uint16_t off, uint16_t n, int rows) {
	uint32_t base = c.m.selBase(sel);
	for (int y = 0; y < rows; y++, off = (uint16_t)(off + 640))
		for (uint16_t i = 0; i < n; i++)
			c.m.write8(base + (uint16_t)(off + i), 0);
}

// procedure MenuRedrawButton(first, count: Byte)   (6:0320), nested
// Menu objects first..first+count redrawn (background, object), shown on
// the screen with the cursor over them (buffer at the frame's -0x1396).
void MenuRedrawButton(Ctx &c) {
	uint16_t bp = c.frame(0x1398).off, menuBp = c.argW(4);
	uint8_t first = c.argB(8), last = (uint8_t)(first + c.argB(6));
	cursorHide(c);
	for (int k = first; k <= last; k++) {
		c.callFar(24, 0x2639, Args().p(menuObject(c, menuBp, k))); // RestoreObjectBackground
		c.callFar(24, 0x17EA, Args().p(menuObject(c, menuBp, k))); // DrawObject
	}
	cursorOverBackBuffer(c, c.ss((uint16_t)(bp - 0x1396)), [&]() {
		for (int k = first; k <= last; k++)
			c.callFar(24, 0x041E, Args().p(menuObject(c, menuBp, k))); // PresentObjectRect
	});
	cursorShow(c);
}

// procedure SaveMenuClearSlotArea   (6:0519), nested
// Clears the save list box (413 x 100 at (140, 240), in the back buffer
// bands 2 and 3 and on the screen); the menu's word [-4] is the number of
// banks per 64K.
void SaveMenuClearSlotArea(Ctx &c) {
	uint16_t step = c.rw(c.ss(c.argW(4)), -4);
	cursorHide(c);
	clearBox(c, c.g16(g_backBands + 0xA), (uint16_t)(c.g16(g_backBands + 8) + 0x648C), 0x19D, 0x3C);
	clearBox(c, c.g16(g_backBands + 0xE), (uint16_t)(c.g16(g_backBands + 0xC) + 0x8C), 0x19D, 0x28);
	vesaBank(c, (uint16_t)(step * 2));
	clearBox(c, c.g16(g_window + 2), (uint16_t)(c.g16(g_window) + 0x588C), 0x19D, 0x43);
	vesaBank(c, (uint16_t)(step * 3));
	clearBox(c, c.g16(g_window + 2), (uint16_t)(c.g16(g_window) + 0xC), 0x19D, 0x21);
	cursorShow(c);
}

// procedure SaveMenuClearPreview   (6:05CE), nested
// Clears the preview box (160 x 100 at (93, 125)) on the screen and in the
// back buffer (the offsets ignore the window's and bands' own offsets).
void SaveMenuClearPreview(Ctx &c) {
	uint16_t step = c.rw(c.ss(c.argW(4)), -4);
	cursorHide(c);
	vesaBank(c, step);
	uint16_t win = c.g16(g_window + 2);
	clearBox(c, win, 0x33DD, 0xA0, 0x52);
	vesaBank(c, (uint16_t)(step * 2));
	clearBox(c, win, 0x00DD, 0xA0, 0x12);
	clearBox(c, c.g16(g_backBands + 6), 0x39DD, 0xA0, 0x4D);
	clearBox(c, c.g16(g_backBands + 0xA), 0x005D, 0xA0, 0x17);
	cursorShow(c);
}

// procedure MenuText(slot: Byte; x, y: Integer; s: String; colour: Byte;
//   screen: Boolean)   (6:0FD0), nested
// A text object for the menu (text slot `slot`), built from the font
// without the overlap codes, drawn (MenuDrawObjectSprite) into the back
// buffer or onto the screen. The menu's word [-0x7EB6] sums the widths of
// the texts typed so far; past 400 the text is not drawn and the last
// character of the name ([-0x7EB2]) is deleted again. With `record`, the
// width goes to the name's width table ([-0x7FD2 + 2 * length]). The sprite
// memory is freed again afterwards.
void MenuText(Ctx &c) {
	uint16_t menuBp = c.argW(4);
	std::string s = c.pstr(c.argP(10));
	if (s.empty())
		return;
	uint8_t slot = c.argB(18), len = (uint8_t)s.size();
	uint8_t objNo = (uint8_t)(c.g8(g_textFirstObj) + slot - 1);
	uint16_t slotRec = (uint16_t)(g_textSlots + slot * 3);
	c.s16(slotRec, (uint16_t)((uint16_t)(len * 18) * 18));
	c.s8((uint16_t)(slotRec + 2), objNo);
	Ptr o = gameObject(c, objNo);
	uint32_t mem = c.callFar(9, 0x3E99, Args().w(c.g8(g_allocFlagMenu)).d(c.g16(slotRec))); // MemAlloc
	c.wd(o, obj::FRAMES + 4, mem);
	uint16_t width = buildTextSprite(c, s, c.argB(8), Ptr{(uint16_t)mem, (uint16_t)(mem >> 16)}, false);
	c.s16(g_textWidth, width);
	c.wb(o, obj::HEIGHT, 18);
	c.wb(o, obj::CHANGED, 1);
	c.wb(o, obj::FRAME, 1);
	c.wb(o, obj::DEPTH, 0);
	c.wb(o, obj::LAYER, 0);
	c.ww(o, obj::CHANCE, 0);
	c.wd(o, obj::ORIGIN, 0);
	c.ww(o, obj::PERIOD, 1);
	c.wb(o, obj::MODE, 6);
	c.wb(o, obj::EXTRA, 0);
	c.wb(o, obj::MASKED, 1);
	Ptr total = c.ss((uint16_t)(menuBp - 0x7EB6)), name = c.ss((uint16_t)(menuBp - 0x7EB2));
	c.ww(total, 0, (uint16_t)(c.rw(total) + width));
	if (c.rw(total) < 400) {
		c.ww(o, obj::WIDTH, width);
		if (c.argB(20))
			c.ww(c.ss((uint16_t)(menuBp + c.rb(name) * 2 - 0x7FD2)), 0, width);
		uint16_t x = c.argW(16);
		c.callFar(24, 0x3DAB, Args().p(o).w(x).w(c.argW(14))); // ObjectSetPos
		c.ww(o, obj::X, x);
		c.wd(o, obj::FRAMES, c.rd(o, obj::POS));
		c.callNear(6, 0x0EA9, Args().p(o).w(c.argB(6)).w(menuBp)); // MenuDrawObjectSprite
		c.ww(c.ss((uint16_t)(menuBp - 0x7EB8)), 0, c.rw(total));
	} else {
		c.callFar(25, 0x0F5D, Args().p(name).w(c.rb(name)).w(1)); // SYS_Delete(name, Length(name), 1)
		c.ww(total, 0, (uint16_t)(c.rw(total) - width));
	}
	c.callFar(9, 0x3EF6, Args().d(c.rd(o, obj::FRAMES + 4))); // MemFree
}

// The save name being typed, in GameMenu's frame
constexpr int16_t NAME = -0x7EB2;         // String[130]
constexpr int16_t NAME_LAST = -0x7EB4;    // String[1]: the last character typed
constexpr int16_t NAME_SHOWN_W = -0x7EB8; // word: width drawn so far
constexpr int16_t NAME_TOTAL_W = -0x7EB6; // word: width of all characters
constexpr int16_t NAME_WIDTHS = -0x7FD2;  // word[]: width of character i at +2*i
constexpr int16_t NAME_REDRAW = -0x7EC9;  // byte
constexpr int16_t NAME_ENTER = -0x7B2E;   // byte: Enter pressed

// scan code -> character (German layout, capitals; CP437 umlauts)
const std::pair<uint8_t, uint8_t> kNameKeys[] = {
	{0x10, 'Q'}, {0x11, 'W'}, {0x12, 'E'}, {0x13, 'R'}, {0x14, 'T'}, {0x15, 'Z'}, {0x16, 'U'},
	{0x17, 'I'}, {0x18, 'O'}, {0x19, 'P'}, {0x1E, 'A'}, {0x1F, 'S'}, {0x20, 'D'}, {0x21, 'F'},
	{0x22, 'G'}, {0x23, 'H'}, {0x24, 'J'}, {0x25, 'K'}, {0x26, 'L'}, {0x2C, 'Y'}, {0x2D, 'X'},
	{0x2E, 'C'}, {0x2F, 'V'}, {0x30, 'B'}, {0x31, 'N'}, {0x32, 'M'}, {0x39, ' '}, {0x1A, 0x9A},
	{0x0C, '?'}, {0x27, 0x99}, {0x28, 0x8E}, {0x0B, '='}, {0x02, '!'}, {0x03, '"'}, {0x04, '3'},
	{0x05, '$'}, {0x06, '5'}, {0x07, '6'}, {0x08, '/'}, {0x34, ':'}, {0x33, ';'}, {0x35, '-'},
	{0x09, '('}, {0x0A, ')'}, {0x1B, '*'}, {0x2B, '\''},
};
// the same key without shift, for the characters in the set at 6:1358
const std::pair<uint8_t, uint8_t> kUnshifted[] = {
	{'*', '+'}, {'\'', '#'}, {';', ','}, {'"', '2'}, {'$', '4'}, {'(', '8'}, {')', '9'}, {'/', '7'},
	{'=', '0'}, {0x9A, 0x81}, {0x99, 0x94}, {0x8E, 0x84}, {'?', 0xE1}, {':', '.'}, {'!', '1'},
};

// procedure SaveNameHandleKey(scan: Byte)   (6:1378), nested
// A key in the save name: a character is appended (lower case without
// shift; for the characters in the set at 6:1358 their unshifted key);
// Backspace removes the last one (and its width), Del clears the name and
// its line (colour 0x15, on the screen and in the back buffer), Enter sets
// the menu's flag.
void SaveNameHandleKey(Ctx &c) {
	uint16_t menuBp = c.argW(4);
	auto at = [&](int16_t off) { return c.ss((uint16_t)(menuBp + off)); };
	uint8_t key = c.argB(6), ch = 0;
	for (auto &k : kNameKeys)
		if (k.first == key)
			ch = k.second;
	if (key == 0x53) { // Del
		c.wb(at(NAME), 0, 0);
		c.ww(at(NAME_SHOWN_W), 0, 0);
		c.ww(at(NAME_TOTAL_W), 0, 0);
		vesaBank(c, (uint16_t)(c.rw(at(-4)) * 2));
		uint32_t win = c.m.selBase(c.g16(g_window + 2)), back = c.m.selBase(c.g16(g_backBands + 0xA));
		uint16_t w = (uint16_t)(c.g16(g_window) - 0x4374), b = (uint16_t)(c.g16(g_backBands + 8) - 0x3774);
		for (int y = 0; y < 0x14; y++, w = (uint16_t)(w + 640), b = (uint16_t)(b + 640))
			for (uint16_t i = 0; i < 0x19D; i++) {
				c.m.write8(win + (uint16_t)(w + i), 0x15);
				c.m.write8(back + (uint16_t)(b + i), 0x15);
			}
	} else if (key == 0x0E) { // Backspace
		ch = 0;
		c.wb(at(-0x7ECB), 0, 0);
		uint8_t len = c.rb(at(NAME));
		if (len <= 1) {
			c.wb(at(NAME), 0, 0);
			c.wb(at(NAME_LAST), 0, 0);
			c.ww(at(NAME_SHOWN_W), 0, 0);
			c.ww(at(NAME_TOTAL_W), 0, 0);
		} else {
			uint16_t w = c.rw(at((int16_t)(NAME_WIDTHS + len * 2)));
			c.ww(at(NAME_SHOWN_W), 0, (uint16_t)(c.rw(at(NAME_SHOWN_W)) - w));
			c.ww(at(NAME_TOTAL_W), 0, (uint16_t)(c.rw(at(NAME_TOTAL_W)) - w));
			c.callFar(25, 0x0F5D, Args().p(at(NAME)).w(len).w(1)); // SYS_Delete(name, len, 1)
			c.wb(at(NAME_LAST), 0, 0);
		}
		c.wb(at(NAME_REDRAW), 0, 1);
	} else if (key == 0x1C) { // Enter
		c.wb(at(NAME_ENTER), 0, 1);
	}
	bool shift = c.g8(g_shiftKey) == 0x2A || c.g8(g_shiftKey) == 0x36;
	if (!ch)
		return;
	if (c.rb(P(c.m.segSel[6], (uint16_t)(0x1358 + (ch >> 3)))) & (1 << (ch & 7))) {
		if (!shift)
			for (auto &k : kUnshifted)
				if (k.first == ch) {
					ch = k.second;
					break;
				}
	} else if (!shift)
		ch = (uint8_t)(ch + 0x20);
	std::string name = c.pstr(at(NAME)) + (char)ch;
	c.setPstr(at(NAME), name, 0x82);
	c.setPstr(at(NAME_LAST), std::string(1, (char)ch), 1);
	c.wb(at(NAME_REDRAW), 0, 1);
}

// procedure MenuNextSrcBand / MenuNextBackBand   (6:02E8, 6:0303)
// register helpers of the menu's blitters: the next back buffer band in DS:SI
// (or ES:DI), g_vramBank advanced
void menuNextBand(Ctx &c, int seg, int reg) {
	uint16_t band = (uint16_t)(c.g16(g_vramBank) + 4);
	c.s16(g_vramBank, band);
	c.cpu.loadSeg(seg, c.g16((uint16_t)(g_backBands + 2 + band)));
	c.cpu.set16(reg, (uint16_t)(c.entryR[reg] - 0xFA00));
}
void MenuNextSrcBand(Ctx &c) { menuNextBand(c, S_DS, R_SI); }
void MenuNextBackBand(Ctx &c) { menuNextBand(c, S_ES, R_DI); }

// procedure MenuDefineButton(name: string; index, cursor: Byte; x1, y1, x2,
//   y2: Integer; enabled: Byte; a, b: Word; c: Byte)   (6:065D), nested
// (the name is a value parameter and not used)
void MenuDefineButton(Ctx &c) {
	Ptr b = menuButton(c, c.argW(4), c.argB(24));
	c.wb(b, 1, c.argB(22));
	c.ww(b, BTN_X1, c.argW(20));
	c.ww(b, BTN_Y1, c.argW(18));
	c.ww(b, BTN_X2, c.argW(16));
	c.ww(b, BTN_Y2, c.argW(14));
	c.ww(b, 0xA, c.argW(10));
	c.ww(b, 0xC, c.argW(8));
	c.wb(b, 0xE, c.argB(6));
	c.wb(b, 0, c.argB(12));
}

// function MenuButtonAtMouse(count: Byte): Byte   (6:06CD), nested
// The pointer (mouse + hotspot) into g_pointerX/Y; the last enabled button
// 1..count containing it (the pointer as a signed, the edges as unsigned
// values), 0 if none.
void MenuButtonAtMouse(Ctx &c) {
	int16_t px = (int16_t)(c.g8(g_cursorHotX) + c.g16(g_mouseX));
	int16_t py = (int16_t)(c.g8(g_cursorHotY) + c.g16(g_mouseY));
	c.s16(g_pointerX, (uint16_t)px);
	c.s16(g_pointerY, (uint16_t)py);
	uint8_t found = 0, n = c.argB(6);
	for (int i = 1; i <= n; i++) {
		Ptr b = menuButton(c, c.argW(4), i);
		if (px >= (int32_t)c.rw(b, BTN_X1) && px <= (int32_t)c.rw(b, BTN_X2) && py >= (int32_t)c.rw(b, BTN_Y1) &&
		    py <= (int32_t)c.rw(b, BTN_Y2) && c.rb(b, 0))
			found = (uint8_t)i;
	}
	c.cpu.set16(R_AX, found);
	c.retB(found);
}

// procedure MenuApplySlider(button: Byte)   (6:07D6), nested
// Effects slider (buttons 3, 6, 9): g_sfxVolume = Round((x - 428) * 100 /
// 121); music slider (2, 5, 8): g_musicVolume = Round((x - 428) * 127 / 121),
// passed to MusicSetVolume when it changed. (The product is 16 bits.)
void MenuApplySlider(Ctx &c) {
	uint8_t b = c.argB(6);
	uint16_t menuBp = c.argW(4);
	auto scaled = [&](int k, uint16_t max) {
		int16_t v = (int16_t)(uint16_t)((uint16_t)(c.rw(menuSlider(c, menuBp, k), obj::X) - SLIDER_MIN) * max);
		return std::lround(v / 121.0);
	};
	if (b == 3 || b == 6 || b == 9) {
		c.s16(g_sfxVolume, (uint16_t)scaled(2, 100));
	} else if (b == 2 || b == 5 || b == 8) {
		c.s8(g_musicVolume, (uint8_t)scaled(1, 127));
		Ptr last = c.ss((uint16_t)(menuBp + MENU_LAST_MUSIC));
		if (c.g8(g_musicVolume) != c.rb(last)) {
			c.callFar(23, 0x22F0, Args().w(c.g8(g_musicVolume))); // MusicSetVolume
			c.wb(last, 0, c.g8(g_musicVolume));
		}
	}
}

// procedure MenuHandleSliders   (6:0975), nested
// While the left button is down on a slider: buttons 5..7 move its knob one
// pixel left, 8..10 one right (within 428..549); on the knob (2..4) it
// follows the pointer until released or off the track (clamped to the
// ends). The knob's button and its neighbours' edges move along; the knob
// is redrawn (DrawUiSprite) and the value applied.
void MenuHandleSliders(Ctx &c) {
	uint16_t menuBp = c.argW(4);
	auto btn = [&](int i) { return menuButton(c, menuBp, i); };
	auto add = [&](int i, uint16_t field, int d) { c.ww(btn(i), field, (uint16_t)(c.rw(btn(i), field) + d)); };
	auto redraw = [&](int k) {
		Ptr o = menuSlider(c, menuBp, k);
		c.callFar(24, 0x3DAB, Args().p(o).w(c.rw(o, obj::X)).w(c.rw(o, obj::Y))); // ObjectSetPos
		c.callFar(24, 0x3B16, Args().p(o).w(3));                                   // DrawUiSprite
		c.callNear(6, 0x07D6, Args().w(c.g8(g_hotspot)).w(menuBp));                 // MenuApplySlider
	};
	auto held = [&]() { return c.g8(g_mouseButton) == 1; };
	uint8_t h = c.g8(g_hotspot);
	if (h >= 5 && h <= 7 && held() && (int16_t)c.rw(menuSlider(c, menuBp, h - 4), obj::X) > SLIDER_MIN) {
		c.ww(menuSlider(c, menuBp, h - 4), obj::X, (uint16_t)(c.rw(menuSlider(c, menuBp, h - 4), obj::X) - 1));
		add(h, BTN_X2, -1);
		add(h + 3, BTN_X1, -1);
		add(h - 3, BTN_X1, -1);
		add(h - 3, BTN_X2, -1);
		redraw(h - 4);
	}
	h = c.g8(g_hotspot);
	if (h >= 8 && h <= 10 && held() && (int16_t)c.rw(menuSlider(c, menuBp, h - 7), obj::X) < SLIDER_MAX) {
		c.ww(menuSlider(c, menuBp, h - 7), obj::X, (uint16_t)(c.rw(menuSlider(c, menuBp, h - 7), obj::X) + 1));
		add(h, BTN_X1, 1);
		add(h - 3, BTN_X2, 1);
		add(h - 6, BTN_X1, 1);
		add(h - 6, BTN_X2, 1);
		redraw(h - 7);
	}
	h = c.g8(g_hotspot);
	if (!(h >= 2 && h <= 4 && held()))
		return;
	uint16_t lastX = c.g16(g_pointerX), lastY = c.g16(g_pointerY);
	while (held() && (int16_t)c.g16(g_pointerX) >= SLIDER_MIN && (int16_t)c.g16(g_pointerX) <= 0x233) {
		c.s16(g_pointerX, (uint16_t)(c.g8(g_cursorHotX) + c.g16(g_mouseX)));
		c.s16(g_pointerY, (uint16_t)(c.g8(g_cursorHotY) + c.g16(g_mouseY)));
		if (c.g16(g_pointerX) == lastX && c.g16(g_pointerY) == lastY) {
			c.poll(); // the original spins until the mouse moves
			continue;
		}
		h = c.g8(g_hotspot);
		int8_t d = (int8_t)(c.g16(g_pointerX) - lastX);
		Ptr o = menuSlider(c, menuBp, h - 1);
		int16_t x = (int16_t)(c.rw(o, obj::X) + d);
		if (x >= SLIDER_MIN && x <= SLIDER_MAX) {
			c.ww(o, obj::X, (uint16_t)x);
			add(h, BTN_X1, d);
			add(h, BTN_X2, d);
			add(h + 3, BTN_X2, d);
			add(h + 6, BTN_X1, d);
		} else if (d >= 0) { // to the right end
			c.ww(o, obj::X, SLIDER_MAX);
			c.ww(btn(h), BTN_X1, SLIDER_MAX);
			c.ww(btn(h), BTN_X2, 0x22F);
			c.ww(btn(h + 3), BTN_X2, 0x224);
			c.ww(btn(h + 6), BTN_X1, 0x22F);
		} else { // to the left end
			c.ww(o, obj::X, SLIDER_MIN);
			c.ww(btn(h), BTN_X1, SLIDER_MIN);
			c.ww(btn(h), BTN_X2, 0x1B7);
			c.ww(btn(h + 3), BTN_X2, SLIDER_MIN);
			c.ww(btn(h + 6), BTN_X1, 0x1B8);
		}
		redraw(h - 1);
		lastX = c.g16(g_pointerX);
		lastY = c.g16(g_pointerY);
	}
}

// procedure MenuCountSaveFiles   (6:3B95), nested in the menu
// Counts the save files: opens "save.001", "save.002", ... until one is
// missing and stores how many there are in the menu's local.
void MenuCountSaveFiles(Ctx &c) {
	constexpr int SEG = 6;
	Regs r = c.entryRegs();
	uint16_t parentBp = c.argW(4);
	uint16_t bp = c.frame(0x304).off;
	Ptr name = c.ss(bp - 0x100), number = c.ss(bp - 0x200), tmp = c.ss(bp - 0x304);
	Ptr done = c.ss(bp - 0x201), n = c.ss(bp - 0x204);
	Ptr file = c.ss((uint16_t)(parentBp + MENU_SAVE_FILE));
	c.wb(done, 0, 0);
	c.ww(n, 0, 1);
	do {
		// name := 'save.' + n as three digits with leading zeros
		c.callFar(25, 0x0DCF, Args().p(P(c.m.segSel[SEG], 0x3B8F)).p(name).w(0xFF)); // SYS_StrStore "save."
		c.callFar(25, 0x1B6C, Args().w(0).w(c.rw(n)).w(3).p(number).w(0xFF));       // SYS_StrLong
		for (int k = 1; k <= 2; k++)
			if (c.rb(number, k) == ' ')
				c.wb(number, k, '0');
		c.callFar(25, 0x0DB5, Args().p(tmp).p(name));         // SYS_StrLoad
		c.callFar(25, 0x0E34, Args().p(tmp).p(number));       // SYS_StrConcat
		c.callFar(25, 0x0DCF, Args().p(tmp).p(name).w(0xFF)); // SYS_StrStore
		c.callFar(25, 0x0ACA, Args().p(file).p(name));        // SYS_Assign
		r.bx = (uint16_t)c.cpu.r[R_BX];
		r.si = (uint16_t)c.cpu.r[R_SI];
		r.di = file.off;
		c.callRegs(25, 0x0B05, true, r, Args().p(file).w(SAVE_RECORD_SIZE)); // SYS_Reset
		r.ax = (uint16_t)c.callFar(25, 0x058A);                               // SYS_IOResult
		if (r.ax == 0)
			c.callFar(25, 0x0B86, Args().p(file)); // SYS_Close
		else
			c.wb(done, 0, 1);
		c.ww(n, 0, (uint16_t)(c.rw(n) + 1));
	} while (!c.rb(done));
	c.ww(c.ss((uint16_t)(parentBp + MENU_SAVE_COUNT)), 0, (uint16_t)(c.rw(n) - 2));
	c.cpu.loadSeg(S_ES, r.es);
}

Register reg({
	{"MenuCountSaveFiles", 6, 0x3B95, 2, NEAR, MenuCountSaveFiles},
	{"MenuNextSrcBand", 6, 0x02E8, 0, NEAR, MenuNextSrcBand},
	{"MenuRedrawButton", 6, 0x0320, 6, NEAR, MenuRedrawButton},
	{"MenuText", 6, 0x0FD0, 18, NEAR, MenuText},
	{"SaveNameHandleKey", 6, 0x1378, 4, NEAR, SaveNameHandleKey},
	{"SaveMenuClearSlotArea", 6, 0x0519, 2, NEAR, SaveMenuClearSlotArea},
	{"SaveMenuClearPreview", 6, 0x05CE, 2, NEAR, SaveMenuClearPreview},
	{"MenuNextBackBand", 6, 0x0303, 0, NEAR, MenuNextBackBand},
	{"MenuDefineButton", 6, 0x065D, 26, NEAR, MenuDefineButton},
	{"MenuButtonAtMouse", 6, 0x06CD, 4, NEAR | RET_AL, MenuButtonAtMouse},
	{"MenuApplySlider", 6, 0x07D6, 4, NEAR, MenuApplySlider},
	{"MenuHandleSliders", 6, 0x0975, 2, NEAR, MenuHandleSliders},
});

} // namespace
} // namespace native

// The options menu (segment 6).
#include <cmath>
#include <initializer_list>
#include <string>
#include <utility>

#include "game.h"
#include "globals.h"
#include "calls.h"
#include "flags.h"
#include "native.h"
#include "rooms.h"
#include "../host.h"
#include "../vfs.h"
#include "../machine.h"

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

// `rows` lines of `n` bytes v at sel:off, lines 640 apart
void fillBox(Ctx &c, uint16_t sel, uint16_t off, uint16_t n, int rows, uint8_t v) {
	uint32_t base = c.m.selBase(sel);
	for (int y = 0; y < rows; y++, off = (uint16_t)(off + 640))
		for (uint16_t i = 0; i < n; i++)
			c.m.write8(base + (uint16_t)(off + i), v);
}
void clearBox(Ctx &c, uint16_t sel, uint16_t off, uint16_t n, int rows) { fillBox(c, sel, off, n, rows, 0); }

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

// Assigns save file n: "save." + n with three digits, built with the RTL in
// the caller's string locals.
void assignSaveFile(Ctx &c, Ptr file, int32_t n, Ptr prefix, Ptr name, Ptr number, Ptr tmp) {
	c.callFar(25, 0x0DCF, Args().p(prefix).p(name).w(0xFF));            // SYS_StrStore "save."
	c.callFar(25, 0x1B6C, Args().d((uint32_t)n).w(3).p(number).w(0xFF)); // SYS_StrLong
	for (int k = 1; k <= 2; k++)
		if (c.rb(number, k) == ' ')
			c.wb(number, k, '0');
	c.callFar(25, 0x0DB5, Args().p(tmp).p(name));         // SYS_StrLoad
	c.callFar(25, 0x0E34, Args().p(tmp).p(number));       // SYS_StrConcat
	c.callFar(25, 0x0DCF, Args().p(tmp).p(name).w(0xFF)); // SYS_StrStore
	c.callFar(25, 0x0ACA, Args().p(file).p(name));        // SYS_Assign
}

// the same and Reset; returns IOResult
uint16_t openSaveFile(Ctx &c, Regs &r, Ptr file, int32_t n, Ptr prefix, Ptr name, Ptr number, Ptr tmp) {
	assignSaveFile(c, file, n, prefix, name, number, tmp);
	r.bx = (uint16_t)c.cpu.r[R_BX];
	r.si = (uint16_t)c.cpu.r[R_SI];
	r.di = file.off;
	c.callRegs(25, 0x0B05, true, r, Args().p(file).w(SAVE_RECORD_SIZE)); // SYS_Reset
	return (uint16_t)c.callFar(25, 0x058A);                              // SYS_IOResult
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
		r.ax = openSaveFile(c, r, file, c.rw(n), P(c.m.segSel[SEG], 0x3B8F), name, number, tmp);
		if (r.ax == 0)
			c.callFar(25, 0x0B86, Args().p(file)); // SYS_Close
		else
			c.wb(done, 0, 1);
		c.ww(n, 0, (uint16_t)(c.rw(n) + 1));
	} while (!c.rb(done));
	c.ww(c.ss((uint16_t)(parentBp + MENU_SAVE_COUNT)), 0, (uint16_t)(c.rw(n) - 2));
	c.cpu.loadSeg(S_ES, r.es);
}

// A save record (0x4D22 bytes, in the buffer at GameMenu's [-0x7FD4]):
//   +0x000 name (String[130])        +0x083 its character widths (word[130])
//   +0x187 97 random Real48 values   +0x3CD palette     +0x6CD preview
//   +0x4551 flags (956 bytes)        +0x490D inventory scroll
//   +0x490E hero object              +0x4C85, +0x4C87 hero x, y
//   +0x4C89 previous room            +0x4C8A, +0x4CBE overview position/from
//   +0x4C8B room                     +0x4C8C inventory items (50)
//   +0x4CBF hero layer saved by the overview
namespace rec {
constexpr uint16_t WIDTHS = 0x81, NOISE = 0x181, PALETTE = 0x3CD, PREVIEW = 0x6CD, FLAGS = 0x4551;
constexpr uint16_t INV_SCROLL = 0x490D, HERO = 0x490E, HERO_X = 0x4C85, HERO_Y = 0x4C87, PREV_ROOM = 0x4C89;
constexpr uint16_t OVERVIEW_POS = 0x4C8A, ROOM = 0x4C8B, ITEMS = 0x4C8B, OVERVIEW_FROM = 0x4CBE, HERO_LAYER = 0x4CBF;
} // namespace rec

// Not in the original, which ends with runtime error 100 at a save cut short:
// such a save is shown under this name (CP437) and not loaded.
const char DAMAGED_NAME[] = "- besch\x84" "digt -";

// After SYS_ReadRec: whether the record is a whole save. Takes the error away.
bool saveRecordGood(Ctx &c, Ptr buf) {
	if (c.g16(g_inOutRes)) {
		c.callFar(25, 0x058A); // SYS_IOResult
		return false;
	}
	uint8_t room = c.rb(buf, rec::ROOM);
	return c.rb(buf) <= 0x82 && room >= room::R01_SPACESHIP_COCKPIT && room <= room::R3E_SHIP_HOLD;
}

// a record for the list in place of a damaged one: the current game's
// palette (at GameMenu's [-0x7E2E]), a black preview
void damagedRecord(Ctx &c, uint16_t menuBp, Ptr buf) {
	for (uint16_t i = 0; i < SAVE_RECORD_SIZE; i++)
		c.wb(buf, i, 0);
	c.setPstr(buf, DAMAGED_NAME, 0x82);
	for (uint16_t i = 0; i < 768; i++)
		c.wb(buf, (uint16_t)(rec::PALETTE + i), c.rb(c.ss((uint16_t)(menuBp - 0x7E2E + i))));
}

// The save list: GameMenu's word [+0x7FAA] is the first save shown, the five
// names (String[130]) at [+0x6BC6 + i*0x83], their drawn widths at
// [+0x6BBC + 2i]; [-0x7FD4] points to a buffer for one save record, [-0x114A]
// to the preview picture (160 x 100), [-0xDD2] to the one of the current
// game, [-0x7E2E] its palette.
constexpr uint16_t LIST_FIRST = 0x7FAA, LIST_NAMES = 0x6BC6, LIST_WIDTHS = 0x6BBC;
constexpr uint16_t NAME_SIZE = 0x83;

// copies `rows` lines of n bytes, lines `srcPitch` / 640 apart (offsets wrap
// in their segments); returns the source offset after the last line
uint16_t copyBox(Ctx &c, Ptr src, uint16_t srcPitch, Ptr dst, uint16_t n, int rows) {
	uint32_t sb = c.m.selBase(src.sel), db = c.m.selBase(dst.sel);
	for (int y = 0; y < rows; y++) {
		for (uint16_t i = 0; i < n; i++)
			c.m.write8(db + (uint16_t)(dst.off + i), c.m.read8(sb + (uint16_t)(src.off + i)));
		src.off = (uint16_t)(src.off + srcPitch);
		dst.off = (uint16_t)(dst.off + 640);
	}
	return src.off;
}

// procedure SaveSlotList   (6:1B42), nested
// procedure ReadSaveSlotHeaders   (6:2104), nested (`headers`)
// Reads the names of the five saves from the first shown on (for the middle
// one, the selected, also palette, name widths and preview; a missing file
// selected shows the current game's), then redraws the five rows of the
// list (413 x 20 at (140, 240 + 20i)) from the background, the names in
// colour 0x3F; the selected row gets the background colour 0x15 under its
// text, its preview and palette are shown.
// ReadSaveSlotHeaders (the list scrolled before the first save): the
// widths are neither cleared nor kept from the selected save only, the
// first shown may be negative, and the row position goes to [bp + 0x6BB6]
// (above its frame, in the caller's: the original's bug).
void saveList(Ctx &c, bool headers) {
	Regs r = c.entryRegs();
	uint16_t menuBp = c.argW(4), bp = c.frame(headers ? 0x31A : 0x31C).off;
	auto at = [&](uint16_t off) { return c.ss((uint16_t)(menuBp + off)); };
	auto copyWidths = [&](Ptr buf) {
		for (int i = 1; i <= 0x82; i++)
			c.ww(at((uint16_t)(NAME_WIDTHS + 2 * i)), 0, c.rw(buf, (uint16_t)(0x81 + 2 * i)));
	};
	if (!headers) {
		for (int i = 1; i <= 0x82; i++)
			c.ww(at((uint16_t)(NAME_WIDTHS + 2 * i)), 0, 0);
	}
	uint16_t step = c.rw(at((uint16_t)-4));
	if (!headers)
		c.s16(g_winM1, c.g16(g_vesaWinSizeM1));
	uint16_t first = c.rw(at(LIST_FIRST)), last = (uint16_t)(first + 4);
	Ptr preview{ // set below; else the original's uninitialised local
	    c.rw(c.ss(bp), -0x20E), c.rw(c.ss(bp), -0x20C)};
	Ptr file = at(MENU_SAVE_FILE);
	int32_t nEnd = headers ? (int32_t)(int16_t)last : (int32_t)last;
	for (int32_t n = headers ? (int16_t)first : first; n <= nEnd; n++) {
		Ptr name = at((uint16_t)(LIST_NAMES + (uint16_t)(n - first) * NAME_SIZE));
		c.wb(name, 0, 0);
		bool selected = (uint16_t)n == (uint16_t)(first + 2);
		r.ax = openSaveFile(c, r, file, n, P(c.m.segSel[6], headers ? 0x20FE : 0x1B3C),
		                    c.ss((uint16_t)(bp - 0x104)), c.ss((uint16_t)(bp - 0x204)),
		                    c.ss((uint16_t)(bp - (headers ? 0x31A : 0x31C))));
		if (r.ax == 0) {
			Ptr buf{c.rw(at((uint16_t)-0x7FD4)), c.rw(at((uint16_t)-0x7FD2))};
			c.callFar(25, 0x0BBA, Args().p(file).p(buf)); // SYS_ReadRec
			if (!saveRecordGood(c, buf))
				damagedRecord(c, menuBp, buf);
			if (headers) {
				copyWidths(buf);
				c.callFar(25, 0x0DCF, Args().p(buf).p(name).w(0x82)); // SYS_StrStore
			}
			if (selected) {
				for (uint16_t i = 0; i < 768; i++)
					c.s8((uint16_t)(g_palette + i), c.rb(buf, (uint16_t)(0x3CD + i)));
				copyWidths(buf);
				preview = Ptr{c.rw(at((uint16_t)-0x114A)), c.rw(at((uint16_t)-0x1148))};
				c.callFar(9, 0x3F19, Args().p(Ptr{(uint16_t)(buf.off + 0x6CD), buf.sel}).p(preview).w(0x3E80)); // MemMove
			}
			if (!headers)
				c.callFar(25, 0x0DCF, Args().p(buf).p(name).w(0x82)); // SYS_StrStore
			c.callFar(25, 0x0B86, Args().p(file));                     // SYS_Close
		} else if (selected) {
			for (uint16_t i = 0; i < 768; i++)
				c.s8((uint16_t)(g_palette + i), c.rb(at((uint16_t)(-0x7E2E + i))));
			preview = Ptr{c.rw(at((uint16_t)-0xDD2)), c.rw(at((uint16_t)-0xDD0))};
		}
	}
	cursorHide(c);
	for (int k = 0; k <= 4; k++) {
		c.ww(at(NAME_TOTAL_W), 0, 0);
		uint16_t y = (uint16_t)(k * 20 + 0xF0);
		uint32_t pos = (uint32_t)y * 640 + 0x8C;
		uint16_t band = (uint16_t)(pos / 64000 * 4), bandOff = (uint16_t)(pos % 64000);
		auto keepPos = [&]() {
			if (headers)
				c.wd(c.ss(bp), 0x6BB6, pos);
		};
		keepPos();
		auto bandPtr = [&](uint16_t table) {
			Ptr p = c.gp((uint16_t)(table + band));
			return Ptr{(uint16_t)(p.off + bandOff), p.sel};
		};
		copyBox(c, bandPtr(g_bgBands), 640, bandPtr(g_backBands), 0x19D, 20);
		Ptr name = at((uint16_t)(LIST_NAMES + k * NAME_SIZE));
		Ptr width = at((uint16_t)(LIST_WIDTHS + 2 * k));
		if (!c.rb(name)) {
			c.ww(width, 0, 0);
		} else {
			c.callNear(6, 0x0FD0, Args().w(0).w(1).w(0x8C).w(y).p(name).w(0x3F).w(0).w(menuBp)); // MenuText
			c.ww(width, 0, c.g16(g_textWidth));
		}
		if (k == 2) {
			// the selected row: background 0x15 under the text (not the
			// row's last byte, the original's scan stops there)
			uint32_t bb = c.m.selBase(c.g16(g_backBands + 0xA));
			uint16_t di = (uint16_t)(c.g16(g_backBands + 8) - 0x3774);
			for (int row = 0; row < 20; row++, di = (uint16_t)(di + 640))
				for (uint16_t i = 0; i < 0x19D; i++)
					if (c.m.read8(bb + (uint16_t)(di + i)) == 0)
						c.m.write8(bb + (uint16_t)(di + i), 0x15);
			// the preview into the back buffer (bands 1 and 2) ...
			uint16_t si = copyBox(c, preview, 160, P(c.g16(g_backBands + 6), 0x39DD), 160, 0x4D);
			copyBox(c, Ptr{si, preview.sel}, 160, P(c.g16(g_backBands + 0xA), 0x5D), 160, 0x17);
			// ... its palette at the next retrace ...
			while (c.in8(0x3DA) & 8) {
			}
			while (!(c.in8(0x3DA) & 8)) {
			}
			for (int i = 0; i < 256; i++) {
				c.out8(0x3C8, (uint8_t)i);
				for (int j = 0; j < 3; j++)
					c.out8(0x3C9, c.rb(P(c.m.segSel[26], (uint16_t)(g_palette + 3 * i + j))));
			}
			// ... and onto the screen
			uint16_t win = c.g16(g_window + 2);
			vesaBank(c, step);
			si = copyBox(c, preview, 160, P(win, 0x33DD), 160, 0x52);
			vesaBank(c, (uint16_t)(step * 2));
			copyBox(c, Ptr{si, preview.sel}, 160, P(win, 0x00DD), 160, 0x12);
		}
		// the row to the screen
		keepPos();
		uint32_t winSize = (uint32_t)c.g16(g_winM1) + 1;
		uint16_t bank = (uint16_t)(pos / winSize);
		vesaBank(c, bank);
		Ptr w = c.gp(g_window);
		uint32_t wb = c.m.selBase(w.sel);
		uint16_t di = (uint16_t)(w.off + pos % winSize);
		Ptr src = bandPtr(g_backBands);
		uint32_t sb = c.m.selBase(src.sel);
		uint16_t si = src.off;
		for (int row = 0; row < 20; row++) {
			for (uint16_t i = 0; i < 0x19D; i++)
				c.m.write8(wb + (uint16_t)(di + i), c.m.read8(sb + (uint16_t)(si + i)));
			di = (uint16_t)(di + 0x19D);
			si = (uint16_t)(si + 0x19D + 0xE3);
			if ((uint32_t)di + 0xE3 > 0xFFFF) {
				bank = (uint16_t)(bank + 0x10000u / c.g16(g_winM1));
				vesaBank(c, bank);
			}
			di = (uint16_t)(di + 0xE3);
		}
	}
	cursorShow(c);
	c.cpu.loadSeg(S_ES, c.g16(g_window + 2));
}
void SaveSlotList(Ctx &c) { saveList(c, false); }
void ReadSaveSlotHeaders(Ctx &c) { saveList(c, true); }

// procedure SaveNameInput   (6:17E6), nested
// Typing the name of the selected save (row 2 of the list, y 280): the row
// filled with colour 0x15 in the clean background, the name taken over
// unless the slot was empty, then once per frame: keys (a held key repeats
// after 8 frames, then every 2), the last character typed drawn behind the
// text, the blinking cursor (object at [-0x4F42], every third frame) after
// it; until Enter or quit. Afterwards the row's background comes back from
// the clean copy 50 lines below, and the screen into the back buffer.
void SaveNameInput(Ctx &c) {
	uint16_t menuBp = c.argW(4);
	c.frame(4);
	auto at = [&](int16_t off) { return c.ss((uint16_t)(menuBp + off)); };
	uint16_t step = c.rw(at(-4));
	constexpr uint16_t ROW = 0x10000 - 0x3774; // (140, 280) in band 2
	fillBox(c, c.g16(g_bgBands + 0xA), (uint16_t)(c.g16(g_bgBands + 8) + ROW), 0x19D, 20, 0x15);
	uint16_t selWidth = c.rw(at((int16_t)(LIST_WIDTHS + 4)));
	if (selWidth)
		c.callFar(25, 0x0DCF, Args().p(at((int16_t)(LIST_NAMES + 2 * NAME_SIZE))).p(at(NAME)).w(0x82)); // SYS_StrStore
	else
		c.wb(at(NAME), 0, 0);
	uint8_t lastKey = c.g8(g_key);
	c.ww(at(NAME_SHOWN_W), 0, selWidth);
	c.ww(at(NAME_TOTAL_W), 0, selWidth);
	if (selWidth && c.pstr(at(NAME)) == DAMAGED_NAME)
		c.callNear(6, 0x1378, Args().w(0x53).w(menuBp)); // SaveNameHandleKey: Del, a new name
	Ptr repeat = at(-0x7ECB);
	c.wb(repeat, 0, 0);
	c.wb(at(NAME_REDRAW), 0, 0);
	Ptr cursor = at(-0x4F42);
	auto cursorX = [&]() { return (uint16_t)(c.rw(at(NAME_SHOWN_W)) + 0x8C); };
	objectInit(c, cursor, {cursorX(), 0x118}, 0, 1, 0, 0, 1, 1);
	c.callFar(24, 0x3DAB, Args().p(cursor).w(cursorX()).w(0x118)); // ObjectSetPos
	c.callFar(24, 0x17EA, Args().p(cursor));                        // DrawObject
	c.callFar(24, 0x041E, Args().p(cursor));                        // PresentObjectRect
	do {
		if (lastKey == c.g8(g_key)) { // held
			c.wb(repeat, 0, (uint8_t)(c.rb(repeat) + 1));
			lastKey = c.g8(g_key);
			if (c.rb(repeat) == 8) {
				c.callNear(6, 0x1378, Args().w(lastKey).w(menuBp)); // SaveNameHandleKey
				c.wb(at(-0x7ECB), 0, 6);
			}
		} else {
			lastKey = c.g8(g_key);
			c.callNear(6, 0x1378, Args().w(lastKey).w(menuBp)); // SaveNameHandleKey
			c.wb(at(-0x7ECB), 0, 0);
		}
		c.s16(g_frameCounter, (uint16_t)(c.g16(g_frameCounter) + 1));
		bool redraw = c.rb(at(NAME_REDRAW)) != 0;
		if (redraw) {
			c.callFar(24, 0x2639, Args().p(cursor)); // RestoreObjectBackground
			c.callFar(24, 0x041E, Args().p(cursor)); // PresentObjectRect
			c.callNear(6, 0x0FD0, Args().w(1).w(1).w((uint16_t)(c.rw(at(NAME_TOTAL_W)) + 0x8C)).w(0x118).p(at(NAME_LAST))
			                          .w(0x3F).w(1).w(menuBp)); // MenuText
		}
		if (c.g16(g_frameCounter) % 3 == 0)
			c.wb(cursor, obj::LAYER, c.rb(cursor, obj::LAYER) != 3 ? 3 : 1);
		c.callFar(24, 0x3DAB, Args().p(cursor).w(cursorX()).w(0x118)); // ObjectSetPos
		c.wd(cursor, obj::FRAMES, c.rd(cursor, obj::POS));
		c.callFar(24, 0x2639, Args().p(cursor)); // RestoreObjectBackground
		if (c.rb(cursor, obj::LAYER) == 3)
			c.callFar(24, 0x17EA, Args().p(cursor)); // DrawObject
		c.callFar(24, 0x041E, Args().p(cursor));     // PresentObjectRect
		if (redraw)
			c.wb(at(NAME_REDRAW), 0, 0);
		c.s8(g_frameDone, 1);
		while (!c.g8(g_frameFlag))
			c.poll();
		c.s8(g_frameDone, 0);
		c.s8(g_frameFlag, 0);
	} while (!c.rb(at(NAME_ENTER)) && !c.g8(g_quit));
	c.callFar(24, 0x2639, Args().p(cursor)); // RestoreObjectBackground
	c.callFar(24, 0x041E, Args().p(cursor)); // PresentObjectRect
	uint16_t bg = c.g16(g_bgBands + 0xA), bgOff = c.g16(g_bgBands + 8);
	copyBox(c, P(bg, (uint16_t)(bgOff + 0x7D8C)), 640, P(bg, (uint16_t)(bgOff + ROW)), 0x19D, 20);
	vesaBank(c, (uint16_t)(step * 2));
	uint16_t back = c.g16(g_backBands + 0xA);
	copyBox(c, P(c.g16(g_window + 2), (uint16_t)(c.g16(g_window) - 0x4374)), 640,
	        P(back, (uint16_t)(c.g16(g_backBands + 8) + ROW)), 0x19D, 20);
	c.cpu.loadSeg(S_ES, back);
}

// The selected save (first shown + 2) assigned; a new one past the last
// counts (GameMenu's word [+0x6BBA]).
void assignSelectedSave(Ctx &c, uint16_t menuBp, uint16_t bp, Ptr prefix) {
	auto at = [&](uint16_t off) { return c.ss((uint16_t)(menuBp + off)); };
	int32_t n = (int16_t)(c.rw(at(LIST_FIRST)) + 2);
	if (n > (int32_t)c.rw(at(MENU_SAVE_COUNT)))
		c.ww(at(MENU_SAVE_COUNT), 0, (uint16_t)(c.rw(at(MENU_SAVE_COUNT)) + 1));
	assignSaveFile(c, at(MENU_SAVE_FILE), n, prefix, c.ss((uint16_t)(bp - 0x100)), c.ss((uint16_t)(bp - 0x200)),
	               c.ss((uint16_t)(bp - 0x312)));
}

// procedure SaveGame   (6:26A5), nested
// Writes the selected save: name and widths, room, hero, flags, inventory,
// the current game's palette and preview, and random filler.
void SaveGame(Ctx &c) {
	Regs r = c.entryRegs();
	uint16_t menuBp = c.argW(4), bp = c.frame(0x312).off;
	auto at = [&](uint16_t off) { return c.ss((uint16_t)(menuBp + off)); };
	assignSelectedSave(c, menuBp, bp, P(c.m.segSel[6], 0x269F));
	Ptr file = at(MENU_SAVE_FILE);
	r.bx = (uint16_t)c.cpu.r[R_BX];
	r.si = (uint16_t)c.cpu.r[R_SI];
	r.di = file.off;
	c.callRegs(25, 0x0B0E, true, r, Args().p(file).w(SAVE_RECORD_SIZE)); // SYS_Rewrite
	c.callFar(25, 0x0591);                                                // SYS_IOCheck
	Ptr buf{c.rw(at((uint16_t)-0x7FD4)), c.rw(at((uint16_t)-0x7FD2))};
	c.callFar(25, 0x0DCF, Args().p(at(NAME)).p(buf).w(0x82)); // SYS_StrStore
	c.wb(buf, rec::ROOM, c.g8(g_room));
	c.wb(buf, rec::INV_SCROLL, c.g8(g_inventoryScroll));
	c.wb(buf, rec::PREV_ROOM, c.g8(g_prevRoom));
	c.callFar(25, 0x0C88, Args().p(c.ds(g_hero)).p(Ptr{(uint16_t)(buf.off + rec::HERO), buf.sel}).w(obj::SIZE)); // SYS_Move
	c.ww(buf, rec::HERO_X, c.g16(g_heroX));
	c.ww(buf, rec::HERO_Y, c.g16(g_heroY));
	c.wb(buf, rec::OVERVIEW_POS, c.g8(g_overviewPos));
	c.wb(buf, rec::OVERVIEW_FROM, c.g8(g_overviewFrom));
	c.wb(buf, rec::HERO_LAYER, c.g8(g_savedHeroLayer));
	for (uint16_t i = 0; i <= 0x3BB; i++)
		c.wb(buf, (uint16_t)(rec::FLAGS + i), c.g8((uint16_t)(g_flags + i)));
	for (uint16_t i = 0; i < 768; i++)
		c.wb(buf, (uint16_t)(rec::PALETTE + i), c.rb(at((uint16_t)(-0x7E2E + i))));
	for (uint16_t i = 1; i <= 50; i++)
		c.wb(buf, (uint16_t)(rec::ITEMS + i), c.g8((uint16_t)(g_invItems + i)));
	for (uint16_t i = 1; i <= 0x61; i++) { // Random(443) * k - c as Real48: noise
		c.callFar(25, 0x19E7, Args().w(0x1BB)); // SYS_Random
		r.ax = (uint16_t)c.cpu.r[R_AX];
		r.bx = (uint16_t)c.cpu.r[R_BX];
		r.dx = 0;
		c.callRegs(25, 0x154E, true, r); // SYS_LongToReal
		r.cx = 0x5283;
		r.si = 0x1EB8;
		r.di = 0x2B85;
		c.callRegs(25, 0x153A, true, r); // SYS_RealMul
		r.cx = 0x86;
		r.si = 0;
		r.di = 0x7000;
		c.callRegs(25, 0x152E, true, r); // SYS_RealSub
		uint16_t o = (uint16_t)(rec::NOISE + i * 6);
		c.ww(buf, o, r.ax);
		c.ww(buf, (uint16_t)(o + 2), r.bx);
		c.ww(buf, (uint16_t)(o + 4), r.dx);
	}
	for (int i = 1; i <= 0x82; i++)
		c.ww(buf, (uint16_t)(rec::WIDTHS + 2 * i), c.rw(at((uint16_t)(NAME_WIDTHS + 2 * i))));
	Ptr current{c.rw(at((uint16_t)-0xDD2)), c.rw(at((uint16_t)-0xDD0))};
	c.callFar(9, 0x3F19, Args().p(current).p(Ptr{(uint16_t)(buf.off + rec::PREVIEW), buf.sel}).w(0x3E80)); // MemMove
	c.callFar(25, 0x0BC1, Args().p(file).p(buf)); // SYS_WriteRec
	c.callFar(25, 0x0591);                        // SYS_IOCheck
	c.callFar(25, 0x0B86, Args().p(file));        // SYS_Close
	c.cpu.set16(R_AX, (uint16_t)c.callFar(25, 0x0591)); // SYS_IOCheck
	c.cpu.loadSeg(S_ES, buf.sel);
}

// procedure QuickSave   (6:0016)
// F2: the game into "save.001" as "QUICK-SAVE", with a thumbnail of the
// screen (MakeSaveThumbnail into a local object), filler i / 8 and all
// name widths 0x4C.
void QuickSave(Ctx &c) {
	Regs r = c.entryRegs();
	uint16_t bp = c.frame(0x50E).off;
	Ptr file = c.ss((uint16_t)(bp - 0x50E)), name = c.ss((uint16_t)(bp - 0x100));
	c.callFar(25, 0x0DCF, Args().p(P(c.m.segSel[6], 0x0002)).p(name).w(0xFF)); // SYS_StrStore "save.001"
	c.callFar(25, 0x0ACA, Args().p(file).p(name));                              // SYS_Assign
	r.ax = (uint16_t)c.cpu.r[R_AX];
	r.dx = (uint16_t)c.cpu.r[R_DX];
	r.bx = (uint16_t)c.cpu.r[R_BX];
	r.cx = (uint16_t)c.cpu.r[R_CX];
	r.si = (uint16_t)c.cpu.r[R_SI];
	r.di = (uint16_t)c.cpu.r[R_DI];
	c.callRegs(25, 0x033E, true, r, Args().w(SAVE_RECORD_SIZE)); // SYS_GetMem
	Ptr buf{r.ax, r.dx};
	c.callFar(25, 0x0DCF, Args().p(P(c.m.segSel[6], 0x000B)).p(buf).w(0x82)); // SYS_StrStore "QUICK-SAVE"
	c.wb(buf, rec::ROOM, c.g8(g_room));
	c.wb(buf, rec::INV_SCROLL, c.g8(g_inventoryScroll));
	c.callFar(25, 0x0C88, Args().p(c.ds(g_hero)).p(Ptr{(uint16_t)(buf.off + rec::HERO), buf.sel}).w(obj::SIZE)); // SYS_Move
	r.bx = (uint16_t)c.cpu.r[R_BX];
	c.wb(buf, rec::PREV_ROOM, c.g8(g_prevRoom));
	c.ww(buf, rec::HERO_X, c.g16(g_heroX));
	c.ww(buf, rec::HERO_Y, c.g16(g_heroY));
	c.wb(buf, rec::OVERVIEW_POS, c.g8(g_overviewPos));
	c.wb(buf, rec::OVERVIEW_FROM, c.g8(g_overviewFrom));
	c.wb(buf, rec::HERO_LAYER, c.g8(g_savedHeroLayer));
	for (uint16_t i = 0; i <= 0x3BB; i++)
		c.wb(buf, (uint16_t)(rec::FLAGS + i), c.g8((uint16_t)(g_flags + i)));
	for (uint16_t i = 0; i < 768; i++)
		c.wb(buf, (uint16_t)(rec::PALETTE + i), c.g8((uint16_t)(g_palette + i)));
	for (uint16_t i = 1; i <= 50; i++)
		c.wb(buf, (uint16_t)(rec::ITEMS + i), c.g8((uint16_t)(g_invItems + i)));
	for (uint16_t i = 1; i <= 0x61; i++) { // i / 8 as Real48
		r.ax = i;
		r.dx = 0;
		c.callRegs(25, 0x154E, true, r); // SYS_LongToReal
		r.cx = 0x84;
		r.si = 0;
		r.di = 0x1000;
		c.callRegs(25, 0x1540, true, r); // SYS_RealDiv
		uint16_t o = (uint16_t)(rec::NOISE + i * 6);
		c.ww(buf, o, r.ax);
		c.ww(buf, (uint16_t)(o + 2), r.bx);
		c.ww(buf, (uint16_t)(o + 4), r.dx);
	}
	r.es = buf.sel;
	for (int i = 1; i <= 0x82; i++)
		c.ww(buf, (uint16_t)(rec::WIDTHS + 2 * i), 0x4C);
	// the thumbnail: frame 1 of a local object
	uint32_t thumb = c.callFar(9, 0x3E99, Args().w(c.g8(0x001A)).d(0x3E80)); // MemAlloc
	c.wd(c.ss(bp), -0x47E, thumb);
	c.callFar(22, 0x2DA5, Args().p(c.ss((uint16_t)(bp - 0x48E)))); // MakeSaveThumbnail
	c.callFar(9, 0x3F19, Args().d(thumb).p(Ptr{(uint16_t)(buf.off + rec::PREVIEW), buf.sel}).w(0x3E80)); // MemMove
	c.callFar(9, 0x3EF6, Args().d(thumb)); // MemFree
	r.bx = (uint16_t)c.cpu.r[R_BX];
	r.si = (uint16_t)c.cpu.r[R_SI];
	r.di = file.off;
	c.callRegs(25, 0x0B0E, true, r, Args().p(file).w(SAVE_RECORD_SIZE)); // SYS_Rewrite
	c.callFar(25, 0x0BC1, Args().p(file).p(buf));                         // SYS_WriteRec
	c.callFar(25, 0x0B86, Args().p(file));                                // SYS_Close
	c.cpu.set16(R_AX, (uint16_t)c.callFar(25, 0x0358, Args().p(buf).w(SAVE_RECORD_SIZE))); // SYS_FreeMem
	c.cpu.loadSeg(S_ES, r.es);
	// is the file really there?
	std::string path;
	bool ok = false;
	if (FILE *f = c.m.vfs.openHost("save.001", false, false, path)) {
		ok = fseek(f, 0, SEEK_END) == 0 && ftell(f) == (long)SAVE_RECORD_SIZE;
		fclose(f);
	}
	c.m.host.saved(ok);
}

// the current game's palette back (g_palIndex as the loop variable)
void menuRestorePalette(Ctx &c, uint16_t menuBp) {
	for (uint16_t i = 0; i < 768; i++)
		c.s8((uint16_t)(g_palette + i), c.rb(c.ss((uint16_t)(menuBp - 0x7E2E + i))));
	c.s16(g_palIndex, 0xFF);
}

// procedure LoadGame   (6:2A5C), nested
// Reads the selected save back (the hero only outside the overview, placed
// facing his direction); sets GameMenu's [-0x7561] when the breathing mask
// changed, [-0x7562], g_leaveRoom and g_justLoaded. A damaged save is
// refused with a message, the menu goes on as after No.
void LoadGame(Ctx &c) {
	Regs r = c.entryRegs();
	uint16_t menuBp = c.argW(4), bp = c.frame(0x312).off;
	auto at = [&](uint16_t off) { return c.ss((uint16_t)(menuBp + off)); };
	uint16_t count = c.rw(at(MENU_SAVE_COUNT));
	assignSelectedSave(c, menuBp, bp, P(c.m.segSel[6], 0x2A56));
	Ptr file = at(MENU_SAVE_FILE);
	r.bx = (uint16_t)c.cpu.r[R_BX];
	r.si = (uint16_t)c.cpu.r[R_SI];
	r.di = file.off;
	c.callRegs(25, 0x0B05, true, r, Args().p(file).w(SAVE_RECORD_SIZE)); // SYS_Reset
	c.callFar(25, 0x0591);                                               // SYS_IOCheck
	Ptr buf{c.rw(at((uint16_t)-0x7FD4)), c.rw(at((uint16_t)-0x7FD2))};
	c.callFar(25, 0x0BBA, Args().p(file).p(buf)); // SYS_ReadRec
	if (!saveRecordGood(c, buf)) {
		c.callFar(25, 0x0B86, Args().p(file)); // SYS_Close
		c.ww(at(MENU_SAVE_COUNT), 0, count);
		menuRestorePalette(c, menuBp);
		c.m.host.showError("Die Höhlenwelt-Saga", "Dieser Spielstand ist beschädigt und kann nicht geladen werden.\n"
		                                          "Das laufende Spiel geht weiter.");
		c.cpu.loadSeg(S_ES, r.es);
		return;
	}
	c.callFar(25, 0x0591);                        // SYS_IOCheck
	c.callFar(25, 0x0DCF, Args().p(buf).p(at(NAME)).w(0x82)); // SYS_StrStore
	c.s8(g_room, c.rb(buf, rec::ROOM));
	c.s8(g_inventoryScroll, c.rb(buf, rec::INV_SCROLL));
	c.s8(g_prevRoom, c.rb(buf, rec::PREV_ROOM));
	c.s8(g_overviewPos, c.rb(buf, rec::OVERVIEW_POS));
	c.s8(g_overviewFrom, c.rb(buf, rec::OVERVIEW_FROM));
	c.wb(at((uint16_t)-0x7EC7), 0, c.rb(buf, rec::HERO_LAYER));
	if (c.g8(g_room) != room::R05_CAVE_OVERVIEW) {
		c.callFar(25, 0x0C88, Args().p(Ptr{(uint16_t)(buf.off + rec::HERO), buf.sel}).p(c.ds(g_hero)).w(obj::SIZE)); // SYS_Move
		c.s16(g_heroX, c.rw(buf, rec::HERO_X));
		c.s16(g_heroY, c.rw(buf, rec::HERO_Y));
		c.s8(g_heroFrame, (uint8_t)(c.g8(g_heroDir) + 0x11));
		c.callFar(24, 0x3DAB, Args().p(c.ds(g_hero)).w(c.rw(buf, rec::HERO_X)).w(c.rw(buf, rec::HERO_Y))); // ObjectSetPos
	}
	uint8_t mask = c.g8(g_flags + flag::WEARING_BREATHING_MASK);
	for (uint16_t i = 0; i <= 0x3BB; i++)
		c.s8((uint16_t)(g_flags + i), c.rb(buf, (uint16_t)(rec::FLAGS + i)));
	for (uint16_t i = 1; i <= 50; i++)
		c.s8((uint16_t)(g_invItems + i), c.rb(buf, (uint16_t)(rec::ITEMS + i)));
	c.callFar(25, 0x0B86, Args().p(file)); // SYS_Close
	uint16_t ax = (uint16_t)c.callFar(25, 0x0591); // SYS_IOCheck
	ax = (uint16_t)((ax & 0xFF00) | c.g8(g_flags + flag::WEARING_BREATHING_MASK));
	if ((uint8_t)ax != mask)
		c.wb(at((uint16_t)-0x7561), 0, 1);
	c.s8(g_leaveRoom, 1);
	c.wb(at((uint16_t)-0x7562), 0, 1);
	c.s8(g_justLoaded, 1);
	c.cpu.set16(R_AX, ax);
	c.cpu.loadSeg(S_ES, r.es);
}

// GameMenu's main buttons: hotspots 11..21 are the menu objects 1..11 (frame
// 1 up, 2 pressed, 3 greyed out). 11 Save, 12 New game, 13 Load, 14 Intro,
// 15 Quit, 16 Back, 17 Yes, 18 No. [-0x7563] holds the question asked (12
// or 15), [-0x7562] closes the menu, [-0x7561] reloads the hero's sprites.
// The state of objects 1..11 and buttons 11..22 per mode:
void menuSetButtons(Ctx &c, uint16_t menuBp, const uint8_t (&frames)[11], const uint8_t (&enabled)[12]) {
	for (int k = 1; k <= 11; k++)
		c.wb(menuObject(c, menuBp, k), obj::FRAME, frames[k - 1]);
	for (int i = 11; i <= 22; i++)
		c.wb(menuButton(c, menuBp, i), 0, enabled[i - 11]);
	c.callNear(6, 0x0320, Args().w(1).w(10).w(menuBp)); // MenuRedrawButton
}

// the question "really?": only Yes and No active
void menuAsk(Ctx &c, uint16_t menuBp, uint8_t question) {
	static const uint8_t frames[11] = {3, 3, 3, 3, 3, 3, 1, 1, 3, 3, 3};
	static const uint8_t enabled[12] = {0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0};
	menuSetButtons(c, menuBp, frames, enabled);
	c.wb(c.ss((uint16_t)(menuBp - 0x7563)), 0, question);
}

// The main buttons back after the save/load list (Save greyed out after the
// game's end unless `saveOn`): objects 1..8, buttons 11..18, redrawn.
void menuMainButtonsBack(Ctx &c, uint16_t menuBp, bool saveOn) {
	bool gameOver = c.g8(g_flags + flag::GAME_OVER) != 0, lowMem = c.g8(g_lowMemory) != 0;
	const uint8_t frames[8] = {(uint8_t)(gameOver && !saveOn ? 3 : 1), 1, 1, (uint8_t)(lowMem ? 3 : 1), 1,
	                           (uint8_t)(gameOver ? 3 : 1), 3, 3};
	const uint8_t enabled[8] = {!gameOver, 1, 1, !lowMem, 1, !gameOver, 0, 0};
	for (int k = 1; k <= 8; k++)
		c.wb(menuObject(c, menuBp, k), obj::FRAME, frames[k - 1]);
	for (int i = 11; i <= 18; i++)
		c.wb(menuButton(c, menuBp, i), 0, enabled[i - 11]);
	c.callNear(6, 0x0320, Args().w(1).w(7).w(menuBp)); // MenuRedrawButton
}

// Menu object k shown pressed while the button stays on it; whether it was
// released there.
bool menuPress(Ctx &c, uint16_t menuBp, int k) {
	Ptr o = menuObject(c, menuBp, k);
	c.wb(o, obj::FRAME, 2);
	c.callFar(24, 0x3B16, Args().p(o).w(3)); // DrawUiSprite
	uint8_t at;
	do
		at = (uint8_t)c.callNear(6, 0x06CD, Args().w(22).w(menuBp)); // MenuButtonAtMouse
	while (c.g8(g_mouseButton) == 1 && c.g8(g_hotspot) == at);
	c.wb(o, obj::FRAME, 1);
	c.callFar(24, 0x3B16, Args().p(o).w(3)); // DrawUiSprite
	return c.g8(g_hotspot) == at;
}

// Buttons of the save and load lists: 19 (object 9) up, 20 (10) ok,
// 21 (11) down, 22 the name row; after ok 17 (7) Yes, 18 (8) No.
enum { BTN_YES = 17, BTN_NO = 18, BTN_UP = 19, BTN_OK = 20, BTN_DOWN = 21, BTN_NAME = 22 };

// The Yes/No question after ok, until answered; `yes` runs on Yes, the
// palette comes back on No (and with `restoreOnYes` before Yes as well).
template <typename F>
void menuConfirm(Ctx &c, uint16_t menuBp, bool restoreOnYes, F yes) {
	Ptr close = c.ss((uint16_t)(menuBp - 0x7562));
	do {
		c.s8(g_hotspot, (uint8_t)c.callNear(6, 0x06CD, Args().w(22).w(menuBp))); // MenuButtonAtMouse
		if (c.g8(g_mouseButton) != 1)
			continue;
		if (c.g8(g_hotspot) == BTN_YES) {
			bool hit = menuPress(c, menuBp, 7);
			if (restoreOnYes)
				menuRestorePalette(c, menuBp);
			if (hit) {
				c.wb(close, 0, 1);
				yes();
			}
		} else if (c.g8(g_hotspot) == BTN_NO) {
			bool hit = menuPress(c, menuBp, 8);
			menuRestorePalette(c, menuBp);
			if (hit)
				c.wb(close, 0, 1);
		}
	} while (!c.rb(close));
}

// Down: while the selected save (first + 2) is not past the last one (for
// loading: an existing one).
void menuListDown(Ctx &c, uint16_t menuBp, bool load) {
	Ptr first = c.ss((uint16_t)(menuBp + LIST_FIRST));
	int16_t n = (int16_t)(c.rw(first) + 2);
	uint16_t count = c.rw(c.ss((uint16_t)(menuBp + MENU_SAVE_COUNT)));
	if (n < 0 || (load ? (uint16_t)n < count : (uint16_t)n <= count)) {
		if (menuPress(c, menuBp, 11)) {
			c.ww(first, 0, (uint16_t)(c.rw(first) + 1));
			c.callNear(6, 0x1B42, Args().w(menuBp)); // SaveSlotList
		}
	}
}

// procedure SaveMenu   (6:2CE9), nested
// The save list: up/down scroll it, a click on the name row starts typing,
// ok asks Yes (save) or No; either closes it.
void SaveMenu(Ctx &c) {
	Regs r = c.entryRegs();
	uint16_t menuBp = c.argW(4);
	c.frame(2);
	auto at = [&](int16_t off) { return c.ss((uint16_t)(menuBp + off)); };
	Ptr first = at((int16_t)LIST_FIRST), close = at(-0x7562);
	c.ww(first, 0, 0);
	c.callNear(6, 0x1B42, Args().w(menuBp)); // SaveSlotList
	menuSetButtons(c, menuBp, {3, 3, 3, 3, 3, 3, 3, 3, 1, 3, 1}, {0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 1});
	c.wb(close, 0, 0);
	do {
		c.s8(g_hotspot, (uint8_t)c.callNear(6, 0x06CD, Args().w(22).w(menuBp))); // MenuButtonAtMouse
		if (c.g8(g_mouseButton) != 1)
			continue;
		switch (c.g8(g_hotspot)) {
		case BTN_UP:
			if ((int16_t)c.rw(first) > 0 && menuPress(c, menuBp, 9)) {
				c.ww(first, 0, (uint16_t)(c.rw(first) - 1));
				c.callNear(6, 0x1B42, Args().w(menuBp)); // SaveSlotList
			}
			break;
		case BTN_OK:
			c.wb(menuObject(c, menuBp, 10), obj::FRAME, 3);
			c.wb(menuObject(c, menuBp, 7), obj::FRAME, 1);
			c.wb(menuObject(c, menuBp, 8), obj::FRAME, 1);
			c.wb(menuButton(c, menuBp, BTN_YES), 0, 1);
			c.wb(menuButton(c, menuBp, BTN_NO), 0, 1);
			c.wb(menuButton(c, menuBp, BTN_OK), 0, 0);
			c.callFar(24, 0x3B16, Args().p(menuObject(c, menuBp, 10)).w(3)); // DrawUiSprite
			c.callNear(6, 0x0320, Args().w(7).w(1).w(menuBp));               // MenuRedrawButton
			menuConfirm(c, menuBp, true, [&]() { c.callNear(6, 0x26A5, Args().w(menuBp)); }); // SaveGame
			menuMainButtonsBack(c, menuBp, true);
			break;
		case BTN_NAME:
			c.wb(menuObject(c, menuBp, 9), obj::FRAME, 3);
			c.wb(menuObject(c, menuBp, 11), obj::FRAME, 3);
			c.callNear(6, 0x0320, Args().w(9).w(2).w(menuBp)); // MenuRedrawButton
			c.callFar(5, 0x2DB6);                              // CursorHide
			c.callFar(5, 0x2CD6);                              // CursorBankOffset
			c.callNear(6, 0x17E6, Args().w(menuBp));           // SaveNameInput
			r.si = (uint16_t)c.cpu.r[R_SI];
			c.wb(menuButton(c, menuBp, BTN_UP), 0, 0);
			c.wb(menuButton(c, menuBp, BTN_OK), 0, 1);
			c.wb(menuButton(c, menuBp, BTN_DOWN), 0, 0);
			c.wb(menuButton(c, menuBp, BTN_NAME), 0, 0);
			c.wb(menuObject(c, menuBp, 9), obj::FRAME, 3);
			c.wb(menuObject(c, menuBp, 10), obj::FRAME, 1);
			c.wb(menuObject(c, menuBp, 11), obj::FRAME, 3);
			c.callRegs(5, 0x2D83, true, r);                    // CursorShow
			c.callNear(6, 0x0320, Args().w(9).w(2).w(menuBp)); // MenuRedrawButton
			break;
		case BTN_DOWN:
			menuListDown(c, menuBp, false);
			break;
		}
	} while (!c.rb(close));
	c.wb(close, 0, 0);
	c.callNear(6, 0x0519, Args().w(menuBp)); // SaveMenuClearSlotArea
	c.callNear(6, 0x05CE, Args().w(menuBp)); // SaveMenuClearPreview
	c.cpu.loadSeg(S_ES, r.es);
}

// procedure LoadMenu   (6:31F8), nested
// The load list: up/down scroll it (with at most one save: the slot
// headers instead), ok asks Yes (load) or No; either closes it.
void LoadMenu(Ctx &c) {
	uint16_t es = c.cpu.s[S_ES].sel;
	uint16_t menuBp = c.argW(4);
	c.frame(2);
	auto at = [&](int16_t off) { return c.ss((uint16_t)(menuBp + off)); };
	Ptr first = at((int16_t)LIST_FIRST), close = at(-0x7562);
	c.ww(first, 0, 0);
	menuSetButtons(c, menuBp, {3, 3, 3, 3, 3, 3, 3, 3, 1, 1, 1}, {0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0});
	c.wb(close, 0, 0);
	if (c.rw(at((int16_t)MENU_SAVE_COUNT)) <= 1) {
		c.ww(first, 0, 0xFFFF);
		c.callNear(6, 0x2104, Args().w(menuBp)); // ReadSaveSlotHeaders
	} else {
		c.callNear(6, 0x1B42, Args().w(menuBp)); // SaveSlotList
	}
	do {
		c.s8(g_hotspot, (uint8_t)c.callNear(6, 0x06CD, Args().w(22).w(menuBp))); // MenuButtonAtMouse
		if (c.g8(g_mouseButton) != 1)
			continue;
		switch (c.g8(g_hotspot)) {
		case BTN_UP:
			if ((int16_t)c.rw(first) <= 0) {
				if (menuPress(c, menuBp, 9)) {
					if (c.rw(first) == 0)
						c.ww(first, 0, 0xFFFF);
					c.callNear(6, 0x2104, Args().w(menuBp)); // ReadSaveSlotHeaders
				}
			} else if (menuPress(c, menuBp, 9)) {
				c.ww(first, 0, (uint16_t)(c.rw(first) - 1));
				c.callNear(6, 0x1B42, Args().w(menuBp)); // SaveSlotList
			}
			break;
		case BTN_OK:
			c.wb(menuObject(c, menuBp, 10), obj::FRAME, 3);
			c.wb(menuObject(c, menuBp, 7), obj::FRAME, 1);
			c.wb(menuObject(c, menuBp, 8), obj::FRAME, 1);
			c.wb(menuObject(c, menuBp, 9), obj::FRAME, 3);
			c.wb(menuObject(c, menuBp, 11), obj::FRAME, 3);
			c.wb(menuButton(c, menuBp, BTN_YES), 0, 1);
			c.wb(menuButton(c, menuBp, BTN_NO), 0, 1);
			c.wb(menuButton(c, menuBp, BTN_UP), 0, 0);
			c.wb(menuButton(c, menuBp, BTN_DOWN), 0, 0);
			c.wb(menuButton(c, menuBp, BTN_OK), 0, 0);
			c.callNear(6, 0x0320, Args().w(7).w(4).w(menuBp)); // MenuRedrawButton
			menuConfirm(c, menuBp, false, [&]() { c.callNear(6, 0x2A5C, Args().w(menuBp)); }); // LoadGame
			menuMainButtonsBack(c, menuBp, false);
			break;
		case BTN_DOWN:
			menuListDown(c, menuBp, true);
			break;
		}
	} while (!c.rb(close));
	if (!c.g8(g_justLoaded))
		c.wb(close, 0, 0);
	c.callNear(6, 0x05CE, Args().w(menuBp)); // SaveMenuClearPreview
	c.callNear(6, 0x0519, Args().w(menuBp)); // SaveMenuClearSlotArea
	c.cpu.loadSeg(S_ES, es);
}

// procedure MenuHandleMainButtons   (6:36C9), nested
// A main button clicked: shown pressed while the button is held on it, and
// if released there, its action.
void MenuHandleMainButtons(Ctx &c) {
	Regs r = c.entryRegs();
	uint16_t menuBp = c.argW(4), bp = c.frame(4).off;
	auto at = [&](int16_t off) { return c.ss((uint16_t)(menuBp + off)); };
	c.wb(at(NAME_ENTER), 0, 0);
	uint8_t h = c.g8(g_hotspot);
	if (!(h >= 11 && h <= 21 && c.g8(g_mouseButton) == 1)) {
		c.cpu.loadSeg(S_ES, r.es);
		return;
	}
	Ptr o = menuObject(c, menuBp, h - 10);
	c.wb(o, obj::FRAME, 2);
	c.callFar(24, 0x3B16, Args().p(o).w(3)); // DrawUiSprite
	uint8_t at_;
	do
		at_ = (uint8_t)c.callNear(6, 0x06CD, Args().w(22).w(menuBp)); // MenuButtonAtMouse
	while (c.g8(g_mouseButton) == 1 && at_ == c.g8(g_hotspot));
	c.wb(c.ss(bp), -1, at_);
	h = c.g8(g_hotspot);
	o = menuObject(c, menuBp, h - 10);
	c.wb(o, obj::FRAME, 1);
	c.callFar(24, 0x3B16, Args().p(o).w(3)); // DrawUiSprite
	r.cx = (uint16_t)c.cpu.r[R_CX];
	r.si = (uint16_t)c.cpu.r[R_SI];
	if (at_ != c.g8(g_hotspot)) {
		c.cpu.loadSeg(S_ES, r.es);
		return;
	}
	bool gameOver = c.g8(g_flags + flag::GAME_OVER) != 0, lowMem = c.g8(g_lowMemory) != 0;
	switch (c.g8(g_hotspot)) {
	case 11:
		r.di = menuBp;
		c.callRegs(6, 0x2CE9, false, r, Args().w(menuBp)); // SaveMenu
		break;
	case 12:
	case 15:
		menuAsk(c, menuBp, c.g8(g_hotspot));
		break;
	case 13:
		c.callNear(6, 0x31F8, Args().w(menuBp)); // LoadMenu
		break;
	case 14: { // the intro again, then the menu restored
		c.s8(g_cursorVisible, 0);
		c.callFar(5, 0x3744, Args().w(3).w(0)); // FadeOut
		auto saved = [&](int k) { return at((int16_t)(-0x4C41 + k * obj::SIZE)); };
		for (int k = 1; k <= 16; k++)
			c.callFar(25, 0x0C88, Args().p(gameObject(c, k)).p(saved(k)).w(obj::SIZE)); // SYS_Move
		c.callFar(25, 0x0C88, Args().p(c.ds(g_palette)).p(at(-0x4BCA)).w(0x300));        // SYS_Move
		c.callFar(21, 0x3FBD);                                                           // Intro
		c.callFar(25, 0x0C88, Args().p(at(-0x4BCA)).p(c.ds(g_palette)).w(0x300));        // SYS_Move
		r.cx = (uint16_t)c.cpu.r[R_CX];
		r.si = (uint16_t)c.cpu.r[R_SI];
		r.di = (uint16_t)c.cpu.r[R_DI];
		c.callRegs(5, 0x1AEC, true, r, Args().w(0x2E4).w(0x8C22)); // LoadBackground (the menu picture)
		for (int k = 1; k <= 16; k++) {
			c.callFar(25, 0x0C88, Args().p(saved(k)).p(gameObject(c, k)).w(obj::SIZE)); // SYS_Move
			r.cx = (uint16_t)c.cpu.r[R_CX];
			r.si = (uint16_t)c.cpu.r[R_SI];
			r.di = (uint16_t)c.cpu.r[R_DI];
		}
		c.callRegs(24, 0x5593, true, r); // SaveScreen
		for (int k = 1; k <= 3; k++) {
			Ptr s = menuSlider(c, menuBp, k);
			c.callFar(24, 0x17EA, Args().p(s)); // DrawObject
			c.callFar(24, 0x041E, Args().p(s)); // PresentObjectRect
		}
		c.callFar(5, 0x382A, Args().p(c.ds(g_palette)).w(3).w(0)); // FadeIn
		r.ax = (uint16_t)c.cpu.r[R_AX];
		r.dx = (uint16_t)c.cpu.r[R_DX];
		r.bx = (uint16_t)c.cpu.r[R_BX];
		r.cx = (uint16_t)c.cpu.r[R_CX];
		r.si = (uint16_t)c.cpu.r[R_SI];
		c.callRegs(23, 0x1D97, true, r, Args().w(1).w(1)); // MusicPlay
		c.s8(g_cursorVisible, 1);
		break;
	}
	case 16: // back to the game
		c.wb(at(-0x7562), 0, 1);
		break;
	case 17: // yes
		if (c.rb(at(-0x7563)) == 15) { // quit
			c.callFar(20, 0x0A17, Args().w(1500)); // Delay
			r.dx = (uint16_t)c.cpu.r[R_DX];
			r.bx = (uint16_t)c.cpu.r[R_BX];
			r.cx = (uint16_t)c.cpu.r[R_CX];
			r.si = (uint16_t)c.cpu.r[R_SI];
			r.di = (uint16_t)c.cpu.r[R_DI];
			r.ax = 0x1201; // video off
			r.bx = (uint16_t)((r.bx & 0xFF00) | 0x36);
			c.intRegs(0x10, r);
			c.s8(g_quit, 1);
			c.wb(at(-0x7562), 0, 1);
		} else if (c.rb(at(-0x7563)) == 12) { // new game
			if (c.g8(g_flags + flag::WEARING_BREATHING_MASK) == 1)
				c.wb(at(-0x7561), 0, 1);
			c.callFar(21, 0x0EE4); // NewGame
			c.wb(at(-0x7562), 0, 1);
			c.s8(g_leaveRoom, 1);
			c.s8(g_overviewExit, 1);
			c.wb(at(-0x7B2D), 0, 1);
			c.s8(g_justLoaded, 1);
		}
		break;
	case 18: { // no: the main buttons again (Save, Intro without a game, Load
		       // with too little memory greyed out)
		uint8_t frames[11] = {(uint8_t)(gameOver ? 3 : 1), 1, 1, (uint8_t)(lowMem ? 3 : 1), 1, (uint8_t)(gameOver ? 3 : 1),
		                      3, 3, 3, 3, 3};
		uint8_t enabled[12] = {!gameOver, 1, 1, !lowMem, 1, !gameOver, 0, 0, 0, 0, 0, 0};
		menuSetButtons(c, menuBp, frames, enabled);
		break;
	}
	}
	c.cpu.loadSeg(S_ES, r.es);
}

// procedure WriteConfig   (6:0874), nested
// The sliders into the settings (music Round((x - 428) * 127 / 121),
// effects Round((x - 428) * 100 / 121) with Real48 arithmetic, text speed
// the knob's x) and HW.CFG written from GameMenu's record at [-0x75F2]:
//   +0 music type, +1 effects type, +2 MIDI port, +4 [0x0F32], +5 SB port,
//   +7 IRQ, +8 DMA, +9 text speed, +0xB music volume, +0xC effects volume
// (the music volume also becomes the configured one). AX: SYS_Close's.
void WriteConfig(Ctx &c) {
	Regs r = c.entryRegs();
	c.frame(0);
	uint16_t menuBp = c.argW(4);
	auto at = [&](int16_t off) { return c.ss((uint16_t)(menuBp + off)); };
	auto scaled = [&](int k, uint16_t max) { // (the product is 16 bits)
		r.ax = (uint16_t)((uint16_t)(c.rw(menuSlider(c, menuBp, k), obj::X) - SLIDER_MIN) * max);
		r.dx = (uint16_t)((int16_t)r.ax < 0 ? 0xFFFF : 0);
		c.callRegs(25, 0x154E, true, r); // SYS_LongToReal
		r.cx = 0x87;
		r.si = 0;
		r.di = 0x7200;                   // 121
		c.callRegs(25, 0x1540, true, r); // SYS_RealDiv
		c.callRegs(25, 0x155A, true, r); // SYS_RealRound
		return r.ax;
	};
	c.s8(g_musicVolume, (uint8_t)scaled(1, 127));
	c.s16(g_sfxVolume, scaled(2, 100));
	c.s16(g_textSpeed, c.rw(menuSlider(c, menuBp, 3), obj::X));
	Ptr file = at(-0x75E4), cfg = at(-0x75F2);
	c.callFar(25, 0x0ACA, Args().p(file).p(P(c.m.segSel[6], 0x086D))); // SYS_Assign "HW.CFG"
	r.bx = (uint16_t)c.cpu.r[R_BX];
	r.si = (uint16_t)c.cpu.r[R_SI];
	r.di = file.off;
	c.callRegs(25, 0x0B0E, true, r, Args().p(file).w(0xE)); // SYS_Rewrite
	c.wb(cfg, 0, c.g8(g_musicType));
	c.wb(cfg, 1, c.g8(g_sfxType));
	c.ww(cfg, 2, c.g16(g_midiPort));
	c.wb(cfg, 4, c.g8(0x0F32));
	c.ww(cfg, 5, c.g16(g_sbPort));
	c.wb(cfg, 7, c.g8(g_sbIrq));
	c.wb(cfg, 8, c.g8(g_sbDma));
	c.ww(cfg, 9, c.g16(g_textSpeed));
	c.wb(cfg, 0xB, c.g8(g_musicVolume));
	c.s8(g_musicVolumeCfg, c.g8(g_musicVolume));
	c.ww(cfg, 0xC, c.g16(g_sfxVolume));
	c.callFar(25, 0x0BC1, Args().p(file).p(cfg)); // SYS_WriteRec
	c.cpu.set16(R_AX, (uint16_t)c.callFar(25, 0x0B86, Args().p(file))); // SYS_Close
	c.cpu.loadSeg(S_ES, r.es);
}

// The menu unit's initialisation   (6:4FA4): nothing to do
void GameMenuUnitInit(Ctx &) {}

// After the game's end (GAME_OVER) GameMenu first shows the chapter's end:
// its screen (with the CD track, or until a click), then the end animation
// with the back and mask buffers freed for it; the room palette resource
// kept in [bp + 0x6BB0] (set only with a chapter pending) is reloaded.
void menuGameOver(Ctx &c, Regs &r, uint16_t bp) {
	auto reload = [&](std::initializer_list<int> regs) {
		for (int k : regs)
			(k == R_AX ? r.ax : k == R_BX ? r.bx : k == R_CX ? r.cx : k == R_DX ? r.dx : k == R_SI ? r.si : r.di) =
			    (uint16_t)c.cpu.r[k];
	};
	Ptr savedPal = c.ss((uint16_t)(bp + 0x6BB0)), cdState = c.ss((uint16_t)(bp + 0x6BB4));
	const Ptr hw = P(c.m.segSel[6], 0x3C74); // "HW"
	if (c.g8(g_chapter)) {
		r.ax = (uint16_t)((r.ax & 0xFF00) | c.g8(g_chapter));
		c.callRegs(22, 0x9720, true, r, Args().w(r.ax)); // ChapterScreen
		uint32_t res = c.callFar(5, 0x382A, Args().p(c.ds(g_palette)).w(3).w(0)); // FadeIn
		r.ax = (uint16_t)res;
		r.dx = (uint16_t)(res >> 16);
		if (!c.g8(g_cdOk)) {
			while (c.g8(g_mouseButton) != 1)
				c.poll();
		} else {
			c.callRegs(23, 0x1A24, true, r);                               // MusicStop
			c.callFar(23, 0x3165, Args().w((uint16_t)(c.g8(g_chapter) + 0xD))); // CdPlayTrack
			c.ww(cdState, 0, 0);
			do { // until the track ends (status 0x100) or Esc
				if (c.g16(g_frameCounter) % 15 == 0)
					c.ww(cdState, 0, (uint16_t)c.callFar(23, 0x3012)); // CdStatus
				c.s16(g_frameCounter, (uint16_t)(c.g16(g_frameCounter) + 1));
				c.s8(g_frameDone, 1);
				while (!c.g8(g_frameFlag))
					c.poll();
				c.s8(g_frameDone, 0);
				c.s8(g_frameFlag, 0);
			} while (c.rw(cdState) != 0x100 && !c.g8(g_escPressed));
			c.callFar(23, 0x31B0); // CdStop
		}
		c.s8(g_chapter, 0);
		c.callFar(5, 0x3744, Args().w(3).w(0)); // FadeOut
		reload({R_BX, R_CX, R_SI, R_DI});
		r.ax = c.g16(g_roomPalRes);
		r.dx = c.g16(g_roomPalRes + 2);
		c.wd(savedPal, 0, c.g32(g_roomPalRes));
	}
	r.ax = (uint16_t)((r.ax & 0xFF00) | c.g8(g_musicType));
	uint32_t song = 0;
	switch (c.g8(g_musicType)) {
	case 1: song = 0x03089B74; break;
	case 3: song = 0x03019F06; break;
	case 2: case 4: case 5: song = 0x02FD3336; break;
	}
	if (song) {
		c.callRegs(23, 0x1AE2, true, r, Args().w(1).d(song));       // MusicLoad
		c.callRegs(23, 0x1AE2, true, r, Args().w(2).d(0x05F5E0FF)); // MusicLoad
	}
	c.callRegs(23, 0x1D97, true, r, Args().w(1).w(1));          // MusicPlay
	c.callRegs(5, 0x1AEC, true, r, Args().d(0x073CB69B));        // LoadBackground
	r.di = hw.off;
	c.callRegs(5, 0x34CD, true, r, Args().p(hw).d(0x08F20EBC)); // LoadFullscreenImage
	c.callRegs(5, 0x1AEC, true, r, Args().d(0x02E8CB9D));        // LoadBackground
	c.callFar(5, 0x382A, Args().p(c.ds(g_palette)).w(3).w(0));   // FadeIn
	for (int i = 0; i < 4; i++)
		c.callFar(9, 0x3EF6, Args().d(c.g32((uint16_t)(g_backBands + 4 * i)))); // MemFree
	for (int i = 0; i < 4; i++)
		c.callFar(9, 0x3EF6, Args().d(c.g32((uint16_t)(g_maskBands + 4 * i)))); // MemFree
	c.s8(g_animBuf + 1, 0);
	c.callFar(4, 0x2765, Args().w(1).d(0x04133F4A)); // AnimLoad
	for (;;) {
		r.ax = (uint16_t)c.callFar(4, 0x3001, Args().w(1).w(1).w(3).w(0xA0).w(0x64)); // AnimPlayFrames
		if ((r.ax & 0xFF) || c.g8(g_escPressed))
			break;
	}
	for (int i = 0; i < 80; i++)
		c.callFar(5, 0x369B); // WaitVSync
	c.callFar(4, 0x379B, Args().w(1).d(0x04133F4A)); // AnimFree
	for (int i = 0; i < 4; i++) {
		uint32_t m = c.callFar(9, 0x3E99, Args().w(c.g8(g_allocFlagMenu)).d(0xFA00)); // MemAlloc
		r.ax = (uint16_t)m;
		r.dx = (uint16_t)(m >> 16);
		c.s32((uint16_t)(g_backBands + 4 * i), m);
	}
	for (int i = 0; i < 4; i++) {
		uint32_t m = c.callFar(9, 0x3E99, Args().w(c.g8(g_allocFlagMenu)).d(0xFA00)); // MemAlloc
		r.ax = (uint16_t)m;
		r.dx = (uint16_t)(m >> 16);
		c.s32((uint16_t)(g_maskBands + 4 * i), m);
	}
	c.callFar(5, 0x3744, Args().w(3).w(0)); // FadeOut
	reload({R_CX, R_SI});
	r.ax = c.rw(savedPal, 0);
	r.dx = c.rw(savedPal, 2);
	c.s32(g_roomPalRes, c.rd(savedPal, 0));
	r.di = hw.off;
	c.callRegs(5, 0x2ED0, true, r, Args().p(hw).d(c.g32(g_roomPalRes))); // LoadPalette
}

// procedure GameMenu   (6:3D29)
// The game menu (F5 or the top of the screen): the room's objects hidden
// (layers kept at [-0x7EC9 + i]), the palette at [-0x7E2E], a thumbnail of
// the game at [-0xDD2] (object [-0xDE2]); after the game's end first its
// ending (menuGameOver). The menu picture, the sliders (music, effects,
// text speed: objects -0xDE1 + k*0x377) and buttons (objects -0x78D7 +
// k*0x377, the button table at -0x7B3B), then once per frame the sliders
// and the main buttons until closed or quit. Afterwards the config is
// written, and unless a game was loaded the room comes back (background,
// mask, its objects again: menuRoomSetup).
void GameMenu(Ctx &c) {
	Regs r = c.entryRegs();
	uint16_t bp = c.frame(0x9452).off;
	auto at = [&](int16_t off) { return c.ss((uint16_t)(bp + off)); };
	auto reload = [&](std::initializer_list<int> regs) {
		for (int k : regs)
			(k == R_AX ? r.ax : k == R_BX ? r.bx : k == R_CX ? r.cx : k == R_DX ? r.dx : k == R_SI ? r.si : r.di) =
			    (uint16_t)c.cpu.r[k];
	};
	auto frameWait = [&]() {
		c.s8(g_frameDone, 1);
		while (!c.g8(g_frameFlag))
			c.poll();
		c.s8(g_frameDone, 0);
		c.s8(g_frameFlag, 0);
	};
	Ptr numObjects = c.ss((uint16_t)(bp + 0x6BAE)); // word
	Ptr layers = at(-0x7EC9);                         // byte per object, 1-based
	auto hideObjects = [&]() {
		c.ww(numObjects, 0, c.g8(g_numObjects));
		for (uint16_t i = 1; i <= c.rw(numObjects); i++) {
			c.wb(layers, i, c.rb(gameObject(c, i), obj::LAYER));
			c.wb(gameObject(c, i), obj::LAYER, 0xFF);
		}
	};
	auto restoreObjects = [&]() {
		c.ww(numObjects, 0, c.g8(g_numObjects));
		for (uint16_t i = 1; i <= c.rw(numObjects); i++)
			c.wb(gameObject(c, i), obj::LAYER, c.rb(layers, i));
	};

	c.s8(g_escPressed, 0);
	c.callFar(23, 0x2516); // SbHaltDma
	if (c.g8(g_hotspotNameShown)) {
		c.s8(g_hotspotNameShown, 0);
		c.s8(g_freePending, 1);
		c.s8(g_labelObj + obj::LAYER, 1);
		c.s8(g_labelObj + obj::CHANGED, 1);
		c.callFar(24, 0x384E); // RenderFrame
		c.s8(g_labelObj + obj::LAYER, 0xFF);
	}
	if (c.g8(g_sayTextShown))
		c.callFar(24, 0x5351); // RemoveSayText
	c.ww(at(-4), 0, (uint16_t)(0xFFFFu / c.g16(g_vesaWinSizeM1))); // banks per 64K
	c.callFar(5, 0x3744, Args().w(3).w(0)); // FadeOut
	c.callFar(22, 0x3068);                  // ClearStatusLine
	cursorHide(c);
	c.callFar(5, 0x2CD6); // CursorBankOffset
	reload({R_AX, R_CX, R_SI, R_DI});
	if (c.g8(g_barOpen))
		c.callRegs(22, 0x2CA6, true, r); // HideHotspotName
	c.s8(g_mouseButton, 0xFF);
	for (uint16_t i = 0; i < 768; i++)
		c.wb(at((int16_t)(-0x7E2E + i)), 0, c.g8((uint16_t)(g_palette + i)));
	c.wd(at(-0xDD2), 0, c.callFar(9, 0x3E99, Args().w(c.g8(g_allocFlagMenu)).d(0x3E80)));  // MemAlloc
	c.wd(at(-0x114A), 0, c.callFar(9, 0x3E99, Args().w(c.g8(g_allocFlagMenu)).d(0x3E80))); // MemAlloc
	c.s8(g_cursorVisible, 0);
	c.wb(at(-0x7561), 0, 0);
	c.callFar(22, 0x2DA5, Args().p(at(-0xDE2))); // MakeSaveThumbnail
	reload({R_AX, R_DX, R_BX, R_CX, R_SI, R_DI});
	bool gameOver = c.g8(g_flags + flag::GAME_OVER) != 0;
	if (gameOver)
		menuGameOver(c, r, bp);

	c.s8(g_savedHeroLayer, c.g8(g_hero + obj::LAYER));
	hideObjects();
	c.s8(g_hero + obj::CHANGED, 1);
	c.callRegs(5, 0x1AEC, true, r, Args().d(0x02E48C22)); // LoadBackground (the menu)
	c.callRegs(24, 0x5593, true, r);                      // SaveScreen
	c.wb(at(MENU_LAST_MUSIC), 0, c.g8(g_musicVolume));
	for (int k = 1; k <= 3; k++)
		spriteSetLoad(c, menuSlider(c, bp, k), resource(1, 916257), 0);
	static const uint32_t sprites[11] = {80669, 72129, 91647, 67859, 76399, 63589, 102625, 114764, 126903, 135443, 131173};
	for (int k = 1; k <= 11; k++)
		spriteSetLoad(c, menuObject(c, bp, k), resource(1, sprites[k - 1]), 0);
	Ptr cursor = at(-0x4F42);
	spriteSetLoad(c, cursor, resource(1, 155079), 0);
	objectInit(c, at(-0xDE2), {0x5D, 0x7B}, 0, 1, 0, 0, 1, 1);
	r.bx = (uint16_t)c.cpu.r[R_BX];
	// the knobs: music Round(volume * 121 / 127) + 428, effects
	// Round(volume * 121 / 100) + 428 (Real48 arithmetic), speed as is
	c.s8(g_musicVolume, c.g8(g_musicVolumeCfg));
	auto knob = [&](int k, uint16_t v, uint16_t divisor, uint16_t y) {
		Ptr o = menuSlider(c, bp, k);
		r.ax = (uint16_t)(v * 0x79);
		r.dx = (uint16_t)((int16_t)r.ax < 0 ? 0xFFFF : 0);
		// (the object's address is already pushed for ObjectInit)
		c.callRegs(25, 0x154E, true, r, Args().p(o)); // SYS_LongToReal
		r.cx = 0x87;
		r.si = 0;
		r.di = divisor;                               // 127 or 100
		c.callRegs(25, 0x1540, true, r, Args().p(o)); // SYS_RealDiv
		r.cx = 0x89;
		r.si = 0;
		r.di = 0x5600;                                // 428
		c.callRegs(25, 0x1528, true, r, Args().p(o)); // SYS_RealAdd
		c.callRegs(25, 0x155A, true, r, Args().p(o)); // SYS_RealRound
		objectInit(c, o, {r.ax, y}, 0, 1, 0, 0, 1, 1);
	};
	knob(1, c.g8(g_musicVolume), 0x7E00, 0x51);
	r.bx = (uint16_t)c.cpu.r[R_BX];
	knob(2, c.g16(g_sfxVolume), 0x4800, 0x8E);
	objectInit(c, menuSlider(c, bp, 3), {c.g16(g_textSpeed), 0xC9}, 0, 1, 0, 0, 1, 1);
	bool lowMem = c.g8(g_lowMemory) != 0;
	struct Place {
		uint16_t x, y;
		uint16_t frame;
	};
	const Place places[11] = {{0xAD, 0x3F, (uint16_t)(gameOver ? 3 : 1)}, {0x112, 0x62, 1}, {0x56, 0x3F, 1},
	                          {0x142, 0x3E, (uint16_t)(lowMem ? 3 : 1)}, {0x143, 0x62, 1},
	                          {0x111, 0x3D, (uint16_t)(gameOver ? 3 : 1)}, {0x112, 0x87, 3}, {0x112, 0xB6, 3},
	                          {0x56, 0xEC, 3}, {0x56, 0x110, 3}, {0x57, 0x136, 3}};
	for (int k = 1; k <= 11; k++) {
		const Place &p = places[k - 1];
		objectInit(c, menuObject(c, bp, k), {p.x, p.y}, 0, p.frame, 0, 0, 1, 1);
	}
	r.cx = (uint16_t)c.cpu.r[R_CX];
	auto define = [&](uint16_t name, int i, uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint16_t enabled) {
		c.callRegs(6, 0x065D, false, r,
		           Args().p(P(c.m.segSel[6], name)).w((uint16_t)i).w(1).w(x1).w(y1).w(x2).w(y2).w(enabled).w(0).w(0).w(0).w(bp)); // MenuDefineButton
	};
	static const uint16_t knobName[3] = {0x3C77, 0x3C7F, 0x3C87}, leftName[3] = {0x3C8F, 0x3C9C, 0x3CA9},
	                      rightName[3] = {0x3CB6, 0x3CC4, 0x3CD2}, knobY[3] = {0x51, 0x8E, 0xC9};
	auto knobX = [&](int k) { return c.rw(menuSlider(c, bp, k), obj::X); };
	for (int k = 1; k <= 3; k++) // "Regler1".. the knobs
		define(knobName[k - 1], 1 + k, knobX(k), knobY[k - 1], (uint16_t)(knobX(k) + 9), (uint16_t)(knobY[k - 1] + 12), 1);
	for (int k = 1; k <= 3; k++) // "Regler1links".. left of them
		define(leftName[k - 1], 4 + k, SLIDER_MIN, knobY[k - 1], (uint16_t)(knobX(k) - 1), (uint16_t)(knobY[k - 1] + 12), 1);
	for (int k = 1; k <= 3; k++) // "Regler1rechts".. right of them
		define(rightName[k - 1], 7 + k, (uint16_t)(knobX(k) + 10), knobY[k - 1], SLIDER_MAX, (uint16_t)(knobY[k - 1] + 12), 1);
	define(0x3CE0, 11, 0xAF, 0x42, 0x100, 0x67, !gameOver); // save
	define(0x3CE5, 12, 0x113, 0x67, 0x13B, 0x7F, 1);       // "Neu"
	define(0x3CE9, 13, 0x58, 0x42, 0xA7, 0x67, 1);         // "Load"
	define(0x3CEE, 14, 0x145, 0x3F, 0x16C, 0x5B, !lowMem); // intro
	define(0x3CF4, 15, 0x145, 0x67, 0x16C, 0x7F, 1);       // "Quit"
	define(0x3CF9, 16, 0x113, 0x3F, 0x13B, 0x5B, !gameOver); // back
	define(0x3D00, 17, 0x113, 0x8A, 0x16E, 0xB1, 0);       // "Joh!"
	define(0x3D05, 18, 0x113, 0xBA, 0x16E, 0xDE, 0);       // "UHW!"
	define(0x3D0A, 19, 0x58, 0xEF, 0x7D, 0x10A, 0);        // "Up"
	define(0x3D0D, 20, 0x58, 0x115, 0x7D, 0x12E, 0);       // "ok"
	define(0x3D10, 21, 0x58, 0x139, 0x7D, 0x152, 0);       // "down"
	define(0x3D15, 22, 0x8C, 0x118, 0x229, 0x12C, 0);      // "zeile"
	for (int k = 1; k <= 3; k++) {
		c.callFar(24, 0x17EA, Args().p(menuSlider(c, bp, k))); // DrawObject
		c.callFar(24, 0x041E, Args().p(menuSlider(c, bp, k))); // PresentObjectRect
	}
	for (int k = 1; k <= 11; k++) {
		c.callFar(24, 0x17EA, Args().p(menuObject(c, bp, k))); // DrawObject
		c.callFar(24, 0x041E, Args().p(menuObject(c, bp, k))); // PresentObjectRect
		reload({R_SI, R_DI});
	}
	c.callRegs(5, 0x2D83, true, r);                            // CursorShow
	c.callFar(5, 0x382A, Args().p(c.ds(g_palette)).w(3).w(0)); // FadeIn
	reload({R_DX, R_BX, R_CX, R_SI, R_DI});

	Ptr close = at(-0x7562), newGame = at(-0x7B2D);
	c.wb(close, 0, 0);
	c.wb(newGame, 0, 0);
	c.s8(g_justLoaded, 0);
	c.ww(at(NAME_TOTAL_W), 0, 0);
	r.ax = 0;
	c.ww(at((int16_t)LIST_FIRST), 0, 0);
	c.callRegs(25, 0x033E, true, r, Args().w(SAVE_RECORD_SIZE)); // SYS_GetMem: the record buffer
	c.ww(at(-0x7FD4), 0, r.ax);
	c.ww(at(-0x7FD2), 0, r.dx);
	c.callNear(6, 0x3B95, Args().w(bp)); // MenuCountSaveFiles
	do {
		c.s8(g_hotspot, (uint8_t)c.callNear(6, 0x06CD, Args().w(22).w(bp))); // MenuButtonAtMouse
		c.callNear(6, 0x0975, Args().w(bp));                                 // MenuHandleSliders
		reload({R_DX, R_BX, R_CX, R_SI});
		c.callRegs(6, 0x36C9, false, r, Args().w(bp)); // MenuHandleMainButtons
		frameWait();
	} while (!c.rb(close) && !c.g8(g_quit));

	c.callFar(25, 0x0358, Args().d(c.rd(at(-0x7FD4), 0)).w(SAVE_RECORD_SIZE)); // SYS_FreeMem
	r.ax = (uint16_t)c.callNear(6, 0x0874, Args().w(bp));                       // WriteConfig
	c.callFar(23, 0x089A, Args().w((uint16_t)((r.ax & 0xFF00) | c.g8(g_sfxVolume)))); // SamplesApplyVolume
	c.callFar(9, 0x3EF6, Args().d(c.rd(at(-0xDD2), 0)));  // MemFree
	c.callFar(9, 0x3EF6, Args().d(c.rd(at(-0x114A), 0))); // MemFree
	for (int k = 1; k <= 3; k++)
		c.callFar(24, 0x3D65, Args().p(menuSlider(c, bp, k)).w(1)); // SpriteSetFree
	for (int k = 1; k <= 11; k++)
		c.callFar(24, 0x3D65, Args().p(menuObject(c, bp, k)).w(3)); // SpriteSetFree
	c.callFar(24, 0x3D65, Args().p(cursor).w(1));                    // SpriteSetFree
	reload({R_AX, R_CX});
	c.s8(g_defaultCursor, 0);

	uint8_t room = c.g8(g_room);
	if (!c.g8(g_justLoaded)) { // back to the room: everything reloaded
		c.callRegs(22, 0x0C11, true, r); // DefineGlobalHotspots
		cursorHide(c);
		c.callFar(5, 0x3744, Args().w(3).w(0)); // FadeOut
		reload({R_CX, R_SI, R_DI});
		if (room != room::R05_CAVE_OVERVIEW) {
			c.callFar(5, 0x20CE, Args().d(c.g32(g_roomMaskRes))); // LoadMask
			reload({R_CX, R_SI, R_DI});
		}
		c.callRegs(5, 0x1AEC, true, r, Args().d(c.g32(g_roomBgRes))); // LoadBackground
		c.callRegs(24, 0x5593, true, r);                               // SaveScreen
		c.callFar(9, 0x3F19, Args().d(c.g32(g_backBands)).d(c.g32(g_barSave)).w(0x7800)); // MemMove
		reload({R_AX, R_DX, R_BX, R_CX, R_SI, R_DI});
		r.ax = (uint16_t)((r.ax & 0xFF00) | room);
		menuRoomSetup(c, r, room, c.rb(newGame));
		if (room == room::R05_CAVE_OVERVIEW) {
			c.callRegs(22, 0x0A4F, true, r,
			           Args().w(0).w(0).w(0).w(0).w(0).w(0).w(0).w(0).w(0).w(0).p(P(c.m.segSel[6], 0x3D1B))
			               .w(1).w(1).w(0).w(0).w(0x280).w(0x10).w(1).w(0).w(0).w(0)); // DefineHotspot "Globales Menu"
			c.callFar(22, 0x9482, Args().w(1).w(c.g16(g_bgObjectX)).w(c.g16(g_bgObjectY)).w(0).d(c.g32(g_bgObjectRes)).w(0)); // PlaceBackgroundObject
			reload({R_SI, R_DI});
			if (!c.g8(g_flags + flag::BOOK_IN_CAVE)) {
				placeAnim(c, {0x36, 0x87}, 0, resource(1, 1304666), 0x10);
				reload({R_SI, R_DI});
			}
			if (!c.g8(g_flags + flag::MAP_IN_CAVE)) {
				placeAnim(c, {0x64, 0x17B}, 0, resource(1, 1304843), 0x11);
				reload({R_SI, R_DI});
			}
			c.s8(g_hero + obj::LAYER, 3);
		} else {
			restoreObjects();
		}
		c.callRegs(5, 0x2D83, true, r);                            // CursorShow
		c.callFar(24, 0x384E);                                     // RenderFrame
		c.callFar(5, 0x382A, Args().p(c.ds(g_palette)).w(3).w(0)); // FadeIn
		reload({R_AX, R_CX});
	} else if (room != room::R05_CAVE_OVERVIEW || c.g32(g_roomBgRes) != 0x0271581A || c.rb(newGame)) {
		restoreObjects();
		r.ax = c.rw(numObjects) ? c.rw(numObjects) : 1;
		if (c.rb(at(-0x7561))) { // the breathing mask changed: other hero sprites
			c.callFar(24, 0x3D65, Args().p(c.ds(g_heroSprites)).w(0xFF88));                  // SpriteSetFree
			c.callFar(24, 0x3D65, Args().p(c.ds(g_heroSprites + obj::SIZE)).w(0xFF88));     // SpriteSetFree
			c.callFar(24, 0x3D65, Args().p(c.ds(g_heroSprites + 2 * obj::SIZE)).w(0xFF88)); // SpriteSetFree
			c.callFar(24, 0x3D65, Args().p(c.ds(g_objects)).w(0xFF88));                      // SpriteSetFree
			c.callFar(22, 0x598B, Args().w(c.g8(g_flags + flag::WEARING_BREATHING_MASK)));  // RegisterHeroSprites
			reload({R_AX, R_CX});
		}
	} else { // loaded in the overview, into the overview: only its picture
		cursorHide(c);
		c.callFar(5, 0x3744, Args().w(3).w(0)); // FadeOut
		reload({R_CX, R_SI, R_DI});
		c.callRegs(5, 0x1AEC, true, r, Args().d(0x0271581A)); // LoadBackground
		c.callRegs(24, 0x5593, true, r);                      // SaveScreen
		c.callFar(9, 0x3F19, Args().d(c.g32(g_backBands)).d(c.g32(g_barSave)).w(0x7800)); // MemMove
		reload({R_SI, R_DI});
		c.callRegs(5, 0x2D83, true, r);                            // CursorShow
		c.callFar(5, 0x382A, Args().p(c.ds(g_palette)).w(3).w(0)); // FadeIn
		reload({R_AX, R_CX});
		c.s8(g_hero + obj::LAYER, 3);
	}
	if (c.rb(newGame))
		c.s8(g_justLoaded, 0);
	c.cpu.set16(R_AX, r.ax);
	c.cpu.set16(R_CX, r.cx);
	c.cpu.loadSeg(S_ES, r.es);
}

Register reg({
	{"MenuCountSaveFiles", 6, 0x3B95, 2, NEAR, MenuCountSaveFiles},
	{"MenuNextSrcBand", 6, 0x02E8, 0, NEAR, MenuNextSrcBand},
	{"MenuRedrawButton", 6, 0x0320, 6, NEAR, MenuRedrawButton},
	{"MenuText", 6, 0x0FD0, 18, NEAR, MenuText},
	{"SaveSlotList", 6, 0x1B42, 2, NEAR, SaveSlotList},
	{"ReadSaveSlotHeaders", 6, 0x2104, 2, NEAR, ReadSaveSlotHeaders},
	{"SaveNameInput", 6, 0x17E6, 2, NEAR, SaveNameInput},
	{"SaveGame", 6, 0x26A5, 2, NEAR, SaveGame},
	{"GameMenu", 6, 0x3D29, 0, FAR, GameMenu},
	{"WriteConfig", 6, 0x0874, 2, NEAR, WriteConfig},
	{"GameMenuUnitInit", 6, 0x4FA4, 0, FAR, GameMenuUnitInit},
	{"QuickSave", 6, 0x0016, 0, FAR, QuickSave},
	{"SaveMenu", 6, 0x2CE9, 2, NEAR, SaveMenu},
	{"LoadMenu", 6, 0x31F8, 2, NEAR, LoadMenu},
	{"MenuHandleMainButtons", 6, 0x36C9, 2, NEAR, MenuHandleMainButtons},
	{"LoadGame", 6, 0x2A5C, 2, NEAR, LoadGame},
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

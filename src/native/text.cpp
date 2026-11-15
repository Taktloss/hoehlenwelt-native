// Text objects (segment 24).
//
// Spoken lines and labels are drawn as ordinary objects: RenderText builds a
// sprite from the font glyphs and places it in an object slot.
//
//   byte [0x0318 + ch]      glyph number of a character
//   ptr  [0x82AC + n*4]     glyph n: 18 lines in sprite encoding
//                           (0,n = n transparent pixels, 1 = no pixel,
//                            0x3F = text colour, other = palette index)
//   byte [0xFC13]           first object number for texts
//   word [0xD963 + slot*3]  size of the text sprite, byte [+2] object number
#include "globals.h"
#include "native.h"
#include "rooms.h"

namespace native {
namespace {

constexpr uint16_t G_NUM_OBJECTS = 0xFC04;
constexpr uint16_t G_TEXT_FIRST_OBJ = 0xFC13;
constexpr uint16_t G_TEXT_SLOTS = 0xD963;
constexpr uint16_t G_GLYPH_OF_CHAR = 0x0318;
constexpr uint16_t G_GLYPHS = 0x82AC;
constexpr uint16_t G_ALLOC_FLAG = 0x002E;
constexpr uint16_t G_KEEP_STATE = 0xFBCC;
constexpr uint16_t G_SAVED_STATE = 0xDD8F;
constexpr int GLYPH_H = 18;

// Renders s with the font into a sprite at dst (18 lines, one pixel overlap
// between characters, colour 0x3F replaced by `colour`). Returns the width.
uint16_t buildTextSprite(Ctx &c, const std::string &s, uint8_t colour, Ptr dst) {
	uint8_t len = (uint8_t)s.size();
	std::vector<Ptr> glyph(len + 1);
	for (int i = 1; i <= len; i++) {
		uint8_t g = c.g8((uint16_t)(G_GLYPH_OF_CHAR + (uint8_t)s[i - 1]));
		glyph[i] = c.gp((uint16_t)(G_GLYPHS + g * 4));
	}
	auto put = [&](uint8_t b) {
		c.wb(dst, 0, b);
		dst.off++;
	};
	uint16_t width = 0;
	for (int row = 1; row <= GLYPH_H; row++) {
		width = 0;
		for (int i = 1; i <= len; i++) {
			Ptr &src = glyph[i];
			uint8_t col = 1;
			if (i > 1) {
				put(0x63);
				width++;
			}
			while (col <= GLYPH_H) {
				uint8_t b = c.rb(src, 0);
				if (b == 0) {
					put(0);
					src.off++;
					uint8_t n = c.rb(src, 0);
					put(n);
					col = (uint8_t)(col + n);
					width = (uint16_t)(width + n);
					src.off++;
				} else if (b == 1) {
					src.off++;
					col++;
				} else {
					put(b == 0x3F ? colour : b);
					width++;
					src.off++;
					col++;
				}
			}
		}
	}
	return width;
}

uint32_t allocTextSprite(Ctx &c, uint8_t len) {
	uint16_t size = (uint16_t)(len * GLYPH_H + len * GLYPH_H * GLYPH_H);
	return c.callFar(9, 0x3E99, Args().w(c.g8(G_ALLOC_FLAG)).d(size)); // MemAlloc
}

std::string arg70(Ctx &c, int off) {
	std::string s = c.pstr(c.argP(off));
	if (s.size() > 0x46)
		s.resize(0x46);
	return s;
}

// procedure RenderText(slot: Byte; x, y: Integer; s: String; colour: Byte)   (24:494C)
void RenderText(Ctx &c) {
	uint8_t slot = c.argB(16);
	uint16_t x = c.argW(14), y = c.argW(12);
	std::string s = c.pstr(c.argP(8));
	uint8_t colour = c.argB(6);
	if (s.size() > 0x46)
		s.resize(0x46);
	uint8_t len = (uint8_t)s.size();

	c.s8(G_NUM_OBJECTS, (uint8_t)(c.g8(G_NUM_OBJECTS) + 1));
	uint8_t objNo = (uint8_t)(c.g8(G_TEXT_FIRST_OBJ) + slot - 1);
	uint16_t size = (uint16_t)(len * GLYPH_H + len * GLYPH_H * GLYPH_H);
	uint16_t slotRec = (uint16_t)(G_TEXT_SLOTS + slot * 3);
	c.s16(slotRec, size);
	c.s8((uint16_t)(slotRec + 2), objNo);

	Ptr obj = c.ds((uint16_t)(0x3633 + objNo * 0x377));
	uint32_t mem = c.callFar(9, 0x3E99, Args().w(c.g8(G_ALLOC_FLAG)).d(size)); // MemAlloc
	Ptr dst{(uint16_t)mem, (uint16_t)(mem >> 16)};
	c.wd(obj, 0x10, mem); // frame 1

	uint16_t width = buildTextSprite(c, s, colour, dst);

	c.wb(obj, 0x345, GLYPH_H);
	c.wb(obj, 0x001, 1);
	c.wb(obj, 0x340, 1);
	c.wb(obj, 0x342, 0);
	c.wb(obj, 0x002, 3);
	c.ww(obj, 0x350, (uint16_t)(len - 1));
	c.wd(obj, 0x34A, 0);
	c.ww(obj, 0x34E, 1);
	c.wb(obj, 0x003, 6);
	c.wb(obj, 0x353, 0);
	c.wb(obj, 0x35C, 0x7B);
	c.ww(obj, 0x343, width);
	if (x == 0) {
		x = (uint16_t)(0x140 - (width >> 1) + len - 1); // centred
		c.setArgW(14, x);
	}
	c.callFar(24, 0x3DAB, Args().p(obj).w(x).w(y)); // ObjectSetPos
	c.wd(obj, 0x00C, c.rd(obj, 0x008));
	if (c.g8(G_KEEP_STATE))
		c.s8((uint16_t)(G_SAVED_STATE + objNo), c.rb(obj, 2));
}

constexpr uint16_t G_SAY_LINES = 0xFC14;      // number of text lines on screen
constexpr uint16_t G_SAY_TIME = 0xFB96;       // display time of the lines
constexpr uint16_t G_TEXT_SPEED = 0xFB5E;
constexpr uint16_t G_CLIPPED_LEFT = 0xFBEE, G_CLIPPED_RIGHT = 0xFBED;

// procedure RenderTextLine(slot: Byte; speaker: TObject; s: String; colour: Byte)   (22:52C2)
// one line of speech, centred above the speaker and kept on the screen
void RenderTextLine(Ctx &c) {
	uint8_t slot = c.argB(16);
	Ptr spk = c.argP(12);
	std::string s = c.pstr(c.argP(8));
	if (s.size() > 0x46)
		s.resize(0x46);
	uint8_t len = (uint8_t)s.size();
	uint8_t colour = c.argB(6);
	// the speaker is passed by value: read it before anything can change it
	int32_t origin = (int32_t)c.rd(spk, 0x34A);
	uint16_t spkX = c.rw(spk, 0x346), spkW = c.rw(spk, 0x343);
	uint8_t originX = origin > 0 ? (uint8_t)(origin % 640) : 0;

	// the string goes in as a local copy, as in the original
	Machine &m = c.m;
	uint32_t savedSp = m.cpu.r[R_SP];
	m.cpu.r[R_SP] = (uint16_t)(m.cpu.sp() - 0x100); // room for the copy
	Ptr tmp{m.cpu.sp(), m.cpu.s[S_SS].sel};
	c.setPstr(tmp, s);
	c.callFar(24, 0x494C, Args().b(slot).w(1).w(1).p(tmp).b(colour)); // RenderText
	m.cpu.r[R_SP] = savedSp;

	Ptr obj = c.ds((uint16_t)(0x3633 + c.g8(g_numObjects) * 0x377));
	uint16_t tw = (uint16_t)(c.rw(obj, 0x343) - (len - 1) * 2);
	int16_t x = (int16_t)(int32_t)((int32_t)(int16_t)(spkX - originX) + (spkW >> 1) - (tw >> 1));
	if (x < 0) {
		x = 0;
		c.s8(G_CLIPPED_LEFT, 1);
	}
	if (x + (int16_t)tw > 0x27F) {
		x = (int16_t)(x - (x + (int16_t)tw - 0x27F));
		c.s8(G_CLIPPED_RIGHT, 1);
	}
	c.ww(obj, 0x346, (uint16_t)x);
	int16_t pos = (int16_t)(c.rw(obj, 0x348) * 0x280 + x);
	c.wd(obj, 0x008, (uint32_t)(int32_t)pos);
	c.wd(obj, 0x00C, (uint32_t)(int32_t)pos);
	c.s8(G_SAY_LINES, slot);

	uint8_t t = len < 15 ? 15 : len;
	uint8_t speed = (uint8_t)((uint16_t)(c.g16(G_TEXT_SPEED) - 0x1AC) / 10);
	t = (uint8_t)((t >> 2) * speed + 2);
	c.callFar(24, 0x4C56, Args().p(obj));
	if (slot == 1)
		c.s16(G_SAY_TIME, t);
	else
		c.s16(G_SAY_TIME, (uint16_t)(c.g16(G_SAY_TIME) + t));
	if (len == 1)
		c.s16(G_SAY_TIME, 1);
}

// procedure RemoveSayText   (24:5351)
void RemoveSayText(Ctx &c) {
	if (c.g8(g_subtitleEnded) == 0)
		return;
	uint8_t k = c.g8(G_SAY_LINES);
	for (int i = k; i >= 1; i--) {
		Ptr o = c.ds((uint16_t)(0x3633 + (uint8_t)(c.g8(G_TEXT_FIRST_OBJ) + i - 1) * 0x377));
		c.wb(o, 2, 1);
		c.wb(o, 1, 1);
	}
	c.callFar(24, 0x384E); // RenderFrame: erase the texts
	for (int i = k; i >= 1; i--) {
		Ptr o = c.ds((uint16_t)(0x3633 + c.g8((uint16_t)(G_TEXT_SLOTS + i * 3 + 2)) * 0x377));
		c.callFar(9, 0x3EF6, Args().p(c.rp(o, 0x10))); // MemFree
	}
	c.s8(G_NUM_OBJECTS, (uint8_t)(c.g8(G_NUM_OBJECTS) - k));
	c.s8(g_sayTextShown, 0);
	c.s8(g_sayActive, 0); // g_sayActive
	c.s8(g_lastSay, 0); // g_lastSay
}

// procedure MarkSayText(var obj)   (24:4C56)
void MarkSayText(Ctx &c) {
	Ptr o = c.argP(6);
	c.wb(o, 0x002, 3);
	c.wd(o, 0x35D, 0);
	c.wb(o, 0x003, 4);
	c.wb(o, 0x352, 1);
	c.s8(g_sayTextShown, 1);
}

// procedure Say(l1, l2, l3, l4, l5: String[70])   (22:32CB)
// stores up to five lines of speech for ShowSayText (4:0002)
void Say(Ctx &c) {
	constexpr uint16_t G_SAY_LINE1 = 0xF78A, LINE_SIZE = 0x48;
	std::string l[5];
	for (int i = 0; i < 5; i++) {
		l[i] = c.pstr(c.argP(0x16 - i * 4));
		if (l[i].size() > 0x46)
			l[i].resize(0x46);
	}
	c.s8(g_sayActive, 1); // g_sayActive
	for (int i = 0; i < 5; i++)
		c.setPstr(c.ds((uint16_t)(G_SAY_LINE1 + i * LINE_SIZE)), l[i], 0x46);
}

// procedure ShowSayText(l1, l2, l3, l4, l5: String[70])   (4:0002)
// Nested in RoomLoop (frame link at [bp+6], unused). Shows the lines above
// the hero unless the same text is already on screen.
void ShowSayText(Ctx &c) {
	constexpr uint16_t G_SAY_LINE1 = 0xF78A, LINE_SIZE = 0x48, G_LAST_SAY = 0xFA5A;
	constexpr uint16_t HERO = 0x3D21; // object 2
	std::string l[5];
	for (int i = 0; i < 5; i++) {
		l[i] = c.pstr(c.argP(0x18 - i * 4));
		if (l[i].size() > 0x46)
			l[i].resize(0x46);
	}
	for (int i = 0; i < 5; i++)
		c.setPstr(c.ds((uint16_t)(G_SAY_LINE1 + i * LINE_SIZE)), l[i], 0x46);
	if (c.pstr(c.ds(G_SAY_LINE1)) == c.pstr(c.ds(G_LAST_SAY)))
		return;
	if (c.g8(g_sayTextShown))
		c.callFar(24, 0x5351); // RemoveSayText
	c.s8(G_CLIPPED_RIGHT, 0);
	c.s8(G_CLIPPED_LEFT, 0);
	uint16_t lens[6] = {};
	for (int i = 1; i <= 5; i++) {
		Ptr line = c.ds((uint16_t)(G_SAY_LINE1 + (i - 1) * LINE_SIZE));
		if (i == 1 || c.rb(line, 0) != 0)
			c.callFar(22, 0x52C2, Args().b((uint8_t)i).p(c.ds(HERO)).p(line).b(0x3F)); // RenderTextLine
		lens[i] = c.rb(line, 0);
	}
	uint8_t k = c.g8(G_SAY_LINES);
	auto lineObj = [&](int i) {
		return c.ds((uint16_t)(0x3633 + (uint16_t)(c.g8(G_NUM_OBJECTS) - (k - i)) * 0x377));
	};
	if (c.g8(G_CLIPPED_LEFT))
		for (int i = 1; i <= k; i++)
			c.ww(lineObj(i), 0x346, 0);
	if (c.g8(G_CLIPPED_RIGHT))
		for (int i = 1; i <= k; i++) {
			Ptr o = lineObj(i);
			uint16_t tw = (uint16_t)(c.rw(o, 0x343) - (lens[i] - 1) * 2);
			c.ww(o, 0x346, (uint16_t)(0x27F - tw));
		}
	for (int i = 1; i <= k; i++) {
		Ptr o = lineObj(i);
		if (i == 1) {
			uint16_t above = (uint16_t)((k - 1) * 15);
			uint16_t heroY = c.g16(g_heroY);
			if (c.g8(g_room) == room::R05_CAVE_OVERVIEW) { // g_room
				c.ww(o, 0x348, (uint16_t)(heroY - 0x36 - above));
			} else {
				uint16_t y = (uint16_t)(heroY - 0xA4 - above);
				switch (c.g8(g_heroScale)) { // g_heroScale: smaller hero, lower text
				case 3: case 4: y = (uint16_t)(y + 0x1E); break;
				case 5: case 6: y = (uint16_t)(y + 0x3C); break;
				case 7: case 8: y = (uint16_t)(y + 0x5A); break;
				}
				c.ww(o, 0x348, y);
			}
			if ((int16_t)c.rw(o, 0x348) < 0)
				c.ww(o, 0x348, 0);
		} else {
			c.ww(o, 0x348, (uint16_t)(c.rw(lineObj(1), 0x348) + (i - 1) * 15));
		}
		int32_t pos = (int32_t)(int16_t)c.rw(o, 0x348) * 640 + (int16_t)c.rw(o, 0x346);
		c.wd(o, 0x008, (uint32_t)pos);
		c.wd(o, 0x00C, (uint32_t)pos);
	}
	if (c.g8(G_KEEP_STATE) && (int16_t)c.rw(c.ds((uint16_t)(0x3633 + c.g8(G_TEXT_FIRST_OBJ) * 0x377)), 0x348) < 0x32)
		c.callFar(22, 0x2CA6); // HideHotspotName
	c.setPstr(c.ds(G_LAST_SAY), c.pstr(c.ds(G_SAY_LINE1)), 0x46);
}

// procedure DrawStatusLine(s: String; colour: Byte)   (24:44FD)
// builds the status line sprite (drawn by RenderFrame)
void DrawStatusLine(Ctx &c) {
	std::string s = arg70(c, 8);
	if (c.g8(g_statusPending))
		return;
	c.s8(g_statusPending, 1);
	c.s16(0xFB42, c.g16(g_objects + 0xDA8));
	c.s32(0xFB08, c.g32(g_objects + 0xA6D));
	c.s32(0xFB0C, c.g32(g_objects + 0xA71));
	c.s16(0xFB64, c.g16(g_objects + 0xDB5));
	c.callFar(9, 0x3EF6, Args().p(c.gp(0x40A8))); // MemFree
	uint32_t mem = allocTextSprite(c, (uint8_t)s.size());
	c.s32(g_objects + 0xA75, mem);
	uint16_t w = buildTextSprite(c, s, c.argB(6), Ptr{(uint16_t)mem, (uint16_t)(mem >> 16)});
	c.s16(0xFB58, w);
	c.s16(g_objects + 0xDB5, (uint16_t)(s.size() - 1));
	c.s8(g_objects + 0xDC1, 0x7B);
}

constexpr uint16_t NAME_OBJ = 0x39AA; // object 1: the hotspot name at the cursor

void placeHotspotName(Ctx &c) {
	uint16_t y = (uint16_t)(c.g8(g_cursorLabelDY) + c.g16(g_pointerY));
	if (y < 0x30)
		y = 0x30;
	Ptr o = c.ds(NAME_OBJ);
	uint16_t x = (uint16_t)((int16_t)c.g16(g_pointerX) - (c.rw(o, 0x343) >> 1) + c.g8(g_hotspotName) - 1);
	c.callFar(24, 0x3DAB, Args().p(o).w(x).w(y)); // ObjectSetPos
}

// procedure DrawHotspotName(s: String; colour: Byte)   (24:42A9)
void DrawHotspotName(Ctx &c) {
	std::string s = arg70(c, 8);
	uint8_t len = (uint8_t)s.size();
	Ptr o = c.ds(NAME_OBJ);
	uint32_t mem = allocTextSprite(c, len);
	c.wd(o, 0x10, mem);
	uint16_t w = buildTextSprite(c, s, c.argB(6), Ptr{(uint16_t)mem, (uint16_t)(mem >> 16)});
	c.ww(o, 0x343, w);
	c.wb(o, 0x345, GLYPH_H);
	c.wb(o, 0x001, 1);
	c.wb(o, 0x340, 1);
	c.wb(o, 0x342, 0);
	c.wb(o, 0x002, 0);
	c.ww(o, 0x350, (uint16_t)(len - 1));
	c.wd(o, 0x34A, 0);
	c.ww(o, 0x34E, 1);
	c.wb(o, 0x003, 6);
	c.wb(o, 0x353, 0);
	c.wb(o, 0x35C, 0x7B);
	placeHotspotName(c);
	c.wd(o, 0x00C, c.rd(o, 0x008));
}

// procedure UpdateStatusLine(var hotspot: Byte)   (22:932A)
// shows, moves or removes the name of the hotspot under the cursor
void UpdateStatusLine(Ctx &c) {
	constexpr uint16_t G_NAME = 0xF6E4, G_PREV = 0xFBF5, G_NAMES = 0xD104;
	uint8_t h = c.rb(c.argP(6), 0);
	Ptr name = c.ds((uint16_t)(G_NAMES + h * 0x2F));
	if (c.g8(g_hotspotNameShown) == 0) {
		if (h > 0x11) {
			c.setPstr(c.ds(G_NAME), c.pstr(name), 0x14);
			c.s8(g_labelObj + 2, 3);
			c.callFar(24, 0x42A9, Args().p(c.ds(G_NAME)).b(0x3F)); // DrawHotspotName
			c.s8(g_hotspotNameShown, 1);
			c.s8(G_PREV, h);
		} else {
			c.s8(g_labelObj + 2, 0xFF);
		}
		return;
	}
	if (h == c.g8(G_PREV) || c.pstr(name) == c.pstr(c.ds(G_NAME))) {
		if (h > 0x11) {
			c.s8(g_labelObj + 2, 3);
			placeHotspotName(c);
		}
	} else {
		c.s8(g_hotspotNameShown, 0);
		c.s8(g_freePending, 1);
		c.s8(g_labelObj + 2, 1);
		c.s8(g_labelObj + 1, 1);
	}
}

Register reg({
	{"DrawStatusLine", 24, 0x44FD, 6, FAR, DrawStatusLine},
	{"DrawHotspotName", 24, 0x42A9, 6, FAR, DrawHotspotName},
	{"UpdateStatusLine", 22, 0x932A, 4, FAR, UpdateStatusLine},
	{"ShowSayText", 4, 0x0002, 0x16, FAR, ShowSayText},
	{"MarkSayText", 24, 0x4C56, 4, FAR, MarkSayText},
	{"Say", 22, 0x32CB, 0x14, FAR, Say},
	{"RenderText", 24, 0x494C, 12, FAR, RenderText},
	{"RenderTextLine", 22, 0x52C2, 12, FAR, RenderTextLine},
	{"RemoveSayText", 24, 0x5351, 0, FAR, RemoveSayText},
});

} // namespace
} // namespace native

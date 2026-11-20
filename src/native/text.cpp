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
#include "game.h"
#include "globals.h"
#include "native.h"
#include "resource.h"
#include "rooms.h"

namespace native {
namespace {

constexpr int GLYPH_H = 18;

} // namespace

// Renders s with the font into a sprite at dst (18 lines, colour 0x3F
// replaced by `colour`; `spaced`: code 0x63 between characters, one pixel
// overlap). Returns the width of the last line (all are equally wide).
uint16_t buildTextSprite(Ctx &c, const std::string &s, uint8_t colour, Ptr dst, bool spaced) {
	uint8_t len = (uint8_t)s.size();
	std::vector<Ptr> glyph(len + 1);
	for (int i = 1; i <= len; i++) {
		uint8_t g = c.g8((uint16_t)(g_glyphOfChar + (uint8_t)s[i - 1]));
		glyph[i] = c.gp((uint16_t)(g_glyphs + g * 4));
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
			if (i > 1 && spaced) {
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

namespace {

uint32_t allocTextSprite(Ctx &c, uint8_t len) {
	uint16_t size = (uint16_t)(len * GLYPH_H + len * GLYPH_H * GLYPH_H);
	return c.callFar(9, 0x3E99, Args().w(c.g8(g_allocFlag)).d(size)); // MemAlloc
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

	c.s8(g_numObjects, (uint8_t)(c.g8(g_numObjects) + 1));
	uint8_t objNo = (uint8_t)(c.g8(g_textFirstObj) + slot - 1);
	uint16_t size = (uint16_t)(len * GLYPH_H + len * GLYPH_H * GLYPH_H);
	uint16_t slotRec = (uint16_t)(g_textSlots + slot * 3);
	c.s16(slotRec, size);
	c.s8((uint16_t)(slotRec + 2), objNo);

	Ptr obj = gameObject(c, objNo);
	uint32_t mem = c.callFar(9, 0x3E99, Args().w(c.g8(g_allocFlag)).d(size)); // MemAlloc
	Ptr dst{(uint16_t)mem, (uint16_t)(mem >> 16)};
	c.wd(obj, 0x10, mem); // frame 1

	uint16_t width = buildTextSprite(c, s, colour, dst);

	c.wb(obj, obj::HEIGHT, GLYPH_H);
	c.wb(obj, obj::CHANGED, 1);
	c.wb(obj, obj::FRAME, 1);
	c.wb(obj, obj::DEPTH, 0);
	c.wb(obj, obj::LAYER, 3);
	c.ww(obj, obj::CHANCE, (uint16_t)(len - 1));
	c.wd(obj, obj::ORIGIN, 0);
	c.ww(obj, obj::PERIOD, 1);
	c.wb(obj, obj::MODE, 6);
	c.wb(obj, obj::EXTRA, 0);
	c.wb(obj, obj::MASKED, 0x7B);
	c.ww(obj, obj::WIDTH, width);
	if (x == 0) {
		x = (uint16_t)(0x140 - (width >> 1) + len - 1); // centred
		c.setArgW(14, x);
	}
	c.callFar(24, 0x3DAB, Args().p(obj).w(x).w(y)); // ObjectSetPos
	c.wd(obj, obj::FRAMES, c.rd(obj, obj::POS));
	if (c.g8(g_barOpen))
		c.s8((uint16_t)(g_savedState + objNo), c.rb(obj, obj::LAYER));
}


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
	int32_t origin = (int32_t)c.rd(spk, obj::ORIGIN);
	uint16_t spkX = c.rw(spk, obj::X), spkW = c.rw(spk, obj::WIDTH);
	uint8_t originX = origin > 0 ? (uint8_t)(origin % 640) : 0;

	// the string goes in as a local copy, as in the original
	Machine &m = c.m;
	uint32_t savedSp = m.cpu.r[R_SP];
	m.cpu.r[R_SP] = (uint16_t)(m.cpu.sp() - 0x100); // room for the copy
	Ptr tmp{m.cpu.sp(), m.cpu.s[S_SS].sel};
	c.setPstr(tmp, s);
	c.callFar(24, 0x494C, Args().b(slot).w(1).w(1).p(tmp).b(colour)); // RenderText
	m.cpu.r[R_SP] = savedSp;

	Ptr obj = gameObject(c, c.g8(g_numObjects));
	uint16_t tw = (uint16_t)(c.rw(obj, obj::WIDTH) - (len - 1) * 2);
	int16_t x = (int16_t)(int32_t)((int32_t)(int16_t)(spkX - originX) + (spkW >> 1) - (tw >> 1));
	if (x < 0) {
		x = 0;
		c.s8(g_clippedLeft, 1);
	}
	if (x + (int16_t)tw > 0x27F) {
		x = (int16_t)(x - (x + (int16_t)tw - 0x27F));
		c.s8(g_clippedRight, 1);
	}
	c.ww(obj, obj::X, (uint16_t)x);
	int16_t pos = (int16_t)(c.rw(obj, obj::Y) * 0x280 + x);
	c.wd(obj, obj::POS, (uint32_t)(int32_t)pos);
	c.wd(obj, obj::FRAMES, (uint32_t)(int32_t)pos);
	c.s8(g_sayLines, slot);

	uint8_t t = len < 15 ? 15 : len;
	uint8_t speed = (uint8_t)((uint16_t)(c.g16(g_textSpeed) - 0x1AC) / 10);
	t = (uint8_t)((t >> 2) * speed + 2);
	c.callFar(24, 0x4C56, Args().p(obj));
	if (slot == 1)
		c.s16(g_sayTime, t);
	else
		c.s16(g_sayTime, (uint16_t)(c.g16(g_sayTime) + t));
	if (len == 1)
		c.s16(g_sayTime, 1);
}

// procedure RemoveSayText   (24:5351)
void RemoveSayText(Ctx &c) {
	if (c.g8(g_subtitleEnded) == 0)
		return;
	uint8_t k = c.g8(g_sayLines);
	for (int i = k; i >= 1; i--) {
		Ptr o = gameObject(c, (uint8_t)(c.g8(g_textFirstObj) + i - 1));
		c.wb(o, obj::LAYER, 1);
		c.wb(o, obj::CHANGED, 1);
	}
	c.callFar(24, 0x384E); // RenderFrame: erase the texts
	for (int i = k; i >= 1; i--) {
		Ptr o = gameObject(c, c.g8((uint16_t)(g_textSlots + i * 3 + 2)));
		c.callFar(9, 0x3EF6, Args().p(c.rp(o, 0x10))); // MemFree
	}
	c.s8(g_numObjects, (uint8_t)(c.g8(g_numObjects) - k));
	c.s8(g_sayTextShown, 0);
	c.s8(g_sayActive, 0); // g_sayActive
	c.s8(g_lastSay, 0); // g_lastSay
}

// procedure MarkSayText(var obj)   (24:4C56)
void MarkSayText(Ctx &c) {
	Ptr o = c.argP(6);
	c.wb(o, obj::LAYER, 3);
	c.wd(o, obj::CLIP_LEFT, 0);
	c.wb(o, obj::MODE, 4);
	c.wb(o, obj::RUNNING, 1);
	c.s8(g_sayTextShown, 1);
}

// procedure Say(l1, l2, l3, l4, l5: String[70])   (22:32CB)
// stores up to five lines of speech for ShowSayText (4:0002)
void Say(Ctx &c) {
	constexpr uint16_t LINE_SIZE = 0x48;
	std::string l[5];
	for (int i = 0; i < 5; i++) {
		l[i] = c.pstr(c.argP(0x16 - i * 4));
		if (l[i].size() > 0x46)
			l[i].resize(0x46);
	}
	c.s8(g_sayActive, 1); // g_sayActive
	for (int i = 0; i < 5; i++)
		c.setPstr(c.ds((uint16_t)(g_sayLine1 + i * LINE_SIZE)), l[i], 0x46);
}

// procedure PlaceSayText(line: Byte; x, y: Integer; text: String[70];
// color: Byte)   (22:54BE)
// One line of a subtitle as a text object (RenderText makes the next
// object), centred on x and kept on the screen; its time on screen
// (by its length and g_textSpeed) starts g_sayTime (line 1) or adds to it.
// The y position is set by the caller.
void PlaceSayText(Ctx &c) {
	uint16_t bp = c.frame(0x50).off;
	uint8_t line = c.argB(16);
	Ptr text = c.ss((uint16_t)(bp - 0x48)); // the value parameter
	std::string str = c.pstr(c.argP(8));
	if (str.size() > 0x46)
		str.resize(0x46);
	c.setPstr(text, str, 0x46);
	uint8_t len = (uint8_t)str.size();
	c.callFar(24, 0x494C, Args().w(line).w(1).w(1).p(text).w(c.argB(6))); // RenderText
	Ptr o = gameObject(c, c.g8(g_numObjects));
	uint16_t w = (uint16_t)(c.rw(o, obj::WIDTH) - (len - 1) * 2); // without the spacing
	int16_t x = (int16_t)(c.argW(14) - (w >> 1));
	if (x < 0)
		x = 0;
	if ((int16_t)(x + w) > 0x27F)
		x = (int16_t)(x - ((uint16_t)(x + w) - 0x27F));
	c.ww(o, obj::X, (uint16_t)x);
	int32_t pos = (int16_t)(uint16_t)(c.rw(o, obj::Y) * 0x280 + x); // (16 bits, sign-extended)
	c.wd(o, obj::POS, (uint32_t)pos);
	c.wd(o, obj::FRAMES, (uint32_t)pos);
	c.s8(g_sayLines, line);
	uint8_t speed = (uint8_t)((uint16_t)(c.g16(g_textSpeed) - 0x1AC) / 10);
	uint8_t time = (uint8_t)(((len < 0xF ? 0xF : len) >> 2) * speed + 2);
	c.callFar(24, 0x4C56, Args().p(o)); // MarkSayText
	uint16_t cx = (uint16_t)c.cpu.r[R_CX];
	c.s16(g_sayTime, line == 1 ? time : (uint16_t)(c.g16(g_sayTime) + time));
	c.cpu.set16(R_AX, time);
	c.cpu.set16(R_CX, cx);
	c.cpu.loadSeg(S_ES, c.cpu.s[S_SS].sel);
}

// procedure SequenceShowSubtitle   (22:7FDE)
// The subtitle stored by SetTalkTarget: its lines (the first always,
// the others when not empty) placed at the subtitle position, one under
// the other (15 pixels apart).
void SequenceShowSubtitle(Ctx &c) {
	constexpr uint16_t LINE_SIZE = 0x48;
	uint16_t es = c.cpu.s[S_ES].sel;
	if (c.g8(g_sayTextShown))
		c.callFar(24, 0x5351); // RemoveSayText
	for (int i = 1; i <= 5; i++) {
		Ptr line = c.ds((uint16_t)(g_subtitleLines + (i - 1) * LINE_SIZE));
		if (i == 1 || c.rb(line, 0))
			c.callFar(22, 0x54BE, Args().w((uint16_t)i).w(c.g16(g_subtitleX)).w(c.g16(g_subtitleY)).p(line)
			                          .w(c.g8(g_subtitleColor))); // PlaceSayText
	}
	uint8_t k = c.g8(g_sayLines);
	auto lineObj = [&](int i) { return gameObject(c, (uint16_t)(c.g8(g_numObjects) - (k - i))); };
	for (int i = 1; i <= k; i++) {
		Ptr o = lineObj(i);
		c.ww(o, obj::Y, i == 1 ? c.g16(g_subtitleY) : (uint16_t)(c.rw(lineObj(1), obj::Y) + (i - 1) * 0xF));
		c.callFar(25, 0x0CA0, Args()); // (SYS_LongMul, as counted by the original)
		int32_t pos = (int32_t)(int16_t)c.rw(o, obj::Y) * 0x280 + (int16_t)c.rw(o, obj::X);
		c.wd(o, obj::POS, (uint32_t)pos);
		c.wd(o, obj::FRAMES, (uint32_t)pos);
		es = c.m.segSel[26];
	}
	if (c.g8(g_barOpen) && (int16_t)c.rw(gameObject(c, c.g8(g_textFirstObj)), obj::Y) < 0x32)
		c.callFar(22, 0x2CA6); // HideHotspotName
	c.cpu.loadSeg(S_ES, es);
}

// procedure ShowSayText(l1, l2, l3, l4, l5: String[70])   (4:0002)
// Nested in RoomLoop (frame link at [bp+6], unused). Shows the lines above
// the hero unless the same text is already on screen.
void ShowSayText(Ctx &c) {
	constexpr uint16_t LINE_SIZE = 0x48;
	constexpr uint16_t HERO = 0x3D21; // object 2
	std::string l[5];
	for (int i = 0; i < 5; i++) {
		l[i] = c.pstr(c.argP(0x18 - i * 4));
		if (l[i].size() > 0x46)
			l[i].resize(0x46);
	}
	for (int i = 0; i < 5; i++)
		c.setPstr(c.ds((uint16_t)(g_sayLine1 + i * LINE_SIZE)), l[i], 0x46);
	if (c.pstr(c.ds(g_sayLine1)) == c.pstr(c.ds(g_lastSay)))
		return;
	if (c.g8(g_sayTextShown))
		c.callFar(24, 0x5351); // RemoveSayText
	c.s8(g_clippedRight, 0);
	c.s8(g_clippedLeft, 0);
	uint16_t lens[6] = {};
	for (int i = 1; i <= 5; i++) {
		Ptr line = c.ds((uint16_t)(g_sayLine1 + (i - 1) * LINE_SIZE));
		if (i == 1 || c.rb(line, 0) != 0)
			c.callFar(22, 0x52C2, Args().b((uint8_t)i).p(c.ds(HERO)).p(line).b(0x3F)); // RenderTextLine
		lens[i] = c.rb(line, 0);
	}
	uint8_t k = c.g8(g_sayLines);
	auto lineObj = [&](int i) {
		return gameObject(c, (uint16_t)(c.g8(g_numObjects) - (k - i)));
	};
	if (c.g8(g_clippedLeft))
		for (int i = 1; i <= k; i++)
			c.ww(lineObj(i), 0x346, 0);
	if (c.g8(g_clippedRight))
		for (int i = 1; i <= k; i++) {
			Ptr o = lineObj(i);
			uint16_t tw = (uint16_t)(c.rw(o, obj::WIDTH) - (lens[i] - 1) * 2);
			c.ww(o, obj::X, (uint16_t)(0x27F - tw));
		}
	for (int i = 1; i <= k; i++) {
		Ptr o = lineObj(i);
		if (i == 1) {
			uint16_t above = (uint16_t)((k - 1) * 15);
			uint16_t heroY = c.g16(g_heroY);
			if (c.g8(g_room) == room::R05_CAVE_OVERVIEW) { // g_room
				c.ww(o, obj::Y, (uint16_t)(heroY - 0x36 - above));
			} else {
				uint16_t y = (uint16_t)(heroY - 0xA4 - above);
				switch (c.g8(g_heroScale)) { // g_heroScale: smaller hero, lower text
				case 3: case 4: y = (uint16_t)(y + 0x1E); break;
				case 5: case 6: y = (uint16_t)(y + 0x3C); break;
				case 7: case 8: y = (uint16_t)(y + 0x5A); break;
				}
				c.ww(o, obj::Y, y);
			}
			if ((int16_t)c.rw(o, obj::Y) < 0)
				c.ww(o, obj::Y, 0);
		} else {
			c.ww(o, obj::Y, (uint16_t)(c.rw(lineObj(1), 0x348) + (i - 1) * 15));
		}
		int32_t pos = (int32_t)(int16_t)c.rw(o, obj::Y) * 640 + (int16_t)c.rw(o, obj::X);
		c.wd(o, obj::POS, (uint32_t)pos);
		c.wd(o, obj::FRAMES, (uint32_t)pos);
	}
	if (c.g8(g_barOpen) && (int16_t)c.rw(gameObject(c, c.g8(g_textFirstObj)), 0x348) < 0x32)
		c.callFar(22, 0x2CA6); // HideHotspotName
	c.setPstr(c.ds(g_lastSay), c.pstr(c.ds(g_sayLine1)), 0x46);
}

// procedure DrawStatusLine(s: String; colour: Byte)   (24:44FD)
// builds the status line sprite (drawn by RenderFrame)
void DrawStatusLine(Ctx &c) {
	std::string s = arg70(c, 8);
	if (c.g8(g_statusPending))
		return;
	c.s8(g_statusPending, 1);
	c.s16(g_statusSaveWidth, c.g16(g_objects + 3 * obj::SIZE + obj::WIDTH));
	c.s32(g_statusSavePos, c.g32(g_objects + 3 * obj::SIZE + obj::POS));
	c.s32(g_statusSaveFrame, c.g32(g_objects + 3 * obj::SIZE + obj::FRAMES));
	c.s16(g_statusSaveInset, c.g16(g_objects + 3 * obj::SIZE + obj::CHANCE));
	c.callFar(9, 0x3EF6, Args().p(c.gp(g_objects + 3 * obj::SIZE + obj::FRAMES + 4))); // MemFree
	uint32_t mem = allocTextSprite(c, (uint8_t)s.size());
	c.s32(g_objects + 3 * obj::SIZE + obj::FRAMES + 4, mem);
	uint16_t w = buildTextSprite(c, s, c.argB(6), Ptr{(uint16_t)mem, (uint16_t)(mem >> 16)});
	c.s16(g_statusWidth, w);
	c.s16(g_objects + 3 * obj::SIZE + obj::CHANCE, (uint16_t)(s.size() - 1));
	c.s8(g_objects + 3 * obj::SIZE + obj::MASKED, 0x7B);
}

constexpr uint16_t NAME_OBJ = 0x39AA; // object 1: the hotspot name at the cursor

void placeHotspotName(Ctx &c) {
	uint16_t y = (uint16_t)(c.g8(g_cursorLabelDY) + c.g16(g_pointerY));
	if (y < 0x30)
		y = 0x30;
	Ptr o = c.ds(NAME_OBJ);
	uint16_t x = (uint16_t)((int16_t)c.g16(g_pointerX) - (c.rw(o, obj::WIDTH) >> 1) + c.g8(g_hotspotName) - 1);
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
	c.ww(o, obj::WIDTH, w);
	c.wb(o, obj::HEIGHT, GLYPH_H);
	c.wb(o, obj::CHANGED, 1);
	c.wb(o, obj::FRAME, 1);
	c.wb(o, obj::DEPTH, 0);
	c.wb(o, obj::LAYER, 0);
	c.ww(o, obj::CHANCE, (uint16_t)(len - 1));
	c.wd(o, obj::ORIGIN, 0);
	c.ww(o, obj::PERIOD, 1);
	c.wb(o, obj::MODE, 6);
	c.wb(o, obj::EXTRA, 0);
	c.wb(o, obj::MASKED, 0x7B);
	placeHotspotName(c);
	c.wd(o, obj::FRAMES, c.rd(o, obj::POS));
}

// procedure UpdateStatusLine(var hotspot: Byte)   (22:932A)
// shows, moves or removes the name of the hotspot under the cursor
void UpdateStatusLine(Ctx &c) {
	constexpr uint16_t G_NAMES = 0xD104;
	uint8_t h = c.rb(c.argP(6), 0);
	Ptr name = c.ds((uint16_t)(G_NAMES + h * 0x2F));
	if (c.g8(g_hotspotNameShown) == 0) {
		if (h > 0x11) {
			c.setPstr(c.ds(g_hotspotName), c.pstr(name), 0x14);
			c.s8(g_labelObj + obj::LAYER, 3);
			c.callFar(24, 0x42A9, Args().p(c.ds(g_hotspotName)).b(0x3F)); // DrawHotspotName
			c.s8(g_hotspotNameShown, 1);
			c.s8(g_prevHotspot, h);
		} else {
			c.s8(g_labelObj + obj::LAYER, 0xFF);
		}
		return;
	}
	if (h == c.g8(g_prevHotspot) || c.pstr(name) == c.pstr(c.ds(g_hotspotName))) {
		if (h > 0x11) {
			c.s8(g_labelObj + obj::LAYER, 3);
			placeHotspotName(c);
		}
	} else {
		c.s8(g_hotspotNameShown, 0);
		c.s8(g_freePending, 1);
		c.s8(g_labelObj + obj::LAYER, 1);
		c.s8(g_labelObj + obj::CHANGED, 1);
	}
}

// procedure TextToObjects(s: String; colour: Byte)   (24:470A)
// Builds the text sprite of object 3 (the status line) from the font's
// glyphs: s (at most 70 characters) row by row, 18 rows; a glyph row is
// run-length coded (0, n: n transparent pixels; 1: nothing; 0x3F: the
// colour; else a pixel), glyphs are separated by a 0x63 byte. The sprite
// goes into a block from MemAlloc, the object is placed centred at y 378.
// The locals live in the guest frame like the original's.
void TextToObjects(Ctx &c) {
	constexpr int ROWS = 0x12, MAX_LEN = 0x46;
	constexpr uint16_t STATUS = g_objects + 3 * obj::SIZE;
	uint16_t bp = c.frame(0x1E6).off;
	// var text: string[70]; glyphRow: array[1..70] of Pointer (the next
	// row of each character's glyph); dst, src: Pointer; ...
	Ptr text = c.ss(bp - 0x48), glyphRow = c.ss(bp - 0x1E6), dst = c.ss(bp - 0x50), src = c.ss(bp - 0x54);
	Ptr width = c.ss(bp - 0x56), ch = c.ss(bp - 0x4A), row = c.ss(bp - 0x49), pixels = c.ss(bp - 0x4B);
	Ptr limit = c.ss(bp - 0x1E6), x = c.ss(bp - 0x1E4); // reused: the loop bound and the x position
	auto advance = [&](Ptr p, int n) { c.ww(p, 0, (uint16_t)(c.rw(p) + n)); };

	Ptr s = c.argP(8);
	uint8_t len = c.rb(s);
	if (len >= MAX_LEN)
		len = MAX_LEN;
	c.wb(text, 0, len);
	for (int i = 1; i <= len; i++)
		c.wb(text, i, c.rb(s, i));
	uint16_t size = (uint16_t)(len * ROWS * ROWS + len * ROWS);
	uint32_t mem = c.callFar(9, 0x3E99, Args().w(c.g8(g_allocFlag)).w((int16_t)size < 0 ? 0xFFFF : 0).w(size)); // MemAlloc
	c.s32(STATUS + obj::FRAMES + 4, mem);
	c.wd(dst, 0, c.g32(STATUS + obj::FRAMES + 4));

	c.wb(limit, 0, len);
	if (len >= 1)
		for (c.wb(ch, 0, 1);; c.wb(ch, 0, (uint8_t)(c.rb(ch) + 1))) {
			uint8_t glyph = c.g8((uint16_t)(g_glyphOfChar + c.rb(text, c.rb(ch))));
			c.wd(glyphRow, c.rb(ch) * 4, c.g32((uint16_t)(g_glyphs + glyph * 4)));
			if (c.rb(ch) == c.rb(limit))
				break;
		}
	for (c.wb(row, 0, 1);; c.wb(row, 0, (uint8_t)(c.rb(row) + 1))) {
		c.ww(width, 0, 0);
		c.wb(limit, 0, len);
		if (len >= 1)
			for (c.wb(ch, 0, 1);; c.wb(ch, 0, (uint8_t)(c.rb(ch) + 1))) {
				c.wd(src, 0, c.rd(glyphRow, c.rb(ch) * 4));
				c.wb(pixels, 0, 1);
				if (c.rb(ch) > 1) { // separator
					c.wb(c.rp(dst), 0, 0x63);
					advance(width, 1);
					advance(dst, 1);
				}
				while (c.rb(pixels) <= ROWS) {
					uint8_t b = c.rb(c.rp(src));
					if (b == 0) { // transparent run: 0, n
						c.wb(c.rp(dst), 0, 0);
						advance(dst, 1);
						advance(src, 1);
						uint8_t n = c.rb(c.rp(src));
						c.wb(c.rp(dst), 0, n);
						c.wb(pixels, 0, (uint8_t)(c.rb(pixels) + n));
						advance(width, n);
						advance(dst, 1);
						advance(src, 1);
						continue;
					}
					if (b != 1) {
						c.wb(c.rp(dst), 0, b == 0x3F ? c.argB(6) : b);
						advance(dst, 1);
						advance(width, 1);
					}
					advance(src, 1);
					c.wb(pixels, 0, (uint8_t)(c.rb(pixels) + 1));
				}
				c.wd(glyphRow, c.rb(ch) * 4, c.rd(src));
				if (c.rb(ch) == c.rb(limit))
					break;
			}
		if (c.rb(row) == ROWS)
			break;
	}

	c.s16(STATUS + obj::WIDTH, c.rw(width));
	c.ww(x, 0, (uint16_t)(0x140 - ((uint16_t)(c.rw(width) - c.rb(text)) >> 1)));
	c.s8(STATUS + obj::HEIGHT, ROWS);
	c.s8(STATUS + obj::CHANGED, 1);
	c.s8(STATUS + obj::FRAME, 1);
	c.s8(STATUS + obj::DEPTH, 0);
	c.s8(STATUS + obj::LAYER, 0);
	c.s16(STATUS + obj::CHANCE, (uint16_t)(c.rb(text) - 1)); // the inset (MASKED = INSET)
	c.s32(STATUS + obj::ORIGIN, 0);
	c.s16(STATUS + obj::PERIOD, 1);
	c.s8(STATUS + obj::MODE, 6);
	c.s8(STATUS + obj::EXTRA, 0);
	c.s8(STATUS + obj::MASKED, obj::INSET);
	uint32_t pos = (uint32_t)(int32_t)(int16_t)c.g16(STATUS + obj::X) + 0x3B100; // y 378 * 640 + x
	c.s32(STATUS + obj::POS, pos);
	c.s32(STATUS + obj::FRAMES, c.g32(STATUS + obj::POS));
	uint16_t ax = (uint16_t)c.callFar(24, 0x3DAB, Args().p(c.ds(STATUS)).w(c.rw(x)).w(0x17A)); // ObjectSetPos
	c.cpu.set16(R_AX, ax);
	c.cpu.loadSeg(S_ES, c.cpu.s[S_SS].sel);
}

} // namespace

// the font glyph of character ch (code page 437); the characters without
// their own glyph get glyph 0x20
uint8_t fontGlyphOfChar(uint8_t ch) {
	// ' ' .. 0x84 ('ä')
	static const uint8_t ascii[] = {
		0x5A, 0x3E, 0x4F, 0x58, 0x57, 0x5B, 0x5C, 0x50,
		0x52, 0x53, 0x59, 0x4C, 0x3D, 0x3F, 0x3C, 0x54,
		0x4B, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48,
		0x49, 0x4A, 0x41, 0x4D, 0x55, 0x4E, 0x56, 0x40,
		0x20, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
		0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F,
		0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17,
		0x18, 0x19, 0x1A, 0x20, 0x20, 0x20, 0x20, 0x20,
		0x51, 0x1E, 0x1F, 0x20, 0x21, 0x22, 0x23, 0x24,
		0x25, 0x26, 0x27, 0x28, 0x29, 0x2A, 0x2B, 0x2C,
		0x2D, 0x2E, 0x2F, 0x30, 0x31, 0x32, 0x33, 0x34,
		0x35, 0x36, 0x37, 0x20, 0x20, 0x20, 0x20, 0x20,
		0x20, 0x3A, 0x20, 0x20, 0x39,
	};
	// 0x8E ('Ä') .. 0x9A ('Ü')
	static const uint8_t upper[] = {
		0x1C, 0x20, 0x20, 0x20, 0x20, 0x20, 0x38, 0x20,
		0x20, 0x20, 0x20, 0x1B, 0x1D,
	};
	if (ch >= 0x20 && ch <= 0x84)
		return ascii[ch - 0x20];
	if (ch >= 0x8E && ch <= 0x9A)
		return upper[ch - 0x8E];
	return ch == 0xE1 ? 0x3B : 0x20; // 'ß'
}

namespace {

// procedure InitGlyphOfCharTable   (24:571E): g_glyphOfChar[ch] is the
// font glyph of character ch. The original's loop variable is a global
// byte (g_charLoop), left at 0xFF.
void InitGlyphOfCharTable(Ctx &c) {
	for (int ch = 0; ch <= 0xFF; ch++)
		c.s8((uint16_t)(g_glyphOfChar + ch), fontGlyphOfChar((uint8_t)ch));
	c.s8(g_charLoop, 0xFF);
}

Register reg({
	{"InitGlyphOfCharTable", 24, 0x571E, 0, FAR, InitGlyphOfCharTable},
	{"TextToObjects", 24, 0x470A, 6, FAR, TextToObjects},
	{"DrawStatusLine", 24, 0x44FD, 6, FAR, DrawStatusLine},
	{"DrawHotspotName", 24, 0x42A9, 6, FAR, DrawHotspotName},
	{"UpdateStatusLine", 22, 0x932A, 4, FAR, UpdateStatusLine},
	{"ShowSayText", 4, 0x0002, 0x16, FAR, ShowSayText},
	{"MarkSayText", 24, 0x4C56, 4, FAR, MarkSayText},
	{"Say", 22, 0x32CB, 0x14, FAR, Say},
	{"RenderText", 24, 0x494C, 12, FAR, RenderText},
	{"RenderTextLine", 22, 0x52C2, 12, FAR, RenderTextLine},
	{"RemoveSayText", 24, 0x5351, 0, FAR, RemoveSayText},
	{"PlaceSayText", 22, 0x54BE, 12, FAR, PlaceSayText},
	{"SequenceShowSubtitle", 22, 0x7FDE, 0, FAR, SequenceShowSubtitle},
});

} // namespace
} // namespace native

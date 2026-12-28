// The start menu, see launcher.h.
#include "launcher.h"

#include <SDL.h>

#include <algorithm>
#include <array>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <sstream>
#include <vector>

#include "canvas.h"
#include "filedialog.h"
#include "fileutil.h"
#include "filter.h"
#include "native/resource.h"
#include "vfs.h"

namespace fs = std::filesystem;

// ---------------------------------------------------------------------------
// settings.ini

void Settings::load(const std::string &path) {
	FILE *f = fsu::open(path, "rb");
	if (!f)
		return;
	char line[1024];
	while (fgets(line, sizeof(line), f)) {
		std::string l = line;
		while (!l.empty() && (l.back() == '\n' || l.back() == '\r' || l.back() == ' '))
			l.pop_back();
		size_t eq = l.find('=');
		if (eq == std::string::npos)
			continue;
		std::string k = l.substr(0, eq), v = l.substr(eq + 1);
		int n = atoi(v.c_str());
		if (k == "scale")
			scale = std::clamp(n, 1, 6);
		else if (k == "fullscreen")
			fullscreen = n != 0;
		else if (k == "filter") {
			FilterSpec fs;
			if (parseFilter(v, fs))
				filter = v;
		} else if (k == "strip")
			strip = n != 0;
		else if (k == "sprites")
			sprites = std::clamp(n, 0, 2);
		else if (k == "music")
			music = std::clamp(n, 0, 3);
		else if (k == "soundfont")
			soundfont = v;
		else if (k == "spots")
			spots = n != 0;
		else if (k == "launcher")
			launcher = n != 0;
	}
	fclose(f);
}

void Settings::save(const std::string &path) const {
	FILE *f = fsu::open(path, "wb");
	if (!f)
		return;
	fprintf(f, "scale=%d\nfullscreen=%d\nfilter=%s\nstrip=%d\nsprites=%d\nmusic=%d\nspots=%d\nlauncher=%d\n", scale, fullscreen ? 1 : 0,
	        filter.c_str(), strip ? 1 : 0, sprites, music, spots ? 1 : 0, launcher ? 1 : 0);
	if (!soundfont.empty())
		fprintf(f, "soundfont=%s\n", soundfont.c_str());
	fclose(f);
}

bool isSoundFont(const std::string &path) {
	FILE *f = fsu::open(path, "rb");
	if (!f)
		return false;
	char h[12];
	bool ok = fread(h, 1, 12, f) == 12 && !memcmp(h, "RIFF", 4) && !memcmp(h + 8, "sfbk", 4);
	fclose(f);
	return ok;
}

std::string findSoundFont(const Settings &s) {
	if (!s.soundfont.empty() && isSoundFont(s.soundfont))
		return s.soundfont;
	std::vector<fs::path> dirs;
	if (char *pref = SDL_GetPrefPath("hwsaga", "hoehlenwelt")) {
		dirs.push_back(fsu::path(pref));
		SDL_free(pref);
	}
	if (char *base = SDL_GetBasePath()) {
		dirs.push_back(fsu::path(base));
		dirs.push_back(fsu::path(base) / "soundfonts");
		SDL_free(base);
	}
#if !defined(_WIN32) && !defined(__APPLE__)
	dirs.push_back("/usr/share/soundfonts");
	dirs.push_back("/usr/share/sounds/sf2");
	dirs.push_back("/usr/local/share/soundfonts");
#endif
	for (const fs::path &d : dirs) {
		std::error_code ec;
		std::vector<std::string> found;
		for (fs::directory_iterator it(d, ec), end; !ec && it != end; it.increment(ec)) {
			std::string ext = fsu::str(it->path().extension());
			for (char &c : ext)
				c = (char)tolower((unsigned char)c);
			if (ext == ".sf2")
				found.push_back(fsu::str(it->path()));
		}
		std::sort(found.begin(), found.end());
		// a General MIDI set first (default.sf2 is a link to one)
		std::stable_partition(found.begin(), found.end(), [](const std::string &p) {
			std::string n = fsu::str(fsu::path(p).filename());
			for (char &c : n)
				c = (char)tolower((unsigned char)c);
			return n.find("gm") != std::string::npos || n.find("default") != std::string::npos;
		});
		for (const std::string &p : found)
			if (isSoundFont(p))
				return p;
	}
	return "";
}

// ---------------------------------------------------------------------------
// the game's pictures

namespace launcher {

// the part of HW.nnn at `offset`, `n` bytes
bool readAt(const std::string &dir, int fileNo, uint32_t offset, size_t n, std::vector<uint8_t> &out) {
	char name[16];
	snprintf(name, sizeof(name), "HW.%03d", fileNo);
	std::string p = Vfs::findInDir(dir, name);
	FILE *f = p.empty() ? nullptr : fsu::open(p, "rb");
	if (!f)
		return false;
	out.resize(n);
	bool ok = fsu::seek(f, offset, SEEK_SET) == 0 && fread(out.data(), 1, n, f) == n;
	fclose(f);
	return ok;
}

// a 640 x 400 background (u32 size, PackBits RLE)
bool readPicture(const std::string &dir, int fileNo, uint32_t offset, std::vector<uint8_t> &pix) {
	std::vector<uint8_t> hdr, d;
	if (!readAt(dir, fileNo, offset, 4, hdr))
		return false;
	uint32_t size = hdr[0] | hdr[1] << 8 | hdr[2] << 16 | (uint32_t)hdr[3] << 24;
	if (size > 1000000 || !readAt(dir, fileNo, offset + 4, size, d))
		return false;
	pix.assign(640 * 400, 0);
	size_t o = 0, i = 0;
	while (o < pix.size() && i < d.size()) {
		uint8_t c = d[i++];
		if (c <= 0x80) {
			for (int k = 0; k < c && i < d.size() && o < pix.size(); k++)
				pix[o++] = d[i++];
		} else if (i < d.size()) {
			uint8_t v = d[i++];
			for (int k = 0; k < 256 - c && o < pix.size(); k++)
				pix[o++] = v;
		}
	}
	return true;
}

constexpr int ART_SCALE = 3; // the pictures enlarged with the xbr filter

// All optional: without the game's files the menu has plain colours.
struct Art {
	Image title; // the logo in the title picture, 640 x TITLE_H, cut out
	Image cave;  // the background, 640 x 400
	Image stone; // the frame of the game menu, 640 x 400
};

constexpr int TITLE_Y = 80, TITLE_H = 260;

Image enlarge(const std::vector<uint8_t> &pix, const uint32_t *pal, int y0, int h) {
	std::vector<uint32_t> src((size_t)640 * h);
	for (size_t i = 0; i < src.size(); i++)
		src[i] = pal[pix[(size_t)y0 * 640 + i]];
	FilterSpec xbr;
	xbr.xbr = true;
	ImageFilter f;
	f.configure(xbr, ART_SCALE, 640, h);
	Image im;
	im.w = f.outWidth();
	im.h = f.outHeight();
	im.px.resize((size_t)im.w * im.h);
	f.run(src.data(), im.px.data());
	for (uint32_t &p : im.px)
		p |= 0xFF000000u;
	return im;
}

// takes the black out of the title picture: the brighter, the more opaque;
// the picture's edges fade, or its glow would end in a straight line
void cutOut(Image &im) {
	const float edge = 80.0f * ART_SCALE;
	for (int y = 0; y < im.h; y++)
		for (int x = 0; x < im.w; x++) {
			uint32_t &p = im.px[(size_t)y * im.w + x];
			uint32_t m = std::max({p >> 16 & 255, p >> 8 & 255, p & 255});
			if (m == 0) {
				p = 0;
				continue;
			}
			float a = std::clamp(((float)m - 12) / 90, 0.0f, 1.0f);
			float dx = std::min(1.0f, std::min(x, im.w - 1 - x) / edge), dy = std::min(1.0f, std::min(y, im.h - 1 - y) / (edge / 4));
			a *= dx * dx * (3 - 2 * dx) * dy;
			// the colour as it looked on black
			float k = std::min(255.0f / m, a > 0 ? std::max(1.0f, 1 / (a * 1.6f)) : 1.0f);
			uint32_t out = (uint32_t)(a * 255 + 0.5f) << 24;
			for (int s = 0; s < 24; s += 8)
				out |= (uint32_t)((p >> s & 255) * k) << s;
			p = out;
		}
}

Art loadArt(const std::string &dir) {
	Art a;
	if (dir.empty())
		return a;
	uint32_t ui[256] = {};
	for (int k = 0; k < 64; k++)
		ui[k] = (uint32_t)(native::INTERFACE_COLOURS[k * 3] * 255 / 100) << 16 |
		        (uint32_t)(native::INTERFACE_COLOURS[k * 3 + 1] * 255 / 100) << 8 |
		        (uint32_t)(native::INTERFACE_COLOURS[k * 3 + 2] * 255 / 100);
	// a palette of HW.015 (6-bit); `game`: its first 64 are the interface colours
	auto palette = [&](uint32_t offset, bool game, uint32_t *out) {
		std::vector<uint8_t> d;
		if (!readAt(dir, 15, offset + 4, 768, d))
			return false;
		for (int k = 0; k < 256; k++) {
			auto x = [&](int c) { return (uint32_t)((d[k * 3 + c] << 2 | d[k * 3 + c] >> 4) & 255); };
			out[k] = game && k < 64 ? ui[k] : x(0) << 16 | x(1) << 8 | x(2);
		}
		return true;
	};
	std::vector<uint8_t> pix;
	uint32_t pal[256];
	if (readPicture(dir, 4, 8532514, pix)) // the game menu: interface colours only
		a.stone = enlarge(pix, ui, 0, 400);
	if (readPicture(dir, 12, 1427615, pix) && palette(70932, false, pal)) {
		a.title = enlarge(pix, pal, TITLE_Y, TITLE_H);
		cutOut(a.title);
	}
	if (readPicture(dir, 8, 2930579, pix) && palette(48316, true, pal)) // room 37h, the underwater tunnel
		a.cave = enlarge(pix, pal, 0, 400);
	return a;
}

// ---------------------------------------------------------------------------
// the menu

enum Item {
	PLAY, CHOOSE, SETTINGS, DATA, QUIT, // the start page
	DISPLAY, SIZE, STRIP, FILTER, SPRITES, // Bild
	MUSIC, SPOTS, MENU,                    // Spiel
	EXIT, SAVE_EXIT, EXIT_NOW,             // leaving the game
	SAVES, BACK, RESUME
};
enum Page { PAGE_START, PAGE_SETTINGS, PAGE_DATA, PAGE_EXIT };

const char *const TABS[] = {"Bild", "Spiel", "Tasten"};
const char *const KEYS[][2] = {{"Linksklick", "hingehen, benutzen"},
                               {"Rechtsklick auf etwas", "auswählen, was du damit machst"},
                               {"Maus an den oberen Rand", "Inventar, Karte, Hauptmenü"},
                               {"F2 / F5", "schnell speichern / laden und speichern"},
                               {"F9", "Weltkarte, sobald du sie hast"},
                               {"F6 / F7 / F8", "Bildfilter / Figuren / Fenstergröße"},
                               {"F10", "Einstellungen"},
                               {"F11 oder Alt+Enter", "Vollbild an oder aus"},
                               {"F12", "halten oder antippen: Klickbares zeigen"},
                               {"Esc", "Zwischensequenz überspringen"}};

const char *const FILTERS[] = {"nearest", "linear", "xbr", "crt", "xbr+crt"};
const char *const FILTER_NAMES[] = {"aus", "weich", "glatte Kanten", "Röhrenmonitor", "glatt und Röhre"};
const char *const FILTER_HINTS[] = {"Kein Filter: jeder Pixel scharf wie im Original.", "Die Pixel verlaufen weich ineinander.",
                                    "Schräge Kanten und Rundungen werden geglättet (xbr).",
                                    "Mit Bildzeilen wie auf einem alten Monitor.",
                                    "Glatte Kanten, dazu Bildzeilen wie auf einem alten Monitor."};
const char *const SPRITE_NAMES[] = {"wie im Original", "fein", "fein und weich"};
const char *const SPRITE_HINTS[] = {"Entfernte Figuren werden grob verkleinert, wie 1994.",
                                    "Entfernte Figuren behalten alle Einzelheiten.",
                                    "Dazu weiche Kanten, passt zu den glatten Bildfiltern."};

// colours: ice for the text, the logo's gold for the marked entry
constexpr uint32_t ICE = 0xFFC6DEE6, DIM = 0xFF8FB0BC, GOLD = 0xFFFFD75E, CRYSTAL = 0xFF5FE6F5, RED = 0xFFFF8A70;

// The start menu and the settings in the game (F10). All measures are in
// 1/480 of the picture height, in a box at least 640 and at most 854 wide.
class Menu {
public:
	enum Action { NONE, REDRAW, CHANGED, START_GAME, QUIT_GAME, SAVE_QUIT_GAME, CHOOSE_GAME, OPEN_SAVES };

	Menu(Settings &s, LauncherGame &g, bool inGame) : s_(s), g_(g), inGame_(inGame) { reset(); }

	void reset() {
		page_ = inGame_ ? PAGE_SETTINGS : PAGE_START;
		tab_ = 0;
		std::fill(std::begin(focus_), std::end(focus_), 0);
	}
	void setArt(Art a) {
		art_ = std::move(a);
		back_.resize(0, 0); // draw the background again
	}
	void gameChosen() { // back to the start, "Spielen" marked
		page_ = PAGE_START;
		focus_[key()] = 0;
	}

	std::string error;     // shown instead of the status
	std::string busy;      // work in progress, likewise
	int musicAtStart = -1; // in the game: the music set up at the start (musicSource)
	std::string soundfont; // findSoundFont: "" without
	bool canSave = false;  // in the game: "Speichern und beenden" is possible
	float mouseScale = 1;  // from window to canvas coordinates

	int music() const { return musicSource(s_.music, g_.cdAudio, !soundfont.empty()); }

	// keyboard and mouse; the caller handles quitting, dropped files and
	// window events
	Action handle(const SDL_Event &e) {
		int before = state();
		Settings old = s_;
		Action a = NONE;
		if (e.type == SDL_KEYDOWN || e.type == SDL_MOUSEBUTTONDOWN)
			error.clear();
		switch (e.type) {
		case SDL_KEYDOWN: a = keyDown(e.key); break;
		case SDL_MOUSEMOTION: { // only a moving mouse takes the mark
			int r = rowAt(e.motion.x * mouseScale, e.motion.y * mouseScale);
			if (r >= 0)
				focus_[key()] = r;
			break;
		}
		case SDL_MOUSEBUTTONDOWN: {
			float x = e.button.x * mouseScale, y = e.button.y * mouseScale;
			int t = tabAt(x, y), r = rowAt(x, y);
			if (t >= 0) {
				tab_ = t;
			} else if (r >= 0) {
				focus_[key()] = r;
				int it = rows()[(size_t)r];
				bool left = e.button.button == SDL_BUTTON_LEFT;
				if (left && !isValue(it))
					a = activate(it);
				else if (isValue(it))
					change(it, !left || (arrowL_ >= 0 && x >= arrowL_ - 12 * u_ && x < arrowL_ + 14 * u_) ? -1 : 1);
			}
			break;
		}
		case SDL_MOUSEWHEEL: // moves the mark, never changes a value
			if (e.wheel.y)
				move(e.wheel.y > 0 ? -1 : 1);
			break;
		}
		if (a != NONE)
			return a;
		if (s_.scale != old.scale || s_.fullscreen != old.fullscreen || s_.filter != old.filter ||
		    s_.sprites != old.sprites || s_.strip != old.strip || s_.music != old.music || s_.launcher != old.launcher ||
		    s_.soundfont != old.soundfont || s_.spots != old.spots)
			return CHANGED;
		return state() != before || e.type == SDL_KEYDOWN || e.type == SDL_MOUSEBUTTONDOWN ? REDRAW : NONE;
	}

	// a hotkey in the game: item `it` one step on; "Label: value"
	std::string step(int it, int d) {
		change(it, d);
		std::string t = label(it) + ": " + value(it);
		if (it == SPRITES && s_.sprites && s_.scale < 2)
			t += " (ab 2-fach)";
		return t;
	}

	// a short notice at the top of the picture, transparent elsewhere
	const Canvas &renderNotice(const std::string &t, int w, int h) {
		layout(w, h);
		c_.clear(0);
		float tw = Canvas::textWidth(Face::Text, 17 * u_, t) / u_, bw = tw + 70, x = (bw_ - bw) / 2;
		frame(x, 8, bw, 58);
		c_.text(Face::Text, X(x + 35), Y(43), 17 * u_, t, GOLD);
		return c_;
	}

	const Canvas &render(int w, int h) {
		layout(w, h);
		if (inGame_)
			c_.clear(0xB0030A10u); // the game, dimmed
		else
			background();
		arrowL_ = -1;
		if (page_ == PAGE_START)
			drawStart();
		else
			drawCard();
		// the status and the keys at the bottom
		std::string st = !error.empty() ? error : !busy.empty() ? busy : page_ == PAGE_START ? status() : "";
		std::string keys = keyHints();
		float kw = Canvas::textWidth(Face::Text, 13 * u_, keys) / u_;
		label(24, 464, 13, Canvas::fit(Face::Text, 13 * u_, st, (bw_ - 72 - kw) * u_), error.empty() ? DIM : RED);
		label(bw_ - 24 - kw, 464, 13, keys, DIM);
		return c_;
	}

private:
	Settings &s_;
	LauncherGame &g_;
	bool inGame_;
	Page page_ = PAGE_START;
	int tab_ = 0;
	int focus_[8] = {}; // the marked row of every page and tab
	Art art_;
	Canvas c_, back_;
	float u_ = 1, ox_ = 0, oy_ = 0, bw_ = 640; // the layout: unit, box
	float arrowL_ = -1;                        // the marked value's left arrow

	static constexpr float CARD_W = 580, CARD_Y = 116, CARD_H = 284, ROW_H = 30, START_Y = 196, START_H = 42;

	int key() const { return page_ == PAGE_SETTINGS ? 2 + tab_ : page_ == PAGE_DATA ? 1 : page_ == PAGE_EXIT ? 5 : 0; }
	int state() const { return page_ * 1000 + tab_ * 100 + focus_[key()]; }

	std::vector<int> rows() const {
		if (page_ == PAGE_START)
			return g_.dataDir.empty() ? std::vector<int>{CHOOSE, SETTINGS, QUIT}
			                          : std::vector<int>{PLAY, SETTINGS, DATA, QUIT};
		if (page_ == PAGE_DATA)
			return {CHOOSE, SAVES, BACK};
		if (page_ == PAGE_EXIT)
			return canSave ? std::vector<int>{SAVE_EXIT, EXIT_NOW, BACK} : std::vector<int>{EXIT_NOW, BACK};
		std::vector<int> r;
		if (tab_ == 0)
			r = {DISPLAY, SIZE, STRIP, FILTER, SPRITES};
		else if (tab_ == 1)
			r = {MUSIC, SPOTS, MENU};
		r.push_back(inGame_ ? RESUME : BACK);
		if (inGame_)
			r.push_back(EXIT);
		return r;
	}
	static bool isValue(int it) { return it >= DISPLAY && it <= MENU; }

	void move(int d) {
		int n = (int)rows().size();
		focus_[key()] = (focus_[key()] + d + n) % n;
	}

	Action keyDown(const SDL_KeyboardEvent &e) {
		SDL_Keycode k = e.keysym.sym;
		bool enter = k == SDLK_RETURN || k == SDLK_KP_ENTER;
		int it = rows()[(size_t)focus_[key()]];
		if (e.repeat && k != SDLK_UP && k != SDLK_DOWN)
			return NONE; // a key held down acts once
		if (enter && (e.keysym.mod & KMOD_ALT)) {
			if (inGame_)
				change(DISPLAY, 1);
		} else if (k == SDLK_ESCAPE || k == SDLK_BACKSPACE || (inGame_ && k == SDLK_F10)) {
			if (k == SDLK_F10)
				return START_GAME;
			return back(k == SDLK_BACKSPACE);
		} else if (k == SDLK_UP) {
			move(-1);
		} else if (k == SDLK_DOWN) {
			move(1);
		} else if (k == SDLK_LEFT || k == SDLK_RIGHT) {
			if (isValue(it))
				change(it, k == SDLK_LEFT ? -1 : 1);
		} else if (enter || k == SDLK_SPACE) {
			if (!isValue(it))
				return activate(it);
			change(it, 1);
		} else if (page_ == PAGE_SETTINGS && (k == SDLK_q || k == SDLK_e || k == SDLK_TAB)) {
			bool left = k == SDLK_q || (k == SDLK_TAB && (e.keysym.mod & KMOD_SHIFT));
			tab_ = (tab_ + (left ? 2 : 1)) % 3;
		}
		return NONE;
	}

	Action back(bool stay) {
		if (page_ == PAGE_EXIT) {
			page_ = PAGE_SETTINGS;
			return NONE;
		}
		if (inGame_)
			return START_GAME; // back to the game
		if (page_ == PAGE_START)
			return stay ? NONE : QUIT_GAME;
		page_ = PAGE_START;
		return NONE;
	}

	Action activate(int it) {
		switch (it) {
		case PLAY:
		case RESUME: return START_GAME;
		case QUIT:
		case EXIT_NOW: return QUIT_GAME;
		case SAVE_EXIT: return SAVE_QUIT_GAME;
		case EXIT:
			page_ = PAGE_EXIT;
			focus_[key()] = 0;
			break;
		case CHOOSE: return CHOOSE_GAME;
		case SAVES: return OPEN_SAVES;
		case SETTINGS: page_ = PAGE_SETTINGS; break;
		case DATA: page_ = PAGE_DATA; break;
		case BACK: return back(true);
		default: break;
		}
		return NONE;
	}

	int filterIndex() const {
		for (int k = 0; k < 5; k++)
			if (s_.filter == FILTERS[k])
				return k;
		return 0;
	}

	// The largest size offered: in a window what fits the screen; the full
	// screen only takes the picture filter's resolution from it.
	int maxScale() const { return s_.fullscreen ? 6 : fitScale(6, s_.strip); }
	int shownScale() const { return std::min(s_.scale, maxScale()); }

	// change item `it` by `d` (+1 / -1)
	void change(int it, int d) {
		auto cycle = [d](int v, int n) { return ((v + d) % n + n) % n; };
		switch (it) {
		case DISPLAY: s_.fullscreen = !s_.fullscreen; break;
		case SIZE: {
			int n = std::min(maxScale(), 4);
			if (n > 1) // else keep it: the filter and the sprites use it too
				s_.scale = cycle(std::min(s_.scale, n) - 1, n) + 1;
			break;
		}
		case STRIP: s_.strip = !s_.strip; break;
		case FILTER: s_.filter = FILTERS[cycle(filterIndex(), 5)]; break;
		case SPRITES: s_.sprites = cycle(s_.sprites, 3); break;
		case MUSIC: {
			// CD (only with audio tracks, else 1 is AdLib), AdLib, MIDI (with a
			// SoundFont), none
			std::vector<int> opts{1};
			if (g_.cdAudio)
				opts.push_back(2);
			if (!soundfont.empty())
				opts.push_back(3);
			opts.push_back(0);
			int n = (int)opts.size(), cur = 0, src = music();
			for (int k = 0; k < n; k++)
				if (musicSource(opts[k], g_.cdAudio, !soundfont.empty()) == src)
					cur = k;
			s_.music = opts[cycle(cur, n)];
			break;
		}
		case SPOTS: s_.spots = !s_.spots; break;
		case MENU: s_.launcher = !s_.launcher; break;
		default: break;
		}
	}

	std::string label(int it) const {
		switch (it) {
		case PLAY: return "Spielen";
		case CHOOSE: return page_ == PAGE_DATA ? "Andere Spieldaten wählen" : "Spieldaten wählen";
		case SETTINGS: return "Einstellungen";
		case DATA: return "Spieldaten";
		case QUIT: return "Beenden";
		case DISPLAY: return inGame_ ? "Vollbild" : "Im Vollbild spielen";
		case SIZE: return "Fenstergröße";
		case STRIP: return "Leerer Streifen unten";
		case FILTER: return "Bildfilter";
		case SPRITES: return "Figuren";
		case MUSIC: return "Musik";
		case SPOTS: return "Klickbare Stellen zeigen";
		case MENU: return "Startmenü zeigen";
		case EXIT: return "Spiel beenden";
		case SAVE_EXIT: return "Speichern und beenden";
		case EXIT_NOW: return "Ohne Speichern beenden";
		case SAVES: return "Spielstände öffnen";
		case BACK: return "Zurück";
		case RESUME: return "Zurück zum Spiel";
		default: return "";
		}
	}

	std::string value(int it) const {
		static const char *const M[] = {"aus", "von der CD", "AdLib", "MIDI"};
		switch (it) {
		case DISPLAY: return s_.fullscreen ? "an" : "aus";
		case SIZE: return std::to_string(shownScale()) + "-fach";
		case STRIP: return s_.strip ? "wie im Original" : "weg";
		case FILTER: return FILTER_NAMES[filterIndex()];
		case SPRITES: return SPRITE_NAMES[s_.sprites];
		case MUSIC: return M[music()];
		case SPOTS: return s_.spots ? "an" : "aus";
		case MENU: return s_.launcher ? "an" : "aus";
		default: return "";
		}
	}

	std::string hint(int it) const {
		switch (it) {
		case DISPLAY: return inGame_ ? "Geht auch mit F11 oder Alt+Enter." : "Dieses Menü bleibt immer im Fenster.";
		case SIZE:
			return maxScale() < 4 && shownScale() == maxScale() ? "Größer passt nicht auf den Bildschirm."
			                                                    : "So groß ist das Spiel, die Bildfilter richten sich danach.";
		case STRIP:
			return s_.strip ? "Unter dem Bild bleibt ein leerer Streifen, wie 1994."
			                : "Das Bild füllt die ganze Höhe. In dem Streifen zeigt das Spiel nie etwas.";
		case FILTER: return FILTER_HINTS[filterIndex()];
		case SPRITES:
			return s_.sprites && s_.scale < 2 ? "Wirkt erst ab Fenstergröße 2-fach." : SPRITE_HINTS[s_.sprites];
		case MUSIC: {
			int src = music();
			if (inGame_ && src && src != musicAtStart)
				return "Diese Musik spielt ab dem nächsten Start.";
			if (src == 1)
				return "Die Musik der Original-CD.";
			if (src == 2) {
				if (soundfont.empty() && !inGame_)
					return "Klingt wie eine alte Soundkarte. Für MIDI eine .sf2-Datei ins Fenster ziehen.";
				return g_.cdAudio ? "Klingt wie eine alte Soundkarte."
				                  : "Klingt wie eine alte Soundkarte. Für CD-Musik braucht es das CD-Abbild.";
			}
			if (src == 3)
				return "Instrumente aus " + fsu::str(fsu::path(soundfont).filename());
			return "Geräusche und Sprache bleiben an.";
		}
		case SPOTS: return "Hebt hervor, was du in einem Raum anklicken kannst. Im Spiel: F12 halten oder antippen.";
		case MENU:
			return s_.launcher ? "Dieses Menü erscheint vor jedem Start."
			                   : "Das Spiel startet direkt. Das Menü kommt wieder mit: hwsaga --launcher";
		case EXIT: return canSave ? "Auf Wunsch mit Speichern." : "Speichern geht an dieser Stelle gerade nicht.";
		case SAVE_EXIT: return "Weiter geht es später mit F5 und dem Spielstand QUICK-SAVE.";
		case EXIT_NOW:
			return canSave ? "Alles seit dem letzten Speichern geht verloren."
			               : "Speichern geht an dieser Stelle gerade nicht.";
		case CHOOSE: return "HW.CUE oder HW.EXE wählen. Du kannst sie auch ins Fenster ziehen.";
		case SAVES: return "Öffnet den Ordner mit deinen Spielständen.";
		default: return "";
		}
	}

	std::string status() const {
		if (g_.dataDir.empty())
			return "Du brauchst deine Original-CD, als Abbild oder als Ordner.";
		return g_.cdAudio ? "Spieldaten bereit, mit CD-Musik" : "Spieldaten bereit, ohne CD-Musik";
	}
	std::string keyHints() const {
		if (page_ == PAGE_START)
			return "Pfeiltasten: wählen    Enter: nehmen    Esc: beenden";
		std::string esc = inGame_ && page_ != PAGE_EXIT ? "F10 / Esc: zurück zum Spiel" : "Esc: zurück";
		if (page_ == PAGE_DATA || page_ == PAGE_EXIT)
			return "Pfeiltasten: wählen    Enter: nehmen    " + esc;
		return "Pfeiltasten: wählen und ändern    Q / E: Seite    " + esc;
	}

	// --- layout

	float X(float x) const { return ox_ + x * u_; }
	float Y(float y) const { return oy_ + y * u_; }

	void layout(int w, int h) {
		c_.resize(w, h);
		u_ = std::min(h / 480.0f, w / 640.0f);
		bw_ = std::min(w / u_, 854.0f);
		ox_ = (w - bw_ * u_) / 2;
		oy_ = (h - 480 * u_) / 2;
	}
	float cardX() const { return (bw_ - CARD_W) / 2; }
	// the first row in the card; the keys and the data have text above it
	float rowsY() const {
		if (page_ == PAGE_DATA)
			return CARD_Y + 128;
		return CARD_Y + (page_ == PAGE_SETTINGS && tab_ == 2 ? CARD_H - 20 - (float)rows().size() * ROW_H : 26);
	}

	int rowAt(float px, float py) const {
		float x = (px - ox_) / u_, y = (py - oy_) / u_;
		float x0 = 24, x1 = 330, y0 = START_Y, rh = START_H;
		if (page_ != PAGE_START) {
			x0 = cardX() + 26;
			x1 = cardX() + CARD_W - 26;
			y0 = rowsY();
			rh = ROW_H;
		}
		if (x < x0 || x >= x1 || y < y0)
			return -1;
		int k = (int)((y - y0) / rh);
		return k < (int)rows().size() ? k : -1;
	}
	float tabX(int t) const {
		float x = cardX() + 26;
		for (int k = 0; k < t; k++)
			x += Canvas::textWidth(Face::Title, 18, TABS[k]) + 34;
		return x;
	}
	int tabAt(float px, float py) const {
		float x = (px - ox_) / u_, y = (py - oy_) / u_;
		if (page_ != PAGE_SETTINGS || y < 78 || y >= CARD_Y)
			return -1;
		for (int t = 0; t < 3; t++)
			if (x >= tabX(t) - 14 && x < tabX(t + 1) - 14)
				return t;
		return -1;
	}

	// --- drawing

	float label(float x, float y, float size, const std::string &t, uint32_t colour, Face f = Face::Text) {
		return (c_.text(f, X(x), Y(y), size * u_, t, colour) - ox_) / u_;
	}
	// with a dark edge, for text on the picture
	void bigLabel(float x, float y, float size, const std::string &t, uint32_t colour) {
		c_.text(Face::Title, X(x) + 1.6f * u_, Y(y) + 1.8f * u_, size * u_, t, 0xC0000810);
		c_.text(Face::Title, X(x), Y(y), size * u_, t, colour);
	}

	// the mark: a glowing crystal, `h` high, centred at (x, y)
	void crystal(float x, float y, float h, bool lit = true) {
		float cx = X(x), cy = Y(y), r = h * u_ / 2, w = r * 0.52f;
		auto poly = [&](std::vector<std::pair<float, float>> p, uint32_t col) {
			for (auto &q : p) // leaning a little
				q = {cx + q.first * w - q.second * r * 0.12f, cy + q.second * r};
			c_.polygon(p, col);
		};
		if (lit)
			c_.glow(cx, cy, r * 2.4f, r * 2.0f, 0x8030D8F0);
		poly({{0, -1.08f}, {1.08f, -0.42f}, {1.08f, 0.5f}, {0, 1.08f}, {-1.08f, 0.5f}, {-1.08f, -0.42f}}, 0xFF04222C);
		poly({{0, -1}, {-1, -0.4f}, {-1, 0.46f}, {-0.3f, 0.62f}, {-0.3f, -0.3f}}, lit ? 0xFFB9FAFF : 0xFF44606A);
		poly({{0, -1}, {-0.3f, -0.3f}, {0.42f, -0.3f}, {1, -0.4f}}, lit ? 0xFFEBFFFF : 0xFF58747E);
		poly({{-0.3f, -0.3f}, {0.42f, -0.3f}, {0.42f, 0.62f}, {-0.3f, 0.62f}}, lit ? CRYSTAL : 0xFF334B54);
		poly({{0.42f, -0.3f}, {1, -0.4f}, {1, 0.46f}, {0.42f, 0.62f}}, lit ? 0xFF1C9DB8 : 0xFF22363E);
		poly({{-1, 0.46f}, {-0.3f, 0.62f}, {0.42f, 0.62f}, {1, 0.46f}, {0, 1}}, lit ? 0xFF137A96 : 0xFF1A2B32);
	}

	void background() {
		if (back_.width() != c_.width() || back_.height() != c_.height()) {
			int w = c_.width(), h = c_.height();
			back_.resize(w, h);
			back_.clear(0xFF04141B);
			if (!art_.cave.empty()) { // fills the window, darker to the left
				float k = std::max((float)w / art_.cave.w, (float)h / art_.cave.h);
				float iw = art_.cave.w * k, ih = art_.cave.h * k;
				back_.image(art_.cave, 0, 0, (float)art_.cave.w, (float)art_.cave.h, (w - iw) / 2, (h - ih) / 2, iw, ih);
				back_.fill(0, 0, (float)w, (float)h, 0x50000A10);
				back_.gradientH(0, 0, w * 0.75f, (float)h, 0xD0000A10, 0x00000A10);
				back_.glow(X(240), Y(90), 420 * u_, 210 * u_, 0xB0000609); // behind the logo
			} else {
				back_.glow(w * 0.72f, h * 0.45f, w * 0.7f, h * 0.9f, 0xA0127086);
			}
			for (int y = (int)Y(400); y < h; y++) // and to the bottom, for the status
				back_.fill(0, (float)y, (float)w, y + 1.0f,
				           (uint32_t)(std::clamp((y - Y(400)) / (80 * u_), 0.0f, 1.0f) * 190) << 24);
		}
		c_.copyFrom(back_);
	}

	void drawStart() {
		if (!art_.title.empty()) {
			c_.image(art_.title, 0, 0, (float)art_.title.w, (float)art_.title.h, X(-6), Y(0), 480 * u_, 195 * u_);
		} else {
			bigLabel(40, 88, 42, "Die Höhlenwelt-Saga", GOLD);
			label(43, 116, 18, "Der leuchtende Kristall", CRYSTAL);
		}
		auto rs = rows();
		for (size_t k = 0; k < rs.size(); k++) {
			bool on = (int)k == focus_[key()];
			float y = START_Y + k * START_H;
			if (on) {
				c_.gradientH(X(38), Y(y + 3), X(330), Y(y + START_H - 3), 0x7018A8C4, 0x0018A8C4);
				crystal(38, y + START_H / 2, 34);
			}
			bigLabel(60, y + 30, 26, label(rs[k]), on ? GOLD : ICE);
		}
	}

	void drawCard() {
		float x0 = cardX(), x1 = x0 + CARD_W;
		bigLabel(x0 + 26, 62, 30, page_ == PAGE_DATA ? "Spieldaten" : page_ == PAGE_EXIT ? "Spiel beenden" : "Einstellungen", GOLD);
		if (page_ == PAGE_SETTINGS)
			for (int t = 0; t < 3; t++) {
				bool on = t == tab_;
				float x = tabX(t), e = label(x, 99, 18, TABS[t], on ? 0xFFFFFFFF : DIM, Face::Title);
				if (on)
					c_.fill(X(x), Y(105), X(e), Y(108), CRYSTAL);
			}
		frame(x0, CARD_Y, CARD_W, CARD_H);

		float lx = x0 + 58;
		if (page_ == PAGE_DATA) {
			auto info = [&](float y, const char *name, const std::string &v) {
				label(lx, y, 16, name, DIM);
				label(lx + 90, y, 16, Canvas::fit(Face::Text, 16 * u_, v, (CARD_W - 58 - 90 - 40) * u_), ICE);
			};
			info(CARD_Y + 46, "Spiel", g_.path);
			info(CARD_Y + 72, "Musik", g_.cdAudio ? "CD-Musik gefunden" : "keine CD-Musik, es spielt die AdLib-Fassung");
			c_.fill(X(lx), Y(CARD_Y + 98), X(x1 - 58), Y(CARD_Y + 99), 0x508FB0BC);
		} else if (page_ == PAGE_SETTINGS && tab_ == 2) {
			for (size_t k = 0; k < std::size(KEYS); k++) {
				label(lx, CARD_Y + 37 + k * 17.4f, 14, KEYS[k][0], ICE);
				label(lx + 196, CARD_Y + 37 + k * 17.4f, 14, KEYS[k][1], DIM);
			}
		}

		auto rs = rows();
		int f = focus_[key()];
		for (size_t k = 0; k < rs.size(); k++) {
			int it = rs[k];
			bool on = (int)k == f;
			float y = rowsY() + k * ROW_H, base = y + 21;
			if (on) {
				c_.gradientH(X(x0 + 38), Y(y + 1), X(x1 - 26), Y(y + ROW_H - 1), 0x7018A8C4, 0x1818A8C4);
				crystal(x0 + 38, y + ROW_H / 2, 25);
			}
			label(lx, base, 17, label(it), on ? GOLD : ICE);
			if (!isValue(it))
				continue;
			std::string v = value(it);
			float mid = x1 - 150, vw = Canvas::textWidth(Face::Text, 17 * u_, v) / u_;
			label(mid - vw / 2, base, 17, v, on ? 0xFFFFFFFF : ICE);
			if (on) {
				float l = mid - 92, r = mid + 92, m = y + ROW_H / 2;
				arrowL_ = X(l);
				c_.polygon({{X(l), Y(m)}, {X(l + 9), Y(m - 6)}, {X(l + 9), Y(m + 6)}}, CRYSTAL);
				c_.polygon({{X(r), Y(m)}, {X(r - 9), Y(m - 6)}, {X(r - 9), Y(m + 6)}}, CRYSTAL);
			}
		}
		std::string h = hint(rs[(size_t)f]);
		float hs = std::min(15.0f, 15.0f * CARD_W / std::max(1.0f, Canvas::textWidth(Face::Text, 15, h)));
		label(x0 + 26, CARD_Y + CARD_H + 26, std::max(hs, 13.0f), h, ICE);
	}

	// the stone frame of the game menu (x 63..578, y 44..356 in its picture)
	// around a dark field, put together from its corners and edges
	void frame(float x, float y, float w, float h) {
		c_.fill(X(x + 8), Y(y + 8), X(x + w - 8), Y(y + h - 8), 0xD8020A0F);
		if (art_.stone.empty()) {
			for (auto [a, b, c, d] : {std::array<float, 4>{x + 6, y + 6, x + w - 6, y + 8},
			                          {x + 6, y + h - 8, x + w - 6, y + h - 6},
			                          {x + 6, y + 8, x + 8, y + h - 8},
			                          {x + w - 8, y + 8, x + w - 6, y + h - 8}})
				c_.fill(X(a), Y(b), X(c), Y(d), 0xFF2C6675);
			return;
		}
		constexpr float X0 = 63, Y0 = 44, X1 = 579, Y1 = 357, L = 22, T = 18, B = 16;
		auto piece = [&](float sx, float sy, float sw, float sh, float dx, float dy, float dw, float dh) {
			constexpr float S = ART_SCALE;
			c_.image(art_.stone, sx * S, sy * S, sw * S, sh * S, X(dx), Y(dy), dw * u_, dh * u_);
		};
		// the edges, every second piece mirrored so that the stone joins
		auto across = [&](float sy, float sh, float dy) {
			float n = X1 - X0 - 2 * L, end = x + w - L;
			int k = 0;
			for (float dx = x + L; dx < end; dx += n, k++) {
				float part = std::min(n, end - dx);
				piece(k & 1 ? X1 - L : X0 + L, sy, k & 1 ? -part : part, sh, dx, dy, part, sh);
			}
		};
		auto down = [&](float sx, float dx) {
			float a = Y0 + T + 30, n = Y1 - B - 30 - a, end = y + h - B;
			int k = 0;
			for (float dy = y + T; dy < end; dy += n, k++) {
				float part = std::min(n, end - dy);
				piece(sx, k & 1 ? a + n : a, L, k & 1 ? -part : part, dx, dy, L, part);
			}
		};
		across(Y0, T, y);
		across(Y1 - B, B, y + h - B);
		down(X0, x);
		down(X1 - L, x + w - L);
		piece(X0, Y0, L, T, x, y, L, T);
		piece(X1 - L, Y0, L, T, x + w - L, y, L, T);
		piece(X0, Y1 - B, L, B, x, y + h - B, L, B);
		piece(X1 - L, Y1 - B, L, B, x + w - L, y + h - B, L, B);
	}
};

int fitScale(int scale, bool strip) {
	SDL_Rect r;
	if (SDL_GetDisplayUsableBounds(0, &r) == 0)
		while (scale > 1 && (640 * scale > r.w || (strip ? 480 : 400) * scale > r.h))
			scale--;
	return scale;
}

// the start menu's window: always a window, the full screen comes with the game
struct Window {
	SDL_Window *win = nullptr;
	SDL_Renderer *ren = nullptr;
	SDL_Texture *tex = nullptr;
	int tw = 0, th = 0;

	bool open() {
		int w = 1280, h = 720;
		SDL_Rect r;
		if (SDL_GetDisplayUsableBounds(0, &r) == 0)
			while (w > 640 && (w > r.w || h + 40 > r.h)) { // 40: the title bar
				w -= 160;
				h -= 90;
			}
		if (const char *s = getenv("HWSAGA_MENU_SIZE")) // tests
			sscanf(s, "%dx%d", &w, &h);
		win = SDL_CreateWindow("Die Höhlenwelt-Saga", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, w, h,
		                       SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI);
		if (!win)
			return false;
		SDL_SetWindowMinimumSize(win, 640, 360);
		ren = SDL_CreateRenderer(win, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
		if (!ren)
			ren = SDL_CreateRenderer(win, -1, 0);
		return ren != nullptr;
	}

	void show(Menu &menu, const char *shot = nullptr) {
		int w, h, ww, wh;
		SDL_GetRendererOutputSize(ren, &w, &h);
		SDL_GetWindowSize(win, &ww, &wh);
		menu.mouseScale = ww > 0 ? (float)w / ww : 1;
		if (w <= 0 || h <= 0)
			return;
		const Canvas &c = menu.render(w, h);
		if (!tex || tw != w || th != h) {
			if (tex)
				SDL_DestroyTexture(tex);
			tex = SDL_CreateTexture(ren, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, tw = w, th = h);
		}
		SDL_UpdateTexture(tex, nullptr, c.pixels().data(), w * 4);
		SDL_RenderClear(ren);
		SDL_RenderCopy(ren, tex, nullptr, nullptr);
		SDL_RenderPresent(ren);
		if (shot)
			if (SDL_Surface *sf = SDL_CreateRGBSurfaceWithFormatFrom((void *)c.pixels().data(), w, h, 32, w * 4,
			                                                         SDL_PIXELFORMAT_ARGB8888)) {
				SDL_SaveBMP(sf, shot);
				SDL_FreeSurface(sf);
			}
	}

	~Window() {
		if (tex)
			SDL_DestroyTexture(tex);
		if (ren)
			SDL_DestroyRenderer(ren);
		if (win)
			SDL_DestroyWindow(win);
	}
};

// Tests: HWSAGA_MENU="down enter shot:page.bmp mouse:400,300 click esc" works
// the start menu, one step per picture; the window closes after the last.
struct MenuScript {
	std::vector<std::string> steps;
	size_t next = 0;
	int x = 0, y = 0;

	MenuScript() {
		if (const char *s = getenv("HWSAGA_MENU")) {
			std::istringstream in(s);
			for (std::string t; in >> t;)
				steps.push_back(t);
		}
	}
	bool active() const { return !steps.empty(); }
	bool done() const { return next >= steps.size(); }
	// performs a step; returns the file for a picture of the menu, or in
	// `drop` the file dropped on it (SDL takes no such events from a program)
	std::string step(std::string &drop) {
		const std::string &s = steps[next++];
		static const struct {
			const char *name;
			SDL_Keycode key;
		} KEY[] = {{"up", SDLK_UP},       {"down", SDLK_DOWN},  {"left", SDLK_LEFT}, {"right", SDLK_RIGHT},
		           {"enter", SDLK_RETURN}, {"esc", SDLK_ESCAPE}, {"q", SDLK_q},       {"e", SDLK_e}};
		SDL_Event e{};
		for (auto &k : KEY)
			if (s == k.name) {
				e.type = SDL_KEYDOWN;
				e.key.keysym.sym = k.key;
				SDL_PushEvent(&e);
				return "";
			}
		if (s.rfind("shot:", 0) == 0)
			return s.substr(5);
		if (s.rfind("drop:", 0) == 0) {
			drop = s.substr(5);
			return "";
		}
		if (s.rfind("mouse:", 0) == 0) {
			sscanf(s.c_str() + 6, "%d,%d", &x, &y);
			e.type = SDL_MOUSEMOTION;
			e.motion.x = x;
			e.motion.y = y;
			SDL_PushEvent(&e);
		} else if (s == "click" || s == "rclick") {
			e.type = SDL_MOUSEBUTTONDOWN;
			e.button.button = s == "click" ? SDL_BUTTON_LEFT : SDL_BUTTON_RIGHT;
			e.button.x = x;
			e.button.y = y;
			SDL_PushEvent(&e);
		} else {
			fprintf(stderr, "HWSAGA_MENU: unknown step %s\n", s.c_str());
		}
		return "";
	}
};

} // namespace launcher

using namespace launcher;

bool runLauncher(Settings &s, LauncherGame &game,
                 const std::function<bool(const std::string &path, LauncherGame &game)> &select) {
	if (SDL_InitSubSystem(SDL_INIT_VIDEO) != 0) {
		fprintf(stderr, "SDL_Init: %s\n", SDL_GetError());
		return false;
	}
	bool result = false;
	{
		Window w;
		if (!w.open()) {
			fprintf(stderr, "launcher: %s\n", SDL_GetError());
		} else {
			SDL_EventState(SDL_DROPFILE, SDL_ENABLE);
			Menu menu(s, game, false);
			menu.soundfont = findSoundFont(s);
			menu.setArt(loadArt(game.dataDir));
			MenuScript script;
			bool redraw = true, done = false;
			// a dropped or chosen CD image, folder or HW.EXE (its folder)
			auto take = [&](std::string p) {
				redraw = true;
				fs::path fp = fsu::path(p);
				if (isSoundFont(p)) { // a SoundFont: MIDI music with it
					s.soundfont = menu.soundfont = p;
					s.music = 3;
					return;
				}
				std::string base = fsu::str(fp.filename());
				for (auto &ch : base)
					ch = (char)toupper((unsigned char)ch);
				if (base == "HW.EXE")
					p = fsu::str(fp.parent_path());
				menu.error.clear();
				menu.busy = "Die Spieldaten werden gelesen …";
				w.show(menu);
				LauncherGame g;
				if (select(p, g)) {
					game = g;
					menu.setArt(loadArt(g.dataDir));
					menu.gameChosen();
				} else {
					menu.error = "Dort sind keine Spieldaten: " + fsu::str(fp.filename());
				}
				menu.busy.clear();
			};
			auto choose = [&]() {
				std::string dir;
				if (!game.path.empty()) {
					std::error_code ec;
					fs::path gp = fsu::path(game.path);
					dir = fsu::str(fs::is_directory(gp, ec) ? gp : gp.parent_path());
				}
				bool available = true;
				std::string p = chooseGameFile(w.win, dir, available);
				SDL_RaiseWindow(w.win);
				if (!p.empty())
					take(p);
				else if (!available)
					menu.error = "Kein Dateidialog gefunden. Zieh das CD-Abbild ins Fenster.";
				redraw = true;
			};
			auto openSaves = [&]() {
				if (char *pref = SDL_GetPrefPath("hwsaga", "hoehlenwelt")) {
					fs::path dir = fsu::path(pref) / "save";
					SDL_free(pref);
					std::error_code ec;
					fs::create_directories(dir, ec);
					std::string url = "file://";
#ifdef _WIN32
					url += "/";
#endif
					for (unsigned char ch : dir.generic_u8string()) { // percent-encoded where needed
						char x[4];
						snprintf(x, sizeof(x), "%%%02X", ch);
						url += isalnum(ch) || strchr("/:._-~", ch) ? std::string(1, (char)ch) : x;
					}
					if (SDL_OpenURL(url.c_str()) != 0)
						menu.error = "Der Ordner lässt sich nicht öffnen: " + fsu::str(dir);
				}
				redraw = true;
			};
			while (!done) {
				if (redraw) {
					w.show(menu);
					redraw = false;
				}
				if (script.active()) {
					if (script.done())
						break;
					std::string drop, shot = script.step(drop);
					if (!drop.empty())
						take(drop);
					if (!shot.empty())
						w.show(menu, shot.c_str());
				}
				SDL_Event e;
				if (!SDL_WaitEventTimeout(&e, script.active() ? 1 : 250))
					continue;
				do {
					if (e.type == SDL_QUIT) {
						done = true;
					} else if (e.type == SDL_DROPFILE) {
						std::string p = e.drop.file;
						SDL_free(e.drop.file);
						take(p);
					} else if (e.type == SDL_WINDOWEVENT) {
						redraw = true;
					} else {
						switch (menu.handle(e)) {
						case Menu::START_GAME: done = result = true; break;
						case Menu::QUIT_GAME: done = true; break;
						case Menu::CHANGED:
						case Menu::REDRAW: redraw = true; break;
						case Menu::CHOOSE_GAME: choose(); break;
						case Menu::OPEN_SAVES: openSaves(); break;
						case Menu::SAVE_QUIT_GAME:
						case Menu::NONE: break;
						}
					}
				} while (!done && SDL_PollEvent(&e));
			}
		}
	}
	SDL_QuitSubSystem(SDL_INIT_VIDEO);
	return result;
}

// ---------------------------------------------------------------------------
// in the game

SettingsMenu::SettingsMenu(const Settings &s, const std::string &dataDir, bool cdAudio, int musicAtStart)
    : settings(s), dataDir_(dataDir) {
	game_.dataDir = dataDir;
	game_.cdAudio = cdAudio;
	musicAtStart_ = musicAtStart;
}

SettingsMenu::~SettingsMenu() = default;

void SettingsMenu::open(bool canSave) {
	if (!menu_) {
		menu_ = std::make_unique<Menu>(settings, game_, true);
		menu_->setArt(loadArt(dataDir_));
		menu_->musicAtStart = musicAtStart_;
		menu_->soundfont = findSoundFont(settings);
	}
	menu_->canSave = canSave;
	menu_->reset();
}

SettingsMenu::Action SettingsMenu::handle(const SDL_Event &e, float mouseScale) {
	menu_->mouseScale = mouseScale;
	switch (menu_->handle(e)) {
	case Menu::START_GAME: return CLOSE;
	case Menu::QUIT_GAME: return QUIT;
	case Menu::SAVE_QUIT_GAME: return SAVE_QUIT;
	case Menu::CHANGED: return CHANGED;
	case Menu::REDRAW: return REDRAW;
	default: return NONE; // no game choice in the game
	}
}

const Canvas &SettingsMenu::render(int w, int h) { return menu_->render(w, h); }

std::string SettingsMenu::hotkey(int key, bool shift) {
	int it;
	switch (key) {
	case SDLK_F6: it = FILTER; break;
	case SDLK_F7: it = SPRITES; break;
	case SDLK_F8: it = SIZE; break;
	case SDLK_F11: it = DISPLAY; break;
	case SDLK_F12: it = SPOTS; break;
	default: return "";
	}
	open();
	return menu_->step(it, shift ? -1 : 1);
}

const Canvas &SettingsMenu::renderNotice(const std::string &text, int w, int h) {
	return menu_->renderNotice(text, w, h);
}

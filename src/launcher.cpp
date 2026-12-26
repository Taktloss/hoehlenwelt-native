// The start menu, see launcher.h.
#include "launcher.h"

#include <SDL.h>

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <vector>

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
		} else if (k == "sprites")
			sprites = std::clamp(n, 0, 2);
		else if (k == "music")
			music = std::clamp(n, 0, 3);
		else if (k == "soundfont")
			soundfont = v;
		else if (k == "launcher")
			launcher = n != 0;
	}
	fclose(f);
}

void Settings::save(const std::string &path) const {
	FILE *f = fsu::open(path, "wb");
	if (!f)
		return;
	fprintf(f, "scale=%d\nfullscreen=%d\nfilter=%s\nsprites=%d\nmusic=%d\nlauncher=%d\n", scale, fullscreen ? 1 : 0,
	        filter.c_str(), sprites, music, launcher ? 1 : 0);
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
// the game's pictures and font

namespace launcher {

constexpr int W = 640, H = 480;

uint32_t rgb6(uint8_t r, uint8_t g, uint8_t b) { // 6-bit DAC values
	auto x = [](uint8_t v) { return (uint32_t)((v << 2) | (v >> 4)); };
	return 0xFF000000u | x(r) << 16 | x(g) << 8 | x(b);
}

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

struct Glyph {
	int w = 0;
	std::vector<int> px; // 18 rows of w values: -1 transparent, 0x3F text colour, else palette index
};

struct Art {
	std::vector<uint32_t> title;  // 640 x TITLE_H
	std::vector<uint32_t> stone;  // the game menu, 640 x 400
	uint32_t ui[64] = {};         // the interface colours
	std::vector<Glyph> glyphs;    // the font, 1-based glyph n at [n - 1]
	bool ok = false;
};

constexpr int TITLE_Y = 95, TITLE_H = 220; // the logo in the title picture

Art loadArt(const std::string &dir) {
	Art a;
	for (int k = 0; k < 64; k++)
		a.ui[k] = 0xFF000000u | (uint32_t)(native::INTERFACE_COLOURS[k * 3] * 255 / 100) << 16 |
		          (uint32_t)(native::INTERFACE_COLOURS[k * 3 + 1] * 255 / 100) << 8 |
		          (uint32_t)(native::INTERFACE_COLOURS[k * 3 + 2] * 255 / 100);
	// font: BE16 width, u8 height, u8 count, {BE16 size, u8 type, data} per glyph
	std::vector<uint8_t> f;
	if (!readAt(dir, 1, 38982, 4, f))
		return a;
	int count = f[3];
	if (!readAt(dir, 1, 38982, 4 + count * (3 + 18 * 18 * 2), f) && !readAt(dir, 1, 38982, 30000, f))
		return a;
	size_t p = 4;
	for (int g = 0; g < count && p + 3 <= f.size(); g++) {
		size_t size = (size_t)(f[p] << 8 | f[p + 1]), i = p + 3;
		p += 3 + size;
		Glyph gl;
		std::vector<std::vector<int>> rows(18);
		for (auto &row : rows) {
			for (int col = 1; col <= 18 && i < p && i < f.size();) {
				uint8_t b = f[i];
				if (b == 0 && i + 1 < f.size()) {
					row.insert(row.end(), f[i + 1], -1);
					col += f[i + 1];
					i += 2;
				} else if (b == 1) { // no pixel: a narrower glyph
					i++;
					col++;
				} else {
					row.push_back(b);
					i++;
					col++;
				}
			}
			gl.w = std::max(gl.w, (int)row.size());
		}
		for (auto &row : rows) {
			row.resize(gl.w, -1);
			gl.px.insert(gl.px.end(), row.begin(), row.end());
		}
		a.glyphs.push_back(std::move(gl));
	}
	if (a.glyphs.size() < 0x5C)
		return a;

	std::vector<uint8_t> pix, pal;
	if (!readPicture(dir, 4, 8532514, pix)) // the game menu: interface colours only
		return a;
	a.stone.resize(pix.size());
	for (size_t i = 0; i < pix.size(); i++)
		a.stone[i] = a.ui[pix[i] & 63];
	a.ok = true;
	// the title picture with its palette (optional)
	if (readPicture(dir, 12, 1427615, pix) && readAt(dir, 15, 70932 + 4, 768, pal)) {
		a.title.resize((size_t)W * TITLE_H);
		for (int y = 0; y < TITLE_H; y++)
			for (int x = 0; x < W; x++) {
				uint8_t v = pix[(size_t)(TITLE_Y + y) * 640 + x];
				a.title[(size_t)y * W + x] = rgb6(pal[v * 3], pal[v * 3 + 1], pal[v * 3 + 2]);
			}
	}
	return a;
}

// UTF-8 to the font's code page (437) for the characters the menu uses
std::string cp437(const std::string &s) {
	std::string out;
	for (size_t i = 0; i < s.size(); i++) {
		unsigned char c = (unsigned char)s[i];
		if (c < 0x80) {
			out += (char)c;
			continue;
		}
		unsigned cp = 0;
		int more = 0;
		if ((c & 0xE0) == 0xC0) {
			cp = c & 0x1F;
			more = 1;
		} else if ((c & 0xF0) == 0xE0) {
			cp = c & 0x0F;
			more = 2;
		} else if ((c & 0xF8) == 0xF0) {
			cp = c & 0x07;
			more = 3;
		}
		for (; more > 0 && i + 1 < s.size(); more--)
			cp = cp << 6 | ((unsigned char)s[++i] & 0x3F);
		switch (cp) {
		case 0xE4: out += '\x84'; break; // ä
		case 0xF6: out += '\x94'; break; // ö
		case 0xFC: out += '\x81'; break; // ü
		case 0xC4: out += '\x8E'; break; // Ä
		case 0xD6: out += '\x99'; break; // Ö
		case 0xDC: out += '\x9A'; break; // Ü
		case 0xDF: out += '\xE1'; break; // ß
		default: out += '?';
		}
	}
	return out;
}

// ---------------------------------------------------------------------------
// the menu

enum Item { START, GAME, DISPLAY, SIZE, FILTER, SPRITES, MUSIC, MENU, QUIT, RESUME, EXIT };

const char *const FILTERS[] = {"nearest", "linear", "xbr", "crt", "xbr+crt"};
const char *const FILTER_NAMES[] = {"scharf", "weich", "xbr", "CRT", "xbr + CRT"};
const char *const FILTER_HINTS[] = {"Pixel wie im Original", "Weich vergrößerte Pixel",
                                    "Glatte Kanten (Pixel-Art-Filter)", "Wie ein alter Röhrenmonitor",
                                    "Glatte Kanten und Röhrenbild"};
const char *const SPRITE_NAMES[] = {"wie im Original", "fein", "fein und weich"};
const char *const SPRITE_HINTS[] = {"Figuren wie im Original", "Kleine Figuren in voller Auflösung",
                                    "Dazu weiche Kanten (passt zu xbr)"};

constexpr int ROW_H = 22, LABEL_X = 84, VALUE_X = 300;
constexpr int PANEL_X0 = 40, PANEL_X1 = 600, ROW_X0 = 62, ROW_X1 = 578;



// The rows of the start menu or of the in-game settings (F10) in the stone
// frame; the start menu has the title picture above it, the in-game
// settings lie over the dimmed game picture.
class Menu {
public:
	enum Action { NONE, REDRAW, CHANGED, START_GAME, QUIT_GAME, CHOOSE_GAME };

	Menu(Settings &s, LauncherGame &g, bool inGame) : s_(s), g_(g), inGame_(inGame), px_((size_t)W * H) {
		items_ = inGame ? std::vector<int>{RESUME, DISPLAY, SIZE, FILTER, SPRITES, MUSIC, MENU, EXIT}
		                : std::vector<int>{START, GAME, DISPLAY, SIZE, FILTER, SPRITES, MUSIC, MENU, QUIT};
		int h = (int)items_.size() * ROW_H + 58;
		panelY0_ = inGame ? (H - h) / 2 : 222;
		panelY1_ = panelY0_ + h;
		rowY_ = panelY0_ + 16;
	}

	Art art;
	size_t sel = 0;
	std::string error;
	uint32_t errorUntil = 0;
	int musicAtStart = -1; // in the game: the music set up at the start (musicSource)
	std::string soundfont; // findSoundFont: "" without

	int music() const { return musicSource(s_.music, g_.cdAudio, !soundfont.empty()); }

	// keyboard, mouse and wheel; the caller handles quitting, dropped files
	// and window events
	Action handle(const SDL_Event &e) {
		size_t before = sel;
		Settings old = s_;
		Action a = NONE;
		switch (e.type) {
		case SDL_KEYDOWN: {
			SDL_Keycode k = e.key.keysym.sym;
			bool alt = (e.key.keysym.mod & KMOD_ALT) != 0;
			if (k == SDLK_ESCAPE || (inGame_ && k == SDLK_F10))
				a = inGame_ ? START_GAME : QUIT_GAME; // in the game: back to it
			else if ((k == SDLK_RETURN || k == SDLK_KP_ENTER) && alt)
				change(DISPLAY, 1);
			else if (k == SDLK_UP)
				sel = (sel + items_.size() - 1) % items_.size();
			else if (k == SDLK_DOWN || k == SDLK_TAB)
				sel = (sel + 1) % items_.size();
			else if (k == SDLK_LEFT)
				change(items_[sel], -1);
			else if (k == SDLK_RIGHT)
				change(items_[sel], 1);
			else if (k == SDLK_RETURN || k == SDLK_KP_ENTER || k == SDLK_SPACE)
				a = activate();
			break;
		}
		case SDL_MOUSEMOTION: {
			int r = rowAt(e.motion.x, e.motion.y);
			if (r >= 0)
				sel = (size_t)r;
			break;
		}
		case SDL_MOUSEBUTTONDOWN: {
			int r = rowAt(e.button.x, e.button.y);
			if (r < 0)
				break;
			sel = (size_t)r;
			if (e.button.button == SDL_BUTTON_LEFT)
				a = activate();
			else if (e.button.button == SDL_BUTTON_RIGHT)
				change(items_[sel], -1);
			break;
		}
		case SDL_MOUSEWHEEL:
			if (e.wheel.y)
				change(items_[sel], e.wheel.y > 0 ? 1 : -1);
			break;
		}
		if (a != NONE)
			return a;
		if (s_.scale != old.scale || s_.fullscreen != old.fullscreen || s_.filter != old.filter ||
		    s_.sprites != old.sprites || s_.music != old.music || s_.launcher != old.launcher ||
		    s_.soundfont != old.soundfont)
			return CHANGED;
		return sel != before ? REDRAW : NONE;
	}

	// a hotkey in the game: item `it` one step on; "Label: value"
	std::string step(int it, int d) {
		change(it, d);
		std::string t = label(it) + ": " + value(it);
		if (it == SPRITES && s_.sprites && s_.scale < 2)
			t += " (ab 2-fach)";
		return t;
	}

	// a short notice at the top of the picture in a small stone frame,
	// transparent elsewhere
	const std::vector<uint32_t> &renderNotice(const std::string &utf8) {
		std::fill(px_.begin(), px_.end(), 0u);
		std::string t = cp437(utf8);
		int w = std::min(W - 16, width(t) + 64), x0 = (W - w) / 2;
		panel(x0, 8, x0 + w, 64);
		text(W / 2 - width(t) / 2, 27, t, 16);
		return px_;
	}

	const std::vector<uint32_t> &render() {
		if (inGame_) {
			std::fill(px_.begin(), px_.end(), 0xA0000000u); // the game, dimmed
		} else {
			std::fill(px_.begin(), px_.end(), 0xFF000000u);
			if (!art.title.empty())
				std::copy(art.title.begin(), art.title.end(), px_.begin());
		}
		panel(PANEL_X0, panelY0_, PANEL_X1, panelY1_);
		for (size_t k = 0; k < items_.size(); k++) {
			int it = items_[k];
			int y = rowY_ + (int)k * ROW_H;
			bool on = k == sel;
			if (on)
				fill(ROW_X0, y - 3, ROW_X1, y - 3 + ROW_H, art.ui[25]);
			uint8_t lc = on ? 16 : 17; // yellow / orange as the game's buttons
			if (it == START || it == QUIT || it == RESUME || it == EXIT) {
				std::string t = cp437(label(it));
				text(W / 2 - width(t) / 2, y, t, lc);
				continue;
			}
			text(LABEL_X, y, cp437(label(it)), lc);
			std::string v = cp437(value(it));
			int x = VALUE_X;
			if (it == GAME) // keep the end of a long name
				while (v.size() > 4 && width(v) > ROW_X1 - 24 - VALUE_X)
					v = "..." + v.substr(4);
			if (on && it != GAME) {
				text(x - 16, y, "<", 16);
				x = text(x, y, v, 63);
				text(x + 6, y, ">", 16);
			} else {
				text(x, y, v, it == GAME ? 29 : 63);
			}
		}
		bool showError = !error.empty() && !SDL_TICKS_PASSED(SDL_GetTicks(), errorUntil);
		std::string h = cp437(showError ? error : hint(items_[sel]));
		while (h.size() > 4 && width(h) > ROW_X1 - ROW_X0 - 8)
			h = "..." + h.substr(4);
		text(W / 2 - width(h) / 2, rowY_ + (int)items_.size() * ROW_H + 2, h, showError ? 19 : 29);
		return px_;
	}

private:
	Settings &s_;
	LauncherGame &g_;
	bool inGame_;
	std::vector<int> items_;
	int panelY0_, panelY1_, rowY_;
	std::vector<uint32_t> px_;

	Action activate() {
		switch (items_[sel]) {
		case START:
		case RESUME: return START_GAME;
		case QUIT:
		case EXIT: return QUIT_GAME;
		case GAME: return CHOOSE_GAME;
		default: change(items_[sel], 1); return NONE;
		}
	}

	int filterIndex() const {
		for (int k = 0; k < 5; k++)
			if (s_.filter == FILTERS[k])
				return k;
		return 0;
	}

	// The largest size offered: in a window what fits the screen; the full
	// screen only takes the picture filter's resolution from it.
	int maxScale() const { return s_.fullscreen ? 6 : fitScale(6); }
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
		case MENU: s_.launcher = !s_.launcher; break;
		default: break;
		}
	}

	static std::string label(int it) {
		static const char *const L[] = {"Spiel starten", "Spiel",   "Anzeige",   "Fenstergröße",  "Bildfilter", "Figuren",
		                                "Musik",         "Startmenü", "Beenden", "Weiterspielen", "Spiel beenden"};
		return L[it];
	}

	std::string value(int it) const {
		switch (it) {
		case GAME: return g_.name;
		case DISPLAY: return s_.fullscreen ? "Vollbild" : "Fenster";
		case SIZE: return std::to_string(shownScale()) + "-fach";
		case FILTER: return FILTER_NAMES[filterIndex()];
		case SPRITES: return SPRITE_NAMES[s_.sprites];
		case MUSIC: {
			static const char *const M[] = {"aus", "CD", "AdLib", "MIDI"};
			return M[music()];
		}
		case MENU: return s_.launcher ? "zeigen" : "überspringen";
		default: return "";
		}
	}

	std::string hint(int it) const {
		switch (it) {
		case START: return "Im Spiel: F10 Einstellungen, F6-F8 Schnelltasten";
		case GAME: return "Enter: CD-Image wählen (oder hineinziehen)";
		case DISPLAY: return "Alt+Enter wechselt auch im Spiel";
		case SIZE:
			return maxScale() < 4 && shownScale() == maxScale() ? "Größer passt nicht auf den Bildschirm"
			                                                    : "Fenster und Bildfilter in dieser Größe";
		case FILTER: return FILTER_HINTS[filterIndex()];
		case SPRITES:
			return s_.sprites && s_.scale < 2 ? "Braucht Fenstergröße 2-fach oder mehr" : SPRITE_HINTS[s_.sprites];
		case MUSIC: {
			int src = music();
			if (inGame_ && src && src != musicAtStart)
				return "Diese Musik ab dem nächsten Start";
			if (src == 1)
				return "Musik von den CD-Audiospuren";
			if (src == 2) {
				if (soundfont.empty() && !inGame_)
					return "Für MIDI: eine .sf2-SoundFont hineinziehen";
				return g_.cdAudio ? "FM-Synthese wie mit einer AdLib-Karte" : "Ohne CD-Audiospuren: FM-Musik wie AdLib";
			}
			if (src == 3) {
				std::string n = fsu::str(fsu::path(soundfont).filename());
				std::replace(n.begin(), n.end(), '_', ' '); // not in the game's font
				if (n.size() > 28)
					n = n.substr(0, 25) + "...";
				return "General MIDI: " + n;
			}
			return "Ohne Musik";
		}
		case MENU: return s_.launcher ? "Startmenü vor jedem Start" : "Wieder zeigen: hwsaga --launcher";
		case RESUME: return "F6 Filter  F7 Figuren  F8 Größe  F11 Vollbild";
		case EXIT: return "Das Spiel ohne Speichern beenden";
		default: return "Esc: beenden";
		}
	}

	// the row under logical position (x, y), or -1
	int rowAt(int x, int y) const {
		if (x < ROW_X0 || x >= ROW_X1 || y < rowY_ - 3)
			return -1;
		int k = (y - (rowY_ - 3)) / ROW_H;
		return k < (int)items_.size() ? k : -1;
	}

	void fill(int x0, int y0, int x1, int y1, uint32_t c) {
		for (int y = std::max(0, y0); y < std::min(H, y1); y++)
			for (int x = std::max(0, x0); x < std::min(W, x1); x++)
				px_[(size_t)y * W + x] = c;
	}

	// the source rectangle of the menu picture tiled (mirrored, so that the
	// stone joins) over the destination rectangle
	void tile(int sx0, int sy0, int sx1, int sy1, int dx, int dy, int dw, int dh) {
		int pw = sx1 - sx0, ph = sy1 - sy0;
		for (int y = 0; y < dh; y++) {
			int ty = y % ph;
			if ((y / ph) & 1)
				ty = ph - 1 - ty;
			for (int x = 0; x < dw; x++) {
				int tx = x % pw;
				if ((x / pw) & 1)
					tx = pw - 1 - tx;
				int X = dx + x, Y = dy + y;
				if (X >= 0 && X < W && Y >= 0 && Y < H)
					px_[(size_t)Y * W + X] = art.stone[(size_t)(sy0 + ty) * 640 + sx0 + tx];
			}
		}
	}

	// the stone frame of the game menu (x 63..578, y 44..356 in its picture)
	// around a black field, put together from its corners and edges
	void panel(int x0, int y0, int x1, int y1) {
		constexpr int X0 = 63, Y0 = 44, X1 = 579, Y1 = 357, L = 22, R = 22, T = 18, B = 16;
		int w = x1 - x0, h = y1 - y0;
		fill(x0, y0, x1, y1, 0xFF000000u);
		tile(X0 + L, Y0, X1 - R, Y0 + T, x0 + L, y0, w - L - R, T);
		tile(X0 + L, Y1 - B, X1 - R, Y1, x0 + L, y1 - B, w - L - R, B);
		tile(X0, Y0 + T + 30, X0 + L, Y1 - B - 30, x0, y0 + T, L, h - T - B);
		tile(X1 - R, Y0 + T + 30, X1, Y1 - B - 30, x1 - R, y0 + T, R, h - T - B);
		tile(X0, Y0, X0 + L, Y0 + T, x0, y0, L, T);
		tile(X1 - R, Y0, X1, Y0 + T, x1 - R, y0, R, T);
		tile(X0, Y1 - B, X0 + L, Y1, x0, y1 - B, L, B);
		tile(X1 - R, Y1 - B, X1, Y1, x1 - R, y1 - B, R, B);
	}

	const Glyph &glyph(char ch) const {
		int g = native::fontGlyphOfChar((uint8_t)ch);
		return art.glyphs[std::clamp(g, 1, (int)art.glyphs.size()) - 1];
	}

	int width(const std::string &s) const {
		int w = 0;
		for (char ch : s)
			w += glyph(ch).w;
		return w;
	}

	// returns the x after the text
	int text(int x, int y, const std::string &s, uint8_t colour) {
		for (char ch : s) {
			const Glyph &g = glyph(ch);
			for (int r = 0; r < 18; r++)
				for (int c = 0; c < g.w; c++) {
					int v = g.px[(size_t)r * g.w + c];
					int X = x + c, Y = y + r;
					if (v >= 0 && X >= 0 && X < W && Y >= 0 && Y < H)
						px_[(size_t)Y * W + X] = art.ui[(v == 0x3F ? colour : v) & 63];
				}
			x += g.w;
		}
		return x;
	}
};

int fitScale(int scale) {
	SDL_Rect r;
	if (SDL_GetDisplayUsableBounds(0, &r) == 0)
		while (scale > 1 && (640 * scale > r.w || 480 * scale > r.h))
			scale--;
	return scale;
}



struct Window {
	SDL_Window *win = nullptr;
	SDL_Renderer *ren = nullptr;
	SDL_Texture *tex = nullptr;

	bool open(const Settings &s) {
		SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "nearest");
		int n = fitScale(s.scale);
		win = SDL_CreateWindow("Die Höhlenwelt-Saga", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 640 * n, 480 * n,
		                       SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI |
		                           (s.fullscreen ? SDL_WINDOW_FULLSCREEN_DESKTOP : 0));
		if (!win)
			return false;
		ren = SDL_CreateRenderer(win, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
		if (!ren)
			ren = SDL_CreateRenderer(win, -1, 0);
		if (!ren)
			return false;
		SDL_RenderSetLogicalSize(ren, W, H);
		tex = SDL_CreateTexture(ren, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, W, H);
		return tex != nullptr;
	}

	void show(const std::vector<uint32_t> &px) {
		SDL_UpdateTexture(tex, nullptr, px.data(), W * 4);
		SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);
		SDL_RenderClear(ren);
		SDL_RenderCopy(ren, tex, nullptr, nullptr);
		SDL_RenderPresent(ren);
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

void saveBmp(const std::vector<uint32_t> &px, const char *path) {
	if (SDL_Surface *sf =
	        SDL_CreateRGBSurfaceWithFormatFrom((void *)px.data(), W, H, 32, W * 4, SDL_PIXELFORMAT_ARGB8888)) {
		SDL_SaveBMP(sf, path);
		SDL_FreeSurface(sf);
	}
}

} // namespace launcher

using namespace launcher;

static void applyWindowSettings(SDL_Window *win, const Settings &s) {
	bool fs = (SDL_GetWindowFlags(win) & SDL_WINDOW_FULLSCREEN_DESKTOP) == SDL_WINDOW_FULLSCREEN_DESKTOP;
	if (fs != s.fullscreen)
		SDL_SetWindowFullscreen(win, s.fullscreen ? SDL_WINDOW_FULLSCREEN_DESKTOP : 0);
	if (!s.fullscreen) {
		int n = fitScale(s.scale), w, h;
		SDL_GetWindowSize(win, &w, &h);
		if (w != 640 * n || h != 480 * n) {
			SDL_SetWindowSize(win, 640 * n, 480 * n);
			SDL_SetWindowPosition(win, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
		}
	}
}

bool runLauncher(Settings &s, LauncherGame &game,
                 const std::function<bool(const std::string &path, LauncherGame &game)> &select) {
	if (SDL_InitSubSystem(SDL_INIT_VIDEO) != 0) {
		fprintf(stderr, "SDL_Init: %s\n", SDL_GetError());
		return false;
	}
	bool result = false;
	{
		Window w;
		if (!w.open(s)) {
			fprintf(stderr, "launcher: %s\n", SDL_GetError());
		} else {
			SDL_EventState(SDL_DROPFILE, SDL_ENABLE);
			Menu menu(s, game, false);
			menu.soundfont = findSoundFont(s);
			if (!game.dataDir.empty())
				menu.art = loadArt(game.dataDir);
			bool asked = false, redraw = true, done = false;
			// tests: save the menu as a picture and leave
			if (const char *shot = getenv("HWSAGA_LAUNCHER_SHOT")) {
				if (const char *sel = getenv("HWSAGA_LAUNCHER_SEL"))
					menu.sel = (size_t)std::clamp(atoi(sel), 0, 8);
				if (menu.art.ok)
					saveBmp(menu.render(), shot);
				done = true;
			}
			std::vector<uint32_t> black((size_t)W * H, 0xFF000000u);
			// a dropped or chosen CD image, folder or HW.EXE (its folder)
			auto take = [&](std::string p) {
				fs::path fp = fsu::path(p);
				if (isSoundFont(p)) { // a SoundFont: MIDI music with it
					s.soundfont = menu.soundfont = p;
					s.music = 3;
					redraw = true;
					return;
				}
				std::string base = fsu::str(fp.filename());
				for (auto &ch : base)
					ch = (char)toupper((unsigned char)ch);
				if (base == "HW.EXE")
					p = fsu::str(fp.parent_path());
				LauncherGame g;
				if (select(p, g)) {
					Art a = loadArt(g.dataDir);
					game = g;
					if (a.ok)
						menu.art = std::move(a);
					else if (!menu.art.ok)
						asked = false; // still no pictures: ask again
					menu.error.clear();
				} else {
					menu.error = "Dort sind keine Spieldaten";
					menu.errorUntil = SDL_GetTicks() + 4000;
					if (!menu.art.ok)
						SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Die Höhlenwelt-Saga",
						                         ("Dort wurden keine Spieldaten gefunden:\n" + p).c_str(), w.win);
				}
				redraw = true;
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
				if (!p.empty()) {
					take(p);
				} else if (!available) {
					menu.error = "Kein Dateidialog: CD-Image hineinziehen";
					menu.errorUntil = SDL_GetTicks() + 5000;
				}
				redraw = true;
			};
			while (!done) {
				// no game yet (or its pictures could not be read): ask for one
				if (!menu.art.ok && !asked) {
					w.show(black);
					SDL_ShowSimpleMessageBox(
					    SDL_MESSAGEBOX_INFORMATION, "Die Höhlenwelt-Saga",
					    game.dataDir.empty()
					        ? "Spieldaten nicht gefunden.\n\nBitte im folgenden Dialog das CD-Image (HW.CUE mit "
					          "HW.BIN) oder HW.EXE im Ordner mit den Spieldateien wählen. Du kannst es auch in "
					          "das Fenster ziehen.\n\nAlternativ: hwsaga /pfad/zu/HW.CUE"
					        : "Die Bilder für das Startmenü fehlen in den Spieldaten.\n\nBitte das CD-Image "
					          "(HW.CUE mit HW.BIN) in das Fenster ziehen.",
					    w.win);
					asked = true;
					if (game.dataDir.empty())
						choose();
					continue;
				}
				SDL_Event e;
				if (!SDL_WaitEventTimeout(&e, 250)) {
					if (menu.art.ok && !menu.error.empty() && SDL_TICKS_PASSED(SDL_GetTicks(), menu.errorUntil)) {
						menu.error.clear();
						redraw = true;
					}
				} else {
					do {
						if (e.type == SDL_QUIT) {
							done = true;
						} else if (e.type == SDL_DROPFILE) {
							std::string p = e.drop.file;
							SDL_free(e.drop.file);
							take(p);
						} else if (e.type == SDL_WINDOWEVENT) {
							redraw = true;
						} else if (menu.art.ok) {
							switch (menu.handle(e)) {
							case Menu::START_GAME: done = result = true; break;
							case Menu::QUIT_GAME: done = true; break;
							case Menu::CHANGED:
								applyWindowSettings(w.win, s);
								redraw = true;
								break;
							case Menu::REDRAW: redraw = true; break;
							case Menu::CHOOSE_GAME: choose(); break;
							case Menu::NONE: break;
							}
						}
					} while (!done && SDL_PollEvent(&e));
				}
				if (redraw && !done) {
					w.show(menu.art.ok ? menu.render() : black);
					redraw = false;
				}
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

bool SettingsMenu::open() {
	if (!menu_) {
		menu_ = std::make_unique<Menu>(settings, game_, true);
		menu_->art = loadArt(dataDir_);
		menu_->musicAtStart = musicAtStart_;
		menu_->soundfont = findSoundFont(settings);
	}
	menu_->sel = 0;
	return menu_->art.ok;
}

SettingsMenu::Action SettingsMenu::handle(const SDL_Event &e) {
	switch (menu_->handle(e)) {
	case Menu::START_GAME: return CLOSE;
	case Menu::QUIT_GAME: return QUIT;
	case Menu::CHANGED: return CHANGED;
	case Menu::REDRAW: return REDRAW;
	default: return NONE; // no game choice in the game
	}
}

const std::vector<uint32_t> &SettingsMenu::render() { return menu_->render(); }

std::string SettingsMenu::hotkey(int key, bool shift) {
	int it;
	switch (key) {
	case SDLK_F6: it = FILTER; break;
	case SDLK_F7: it = SPRITES; break;
	case SDLK_F8: it = SIZE; break;
	case SDLK_F11: it = DISPLAY; break;
	default: return "";
	}
	if (!open())
		return "";
	return menu_->step(it, shift ? -1 : 1);
}

const std::vector<uint32_t> &SettingsMenu::renderNotice(const std::string &text) {
	return menu_->renderNotice(text);
}

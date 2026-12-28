// The start menu: chooses the game and the display and sound options before
// the game starts, always in a window. Its logo, background and stone frame
// are the game's own pictures, read from the player's game files; without
// them it works in plain colours. Drawn with canvas.h.
#pragma once

#include <SDL.h>

#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <vector>

class Canvas;

// the player's choices, kept in settings.ini in the program's data directory
struct Settings {
	int scale = 2;
	bool fullscreen = false;
	std::string filter = "nearest"; // as for --filter
	bool strip = false;             // keep the empty strip below the picture (see HostOptions)
	int sprites = 0;                // 0 as drawn by the game, 1 --hires-sprites, 2 with --hires-soft
	// 0 none, 1 CD audio (AdLib if the game has no audio tracks), 2 AdLib,
	// 3 General MIDI with a SoundFont
	int music = 1;
	std::string soundfont; // the .sf2 file chosen (UTF-8); empty: searched for
	bool spots = false;    // show what can be clicked (F12)
	bool launcher = true; // show the start menu when no game is given

	void load(const std::string &path);
	void save(const std::string &path) const;
};

// the music actually played: 0 none, 1 CD audio, 2 AdLib, 3 General MIDI
// (`midi`: a SoundFont was found)
inline int musicSource(int music, bool cdAudio, bool midi) {
	if (music == 3 && !midi)
		music = 1;
	return music == 1 && !cdAudio ? 2 : music;
}

// the SoundFont for the MIDI music: the one chosen if it still exists, else
// the first .sf2 file in the program's data directory or next to the
// program, else a system one (Linux); "" if there is none
std::string findSoundFont(const Settings &s);
// whether `path` is a SoundFont 2 file
bool isSoundFont(const std::string &path);

struct LauncherGame {
	std::string dataDir; // the game files (HW.001 ...); empty: none found yet
	std::string name;    // shown in the menu
	std::string path;    // the CD image or folder chosen
	bool cdAudio = false;
};

// Shows the start menu in its own window. `select` tries a chosen or dropped
// file or folder and fills in the game; without a game there is no "Spielen".
// Returns false if the player quit.
bool runLauncher(Settings &s, LauncherGame &game,
                 const std::function<bool(const std::string &path, LauncherGame &game)> &select);

namespace launcher {
class Menu;
// the largest factor up to `scale` for which 640 x 480 x factor fits the screen
int fitScale(int scale, bool strip);
} // namespace launcher

// The same settings in the game (F10): drawn over the game picture, which
// the host shows dimmed underneath. Changes take effect at once.
class SettingsMenu {
public:
	// `musicAtStart`: the music the game was started with (musicSource)
	SettingsMenu(const Settings &s, const std::string &dataDir, bool cdAudio, int musicAtStart);
	~SettingsMenu();

	Settings settings;

	// prepares the menu (the game's pictures are read the first time)
	// `canSave`: offer to save before leaving the game
	void open(bool canSave = false);
	enum Action { NONE, REDRAW, CHANGED, CLOSE, QUIT, SAVE_QUIT };
	// `mouseScale`: from window to picture coordinates
	Action handle(const SDL_Event &e, float mouseScale);
	// w x h ARGB, translucent around the stone frame
	const Canvas &render(int w, int h);
	// hotkeys in the game: F6 image filter, F7 sprites, F8 window size, F11
	// fullscreen, F12 clickable places (Shift: backwards); changes the settings and returns the
	// notice to show ("Bildfilter: xbr"), "" if `key` is none of them
	std::string hotkey(int key, bool shift);
	// that notice in a small stone frame at the top, transparent elsewhere
	const Canvas &renderNotice(const std::string &text, int w, int h);

private:
	std::string dataDir_;
	LauncherGame game_;
	int musicAtStart_ = 1;
	std::unique_ptr<launcher::Menu> menu_;
};

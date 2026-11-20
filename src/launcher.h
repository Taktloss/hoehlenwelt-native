// The start menu: chooses the game and the display and sound options before
// the game starts. It is drawn with the game's own pictures and font (title
// picture, the stone frame of the game menu), read from the player's game
// files.
#pragma once

#include <functional>
#include <string>

// the player's choices, kept in settings.ini in the program's data directory
struct Settings {
	int scale = 2;
	bool fullscreen = false;
	std::string filter = "nearest"; // as for --filter
	int sprites = 0;                // 0 as drawn by the game, 1 --hires-sprites, 2 with --hires-soft
	bool music = true;
	bool launcher = true; // show the start menu when no game is given

	void load(const std::string &path);
	void save(const std::string &path) const;
};

struct LauncherGame {
	std::string dataDir; // the game files (HW.001 ...); empty: none found yet
	std::string name;    // shown in the menu
	bool cdAudio = false;
};

// Shows the start menu in its own window. `select` tries a dropped file or
// folder and fills in the game. Without a game the window first asks for one
// to be dropped on it. Returns false if the player quit.
bool runLauncher(Settings &s, LauncherGame &game,
                 const std::function<bool(const std::string &path, LauncherGame &game)> &select);

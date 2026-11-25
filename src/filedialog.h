// A native "open file" dialog for the game (CD image or HW.EXE), without
// further libraries: the Windows common dialog, kdialog or zenity on Linux,
// osascript on macOS.
#pragma once

#include <string>

struct SDL_Window;

// The chosen file (UTF-8), "" if cancelled. `startDir` is where the dialog
// opens; `available` is false if there is no dialog on this system.
std::string chooseGameFile(SDL_Window *parent, const std::string &startDir, bool &available);

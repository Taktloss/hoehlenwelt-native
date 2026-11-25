// The game file dialog, see filedialog.h.
#include "filedialog.h"

#include <SDL.h>
#include <SDL_syswm.h>

#include <cstdio>
#include <cstdlib>

#ifdef _WIN32
#include <windows.h>
#include <commdlg.h>

static std::wstring wide(const std::string &s) {
	int n = MultiByteToWideChar(CP_UTF8, 0, s.c_str(), -1, nullptr, 0);
	std::wstring w(n > 0 ? n - 1 : 0, L'\0');
	if (n > 1)
		MultiByteToWideChar(CP_UTF8, 0, s.c_str(), -1, &w[0], n);
	return w;
}

static std::string utf8(const wchar_t *w) {
	int n = WideCharToMultiByte(CP_UTF8, 0, w, -1, nullptr, 0, nullptr, nullptr);
	std::string s(n > 0 ? n - 1 : 0, '\0');
	if (n > 1)
		WideCharToMultiByte(CP_UTF8, 0, w, -1, &s[0], n, nullptr, nullptr);
	return s;
}

std::string chooseGameFile(SDL_Window *parent, const std::string &startDir, bool &available) {
	available = true;
	wchar_t file[4096] = L"";
	std::wstring dir = wide(startDir);
	OPENFILENAMEW ofn = {};
	ofn.lStructSize = sizeof(ofn);
	SDL_SysWMinfo info;
	SDL_VERSION(&info.version);
	if (parent && SDL_GetWindowWMInfo(parent, &info))
		ofn.hwndOwner = info.info.win.window;
	ofn.lpstrFilter = L"CD-Image oder HW.EXE (*.cue, HW.EXE)\0*.cue;HW.EXE\0Alle Dateien\0*.*\0";
	ofn.lpstrFile = file;
	ofn.nMaxFile = sizeof(file) / sizeof(file[0]);
	ofn.lpstrInitialDir = dir.empty() ? nullptr : dir.c_str();
	ofn.lpstrTitle = L"Die Höhlenwelt-Saga: Spiel wählen";
	ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST | OFN_NOCHANGEDIR;
	if (!GetOpenFileNameW(&ofn))
		return "";
	return utf8(file);
}

#else

// a shell word in single quotes
static std::string quote(const std::string &s) {
	std::string q = "'";
	for (char c : s)
		q += c == '\'' ? std::string("'\\''") : std::string(1, c);
	return q + "'";
}

static bool have(const char *prog) {
	std::string cmd = std::string("command -v ") + prog + " >/dev/null 2>&1";
	return system(cmd.c_str()) == 0;
}

// the first line the command prints
static std::string run(const std::string &cmd) {
	FILE *p = popen(cmd.c_str(), "r");
	if (!p)
		return "";
	std::string out;
	char buf[4096];
	while (fgets(buf, sizeof(buf), p))
		out += buf;
	pclose(p);
	size_t nl = out.find('\n');
	if (nl != std::string::npos)
		out.resize(nl);
	return out;
}

std::string chooseGameFile(SDL_Window *parent, const std::string &startDir, bool &available) {
	(void)parent;
	std::string dir = startDir.empty() ? (getenv("HOME") ? getenv("HOME") : ".") : startDir;
	if (dir.back() != '/')
		dir += '/';
	available = true;
#ifdef __APPLE__
	std::string as; // an AppleScript string
	for (char c : dir)
		as += c == '"' || c == '\\' ? std::string("\\") + c : std::string(1, c);
	std::string script = "POSIX path of (choose file with prompt \"Die Höhlenwelt-Saga: CD-Image (HW.CUE) oder "
	                     "HW.EXE wählen\" default location (POSIX file \"" + as + "\"))";
	return run("osascript -e " + quote(script) + " 2>/dev/null");
#else
	const char *desk = getenv("XDG_CURRENT_DESKTOP");
	bool kde = desk && std::string(desk).find("KDE") != std::string::npos;
	bool k = have("kdialog"), z = have("zenity");
	if (k && (kde || !z))
		return run("kdialog --title " + quote("Die Höhlenwelt-Saga: Spiel wählen") + " --getopenfilename " +
		           quote(dir) + " " + quote("*.cue *.CUE HW.EXE hw.exe|CD-Image oder HW.EXE") + " 2>/dev/null");
	if (z)
		return run("zenity --file-selection --title=" + quote("Die Höhlenwelt-Saga: Spiel wählen") +
		           " --filename=" + quote(dir) + " --file-filter=" +
		           quote("CD-Image oder HW.EXE | *.cue *.CUE HW.EXE hw.exe") + " --file-filter=" +
		           quote("Alle Dateien | *") + " 2>/dev/null");
	available = false;
	return "";
#endif
}

#endif

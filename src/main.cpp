// hwsaga - runtime for "Die Höhlenwelt-Saga - Das leuchtende Kristall"
// (Software 2000, 1994). Runs the original HW.EXE supplied by the user.
#include <SDL.h>

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <memory>
#include <string>
#include <vector>

#include "fileutil.h"
#include "cdaudio.h"
#include "host.h"
#include "launcher.h"
#include "machine.h"
#include "native/native.h"
#include "midi.h"
#include "vfs.h"

namespace fs = std::filesystem;

#ifndef HWSAGA_VERSION
#define HWSAGA_VERSION "dev"
#endif

static void usage() {
	printf("hwsaga " HWSAGA_VERSION " - Die Höhlenwelt-Saga, native port\n"
	       "\n"
	       "Usage: hwsaga [options] [GAME]\n"
	       "\n"
	       "GAME is the CD image (HW.CUE with HW.BIN) or a directory containing\n"
	       "either the image or the game files (HW.EXE, HW.001 ... HW.015).\n"
	       "Without GAME the start menu chooses the game and the options (the last\n"
	       "used game, the settings are kept); options on the command line win.\n"
	       "\n"
	       "Options:\n"
	       "  --fullscreen      start in fullscreen (toggle with Alt+Enter)\n"
	       "  --scale N         window size factor (default 2)\n"
	       "  --filter NAME     image filter: nearest (default), linear, xbr\n"
	       "                    (pixel-art scaler), crt (scanlines), xbr+crt\n"
	       "  --keep-strip      keep the empty strip below the picture (640x480\n"
	       "                    as in 1994 instead of 640x400)\n"
	       "  --show-spots      show what can be clicked (toggle with F12)\n"
	       "  --smooth          same as --filter linear\n"
	       "  --hires-sprites   draw the shrunken hero at window resolution from\n"
	       "                    the full sprite (needs --scale 2 or more)\n"
	       "  --hires-soft      with --hires-sprites: smooth edges (suits xbr)\n"
	       "  --music SOURCE    cd (default; adlib without CD audio tracks),\n"
	       "                    adlib (FM synthesis), midi (General MIDI with a\n"
	       "                    SoundFont) or none\n"
	       "  --soundfont FILE  the SoundFont (.sf2) for --music midi (default:\n"
	       "                    an .sf2 in the data folder or the system's)\n"
	       "  --no-music        same as --music none\n"
	       "  --launcher        show the start menu (also with GAME)\n"
	       "  --no-launcher     start without the start menu\n"
	       "  --trace           log file accesses\n"
	       "  --version         the version\n"
	       "  --help            this text\n");
}

static std::string findCue(const std::string &dir) {
	std::error_code ec;
	for (auto &e : fs::directory_iterator(fsu::path(dir), ec)) {
		std::string ext = e.path().extension().u8string();
		for (auto &c : ext)
			c = (char)tolower((unsigned char)c);
		if (ext == ".cue")
			return e.path().u8string();
	}
	return "";
}

static void writeFile(const fs::path &p, const void *data, size_t n) {
	FILE *f = fsu::open(p.u8string(), "wb");
	if (f) {
		fwrite(data, 1, n, f);
		fclose(f);
	}
}

int main(int argc, char **argv) {
	// tests (scripted input, screenshots, virtual time) ignore the settings
	bool testing = getenv("HWSAGA_SCRIPT") || getenv("HWSAGA_SHOTS") || getenv("HWSAGA_DETERMINISTIC");
	char *pref = SDL_GetPrefPath("hwsaga", "hoehlenwelt");
	fs::path prefDir = pref ? fsu::path(pref) : fs::current_path() / "hwsaga-data";
	SDL_free(pref);
	fs::path lastFile = prefDir / "lastgame.txt";
	fs::path settingsFile = prefDir / "settings.ini";
	Settings set;
	if (!testing)
		set.load(fsu::str(settingsFile));

	std::string game;
	bool trace = false, hiresSprites = false, hiresSoft = false, forceLauncher = false, noLauncher = false;
	for (int i = 1; i < argc; i++) {
		std::string a = argv[i];
		if (a == "--help" || a == "-h") {
			usage();
			return 0;
		} else if (a == "--version") {
			printf("hwsaga %s\n", HWSAGA_VERSION);
			return 0;
		} else if (a == "--fullscreen") {
			set.fullscreen = true;
		} else if (a == "--scale" && i + 1 < argc) {
			set.scale = std::clamp(atoi(argv[++i]), 1, 6);
		} else if (a == "--keep-strip") {
			set.strip = true;
		} else if (a == "--show-spots") {
			set.spots = true;
		} else if (a == "--smooth") {
			set.filter = "linear";
		} else if (a == "--filter" && i + 1 < argc) {
			FilterSpec fs;
			if (!parseFilter(argv[++i], fs)) {
				fprintf(stderr, "unknown filter %s (nearest, linear, xbr, crt, xbr+crt)\n", argv[i]);
				return 1;
			}
			set.filter = argv[i];
		} else if (a == "--hires-sprites") {
			hiresSprites = true;
		} else if (a == "--hires-soft") {
			hiresSoft = true;
		} else if (a == "--no-music") {
			set.music = 0;
		} else if (a == "--music" && i + 1 < argc) {
			std::string v = argv[++i];
			if (v == "cd")
				set.music = 1;
			else if (v == "adlib")
				set.music = 2;
			else if (v == "midi")
				set.music = 3;
			else if (v == "none")
				set.music = 0;
			else {
				fprintf(stderr, "unknown music %s (cd, adlib, midi, none)\n", v.c_str());
				return 1;
			}
		} else if (a == "--soundfont" && i + 1 < argc) {
			set.soundfont = argv[++i];
			if (!isSoundFont(set.soundfont)) {
				fprintf(stderr, "no SoundFont 2 file: %s\n", set.soundfont.c_str());
				return 1;
			}
			set.music = 3;
		} else if (a == "--launcher") {
			forceLauncher = true;
		} else if (a == "--no-launcher") {
			noLauncher = true;
		} else if (a == "--trace") {
			trace = true;
		} else if (!a.empty() && a[0] == '-') {
			fprintf(stderr, "unknown option %s\n", a.c_str());
			usage();
			return 1;
		} else {
			game = a;
		}
	}

	if (hiresSprites) // --hires-soft alone changes nothing (as before)
		set.sprites = hiresSoft ? 2 : 1;

	Host host;
	CdAudio cd;
	Midi midi;
	Vfs vfs;
	std::string error;

	// Locate the game: CD image (cue sheet) or a directory with the files.
	std::string dataDir, cue;
	auto tryGame = [&](const std::string &path) -> bool {
		std::error_code ec;
		std::string c;
		if (path.empty())
			return false;
		if (fs::is_directory(fsu::path(path), ec)) {
			if (!Vfs::findInDir(path, "HW.EXE").empty() && !Vfs::findInDir(path, "HW.001").empty()) {
				dataDir = path;
				cue.clear(); // not an earlier CD image
				if (!cd.openTrackDir(path)) {
					std::string c2 = findCue(path);
					if (!c2.empty())
						cd.openCue(c2, error);
				}
				return true;
			}
			c = findCue(path);
		} else if (fs::is_regular_file(fsu::path(path), ec)) {
			c = path;
		}
		if (c.empty())
			return false;
		if (!cd.openCue(c, error)) {
			fprintf(stderr, "%s\n", error.c_str());
			return false;
		}
		fs::path extracted = prefDir / "data";
		if (!cd.dataComplete(extracted.u8string())) { // also after an interrupted extraction
			fprintf(stderr, "extracting game files from %s ...\n", c.c_str());
			if (!cd.extractData(extracted.u8string(), error)) {
				fprintf(stderr, "%s\n", error.c_str());
				return false;
			}
		}
		cue = c;
		dataDir = extracted.u8string();
		return true;
	};

	std::vector<std::string> candidates;
	if (!game.empty()) {
		candidates.push_back(game);
	} else {
		FILE *f = fsu::open(lastFile.u8string(), "rb");
		if (f) {
			char buf[4096] = {};
			size_t n = fread(buf, 1, sizeof(buf) - 1, f);
			fclose(f);
			std::string last(buf, n);
			while (!last.empty() && (last.back() == '\n' || last.back() == '\r'))
				last.pop_back();
			candidates.push_back(last);
		}
		// next to the program (for a macOS app bundle: next to the .app)
		if (char *base = SDL_GetBasePath()) {
			fs::path b = fsu::path(base);
			SDL_free(base);
			if (b.filename().empty())
				b = b.parent_path(); // strip trailing separator
			candidates.push_back(fsu::str(b));
			candidates.push_back(fsu::str(b / "HW"));
			fs::path app = b.parent_path().parent_path().parent_path();
			candidates.push_back(fsu::str(app));
		}
		candidates.push_back(fsu::str(fs::current_path()));
	}
	std::string chosen;
	for (const auto &c : candidates)
		if (tryGame(c)) {
			chosen = c;
			break;
		}

	// the start menu: without a game, or when asked for
	if (chosen.empty() || (!testing && !noLauncher && (forceLauncher || (game.empty() && set.launcher)))) {
		auto describe = [&](LauncherGame &g) {
			g.dataDir = dataDir;
			fs::path p = fsu::path(cue.empty() ? dataDir : cue);
			if (p.filename().empty())
				p = p.parent_path();
			g.name = fsu::str(p.filename());
			g.path = cue.empty() ? dataDir : cue;
			g.cdAudio = cd.hasAudio();
		};
		LauncherGame lg;
		if (!chosen.empty())
			describe(lg);
		auto select = [&](const std::string &path, LauncherGame &g) {
			if (!tryGame(path)) {
				if (!chosen.empty()) // back to the game before
					tryGame(chosen);
				return false;
			}
			chosen = path;
			describe(g);
			return true;
		};
		bool play = runLauncher(set, lg, select);
		if (!testing) // also when leaving without playing
			set.save(fsu::str(settingsFile));
		if (!play || chosen.empty())
			return 0;
	}

	HostOptions opt;
	opt.scale = set.scale;
	opt.fullscreen = set.fullscreen;
	opt.strip = set.strip || testing; // tests compare the whole screen
	opt.spots = set.spots;
	parseFilter(set.filter, opt.filter);
	opt.hiresSprites = set.sprites > 0;
	opt.hiresSoft = set.sprites > 1;
	opt.musicVolume = set.music ? 100 : 0;
	if (!host.init(opt, nullptr, nullptr))
		return 1;

	std::error_code ec;
	{
		FILE *f = fsu::open(lastFile.u8string(), "wb");
		if (f) {
			fs::path abs = fs::absolute(cue.empty() ? fsu::path(dataDir) : fsu::path(cue), ec).lexically_normal();
			std::string s = abs.u8string();
			fwrite(s.data(), 1, s.size(), f);
			fclose(f);
		}
	}

	fs::path saveDir = prefDir / "save";
	if (const char *sd = getenv("HWSAGA_SAVEDIR")) // tests: separate save directory
		saveDir = fsu::path(sd);
	vfs.setDirs(dataDir, saveDir.u8string());

	// configuration normally written by INSTALL.EXE
	uint8_t cfg0 = 0; // the music type written
	std::string soundfont = set.music == 3 ? findSoundFont(set) : "";
	int music = musicSource(set.music, cd.hasAudio(), !soundfont.empty()); // 0 none, 1 CD, 2 AdLib, 3 MIDI
	if (music == 3) {
		std::string err;
		if (!midi.openSoundFont(soundfont, Host::AUDIO_RATE, err)) {
			fprintf(stderr, "%s\n", err.c_str());
			music = musicSource(1, cd.hasAudio(), false);
		}
	}
	{
		const uint8_t wsa[6] = {0xFF, 0xFF, 0x07, 0x00, 0x00, 0x00};
		writeFile(saveDir / "HW.WSA", wsa, sizeof(wsa));
		// text speed is the x position of the menu slider (0x1AC..0x225)
		uint8_t cfg[14] = {4, 1, 0x30, 0x03, 0, 0x20, 0x02, 7, 1, 0xE8, 0x01, 100, 100, 0};
		std::string p = Vfs::findInDir(saveDir.u8string(), "HW.CFG");
		if (!p.empty()) {
			FILE *f = fsu::open(p, "rb");
			if (f) {
				uint8_t old[14];
				int speed = 0;
				if (fread(old, 1, 14, f) == 14 && (speed = old[9] | (old[10] << 8)) >= 0x1AC && speed <= 0x225) {
					// keep the player's volumes and text speed
					cfg[9] = old[9];
					cfg[10] = old[10];
					cfg[11] = old[11];
					cfg[12] = old[12];
					cfg[13] = old[13];
				}
				fclose(f);
			}
		}
		static const uint8_t TYPE[] = {0, 4, 1, 2}; // HW.CFG: 4 CD audio, 1 AdLib, 2 General MIDI
		cfg[0] = TYPE[music];
		if (const char *mt = getenv("HWSAGA_MUSIC")) // tests: 1 AdLib, 2 General MIDI, 3 MT-32, 5 Sound Canvas
			cfg[0] = (uint8_t)atoi(mt);
		cfg[1] = 1;
		writeFile(saveDir / "HW.CFG", cfg, sizeof(cfg));
		cfg0 = cfg[0];
	}

	// F10 in the game: the settings of the start menu
	if (!testing)
		host.enableSettingsMenu(std::make_unique<SettingsMenu>(set, dataDir, cd.hasAudio(), music),
		                        [settingsFile](const Settings &s) { s.save(fsu::str(settingsFile)); });

	bool deterministic = getenv("HWSAGA_DETERMINISTIC") != nullptr;
	if (!deterministic) {
		host.attachAudio(&cd, &midi);
		if (cfg0 == 1) // AdLib music
			midi.enableOpl(Host::AUDIO_RATE);
	}

	if (const char *d = getenv("HWSAGA_SHOTS")) {
		host.shotDir = d;
		const char *iv = getenv("HWSAGA_SHOT_MS");
		host.shotIntervalMs = iv ? atoi(iv) : 0;
	}
	if (const char *sc = getenv("HWSAGA_SCRIPT"))
		host.loadInputScript(sc);

	Machine m(host, vfs, cd, midi);
	m.trace = trace;
	if (deterministic)
		m.setDeterministic(true);
	if (!m.loadNE("HW.EXE")) {
		host.showError("Die Höhlenwelt-Saga", "HW.EXE konnte nicht geladen werden.");
		host.shutdown();
		return 1;
	}

	{
		const char *nat = getenv("HWSAGA_NATIVE");
		const char *ver = getenv("HWSAGA_VERIFY");
		native::install(m, nat ? nat : "", ver ? ver : "");
		if (getenv("HWSAGA_NATIVE_STATUS"))
			native::printStatus(m);
	}

	// the verifier replays file accesses: it needs the files under their names
	m.safeWrites = getenv("HWSAGA_VERIFY") == nullptr;
	m.profile = getenv("HWSAGA_PROFILE") != nullptr;
	m.directCalls = getenv("HWSAGA_NO_DIRECT") == nullptr;
	m.noInterp = getenv("HWSAGA_NO_INTERP") != nullptr;
	if (const char *bp = getenv("HWSAGA_BREAK"))
		m.addBreakpoints(bp);

	try {
		// the program's entry is native (Main): it runs without the
		// interpreter, as everything it calls (Machine::directNativeCall)
		uint32_t entry = m.selBase(m.cpu.s[S_CS].sel) + m.cpu.eip;
		if (m.directCalls && m.breakpoints.empty() && m.read8(entry) == 0xF1) {
			m.cpu.icount++;
			m.cpu.eip += 3;
			m.trap(m.read16(entry + 1));
		}
		while (!m.quit) {
			if (m.noInterp) {
				m.log("HWSAGA_NO_INTERP: the interpreter is needed at the entry");
				m.exitCode = 4;
				break;
			}
			bool idle = m.runSlice(20000);
			m.service();
			if (idle)
				m.waitIdle(1000);
			if (host.quitRequested)
				m.quit = true;
		}
	} catch (const GuestQuit &) {
	}
	native::printVerifyReport();
	if (m.profile)
		m.printProfile();
	host.shutdown();
	return m.exitCode;
}

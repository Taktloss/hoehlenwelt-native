// Platform layer (SDL2): window, rendering, input and audio mixing.
#pragma once

#include <cstdint>
#include <functional>
#include <memory>
#include <mutex>
#include <string>
#include <vector>

#include "filter.h"
#include "spots.h"

struct SDL_Window;
struct SDL_Renderer;
struct SDL_Texture;
struct SDL_FRect;

class Machine;
class SettingsMenu;
struct Settings;
class CdAudio;
class Midi;

struct HostOptions {
	int scale = 2;
	bool fullscreen = false;
	// The game runs in 640 x 480 but only draws the upper 400 lines; the
	// strip below stays empty (some palettes of the intro even make it
	// white). false: show only the picture.
	bool strip = false;
	bool spots = false;  // show what can be clicked
	bool smooth = false; // --smooth: same as --filter linear
	FilterSpec filter;
	bool hiresSprites = false; // --hires-sprites: scaled sprites from the full sprite (hires.h)
	bool hiresSoft = false;    // --hires-soft: those with smooth edges
	int musicVolume = 100; // percent
	int sfxVolume = 100;
	int cdVolume = 100;
};

class Host {
public:
	static constexpr int AUDIO_RATE = 44100; // the mixer's sample rate

	bool init(const HostOptions &opt, CdAudio *cd, Midi *midi);
	void shutdown();

	void present(const uint8_t *vram, const uint8_t dac[256][3], bool blank);
	void presentText(const uint8_t *textMem);
	void pollEvents(Machine &m);
	void sleepMicros(uint32_t us);
	void warpMouse(int x, int y);
	void showError(const std::string &title, const std::string &msg);
	void attachAudio(CdAudio *cd, Midi *midi);
	// the settings menu on F10; `save` keeps a change
	void enableSettingsMenu(std::unique_ptr<SettingsMenu> menu, std::function<void(const Settings &)> save);
	~Host();

	// Sound Blaster PCM (unsigned 8-bit mono)
	void playPcm(const uint8_t *data, int len, uint32_t rate);
	void stopPcm();
	void pausePcm(bool p);

	bool quitRequested = false;
	// "Speichern und beenden": the game's main loop calls playing() on every
	// round; true asks it for a quick save, which reports back with saved()
	bool playing();
	void saved(bool ok);
	// the clickable places: the main loop tells them on every round while the
	// player can click; they are shown until it stops (a dialogue, a menu)
	bool wantSpots() const { return opt_.spots || spotsHeld_; }
	void showSpots(SpotScene &&scene);

	// time base for scripts and screenshots (ms); the machine installs its
	// own clock so that a deterministic run uses virtual time
	std::function<uint32_t()> clockMs;
	uint32_t nowMs() const;
	bool hasAudio() const { return audioDev_ != 0; }

	// testing aids: periodic screenshots and scripted input
	std::string shotDir;
	int shotIntervalMs = 0;
	std::string inputScript;
	void loadInputScript(const std::string &path);
	void saveShot(const std::string &path);

private:
	SDL_Window *window_ = nullptr;
	SDL_Renderer *renderer_ = nullptr;
	SDL_Texture *texture_ = nullptr;
	std::vector<uint32_t> pixels_;
	// CPU filter (xbr/crt): output buffer, last filtered source, statistics
	std::unique_ptr<ImageFilter> filter_;
	std::vector<uint32_t> filtered_, filteredSrc_;
	// scaled sprites at output resolution: the frame with them taken out,
	// the palette of the frame
	bool hires_ = false;
	std::vector<uint32_t> hiresBase_;
	std::vector<uint8_t> vramCopy_; // the presented screen (hires sprites)
	uint32_t pal_[256] = {};
	const uint8_t *vram_ = nullptr; // the frame's colour indices (machine memory)
	bool filterValid_ = false;
	bool filterStats_ = false, shotFiltered_ = false;
	double filterMsSum_ = 0, filterMsMax_ = 0;
	int filterFrames_ = 0, presentFrames_ = 0;
	void updateTexture();
	void runFilter();
	void printFilterStats();
	HostOptions opt_;
	CdAudio *cd_ = nullptr;
	Midi *midi_ = nullptr;
	uint32_t audioDev_ = 0;
	bool fullscreen_ = false;
	int windowScale_ = 0; // the size setting the window was last given

	// PCM voice
	std::vector<uint8_t> pcm_;
	uint64_t pcmPos_ = 0; // 16.16 fixed point
	uint64_t pcmStep_ = 0;
	bool pcmPaused_ = false;

	uint32_t lastShotMs_ = 0;
	uint32_t lastRealPresent_ = 0;
	int shotCount_ = 0;
	struct ScriptEvent {
		uint32_t ms;
		std::string kind;
		int a = 0, b = 0, c = 0;
	};
	std::vector<ScriptEvent> script_;
	size_t scriptPos_ = 0;
	uint32_t startMs_ = 0;
	void runScript(Machine &m);

	static void audioCallback(void *user, uint8_t *stream, int len);
	void mix(int16_t *out, int frames);
	void toggleFullscreen();
	void configureVideo();

	// settings menu (F10)
	std::unique_ptr<SettingsMenu> settingsMenu_;
	std::function<void(const Settings &)> saveSettings_;
	bool audioPaused_ = false;
	void runSettingsMenu(Machine &m);
	void applySettings(const Settings &s);
	void pauseAudio(bool p);
	// hotkeys F6/F7/F8/F11 and the notice they show for a moment
	bool hotkey(int key, bool shift);
	SDL_Texture *noticeTex_ = nullptr;
	std::string notice_;
	uint32_t noticeUntil_ = 0;
	bool noticeDirty_ = false;
	void showNotice(const std::string &text, uint32_t ms);
	uint32_t playingAt_ = 0;     // the last playing()
	uint32_t saveQuitUntil_ = 0; // waiting for the save, 0: not
	int pictureHeight() const { return opt_.strip ? 480 : 400; }
	void drawPicture(const SDL_FRect *dst = nullptr);
	bool sentKeys_[512] = {}; // by SDL_Scancode: what the game holds down
	bool sentButtons_[3] = {};
	void drawNotice();
	SpotLayer spotLayer_;
	SpotScene spotScene_, spotDrawn_;
	SDL_Texture *spotTex_ = nullptr;
	uint32_t spotsAt_ = 0; // the last showSpots()
	// F12: shown while held down; a short press turns the option on or off
	bool spotsHeld_ = false;
	uint32_t spotsHeldAt_ = 0;
	void drawSpots();
};

#include "fileutil.h"
#include "host.h"
#include "hires.h"

#include <SDL.h>

#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <sstream>

#include "canvas.h"
#include "cdaudio.h"
#include "launcher.h"
#include "machine.h"
#include "midi.h"

static constexpr int OUT_RATE = Host::AUDIO_RATE;

static uint8_t xtScancode(SDL_Scancode sc);

bool Host::init(const HostOptions &opt, CdAudio *cd, Midi *midi) {
	opt_ = opt;
	cd_ = cd;
	midi_ = midi;
	if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_TIMER) != 0) {
		fprintf(stderr, "SDL_Init: %s\n", SDL_GetError());
		return false;
	}
	Uint32 flags = SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI;
	window_ = SDL_CreateWindow("Die Höhlenwelt-Saga", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
	                           640 * opt.scale, pictureHeight() * opt.scale, flags);
	if (!window_) {
		fprintf(stderr, "SDL_CreateWindow: %s\n", SDL_GetError());
		return false;
	}
	windowScale_ = opt.scale;
	// without vsync: Machine::service presents 60 times a second from the
	// thread that also runs the game's timer, and must not wait there (timer
	// ticks were lost on a 60 Hz display, the AdLib and MIDI music dragged)
	renderer_ = SDL_CreateRenderer(window_, -1, SDL_RENDERER_ACCELERATED);
	if (!renderer_)
		renderer_ = SDL_CreateRenderer(window_, -1, 0);
	if (!renderer_) {
		fprintf(stderr, "SDL_CreateRenderer: %s\n", SDL_GetError());
		return false;
	}
	SDL_RenderSetLogicalSize(renderer_, 640, pictureHeight());
	pixels_.assign(640 * 480, 0xFF000000);
	configureVideo();
	SDL_ShowCursor(SDL_DISABLE);
	if (opt.fullscreen)
		toggleFullscreen();

	SDL_AudioSpec want{}, have{};
	want.freq = OUT_RATE;
	want.format = AUDIO_S16SYS;
	want.channels = 2;
	want.samples = 1024;
	want.callback = audioCallback;
	want.userdata = this;
	audioDev_ = SDL_OpenAudioDevice(nullptr, 0, &want, &have, 0);
	if (audioDev_)
		SDL_PauseAudioDevice(audioDev_, 0);
	else
		fprintf(stderr, "no audio: %s\n", SDL_GetError());
	return true;
}

// the texture, filter and scaled sprites for opt_ (again after a change in
// the settings menu)
void Host::configureVideo() {
	FilterSpec fs = opt_.filter;
	if (opt_.smooth)
		fs.linear = true;
	// a CPU-filtered image is already near window size: smooth the rest
	SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, fs.linear || fs.cpu() ? "linear" : "nearest");
	if (texture_)
		SDL_DestroyTexture(texture_);
	texture_ = nullptr;
	filter_.reset();
	filterValid_ = false;
	// scaled sprites at the output resolution need the CPU path (nearest
	// unless a filter is chosen)
	hires_ = opt_.hiresSprites && opt_.scale >= 2;
	if (!hires_)
		hires::clear();
	hires::enabled = hires_;
	hires::soft = opt_.hiresSoft;
	if (fs.cpu() || hires_) {
		// filter factor follows --scale (2..6), limited by the texture size
		int factor = std::clamp(opt_.scale, 2, 6);
		SDL_RendererInfo ri;
		if (SDL_GetRendererInfo(renderer_, &ri) == 0 && ri.max_texture_width > 0 && ri.max_texture_height > 0)
			while (factor > 2 && (640 * factor > ri.max_texture_width || 480 * factor > ri.max_texture_height))
				factor--;
		const char *ft = getenv("HWSAGA_FILTER_THREADS"); // measurements
		filter_ = std::make_unique<ImageFilter>(ft ? atoi(ft) : 0);
		filter_->configure(fs, factor, 640, 480);
		filtered_.assign((size_t)filter_->outWidth() * filter_->outHeight(), 0xFF000000u);
		texture_ = SDL_CreateTexture(renderer_, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING,
		                             filter_->outWidth(), filter_->outHeight());
		filterStats_ = getenv("HWSAGA_FILTER_STATS") != nullptr;
		shotFiltered_ = getenv("HWSAGA_SHOT_FILTERED") != nullptr;
	} else {
		texture_ = SDL_CreateTexture(renderer_, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, 640, 480);
	}
}

void Host::shutdown() {
	if (filter_ && filterStats_)
		printFilterStats();
	if (audioDev_)
		SDL_CloseAudioDevice(audioDev_);
	if (texture_)
		SDL_DestroyTexture(texture_);
	if (renderer_)
		SDL_DestroyRenderer(renderer_);
	if (window_)
		SDL_DestroyWindow(window_);
	SDL_Quit();
}

void Host::showError(const std::string &title, const std::string &msg) {
	fprintf(stderr, "%s: %s\n", title.c_str(), msg.c_str());
	SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, title.c_str(), msg.c_str(), window_);
}

void Host::attachAudio(CdAudio *cd, Midi *midi) {
	if (audioDev_)
		SDL_LockAudioDevice(audioDev_);
	cd_ = cd;
	midi_ = midi;
	if (audioDev_)
		SDL_UnlockAudioDevice(audioDev_);
}

void Host::toggleFullscreen() {
	fullscreen_ = !fullscreen_;
	SDL_SetWindowFullscreen(window_, fullscreen_ ? SDL_WINDOW_FULLSCREEN_DESKTOP : 0);
	if (settingsMenu_) { // keep the choice; back to the window size of the settings
		settingsMenu_->settings.fullscreen = fullscreen_;
		applySettings(settingsMenu_->settings);
		if (saveSettings_)
			saveSettings_(settingsMenu_->settings);
	}
}

Host::~Host() = default;

void Host::enableSettingsMenu(std::unique_ptr<SettingsMenu> menu, std::function<void(const Settings &)> save) {
	settingsMenu_ = std::move(menu);
	saveSettings_ = std::move(save);
}

void Host::pauseAudio(bool p) {
	if (audioDev_)
		SDL_LockAudioDevice(audioDev_);
	audioPaused_ = p;
	if (audioDev_)
		SDL_UnlockAudioDevice(audioDev_);
}

// window, picture and music as in s (the settings menu changed them)
void Host::applySettings(const Settings &s) {
	if (!settingsMenu_)
		return;
	if (s.fullscreen != fullscreen_) {
		fullscreen_ = s.fullscreen;
		SDL_SetWindowFullscreen(window_, fullscreen_ ? SDL_WINDOW_FULLSCREEN_DESKTOP : 0);
	}
	// only for another size: the player may have resized the window
	bool strip = s.strip != opt_.strip;
	opt_.strip = s.strip;
	opt_.spots = s.spots;
	if (!fullscreen_ && (s.scale != windowScale_ || strip)) {
		windowScale_ = s.scale;
		int n = launcher::fitScale(s.scale, s.strip);
		SDL_RestoreWindow(window_);
		SDL_SetWindowSize(window_, 640 * n, pictureHeight() * n);
		SDL_SetWindowPosition(window_, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
	}
	FilterSpec fs;
	parseFilter(s.filter, fs);
	bool video = s.scale != opt_.scale || fs.linear != opt_.filter.linear || fs.xbr != opt_.filter.xbr ||
	             fs.crt != opt_.filter.crt || (s.sprites > 0) != opt_.hiresSprites ||
	             (s.sprites > 1) != opt_.hiresSoft || opt_.smooth;
	if (video) {
		opt_.scale = s.scale;
		opt_.filter = fs;
		opt_.smooth = false;
		opt_.hiresSprites = s.sprites > 0;
		opt_.hiresSoft = s.sprites > 1;
		configureVideo();
	}
	if (audioDev_)
		SDL_LockAudioDevice(audioDev_);
	opt_.musicVolume = s.music ? 100 : 0;
	if (audioDev_)
		SDL_UnlockAudioDevice(audioDev_);
}

// F10: the settings over the game, which stands still meanwhile (no time
// passes for it, sound paused)
void Host::runSettingsMenu(Machine &m) {
	if (!settingsMenu_)
		return;
	settingsMenu_->open(playingAt_ && SDL_GetTicks() - playingAt_ < 1000);
	uint32_t t0 = SDL_GetTicks();
	pauseAudio(true);
	SDL_ShowCursor(SDL_ENABLE);
	// the menu is drawn at the window's resolution, not in 640 x 480
	SDL_RenderSetLogicalSize(renderer_, 0, 0);
	SDL_Texture *overlay = nullptr;
	int ow = 0, oh = 0;
	float mouseScale = 1;
	bool redraw = true;
	for (bool done = false; !done;) {
		if (redraw) {
			updateTexture();
			int w, h, ww, wh;
			SDL_GetRendererOutputSize(renderer_, &w, &h);
			SDL_GetWindowSize(window_, &ww, &wh);
			mouseScale = ww > 0 ? (float)w / ww : 1;
			if (!overlay || w != ow || h != oh) {
				if (overlay)
					SDL_DestroyTexture(overlay);
				overlay = SDL_CreateTexture(renderer_, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, ow = w, oh = h);
				SDL_SetTextureBlendMode(overlay, SDL_BLENDMODE_BLEND);
			}
			SDL_UpdateTexture(overlay, nullptr, settingsMenu_->render(w, h).pixels().data(), w * 4);
			SDL_SetRenderDrawColor(renderer_, 0, 0, 0, 255);
			SDL_RenderClear(renderer_);
			float ph = (float)pictureHeight(), k = std::min(w / 640.0f, h / ph);
			SDL_FRect game{(w - 640 * k) / 2, (h - ph * k) / 2, 640 * k, ph * k};
			drawPicture(&game);
			SDL_RenderCopy(renderer_, overlay, nullptr, nullptr);
			SDL_RenderPresent(renderer_);
			redraw = false;
		}
		SDL_Event e;
		if (!SDL_WaitEventTimeout(&e, 250))
			continue;
		do {
			if (e.type == SDL_QUIT) {
				quitRequested = true;
				done = true;
				break;
			}
			if (e.type == SDL_WINDOWEVENT) {
				redraw = true;
				continue;
			}
			if (e.type == SDL_KEYDOWN && e.key.repeat && e.key.keysym.sym == SDLK_F10)
				continue;
			switch (settingsMenu_->handle(e, mouseScale)) {
			case SettingsMenu::CLOSE: done = true; break;
			case SettingsMenu::SAVE_QUIT:
				saveQuitUntil_ = SDL_GetTicks() + 5000;
				done = true;
				break;
			case SettingsMenu::QUIT:
				quitRequested = true;
				done = true;
				break;
			case SettingsMenu::CHANGED:
				applySettings(settingsMenu_->settings);
				if (saveSettings_)
					saveSettings_(settingsMenu_->settings);
				redraw = true;
				break;
			case SettingsMenu::REDRAW: redraw = true; break;
			case SettingsMenu::NONE: break;
			}
		} while (!done && SDL_PollEvent(&e));
	}
	SDL_DestroyTexture(overlay);
	SDL_RenderSetLogicalSize(renderer_, 640, pictureHeight());
	SDL_ShowCursor(SDL_DISABLE);
	// the game's mouse where the system cursor was
	int x, y;
	SDL_GetMouseState(&x, &y);
	float lx, ly;
	SDL_RenderWindowToLogical(renderer_, x, y, &lx, &ly);
	m.mouseMotion(std::clamp((int)lx, 0, 639), std::clamp((int)ly, 0, pictureHeight() - 1));
	SDL_FlushEvents(SDL_KEYDOWN, SDL_MOUSEWHEEL);
	// what the game holds down but was released in the meantime
	static_assert(SDL_NUM_SCANCODES == 512, "sentKeys_");
	const Uint8 *keys = SDL_GetKeyboardState(nullptr);
	for (int k = 0; k < SDL_NUM_SCANCODES; k++)
		if (sentKeys_[k] && !keys[k]) {
			sentKeys_[k] = false;
			m.keyEvent(xtScancode((SDL_Scancode)k), false, 0);
		}
	Uint32 buttons = SDL_GetMouseState(nullptr, nullptr);
	const int BUTTON[] = {SDL_BUTTON_LEFT, SDL_BUTTON_RIGHT, SDL_BUTTON_MIDDLE};
	for (int b = 0; b < 3; b++)
		if (sentButtons_[b] && !(buttons & SDL_BUTTON(BUTTON[b]))) {
			sentButtons_[b] = false;
			m.mouseButton(b, false);
		}
	m.pausedUs += (uint64_t)(SDL_GetTicks() - t0) * 1000;
	pauseAudio(false);
	// the picture without the menu
	SDL_RenderClear(renderer_);
	drawPicture();
	SDL_RenderPresent(renderer_);
}

// the game's picture in the window, with or without the strip below it
void Host::drawPicture(const SDL_FRect *dst) {
	int w = 0, h = 0;
	SDL_QueryTexture(texture_, nullptr, nullptr, &w, &h);
	SDL_Rect src{0, 0, w, h * pictureHeight() / 480};
	SDL_RenderCopyF(renderer_, texture_, &src, dst);
}

void Host::present(const uint8_t *vram, const uint8_t dac[256][3], bool blank) {
	uint32_t pal[256];
	for (int i = 0; i < 256; i++) {
		uint32_t r = dac[i][0], g = dac[i][1], b = dac[i][2];
		r = (r << 2) | (r >> 4);
		g = (g << 2) | (g >> 4);
		b = (b << 2) | (b >> 4);
		pal[i] = 0xFF000000u | (r << 16) | (g << 8) | b;
	}
	if (blank) {
		std::fill(pixels_.begin(), pixels_.end(), 0xFF000000u);
	} else {
		for (int i = 0; i < 640 * 480; i++)
			pixels_[i] = pal[vram[i]];
	}
	if (hires_) {
		// the picture as presented: later filtering (a screenshot) must not
		// mix it with a newer screen or sprite list
		memcpy(pal_, pal, sizeof pal_);
		if (blank) {
			vram_ = nullptr;
		} else {
			vramCopy_.assign(vram, vram + 640 * 480);
			vram_ = vramCopy_.data();
		}
		hires::latch();
	}
	if (!shotDir.empty() && shotIntervalMs > 0 && nowMs() - lastShotMs_ >= (uint32_t)shotIntervalMs) {
		lastShotMs_ = nowMs();
		char name[64];
		snprintf(name, sizeof(name), "/shot%04d.bmp", shotCount_++);
		saveShot(shotDir + name);
	}
	if (!opt_.strip) // else a filter would mix the strip into the last line
		for (int y = 400; y < 408; y++)
			std::copy_n(&pixels_[399 * 640], 640, &pixels_[(size_t)y * 640]);
	// with a virtual clock the machine may run faster than real time: show
	// at most 60 frames per real second instead of blocking on vsync
	if (clockMs) {
		uint32_t real = SDL_GetTicks();
		if (real - lastRealPresent_ < 16)
			return;
		lastRealPresent_ = real;
	}
	updateTexture();
	SDL_SetRenderDrawColor(renderer_, 0, 0, 0, 255);
	SDL_RenderClear(renderer_);
	drawPicture();
	drawSpots();
	drawNotice();
	SDL_RenderPresent(renderer_);
}

// F6 image filter, F7 sprites, F8 window size, F11 fullscreen, F12 clickable places: changed at
// once, saved, and named for a moment at the top of the picture
bool Host::hotkey(int key, bool shift) {
	if (!settingsMenu_)
		return false;
	std::string t = settingsMenu_->hotkey(key, shift);
	if (t.empty())
		return false;
	applySettings(settingsMenu_->settings);
	if (saveSettings_)
		saveSettings_(settingsMenu_->settings);
	showNotice(t, 1500);
	return true;
}

void Host::showNotice(const std::string &text, uint32_t ms) {
	notice_ = text;
	noticeUntil_ = SDL_GetTicks() + ms;
	noticeDirty_ = true;
}

void Host::showSpots(SpotScene &&scene) {
	spotScene_ = std::move(scene);
	spotsAt_ = std::max(1u, SDL_GetTicks());
}

void Host::drawSpots() {
	if (!wantSpots() || !spotsAt_ || SDL_GetTicks() - spotsAt_ > 300)
		return;
	if (!spotTex_) {
		SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "linear"); // also with sharp pixels
		spotTex_ = SDL_CreateTexture(renderer_, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, SpotLayer::W,
		                             SpotLayer::H);
		if (!spotTex_)
			return;
		SDL_SetTextureBlendMode(spotTex_, SDL_BLENDMODE_BLEND);
		spotDrawn_.top = -1; // not drawn yet
	}
	if (!(spotDrawn_ == spotScene_)) {
		SDL_UpdateTexture(spotTex_, nullptr, spotLayer_.render(spotScene_).data(), SpotLayer::W * 4);
		spotDrawn_ = spotScene_;
	}
	SDL_Rect dst{0, 0, SpotLayer::W, SpotLayer::H};
	SDL_RenderCopy(renderer_, spotTex_, nullptr, &dst);
}

bool Host::playing() {
	playingAt_ = std::max(1u, SDL_GetTicks());
	return saveQuitUntil_ != 0;
}

void Host::saved(bool ok) {
	if (!saveQuitUntil_)
		return; // F2
	saveQuitUntil_ = 0;
	if (ok)
		quitRequested = true;
	else
		showNotice("Speichern fehlgeschlagen, das Spiel läuft weiter", 4000);
}

void Host::drawNotice() {
	if (notice_.empty())
		return;
	if (SDL_TICKS_PASSED(SDL_GetTicks(), noticeUntil_)) {
		notice_.clear();
		return;
	}
	// at the resolution of the game's picture in the window
	int w, h;
	SDL_GetRendererOutputSize(renderer_, &w, &h);
	float k = std::min(w / 640.0f, h / (float)pictureHeight());
	w = std::max(320, (int)(640 * k));
	h = std::max(200, (int)(pictureHeight() * k));
	int tw = 0, th = 0;
	if (noticeTex_)
		SDL_QueryTexture(noticeTex_, nullptr, nullptr, &tw, &th);
	if (tw != w || th != h) {
		if (noticeTex_)
			SDL_DestroyTexture(noticeTex_);
		noticeTex_ = SDL_CreateTexture(renderer_, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, w, h);
		if (!noticeTex_)
			return;
		SDL_SetTextureBlendMode(noticeTex_, SDL_BLENDMODE_BLEND);
		noticeDirty_ = true;
	}
	if (noticeDirty_) {
		SDL_UpdateTexture(noticeTex_, nullptr, settingsMenu_->renderNotice(notice_, w, h).pixels().data(), w * 4);
		noticeDirty_ = false;
	}
	SDL_RenderCopy(renderer_, noticeTex_, nullptr, nullptr);
}

// filter pixels_ into filtered_ (only if the picture changed)
void Host::runFilter() {
	if (filterValid_ && filteredSrc_ == pixels_)
		return;
	uint64_t t0 = SDL_GetPerformanceCounter();
	if (hires_ && vram_ && hires::any()) {
		// the frame without the scaled sprites, scaled; then the sprites
		hiresBase_ = pixels_;
		hires::prepare(vram_, pal_, hiresBase_.data());
		filter_->run(hiresBase_.data(), filtered_.data(),
		             [this](uint32_t *out) { hires::composite(pal_, out, filter_->factor()); });
	} else {
		filter_->run(pixels_.data(), filtered_.data());
	}
	double ms = (double)(SDL_GetPerformanceCounter() - t0) * 1000.0 / (double)SDL_GetPerformanceFrequency();
	filteredSrc_ = pixels_;
	filterValid_ = true;
	if (filterStats_) {
		filterMsSum_ += ms;
		filterMsMax_ = std::max(filterMsMax_, ms);
		if (++filterFrames_ == 100)
			printFilterStats();
	}
}

void Host::printFilterStats() {
	if (filterFrames_ > 0)
		fprintf(stderr, "[filter] %dx: %.2f ms/frame average, %.2f ms max (%d filtered, %d presented)\n",
		        filter_->factor(), filterMsSum_ / filterFrames_, filterMsMax_, filterFrames_, presentFrames_);
	filterMsSum_ = filterMsMax_ = 0;
	filterFrames_ = presentFrames_ = 0;
}

void Host::updateTexture() {
	if (!filter_) {
		SDL_UpdateTexture(texture_, nullptr, pixels_.data(), 640 * 4);
		return;
	}
	presentFrames_++;
	if (filterValid_ && filteredSrc_ == pixels_)
		return; // texture already holds this picture
	runFilter();
	SDL_UpdateTexture(texture_, nullptr, filtered_.data(), filter_->outWidth() * 4);
}

void Host::presentText(const uint8_t *textMem) {
	(void)textMem;
	vram_ = nullptr;
	std::fill(pixels_.begin(), pixels_.end(), 0xFF000000u);
	updateTexture();
	SDL_RenderClear(renderer_);
	drawPicture();
	SDL_RenderPresent(renderer_);
}

uint32_t Host::nowMs() const {
	return clockMs ? clockMs() : SDL_GetTicks();
}

void Host::sleepMicros(uint32_t us) {
	SDL_Delay(std::max<uint32_t>(1, us / 1000));
}

void Host::warpMouse(int x, int y) {
	int wx, wy;
	SDL_RenderLogicalToWindow(renderer_, (float)x, (float)y, &wx, &wy);
	SDL_WarpMouseInWindow(window_, wx, wy);
}

// SDL scancode -> PC/XT scancode set 1 (0x80 flag = extended E0 key)
static uint8_t xtScancode(SDL_Scancode sc) {
	switch (sc) {
	case SDL_SCANCODE_ESCAPE: return 0x01;
	case SDL_SCANCODE_1: return 0x02;
	case SDL_SCANCODE_2: return 0x03;
	case SDL_SCANCODE_3: return 0x04;
	case SDL_SCANCODE_4: return 0x05;
	case SDL_SCANCODE_5: return 0x06;
	case SDL_SCANCODE_6: return 0x07;
	case SDL_SCANCODE_7: return 0x08;
	case SDL_SCANCODE_8: return 0x09;
	case SDL_SCANCODE_9: return 0x0A;
	case SDL_SCANCODE_0: return 0x0B;
	case SDL_SCANCODE_MINUS: return 0x0C;
	case SDL_SCANCODE_EQUALS: return 0x0D;
	case SDL_SCANCODE_BACKSPACE: return 0x0E;
	case SDL_SCANCODE_TAB: return 0x0F;
	case SDL_SCANCODE_Q: return 0x10;
	case SDL_SCANCODE_W: return 0x11;
	case SDL_SCANCODE_E: return 0x12;
	case SDL_SCANCODE_R: return 0x13;
	case SDL_SCANCODE_T: return 0x14;
	case SDL_SCANCODE_Y: return 0x15;
	case SDL_SCANCODE_U: return 0x16;
	case SDL_SCANCODE_I: return 0x17;
	case SDL_SCANCODE_O: return 0x18;
	case SDL_SCANCODE_P: return 0x19;
	case SDL_SCANCODE_LEFTBRACKET: return 0x1A;
	case SDL_SCANCODE_RIGHTBRACKET: return 0x1B;
	case SDL_SCANCODE_RETURN: return 0x1C;
	case SDL_SCANCODE_LCTRL: return 0x1D;
	case SDL_SCANCODE_A: return 0x1E;
	case SDL_SCANCODE_S: return 0x1F;
	case SDL_SCANCODE_D: return 0x20;
	case SDL_SCANCODE_F: return 0x21;
	case SDL_SCANCODE_G: return 0x22;
	case SDL_SCANCODE_H: return 0x23;
	case SDL_SCANCODE_J: return 0x24;
	case SDL_SCANCODE_K: return 0x25;
	case SDL_SCANCODE_L: return 0x26;
	case SDL_SCANCODE_SEMICOLON: return 0x27;
	case SDL_SCANCODE_APOSTROPHE: return 0x28;
	case SDL_SCANCODE_GRAVE: return 0x29;
	case SDL_SCANCODE_LSHIFT: return 0x2A;
	case SDL_SCANCODE_BACKSLASH: return 0x2B;
	case SDL_SCANCODE_Z: return 0x2C;
	case SDL_SCANCODE_X: return 0x2D;
	case SDL_SCANCODE_C: return 0x2E;
	case SDL_SCANCODE_V: return 0x2F;
	case SDL_SCANCODE_B: return 0x30;
	case SDL_SCANCODE_N: return 0x31;
	case SDL_SCANCODE_M: return 0x32;
	case SDL_SCANCODE_COMMA: return 0x33;
	case SDL_SCANCODE_PERIOD: return 0x34;
	case SDL_SCANCODE_SLASH: return 0x35;
	case SDL_SCANCODE_RSHIFT: return 0x36;
	case SDL_SCANCODE_KP_MULTIPLY: return 0x37;
	case SDL_SCANCODE_LALT: return 0x38;
	case SDL_SCANCODE_SPACE: return 0x39;
	case SDL_SCANCODE_CAPSLOCK: return 0x3A;
	case SDL_SCANCODE_F1: return 0x3B;
	case SDL_SCANCODE_F2: return 0x3C;
	case SDL_SCANCODE_F3: return 0x3D;
	case SDL_SCANCODE_F4: return 0x3E;
	case SDL_SCANCODE_F5: return 0x3F;
	case SDL_SCANCODE_F6: return 0x40;
	case SDL_SCANCODE_F7: return 0x41;
	case SDL_SCANCODE_F8: return 0x42;
	case SDL_SCANCODE_F9: return 0x43;
	case SDL_SCANCODE_F10: return 0x44;
	case SDL_SCANCODE_NUMLOCKCLEAR: return 0x45;
	case SDL_SCANCODE_SCROLLLOCK: return 0x46;
	case SDL_SCANCODE_KP_7: return 0x47;
	case SDL_SCANCODE_KP_8: return 0x48;
	case SDL_SCANCODE_KP_9: return 0x49;
	case SDL_SCANCODE_KP_MINUS: return 0x4A;
	case SDL_SCANCODE_KP_4: return 0x4B;
	case SDL_SCANCODE_KP_5: return 0x4C;
	case SDL_SCANCODE_KP_6: return 0x4D;
	case SDL_SCANCODE_KP_PLUS: return 0x4E;
	case SDL_SCANCODE_KP_1: return 0x4F;
	case SDL_SCANCODE_KP_2: return 0x50;
	case SDL_SCANCODE_KP_3: return 0x51;
	case SDL_SCANCODE_KP_0: return 0x52;
	case SDL_SCANCODE_KP_PERIOD: return 0x53;
	case SDL_SCANCODE_NONUSBACKSLASH: return 0x56;
	case SDL_SCANCODE_F11: return 0x57;
	case SDL_SCANCODE_F12: return 0x58;
	case SDL_SCANCODE_KP_ENTER: return 0x80 | 0x1C;
	case SDL_SCANCODE_RCTRL: return 0x80 | 0x1D;
	case SDL_SCANCODE_RALT: return 0x80 | 0x38;
	case SDL_SCANCODE_HOME: return 0x80 | 0x47;
	case SDL_SCANCODE_UP: return 0x80 | 0x48;
	case SDL_SCANCODE_PAGEUP: return 0x80 | 0x49;
	case SDL_SCANCODE_LEFT: return 0x80 | 0x4B;
	case SDL_SCANCODE_RIGHT: return 0x80 | 0x4D;
	case SDL_SCANCODE_END: return 0x80 | 0x4F;
	case SDL_SCANCODE_DOWN: return 0x80 | 0x50;
	case SDL_SCANCODE_PAGEDOWN: return 0x80 | 0x51;
	case SDL_SCANCODE_INSERT: return 0x80 | 0x52;
	case SDL_SCANCODE_DELETE: return 0x80 | 0x53;
	default: return 0;
	}
}

static uint8_t asciiFor(const SDL_Keysym &k) {
	SDL_Keycode c = k.sym;
	bool shift = (k.mod & KMOD_SHIFT) != 0;
	if (c >= 'a' && c <= 'z')
		return (uint8_t)(shift ? c - 32 : c);
	if (c >= ' ' && c < 127)
		return (uint8_t)c;
	switch (c) {
	case SDLK_RETURN: return 13;
	case SDLK_BACKSPACE: return 8;
	case SDLK_ESCAPE: return 27;
	case SDLK_TAB: return 9;
	default: return 0;
	}
}

void Host::saveShot(const std::string &path) {
	if (filter_ && shotFiltered_) { // HWSAGA_SHOT_FILTERED: the filtered picture
		runFilter();
		SDL_Surface *surf = SDL_CreateRGBSurfaceWithFormatFrom(filtered_.data(), filter_->outWidth(),
		                                                       filter_->outHeight(), 32, filter_->outWidth() * 4,
		                                                       SDL_PIXELFORMAT_ARGB8888);
		if (surf) {
			SDL_SaveBMP(surf, path.c_str());
			SDL_FreeSurface(surf);
		}
		return;
	}
	SDL_Surface *surf = SDL_CreateRGBSurfaceWithFormatFrom(pixels_.data(), 640, 480, 32, 640 * 4,
	                                                       SDL_PIXELFORMAT_ARGB8888);
	if (surf) {
		SDL_SaveBMP(surf, path.c_str());
		SDL_FreeSurface(surf);
	}
}

// Script lines: "<ms> move X Y", "<ms> click X Y [button]", "<ms> key SCANCODE [ASCII]",
// "<ms> shot NAME", "<ms> quit"; times are relative to program start.
void Host::loadInputScript(const std::string &path) {
	std::ifstream in(fsu::path(path));
	std::string line;
	while (std::getline(in, line)) {
		std::istringstream ls(line);
		ScriptEvent e;
		if (!(ls >> e.ms >> e.kind))
			continue;
		if (e.kind == "shot") {
			ls >> inputScript;
			e.a = (int)script_.size();
		}
		std::string a, b, c;
		ls >> a >> b >> c;
		e.a = a.empty() ? 0 : (int)strtol(a.c_str(), nullptr, 0);
		e.b = b.empty() ? 0 : (int)strtol(b.c_str(), nullptr, 0);
		e.c = c.empty() ? 0 : (int)strtol(c.c_str(), nullptr, 0);
		script_.push_back(e);
		if (e.kind == "shot")
			script_.back().kind = "shot:" + inputScript;
	}
	inputScript.clear();
	startMs_ = 0;
}

void Host::runScript(Machine &m) {
	uint32_t now = nowMs() - startMs_;
	while (scriptPos_ < script_.size() && script_[scriptPos_].ms <= now) {
		const ScriptEvent &e = script_[scriptPos_++];
		if (e.kind == "move") {
			m.mouseMotion(e.a, e.b);
		} else if (e.kind == "click") {
			m.mouseMotion(e.a, e.b);
			m.mouseButton(e.c, true);
			script_.insert(script_.begin() + scriptPos_, ScriptEvent{e.ms + 80, "release", e.a, e.b, e.c});
		} else if (e.kind == "down") {
			m.mouseMotion(e.a, e.b);
			m.mouseButton(e.c, true);
		} else if (e.kind == "up") {
			m.mouseMotion(e.a, e.b);
			m.mouseButton(e.c, false);
		} else if (e.kind == "release") {
			m.mouseButton(e.c, false);
		} else if (e.kind == "key") {
			m.keyEvent((uint8_t)e.a, true, (uint16_t)(e.a << 8 | (e.b & 0xFF))); // key SCANCODE [ASCII]
			script_.insert(script_.begin() + scriptPos_, ScriptEvent{e.ms + 80, "keyup", e.a, 0, 0});
		} else if (e.kind == "keyup") {
			m.keyEvent((uint8_t)e.a, false, 0);
		} else if (e.kind.rfind("shot:", 0) == 0) {
			saveShot(shotDir + "/" + e.kind.substr(5) + ".bmp");
		} else if (e.kind == "poke") {
			// poke SEG OFF VALUE (NE segment number, offset, byte)
			if (e.a > 0 && e.a < 64)
				m.write8(m.selBase(m.segSel[e.a]) + (uint32_t)e.b, (uint8_t)e.c);
		} else if (e.kind == "action") {
			// action VERB OBJ1 [OBJ2]: as if the verb had been chosen in the
			// verb menu (g_verb, g_object1/2, g_actionPending); tests only
			uint32_t ds = m.selBase(m.segSel[26]);
			m.write16(ds + 0xFB66, (uint16_t)e.a);
			m.write16(ds + 0xFB68, (uint16_t)e.b);
			m.write16(ds + 0xFB6A, (uint16_t)e.c);
			m.write8(ds + 0xFBBC, 1);
		} else if (e.kind == "peek") {
			// peek SEG OFF COUNT: print bytes to stderr (NE segment number)
			if (e.a > 0 && e.a < 64) {
				fprintf(stderr, "[peek %d:%04X]", e.a, e.b);
				for (int i = 0; i < (e.c ? e.c : 1); i++)
					fprintf(stderr, " %02X", m.read8(m.selBase(m.segSel[e.a]) + (uint32_t)(e.b + i)));
				fprintf(stderr, "\n");
			}
		} else if (e.kind == "quit") {
			quitRequested = true;
		}
	}
}

void Host::pollEvents(Machine &m) {
	if (!script_.empty())
		runScript(m);
	if (saveQuitUntil_ && SDL_TICKS_PASSED(SDL_GetTicks(), saveQuitUntil_)) {
		saveQuitUntil_ = 0;
		showNotice("Speichern geht hier gerade nicht", 4000);
	}
	SDL_Event e;
	while (SDL_PollEvent(&e)) {
		switch (e.type) {
		case SDL_QUIT:
			quitRequested = true;
			break;
		case SDL_KEYDOWN:
		case SDL_KEYUP: {
			const SDL_Keysym &k = e.key.keysym;
			if (e.type == SDL_KEYDOWN && k.sym == SDLK_RETURN && (k.mod & KMOD_ALT)) {
				if (!hotkey(SDLK_F11, false)) // with the notice where there are settings
					toggleFullscreen();
				break;
			}
			if (k.sym == SDLK_F10 && settingsMenu_) { // the settings, not for the game
				if (e.type == SDL_KEYDOWN && !e.key.repeat)
					runSettingsMenu(m);
				break;
			}
			if (settingsMenu_ && k.sym == SDLK_F12) {
				if (e.type == SDL_KEYUP) {
					if (spotsHeld_ && e.key.timestamp - spotsHeldAt_ < 400)
						hotkey(SDLK_F12, false);
					spotsHeld_ = false;
				} else if (!e.key.repeat) {
					spotsHeld_ = true;
					spotsHeldAt_ = e.key.timestamp;
				}
				break;
			}
			if (settingsMenu_ && (k.sym == SDLK_F6 || k.sym == SDLK_F7 || k.sym == SDLK_F8 || k.sym == SDLK_F11)) {
				if (e.type == SDL_KEYDOWN && !e.key.repeat)
					hotkey(k.sym, (k.mod & KMOD_SHIFT) != 0);
				break;
			}
			if (e.key.repeat)
				break;
			uint8_t sc = xtScancode(k.scancode);
			if (!sc)
				break;
			uint16_t bios = (uint16_t)(((sc & 0x7F) << 8) | asciiFor(k));
			sentKeys_[k.scancode] = e.type == SDL_KEYDOWN;
			m.keyEvent(sc, e.type == SDL_KEYDOWN, bios);
			break;
		}
		case SDL_MOUSEMOTION:
			m.mouseMotion(std::clamp(e.motion.x, 0, 639), std::clamp(e.motion.y, 0, pictureHeight() - 1));
			break;
		case SDL_MOUSEBUTTONDOWN:
		case SDL_MOUSEBUTTONUP: {
			int b = e.button.button == SDL_BUTTON_LEFT ? 0 : e.button.button == SDL_BUTTON_RIGHT ? 1 : 2;
			m.mouseMotion(std::clamp(e.button.x, 0, 639), std::clamp(e.button.y, 0, pictureHeight() - 1));
			sentButtons_[b] = e.type == SDL_MOUSEBUTTONDOWN;
			m.mouseButton(b, e.type == SDL_MOUSEBUTTONDOWN);
			break;
		}
		default:
			break;
		}
	}
	// released while the settings were open
	if (spotsHeld_ && !SDL_GetKeyboardState(nullptr)[SDL_SCANCODE_F12])
		spotsHeld_ = false;
}

// ------------------------------------------------------------------ audio

void Host::playPcm(const uint8_t *data, int len, uint32_t rate) {
	if (audioDev_)
		SDL_LockAudioDevice(audioDev_);
	pcm_.assign(data, data + len);
	pcmPos_ = 0;
	pcmStep_ = ((uint64_t)rate << 16) / OUT_RATE;
	pcmPaused_ = false;
	if (audioDev_)
		SDL_UnlockAudioDevice(audioDev_);
}

void Host::stopPcm() {
	if (audioDev_)
		SDL_LockAudioDevice(audioDev_);
	pcm_.clear();
	pcmPos_ = 0;
	if (audioDev_)
		SDL_UnlockAudioDevice(audioDev_);
}

void Host::pausePcm(bool p) {
	if (audioDev_)
		SDL_LockAudioDevice(audioDev_);
	pcmPaused_ = p;
	if (audioDev_)
		SDL_UnlockAudioDevice(audioDev_);
}

void Host::audioCallback(void *user, uint8_t *stream, int len) {
	auto *h = static_cast<Host *>(user);
	auto *out = reinterpret_cast<int16_t *>(stream);
	int frames = len / 4;
	memset(stream, 0, (size_t)len);
	h->mix(out, frames);
}

void Host::mix(int16_t *out, int frames) {
	if (audioPaused_)
		return;
	if (cd_)
		cd_->render(out, frames, opt_.cdVolume * 256 / 100, opt_.musicVolume > 0);
	if (midi_)
		midi_->render(out, frames, opt_.musicVolume); // also AdLib
	if (!pcm_.empty() && !pcmPaused_) {
		size_t n = pcm_.size();
		for (int i = 0; i < frames; i++) {
			size_t idx = (size_t)(pcmPos_ >> 16);
			if (idx >= n) {
				pcm_.clear();
				break;
			}
			int s = ((int)pcm_[idx] - 128) * 256 * opt_.sfxVolume / 100;
			int l = out[i * 2] + s, r = out[i * 2 + 1] + s;
			out[i * 2] = (int16_t)std::clamp(l, -32768, 32767);
			out[i * 2 + 1] = (int16_t)std::clamp(r, -32768, 32767);
			pcmPos_ += pcmStep_;
		}
	}
}

// A SoundFont 2 (.sf2) sample player: the game's General MIDI music with
// instruments from a SoundFont file. Own implementation after the SoundFont
// 2.01 specification: presets, instruments and their zones with the
// generators, looped samples with linear interpolation, volume and
// modulation envelopes, both LFOs, a resonant low-pass filter, the default
// modulators (velocity, volume, expression, pan, pitch bend, modulation
// wheel, reverb send) and a small reverb.
#pragma once

#include <memory>
#include <string>

#include "midi.h"

// reads the SoundFont at `path` (UTF-8); nullptr and `error` if it is none
std::unique_ptr<Synth> createSf2Synth(const std::string &path, int outRate, std::string &error);

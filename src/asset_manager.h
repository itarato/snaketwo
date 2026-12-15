#pragma once

#include <memory>
#include <unordered_map>

#include "raylib.h"

enum class AssetSound {
  Blip,
  Snup,
  Bang,
  Pew,
};

struct AssetManager {
  AssetManager() = default;
  AssetManager(const AssetManager &) = delete;
  AssetManager &operator=(const AssetManager &) = delete;

  void init() {
    sounds[AssetSound::Blip] = LoadSound("assets/sound/blip.wav");
    SetSoundVolume(sounds[AssetSound::Blip], 0.8f);

    sounds[AssetSound::Snup] = LoadSound("assets/sound/snup.wav");
    SetSoundVolume(sounds[AssetSound::Snup], 0.3f);

    sounds[AssetSound::Bang] = LoadSound("assets/sound/bang.wav");
    SetSoundVolume(sounds[AssetSound::Bang], 0.8f);

    sounds[AssetSound::Pew] = LoadSound("assets/sound/pew.wav");
    SetSoundVolume(sounds[AssetSound::Pew], 0.8f);
  }

  void deinit() {
    for (auto &[_, sound] : sounds) UnloadSound(sound);
  }

  void play_sound(AssetSound id) {
    if (!sound_on) return;

    PlaySound(sounds[id]);
  }

  void toggle_sound() {
    sound_on = !sound_on;
  }

  private:
  std::unordered_map<AssetSound, Sound> sounds{};
  bool sound_on{true};
};

inline AssetManager asset_manager{};

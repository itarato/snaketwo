#pragma once

#include <memory>
#include <unordered_map>

#include "raylib.h"

enum class AssetSound {
  Blip,
  Snup,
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
  }

  void deinit() {
    for (auto &[_, sound] : sounds) UnloadSound(sound);
  }

  void play_sound(AssetSound id) {
    PlaySound(sounds[id]);
  }

  private:
  std::unordered_map<AssetSound, Sound> sounds{};
};

inline AssetManager asset_manager{};

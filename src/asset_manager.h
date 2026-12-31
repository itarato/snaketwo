#pragma once

#include <unordered_map>

#include "raylib.h"

enum class AssetSound {
  IncreasePickup,
  Snup,
  Bang,
  Pew,
  DecreasePickup,
  AmmoPickup,
  Muit,
  Explosion,
  NoAmmo,
  Victory,
  Respawn,
};

enum class AssetImage {
  Plus,
  Minus,
  Ammo,
  Head,
  HeadDead,
  Portal,
  Move,
  Obstacle,
  SideArrow,
  SnakeResultSuccess,
  SnakeResultFailure,
  SnakeResultDeath,
  Ghost,
  IconScore,
  IconAmmo,
  IconLength,
};

struct AssetManager {
  AssetManager() = default;
  AssetManager(const AssetManager &) = delete;
  AssetManager &operator=(const AssetManager &) = delete;

  void init();
  void deinit();
  void play_sound(AssetSound id);
  void toggle_sound();
  const Texture2D &image(AssetImage id) const;
  Font &font(int size);

  private:
  std::unordered_map<AssetSound, Sound> sounds{};
  std::unordered_map<AssetImage, Texture2D> images{};
  std::unordered_map<int, Font> fonts{};
  bool sound_on{true};
};

inline AssetManager asset_manager{};

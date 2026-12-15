#include "asset_manager.h"

void AssetManager::init() {
  // SOUND //////////////////////////////////////////////////////////////////

  sounds[AssetSound::Blip] = LoadSound("assets/sound/blip.wav");
  SetSoundVolume(sounds[AssetSound::Blip], 0.8f);

  sounds[AssetSound::Snup] = LoadSound("assets/sound/snup.wav");
  SetSoundVolume(sounds[AssetSound::Snup], 0.3f);

  sounds[AssetSound::Bang] = LoadSound("assets/sound/bang.wav");
  SetSoundVolume(sounds[AssetSound::Bang], 0.8f);

  sounds[AssetSound::Pew] = LoadSound("assets/sound/pew.wav");
  SetSoundVolume(sounds[AssetSound::Pew], 0.8f);

  // IMAGE //////////////////////////////////////////////////////////////////

  images[AssetImage::Ammo] = LoadTexture("assets/images/ammo.png");
  images[AssetImage::Plus] = LoadTexture("assets/images/plus.png");
  images[AssetImage::Minus] = LoadTexture("assets/images/minus.png");
  images[AssetImage::Head] = LoadTexture("assets/images/head.png");
}

void AssetManager::deinit() {
  for (auto &[_, sound] : sounds) UnloadSound(sound);
  for (auto &[_, texture] : images) UnloadTexture(texture);
}

void AssetManager::play_sound(AssetSound id) {
  if (!sound_on) return;

  PlaySound(sounds[id]);
}

void AssetManager::toggle_sound() {
  sound_on = !sound_on;
}

const Texture2D &AssetManager::image(AssetImage id) const {
  return images.at(id);
}

#include "asset_manager.h"

void AssetManager::init() {
  // SOUND //////////////////////////////////////////////////////////////////

  sounds[AssetSound::IncreasePickup] = LoadSound("assets/sound/blip.wav");
  SetSoundVolume(sounds[AssetSound::IncreasePickup], 0.8f);

  sounds[AssetSound::Snup] = LoadSound("assets/sound/snup.wav");
  SetSoundVolume(sounds[AssetSound::Snup], 0.2f);

  sounds[AssetSound::Bang] = LoadSound("assets/sound/bang.wav");
  SetSoundVolume(sounds[AssetSound::Bang], 0.8f);

  sounds[AssetSound::Pew] = LoadSound("assets/sound/pew.wav");
  SetSoundVolume(sounds[AssetSound::Pew], 0.8f);

  sounds[AssetSound::DecreasePickup] = LoadSound("assets/sound/zupp.wav");
  SetSoundVolume(sounds[AssetSound::DecreasePickup], 0.8f);

  sounds[AssetSound::AmmoPickup] = LoadSound("assets/sound/pimbum.wav");
  SetSoundVolume(sounds[AssetSound::AmmoPickup], 0.8f);

  sounds[AssetSound::Muit] = LoadSound("assets/sound/muit.wav");
  SetSoundVolume(sounds[AssetSound::Muit], 0.8f);

  sounds[AssetSound::Explosion] = LoadSound("assets/sound/explosion.wav");
  SetSoundVolume(sounds[AssetSound::Explosion], 0.8f);

  sounds[AssetSound::NoAmmo] = LoadSound("assets/sound/no_ammo.wav");
  SetSoundVolume(sounds[AssetSound::NoAmmo], 0.8f);

  sounds[AssetSound::Victory] = LoadSound("assets/sound/victory.wav");
  SetSoundVolume(sounds[AssetSound::Victory], 0.8f);

  sounds[AssetSound::Respawn] = LoadSound("assets/sound/respawn.wav");
  SetSoundVolume(sounds[AssetSound::Respawn], 0.8f);

  // IMAGE //////////////////////////////////////////////////////////////////

  images[AssetImage::Ammo] = LoadTexture("assets/images/ammo.png");
  images[AssetImage::Plus] = LoadTexture("assets/images/plus.png");
  images[AssetImage::Minus] = LoadTexture("assets/images/minus.png");
  images[AssetImage::Head] = LoadTexture("assets/images/head.png");
  images[AssetImage::HeadDead] = LoadTexture("assets/images/head_dead.png");
  images[AssetImage::Portal] = LoadTexture("assets/images/portal.png");
  images[AssetImage::Move] = LoadTexture("assets/images/move.png");
  images[AssetImage::Obstacle] = LoadTexture("assets/images/obstacle.png");
  images[AssetImage::SideArrow] = LoadTexture("assets/images/side_arrow.png");
  images[AssetImage::SnakeResultSuccess] = LoadTexture("assets/images/result_success.png");
  images[AssetImage::SnakeResultFailure] = LoadTexture("assets/images/result_failure.png");
  images[AssetImage::SnakeResultDeath] = LoadTexture("assets/images/result_death.png");
  images[AssetImage::Ghost] = LoadTexture("assets/images/ghost.png");
  images[AssetImage::IconScore] = LoadTexture("assets/images/icon_score.png");
  images[AssetImage::IconAmmo] = LoadTexture("assets/images/icon_ammo.png");
  images[AssetImage::IconLength] = LoadTexture("assets/images/icon_length.png");

  // FONT /////////////////////////////////////////////////////////////////////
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

Font &AssetManager::font(int size) {
  if (!fonts.contains(size)) {
    fonts[size] = LoadFontEx("assets/font/font.ttf", size, 0, 0);
  }

  return fonts.at(size);
}

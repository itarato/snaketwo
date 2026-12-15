#include "fog_of_war.h"

#include "snake.h"

void FogOfWar::update(GameContext &ctx) {
  int tile_count = size.x * size.y;

  if (fade_repeater.update_and_check()) {
    for (int i = 0; i < tile_count; i++) {
      tiles[i] >>= 1;
    }
  }

  VectorInt2 snake_pos = ctx.snake.head();
  int snake_dir = ctx.snake.get_dir();
  snake_pos.x += DIR_OFFSETS[snake_dir][0] * rad;
  snake_pos.y += DIR_OFFSETS[snake_dir][1] * rad;

  for (int i = snake_pos.y - rad; i <= snake_pos.y + rad; i++) {
    if (i < 0 || i >= size.y) continue;

    for (int j = snake_pos.x - rad; j <= snake_pos.x + rad; j++) {
      if (j < 0 || j >= size.x) continue;

      int index = i * size.x + j;
      tiles[index] = 255;
    }
  }

  BeginTextureMode(texture);
  ClearBackground(BLANK);

  for (int y = 0; y < size.y; y++) {
    for (int x = 0; x < size.x; x++) {
      float alpha{1.f - static_cast<float>(tiles[(size.y - 1 - y) * size.x + x]) / 255.f};
      DrawRectangle(x * pixel_size, y * pixel_size, pixel_size, pixel_size, Fade(BLACK, alpha));
    }
  }

  EndTextureMode();
}

void FogOfWar::draw(const GameContext &ctx) const {
  DrawTextureEx(texture.texture, Vector2{}, 0.f, static_cast<float>(ctx.setup.unit_size) / static_cast<float>(pixel_size), WHITE);
}

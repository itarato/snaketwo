#include "fog_of_war.h"

#include "map.h"
#include "snake.h"

void FogOfWar::deinit() {
  UnloadRenderTexture(texture);
}

void FogOfWar::update(GameContext &ctx) {
  int tile_count = size.x * size.y;

  if (fade_repeater.update_and_check()) {
    for (int i = 0; i < tile_count; i++) {
      tiles[i] >>= 1;
    }
  }

  for (const auto &[_, snake] : ctx.snakes) {
    VectorInt2 snake_coord = snake.head();
    VectorInt2 light_coord = snake_coord;
    int snake_dir = snake.get_dir();
    light_coord.x += DIR_OFFSETS[snake_dir][0] * rad;
    light_coord.y += DIR_OFFSETS[snake_dir][1] * rad;

    reveal_at(light_coord);

    for (const auto &portal : ctx.map.get_portals()) {
      if (portal.get_lhs().square_distance(snake_coord) <= rad) reveal_at(portal.get_rhs());
      if (portal.get_rhs().square_distance(snake_coord) <= rad) reveal_at(portal.get_lhs());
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

void FogOfWar::reveal_at(VectorInt2 coord) {
  for (int i = coord.y - rad; i <= coord.y + rad; i++) {
    if (i < 0 || i >= size.y) continue;

    for (int j = coord.x - rad; j <= coord.x + rad; j++) {
      if (j < 0 || j >= size.x) continue;

      int index = i * size.x + j;
      tiles[index] = 255;
    }
  }
}

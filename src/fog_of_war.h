#pragma once

#include <vector>

#include "game_context.h"
#include "raylib.h"
#include "snake.h"
#include "util.h"

struct FogOfWar {
  FogOfWar() {
    texture = LoadRenderTexture(1, 1);
  }

  FogOfWar(const FogOfWar &) = delete;
  FogOfWar &operator=(const FogOfWar &) = delete;

  void deinit();

  void reset(int pixel_size, VectorInt2 size, int rad) {
    int tile_count = size.x * size.y;

    this->pixel_size = pixel_size;
    this->size = size;
    this->rad = rad;

    UnloadRenderTexture(texture);

    texture = LoadRenderTexture(size.x * pixel_size, size.y * pixel_size);
    SetTextureFilter(texture.texture, TEXTURE_FILTER_BILINEAR);

    tiles.resize(tile_count);
    for (int i = 0; i < tile_count; i++) {
      tiles[i] = 0;
    }

    BeginTextureMode(texture);
    ClearBackground(BLACK);
    EndTextureMode();
  }

  void update(GameContext &ctx);
  void draw(const GameContext &ctx) const;

  private:
  int pixel_size;
  VectorInt2 size;
  RenderTexture2D texture;
  std::vector<unsigned char> tiles{};
  int rad;
  Repeater fade_repeater{2.0};

  void reveal_at(VectorInt2 coord);
};

#pragma once

#include <cstdlib>
#include <memory>
#include <unordered_map>
#include <vector>

#include "game_context.h"
#include "game_setup.h"
#include "mod.h"
#include "raylib.h"
#include "util.h"

constexpr float MAP_BORDER_WIDTH{4.f};

struct Map {
  Camera2D camera{};

  Map() {
    background_texture = LoadRenderTexture(1, 1);
  };

  void reset(GameSetup const &game_setup) {
    camera.zoom = 1.0;
    camera.rotation = 0.0;
    camera.target = {0.0, 0.0};
    camera.offset = {MAP_BORDER_WIDTH, MAP_BORDER_WIDTH};

    food.clear();
    obstacles.clear();

    reload_background(game_setup);
  }

  void update(GameContext &ctx, std::vector<std::shared_ptr<Mod>> &interactions) {
    for (auto &interaction : interactions) {
      interaction->visit_map(ctx);
    }
  }

  void draw(GameSetup const &game_setup) const {
    BeginMode2D(camera);

    DrawTexture(background_texture.texture, 0, 0, Fade(WHITE, 0.1f));

    DrawRectangleLinesEx(Rectangle{-MAP_BORDER_WIDTH, -MAP_BORDER_WIDTH, static_cast<float>(unit_width) * game_setup.unit_size + (MAP_BORDER_WIDTH * 2.f), static_cast<float>(unit_height) * game_setup.unit_size + (MAP_BORDER_WIDTH * 2.f)}, MAP_BORDER_WIDTH, BLACK);

    for (const auto &[coord, value] : food) {
      DrawRectangleRec({static_cast<float>(coord.x) * game_setup.unit_size, static_cast<float>(coord.y) * game_setup.unit_size, static_cast<float>(game_setup.unit_size), static_cast<float>(game_setup.unit_size)}, ORANGE);
      DrawText(TextFormat("%d", value), coord.x * game_setup.unit_size + 2, coord.y * game_setup.unit_size + 2, 10, WHITE);
    }

    for (const auto &[coord, _] : obstacles) {
      DrawRectangleRec({static_cast<float>(coord.x) * game_setup.unit_size, static_cast<float>(coord.y) * game_setup.unit_size, static_cast<float>(game_setup.unit_size), static_cast<float>(game_setup.unit_size)}, BLACK);
    }

    EndMode2D();
  }

  constexpr int get_unit_width() const {
    return unit_width;
  }

  constexpr int get_unit_height() const {
    return unit_height;
  }

  void add_random_food(GameContext &ctx, int value) {
    for (int _ = 0; _ < RAND_FINDER_MAX_TRY; _++) {
      VectorInt2 coord{rand() % unit_width, rand() % unit_height};

      // Check availability;
      if (food.contains(coord)) continue;
      if (obstacles.contains(coord)) continue;

      food.emplace(coord, value);

      break;
    }
  }

  void add_random_obstacle(GameContext &ctx) {
    for (int _ = 0; _ < RAND_FINDER_MAX_TRY; _++) {
      VectorInt2 coord{rand() % unit_width, rand() % unit_height};

      // Check availability;
      if (food.contains(coord)) continue;
      if (obstacles.contains(coord)) continue;

      obstacles.emplace(coord, 0 /* placeholder for obstacle objects */);

      break;
    }
  }

  int food_count() const {
    return food.size();
  }

  bool has_food(VectorInt2 coord) const {
    return food.contains(coord);
  }

  int consume_food(VectorInt2 coord) {
    int food_value = food.at(coord);
    food.extract(coord);

    return food_value;
  }

  void reload_background(GameSetup const &game_setup) {
    UnloadRenderTexture(background_texture);
    background_texture = LoadRenderTexture(unit_width * game_setup.unit_size, unit_height * game_setup.unit_size);

    BeginTextureMode(background_texture);

    for (int i = 0; i <= unit_width; i++) {
      DrawLineEx({static_cast<float>(game_setup.unit_size) * i, 0.f}, {static_cast<float>(game_setup.unit_size) * i, static_cast<float>(unit_height) * game_setup.unit_size}, 2.0, GRAY);
    }
    for (int i = 0; i <= unit_height; i++) {
      DrawLineEx({0.f, static_cast<float>(game_setup.unit_size) * i}, {static_cast<float>(unit_width) * game_setup.unit_size, static_cast<float>(game_setup.unit_size) * i}, 2.0, GRAY);
    }

    EndTextureMode();
  }

  bool is_coord_steppable(int x, int y) const {
    if (x < 0) return false;
    if (x >= unit_width) return false;
    if (y < 0) return false;
    if (y >= unit_height) return false;
    if (obstacles.contains({x, y})) return false;

    return true;
  }

  private:
  int unit_width{32};
  int unit_height{32};
  std::unordered_map<VectorInt2, int> food{};
  std::unordered_map<VectorInt2, int> obstacles{};
  RenderTexture2D background_texture{};
};

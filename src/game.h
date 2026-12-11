#pragma once

#include "game_context.h"
#include "game_setup.h"
#include "map.h"
#include "mod.h"
#include "mods/food_mod.h"
#include "mods/obstacle_mod.h"
#include "snake.h"

constexpr int TOOLBAR_HEIGHT{36};
constexpr int TOOLBAR_PADDING{8};

struct Game {
  Game() = default;

  Game(const Game &) = delete;
  Game &operator=(const Game &) = delete;

  void reset() {
    map.reset(setup);
    snake.reset(map);
    setup.reset();

    interactions.clear();
    interactions.push_back(std::make_shared<FoodMod>());
    interactions.push_back(std::make_shared<ObstacleMod>());

    SetWindowSize(map_width(), map_height() + TOOLBAR_HEIGHT);

    snake.camera.offset.x = MAP_BORDER_WIDTH;
    snake.camera.offset.y = MAP_BORDER_WIDTH;

    score = 0;
    paused = false;
  }

  void update() {
    if (IsKeyPressed(KEY_R)) reset();
    if (IsKeyPressed(KEY_P)) paused = !paused;

    if (paused) return;

    GameContext ctx{map, snake};

    for (auto &interaction : interactions) {
      interaction->update(ctx);
    }

    map.update(ctx);
    snake.update(ctx);

    auto &events = bus.get_events();
    while (!events.empty()) {
      auto event = std::move(events.front());
      events.pop_front();

      if (event.kind == EventKind::SnakeConsumeFood) {
        score += event.data_int;
      } else if (event.kind == EventKind::SnakeDied) {
        reset();
      } else {
        TraceLog(LOG_ERROR, "Unrecognized event");
      }
    }
  }

  void draw() const {
    map.draw(setup);
    snake.draw(setup);

    draw_toolbar();
  }

  private:
  Map map{};
  Snake snake{};
  GameSetup setup{};
  int score;
  bool paused;
  std::vector<std::shared_ptr<Mod>> interactions{};

  void draw_toolbar() const {
    DrawRectangleRec({0, static_cast<float>(GetScreenHeight()) - TOOLBAR_HEIGHT, static_cast<float>(GetScreenWidth()), TOOLBAR_HEIGHT}, BLACK);
    DrawText(TextFormat("SCORE: %d", score), MAP_BORDER_WIDTH + TOOLBAR_PADDING, map_height() + TOOLBAR_PADDING, 20, RAYWHITE);
  }

  constexpr int map_width() const {
    return map.get_unit_width() * setup.unit_size + MAP_BORDER_WIDTH * 2;
  }

  constexpr int map_height() const {
    return map.get_unit_height() * setup.unit_size + MAP_BORDER_WIDTH * 2;
  }
};

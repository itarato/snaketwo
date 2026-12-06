#pragma once

#include "game_setup.h"
#include "map.h"
#include "snake.h"

struct Game {
  Game() = default;

  Game(const Game &) = delete;
  Game &operator=(const Game &) = delete;

  void reset() {
    map.reset();
    snake.reset(map);
    setup.reset();
  }

  void update() {
    map.update();
    snake.update(map);

    setup.camera.offset.x = (GetScreenWidth() - inner_width()) / 2.0;
    setup.camera.offset.y = (GetScreenHeight() - inner_height()) / 2.0;

    if (map.food_count() == 0) {
      map.add_random_food();
    }
  }

  void draw() const {
    BeginMode2D(setup.camera);

    map.draw(setup);
    snake.draw(setup);

    EndMode2D();
  }

  private:
  Map map{};
  Snake snake{};
  GameSetup setup{};

  constexpr int inner_width() const {
    return map.get_unit_width() * setup.unit_size;
  }

  constexpr int inner_height() const {
    return map.get_unit_height() * setup.unit_size;
  }
};

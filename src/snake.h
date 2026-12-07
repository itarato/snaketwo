#pragma once

#include <deque>

#include "game_setup.h"
#include "map.h"
#include "util.h"

constexpr int DIR_NORTH{0};
constexpr int DIR_EAST{1};
constexpr int DIR_SOUTH{2};
constexpr int DIR_WEST{3};

constexpr int DIR_OFFSETS[4][2] = {{0, -1}, {1, 0}, {0, 1}, {-1, 0}};

struct Snake {
  void reset(Map &map) {
    body.clear();

    for (int i = 0; i < length; i++) {
      body.emplace_back(map.get_unit_width() / 2, map.get_unit_width() / 2 + i);
    }
  }

  void update(Map &map) {
    if (move_repeater.update_and_check()) {
      body.emplace_front(body.front().x + DIR_OFFSETS[direction][0], body.front().y + DIR_OFFSETS[direction][1]);

      if (grow_length == 0) {
        body.pop_back();
      } else {
        grow_length--;
      }
    }

    if (IsKeyPressed(KEY_UP)) direction = DIR_NORTH;
    if (IsKeyPressed(KEY_RIGHT)) direction = DIR_EAST;
    if (IsKeyPressed(KEY_DOWN)) direction = DIR_SOUTH;
    if (IsKeyPressed(KEY_LEFT)) direction = DIR_WEST;

    if (map.has_food(body.front())) {
      int food_value = map.consume_food(body.front());
      grow_length += food_value;
    }
  }

  void draw(GameSetup const &game_setup) const {
    for (auto const &unit : body) {
      DrawRectangleRec({static_cast<float>(unit.x) * game_setup.unit_size, static_cast<float>(unit.y) * game_setup.unit_size, static_cast<float>(game_setup.unit_size), static_cast<float>(game_setup.unit_size)}, BEIGE);
      DrawRectangleLinesEx({static_cast<float>(unit.x) * game_setup.unit_size, static_cast<float>(unit.y) * game_setup.unit_size, static_cast<float>(game_setup.unit_size), static_cast<float>(game_setup.unit_size)}, 2.f, DARKBROWN);
    }
  }

  private:
  int length{1};
  int direction{DIR_NORTH};
  std::deque<VectorInt2> body{};
  Repeater move_repeater{0.2};
  int grow_length{2};
};

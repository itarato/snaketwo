#pragma once

#include <deque>

#include "event_bus.h"
#include "game_setup.h"
#include "map.h"
#include "util.h"

constexpr int DIR_NORTH{0};
constexpr int DIR_EAST{1};
constexpr int DIR_SOUTH{2};
constexpr int DIR_WEST{3};

constexpr int DIRS[4] = {DIR_NORTH, DIR_EAST, DIR_SOUTH, DIR_WEST};
constexpr int DIR_KEYS[4] = {KEY_UP, KEY_RIGHT, KEY_DOWN, KEY_LEFT};

constexpr int DIR_OFFSETS[4][2] = {{0, -1}, {1, 0}, {0, 1}, {-1, 0}};

struct Snake {
  Camera2D camera{};

  void reset(Map &map) {
    camera.zoom = 1.0;
    camera.rotation = 0.0;
    camera.target = {0.0, 0.0};
    camera.offset = {0.0, 0.0};

    body.clear();

    body.emplace_back(map.get_unit_width() / 2, map.get_unit_width() / 2);
    // body.emplace_back(0, i);

    grow_length = 2;
    direction = DIR_NORTH;
  }

  void update(Map &map) {
    static float speed_boost{6.0};

    for (int i = 0; i < 4; i++) {
      if (IsKeyDown(DIR_KEYS[i]) && direction == DIRS[i] && booster_delay.is_timed_out()) {
        move_repeater.advance(GetFrameTime() * speed_boost);
      }
    }

    bool did_turn{false};

    for (int i = 0; i < 4; i++) {
      if (IsKeyPressed(DIR_KEYS[i]) && direction % 2 != DIRS[i] % 2) {
        direction = DIRS[i];
        did_turn = true;
        booster_delay.reset();
      }
    }

    if (move_repeater.update_and_check() || did_turn) {
      body.emplace_front(body.front().x + DIR_OFFSETS[direction][0], body.front().y + DIR_OFFSETS[direction][1]);

      if (grow_length == 0) {
        body.pop_back();
      } else {
        grow_length--;
      }

      if (did_turn) {
        move_repeater.restart();
      }
    }

    if (map.has_food(body.front())) {
      int food_value = map.consume_food(body.front());
      grow_length += food_value;

      bus.send(Event{.kind = EventKind::SnakeConsumeFood, .data_int = food_value});
    }
  }

  void draw(GameSetup const &game_setup) const {
    BeginMode2D(camera);

    for (auto const &unit : body) {
      DrawRectangleRec({static_cast<float>(unit.x) * game_setup.unit_size, static_cast<float>(unit.y) * game_setup.unit_size, static_cast<float>(game_setup.unit_size), static_cast<float>(game_setup.unit_size)}, DARKBLUE);
      DrawRectangleLinesEx({static_cast<float>(unit.x) * game_setup.unit_size, static_cast<float>(unit.y) * game_setup.unit_size, static_cast<float>(game_setup.unit_size), static_cast<float>(game_setup.unit_size)}, 2.f, SKYBLUE);
    }

    EndMode2D();
  }

  private:
  int direction;
  std::deque<VectorInt2> body{};
  int grow_length;
  Repeater move_repeater{0.2};
  Timeout booster_delay{0.3};
};

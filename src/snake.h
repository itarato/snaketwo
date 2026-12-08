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

constexpr int DIR_OFFSETS[4][2] = {{0, -1}, {1, 0}, {0, 1}, {-1, 0}};

struct Snake {
  Camera2D camera{};

  void reset(Map &map) {
    camera.zoom = 1.0;
    camera.rotation = 0.0;
    camera.target = {0.0, 0.0};
    camera.offset = {0.0, 0.0};

    body.clear();

    for (int i = 0; i < length; i++) {
      body.emplace_back(map.get_unit_width() / 2, map.get_unit_width() / 2 + i);
      // body.emplace_back(0, i);
    }
  }

  void update(Map &map) {
    static float speed_boost{6.0};
    if (IsKeyDown(KEY_UP) && direction == DIR_NORTH) {
      move_repeater.advance(GetFrameTime() * speed_boost);
    }
    if (IsKeyDown(KEY_RIGHT) && direction == DIR_EAST) {
      move_repeater.advance(GetFrameTime() * speed_boost);
    }
    if (IsKeyDown(KEY_DOWN) && direction == DIR_SOUTH) {
      move_repeater.advance(GetFrameTime() * speed_boost);
    }
    if (IsKeyDown(KEY_LEFT) && direction == DIR_WEST) {
      move_repeater.advance(GetFrameTime() * speed_boost);
    }

    bool did_turn{false};

    if (IsKeyPressed(KEY_UP) && direction % 2 != DIR_NORTH % 2) {
      direction = DIR_NORTH;
      did_turn = true;
    }
    if (IsKeyPressed(KEY_RIGHT) && direction % 2 != DIR_EAST % 2) {
      direction = DIR_EAST;
      did_turn = true;
    }
    if (IsKeyPressed(KEY_DOWN) && direction % 2 != DIR_SOUTH % 2) {
      direction = DIR_SOUTH;
      did_turn = true;
    }
    if (IsKeyPressed(KEY_LEFT) && direction % 2 != DIR_WEST % 2) {
      direction = DIR_WEST;
      did_turn = true;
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
      DrawRectangleRec({static_cast<float>(unit.x) * game_setup.unit_size, static_cast<float>(unit.y) * game_setup.unit_size, static_cast<float>(game_setup.unit_size), static_cast<float>(game_setup.unit_size)}, DARKBROWN);
      DrawRectangleLinesEx({static_cast<float>(unit.x) * game_setup.unit_size, static_cast<float>(unit.y) * game_setup.unit_size, static_cast<float>(game_setup.unit_size), static_cast<float>(game_setup.unit_size)}, 2.f, BEIGE);
    }

    EndMode2D();
  }

  private:
  int length{1};
  int direction{DIR_NORTH};
  std::deque<VectorInt2> body{};
  Repeater move_repeater{0.2};
  int grow_length{2};
};

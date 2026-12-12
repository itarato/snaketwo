#pragma once

#include <deque>

#include "event_bus.h"
#include "game_context.h"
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

  void update(GameContext &ctx) {
    update_moving(ctx);
    update_eating(ctx);
  }

  void draw(GameSetup const &game_setup) const {
    BeginMode2D(camera);

    Color color_border;
    Color color_fill;
    bool is_head{true};

    for (auto const &unit : body) {
      if (is_head) {
        color_border = PURPLE;
        color_fill = DARKPURPLE;
        is_head = false;
      } else {
        color_border = BLUE;
        color_fill = DARKBLUE;
      }

      DrawRectangleRounded({static_cast<float>(unit.x) * game_setup.unit_size, static_cast<float>(unit.y) * game_setup.unit_size, static_cast<float>(game_setup.unit_size), static_cast<float>(game_setup.unit_size)}, 0.5f, 4, color_fill);
      DrawRectangleRoundedLinesEx({static_cast<float>(unit.x) * game_setup.unit_size, static_cast<float>(unit.y) * game_setup.unit_size, static_cast<float>(game_setup.unit_size), static_cast<float>(game_setup.unit_size)}, 0.5f, 4, 2.f, color_border);
    }

    EndMode2D();
  }

  bool is_coord_on_body(VectorInt2 &coord) const {
    for (auto &unit : body) {
      if (unit == coord) {
        return true;
      }
    }
    return false;
  }

  private:
  int direction;
  std::deque<VectorInt2> body{};
  int grow_length;
  Repeater move_repeater{0.2};
  Timeout booster_delay{0.3};

  void update_moving(GameContext &ctx) {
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
      VectorInt2 new_coord = VectorInt2(body.front().x + DIR_OFFSETS[direction][0], body.front().y + DIR_OFFSETS[direction][1]);

      bool hit_something{false};
      if (!ctx.map.is_coord_steppable(new_coord)) {
        hit_something = true;
      } else {
        if (is_coord_on_body(new_coord)) {
          hit_something = true;
        }
      }

      if (hit_something) {
        bus.send(Event{.kind = EventKind::SnakeDied});
        return;
      }

      body.push_front(std::move(new_coord));

      if (grow_length == 0) {
        body.pop_back();
      } else {
        grow_length--;
      }

      if (did_turn) {
        move_repeater.restart();
      }
    }
  }

  void update_eating(GameContext &ctx) {
    if (ctx.map.has_food(body.front())) {
      int food_value = ctx.map.consume_food(body.front());
      grow_length += food_value;

      bus.send(Event{.kind = EventKind::SnakeConsumeFood, .data_int = food_value});
    }
  }
};

#pragma once

#include <deque>
#include <memory>

#include "control.h"
#include "raylib.h"
#include "util.h"

struct GameContext;
struct GameSetup;
struct Map;

constexpr int SNAKE_MAX_COUNT{22};
constexpr Color SNAKE_COLORS[SNAKE_MAX_COUNT] = {
        RED,
        BLUE,
        GREEN,
        YELLOW,
        ORANGE,
        PINK,
        MAROON,
        LIME,
        DARKPURPLE,
        DARKGREEN,
        GOLD,
        SKYBLUE,
        PURPLE,
        VIOLET,
        BEIGE,
        BROWN,
        DARKBLUE,
        DARKBROWN,
        BLACK,
        MAGENTA,
        DARKGRAY,
        GRAY,
};

enum class SnakeResult {
  Dead,
  Failed,
  Succeeded,
};

struct Snake {
  int id;
  int score;
  SnakeResult result{SnakeResult::Failed};

  Snake(int id, VectorInt2 start_coord, std::shared_ptr<Control> control) : id(id), start_coord(start_coord), control(control) {
    if (id >= SNAKE_MAX_COUNT) PANIC("Max snake count is %d", SNAKE_MAX_COUNT);
  }

  Snake(const Snake &) = delete;
  Snake &operator=(const Snake &) = delete;
  Snake(Snake &&) = default;
  Snake &operator=(Snake &&) = default;

  void reset(int init_length, int grow_length);
  void update(GameContext &ctx);
  void draw(const GameContext &ctx) const;
  bool is_coord_on_body(VectorInt2 &coord) const;
  bool is_coord_around_head(VectorInt2 &coord, int dist) const;
  constexpr int get_ammo() const { return ammo; }
  constexpr int get_dir() const { return dir; }
  VectorInt2 head() const;
  void mark_dead(const char *reason);
  size_t length() const { return body.size(); }
  void clear_state();
  constexpr bool is_dead() const { return result == SnakeResult::Dead; }
  void decrease(int value);

  private:
  VectorInt2 start_coord;
  int dir;
  std::deque<VectorInt2> body{};
  std::deque<VectorInt2> dead_body{};
  int grow_length;
  Repeater move_repeater{0.2};
  Timeout booster_delay{0.3};
  bool just_entered_portal{false};
  int ammo;
  std::shared_ptr<Control> control;

  void update__moving(GameContext &ctx);
  void update__eating(GameContext &ctx);
  void update__shooting(GameContext &ctx);
  void update__respawner_checks(GameContext &ctx);

  void respawn();
};

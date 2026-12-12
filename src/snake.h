#pragma once

#include <deque>

#include "raylib.h"
#include "util.h"

constexpr int DIR_NORTH{0};
constexpr int DIR_EAST{1};
constexpr int DIR_SOUTH{2};
constexpr int DIR_WEST{3};

constexpr int DIRS[4] = {DIR_NORTH, DIR_EAST, DIR_SOUTH, DIR_WEST};
constexpr int DIR_KEYS[4] = {KEY_UP, KEY_RIGHT, KEY_DOWN, KEY_LEFT};

constexpr int DIR_OFFSETS[4][2] = {{0, -1}, {1, 0}, {0, 1}, {-1, 0}};

struct GameContext;
struct GameSetup;
struct Map;

struct Snake {
  Camera2D camera{};

  void reset(Map &map);
  void update(GameContext &ctx);
  void draw(GameSetup const &game_setup) const;
  bool is_coord_on_body(VectorInt2 &coord) const;

  private:
  int direction;
  std::deque<VectorInt2> body{};
  int grow_length;
  Repeater move_repeater{0.2};
  Timeout booster_delay{0.3};
  bool just_entered_portal{false};

  void update_moving(GameContext &ctx);
  void update_eating(GameContext &ctx);
};

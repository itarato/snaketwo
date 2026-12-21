#pragma once

#include <deque>

#include "raylib.h"
#include "util.h"

struct GameContext;
struct GameSetup;
struct Map;

struct Snake {
  void reset(Map &map, int init_length);
  void update(GameContext &ctx);
  void draw(const GameContext &ctx) const;
  bool is_coord_on_body(VectorInt2 &coord) const;
  constexpr int get_ammo() const { return ammo; }
  constexpr int get_dir() const { return dir; }
  VectorInt2 head() const;
  void mark_dead(const char *reason);
  constexpr size_t length() const { return body.size(); }
  constexpr size_t predicted_length() const { return body.size() + grow_length; }
  void clear_state();

  private:
  int dir;
  std::deque<VectorInt2> body{};
  int grow_length;
  Repeater move_repeater{0.2};
  Timeout booster_delay{0.3};
  bool just_entered_portal{false};
  int ammo;

  void update_moving(GameContext &ctx);
  void update_eating(GameContext &ctx);
  void update_shooting(GameContext &ctx);
};

#pragma once

#include "raylib.h"

enum class Key {
  Up,
  Down,
  Left,
  Right,
  Shoot,
};

constexpr int CONTROL_KEY_MAP[2][5] = {{KEY_UP, KEY_DOWN, KEY_LEFT, KEY_RIGHT, KEY_SPACE}, {KEY_W, KEY_S, KEY_A, KEY_D, KEY_LEFT_SHIFT}};
constexpr Key DIR_KEYS[4] = {Key::Up, Key::Right, Key::Down, Key::Left};

struct Control {
  Control(int id) : id(id) {}

  bool is_key_pressed(Key key) const;
  bool is_key_down(Key key) const;

  private:
  int id;
};

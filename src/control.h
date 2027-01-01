#pragma once

#include <deque>

#include "game_context.h"
#include "raylib.h"
#include "util.h"

enum class Key {
  Up,
  Right,
  Down,
  Left,
  Shoot,
};

constexpr Key DIR_KEYS[4] = {Key::Up, Key::Right, Key::Down, Key::Left};

constexpr const int CONTROL_KEYBOARD_SETUP_COUNT{2};
constexpr const int CONTROL_KEY_MAP[CONTROL_KEYBOARD_SETUP_COUNT][5] = {{KEY_UP, KEY_RIGHT, KEY_DOWN, KEY_LEFT, KEY_SPACE}, {KEY_W, KEY_D, KEY_S, KEY_A, KEY_LEFT_SHIFT}};
constexpr const int CONTROL_GAMEPAD_BUTTON_MAP[5] = {GAMEPAD_BUTTON_LEFT_FACE_UP, GAMEPAD_BUTTON_LEFT_FACE_DOWN, GAMEPAD_BUTTON_LEFT_FACE_LEFT, GAMEPAD_BUTTON_LEFT_FACE_RIGHT, GAMEPAD_BUTTON_RIGHT_FACE_DOWN};
constexpr const char *CONTROL_SHOOT_KEY_NAMES[2]{"SPACE", "LEFT-SHIFT"};
constexpr const Key CONTROL_KEY_DIRS[4]{Key::Up, Key::Right, Key::Down, Key::Left};

constexpr float AXIS_PRESS_THRESHOLD{0.75f};

struct Control {
  Control(int id) : id(id) {}
  ~Control() = default;

  virtual bool is_key_pressed(Key key) = 0;
  virtual bool is_key_down(Key key) = 0;

  protected:
  int id;
};

struct KeyboardControl : Control {
  KeyboardControl(int id) : Control(id) {
    if (id >= 2) PANIC("Invalid keyboard setup ID %d", id);
  }

  bool is_key_pressed(Key key) override;
  bool is_key_down(Key key) override;
};

struct GamepadControl : Control {
  GamepadControl(int id) : Control(id) {
    if (!IsGamepadAvailable(id)) PANIC("Gamepad %d is not available", id);
  }

  bool is_key_pressed(Key key) override;
  bool is_key_down(Key key) override;
};

struct BotControl : Control {
  BotControl(int id) : Control(id) {}

  bool is_key_pressed(Key key) override;
  bool is_key_down(Key key) override;

  void update(const GameContext &ctx, int snake_id);

  private:
  std::deque<Key> key_press_queue{};
  Timeout action_gap_timeout{0.2};

  bool strategy__target_hunt(const GameContext &ctx, const Snake &snake, VectorInt2 target);
  bool strategy__avoid_obstacles(const GameContext &ctx, const Snake &snake);
};

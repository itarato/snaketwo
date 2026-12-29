#include "control.h"

#include "raylib.h"

bool KeyboardControl::is_key_pressed(Key key) const {
  return IsKeyPressed(CONTROL_KEY_MAP[id][static_cast<int>(key)]);
}

bool KeyboardControl::is_key_down(Key key) const {
  return IsKeyDown(CONTROL_KEY_MAP[id][static_cast<int>(key)]);
}

bool GamepadControl::is_key_pressed(Key key) const {
  return IsGamepadButtonPressed(id, CONTROL_GAMEPAD_BUTTON_MAP[static_cast<int>(key)]);
}

bool GamepadControl::is_key_down(Key key) const {
  return IsGamepadButtonDown(id, CONTROL_GAMEPAD_BUTTON_MAP[static_cast<int>(key)]);
}

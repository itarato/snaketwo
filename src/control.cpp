#include "control.h"

#include "raylib.h"

bool Control::is_key_pressed(Key key) const {
  switch (id) {
    case 0:
      if (IsKeyPressed(CONTROL_KEY_MAP[0][static_cast<int>(key)])) return true;
      break;
    case 1:
      if (IsKeyPressed(CONTROL_KEY_MAP[1][static_cast<int>(key)])) return true;
      break;
    default:
      // Noop.
      break;
  }

  return false;
}

bool Control::is_key_down(Key key) const {
  switch (id) {
    case 0:
      if (IsKeyDown(CONTROL_KEY_MAP[0][static_cast<int>(key)])) return true;
      break;
    case 1:
      if (IsKeyDown(CONTROL_KEY_MAP[1][static_cast<int>(key)])) return true;
      break;
    default:
      // Noop.
      break;
  }

  return false;
}

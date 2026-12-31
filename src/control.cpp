#include "control.h"

#include "raylib.h"
#include "snake.h"
#include "util.h"

bool KeyboardControl::is_key_pressed(Key key) {
  return IsKeyPressed(CONTROL_KEY_MAP[id][static_cast<int>(key)]);
}

bool KeyboardControl::is_key_down(Key key) {
  return IsKeyDown(CONTROL_KEY_MAP[id][static_cast<int>(key)]);
}

bool GamepadControl::is_key_pressed(Key key) {
  return IsGamepadButtonPressed(id, CONTROL_GAMEPAD_BUTTON_MAP[static_cast<int>(key)]);
}

bool GamepadControl::is_key_down(Key key) {
  return IsGamepadButtonDown(id, CONTROL_GAMEPAD_BUTTON_MAP[static_cast<int>(key)]);
}

bool BotControl::is_key_pressed(Key key) {
  for (auto it = key_press_queue.begin(); it != key_press_queue.end();) {
    if (*it == key) {
      it = key_press_queue.erase(it);
      return true;
    } else {
      it++;
    }
  }

  return false;
}

bool BotControl::is_key_down(Key key) {
  return false;
}

void BotControl::update(const GameContext &ctx, int snake_id) {
  const auto &snake = ctx.snakes.at(snake_id);

  int len = freeway_length(ctx, snake.head(), snake.get_dir());
  if (len <= 2) {
    int lhs_dir = (snake.get_dir() + 3) % 4;
    int rhs_dir = (snake.get_dir() + 1) % 4;
    int lhs_len = freeway_length(ctx, snake.head(), lhs_dir);
    int rhs_len = freeway_length(ctx, snake.head(), rhs_dir);

    if (lhs_len >= rhs_len && lhs_len > 0) {
      key_press_queue.push_back(CONTROL_KEY_DIRS[lhs_dir]);
    } else if (rhs_len >= lhs_len && rhs_len > 0) {
      key_press_queue.push_back(CONTROL_KEY_DIRS[rhs_dir]);
    }
  }
}

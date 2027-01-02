#include "control.h"

#include "map.h"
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

// UTILITY ////////////////////////////////////////////////////////////////////

VectorInt2 get_closest_increaser(const GameContext &ctx, VectorInt2 coord) {
  int min_dist = std::numeric_limits<int>::max();
  VectorInt2 closest_coord{-1, -1};

  for (const auto &[elem_coord, consumable] : ctx.map.consumables) {
    int dist = elem_coord.square_distance(coord);
    if (dist < min_dist) {
      closest_coord = elem_coord;
      min_dist = dist;
    }
  }

  return closest_coord;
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
  if (!action_gap_timeout.is_timed_out()) return;

  const auto &snake = ctx.snakes.at(snake_id);
  const VectorInt2 snake_coord = snake.head();

  /**

  Bugs:
  - something about the avoid strategy makes it collide to itself

  Ideas:
  - have a break between ops - otherwise it will move very fast.

   */

  if (strategy__avoid_obstacles(ctx, snake)) {
    action_gap_timeout.reset();
    return;
  }

  if (snake.is_dead()) {
    if (!ctx.map.respawners.empty()) {
      VectorInt2 respawner_coord = ctx.map.respawners.front().coord;
      if (strategy__target_hunt(ctx, snake, respawner_coord)) {
        action_gap_timeout.reset();
        return;
      }
    }
  } else {
    VectorInt2 food_coord = get_closest_increaser(ctx, snake_coord);
    if (strategy__target_hunt(ctx, snake, food_coord)) {
      action_gap_timeout.reset();
      return;
    }
  }
}

bool BotControl::strategy__target_hunt(const GameContext &ctx, const Snake &snake, VectorInt2 target) {
  const int snake_dir = snake.get_dir();
  const VectorInt2 snake_coord = snake.head();

  if (snake_dir % 2 == 0) {// V-move
    bool need_move{false};
    if (snake_coord.y < target.y) {// // Snake is above - should go down.
      need_move = snake_dir == DIR_NORTH;
    } else if (snake_coord.y > target.y) {// Snake is below - should go up.
      need_move = snake_dir == DIR_SOUTH;
    } else {// Snake is at the same row.
      need_move = true;
    }

    if (need_move) {
      Key new_key = snake_coord.x < target.x ? Key::Right : Key::Left;
      int new_dir = snake_coord.x < target.x ? DIR_EAST : DIR_WEST;
      if (!snake.is_dead() && freeway_length(ctx, snake_coord, new_dir) <= 1) return false;

      key_press_queue.push_back(new_key);
      return true;
    }
  } else {// H-move
    bool need_move{false};
    if (snake_coord.x < target.x) {// // Snake is left - should go right.
      need_move = snake_dir == DIR_WEST;
    } else if (snake_coord.x > target.x) {// Snake is right - should go left.
      need_move = snake_dir == DIR_EAST;
    } else {// Snake is at the same row.
      need_move = true;
    }

    if (need_move) {
      Key new_key = snake_coord.y < target.y ? Key::Down : Key::Up;
      int new_dir = snake_coord.y < target.y ? DIR_SOUTH : DIR_NORTH;
      if (!snake.is_dead() && freeway_length(ctx, snake_coord, new_dir) <= 1) return false;

      key_press_queue.push_back(new_key);
      return true;
    }
  }

  return false;
}

bool BotControl::strategy__avoid_obstacles(const GameContext &ctx, const Snake &snake) {
  int len = freeway_length(ctx, snake.head(), snake.get_dir());
  if (len <= 1) {
    int lhs_dir = (snake.get_dir() + 3) % 4;
    int rhs_dir = (snake.get_dir() + 1) % 4;
    int lhs_len = freeway_length(ctx, snake.head(), lhs_dir);
    int rhs_len = freeway_length(ctx, snake.head(), rhs_dir);

    if (lhs_len >= rhs_len && lhs_len > 0) {
      key_press_queue.push_back(CONTROL_KEY_DIRS[lhs_dir]);
      return true;
    } else if (rhs_len >= lhs_len && rhs_len > 0) {
      key_press_queue.push_back(CONTROL_KEY_DIRS[rhs_dir]);
      return true;
    }
  }

  return false;
}

#pragma once

#include <utility>
#include <vector>

#include "game_context.h"
#include "map.h"
#include "pushbox.h"
#include "util.h"

void pushbox_handler_update(GameContext &ctx) {
  VectorInt2 coord{ctx.snake.head()};
  int dir{ctx.snake.get_dir()};

  std::vector<std::pair<PushBox *, VectorInt2>> destinations{};

  while (true) {
    PushBox *p_pushbox{nullptr};

    for (auto &pushbox : ctx.map.pushboxes) {
      if (pushbox.box_coord == coord) {
        p_pushbox = &pushbox;
        break;
      }
    }

    if (p_pushbox == nullptr) break;

    VectorInt2 next_coord{coord.x + DIR_OFFSETS[dir][0], coord.y + DIR_OFFSETS[dir][1]};

    if (!ctx.map.is_coord_steppable(next_coord)) {
      ctx.snake.mark_dead("squashed a box");
      return;
    }

    destinations.emplace_back(p_pushbox, next_coord);
    coord = next_coord;
  }

  // Execute movement.
  for (auto &dest : destinations) dest.first->box_coord = dest.second;
}

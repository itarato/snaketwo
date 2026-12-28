#pragma once

#include <utility>
#include <vector>

#include "game_context.h"
#include "map.h"
#include "pushbox.h"
#include "snake.h"
#include "util.h"

void pushbox_handler_update(GameContext &ctx) {
  std::vector<std::pair<PushBox *, VectorInt2>> destinations{};

  for (auto &[_, snake] : ctx.snakes) {
    VectorInt2 coord{snake.head()};
    int dir{snake.get_dir()};

    while (true) {
      PushBox *p_pushbox{nullptr};

      // Find pushbox at current location.
      for (auto &pushbox : ctx.map.pushboxes) {
        if (pushbox.box_coord == coord && !pushbox.is_solved()) {
          p_pushbox = &pushbox;
          break;
        }
      }

      // No pushbox.
      if (p_pushbox == nullptr) break;

      VectorInt2 next_coord{coord.x + DIR_OFFSETS[dir][0], coord.y + DIR_OFFSETS[dir][1]};

      // Check portals.
      for (const auto &portal : ctx.map.portals) {
        if (portal.get_lhs() == next_coord) {
          next_coord = portal.get_rhs();
        } else if (portal.get_rhs() == next_coord) {
          next_coord = portal.get_lhs();
        }
      }

      // Box squash check.
      if (!ctx.map.is_coord_steppable(next_coord)) {
        snake.mark_dead("squashed a box");
        return;
      }

      // Record the push move.
      destinations.emplace_back(p_pushbox, next_coord);
      coord = next_coord;
    }
  }

  // Execute push movements.
  for (auto &dest : destinations) dest.first->box_coord = dest.second;
}

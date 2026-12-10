#pragma once

#include "../map.h"
#include "../mod.h"
#include "../util.h"

struct ObstacleMod : Mod {
  void visit_map(GameContext &ctx) {
    if (repeater.update_and_check()) {
      ctx.map.add_random_obstacle(ctx);
    }
  }

  private:
  Repeater repeater{1.0};
};

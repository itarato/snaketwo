#pragma once

#include "../map.h"
#include "../mod.h"
#include "../util.h"

struct ObstacleMod : Mod {
  void visit_map(Map *map) {
    if (repeater.update_and_check()) {
      map->add_random_obstacle();
    }
  }

  private:
  Repeater repeater{1.0};
};

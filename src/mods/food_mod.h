#pragma once

#include <cstdlib>

#include "../map.h"
#include "../mod.h"

struct FoodMod : Mod {
  FoodMod() = default;

  void visit_map(Map *map) {
    if (map->food_count() == 0) {
      map->add_random_food(rand() % 8 + 1);
    }
  }
};

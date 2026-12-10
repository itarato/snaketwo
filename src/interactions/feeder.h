#pragma once

#include <cstdlib>

#include "../interaction.h"
#include "../map.h"

struct Feeder : Interaction {
  Feeder() = default;

  void visit_map(Map *map) {
    if (map->food_count() == 0) {
      map->add_random_food(rand() % 8 + 1);
    }
  }
};

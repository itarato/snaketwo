#pragma once

#include "interaction.h"
#include "map.h"

struct Feeder : Interaction {
  Feeder() = default;

  void visit_map(Map *map) {
  }
};

#pragma once

#include "../map.h"
#include "../mod.h"
#include "../util.h"

struct ObstacleMod : Mod {
  void visit_map(Map *map) {}
};

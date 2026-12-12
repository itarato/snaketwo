#pragma once

#include "../mod.h"
#include "../util.h"

struct ObstacleMod : Mod {
  void update(GameContext &ctx) override;

  private:
  Repeater repeater{1.0};
};

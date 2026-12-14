#pragma once

#include "../mod.h"
#include "../util.h"

struct ConsumableMod : Mod {
  ConsumableMod() = default;

  void update(GameContext &ctx) override;

  private:
  bool is_first_run{true};
  Repeater ammo_repeater{3.0};
};

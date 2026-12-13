#pragma once

#include "../mod.h"
#include

struct ConsumableMod : Mod {
  ConsumableMod() = default;

  void update(GameContext &ctx) override;

  private:
  bool is_first_run{true};
};

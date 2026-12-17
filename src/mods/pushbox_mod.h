#pragma once

#include "../game_context.h"
#include "../mod.h"

struct PushBoxMod : Mod {
  void update(GameContext &ctx) override;

  private:
  bool first_run{true};
};

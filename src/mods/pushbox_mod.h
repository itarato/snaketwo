#pragma once

#include "../game_context.h"
#include "../mod.h"
#include "../util.h"

struct PushBoxMod : Mod {
  PushBoxMod(int count) : Mod(), count(count) {
    if (count > 26) PANIC("Pushbox mark out of the alphabet");
  }

  void update(GameContext &ctx) override;
  void reset() override {
    first_run = true;
  }

  private:
  bool first_run{true};
  int count;
};

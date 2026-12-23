#pragma once

#include "../mod.h"
#include "../util.h"

struct ObstacleMod : Mod {
  void update(GameContext &ctx) override;
  void reset() {
    repeater.restart();
  }

  private:
  Repeater repeater{1.0};
};

struct OneTimeObstacleMod : Mod {
  OneTimeObstacleMod(int count) : Mod(), count(count) {
  }

  void update(GameContext &ctx) override;
  void reset() {
    is_first = true;
  }

  private:
  bool is_first{true};
  int count;
};

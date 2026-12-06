#pragma once

#include "raylib.h"

struct Repeater {
  Repeater(double interval) : interval(interval) {}

  bool update_and_check() {
    timer += GetTime() - world_elapsed;
    world_elapsed = GetTime();

    if (timer >= interval) {
      timer = 0.0;
      return true;
    }

    return false;
  }

  private:
  double interval;
  double world_elapsed{GetTime()};
  double timer{0.0};
};

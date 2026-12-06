#pragma once

#include "raylib.h"

struct GameSetup {
  Camera2D camera{};
  int unit_size{30};

  void reset() {
    camera.zoom = 1.0;
    camera.rotation = 0.0;
    camera.target = {0.0, 0.0};
    camera.offset = {0.0, 0.0};
  }
};

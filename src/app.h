#pragma once

#include "config.h"
#include "event_bus.h"
#include "game.h"
#include "raylib.h"

enum class AppState {
  Init,
  Game,
};

struct App {
  App() = default;

  void init() {
    SetConfigFlags(FLAG_WINDOW_UNDECORATED | FLAG_BORDERLESS_WINDOWED_MODE);
    InitWindow(config.window_width, config.window_height, "Snake Two");

    SetTargetFPS(GetMonitorRefreshRate(GetCurrentMonitor()));

    reset();
  }

  void run() {
    while (!WindowShouldClose()) {
      update();

      BeginDrawing();
      ClearBackground(DARKGRAY);

      draw();

      EndDrawing();
    }

    CloseWindow();
  }

  private:
  AppState state{AppState::Init};
  Game game{};

  void reset() {
    bus.reset();
  }

  void update() {
    if (state == AppState::Init) {
      state = AppState::Game;
      game.reset();
    } else if (state == AppState::Game) {
      game.update();
    }
  }

  void draw() const {
    if (state == AppState::Init) {
      // NOP
    } else if (state == AppState::Game) {
      game.draw();
    }
  }
};

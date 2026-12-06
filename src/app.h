#pragma once

#include "config.h"
#include "game.h"
#include "raylib.h"

enum class AppState {
  Init,
  Game,
};

struct App {
  App() = default;

  void init() {
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(config.window_width, config.window_height, "Snake Two");

    SetTargetFPS(GetMonitorRefreshRate(GetCurrentMonitor()));
  }

  void run() {
    while (!WindowShouldClose()) {
      update();

      BeginDrawing();
      ClearBackground(RAYWHITE);

      draw();

      EndDrawing();
    }

    CloseWindow();
  }

  private:
  AppState state{AppState::Init};
  Game game{};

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

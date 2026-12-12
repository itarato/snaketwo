#include "app.h"

#include "config.h"
#include "event_bus.h"
#include "raylib.h"

void App::init() {
  SetConfigFlags(FLAG_WINDOW_UNDECORATED | FLAG_BORDERLESS_WINDOWED_MODE);
  InitWindow(config.window_width, config.window_height, "Snake Two");

  SetTargetFPS(GetMonitorRefreshRate(GetCurrentMonitor()));

  reset();
}

void App::run() {
  while (!WindowShouldClose()) {
    update();

    BeginDrawing();
    ClearBackground(DARKGRAY);

    draw();

    EndDrawing();
  }

  CloseWindow();
}

void App::reset() {
  bus.reset();
}

void App::update() {
  if (state == AppState::Init) {
    state = AppState::Game;
    game.reset();
  } else if (state == AppState::Game) {
    game.update();
  }
}

void App::draw() const {
  if (state == AppState::Init) {
    // NOP
  } else if (state == AppState::Game) {
    game.draw();
  }
}

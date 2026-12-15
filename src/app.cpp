#include "app.h"

#include "asset_manager.h"
#include "config.h"
#include "event_bus.h"
#include "raylib.h"
#include "util.h"

void App::init() {
  SetConfigFlags(FLAG_WINDOW_UNDECORATED | FLAG_BORDERLESS_WINDOWED_MODE);

  InitWindow(config.window_width, config.window_height, "Snake Two");
  InitAudioDevice();

  SetTargetFPS(GetMonitorRefreshRate(GetCurrentMonitor()));

  asset_manager.init();

  reset();
}

void App::run() {
  while (!WindowShouldClose()) {
    update();

    BeginDrawing();
    ClearBackground(DARKGREEN);

    draw();

    EndDrawing();
  }

  asset_manager.deinit();
  CloseAudioDevice();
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
  } else if (state == AppState::NextGameTransition) {
  } else {
    PANIC("Unexpected app state");
  }

  for (const auto &event : bus.get_events()) {
    if (event.kind == EventKind::GameTransitionOver) {
      state = AppState::Game;
      game.reset();
    }
  }

  bus.reset();
}

void App::draw() const {
  if (state == AppState::Init) {
    // NOP
  } else if (state == AppState::Game) {
    game.draw();
  } else if (state == AppState::NextGameTransition) {
    game.draw();
  }
}

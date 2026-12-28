#include "app.h"

#include "asset_manager.h"
#include "config.h"
#include "event_bus.h"
#include "raylib.h"
#include "util.h"

void App::init(const int start_level) {
  SetConfigFlags(FLAG_WINDOW_RESIZABLE);
  InitWindow(config.window_width, config.window_height, "Snake Two");
  InitAudioDevice();
  SetTargetFPS(GetMonitorRefreshRate(GetCurrentMonitor()));

  asset_manager.init();
  game.init();
  game.set_start_level(start_level);

  SetWindowSize(game.min_width(), game.min_height());
  SetWindowPosition((GetMonitorWidth(GetCurrentMonitor()) - GetScreenWidth()) / 2, (GetMonitorHeight(GetCurrentMonitor()) - GetScreenHeight()) / 2);

  reset();
}

void App::run() {
  while (!WindowShouldClose()) {
    update();

    BeginDrawing();
    ClearBackground(COLOR_UI_BACKGROUND);

    draw();

    EndDrawing();
  }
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
    if (event.kind == EventKind::TransitionOver) {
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

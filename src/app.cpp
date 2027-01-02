#include "app.h"

#include <memory>

#include "asset_manager.h"
#include "config.h"
#include "control.h"
#include "event_bus.h"
#include "raylib.h"
#include "snake.h"
#include "util.h"

constexpr int GAME_TEXT_SIZE{30};
constexpr int GAME_TEXT_PADDING{8};

void App::init(const int start_level) {
  SetConfigFlags(FLAG_WINDOW_RESIZABLE);
  InitWindow(config.window_width, config.window_height, "Snake Two");
  InitAudioDevice();
  SetTargetFPS(GetMonitorRefreshRate(GetCurrentMonitor()));

  asset_manager.init();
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
  game.reset();
  bus.reset();
}

void App::update() {
  if (state == AppState::Init) {
    update__state_init();
  } else if (state == AppState::Game) {
    game.update();
  } else if (state == AppState::NextGameTransition) {
    // Noop.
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
    ClearBackground(DARKGRAY);

    draw_text_hcenter(96, "Snaketwo", ORANGE, 16);

    int joined_idx{0};
    static const int controller_menu_voffset{160};

    for (int i = 0; i < CONTROL_KEYBOARD_SETUP_COUNT; i++) {
      const char *label;
      Color color;
      if (keyboard_control_joins.contains(i)) {
        color = SNAKE_COLORS[joined_idx];
        label = TextFormat("Player %d has joined", ++joined_idx);
      } else {
        color = RAYWHITE;
        label = TextFormat("Keyboard [%d] - press %s to join", i, CONTROL_SHOOT_KEY_NAMES[i]);
      }
      draw_text_hcenter(GAME_TEXT_SIZE, label, color, controller_menu_voffset + i * (GAME_TEXT_SIZE + GAME_TEXT_PADDING));
    }

    int gamepad_id{0};
    while (IsGamepadAvailable(gamepad_id)) {
      const char *label;
      Color color;
      if (gamepad_control_joins.contains(gamepad_id)) {
        color = SNAKE_COLORS[joined_idx];
        label = TextFormat("Player %d has joined", ++joined_idx);
      } else {
        color = RAYWHITE;
        label = TextFormat("Gamepad [%d] - press button to join", gamepad_id);
      }
      draw_text_hcenter(GAME_TEXT_SIZE, label, color, controller_menu_voffset + (gamepad_id + CONTROL_KEYBOARD_SETUP_COUNT) * (GAME_TEXT_SIZE + GAME_TEXT_PADDING));

      gamepad_id++;
    }


    int controllers_joined = keyboard_control_joins.size() + gamepad_control_joins.size();
    if (controllers_joined >= 1) {
      draw_text_hcenter(GAME_TEXT_SIZE, "Press ENTER to play", GOLD, GetScreenHeight() - 120);
    }
  } else if (state == AppState::Game) {
    game.draw();
  } else if (state == AppState::NextGameTransition) {
    game.draw();
  }
}

void App::update__state_init() {
  for (int i = 0; i < CONTROL_KEYBOARD_SETUP_COUNT; i++) {
    if (IsKeyPressed(CONTROL_KEY_MAP[i][4])) {
      if (keyboard_control_joins.contains(i)) {
        keyboard_control_joins.extract(i);
      } else {
        keyboard_control_joins.insert(i);
      }
    }
  }

  int gamepad_id{0};
  while (IsGamepadAvailable(gamepad_id)) {
    if (IsGamepadButtonPressed(gamepad_id, CONTROL_GAMEPAD_BUTTON_MAP[4])) {
      if (gamepad_control_joins.contains(gamepad_id)) {
        gamepad_control_joins.extract(gamepad_id);
      } else {
        gamepad_control_joins.insert(gamepad_id);
      }
    }
    gamepad_id++;
  }

  int controllers_joined = keyboard_control_joins.size() + gamepad_control_joins.size();
  if (controllers_joined >= 1 && IsKeyPressed(KEY_ENTER)) {
    static int bot_count = 21;
    int snake_count = controllers_joined + bot_count;

    int snake_id{0};

    for (const auto &id : keyboard_control_joins) {
      auto controller = std::make_shared<KeyboardControl>(id);
      Snake snake{snake_id, {(game.map.get_unit_width() * (snake_id + 1)) / (snake_count + 1), game.map.get_unit_height() / 2}, controller};

      game.snakes.emplace(snake_id, std::move(snake));
      snake_id++;
    }

    for (const auto &id : gamepad_control_joins) {
      auto controller = std::make_shared<GamepadControl>(id);
      Snake snake{snake_id, {(game.map.get_unit_width() * (snake_id + 1)) / (snake_count + 1), game.map.get_unit_height() / 2}, controller};

      game.snakes.emplace(snake_id, std::move(snake));
      snake_id++;
    }

    for (int i = 0; i < bot_count; i++) {
      auto controller = std::make_shared<BotControl>(i);
      Snake snake{snake_id, {(game.map.get_unit_width() * (snake_id + 1)) / (snake_count + 1), game.map.get_unit_height() / 2}, controller};
      game.snakes.emplace(snake_id, std::move(snake));
      game.bot_controllers.emplace(snake_id, controller);
      snake_id++;
    }

    state = AppState::Game;
    game.reset();
  }
}

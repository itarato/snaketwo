#include "app.h"

#include <memory>

#include "asset_manager.h"
#include "config.h"
#include "control.h"
#include "event_bus.h"
#include "gui.h"
#include "raylib.h"
#include "snake.h"
#include "util.h"

constexpr int GAME_TEXT_SIZE{30};
constexpr int GAME_TEXT_PADDING{8};

static int app_bot_count{0};
static int app_map_width{48};
static int app_map_height{32};

void App::init(const int start_level) {
  SetConfigFlags(FLAG_WINDOW_RESIZABLE);
  InitWindow(config.window_width, config.window_height, "Snake Two");
  InitAudioDevice();
  SetTargetFPS(GetMonitorRefreshRate(GetCurrentMonitor()));

  asset_manager.init();
  game.set_start_level(start_level);

  SetWindowSize(game.min_width(), game.min_height());
  SetWindowPosition((GetMonitorWidth(GetCurrentMonitor()) - GetScreenWidth()) / 2, (GetMonitorHeight(GetCurrentMonitor()) - GetScreenHeight()) / 2);

  // gui_style.background_color = BLANK;
  // gui_style.font_color = RAYWHITE;
  // gui_style.line_color = WHITE;
  gui_style.thickness = 3.f;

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
    draw_text_hcenter(96, "Snaketwo", ORANGE, 16);

    int joined_idx{0};
    int y{160};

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
      draw_text_hcenter(GAME_TEXT_SIZE, label, color, y);
      y += GAME_TEXT_SIZE + GAME_TEXT_PADDING;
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
      draw_text_hcenter(GAME_TEXT_SIZE, label, color, y);
      y += GAME_TEXT_SIZE + GAME_TEXT_PADDING;

      gamepad_id++;
    }

    static float spinner_width{200.f};
    static float spinner_height{50.f};
    draw_stepper({(GetScreenWidth() - spinner_width) / 2.f, 1.f * y, spinner_width, spinner_height}, &app_bot_count, 0, 20, asset_manager.font(GAME_TEXT_SIZE), "Bots");
    y += spinner_height + TOOLBAR_PADDING;

    draw_stepper({(GetScreenWidth() - spinner_width) / 2.f, 1.f * y, spinner_width, spinner_height}, &app_map_width, 8, 128, asset_manager.font(GAME_TEXT_SIZE), "Map width");
    y += spinner_height + TOOLBAR_PADDING;

    draw_stepper({(GetScreenWidth() - spinner_width) / 2.f, 1.f * y, spinner_width, spinner_height}, &app_map_height, 8, 96, asset_manager.font(GAME_TEXT_SIZE), "Map height");
    y += spinner_height + TOOLBAR_PADDING;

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
    game.map.unit_width = app_map_width;
    game.map.unit_height = app_map_height;

    int snake_count = controllers_joined + app_bot_count;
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

    for (int i = 0; i < app_bot_count; i++) {
      auto controller = std::make_shared<BotControl>(i);
      Snake snake{snake_id, {(game.map.get_unit_width() * (snake_id + 1)) / (snake_count + 1), game.map.get_unit_height() / 2}, controller};
      game.snakes.emplace(snake_id, std::move(snake));
      game.bot_controllers.emplace(snake_id, controller);
      snake_id++;
    }

    state = AppState::Game;

    SetWindowSize(game.min_width(), game.min_height());
    SetWindowPosition((GetMonitorWidth(GetCurrentMonitor()) - GetScreenWidth()) / 2, (GetMonitorHeight(GetCurrentMonitor()) - GetScreenHeight()) / 2);

    game.reset();
  }
}

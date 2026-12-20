#include "game.h"

#include <memory>
#include <utility>

#include "asset_manager.h"
#include "effects.h"
#include "event_bus.h"
#include "game_context.h"
#include "mods/consumable_mod.h"
#include "mods/obstacle_mod.h"
#include "mods/portal_mod.h"
#include "mods/pushbox_mod.h"
#include "pushbox_handler.h"
#include "raylib.h"
#include "util.h"

void Game::reset() {
  mods.clear();
  interactors.clear();

  score = 0;
  paused = false;
  level_title_timeout.reset();
  state = GameState::LevelTitle;

  auto &level = level_manager.levels.at(current_level);
  fog_of_war_enabled = level.has_fog_of_war;
  mods = level.mods;

  map.reset(setup, level.map_size);
  snake.reset(map, level.snake_size);
  setup.reset();

  SetWindowSize(map_width(), map_height() + TOOLBAR_HEIGHT);
  SetWindowPosition((GetMonitorWidth(GetCurrentMonitor()) - GetScreenWidth()) / 2, (GetMonitorHeight(GetCurrentMonitor()) - GetScreenHeight()) / 2);

  fog_of_war.reset(1, {map.get_unit_width(), map.get_unit_height()}, 3);
}

void Game::deinit() {
  fog_of_war.deinit();
}

void Game::update() {
  if (IsKeyPressed(KEY_R)) reset();
  if (IsKeyPressed(KEY_P)) paused = !paused;
  if (IsKeyPressed(KEY_S)) asset_manager.toggle_sound();
  if (IsKeyPressed(KEY_F)) fog_of_war_enabled = !fog_of_war_enabled;

  if (paused) return;

  GameContext ctx{map, snake, setup, interactors};

  for (auto &mod : mods) mod->update(ctx);
  for (auto &interactor : interactors) interactor->update(ctx);

  remove_removable_sptr(interactors);

  if (state == GameState::PostActiveWait) return;
  if (state == GameState::LevelTitle) {
    if (level_title_timeout.is_timed_out()) state = GameState::Active;
    return;
  }

  map.update(ctx);
  snake.update(ctx);
  pushbox_handler_update(ctx);

  if (fog_of_war_enabled) {
    fog_of_war.update(ctx);
  }

  for (const auto &event : bus.get_events()) {
    if (event.kind == EventKind::SnakeConsumeFood) {
      score += event.data_int;
    }

    if (event.kind == EventKind::SnakeDied) {
      state = GameState::PostActiveWait;
      asset_manager.play_sound(AssetSound::Bang);
      interactors.push_back(std::make_shared<SimpleScan>());
    }
  }

  auto &level = level_manager.levels.at(current_level);
  if (level.goal->is_goal_reached(ctx)) {
    current_level = (current_level + 1) % level_manager.levels.size();
    state = GameState::PostActiveWait;
    interactors.push_back(std::make_shared<ModTransition>());
  }
}

void Game::draw() const {
  const GameContext ctx{const_cast<Map &>(map), const_cast<Snake &>(snake), const_cast<GameSetup &>(setup), const_cast<std::vector<std::shared_ptr<Interactor>> &>(interactors)};

  BeginMode2D(camera);

  map.draw(ctx);
  snake.draw(ctx);

  if (fog_of_war_enabled) {
    fog_of_war.draw(ctx);
  }

  for (const auto &interactor : interactors) interactor->draw(ctx);

  EndMode2D();


  if (state == GameState::LevelTitle) {
    const auto &level = level_manager.levels.at(current_level);
    int title_width = MeasureText(level.goal->title.c_str(), LEVEL_TITLE_FONT_SIZE);
    int bgr_width = title_width + LEVEL_TITLE_BGR_PADDING * 2 + (level_title_timeout.percentage() * 20.f);
    int bgr_height = LEVEL_TITLE_FONT_SIZE + LEVEL_TITLE_BGR_PADDING * 2 + (level_title_timeout.percentage() * 5.f);

    DrawRectanglePro(
            {0.5f * GetScreenWidth(), 0.5f * GetScreenHeight(), 1.f * bgr_width, 1.f * bgr_height},
            {0.5f * bgr_width, 0.5f * bgr_height},
            level_title_timeout.percentage() * 3.f,
            COLOR_UI_DARK);
    DrawText(level.goal->title.c_str(), (GetScreenWidth() - title_width) / 2, (GetScreenHeight() - LEVEL_TITLE_FONT_SIZE) / 2, LEVEL_TITLE_FONT_SIZE, COLOR_UI_TEXT);
  }

  draw_toolbar(ctx);
}

void Game::draw_toolbar(const GameContext &ctx) const {
  DrawRectangleRec({0, static_cast<float>(GetScreenHeight()) - TOOLBAR_HEIGHT, static_cast<float>(GetScreenWidth()), TOOLBAR_HEIGHT}, COLOR_UI_DARK);
  DrawText(TextFormat("SCORE %d  ::  AMMO %d  ::  LENGTH %d", score, ctx.snake.get_ammo(), ctx.snake.length()), MAP_BORDER_WIDTH + TOOLBAR_PADDING, map_height(), 30, COLOR_UI_TEXT);
}

constexpr int Game::map_width() const {
  return map.get_unit_width() * setup.unit_size + MAP_BORDER_WIDTH * 2;
}

constexpr int Game::map_height() const {
  return map.get_unit_height() * setup.unit_size + MAP_BORDER_WIDTH * 2;
}

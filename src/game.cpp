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
  camera.zoom = 1.0;
  camera.rotation = 0.0;
  camera.target = {0.0, 0.0};
  camera.offset = {MAP_BORDER_WIDTH, MAP_BORDER_WIDTH};

  map.reset(setup);
  snake.reset(map);
  setup.reset();

  mods.clear();
  mods.push_back(std::make_shared<ConsumableMod>());
  mods.push_back(std::make_shared<ObstacleMod>());
  mods.push_back(std::make_shared<PortalMod>());
  mods.push_back(std::make_shared<PushBoxMod>());

  interactors.clear();

  SetWindowSize(map_width(), map_height() + TOOLBAR_HEIGHT);

  score = 0;
  paused = false;
  state = GameState::Active;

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

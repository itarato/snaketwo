#include "game.h"

#include <memory>
#include <utility>

#include "asset_manager.h"
#include "event_bus.h"
#include "game_context.h"
#include "mods/consumable_mod.h"
#include "mods/obstacle_mod.h"
#include "mods/portal_mod.h"
#include "raylib.h"

void Game::reset() {
  map.reset(setup);
  snake.reset(map);
  setup.reset();

  mods.clear();
  mods.push_back(std::make_shared<ConsumableMod>());
  mods.push_back(std::make_shared<ObstacleMod>());
  mods.push_back(std::make_shared<PortalMod>());

  SetWindowSize(map_width(), map_height() + TOOLBAR_HEIGHT);

  snake.camera.offset.x = MAP_BORDER_WIDTH;
  snake.camera.offset.y = MAP_BORDER_WIDTH;

  score = 0;
  paused = false;
  state = GameState::Active;
}

void Game::update() {
  if (IsKeyPressed(KEY_R)) reset();
  if (IsKeyPressed(KEY_P)) paused = !paused;
  if (IsKeyPressed(KEY_S)) asset_manager.toggle_sound();

  if (paused) return;

  GameContext ctx{map, snake, setup};

  for (auto &interaction : mods) {
    interaction->update(ctx);
  }

  if (transition != nullptr) {
    transition->update(ctx);

    if (transition->removable()) {
      transition = nullptr;
      bus.send(Event{.kind = EventKind::GameTransitionOver});
    }
  }

  if (state == GameState::PostActiveWait) return;

  map.update(ctx);
  snake.update(ctx);

  for (const auto &event : bus.get_events()) {
    if (event.kind == EventKind::SnakeConsumeFood) {
      score += event.data_int;
    }

    if (event.kind == EventKind::SnakeDied) {
      state = GameState::PostActiveWait;
      asset_manager.play_sound(AssetSound::Bang);
      transition = std::make_shared<SimpleScan>();
    }
  }
}

void Game::draw() const {
  const GameContext ctx{const_cast<Map &>(map), const_cast<Snake &>(snake), const_cast<GameSetup &>(setup)};

  map.draw(ctx);
  snake.draw(ctx);

  if (transition != nullptr) transition->draw(ctx);

  draw_toolbar(ctx);
}

void Game::draw_toolbar(const GameContext &ctx) const {
  DrawRectangleRec({0, static_cast<float>(GetScreenHeight()) - TOOLBAR_HEIGHT, static_cast<float>(GetScreenWidth()), TOOLBAR_HEIGHT}, BLACK);

  DrawText(TextFormat("SCORE: %d  AMMO: %d", score, ctx.snake.get_ammo()), MAP_BORDER_WIDTH + TOOLBAR_PADDING, map_height() + TOOLBAR_PADDING, 20, RAYWHITE);
}

constexpr int Game::map_width() const {
  return map.get_unit_width() * setup.unit_size + MAP_BORDER_WIDTH * 2;
}

constexpr int Game::map_height() const {
  return map.get_unit_height() * setup.unit_size + MAP_BORDER_WIDTH * 2;
}

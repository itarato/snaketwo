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
#include "raymath.h"
#include "util.h"

void Game::reset() {
  mods.clear();
  map_interactors.clear();

  score = 0;
  paused = false;
  level_title_timeout.reset();
  change_state(GameState::ShowLevelTitle);

  auto &level = level_manager.levels.at(current_level);
  level.reset();
  fog_of_war_enabled = level.has_fog_of_war;
  mods = level.mods;
  map.is_wrapping_mode = level.is_wrapping_mode;

  map.reset(setup, level.map_size);
  snake.reset(map, level.snake_size, 0);
  setup.reset();

  fog_of_war.reset(1, {map.get_unit_width(), map.get_unit_height()}, 3);
  is_victory = true;
}

void Game::deinit() {
  fog_of_war.deinit();
}

void Game::update() {
  update_camera();

  if (IsKeyPressed(KEY_R)) reset();
  if (IsKeyPressed(KEY_P)) paused = !paused;
  if (IsKeyPressed(KEY_S)) asset_manager.toggle_sound();
  if (IsKeyPressed(KEY_F)) fog_of_war_enabled = !fog_of_war_enabled;

  if (IsKeyPressed(KEY_COMMA)) {
    current_level = (current_level + level_manager.levels.size() - 1) % level_manager.levels.size();
    reset();
    change_state(GameState::Play);
  }
  if (IsKeyPressed(KEY_PERIOD)) {
    current_level = (current_level + level_manager.levels.size() + 1) % level_manager.levels.size();
    reset();
    change_state(GameState::Play);
  }

  if (paused) return;

  GameContext ctx{map, snake, setup, map_interactors, score};

  for (auto &mod : mods) mod->update(ctx);
  for (auto &interactor : map_interactors) interactor->update(ctx);
  for (auto &interactor : game_interactors) interactor->update(ctx);

  remove_removable_sptr(map_interactors);
  remove_removable_sptr(game_interactors);

  if (state == GameState::GameOverWait && (game_over_wait_timeout.is_timed_out() || IsKeyPressed(KEY_ENTER))) {
    game_interactors.push_back(std::make_shared<ModTransition>());
    change_state(GameState::TransitionScreen);
  }

  if (state == GameState::TransitionScreen) return;
  if (state == GameState::GameOverWait) return;
  if (state == GameState::ShowLevelTitle) {
    if (level_title_timeout.is_timed_out() || IsKeyPressed(KEY_ENTER)) change_state(GameState::Play);
    return;
  }

  map.update(ctx);
  snake.update(ctx);
  pushbox_handler_update(ctx);

  if (fog_of_war_enabled) {
    fog_of_war.update(ctx);
  }

  for (const auto &event : bus.get_events()) {
    if (event.kind == EventKind::SnakeDied) {
      is_victory = false;
      change_state(GameState::GameOverWait);
    } else if (event.kind == EventKind::PortalWasUsed) {
      camera_follow_speed_fast = true;
    }
  }

  auto &level = level_manager.levels.at(current_level);
  if (level.goal->is_goal_reached(ctx)) {
    current_level = (current_level + 1) % level_manager.levels.size();
    change_state(GameState::GameOverWait);
  }

  if (level.goal->is_goal_failed(ctx)) {
    is_victory = false;
    change_state(GameState::GameOverWait);
  }
}

void Game::draw() const {
  const GameContext ctx{const_cast<Map &>(map), const_cast<Snake &>(snake), const_cast<GameSetup &>(setup), const_cast<std::vector<std::shared_ptr<Interactor>> &>(map_interactors), const_cast<int &>(score)};

  BeginMode2D(camera);

  map.draw(ctx);
  snake.draw(ctx);
  if (fog_of_war_enabled) fog_of_war.draw(ctx);
  for (const auto &interactor : map_interactors) interactor->draw(ctx);

  EndMode2D();

  draw_toolbar(ctx);

  if (state == GameState::ShowLevelTitle) {
    const auto &level = level_manager.levels.at(current_level);
    draw_title(level.title.c_str(), level_title_timeout, COLOR_UI_DARK);
  }

  if (state == GameState::GameOverWait) {
    if (is_victory) {
      draw_title("Victory", game_over_wait_timeout, COLOR_GAME_TITLE_VICTORY);
    } else {
      draw_title("Death", game_over_wait_timeout, COLOR_GAME_TITLE_DEATH);
    }
  }

  for (const auto &interactor : game_interactors) interactor->draw(ctx);
}

void Game::clear_state() {
  map.clear_state();
  snake.clear_state();
  mods.clear();
}

void Game::draw_toolbar(const GameContext &ctx) const {
  float height = TOOLBAR_FONT_SIZE + TOOLBAR_PADDING * 2;
  DrawRectangleRec({0, static_cast<float>(GetScreenHeight()) - height, static_cast<float>(GetScreenWidth()), height}, COLOR_UI_DARK);
  DrawText(TextFormat("SCORE %d  ::  AMMO %d  ::  LENGTH %d", score, ctx.snake.get_ammo(), ctx.snake.length()), TOOLBAR_PADDING, GetScreenHeight() - TOOLBAR_FONT_SIZE - TOOLBAR_PADDING, TOOLBAR_FONT_SIZE, COLOR_UI_TEXT);
}

int Game::min_width() const {
  return map.get_unit_width() * setup.unit_size + MAP_BORDER_WIDTH * 2;
}

int Game::min_height() const {
  return map.get_unit_height() * setup.unit_size + MAP_BORDER_WIDTH * 2 + TOOLBAR_FONT_SIZE + TOOLBAR_PADDING * 2;
}

void Game::change_state(GameState new_state) {
  state = new_state;

  switch (new_state) {
    case GameState::GameOverWait:
      game_over_wait_timeout.reset();

      if (is_victory) {
        asset_manager.play_sound(AssetSound::Victory);
      } else {
        asset_manager.play_sound(AssetSound::Bang);
      }
      break;

    case GameState::Play:
      level_manager.levels[current_level].goal->reset();
      break;

    case GameState::ShowLevelTitle:
      break;

    case GameState::TransitionScreen:
      clear_state();
      break;

    default:
      PANIC("Unexpected state");
  }
}

void Game::draw_title(const char *title, const Timeout &timeout, const Color bgr_color) const {
  int title_width = MeasureText(title, GAME_TITLE_FONT_SIZE);
  int bgr_width = title_width + GAME_TITLE_BGR_PADDING * 2 + (timeout.percentage() * 20.f);
  int bgr_height = GAME_TITLE_FONT_SIZE + GAME_TITLE_BGR_PADDING * 2 + (timeout.percentage() * 5.f);

  DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.5f));

  DrawRectanglePro(
          {0.5f * GetScreenWidth(), 0.5f * GetScreenHeight(), 1.f * bgr_width, 1.f * bgr_height},
          {0.5f * bgr_width, 0.5f * bgr_height},
          timeout.percentage() * 3.f,
          bgr_color);
  DrawText(title, (GetScreenWidth() - title_width) / 2, (GetScreenHeight() - GAME_TITLE_FONT_SIZE) / 2, GAME_TITLE_FONT_SIZE, COLOR_UI_TEXT);
}

void Game::update_camera() {
  if (snake.length() <= 0) return;

  Vector2 center{(-snake.head().x - 0.5f) * setup.unit_size + GetScreenWidth() / 2, (-snake.head().y - 0.5f) * setup.unit_size + GetScreenHeight() / 2};
  float dist = Vector2Distance(center, camera.offset);

  Vector2 new_offset;
  if (camera_follow_speed_fast) {
    new_offset = Vector2Lerp(camera.offset, center, 0.06f);
    if (dist < 1.f * setup.unit_size) camera_follow_speed_fast = false;
  } else {
    new_offset = Vector2Lerp(camera.offset, center, 0.01f);
  }

  camera.offset = new_offset;
  if (min_width() <= GetScreenWidth()) {
    camera.offset.x = (GetScreenWidth() - min_width()) / 2 + setup.unit_size / 2;
  } else {
    camera.offset.x = Clamp(camera.offset.x, GetScreenWidth() - min_width() + MAP_BORDER_WIDTH, MAP_BORDER_WIDTH);
  }

  if (min_height() <= GetScreenHeight()) {
    camera.offset.y = (GetScreenHeight() - min_height()) / 2 + setup.unit_size / 2;
  } else {
    camera.offset.y = Clamp(camera.offset.y, GetScreenHeight() - min_height() + MAP_BORDER_WIDTH, MAP_BORDER_WIDTH);
  }
}

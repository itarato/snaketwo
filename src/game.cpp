#include "game.h"

#include <memory>
#include <utility>

#include "asset_manager.h"
#include "effects.h"
#include "event_bus.h"
#include "game_context.h"
#include "pushbox_handler.h"
#include "raylib.h"
#include "raymath.h"
#include "util.h"

void Game::reset() {
  mods.clear();
  map_interactors.clear();

  paused = false;
  level_title_timeout.reset();
  change_state(GameState::ShowLevelTitle);

  auto &level = level_manager.levels.at(current_level);
  level.reset();
  fog_of_war_enabled = level.has_fog_of_war;
  mods = level.mods;
  map.is_wrapping_mode = level.is_wrapping_mode;

  map.reset(setup);
  for (auto &[_, snake] : snakes) snake.reset(level.snake_size, 0);
  setup.reset();

  fog_of_war.reset(1, {map.get_unit_width(), map.get_unit_height()}, 3);
  is_victory = true;
}

void Game::deinit() {
  fog_of_war.deinit();
}

void Game::update() {
  if (IsKeyPressed(KEY_R)) reset();
  if (IsKeyPressed(KEY_P)) paused = !paused;
  if (IsKeyPressed(KEY_M)) asset_manager.toggle_sound();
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

  GameContext ctx{map, snakes, setup, map_interactors};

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
  for (auto &[_, snake] : snakes) snake.update(ctx);
  pushbox_handler_update(ctx);
  for (auto &[snake_id, controller] : bot_controllers) controller->update(ctx, snake_id);

  if (fog_of_war_enabled) {
    fog_of_war.update(ctx);
  }

  update__snake_check();

  for (const auto &event : bus.get_events()) {
    if (event.kind == EventKind::SnakeDied) {
      asset_manager.play_sound(AssetSound::Bang);
    } else if (event.kind == EventKind::PortalWasUsed) {
      camera_follow_speed_fast = true;
    }
  }

  auto &level = level_manager.levels.at(current_level);
  const auto succeeded_snakes = level.goal->succeeded(ctx);
  if (succeeded_snakes.size() >= 1) {
    current_level = (current_level + 1) % level_manager.levels.size();
    is_victory = true;
    for (const auto &id : succeeded_snakes) ctx.snakes.at(id).result = SnakeResult::Succeeded;
    change_state(GameState::GameOverWait);
  }

  const auto failed_snakes = level.goal->failed(ctx);
  for (const auto &id : failed_snakes) {
    ctx.snakes.at(id).mark_dead("failed challenge");
  }
}

void Game::update__snake_check() {
  int alive_count{0};
  for (const auto &[_, snake] : snakes) {
    if (!snake.is_dead()) alive_count++;
  }

  if (alive_count == 0) {
    is_victory = false;
    change_state(GameState::GameOverWait);
  }
}
void Game::draw() const {
  const GameContext ctx{const_cast<Map &>(map), const_cast<std::unordered_map<int, Snake> &>(snakes), const_cast<GameSetup &>(setup), const_cast<std::vector<std::shared_ptr<Interactor>> &>(map_interactors)};

  BeginMode2D(camera);

  map.draw(ctx);
  for (const auto &[_, snake] : snakes) snake.draw(ctx);
  if (fog_of_war_enabled) fog_of_war.draw(ctx);
  for (const auto &interactor : map_interactors) interactor->draw(ctx);

  EndMode2D();

  draw_toolbar(ctx);

  if (state == GameState::ShowLevelTitle) {
    const auto &level = level_manager.levels.at(current_level);
    draw_title(level.title.c_str(), level_title_timeout, COLOR_UI_DARK);
  }

  if (state == GameState::GameOverWait) {
    draw__state__game_over_wait(ctx);
  }

  for (const auto &interactor : game_interactors) interactor->draw(ctx);
}

void Game::draw__state__game_over_wait(const GameContext &ctx) const {
  if (is_victory) {
    draw_title("VICTORY", game_over_wait_timeout, COLOR_GAME_TITLE_VICTORY);
  } else {
    draw_title("FAILED", game_over_wait_timeout, COLOR_GAME_TITLE_DEATH);
  }

  static const int snake_pledge_rad{64};
  static const int snake_pledge_rad_padding{8};
  static const int snake_pledge_padding{16};
  size_t snake_count{ctx.snakes.size()};

  int i{0};
  for (const auto &[id, snake] : ctx.snakes) {
    Vector2 pos{1.f * (GetScreenWidth() - (snake_pledge_rad * 2 + snake_pledge_padding * 2) * (snake_count - 1)) / 2 + (snake_pledge_rad * 2 + snake_pledge_padding * 2) * i,
                1.f * GetScreenHeight() * 2 / 3};

    DrawCircle(
            pos.x,
            pos.y,
            snake_pledge_rad + snake_pledge_rad_padding,
            ColorLerp(SNAKE_COLORS[id], WHITE, 0.5f));
    DrawCircle(
            pos.x,
            pos.y,
            snake_pledge_rad,
            SNAKE_COLORS[id]);

    AssetImage img;
    if (snake.result == SnakeResult::Dead) {
      img = AssetImage::SnakeResultDeath;
    } else if (snake.result == SnakeResult::Succeeded) {
      img = AssetImage::SnakeResultSuccess;
    } else if (snake.result == SnakeResult::Failed) {
      img = AssetImage::SnakeResultFailure;
    } else {
      PANIC("Unexpected snake result");
    }
    DrawTextureEx(asset_manager.image(img), Vector2Subtract(pos, {32, 32}), 0.f, 1.f * snake_pledge_rad / 16, WHITE);

    i++;
  }
}

void Game::clear_state() {
  map.clear_state();
  for (auto &[_, snake] : snakes) snake.clear_state();
  mods.clear();
}

void Game::draw_toolbar(const GameContext &ctx) const {
  float height = TOOLBAR_FONT_SIZE + TOOLBAR_PADDING * 2;
  DrawRectangleRec({0, static_cast<float>(GetScreenHeight()) - height, static_cast<float>(GetScreenWidth()), height}, COLOR_UI_DARK);

  size_t snake_count = ctx.snakes.size();
  float width = 1.f * GetScreenWidth() / snake_count;
  int i{0};
  for (const auto &[id, snake] : ctx.snakes) {
    DrawRectangleRec({width * i, GetScreenHeight() - height, width, height}, ColorLerp(SNAKE_COLORS[id], BLACK, 0.6f));
    i++;
  }

  // DrawRectangleRec({0, static_cast<float>(GetScreenHeight()) - height + TOOLBAR_PADDING, static_cast<float>(GetScreenWidth()), height - TOOLBAR_PADDING}, Fade(BLACK, 0.3f));

  i = 0;
  for (const auto &[id, snake] : ctx.snakes) {
    if (snake.result == SnakeResult::Dead) {
      DrawTextEx(asset_manager.font(TOOLBAR_FONT_SIZE), "DEAD", {width * i + TOOLBAR_PADDING, 1.f * GetScreenHeight() - TOOLBAR_FONT_SIZE - TOOLBAR_PADDING / 2.f}, TOOLBAR_FONT_SIZE, 1.f, COLOR_UI_TEXT);
    } else {
      // DrawTextEx(asset_manager.font(TOOLBAR_FONT_SIZE), TextFormat("SCORE %d  ::  AMMO %d  ::  LENGTH %d", snake.score, snake.get_ammo(), snake.length()), {width * i + TOOLBAR_PADDING, 1.f * GetScreenHeight() - TOOLBAR_FONT_SIZE - TOOLBAR_PADDING / 2.f}, TOOLBAR_FONT_SIZE, 1.f, COLOR_UI_TEXT);
      AlignHelper({width * i + TOOLBAR_PADDING, 1.f * GetScreenHeight() - TOOLBAR_FONT_SIZE - TOOLBAR_PADDING}, 16)
              .draw_texture(AssetImage::IconScore, SNAKE_COLORS[id])
              .draw_text(TextFormat("%d", snake.score), TOOLBAR_FONT_SIZE, COLOR_UI_TEXT)
              .move({16.f, 0.f})
              .draw_texture(AssetImage::IconAmmo, SNAKE_COLORS[id])
              .draw_text(TextFormat("%d", snake.get_ammo()), TOOLBAR_FONT_SIZE, COLOR_UI_TEXT)
              .move({16.f, 0.f})
              .draw_texture(AssetImage::IconLength, SNAKE_COLORS[id])
              .draw_text(TextFormat("%d", snake.length()), TOOLBAR_FONT_SIZE, COLOR_UI_TEXT);
    }
    i++;
  }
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
      }
      break;

    case GameState::Play:
      level_manager.levels[current_level].goal->reset();
      break;

    case GameState::ShowLevelTitle:
      // Noop;
      break;

    case GameState::TransitionScreen:
      clear_state();
      break;

    default:
      PANIC("Unexpected state");
  }
}

void Game::draw_title(const char *title, const Timeout &timeout, const Color bgr_color) const {
  Vector2 title_frame = MeasureTextEx(asset_manager.font(GAME_TITLE_FONT_SIZE), title, GAME_TITLE_FONT_SIZE, 1.f);
  int bgr_width = title_frame.x + GAME_TITLE_BGR_PADDING * 2 + (timeout.percentage() * 20.f);
  int bgr_height = GAME_TITLE_FONT_SIZE + GAME_TITLE_BGR_PADDING * 2 + (timeout.percentage() * 5.f);

  DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.5f));

  DrawRectanglePro(
          {0.5f * GetScreenWidth(), 0.5f * GetScreenHeight(), 1.f * bgr_width, 1.f * bgr_height},
          {0.5f * bgr_width, 0.5f * bgr_height},
          timeout.percentage() * 3.f,
          bgr_color);
  DrawTextEx(asset_manager.font(GAME_TITLE_FONT_SIZE), title, {(GetScreenWidth() - title_frame.x) / 2.f, (GetScreenHeight() - GAME_TITLE_FONT_SIZE) / 2.f}, GAME_TITLE_FONT_SIZE, 1.f, COLOR_UI_TEXT);
}

void Game::update__state__player_connection() {
}

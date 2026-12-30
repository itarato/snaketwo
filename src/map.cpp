#include "map.h"

#include <algorithm>
#include <cstdlib>

#include "effects.h"
#include "game_context.h"
#include "game_setup.h"
#include "snake.h"
#include "util.h"

void Map::reset(GameSetup const &game_setup) {
  clear_state();
  reload_background(game_setup);
}

void Map::clear_state() {
  consumables.clear();
  obstacles.clear();
  portals.clear();
  projectiles.clear();
  pushboxes.clear();
  respawners.clear();
}

void Map::update(GameContext &ctx) {
  for (auto &projectile : projectiles) projectile.update(ctx);
  for (auto &portal : portals) portal.update(ctx);
  for (auto &[_, obstacle] : obstacles) obstacle.update(ctx);
  for (auto &pushbox : pushboxes) pushbox.update(ctx);
  for (auto &respawner : respawners) respawner.update(ctx);

  remove_removable(projectiles);
  remove_removable(respawners);

  if (respawners.empty() && std::any_of(ctx.snakes.begin(), ctx.snakes.end(), [](const auto &kv) { return kv.second.is_dead(); })) {
    respawners.emplace_back(VectorInt2{rand() % get_unit_width(), rand() % get_unit_height()});
  }
}

void Map::draw(const GameContext &ctx) const {
  int unit_size = ctx.setup.unit_size;

  DrawRectangleRec(Rectangle{-MAP_BORDER_WIDTH, -MAP_BORDER_WIDTH, static_cast<float>(unit_width) * unit_size + (MAP_BORDER_WIDTH * 2.f), static_cast<float>(unit_height) * unit_size + (MAP_BORDER_WIDTH * 2.f)}, RAYWHITE);
  DrawRectangleLinesEx(Rectangle{-MAP_BORDER_WIDTH, -MAP_BORDER_WIDTH, static_cast<float>(unit_width) * unit_size + (MAP_BORDER_WIDTH * 2.f), static_cast<float>(unit_height) * unit_size + (MAP_BORDER_WIDTH * 2.f)}, MAP_BORDER_WIDTH, COLOR_UI_DARK);
  DrawTexture(background_texture.texture, -unit_size, -unit_size, Fade(WHITE, 0.2f));

  for (const auto &[coord, consumable] : consumables) consumable.draw(ctx);
  for (const auto &[_, obstacle] : obstacles) obstacle.draw(ctx);
  for (const auto &portal : portals) portal.draw(ctx);
  for (const auto &projectile : projectiles) projectile.draw(ctx);
  for (const auto &pushbox : pushboxes) pushbox.draw(ctx);
  for (const auto &respawner : respawners) respawner.draw(ctx);
}

int Map::get_unit_width() const {
  return unit_width;
}

int Map::get_unit_height() const {
  return unit_height;
}

void Map::add_consumable(Consumable &&consumable) {
  consumables.emplace(consumable.get_coord(), std::move(consumable));
}

void Map::add_random_obstacle(GameContext &ctx) {
  auto maybe_coord = get_free_coord(ctx);
  if (!maybe_coord.has_value()) return;

  obstacles.emplace(maybe_coord.value(), Obstacle{maybe_coord.value()});
}

void Map::add_portal(GameContext &, VectorInt2 lhs, VectorInt2 rhs) {
  portals.emplace_back(lhs, rhs);
}

std::optional<VectorInt2> Map::get_free_coord(GameContext &ctx) const {
  for (int _ = 0; _ < RAND_FINDER_MAX_TRY; _++) {
    VectorInt2 coord{(rand() % (unit_width - 2)) + 1, (rand() % (unit_height - 2)) + 1};

    // Check availability;
    if (consumables.contains(coord)) continue;
    if (obstacles.contains(coord)) continue;

    bool is_on_snake{false};
    for (const auto &[_, snake] : ctx.snakes) {
      if (snake.is_coord_around_head(coord, 3) || snake.is_coord_on_body(coord)) {
        is_on_snake = true;
        break;
      }
    }
    if (is_on_snake) continue;

    bool is_occuppied{false};
    for (const auto &pb : pushboxes) {
      if (pb.box_coord == coord || pb.target_coord == coord) {
        is_occuppied = true;
        break;
      }
    }
    if (is_occuppied) continue;

    for (const auto &p : portals) {
      if (p.get_lhs() == coord || p.get_rhs() == coord) {
        is_occuppied = true;
        break;
      }
    }
    if (is_occuppied) continue;

    return coord;
  }

  return std::nullopt;
}

int Map::food_count() const {
  return consumables.size();
}

bool Map::has_food(VectorInt2 coord) const {
  return consumables.contains(coord);
}

Consumable Map::consume_at(VectorInt2 coord) {
  Consumable food_value = consumables.at(coord);
  consumables.extract(coord);

  return food_value;
}

void Map::reload_background(GameSetup const &game_setup) {
  int unit_size = game_setup.unit_size;

  UnloadRenderTexture(background_texture);
  background_texture = LoadRenderTexture((unit_width + 2) * unit_size, (unit_height + 2) * unit_size);

  BeginTextureMode(background_texture);

  ClearBackground(BLANK);

  for (int i = 0; i <= unit_width; i++) {
    DrawLineEx({static_cast<float>(unit_size) * (i + 1), 1.f * unit_size}, {static_cast<float>(unit_size) * (i + 1), static_cast<float>(unit_height + 1) * unit_size}, 2.0, Fade(COLOR_UI_DARK, 0.5f));
  }
  for (int i = 0; i <= unit_height; i++) {
    DrawLineEx({1.f * unit_size, static_cast<float>(unit_size) * (i + 1)}, {static_cast<float>(unit_width + 1) * unit_size, static_cast<float>(unit_size) * (i + 1)}, 2.0, Fade(COLOR_UI_DARK, 0.5f));
  }

  if (is_wrapping_mode) {
    for (int i = 0; i < unit_width; i++) {
      DrawTextureEx(asset_manager.image(AssetImage::SideArrow), {1.f * unit_size * (i + 1), 0.f}, 0.f, 1.f, WHITE);
      DrawTextureEx(asset_manager.image(AssetImage::SideArrow), {1.f * unit_size * (i + 2), 1.f * unit_size * (unit_height + 2)}, 180.f, 1.f, WHITE);
    }
    for (int i = 0; i < unit_height; i++) {
      DrawTextureEx(asset_manager.image(AssetImage::SideArrow), {0.f, 1.f * unit_size * (i + 2)}, 270.f, 1.f, WHITE);
      DrawTextureEx(asset_manager.image(AssetImage::SideArrow), {1.f * unit_size * (unit_width + 2), 1.f * unit_size * (i + 1)}, 90.f, 1.f, WHITE);
    }
  } else {
    static const int border_size{4};
    DrawRectangleLinesEx(Rectangle{-1.f * border_size + unit_size, -1.f * border_size + unit_size, static_cast<float>(unit_width) * unit_size + (border_size * 2.f), static_cast<float>(unit_height) * unit_size + (border_size * 2.f)}, border_size, BLACK);
  }

  EndTextureMode();
}

bool Map::is_coord_steppable(VectorInt2 coord, const GameContext &ctx) const {
  if (coord.x < 0) return false;
  if (coord.x >= unit_width) return false;
  if (coord.y < 0) return false;
  if (coord.y >= unit_height) return false;
  if (obstacles.contains(coord) && obstacles.at(coord).enabled()) return false;

  for (const auto &[_, snake] : ctx.snakes) {
    if (snake.is_coord_on_body(coord)) return false;
  }

  return true;
}

std::optional<VectorInt2> Map::check_portal_end(VectorInt2 coord) const {
  for (const auto &portal : portals) {
    if (portal.get_lhs() == coord) return portal.get_rhs();
    if (portal.get_rhs() == coord) return portal.get_lhs();
  }

  return std::nullopt;
}

void Map::add_projectile(Projectile &&projectile) {
  projectiles.push_back(std::move(projectile));
}

bool Map::out_of_map(VectorInt2 coord) const {
  return coord.x < 0 || coord.y < 0 || coord.x >= unit_width || coord.y >= unit_height;
}

bool Map::check_obstacle_hit_and_destroy(VectorInt2 coord, GameContext &ctx) {
  if (!obstacles.contains(coord)) return false;

  obstacles.extract(coord);
  asset_manager.play_sound(AssetSound::Explosion);
  ctx.map_interactors.push_back(std::make_shared<Explosion>(coord));

  return true;
}

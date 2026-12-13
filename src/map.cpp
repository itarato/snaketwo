#include "map.h"

#include <cstdlib>

#include "game_context.h"
#include "game_setup.h"
#include "snake.h"

void Map::reset(GameSetup const &game_setup) {
  camera.zoom = 1.0;
  camera.rotation = 0.0;
  camera.target = {0.0, 0.0};
  camera.offset = {MAP_BORDER_WIDTH, MAP_BORDER_WIDTH};

  consumables.clear();
  obstacles.clear();
  portals.clear();
  projectiles.clear();

  reload_background(game_setup);
}

void Map::update(GameContext &ctx) {
  for (auto &projectile : projectiles) projectile.update(ctx);
  remove_removable(projectiles);
}

void Map::draw(const GameContext &ctx) const {
  int unit_size = ctx.setup.unit_size;

  BeginMode2D(camera);

  DrawTexture(background_texture.texture, 0, 0, Fade(WHITE, 0.1f));

  DrawRectangleLinesEx(Rectangle{-MAP_BORDER_WIDTH, -MAP_BORDER_WIDTH, static_cast<float>(unit_width) * unit_size + (MAP_BORDER_WIDTH * 2.f), static_cast<float>(unit_height) * unit_size + (MAP_BORDER_WIDTH * 2.f)}, MAP_BORDER_WIDTH, BLACK);

  for (const auto &[coord, consumable] : consumables) {
    consumable.draw(ctx);
  }

  for (const auto &[coord, _] : obstacles) {
    DrawRectangleRec({static_cast<float>(coord.x) * unit_size, static_cast<float>(coord.y) * unit_size, static_cast<float>(unit_size), static_cast<float>(unit_size)}, BLACK);
  }

  for (const auto &coords : portals) {
    DrawRectangleRec({static_cast<float>(coords.first.x) * unit_size, static_cast<float>(coords.first.y) * unit_size, static_cast<float>(unit_size), static_cast<float>(unit_size)}, YELLOW);
    DrawRectangleRec({static_cast<float>(coords.second.x) * unit_size, static_cast<float>(coords.second.y) * unit_size, static_cast<float>(unit_size), static_cast<float>(unit_size)}, SKYBLUE);
  }

  for (const auto &projectile : projectiles) {
    projectile.draw(ctx);
  }

  EndMode2D();
}

int Map::get_unit_width() const {
  return unit_width;
}

int Map::get_unit_height() const {
  return unit_height;
}

void Map::add_random_food(GameContext &ctx, int value) {
  auto maybe_coord = get_free_coord(ctx);
  if (!maybe_coord.has_value()) return;

  consumables.emplace(maybe_coord.value(), Consumable{maybe_coord.value(), ConsumableKind::Increaser, value});
}

void Map::add_random_obstacle(GameContext &ctx) {
  auto maybe_coord = get_free_coord(ctx);
  if (!maybe_coord.has_value()) return;

  obstacles.emplace(maybe_coord.value(), 0 /* placeholder for obstacle objects */);
}

void Map::add_random_portal(GameContext &ctx) {
  for (int i = 0; i < RAND_FINDER_MAX_TRY; i++) {
    auto maybe_coord1 = ctx.map.get_free_coord(ctx);
    auto maybe_coord2 = ctx.map.get_free_coord(ctx);

    if (!maybe_coord1.has_value()) return;
    if (!maybe_coord2.has_value()) return;

    if (maybe_coord1.value() == maybe_coord2.value()) continue;

    portals.emplace_back(maybe_coord1.value(), maybe_coord2.value());
    return;
  }
}

std::optional<VectorInt2> Map::get_free_coord(GameContext &ctx) const {
  for (int _ = 0; _ < RAND_FINDER_MAX_TRY; _++) {
    VectorInt2 coord{rand() % unit_width, rand() % unit_height};

    // Check availability;
    if (consumables.contains(coord)) continue;
    if (obstacles.contains(coord)) continue;
    if (ctx.snake.is_coord_on_body(coord)) continue;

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
  UnloadRenderTexture(background_texture);
  background_texture = LoadRenderTexture(unit_width * game_setup.unit_size, unit_height * game_setup.unit_size);

  BeginTextureMode(background_texture);

  for (int i = 0; i <= unit_width; i++) {
    DrawLineEx({static_cast<float>(game_setup.unit_size) * i, 0.f}, {static_cast<float>(game_setup.unit_size) * i, static_cast<float>(unit_height) * game_setup.unit_size}, 2.0, GRAY);
  }
  for (int i = 0; i <= unit_height; i++) {
    DrawLineEx({0.f, static_cast<float>(game_setup.unit_size) * i}, {static_cast<float>(unit_width) * game_setup.unit_size, static_cast<float>(game_setup.unit_size) * i}, 2.0, GRAY);
  }

  EndTextureMode();
}

bool Map::is_coord_steppable(VectorInt2 coord) const {
  if (coord.x < 0) return false;
  if (coord.x >= unit_width) return false;
  if (coord.y < 0) return false;
  if (coord.y >= unit_height) return false;
  if (obstacles.contains(coord)) return false;

  return true;
}

std::optional<VectorInt2> Map::check_portal_end(VectorInt2 coord) const {
  for (const auto &coords : portals) {
    if (coords.first == coord) return coords.second;
    if (coords.second == coord) return coords.first;
  }

  return std::nullopt;
}

void Map::add_projectile(Projectile &&projectile) {
  projectiles.push_back(std::move(projectile));
}

bool Map::out_of_map(VectorInt2 coord) const {
  return coord.x < 0 || coord.y < 0 || coord.x >= unit_width || coord.y >= unit_height;
}

bool Map::check_obstacle_hit_and_destroy(VectorInt2 coord) {
  if (!obstacles.contains(coord)) return false;

  obstacles.extract(coord);
  return true;
}

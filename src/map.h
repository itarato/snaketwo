#pragma once

#include <optional>
#include <unordered_map>
#include <utility>
#include <vector>

#include "consumable.h"
#include "projectile.h"
#include "raylib.h"
#include "util.h"

constexpr float MAP_BORDER_WIDTH{4.f};

struct GameContext;
struct GameSetup;

struct Map {
  Camera2D camera{};

  Map() {
    background_texture = LoadRenderTexture(1, 1);
  }

  void reset(GameSetup const &game_setup);
  void update(GameContext &ctx);
  void draw(const GameContext &ctx) const;
  int get_unit_width() const;
  int get_unit_height() const;
  void add_random_food(GameContext &ctx, int value);
  void add_random_obstacle(GameContext &ctx);
  void add_random_portal(GameContext &ctx);
  std::optional<VectorInt2> get_free_coord(GameContext &ctx) const;
  int food_count() const;
  bool has_food(VectorInt2 coord) const;
  Consumable consume_at(VectorInt2 coord);
  void reload_background(GameSetup const &game_setup);
  bool is_coord_steppable(VectorInt2 coord) const;
  std::optional<VectorInt2> check_portal_end(VectorInt2 coord) const;
  void add_projectile(Projectile &&projectile);
  bool out_of_map(VectorInt2 coord) const;
  bool check_obstacle_hit_and_destroy(VectorInt2 coord);

  private:
  int unit_width{32};
  int unit_height{32};
  std::unordered_map<VectorInt2, Consumable> consumables{};
  std::unordered_map<VectorInt2, int> obstacles{};
  RenderTexture2D background_texture{};
  std::vector<std::pair<VectorInt2, VectorInt2>> portals{};
  std::vector<Projectile> projectiles{};
};

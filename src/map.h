#pragma once

#include <optional>
#include <unordered_map>
#include <vector>

#include "consumable.h"
#include "game_context.h"
#include "obstacle.h"
#include "portal.h"
#include "projectile.h"
#include "pushbox.h"
#include "raylib.h"
#include "respawner.h"
#include "util.h"

constexpr float MAP_BORDER_WIDTH{16.f};

struct GameContext;
struct GameSetup;

struct Map {
  public:
  std::unordered_map<VectorInt2, Consumable> consumables{};
  std::unordered_map<VectorInt2, Obstacle> obstacles{};
  std::vector<Portal> portals{};
  std::vector<Projectile> projectiles{};
  std::vector<PushBox> pushboxes{};
  std::vector<Respawner> respawners{};

  bool is_wrapping_mode{true};

  Map() {
    background_texture = LoadRenderTexture(1, 1);
  }

  void reset(GameSetup const &game_setup);
  void update(GameContext &ctx);
  void draw(const GameContext &ctx) const;
  int get_unit_width() const;
  int get_unit_height() const;
  void add_consumable(Consumable &&);
  void add_random_obstacle(GameContext &ctx);
  void add_portal(GameContext &ctx, VectorInt2 lhs, VectorInt2 rhs);
  std::optional<VectorInt2> get_free_coord(GameContext &ctx) const;
  int food_count() const;
  bool has_food(VectorInt2 coord) const;
  Consumable consume_at(VectorInt2 coord);
  void reload_background(GameSetup const &game_setup);
  bool is_coord_steppable(VectorInt2 coord, const GameContext &ctx) const;
  std::optional<VectorInt2> check_portal_end(VectorInt2 coord) const;
  void add_projectile(Projectile &&projectile);
  bool out_of_map(VectorInt2 coord) const;
  bool check_obstacle_hit_and_destroy(VectorInt2 coord, GameContext &ctx);
  constexpr const std::unordered_map<VectorInt2, Consumable> &get_consumables() const {
    return consumables;
  }
  constexpr const std::vector<Portal> &get_portals() const {
    return portals;
  }
  void clear_state();

  private:
  int unit_width{48};
  int unit_height{32};
  RenderTexture2D background_texture{};
};

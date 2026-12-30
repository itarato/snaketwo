#include "projectile.h"

#include "effects.h"
#include "game_context.h"
#include "map.h"
#include "snake.h"
#include "util.h"

void Projectile::update(GameContext &ctx) {
  if (move_repeater.update_and_check()) {
    // Move.
    VectorInt2 new_coord{coord.x + DIR_OFFSETS[dir][0], coord.y + DIR_OFFSETS[dir][1]};

    if (ctx.map.out_of_map(new_coord)) {
      mark_removable();
      return;
    }

    if (ctx.map.check_obstacle_hit_and_destroy(new_coord, ctx)) {
      // Let's store the snake reference. But how? PTR is not safe. Is reference safe?
      if (ctx.snakes.contains(snake_id)) {
        ctx.snakes.at(snake_id).score++;
      }
      mark_removable();
      return;
    }

    for (auto &[_, snake] : ctx.snakes) {
      if (snake.is_coord_on_body(new_coord) && !snake.is_dead()) {
        mark_removable();
        asset_manager.play_sound(AssetSound::Explosion);
        snake.decrease(1);
        ctx.map_interactors.push_back(std::make_shared<Explosion>(new_coord));
        return;
      }
    }

    coord = new_coord;
  }
}

void Projectile::draw(const GameContext &ctx) const {
  int unit_size = ctx.setup.unit_size;
  DrawRectangleRec({static_cast<float>(coord.x) * unit_size, static_cast<float>(coord.y) * unit_size, static_cast<float>(unit_size), static_cast<float>(unit_size)}, COLOR_BULLET);
}

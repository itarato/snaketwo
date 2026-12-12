#include "projectile.h"

#include "util.h"

void Projectile::update(GameContext &ctx) {
  if (move_repeater.update_and_check()) {
    // Move.
    VectorInt2 new_coord{
            coord.x + DIR_OFFSETS[dir][0],
            coord.y + DIR_OFFSETS[dir][1],
    };

    coord = new_coord;
  }
}

void Projectile::draw(const GameContext &ctx) const {
}

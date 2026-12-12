#include "projectile.h"

void Projectile::update(GameContext &ctx) {
  if (move_repeater.update_and_check()) {
    // Move.
  }
}

void Projectile::draw(GameContext &ctx) const {
}

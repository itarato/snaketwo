#include "respawner.h"

#include <cstdlib>

#include "map.h"

Respawner::Respawner(VectorInt2 coord) : Removable(), coord(coord) {
  angle = rand() % 360;
}

void Respawner::update(GameContext &ctx) {
  if (move_repeater.update_and_check()) {
    angle = (angle + (rand() % 41) + 340) % 360;
    int dir = angle / 90;

    coord.x = (coord.x + DIR_OFFSETS[dir][0] + ctx.map.get_unit_width()) % ctx.map.get_unit_width();
    coord.y = (coord.y + DIR_OFFSETS[dir][1] + ctx.map.get_unit_height()) % ctx.map.get_unit_height();
  }
}

void Respawner::draw(const GameContext &ctx) const {
  int unit_size = ctx.setup.unit_size;

  Rectangle rec{static_cast<float>(coord.x) * unit_size, static_cast<float>(coord.y) * unit_size, static_cast<float>(unit_size), static_cast<float>(unit_size)};
  Color tint(
          static_cast<unsigned char>(GetTime() * 101),
          static_cast<unsigned char>(GetTime() * 125),
          static_cast<unsigned char>(GetTime() * 82),
          255);
  DrawTextureRec(asset_manager.image(AssetImage::Ghost), rec, {rec.x, rec.y}, tint);
}

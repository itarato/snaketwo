#include "snake.h"

#include <utility>

#include "asset_manager.h"
#include "consumable.h"
#include "effects.h"
#include "event_bus.h"
#include "game_context.h"
#include "game_setup.h"
#include "map.h"

void Snake::reset(int init_length, int grow_length) {
  clear_state();

  for (int i = 0; i < init_length; i++) {
    body.emplace_back(start_coord.x, start_coord.y + i);
  }

  this->grow_length = grow_length;
}

void Snake::clear_state() {
  body.clear();
  dead_body.clear();
  score = 0;
  dir = DIR_NORTH;
  ammo = 5;
  result = SnakeResult::Failed;
}

void Snake::update(GameContext &ctx) {
  update__moving(ctx);

  if (is_dead()) {
    update__respawner_checks(ctx);
    return;
  }

  update__eating(ctx);
  update__shooting(ctx);
}

void Snake::draw(const GameContext &ctx) const {
  bool is_head{true};

  for (auto const &unit : body) {
    Vector2 pos{static_cast<float>(unit.x) * ctx.setup.unit_size, static_cast<float>(unit.y) * ctx.setup.unit_size};
    Rectangle rec{pos.x, pos.y, static_cast<float>(ctx.setup.unit_size), static_cast<float>(ctx.setup.unit_size)};

    Color snake_color{SNAKE_COLORS[id]};
    if (is_dead()) snake_color = Fade(DARKGRAY, 0.5f);

    if (is_head) {
      DrawRectangleRec(rec, snake_color);
      DrawTextureRec(asset_manager.image(is_dead() ? AssetImage::HeadDead : AssetImage::Head), rec, pos, WHITE);
    } else {
      DrawRectangleLinesEx(rec, 4, snake_color);

      if (is_dead()) snake_color = ColorLerp(SNAKE_COLORS[id], DARKGRAY, 0.5f);
      DrawRectangleRec({static_cast<float>(unit.x) * ctx.setup.unit_size + 8, static_cast<float>(unit.y) * ctx.setup.unit_size + 8, static_cast<float>(ctx.setup.unit_size) - 16, static_cast<float>(ctx.setup.unit_size) - 16}, snake_color);
    }

    is_head = false;
  }

  if (is_dead()) {
    is_head = true;
    for (auto const &unit : dead_body) {
      Vector2 pos{static_cast<float>(unit.x) * ctx.setup.unit_size, static_cast<float>(unit.y) * ctx.setup.unit_size};
      Rectangle rec{pos.x, pos.y, static_cast<float>(ctx.setup.unit_size), static_cast<float>(ctx.setup.unit_size)};

      Color snake_color = ColorLerp(SNAKE_COLORS[id], DARKGRAY, 0.5f);

      if (is_head) {
        DrawRectangleRec(rec, snake_color);
        DrawTextureRec(asset_manager.image(is_dead() ? AssetImage::HeadDead : AssetImage::Head), rec, pos, WHITE);
      } else {
        DrawRectangleLinesEx(rec, 4, snake_color);
        DrawRectangleRec({static_cast<float>(unit.x) * ctx.setup.unit_size + 8, static_cast<float>(unit.y) * ctx.setup.unit_size + 8, static_cast<float>(ctx.setup.unit_size) - 16, static_cast<float>(ctx.setup.unit_size) - 16}, snake_color);
      }

      is_head = false;
    }
  }
}

bool Snake::is_coord_on_body(VectorInt2 &coord) const {
  for (auto &unit : is_dead() ? dead_body : body) {
    if (unit == coord) {
      return true;
    }
  }

  return false;
}

bool Snake::is_coord_around_head(VectorInt2 &coord, int dist) const {
  VectorInt2 pos{head().x + DIR_OFFSETS[dir][0] * dist, head().y + DIR_OFFSETS[dir][1] * dist};

  return pos.square_distance(coord) <= dist;
}

void Snake::update__moving(GameContext &ctx) {
  static float speed_boost{6.0};

  for (int i = 0; i < 4; i++) {
    if (control->is_key_down(DIR_KEYS[i]) && dir == DIRS[i] && booster_delay.is_timed_out()) {
      move_repeater.advance(GetFrameTime() * speed_boost);
    }
  }

  bool did_turn{false};

  for (int i = 0; i < 4; i++) {
    if (control->is_key_pressed(DIR_KEYS[i]) && dir % 2 != DIRS[i] % 2) {
      dir = DIRS[i];
      did_turn = true;
      booster_delay.reset();
      break;
    }
  }

  bool move_is_scheduled = move_repeater.update_and_check();
  bool pre_schedule_move = !move_is_scheduled && did_turn;

  if (move_is_scheduled || did_turn) {
    VectorInt2 new_coord = VectorInt2(body.front().x + DIR_OFFSETS[dir][0], body.front().y + DIR_OFFSETS[dir][1]);
    if (ctx.map.is_wrapping_mode || is_dead()) {
      new_coord.x = (new_coord.x + ctx.map.get_unit_width()) % ctx.map.get_unit_width();
      new_coord.y = (new_coord.y + ctx.map.get_unit_height()) % ctx.map.get_unit_height();
    }

    if (just_entered_portal) {
      // Prevent looping on portals.
      just_entered_portal = false;
    } else {
      // Check portal.
      auto maybe_portal_coord = ctx.map.check_portal_end(body.front());

      if (maybe_portal_coord.has_value()) {
        new_coord = maybe_portal_coord.value();
        just_entered_portal = true;

        bus.send(Event{.kind = EventKind::PortalWasUsed, .data_int = 0});
      }
    }

    if (!is_dead()) {
      bool hit_something{false};
      if (!ctx.map.is_coord_steppable(new_coord, ctx)) {
        mark_dead("hit obstacle");
        hit_something = true;
      } else {
        if (is_coord_on_body(new_coord)) {
          mark_dead("hit self");
          hit_something = true;
        }
      }

      if (hit_something) {
        ctx.map_interactors.push_back(std::make_shared<Lightning>(head()));
        return;
      }
    }

    bool did_move_fwd{false};
    if (grow_length >= 0) {
      body.push_front(std::move(new_coord));
      did_move_fwd = true;
    }

    if (grow_length <= 0) {
      if (body.size() <= 1) {
        mark_dead("shrunk to death");
        return;
      }

      body.pop_back();
    }

    if (grow_length < 0) {
      grow_length++;

      if (pre_schedule_move) {
        // Pre schedule move cannot wait for passive shrinking.
        body.push_front(std::move(new_coord));
        did_move_fwd = true;
        body.pop_back();
      }
    }
    if (grow_length > 0) grow_length--;


    if (did_turn) {
      move_repeater.restart();
    }

    if (did_move_fwd) {
      if (just_entered_portal) {
        asset_manager.play_sound(AssetSound::Muit);
      } else {
        asset_manager.play_sound(AssetSound::Snup);
      }
    }
  }
}

void Snake::update__eating(GameContext &ctx) {
  if (ctx.map.has_food(body.front())) {
    Consumable consumable = ctx.map.consume_at(body.front());

    switch (consumable.get_kind()) {
      case ConsumableKind::Increaser:
        grow_length += consumable.get_value();
        asset_manager.play_sound(AssetSound::IncreasePickup);
        score += consumable.get_value();
        break;
      case ConsumableKind::Decreaser:
        asset_manager.play_sound(AssetSound::DecreasePickup);
        decrease(consumable.get_value());
        break;
      case ConsumableKind::Ammo:
        ammo += consumable.get_value();
        asset_manager.play_sound(AssetSound::AmmoPickup);
        break;
      default:
        PANIC("Unexpected consumable kind");
        break;
    };
  }
}

void Snake::update__shooting(GameContext &ctx) {
  if (control->is_key_pressed(Key::Shoot)) {
    if (ammo <= 0) {
      asset_manager.play_sound(AssetSound::NoAmmo);
      return;
    }

    ctx.map.add_projectile(Projectile(id, {head().x + DIR_OFFSETS[dir][0], head().y + DIR_OFFSETS[dir][1]}, dir));
    ammo--;
    asset_manager.play_sound(AssetSound::Pew);
  }
}

void Snake::update__respawner_checks(GameContext &ctx) {
  if (!is_dead()) return;

  for (auto &respawner : ctx.map.respawners) {
    if (respawner.coord == head()) {
      respawner.mark_removable();
      respawn();
    }
  }
}

void Snake::respawn() {
  if (!is_dead()) PANIC("Should be dead");

  result = SnakeResult::Failed;
  asset_manager.play_sound(AssetSound::Respawn);
  // TODO animation
  LOG("Snake respawned");
  dead_body.clear();
}

void Snake::decrease(int value) {
  grow_length -= value;
}

void Snake::mark_dead(const char *reason) {
  LOG("Snake died: %s", reason);
  result = SnakeResult::Dead;
  bus.send(Event{.kind = EventKind::SnakeDied, .data_int = id});
  dead_body = body;
  score = 0;
  grow_length = 0;
}

VectorInt2 Snake::head() const {
  return body.front();
}

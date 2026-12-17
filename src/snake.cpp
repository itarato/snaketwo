#include "snake.h"

#include <utility>

#include "asset_manager.h"
#include "consumable.h"
#include "event_bus.h"
#include "game_context.h"
#include "game_setup.h"
#include "map.h"

void Snake::reset(Map &map) {
  body.clear();

  body.emplace_back(map.get_unit_width() / 2, map.get_unit_width() / 2);
  // body.emplace_back(0, i);

  grow_length = 2;
  dir = DIR_NORTH;
}

void Snake::update(GameContext &ctx) {
  update_moving(ctx);
  update_eating(ctx);
  update_shooting(ctx);
}

void Snake::draw(const GameContext &ctx) const {
  Color color_border;
  Color color_fill;
  bool is_head{true};

  for (auto const &unit : body) {
    if (is_head) {
      color_border = PURPLE;
      color_fill = DARKPURPLE;
    } else {
      color_border = BLUE;
      color_fill = DARKBLUE;
    }

    Vector2 pos{static_cast<float>(unit.x) * ctx.setup.unit_size, static_cast<float>(unit.y) * ctx.setup.unit_size};
    Rectangle rec{pos.x, pos.y, static_cast<float>(ctx.setup.unit_size), static_cast<float>(ctx.setup.unit_size)};

    if (is_head) {
      DrawRectangleRec(rec, BEIGE);
      DrawTextureRec(asset_manager.image(AssetImage::Head), rec, pos, WHITE);
    } else {
      DrawRectangleLinesEx(rec, 4, BEIGE);
      DrawRectangleRec({static_cast<float>(unit.x) * ctx.setup.unit_size + 8, static_cast<float>(unit.y) * ctx.setup.unit_size + 8, static_cast<float>(ctx.setup.unit_size) - 16, static_cast<float>(ctx.setup.unit_size) - 16}, BEIGE);
    }

    is_head = false;
  }
}

bool Snake::is_coord_on_body(VectorInt2 &coord) const {
  for (auto &unit : body) {
    if (unit == coord) {
      return true;
    }
  }

  return false;
}

void Snake::update_moving(GameContext &ctx) {
  static float speed_boost{6.0};

  for (int i = 0; i < 4; i++) {
    if (IsKeyDown(DIR_KEYS[i]) && dir == DIRS[i] && booster_delay.is_timed_out()) {
      move_repeater.advance(GetFrameTime() * speed_boost);
    }
  }

  bool did_turn{false};

  for (int i = 0; i < 4; i++) {
    if (IsKeyPressed(DIR_KEYS[i]) && dir % 2 != DIRS[i] % 2) {
      dir = DIRS[i];
      did_turn = true;
      booster_delay.reset();
    }
  }

  bool move_is_scheduled = move_repeater.update_and_check();
  bool pre_schedule_move = !move_is_scheduled && did_turn;

  if (move_is_scheduled || did_turn) {
    VectorInt2 new_coord = VectorInt2(body.front().x + DIR_OFFSETS[dir][0], body.front().y + DIR_OFFSETS[dir][1]);

    if (just_entered_portal) {
      // Prevent looping on portals.
      just_entered_portal = false;
    } else {
      // Check portal.
      auto maybe_portal_coord = ctx.map.check_portal_end(body.front());

      if (maybe_portal_coord.has_value()) {
        new_coord = maybe_portal_coord.value();
        just_entered_portal = true;
      }
    }

    bool hit_something{false};
    if (!ctx.map.is_coord_steppable(new_coord)) {
      hit_something = true;
    } else {
      if (is_coord_on_body(new_coord)) {
        hit_something = true;
      }
    }

    if (hit_something) {
      mark_dead("hit rock");
      return;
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

void Snake::update_pushboxes(GameContext &ctx) {
}

void Snake::update_eating(GameContext &ctx) {
  if (ctx.map.has_food(body.front())) {
    Consumable consumable = ctx.map.consume_at(body.front());

    switch (consumable.get_kind()) {
      case ConsumableKind::Increaser:
        grow_length += consumable.get_value();
        asset_manager.play_sound(AssetSound::Blip);
        break;
      case ConsumableKind::Decreaser:
        grow_length -= consumable.get_value();
        asset_manager.play_sound(AssetSound::Zupp);
        break;
      case ConsumableKind::Ammo:
        ammo += consumable.get_value();
        asset_manager.play_sound(AssetSound::Pimbum);
        break;
      default:
        PANIC("Unexpected consumable kind");
        break;
    };

    bus.send(Event{.kind = EventKind::SnakeConsumeFood, .data_int = consumable.get_value()});
  }
}

void Snake::update_shooting(GameContext &ctx) {
  if (ammo <= 0) return;

  if (IsKeyPressed(KEY_SPACE)) {
    ctx.map.add_projectile(Projectile(body.front(), dir));
    ammo--;
    asset_manager.play_sound(AssetSound::Pew);
  }
}

void Snake::mark_dead(const char *reason) {
  LOG("Snake died: %s", reason);
  bus.send(Event{.kind = EventKind::SnakeDied, .data_int = 0});
}

VectorInt2 Snake::head() const {
  return body.front();
}

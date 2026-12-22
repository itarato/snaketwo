#pragma once

#include <memory>
#include <string>
#include <vector>

#include "game_context.h"
#include "mod.h"
#include "mods/consumable_mod.h"
#include "mods/obstacle_mod.h"
#include "snake.h"
#include "util.h"

struct LevelGoal {
  std::string title{};

  LevelGoal(std::string title) : title(title) {}
  ~LevelGoal() = default;

  virtual bool is_goal_reached(const GameContext &ctx) const = 0;
};

struct LevelGoal__SnakeLength : LevelGoal {
  LevelGoal__SnakeLength(size_t length, std::string title, bool is_gte) : LevelGoal(title), length(length), is_gte(is_gte) {}

  bool is_goal_reached(const GameContext &ctx) const {
    if (is_gte) {
      return ctx.snake.length() >= length;
    } else {
      return ctx.snake.length() <= length;
    }
  }

  private:
  size_t length;
  bool is_gte;
};

struct LevelGoal__Score : LevelGoal {
  LevelGoal__Score(int score, std::string title) : LevelGoal(title), score(score) {}

  bool is_goal_reached(const GameContext &ctx) const {
    return ctx.score >= score;
  }

  private:
  int score;
};

struct LevelMaker {
  bool has_fog_of_war{false};
  std::vector<std::shared_ptr<Mod>> mods{};
  VectorInt2 map_size{32, 32};
  int snake_size{3};
  std::shared_ptr<LevelGoal> goal;
  bool is_wrapping_mode{false};

  LevelMaker(std::shared_ptr<LevelGoal> goal) : goal(goal) {}
};

struct LevelManager {
  std::vector<LevelMaker> levels{};

  LevelManager() {
    levels.emplace_back(std::make_shared<LevelGoal__SnakeLength>(16, "Grow to length of 16", true));
    levels[0].map_size = VectorInt2{24, 12};
    levels[0].mods.emplace_back(std::make_shared<SameCountConsumableMod>(ConsumableKind::Increaser, 1, 2, 4));

    levels.emplace_back(std::make_shared<LevelGoal__SnakeLength>(32, "Grow to length of 32", true));
    levels[1].map_size = VectorInt2{20, 8};
    levels[1].mods.emplace_back(std::make_shared<SameCountConsumableMod>(ConsumableKind::Increaser, 1, 2, 4));
    levels[1].snake_size = 1;

    levels.emplace_back(std::make_shared<LevelGoal__SnakeLength>(3, "Shrink to length of 3", false));
    levels[2].map_size = VectorInt2{20, 16};
    levels[2].mods.emplace_back(std::make_shared<SameCountConsumableMod>(ConsumableKind::Decreaser, 1, 2, 4));
    levels[2].snake_size = 32;

    levels.emplace_back(std::make_shared<LevelGoal__Score>(12, "Hit 12 rocks"));
    levels[3].map_size = VectorInt2{20, 30};
    levels[3].mods.emplace_back(std::make_shared<SameCountConsumableMod>(ConsumableKind::Ammo, 1, 3, 3));
    levels[3].mods.emplace_back(std::make_shared<ObstacleMod>());
  }
};

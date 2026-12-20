#pragma once

#include <memory>
#include <string>
#include <vector>

#include "game_context.h"
#include "mod.h"
#include "mods/consumable_mod.h"
#include "snake.h"
#include "util.h"

struct LevelGoal {
  std::string title{};

  LevelGoal(std::string title) : title(title) {}
  ~LevelGoal() = default;

  virtual bool is_goal_reached(const GameContext &ctx) const = 0;
};

struct LevelGoal__SnakeLength : LevelGoal {
  LevelGoal__SnakeLength(size_t length, std::string title) : LevelGoal(title), length(length) {}

  bool is_goal_reached(const GameContext &ctx) const {
    return ctx.snake.length() >= length;
  }

  private:
  size_t length;
};

struct LevelMaker {
  bool has_fog_of_war{false};
  std::vector<std::shared_ptr<Mod>> mods{};
  VectorInt2 map_size{32, 32};
  std::shared_ptr<LevelGoal> goal;

  LevelMaker(std::shared_ptr<LevelGoal> goal) : goal(goal) {}
};

struct LevelManager {
  std::vector<LevelMaker> levels{};

  LevelManager() {
    levels.emplace_back(std::make_shared<LevelGoal__SnakeLength>(16, "Reach length of 16"));
    levels[0].map_size = VectorInt2{24, 12};
    levels[0].mods.emplace_back(std::make_shared<SameCountConsumableMod>(ConsumableKind::Increaser, 1, 2, 4));

    levels.emplace_back(std::make_shared<LevelGoal__SnakeLength>(32, "Reach length of 32"));
    levels[1].map_size = VectorInt2{20, 8};
    levels[1].mods.emplace_back(std::make_shared<SameCountConsumableMod>(ConsumableKind::Increaser, 1, 2, 4));
  }
};

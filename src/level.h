#pragma once

#include <memory>
#include <string>
#include <vector>

#include "game_context.h"
#include "mod.h"
#include "mods/consumable_mod.h"
#include "mods/obstacle_mod.h"
#include "mods/portal_mod.h"
#include "snake.h"
#include "util.h"

struct LevelGoal {
  LevelGoal() {}
  ~LevelGoal() = default;

  virtual bool is_goal_reached(const GameContext &ctx) const = 0;
  virtual bool is_goal_failed(const GameContext &ctx) const = 0;

  virtual void reset() {}
};

struct LevelGoal__SnakeLength : LevelGoal {
  LevelGoal__SnakeLength(size_t length, bool is_gte) : LevelGoal(), length(length), is_gte(is_gte) {}

  bool is_goal_reached(const GameContext &ctx) const {
    if (is_gte) {
      return ctx.snake.length() >= length;
    } else {
      return ctx.snake.length() <= length;
    }
  }

  bool is_goal_failed(const GameContext &) const {
    return false;
  }

  private:
  size_t length;
  bool is_gte;
};

struct LevelGoal__Score : LevelGoal {
  LevelGoal__Score(int score) : LevelGoal(), score(score) {}

  bool is_goal_reached(const GameContext &ctx) const {
    return ctx.score >= score;
  }

  bool is_goal_failed(const GameContext &) const {
    return false;
  }

  private:
  int score;
};

enum class LevelGoalTimeoutMode {
  AchieveBefore,
  SurviveAfter,
};

struct LevelGoal__Timeout : LevelGoal {
  LevelGoal__Timeout(double t, LevelGoalTimeoutMode mode) : LevelGoal(), timeout(t), mode(mode) {}

  bool is_goal_reached(const GameContext &) const {
    if (mode == LevelGoalTimeoutMode::AchieveBefore) {
      return !timeout.is_timed_out();
    } else if (mode == LevelGoalTimeoutMode::SurviveAfter) {
      return timeout.is_timed_out();
    }

    PANIC("Unreachable");
    return false;
  }

  bool is_goal_failed(const GameContext &) const {
    if (mode == LevelGoalTimeoutMode::AchieveBefore) {
      return timeout.is_timed_out();
    }

    return false;
  }

  void reset() {
    timeout.reset();
  }

  private:
  Timeout timeout;
  LevelGoalTimeoutMode mode;
};

struct LevelGoal__And : LevelGoal {
  LevelGoal__And(std::shared_ptr<LevelGoal> lhs, std::shared_ptr<LevelGoal> rhs) : LevelGoal(), lhs(lhs), rhs(rhs) {}

  bool is_goal_reached(const GameContext &ctx) const {
    return lhs->is_goal_reached(ctx) && rhs->is_goal_reached(ctx);
  }

  bool is_goal_failed(const GameContext &ctx) const {
    return lhs->is_goal_failed(ctx) || rhs->is_goal_failed(ctx);
  }

  void reset() {
    lhs->reset();
    rhs->reset();
  }

  private:
  std::shared_ptr<LevelGoal> lhs;
  std::shared_ptr<LevelGoal> rhs;
};

struct LevelMaker {
  std::shared_ptr<LevelGoal> goal;
  std::string title;
  bool has_fog_of_war{false};
  std::vector<std::shared_ptr<Mod>> mods{};
  VectorInt2 map_size{32, 32};
  int snake_size{3};
  bool is_wrapping_mode{true};

  LevelMaker(std::shared_ptr<LevelGoal> goal, std::string title) : goal(goal), title(title) {}
};

struct LevelManager {
  std::vector<LevelMaker> levels{};

  LevelManager() {
    levels.emplace_back(std::make_shared<LevelGoal__SnakeLength>(16, true), "Grow to length of 16");
    levels[0].map_size = VectorInt2{24, 12};
    levels[0].mods.emplace_back(std::make_shared<SameCountConsumableMod>(ConsumableKind::Increaser, 1, 2, 4));

    levels.emplace_back(std::make_shared<LevelGoal__SnakeLength>(32, true), "Grow to length of 32");
    levels[1].map_size = VectorInt2{20, 8};
    levels[1].mods.emplace_back(std::make_shared<SameCountConsumableMod>(ConsumableKind::Increaser, 1, 2, 4));
    levels[1].snake_size = 1;

    levels.emplace_back(std::make_shared<LevelGoal__SnakeLength>(3, false), "Shrink to length of 3");
    levels[2].map_size = VectorInt2{20, 16};
    levels[2].mods.emplace_back(std::make_shared<SameCountConsumableMod>(ConsumableKind::Decreaser, 1, 2, 4));
    levels[2].snake_size = 32;

    levels.emplace_back(std::make_shared<LevelGoal__Score>(12), "Hit 12 rocks");
    levels[3].map_size = VectorInt2{20, 30};
    levels[3].mods.emplace_back(std::make_shared<SameCountConsumableMod>(ConsumableKind::Ammo, 1, 3, 3));
    levels[3].mods.emplace_back(std::make_shared<ObstacleMod>());
    levels[3].is_wrapping_mode = false;

    levels.emplace_back(
            std::make_shared<LevelGoal__And>(std::make_shared<LevelGoal__Score>(16), std::make_shared<LevelGoal__Timeout>(30.0, LevelGoalTimeoutMode::AchieveBefore)),
            "Get 16 points under 30 seconds");
    levels[4].map_size = VectorInt2{64, 32};
    levels[4].mods.emplace_back(std::make_shared<SameCountConsumableMod>(ConsumableKind::Increaser, 1, 2, 4));
    levels[4].mods.emplace_back(std::make_shared<ObstacleMod>());
    levels[4].mods.emplace_back(std::make_shared<PortalMod>());
    levels[4].is_wrapping_mode = false;
  }
};

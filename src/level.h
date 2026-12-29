#pragma once

#include <memory>
#include <string>
#include <unordered_set>

#include "game_context.h"
#include "map.h"
#include "mod.h"
#include "mods/consumable_mod.h"
#include "mods/obstacle_mod.h"
#include "mods/portal_mod.h"
#include "mods/pushbox_mod.h"
#include "snake.h"
#include "util.h"

struct LevelGoal {
  LevelGoal() {}
  ~LevelGoal() = default;

  virtual std::unordered_set<int> succeeded(const GameContext &ctx) const = 0;
  virtual std::unordered_set<int> failed(const GameContext &ctx) const = 0;

  virtual void reset() {}
};

struct LevelGoal__SnakeLength : LevelGoal {
  LevelGoal__SnakeLength(size_t length, bool is_gte) : LevelGoal(), length(length), is_gte(is_gte) {}

  std::unordered_set<int> succeeded(const GameContext &ctx) const {
    std::unordered_set<int> out{};

    for (const auto &[id, snake] : ctx.snakes) {
      if (is_gte) {
        if (snake.length() >= length) out.insert(id);
      } else {
        if (snake.length() <= length) out.insert(id);
      }
    }

    return out;
  }

  std::unordered_set<int> failed(const GameContext &) const {
    return {};
  }

  private:
  size_t length;
  bool is_gte;
};

struct LevelGoal__Score : LevelGoal {
  LevelGoal__Score(int score) : LevelGoal(), score(score) {}

  std::unordered_set<int> succeeded(const GameContext &ctx) const {
    std::unordered_set<int> out{};

    for (const auto &[id, snake] : ctx.snakes) {
      if (snake.score >= score) out.insert(id);
    }

    return out;
  }

  std::unordered_set<int> failed(const GameContext &) const {
    return {};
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

  std::unordered_set<int> succeeded(const GameContext &ctx) const {
    std::unordered_set<int> out{};
    bool completed{false};

    if (mode == LevelGoalTimeoutMode::AchieveBefore) {
      completed = !timeout.is_timed_out();
    } else if (mode == LevelGoalTimeoutMode::SurviveAfter) {
      completed = timeout.is_timed_out();
    }

    if (completed) {
      for (const auto &[id, _] : ctx.snakes) out.insert(id);
    }

    return out;
  }

  std::unordered_set<int> failed(const GameContext &ctx) const {
    std::unordered_set<int> out{};
    if (mode == LevelGoalTimeoutMode::AchieveBefore) {
      if (timeout.is_timed_out()) {
        for (const auto &[id, _] : ctx.snakes) out.insert(id);
      }
    }

    return out;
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

  std::unordered_set<int> succeeded(const GameContext &ctx) const {
    std::unordered_set<int> out{};

    const auto lhs_result = lhs->succeeded(ctx);
    const auto rhs_result = rhs->succeeded(ctx);

    for (const auto &[id, _] : ctx.snakes) {
      if (lhs_result.contains(id) && rhs_result.contains(id)) out.insert(id);
    }

    return out;
  }

  std::unordered_set<int> failed(const GameContext &ctx) const {
    std::unordered_set<int> out{};

    const auto lhs_result = lhs->succeeded(ctx);
    const auto rhs_result = rhs->succeeded(ctx);

    for (const auto &[id, _] : ctx.snakes) {
      if (lhs_result.contains(id) || rhs_result.contains(id)) out.insert(id);
    }

    return out;
  }

  void reset() {
    lhs->reset();
    rhs->reset();
  }

  private:
  std::shared_ptr<LevelGoal> lhs;
  std::shared_ptr<LevelGoal> rhs;
};

struct LevelGoal__PushboxesInPlace : LevelGoal {
  LevelGoal__PushboxesInPlace() : LevelGoal() {}

  std::unordered_set<int> succeeded(const GameContext &ctx) const {
    for (const auto &pb : ctx.map.pushboxes) {
      if (!pb.is_solved()) return {};
    }

    std::unordered_set<int> out{};
    for (const auto &[id, _] : ctx.snakes) out.insert(id);
    return out;
  }

  std::unordered_set<int> failed(const GameContext &) const {
    return {};
  }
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

  void reset() {
    for (auto &mod : mods) mod->reset();
  }
};

struct LevelManager {
  std::vector<LevelMaker> levels{};

  LevelManager() {
    int i = 0;

    levels.emplace_back(std::make_shared<LevelGoal__SnakeLength>(16, true), "Grow to length of 16");
    levels[i].map_size = VectorInt2{24, 12};
    levels[i].mods.emplace_back(std::make_shared<SameCountConsumableMod>(ConsumableKind::Increaser, 1, 2, 4));
    i++;

    levels.emplace_back(std::make_shared<LevelGoal__SnakeLength>(32, true), "Grow to length of 32");
    levels[i].map_size = VectorInt2{20, 8};
    levels[i].mods.emplace_back(std::make_shared<SameCountConsumableMod>(ConsumableKind::Increaser, 1, 2, 4));
    levels[i].snake_size = 1;
    i++;

    levels.emplace_back(std::make_shared<LevelGoal__SnakeLength>(3, false), "Shrink to length of 3");
    levels[i].map_size = VectorInt2{20, 16};
    levels[i].mods.emplace_back(std::make_shared<SameCountConsumableMod>(ConsumableKind::Decreaser, 1, 2, 4));
    levels[i].snake_size = 32;
    i++;

    levels.emplace_back(std::make_shared<LevelGoal__Score>(12), "Hit 12 rocks");
    levels[i].map_size = VectorInt2{20, 30};
    levels[i].mods.emplace_back(std::make_shared<SameCountConsumableMod>(ConsumableKind::Ammo, 1, 3, 3));
    levels[i].mods.emplace_back(std::make_shared<ObstacleMod>());
    levels[i].is_wrapping_mode = false;
    i++;

    levels.emplace_back(
            std::make_shared<LevelGoal__And>(std::make_shared<LevelGoal__Score>(16), std::make_shared<LevelGoal__Timeout>(30.0, LevelGoalTimeoutMode::AchieveBefore)),
            "Get 16 points under 30 seconds");
    levels[i].map_size = VectorInt2{64, 32};
    levels[i].mods.emplace_back(std::make_shared<SameCountConsumableMod>(ConsumableKind::Increaser, 1, 2, 4));
    levels[i].mods.emplace_back(std::make_shared<ObstacleMod>());
    levels[i].mods.emplace_back(std::make_shared<PortalMod>());
    levels[i].is_wrapping_mode = false;
    i++;

    levels.emplace_back(
            std::make_shared<LevelGoal__PushboxesInPlace>(),
            "Put the box to its place");
    levels[i].map_size = VectorInt2{20, 20};
    levels[i].mods.emplace_back(std::make_shared<PushBoxMod>(1));
    levels[i].is_wrapping_mode = false;
    i++;

    levels.emplace_back(
            std::make_shared<LevelGoal__SnakeLength>(2, true),
            "Find the food");
    levels[i].map_size = VectorInt2{96, 48};
    levels[i].mods.emplace_back(std::make_shared<OneTimeObstacleMod>(576));
    levels[i].mods.emplace_back(std::make_shared<SameCountConsumableMod>(ConsumableKind::Increaser, 1, 1, 1));
    levels[i].is_wrapping_mode = false;
    levels[i].has_fog_of_war = true;
    levels[i].snake_size = 1;
    i++;

    levels.emplace_back(
            std::make_shared<LevelGoal__PushboxesInPlace>(),
            "Put all boxes to its place");
    levels[i].map_size = VectorInt2{32, 32};
    levels[i].mods.emplace_back(std::make_shared<PushBoxMod>(3));
    levels[i].mods.emplace_back(std::make_shared<ObstacleMod>());
    levels[i].mods.emplace_back(std::make_shared<PortalMod>());
    levels[i].mods.emplace_back(std::make_shared<SameCountConsumableMod>(ConsumableKind::Increaser, 1, 2, 4));
    levels[i].mods.emplace_back(std::make_shared<SameCountConsumableMod>(ConsumableKind::Decreaser, 1, 2, 4));
    levels[i].mods.emplace_back(std::make_shared<SameCountConsumableMod>(ConsumableKind::Ammo, 1, 2, 4));
    levels[i].is_wrapping_mode = false;
    levels[i].has_fog_of_war = true;
    i++;
  }
};

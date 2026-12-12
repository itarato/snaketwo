#include "util.h"

#include <algorithm>

bool Repeater::update_and_check() {
  timer += GetTime() - world_elapsed;
  world_elapsed = GetTime();

  if (timer >= interval) {
    timer = 0.0;
    return true;
  }

  return false;
}

void Repeater::restart() {
  timer = 0.0;
}

void Repeater::advance(double value) {
  timer += value;
}

void Timeout::reset() {
  deadline = GetTime() + length;
}

bool Timeout::is_timed_out() {
  return GetTime() >= deadline;
}

bool VectorInt2::operator==(const VectorInt2 &other) const {
  return x == other.x && y == other.y;
}

template<typename T>
void remove_removable(std::vector<T> &items) {
  items.erase(std::remove_if(items.begin(), items.end(),
                             [](const auto &e) { return e.is_killed(); }),
              items.end());
}

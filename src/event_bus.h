#pragma once

#include <deque>

enum class EventKind {
  SnakeConsumeFood,
  SnakeDied,
};

struct Event {
  EventKind kind;
  union {
    int data_int;
  };
};

struct EventBus {
  EventBus() = default;

  void send(Event &&event) {
    events.emplace_back(std::move(event));
  }

  std::deque<Event> &get_events() {
    return events;
  }

  void reset() {
    events.clear();
  }

  private:
  std::deque<Event> events{};
};

static EventBus bus{};

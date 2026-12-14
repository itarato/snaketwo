#pragma once

#include <deque>

enum class EventKind {
  SnakeConsumeFood,
  SnakeDied,
  GameTransitionOver,
};

struct Event {
  EventKind kind;
  union {
    int data_int;
  };
};

struct EventBus {
  EventBus() = default;

  void send(Event &&event);
  std::deque<Event> &get_events();
  void reset();

  private:
  std::deque<Event> events{};
};

extern EventBus bus;

#include "event_bus.h"

#include <utility>

void EventBus::send(Event &&event) {
  events.emplace_back(std::move(event));
}

std::deque<Event> &EventBus::get_events() {
  return events;
}

void EventBus::reset() {
  events.clear();
}

EventBus bus{};

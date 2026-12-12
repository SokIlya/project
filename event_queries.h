#pragma once

#include <algorithm>
#include <concepts>
#include <memory>
#include <tuple>
#include <vector>

#include "events.h"

template <typename Predicate>
concept EventPredicate = requires(Predicate& predicate, const Event& event) {
  { predicate(event) } -> std::convertible_to<bool>;
};

template <EventPredicate Predicate>
std::vector<const Event*> filter_events(
    const std::vector<std::unique_ptr<Event>>& events, Predicate predicate) {
  std::vector<const Event*> result;
  for (const auto& entry : events) {
    const Event& event{*entry};
    if (predicate(event)) {
      result.push_back(&event);
    }
  }
  return result;
}

template <typename Key>
void sort_events(std::vector<const Event*>& events, Key key) {
  std::sort(events.begin(), events.end(),
            [&key](const Event* left, const Event* right) {
              return key(*left) < key(*right);
            });
}

inline std::vector<const Event*> list_events(
    const std::vector<std::unique_ptr<Event>>& events) {
  auto result{filter_events(events, [](const Event&) { return true; })};

  sort_events(result, [](const Event& event) {
    const auto& date{event.datetime};
    return std::make_tuple(date.month, date.day, date.hour, date.minute,
                           event.id);
  });

  return result;
}

inline std::vector<const Event*> list_priority_events(
    const std::vector<std::unique_ptr<Event>>& events) {
  auto result{filter_events(
      events, [](const Event& event) { return event.priority >= 8; })};

  sort_events(result, [](const Event& event) { return -event.priority; });
  return result;
}

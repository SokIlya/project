#pragma once

#include <algorithm>
#include <chrono>
#include <concepts>
#include <memory>
#include <tuple>
#include <vector>

#include "errors.h"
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

template <EventPredicate Predicate>
std::vector<const Event*> list_events(
    const std::vector<std::unique_ptr<Event>>& events, Predicate predicate) {
  auto result{filter_events(events, predicate)};

  sort_events(result, [](const Event& event) {
    const auto& date{event.datetime};
    return std::make_tuple(date.year, date.month, date.day, date.hour,
                           date.minute, event.id);
  });

  return result;
}

inline std::vector<const Event*> list_events(
    const std::vector<std::unique_ptr<Event>>& events) {
  return list_events(events, [](const Event&) { return true; });
}

inline std::chrono::sys_days first_week_monday(int year) {
  using namespace std::chrono;
  sys_days january_fourth{std::chrono::year{year} / January / 4};
  weekday day{january_fourth};
  return january_fourth - (day - Monday);
}

inline std::vector<const Event*> list_week_events(
    const std::vector<std::unique_ptr<Event>>& events, int year, int week) {
  using namespace std::chrono;
  if (year < 1 || year > 9999 || week < 1 || week > 53) {
    throw ValidationError("invalid year or week");
  }
  auto monday = first_week_monday(year) + weeks{week - 1};
  if (monday >= first_week_monday(year + 1)) {
    throw ValidationError("this year has only 52 weeks");
  }

  return list_events(events, [monday](const Event& event) {
    sys_days date{event.datetime.date()};
    return date >= monday && date < monday + weeks{1};
  });
}

inline std::vector<const Event*> list_priority_events(
    const std::vector<std::unique_ptr<Event>>& events, int min_priority = 8,
    int max_priority = 10) {
  if (min_priority < 0 || max_priority > 10 || min_priority > max_priority) {
    throw ValidationError("expected 0 <= min priority <= max priority <= 10");
  }
  auto in_range = [min_priority, max_priority](const Event& event) {
    return event.priority >= min_priority && event.priority <= max_priority;
  };
  auto result{filter_events(events, in_range)};

  sort_events(result, [](const Event& event) {
    const auto& date{event.datetime};
    return std::make_tuple(-event.priority, date.year, date.month, date.day,
                           date.hour, date.minute, event.id);
  });
  return result;
}

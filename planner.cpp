#include "planner.h"

#include <algorithm>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "errors.h"
#include "event_queries.h"

Planner::Planner() = default;

Planner::~Planner() = default;

void Planner::create(const std::string& path) {
  if (database != nullptr) {
    throw StorageError("have active connection");
  }

  auto guard =
      std::make_unique<DatabaseGuard>(path, DatabaseGuard::Mode::create);
  registry.replace({});
  database = std::move(guard);
  unsaved_changes = false;
}

void Planner::connect(const std::string& path) {
  if (database != nullptr) {
    throw StorageError("have active connection");
  }

  auto guard = std::make_unique<DatabaseGuard>(path);
  std::vector<std::unique_ptr<Event>> buffer;
  guard->load(buffer);

  registry.replace(std::move(buffer));

  database = std::move(guard);
  unsaved_changes = false;
}

void Planner::add(std::unique_ptr<Event> event) {
  if (database == nullptr) {
    throw StorageError("no connection to add");
  }
  if (event == nullptr) {
    throw AddEventError("event is nullptr");
  }
  event->validate();

  const auto& events = registry.events();
  auto found = std::find_if(
      events.begin(), events.end(),
      [&event](const auto& existing) { return existing->id == event->id; });
  if (found != events.end()) {
    throw AddEventError("id already exists");
  }

  registry.add(std::move(event));
  unsaved_changes = true;
}

void Planner::remove(int id) {
  if (database == nullptr) {
    throw StorageError("no connection to remove");
  }
  if (id <= 0) {
    throw RemoveEventError("id must be > 0");
  }

  const auto& events = registry.events();
  auto found =
      std::find_if(events.begin(), events.end(),
                   [id](const auto& event) { return event->id == id; });
  if (found == events.end()) {
    throw RemoveEventError("id not found");
  }

  registry.remove(static_cast<std::size_t>(found - events.begin()));
  unsaved_changes = true;
}

const std::vector<std::unique_ptr<Event>>& Planner::events_for_list() const {
  if (database == nullptr) {
    throw StorageError("no connection to list");
  }
  return registry.events();
}

std::vector<const Event*> Planner::list() const {
  return list_events(events_for_list());
}

std::vector<const Event*> Planner::list_date(const Datetime& date) const {
  return list_events(events_for_list(), [&date](const Event& event) {
    return event.datetime.date() == date.date();
  });
}

std::vector<const Event*> Planner::list_week(int year, int week) const {
  return list_week_events(events_for_list(), year, week);
}

std::vector<const Event*> Planner::list_type(const std::string& type) const {
  if (type != "lesson" && type != "deadline" && type != "exam" &&
      type != "personal_task") {
    throw ValidationError("unknown event type");
  }
  return list_events(events_for_list(), [&type](const Event& event) {
    return event.type() == type;
  });
}

std::vector<const Event*> Planner::list_priorities(int min_priority,
                                                   int max_priority) const {
  return list_priority_events(events_for_list(), min_priority, max_priority);
}

Event& Planner::event_for_update(int id) {
  if (database == nullptr) {
    throw StorageError("no connection to update");
  }
  if (id <= 0) {
    throw UpdateEventError("id must be > 0");
  }

  const auto& events = registry.events();
  auto found =
      std::find_if(events.begin(), events.end(),
                   [id](const auto& event) { return event->id == id; });
  if (found == events.end()) {
    throw UpdateEventError("id not found");
  }

  return registry[static_cast<std::size_t>(found - events.begin())];
}

void Planner::save_changes() {
  if (database == nullptr) {
    throw StorageError("no connection to save");
  }

  database->save_changes(registry.events());
  unsaved_changes = false;
}

void Planner::disconnect() {
  database.reset();
  registry.replace({});
  unsaved_changes = false;
}

bool Planner::is_connected() const { return database != nullptr; }

bool Planner::has_unsaved_changes() const { return unsaved_changes; }

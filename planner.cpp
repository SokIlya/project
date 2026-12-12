#include "planner.h"

#include <algorithm>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "errors.h"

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

void Planner::update(int id, const std::string& str_field,
                     const std::string& new_value) {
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

  Event& event = registry[static_cast<std::size_t>(found - events.begin())];

  std::string* field = nullptr;

  if (str_field == "teacher") {
    if (auto* lesson = dynamic_cast<Lesson*>(&event)) {
      field = &lesson->teacher;
    }

  } else if (str_field == "subject") {
    if (auto* lesson = dynamic_cast<Lesson*>(&event)) {
      field = &lesson->subject;
    } else if (auto* deadline = dynamic_cast<Deadline*>(&event)) {
      field = &deadline->subject;
    } else if (auto* exam = dynamic_cast<Exam*>(&event)) {
      field = &exam->subject;
    }

  } else if (str_field == "place") {
    if (auto* exam = dynamic_cast<Exam*>(&event)) {
      field = &exam->place;
    }

  } else if (str_field == "name") {
    if (auto* task = dynamic_cast<PersonalTask*>(&event)) {
      field = &task->name;
    }

  } else {
    throw UpdateEventError("unknown string field");
  }

  if (field == nullptr) {
    throw UpdateEventError("argument unavailable");
  }

  std::string old_value = *field;
  try {
    *field = new_value;
    event.validate();
  } catch (const ValidationError&) {
    field->swap(old_value);
    throw;
  }
  unsaved_changes = true;
}

void Planner::update(int id, const std::string& int_field, int new_value) {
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

  Event& event = registry[static_cast<std::size_t>(found - events.begin())];

  int* field = nullptr;

  if (int_field == "priority") {
    field = &event.priority;

  } else if (int_field == "duration") {
    if (auto* lesson = dynamic_cast<Lesson*>(&event)) {
      field = &lesson->duration;
    } else {
      throw UpdateEventError("argument unavailable");
    }

  } else if (int_field == "day") {
    field = &event.datetime.day;

  } else if (int_field == "month") {
    field = &event.datetime.month;

  } else if (int_field == "hour") {
    field = &event.datetime.hour;

  } else if (int_field == "minute") {
    field = &event.datetime.minute;

  } else {
    throw UpdateEventError("unknown int field");
  }

  int old_value = *field;
  try {
    *field = new_value;
    event.validate();
  } catch (const ValidationError&) {
    *field = old_value;
    throw;
  }
  unsaved_changes = true;
}

void Planner::update(int id, const std::string& bool_field, bool new_value) {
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

  Event& event = registry[static_cast<std::size_t>(found - events.begin())];

  if (bool_field != "done") {
    throw UpdateEventError("unknown bool field");
  }

  bool* field = nullptr;

  if (auto* deadline = dynamic_cast<Deadline*>(&event)) {
    field = &deadline->done;

  } else if (auto* task = dynamic_cast<PersonalTask*>(&event)) {
    field = &task->done;

  } else {
    throw UpdateEventError("argument unavailable");
  }

  bool old_value = *field;
  try {
    *field = new_value;
    event.validate();
  } catch (const ValidationError&) {
    *field = old_value;
    throw;
  }
  unsaved_changes = true;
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

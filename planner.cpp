#include "planner.h"

#include <algorithm>
#include <filesystem>
#include <fstream>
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
  if (std::filesystem::exists(path)) {
    throw StorageError("this file already exists");
  }
  if (std::filesystem::path(path).extension() != ".db") {
    throw StorageError("database file must have extension .db");
  }

  std::ofstream file(path, std::ios::app);
  file.close();

  connect(path);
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
}

void Planner::save_changes() {
  if (database == nullptr) {
    throw StorageError("no connection to save");
  }

  database->save_changes(registry.events());
}

void Planner::disconnect() {
  database.reset();
  registry.replace({});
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
}

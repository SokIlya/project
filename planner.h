#pragma once

#include <memory>

#include "event_update.h"
#include "registry.h"
#include "storage.h"

class Planner {
 public:
  Planner();
  ~Planner();

  void connect(const std::string& path);
  void create(const std::string& path);
  void add(std::unique_ptr<Event> event);
  void remove(int id);
  template <typename T>
  void update(int id, const EventUpdate<T>& change) {
    change.apply(event_for_update(id));
    unsaved_changes = true;
  }
  void save_changes();
  void disconnect();
  bool is_connected() const;
  bool has_unsaved_changes() const;

 private:
  Event& event_for_update(int id);
  Registry registry;
  std::unique_ptr<DatabaseGuard> database;
  bool unsaved_changes = false;
};

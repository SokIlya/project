#pragma once

#include <memory>
#include <vector>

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
  std::vector<const Event*> list() const;
  std::vector<const Event*> list_date(const Datetime& date) const;
  std::vector<const Event*> list_week(int year, int week) const;
  std::vector<const Event*> list_type(const std::string& type) const;
  std::vector<const Event*> list_priorities(int min_priority = 8,
                                            int max_priority = 10) const;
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
  const std::vector<std::unique_ptr<Event>>& events_for_list() const;
  Event& event_for_update(int id);
  Registry registry;
  std::unique_ptr<DatabaseGuard> database;
  bool unsaved_changes = false;
};

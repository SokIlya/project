#pragma once

#include <memory>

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
  void update(int id, const std::string& str_field, const std::string& value);
  void update(int id, const std::string& int_field, int value);
  void update(int id, const std::string& bool_field, bool value);
  void save_changes();
  void disconnect();
  bool is_connected() const;
  bool has_unsaved_changes() const;

 private:
  Registry registry;
  std::unique_ptr<DatabaseGuard> database;
  bool unsaved_changes = false;
};

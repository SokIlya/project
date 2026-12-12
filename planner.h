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
  void save_changes();
  void disconnect();
  void add(std::unique_ptr<Event> event);
  void remove(int id);

 private:
  Registry registry;
  std::unique_ptr<DatabaseGuard> database;
};

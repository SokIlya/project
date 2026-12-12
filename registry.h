#pragma once

#include <cstddef>
#include <memory>
#include <vector>

#include "events.h"

class Registry {
 public:
  Registry();
  Registry(const Registry&) = delete;
  Registry& operator=(const Registry&) = delete;
  Registry(Registry&&);
  Registry& operator=(Registry&&);
  ~Registry();

  void add(std::unique_ptr<Event> event);
  void replace(std::vector<std::unique_ptr<Event>> events);
  Event& operator[](std::size_t index);
  const Event& operator[](std::size_t index) const;
  void remove(std::size_t index);
  std::size_t size() const;
  const std::vector<std::unique_ptr<Event>>& events() const;

 private:
  std::vector<std::unique_ptr<Event>> data;
};

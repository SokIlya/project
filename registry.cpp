#include "registry.h"

#include <memory>
#include <utility>

#include "errors.h"

Registry::Registry() = default;

Registry::Registry(Registry&&) = default;

Registry& Registry::operator=(Registry&&) = default;

Registry::~Registry() = default;

void Registry::add(std::unique_ptr<Event> event) {
  if (event == nullptr) {
    throw RegistryError("can't add event by nullptr");
  }
  data.push_back(std::move(event));
}

void Registry::replace(std::vector<std::unique_ptr<Event>> events) {
  for (const auto& event : events) {
    if (event == nullptr) {
      throw RegistryError("registry has nullptr events");
    }
  }
  data.swap(events);
}

Event& Registry::operator[](std::size_t index) {
  if (index >= data.size()) {
    throw RegistryError("index out of range");
  }
  return *data[index];
}

const Event& Registry::operator[](std::size_t index) const {
  if (index >= data.size()) {
    throw RegistryError("index out of range");
  }
  return *data[index];
}

void Registry::remove(std::size_t index) {
  if (index >= data.size()) {
    throw RegistryError("index out of range");
  }
  data.erase(data.begin() + index);
}

std::size_t Registry::size() const { return data.size(); }

const std::vector<std::unique_ptr<Event>>& Registry::events() const {
  return data;
}

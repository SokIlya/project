#pragma once

#include <iostream>
#include <memory>
#include <optional>
#include <string>
#include <variant>

#include "events.h"

class Planner;

struct Command {
  std::string name;
  std::unique_ptr<Event> event;
  int id = 0;
  std::string path = {};
  std::string field = {};
  std::variant<std::string, int, bool> value = std::string{};
};

class ConsoleInput {
 public:
  Command parse(const std::string& line) const;
};

class ConsoleUI {
 public:
  ConsoleUI(Planner& planner, std::istream& input, std::ostream& output);
  void run();

 private:
  Planner& planner;
  ConsoleInput parser;
  std::istream& input;
  std::ostream& output;

  void print_help() const;
  void disconnect_with_confirmation();
};

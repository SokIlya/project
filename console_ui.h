#pragma once

#include <iostream>
#include <memory>
#include <string>
#include <variant>
#include <vector>

#include "events.h"

class Planner;

struct Command {
  std::string name;
  std::unique_ptr<Event> event;
  int id = 0;
  std::string path = {};
  std::string field = {};
  std::variant<std::string, int, bool> value = std::string{};
  Datetime date{1, 1, 2026, 0, 0};
  int year = 0;
  int week = 0;
  std::string type = {};
  int min_priority = 8;
  int max_priority = 10;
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
  void print_events(const std::vector<const Event*>& events) const;
  void disconnect_with_confirmation();
};

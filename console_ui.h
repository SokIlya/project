#pragma once

#include <string>

struct Command {};

class ConsoleInput {
 public:
  Command parse(const std::string& line) const;
};

class ConsoleUI {};

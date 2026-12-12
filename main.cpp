#include <iostream>

#include "console_ui.h"
#include "planner.h"

int main() {
  Planner planner;
  ConsoleUI ui(planner, std::cin, std::cout);
  ui.run();

  return 0;
}

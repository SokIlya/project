#include "console_ui.h"

#include <exception>
#include <istream>
#include <ostream>
#include <utility>

#include "errors.h"
#include "planner.h"
#include "storage.h"

Command ConsoleInput::parse(const std::string& line) const {
  DatabaseParser parser;
  int index = 0;
  std::string name;
  parser.parse_string(line, index, name);

  if (name == "help") {
    return Command{std::move(name), nullptr};
  }

  if (name == "quit") {
    return Command{std::move(name), nullptr};
  }

  if (name == "save") {
    return Command{std::move(name), nullptr};
  }

  if (name == "disconnect") {
    return Command{std::move(name), nullptr};
  }

  if (name == "create" || name == "connect") {
    if (static_cast<std::size_t>(index) >= line.size()) {
      throw CommandParserError("no database filename");
    }

    std::string path;
    parser.parse_string(line, index, path);
    return Command{std::move(name), nullptr, 0, std::move(path)};
  }

  if (name == "add") {
    if (static_cast<std::size_t>(index) >= line.size()) {
      throw CommandParserError("no event data");
    }

    auto event = parser.parse_line(line.substr(index));
    return Command{std::move(name), std::move(event)};
  }

  if (name == "remove") {
    if (static_cast<std::size_t>(index) >= line.size()) {
      throw CommandParserError("no event id");
    }

    int id = parser.parse_num(line, index);
    return Command{std::move(name), nullptr, id};
  }

  throw CommandParserError("unknown command: " + name);
}

ConsoleUI::ConsoleUI(Planner& planner, std::istream& input,
                     std::ostream& output)
    : planner(planner), input(input), output(output) {}

void ConsoleUI::print_help() const {
  output << "create filename.db - create database and connect\n"
         << "connect filename.db - connect to database\n"
         << "save - save changes\n"
         << "disconnect - disconnect from database\n"
         << "add id DD.MM hh:mm priority type other_args - add event\n"
         << "  lesson: subject teacher duration\n"
         << "  deadline: subject done\n"
         << "  exam: subject place\n"
         << "  personal_task: name done\n"
         << "  done: 0 or 1; priority: from 0 to 10\n"
         << "remove id - delete event by id\n"
         << "help - print list of commands\n"
         << "quit - exit program\n";
}

void ConsoleUI::run() {
  print_help();

  std::string line;
  while (std::getline(input, line)) {
    try {
      auto command = parser.parse(line);
      if (command.name == "help") {
        print_help();

      } else if (command.name == "quit") {
        planner.disconnect();
        return;

      } else if (command.name == "create") {
        planner.create(command.path);

      } else if (command.name == "connect") {
        planner.connect(command.path);

      } else if (command.name == "save") {
        planner.save_changes();

      } else if (command.name == "disconnect") {
        planner.disconnect();

      } else if (command.name == "add") {
        planner.add(std::move(command.event));

      } else if (command.name == "remove") {
        planner.remove(command.id);
      }

    } catch (const std::exception& error) {
      output << "error: " << error.what() << '\n';
    }
  }

  planner.disconnect();
}

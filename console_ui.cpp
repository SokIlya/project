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

  if (name == "list" || name == "list_priorities") {
    return Command{std::move(name), nullptr};
  }

  if (name == "update") {
    Command command;
    command.name = std::move(name);
    command.id = parser.parse_num(line, index);
    parser.parse_string(line, index, command.field);

    if (static_cast<std::size_t>(index) >= line.size()) {
      throw CommandParserError("no new value");
    }

    if (EventUpdate<std::string>::supports_field(command.field)) {
      std::string value;
      parser.parse_string(line, index, value);
      command.value = std::move(value);

    } else if (EventUpdate<int>::supports_field(command.field)) {
      command.value = parser.parse_num(line, index);

    } else if (EventUpdate<bool>::supports_field(command.field)) {
      command.value = parser.parse_bool(line, index);

    } else {
      throw CommandParserError("unknown update field: " + command.field);
    }

    return command;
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
         << "list - show all events in chronological order\n"
         << "list_priorities - show events with priority 8 or higher\n"
         << "update id field new_value - update event field\n"
         << "  string: teacher, subject, place, name\n"
         << "  int: priority, duration, day, month, hour, minute\n"
         << "  bool: done (0 or 1)\n"
         << "help - print list of commands\n"
         << "quit - exit program\n";
}

void ConsoleUI::disconnect_with_confirmation() {
  if (!planner.is_connected()) {
    return;
  }

  if (planner.has_unsaved_changes()) {
    output << "save changes before disconnect? (y/n): ";
    std::string answer;

    while (std::getline(input, answer)) {
      if (answer == "y") {
        planner.save_changes();
        output << "saved changes\n";
        break;
      }
      if (answer == "n") {
        break;
      }

      output << "enter y or n\n";
    }
  }

  planner.disconnect();
  output << "database disconnected\n";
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
        disconnect_with_confirmation();
        return;

      } else if (command.name == "create") {
        planner.create(command.path);

      } else if (command.name == "connect") {
        planner.connect(command.path);

      } else if (command.name == "save") {
        planner.save_changes();

      } else if (command.name == "disconnect") {
        disconnect_with_confirmation();

      } else if (command.name == "add") {
        planner.add(std::move(command.event));

      } else if (command.name == "remove") {
        planner.remove(command.id);

      } else if (command.name == "list" || command.name == "list_priorities") {
        const auto events{command.name == "list" ? planner.list()
                                                 : planner.list_priorities()};

      } else if (command.name == "update") {
        std::visit(
            [&](const auto& value) {
              planner.update(command.id, EventUpdate(command.field, value));
            },
            command.value);
      }
    } catch (const StorageError& error) {
      output << "error: " << error.what() << '\n';
      disconnect_with_confirmation();
    } catch (const std::exception& error) {
      output << "error: " << error.what() << '\n';
    }
  }

  planner.disconnect();
}

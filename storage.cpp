#include "storage.h"

#include <filesystem>
#include <sstream>

#include "errors.h"

void DatabaseGuard::connect(std::string& path_to_file) {
  if (is_active) {
    throw StorageError("can't connect, there is other active connection");
  }
}

DatabaseGuard::~DatabaseGuard() = default;

DatabaseConnection::DatabaseConnection() = default;

void DatabaseConnection::connect(const std::string& path) {
  if (!std::filesystem::exists(path)) {
    throw StorageError("file doesn't exist");
  }
  if (std::filesystem::path(path).extension() != ".db") {
    throw StorageError("database file must have extensions .db");
  }
  path_to_file = path;
}

void DatabaseConnection::disconnect() { path_to_file.clear(); }

DatabaseConnection::~DatabaseConnection() = default;

std::unique_ptr<Event> DatabaseParser::parse_line(const std::string& s) {
  std::istringstream input(s);
  int id;
  int day;
  int month;
  int hour;
  int minute;
  int priority;
  char separator;
  std::string type;
  input >> id >> day >> separator >> month >> hour >> separator >> minute >>
      priority >> type;
  Datetime datetime(day, month, hour, minute);

  if (type == "lesson") {
    std::string subject;
    std::string teacher;
    int duration;
    input >> subject >> teacher >> duration;
    return std::make_unique<Lesson>(id, datetime, priority, subject, teacher,
                                    duration);

  } else if (type == "deadline") {
    std::string subject;
    bool done;
    input >> subject >> done;
    return std::make_unique<Deadline>(id, datetime, priority, subject, done);

  } else if (type == "exam") {
    std::string subject;
    std::string place;
    input >> subject >> place;
    return std::make_unique<Exam>(id, datetime, priority, subject, place);

  } else if (type == "personal_task") {
    std::string name;
    bool done;
    input >> name >> done;
    return std::make_unique<PersonalTask>(id, datetime, priority, name, done);

  } else {
    throw DatabaseParseError("unknown event type");
  }
}

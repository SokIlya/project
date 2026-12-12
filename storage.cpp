#include "storage.h"

#include <filesystem>
#include <fstream>
#include <iomanip>
#include <sstream>

#include "errors.h"

int DatabaseParser::parse_num(const std::string& s, int& start_index,
                              char separator) {
  if (start_index >= static_cast<int>(s.size())) {
    throw DatabaseParseError("not enough arguments");
  }

  int result = 0;

  while (start_index < static_cast<int>(s.size()) &&
         s[start_index] != separator) {
    if (!('0' <= s[start_index] && s[start_index] <= '9')) {
      throw DatabaseParseError("incorrect num");
    }

    result *= 10;
    result += s[start_index] - '0';

    ++start_index;
  }

  ++start_index;

  return result;
}

bool DatabaseParser::parse_bool(const std::string& s, int& start_index) {
  if (start_index >= static_cast<int>(s.size())) {
    throw DatabaseParseError("not enough arguments");
  }

  bool result;

  if (!(s[start_index] == '0' || s[start_index] == '1')) {
    throw DatabaseParseError("incorrect bool");
  }

  result = static_cast<bool>(s[start_index] - '0');
  ++start_index;

  if (start_index < static_cast<int>(s.size()) && s[start_index] != ' ') {
    throw DatabaseParseError("incorrect bool");
  }

  ++start_index;

  return result;
}

void DatabaseParser::parse_string(const std::string& s, int& start_index,
                                  std::string& buffer) {
  if (start_index >= static_cast<int>(s.size())) {
    throw DatabaseParseError("not enough arguments");
  }

  while (start_index < static_cast<int>(s.size()) && s[start_index] != ' ') {
    if (!(('a' <= s[start_index] && s[start_index] <= 'z') ||
          ('A' <= s[start_index] && s[start_index] <= 'Z') ||
          s[start_index] == '_' || s[start_index] == '.')) {
      throw DatabaseParseError("incorrect string");
    }

    buffer += s[start_index];

    ++start_index;
  }

  ++start_index;
}

Datetime DatabaseParser::parse_date(const std::string& s, int& index) {
  int day = parse_num(s, index, '.');
  int month = parse_num(s, index, '.');
  int year = parse_num(s, index);
  return Datetime(day, month, year, 0, 0);
}

std::unique_ptr<Event> DatabaseParser::parse_line(const std::string& s) {
  int index = 0;
  int id = parse_num(s, index);
  Datetime datetime = parse_date(s, index);
  datetime.hour = parse_num(s, index, ':');
  datetime.minute = parse_num(s, index);
  int priority = parse_num(s, index);
  std::string type;
  parse_string(s, index, type);

  if (type == "lesson") {
    std::string subject;
    std::string teacher;
    parse_string(s, index, subject);
    parse_string(s, index, teacher);
    int duration = parse_num(s, index);
    return std::make_unique<Lesson>(id, datetime, priority, subject, teacher,
                                    duration);

  } else if (type == "deadline") {
    std::string subject;
    parse_string(s, index, subject);
    bool done = parse_bool(s, index);
    return std::make_unique<Deadline>(id, datetime, priority, subject, done);

  } else if (type == "exam") {
    std::string subject;
    std::string place;
    parse_string(s, index, subject);
    parse_string(s, index, place);
    return std::make_unique<Exam>(id, datetime, priority, subject, place);

  } else if (type == "personal_task") {
    std::string name;
    parse_string(s, index, name);
    bool done = parse_bool(s, index);
    return std::make_unique<PersonalTask>(id, datetime, priority, name, done);

  } else {
    throw DatabaseParseError("unknown event type");
  }
}

std::string DatabaseParser::event_to_string(const Event& event) {
  std::ostringstream output;
  output << event.id << ' ' << std::setfill('0') << std::setw(2)
         << event.datetime.day << '.' << std::setw(2) << event.datetime.month
         << '.' << std::setw(4) << event.datetime.year << ' ' << std::setw(2)
         << event.datetime.hour << ':' << std::setw(2) << event.datetime.minute
         << ' ' << event.priority << ' ' << event.type() << ' ';

  if (const auto* lesson = dynamic_cast<const Lesson*>(&event)) {
    output << lesson->subject << ' ' << lesson->teacher << ' '
           << lesson->duration;

  } else if (const auto* deadline = dynamic_cast<const Deadline*>(&event)) {
    output << deadline->subject << ' ' << deadline->done;

  } else if (const auto* exam = dynamic_cast<const Exam*>(&event)) {
    output << exam->subject << ' ' << exam->place;

  } else if (const auto* task = dynamic_cast<const PersonalTask*>(&event)) {
    output << task->name << ' ' << task->done;

  } else {
    throw DatabaseParseError("unknown event type");
  }

  return output.str();
}

DatabaseConnection::DatabaseConnection() = default;

DatabaseConnection& DatabaseConnection::instance() {
  static DatabaseConnection connection;
  return connection;
}

void DatabaseConnection::create(const std::string& path) {
  if (is_active) {
    throw StorageError("can't create, have active connection");
  }
  if (std::filesystem::exists(path)) {
    throw StorageError("file already exists");
  }
  if (std::filesystem::path(path).extension() != ".db") {
    throw StorageError("database file must have extension .db");
  }

  std::ofstream file(path, std::ios::app);
  file.close();

  connect(path);
}

void DatabaseConnection::connect(const std::string& path) {
  if (is_active) {
    throw StorageError("can't connect, there is other active connection");
  }
  if (!std::filesystem::exists(path)) {
    throw StorageError("file doesn't exist");
  }
  if (std::filesystem::path(path).extension() != ".db") {
    throw StorageError("database file must have extensions .db");
  }
  path_to_file = path;
  is_active = true;
}

void DatabaseConnection::load(std::vector<std::unique_ptr<Event>>& buffer) {
  if (!is_active) {
    throw StorageError("can't load, no active connection");
  }

  std::ifstream file(path_to_file);
  std::string line;

  std::vector<std::unique_ptr<Event>> loaded;

  while (std::getline(file, line)) {
    loaded.push_back(parser.parse_line(line));
  }

  buffer.swap(loaded);
}

void DatabaseConnection::save_changes(
    const std::vector<std::unique_ptr<Event>>& events) {
  if (!is_active) {
    throw StorageError("can't save changes in inactive connection");
  }

  std::ofstream file(path_to_file, std::ios::trunc);

  for (const auto& event : events) {
    file << parser.event_to_string(*event) << '\n';
  }

  file.close();
}

void DatabaseConnection::disconnect() {
  path_to_file.clear();
  is_active = false;
}

DatabaseConnection::~DatabaseConnection() = default;

DatabaseGuard::DatabaseGuard(const std::string& path_to_file, Mode mode)
    : db_connection(DatabaseConnection::instance()) {
  if (mode == Mode::create) {
    db_connection.create(path_to_file);
  } else {
    db_connection.connect(path_to_file);
  }
}

void DatabaseGuard::load(std::vector<std::unique_ptr<Event>>& buffer) {
  db_connection.load(buffer);
}

void DatabaseGuard::save_changes(
    const std::vector<std::unique_ptr<Event>>& events) {
  db_connection.save_changes(events);
}

DatabaseGuard::~DatabaseGuard() { db_connection.disconnect(); }

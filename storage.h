#pragma once

#include <memory>
#include <string>
#include <vector>

#include "events.h"

struct DatabaseParser {
  /*
  format
  id DD.MM.YYYY hh:mm priority type other_args

  other args
  lesson: subject teacher duration
  deadline: subject done
  exam: subject place
  personal_task: name done

  done: 0 или 1
  */
  int parse_num(const std::string& s, int& start_index, char separator = ' ');

  bool parse_bool(const std::string& s, int& start_index);

  void parse_string(const std::string& s, int& start_index,
                    std::string& buffer);

  Datetime parse_date(const std::string& s, int& index);

  std::unique_ptr<Event> parse_line(const std::string& s);

  std::string event_to_string(const Event& event);
};

class DatabaseConnection {
 public:
  static DatabaseConnection& instance();

  DatabaseConnection(const DatabaseConnection&) = delete;
  DatabaseConnection& operator=(const DatabaseConnection&) = delete;
  DatabaseConnection(DatabaseConnection&&) = delete;
  DatabaseConnection& operator=(DatabaseConnection&&) = delete;

 private:
  friend class DatabaseGuard;

  std::string path_to_file;
  bool is_active = false;
  DatabaseParser parser;

  DatabaseConnection();
  void create(const std::string& path);
  void connect(const std::string& path);
  void load(std::vector<std::unique_ptr<Event>>& buffer);
  void save_changes(const std::vector<std::unique_ptr<Event>>& events);
  void disconnect();
  ~DatabaseConnection();
};

class DatabaseGuard {
 public:
  enum class Mode { connect, create };

  explicit DatabaseGuard(const std::string& path_to_file,
                         Mode mode = Mode::connect);
  ~DatabaseGuard();

  void load(std::vector<std::unique_ptr<Event>>& buffer);
  void save_changes(const std::vector<std::unique_ptr<Event>>& events);

  DatabaseGuard(const DatabaseGuard&) = delete;
  DatabaseGuard& operator=(const DatabaseGuard&) = delete;

 private:
  DatabaseConnection& db_connection;
};

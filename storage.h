#pragma once

#include <memory>
#include <string>

#include "events.h"

class DatabaseGuard {
 public:
  void connect(std::string& path_to_file);

 private:
  bool is_active = false;

  DatabaseGuard(const DatabaseGuard&) = delete;
  DatabaseGuard& operator=(const DatabaseGuard&) = delete;
  ~DatabaseGuard();
};

class DatabaseConnection {
  friend DatabaseGuard;

  std::string path_to_file;

  DatabaseConnection();
  void connect(const std::string& path);
  void disconnect();
  ~DatabaseConnection();
};

struct DatabaseParser {
  /*
  формат
  id DD.MM hh:mm priority type other_args

  other args
  lesson: subject teacher duration
  deadline: subject done
  exam: subject place
  personal_task: name done

  done: 0 или 1
  */

  std::unique_ptr<Event> parse_line(const std::string& s);
};

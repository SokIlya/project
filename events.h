#pragma once

#include <chrono>
#include <string>

struct Datetime {
  int day;
  int month;
  int year;
  int hour;
  int minute;

  Datetime(int day, int month, int year, int hour, int minute);
  std::chrono::year_month_day date() const;
  void validate() const;
  ~Datetime();
};

class Event {
 public:
  int id;
  Datetime datetime;
  int priority;

  Event(int id, Datetime datetime, int priority);
  virtual std::string type() const = 0;
  virtual void validate() const;
  virtual ~Event();
};

class Lesson final : public Event {
 public:
  std::string subject;
  std::string teacher;
  int duration;

  Lesson(int id, Datetime datetime, int priority, const std::string& subject,
         const std::string& teacher, int duration);
  std::string type() const override { return "lesson"; }
  void validate() const override;
  ~Lesson();
};

class Deadline final : public Event {
 public:
  std::string subject;
  bool done = false;

  Deadline(int id, Datetime datetime, int priority, const std::string& subject,
           bool done = false);
  std::string type() const override { return "deadline"; }
  void validate() const override;
};

class Exam final : public Event {
 public:
  std::string subject;
  std::string place;

  Exam(int id, Datetime datetime, int priority, const std::string& subject,
       const std::string& place);
  std::string type() const override { return "exam"; }
  void validate() const override;
};

class PersonalTask final : public Event {
 public:
  std::string name;
  bool done = false;

  PersonalTask(int id, Datetime datetime, int priority, const std::string& name,
               bool done = false);
  std::string type() const override { return "personal_task"; }
  void validate() const override;
};

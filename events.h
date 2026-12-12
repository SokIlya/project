#pragma once

#include <string>

struct Datetime {
  int day;
  int month;
  int hour;
  int minute;

  Datetime(int day, int month, int hour, int minute);
  void validate() const;
  ~Datetime();
};

class Event {
 public:
  int id;
  Datetime datetime;
  int priority;

  Event(int id, Datetime datetime, int priority);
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
  void validate() const override;
  ~Lesson();
};

class Deadline final : public Event {
 public:
  std::string subject;
  bool done = false;

  Deadline(int id, Datetime datetime, int priority, const std::string& subject,
           bool done = false);
  void validate() const override;
};

class Exam final : public Event {
 public:
  std::string subject;
  std::string place;

  Exam(int id, Datetime datetime, int priority, const std::string& subject,
       const std::string& place);
  void validate() const override;
};

class PersonalTask final : public Event {
 public:
  std::string name;
  bool done = false;

  PersonalTask(int id, Datetime datetime, int priority, const std::string& name,
               bool done = false);
  void validate() const override;
};

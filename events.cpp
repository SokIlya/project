#include "events.h"

#include "errors.h"

Datetime::Datetime(int day, int month, int year, int hour, int minute)
    : day(day), month(month), year(year), hour(hour), minute(minute) {
  validate();
}

std::chrono::year_month_day Datetime::date() const {
  return std::chrono::year{year} / month / day;
}

void Datetime::validate() const {
  if (year < 1 || year > 9999 || month < 1 || month > 12 || day < 1 ||
      day > 31 || !date().ok()) {
    throw ValidationError("invalid date");
  }
  if (hour < 0 || hour > 23) {
    throw ValidationError("hour must be from 0 to 23");
  }
  if (minute < 0 || minute > 59) {
    throw ValidationError("minute must be from 0 to 59");
  }
}

Datetime::~Datetime() = default;

Event::Event(int id, Datetime datetime, int priority)
    : id(id), datetime(datetime), priority(priority) {
  validate();
}

void Event::validate() const {
  datetime.validate();
  if (id <= 0) {
    throw ValidationError("id must be > 0");
  }
  if (priority < 0 || priority > 10) {
    throw ValidationError("priority must be from 0 to 10");
  }
}

Event::~Event() = default;

Lesson::Lesson(int id, Datetime datetime, int priority,
               const std::string& subject, const std::string& teacher,
               int duration)
    : Event(id, datetime, priority),
      subject(subject),
      teacher(teacher),
      duration(duration) {
  validate();
}

void Lesson::validate() const {
  Event::validate();
  if (subject.size() == 0) {
    throw ValidationError("subject must be non empty");
  }
  if (teacher.size() == 0) {
    throw ValidationError("teacher must be non empty");
  }
  if (duration <= 0) {
    throw ValidationError("duration must be > 0");
  }
}

Lesson::~Lesson() = default;

Deadline::Deadline(int id, Datetime datetime, int priority,
                   const std::string& subject, bool done)
    : Event(id, datetime, priority), subject(subject), done(done) {
  validate();
}

void Deadline::validate() const {
  Event::validate();
  if (subject.size() == 0) {
    throw ValidationError("subject must be non empty");
  }
}

Exam::Exam(int id, Datetime datetime, int priority, const std::string& subject,
           const std::string& place)
    : Event(id, datetime, priority), subject(subject), place(place) {
  validate();
}

void Exam::validate() const {
  Event::validate();
  if (subject.size() == 0) {
    throw ValidationError("subject must be non empty");
  }
  if (place.size() == 0) {
    throw ValidationError("place must be non empty");
  }
}

PersonalTask::PersonalTask(int id, Datetime datetime, int priority,
                           const std::string& name, bool done)
    : Event(id, datetime, priority), name(name), done(done) {
  validate();
}

void PersonalTask::validate() const {
  Event::validate();
  if (name.size() == 0) {
    throw ValidationError("name must be non empty");
  }
}

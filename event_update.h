#pragma once

#include <string>
#include <type_traits>
#include <utility>

#include "errors.h"
#include "events.h"

template <typename T>
class EventUpdate {
  static_assert(std::is_same_v<T, std::string> || std::is_same_v<T, int> ||
                    std::is_same_v<T, bool>,
                "supports only string, int and bool");

 public:
  EventUpdate(std::string field, T value)
      : field(std::move(field)), value(std::move(value)) {
    if (!supports_field(this->field)) {
      throw UpdateEventError("field doesn't support this type");
    }
  }

  static bool supports_field(const std::string& name) {
    if (std::is_same_v<T, std::string>) {
      return name == "teacher" || name == "subject" || name == "place" ||
             name == "name";
    } else if (std::is_same_v<T, int>) {
      return name == "priority" || name == "duration" || name == "day" ||
             name == "month" || name == "year" || name == "hour" ||
             name == "minute";
    } else {
      return name == "done";
    }
  }

  void apply(Event& event) const {
    T* target = find_field(event);
    if (target == nullptr) {
      throw UpdateEventError("argument unavailable");
    }

    T old_value = *target;
    try {
      *target = value;
      event.validate();
    } catch (const ValidationError&) {
      std::swap(*target, old_value);
      throw;
    }
  }

 private:
  std::string field;
  T value;

  T* find_field(Event& event) const {
    if constexpr (std::is_same_v<T, std::string>) {
      if (field == "teacher") {
        if (auto* lesson = dynamic_cast<Lesson*>(&event)) {
          return &lesson->teacher;
        }
      } else if (field == "subject") {
        if (auto* lesson = dynamic_cast<Lesson*>(&event)) {
          return &lesson->subject;
        } else if (auto* deadline = dynamic_cast<Deadline*>(&event)) {
          return &deadline->subject;
        } else if (auto* exam = dynamic_cast<Exam*>(&event)) {
          return &exam->subject;
        }
      } else if (field == "place") {
        if (auto* exam = dynamic_cast<Exam*>(&event)) {
          return &exam->place;
        }
      } else if (field == "name") {
        if (auto* task = dynamic_cast<PersonalTask*>(&event)) {
          return &task->name;
        }
      }

    } else if constexpr (std::is_same_v<T, int>) {
      if (field == "priority") {
        return &event.priority;
      } else if (field == "duration") {
        if (auto* lesson = dynamic_cast<Lesson*>(&event)) {
          return &lesson->duration;
        }
      } else if (field == "day") {
        return &event.datetime.day;
      } else if (field == "month") {
        return &event.datetime.month;
      } else if (field == "year") {
        return &event.datetime.year;
      } else if (field == "hour") {
        return &event.datetime.hour;
      } else if (field == "minute") {
        return &event.datetime.minute;
      }

    } else {
      if (auto* deadline = dynamic_cast<Deadline*>(&event)) {
        return &deadline->done;
      } else if (auto* task = dynamic_cast<PersonalTask*>(&event)) {
        return &task->done;
      }
    }

    return nullptr;
  }
};

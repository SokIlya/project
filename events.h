#pragma once

class Event {
 public:
  virtual ~Event();
  virtual void validate() const = 0;
};

class Lesson final : public Event {
 public:
  void validate() const override;
};

class Deadline final : public Event {
 public:
  void validate() const override;
};

class Exam final : public Event {
 public:
  void validate() const override;
};

class PersonalTask final : public Event {
 public:
  void validate() const override;
};

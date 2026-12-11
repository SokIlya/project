#pragma once

#include <exception>
#include <string>

class PlannerError : public std::exception {
 public:
  explicit PlannerError(const std::string& message);
  const char* what() const noexcept override;

 private:
  std::string message;
};

class ValidationError : public PlannerError {
 public:
  explicit ValidationError(const std::string& message);
};

class DatabaseParseError : public PlannerError {
 public:
  explicit DatabaseParseError(const std::string& message);
};

class StorageError : public PlannerError {
 public:
  explicit StorageError(const std::string& message);
};

#include "errors.h"

PlannerError::PlannerError(const std::string& message) : message(message) {}

const char* PlannerError::what() const noexcept { return message.c_str(); }

ValidationError::ValidationError(const std::string& message)
    : PlannerError(message) {}

DatabaseParseError::DatabaseParseError(const std::string& message)
    : PlannerError(message) {}

StorageError::StorageError(const std::string& message)
    : PlannerError(message) {}

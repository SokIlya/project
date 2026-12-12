#include "errors.h"

PlannerError::PlannerError(const std::string& message) : message(message) {}

const char* PlannerError::what() const noexcept { return message.c_str(); }

ValidationError::ValidationError(const std::string& message)
    : PlannerError(message) {}

AddEventError::AddEventError(const std::string& message)
    : PlannerError(message) {}

RemoveEventError::RemoveEventError(const std::string& message)
    : PlannerError(message) {}

UpdateEventError::UpdateEventError(const std::string& message)
    : PlannerError(message) {}

DatabaseParseError::DatabaseParseError(const std::string& message)
    : PlannerError(message) {}

StorageError::StorageError(const std::string& message)
    : PlannerError(message) {}

RegistryError::RegistryError(const std::string& message)
    : PlannerError(message) {}

CommandParserError::CommandParserError(const std::string& message)
    : PlannerError(message) {}

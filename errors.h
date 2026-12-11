#pragma once

#include <stdexcept>

class PlannerError : public std::runtime_error {};

class ValidationError : public PlannerError {};

class StorageError : public PlannerError {};

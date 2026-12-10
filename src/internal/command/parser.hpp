#pragma once

#include <expected>

#include "internal/command/command.hpp"
#include "internal/resp/values.hpp"

namespace redis::internal::command {

enum class Error {
  //
};

std::expected<Command, Error> parse(const resp::Value& value);

}  // namespace redis::internal::command

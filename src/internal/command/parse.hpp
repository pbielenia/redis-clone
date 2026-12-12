#pragma once

#include <expected>

#include "internal/command/commands.hpp"
#include "internal/resp/values.hpp"

namespace redis::internal::command {

enum class Error {
  InvalidRootType,
  EmptyInput,
  InvalidCommandRespType,
  NotSupportedCommand,
  InvalidArguments,
};

std::expected<Command, Error> parse(const resp::Value& value);

}  // namespace redis::internal::command

#pragma once

#include "internal/command/commands.hpp"
#include "internal/database_interface.hpp"
#include "internal/resp/values.hpp"

namespace redis::internal::command {

class Handler {
public:
  explicit Handler(DatabaseInterface& database);

  [[nodiscard]] resp::Value execute(const Command& command);

private:
  DatabaseInterface& database_;
};

}  // namespace redis::internal::command

#pragma once

#include "internal/command/commands.hpp"
#include "internal/database.hpp"

namespace redis::internal::command {

struct Response {
  // TODO
};

class Handler {
public:
  explicit Handler(Database& database);

  Response execute(const Command& command);

private:
  Database& database_;
};

}  // namespace redis::internal::command

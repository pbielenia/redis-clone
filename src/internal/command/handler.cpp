#include "internal/command/handler.hpp"

namespace redis::internal::command {
Handler::Handler(Database& database) : database_(database) {}

Response Handler::execute(const Command& command) {
  // TODO
  return {};
}
}  // namespace redis::internal::command

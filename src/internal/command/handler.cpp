#include "internal/command/handler.hpp"

namespace redis::internal::command {

namespace {

resp::Value handleCommand(const PingCommand& command,
                          [[maybe_unused]] DatabaseInterface& database) {
  return command.message.has_value()
             ? resp::Value{resp::BulkString{command.message.value()}}
             : resp::Value{resp::SimpleString{"PONG"}};
}

resp::Value handleCommand(const EchoCommand& command,
                          [[maybe_unused]] DatabaseInterface& database) {
  return resp::Value{resp::BulkString{command.message}};
}

resp::Value handleCommand(const GetCommand& command,
                          DatabaseInterface& database) {
  auto result = database.get(command.key);
  return result.has_value()
             ? resp::Value{resp::BulkString{std::move(result.value())}}
             : resp::Value{resp::NullBulkString{}};
}

resp::Value handleCommand(const SetCommand& command,
                          DatabaseInterface& database) {
  database.set(command.key, command.value);
  return resp::Value{resp::SimpleString{"OK"}};
}

}  // namespace

Handler::Handler(DatabaseInterface& database) : database_(database) {}

resp::Value Handler::execute(const Command& command) {
  return std::visit(
      [this](const auto& command) { return handleCommand(command, database_); },
      command);
}
}  // namespace redis::internal::command

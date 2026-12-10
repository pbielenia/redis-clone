#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <variant>

namespace redis::internal::command {

struct PingCommand {};

struct EchoCommand {
  std::string message;
};

struct GetCommand {
  std::string key;
};

struct Expiration {
  enum class Unit {
    Seconds,
    Milliseconds,
  };

  std::uint64_t value;
  Unit unit;
};

struct SetCommand {
  std::string key;
  std::string value;
  std::optional<Expiration> expirtion;
};

using Command = std::variant<PingCommand, EchoCommand, GetCommand, SetCommand>;

}  // namespace redis::internal::command

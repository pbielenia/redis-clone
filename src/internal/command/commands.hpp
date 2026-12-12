#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <variant>

namespace redis::internal::command {

struct PingCommand {
  std::optional<std::string> message;

  bool operator==(const PingCommand&) const = default;
};

struct EchoCommand {
  std::string message;

  bool operator==(const EchoCommand&) const = default;
};

struct GetCommand {
  std::string key;

  bool operator==(const GetCommand&) const = default;
};

struct Expiration {
  enum class Unit {
    Seconds,
    Milliseconds,
  };

  Unit unit;
  std::uint64_t value;

  bool operator==(const Expiration&) const = default;
};

struct SetCommand {
  std::string key;
  std::string value;
  std::optional<Expiration> expiration;

  bool operator==(const SetCommand&) const = default;
};

using Command = std::variant<PingCommand, EchoCommand, GetCommand, SetCommand>;

}  // namespace redis::internal::command

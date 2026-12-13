#pragma once

#include <cstddef>
#include <expected>
#include <functional>
#include <span>
#include <vector>

#include "internal/command/commands.hpp"
#include "internal/command/parse.hpp"
#include "internal/resp/parse.hpp"
#include "internal/resp/values.hpp"

namespace redis::internal {

// Buffers incoming data and parses complete RESP values into Redis Command.
// Incomplete values are retained until more data is received.
class InputHandler {
public:
  using RespParse = std::function<resp::Result(std::string_view)>;
  using CommandParse =
      std::function<std::expected<command::Command, command::Error>(
          const resp::Value&)>;

  enum class Error {
    InternalError,
    InvalidRespInput,
    InvalidCommand,
  };

  struct Result {
    std::vector<command::Command> commands;
    std::optional<Error> error;
  };

  InputHandler(RespParse resp_parse, CommandParse command_parse);

  Result process(std::span<const std::byte> incoming_data);

private:
  void trimBufferFront(std::size_t bytes);
  Result parseCommands(const std::vector<resp::Value>& resp_values) const;

  RespParse resp_parse_;
  CommandParse command_parse_;

  std::vector<std::byte> buffer_;
};

}  // namespace redis::internal

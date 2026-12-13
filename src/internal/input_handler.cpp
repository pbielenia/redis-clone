#include "internal/input_handler.hpp"

#include <string_view>

#include "internal/logging.hpp"
#include "internal/resp/parse.hpp"

namespace redis::internal {

namespace {

std::string_view makeStringView(const std::vector<std::byte>& buffer) {
  return std::string_view{reinterpret_cast<const char*>(buffer.data()),
                          buffer.size()};
}

std::optional<InputHandler::Error> makeErrorMessage(
    const std::optional<resp::Error>& resp_error,
    const std::optional<InputHandler::Error>& input_handler_error) {
  if (resp_error.has_value()) {
    return InputHandler::Error::InvalidRespInput;
  } else if (input_handler_error.has_value()) {
    return InputHandler::Error::InvalidCommand;
  } else {
    return std::nullopt;
  }
}

}  // namespace

InputHandler::InputHandler(RespParse resp_parse, CommandParse command_parse)
    : resp_parse_{resp_parse},
      command_parse_{command_parse} {}

auto InputHandler::process(std::span<const std::byte> incoming_data) -> Result {
  if (incoming_data.empty()) {
    return {};
  }

  buffer_.append_range(incoming_data);

  auto resp_parse_result = resp_parse_(makeStringView(buffer_));

  // The parser consumed more bytes than available in the input buffer.
  // This indicates an internal logic error.
  if (resp_parse_result.bytes_consumed > buffer_.size()) {
    LOG_ERROR(
        "RESP parse consumed more bytes than available in the input buffer: {} "
        "> {}",
        resp_parse_result.bytes_consumed, buffer_.size());
    return {
        .commands = {},
        .error = Error::InternalError,
    };
  }

  trimBufferFront(resp_parse_result.bytes_consumed);
  auto commands_parse_result = parseCommands(resp_parse_result.values);

  return {
      .commands = std::move(commands_parse_result.commands),
      .error = makeErrorMessage(resp_parse_result.error,
                                commands_parse_result.error),
  };
}

void InputHandler::trimBufferFront(std::size_t bytes) {
  buffer_.erase(buffer_.begin(), buffer_.begin() + bytes);
}

auto InputHandler::parseCommands(
    const std::vector<resp::Value>& resp_values) const -> Result {
  Result result;

  for (const auto& resp_value : resp_values) {
    auto command_parse_result = command_parse_(resp_value);
    if (!command_parse_result.has_value()) {
      result.error = Error::InvalidCommand;
      break;
    }
    result.commands.push_back(std::move(command_parse_result.value()));
  }

  return result;
}

}  // namespace redis::internal

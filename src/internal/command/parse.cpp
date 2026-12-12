#include "internal/command/parse.hpp"

#include <algorithm>
#include <array>
#include <cctype>
#include <span>

namespace redis::internal::command {

namespace {

using Result = std::expected<Command, Error>;
using Arguments = std::span<const resp::Value>;
using CommandHandler = Result (*)(Arguments);

Result parsePingCommand(Arguments arguments);
Result parseEchoCommand(Arguments arguments);
Result parseGetCommand(Arguments arguments);
Result parseSetCommand(Arguments arguments);

struct CommandHandlerMapEntry {
  std::string_view name;
  CommandHandler handler;
};

constexpr std::array<CommandHandlerMapEntry, 4> handlers{{
    {"PING", parsePingCommand},
    {"ECHO", parseEchoCommand},
    {"GET", parseGetCommand},
    {"SET", parseSetCommand},
}};

std::string toUpper(std::string_view input) {
  std::string result{input};

  std::transform(result.begin(), result.end(), result.begin(),
                 [](unsigned char character) {
                   return static_cast<char>(std::toupper(character));
                 });

  return result;
}

std::optional<CommandHandler> GetCommandHandler(std::string_view command_name) {
  const auto uppercased_command_name = toUpper(command_name);
  const auto map_entry = std::ranges::find_if(
      handlers, [&uppercased_command_name](const auto& command) {
        return command.name == uppercased_command_name;
      });
  return map_entry != handlers.end() ? std::make_optional(map_entry->handler)
                                     : std::nullopt;
}

bool IsBulkString(const resp::Value& value) {
  return std::holds_alternative<resp::BulkString>(value.data);
}

std::string_view GetBulkStringValue(const resp::Value& value) {
  return std::get<resp::BulkString>(value.data).value;
}

Result parsePingCommand([[maybe_unused]] Arguments arguments) {
  if (arguments.empty()) {
    return PingCommand{};
  }

  if (arguments.size() == 1 && IsBulkString(arguments.front())) {
    return PingCommand{.message =
                           std::string{GetBulkStringValue(arguments.front())}};
  }

  return std::unexpected{Error::InvalidArguments};
}

Result parseEchoCommand(Arguments arguments) {
  if (arguments.size() != 1) {
    return std::unexpected(Error::InvalidArguments);
  }

  if (!IsBulkString(arguments.front())) {
    return std::unexpected(Error::InvalidArguments);
  }

  return EchoCommand{
      .message = std::string{GetBulkStringValue(arguments.front())},
  };
}

Result parseGetCommand(Arguments arguments) {
  if (arguments.size() != 1) {
    return std::unexpected(Error::InvalidArguments);
  }

  if (!IsBulkString(arguments.front())) {
    return std::unexpected(Error::InvalidArguments);
  }

  return GetCommand{
      .key = std::string{GetBulkStringValue(arguments.front())},
  };
}

std::expected<std::optional<Expiration>, Error> parseSetCommandExpiration(
    Arguments arguments) {
  if (arguments.empty()) {
    return std::nullopt;
  }

  if (arguments.size() == 1) {
    return std::unexpected(Error::InvalidArguments);
  }

  // TODO:
  // unit (bulk string): EX - seconds, PX - milliseconds
  // value (bulk string): positive number

  return std::nullopt;
}

Result parseSetCommand(Arguments arguments) {
  if (arguments.size() < 2) {
    return std::unexpected(Error::InvalidArguments);
  }

  if (!IsBulkString(arguments[0]) || !IsBulkString(arguments[1])) {
    return std::unexpected(Error::InvalidArguments);
  }

  auto expiration_parse_result =
      parseSetCommandExpiration(arguments.subspan(2));
  if (!expiration_parse_result.has_value()) {
    return std::unexpected(expiration_parse_result.error());
  }

  auto command = SetCommand{
      .key = std::string{GetBulkStringValue(arguments[0])},
      .value = std::string{GetBulkStringValue(arguments[1])},
      .expiration = expiration_parse_result.value(),
  };

  return command;
}

Result parseRootArray(const resp::Array& array) {
  if (array.elements.empty()) {
    return std::unexpected(Error::EmptyInput);
  }

  const auto& first_element = array.elements.front();
  if (!IsBulkString(first_element)) {
    return std::unexpected{Error::InvalidCommandRespType};
  }

  const auto command_name = GetBulkStringValue(first_element);
  const auto command_handler = GetCommandHandler(command_name);
  if (!command_handler) {
    return std::unexpected{Error::NotSupportedCommand};
  }

  const auto arguments = std::span(array.elements).subspan(1);
  return command_handler.value()(arguments);
}

}  // namespace

std::expected<Command, Error> parse(const resp::Value& value) {
  if (auto array = std::get_if<resp::Array>(&value.data)) {
    return parseRootArray(*array);
  } else {
    return std::unexpected(Error::InvalidRootType);
  }
}

}  // namespace redis::internal::command

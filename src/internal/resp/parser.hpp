#pragma once

#include <optional>
#include <string_view>
#include <vector>

#include "internal/resp/values.hpp"

namespace redis::internal::resp {

enum class Error {
  NeedMoreData,
  InvalidFormat,
  UnsupportedType,
};

// Contains the result of parsing an input buffer.
// - `commands` contains all successfully parsed commands, in input order.
// - `bytesConsumed` indicates how many input bytes were consumed.
// - `error` is set if an unrecoverable parsing error occurs.
// - Successfully parsed commands preceding an error are retained.
struct Result {
  std::vector<resp::Value> values;
  std::size_t bytes_consumed = 0;
  std::optional<Error> error;

  bool operator==(const Result&) const = default;
};

// Parses as many complete commands as possible from the input.
// Incomplete input is not considered an error. Unconsumed bytes must be
// preserved and combined with subsequent input before parsing again.
// Does not validate command arguments.
Result parse(std::string_view input);

// enum class CommandType {
//   Echo,
// };

// struct Command {
//   CommandType type;
//   std::vector<std::string_view> arguments;
// };

// class RespParser {
//  public:
//   class Client {
//    public:
//     //
//   };

//   struct Result {
//     std::vector<Command> commands;
//     size_t consumed_count = 0;
//     bool has_error = false;
//   };

//   static Result ParseReceiveBuffer(std::string_view receive_buffer);

//  private:
//   //
// };

}  // namespace redis::internal::resp

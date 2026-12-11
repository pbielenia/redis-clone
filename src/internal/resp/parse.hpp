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
// - `values` contains all successfully parsed RESP values, in input order.
// - `bytes_consumed` indicates how many input bytes were consumed.
// - `error` contains parsing error information, if any.
// - Successfully parsed values preceding an error are retained.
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

}  // namespace redis::internal::resp

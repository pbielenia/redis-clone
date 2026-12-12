#include "internal/resp/parse.hpp"

#include <charconv>
#include <cstdint>
#include <expected>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "internal/resp/cursor.hpp"

namespace redis::internal::resp {

namespace {

constexpr std::size_t kDataTypeIdentifierSize = 1;
constexpr std::string_view kCrLf = "\r\n";

enum class DataType : uint8_t {
  SimpleString,
  SimpleError,
  Integer,
  BulkString,
  NullBulkString,
  Array,
  Null,
  Boolean,
  Double,
  BigNumber,
  BulkError,
  VerbatimString,
  Map,
  Attribute,
  Set,
  Push,
};

using ValueParseResult = std::expected<Value, Error>;

ValueParseResult parseValue(Cursor& cursor);

std::optional<std::uint64_t> parseUnsigned(std::string_view text) {
  std::uint64_t value{};

  auto [pointer, error_code] =
      std::from_chars(text.data(), text.data() + text.size(), value);

  if (error_code != std::errc{} || pointer != text.data() + text.size())
    return std::nullopt;

  return value;
}

std::expected<std::uint64_t, Error> parseLengthUnsigned(Cursor& cursor) {
  const auto length_line = cursor.readLine();
  if (!length_line) {
    return std::unexpected{Error::NeedMoreData};
  }

  const auto length = parseUnsigned(*length_line);
  if (!length) {
    return std::unexpected{Error::InvalidFormat};
  }

  return *length;
}

bool isNullBullString(std::string_view line) {
  return line == "-1";
}

ValueParseResult parseSimpleString(Cursor& cursor) {
  const auto line = cursor.readLine();

  if (!line) {
    return std::unexpected{Error::NeedMoreData};
  }

  return Value{SimpleString{std::string{*line}}};
}

// $-1\r\n
ValueParseResult parseBulkString(Cursor& cursor) {
  const auto length_line = cursor.readLine();
  if (!length_line) {
    return std::unexpected{Error::NeedMoreData};
  }

  if (isNullBullString(length_line.value())) {
    return Value{NullBulkString{}};
  }

  const auto length = parseUnsigned(*length_line);
  if (!length) {
    return std::unexpected{Error::InvalidFormat};
  }

  if (cursor.charsLeft() < (*length + kCrLf.length())) {
    return std::unexpected{Error::NeedMoreData};
  }

  const auto content = cursor.readChars(*length);
  cursor.skipChars(kCrLf.length());

  return Value{BulkString{std::string{content}}};
}

ValueParseResult parseArray(Cursor& cursor) {
  const auto length = parseLengthUnsigned(cursor);
  if (!length.has_value()) {
    return std::unexpected{length.error()};
  }

  auto array = Array{};

  for (std::uint64_t item_number = 0; item_number < *length; item_number++) {
    auto parse_result = parseValue(cursor);

    if (!parse_result.has_value()) {
      return std::unexpected(parse_result.error());
    }

    array.elements.push_back(std::move(parse_result.value()));
  }

  return Value{std::move(array)};
}

ValueParseResult parseValue(Cursor& cursor) {
  if (cursor.charsLeft() == 0) {
    return std::unexpected{Error::NeedMoreData};
  }

  switch (cursor.readChars(kDataTypeIdentifierSize).front()) {
    case '+':
      return parseSimpleString(cursor);
    case '-':
      //  DataType::SimpleError;
      return std::unexpected{Error::UnsupportedType};
    case ':':
      //  DataType::Integer;
      return std::unexpected{Error::UnsupportedType};
    case '$':
      return parseBulkString(cursor);
    case '*':
      return parseArray(cursor);
    case '_':
      //  DataType::Null;
      return std::unexpected{Error::UnsupportedType};
    case '#':
      //  DataType::Boolean;
      return std::unexpected{Error::UnsupportedType};
    case ',':
      //  DataType::Double;
      return std::unexpected{Error::UnsupportedType};
    case '(':
      //  DataType::BigNumber;
      return std::unexpected{Error::UnsupportedType};
    case '!':
      //  DataType::BulkError;
      return std::unexpected{Error::UnsupportedType};
    case '=':
      //  DataType::VerbatimString;
      return std::unexpected{Error::UnsupportedType};
    case '%':
      //  DataType::Map;
      return std::unexpected{Error::UnsupportedType};
    case '|':
      //  DataType::Attribute;
      return std::unexpected{Error::UnsupportedType};
    case '~':
      //  DataType::Set;
      return std::unexpected{Error::UnsupportedType};
    case '>':
      //  DataType::Push;
      return std::unexpected{Error::UnsupportedType};
    default:
      //  std::nullopt;
      return std::unexpected{Error::UnsupportedType};
  }
}

}  // namespace

auto parse(std::string_view input) -> Result {
  Result result;
  Cursor cursor{input};

  while (true) {
    auto value_result = parseValue(cursor);

    if (value_result.has_value()) {
      result.bytes_consumed = cursor.consumedCount();
      result.values.push_back(std::move(value_result.value()));
      continue;
    }

    if (value_result.error() != Error::NeedMoreData) {
      result.error = value_result.error();
    }

    break;
  }

  return result;
}

}  // namespace redis::internal::resp

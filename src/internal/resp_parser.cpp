#include "internal/resp_parser.hpp"

#include <algorithm>
#include <charconv>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace redis::internal::resp {

namespace {

constexpr std::size_t kDataTypeIdentifierSize = 1;
constexpr std::string_view kCRLF = "\r\n";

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

struct ValueParseResult {
  std::optional<Value> value;
  std::size_t bytes_consumed = 0;
  std::optional<Error> error;
};

ValueParseResult MakeInvalidFormatError() {
  return {
      .value = std::nullopt,
      .error = Error::InvalidFormat,
  };
}

ValueParseResult MakeUnsupportedTypeError() {
  return {
      .value = std::nullopt,
      .error = Error::UnsupportedType,
  };
}

ValueParseResult MakeNeedMoreDataResult() {
  return {};
}

ValueParseResult ParseSimpleString(std::string_view data) {
  const auto content_end = data.find(kCRLF);
  if (content_end == std::string_view::npos) {
    return MakeNeedMoreDataResult();
  }

  return {
      .value = Value{SimpleString{std::string{data.substr(
          kDataTypeIdentifierSize, content_end - kDataTypeIdentifierSize)}}},
      .bytes_consumed = content_end + kCRLF.size(),
      .error = std::nullopt,
  };
}

ValueParseResult ParseValue(std::string_view data) {
  if (data.empty()) {
    return {
        .value = std::nullopt,
        .bytes_consumed = 0,
        .error = std::nullopt,
    };
  }

  switch (data.at(0)) {
    case '+':
      return ParseSimpleString(data);
    case '-':
      //  DataType::SimpleError;
      return MakeUnsupportedTypeError();
    case ':':
      //  DataType::Integer;
      return MakeUnsupportedTypeError();
    case '$':
      //  DataType::BulkString;
      return MakeUnsupportedTypeError();
    case '*':
      //  DataType::Array;
      return MakeUnsupportedTypeError();
    case '_':
      //  DataType::Null;
      return MakeUnsupportedTypeError();
    case '#':
      //  DataType::Boolean;
      return MakeUnsupportedTypeError();
    case ',':
      //  DataType::Double;
      return MakeUnsupportedTypeError();
    case '(':
      //  DataType::BigNumber;
      return MakeUnsupportedTypeError();
    case '!':
      //  DataType::BulkError;
      return MakeUnsupportedTypeError();
    case '=':
      //  DataType::VerbatimString;
      return MakeUnsupportedTypeError();
    case '%':
      //  DataType::Map;
      return MakeUnsupportedTypeError();
    case '|':
      //  DataType::Attribute;
      return MakeUnsupportedTypeError();
    case '~':
      //  DataType::Set;
      return MakeUnsupportedTypeError();
    case '>':
      //  DataType::Push;
      return MakeUnsupportedTypeError();
    default:
      //  std::nullopt;
      return MakeUnsupportedTypeError();
  }
}

}  // namespace

auto parse(std::string_view input) -> Result {
  Result result;

  while (true) {
    auto value_result = ParseValue(input.substr(result.bytes_consumed));

    if (value_result.error) {
      result.error = value_result.error;
      return result;
    }

    if (!value_result.value) {
      return result;
    }

    result.values.push_back(std::move(value_result.value.value()));
    result.bytes_consumed += value_result.bytes_consumed;
  }

  return result;
}

}  // namespace redis::internal::resp

// namespace redis {

// namespace {

// constexpr std::string_view kCRLF = "\r\n";

// template <typename Key, typename Value, size_t Count>
// class StaticMap {
//  public:
//   using EntriesType = std::array<std::pair<Key, Value>, Count>;

//   constexpr StaticMap(EntriesType entries) : entries_{std::move(entries)} {}

//   constexpr std::optional<Value> GetValue(
//       const Key& target_key) const noexcept {
//     for (const auto& [candidate_key, candidate_value] : entries_) {
//       if (candidate_key == target_key) {
//         return candidate_value;
//       }
//     }
//     return std::nullopt;
//   }

//   // constexpr std::optional<Key> GetKey(
//   //     const Value& target_value) const noexcept {
//   //   for (const auto& [candidate_key, candidate_value] : entries_) {
//   //     if (candidate_value == target_value) {
//   //       return candidate_key;
//   //     }
//   //   }
//   //   return std::nullopt;
//   // }

//  private:
//   EntriesType entries_;
// };

// // std::vector<std::string_view> SplitByCRLF(std::string_view data) {
// //   std::vector<std::string_view> results;

// //   constexpr std::string_view kCRLF = "\r\n";

// //   // 2\r\n$4\r\nECHO\r\n$3\r\nhey\r\n
// //   // 0       5     0       5      0

// //   // previous CRLF position + CRLF.length()
// //   std::string_view::size_type start_position = 0;

// //   // current CRLF position
// //   std::string_view::size_type end_position = 0;

// //   while (true) {
// //     const auto crlf_position = data.find(kCRLF, end_position);
// //     if (start_position == std::string_view::npos) {
// //       // TODO: drops last part if message has no \r\n at the end
// //       break;
// //     }

// //     if (crlf_position == 0) {
// //       // No items in front.

// //       // Next item
// //       start_position = crlf_position + kCRLF.length();
// //       end_position = start_position;

// //       continue;
// //     }

// //     end_position = crlf_position;
// //     const auto item =
// //         data.substr(start_position, end_position - start_position);
// //     results.emplace_back(item);
// //     std::cout << __func__ << "() " << std::quoted(item) << "\n";

// //     // Next item
// //     start_position = crlf_position + kCRLF.length();
// //     end_position = start_position;

// //     if (end_position >= data.length()) {
// //       break;
// //     }
// //   }

// //   return results;
// // }

// // std::string ParseRespArray(std::string_view data) {
// //   // TODO: it currently consumes the whole buffer and doesn't verify data

// //   // *<number-of-elements>\r\n<element-1>...<element-n>
// //   // empty: *0\r\n
// //   // ["ECHO", "hey"]: *2\r\n$4\r\nECHO\r\n$3\r\nhey\r\n
// //   // two bulk strings: *2\r\n$5\r\nhello\r\n$5\r\nworld\r\n

// //   const auto parts = SplitByCRLF(data.substr(1));
// //   for (const auto& part : parts) {
// //     std::cout << __func__ << "() " << part << "\n";
// //   }

// //   const auto& number_of_elements_text = parts.at(0);
// //   size_t number_of_elements = 0;
// //   const auto result = std::from_chars(
// //       number_of_elements_text.data(),
// //       number_of_elements_text.data() + number_of_elements_text.length(),
// //       number_of_elements);
// //   if (result.ec != std::errc{}) {
// //     throw std::runtime_error("parse error");
// //   }

// //   std::cout << __func__ << "() number_of_elements: " << number_of_elements
// //             << "\n";
// //   constexpr size_t kEchoValuePosition = 4;
// //   return std::string{parts.at(kEchoValuePosition)};

// //   // for (size_t index = 1; index <= number_of_elements; ++index) {
// //   //   const size_t element_index = index * 2;
// //   //   std::cout << __func__ << "() " << element_index << " - "
// //   //             << parts.at(element_index) << "\n";
// //   // }
// // }

// [[nodiscard]] RespParser::Result ParseRespArray(std::string_view data) {
//   size_t cursor_position = 0;
//   size_t consumed_count = 0;

//   // Skip type marker
//   cursor_position++;

//   // Read number of elements
//   const auto first_crlf_position = data.find(kCRLF, cursor_position);
//   if (first_crlf_position == std::string_view::npos) {
//     return {
//         .has_error = true,
//     };
//   }

//   const auto first_crlf_end = first_crlf_position + kCRLF.length();
//   const auto number_of_elements_text =
//       data.substr(first_crlf_position, first_crlf_end);

//   size_t number_of_elements = 0;
//   const auto result = std::from_chars(
//       number_of_elements_text.data(),
//       number_of_elements_text.data() + number_of_elements_text.length(),
//       number_of_elements);
//   if (result.ec != std::errc{}) {
//     std::cout << __func__ << "() could not convert text to number: "
//               << std::quoted(number_of_elements_text) << "\n";
//     return {
//         .has_error = true,
//     };
//   }

//   consumed_count += first_crlf_end - cursor_position;
//   cursor_position = first_crlf_end;

//   // Parse first item

//   return {
//       .commands = {},
//       .consumed_count = 0,
//   };
// }

// [[nodiscard]] RespParser::Result ParseAsDataType(std::string_view data,
//                                                  DataType type) {
//   switch (type) {
//     case DataType::Array:
//       return ParseRespArray(data);
//     default:
//       return RespParser::Result{
//           .has_error = true,
//       };
//   }
// }

// }  // namespace

// RespParser::Result RespParser::ParseReceiveBuffer(
//     std::string_view receive_buffer) {
//   // *2\r\n$4\r\nECHO\r\n$3\r\nhey\r\n - ["ECHO", "hey"]
//   // response: $3\r\nhey\r\n

//   const auto data_type = FindDataType(receive_buffer);
//   return data_type.has_value()
//              ? ParseAsDataType(receive_buffer, data_type.value())
//              : Result{
//                    .has_error = true,
//                };
// }

// }  // namespace redis

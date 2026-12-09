#pragma once

#include <cstdint>
#include <string>
#include <variant>
#include <vector>

namespace redis::internal::resp {

struct Value;

struct SimpleString {
  std::string value;

  bool operator==(const SimpleString&) const = default;
};

struct SimpleError {
  std::string value;

  bool operator==(const SimpleError&) const = default;
};

struct Integer {
  std::int64_t value;

  bool operator==(const Integer&) const = default;
};

struct BulkString {
  std::string value;

  bool operator==(const BulkString&) const = default;
};

struct NullBulkString {
  std::string value;

  bool operator==(const NullBulkString&) const = default;
};

struct Array {
  std::vector<Value> elements;

  bool operator==(const Array&) const = default;
};

struct Value {
  std::variant<SimpleString,
               SimpleError,
               Integer,
               BulkString,
               NullBulkString,
               Array>
      data;

  bool operator==(const Value&) const = default;
};

}  // namespace redis::internal::resp

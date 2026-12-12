#include "internal/resp/serialize.hpp"

#include <format>
#include <sstream>

namespace redis::internal::resp {

std::string serializeValue(const Value& value);

std::string serializeValue(const SimpleString& simple_string) {
  return std::format("+{}\r\n", simple_string.value);
}

std::string serializeValue(const SimpleError& simple_error) {
  return std::format("-{}\r\n", simple_error.value);
}

std::string serializeValue(const Integer& integer) {
  return std::format(":{}\r\n", integer.value);
}

std::string serializeValue(const BulkString& bulk_string) {
  return std::format("${}\r\n{}\r\n", bulk_string.value.size(),
                     bulk_string.value);
}

std::string serializeValue(
    [[maybe_unused]] const NullBulkString& null_bulk_string) {
  return "$-1\r\n";
}

std::string serializeValue(const Array& array) {
  std::ostringstream os;
  os << "*" << array.elements.size() << "\r\n";
  for (const auto& element : array.elements) {
    os << serializeValue(element);
  }
  return os.str();
}

std::string serializeValue(const Value& value) {
  return std::visit([](const auto& value) { return serializeValue(value); },
                    value.data);
}

std::string serialize(const Value& value) {
  return serializeValue(value);
}

}  // namespace redis::internal::resp

#include "internal/resp/ostream_operators.hpp"

#include <utility>
#include <variant>

#include "internal/ostream_utils.hpp"

namespace redis::internal::resp {

std::ostream& operator<<(std::ostream& os, Error error) {
  switch (error) {
    case Error::NeedMoreData:
      os << "NeedMoreData";
      break;
    case Error::InvalidFormat:
      os << "InvalidFormat";
      break;
    case Error::UnsupportedType:
      os << "UnsupportedType";
      break;
    default:
      std::unreachable();
  }

  return os;
}

std::ostream& operator<<(std::ostream& os, const SimpleString& value) {
  return os << "SimpleString{" << value.value << "}";
}

std::ostream& operator<<(std::ostream& os, const SimpleError& value) {
  return os << "SimpleString{" << value.value << "}";
}

std::ostream& operator<<(std::ostream& os, const Integer& value) {
  return os << "Integer{" << value.value << "}";
}

std::ostream& operator<<(std::ostream& os, const BulkString& value) {
  return os << "BulkString{" << value.value << "}";
}

std::ostream& operator<<(std::ostream& os,
                         [[maybe_unused]] const NullBulkString& value) {
  return os << "NullBulkString{}";
}

std::ostream& operator<<(std::ostream& os, const Array& value) {
  using redis::internal::operator<<;

  return os << "Array" << value.elements << "}";
}

std::ostream& operator<<(std::ostream& os, const Value& value) {
  std::visit([&os](const auto& item) { os << item; }, value.data);
  return os;
}

}  // namespace redis::internal::resp

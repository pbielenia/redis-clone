#pragma once

#include <ostream>

#include "internal/resp/parser.hpp"
#include "internal/resp/values.hpp"

namespace redis::internal::resp {

std::ostream& operator<<(std::ostream& os, Error error);

std::ostream& operator<<(std::ostream& os, const SimpleString& value);
std::ostream& operator<<(std::ostream& os, const SimpleError& value);
std::ostream& operator<<(std::ostream& os, const Integer& value);
std::ostream& operator<<(std::ostream& os, const BulkString& value);
std::ostream& operator<<(std::ostream& os, const NullBulkString& value);
std::ostream& operator<<(std::ostream& os, const Array& value);
std::ostream& operator<<(std::ostream& os, const Value& value);

}  // namespace redis::internal::resp

#pragma once

#include <expected>
#include <ostream>

namespace redis::internal::tests {

template <typename Value, typename Error>
std::ostream& operator<<(std::ostream& os,
                         const std::expected<Value, Error> expected) {
  if (expected.has_value()) {
    os << expected.value();
  } else {
    os << expected.error();
  }

  return os;
}

}  // namespace redis::internal::tests

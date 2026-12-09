#pragma once

#include <optional>
#include <ostream>
#include <vector>

namespace redis::internal {

template <typename T>
std::ostream& operator<<(std::ostream& os, const std::optional<T>& data) {
  if (data.has_value()) {
    os << data.value();
  } else {
    os << "nullopt";
  }

  return os;
}

template <typename T>
std::ostream& operator<<(std::ostream& os, const std::vector<T>& data) {
  bool is_first = true;
  os << "[";

  for (const auto& item : data) {
    if (is_first) {
      os << item;
      is_first = false;
    } else {
      os << ", " << item;
    }
  }

  os << "]";

  return os;
}

}  // namespace redis::internal

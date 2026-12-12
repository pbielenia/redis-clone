#include "internal/database.hpp"

namespace redis::internal {

void Database::set(std::string_view key, std::string value) {
  data_.insert_or_assign(std::string{key}, std::move(value));
}

std::optional<std::string> Database::get(std::string_view key) {
  auto iterator = data_.find(key);
  return iterator != data_.end() ? std::make_optional(iterator->second)
                                 : std::nullopt;
}

bool Database::erase(std::string_view key) {
  if (auto iterator = data_.find(key); iterator != data_.end()) {
    data_.erase(iterator);
    return true;
  }
  return false;
}

}  // namespace redis::internal

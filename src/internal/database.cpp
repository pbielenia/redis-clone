#include "internal/database.hpp"

namespace redis::internal {

void Database::set(std::string_view key, std::string value) {
  // TODO
}

std::optional<std::string> Database::get(std::string_view key) {
  // TODO
  return {};
}

bool Database::erase(std::string_view key) {
  // TODO
  return false;
}

}  // namespace redis::internal

#pragma once

#include <optional>
#include <string>
#include <string_view>
#include <unordered_map>

#include "internal/database_interface.hpp"

namespace redis::internal {

class Database : public DatabaseInterface {
public:
  void set(std::string_view key, std::string value) override;
  std::optional<std::string> get(std::string_view key) override;
  bool erase(std::string_view key) override;

private:
  std::unordered_map<std::string, std::string> data_;
};

}  // namespace redis::internal

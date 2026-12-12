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
  struct StringHash {
    using is_transparent = void;

    std::size_t operator()(std::string_view value) const noexcept {
      return std::hash<std::string_view>{}(value);
    }
  };

  struct StringEqual {
    using is_transparent = void;

    bool operator()(std::string_view lhs, std::string_view rhs) const noexcept {
      return lhs == rhs;
    }
  };

  std::unordered_map<std::string, std::string, StringHash, StringEqual> data_;
};

}  // namespace redis::internal

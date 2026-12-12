#pragma once

#include <optional>
#include <string>
#include <string_view>

namespace redis::internal {

class DatabaseInterface {
public:
  virtual ~DatabaseInterface() = default;

  virtual void set(std::string_view key, std::string value) = 0;
  virtual std::optional<std::string> get(std::string_view key) = 0;
  virtual bool erase(std::string_view key) = 0;
};

}  // namespace redis::internal

#pragma once

#include <optional>
#include <string_view>

namespace redis::internal::resp {

class Cursor {
public:
  Cursor(std::string_view data);

  void skipChars(std::size_t count);
  std::string_view readChars(std::size_t count);
  std::optional<std::string_view> readLine();

  std::size_t consumedCount() const;
  std::size_t charsLeft() const;

private:
  std::string_view data_;
  std::size_t consumed_count_ = 0;
};

}  // namespace redis::internal::resp

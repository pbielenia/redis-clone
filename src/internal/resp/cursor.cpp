#include "internal/resp/cursor.hpp"

#include <cassert>

namespace redis::internal::resp {

namespace {

constexpr std::string_view kCrLf = "\r\n";

}  // namespace

Cursor::Cursor(std::string_view data) : data_{data} {}

void Cursor::skipChars(std::size_t count) {
  readChars(count);
}

std::string_view Cursor::readChars(std::size_t count) {
  assert(count <= charsLeft() && "readChars: not enough characters left");

  const auto chars = data_.substr(0, count);
  data_.remove_prefix(count);
  consumed_count_ += count;

  return chars;
}

std::optional<std::string_view> Cursor::readLine() {
  const auto line_end = data_.find(kCrLf);
  if (line_end == std::string_view::npos) {
    return std::nullopt;
  }

  const auto consume_count = line_end + kCrLf.length();
  auto line = readChars(consume_count);
  line.remove_suffix(kCrLf.length());
  return line;
}

std::size_t Cursor::consumedCount() const {
  return consumed_count_;
}

std::size_t Cursor::charsLeft() const {
  return data_.length();
}

}  // namespace redis::internal::resp

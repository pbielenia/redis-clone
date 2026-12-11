#include "utils/escape_crlf.hpp"

namespace redis::internal::tests {

std::string escapeCrLf(std::string_view value) {
  std::string result;

  for (char character : value) {
    switch (character) {
      case '\r':
        result += "\\r";
        break;
      case '\n':
        result += "\\n";
        break;
      default:
        result += character;
        break;
    }
  }

  return result;
}

}  // namespace redis::internal::tests

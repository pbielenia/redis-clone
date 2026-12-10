#pragma once

#include <cstddef>
#include <expected>
#include <span>
#include <vector>

namespace redis::internal {

// Buffers incoming data and processes complete RESP values.
// Incomplete values are retained until more data is received.
class RequestProcessor {
public:
  enum class Error {
    //
  };

  std::expected<void, Error> process(std::span<std::byte> incoming_data);

private:
  std::vector<std::byte> buffer_;
};

}  // namespace redis::internal

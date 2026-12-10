#include "request_processor.hpp"

#include <string_view>

#include "resp_parser.hpp"

// Drop TCP connection on:
// - invalid RESP format (protocol error)
// - socket error

namespace {
std::string_view makeStringView(const std::vector<std::byte>& buffer) {
  return std::string_view{reinterpret_cast<const char*>(buffer.data()),
                          buffer.size()};
}
}  // namespace

// TODO: rethink namespace naming
namespace redis::internal {

auto RequestProcessor::process(std::span<std::byte> incoming_data)
    -> std::expected<void, Error> {
  buffer_.append_range(incoming_data);

  auto resp_parser_result = resp::parse(makeStringView(buffer_));

  // TODO: add comment
  if (resp_parser_result.bytes_consumed > buffer_.size()) {
    // TODO
  }
  buffer_.erase(buffer_.begin(),
                buffer_.begin() + resp_parser_result.bytes_consumed);

  // TODO: add command parser
  // TODO: add command handler

  if (resp_parser_result.error) {
    // TODO
  }
}

}  // namespace redis::internal

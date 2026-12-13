#include "redis_session.hpp"

#include <cstddef>
#include <span>

#include "internal/resp/serialize.hpp"

namespace redis::internal {
RedisSession::RedisSession(tcp::Connection connection,
                           command::Handler& command_handler)
    : connection_{std::move(connection)},
      command_handler_{command_handler},
      input_handler_{
          std::make_unique<InputHandler>(resp::parse, command::parse)} {}

asio::awaitable<void> RedisSession::run() {
  std::array<std::byte, 4096> input_buffer;

  while (true) {
    const auto bytes_read = co_await connection_.read(input_buffer);

    if (!bytes_read.has_value()) {
      // TODO: add log message "The socket read failed."
      break;
    }

    if (bytes_read == 0) {
      // TODO: add log message "The connection was closed by the peer"
      break;
    }

    auto result = input_handler_->process(
        std::span{input_buffer}.first(bytes_read.value()));

    if (result.error.has_value()) {
      // TODO: add log message "The input contains an invalid RESP message."
      break;
    }

    for (const auto& command : result.commands) {
      const auto response = command_handler_.execute(command);
      const auto serialized = resp::serialize(response);
      co_await connection_.write(std::as_bytes(std::span{serialized}));
    }
  }

  // TODO: add log message "Closing the connection."
  connection_.close();
}

}  // namespace redis::internal

#pragma once

#include <cstddef>
#include <vector>

#include <asio.hpp>

#include "internal/command/handler.hpp"
#include "internal/tcp/connection.hpp"

namespace redis::internal {

class RedisSession {
public:
  explicit RedisSession(tcp::Connection connection,
                        command::Handler& command_handler);

  asio::awaitable<void> run();

private:
  asio::awaitable<void> processInput();
  asio::awaitable<bool> readData();
  asio::awaitable<void> processCommands();
  // asio::awaitable<void> sendResponse(const )

  std::vector<std::byte> input_buffer_;
  tcp::Connection connection_;
  command::Handler& command_handler_;
};

}  // namespace redis::internal

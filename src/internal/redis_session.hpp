#pragma once

#include <memory>

#include <asio.hpp>

#include "internal/command/handler.hpp"
#include "internal/input_handler.hpp"
#include "internal/tcp/connection.hpp"

namespace redis::internal {

class RedisSession {
public:
  explicit RedisSession(std::unique_ptr<tcp::Connection> connection,
                        command::Handler& command_handler);

  asio::awaitable<void> run();

private:
  std::unique_ptr<tcp::Connection> connection_;
  command::Handler& command_handler_;
  std::unique_ptr<InputHandler> input_handler_;
};

}  // namespace redis::internal

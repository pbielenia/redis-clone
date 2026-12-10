#pragma once

#include "internal/command/handler.hpp"
#include "internal/database.hpp"
#include "internal/tcp/connection.hpp"
#include "internal/tcp/server.hpp"
#include "redis/server.hpp"

namespace redis {

class Server::Impl {
public:
  explicit Impl(ServerPort port);

  void run();
  void stop();

private:
  asio::awaitable<void> acceptConnectionsInLoop();
  asio::awaitable<void> handleConnection(internal::tcp::Connection connection);

  asio::io_context io_context_;
  internal::tcp::Server tcp_server_;
  internal::Database database_;
  internal::command::Handler command_handler_;
};

}  // namespace redis

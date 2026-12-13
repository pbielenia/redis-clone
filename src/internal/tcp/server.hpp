#pragma once

#include <asio.hpp>

#include "internal/tcp/connection.hpp"
#include "redis/types.hpp"

namespace redis::internal::tcp {

class Server {
public:
  Server(asio::io_context& io_context, ServerPort port);

  ~Server() = default;

  Server(const Server&) = delete;
  Server& operator=(const Server&) = delete;

  asio::awaitable<tcp::Connection> accept();
  void close();
  bool isOpen() const noexcept;
  ServerPort getPort() const;

private:
  asio::ip::tcp::acceptor acceptor_;
};

}  // namespace redis::internal::tcp

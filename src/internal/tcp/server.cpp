#include "internal/tcp/server.hpp"

#include <asio/ip/tcp.hpp>
#include <asio/socket_base.hpp>
#include <asio/use_awaitable.hpp>

#include "internal/tcp/connection_impl.hpp"

namespace redis::internal::tcp {

Server::Server(asio::io_context& io_context, ServerPort port)
    : acceptor_{io_context} {
  const auto endpoint = asio::ip::tcp::endpoint{asio::ip::tcp::v4(), port};
  acceptor_.open(endpoint.protocol());
  acceptor_.set_option(asio::socket_base::reuse_address(true));
  acceptor_.bind(endpoint);
  acceptor_.listen(asio::socket_base::max_listen_connections);
}

asio::awaitable<std::unique_ptr<tcp::Connection>> Server::accept() {
  auto socket = co_await acceptor_.async_accept(asio::use_awaitable);
  co_return std::make_unique<tcp::ConnectionImpl>(std::move(socket));
}

void Server::close() {
  std::error_code error_code;
  acceptor_.close(error_code);
}

bool Server::isOpen() const noexcept {
  return acceptor_.is_open();
}

ServerPort Server::port() const {
  return acceptor_.local_endpoint().port();
}

}  // namespace redis::internal::tcp

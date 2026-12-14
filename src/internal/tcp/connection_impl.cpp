#include "internal/tcp/connection_impl.hpp"

#include <asio/error.hpp>
#include <asio/use_awaitable.hpp>

namespace redis::internal::tcp {

ConnectionImpl::ConnectionImpl(asio::ip::tcp::socket socket)
    : socket_{std::move(socket)},
      address_{socket_.remote_endpoint().address()},
      port_{socket_.remote_endpoint().port()} {}

asio::awaitable<std::expected<std::size_t, std::error_code>>
ConnectionImpl::read(std::span<std::byte> buffer) {
  std::error_code error_code;

  const auto bytes_read = co_await socket_.async_read_some(
      asio::buffer(buffer.data(), buffer.size()),
      asio::redirect_error(asio::use_awaitable, error_code));

  // The remote peer has gracefully closed the connection.
  if (error_code == asio::error::eof) {
    co_return 0;
  }

  // A socket operation has failed.
  if (error_code) {
    co_return std::unexpected{error_code};
  }

  co_return bytes_read;
}

asio::awaitable<void> ConnectionImpl::write(std::span<const std::byte> data) {
  if (data.empty()) {
    co_return;
  }

  co_await asio::async_write(socket_, asio::buffer(data.data(), data.size()),
                             asio::use_awaitable);
}

void ConnectionImpl::close() {
  std::error_code error_code;
  socket_.shutdown(asio::ip::tcp::socket::shutdown_both, error_code);
  socket_.close(error_code);
}

bool ConnectionImpl::isOpen() const noexcept {
  return socket_.is_open();
}

std::string ConnectionImpl::address() const {
  return address_.to_string();
}

std::uint16_t ConnectionImpl::port() const {
  return port_;
}

}  // namespace redis::internal::tcp

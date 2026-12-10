#include "internal/tcp/connection.hpp"

#include <system_error>

#include <asio/error.hpp>
#include <asio/use_awaitable.hpp>

namespace redis::internal::tcp {

Connection::Connection(asio::ip::tcp::socket socket)
    : socket_{std::move(socket)} {}

asio::awaitable<std::size_t> Connection::read(std::span<std::byte> buffer) {
  if (buffer.empty()) {
    co_return 0;
  }

  std::error_code error_code;

  const auto bytes_read = co_await socket_.async_read_some(
      asio::buffer(buffer.data(), buffer.size()),
      asio::redirect_error(asio::use_awaitable, error_code));

  if (error_code == asio::error::eof) {
    co_return 0;
  }

  if (error_code) {
    throw std::system_error(error_code);
  }

  co_return bytes_read;
}

asio::awaitable<void> Connection::write(std::span<const std::byte> data) {
  if (data.empty()) {
    co_return;
  }

  co_await asio::async_write(socket_, asio::buffer(data.data(), data.size()),
                             asio::use_awaitable);
}

void Connection::close() {
  std::error_code error_code;
  socket_.shutdown(asio::ip::tcp::socket::shutdown_both, error_code);
  socket_.close(error_code);
}

bool Connection::isOpen() const noexcept {
  return socket_.is_open();
}

}  // namespace redis::internal::tcp

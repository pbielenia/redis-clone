#pragma once

#include <cstddef>

#include <asio.hpp>

namespace redis::internal::tcp {

class Connection {
public:
  explicit Connection(asio::ip::tcp::socket socket);

  ~Connection() = default;

  Connection(Connection&&) noexcept = default;
  Connection& operator=(Connection&&) noexcept = default;

  Connection(const Connection&) = delete;
  Connection& operator=(const Connection&) = delete;

  asio::awaitable<std::size_t> read(std::span<std::byte> buffer);
  asio::awaitable<void> write(std::span<const std::byte> data);
  void close();
  bool isOpen() const noexcept;

private:
  asio::ip::tcp::socket socket_;
};

}  // namespace redis::internal::tcp

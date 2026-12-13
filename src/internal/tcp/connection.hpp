#pragma once

#include <cstddef>
#include <cstdint>
#include <expected>
#include <string>
#include <system_error>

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

  asio::awaitable<std::expected<std::size_t, std::error_code>> read(
      std::span<std::byte> buffer);
  asio::awaitable<void> write(std::span<const std::byte> data);
  void close();
  bool isOpen() const noexcept;

  std::string address() const;
  std::uint16_t port() const;

private:
  asio::ip::tcp::socket socket_;
  asio::ip::address address_;
  std::uint16_t port_;
};

}  // namespace redis::internal::tcp

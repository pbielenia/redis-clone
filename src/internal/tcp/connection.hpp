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
  Connection() = default;
  virtual ~Connection() = default;

  Connection(Connection&&) noexcept = default;
  Connection& operator=(Connection&&) noexcept = default;

  Connection(const Connection&) = delete;
  Connection& operator=(const Connection&) = delete;

  virtual asio::awaitable<std::expected<std::size_t, std::error_code>> read(
      std::span<std::byte> buffer) = 0;
  virtual asio::awaitable<void> write(std::span<const std::byte> data) = 0;
  virtual void close() = 0;
  virtual bool isOpen() const noexcept = 0;

  virtual std::string address() const = 0;
  virtual std::uint16_t port() const = 0;
};

}  // namespace redis::internal::tcp

#pragma once

#include <cstddef>
#include <cstdint>
#include <expected>
#include <string>
#include <system_error>

#include <asio.hpp>

#include "internal/tcp/connection.hpp"

namespace redis::internal::tcp {

class ConnectionImpl : public Connection {
public:
  explicit ConnectionImpl(asio::ip::tcp::socket socket);

  ~ConnectionImpl() = default;

  ConnectionImpl(ConnectionImpl&&) noexcept = default;
  ConnectionImpl& operator=(ConnectionImpl&&) noexcept = default;

  ConnectionImpl(const ConnectionImpl&) = delete;
  ConnectionImpl& operator=(const ConnectionImpl&) = delete;

  asio::awaitable<std::expected<std::size_t, std::error_code>> read(
      std::span<std::byte> buffer) override;
  asio::awaitable<void> write(std::span<const std::byte> data) override;
  void close() override;
  bool isOpen() const noexcept override;

  std::string address() const override;
  std::uint16_t port() const override;

private:
  asio::ip::tcp::socket socket_;
  asio::ip::address address_;
  std::uint16_t port_;
};

}  // namespace redis::internal::tcp

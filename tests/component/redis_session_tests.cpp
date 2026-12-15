#include <string_view>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "internal/redis_session.hpp"
#include "internal/tcp/connection.hpp"

namespace {

using namespace redis::internal;

MATCHER_P(EqualsText, expected, "") {
  const std::string_view actual(reinterpret_cast<const char*>(arg.data()),
                                arg.size());

  if (actual != expected) {
    *result_listener << "actual: " << actual << ", expected: " << expected;
    return false;
  }

  return true;
}

constexpr auto kPingCommand = std::string_view{"*1\r\n$4\r\nPING\r\n"};

class TcpConnectionMock : public tcp::Connection {
public:
  MOCK_METHOD((asio::awaitable<std::expected<std::size_t, std::error_code>>),
              read,
              (std::span<std::byte>),
              (override));
  MOCK_METHOD((asio::awaitable<void>),
              write,
              (std::span<const std::byte>),
              (override));
  MOCK_METHOD(void, close, (), (override));
  MOCK_METHOD(bool, isOpen, (), (const, noexcept, override));
  MOCK_METHOD(std::string, address, (), (const, override));
  MOCK_METHOD(std::uint16_t, port, (), (const, override));
};

class DatabaseMock : public DatabaseInterface {
public:
  MOCK_METHOD(void, set, (std::string_view key, std::string value), (override));
  MOCK_METHOD(std::optional<std::string>,
              get,
              (std::string_view key),
              (override));
  MOCK_METHOD(bool, erase, (std::string_view key), (override));
};

class RedisSessionTest : public testing::Test {
protected:
  void SetUp() override {
    command_handler_ = std::make_unique<command::Handler>(database_);

    auto tcp_connection =
        std::make_unique<testing::StrictMock<TcpConnectionMock>>();
    tcp_connection_mock_ = tcp_connection.get();

    EXPECT_CALL(*tcp_connection_mock_, close()).Times(::testing::AnyNumber());
    EXPECT_CALL(*tcp_connection_mock_, isOpen())
        .Times(::testing::AnyNumber())
        .WillRepeatedly(::testing::Return(true));
    EXPECT_CALL(*tcp_connection_mock_, address())
        .Times(::testing::AnyNumber())
        .WillRepeatedly(::testing::Return("127.0.0.1"));
    EXPECT_CALL(*tcp_connection_mock_, port())
        .Times(::testing::AnyNumber())
        .WillRepeatedly(::testing::Return(6379));

    redis_session_ = std::make_unique<RedisSession>(std::move(tcp_connection),
                                                    *command_handler_);
  }

  asio::io_context io_context_;
  testing::NiceMock<DatabaseMock> database_;
  std::unique_ptr<command::Handler> command_handler_;
  TcpConnectionMock* tcp_connection_mock_ = nullptr;
  std::unique_ptr<RedisSession> redis_session_;
};

asio::awaitable<std::expected<std::size_t, std::error_code>> make_read_result(
    std::string_view input, std::span<std::byte> output) {
  std::memcpy(output.data(), input.data(), input.size());
  co_return input.size();
}

asio::awaitable<void> make_successful_write() {
  co_return;
}

TEST_F(RedisSessionTest, HandlesCommandReceivedInTwoFragments) {
  EXPECT_CALL(*tcp_connection_mock_, read(testing::_))
      .WillOnce([](auto buffer) {
        return make_read_result(kPingCommand.substr(0, kPingCommand.size() / 2),
                                buffer);
      })
      .WillOnce([](auto buffer) {
        return make_read_result(kPingCommand.substr(kPingCommand.size() / 2),
                                buffer);
      })
      // TODO: use redis_session_->close() to close the session gracefully
      .WillOnce([](auto buffer) { return make_read_result("", buffer); });
  EXPECT_CALL(*tcp_connection_mock_, write(EqualsText("+PONG\r\n")))
      .WillOnce([]() { return make_successful_write(); });

  auto session_result =
      asio::co_spawn(io_context_, redis_session_->run(), asio::use_future);

  io_context_.run();

  EXPECT_NO_THROW(session_result.get());
}

}  // namespace

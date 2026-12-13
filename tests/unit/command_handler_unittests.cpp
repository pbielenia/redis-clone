#include <memory>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "internal/command/commands.hpp"
#include "internal/command/handler.hpp"
#include "internal/database_interface.hpp"
#include "internal/resp/ostream_operators.hpp"
#include "internal/resp/values.hpp"

namespace {
using namespace redis::internal;

class DatabaseMock : public DatabaseInterface {
public:
  MOCK_METHOD(void, set, (std::string_view key, std::string value), (override));
  MOCK_METHOD(std::optional<std::string>,
              get,
              (std::string_view key),
              (override));
  MOCK_METHOD(bool, erase, (std::string_view key), (override));
};

class CommandHandlerTest : public testing::Test {
protected:
  testing::StrictMock<DatabaseMock> database_;
  std::unique_ptr<command::Handler> handler_;

  void SetUp() override {
    handler_ = std::make_unique<command::Handler>(database_);
  }
};

TEST_F(CommandHandlerTest, PingCommandReturnsSimpleStringPongIfEmpty) {
  EXPECT_EQ(handler_->execute({command::PingCommand{}}),
            resp::Value{resp::SimpleString{"PONG"}});
}

TEST_F(CommandHandlerTest, PingCommandReturnsBulkStringMessageIfPresent) {
  EXPECT_EQ(handler_->execute({command::PingCommand{"message"}}),
            resp::Value{resp::BulkString{"message"}});
}

TEST_F(CommandHandlerTest, EchoCommandReturnsBulkStringMessage) {
  EXPECT_EQ(handler_->execute({command::EchoCommand{"message"}}),
            resp::Value{resp::BulkString{"message"}});
}

TEST_F(CommandHandlerTest, GetCommandReturnsNullBulkStringForMissingKey) {
  EXPECT_CALL(database_, get("key")).WillOnce(testing::Return(std::nullopt));
  EXPECT_EQ(handler_->execute({command::GetCommand{"key"}}),
            resp::Value{resp::NullBulkString{}});
}

TEST_F(CommandHandlerTest, GetCommandReturnsBulkStringValueForPresentKey) {
  EXPECT_CALL(database_, set("key", "value"));
  EXPECT_CALL(database_, get("key")).WillOnce(testing::Return("value"));
  std::ignore = handler_->execute({command::SetCommand{"key", "value"}});
  EXPECT_EQ(handler_->execute({command::GetCommand{"key"}}),
            resp::Value{resp::BulkString{"value"}});
}

TEST_F(CommandHandlerTest, SetCommandReturnsSimpleStringOkOnSuccess) {
  EXPECT_CALL(database_, set("key", "value"));
  EXPECT_EQ(handler_->execute({command::SetCommand{"key", "value"}}),
            resp::Value{resp::SimpleString{"OK"}});
}

TEST_F(CommandHandlerTest, SetCommandOverwritesExistingKey) {
  EXPECT_CALL(database_, set("key", "first"));
  EXPECT_CALL(database_, set("key", "second"));
  EXPECT_EQ(handler_->execute({command::SetCommand{"key", "first"}}),
            resp::Value{resp::SimpleString{"OK"}});
  EXPECT_EQ(handler_->execute({command::SetCommand{"key", "second"}}),
            resp::Value{resp::SimpleString{"OK"}});
}

}  // namespace

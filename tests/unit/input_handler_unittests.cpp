#include <format>
#include <memory>
#include <string_view>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "internal/command/ostream_operators.hpp"
#include "internal/command/parse.hpp"
#include "internal/input_handler.hpp"
#include "internal/resp/ostream_operators.hpp"
#include "internal/resp/parse.hpp"
#include "utils/make_resp_array.hpp"

namespace {

using namespace redis::internal;

constexpr auto kPingRawArray = std::string_view{"*1\r\n$4\r\nPING\r\n"};
const auto kPingResp = tests::makeRespArray({
    {resp::BulkString{"PING"}},
});
const auto kPingCommand = command::Command{command::PingCommand{}};

constexpr auto kEchoRawArray =
    std::string_view{"*2\r\n$4\r\nECHO\r\n$4\r\ntest\r\n"};
const auto kEchoResp = tests::makeRespArray({
    {resp::BulkString{"ECHO"}},
    {resp::BulkString{"test"}},
});
const auto kEchoCommand = command::Command{command::EchoCommand{"test"}};

constexpr auto kGetRawArray =
    std::string_view{"*2\r\n$3\r\nGET\r\n$5\r\nparam\r\n"};

constexpr auto kSimpleStringRaw = std::string_view{"+hello\r\n"};
const auto kSimpleStringResp = resp::Value{resp::SimpleString{"hello"}};

class InputHandlerTest : public testing::Test {
protected:
  testing::StrictMock<testing::MockFunction<resp::Result(std::string_view)>>
      resp_parse_;
  testing::StrictMock<testing::MockFunction<
      std::expected<command::Command, command::Error>(const resp::Value&)>>
      command_parse_;
  std::unique_ptr<InputHandler> handler_;

  void SetUp() override {
    handler_ = std::make_unique<InputHandler>(resp_parse_.AsStdFunction(),
                                              command_parse_.AsStdFunction());
  }
};

// first: 0
TEST_F(InputHandlerTest, EmptyInputReturnsNoCommands) {
  constexpr auto write = std::string_view{""};
  const auto result = handler_->process(std::as_bytes(std::span{write}));
  ASSERT_FALSE(result.error.has_value());
  ASSERT_TRUE(result.commands.empty());
}

// first: 1
TEST_F(InputHandlerTest, OneCommandInSingleWriteReturnsCommand) {
  constexpr auto write = kPingRawArray;

  EXPECT_CALL(resp_parse_, Call(write))
      .Times(1)
      .WillOnce(testing::Return(resp::Result{
          .values =
              {
                  kPingResp,
              },
          .bytes_consumed = write.size(),
          .error = std::nullopt,
      }));
  EXPECT_CALL(command_parse_, Call(kPingResp))
      .Times(1)
      .WillOnce(testing::Return(kPingCommand));

  const auto result = handler_->process(std::as_bytes(std::span{write}));
  ASSERT_FALSE(result.error.has_value());
  ASSERT_THAT(result.commands, testing::ElementsAre(kPingCommand));
}

// first: 2
TEST_F(InputHandlerTest, TwoCommandsInSingleWriteReturnsBothCommands) {
  const auto write = std::format("{}{}", kPingRawArray, kEchoRawArray);

  EXPECT_CALL(resp_parse_, Call(write))
      .Times(1)
      .WillOnce(testing::Return(resp::Result{
          .values =
              {
                  kPingResp,
                  kEchoResp,
              },
          .bytes_consumed = write.size(),
          .error = std::nullopt,
      }));
  EXPECT_CALL(command_parse_, Call(kPingResp))
      .Times(1)
      .WillOnce(testing::Return(kPingCommand));
  EXPECT_CALL(command_parse_, Call(kEchoResp))
      .Times(1)
      .WillOnce(testing::Return(kEchoCommand));

  const auto result = handler_->process(std::as_bytes(std::span{write}));
  ASSERT_FALSE(result.error.has_value());
  ASSERT_THAT(result.commands,
              testing::ElementsAre(kPingCommand, kEchoCommand));
}

// first: 2.5
TEST_F(InputHandlerTest,
       TwoCompleteCommandsFollowedByIncompleteCommandReturnsCompleteCommands) {
  const auto write =
      std::format("{}{}{}", kPingRawArray, kEchoRawArray,
                  kGetRawArray.substr(0, kGetRawArray.size() / 2));

  EXPECT_CALL(resp_parse_, Call(write))
      .Times(1)
      .WillOnce(testing::Return(resp::Result{
          .values =
              {
                  kPingResp,
                  kEchoResp,
              },
          .bytes_consumed = kPingRawArray.size() + kEchoRawArray.size(),
          .error = std::nullopt,
      }));
  EXPECT_CALL(command_parse_, Call(kPingResp))
      .Times(1)
      .WillOnce(testing::Return(kPingCommand));
  EXPECT_CALL(command_parse_, Call(kEchoResp))
      .Times(1)
      .WillOnce(testing::Return(kEchoCommand));

  const auto result = handler_->process(std::as_bytes(std::span{write}));
  ASSERT_FALSE(result.error.has_value());
  ASSERT_THAT(result.commands,
              testing::ElementsAre(kPingCommand, kEchoCommand));
}

TEST_F(InputHandlerTest, RespParserErrorReturnsError) {
  const auto write = std::string{"trash"};

  EXPECT_CALL(resp_parse_, Call(write))
      .Times(1)
      .WillOnce(testing::Return(resp::Result{
          .values = {},
          .bytes_consumed = 0,
          .error = resp::Error::UnsupportedType,
      }));

  const auto result = handler_->process(std::as_bytes(std::span{write}));
  ASSERT_THAT(result.error,
              testing::Optional(InputHandler::Error::InvalidRespInput));
  ASSERT_THAT(result.commands, testing::IsEmpty());
}

// Internal logic error
TEST_F(InputHandlerTest, RespParserConsumedMoreBytesThanAvailableReturnsError) {
  const auto write = std::string{kPingRawArray};

  EXPECT_CALL(resp_parse_, Call(write))
      .Times(1)
      .WillOnce(testing::Return(resp::Result{
          .values =
              {
                  kPingResp,
              },
          .bytes_consumed = write.size() + 1,
          .error = std::nullopt,
      }));

  const auto result = handler_->process(std::as_bytes(std::span{write}));
  ASSERT_THAT(result.error,
              testing::Optional(InputHandler::Error::InternalError));
  ASSERT_THAT(result.commands, testing::IsEmpty());
}

TEST_F(InputHandlerTest, CommandParserErrorReturnsError) {
  // write is correct, the error is artifically set in command parser result
  const auto write = std::string{kPingRawArray};

  EXPECT_CALL(resp_parse_, Call(write))
      .Times(1)
      .WillOnce(testing::Return(resp::Result{
          .values =
              {
                  kPingResp,
              },
          .bytes_consumed = write.size(),
          .error = std::nullopt,
      }));
  EXPECT_CALL(command_parse_, Call(kPingResp))
      .Times(1)
      .WillOnce(
          testing::Return(std::unexpected{command::Error::InvalidRootType}));

  const auto result = handler_->process(std::as_bytes(std::span{write}));
  ASSERT_THAT(result.error,
              testing::Optional(InputHandler::Error::InvalidCommand));
  ASSERT_THAT(result.commands, testing::IsEmpty());
}

// first: 0.5, second: 0.5
TEST_F(InputHandlerTest, OneCommandSplitAcrossTwoWritesReturnsCommand) {
  const auto write = std::string{kPingRawArray};
  const auto split_point = write.size() / 2;
  const auto first_write = std::string_view{write}.substr(0, split_point);
  const auto second_write = std::string_view{write}.substr(split_point);

  EXPECT_CALL(resp_parse_, Call(first_write))
      .Times(1)
      .WillOnce(testing::Return(resp::Result{
          .values = {},
          .bytes_consumed = 0,
          .error = std::nullopt,
      }));
  EXPECT_CALL(resp_parse_, Call(write))
      .Times(1)
      .WillOnce(testing::Return(resp::Result{
          .values =
              {
                  kPingResp,
              },
          .bytes_consumed = write.size(),
          .error = std::nullopt,
      }));

  EXPECT_CALL(command_parse_, Call(kPingResp))
      .Times(1)
      .WillOnce(testing::Return(kPingCommand));

  auto result = handler_->process(std::as_bytes(std::span{first_write}));
  ASSERT_FALSE(result.error.has_value());
  ASSERT_THAT(result.commands, testing::IsEmpty());

  result = handler_->process(std::as_bytes(std::span{second_write}));
  ASSERT_FALSE(result.error.has_value());
  ASSERT_THAT(result.commands, testing::ElementsAre(kPingCommand));
}

// first: 1.5, second: 0.5
TEST_F(InputHandlerTest,
       CompleteCommandAndIncompleteCommandAcrossTwoWritesReturnsBothCommands) {
  const auto write = std::format("{}{}", kPingRawArray, kEchoRawArray);
  const auto split_point = kPingRawArray.size() + kEchoRawArray.size() / 2;
  const auto first_write = std::string_view{write}.substr(0, split_point);
  const auto second_write = std::string_view{write}.substr(split_point);

  // First write
  EXPECT_CALL(resp_parse_, Call(first_write))
      .Times(1)
      .WillOnce(testing::Return(resp::Result{
          .values =
              {
                  kPingResp,
              },
          .bytes_consumed = kPingRawArray.size(),
          .error = std::nullopt,
      }));
  EXPECT_CALL(command_parse_, Call(kPingResp))
      .Times(1)
      .WillOnce(testing::Return(kPingCommand));

  // Second write
  EXPECT_CALL(resp_parse_, Call(kEchoRawArray))
      .Times(1)
      .WillOnce(testing::Return(resp::Result{
          .values =
              {
                  kEchoResp,
              },
          .bytes_consumed = kEchoRawArray.size(),
          .error = std::nullopt,
      }));

  EXPECT_CALL(command_parse_, Call(kEchoResp))
      .Times(1)
      .WillOnce(testing::Return(kEchoCommand));

  auto result = handler_->process(std::as_bytes(std::span{first_write}));
  ASSERT_FALSE(result.error.has_value());
  ASSERT_THAT(result.commands, testing::ElementsAre(kPingCommand));

  result = handler_->process(std::as_bytes(std::span{second_write}));
  ASSERT_FALSE(result.error.has_value());
  ASSERT_THAT(result.commands, testing::ElementsAre(kEchoCommand));
}

// first: 0.5, second: 1.5
TEST_F(InputHandlerTest, TwoCommandsSplitAcrossTwoWritesReturnsBothCommands) {
  const auto write = std::format("{}{}", kPingRawArray, kEchoRawArray);
  const auto split_point = kPingRawArray.size() / 2;
  const auto first_write = std::string_view{write}.substr(0, split_point);
  const auto second_write = std::string_view{write}.substr(split_point);

  // First write
  EXPECT_CALL(resp_parse_, Call(first_write))
      .Times(1)
      .WillOnce(testing::Return(resp::Result{
          .values = {},
          .bytes_consumed = 0,
          .error = std::nullopt,
      }));

  // Second write
  EXPECT_CALL(resp_parse_, Call(write))
      .Times(1)
      .WillOnce(testing::Return(resp::Result{
          .values =
              {
                  kPingResp,
                  kEchoResp,
              },
          .bytes_consumed = write.size(),
          .error = std::nullopt,
      }));

  EXPECT_CALL(command_parse_, Call(kPingResp))
      .Times(1)
      .WillOnce(testing::Return(kPingCommand));
  EXPECT_CALL(command_parse_, Call(kEchoResp))
      .Times(1)
      .WillOnce(testing::Return(kEchoCommand));

  auto result = handler_->process(std::as_bytes(std::span{first_write}));
  ASSERT_FALSE(result.error.has_value());
  ASSERT_THAT(result.commands, testing::IsEmpty());

  result = handler_->process(std::as_bytes(std::span{second_write}));
  ASSERT_FALSE(result.error.has_value());
  ASSERT_THAT(result.commands,
              testing::ElementsAre(kPingCommand, kEchoCommand));
}

// first: 0.5, second: 0, thrid: 0.5
TEST_F(InputHandlerTest, EmptyInputPreservesIncompleteCommand) {
  const auto write = std::string{kPingRawArray};
  const auto split_point = write.size() / 2;
  const auto first_write = std::string_view{write}.substr(0, split_point);
  const auto second_write = std::string{""};
  const auto third_write = std::string_view{write}.substr(split_point);

  // First write
  EXPECT_CALL(resp_parse_, Call(first_write))
      .Times(1)
      .WillOnce(testing::Return(resp::Result{
          .values = {},
          .bytes_consumed = 0,
          .error = std::nullopt,
      }));

  // Second write
  // ignored

  // Third write
  EXPECT_CALL(resp_parse_, Call(write))
      .Times(1)
      .WillOnce(testing::Return(resp::Result{
          .values =
              {
                  kPingResp,
              },
          .bytes_consumed = write.size(),
          .error = std::nullopt,
      }));
  EXPECT_CALL(command_parse_, Call(kPingResp))
      .Times(1)
      .WillOnce(testing::Return(kPingCommand));

  auto result = handler_->process(std::as_bytes(std::span{first_write}));
  ASSERT_FALSE(result.error.has_value());
  ASSERT_THAT(result.commands, testing::IsEmpty());

  result = handler_->process(std::as_bytes(std::span{second_write}));
  ASSERT_FALSE(result.error.has_value());
  ASSERT_THAT(result.commands, testing::IsEmpty());

  result = handler_->process(std::as_bytes(std::span{third_write}));
  ASSERT_FALSE(result.error.has_value());
  ASSERT_THAT(result.commands, testing::ElementsAre(kPingCommand));
}

// first: 0.5, second: 0.5 + 0.5, thrid: 0.5
TEST_F(InputHandlerTest, TwoCommandsSplitAcrossThreeWritesReturnsBothCommands) {
  const auto write = std::format("{}{}", kPingRawArray, kEchoRawArray);
  const auto first_split_point = kPingRawArray.size() / 2;
  const auto second_split_point =
      kPingRawArray.size() + kEchoRawArray.size() / 2;
  const auto first_write = std::string_view{write}.substr(0, first_split_point);
  const auto second_write = std::string_view{write}.substr(
      first_split_point, second_split_point - first_split_point);
  const auto third_write = std::string_view{write}.substr(second_split_point);

  // First write
  EXPECT_CALL(resp_parse_, Call(first_write))
      .Times(1)
      .WillOnce(testing::Return(resp::Result{
          .values = {},
          .bytes_consumed = 0,
          .error = std::nullopt,
      }));

  // Second write
  EXPECT_CALL(resp_parse_, Call(write.substr(0, second_split_point)))
      .Times(1)
      .WillOnce(testing::Return(resp::Result{
          .values =
              {
                  kPingResp,
              },
          .bytes_consumed = kPingRawArray.size(),
          .error = std::nullopt,
      }));
  EXPECT_CALL(command_parse_, Call(kPingResp))
      .Times(1)
      .WillOnce(testing::Return(kPingCommand));

  // Third write
  EXPECT_CALL(resp_parse_, Call(kEchoRawArray))
      .Times(1)
      .WillOnce(testing::Return(resp::Result{
          .values =
              {
                  kEchoResp,
              },
          .bytes_consumed = kEchoRawArray.size(),
          .error = std::nullopt,
      }));
  EXPECT_CALL(command_parse_, Call(kEchoResp))
      .Times(1)
      .WillOnce(testing::Return(kEchoCommand));

  auto result = handler_->process(std::as_bytes(std::span{first_write}));
  ASSERT_FALSE(result.error.has_value());
  ASSERT_THAT(result.commands, testing::IsEmpty());

  result = handler_->process(std::as_bytes(std::span{second_write}));
  ASSERT_FALSE(result.error.has_value());
  ASSERT_THAT(result.commands, testing::ElementsAre(kPingCommand));

  result = handler_->process(std::as_bytes(std::span{third_write}));
  ASSERT_FALSE(result.error.has_value());
  ASSERT_THAT(result.commands, testing::ElementsAre(kEchoCommand));
}

// first: 1 + 1 (invalid RESP) + 1
TEST_F(InputHandlerTest,
       RespParserErrorAfterSuccessfulCommandReturnsPartialResult) {
  const auto write =
      std::format("{}{}{}", kPingRawArray, "trash", kEchoRawArray);

  EXPECT_CALL(resp_parse_, Call(write))
      .Times(1)
      .WillOnce(testing::Return(resp::Result{
          .values =
              {
                  kPingResp,
              },
          .bytes_consumed = kPingRawArray.size(),
          .error = resp::Error::UnsupportedType,
      }));
  EXPECT_CALL(command_parse_, Call(kPingResp))
      .Times(1)
      .WillOnce(testing::Return(kPingCommand));

  auto result = handler_->process(std::as_bytes(std::span{write}));
  ASSERT_THAT(result.error,
              testing::Optional(InputHandler::Error::InvalidRespInput));
  ASSERT_THAT(result.commands, testing::ElementsAre(kPingCommand));
}

// first: 1 + 1 (invalid command) + 1
TEST_F(InputHandlerTest,
       CommandParserErrorAfterSuccessfulCommandReturnsPartialResult) {
  const auto write =
      std::format("{}{}{}", kPingRawArray, kSimpleStringRaw, kEchoRawArray);

  EXPECT_CALL(resp_parse_, Call(write))
      .Times(1)
      .WillOnce(testing::Return(resp::Result{
          .values =
              {
                  kPingResp,
                  kSimpleStringResp,
                  kEchoResp,
              },
          .bytes_consumed = write.size(),
          .error = std::nullopt,
      }));
  EXPECT_CALL(command_parse_, Call(kPingResp))
      .Times(1)
      .WillOnce(testing::Return(kPingCommand));
  EXPECT_CALL(command_parse_, Call(kSimpleStringResp))
      .Times(1)
      .WillOnce(
          testing::Return(std::unexpected{command::Error::InvalidRootType}));

  auto result = handler_->process(std::as_bytes(std::span{write}));
  ASSERT_THAT(result.error,
              testing::Optional(InputHandler::Error::InvalidCommand));
  ASSERT_THAT(result.commands, testing::ElementsAre(kPingCommand));
}

}  // namespace

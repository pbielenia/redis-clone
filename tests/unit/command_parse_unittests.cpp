#include <ostream>
#include <vector>

#include <gtest/gtest.h>

#include "internal/command/commands.hpp"
#include "internal/command/ostream_operators.hpp"
#include "internal/command/parse.hpp"
#include "internal/resp/ostream_operators.hpp"
#include "internal/resp/values.hpp"
#include "utils/ostream_expected.hpp"

namespace {

using namespace redis::internal;

struct TestCaseParams {
  std::string name;
  resp::Value input;
  std::expected<command::Command, command::Error> expected;
};

std::ostream& operator<<(std::ostream& os, const TestCaseParams& params) {
  using tests::operator<<;
  os << "input: " << params.input << ", expected: " << params.expected;
  return os;
}

resp::Value makeRespArray(std::vector<resp::Value> values) {
  return {resp::Array{values}};
}

class CommandParseTest : public testing::TestWithParam<TestCaseParams> {};

TEST_P(CommandParseTest, Parsing) {
  const auto actual = command::parse(GetParam().input);

  ASSERT_EQ(actual.has_value(), GetParam().expected.has_value());

  if (actual.has_value()) {
    ASSERT_EQ(actual.value(), GetParam().expected.value());
  } else {
    ASSERT_EQ(actual.error(), GetParam().expected.error());
  }
}

const auto kValidCommandsTestData = std::vector<TestCaseParams>{
    {
        .name = "PingNoArgs",
        .input = makeRespArray({
            {resp::BulkString{{"PING"}}},
        }),
        .expected = {command::PingCommand{}},
    },
    {
        .name = "PingOneArg",
        .input = makeRespArray({
            {resp::BulkString{{"PING"}}},
            {resp::BulkString{{"one"}}},
        }),
        .expected = {command::PingCommand{
            .message = "one",
        }},
    },
    {
        .name = "LowercasePingNoArgs",
        .input = makeRespArray({
            {resp::BulkString{{"ping"}}},
        }),
        .expected = {command::PingCommand{}},
    },
    {
        .name = "EchoOneArg",
        .input = makeRespArray({
            {resp::BulkString{{"ECHO"}}},
            {resp::BulkString{{"one"}}},
        }),
        .expected = {command::EchoCommand{
            .message = "one",
        }},
    },
    {
        .name = "LowercaseEchoOneArg",
        .input = makeRespArray({
            {resp::BulkString{{"echo"}}},
            {resp::BulkString{{"one"}}},
        }),
        .expected = {command::EchoCommand{
            .message = "one",
        }},
    },
    {
        .name = "EchoOneArgBinary",
        .input = makeRespArray({
            {resp::BulkString{{"ECHO"}}},
            {resp::BulkString{{"a\0b\0c"}}},
        }),
        .expected = {command::EchoCommand{
            .message = "a\0b\0c",
        }},
    },
    {
        .name = "EchoOneArgCRLF",
        .input = makeRespArray({
            {resp::BulkString{{"ECHO"}}},
            {resp::BulkString{{"\r\n"}}},
        }),
        .expected = {command::EchoCommand{
            .message = "\r\n",
        }},
    },
    {
        .name = "GetOneArg",
        .input = makeRespArray({
            {resp::BulkString{{"GET"}}},
            {resp::BulkString{{"param"}}},
        }),
        .expected = {command::GetCommand{
            .key = "param",
        }},
    },
    {
        .name = "LowercaseGetOneArg",
        .input = makeRespArray({
            {resp::BulkString{{"get"}}},
            {resp::BulkString{{"param"}}},
        }),
        .expected = {command::GetCommand{
            .key = "param",
        }},
    },
    {
        .name = "SetTwoArgs",
        .input = makeRespArray({
            {resp::BulkString{{"SET"}}},
            {resp::BulkString{{"param"}}},
            {resp::BulkString{{"value"}}},
        }),
        .expected = {command::SetCommand{
            .key = "param",
            .value = "value",
        }},
    },
    {
        .name = "LowercaseSetTwoArgs",
        .input = makeRespArray({
            {resp::BulkString{{"set"}}},
            {resp::BulkString{{"param"}}},
            {resp::BulkString{{"value"}}},
        }),
        .expected = {command::SetCommand{
            .key = "param",
            .value = "value",
        }},
    },
};

// SET with expiration - TODO

const auto kInvalidRoot = std::vector<TestCaseParams>{
    {
        .name = "NonArrayRootValue",
        .input = {resp::BulkString{{"PING"}}},
        .expected = std::unexpected{command::Error::InvalidRootType},
    },
    {
        .name = "EmptyRootArray",
        .input = makeRespArray({}),
        .expected = std::unexpected{command::Error::EmptyInput},
    },
    {
        .name = "FirstElementIsNotBulkString",
        .input = makeRespArray({
            {resp::SimpleString{{"PING"}}},
        }),
        .expected = std::unexpected{command::Error::InvalidCommandRespType},
    },
    {
        .name = "UnknownCommand",
        .input = makeRespArray({
            {resp::BulkString{{"TEAPOT"}}},
        }),
        .expected = std::unexpected{command::Error::NotSupportedCommand},
    },
};

const auto kInvalidArguments = std::vector<TestCaseParams>{
    {
        .name = "PingTwoArgs",
        .input = makeRespArray({
            {resp::BulkString{{"PING"}}},
            {resp::BulkString{{"PONG"}}},
            {resp::BulkString{{"PING"}}},
        }),
        .expected = std::unexpected{command::Error::InvalidArguments},
    },
    {
        .name = "EchoNoArgs",
        .input = makeRespArray({
            {resp::BulkString{{"ECHO"}}},
        }),
        .expected = std::unexpected{command::Error::InvalidArguments},
    },
    {
        .name = "EchoTwoArgs",
        .input = makeRespArray({
            {resp::BulkString{{"ECHO"}}},
            {resp::BulkString{{"PONG"}}},
            {resp::BulkString{{"PING"}}},
        }),
        .expected = std::unexpected{command::Error::InvalidArguments},
    },
    {
        .name = "EchoOneArgNonBulkString",
        .input = makeRespArray({
            {resp::BulkString{{"ECHO"}}},
            {resp::SimpleString{{"PONG"}}},
        }),
        .expected = std::unexpected{command::Error::InvalidArguments},
    },
    {
        .name = "GetNoArgs",
        .input = makeRespArray({
            {resp::BulkString{{"GET"}}},
        }),
        .expected = std::unexpected{command::Error::InvalidArguments},
    },
    {
        .name = "GetOneArgsNonBulkString",
        .input = makeRespArray({
            {resp::BulkString{{"GET"}}},
            {resp::SimpleString{{"param"}}},
        }),
        .expected = std::unexpected{command::Error::InvalidArguments},
    },
    {
        .name = "GetTwoArgs",
        .input = makeRespArray({
            {resp::BulkString{{"GET"}}},
            {resp::BulkString{{"param"}}},
            {resp::BulkString{{"another"}}},
        }),
        .expected = std::unexpected{command::Error::InvalidArguments},
    },
    {
        .name = "SetNoArgs",
        .input = makeRespArray({
            {resp::BulkString{{"SET"}}},
        }),
        .expected = std::unexpected{command::Error::InvalidArguments},
    },
    {
        .name = "SetOneArg",
        .input = makeRespArray({
            {resp::BulkString{{"SET"}}},
            {resp::BulkString{{"param"}}},
        }),
        .expected = std::unexpected{command::Error::InvalidArguments},
    },
    {
        .name = "SetNonBulkStringKey",
        .input = makeRespArray({
            {resp::BulkString{{"SET"}}},
            {resp::SimpleString{{"param"}}},
            {resp::BulkString{{"value"}}},
        }),
        .expected = std::unexpected{command::Error::InvalidArguments},
    },
    {
        .name = "SetNonBulkStringValue",
        .input = makeRespArray({
            {resp::BulkString{{"SET"}}},
            {resp::BulkString{{"param"}}},
            {resp::SimpleString{{"value"}}},
        }),
        .expected = std::unexpected{command::Error::InvalidArguments},
    },
};
// - SET with expiration - TODO

auto test_name =
    [](const testing::TestParamInfo<CommandParseTest::ParamType>& info) {
      return info.param.name;
    };

INSTANTIATE_TEST_SUITE_P(ValidCommands,
                         CommandParseTest,
                         testing::ValuesIn(kValidCommandsTestData),
                         test_name);

INSTANTIATE_TEST_SUITE_P(InvalidRoot,
                         CommandParseTest,
                         testing::ValuesIn(kInvalidRoot),
                         test_name);

INSTANTIATE_TEST_SUITE_P(InvalidArguments,
                         CommandParseTest,
                         testing::ValuesIn(kInvalidArguments),
                         test_name);

}  // namespace

#include <ostream>
#include <string>

#include <gtest/gtest.h>

#include "internal/ostream_utils.hpp"
#include "internal/resp/ostream_operators.hpp"
#include "internal/resp/parse.hpp"
#include "utils/escape_crlf.hpp"

namespace redis::internal::resp {
std::ostream& operator<<(std::ostream& os, const Result& result) {
  using redis::internal::operator<<;
  os << "values: " << result.values
     << ", bytes_consumed: " << result.bytes_consumed
     << ", error: " << result.error;
  return os;
}
}  // namespace redis::internal::resp

namespace {

using namespace redis::internal;

struct TestCaseParams {
  std::string name;
  std::string input;
  resp::Result expected;
};

std::ostream& operator<<(std::ostream& os, const TestCaseParams& params) {
  using redis::internal::operator<<;
  os << "input: " << tests::escapeCrLf(params.input) << ", expected: {"
     << params.expected << "}";
  return os;
}

class RespParserTest : public testing::TestWithParam<TestCaseParams> {};

TEST_P(RespParserTest, ParsesComand) {
  const auto result = resp::parse(GetParam().input);
  EXPECT_EQ(result.values, GetParam().expected.values);
  EXPECT_EQ(result.bytes_consumed, GetParam().expected.bytes_consumed);
  EXPECT_EQ(result.error, GetParam().expected.error);
}

const auto kCommonTestData = std::vector<TestCaseParams>{
    {
        .name = "MissingDataType",
        .input = "PING\r\n",
        .expected =
            {
                .error = resp::Error::UnsupportedType,
            },
    },
};

const auto kSimpleStringTestData = std::vector<TestCaseParams>{
    {
        .name = "Empty",
        .input = "+\r\n",
        .expected =
            {
                .values =
                    {
                        {resp::SimpleString{""}},
                    },
                .bytes_consumed = 3,
            },
    },
    {
        .name = "NonEmpty",
        .input = "+PING\r\n",
        .expected =
            {
                .values =
                    {
                        {resp::SimpleString{"PING"}},
                    },
                .bytes_consumed = 7,
            },
    },
    {
        .name = "Incomplete",
        .input = "+PING",
        .expected =
            {
                .values = {},
                .bytes_consumed = 0,
            },
    },
    {
        .name = "MultipleComplete",
        .input = "+PING\r\n+one\r\n",
        .expected =
            {
                .values =
                    {
                        {resp::SimpleString{"PING"}},
                        {resp::SimpleString{"one"}},
                    },
                .bytes_consumed = 13,
            },
    },
    {
        .name = "MultipleIncomplete",
        .input = "+PING\r\n+PIN",
        .expected =
            {
                .values =
                    {
                        {resp::SimpleString{"PING"}},
                    },
                .bytes_consumed = 7,
            },
    },
    {
        .name = "MissingLF",
        .input = "+PING\r",
        .expected = {},
    },
    {
        .name = "MissingCR",
        .input = "+PING\n",
        .expected = {},
    },

};

const auto kBulkStringTestData = std::vector<TestCaseParams>{
    {
        .name = "Empty",
        .input = "$0\r\n\r\n",
        .expected =
            {
                .values =
                    {
                        {resp::BulkString{""}},
                    },
                .bytes_consumed = 6,
            },
    },
    {
        .name = "NonEmpty",
        .input = "$4\r\nPING\r\n",
        .expected =
            {
                .values =
                    {
                        {resp::BulkString{"PING"}},
                    },
                .bytes_consumed = 10,
            },
    },
    {
        .name = "IncompleteContent",
        .input = "$4\r\nPIN",
        .expected =
            {
                .values = {},
                .bytes_consumed = 0,
            },
    },
    {
        .name = "IncompleteLineBreak",
        .input = "$4\r\nPING\r",
        .expected =
            {
                .values = {},
                .bytes_consumed = 0,
            },
    },
    {
        .name = "MultipleComplete",
        .input = "$4\r\nPING\r\n$3\r\none\r\n",
        .expected =
            {
                .values =
                    {
                        {resp::BulkString{"PING"}},
                        {resp::BulkString{"one"}},
                    },
                .bytes_consumed = 19,
            },
    },
    {
        .name = "MultipleIncomplete",
        .input = "$4\r\nPING\r\n$3\r\non",
        .expected =
            {
                .values =
                    {
                        {resp::BulkString{"PING"}},
                    },
                .bytes_consumed = 10,
            },
    },
    {
        .name = "ContentWithLineBreak",
        .input = "$6\r\nPI\r\nNG\r\n",
        .expected =
            {
                .values =
                    {
                        {resp::BulkString{"PI\r\nNG"}},
                    },
                .bytes_consumed = 12,
            },
    },
    {
        .name = "ContentWithBinaryData",
        .input = std::string{"$3\r\n\0\0\0\r\n", 9},
        .expected =
            {
                .values =
                    {
                        {resp::BulkString{std::string{"\0\0\0", 3}}},
                    },
                .bytes_consumed = 9,
            },
    },
    {
        .name = "InvalidLengthNumber",
        .input = "$-2\r\nPING\r\n",
        .expected =
            {
                .error = resp::Error::InvalidFormat,
            },
    },
    {
        .name = "InvalidLengthType",
        .input = "$one\r\nPING\r\n",
        .expected =
            {
                .error = resp::Error::InvalidFormat,
            },
    },
    {
        .name = "LengthOverflowU64Bit",
        .input = "$18446744073709551616\r\n",
        .expected =
            {
                .error = resp::Error::InvalidFormat,
            },
    },
    {
        .name = "LengthMaxU64Bit",
        .input = "$18446744073709551615\r\n",
        .expected =
            {
                .values = {},
                .bytes_consumed = 0,
            },
    },
    {
        .name = "NullBulkString",
        .input = "$-1\r\n",
        .expected =
            {
                .values =
                    {
                        {resp::NullBulkString{}},
                    },
                .bytes_consumed = 5,
            },
    },
};

const auto kArrayTestData = std::vector<TestCaseParams>{
    {
        .name = "Empty",
        .input = "*0\r\n",
        .expected =
            {
                .values =
                    {
                        {resp::Array{}},
                    },
                .bytes_consumed = 4,
            },
    },
    {
        .name = "OneSimpleString",
        .input = "*1\r\n+PING\r\n",
        .expected =
            {
                .values =
                    {
                        {
                            resp::Array{
                                .elements =
                                    {
                                        {resp::SimpleString{"PING"}},
                                    },
                            },
                        },
                    },
                .bytes_consumed = 11,
            },
    },
    {
        .name = "OneBulkString",
        .input = "*1\r\n$4\r\nPING\r\n",
        .expected =
            {
                .values =
                    {
                        {
                            resp::Array{
                                .elements =
                                    {
                                        {resp::BulkString{"PING"}},
                                    },
                            },
                        },
                    },
                .bytes_consumed = 14,
            },
    },
    {
        .name = "SimpleAndBulkString",
        .input = "*2\r\n+PING\r\n$4\r\nPONG\r\n",
        .expected =
            {
                .values =
                    {
                        {
                            resp::Array{
                                .elements =
                                    {
                                        {resp::SimpleString{"PING"}},
                                        {resp::BulkString{"PONG"}},
                                    },
                            },
                        },
                    },
                .bytes_consumed = 21,
            },
    },
    {
        .name = "NestedArray",
        .input = "*2\r\n*1\r\n+PING\r\n+PONG\r\n",
        .expected =
            {
                .values =
                    {
                        {
                            resp::Array{
                                {
                                    {
                                        resp::Array{
                                            {
                                                {resp::SimpleString{"PING"}},
                                            },
                                        },
                                    },
                                    {resp::SimpleString{"PONG"}},
                                },
                            },
                        },
                    },
                .bytes_consumed = 22,
            },
    },
    {
        .name = "MissingSecondElement",
        .input = "*2\r\n+PING\r\n",
        .expected =
            {
                .values = {},
                .bytes_consumed = 0,
            },
    },
    {
        .name = "IncompleteBulkString",
        .input = "*1\r\n$4\r\nPIN",
        .expected =
            {
                .values = {},
                .bytes_consumed = 0,
            },
    },
    {
        .name = "LengthOverflowMaxU64Bit",
        .input = "*18446744073709551616\r\n",
        .expected =
            {
                .error = resp::Error::InvalidFormat,
            },
    },
};

auto test_name =
    [](const testing::TestParamInfo<RespParserTest::ParamType>& info) {
      return info.param.name;
    };

INSTANTIATE_TEST_SUITE_P(Common,
                         RespParserTest,
                         testing::ValuesIn(kCommonTestData),
                         test_name);

INSTANTIATE_TEST_SUITE_P(SimpleString,
                         RespParserTest,
                         testing::ValuesIn(kSimpleStringTestData),
                         test_name);

INSTANTIATE_TEST_SUITE_P(BulkString,
                         RespParserTest,
                         testing::ValuesIn(kBulkStringTestData),
                         test_name);

INSTANTIATE_TEST_SUITE_P(Array,
                         RespParserTest,
                         testing::ValuesIn(kArrayTestData),
                         test_name);

}  // namespace

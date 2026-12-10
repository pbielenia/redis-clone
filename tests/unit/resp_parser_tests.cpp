#include <ostream>
#include <string>

#include <gtest/gtest.h>

#include "internal/ostream_utils.hpp"
#include "internal/resp/ostream_operators.hpp"
#include "internal/resp/parser.hpp"

using namespace redis::internal;

struct RespParserTestParams {
  std::string name;
  std::string input;
  resp::Result expected;
};

namespace redis::internal::resp {
std::ostream& operator<<(std::ostream& os, const Result& result) {
  using redis::internal::operator<<;
  os << "values: " << result.values
     << ", bytes_consumed: " << result.bytes_consumed
     << ", error: " << result.error;
  return os;
}
}  // namespace redis::internal::resp

void PrintTo(const RespParserTestParams& params, std::ostream* os) {
  *os << "input: " << params.input << ", expected: {" << params.expected << "}";
  *os << "\n";
}

class RespParserTest : public testing::TestWithParam<RespParserTestParams> {};

TEST_P(RespParserTest, ParsesComand) {
  const auto result = resp::parse(GetParam().input);
  EXPECT_EQ(result.values, GetParam().expected.values);
  EXPECT_EQ(result.bytes_consumed, GetParam().expected.bytes_consumed);
  EXPECT_EQ(result.error, GetParam().expected.error);
}

const auto simple_values = std::vector<RespParserTestParams>{
    {

        .name = "SimpleStringEmpty",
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
        .name = "SimpleStringPing",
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
};

const auto multiple_values = std::vector<RespParserTestParams>{
    {
        .name = "SimpleString",
        .input = "+PING\r\n+PONG\r\n",
        .expected =
            {
                .values =
                    {
                        {resp::SimpleString{"PING"}},
                        {resp::SimpleString{"PONG"}},
                    },
                .bytes_consumed = 14,
            },
    },
    {
        .name = "SimpleStringNotComplete",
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
};

const auto error_values = std::vector<RespParserTestParams>{
    {
        .name = "MissingCRLF",
        .input = "+PING",
        .expected = {},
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
    {
        .name = "MissingDataType",
        .input = "PING\r\n",
        .expected =
            {
                .error = resp::Error::UnsupportedType,
            },
    },
};

auto test_name =
    [](const testing::TestParamInfo<RespParserTest::ParamType>& info) {
      return info.param.name;
    };

INSTANTIATE_TEST_SUITE_P(SimpleValues,
                         RespParserTest,
                         testing::ValuesIn(simple_values),
                         test_name);

INSTANTIATE_TEST_SUITE_P(MultipleValues,
                         RespParserTest,
                         testing::ValuesIn(multiple_values),
                         test_name);

INSTANTIATE_TEST_SUITE_P(ErrorValues,
                         RespParserTest,
                         testing::ValuesIn(error_values),
                         test_name);

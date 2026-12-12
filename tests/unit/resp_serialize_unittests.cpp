#include <ostream>
#include <string>

#include <gtest/gtest.h>

#include "internal/resp/ostream_operators.hpp"
#include "internal/resp/serialize.hpp"
#include "internal/resp/values.hpp"
#include "utils/escape_crlf.hpp"
#include "utils/make_resp_array.hpp"

namespace {
using namespace redis::internal;

struct TestCaseParams {
  std::string name;
  resp::Value input;
  std::string expected;
};

std::ostream& operator<<(std::ostream& os, const TestCaseParams& params) {
  using redis::internal::resp::operator<<;
  os << "input: " << params.input
     << ", expected: " << tests::escapeCrLf(params.expected);
  return os;
}

class RespSerializeTest : public testing::TestWithParam<TestCaseParams> {};

TEST_P(RespSerializeTest, SerializesRespValue) {
  EXPECT_EQ(resp::serialize(GetParam().input), GetParam().expected);
}

const auto kTestData = std::vector<TestCaseParams>{
    {
        .name = "SimpleStringWithValue",
        .input = resp::Value{resp::SimpleString{"PING"}},
        .expected = "+PING\r\n",
    },
    {
        .name = "SimpleStringEmpty",
        .input = resp::Value{resp::SimpleString{""}},
        .expected = "+\r\n",
    },
    {
        .name = "SimpleErrorWithValue",
        .input = resp::Value{resp::SimpleError{"message"}},
        .expected = "-message\r\n",
    },
    {
        .name = "SimpleErrorEmpty",
        .input = resp::Value{resp::SimpleError{""}},
        .expected = "-\r\n",
    },
    {
        .name = "IntegerZero",
        .input = resp::Value{resp::Integer{0}},
        .expected = ":0\r\n",
    },
    {
        .name = "IntegerPositive",
        .input = resp::Value{resp::Integer{123}},
        .expected = ":123\r\n",
    },
    {
        .name = "IntegerNegative",
        .input = resp::Value{resp::Integer{-123}},
        .expected = ":-123\r\n",
    },
    {
        .name = "BulkStringSimple",
        .input = resp::Value{resp::BulkString{"message"}},
        .expected = "$7\r\nmessage\r\n",
    },
    {
        .name = "BulkStringEmpty",
        .input = resp::Value{resp::BulkString{""}},
        .expected = "$0\r\n\r\n",
    },
    {
        .name = "BulkStringWithCRLF",
        .input = resp::Value{resp::BulkString{"mess\r\nage"}},
        .expected = "$9\r\nmess\r\nage\r\n",
    },
    {
        .name = "BulkStringWithBinary",
        .input = resp::Value{resp::BulkString{std::string{"mess\0\0age", 9}}},
        .expected = std::string{"$9\r\nmess\0\0age\r\n", 15},
    },
    {
        .name = "NullBulkString",
        .input = resp::Value{resp::NullBulkString{}},
        .expected = "$-1\r\n",
    },
    {
        .name = "ArrayEmpty",
        .input = tests::makeRespArray({}),
        .expected = "*0\r\n",
    },
    {
        .name = "ArrayWithOneItem",
        .input = tests::makeRespArray({
            {resp::SimpleString{"first"}},
        }),
        .expected = "*1\r\n+first\r\n",
    },
    {
        .name = "ArrayWithTwoItemsDifferentTypes",
        .input = tests::makeRespArray({
            {resp::BulkString{"first"}},
            {resp::SimpleString{"second"}},
        }),
        .expected = "*2\r\n$5\r\nfirst\r\n+second\r\n",
    },
    {
        .name = "ArrayNested",
        .input = tests::makeRespArray({
            tests::makeRespArray({
                {resp::SimpleString{"first"}},
            }),
            {resp::SimpleString{"second"}},
        }),
        .expected = "*2\r\n*1\r\n+first\r\n+second\r\n",
    },
    {
        .name = "ArrayWithEmptyArray",
        .input = tests::makeRespArray({
            tests::makeRespArray({}),
        }),
        .expected = "*1\r\n*0\r\n",
    },
};

auto test_name =
    [](const testing::TestParamInfo<RespSerializeTest::ParamType>& info) {
      return info.param.name;
    };

INSTANTIATE_TEST_SUITE_P(Common,
                         RespSerializeTest,
                         testing::ValuesIn(kTestData),
                         test_name);

}  // namespace

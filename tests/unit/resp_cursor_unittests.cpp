#include <optional>
#include <string>
#include <vector>

#include <gtest/gtest.h>

#include "internal/ostream_utils.hpp"
#include "internal/resp/cursor.hpp"
#include "utils/escape_crlf.hpp"

namespace {

using namespace redis::internal;

struct Result {
  std::optional<std::string> chars;
  std::size_t consumed_count = 0;
  std::size_t chars_left = 0;
};

struct TestCaseParams {
  std::string input;
  std::vector<Result> expected;
};

std::ostream& operator<<(std::ostream& os, const Result& result) {
  using redis::internal::operator<<;
  os << "chars: " << result.chars
     << ", consumed_count: " << result.consumed_count
     << ", chars_left: " << result.chars_left;
  return os;
}

std::ostream& operator<<(std::ostream& os, const TestCaseParams& params) {
  using redis::internal::operator<<;
  os << "input: " << tests::escapeCrLf(params.input) << ", expected: {"
     << params.expected << "}";
  return os;
}

class RespCursorTest : public testing::TestWithParam<TestCaseParams> {};

TEST_F(RespCursorTest, SkipChars) {
  constexpr auto input = std::string_view{"one\n\r"};
  resp::Cursor cursor(input);

  ASSERT_EQ(cursor.consumedCount(), 0);
  ASSERT_EQ(cursor.charsLeft(), input.length());

  cursor.skipChars(0);
  ASSERT_EQ(cursor.consumedCount(), 0);
  ASSERT_EQ(cursor.charsLeft(), input.length());

  cursor.skipChars(1);
  ASSERT_EQ(cursor.consumedCount(), 1);
  ASSERT_EQ(cursor.charsLeft(), input.length() - 1);

  cursor.skipChars(2);
  ASSERT_EQ(cursor.consumedCount(), 3);
  ASSERT_EQ(cursor.charsLeft(), input.length() - 3);

  ASSERT_EQ(cursor.readChars(2), "\n\r");
  ASSERT_EQ(cursor.consumedCount(), 5);
  ASSERT_EQ(cursor.charsLeft(), 0);
}

TEST_F(RespCursorTest, ReadChars) {
  constexpr auto input = std::string_view{"one\n\r"};
  resp::Cursor cursor(input);

  ASSERT_EQ(cursor.consumedCount(), 0);
  ASSERT_EQ(cursor.charsLeft(), input.length());

  cursor.readChars(0);
  ASSERT_EQ(cursor.consumedCount(), 0);
  ASSERT_EQ(cursor.charsLeft(), input.length());

  ASSERT_EQ(cursor.readChars(1), "o");
  ASSERT_EQ(cursor.consumedCount(), 1);
  ASSERT_EQ(cursor.charsLeft(), input.length() - 1);

  ASSERT_EQ(cursor.readChars(3), "ne\n");
  ASSERT_EQ(cursor.consumedCount(), 4);
  ASSERT_EQ(cursor.charsLeft(), input.length() - 4);
}

TEST_P(RespCursorTest, ReadLine) {
  resp::Cursor cursor{GetParam().input};

  ASSERT_EQ(cursor.consumedCount(), 0);
  ASSERT_EQ(cursor.charsLeft(), GetParam().input.length());

  for (const auto& expected : GetParam().expected) {
    const auto result = cursor.readLine();
    ASSERT_EQ(result, expected.chars);
    ASSERT_EQ(cursor.consumedCount(), expected.consumed_count);
    ASSERT_EQ(cursor.charsLeft(), expected.chars_left);
  }
}

const auto values_readline = std::vector<TestCaseParams>{
    {
        .input = "",
        .expected =
            {
                {
                    .chars = std::nullopt,
                    .consumed_count = 0,
                    .chars_left = 0,
                },
            },
    },
    {
        .input = "\r\n",
        .expected =
            {
                {
                    .chars = "",
                    .consumed_count = 2,
                    .chars_left = 0,
                },
            },
    },
    {
        .input = "one\r\n",
        .expected =
            {
                {
                    .chars = "one",
                    .consumed_count = 5,
                    .chars_left = 0,
                },
            },
    },
    {
        .input = "one\r\ntwo\r\n",
        .expected =
            {
                {
                    .chars = "one",
                    .consumed_count = 5,
                    .chars_left = 5,
                },
                {
                    .chars = "two",
                    .consumed_count = 10,
                    .chars_left = 0,
                },
            },
    },
    {
        .input = "one\r",
        .expected =
            {
                {
                    .chars = std::nullopt,
                    .consumed_count = 0,
                    .chars_left = 4,
                },
            },
    },
    {
        .input = "one\r\ntwo",
        .expected =
            {
                {
                    .chars = "one",
                    .consumed_count = 5,
                    .chars_left = 3,
                },
                {
                    .chars = std::nullopt,
                    .consumed_count = 5,
                    .chars_left = 3,
                },
            },
    },
};

INSTANTIATE_TEST_SUITE_P(ReadLine,
                         RespCursorTest,
                         testing::ValuesIn(values_readline));

}  // namespace

#include <ostream>
#include <string>

#include <gtest/gtest.h>

#include "internal/resp_parser.hpp"

using redis::internal::Command;
using redis::internal::RespParser;

struct RespParserTestParams {
  std::string input;
  RespParser::Result expected;
};

template <typename T>
std::string ToString(const std::vector<T>& data);

template <typename T>
std::string ToString(const std::optional<T>& data);

std::ostream& operator<<(std::ostream& os, const Command& command) {
  os << "type: " << redis::internal::ToString(command.type)
     << ", arguments: " << ToString(command.arguments);
  return os;
}

std::ostream& operator<<(std::ostream& os, const RespParser::Result& result) {
  os << "commands: " << ToString(result.commands)
     << ", bytes_consumed: " << result.bytes_consumed
     << ", error: " << ToString(result.error);
  return os;
}

std::ostream& operator<<(std::ostream& os, RespParser::Error error) {
  os << redis::internal::ToString(error);
  return os;
}

template <typename T>
std::string ToString(const std::vector<T>& data) {
  std::ostringstream stream;

  bool is_first = true;
  stream << "[";
  for (const auto& item : data) {
    if (is_first) {
      stream << item;
      is_first = false;
    } else {
      stream << ", " << item;
    }
  }

  stream << "]";

  return stream.str();
}

template <typename T>
std::string ToString(const std::optional<T>& data) {
  std::ostringstream stream;

  if (data.has_value()) {
    stream << data.value();
  } else {
    stream << "nullopt";
  }

  return stream.str();
}

namespace redis::internal {

void PrintTo(const std::vector<Command>& commands, std::ostream* os) {
  *os << ::ToString(commands);
}

}  // namespace redis::internal

void PrintTo(const RespParserTestParams& params, std::ostream* os) {
  *os << "input: " << params.input << ", expected: {" << params.expected << "}";
  *os << "\n";
}

class RespParserTest : public testing::TestWithParam<RespParserTestParams> {
protected:
  //
};

TEST_P(RespParserTest, ParsesComand) {
  const auto result = RespParser{}.parse(GetParam().input);
  EXPECT_EQ(result.commands, GetParam().expected.commands);
  EXPECT_EQ(result.bytes_consumed, GetParam().expected.bytes_consumed);
  EXPECT_EQ(result.error, GetParam().expected.error);
}

INSTANTIATE_TEST_SUITE_P(Main,
                         RespParserTest,
                         testing::Values(RespParserTestParams{
                             .input = "+PING\r\n",
                             .expected =
                                 {
                                     .commands =
                                         {
                                             {
                                                 .type = Command::Type::Ping,
                                             },
                                         },
                                     .bytes_consumed = 7,
                                 },
                         }));

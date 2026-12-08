#include <gtest/gtest.h>

#include <vector>

#include "gmock/gmock.h"
#include "redis/resp_parser.hpp"

namespace redis {

int main(int argc, char** argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}

struct RespParserTestParams {
  std::string input_buffer;
  RespParser::Result expected;
};

void PrintTo(const RespParserTestParams& params, std::ostream* os) {
  // TODO
  *os << "\n";
}

class RespParserTest : public testing::TestWithParam<RespParserTestParams> {
 protected:
  //
};

TEST_P(RespParserTest, Main) {
  // EXPECT_THAT(RespParser::ParseReceiveBuffer(GetParam().input_buffer),
  //             testing::ContainerEq(GetParam().expected));
  EXPECT_THAT(RespParser::ParseReceiveBuffer(GetParam().input_buffer).has_error,
              testing::IsFalse());
}

INSTANTIATE_TEST_SUITE_P(Main,
                         RespParserTest,
                         testing::Values(RespParserTestParams{
                             .input_buffer = "2\r\n$4\r\nECHO\r\n$3\r\nhey\r\n",
                             .expected =
                                 {
                                     .commands =
                                         {
                                             {
                                                 .type = CommandType::Echo,
                                                 .arguments = {"hey"},
                                             },
                                         },
                                     .consumed_count = 20,
                                     .has_error = false,
                                 },
                         }));

}  // namespace redis

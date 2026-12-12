#include <gtest/gtest.h>

#include "internal/database.hpp"

namespace {

using namespace redis::internal;

class DatabaseTest : public testing::Test {
protected:
  Database database_;

  void SetUp() override { database_ = Database{}; }
};

TEST_F(DatabaseTest, Generic) {
  ASSERT_EQ(database_.get("key"), std::nullopt);
  ASSERT_EQ(database_.erase("key"), false);

  database_.set("key", "value");
  ASSERT_EQ(database_.get("key"), "value");
  ASSERT_EQ(database_.erase("key"), true);
  ASSERT_EQ(database_.get("key"), std::nullopt);

  database_.set("key", "value");
  ASSERT_EQ(database_.get("key"), "value");
  database_.set("key", "other");
  ASSERT_EQ(database_.get("key"), "other");
}

}  // namespace

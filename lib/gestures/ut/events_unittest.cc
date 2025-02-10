#include "flutter/testing/testing.h"
#include "gtest/gtest.h"
#include "events.h"

namespace keels {
namespace testing {
class EventsTest : public ::testing::Test {
 protected:
  void SetUp() override {
    // TestWidgetsFlutterBinding::EnsureInitialized();
  }
};

TEST_F(EventsTest, NthMouseButtonControlTests) {
  EXPECT_EQ(nthMouseButton(2), kSecondaryMouseButton);
  EXPECT_EQ(nthStylusButton(2), kSecondaryStylusButton);
}

TEST_F(EventsTest, SmallestButtonTests) {
  EXPECT_EQ(smallestButton(0x0), 0x0);
  EXPECT_EQ(smallestButton(0x1), 0x1);
  EXPECT_EQ(smallestButton(0x200), 0x200);
  EXPECT_EQ(smallestButton(0x220), 0x20);
}

TEST_F(EventsTest, IsSingleButtonTests) {
  EXPECT_FALSE(isSingleButton(0x0));
  EXPECT_TRUE(isSingleButton(0x1));
  EXPECT_TRUE(isSingleButton(0x200));
  EXPECT_FALSE(isSingleButton(0x220));
}


}  // namespace testing
}  // namespace keels
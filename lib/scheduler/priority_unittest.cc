#include <gtest/gtest.h>
#include "priority.h"

namespace keels {

TEST(PriorityTest, testcase0) {
  Priority priority = Priority::idle + (Priority::kMaxOffset + 100);
  int expect = Priority::idle.value() + Priority::kMaxOffset;
  EXPECT_EQ(priority.value(), expect);

  priority = Priority::animation - (Priority::kMaxOffset + 100);
  EXPECT_EQ(priority.value(), (Priority::animation.value() - Priority::kMaxOffset));
}
}   // namespace std;
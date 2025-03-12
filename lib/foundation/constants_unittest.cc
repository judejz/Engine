#include "flutter/lib/foundation/constants.h"
#include <gtest/gtest.h>

TEST(ConstantsTest, IsWebIsFalse) {
    EXPECT_FALSE(keels::kIsWeb);
}

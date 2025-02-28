#include "capabilities.h"
#include <gtest/gtest.h>

TEST(CapabilitiesTest, IsCanvasKit) {
    #ifdef __EMSCRIPTEN__
    EXPECT_TRUE( keels::isCanvasKit());
    #else
    EXPECT_FALSE(keels::isCanvasKit());
    #endif
}



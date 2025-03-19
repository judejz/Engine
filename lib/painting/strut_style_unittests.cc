#include <gtest/gtest.h>
#include <cassert>
#include <iostream>
#include <sstream>
#include "strut_style.h"

namespace keels {
TEST(StrutStyleTest, StrutStyleTest1) {
  StrutStyle s0("Serif", std::nullopt, 14);
  EXPECT_EQ(s0.toString(),
            "StrutStyle(fontFamily: Serif, fontSize: 14.000000)");

  StrutStyle s1("Serif", std::nullopt, 14.0, std::nullopt, std::nullopt,
                std::nullopt, std::nullopt, std::nullopt, true);

  EXPECT_EQ(s1.fontFamily, "Serif");
  EXPECT_EQ(s1.fontSize.value(), 14.0);
  EXPECT_EQ(s1, s1);
  EXPECT_EQ(s1.toString(),
            // "StrutStyle(fontFamily: Serif, fontSize: 14.000000,)");
            "StrutStyle(fontFamily: Serif, fontSize: 14.000000, "
            "forceStrutHeight: 1)");

  StrutStyle s2("Serif", std::nullopt, 14.0, std::nullopt, std::nullopt,
                std::nullopt, std::nullopt, std::nullopt, false);
  EXPECT_EQ(s2.toString(),
            "StrutStyle(fontFamily: Serif, fontSize: 14.000000, "
            "forceStrutHeight: 0)");

  StrutStyle s3;
  EXPECT_EQ(s3.toString(), "StrutStyle");

  StrutStyle s4(std::nullopt, std::nullopt, std::nullopt, std::nullopt,
                std::nullopt, std::nullopt, std::nullopt, std::nullopt, false);
  EXPECT_EQ(s4.toString(), "StrutStyle(forceStrutHeight: 0)");

  StrutStyle s5(std::nullopt, std::nullopt, std::nullopt, std::nullopt,
                std::nullopt, std::nullopt, std::nullopt, std::nullopt, true);
  EXPECT_EQ(s5.toString(), "StrutStyle(forceStrutHeight: 1)");
}
}  // namespace keels
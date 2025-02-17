#include <gtest/gtest.h>
#include "unicode.h"

TEST(UnicodeTest, LRE) {
  EXPECT_EQ(Unicode::LRE, "\u202A");
}

TEST(UnicodeTest, RLE) {
  EXPECT_EQ(Unicode::RLE, "\u202B");
}

TEST(UnicodeTest, PDF) {
  EXPECT_EQ(Unicode::PDF, "\u202C");
}

TEST(UnicodeTest, LRO) {
  EXPECT_EQ(Unicode::LRO, "\u202D");
}

TEST(UnicodeTest, RLO) {
  EXPECT_EQ(Unicode::RLO, "\u202E");
}

TEST(UnicodeTest, LRI) {
  EXPECT_EQ(Unicode::LRI, "\u2066");
}

TEST(UnicodeTest, RLI) {
  EXPECT_EQ(Unicode::RLI, "\u2067");
}

TEST(UnicodeTest, FSI) {
  EXPECT_EQ(Unicode::FSI, "\u2068");
}

TEST(UnicodeTest, PDI) {
  EXPECT_EQ(Unicode::PDI, "\u2069");
}

TEST(UnicodeTest, LRM) {
  EXPECT_EQ(Unicode::LRM, "\u200E");
}

TEST(UnicodeTest, RLM) {
  EXPECT_EQ(Unicode::RLM, "\u200F");
}

TEST(UnicodeTest, ALM) {
  EXPECT_EQ(Unicode::ALM, "\u061C");
}
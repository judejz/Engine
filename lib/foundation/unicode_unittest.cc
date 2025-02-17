#include <gtest/gtest.h>
#include "unicode.h"

// 测试 LRE 常量
TEST(UnicodeTest, LRE) {
  EXPECT_EQ(Unicode::LRE, "\u202A");
}

// 测试 RLE 常量
TEST(UnicodeTest, RLE) {
  EXPECT_EQ(Unicode::RLE, "\u202B");
}

// 测试 PDF 常量
TEST(UnicodeTest, PDF) {
  EXPECT_EQ(Unicode::PDF, "\u202C");
}

// 测试 LRO 常量
TEST(UnicodeTest, LRO) {
  EXPECT_EQ(Unicode::LRO, "\u202D");
}

// 测试 RLO 常量
TEST(UnicodeTest, RLO) {
  EXPECT_EQ(Unicode::RLO, "\u202E");
}

// 测试 LRI 常量
TEST(UnicodeTest, LRI) {
  EXPECT_EQ(Unicode::LRI, "\u2066");
}

// 测试 RLI 常量
TEST(UnicodeTest, RLI) {
  EXPECT_EQ(Unicode::RLI, "\u2067");
}

// 测试 FSI 常量
TEST(UnicodeTest, FSI) {
  EXPECT_EQ(Unicode::FSI, "\u2068");
}

// 测试 PDI 常量
TEST(UnicodeTest, PDI) {
  EXPECT_EQ(Unicode::PDI, "\u2069");
}

// 测试 LRM 常量
TEST(UnicodeTest, LRM) {
  EXPECT_EQ(Unicode::LRM, "\u200E");
}

// 测试 RLM 常量
TEST(UnicodeTest, RLM) {
  EXPECT_EQ(Unicode::RLM, "\u200F");
}

// 测试 ALM 常量
TEST(UnicodeTest, ALM) {
  EXPECT_EQ(Unicode::ALM, "\u061C");
}
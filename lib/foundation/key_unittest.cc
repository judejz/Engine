#include "key.h"
#include <iostream>
#include <gtest/gtest.h>
namespace keels {
    TEST(KeyTest, UniqueKeyToString) {
        UniqueKey key;
        EXPECT_TRUE(key.ToString() != "");
    }

    TEST(KeyTest, ValueKeyEquality) {
        ValueKey<int> key1(42);
        ValueKey<int> key2(42);
        ValueKey<int> key3(99);

        EXPECT_TRUE(key1 == key2); // value equal
        EXPECT_FALSE(key1 == key3); // value not equal
    }

    TEST(KeyTest, ValueKeyToString) {
        ValueKey<std::string> key1("hello");
        EXPECT_EQ(key1.ToString(), "[VALUE_KEY <'hello'>]");
        ValueKey<int> key2(1);
        EXPECT_EQ(key2.ToString(), "[VALUE_KEY <1>]");
    }
}

#include "serialization.h"
#include <gtest/gtest.h>
#include <cmath>
#include <iostream>

TEST(SerializationTest, EmptyBuffer) {
    keels::WriteBuffer write;
    auto written = write.Done();
    ASSERT_TRUE(written.has_value());
    EXPECT_EQ(written->size(), static_cast<size_t>(0));
}

TEST(SerializationTest, SingleByte) {
    keels::WriteBuffer write;
    write.PutUint8(201);
    auto written = write.Done();
    ASSERT_TRUE(written.has_value());
    EXPECT_EQ(written->size(), static_cast<size_t>(1));
    EXPECT_EQ((*written)[0], 201);
}

TEST(SerializationTest, Int8List) {
    std::vector<uint8_t> integers = {0, 2, 99};
    keels::WriteBuffer write;
    write.PutUint8(9);
    write.PutUint8List(integers);
    auto written = write.Done();
    ASSERT_TRUE(written.has_value());
    EXPECT_EQ(written->size(), static_cast<size_t>(4));
}

TEST(SerializationTest, DoneTwice) {
    keels::WriteBuffer write;
    write.Done();
    EXPECT_FALSE(write.Done().has_value());
}

TEST(SerializationTest, EmptyWriteBuffer) {
#ifdef NDEBUG
    GTEST_SKIP() << "This test is skipped in release mode.";
#else
    EXPECT_DEATH(keels::WriteBuffer(0), ""); // 断言失败
#endif
}

TEST(SerializationTest, SizeOne) {
    keels::WriteBuffer write(1);
     write.PutUint8(9);
    auto written = write.Done();
    EXPECT_TRUE(written.has_value());
    EXPECT_EQ(written->size(),static_cast<size_t>(1));
}
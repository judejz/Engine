#include "serialization.h"
#include "utils.h"
#include <gtest/gtest.h>
#include <cmath>
#include <iostream>

using namespace keels;

TEST(SerializationTest, EmptyBuffer) {
    WriteBuffer write;
    auto written = write.done();
    EXPECT_EQ(written.size(), static_cast<size_t>(0));
}

TEST(SerializationTest, SingleByte) {
    WriteBuffer write;
    write.putUint8(201);
    auto written = write.done();
    EXPECT_EQ(written.size(), static_cast<size_t>(1));
    ReadBuffer read(written);
    EXPECT_EQ(read.getUint8(), 201);
}

TEST(SerializationTest, Uint16) {
    WriteBuffer write;
    write.putUint16(9);
    auto written = write.done();
    EXPECT_EQ(written.size(), static_cast<size_t>(2));
    ReadBuffer read(written);
    EXPECT_EQ(read.getUint16(), 9);
}

TEST(SerializationTest, UInt32) {
    WriteBuffer write;
    write.putUint32(9);
    auto written = write.done();
    EXPECT_EQ(written.size(), static_cast<size_t>(4));
    ReadBuffer read(written);
    EXPECT_EQ(read.getUint32(), 9);
}

TEST(SerializationTest, Int32) {
    WriteBuffer write;
    write.putInt32(-9);
    auto written = write.done();
    EXPECT_EQ(written.size(), static_cast<size_t>(4));
    ReadBuffer read(written);
    EXPECT_EQ(read.getInt32(), -9);
}

TEST(SerializationTest, Int32InBIgEndian) {
    WriteBuffer write;
    write.putInt32(-9, Endian::big);
    auto written = write.done();
    EXPECT_EQ(written.size(), static_cast<size_t>(4));
    ReadBuffer read(written);
    EXPECT_EQ(read.getInt32(Endian::big), -9);
}

TEST(SerializationTest, Int64) {
    WriteBuffer write;
    write.putInt64(-9000000000000);
    auto written = write.done();
    EXPECT_EQ(written.size(), static_cast<size_t>(8));
    ReadBuffer read(written);
    EXPECT_EQ(read.getInt64(), -9000000000000);
}

TEST(SerializationTest, Int64InBIgEndian) {
    WriteBuffer write;
    write.putInt64(-9000000000000, Endian::big);
    auto written = write.done();
    EXPECT_EQ(written.size(), static_cast<size_t>(8));
    ReadBuffer read(written);
    EXPECT_EQ(read.getInt64(Endian::big), -9000000000000);
}

TEST(SerializationTest, Double) {
    WriteBuffer write;
    write.putFloat64(3.14);
    auto written = write.done();
    EXPECT_EQ(written.size(), static_cast<size_t>(8));
    ReadBuffer read(written);
    EXPECT_EQ(read.getFloat64(), 3.14);
}

TEST(SerializationTest, DoubleInBIgEndian) {
    WriteBuffer write;
    write.putFloat64(3.14, Endian::big);
    auto written = write.done();
    EXPECT_EQ(written.size(), static_cast<size_t>(8));
    ReadBuffer read(written);
    EXPECT_EQ(read.getFloat64(Endian::big), 3.14);
}

TEST(SerializationTest, Int32ListWhenUnaligned) {
    std::vector<int32_t> integers = {-99, 2, 99};
    WriteBuffer write;
    write.putUint8(9);
    write.putInt32List(integers);
    auto written = write.done();
    EXPECT_EQ(written.size(), static_cast<size_t>(16));
    ReadBuffer read(written);
    read.getUint8();
    EXPECT_EQ(read.getInt32List(3), integers);
}

TEST(SerializationTest, Int64ListWhenUnaligned) {
    std::vector<int64_t> integers = {-99, 2, 99};
    WriteBuffer write;
    write.putUint8(9);
    write.putInt64List(integers);
    auto written = write.done();
    EXPECT_EQ(written.size(), static_cast<size_t>(32));
    ReadBuffer read(written);
    read.getUint8();
    EXPECT_EQ(read.getInt64List(3), integers);
}

TEST(SerializationTest, FloatListWhenUnaligned) {
    std::vector<float> integers = {3.14f, std::numeric_limits<float>::quiet_NaN()};
    WriteBuffer write;
    write.putUint8(9);
    write.putFloat32List(integers);
    auto written = write.done();
    EXPECT_EQ(written.size(), static_cast<size_t>(12));
    ReadBuffer read(written);
    read.getUint8();
    std::vector<float> readFloats = read.getFloat32List(2);
    EXPECT_TRUE(std::abs(readFloats[0] - 3.14f) <= 0.0001f);
    EXPECT_TRUE(std::isnan(readFloats[1]));
}

TEST(SerializationTest, DoubleListWhenUnaligned) {
    std::vector<double> integers = {3.14, std::numeric_limits<double>::quiet_NaN()};
    WriteBuffer write;
    write.putUint8(9);
    write.putFloat64List(integers);
    auto written = write.done();
    EXPECT_EQ(written.size(), static_cast<size_t>(24));
    ReadBuffer read(written);
    read.getUint8();
    std::vector<double> readFloats = read.getFloat64List(2);
    EXPECT_EQ(readFloats[0], 3.14);
    EXPECT_TRUE(std::isnan(readFloats[1]));
}

TEST(SerializationTest, DoneTwice) {
    WriteBuffer write;
    write.putUint8(9);
    auto written = write.done();
    EXPECT_EQ(written.size(), static_cast<size_t>(1));
    EXPECT_EQ(write.done().size(), static_cast<size_t>(0));
}

TEST(SerializationTest, EmptyWriteBuffer) {
#ifdef NDEBUG
    GTEST_SKIP() << "This test is skipped in release mode.";
#else
    EXPECT_DEATH(WriteBuffer(0), ""); // 断言失败
#endif
}

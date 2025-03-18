#include <gtest/gtest.h>
#include "flutter/lib/painting/geometry.h"

namespace keels {
TEST(GeometryTest, PositionDependentBox) {
  Offset result = positionDependentBox(Size(100.0, 100.0), Size(20.0, 10.0),
                                       Offset(50.0, 50.0), false, 0.0, 0.0);
  EXPECT_EQ(result, Offset(40.0, 40.0));
}


TEST(GeometryTest, PositionDependentBox_TestCase2) {
    Offset result = positionDependentBox(Size(100.0, 100.0), Size(200.0, 10.0),
                                         Offset(50.0, 50.0), false, 0.0, 0.0);
    EXPECT_EQ(result, Offset(-50.0, 40.0));
}

TEST(GeometryTest, PositionDependentBox_TestCase3) {
    Offset result = positionDependentBox(Size(100.0, 100.0), Size(200.0, 10.0),
                                         Offset(0.0, 50.0), false, 0.0, 0.0);
    EXPECT_EQ(result, Offset(-50.0, 40.0));
}

TEST(GeometryTest, PositionDependentBox_TestCase4) {
    Offset result = positionDependentBox(Size(100.0, 100.0), Size(200.0, 10.0),
                                         Offset(100.0, 50.0), false, 0.0, 0.0);
    EXPECT_EQ(result, Offset(-50.0, 40.0));
}

TEST(GeometryTest, PositionDependentBox_TestCase5) {
    Offset result = positionDependentBox(Size(100.0, 100.0), Size(50.0, 10.0),
                                         Offset(50.0, 50.0), false, 0.0, 20.0);
    EXPECT_EQ(result, Offset(25.0, 40.0));
}

TEST(GeometryTest, PositionDependentBox_TestCase6) {
    Offset result = positionDependentBox(Size(100.0, 100.0), Size(50.0, 10.0),
                                         Offset(50.0, 50.0), false, 0.0, 30.0);
    EXPECT_EQ(result, Offset(25.0, 40.0));
}

TEST(GeometryTest, PositionDependentBox_TestCase7) {
    Offset result = positionDependentBox(Size(100.0, 100.0), Size(50.0, 10.0),
                                         Offset(0.0, 50.0), false, 0.0, 20.0);
    EXPECT_EQ(result, Offset(20.0, 40.0));
}

TEST(GeometryTest, PositionDependentBox_TestCase8) {
    Offset result = positionDependentBox(Size(100.0, 100.0), Size(50.0, 10.0),
                                         Offset(0.0, 50.0), false, 0.0, 30.0);
    EXPECT_EQ(result, Offset(25.0, 40.0));
}

TEST(GeometryTest, PositionDependentBox_TestCase9) {
    Offset result = positionDependentBox(Size(100.0, 100.0), Size(50.0, 10.0),
                                         Offset(100.0, 50.0), false, 0.0, 20.0);
    EXPECT_EQ(result, Offset(30.0, 40.0));
}

TEST(GeometryTest, PositionDependentBox_TestCase10) {
    Offset result = positionDependentBox(Size(100.0, 100.0), Size(50.0, 10.0),
                                         Offset(100.0, 50.0), false, 0.0, 30.0);
    EXPECT_EQ(result, Offset(25.0, 40.0));
}

}  // namespace keels
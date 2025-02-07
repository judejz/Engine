#include <gtest/gtest.h>
#include "fractional_offset.h"

namespace keels {
TEST(FractionalOffsetTest, ControlTest) {
    const FractionalOffset a(0.5, 0.25);
    const FractionalOffset b(1.25, 0.75);

    EXPECT_EQ(a, FractionalOffset(0.5, 0.25));
    EXPECT_EQ(*static_cast<FractionalOffset *>((-a).get()), FractionalOffset(-0.5, -0.25));
    EXPECT_EQ(*static_cast<FractionalOffset *>((a - b).get()), FractionalOffset(-0.75, -0.5));
    EXPECT_EQ(*static_cast<FractionalOffset *>((a + b).get()), FractionalOffset(1.75, 1.0));
    EXPECT_EQ(*static_cast<FractionalOffset *>((a * 2.0).get()), FractionalOffset::centerRight);
    EXPECT_EQ(*static_cast<FractionalOffset *>((a / 2.0).get()), FractionalOffset(0.25, 0.125));
    EXPECT_EQ(*static_cast<FractionalOffset *>((a / 2).get()), FractionalOffset::topLeft);
    EXPECT_EQ(*static_cast<FractionalOffset *>((a % 5.0).get()), FractionalOffset(0.5, 0.25));
}

TEST(FractionalOffsetTest, Lerp) {
    auto a = std::make_shared<FractionalOffset>(FractionalOffset::topLeft);
    auto b = std::make_shared<FractionalOffset>(FractionalOffset::topCenter);
    EXPECT_EQ(*FractionalOffset::lerp(a, b, 0.25), FractionalOffset(0.125, 0.0));

    EXPECT_EQ(FractionalOffset::lerp(nullptr, nullptr, 0.25), nullptr);
    EXPECT_EQ(*FractionalOffset::lerp(nullptr, b, 0.25), FractionalOffset(0.5, 0.5 - 0.125));
    EXPECT_EQ(*FractionalOffset::lerp(a, nullptr, 0.25), FractionalOffset(0.125, 0.125));
}

TEST(FractionalOffsetTest, LerpIdenticalAB) {
    EXPECT_EQ(FractionalOffset::lerp(nullptr, nullptr, 0), nullptr);
    const FractionalOffset decoration(1, 2);
    EXPECT_EQ(*FractionalOffset::lerp(std::make_shared<FractionalOffset>(decoration), std::make_shared<FractionalOffset>(decoration), 0.5), decoration);
}

TEST(FractionalOffsetTest, FromOffsetAndSize) {
    const FractionalOffset a = FractionalOffset::fromOffsetAndSize(100.0, 100.0, 200.0, 400.0);
    EXPECT_EQ(a, FractionalOffset(0.5, 0.25));
}

TEST(FractionalOffsetTest, FromOffsetAndRect) {
    const FractionalOffset a = FractionalOffset::fromOffsetAndRect(150.0, 120.0, 50.0, 20.0, 200.0, 400.0);
    EXPECT_EQ(a, FractionalOffset(0.5, 0.25));
}
} // namespace keels
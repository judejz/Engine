#include "flutter/lib/foundation/bitfield.h"
#include <gtest/gtest.h>

using namespace keels;

enum class TestEnum { a, b, c, d, e, f, g, h };

TEST(BitfieldTest, BitFieldControlTest) {
    BitField field(8);
    EXPECT_EQ(field[static_cast<int64_t>(TestEnum::d)], false);

    field.set(static_cast<int64_t>(TestEnum::d), true);
    field.set(static_cast<int64_t>(TestEnum::e), true);
    EXPECT_EQ(field[static_cast<int64_t>(TestEnum::c)], false);
    EXPECT_EQ(field[static_cast<int64_t>(TestEnum::d)], true);
    EXPECT_EQ(field[static_cast<int64_t>(TestEnum::e)], true);

    field.set(static_cast<int64_t>(TestEnum::e), false);
    EXPECT_EQ(field[static_cast<int64_t>(TestEnum::c)], false);
    EXPECT_EQ(field[static_cast<int64_t>(TestEnum::d)], true);
    EXPECT_EQ(field[static_cast<int64_t>(TestEnum::e)], false);
    
    field.reset();
    EXPECT_EQ(field[static_cast<int64_t>(TestEnum::c)], false);
    EXPECT_EQ(field[static_cast<int64_t>(TestEnum::d)], false);
    EXPECT_EQ(field[static_cast<int64_t>(TestEnum::e)], false);

    field.reset(true);
    EXPECT_EQ(field[static_cast<int64_t>(TestEnum::c)], true);
    EXPECT_EQ(field[static_cast<int64_t>(TestEnum::d)], true);
    EXPECT_EQ(field[static_cast<int64_t>(TestEnum::e)], true);
}

TEST(BitfieldTest, BitFieldFiledControlTest) {
    BitField field1(8, true);
    EXPECT_EQ(field1[static_cast<int64_t>(TestEnum::d)], true);

    BitField field2(8, false);
    EXPECT_EQ(field2[static_cast<int64_t>(TestEnum::d)], false);
}
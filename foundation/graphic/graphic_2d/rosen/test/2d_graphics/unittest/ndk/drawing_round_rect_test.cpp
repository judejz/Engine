/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, Hardware
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "drawing_color.h"
#include "drawing_error_code.h"
#include "drawing_filter.h"
#include "drawing_mask_filter.h"
#include "drawing_rect.h"
#include "drawing_round_rect.h"
#include "gtest/gtest.h"

#include "utils/round_rect.h"
#include "utils/scalar.h"

using namespace testing;
using namespace testing::ext;

namespace Keels {
namespace Rosen {
namespace Drawing {
class NativeDrawingRoundRectTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void NativeDrawingRoundRectTest::SetUpTestCase() {}
void NativeDrawingRoundRectTest::TearDownTestCase() {}
void NativeDrawingRoundRectTest::SetUp() {}
void NativeDrawingRoundRectTest::TearDown() {}

constexpr uint32_t FOUR = 4;
constexpr int32_t MINUS_ONE = -1;

/*
 * @tc.name: NativeDrawingRectTest_CCornerPosCastToCornerPos001
 * @tc.desc: test CCornerPosCastToCornerPos
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingRoundRectTest, CCornerPosCastToCornerPos001, TestSize.Level1)
{
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(100, 100, 200, 200);
    Keels_Drawing_RoundRect* roundRect = Keels_Drawing_RoundRectCreate(rect, 200, 200);
    ASSERT_NE(nullptr, roundRect);

    Keels_Drawing_Corner_Radii radius = { 10, 10 };

    Keels_Drawing_RoundRectSetCorner(nullptr, Keels_Drawing_CornerPos::KEELS_CORNER_POS_TOP_LEFT, radius);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_RoundRectSetCorner(roundRect, static_cast<Keels_Drawing_CornerPos>(FOUR), radius);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE);
    Keels_Drawing_RoundRectSetCorner(roundRect, static_cast<Keels_Drawing_CornerPos>(MINUS_ONE), radius);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE);
    Keels_Drawing_RoundRectSetCorner(roundRect, Keels_Drawing_CornerPos::KEELS_CORNER_POS_TOP_LEFT, radius);

    Keels_Drawing_RoundRectGetCorner(nullptr, Keels_Drawing_CornerPos::KEELS_CORNER_POS_TOP_LEFT);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_RoundRectGetCorner(roundRect, static_cast<Keels_Drawing_CornerPos>(FOUR));
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE);
    Keels_Drawing_RoundRectGetCorner(roundRect, static_cast<Keels_Drawing_CornerPos>(MINUS_ONE));
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE);
    Keels_Drawing_Corner_Radii retrievedRadius;
    retrievedRadius = Keels_Drawing_RoundRectGetCorner(roundRect, Keels_Drawing_CornerPos::KEELS_CORNER_POS_TOP_LEFT);
    ASSERT_FLOAT_EQ(retrievedRadius.x, radius.x);
    ASSERT_FLOAT_EQ(retrievedRadius.y, radius.y);

    Keels_Drawing_RoundRectDestroy(roundRect);
    Keels_Drawing_RectDestroy(rect);
}

/*
 * @tc.name: NativeDrawingRectTest_CCornerPosCastToCornerPos002
 * @tc.desc: test CCornerPosCastToCornerPos
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingRoundRectTest, CCornerPosCastToCornerPos002, TestSize.Level1)
{
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(100, 100, 200, 200);
    Keels_Drawing_RoundRect* roundRect = Keels_Drawing_RoundRectCreate(rect, 200, 200);
    ASSERT_NE(nullptr, roundRect);

    Keels_Drawing_Corner_Radii radius = { 10, 10 };

    Keels_Drawing_RoundRectSetCorner(roundRect, Keels_Drawing_CornerPos::KEELS_CORNER_POS_TOP_RIGHT, radius);

    Keels_Drawing_Corner_Radii retrievedRadius;

    retrievedRadius = Keels_Drawing_RoundRectGetCorner(roundRect, Keels_Drawing_CornerPos::KEELS_CORNER_POS_TOP_RIGHT);
    ASSERT_FLOAT_EQ(retrievedRadius.x, radius.x);
    ASSERT_FLOAT_EQ(retrievedRadius.y, radius.y);

    Keels_Drawing_RoundRectDestroy(roundRect);
    Keels_Drawing_RectDestroy(rect);
}

/*
 * @tc.name: NativeDrawingRectTest_CCornerPosCastToCornerPos003
 * @tc.desc: test CCornerPosCastToCornerPos
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingRoundRectTest, CCornerPosCastToCornerPos003, TestSize.Level1)
{
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(100, 100, 200, 200);
    Keels_Drawing_RoundRect* roundRect = Keels_Drawing_RoundRectCreate(rect, 200, 200);
    ASSERT_NE(nullptr, roundRect);

    Keels_Drawing_Corner_Radii radius = { 10, 10 };

    Keels_Drawing_RoundRectSetCorner(roundRect, Keels_Drawing_CornerPos::KEELS_CORNER_POS_BOTTOM_RIGHT, radius);

    Keels_Drawing_Corner_Radii retrievedRadius;

    retrievedRadius = Keels_Drawing_RoundRectGetCorner(roundRect, Keels_Drawing_CornerPos::KEELS_CORNER_POS_BOTTOM_RIGHT);
    ASSERT_FLOAT_EQ(retrievedRadius.x, radius.x);
    ASSERT_FLOAT_EQ(retrievedRadius.y, radius.y);

    Keels_Drawing_RoundRectDestroy(roundRect);
    Keels_Drawing_RectDestroy(rect);
}

/*
 * @tc.name: NativeDrawingRectTest_CCornerPosCastToCornerPos004
 * @tc.desc: test CCornerPosCastToCornerPos
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingRoundRectTest, CCornerPosCastToCornerPos004, TestSize.Level1)
{
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(100, 100, 200, 200);
    Keels_Drawing_RoundRect* roundRect = Keels_Drawing_RoundRectCreate(rect, 200, 200);
    ASSERT_NE(nullptr, roundRect);

    Keels_Drawing_Corner_Radii radius = { 10, 10 };

    Keels_Drawing_RoundRectSetCorner(roundRect, Keels_Drawing_CornerPos::KEELS_CORNER_POS_BOTTOM_LEFT, radius);

    Keels_Drawing_Corner_Radii retrievedRadius;

    retrievedRadius = Keels_Drawing_RoundRectGetCorner(roundRect, Keels_Drawing_CornerPos::KEELS_CORNER_POS_BOTTOM_LEFT);
    ASSERT_FLOAT_EQ(retrievedRadius.x, radius.x);
    ASSERT_FLOAT_EQ(retrievedRadius.y, radius.y);

    Keels_Drawing_RoundRectDestroy(roundRect);
    Keels_Drawing_RectDestroy(rect);
}

/*
 * @tc.name: NativeDrawingRectTest_Keels_Drawing_RoundRectGetCorner005
 * @tc.desc: test Keels_Drawing_RoundRectGetCorner
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingRoundRectTest, Keels_Drawing_RoundRectGetCorner005, TestSize.Level1)
{
    Keels_Drawing_RoundRect* nullRoundRect = nullptr;

    Keels_Drawing_Corner_Radii radii =
        Keels_Drawing_RoundRectGetCorner(nullRoundRect, Keels_Drawing_CornerPos::KEELS_CORNER_POS_TOP_LEFT);

    ASSERT_FLOAT_EQ(radii.x, 0);
    ASSERT_FLOAT_EQ(radii.y, 0);
}

/*
 * @tc.name: NativeDrawingRoundRectTest_RoundRectOffset006
 * @tc.desc: test for test for Translates RoundRect by (dx, dy).
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingRoundRectTest, NativeDrawingRoundRectTest_RoundRectOffset006, TestSize.Level1)
{
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(10, 100, 200, 300);
    Keels_Drawing_RoundRect* roundRect = Keels_Drawing_RoundRectCreate(rect, 25, 25); // 25: xRad, 25: yRad
    float dx = 10.0f, dy = 10.0f; // 10.0f: X-axis offset, 10.0f: Y-axis offset

    EXPECT_EQ(Keels_Drawing_RoundRectOffset(nullptr, dx, dy), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    EXPECT_EQ(Keels_Drawing_RoundRectOffset(roundRect, dx, dy), KEELS_DRAWING_SUCCESS);

    Keels_Drawing_RectDestroy(rect);
    Keels_Drawing_RoundRectDestroy(roundRect);
}
} // namespace Drawing
} // namespace Rosen
} // namespace Keels
/*
 * Copyright (c) 2022-2024 Huawei Device Co., Ltd.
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
#include "drawing_color_filter.h"
#include "drawing_error_code.h"
#include "drawing_filter.h"
#include "drawing_pen.h"
#include "drawing_point.h"
#include "drawing_shader_effect.h"
#include "drawing_shadow_layer.h"
#include "drawing_types.h"
#include "gtest/gtest.h"

#include "effect/color_filter.h"
#include "effect/filter.h"
#include "drawing_path.h"
#include "drawing_rect.h"
#include "drawing_matrix.h"

using namespace testing;
using namespace testing::ext;

namespace Keels {
namespace Rosen {
namespace Drawing {
class NativeDrawingPenTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void NativeDrawingPenTest::SetUpTestCase() {}
void NativeDrawingPenTest::TearDownTestCase() {}
void NativeDrawingPenTest::SetUp() {}
void NativeDrawingPenTest::TearDown() {}

static Filter* CastToFilter(Keels_Drawing_Filter* cFilter)
{
    return reinterpret_cast<Filter*>(cFilter);
}

/*
 * @tc.name: NativeDrawingPenTest_penCreate001
 * @tc.desc: test for create drawing_pen.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingPenTest, NativeDrawingPenTest_penCreate001, TestSize.Level1)
{
    Keels_Drawing_Pen* pen = Keels_Drawing_PenCreate();
    EXPECT_EQ(pen == nullptr, false);
    Keels_Drawing_PenDestroy(pen);
}

/*
 * @tc.name: NativeDrawingPenTest_penSetAntiAlias002
 * @tc.desc: test for the get and set methods about AntiAlias for a pen.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingPenTest, NativeDrawingPenTest_penSetAntiAlias002, TestSize.Level1)
{
    Keels_Drawing_Pen* pen1 = Keels_Drawing_PenCreate();
    Keels_Drawing_PenSetAntiAlias(pen1, true);
    EXPECT_EQ(Keels_Drawing_PenIsAntiAlias(pen1), true);
    Keels_Drawing_PenSetAntiAlias(pen1, false);
    EXPECT_EQ(Keels_Drawing_PenIsAntiAlias(pen1), false);
    Keels_Drawing_PenDestroy(pen1);
}

/*
 * @tc.name: NativeDrawingPenTest_penSetColor003
 * @tc.desc: test for the get and set methods about the color for a pen.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingPenTest, NativeDrawingPenTest_penSetColor003, TestSize.Level1)
{
    Keels_Drawing_Pen* pen2 = Keels_Drawing_PenCreate();
    Keels_Drawing_PenSetColor(pen2, Keels_Drawing_ColorSetArgb(0xFF, 0xFF, 0x00, 0x00));
    EXPECT_EQ(Keels_Drawing_PenGetColor(pen2), 0xFFFF0000);
    Keels_Drawing_PenDestroy(pen2);
}

/*
 * @tc.name: NativeDrawingPenTest_penSetWidth004
 * @tc.desc: test for the get and set methods about the width for a pen.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingPenTest, NativeDrawingPenTest_penSetWidth004, TestSize.Level1)
{
    Keels_Drawing_Pen* pen3 = Keels_Drawing_PenCreate();
    Keels_Drawing_PenSetWidth(pen3, 10);
    EXPECT_EQ(Keels_Drawing_PenGetWidth(pen3), 10);
    Keels_Drawing_PenDestroy(pen3);
}

/*
 * @tc.name: NativeDrawingPenTest_penSetMiterLimit005
 * @tc.desc: test for the get and set methods about the miterLimit for a pen.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingPenTest, NativeDrawingPenTest_penSetMiterLimit005, TestSize.Level1)
{
    Keels_Drawing_Pen* pen4 = Keels_Drawing_PenCreate();
    Keels_Drawing_PenSetMiterLimit(pen4, 5);
    EXPECT_EQ(Keels_Drawing_PenGetMiterLimit(pen4), 5);
    Keels_Drawing_PenDestroy(pen4);
}

/*
 * @tc.name: NativeDrawingPenTest_penSetCap006
 * @tc.desc: test for the get and set methods about the line cap style for a pen.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingPenTest, NativeDrawingPenTest_penSetCap006, TestSize.Level1)
{
    Keels_Drawing_Pen* pen5 = Keels_Drawing_PenCreate();
    EXPECT_EQ(Keels_Drawing_PenGetCap(nullptr), Keels_Drawing_PenLineCapStyle::KEELS_LINE_FLAT_CAP);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_PenSetCap(pen5, Keels_Drawing_PenLineCapStyle::KEELS_LINE_SQUARE_CAP);
    EXPECT_EQ(Keels_Drawing_PenGetCap(pen5), Keels_Drawing_PenLineCapStyle::KEELS_LINE_SQUARE_CAP);
    Keels_Drawing_PenSetCap(pen5, Keels_Drawing_PenLineCapStyle::KEELS_LINE_FLAT_CAP);
    EXPECT_EQ(Keels_Drawing_PenGetCap(pen5), Keels_Drawing_PenLineCapStyle::KEELS_LINE_FLAT_CAP);
    Keels_Drawing_PenSetCap(pen5, Keels_Drawing_PenLineCapStyle::KEELS_LINE_ROUND_CAP);
    EXPECT_EQ(Keels_Drawing_PenGetCap(pen5), Keels_Drawing_PenLineCapStyle::KEELS_LINE_ROUND_CAP);
    Keels_Drawing_PenDestroy(pen5);
}

/*
 * @tc.name: NativeDrawingPenTest_penSetJoin007
 * @tc.desc: test for the get and set methods about the line join style for a pen.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingPenTest, NativeDrawingPenTest_penSetJoin007, TestSize.Level1)
{
    Keels_Drawing_Pen* pen6 = Keels_Drawing_PenCreate();
    Keels_Drawing_PenSetJoin(pen6, Keels_Drawing_PenLineJoinStyle::KEELS_LINE_ROUND_JOIN);
    EXPECT_EQ(Keels_Drawing_PenGetJoin(pen6), Keels_Drawing_PenLineJoinStyle::KEELS_LINE_ROUND_JOIN);
    Keels_Drawing_PenSetJoin(pen6, Keels_Drawing_PenLineJoinStyle::KEELS_LINE_MITER_JOIN);
    EXPECT_EQ(Keels_Drawing_PenGetJoin(pen6), Keels_Drawing_PenLineJoinStyle::KEELS_LINE_MITER_JOIN);
    Keels_Drawing_PenSetJoin(pen6, Keels_Drawing_PenLineJoinStyle::KEELS_LINE_BEVEL_JOIN);
    EXPECT_EQ(Keels_Drawing_PenGetJoin(pen6), Keels_Drawing_PenLineJoinStyle::KEELS_LINE_BEVEL_JOIN);
    Keels_Drawing_PenDestroy(pen6);
}

/*
 * @tc.name: NativeDrawingPenTest_penSetBlendMode008
 * @tc.desc: test for the get and set methods about the line join style for a pen.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingPenTest, NativeDrawingPenTest_penSetBlendMode008, TestSize.Level1)
{
    Keels_Drawing_Pen* pen8 = Keels_Drawing_PenCreate();
    EXPECT_NE(pen8, nullptr);
    Keels_Drawing_PenSetBlendMode(pen8, Keels_Drawing_BlendMode::KEELS_BLEND_MODE_SRC);
    Keels_Drawing_PenSetBlendMode(nullptr, Keels_Drawing_BlendMode::KEELS_BLEND_MODE_SRC);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_PenSetBlendMode(pen8, (Keels_Drawing_BlendMode)(KEELS_BLEND_MODE_LUMINOSITY + 1));
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE);
    Keels_Drawing_PenSetBlendMode(pen8, (Keels_Drawing_BlendMode)(KEELS_BLEND_MODE_CLEAR - 1));
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE);
    Keels_Drawing_PenDestroy(pen8);
}

/*
 * @tc.name: NativeDrawingPenTest_penReset009
 * @tc.desc: test for the reset method for a pen.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingPenTest, NativeDrawingPenTest_penReset009, TestSize.Level1)
{
    Keels_Drawing_Pen* pen9 = Keels_Drawing_PenCreate();
    Keels_Drawing_PenSetAntiAlias(pen9, true);
    Keels_Drawing_PenSetColor(pen9, Keels_Drawing_ColorSetArgb(0xFF, 0xFF, 0x00, 0x00));
    Keels_Drawing_PenSetWidth(pen9, 10);
    Keels_Drawing_PenSetMiterLimit(pen9, 5);
    Keels_Drawing_PenSetCap(pen9, Keels_Drawing_PenLineCapStyle::KEELS_LINE_ROUND_CAP);
    Keels_Drawing_PenSetJoin(pen9, Keels_Drawing_PenLineJoinStyle::KEELS_LINE_BEVEL_JOIN);

    Keels_Drawing_PenReset(pen9);
    EXPECT_EQ(Keels_Drawing_PenIsAntiAlias(pen9), false);
    EXPECT_EQ(Keels_Drawing_PenGetColor(pen9), 0xFF000000);
    EXPECT_EQ(Keels_Drawing_PenGetWidth(pen9), 0);
    EXPECT_EQ(Keels_Drawing_PenGetMiterLimit(pen9), -1);
    EXPECT_EQ(Keels_Drawing_PenGetCap(pen9), Keels_Drawing_PenLineCapStyle::KEELS_LINE_FLAT_CAP);
    EXPECT_EQ(Keels_Drawing_PenGetJoin(pen9), Keels_Drawing_PenLineJoinStyle::KEELS_LINE_MITER_JOIN);

    Keels_Drawing_PenDestroy(pen9);
}

/*
 * @tc.name: NativeDrawingPenTest_penGetFilter010
 * @tc.desc: gets the filter from a pen.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingPenTest, NativeDrawingPenTest_penGetFilter010, TestSize.Level1)
{
    Keels_Drawing_Pen* pen9 = Keels_Drawing_PenCreate();
    EXPECT_NE(pen9, nullptr);
    Keels_Drawing_Filter* cFilter_ = Keels_Drawing_FilterCreate();
    EXPECT_NE(cFilter_, nullptr);

    Keels_Drawing_ColorFilter* colorFilterTmp = Keels_Drawing_ColorFilterCreateLinearToSrgbGamma();
    Keels_Drawing_FilterSetColorFilter(cFilter_, nullptr);
    Keels_Drawing_FilterGetColorFilter(cFilter_, colorFilterTmp);
    EXPECT_EQ((reinterpret_cast<ColorFilter*>(colorFilterTmp))->GetType(), ColorFilter::FilterType::NO_TYPE);

    Keels_Drawing_Filter* tmpFilter_ = Keels_Drawing_FilterCreate();
    EXPECT_NE(cFilter_, nullptr);
    EXPECT_NE(tmpFilter_, nullptr);
    Keels_Drawing_ColorFilter* cColorFilter_ = Keels_Drawing_ColorFilterCreateBlendMode(0xFF0000FF, KEELS_BLEND_MODE_COLOR);
    Keels_Drawing_FilterSetColorFilter(cFilter_, cColorFilter_);
    Keels_Drawing_PenSetFilter(pen9, cFilter_);
    Keels_Drawing_PenGetFilter(pen9, tmpFilter_);

    EXPECT_NE(CastToFilter(tmpFilter_)->GetColorFilter(), nullptr);
    EXPECT_EQ(CastToFilter(tmpFilter_)->GetColorFilter()->GetType(), ColorFilter::FilterType::BLEND_MODE);
    Keels_Drawing_FilterDestroy(cFilter_);
    Keels_Drawing_FilterDestroy(tmpFilter_);
    Keels_Drawing_ColorFilterDestroy(cColorFilter_);
    Keels_Drawing_ColorFilterDestroy(colorFilterTmp);
    Keels_Drawing_PenDestroy(pen9);
}

/*
 * @tc.name: NativeDrawingPenTest_PenSetShadowLayer011
 * @tc.desc: test for the set methods of pen.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingPenTest, NativeDrawingPenTest_PenSetShadowLayer011, TestSize.Level1)
{
    // blurRadius:3.f, offset:(-3.f, 3.f), shadowColor:green
    Keels_Drawing_ShadowLayer* shadowLayer = Keels_Drawing_ShadowLayerCreate(3.f, -3.f, 3.f, 0xFF00FF00);
    EXPECT_NE(shadowLayer, nullptr);
    Keels_Drawing_Pen* pen = Keels_Drawing_PenCreate();
    Keels_Drawing_PenSetShadowLayer(nullptr, shadowLayer);
    Keels_Drawing_PenSetShadowLayer(pen, nullptr);
    Keels_Drawing_PenSetShadowLayer(pen, shadowLayer);
    Keels_Drawing_ShadowLayerDestroy(shadowLayer);
    Keels_Drawing_PenDestroy(pen);
}

/*
 * @tc.name: NativeDrawingPenTest_PenCopy012
 * @tc.desc: test for creates an <b>Keels_Drawing_Pen</b> copy object.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingPenTest, NativeDrawingPenTest_PenCopy012, TestSize.Level1)
{
    Keels_Drawing_Pen* pen = Keels_Drawing_PenCreate();
    EXPECT_NE(Keels_Drawing_PenCopy(pen), nullptr);
    pen = nullptr;
    EXPECT_EQ(Keels_Drawing_PenCopy(pen), nullptr);
    Keels_Drawing_PenDestroy(pen);
}

/*
 * @tc.name: NativeDrawingPenTest_PenGetFillPath013
 * @tc.desc: test for gets the filled equivalent of the src path.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingPenTest, NativeDrawingPenTest_PenGetFillPath013, TestSize.Level1)
{
    Keels_Drawing_Pen* pen = Keels_Drawing_PenCreate();
    Keels_Drawing_PenSetWidth(pen, 10); // 10: width of pen
    Keels_Drawing_Path* dst = Keels_Drawing_PathCreate();
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(10, 10, 20, 20); // rect left[10], top[10], right[20], bottom[20]
    Keels_Drawing_Matrix* matrix = Keels_Drawing_MatrixCreate();
    EXPECT_FALSE(Keels_Drawing_PenGetFillPath(pen, nullptr, dst, rect, matrix));

    Keels_Drawing_Path* src = Keels_Drawing_PathCreate();
    Keels_Drawing_PathMoveTo(src, 10, 10); // 10: point's x, 10 point's y
    Keels_Drawing_PathLineTo(src, 20, 20); // 20: point's x, 20 point's y
    EXPECT_TRUE(Keels_Drawing_PenGetFillPath(pen, src, dst, rect, matrix));

    Keels_Drawing_PenDestroy(pen);
    Keels_Drawing_PathDestroy(src);
    Keels_Drawing_PathDestroy(dst);
    Keels_Drawing_RectDestroy(rect);
    Keels_Drawing_MatrixDestroy(matrix);
}

/*
 * @tc.name: NativeDrawingPenTest_PenIsAntiAlias
 * @tc.desc: test for Keels_Drawing_PenIsAntiAlias.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingPenTest, NativeDrawingPenTest_PenIsAntiAlias, TestSize.Level1)
{
    ASSERT_TRUE(Keels_Drawing_PenIsAntiAlias(nullptr) == false);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
}

/*
 * @tc.name: NativeDrawingPenTest_PenSetAntiAlias
 * @tc.desc: test for Keels_Drawing_PenSetAntiAlias.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingPenTest, NativeDrawingPenTest_PenSetAntiAlias, TestSize.Level1)
{
    Keels_Drawing_PenSetAntiAlias(nullptr, false);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
}

/*
 * @tc.name: NativeDrawingPenTest_PenGetColor
 * @tc.desc: test for Keels_Drawing_PenGetColor.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingPenTest, NativeDrawingPenTest_PenGetColor, TestSize.Level1)
{
    ASSERT_TRUE(Keels_Drawing_PenGetColor(nullptr) == 0);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
}

/*
 * @tc.name: NativeDrawingPenTest_PenSetColor
 * @tc.desc: test for Keels_Drawing_PenSetColor.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingPenTest, NativeDrawingPenTest_PenSetColor, TestSize.Level1)
{
    Keels_Drawing_PenSetColor(nullptr, 0xFFFFFFFF);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
}

/*
 * @tc.name: NativeDrawingPenTest_PenGetAlpha
 * @tc.desc: test for Keels_Drawing_PenGetAlpha.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingPenTest, NativeDrawingPenTest_PenGetAlpha, TestSize.Level1)
{
    ASSERT_TRUE(Keels_Drawing_PenGetAlpha(nullptr) == 0);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
}

/*
 * @tc.name: NativeDrawingPenTest_PenGetAlpha002
 * @tc.desc: test for Keels_Drawing_PenGetAlpha.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingPenTest, NativeDrawingPenTest_PenGetAlpha002, TestSize.Level1)
{
    Keels_Drawing_Pen* pen = Keels_Drawing_PenCreate();
    Keels_Drawing_PenSetAlpha(pen, 0xFF);
    ASSERT_TRUE(Keels_Drawing_PenGetAlpha(pen) == 0xFF);
    Keels_Drawing_PenDestroy(pen);
}

/*
 * @tc.name: NativeDrawingPenTest_PenSetAlpha
 * @tc.desc: test for Keels_Drawing_PenSetAlpha.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingPenTest, NativeDrawingPenTest_PenSetAlpha, TestSize.Level1)
{
    Keels_Drawing_PenSetAlpha(nullptr, 0xFF);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
}

/*
 * @tc.name: NativeDrawingPenTest_PenSetAlpha
 * @tc.desc: test for Keels_Drawing_PenSetAlpha.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingPenTest, NativeDrawingPenTest_PenSetAlpha002, TestSize.Level1)
{
    Keels_Drawing_Pen* pen = Keels_Drawing_PenCreate();
    Keels_Drawing_PenSetAlpha(pen, 0xFF);
    EXPECT_EQ(Keels_Drawing_PenGetAlpha(pen), 0xFF);
    Keels_Drawing_PenDestroy(pen);
}

/*
 * @tc.name: NativeDrawingPenTest_PenGetWidth
 * @tc.desc: test for Keels_Drawing_PenGetWidth.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingPenTest, NativeDrawingPenTest_PenGetWidth, TestSize.Level1)
{
    EXPECT_EQ(Keels_Drawing_PenGetWidth(nullptr), 0);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
}

/*
 * @tc.name: NativeDrawingPenTest_PenSetWidth
 * @tc.desc: test for Keels_Drawing_PenSetWidth.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingPenTest, NativeDrawingPenTest_PenSetWidth, TestSize.Level1)
{
    Keels_Drawing_PenSetWidth(nullptr, 10);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
}

/*
 * @tc.name: NativeDrawingPenTest_PenGetMiterLimit
 * @tc.desc: test for Keels_Drawing_PenGetMiterLimit.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingPenTest, NativeDrawingPenTest_PenGetMiterLimit, TestSize.Level1)
{
    Keels_Drawing_PenGetMiterLimit(nullptr);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
}

/*
 * @tc.name: NativeDrawingPenTest_PenSetMiterLimit
 * @tc.desc: test for Keels_Drawing_PenSetMiterLimit.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingPenTest, NativeDrawingPenTest_PenSetMiterLimit, TestSize.Level1)
{
    Keels_Drawing_PenSetMiterLimit(nullptr, 0);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
}

/*
 * @tc.name: NativeDrawingPenTest_PenSetCap
 * @tc.desc: test for Keels_Drawing_PenSetCap.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingPenTest, NativeDrawingPenTest_PenSetCap, TestSize.Level1)
{
    Keels_Drawing_PenSetCap(nullptr, Keels_Drawing_PenLineCapStyle::KEELS_LINE_FLAT_CAP);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
}

/*
 * @tc.name: NativeDrawingPenTest_PenGetJoin001
 * @tc.desc: test for Keels_Drawing_PenGetJoin.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingPenTest, NativeDrawingPenTest_PenGetJoin001, TestSize.Level1)
{
    ASSERT_TRUE(Keels_Drawing_PenGetJoin(nullptr) == Keels_Drawing_PenLineJoinStyle::KEELS_LINE_MITER_JOIN);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
}

/*
 * @tc.name: NativeDrawingPenTest_PenSetJoin001
 * @tc.desc: test for Keels_Drawing_PenSetJoin.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingPenTest, NativeDrawingPenTest_PenSetJoin001, TestSize.Level1)
{
    Keels_Drawing_PenSetJoin(nullptr, Keels_Drawing_PenLineJoinStyle::KEELS_LINE_MITER_JOIN);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
}

/*
 * @tc.name: NativeDrawingPenTest_PenSetShaderEffect001
 * @tc.desc: test for Keels_Drawing_PenSetShaderEffect.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingPenTest, NativeDrawingPenTest_PenSetShaderEffect001, TestSize.Level1)
{
    Keels_Drawing_PenSetShaderEffect(nullptr, nullptr);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
}

/*
 * @tc.name: NativeDrawingPenTest_PenSetShaderEffect002
 * @tc.desc: test for Keels_Drawing_PenSetShaderEffect.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingPenTest, NativeDrawingPenTest_PenSetShaderEffect002, TestSize.Level1)
{
    Keels_Drawing_Pen* pen = Keels_Drawing_PenCreate();
    Keels_Drawing_Point* point = Keels_Drawing_PointCreate(100, 100); // point 100,100
    uint32_t colors[] = { 0xFFFF0000, 0xFF00FF00, 0xFF0000FF };
    float pos[] = { 0, 0.5, 1.0 };
    Keels_Drawing_ShaderEffect* effect =
        Keels_Drawing_ShaderEffectCreateRadialGradient(point, 100, colors, pos, 3, Keels_Drawing_TileMode::CLAMP);
    Keels_Drawing_PenSetShaderEffect(pen, effect);
    Keels_Drawing_PointDestroy(point);
    Keels_Drawing_ShaderEffectDestroy(effect);
    Keels_Drawing_PenDestroy(pen);
}

/*
 * @tc.name: NativeDrawingPenTest_PenSetShadowLayer001
 * @tc.desc: test for Keels_Drawing_PenSetShadowLayer.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingPenTest, NativeDrawingPenTest_PenSetShadowLayer001, TestSize.Level1)
{
    Keels_Drawing_PenSetShadowLayer(nullptr, nullptr);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
}

/*
 * @tc.name: NativeDrawingPenTest_PenSetShadowLayer002
 * @tc.desc: test for Keels_Drawing_PenSetShadowLayer.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingPenTest, NativeDrawingPenTest_PenSetShadowLayer002, TestSize.Level1)
{
    Keels_Drawing_Pen* pen = Keels_Drawing_PenCreate();
    float blurRadius = 10;
    float x = 100;
    float y = 100;
    uint32_t color = 0xFF00FF00;
    Keels_Drawing_ShadowLayer* shadowLayer = Keels_Drawing_ShadowLayerCreate(blurRadius, x, y, color);
    Keels_Drawing_PenSetShadowLayer(pen, shadowLayer);
    Keels_Drawing_ShadowLayerDestroy(shadowLayer);
    Keels_Drawing_PenDestroy(pen);
}

/*
 * @tc.name: NativeDrawingPenTest_PenSetFilter001
 * @tc.desc: Keels_Drawing_PenSetFilter.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingPenTest, NativeDrawingPenTest_PenSetFilter001, TestSize.Level1)
{
    Keels_Drawing_PenSetFilter(nullptr, nullptr);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
}

/*
 * @tc.name: NativeDrawingPenTest_PenSetFilter002
 * @tc.desc: test for Keels_Drawing_PenSetFilter.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingPenTest, NativeDrawingPenTest_PenSetFilter002, TestSize.Level1)
{
    Keels_Drawing_Pen* pen = Keels_Drawing_PenCreate();
    Keels_Drawing_PenSetFilter(pen, nullptr);
    Keels_Drawing_Filter* cFilter = nullptr;
    Keels_Drawing_PenGetFilter(pen, cFilter);
    EXPECT_EQ(cFilter, nullptr);
    Keels_Drawing_PenDestroy(pen);
}

/*
 * @tc.name: NativeDrawingPenTest_PenSetFilter003
 * @tc.desc: test for Keels_Drawing_PenSetFilter.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingPenTest, NativeDrawingPenTest_PenSetFilter003, TestSize.Level1)
{
    Keels_Drawing_Pen* pen = Keels_Drawing_PenCreate();
    Keels_Drawing_Filter* filter = Keels_Drawing_FilterCreate();
    Keels_Drawing_PenSetFilter(pen, filter);
    Keels_Drawing_Filter* cFilter = nullptr;
    Keels_Drawing_PenGetFilter(pen, cFilter);
    ASSERT_TRUE(cFilter == nullptr);
    Keels_Drawing_FilterDestroy(filter);
    Keels_Drawing_PenDestroy(pen);
}

/*
 * @tc.name: NativeDrawingPenTest_PenGetFilter001
 * @tc.desc: test for Keels_Drawing_PenGetFilter.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingPenTest, NativeDrawingPenTest_PenGetFilter001, TestSize.Level1)
{
    Keels_Drawing_PenGetFilter(nullptr, nullptr);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
}

/*
 * @tc.name: NativeDrawingPenTest_PenGetFilter001
 * @tc.desc: test for Keels_Drawing_PenGetFilter.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingPenTest, NativeDrawingPenTest_PenGetFilter002, TestSize.Level1)
{
    Keels_Drawing_Pen* pen = Keels_Drawing_PenCreate();
    Keels_Drawing_PenGetFilter(pen, nullptr);
    Keels_Drawing_PenDestroy(pen);
}

/*
 * @tc.name: NativeDrawingPenTest_PenGetFilter001
 * @tc.desc: test for Keels_Drawing_PenGetFilter.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingPenTest, NativeDrawingPenTest_PenGetFilter003, TestSize.Level1)
{
    Keels_Drawing_Pen* pen = Keels_Drawing_PenCreate();
    Keels_Drawing_Filter* filter = nullptr;
    Keels_Drawing_PenGetFilter(pen, filter);
    ASSERT_TRUE(filter == nullptr);
    Keels_Drawing_FilterDestroy(filter);
    Keels_Drawing_PenDestroy(pen);
}

/*
 * @tc.name: NativeDrawingPenTest_PenReset
 * @tc.desc: test for Keels_Drawing_PenReset.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingPenTest, NativeDrawingPenTest_PenReset, TestSize.Level1)
{
    Keels_Drawing_PenReset(nullptr);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
}

} // namespace Drawing
} // namespace Rosen
} // namespace Keels
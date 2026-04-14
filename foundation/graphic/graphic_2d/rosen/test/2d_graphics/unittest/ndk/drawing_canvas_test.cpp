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

#include "gtest/gtest.h"

#include "drawing_bitmap.h"
#include "drawing_brush.h"
#include "drawing_canvas.h"
#include "drawing_color.h"
#include "drawing_color_filter.h"
#include "drawing_error_code.h"
#include "drawing_filter.h"
#include "drawing_font.h"
#include "drawing_image.h"
#include "drawing_image_filter.h"
#include "drawing_mask_filter.h"
#include "drawing_matrix.h"
#include "drawing_path.h"
#include "drawing_pen.h"
#include "drawing_pixel_map.h"
#include "drawing_point.h"
#include "drawing_rect.h"
#include "drawing_region.h"
#include "drawing_round_rect.h"
#include "drawing_sampling_options.h"
#include "drawing_shader_effect.h"
#include "drawing_text_blob.h"
#include "drawing_typeface.h"
#include "drawing_memory_stream.h"
#include "effect/color_filter.h"
#include "effect/filter.h"
#include "recording/recording_canvas.h"
#include "image/pixelmap_native.h"

using namespace testing;
using namespace testing::ext;

namespace Keels {
namespace Rosen {
namespace Drawing {
class NativeDrawingCanvasTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;

protected:
    Keels_Drawing_Canvas* canvas_ = nullptr;
    Keels_Drawing_Brush* brush_ = nullptr;
};

constexpr uint32_t POINT_PARAMETER = 3;
constexpr uint32_t COLOR_PARAMETER = 3;
constexpr uint32_t INTNUM_TEN = 10;
constexpr int32_t NEGATIVE_ONE = -1;

void NativeDrawingCanvasTest::SetUpTestCase() {}
void NativeDrawingCanvasTest::TearDownTestCase() {}
void NativeDrawingCanvasTest::SetUp()
{
    canvas_ = Keels_Drawing_CanvasCreate();
    ASSERT_NE(nullptr, canvas_);
    Keels_Drawing_CanvasClear(canvas_, Keels_Drawing_ColorSetArgb(0xFF, 0xFF, 0xFF, 0xFF));
    brush_ = Keels_Drawing_BrushCreate();
    EXPECT_NE(brush_, nullptr);
    Keels_Drawing_BrushSetColor(brush_, 0xffff0000);
    Keels_Drawing_CanvasAttachBrush(canvas_, brush_);
}

void NativeDrawingCanvasTest::TearDown()
{
    if (canvas_ != nullptr) {
        Keels_Drawing_CanvasDetachBrush(canvas_);
        Keels_Drawing_BrushDestroy(brush_);
        brush_ = nullptr;
        Keels_Drawing_CanvasDestroy(canvas_);
        canvas_ = nullptr;
    }
}

/*
 * @tc.name: NativeDrawingCanvasTest_CanvasNULLPTR001
 * @tc.desc: test for Keels_Drawing_CanvasBind.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingCanvasTest, NativeDrawingCanvasTest_CanvasNULLPTR001, TestSize.Level1)
{
    Keels_Drawing_Bitmap* bitmap = Keels_Drawing_BitmapCreate();
    EXPECT_NE(bitmap, nullptr);
    Keels_Drawing_CanvasBind(nullptr, bitmap);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_BitmapDestroy(bitmap);
    Keels_Drawing_CanvasAttachPen(canvas_, nullptr);
    Keels_Drawing_CanvasTranslate(canvas_, INT32_MIN, INT32_MIN);
    Keels_Drawing_CanvasTranslate(canvas_, INT32_MAX, INT32_MAX);
    Keels_Drawing_CanvasDrawLine(nullptr, 0, 0, 20, 20);
    Keels_Drawing_CanvasDrawLine(canvas_, 0, 0, INT32_MAX, INT32_MAX);
    Keels_Drawing_CanvasDrawLine(canvas_, 0, 0, INT32_MIN, INT32_MIN);
    Keels_Drawing_Path* path = Keels_Drawing_PathCreate();
    Keels_Drawing_PathMoveTo(path, INT32_MAX, INT32_MIN);
    Keels_Drawing_PathMoveTo(nullptr, 9999, -1000);
    Keels_Drawing_PathClose(nullptr);
    Keels_Drawing_PathClose(path);
    Keels_Drawing_CanvasDrawPath(nullptr, path);
    Keels_Drawing_CanvasDrawPath(canvas_, nullptr);
    Keels_Drawing_PathDestroy(path);
}

/*
 * @tc.name: NativeDrawingCanvasTest_CanvasBind002
 * @tc.desc: test for Keels_Drawing_CanvasBind.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingCanvasTest, NativeDrawingCanvasTest_CanvasBind002, TestSize.Level1)
{
    Keels_Drawing_Bitmap* bitmap = Keels_Drawing_BitmapCreate();
    EXPECT_NE(bitmap, nullptr);
    Keels_Drawing_CanvasBind(canvas_, bitmap);
    Keels_Drawing_CanvasBind(canvas_, nullptr);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_BitmapDestroy(bitmap);
}

/*
 * @tc.name: NativeDrawingCanvasTest_canvas003
 * @tc.desc: test for Keels_Drawing_CanvasAttachPen & Keels_Drawing_CanvasDetachPen.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingCanvasTest, NativeDrawingCanvasTest_canvas003, TestSize.Level1)
{
    Keels_Drawing_Pen* pen = Keels_Drawing_PenCreate();
    EXPECT_NE(pen, nullptr);
    Keels_Drawing_CanvasAttachPen(nullptr, pen);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_CanvasAttachPen(canvas_, nullptr);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_CanvasAttachPen(canvas_, pen);
    Keels_Drawing_CanvasDetachPen(canvas_);
    Keels_Drawing_CanvasDetachPen(nullptr);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_PenDestroy(pen);
}

/*
 * @tc.name: NativeDrawingCanvasTest_DrawLine004
 * @tc.desc: test for Keels_Drawing_CanvasDrawLine.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingCanvasTest, NativeDrawingCanvasTest_DrawLine004, TestSize.Level1)
{
    Keels_Drawing_CanvasDrawLine(nullptr, 0, 0, 20, 20);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_CanvasDrawLine(canvas_, 0, 0, 20, 20);
    Keels_Drawing_CanvasDrawLine(canvas_, -15.2f, -1, 0, 20);
}

/*
 * @tc.name: NativeDrawingCanvasTest_DrawPath005
 * @tc.desc: test for Keels_Drawing_CanvasDrawPath.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingCanvasTest, NativeDrawingCanvasTest_DrawPath005, TestSize.Level1)
{
    Keels_Drawing_Path* path = Keels_Drawing_PathCreate();
    EXPECT_NE(path, nullptr);
    constexpr int height = 300;
    constexpr int width = 300;
    constexpr float arc = 18.0f;
    int len = height / 4;
    float aX = width / 2;
    float aY = height / 4;
    float dX = aX - len * std::sin(arc);
    float dY = aY + len * std::cos(arc);
    float cX = aX + len * std::sin(arc);
    float cY = dY;
    float bX = aX + (len / 2.0);
    float bY = aY + std::sqrt((cX - dX) * (cX - dX) + (len / 2.0) * (len / 2.0));
    float eX = aX - (len / 2.0);
    float eY = bY;
    Keels_Drawing_PathMoveTo(path, aX, aY);
    Keels_Drawing_PathLineTo(path, bX, bY);
    Keels_Drawing_PathLineTo(path, cX, cY);
    Keels_Drawing_PathLineTo(path, dX, dY);
    Keels_Drawing_PathLineTo(path, eX, eY);
    Keels_Drawing_PathClose(path);
    Keels_Drawing_CanvasDrawPath(canvas_, path);
    Keels_Drawing_CanvasDrawPath(nullptr, path);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_CanvasDrawPath(canvas_, nullptr);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_PathDestroy(path);
}

/*
 * @tc.name: NativeDrawingCanvasTest_DrawPoints006
 * @tc.desc: test for Keels_Drawing_CanvasDrawPoints.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingCanvasTest, NativeDrawingCanvasTest_DrawPoints006, TestSize.Level1)
{
    Keels_Drawing_Point2D pointOne = { 250, 500 };
    Keels_Drawing_Point2D pointTwo = { 200, 500 };
    Keels_Drawing_Point2D pointThree = { 500, 700 };
    Keels_Drawing_Point2D points[POINT_PARAMETER] = { pointOne, pointTwo, pointThree };
    Keels_Drawing_CanvasDrawPoints(canvas_, KEELS_POINT_MODE_POINTS, POINT_PARAMETER, nullptr);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_CanvasDrawPoints(nullptr, KEELS_POINT_MODE_POINTS, POINT_PARAMETER, nullptr);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_CanvasDrawPoints(canvas_, KEELS_POINT_MODE_POINTS, 0, nullptr);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_CanvasDrawPoints(canvas_, KEELS_POINT_MODE_POINTS, POINT_PARAMETER, points);
}

/*
 * @tc.name: NativeDrawingCanvasTest_DrawVertices007
 * @tc.desc: test for Keels_Drawing_CanvasDrawVertices.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingCanvasTest, NativeDrawingCanvasTest_DrawVertices007, TestSize.Level1)
{
    Keels_Drawing_Point2D point_one = { 0, 0 };
    Keels_Drawing_Point2D point_two = { 100, 100 };
    Keels_Drawing_Point2D point_three = { 300, 100 };
    Keels_Drawing_Point2D points_vertices[POINT_PARAMETER] = { point_one, point_two, point_three };

    Keels_Drawing_Point2D texs_one = { 0, 0 };
    Keels_Drawing_Point2D texs_two = { 1, 1 };
    Keels_Drawing_Point2D texs_three = { 2, 0 };
    Keels_Drawing_Point2D texs_vertices[POINT_PARAMETER] = { texs_one, texs_two, texs_three };
    uint32_t colors[COLOR_PARAMETER] = { 0xFFFF0000, 0xFFFF0000, 0xFFFF0000 };

    uint16_t indices[COLOR_PARAMETER] = { 0, 1, 2 };

    // test canvas == nullptr
    Keels_Drawing_CanvasDrawVertices(nullptr, VERTEX_MODE_TRIANGLES, POINT_PARAMETER, points_vertices, texs_vertices,
        colors, POINT_PARAMETER, indices, KEELS_BLEND_MODE_COLOR);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);

    // test vertexCount < 3
    Keels_Drawing_CanvasDrawVertices(canvas_, VERTEX_MODE_TRIANGLES, 1, points_vertices, texs_vertices, colors,
        POINT_PARAMETER, indices, KEELS_BLEND_MODE_COLOR);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);

    // test position == nullptr
    Keels_Drawing_CanvasDrawVertices(canvas_, VERTEX_MODE_TRIANGLES, POINT_PARAMETER, nullptr, texs_vertices, colors,
        POINT_PARAMETER, indices, KEELS_BLEND_MODE_COLOR);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);

    // test indexCount != 0 && indexCount < 3
    Keels_Drawing_CanvasDrawVertices(canvas_, VERTEX_MODE_TRIANGLES, POINT_PARAMETER, points_vertices, texs_vertices,
        colors, 1, indices, KEELS_BLEND_MODE_COLOR);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
}

/*
 * @tc.name: NativeDrawingCanvasTest_SaveAndRestore008
 * @tc.desc: test for Keels_Drawing_CanvasSave & Keels_Drawing_CanvasRestore.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingCanvasTest, NativeDrawingCanvasTest_SaveAndRestore008, TestSize.Level1)
{
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(100, 200, 500, 300);
    EXPECT_NE(nullptr, rect);
    Keels_Drawing_CanvasSave(nullptr);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_CanvasSave(canvas_);
    Keels_Drawing_CanvasTranslate(nullptr, 100, 100);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_CanvasTranslate(canvas_, 100, 100);
    Keels_Drawing_CanvasDrawArc(nullptr, rect, 10, 200);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_CanvasDrawArc(canvas_, nullptr, 10, 200);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_CanvasDrawArc(canvas_, rect, 10, 200);
    Keels_Drawing_CanvasRestore(nullptr);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_CanvasRestore(canvas_);
    Keels_Drawing_CanvasTranslate(canvas_, 200, 200);
    Keels_Drawing_CanvasDrawOval(nullptr, rect);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_CanvasDrawOval(canvas_, nullptr);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_CanvasDrawOval(canvas_, rect);
    Keels_Drawing_RectDestroy(nullptr);
    Keels_Drawing_RectDestroy(rect);
}

/*
 * @tc.name: NativeDrawingCanvasTest_Clear009
 * @tc.desc: test for Keels_Drawing_CanvasClear.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingCanvasTest, NativeDrawingCanvasTest_Clear009, TestSize.Level1)
{
    Keels_Drawing_CanvasClear(nullptr, Keels_Drawing_ColorSetArgb(0xFF, 0xFF, 0x00, 0x00));
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_CanvasClear(canvas_, -100);
    Keels_Drawing_CanvasClear(canvas_, Keels_Drawing_ColorSetArgb(INT32_MAX, INT32_MAX, INT32_MIN, INT32_MIN));
    Keels_Drawing_CanvasClear(canvas_, Keels_Drawing_ColorSetArgb(0xFF, 0xFF, 0x00, 0x00));
}

/*
 * @tc.name: NativeDrawingCanvasTest_RestoreToCount010
 * @tc.desc: test for Keels_Drawing_CanvasRestoreToCount.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingCanvasTest, NativeDrawingCanvasTest_RestoreToCount010, TestSize.Level1)
{
    Keels_Drawing_CanvasSave(canvas_);
    Keels_Drawing_CanvasTranslate(canvas_, 300, 300);
    Keels_Drawing_CanvasSave(canvas_);
    Keels_Drawing_CanvasTranslate(canvas_, 100, 100);
    Keels_Drawing_CanvasSave(canvas_);
    Keels_Drawing_CanvasTranslate(canvas_, 100, 100);
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(0, 0, 100, 100);
    Keels_Drawing_CanvasDrawRect(canvas_, rect);
    int count = Keels_Drawing_CanvasGetSaveCount(canvas_);
    EXPECT_EQ(count, 4);
    Keels_Drawing_CanvasRestoreToCount(nullptr, count - 2);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_CanvasRestoreToCount(canvas_, count - 2);
    EXPECT_EQ(2, Keels_Drawing_CanvasGetSaveCount(canvas_));
    Keels_Drawing_RoundRect* roundRect = Keels_Drawing_RoundRectCreate(nullptr, 20, 20);
    EXPECT_EQ(roundRect, nullptr);
    roundRect = Keels_Drawing_RoundRectCreate(rect, 20, 20);
    EXPECT_NE(roundRect, nullptr);
    Keels_Drawing_CanvasDrawRoundRect(nullptr, roundRect);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_CanvasDrawRoundRect(canvas_, nullptr);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_CanvasDrawRoundRect(canvas_, roundRect);
    Keels_Drawing_CanvasRestoreToCount(canvas_, 1);
    Keels_Drawing_CanvasDrawRect(canvas_, rect);
    Keels_Drawing_RoundRectDestroy(roundRect);
    Keels_Drawing_RectDestroy(rect);
    Keels_Drawing_RoundRectDestroy(nullptr);
    Keels_Drawing_RectDestroy(nullptr);
}

/*
 * @tc.name: NativeDrawingCanvasTest_Scale011
 * @tc.desc: test for Keels_Drawing_CanvasScale.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingCanvasTest, NativeDrawingCanvasTest_Scale011, TestSize.Level1)
{
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(10, 20, 60, 120);
    Keels_Drawing_CanvasTranslate(canvas_, 20, 20);
    Keels_Drawing_CanvasDrawRect(canvas_, rect);
    Keels_Drawing_CanvasScale(nullptr, 2, .5f);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_CanvasScale(canvas_, 2, .5f);
    Keels_Drawing_BrushSetColor(nullptr, 0xFF67C23A);
    Keels_Drawing_BrushSetColor(brush_, 0xFF67C23A);
    Keels_Drawing_CanvasDrawRect(canvas_, rect);
}

/*
 * @tc.name: NativeDrawingCanvasTest_Skew012
 * @tc.desc: test for Keels_Drawing_CanvasSkew.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingCanvasTest, NativeDrawingCanvasTest_Skew012, TestSize.Level1)
{
    /**
     * @tc.steps: step1. test Keels_Drawing_CanvasSkew with an nullptr.
     * @tc.expected: function works well not crash.
     */
    Keels_Drawing_CanvasSkew(nullptr, 0, 0.3f);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    /**
     * @tc.steps: step2. test Keels_Drawing_CanvasSkew with canvas.
     * @tc.expected: function works well.
     */
    Keels_Drawing_CanvasSkew(canvas_, 0, 0.3f);

    Keels_Drawing_Matrix* matrixSkew = Keels_Drawing_MatrixCreate();
    Matrix* cMatrix = reinterpret_cast<Matrix*>(matrixSkew);
    EXPECT_NE(cMatrix, nullptr);
    cMatrix->SetSkew(0, 0.3f);

    Keels_Drawing_Matrix* matrixTotal = Keels_Drawing_MatrixCreate();
    Keels_Drawing_CanvasGetTotalMatrix(canvas_, nullptr);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_CanvasGetTotalMatrix(nullptr, matrixTotal);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    float valueMatrixSkew;
    float valueCanvasSkew;
    valueMatrixSkew = Keels_Drawing_MatrixGetValue(matrixSkew, 0);
    valueCanvasSkew = Keels_Drawing_MatrixGetValue(matrixTotal, 0);
    EXPECT_TRUE(IsScalarAlmostEqual(valueMatrixSkew, valueCanvasSkew));

    Keels_Drawing_CanvasGetTotalMatrix(canvas_, matrixTotal);
    EXPECT_NE(matrixTotal, nullptr);

    valueMatrixSkew = Keels_Drawing_MatrixGetValue(matrixSkew, 0);
    valueCanvasSkew = Keels_Drawing_MatrixGetValue(matrixTotal, 0);
    EXPECT_TRUE(IsScalarAlmostEqual(valueMatrixSkew, valueCanvasSkew));

    valueMatrixSkew = Keels_Drawing_MatrixGetValue(matrixSkew, 1);
    valueCanvasSkew = Keels_Drawing_MatrixGetValue(matrixTotal, 1);
    EXPECT_TRUE(IsScalarAlmostEqual(valueMatrixSkew, valueCanvasSkew));

    valueMatrixSkew = Keels_Drawing_MatrixGetValue(matrixSkew, 2);
    valueCanvasSkew = Keels_Drawing_MatrixGetValue(matrixTotal, 2);
    EXPECT_TRUE(IsScalarAlmostEqual(valueMatrixSkew, valueCanvasSkew));

    valueMatrixSkew = Keels_Drawing_MatrixGetValue(matrixSkew, 3);
    valueCanvasSkew = Keels_Drawing_MatrixGetValue(matrixTotal, 3);
    EXPECT_TRUE(IsScalarAlmostEqual(valueMatrixSkew, valueCanvasSkew));

    valueMatrixSkew = Keels_Drawing_MatrixGetValue(matrixSkew, 4);
    valueCanvasSkew = Keels_Drawing_MatrixGetValue(matrixTotal, 4);
    EXPECT_TRUE(IsScalarAlmostEqual(valueMatrixSkew, valueCanvasSkew));

    valueMatrixSkew = Keels_Drawing_MatrixGetValue(matrixSkew, 5);
    valueCanvasSkew = Keels_Drawing_MatrixGetValue(matrixTotal, 5);
    EXPECT_TRUE(IsScalarAlmostEqual(valueMatrixSkew, valueCanvasSkew));

    valueMatrixSkew = Keels_Drawing_MatrixGetValue(matrixSkew, 6);
    valueCanvasSkew = Keels_Drawing_MatrixGetValue(matrixTotal, 6);
    EXPECT_TRUE(IsScalarAlmostEqual(valueMatrixSkew, valueCanvasSkew));

    valueMatrixSkew = Keels_Drawing_MatrixGetValue(matrixSkew, 7);
    valueCanvasSkew = Keels_Drawing_MatrixGetValue(matrixTotal, 7);
    EXPECT_TRUE(IsScalarAlmostEqual(valueMatrixSkew, valueCanvasSkew));

    valueMatrixSkew = Keels_Drawing_MatrixGetValue(matrixSkew, 8);
    valueCanvasSkew = Keels_Drawing_MatrixGetValue(matrixTotal, 8);
    EXPECT_TRUE(IsScalarAlmostEqual(valueMatrixSkew, valueCanvasSkew));

    Keels_Drawing_MatrixDestroy(matrixSkew);
    Keels_Drawing_MatrixDestroy(matrixTotal);
}

/*
 * @tc.name: NativeDrawingCanvasTest_ClipRect013
 * @tc.desc: test for Keels_Drawing_CanvasClipRect.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingCanvasTest, NativeDrawingCanvasTest_ClipRect013, TestSize.Level1)
{
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(0, 0, 90, 90);
    Keels_Drawing_CanvasRotate(nullptr, 10, 0, 0);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_CanvasRotate(canvas_, 10, 0, 0);
    Keels_Drawing_Point* point = Keels_Drawing_PointCreate(100, 60);
    Keels_Drawing_BrushSetAntiAlias(nullptr, true);
    Keels_Drawing_BrushSetAntiAlias(brush_, true);
    for (auto alias : { false, true }) {
        Keels_Drawing_CanvasSave(canvas_);
        Keels_Drawing_CanvasClipRect(nullptr, rect, Keels_Drawing_CanvasClipOp::KEELS_INTERSECT, alias);
        EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
        Keels_Drawing_CanvasClipRect(canvas_, nullptr, Keels_Drawing_CanvasClipOp::KEELS_INTERSECT, alias);
        EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
        Keels_Drawing_CanvasClipRect(canvas_, rect, Keels_Drawing_CanvasClipOp::KEELS_INTERSECT, alias);
        Keels_Drawing_CanvasDrawCircle(canvas_, nullptr, 60);
        EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
        Keels_Drawing_CanvasDrawCircle(nullptr, point, 60);
        EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
        Keels_Drawing_CanvasDrawCircle(canvas_, point, 0);
        EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE);
        Keels_Drawing_CanvasDrawCircle(canvas_, point, 60);
        Keels_Drawing_CanvasRestore(canvas_);
        Keels_Drawing_CanvasTranslate(canvas_, 80, 0);
    }
    Keels_Drawing_RectDestroy(rect);
    Keels_Drawing_PointDestroy(point);
}

/*
 * @tc.name: NativeDrawingCanvasTest_ClipPath014
 * @tc.desc: test for Keels_Drawing_CanvasClipPath.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingCanvasTest, NativeDrawingCanvasTest_ClipPath014, TestSize.Level1)
{
    Keels_Drawing_Path* path = Keels_Drawing_PathCreate();
    Keels_Drawing_PathMoveTo(path, 100, 300);
    Keels_Drawing_PathLineTo(path, 200, 300);
    Keels_Drawing_PathLineTo(path, 200, 400);
    Keels_Drawing_PathLineTo(path, 100, 350);
    Keels_Drawing_PathClose(nullptr);
    Keels_Drawing_PathClose(path);
    Keels_Drawing_CanvasClipPath(nullptr, path, Keels_Drawing_CanvasClipOp::KEELS_DIFFERENCE, true);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_CanvasClipPath(canvas_, nullptr, Keels_Drawing_CanvasClipOp::KEELS_DIFFERENCE, true);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_CanvasClipPath(canvas_, path, Keels_Drawing_CanvasClipOp::KEELS_DIFFERENCE, true);
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(100, 300, 200, 400);
    Keels_Drawing_CanvasDrawRect(nullptr, rect);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_CanvasDrawRect(canvas_, nullptr);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_CanvasDrawRect(canvas_, rect);
    Keels_Drawing_RectDestroy(rect);
    Keels_Drawing_PathDestroy(path);
}

/*
 * @tc.name: NativeDrawingCanvasTest_LinearGradient015
 * @tc.desc: test for LinearGradient
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingCanvasTest, NativeDrawingCanvasTest_LinearGradient015, TestSize.Level1)
{
    Keels_Drawing_Point* startPt = Keels_Drawing_PointCreate(100, 400);
    Keels_Drawing_Point* endPt = Keels_Drawing_PointCreate(200, 500);
    uint32_t color[] = { 0xffff0000, 0xff00ff00 };
    float pos[] = { 0., 1.0 };
    Keels_Drawing_ShaderEffect* linearGradient = Keels_Drawing_ShaderEffectCreateLinearGradient(
        startPt, endPt, color, pos, 2, Keels_Drawing_TileMode::KEELS_CLAMP);
    Keels_Drawing_BrushSetShaderEffect(nullptr, linearGradient);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_BrushSetShaderEffect(brush_, nullptr);
    Keels_Drawing_BrushSetShaderEffect(brush_, linearGradient);
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(200, 500, 300, 600);
    Keels_Drawing_CanvasDrawRect(canvas_, rect);
    Keels_Drawing_RectDestroy(rect);
    Keels_Drawing_ShaderEffectDestroy(nullptr);
    Keels_Drawing_ShaderEffectDestroy(linearGradient);
    Keels_Drawing_PointDestroy(startPt);
    Keels_Drawing_PointDestroy(endPt);
}

/*
 * @tc.name: NativeDrawingCanvasTest_SweepGradient016
 * @tc.desc: test for sweep gradient shader effect
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingCanvasTest, NativeDrawingCanvasTest_SweepGradient016, TestSize.Level1)
{
    Keels_Drawing_Point* centerPt = Keels_Drawing_PointCreate(350, 450);
    uint32_t colors[] = { 0xffff00ff, 0xff00ff00 };
    float pos[] = { 0., 1.0 };
    Keels_Drawing_ShaderEffect* sweepGradient = Keels_Drawing_ShaderEffectCreateSweepGradient(
        nullptr, nullptr, nullptr, -2, Keels_Drawing_TileMode::KEELS_MIRROR);
    EXPECT_EQ(sweepGradient, nullptr);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    sweepGradient =
        Keels_Drawing_ShaderEffectCreateSweepGradient(centerPt, colors, pos, 2, Keels_Drawing_TileMode::KEELS_MIRROR);
    EXPECT_NE(sweepGradient, nullptr);
    Keels_Drawing_BrushSetShaderEffect(brush_, sweepGradient);
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(300, 400, 500, 500);
    Keels_Drawing_CanvasDrawRect(canvas_, rect);
    Keels_Drawing_RectDestroy(rect);
    Keels_Drawing_ShaderEffectDestroy(sweepGradient);
    Keels_Drawing_PointDestroy(centerPt);
}

/*
 * @tc.name: NativeDrawingCanvasTest_ImageShader017
 * @tc.desc: test for image shader effect
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingCanvasTest, NativeDrawingCanvasTest_ImageShader017, TestSize.Level1)
{
    Keels_Drawing_Image* image = Keels_Drawing_ImageCreate();
    Keels_Drawing_Brush* brush = Keels_Drawing_BrushCreate();
    Keels_Drawing_BrushSetColor(brush, Keels_Drawing_ColorSetArgb(0xFF, 0xFF, 0xFF, 0x00));
    Keels_Drawing_SamplingOptions* options =
        Keels_Drawing_SamplingOptionsCreate(KEELS_FILTER_MODE_LINEAR, KEELS_MIPMAP_MODE_LINEAR);
    Keels_Drawing_Matrix* matrix = Keels_Drawing_MatrixCreate();
    Keels_Drawing_ShaderEffect* effect = nullptr;
    effect = Keels_Drawing_ShaderEffectCreateImageShader(nullptr, KEELS_CLAMP, KEELS_CLAMP, nullptr, nullptr);
    EXPECT_EQ(effect, nullptr);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    effect = Keels_Drawing_ShaderEffectCreateImageShader(image, KEELS_CLAMP, KEELS_CLAMP, options, matrix);
    Keels_Drawing_BrushSetShaderEffect(brush, effect);
    Keels_Drawing_CanvasAttachBrush(nullptr, brush);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_CanvasAttachBrush(canvas_, nullptr);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_CanvasAttachBrush(canvas_, brush);
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(300, 400, 500, 500);
    Keels_Drawing_CanvasDrawRect(canvas_, rect);
    Keels_Drawing_RectDestroy(rect);
    Keels_Drawing_ShaderEffectDestroy(effect);
    Keels_Drawing_MatrixDestroy(matrix);
    Keels_Drawing_SamplingOptionsDestroy(options);
    Keels_Drawing_BrushDestroy(brush);
    Keels_Drawing_ImageDestroy(image);
}

/*
 * @tc.name: NativeDrawingCanvasTest_MaskFilter018
 * @tc.desc: test for maskfilter
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingCanvasTest, NativeDrawingCanvasTest_MaskFilter018, TestSize.Level1)
{
    EXPECT_EQ(Keels_Drawing_BrushGetColor(brush_), 0xFFFF0000);
    Keels_Drawing_MaskFilter* maskFilter =
        Keels_Drawing_MaskFilterCreateBlur(Keels_Drawing_BlurType::KEELS_NORMAL, 10, true);
    Keels_Drawing_Filter* filter = Keels_Drawing_FilterCreate();
    Keels_Drawing_FilterSetMaskFilter(nullptr, maskFilter);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_FilterSetMaskFilter(filter, nullptr);
    Keels_Drawing_FilterSetMaskFilter(filter, maskFilter);
    Keels_Drawing_BrushSetFilter(brush_, filter);
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(200, 500, 300, 600);
    Keels_Drawing_CanvasDrawRect(canvas_, rect);
    Keels_Drawing_RectDestroy(rect);
    Keels_Drawing_MaskFilterDestroy(maskFilter);
    Keels_Drawing_FilterDestroy(filter);
}

/*
 * @tc.name: NativeDrawingCanvasTest_ColorFilter019
 * @tc.desc: test for colorfilter create blend mode, linear to srgb gamma, luma, matrix
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingCanvasTest, NativeDrawingCanvasTest_ColorFilterCreateBlendMode019, TestSize.Level1)
{
    EXPECT_EQ(Keels_Drawing_BrushGetColor(brush_), 0xFFFF0000);
    Keels_Drawing_ColorFilter* colorFilter =
        Keels_Drawing_ColorFilterCreateBlendMode(0xff0000ff, Keels_Drawing_BlendMode::KEELS_BLEND_MODE_SRC);
    EXPECT_NE(colorFilter, nullptr);
    Keels_Drawing_ColorFilter* colorFilterTmp = Keels_Drawing_ColorFilterCreateLinearToSrgbGamma();
    EXPECT_NE(colorFilterTmp, nullptr);
    Keels_Drawing_Filter* filter = Keels_Drawing_FilterCreate();
    EXPECT_NE(filter, nullptr);

    Keels_Drawing_FilterSetColorFilter(nullptr, colorFilter);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_FilterSetColorFilter(filter, nullptr);
    Keels_Drawing_FilterGetColorFilter(filter, colorFilterTmp);
    EXPECT_EQ(reinterpret_cast<ColorFilter*>(colorFilterTmp)->GetType(), ColorFilter::FilterType::NO_TYPE);

    Keels_Drawing_FilterSetColorFilter(filter, colorFilter);
    Keels_Drawing_FilterGetColorFilter(filter, colorFilterTmp);
    EXPECT_EQ(reinterpret_cast<ColorFilter*>(colorFilterTmp)->GetType(), ColorFilter::FilterType::BLEND_MODE);

    Keels_Drawing_BrushSetFilter(brush_, nullptr);
    Keels_Drawing_BrushSetFilter(brush_, filter);
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(0, 0, 100, 100);
    Keels_Drawing_CanvasDrawRect(canvas_, rect);
    Keels_Drawing_ColorFilter* linear = Keels_Drawing_ColorFilterCreateLinearToSrgbGamma();
    Keels_Drawing_FilterSetColorFilter(filter, linear);
    Keels_Drawing_CanvasTranslate(canvas_, 100, 100);
    Keels_Drawing_CanvasDrawRect(canvas_, rect);
    Keels_Drawing_ColorFilter* luma = Keels_Drawing_ColorFilterCreateLuma();
    Keels_Drawing_FilterSetColorFilter(filter, luma);
    Keels_Drawing_CanvasTranslate(canvas_, 200, 200);
    Keels_Drawing_CanvasDrawRect(canvas_, rect);
    const float matrix[20] = { 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0.5f, 0 };
    Keels_Drawing_ColorFilter* matrixFilter = Keels_Drawing_ColorFilterCreateMatrix(nullptr);
    EXPECT_EQ(matrixFilter, nullptr);
    matrixFilter = Keels_Drawing_ColorFilterCreateMatrix(matrix);
    EXPECT_NE(matrixFilter, nullptr);
    Keels_Drawing_FilterSetColorFilter(filter, matrixFilter);
    Keels_Drawing_CanvasTranslate(canvas_, 300, 300);
    Keels_Drawing_CanvasDrawRect(canvas_, rect);
    Keels_Drawing_RectDestroy(rect);
    Keels_Drawing_ColorFilterDestroy(colorFilter);
    Keels_Drawing_ColorFilterDestroy(luma);
    Keels_Drawing_ColorFilterDestroy(matrixFilter);
    Keels_Drawing_ColorFilterDestroy(linear);
    Keels_Drawing_ColorFilterDestroy(colorFilterTmp);
    Keels_Drawing_FilterDestroy(filter);
    Keels_Drawing_FilterDestroy(nullptr);
}

/*
 * @tc.name: NativeDrawingCanvasTest_ColorFilterCreateCompose020
 * @tc.desc: test for create compose color filter
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingCanvasTest, NativeDrawingCanvasTest_ColorFilterCreateCompose020, TestSize.Level1)
{
    EXPECT_EQ(Keels_Drawing_BrushGetColor(brush_), 0xFFFF0000);
    Keels_Drawing_ColorFilter* outerFilter = Keels_Drawing_ColorFilterCreateLuma();
    Keels_Drawing_ColorFilter* innerFilter = Keels_Drawing_ColorFilterCreateSrgbGammaToLinear();
    Keels_Drawing_ColorFilter* compose = Keels_Drawing_ColorFilterCreateCompose(nullptr, nullptr);
    EXPECT_EQ(compose, nullptr);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    compose = Keels_Drawing_ColorFilterCreateCompose(outerFilter, innerFilter);
    EXPECT_NE(compose, nullptr);
    Keels_Drawing_Filter* filter = Keels_Drawing_FilterCreate();
    Keels_Drawing_FilterSetColorFilter(filter, compose);
    Keels_Drawing_BrushSetFilter(brush_, filter);
    Keels_Drawing_Canvas* canvas_ = Keels_Drawing_CanvasCreate();
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(200, 500, 300, 600);
    Keels_Drawing_CanvasDrawRect(canvas_, rect);
    Keels_Drawing_RectDestroy(rect);
    Keels_Drawing_ColorFilterDestroy(outerFilter);
    Keels_Drawing_ColorFilterDestroy(innerFilter);
    Keels_Drawing_ColorFilterDestroy(compose);
    Keels_Drawing_FilterDestroy(filter);
}

/*
 * @tc.name: NativeDrawingCanvasTest_DrawBitmap021
 * @tc.desc: test for DrawBitmap
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingCanvasTest, NativeDrawingCanvasTest_DrawBitmap021, TestSize.Level1)
{
    Keels_Drawing_Bitmap* bitmap = Keels_Drawing_BitmapCreate();
    Keels_Drawing_BitmapFormat cFormat { KEELS_COLOR_FORMAT_RGBA_8888, KEELS_ALPHA_FORMAT_OPAQUE };
    constexpr uint32_t width = 200;
    constexpr uint32_t height = 200;
    Keels_Drawing_BitmapBuild(bitmap, width, height, &cFormat);
    Keels_Drawing_CanvasBind(canvas_, bitmap);
    Keels_Drawing_CanvasDrawBitmap(nullptr, bitmap, 0, 0);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_CanvasDrawBitmap(canvas_, nullptr, 0, 0);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_CanvasDrawBitmap(canvas_, bitmap, 0, 0);
    Keels_Drawing_CanvasClear(canvas_, Keels_Drawing_ColorSetArgb(0xFF, 0xFF, 0xFF, 0xFF));
    Keels_Drawing_BitmapDestroy(bitmap);
}

/*
 * @tc.name: NativeDrawingCanvasTest_DrawBitmapRect022
 * @tc.desc: test for DrawBitmapRect
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingCanvasTest, NativeDrawingCanvasTest_DrawBitmapRect022, TestSize.Level1)
{
    Keels_Drawing_Bitmap* bitmap = Keels_Drawing_BitmapCreate();
    EXPECT_NE(bitmap, nullptr);
    Keels_Drawing_BitmapFormat cFormat { KEELS_COLOR_FORMAT_RGBA_8888, KEELS_ALPHA_FORMAT_OPAQUE };
    constexpr uint32_t width = 200;
    constexpr uint32_t height = 200;
    Keels_Drawing_BitmapBuild(bitmap, width, height, &cFormat);
    Keels_Drawing_Rect* src = Keels_Drawing_RectCreate(0, 0, 200, 200);
    EXPECT_NE(src, nullptr);
    Keels_Drawing_Rect* dst = Keels_Drawing_RectCreate(0, 0, 200, 200);
    EXPECT_NE(dst, nullptr);
    Keels_Drawing_SamplingOptions* options = Keels_Drawing_SamplingOptionsCreate(
        Keels_Drawing_FilterMode::KEELS_FILTER_MODE_NEAREST, Keels_Drawing_MipmapMode::KEELS_MIPMAP_MODE_NEAREST);
    EXPECT_NE(options, nullptr);
    Keels_Drawing_CanvasDrawBitmapRect(canvas_, bitmap, src, dst, options);
    Keels_Drawing_CanvasDrawBitmapRect(canvas_, bitmap, src, dst, nullptr);
    Keels_Drawing_CanvasDrawBitmapRect(canvas_, bitmap, src, nullptr, nullptr);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_CanvasDrawBitmapRect(canvas_, bitmap, nullptr, nullptr, nullptr);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_CanvasDrawBitmapRect(canvas_, nullptr, nullptr, nullptr, nullptr);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_CanvasDrawBitmapRect(nullptr, nullptr, nullptr, nullptr, nullptr);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_BitmapDestroy(bitmap);
}

/*
 * @tc.name: NativeDrawingCanvasTest_SetMatrix023
 * @tc.desc: test for SetMatrix
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingCanvasTest, NativeDrawingCanvasTest_SetMatrix023, TestSize.Level1)
{
    Keels_Drawing_Matrix* matrix = Keels_Drawing_MatrixCreate();
    EXPECT_NE(matrix, nullptr);
    Keels_Drawing_MatrixSetMatrix(matrix, 1, 0, 0, 0, -1, 0, 0, 0, 1);
    Keels_Drawing_CanvasSetMatrix(canvas_, matrix);
    Keels_Drawing_CanvasSetMatrix(canvas_, nullptr);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_CanvasSetMatrix(nullptr, nullptr);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_MatrixDestroy(matrix);
}

/*
 * @tc.name: NativeDrawingCanvasTest_ResetMatrix024
 * @tc.desc: test for ResetMatrix
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingCanvasTest, NativeDrawingCanvasTest_ResetMatrix024, TestSize.Level1)
{
    Keels_Drawing_CanvasResetMatrix(nullptr);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_CanvasResetMatrix(canvas_);
}

/*
 * @tc.name: NativeDrawingCanvasTest_DrawImageRect025
 * @tc.desc: test for DrawImageRect
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingCanvasTest, NativeDrawingCanvasTest_DrawImageRect025, TestSize.Level1)
{
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(0, 0, 200, 200);
    EXPECT_NE(rect, nullptr);
    Keels_Drawing_Image* image = Keels_Drawing_ImageCreate();
    EXPECT_NE(image, nullptr);
    Keels_Drawing_Bitmap* bitmap = Keels_Drawing_BitmapCreate();
    EXPECT_NE(bitmap, nullptr);
    Keels_Drawing_BitmapFormat cFormat { KEELS_COLOR_FORMAT_RGBA_8888, KEELS_ALPHA_FORMAT_OPAQUE };
    constexpr uint32_t width = 200;
    constexpr uint32_t height = 200;
    Keels_Drawing_BitmapBuild(bitmap, width, height, &cFormat);
    Keels_Drawing_ImageBuildFromBitmap(image, bitmap);
    Keels_Drawing_SamplingOptions* options = Keels_Drawing_SamplingOptionsCreate(
        Keels_Drawing_FilterMode::KEELS_FILTER_MODE_NEAREST, Keels_Drawing_MipmapMode::KEELS_MIPMAP_MODE_NEAREST);
    EXPECT_NE(options, nullptr);
    Keels_Drawing_CanvasDrawImageRect(canvas_, image, rect, options);
    Keels_Drawing_CanvasDrawImageRect(canvas_, image, rect, nullptr);
    Keels_Drawing_CanvasDrawImageRect(canvas_, image, nullptr, nullptr);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_CanvasDrawImageRect(canvas_, nullptr, nullptr, nullptr);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_CanvasDrawImageRect(nullptr, nullptr, nullptr, nullptr);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_CanvasDrawImageRectWithSrc(canvas_, image, rect, rect, options, KEELS_STRICT_SRC_RECT_CONSTRAINT);
    Keels_Drawing_CanvasDrawImageRectWithSrc(nullptr, image, rect, rect, options, KEELS_STRICT_SRC_RECT_CONSTRAINT);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_CanvasDrawImageRectWithSrc(canvas_, nullptr, rect, rect, options, KEELS_STRICT_SRC_RECT_CONSTRAINT);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_CanvasDrawImageRectWithSrc(canvas_, image, nullptr, rect, options, KEELS_STRICT_SRC_RECT_CONSTRAINT);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_CanvasDrawImageRectWithSrc(
        nullptr, nullptr, nullptr, nullptr, nullptr, KEELS_STRICT_SRC_RECT_CONSTRAINT);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_SamplingOptionsDestroy(options);
    Keels_Drawing_BitmapDestroy(bitmap);
    Keels_Drawing_ImageDestroy(image);
}

/*
 * @tc.name: NativeDrawingCanvasTest_ReadPixelsToBitmap026
 * @tc.desc: test for ReadPixelsToBitmap
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingCanvasTest, NativeDrawingCanvasTest_ReadPixelsToBitmap026, TestSize.Level1)
{
    Keels_Drawing_Bitmap* bitmap = Keels_Drawing_BitmapCreate();
    EXPECT_NE(bitmap, nullptr);
    EXPECT_TRUE(!Keels_Drawing_CanvasReadPixelsToBitmap(canvas_, bitmap, 100, 100));
    EXPECT_TRUE(!Keels_Drawing_CanvasReadPixelsToBitmap(canvas_, nullptr, 100, 100));
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    EXPECT_TRUE(!Keels_Drawing_CanvasReadPixelsToBitmap(nullptr, nullptr, 100, 100));
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_BitmapDestroy(bitmap);
}

/*
 * @tc.name: NativeDrawingCanvasTest_ReadPixels027
 * @tc.desc: test for ReadPixels
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingCanvasTest, NativeDrawingCanvasTest_ReadPixels027, TestSize.Level1)
{
    Keels_Drawing_Image_Info imageInfo;
    Keels_Drawing_Bitmap* bitmap = Keels_Drawing_BitmapCreate();
    EXPECT_NE(bitmap, nullptr);
    Keels_Drawing_BitmapFormat cFormat { KEELS_COLOR_FORMAT_RGBA_8888, KEELS_ALPHA_FORMAT_OPAQUE };
    constexpr uint32_t width = 200;
    constexpr uint32_t height = 200;
    Keels_Drawing_BitmapBuild(bitmap, width, height, &cFormat);
    void* pixels = Keels_Drawing_BitmapGetPixels(bitmap);
    EXPECT_TRUE(!Keels_Drawing_CanvasReadPixels(canvas_, &imageInfo, pixels, 0, 0, 0));
    EXPECT_TRUE(!Keels_Drawing_CanvasReadPixels(canvas_, &imageInfo, nullptr, 0, 0, 0));
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    EXPECT_TRUE(!Keels_Drawing_CanvasReadPixels(canvas_, nullptr, nullptr, 0, 0, 0));
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    EXPECT_TRUE(!Keels_Drawing_CanvasReadPixels(nullptr, nullptr, nullptr, 0, 0, 0));
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_BitmapDestroy(bitmap);
}

/*
 * @tc.name: NativeDrawingCanvasTest_GetWidth028
 * @tc.desc: test for GetWidth
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingCanvasTest, NativeDrawingCanvasTest_GetWidth028, TestSize.Level1)
{
    EXPECT_TRUE(Keels_Drawing_CanvasGetWidth(nullptr) == 0);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    EXPECT_TRUE(Keels_Drawing_CanvasGetWidth(canvas_) >= 0);
}

/*
 * @tc.name: NativeDrawingCanvasTest_GetHeight029
 * @tc.desc: test for GetHeight
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingCanvasTest, NativeDrawingCanvasTest_GetHeight029, TestSize.Level1)
{
    EXPECT_TRUE(Keels_Drawing_CanvasGetHeight(nullptr) == 0);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    EXPECT_TRUE(Keels_Drawing_CanvasGetHeight(canvas_) >= 0);
}

/*
 * @tc.name: NativeDrawingCanvasTest_GetLocalClipBounds030
 * @tc.desc: test for GetLocalClipBounds
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingCanvasTest, NativeDrawingCanvasTest_GetLocalClipBounds030, TestSize.Level1)
{
    Keels_Drawing_CanvasGetLocalClipBounds(nullptr, nullptr);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(0, 0, 1, 1);
    EXPECT_NE(rect, nullptr);
    Keels_Drawing_CanvasGetLocalClipBounds(nullptr, rect);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_CanvasGetLocalClipBounds(canvas_, rect);
    Keels_Drawing_RectDestroy(rect);
}

/*
 * @tc.name: NativeDrawingCanvasTest_ConcatMatrix031
 * @tc.desc: test for ConcatMatrix
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingCanvasTest, NativeDrawingCanvasTest_ConcatMatrix031, TestSize.Level1)
{
    Keels_Drawing_Matrix* matrix = Keels_Drawing_MatrixCreate();
    EXPECT_NE(matrix, nullptr);
    Keels_Drawing_MatrixSetMatrix(matrix, 1, 0, 0, 0, -1, 0, 0, 0, 1);
    Keels_Drawing_CanvasConcatMatrix(canvas_, matrix);
    Keels_Drawing_CanvasConcatMatrix(canvas_, nullptr);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_CanvasConcatMatrix(nullptr, nullptr);
    Keels_Drawing_MatrixDestroy(matrix);
}

/*
 * @tc.name: NativeDrawingCanvasTest_DrawShadow032
 * @tc.desc: test for DrawShadow
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingCanvasTest, NativeDrawingCanvasTest_DrawShadow032, TestSize.Level1)
{
    Keels_Drawing_Point3D p1 { 0.0, 0.0, 0.0 };
    Keels_Drawing_Point3D p2 { 10.0, 10.0, 10.0 };
    Keels_Drawing_CanvasDrawShadow(
        nullptr, nullptr, p1, p2, 0, 0xFF000000, 0xFF000000, Keels_Drawing_CanvasShadowFlags::KEELS_SHADOW_FLAGS_ALL);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_CanvasDrawShadow(
        canvas_, nullptr, p1, p2, 0, 0xFF000000, 0xFF000000, Keels_Drawing_CanvasShadowFlags::KEELS_SHADOW_FLAGS_ALL);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);

    Keels_Drawing_Path* path = Keels_Drawing_PathCreate();
    EXPECT_NE(path, nullptr);
    Keels_Drawing_CanvasDrawShadow(
        canvas_, path, p1, p2, 10, 0xFF000000, 0xFF000000, Keels_Drawing_CanvasShadowFlags::KEELS_SHADOW_FLAGS_ALL);
    Keels_Drawing_CanvasDrawShadow(
        canvas_, path, p1, p2, 10, 0xFF000000, 0xFF000000, static_cast<Keels_Drawing_CanvasShadowFlags>(NEGATIVE_ONE));
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE);
    Keels_Drawing_CanvasDrawShadow(
        canvas_, path, p1, p2, 10, 0xFF000000, 0xFF000000, static_cast<Keels_Drawing_CanvasShadowFlags>(INTNUM_TEN));
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE);
}

/*
 * @tc.name: NativeDrawingCanvasTest_DrawTextBlob033
 * @tc.desc: test for DrawTextBlob
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingCanvasTest, NativeDrawingCanvasTest_DrawTextBlob033, TestSize.Level1)
{
    Keels_Drawing_Font* font = Keels_Drawing_FontCreate();
    Keels_Drawing_FontSetFakeBoldText(font, true);
    Keels_Drawing_FontSetTextSize(font, 20);
    Keels_Drawing_FontSetTextSkewX(font, 0.25);
    Keels_Drawing_Typeface* typeSurface = Keels_Drawing_TypefaceCreateDefault();
    Keels_Drawing_FontSetTypeface(font, typeSurface);
    auto* builder = Keels_Drawing_TextBlobBuilderCreate();
    EXPECT_EQ(nullptr, Keels_Drawing_TextBlobBuilderAllocRunPos(nullptr, nullptr, INT32_MAX, nullptr));
    EXPECT_EQ(nullptr, Keels_Drawing_TextBlobBuilderAllocRunPos(builder, font, INT32_MIN, nullptr));
    const Keels_Drawing_RunBuffer* runBuffer = Keels_Drawing_TextBlobBuilderAllocRunPos(builder, font, 9, nullptr);
    ASSERT_NE(runBuffer, nullptr);
    runBuffer->glyphs[0] = 65;
    runBuffer->pos[0] = 0;
    runBuffer->pos[1] = 0;
    runBuffer->glyphs[1] = 227;
    runBuffer->pos[2] = 14.9;
    runBuffer->pos[3] = 0;
    runBuffer->glyphs[2] = 283;
    runBuffer->pos[4] = 25.84;
    runBuffer->pos[5] = 0;
    runBuffer->glyphs[3] = 283;
    runBuffer->pos[6] = 30.62;
    runBuffer->pos[7] = 0;
    runBuffer->glyphs[4] = 299;
    runBuffer->pos[8] = 35.4;
    runBuffer->pos[9] = 0;
    runBuffer->glyphs[5] = 2;
    runBuffer->pos[10] = 47.22;
    runBuffer->pos[11] = 0;
    runBuffer->glyphs[6] = 94;
    runBuffer->pos[12] = 52.62;
    runBuffer->pos[13] = 0;
    runBuffer->glyphs[7] = 37;
    runBuffer->pos[14] = 67.42;
    runBuffer->pos[15] = 0;
    runBuffer->glyphs[8] = 84;
    runBuffer->pos[16] = 81.7;
    runBuffer->pos[17] = 0;
    Keels_Drawing_TextBlob* textBlob = Keels_Drawing_TextBlobBuilderMake(builder);
    Keels_Drawing_CanvasDrawTextBlob(canvas_, textBlob, 100, 700);
    Keels_Drawing_TextBlobDestroy(textBlob);
    Keels_Drawing_TextBlobBuilderDestroy(builder);
    Keels_Drawing_FontDestroy(font);
    Keels_Drawing_TypefaceDestroy(typeSurface);
    Keels_Drawing_TextBlobDestroy(nullptr);
    Keels_Drawing_TextBlobBuilderDestroy(nullptr);
    Keels_Drawing_FontDestroy(nullptr);
    Keels_Drawing_TypefaceDestroy(nullptr);
}

/*
 * @tc.name: NativeDrawingCanvasTest_DrawTextBlob034
 * @tc.desc: test for DrawTextBlob2
 * @tc.type: FUNC
 * @tc.require: SR000S9F0C
 */
HWTEST_F(NativeDrawingCanvasTest, NativeDrawingCanvasTest_DrawTextBlob034, TestSize.Level1)
{
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(0, 0, 0, 0);
    EXPECT_NE(rect, nullptr);
    Keels_Drawing_Font* font = Keels_Drawing_FontCreate();
    EXPECT_NE(font, nullptr);
    const char* str = "123456";
    EXPECT_EQ(nullptr,
        Keels_Drawing_TextBlobCreateFromString(nullptr, font, Keels_Drawing_TextEncoding::KEELS_TEXT_ENCODING_UTF8));
    EXPECT_EQ(nullptr,
        Keels_Drawing_TextBlobCreateFromString(str, nullptr, Keels_Drawing_TextEncoding::KEELS_TEXT_ENCODING_UTF8));
    Keels_Drawing_TextBlob* textBlob =
        Keels_Drawing_TextBlobCreateFromString(str, font, Keels_Drawing_TextEncoding::KEELS_TEXT_ENCODING_UTF8);
    EXPECT_NE(textBlob, nullptr);
    Keels_Drawing_CanvasDrawTextBlob(nullptr, textBlob, 0, 0);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_CanvasDrawTextBlob(canvas_, nullptr, 0, 0);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_CanvasDrawTextBlob(canvas_, textBlob, 0, 0);
    Keels_Drawing_TextBlobGetBounds(textBlob, nullptr);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_TextBlobGetBounds(textBlob, rect);
    Keels_Drawing_CanvasDrawRect(canvas_, rect);
    Keels_Drawing_TextBlobDestroy(textBlob);
    Keels_Drawing_FontDestroy(font);
    Keels_Drawing_RectDestroy(rect);
}

/*
 * @tc.name: NativeDrawingCanvasTest_DrawTextBlob035
 * @tc.desc: test for DrawTextBlob3
 * @tc.type: FUNC
 * @tc.require: SR000S9F0C
 */
HWTEST_F(NativeDrawingCanvasTest, NativeDrawingCanvasTest_DrawTextBlob035, TestSize.Level1)
{
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(0, 0, 0, 0);
    EXPECT_NE(rect, nullptr);
    Keels_Drawing_Font* font = Keels_Drawing_FontCreate();
    EXPECT_NE(font, nullptr);
    Keels_Drawing_Typeface* typeface = Keels_Drawing_TypefaceCreateFromFile(nullptr, 0);
    EXPECT_EQ(nullptr, typeface);
    // sub test 1, Keels_Drawing_FontGetTypeface
    Keels_Drawing_FontGetTypeface(nullptr);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    EXPECT_EQ(nullptr, typeface);
    Keels_Drawing_Typeface* typeSurface = Keels_Drawing_TypefaceCreateDefault();
    Keels_Drawing_FontSetTypeface(font, typeSurface);
    EXPECT_NE(nullptr, Keels_Drawing_FontGetTypeface(font));
    // sub test 2, Keels_Drawing_FontCountText
    const char* str = "123456";
    int count = 0;
    count =
        Keels_Drawing_FontCountText(nullptr, str, strlen(str), Keels_Drawing_TextEncoding::KEELS_TEXT_ENCODING_UTF8);
    EXPECT_EQ(0, count);
    count =
        Keels_Drawing_FontCountText(font, nullptr, strlen(str), Keels_Drawing_TextEncoding::KEELS_TEXT_ENCODING_UTF8);
    EXPECT_EQ(0, count);
    count = Keels_Drawing_FontCountText(font, str, strlen(str), Keels_Drawing_TextEncoding::KEELS_TEXT_ENCODING_UTF8);
    EXPECT_EQ(strlen(str), count);
    // sub test 3, Keels_Drawing_TextBlobCreateFromText
    EXPECT_EQ(nullptr, Keels_Drawing_TextBlobCreateFromText(
                           nullptr, strlen(str), font, Keels_Drawing_TextEncoding::KEELS_TEXT_ENCODING_UTF8));
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    EXPECT_EQ(nullptr, Keels_Drawing_TextBlobCreateFromText(
                           str, strlen(str), nullptr, Keels_Drawing_TextEncoding::KEELS_TEXT_ENCODING_UTF8));
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_TextBlobCreateFromText(str, strlen(str), font, static_cast<Keels_Drawing_TextEncoding>(NEGATIVE_ONE));
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE);
    Keels_Drawing_TextBlobCreateFromText(str, strlen(str), font, static_cast<Keels_Drawing_TextEncoding>(INTNUM_TEN));
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE);
    Keels_Drawing_TextBlob* textBlob = Keels_Drawing_TextBlobCreateFromText(
        str, strlen(str), font, Keels_Drawing_TextEncoding::KEELS_TEXT_ENCODING_UTF8);
    EXPECT_NE(textBlob, nullptr);
    EXPECT_TRUE(Keels_Drawing_TextBlobUniqueID(nullptr) == 0);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    EXPECT_TRUE(Keels_Drawing_TextBlobUniqueID(textBlob) > 0);
    // draw textblob
    Keels_Drawing_CanvasDrawTextBlob(canvas_, textBlob, 0, 0);

    Keels_Drawing_TextBlobDestroy(textBlob);
    Keels_Drawing_FontDestroy(font);
    Keels_Drawing_TypefaceDestroy(typeSurface);
}

/*
 * @tc.name: NativeDrawingCanvasTest_DrawTextBlob036
 * @tc.desc: test for DrawTextBlob4
 * @tc.type: FUNC
 * @tc.require: SR000S9F0C
 */
HWTEST_F(NativeDrawingCanvasTest, NativeDrawingCanvasTest_DrawTextBlob036, TestSize.Level1)
{
    size_t length = 1;
    Keels_Drawing_Font* font = Keels_Drawing_FontCreate();
    EXPECT_NE(font, nullptr);
    Keels_Drawing_MemoryStream* memoryStream = Keels_Drawing_MemoryStreamCreate(nullptr, length, false);
    Keels_Drawing_MemoryStreamDestroy(memoryStream);
    EXPECT_EQ(nullptr, memoryStream);
    Keels_Drawing_Typeface* typeface = Keels_Drawing_TypefaceCreateFromStream(memoryStream, 0);
    EXPECT_EQ(nullptr, typeface);
    Keels_Drawing_Typeface* typeSurface = Keels_Drawing_TypefaceCreateDefault();
    Keels_Drawing_FontSetTypeface(font, typeSurface);
    EXPECT_NE(nullptr, Keels_Drawing_FontGetTypeface(font));
    const char* str = "123456";
    int count = strlen(str);
    Keels_Drawing_Point2D pts[count];
    EXPECT_EQ(nullptr, Keels_Drawing_TextBlobCreateFromPosText(
                           nullptr, count, &pts[0], font, Keels_Drawing_TextEncoding::KEELS_TEXT_ENCODING_UTF8));
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    EXPECT_EQ(nullptr, Keels_Drawing_TextBlobCreateFromPosText(
                           str, count, nullptr, font, Keels_Drawing_TextEncoding::KEELS_TEXT_ENCODING_UTF8));
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    EXPECT_EQ(nullptr, Keels_Drawing_TextBlobCreateFromPosText(
                           str, count, &pts[0], nullptr, Keels_Drawing_TextEncoding::KEELS_TEXT_ENCODING_UTF8));
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_TextBlobCreateFromPosText(
        str, count, &pts[0], font, static_cast<Keels_Drawing_TextEncoding>(NEGATIVE_ONE));
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE);
    Keels_Drawing_TextBlobCreateFromPosText(
        str, count, &pts[0], font, static_cast<Keels_Drawing_TextEncoding>(INTNUM_TEN));
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE);
    Keels_Drawing_TextBlob* textBlob = Keels_Drawing_TextBlobCreateFromPosText(
        str, count, &pts[0], font, Keels_Drawing_TextEncoding::KEELS_TEXT_ENCODING_UTF8);
    EXPECT_NE(textBlob, nullptr);
    Keels_Drawing_CanvasDrawTextBlob(canvas_, textBlob, 0, 0);

    Keels_Drawing_TextBlobDestroy(textBlob);
    Keels_Drawing_FontDestroy(font);
    Keels_Drawing_TypefaceDestroy(typeSurface);
}

/*
 * @tc.name: NativeDrawingCanvasTest_SaveLayer037
 * @tc.desc: test for SaveLayer
 * @tc.type: FUNC
 * @tc.require: SR000S9F0C
 */
HWTEST_F(NativeDrawingCanvasTest, NativeDrawingCanvasTest_SaveLayer037, TestSize.Level1)
{
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(200, 500, 300, 600);
    EXPECT_NE(rect, nullptr);
    Keels_Drawing_Brush* brush = Keels_Drawing_BrushCreate();
    EXPECT_NE(brush, nullptr);
    // test exception
    Keels_Drawing_CanvasSaveLayer(nullptr, rect, brush);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_CanvasSaveLayer(canvas_, rect, brush);
    Keels_Drawing_CanvasRestore(canvas_);
    Keels_Drawing_RectDestroy(rect);
}

/*
 * @tc.name: NativeDrawingCanvasTest_ClipRoundRect
 * @tc.desc: test for OH_Drawing_ClipRoundRect.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingCanvasTest, NativeDrawingCanvasTest_ClipRoundRect, TestSize.Level1)
{
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(10, 100, 200, 300);
    Keels_Drawing_RoundRect* roundRect = Keels_Drawing_RoundRectCreate(rect, 10, 10);
    for (auto alias : { false, true }) {
        Keels_Drawing_CanvasClipRoundRect(nullptr, roundRect, Keels_Drawing_CanvasClipOp::KEELS_INTERSECT, alias);
        EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
        Keels_Drawing_CanvasClipRoundRect(canvas_, nullptr, Keels_Drawing_CanvasClipOp::KEELS_INTERSECT, alias);
        EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
        Keels_Drawing_CanvasClipRoundRect(canvas_, roundRect, Keels_Drawing_CanvasClipOp::KEELS_INTERSECT, alias);
    }
    Keels_Drawing_CanvasDrawRect(canvas_, rect);
    Keels_Drawing_RectDestroy(rect);
    Keels_Drawing_RoundRectDestroy(roundRect);
}

/*
 * @tc.name: NativeDrawingCanvasTest_RoundRectGetCorner
 * @tc.desc: test for Keels_Drawing_RoundRectGetCorner.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingCanvasTest, NativeDrawingCanvasTest_RoundRectGetCorner, TestSize.Level1)
{
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(10, 100, 200, 300);
    Keels_Drawing_RoundRect* roundRect = Keels_Drawing_RoundRectCreate(rect, 0, 0);
    Keels_Drawing_RoundRectSetCorner(nullptr, Keels_Drawing_CornerPos::KEELS_CORNER_POS_BOTTOM_LEFT, { 10, 10 });
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_RoundRectSetCorner(roundRect, Keels_Drawing_CornerPos::KEELS_CORNER_POS_BOTTOM_LEFT, { 10, 10 });
    Keels_Drawing_RoundRectGetCorner(nullptr, Keels_Drawing_CornerPos::KEELS_CORNER_POS_BOTTOM_LEFT);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_Corner_Radii radiusPoint =
        Keels_Drawing_RoundRectGetCorner(roundRect, Keels_Drawing_CornerPos::KEELS_CORNER_POS_BOTTOM_LEFT);
    EXPECT_EQ(10.0f, radiusPoint.x);
    EXPECT_EQ(10.0f, radiusPoint.y);
    Keels_Drawing_RectDestroy(rect);
    Keels_Drawing_RoundRectDestroy(roundRect);
}

/*
 * @tc.name: NativeDrawingCanvasTest_RoundRectSetCorner
 * @tc.desc: test for Keels_Drawing_RoundRectSetCorner.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingCanvasTest, NativeDrawingCanvasTest_RoundRectSetCorner, TestSize.Level1)
{
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(10, 100, 200, 300);
    Keels_Drawing_RoundRect* roundRect = Keels_Drawing_RoundRectCreate(rect, 0, 0);
    Keels_Drawing_RoundRectSetCorner(nullptr, Keels_Drawing_CornerPos::KEELS_CORNER_POS_BOTTOM_LEFT, { 10, 10 });
    Keels_Drawing_RoundRectSetCorner(roundRect, Keels_Drawing_CornerPos::KEELS_CORNER_POS_BOTTOM_LEFT, { 10, 10 });
    Keels_Drawing_CanvasClipRoundRect(canvas_, roundRect, Keels_Drawing_CanvasClipOp::KEELS_INTERSECT, true);
    Keels_Drawing_CanvasDrawRect(canvas_, rect);
    Keels_Drawing_RectDestroy(rect);
    Keels_Drawing_RoundRectDestroy(roundRect);
}

/*
 * @tc.name: NativeDrawingCanvasTest_DrawRegion038
 * @tc.desc: test for DrawRegion
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingCanvasTest, NativeDrawingCanvasTest_DrawRegion038, TestSize.Level1)
{
    Keels_Drawing_Region* region = Keels_Drawing_RegionCreate();
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(0.0f, 0.0f, 256.0f, 256.0f);
    Keels_Drawing_RegionSetRect(region, rect);
    Keels_Drawing_CanvasDrawRegion(nullptr, region);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_CanvasDrawRegion(canvas_, nullptr);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_CanvasDrawRegion(canvas_, region);
    Keels_Drawing_RegionDestroy(region);
    Keels_Drawing_RectDestroy(rect);
}

/*
 * @tc.name: NativeDrawingCanvasTest_DrawBackground039
 * @tc.desc: test for DrawBackground
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingCanvasTest, NativeDrawingCanvasTest_DrawBackground039, TestSize.Level1)
{
    Keels_Drawing_Brush* brush = Keels_Drawing_BrushCreate();
    Keels_Drawing_BrushSetColor(brush, Keels_Drawing_ColorSetArgb(0xFF, 0xFF, 0x00, 0x00));
    Keels_Drawing_CanvasDrawBackground(nullptr, brush);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_CanvasDrawBackground(canvas_, nullptr);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_CanvasDrawBackground(canvas_, brush);
    Keels_Drawing_BrushDestroy(brush);
}

/*
 * @tc.name: NativeDrawingCanvasTest_DrawPixelMapRect040
 * @tc.desc: test for DrawPixelMapRect
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingCanvasTest, NativeDrawingCanvasTest_DrawPixelMapRect040, TestSize.Level1)
{
    OH_Pixelmap_InitializationOptions* options = nullptr;
    Keels_PixelmapNative* pixelMap = nullptr;
    Keels_PixelmapInitializationOptions_Create(&options);
    // 4 means width
    Keels_PixelmapInitializationOptions_SetWidth(options, 4);
    // 4 means height
    Keels_PixelmapInitializationOptions_SetHeight(options, 4);
    // 4 means RGBA format
    Keels_PixelmapInitializationOptions_SetPixelFormat(options, 3);
    // 2 means KEELS_ALPHA_FORMAT_PREMUL format
    Keels_PixelmapInitializationOptions_SetAlphaType(options, 2);
    // 255 means rgba data
    uint8_t data[] = { 255, 255, 0, 255, 255, 255, 0, 255, 255, 255, 0, 255, 255, 255, 0, 255 };
    // 16 means data length
    size_t dataLength = 16;
    Keels_PixelmapNative_CreatePixelmap(data, dataLength, options, &pixelMap);
    EXPECT_NE(pixelMap, nullptr);
    Keels_Drawing_PixelMap* drPixelMap = Keels_Drawing_PixelMapGetFromOhPixelMapNative(pixelMap);
    EXPECT_NE(drPixelMap, nullptr);
    Keels_Drawing_Rect* srcRect = Keels_Drawing_RectCreate(0, 0, 4, 4);
    Keels_Drawing_Rect* dstRect = Keels_Drawing_RectCreate(0, 0, 4, 4);
    Keels_Drawing_SamplingOptions* samplingOptions = Keels_Drawing_SamplingOptionsCreate(
        Keels_Drawing_FilterMode::KEELS_FILTER_MODE_NEAREST, Keels_Drawing_MipmapMode::KEELS_MIPMAP_MODE_NEAREST);
    EXPECT_NE(samplingOptions, nullptr);
    Keels_Drawing_CanvasDrawPixelMapRect(canvas_, drPixelMap, srcRect, dstRect, samplingOptions);
    Keels_Drawing_CanvasDrawPixelMapRect(canvas_, drPixelMap, srcRect, dstRect, nullptr);
    Keels_Drawing_CanvasDrawPixelMapRect(canvas_, drPixelMap, srcRect, nullptr, nullptr);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_CanvasDrawPixelMapRect(canvas_, drPixelMap, nullptr, nullptr, nullptr);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_CanvasDrawPixelMapRect(canvas_, nullptr, nullptr, nullptr, nullptr);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_CanvasDrawPixelMapRect(nullptr, nullptr, nullptr, nullptr, nullptr);
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_PixelMapDissolve(drPixelMap);
    Keels_PixelmapNative_Release(pixelMap);
    Keels_PixelmapInitializationOptions_Release(options);
    Keels_Drawing_RectDestroy(srcRect);
    Keels_Drawing_RectDestroy(dstRect);
    Keels_Drawing_SamplingOptionsDestroy(samplingOptions);
}

/*
 * @tc.name: NativeDrawingCanvasTest_DrawPixelMapRect041
 * @tc.desc: test for DrawPixelMapRect
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingCanvasTest, NativeDrawingCanvasTest_DrawPixelMapRect041, TestSize.Level1)
{
    OH_Pixelmap_InitializationOptions* options = nullptr;
    Keels_PixelmapNative* pixelMap = nullptr;
    Keels_PixelmapInitializationOptions_Create(&options);
    // 4 means width
    Keels_PixelmapInitializationOptions_SetWidth(options, 4);
    // 4 means height
    Keels_PixelmapInitializationOptions_SetHeight(options, 4);
    // 4 means RGBA format
    Keels_PixelmapInitializationOptions_SetPixelFormat(options, 3);
    // 2 means KEELS_ALPHA_FORMAT_PREMUL format
    Keels_PixelmapInitializationOptions_SetAlphaType(options, 2);
    // 255 means rgba data
    uint8_t data[] = { 255, 255, 0, 255, 255, 255, 0, 255, 255, 255, 0, 255, 255, 255, 0, 255 };
    // 16 means data length
    size_t dataLength = 16;
    Keels_PixelmapNative_CreatePixelmap(data, dataLength, options, &pixelMap);
    EXPECT_NE(pixelMap, nullptr);
    Keels_Drawing_PixelMap* drPixelMap = Keels_Drawing_PixelMapGetFromOhPixelMapNative(pixelMap);
    EXPECT_NE(drPixelMap, nullptr);
    auto recordingCanvas = new RecordingCanvas(100, 100);
    Keels_Drawing_Canvas* cCanvas = reinterpret_cast<Keels_Drawing_Canvas*>(recordingCanvas);
    EXPECT_NE(cCanvas, nullptr);
    Keels_Drawing_Rect* srcRect = Keels_Drawing_RectCreate(0, 0, 4, 4);
    Keels_Drawing_Rect* dstRect = Keels_Drawing_RectCreate(0, 0, 4, 4);
    Keels_Drawing_SamplingOptions* samplingOptions = Keels_Drawing_SamplingOptionsCreate(
        Keels_Drawing_FilterMode::KEELS_FILTER_MODE_NEAREST, Keels_Drawing_MipmapMode::KEELS_MIPMAP_MODE_NEAREST);
    EXPECT_NE(samplingOptions, nullptr);
    Keels_Drawing_CanvasDrawPixelMapRect(cCanvas, drPixelMap, srcRect, dstRect, samplingOptions);
    Keels_Drawing_CanvasDrawPixelMapRect(cCanvas, drPixelMap, srcRect, dstRect, nullptr);
    Keels_Drawing_CanvasDrawPixelMapRect(cCanvas, drPixelMap, srcRect, nullptr, nullptr);
    Keels_Drawing_CanvasDrawPixelMapRect(cCanvas, drPixelMap, nullptr, nullptr, nullptr);
    Keels_Drawing_CanvasDrawPixelMapRect(cCanvas, nullptr, nullptr, nullptr, nullptr);
    Keels_Drawing_CanvasDrawPixelMapRect(nullptr, nullptr, nullptr, nullptr, nullptr);
    auto drawCmdList = recordingCanvas->GetDrawCmdList();
    EXPECT_NE(drawCmdList, nullptr);
    Canvas canvas;
    drawCmdList->Playback(canvas);
    Keels_Drawing_PixelMapDissolve(drPixelMap);
    Keels_PixelmapNative_Release(pixelMap);
    Keels_PixelmapInitializationOptions_Release(options);
    Keels_Drawing_RectDestroy(srcRect);
    Keels_Drawing_RectDestroy(dstRect);
    Keels_Drawing_SamplingOptionsDestroy(samplingOptions);
    delete recordingCanvas;
}

/*
 * @tc.name: NativeDrawingCanvasTest_IsClipEmpty042
 * @tc.desc: test for if clip is empty
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingCanvasTest, NativeDrawingCanvasTest_IsClipEmpty042, TestSize.Level1)
{
    Keels_Drawing_Bitmap* bitmap = Keels_Drawing_BitmapCreate();
    Keels_Drawing_BitmapFormat cFormat { KEELS_COLOR_FORMAT_RGBA_8888, KEELS_ALPHA_FORMAT_OPAQUE };
    // 720: bitmap's width, 720: bitmap's height
    constexpr uint32_t width = 720;
    constexpr uint32_t height = 720;
    Keels_Drawing_BitmapBuild(bitmap, width, height, &cFormat);
    Keels_Drawing_CanvasBind(canvas_, bitmap);

    // 150.0f: rect's left, 100.0f: rect's top, 500.0f: rect's right, 500.0f: rect's bottom
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(150.0f, 100.0f, 500.f, 500.f);

    Keels_Drawing_CanvasClipRect(canvas_, rect, Keels_Drawing_CanvasClipOp::KEELS_INTERSECT, false);

    bool isClipEmpty = false;
    EXPECT_EQ(Keels_Drawing_CanvasIsClipEmpty(canvas_, &isClipEmpty), KEELS_DRAWING_SUCCESS);
    EXPECT_EQ(isClipEmpty, false);

    Keels_Drawing_RectDestroy(rect);
    Keels_Drawing_BitmapDestroy(bitmap);
}

/*
 * @tc.name: NativeDrawingCanvasTest_GetImageInfo043
 * @tc.desc: test for Gets ImageInfo of Canvas.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingCanvasTest, NativeDrawingCanvasTest_GetImageInfo043, TestSize.Level1)
{
    Keels_Drawing_Bitmap* bitmap = Keels_Drawing_BitmapCreate();
    Keels_Drawing_BitmapFormat cFormat { KEELS_COLOR_FORMAT_RGBA_8888, KEELS_ALPHA_FORMAT_OPAQUE };
    // 720: bitmap's width, 720: bitmap's height
    constexpr uint32_t width = 720;
    constexpr uint32_t height = 720;
    Keels_Drawing_BitmapBuild(bitmap, width, height, &cFormat);
    Keels_Drawing_CanvasBind(canvas_, bitmap);
    Keels_Drawing_Image_Info* imageInfo = new Keels_Drawing_Image_Info();
    EXPECT_EQ(Keels_Drawing_CanvasGetImageInfo(canvas_, imageInfo), KEELS_DRAWING_SUCCESS);
    EXPECT_EQ(720, imageInfo->width);
    EXPECT_EQ(720, imageInfo->height);
    EXPECT_EQ(1, imageInfo->alphaType);
    EXPECT_EQ(4, imageInfo->colorType);
    delete imageInfo;
}

/*
 * @tc.name: NativeDrawingCanvasTest_ClipRegion044
 * @tc.desc: test for Drawing Canvas Clip Region.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingCanvasTest, NativeDrawingCanvasTest_ClipRegion044, TestSize.Level1)
{
    Keels_Drawing_Bitmap* bitmap = Keels_Drawing_BitmapCreate();
    Keels_Drawing_BitmapFormat cFormat { KEELS_COLOR_FORMAT_RGBA_8888, KEELS_ALPHA_FORMAT_OPAQUE };
    constexpr uint32_t width = 720;  // 720: width of canvas
    constexpr uint32_t height = 720; // 720: height of canvas
    Keels_Drawing_BitmapBuild(bitmap, width, height, &cFormat);
    Keels_Drawing_CanvasBind(canvas_, bitmap);

    Keels_Drawing_Region* region = Keels_Drawing_RegionCreate();
    // 0.0f: rect's left, 0.0f: rect's top, 720.0f: rect's right, 720.0f: rect's bottom
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(0.0f, 0.0f, 720.f, 720.f);
    Keels_Drawing_RegionSetRect(region, rect);
    EXPECT_EQ(Keels_Drawing_CanvasClipRegion(canvas_, region, Keels_Drawing_CanvasClipOp::KEELS_INTERSECT),
        KEELS_DRAWING_SUCCESS);
    EXPECT_EQ(Keels_Drawing_CanvasClipRegion(nullptr, region, Keels_Drawing_CanvasClipOp::KEELS_INTERSECT),
        KEELS_DRAWING_ERROR_INVALID_PARAMETER);

    EXPECT_EQ(720, Keels_Drawing_CanvasGetWidth(canvas_));
    EXPECT_EQ(720, Keels_Drawing_CanvasGetHeight(canvas_));

    Keels_Drawing_RegionDestroy(region);
    Keels_Drawing_RectDestroy(rect);
    Keels_Drawing_BitmapDestroy(bitmap);
}

/*
 * @tc.name: NativeDrawingCanvasTest_DrawPoint_045
 * @tc.desc: test for Keels_Drawing_CanvasDrawPoint.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingCanvasTest, NativeDrawingCanvasTest_DrawPoint_045, TestSize.Level1)
{
    Keels_Drawing_Point2D point_ = { 25.0f, 36.0f }; // 25.0f: x, 36.0f: y
    EXPECT_EQ(Keels_Drawing_CanvasDrawPoint(canvas_, nullptr), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    EXPECT_EQ(Keels_Drawing_CanvasDrawPoint(nullptr, &point_), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    EXPECT_EQ(Keels_Drawing_CanvasDrawPoint(canvas_, &point_), KEELS_DRAWING_SUCCESS);
}

/*
 * @tc.name: NativeDrawingCanvasTest_DrawColor046
 * @tc.desc: test for DrawColor
 * @tc.type: FUNC
 * @tc.require: SR000S9F0C
 */
HWTEST_F(NativeDrawingCanvasTest, NativeDrawingCanvasTest_DrawColor046, TestSize.Level1)
{
    EXPECT_EQ(Keels_Drawing_CanvasDrawColor(nullptr, 0xFFFF0000, Keels_Drawing_BlendMode::KEELS_BLEND_MODE_SRC),
        KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    EXPECT_EQ(Keels_Drawing_CanvasDrawColor(canvas_, 0xFFFF0000, Keels_Drawing_BlendMode::KEELS_BLEND_MODE_COLOR),
        KEELS_DRAWING_SUCCESS);
}

/*
 * @tc.name: NativeDrawingCanvasTest_DrawTextBlob047
 * @tc.desc: test for DrawTextBlob
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingCanvasTest, NativeDrawingCanvasTest_DrawTextBlob047, TestSize.Level1)
{
    Keels_Drawing_Font* font = Keels_Drawing_FontCreate();
    auto* builder = Keels_Drawing_TextBlobBuilderCreate();
    EXPECT_EQ(nullptr, Keels_Drawing_TextBlobBuilderAllocRunPos(nullptr, nullptr, INT32_MAX, nullptr));
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    EXPECT_EQ(nullptr, Keels_Drawing_TextBlobBuilderAllocRunPos(builder, nullptr, INT32_MAX, nullptr));
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    EXPECT_EQ(nullptr, Keels_Drawing_TextBlobBuilderAllocRunPos(builder, font, 0, nullptr));
    EXPECT_EQ(Keels_Drawing_ErrorCodeGet(), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_TextBlobBuilderDestroy(builder);
    Keels_Drawing_FontDestroy(font);
}

/*
 * @tc.name: NativeDrawingCanvasTest_ImageFilterCreateBlur041
 * @tc.desc: test for Creates an Keels_Drawing_ImageFilter object that blurs its input by the separate x and y sigmas.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingCanvasTest, NativeDrawingCanvasTest_ImageFilterCreateBlur041, TestSize.Level1)
{
    float sifmaX = 0.f;
    float sigmaY = 0.f;
    Keels_Drawing_ImageFilter* imagefilter = nullptr;
    imagefilter = Keels_Drawing_ImageFilterCreateBlur(sifmaX, sigmaY, KEELS_CLAMP, nullptr);
    EXPECT_NE(imagefilter, nullptr);
    Keels_Drawing_ImageFilterDestroy(imagefilter);
}

/*
 * @tc.name: NativeDrawingCanvasTest_ImageFilterCreateFromColorFilter042
 * @tc.desc: test for Creates an Keels_Drawing_ImageFilter object that applies the color filter to the input.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingCanvasTest, NativeDrawingCanvasTest_ImageFilterCreateFromColorFilter042, TestSize.Level1)
{
    float sifmaX = 0.f;
    float sigmaY = 0.f;
    Keels_Drawing_ImageFilter* imagefilter = nullptr;
    imagefilter = Keels_Drawing_ImageFilterCreateBlur(sifmaX, sigmaY, KEELS_CLAMP, nullptr);
    EXPECT_NE(imagefilter, nullptr);
    EXPECT_EQ(Keels_Drawing_BrushGetColor(brush_), 0xFFFF0000);
    Keels_Drawing_ColorFilter* colorFilter =
        Keels_Drawing_ColorFilterCreateBlendMode(0xFF0000FF, Keels_Drawing_BlendMode::KEELS_BLEND_MODE_SRC);
    EXPECT_NE(colorFilter, nullptr);
    Keels_Drawing_ColorFilter* colorFilterTmp = Keels_Drawing_ColorFilterCreateLinearToSrgbGamma();
    EXPECT_NE(colorFilterTmp, nullptr);
    Keels_Drawing_ImageFilter* imagefiltercreatefromc = nullptr;
    imagefiltercreatefromc = Keels_Drawing_ImageFilterCreateFromColorFilter(nullptr, nullptr);
    EXPECT_EQ(imagefiltercreatefromc, nullptr);
    imagefiltercreatefromc = Keels_Drawing_ImageFilterCreateFromColorFilter(colorFilterTmp, imagefilter);
    EXPECT_NE(imagefiltercreatefromc, nullptr);
    Keels_Drawing_ColorFilterDestroy(colorFilter);
    Keels_Drawing_ColorFilterDestroy(colorFilterTmp);
    Keels_Drawing_ImageFilterDestroy(imagefiltercreatefromc);
    Keels_Drawing_ImageFilterDestroy(imagefilter);
}

/*
 * @tc.name: NativeDrawingCanvasTest_ImageFilterDestroy043
 * @tc.desc: test for Destroys an Keels_Drawing_ImageFilter object and reclaims the memory occupied by the object.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingCanvasTest, NativeDrawingCanvasTest_ImageFilterDestroy043, TestSize.Level1)
{
    float sifmaX = 0.f;
    float sigmaY = 0.f;
    Keels_Drawing_ImageFilter* imagefilter = nullptr;
    imagefilter = Keels_Drawing_ImageFilterCreateBlur(sifmaX, sigmaY, KEELS_CLAMP, nullptr);
    EXPECT_NE(imagefilter, nullptr);
    Keels_Drawing_ImageFilterDestroy(nullptr);
    Keels_Drawing_ImageFilterDestroy(imagefilter);
}

/*
 * @tc.name: NativeDrawingCanvasTest_FilterSetImageFilter044
 * @tc.desc: test for Sets an Keels_Drawing_ImageFilter object for an Keels_Drawing_Filter object.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingCanvasTest, NativeDrawingCanvasTest_FilterSetImageFilter044, TestSize.Level1)
{
    float sifmaX = 0.f;
    float sigmaY = 0.f;
    Keels_Drawing_ImageFilter* imagefilter = Keels_Drawing_ImageFilterCreateBlur(sifmaX, sigmaY, KEELS_CLAMP, nullptr);
    EXPECT_NE(imagefilter, nullptr);
    Keels_Drawing_Filter* filter = Keels_Drawing_FilterCreate();
    Keels_Drawing_FilterSetImageFilter(nullptr, imagefilter);
    Keels_Drawing_FilterSetImageFilter(filter, nullptr);
    Keels_Drawing_FilterSetImageFilter(filter, imagefilter);
    Keels_Drawing_FilterDestroy(filter);
    Keels_Drawing_ImageFilterDestroy(imagefilter);
}

/*
 * @tc.name: NativeDrawingCanvasTest_CanvasDrawSingleCharacter045
 * @tc.desc: test for Keels_Drawing_CanvasDrawSingleCharacter.
 * @tc.type: FUNC
 * @tc.require: AR000GTO5R
 */
HWTEST_F(NativeDrawingCanvasTest, NativeDrawingCanvasTest_CanvasDrawSingleCharacter045, TestSize.Level1)
{
    const char* strOne = "a";
    const char* strTwo = "你好";
    Keels_Drawing_Font* font = Keels_Drawing_FontCreate();
    EXPECT_NE(font, nullptr);
    float x = 0.f;
    float y = 0.f;
    EXPECT_EQ(Keels_Drawing_CanvasDrawSingleCharacter(canvas_, strOne, font, x, y), KEELS_DRAWING_SUCCESS);
    EXPECT_EQ(Keels_Drawing_CanvasDrawSingleCharacter(canvas_, strTwo, font, x, y), KEELS_DRAWING_SUCCESS);
    EXPECT_EQ(
        Keels_Drawing_CanvasDrawSingleCharacter(nullptr, strOne, font, x, y), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    EXPECT_EQ(
        Keels_Drawing_CanvasDrawSingleCharacter(canvas_, nullptr, font, x, y), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    EXPECT_EQ(
        Keels_Drawing_CanvasDrawSingleCharacter(canvas_, strOne, nullptr, x, y), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    const char* strThree = "";
    EXPECT_EQ(
        Keels_Drawing_CanvasDrawSingleCharacter(canvas_, strThree, font, x, y), KEELS_DRAWING_ERROR_INVALID_PARAMETER);
    Keels_Drawing_FontDestroy(font);
}
} // namespace Drawing
} // namespace Rosen
} // namespace Keels

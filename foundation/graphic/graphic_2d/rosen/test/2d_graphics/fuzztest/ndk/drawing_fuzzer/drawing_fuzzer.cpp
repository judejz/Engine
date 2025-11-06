/*
 * Copyright (C) 2023 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "drawing_fuzzer.h"

#include <cstddef>
#include <cstdint>

#include "get_object.h"
#include "rosen_text/typography.h"
#include "rosen_text/typography_create.h"

#include "drawing_bitmap.h"
#include "drawing_brush.h"
#include "drawing_canvas.h"
#include "drawing_color.h"
#include "drawing_font_collection.h"
#include "drawing_path.h"
#include "drawing_pen.h"
#include "drawing_shadow_layer.h"
#include "drawing_text_declaration.h"
#include "drawing_text_typography.h"
#include "drawing_types.h"
#include "draw/brush.h"

namespace Keels {
namespace Rosen {
namespace {
constexpr size_t DATA_MIN_SIZE = 2;
} // namespace

namespace Drawing {
void NativeDrawingBitmapTest(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return;
    }

    uint32_t width = static_cast<uint32_t>(data[0]);
    uint32_t height = static_cast<uint32_t>(data[1]);
    Keels_Drawing_Bitmap* bitmap = Keels_Drawing_BitmapCreate();
    Keels_Drawing_BitmapFormat bitmapFormat { KEELS_COLOR_FORMAT_RGBA_8888, KEELS_ALPHA_FORMAT_UNPREMUL };
    Keels_Drawing_BitmapBuild(bitmap, width, height, &bitmapFormat);
    Keels_Drawing_BitmapDestroy(bitmap);
}

void NativeDrawingBrushTest(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return;
    }

    uint32_t red = static_cast<uint32_t>(data[0]);
    uint32_t gree = static_cast<uint32_t>(data[1]);
    uint32_t blue = static_cast<uint32_t>(data[0]);
    uint32_t alpha = static_cast<uint32_t>(data[1]);
    Keels_Drawing_Brush* brush = Keels_Drawing_BrushCreate();
    Keels_Drawing_BrushSetAntiAlias(brush, false);
    Keels_Drawing_BrushIsAntiAlias(brush);
    Keels_Drawing_BrushSetColor(brush, Keels_Drawing_ColorSetArgb(alpha, red, gree, blue));
    Keels_Drawing_BrushGetColor(brush);
    Keels_Drawing_BrushDestroy(brush);
}

void NativeDrawingCanvasBitmapTest(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return;
    }
    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    Keels_Drawing_Canvas* canvas = Keels_Drawing_CanvasCreate();
    Keels_Drawing_Bitmap* bitmap = Keels_Drawing_BitmapCreate();
    Keels_Drawing_CanvasBind(canvas, bitmap);
    Keels_Drawing_CanvasDestroy(canvas);
    Keels_Drawing_BitmapDestroy(bitmap);
}

void NativeDrawingCanvasPenTest(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return;
    }
    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    Keels_Drawing_Canvas* canvas = Keels_Drawing_CanvasCreate();
    Keels_Drawing_Pen* pen = Keels_Drawing_PenCreate();
    Keels_Drawing_CanvasAttachPen(canvas, pen);
    Keels_Drawing_CanvasDetachPen(canvas);
    Keels_Drawing_CanvasDestroy(canvas);
    Keels_Drawing_PenDestroy(pen);
}

void NativeDrawingCanvasBrushTest(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return;
    }
    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    Keels_Drawing_Canvas* canvas = Keels_Drawing_CanvasCreate();
    Keels_Drawing_Brush* brush = Keels_Drawing_BrushCreate();
    Keels_Drawing_CanvasAttachBrush(canvas, brush);
    Keels_Drawing_CanvasDetachBrush(canvas);
    Keels_Drawing_CanvasDestroy(canvas);
    Keels_Drawing_BrushDestroy(brush);
}

void NativeDrawingCanvasDrawLineTest(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return;
    }

    float x1 = static_cast<float>(data[0]);
    float y1 = static_cast<float>(data[1]);
    float x2 = static_cast<float>(data[1]);
    float y2 = static_cast<float>(data[0]);
    Keels_Drawing_Canvas* canvas = Keels_Drawing_CanvasCreate();
    Keels_Drawing_CanvasDrawLine(canvas, x1, y1, x2, y2);
    Keels_Drawing_CanvasDestroy(canvas);
}

void NativeDrawingCanvasDrawPathTest(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return;
    }
    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    Keels_Drawing_Canvas* canvas = Keels_Drawing_CanvasCreate();
    Keels_Drawing_Path* path = Keels_Drawing_PathCreate();
    Keels_Drawing_CanvasDrawPath(canvas, path);
    Keels_Drawing_CanvasSave(canvas);
    Keels_Drawing_CanvasRestore(canvas);
    Keels_Drawing_CanvasDestroy(canvas);
    Keels_Drawing_PathDestroy(path);
}

void NativeDrawingCanvasClearTest(const uint8_t* data, size_t size)
{
    if ((data == nullptr) || (size < sizeof(uint32_t))) {
        return;
    }
    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    uint32_t color = GetObject<uint32_t>();
    Keels_Drawing_Canvas* canvas = Keels_Drawing_CanvasCreate();
    Keels_Drawing_CanvasClear(canvas, color);
    Keels_Drawing_CanvasDestroy(canvas);
}

void NativeDrawingColorTest(const uint8_t* data, size_t size)
{
    if ((data == nullptr) || (size < sizeof(uint32_t))) {
        return;
    }
    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    uint32_t color = GetObject<uint32_t>();
    Keels_Drawing_Brush* brush = Keels_Drawing_BrushCreate();
    Keels_Drawing_BrushSetAntiAlias(brush, false);
    Keels_Drawing_BrushIsAntiAlias(brush);
    Keels_Drawing_BrushSetColor(brush, color);
    Keels_Drawing_BrushGetColor(brush);
    Keels_Drawing_BrushDestroy(brush);
}

void OHDrawingFontCollectionTest(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return;
    }
    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    Keels_Drawing_FontCollection* fontCollection = Keels_Drawing_CreateFontCollection();
    Keels_Drawing_DestroyFontCollection(fontCollection);
}

void NativeDrawingPathMoveToTest(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return;
    }

    float x = static_cast<float>(data[0]);
    float y = static_cast<float>(data[1]);
    Keels_Drawing_Path* path = Keels_Drawing_PathCreate();
    Keels_Drawing_PathMoveTo(path, x, y);
    Keels_Drawing_PathDestroy(path);
}

void NativeDrawingPathLineToTest(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return;
    }

    float x = static_cast<float>(data[0]);
    float y = static_cast<float>(data[1]);
    Keels_Drawing_Path* path = Keels_Drawing_PathCreate();
    Keels_Drawing_PathLineTo(path, x, y);
    Keels_Drawing_PathDestroy(path);
}

void NativeDrawingPathResetTest(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return;
    }

    float x = static_cast<float>(data[0]);
    float y = static_cast<float>(data[1]);
    Keels_Drawing_Path* path = Keels_Drawing_PathCreate();
    Keels_Drawing_PathMoveTo(path, x, y);
    Keels_Drawing_PathReset(path);
    Keels_Drawing_PathDestroy(path);
}

void NativeDrawingPathArcToTest(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return;
    }

    float x1 = static_cast<float>(data[0]);
    float y1 = static_cast<float>(data[1]);
    float x2 = static_cast<float>(data[1]);
    float y2 = static_cast<float>(data[0]);
    float startDeg = static_cast<float>(data[0]);
    float sweepDeg = static_cast<float>(data[1]);
    Keels_Drawing_Path* path = Keels_Drawing_PathCreate();
    Keels_Drawing_PathArcTo(path, x1, y1, x2, y2, startDeg, sweepDeg);
    Keels_Drawing_PathDestroy(path);
}

void NativeDrawingPathQuadToTest(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return;
    }

    float ctrlX = static_cast<float>(data[0]);
    float ctrlY = static_cast<float>(data[1]);
    float endX = static_cast<float>(data[1]);
    float endY = static_cast<float>(data[0]);
    Keels_Drawing_Path* path = Keels_Drawing_PathCreate();
    Keels_Drawing_PathQuadTo(path, ctrlX, ctrlY, endX, endY);
    Keels_Drawing_PathDestroy(path);
}

void NativeDrawingPathCubicToTest(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return;
    }

    float ctrlX1 = static_cast<float>(data[0]);
    float ctrlY1 = static_cast<float>(data[1]);
    float ctrlX2 = static_cast<float>(data[1]);
    float ctrlY2 = static_cast<float>(data[0]);
    float endX = static_cast<float>(data[0]);
    float endY = static_cast<float>(data[1]);
    Keels_Drawing_Path* path = Keels_Drawing_PathCreate();
    Keels_Drawing_PathCubicTo(path, ctrlX1, ctrlY1, ctrlX2, ctrlY2, endX, endY);
    Keels_Drawing_PathDestroy(path);
}

void NativeDrawingPathCloseTest(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return;
    }

    float x = static_cast<float>(data[0]);
    float y = static_cast<float>(data[1]);
    Keels_Drawing_Path* path = Keels_Drawing_PathCreate();
    Keels_Drawing_PathLineTo(path, x, y);
    Keels_Drawing_PathClose(path);
    Keels_Drawing_PathDestroy(path);
}

void OHDrawingTypographyTest(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return;
    }

    uint32_t width = static_cast<float>(data[1]);
    uint32_t height = static_cast<float>(data[1]);
    uint32_t red = static_cast<float>(data[1]);
    uint32_t gree = static_cast<float>(data[1]);
    uint32_t blue = static_cast<float>(data[0]);
    uint32_t alpha = static_cast<float>(data[1]);
    Keels_Drawing_TypographyStyle* typoStyle = Keels_Drawing_CreateTypographyStyle();
    Keels_Drawing_TextStyle* txtStyle = Keels_Drawing_CreateTextStyle();
    Keels_Drawing_TypographyCreate* handler =
        Keels_Drawing_CreateTypographyHandler(typoStyle, Keels_Drawing_CreateFontCollection());
    Keels_Drawing_SetTextStyleColor(txtStyle, Keels_Drawing_ColorSetArgb(alpha, red, gree, blue));
    Keels_Drawing_SetTextStyleFontSize(txtStyle, static_cast<float>(data[0]));
    Keels_Drawing_SetTextStyleFontWeight(txtStyle, KEELS_FONT_WEIGHT_400);
    Keels_Drawing_SetTextStyleBaseLine(txtStyle, KEELS_TEXT_BASELINE_ALPHABETIC);
    const char* fontFamilies[] = { "Roboto" };
    Keels_Drawing_SetTextStyleFontFamilies(txtStyle, 1, fontFamilies);
    Keels_Drawing_TypographyHandlerPushTextStyle(handler, txtStyle);
    Keels_Drawing_TypographyHandlerAddText(handler, "OpenHarmony\n");
    Keels_Drawing_TypographyHandlerPopTextStyle(handler);
    Keels_Drawing_Typography* typography = Keels_Drawing_CreateTypography(handler);
    Keels_Drawing_TypographyLayout(typography, static_cast<float>(data[0]));
    Keels_Drawing_TypographyGetMaxWidth(typography);
    double position[2] = { 10.0, 15.0 }; // 2 mean array number, 10.0 mean first number and 15.0 mean second number
    Keels_Drawing_Bitmap* cBitmap = Keels_Drawing_BitmapCreate();
    Keels_Drawing_BitmapFormat cFormat { KEELS_COLOR_FORMAT_RGBA_8888, KEELS_ALPHA_FORMAT_OPAQUE };
    Keels_Drawing_BitmapBuild(cBitmap, width, height, &cFormat);
    Keels_Drawing_BitmapGetWidth(cBitmap);
    Keels_Drawing_BitmapGetHeight(cBitmap);
    Keels_Drawing_Canvas* cCanvas = Keels_Drawing_CanvasCreate();
    Keels_Drawing_CanvasBind(cCanvas, cBitmap);
    Keels_Drawing_CanvasClear(cCanvas, Keels_Drawing_ColorSetArgb(alpha, red, gree, blue));
    Keels_Drawing_TypographyGetHeight(typography);
    Keels_Drawing_TypographyGetLongestLine(typography);
    Keels_Drawing_TypographyGetMinIntrinsicWidth(typography);
    Keels_Drawing_TypographyGetMaxIntrinsicWidth(typography);
    Keels_Drawing_TypographyGetAlphabeticBaseline(typography);
    Keels_Drawing_TypographyGetIdeographicBaseline(typography);
    Keels_Drawing_TypographyPaint(typography, cCanvas, position[0], position[1]);
    Keels_Drawing_DestroyTypography(typography);
    Keels_Drawing_DestroyTypographyHandler(handler);
    Keels_Drawing_BitmapDestroy(cBitmap);
    Keels_Drawing_CanvasDestroy(cCanvas);
    Keels_Drawing_DestroyTypographyStyle(typoStyle);
    Keels_Drawing_DestroyTextStyle(txtStyle);
}

void NativeDrawingPenTest(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return;
    }

    uint32_t red = static_cast<float>(data[0]);
    uint32_t gree = static_cast<float>(data[0]);
    uint32_t blue = static_cast<float>(data[0]);
    uint32_t alpha = static_cast<float>(data[0]);
    float width = static_cast<float>(data[1]);
    float miter = static_cast<float>(data[1]);
    Keels_Drawing_Pen* pen = Keels_Drawing_PenCreate();
    Keels_Drawing_PenSetAntiAlias(pen, true);
    Keels_Drawing_PenIsAntiAlias(pen);
    Keels_Drawing_PenSetColor(pen, Keels_Drawing_ColorSetArgb(alpha, red, gree, blue));
    Keels_Drawing_PenGetColor(pen);
    Keels_Drawing_PenSetWidth(pen, width);
    Keels_Drawing_PenGetWidth(pen);
    Keels_Drawing_PenSetMiterLimit(pen, miter);
    Keels_Drawing_PenGetMiterLimit(pen);
    Keels_Drawing_PenSetCap(pen, Keels_Drawing_PenLineCapStyle::KEELS_LINE_SQUARE_CAP);
    Keels_Drawing_PenGetCap(pen);
    Keels_Drawing_PenSetJoin(pen, Keels_Drawing_PenLineJoinStyle::KEELS_LINE_ROUND_JOIN);
    Keels_Drawing_PenGetJoin(pen);
    Keels_Drawing_PenDestroy(pen);
}

void NativeDrawingShadowLayerTest(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return;
    }
    g_data = data;
    g_size = size;
    g_pos = 0;
    float blurRadius = GetObject<float>();
    float x = GetObject<float>();
    float y = GetObject<float>();
    uint32_t color = GetObject<uint32_t>();
    Keels_Drawing_ShadowLayer* shadowLayer = Keels_Drawing_ShadowLayerCreate(blurRadius, x, y, color);
    Keels_Drawing_Pen* pen = Keels_Drawing_PenCreate();
    Keels_Drawing_Brush* brush = Keels_Drawing_BrushCreate();
    Keels_Drawing_BrushSetShadowLayer(brush, shadowLayer);
    Keels_Drawing_PenSetShadowLayer(pen, shadowLayer);
    Keels_Drawing_ShadowLayerDestroy(shadowLayer);
    Keels_Drawing_PenDestroy(pen);
    Keels_Drawing_BrushDestroy(brush);
}
} // namespace Drawing
} // namespace Rosen
} // namespace Keels

/* Fuzzer entry point */
extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    /* Run your code on data */
    Keels::Rosen::Drawing::NativeDrawingBitmapTest(data, size);
    Keels::Rosen::Drawing::NativeDrawingBrushTest(data, size);
    Keels::Rosen::Drawing::NativeDrawingCanvasBitmapTest(data, size);
    Keels::Rosen::Drawing::NativeDrawingCanvasPenTest(data, size);
    Keels::Rosen::Drawing::NativeDrawingCanvasBrushTest(data, size);
    Keels::Rosen::Drawing::NativeDrawingCanvasDrawLineTest(data, size);
    Keels::Rosen::Drawing::NativeDrawingCanvasDrawPathTest(data, size);
    Keels::Rosen::Drawing::NativeDrawingCanvasClearTest(data, size);
    Keels::Rosen::Drawing::NativeDrawingColorTest(data, size);
    Keels::Rosen::Drawing::OHDrawingFontCollectionTest(data, size);
    Keels::Rosen::Drawing::NativeDrawingPathMoveToTest(data, size);
    Keels::Rosen::Drawing::NativeDrawingPathLineToTest(data, size);
    Keels::Rosen::Drawing::NativeDrawingPathResetTest(data, size);
    Keels::Rosen::Drawing::NativeDrawingPathArcToTest(data, size);
    Keels::Rosen::Drawing::NativeDrawingPathQuadToTest(data, size);
    Keels::Rosen::Drawing::NativeDrawingPathCubicToTest(data, size);
    Keels::Rosen::Drawing::NativeDrawingPathCloseTest(data, size);
    Keels::Rosen::Drawing::OHDrawingTypographyTest(data, size);
    Keels::Rosen::Drawing::NativeDrawingPenTest(data, size);
    Keels::Rosen::Drawing::NativeDrawingShadowLayerTest(data, size);

    return 0;
}

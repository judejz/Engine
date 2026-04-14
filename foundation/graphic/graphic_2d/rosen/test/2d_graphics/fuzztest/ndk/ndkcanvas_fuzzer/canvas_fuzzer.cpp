/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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

#include "canvas_fuzzer.h"

#include <cstddef>
#include <cstdint>

#include "get_object.h"

#include "drawing_bitmap.h"
#include "drawing_brush.h"
#include "drawing_canvas.h"
#include "drawing_font.h"
#include "drawing_image.h"
#include "drawing_matrix.h"
#include "drawing_path.h"
#include "drawing_pen.h"
#include "drawing_pixel_map.h"
#include "drawing_point.h"
#include "drawing_rect.h"
#include "drawing_region.h"
#include "drawing_round_rect.h"
#include "drawing_sampling_options.h"
#include "drawing_types.h"
#include "drawing_text_blob.h"
#include "image/pixelmap_native.h"

constexpr uint32_t MAX_ARRAY_MAX = 5000;
constexpr uint32_t ENUM_RANGE_ONE = 1;
constexpr uint32_t ENUM_RANGE_TWO = 2;
constexpr uint32_t ENUM_RANGE_THREE = 3;
constexpr uint32_t ENUM_RANGE_FIVE = 5;
constexpr uint32_t ENUM_RANGE_TWENTY_EIGHT = 28;
constexpr uint32_t WIDTH_FACTOR = 4;
constexpr size_t DATA_MIN_SIZE = 2;

namespace Keels {
namespace Rosen {
namespace Drawing {
void CanvasFuzzTest009(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return;
    }
    g_data = data;
    g_size = size;
    g_pos = 0;

    Keels_Drawing_Canvas* canvas = Keels_Drawing_CanvasCreate();
    Keels_Drawing_Font* font = Keels_Drawing_FontCreate();
    Keels_Drawing_TextBlob* textBlob =
        Keels_Drawing_TextBlobCreateFromString("fuzztest", font, KEELS_TEXT_ENCODING_UTF8);

    Keels_Drawing_CanvasDrawTextBlob(canvas, textBlob, GetObject<float>(), GetObject<float>());
    Keels_Drawing_CanvasDrawTextBlob(nullptr, textBlob, GetObject<float>(), GetObject<float>());
    Keels_Drawing_CanvasDrawTextBlob(canvas, nullptr, GetObject<float>(), GetObject<float>());

    Keels_Drawing_CanvasDestroy(canvas);
    Keels_Drawing_FontDestroy(font);
    Keels_Drawing_TextBlobDestroy(textBlob);
}

void CanvasFuzzTest008(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return;
    }
    g_data = data;
    g_size = size;
    g_pos = 0;

    Keels_Drawing_Canvas* canvas = Keels_Drawing_CanvasCreate();
    Keels_Drawing_Point* point = Keels_Drawing_PointCreate(GetObject<float>(), GetObject<float>());
    uint32_t width = GetObject<uint32_t>() % MAX_ARRAY_MAX;
    uint32_t height = GetObject<uint32_t>() % MAX_ARRAY_MAX;
    uint32_t size_pix = width * height;
    uint32_t* pixels = new uint32_t[size_pix];
    for (uint32_t i = 0; i < size_pix; ++i) {
        pixels[i] = GetObject<uint32_t>();
    }
    Keels_Drawing_Image_Info imageInfo = { width, height, KEELS_COLOR_FORMAT_RGBA_8888, KEELS_ALPHA_FORMAT_UNPREMUL };
    Keels_Drawing_Bitmap* bitmap = Keels_Drawing_BitmapCreateFromPixels(&imageInfo, pixels, width * WIDTH_FACTOR);

    Keels_Drawing_CanvasBind(canvas, bitmap);
    Keels_Drawing_CanvasBind(nullptr, bitmap);
    Keels_Drawing_CanvasBind(canvas, nullptr);

    Keels_Drawing_CanvasReadPixelsToBitmap(canvas, bitmap, GetObject<int32_t>(), GetObject<int32_t>());
    Keels_Drawing_CanvasReadPixelsToBitmap(nullptr, bitmap, GetObject<int32_t>(), GetObject<int32_t>());

    Keels_Drawing_CanvasDrawBitmap(canvas, bitmap, GetObject<float>(), GetObject<float>());
    Keels_Drawing_CanvasDrawBitmap(nullptr, bitmap, GetObject<float>(), GetObject<float>());
    Keels_Drawing_CanvasDrawBitmap(canvas, nullptr, GetObject<float>(), GetObject<float>());

    Keels_Drawing_CanvasDrawCircle(canvas, point, GetObject<float>());
    Keels_Drawing_CanvasDrawCircle(nullptr, point, GetObject<float>());
    Keels_Drawing_CanvasDrawCircle(canvas, nullptr, GetObject<float>());
    Keels_Drawing_CanvasDrawCircle(canvas, point, -abs(GetObject<float>()));

    Keels_Drawing_CanvasDrawLine(
        canvas, GetObject<float>(), GetObject<float>(), GetObject<float>(), GetObject<float>());
    Keels_Drawing_CanvasDrawLine(
        nullptr, GetObject<float>(), GetObject<float>(), GetObject<float>(), GetObject<float>());

    Keels_Drawing_CanvasDestroy(canvas);
    Keels_Drawing_BitmapDestroy(bitmap);
    Keels_Drawing_PointDestroy(point);
    if (pixels != nullptr) {
        delete[] pixels;
        pixels = nullptr;
    }
}

void CanvasFuzzTest007(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return;
    }
    g_data = data;
    g_size = size;
    g_pos = 0;

    Keels_Drawing_Canvas* canvas = Keels_Drawing_CanvasCreate();

    Keels_Drawing_Rect* rect =
        Keels_Drawing_RectCreate(GetObject<float>(), GetObject<float>(), GetObject<float>(), GetObject<float>());
    Keels_Drawing_RoundRect* roundRect = Keels_Drawing_RoundRectCreate(rect, GetObject<float>(), GetObject<float>());
    uint32_t width = GetObject<uint32_t>() % MAX_ARRAY_MAX;
    uint32_t height = GetObject<uint32_t>() % MAX_ARRAY_MAX;
    uint32_t size_pix = width * height;
    uint32_t* pixels = new uint32_t[size_pix];
    for (uint32_t i = 0; i < size_pix; ++i) {
        pixels[i] = GetObject<uint32_t>();
    }
    Keels_Drawing_Image_Info imageInfo = { width, height, KEELS_COLOR_FORMAT_RGBA_8888, KEELS_ALPHA_FORMAT_UNPREMUL };
    Keels_Drawing_Bitmap* bitmap = Keels_Drawing_BitmapCreateFromPixels(&imageInfo, pixels, width * WIDTH_FACTOR);

    Keels_Drawing_CanvasDrawRoundRect(canvas, roundRect);
    Keels_Drawing_CanvasDrawRoundRect(nullptr, roundRect);
    Keels_Drawing_CanvasDrawRoundRect(canvas, nullptr);

    Keels_Drawing_CanvasClipRoundRect(canvas, roundRect,
        static_cast<Keels_Drawing_CanvasClipOp>(GetObject<uint32_t>() % ENUM_RANGE_ONE), GetObject<bool>());
    Keels_Drawing_CanvasClipRoundRect(nullptr, roundRect,
        static_cast<Keels_Drawing_CanvasClipOp>(GetObject<uint32_t>() % ENUM_RANGE_ONE), GetObject<bool>());
    Keels_Drawing_CanvasClipRoundRect(canvas, nullptr,
        static_cast<Keels_Drawing_CanvasClipOp>(GetObject<uint32_t>() % ENUM_RANGE_ONE), GetObject<bool>());

    Keels_Drawing_CanvasDestroy(canvas);
    Keels_Drawing_BitmapDestroy(bitmap);
    Keels_Drawing_RoundRectDestroy(roundRect);
    Keels_Drawing_RectDestroy(rect);
    if (pixels != nullptr) {
        delete[] pixels;
        pixels = nullptr;
    }
}

void CanvasFuzzTest006(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return;
    }
    g_data = data;
    g_size = size;
    g_pos = 0;

    Keels_Drawing_Canvas* canvas = Keels_Drawing_CanvasCreate();
    Keels_Drawing_Rect* rect =
        Keels_Drawing_RectCreate(GetObject<float>(), GetObject<float>(), GetObject<float>(), GetObject<float>());
    Keels_Drawing_Rect* rect2 =
        Keels_Drawing_RectCreate(GetObject<float>(), GetObject<float>(), GetObject<float>(), GetObject<float>());
    Keels_Drawing_SamplingOptions* samplingOptions = Keels_Drawing_SamplingOptionsCreate(
        static_cast<Keels_Drawing_FilterMode>(GetObject<uint32_t>() % ENUM_RANGE_ONE),
        static_cast<Keels_Drawing_MipmapMode>(GetObject<uint32_t>() % ENUM_RANGE_TWO));
    uint32_t width = GetObject<uint32_t>() % MAX_ARRAY_MAX;
    uint32_t height = GetObject<uint32_t>() % MAX_ARRAY_MAX;
    uint32_t size_pix = width * height;
    uint32_t* pixels = new uint32_t[size_pix];
    for (uint32_t i = 0; i < size_pix; ++i) {
        pixels[i] = GetObject<uint32_t>();
    }
    Keels_Drawing_Image_Info imageInfo = { width, height, KEELS_COLOR_FORMAT_RGBA_8888, KEELS_ALPHA_FORMAT_UNPREMUL };
    Keels_Drawing_Bitmap* bitmap = Keels_Drawing_BitmapCreateFromPixels(&imageInfo, pixels, width * WIDTH_FACTOR);

    Keels_Drawing_BitmapFormat cFormat { static_cast<Keels_Drawing_ColorFormat>(
                                             GetObject<uint32_t>() % ENUM_RANGE_FIVE),
        static_cast<Keels_Drawing_AlphaFormat>(GetObject<uint32_t>() % ENUM_RANGE_THREE) };
    Keels_Drawing_BitmapBuild(bitmap, width, height, &cFormat);
    void* dstPixels = Keels_Drawing_BitmapGetPixels(bitmap);
    if (width != 0 && height != 0) {
        Keels_Drawing_CanvasReadPixels(canvas, &imageInfo, dstPixels, width * WIDTH_FACTOR,
            GetObject<int32_t>() % width, GetObject<int32_t>() % height);
        Keels_Drawing_CanvasReadPixels(nullptr, &imageInfo, dstPixels, width * WIDTH_FACTOR,
            GetObject<int32_t>() % width, GetObject<int32_t>() % height);
    }

    Keels_Drawing_CanvasDrawBitmapRect(canvas, bitmap, rect, rect2, samplingOptions);
    Keels_Drawing_CanvasDrawBitmapRect(nullptr, bitmap, rect, rect2, samplingOptions);
    Keels_Drawing_CanvasDrawBitmapRect(canvas, nullptr, rect, rect2, samplingOptions);
    Keels_Drawing_CanvasDrawBitmapRect(canvas, bitmap, nullptr, rect2, samplingOptions);

    Keels_Drawing_CanvasDestroy(canvas);
    Keels_Drawing_RectDestroy(rect);
    Keels_Drawing_RectDestroy(rect2);
    Keels_Drawing_SamplingOptionsDestroy(samplingOptions);
    Keels_Drawing_BitmapDestroy(bitmap);
    if (pixels != nullptr) {
        delete[] pixels;
        pixels = nullptr;
    }
}

void CanvasFuzzTest005(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return;
    }
    g_data = data;
    g_size = size;
    g_pos = 0;

    Keels_Drawing_Canvas* canvas = Keels_Drawing_CanvasCreate();
    Keels_Drawing_Image* image = Keels_Drawing_ImageCreate();
    Keels_Drawing_Rect* rect =
        Keels_Drawing_RectCreate(GetObject<float>(), GetObject<float>(), GetObject<float>(), GetObject<float>());
    Keels_Drawing_Rect* rect2 =
        Keels_Drawing_RectCreate(GetObject<float>(), GetObject<float>(), GetObject<float>(), GetObject<float>());
    Keels_Drawing_SamplingOptions* samplingOptions = Keels_Drawing_SamplingOptionsCreate(
        static_cast<Keels_Drawing_FilterMode>(GetObject<uint32_t>() % ENUM_RANGE_ONE),
        static_cast<Keels_Drawing_MipmapMode>(GetObject<uint32_t>() % ENUM_RANGE_TWO));

    Keels_Drawing_CanvasDrawOval(canvas, rect);
    Keels_Drawing_CanvasDrawOval(nullptr, rect);
    Keels_Drawing_CanvasDrawOval(canvas, nullptr);

    Keels_Drawing_CanvasDrawArc(canvas, rect, GetObject<float>(), GetObject<float>());
    Keels_Drawing_CanvasDrawArc(nullptr, rect, GetObject<float>(), GetObject<float>());
    Keels_Drawing_CanvasDrawArc(canvas, nullptr, GetObject<float>(), GetObject<float>());

    Keels_Drawing_CanvasDrawImageRectWithSrc(canvas, image, rect, rect2, samplingOptions,
        static_cast<Keels_Drawing_SrcRectConstraint>(GetObject<uint32_t>() % ENUM_RANGE_ONE));
    Keels_Drawing_CanvasDrawImageRectWithSrc(nullptr, image, rect, rect2, samplingOptions,
        static_cast<Keels_Drawing_SrcRectConstraint>(GetObject<uint32_t>() % ENUM_RANGE_ONE));

    Keels_Drawing_CanvasDrawImageRect(canvas, image, rect, samplingOptions);
    Keels_Drawing_CanvasDrawImageRect(nullptr, image, rect, samplingOptions);

    Keels_Drawing_CanvasClipRect(canvas, rect,
        static_cast<Keels_Drawing_CanvasClipOp>(GetObject<uint32_t>() % ENUM_RANGE_ONE), GetObject<bool>());
    Keels_Drawing_CanvasClipRect(nullptr, rect,
        static_cast<Keels_Drawing_CanvasClipOp>(GetObject<uint32_t>() % ENUM_RANGE_ONE), GetObject<bool>());
    Keels_Drawing_CanvasClipRect(canvas, nullptr,
        static_cast<Keels_Drawing_CanvasClipOp>(GetObject<uint32_t>() % ENUM_RANGE_ONE), GetObject<bool>());

    Keels_Drawing_CanvasDestroy(canvas);
    Keels_Drawing_RectDestroy(rect);
    Keels_Drawing_ImageDestroy(image);
    Keels_Drawing_RectDestroy(rect2);
    Keels_Drawing_SamplingOptionsDestroy(samplingOptions);
}

void CanvasFuzzTest004(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return;
    }
    g_data = data;
    g_size = size;
    g_pos = 0;

    Keels_Drawing_Canvas* canvas = Keels_Drawing_CanvasCreate();
    Keels_Drawing_Brush* brush = Keels_Drawing_BrushCreate();
    Keels_Drawing_Rect* rect =
        Keels_Drawing_RectCreate(GetObject<float>(), GetObject<float>(), GetObject<float>(), GetObject<float>());

    Keels_Drawing_CanvasRotate(canvas, GetObject<float>(), GetObject<float>(), GetObject<float>());
    Keels_Drawing_CanvasRotate(nullptr, GetObject<float>(), GetObject<float>(), GetObject<float>());

    Keels_Drawing_CanvasTranslate(canvas, GetObject<float>(), GetObject<float>());
    Keels_Drawing_CanvasTranslate(nullptr, GetObject<float>(), GetObject<float>());

    Keels_Drawing_CanvasScale(canvas, GetObject<float>(), GetObject<float>());
    Keels_Drawing_CanvasScale(nullptr, GetObject<float>(), GetObject<float>());

    Keels_Drawing_CanvasSkew(canvas, GetObject<float>(), GetObject<float>());
    Keels_Drawing_CanvasSkew(nullptr, GetObject<float>(), GetObject<float>());

    Keels_Drawing_CanvasRestoreToCount(canvas, GetObject<uint32_t>());
    Keels_Drawing_CanvasRestoreToCount(nullptr, GetObject<uint32_t>());

    Keels_Drawing_CanvasAttachBrush(canvas, brush);
    Keels_Drawing_CanvasAttachBrush(nullptr, brush);
    Keels_Drawing_CanvasAttachBrush(canvas, nullptr);

    Keels_Drawing_CanvasSaveLayer(canvas, rect, brush);
    Keels_Drawing_CanvasSaveLayer(nullptr, rect, brush);

    Keels_Drawing_CanvasDrawBackground(canvas, brush);
    Keels_Drawing_CanvasDrawBackground(nullptr, brush);
    Keels_Drawing_CanvasDrawBackground(canvas, nullptr);

    Keels_Drawing_CanvasGetLocalClipBounds(canvas, rect);
    Keels_Drawing_CanvasGetLocalClipBounds(nullptr, rect);
    Keels_Drawing_CanvasGetLocalClipBounds(canvas, nullptr);

    Keels_Drawing_CanvasDrawRect(canvas, rect);
    Keels_Drawing_CanvasDrawRect(nullptr, rect);
    Keels_Drawing_CanvasDrawRect(canvas, nullptr);

    Keels_Drawing_BrushDestroy(brush);
    Keels_Drawing_CanvasDestroy(canvas);
    Keels_Drawing_RectDestroy(rect);
}

void CanvasFuzzTest003(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return;
    }
    g_data = data;
    g_size = size;
    g_pos = 0;

    Keels_Drawing_Canvas* canvas = Keels_Drawing_CanvasCreate();
    Keels_Drawing_Region* region = Keels_Drawing_RegionCreate();

    Keels_Drawing_CanvasDrawRegion(canvas, region);
    Keels_Drawing_CanvasDrawRegion(nullptr, region);
    Keels_Drawing_CanvasDrawRegion(canvas, nullptr);

    uint32_t vertexCount = GetObject<uint32_t>() % MAX_ARRAY_MAX;
    Keels_Drawing_Point2D* pts = new Keels_Drawing_Point2D[vertexCount];
    for (size_t i = 0; i < vertexCount; i++) {
        pts[i] = { GetObject<float>(), GetObject<float>() };
    }
    Keels_Drawing_Point2D* texs = new Keels_Drawing_Point2D[vertexCount];
    for (size_t i = 0; i < vertexCount; i++) {
        texs[i] = { GetObject<float>(), GetObject<float>() };
    }
    uint32_t* colors = new uint32_t[vertexCount];
    for (size_t i = 0; i < vertexCount; i++) {
        colors[i] = GetObject<uint32_t>();
    }
    uint32_t indexCount = GetObject<uint32_t>() % MAX_ARRAY_MAX;
    uint16_t* indices = new uint16_t[indexCount];
    for (size_t i = 0; i < indexCount; i++) {
        indices[i] = GetObject<uint16_t>();
    }
    Keels_Drawing_CanvasDrawVertices(canvas,
        static_cast<Keels_Drawing_VertexMode>(GetObject<uint32_t>() % ENUM_RANGE_TWO), vertexCount, pts, texs, colors,
        indexCount, indices, static_cast<Keels_Drawing_BlendMode>(GetObject<uint32_t>() % ENUM_RANGE_TWENTY_EIGHT));
    Keels_Drawing_CanvasDrawVertices(canvas,
        static_cast<Keels_Drawing_VertexMode>(GetObject<uint32_t>() % ENUM_RANGE_TWO), vertexCount, pts, texs, nullptr,
        indexCount, indices, static_cast<Keels_Drawing_BlendMode>(GetObject<uint32_t>() % ENUM_RANGE_TWENTY_EIGHT));
    Keels_Drawing_CanvasDrawVertices(nullptr,
        static_cast<Keels_Drawing_VertexMode>(GetObject<uint32_t>() % ENUM_RANGE_TWO), vertexCount, pts, texs, colors,
        indexCount, indices, static_cast<Keels_Drawing_BlendMode>(GetObject<uint32_t>() % ENUM_RANGE_TWENTY_EIGHT));
    if (pts != nullptr || texs != nullptr || colors != nullptr || indices != nullptr) {
        delete[] pts, delete[] texs, delete[] colors, delete[] indices;
        pts = nullptr, texs = nullptr, colors = nullptr, indices = nullptr;
    }

    Keels_Drawing_RegionDestroy(region);
    Keels_Drawing_CanvasDestroy(canvas);
}

void CanvasFuzzTest002(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return;
    }
    g_data = data;
    g_size = size;
    g_pos = 0;

    Keels_Drawing_Canvas* canvas = Keels_Drawing_CanvasCreate();
    Keels_Drawing_Pen* pen = Keels_Drawing_PenCreate();
    Keels_Drawing_Matrix* matrix = Keels_Drawing_MatrixCreate();
    Keels_Drawing_Path* path = Keels_Drawing_PathCreate();

    Keels_Drawing_CanvasAttachPen(canvas, pen);
    Keels_Drawing_CanvasAttachPen(nullptr, pen);
    Keels_Drawing_CanvasAttachPen(canvas, nullptr);

    Keels_Drawing_CanvasGetTotalMatrix(canvas, matrix);
    Keels_Drawing_CanvasGetTotalMatrix(nullptr, matrix);

    Keels_Drawing_CanvasConcatMatrix(canvas, matrix);
    Keels_Drawing_CanvasConcatMatrix(nullptr, matrix);

    Keels_Drawing_CanvasSetMatrix(canvas, matrix);
    Keels_Drawing_CanvasSetMatrix(nullptr, matrix);

    Keels_Drawing_CanvasDrawPath(canvas, path);
    Keels_Drawing_CanvasDrawPath(nullptr, path);
    Keels_Drawing_CanvasDrawPath(canvas, nullptr);

    Keels_Drawing_CanvasClipPath(canvas, path,
        static_cast<Keels_Drawing_CanvasClipOp>(GetObject<uint32_t>() % ENUM_RANGE_ONE), GetObject<bool>());
    Keels_Drawing_CanvasClipPath(nullptr, path,
        static_cast<Keels_Drawing_CanvasClipOp>(GetObject<uint32_t>() % ENUM_RANGE_ONE), GetObject<bool>());
    Keels_Drawing_CanvasClipPath(canvas, nullptr,
        static_cast<Keels_Drawing_CanvasClipOp>(GetObject<uint32_t>() % ENUM_RANGE_ONE), GetObject<bool>());

    Keels_Drawing_Point3D planeParams = { GetObject<float>(), GetObject<float>(), GetObject<float>() };
    Keels_Drawing_Point3D devLightPos = { GetObject<float>(), GetObject<float>(), GetObject<float>() };
    Keels_Drawing_CanvasDrawShadow(canvas, path, planeParams, devLightPos, GetObject<float>(), GetObject<uint32_t>(),
        GetObject<uint32_t>(), static_cast<Keels_Drawing_CanvasShadowFlags>(GetObject<uint32_t>() % ENUM_RANGE_THREE));
    Keels_Drawing_CanvasDrawShadow(nullptr, path, planeParams, devLightPos, GetObject<float>(), GetObject<uint32_t>(),
        GetObject<uint32_t>(), static_cast<Keels_Drawing_CanvasShadowFlags>(GetObject<uint32_t>() % ENUM_RANGE_THREE));
    Keels_Drawing_CanvasDrawShadow(canvas, path, planeParams, devLightPos, GetObject<float>(), GetObject<uint32_t>(),
        GetObject<uint32_t>(), static_cast<Keels_Drawing_CanvasShadowFlags>(GetObject<uint32_t>()));

    Keels_Drawing_CanvasDestroy(canvas);
    Keels_Drawing_PenDestroy(pen);
    Keels_Drawing_MatrixDestroy(matrix);
    Keels_Drawing_PathDestroy(path);
}

void CanvasFuzzTest001(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return;
    }
    g_data = data;
    g_size = size;
    g_pos = 0;

    Keels_Drawing_Canvas* canvas = Keels_Drawing_CanvasCreate();

    Keels_Drawing_CanvasDetachPen(canvas);
    Keels_Drawing_CanvasDetachPen(nullptr);

    Keels_Drawing_CanvasDetachBrush(canvas);
    Keels_Drawing_CanvasDetachBrush(nullptr);

    Keels_Drawing_CanvasSave(canvas);
    Keels_Drawing_CanvasSave(nullptr);

    Keels_Drawing_CanvasRestore(canvas);
    Keels_Drawing_CanvasRestore(nullptr);

    Keels_Drawing_CanvasGetSaveCount(canvas);
    Keels_Drawing_CanvasGetSaveCount(nullptr);

    Keels_Drawing_CanvasGetWidth(canvas);
    Keels_Drawing_CanvasGetWidth(nullptr);

    Keels_Drawing_CanvasGetHeight(canvas);
    Keels_Drawing_CanvasGetHeight(nullptr);

    Keels_Drawing_CanvasResetMatrix(canvas);
    Keels_Drawing_CanvasResetMatrix(nullptr);

    Keels_Drawing_CanvasClear(canvas, GetObject<uint32_t>());
    Keels_Drawing_CanvasClear(nullptr, GetObject<uint32_t>());

    uint32_t count = GetObject<uint32_t>() % MAX_ARRAY_MAX;
    Keels_Drawing_Point2D* pts = new Keels_Drawing_Point2D[count];
    for (size_t i = 0; i < count; i++) {
        pts[i] = { GetObject<float>(), GetObject<float>() };
    }
    Keels_Drawing_CanvasDrawPoints(
        canvas, static_cast<Keels_Drawing_PointMode>(GetObject<uint32_t>() % ENUM_RANGE_TWO), count, pts);
    Keels_Drawing_CanvasDrawPoints(
        nullptr, static_cast<Keels_Drawing_PointMode>(GetObject<uint32_t>() % ENUM_RANGE_TWO), count, pts);
    Keels_Drawing_CanvasDrawPoints(
        canvas, static_cast<Keels_Drawing_PointMode>(GetObject<uint32_t>() % ENUM_RANGE_TWO), count, nullptr);
    if (pts != nullptr) {
        delete[] pts;
        pts = nullptr;
    }

    Keels_Drawing_CanvasDestroy(canvas);
}

void CanvasFuzzTest010(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return;
    }
    g_data = data;
    g_size = size;
    g_pos = 0;

    Keels_Drawing_Canvas* canvas = Keels_Drawing_CanvasCreate();

    OH_Pixelmap_InitializationOptions* options = nullptr;
    Keels_PixelmapNative* pixelMap = nullptr;
    size_t width = GetObject<size_t>() % MAX_ARRAY_MAX;
    size_t height = GetObject<size_t>() % MAX_ARRAY_MAX;
    Keels_PixelmapInitializationOptions_Create(&options);
    Keels_PixelmapInitializationOptions_SetWidth(options, width);
    Keels_PixelmapInitializationOptions_SetHeight(options, height);
    Keels_PixelmapInitializationOptions_SetPixelFormat(options, WIDTH_FACTOR);
    Keels_PixelmapInitializationOptions_SetAlphaType(options, ENUM_RANGE_TWO);
    size_t dataLength = width * height * WIDTH_FACTOR;
    uint8_t* colorData = new uint8_t[dataLength];
    for (size_t i = 0; i < width * height; i++) {
        colorData[i] = GetObject<uint8_t>();
    }

    Keels_PixelmapNative_CreatePixelmap(colorData, dataLength, options, &pixelMap);
    Keels_Drawing_PixelMap* drPixelMap = Keels_Drawing_PixelMapGetFromOhPixelMapNative(pixelMap);
    Keels_Drawing_Rect* srcRect =
        Keels_Drawing_RectCreate(GetObject<float>(), GetObject<float>(), GetObject<float>(), GetObject<float>());
    Keels_Drawing_Rect* dstRect =
        Keels_Drawing_RectCreate(GetObject<float>(), GetObject<float>(), GetObject<float>(), GetObject<float>());
    Keels_Drawing_SamplingOptions* samplingOptions = Keels_Drawing_SamplingOptionsCreate(
        static_cast<Keels_Drawing_FilterMode>(GetObject<uint32_t>() % ENUM_RANGE_TWO),
        static_cast<Keels_Drawing_MipmapMode>(GetObject<uint32_t>() % ENUM_RANGE_THREE));
    Keels_Drawing_CanvasDrawPixelMapRect(canvas, drPixelMap, srcRect, dstRect, samplingOptions);
    Keels_Drawing_CanvasDrawPixelMapRect(canvas, drPixelMap, srcRect, dstRect, nullptr);
    Keels_Drawing_CanvasDrawPixelMapRect(canvas, drPixelMap, srcRect, nullptr, nullptr);
    Keels_Drawing_CanvasDrawPixelMapRect(canvas, drPixelMap, nullptr, nullptr, nullptr);
    Keels_Drawing_CanvasDrawPixelMapRect(canvas, nullptr, nullptr, nullptr, nullptr);
    Keels_Drawing_CanvasDrawPixelMapRect(nullptr, nullptr, nullptr, nullptr, nullptr);
    Keels_Drawing_PixelMapDissolve(drPixelMap);
    Keels_PixelmapNative_Release(pixelMap);
    Keels_PixelmapInitializationOptions_Release(options);
    Keels_Drawing_RectDestroy(srcRect);
    Keels_Drawing_RectDestroy(dstRect);
    Keels_Drawing_SamplingOptionsDestroy(samplingOptions);

    if (colorData != nullptr) {
        delete[] colorData;
        colorData = nullptr;
    }

    Keels_Drawing_CanvasDestroy(canvas);
}
} // namespace Drawing
} // namespace Rosen
} // namespace Keels

/* Fuzzer entry point */
extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    /* Run your code on data */
    Keels::Rosen::Drawing::CanvasFuzzTest001(data, size);
    Keels::Rosen::Drawing::CanvasFuzzTest002(data, size);
    Keels::Rosen::Drawing::CanvasFuzzTest003(data, size);
    Keels::Rosen::Drawing::CanvasFuzzTest004(data, size);
    Keels::Rosen::Drawing::CanvasFuzzTest005(data, size);
    Keels::Rosen::Drawing::CanvasFuzzTest006(data, size);
    Keels::Rosen::Drawing::CanvasFuzzTest007(data, size);
    Keels::Rosen::Drawing::CanvasFuzzTest008(data, size);
    Keels::Rosen::Drawing::CanvasFuzzTest009(data, size);
    Keels::Rosen::Drawing::CanvasFuzzTest010(data, size);
    return 0;
}

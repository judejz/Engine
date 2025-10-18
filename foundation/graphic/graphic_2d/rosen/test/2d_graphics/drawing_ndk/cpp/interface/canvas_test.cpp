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

#include "canvas_test.h"

#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <multimedia/image_framework/image_pixel_map_mdk.h>
#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_filter.h>
#include <native_drawing/drawing_font.h>
#include <native_drawing/drawing_image.h>
#include <native_drawing/drawing_matrix.h>
#include <native_drawing/drawing_path.h>
#include <native_drawing/drawing_path_effect.h>
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_point.h>
#include <native_drawing/drawing_rect.h>
#include <native_drawing/drawing_region.h>
#include <native_drawing/drawing_round_rect.h>
#include <native_drawing/drawing_sampling_options.h>
#include <native_drawing/drawing_shader_effect.h>
#include <native_drawing/drawing_text_blob.h>

#include "test_common.h"

#include "common/log_common.h"

void CanvasDrawRect::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    // 保证性能测试稳定性: 绘制100，100的矩形
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(0, 0, 100, 100); // 0, 0, 100, 100 创建矩形
    for (int i = 0; i < testCount_; i++) {
        Keels_Drawing_CanvasDrawRect(canvas, rect);
    }
    Keels_Drawing_RectDestroy(rect);
}

void CanvasDrawBitmapRect::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    Keels_Drawing_Bitmap* bm = Keels_Drawing_BitmapCreate();
    Keels_Drawing_BitmapFormat cFormat { KEELS_COLOR_FORMAT_BGRA_8888, KEELS_ALPHA_FORMAT_OPAQUE };
    Keels_Drawing_BitmapBuild(bm, 256, 256, &cFormat); // 256, 256 宽高
    Keels_Drawing_Canvas* bitmapCanvas = Keels_Drawing_CanvasCreate();
    Keels_Drawing_CanvasBind(bitmapCanvas, bm);
    Keels_Drawing_CanvasClear(bitmapCanvas, Keels_Drawing_ColorSetArgb(0xff, 0x00, 0xff, 0x00));

    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(0, 0, 256, 256);    // 0, 0, 256, 256 创建矩形
    Keels_Drawing_Rect* dst = Keels_Drawing_RectCreate(100, 100, 256, 256); // 指定区域
    Keels_Drawing_SamplingOptions* sampling = Keels_Drawing_SamplingOptionsCreate(
        Keels_Drawing_FilterMode::KEELS_FILTER_MODE_LINEAR, Keels_Drawing_MipmapMode::KEELS_MIPMAP_MODE_NEAREST);
    for (int i = 0; i < testCount_; i++) {
        // 绘制指定区域的纯色bitmap
        Keels_Drawing_CanvasDrawBitmapRect(canvas, bm, rect, dst, sampling);
    }
    Keels_Drawing_SamplingOptionsDestroy(sampling);
    Keels_Drawing_BitmapDestroy(bm);
    Keels_Drawing_RectDestroy(dst);
    Keels_Drawing_RectDestroy(rect);
    Keels_Drawing_CanvasDestroy(bitmapCanvas);
}

void CanvasDrawCircle::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    Keels_Drawing_Point* point = Keels_Drawing_PointCreate(200, 200);
    for (int i = 0; i < testCount_; i++) {
        // 保证性能测试稳定性: 绘制圆心（200, 200）半径100的圆
        Keels_Drawing_CanvasDrawCircle(canvas, point, 100);
    }
    Keels_Drawing_PointDestroy(point);
}

void CanvasDrawOval::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(0, 0, 100, 100); // 0, 0, 100, 100 创建矩形
    for (int i = 0; i < testCount_; i++) {
        Keels_Drawing_CanvasDrawOval(canvas, rect);
    }
    Keels_Drawing_RectDestroy(rect);
}

void CanvasDrawArc::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(0, 0, 100, 100); // 0, 0, 100, 100 创建矩形
    for (int i = 0; i < testCount_; i++) {
        Keels_Drawing_CanvasDrawArc(canvas, rect, 0.f, 180.f);
    }
    Keels_Drawing_RectDestroy(rect);
}

void CanvasDrawRoundRect::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(0, 0, 100, 100); // 0, 0, 100, 100 创建矩形
    Keels_Drawing_RoundRect* roundRect = Keels_Drawing_RoundRectCreate(rect, 20, 20);
    for (int i = 0; i < testCount_; i++) {
        Keels_Drawing_CanvasDrawRoundRect(canvas, roundRect);
    }
    Keels_Drawing_RectDestroy(rect);
}

void CanvasDrawTextBlob::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    std::string text = "textblob";
    int len = text.length();
    Keels_Drawing_Font* font = Keels_Drawing_FontCreate();
    Keels_Drawing_TextBlob* blob = Keels_Drawing_TextBlobCreateFromText(text.c_str(), len, font, KEELS_TEXT_ENCODING_UTF8);
    for (int i = 0; i < testCount_; i++) {
        Keels_Drawing_CanvasDrawTextBlob(canvas, blob, 0, 0);
    }
    Keels_Drawing_TextBlobDestroy(blob);
}

void CanvasClipRect::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(0, 0, 100, 100); // 0, 0, 100, 100 创建矩形
    Keels_Drawing_CanvasDrawRect(canvas, rect);
    for (int i = 0; i < testCount_; i++) {
        Keels_Drawing_CanvasClipRect(canvas, rect, Keels_Drawing_CanvasClipOp::KEELS_DIFFERENCE, true);
    }
    Keels_Drawing_RectDestroy(rect);
}

void CanvasClipRoundRect::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(0, 0, 100, 100); // 0, 0, 100, 100 创建矩形
    Keels_Drawing_RoundRect* roundRect = Keels_Drawing_RoundRectCreate(rect, 20, 20);
    Keels_Drawing_CanvasDrawRoundRect(canvas, roundRect);
    for (int i = 0; i < testCount_; i++) {
        Keels_Drawing_CanvasClipRoundRect(canvas, roundRect, Keels_Drawing_CanvasClipOp::KEELS_DIFFERENCE, true);
    }
    Keels_Drawing_RectDestroy(rect);
}

void CanvasRotate::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(0, 0, 100, 100); // 0, 0, 100, 100 创建矩形
    for (int i = 0; i < testCount_; i++) {
        Keels_Drawing_CanvasRotate(canvas, 120, 50, 50); // 120, 50, 50 旋转平移角度
    }
    Keels_Drawing_CanvasDrawRect(canvas, rect);
    Keels_Drawing_RectDestroy(rect);
}

void CanvasTranslate::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(0, 0, 100, 100); // 0, 0, 100, 100 创建矩形
    for (int i = 0; i < testCount_; i++) {
        Keels_Drawing_CanvasTranslate(canvas, 100, 100); // 100, 100 平移
    }
    Keels_Drawing_CanvasDrawRect(canvas, rect);
    Keels_Drawing_RectDestroy(rect);
}

void CanvasScale::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(0, 0, 100, 100); // 0, 0, 100, 100 创建矩形
    for (int i = 0; i < testCount_; i++) {
        Keels_Drawing_CanvasScale(canvas, 2, 2); // 2, 2 缩放比例
    }
    Keels_Drawing_CanvasDrawRect(canvas, rect);
    Keels_Drawing_RectDestroy(rect);
}

void CanvasConcatMatrix::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(0, 0, 100, 100);            // 0, 0, 100, 100 创建矩形
    Keels_Drawing_Matrix* matrix = Keels_Drawing_MatrixCreateTranslation(100, 100); // 100, 100 平移
    for (int i = 0; i < testCount_; i++) {
        Keels_Drawing_CanvasConcatMatrix(canvas, matrix);
    }
    Keels_Drawing_CanvasDrawRect(canvas, rect);
    Keels_Drawing_MatrixDestroy(matrix);
    Keels_Drawing_RectDestroy(rect);
}

void CanvasClear::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    uint32_t color = 0xFF0000FF;
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(0, 0, 100, 100); // 0, 0, 100, 100 创建矩形
    for (int i = 0; i < testCount_; i++) {
        Keels_Drawing_CanvasClear(canvas, color);
    }
    Keels_Drawing_CanvasDrawRect(canvas, rect);
    Keels_Drawing_RectDestroy(rect);
}

void CanvasSetMatrix::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    Keels_Drawing_Matrix* matRix = Keels_Drawing_MatrixCreateRotation(45, 100, 100); // 45 矩阵旋转角度，100,100 矩阵偏移量
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(0, 0, 100, 100);             // 0, 0, 100, 100 创建矩形
    for (int i = 0; i < testCount_; i++) {
        Keels_Drawing_CanvasSetMatrix(canvas, matRix);
    }
    Keels_Drawing_CanvasDrawRect(canvas, rect);
    Keels_Drawing_RectDestroy(rect);
}

void CanvasResetMatrix::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    Keels_Drawing_Matrix* matRix = Keels_Drawing_MatrixCreate();
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(0, 0, 100, 100); // 0, 0, 100, 100 创建矩形
    Keels_Drawing_CanvasSetMatrix(canvas, matRix);
    Keels_Drawing_CanvasDrawRect(canvas, rect);
    for (int i = 0; i < testCount_; i++) {
        Keels_Drawing_CanvasResetMatrix(canvas);
    }
    Keels_Drawing_RectDestroy(rect);
}

void CanvasDrawImageRectWithSrc::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    Keels_Drawing_Image* Image = Keels_Drawing_ImageCreate();
    Keels_Drawing_Bitmap* bm = Keels_Drawing_BitmapCreate();
    Keels_Drawing_BitmapFormat format = { KEELS_COLOR_FORMAT_BGRA_8888, KEELS_ALPHA_FORMAT_OPAQUE };
    Keels_Drawing_BitmapBuild(bm, 256, 256, &format); // 256, 256 宽高
    Keels_Drawing_ImageBuildFromBitmap(Image, bm);

    // 创建采样选项对象
    Keels_Drawing_FilterMode filterMode = KEELS_FILTER_MODE_LINEAR;
    Keels_Drawing_MipmapMode mipmapMode = KEELS_MIPMAP_MODE_NEAREST;
    Keels_Drawing_SamplingOptions* samplingOptions = Keels_Drawing_SamplingOptionsCreate(filterMode, mipmapMode);
    Keels_Drawing_Rect* recty = Keels_Drawing_RectCreate(0, 0, 256, 256);     // 0, 0, 256, 256 创建矩形
    Keels_Drawing_Rect* rectm = Keels_Drawing_RectCreate(100, 100, 256, 256); // 100, 100, 256, 256 创建矩形
    for (int i = 0; i < testCount_; i++) {
        Keels_Drawing_CanvasDrawImageRectWithSrc(canvas, Image, recty, rectm, samplingOptions, KEELS_FAST_SRC_RECT_CONSTRAINT);
    }
    Keels_Drawing_CanvasDrawRect(canvas, recty);
    Keels_Drawing_CanvasDrawRect(canvas, rectm);
    Keels_Drawing_RectDestroy(recty);
    Keels_Drawing_RectDestroy(rectm);
    Keels_Drawing_ImageDestroy(Image);
    Keels_Drawing_BitmapDestroy(bm);
}

void CanvasDrawShadow::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    Keels_Drawing_Path* pathCreate = Keels_Drawing_PathCreate(); // 用于创建一个路径对象。
    Keels_Drawing_Point3D planeParams;
    Keels_Drawing_Point3D devLightPos;
    planeParams.x = 0;        // 0 用于坐标计算
    planeParams.y = 0;        // 0 用于坐标计算
    planeParams.z = 50.f;     // 50.f 用于坐标计算
    devLightPos.x = 100.f;    // 100.f 用于坐标计算
    devLightPos.y = 100.f;    // 100.f 用于坐标计算
    devLightPos.z = 100.f;    // 100.f 用于坐标计算
    float lightRadius = 50.f; // 50.f 用于坐标计算
    uint32_t ambientColor = 0x19000000;
    uint32_t spotColor = 0x40000000;
    Keels_Drawing_CanvasShadowFlags flag = SHADOW_FLAGS_TRANSPARENT_OCCLUDER;
    Keels_Drawing_PathAddRect(pathCreate, 0, 0, 100, 100, Keels_Drawing_PathDirection::KEELS_PATH_DIRECTION_CW); // 100 宽高
    for (int i = 0; i < testCount_; i++) {
        Keels_Drawing_CanvasDrawShadow(
            canvas, pathCreate, planeParams, devLightPos, lightRadius, ambientColor, spotColor, flag);
    }
    // 在使用完路径后销毁它
    Keels_Drawing_PathDestroy(pathCreate);
}

void CanvasSkew::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(0, 0, 100, 100); // 0, 0, 100, 100 创建矩形
    Keels_Drawing_CanvasDrawRect(canvas, rect);
    for (int i = 0; i < testCount_; i++) {
        Keels_Drawing_CanvasSkew(canvas, 50, 50); // 50, 50 斜切值
    }
    Keels_Drawing_RectDestroy(rect);
}

void CanvasDrawImageRect::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    Keels_Drawing_Bitmap* bm = Keels_Drawing_BitmapCreate();
    Keels_Drawing_BitmapFormat format = { KEELS_COLOR_FORMAT_BGRA_8888, KEELS_ALPHA_FORMAT_OPAQUE };
    Keels_Drawing_BitmapBuild(bm, 256, 256, &format); // 256, 256 宽高
    Keels_Drawing_Image* image = Keels_Drawing_ImageCreate();
    Keels_Drawing_ImageBuildFromBitmap(image, bm);
    Keels_Drawing_SamplingOptions* samplingOptions =
        Keels_Drawing_SamplingOptionsCreate(KEELS_FILTER_MODE_LINEAR, KEELS_MIPMAP_MODE_NEAREST);
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(0, 0, 256, 256); // 0, 0, 256, 256 创建矩形
    for (int i = 0; i < testCount_; i++) {
        Keels_Drawing_CanvasDrawImageRect(canvas, image, rect, samplingOptions);
    }
    Keels_Drawing_RectDestroy(rect);
    Keels_Drawing_ImageDestroy(image);
    Keels_Drawing_SamplingOptionsDestroy(samplingOptions);
    Keels_Drawing_BitmapDestroy(bm);
}

void CanvasDrawVertices::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    Keels_Drawing_Point2D positions[] = { { 100, 100 }, { 200, 100 },
        { 150, 200 } }; // 100, 200, 150, 200 这些数字用于指定要在画布上绘制的三角形的顶点位置
    Keels_Drawing_Point2D texs[] = { { 0.0f, 0.0f }, { 1.0f, 0.0f },
        { 0.5f, 1.0f } }; // 0.0f, 1.0f, 0.5f, 1.0f 这些浮点数值定义了texs数组中三个纹理坐标
    const uint16_t indices[] = { 0, 1, 2 }; // 0, 1, 2 这些整数定义了indices数组中的索引值
    uint32_t colors[] = { 0xFFFF0000, 0xFF00FF00, 0xFF0000FF };
    int32_t indexCount = sizeof(indices) / sizeof(indices[0]);
    int32_t vertexCount = sizeof(positions) / sizeof(positions[0]);
    for (int i = 0; i < testCount_; i++) {
        Keels_Drawing_CanvasDrawVertices(canvas, Keels_Drawing_VertexMode::KEELS_VERTEX_MODE_TRIANGLES, vertexCount, positions,
            texs, colors, indexCount, indices, Keels_Drawing_BlendMode::KEELS_BLEND_MODE_SRC);
    }
}

void CanvasReadPixels::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    bool res;
    Keels_Drawing_Image_Info imageInfo { 100, 100, KEELS_COLOR_FORMAT_RGBA_8888, KEELS_ALPHA_FORMAT_OPAQUE }; // 100 用于宽高
    char* dstPixels = static_cast<char*>(malloc(100 * 100 * 4)); // 100 4 用于像素计算
    if (dstPixels == nullptr)
        return;
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(0, 0, 100, 100); // 0, 0, 100, 100 创建矩形
    for (int i = 0; i < testCount_; i++) {
        // 从画布中拷贝像素数据到指定地址，去掉readPixels接口就只有drawRect接口画的一个矩形,用日志看读数据的结果
        res = Keels_Drawing_CanvasReadPixels(canvas, &imageInfo, dstPixels, 100 * 4, 0, 0); // 100, 4 用于像素计算
    }
    free(dstPixels);
    DRAWING_LOGI("CanvasReadPixels::OnTestPerformance readPixels success=%{public}s", res ? "true" : "false");
    Keels_Drawing_CanvasDrawRect(canvas, rect);
    Keels_Drawing_RectDestroy(rect);
}

void CanvasReadPixelsToBitmap::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    bool res;
    Keels_Drawing_Bitmap* bm = Keels_Drawing_BitmapCreate();
    Keels_Drawing_BitmapFormat cFormat { Keels_Drawing_ColorFormat::KEELS_COLOR_FORMAT_RGBA_8888,
        Keels_Drawing_AlphaFormat::KEELS_ALPHA_FORMAT_OPAQUE };
    Keels_Drawing_BitmapBuild(bm, 100, 100, &cFormat);                // 100, 100 矩形宽高
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(0, 0, 100, 100); // 0, 0, 100, 100 创建矩形
    Keels_Drawing_CanvasDrawRect(canvas, rect);
    for (int i = 0; i < testCount_; i++) {
        // 从画布拷贝像素数据到位图中,去掉readPixels接口就只有drawRect接口画的一个矩形,用日志看读数据的结果
        res = Keels_Drawing_CanvasReadPixelsToBitmap(canvas, bm, 0, 0); // 0, 0 位置
    }
    DRAWING_LOGI("CanvasReadPixelsToBitmap::OnTestPerformance readPixels success=%{public}s", res ? "true" : "false");
    Keels_Drawing_RectDestroy(rect);
    Keels_Drawing_BitmapDestroy(bm);
}

void CanvasDrawPath::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    Keels_Drawing_Path* path = Keels_Drawing_PathCreate();
    Keels_Drawing_PathArcTo(path, 0, 0, 100, 100, 0, 180); // 0, 0, 100, 100, 0, 180 创建Arc
    Keels_Drawing_PathClose(path);
    for (int i = 0; i < testCount_; i++) {
        Keels_Drawing_CanvasDrawPath(canvas, path);
    }
    Keels_Drawing_PathDestroy(path);
}

void CanvasRestoreToCount::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    fSave_Count = Keels_Drawing_CanvasGetSaveCount(canvas);
    Keels_Drawing_CanvasSave(canvas);
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(0, 0, 100, 100); // 0, 0, 100, 100 创建矩形
    Keels_Drawing_CanvasTranslate(canvas, 100, 100);                  // 100, 100 平移
    for (int i = 0; i < testCount_; i++) {
        Keels_Drawing_CanvasRestoreToCount(canvas, fSave_Count);
    }
    Keels_Drawing_CanvasDrawRect(canvas, rect);
    Keels_Drawing_RectDestroy(rect);
}

void CanvasDrawPoints::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    Keels_Drawing_Point2D pts[2]; // 2 点个数
    pts[0].x = 50;             // 50 点位置
    pts[0].y = 50;             // 50 点位置
    pts[1].x = 100;            // 100 点位置
    pts[1].y = 100;            // 100 点位置
    for (int i = 0; i < testCount_; i++) {
        Keels_Drawing_CanvasDrawPoints(canvas, Keels_Drawing_PointMode::KEELS_POINT_MODE_POINTS, 2, pts); // 2 点个数
    }
}

void CanvasDrawLine::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    for (int i = 0; i < testCount_; i++) {
        Keels_Drawing_CanvasDrawLine(canvas, 0, 0, 100, 100); // 0, 0, 100, 100 创建直线
    }
}

void CanvasDrawLayer::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    uint32_t color = 0xFF0000FF;
    Keels_Drawing_Rect* bounds = Keels_Drawing_RectCreate(0, 0, 100, 100); // 0, 0, 100, 100 创建矩形
    Keels_Drawing_CanvasSave(canvas);
    for (int i = 0; i < testCount_; i++) {
        Keels_Drawing_CanvasSaveLayer(canvas, bounds, styleBrush_);
    }
    Keels_Drawing_CanvasClear(canvas, color);
    Keels_Drawing_CanvasRestore(canvas);
    Keels_Drawing_RectDestroy(bounds);
}

void CanvasDrawBitmap::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    Keels_Drawing_Bitmap* bitmap = Keels_Drawing_BitmapCreate();
    Keels_Drawing_BitmapFormat cFormat { KEELS_COLOR_FORMAT_BGRA_8888, KEELS_ALPHA_FORMAT_OPAQUE };
    Keels_Drawing_BitmapBuild(bitmap, 256, 256, &cFormat); // 256 指定了位图（bitmap）的宽度和高度
    Keels_Drawing_Canvas* bitmapCanvas = Keels_Drawing_CanvasCreate();
    Keels_Drawing_CanvasBind(bitmapCanvas, bitmap);
    Keels_Drawing_CanvasClear(bitmapCanvas, Keels_Drawing_ColorSetArgb(0xff, 0x00, 0xff, 0x00));
    for (int i = 0; i < testCount_; i++) {
        Keels_Drawing_CanvasDrawBitmap(canvas, bitmap, 0, 0); // 0, 0 位置坐标
    }
    Keels_Drawing_CanvasDestroy(bitmapCanvas);
    Keels_Drawing_BitmapDestroy(bitmap);
}

void CanvasDrawBackground::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    for (int i = 0; i < testCount_; i++) {
        Keels_Drawing_CanvasDrawBackground(canvas, styleBrush_);
    }
}

void CanvasDrawRegion::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(0, 0, 100, 100); // 0, 0, 100, 100 创建矩形
    Keels_Drawing_Region* region = Keels_Drawing_RegionCreate();
    Keels_Drawing_RegionSetRect(region, rect);
    for (int i = 0; i < testCount_; i++) {
        Keels_Drawing_CanvasDrawRegion(canvas, region);
    }
    Keels_Drawing_RegionDestroy(region);
    Keels_Drawing_RectDestroy(rect);
}

void CanvasDrawPixelMapRect::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(0, 0, 640, 640); // 0, 0, 640, 640  这些数字用于用于创建矩形
    // 无法获得 Keels_Drawing_PixelMap
    // Keels_Drawing_CanvasDrawPixelMapRect(Keels_Drawing_Canvas *, Keels_Drawing_PixelMap *, const Keels_Drawing_Rect *src, const
    // Keels_Drawing_Rect *dst, const Keels_Drawing_SamplingOptions *)
    DRAWING_LOGI("CanvasDrawPixelMapRect cant get Keels_Drawing_PixelMap");
    Keels_Drawing_RectDestroy(rect);
}

void CanvasSave::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(0, 0, 100, 100); // 0, 0, 100, 100 创建矩形
    Keels_Drawing_CanvasDrawRect(canvas, rect);
    for (int i = 0; i < testCount_; i++) {
        Keels_Drawing_CanvasSave(canvas);
        Keels_Drawing_CanvasRestore(canvas);
    }
    Keels_Drawing_Rect* rect1 = Keels_Drawing_RectCreate(100, 100, 200, 200); // 100, 100, 200, 200 创建矩形
    Keels_Drawing_CanvasDrawRect(canvas, rect1);
    Keels_Drawing_RectDestroy(rect);
    Keels_Drawing_RectDestroy(rect1);
}

void CanvasClipPath::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    Keels_Drawing_Path* path = Keels_Drawing_PathCreate();
    Keels_Drawing_PathArcTo(path, 0, 0, 100, 100, 0, 180); // 0, 0, 100, 100, 0, 180 创建Arc
    Keels_Drawing_PathClose(path);
    Keels_Drawing_CanvasDrawPath(canvas, path);
    for (int i = 0; i < testCount_; i++) {
        Keels_Drawing_CanvasClipPath(canvas, path, Keels_Drawing_CanvasClipOp::KEELS_INTERSECT, true);
    }
    Keels_Drawing_PathDestroy(path);
}

void CanvasGetTotalMatrix::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(0, 0, 100, 100); // 0, 0, 100, 100 创建矩形
    Keels_Drawing_CanvasDrawRect(canvas, rect);
    Keels_Drawing_Matrix* matrix_a = Keels_Drawing_MatrixCreateRotation(45, 0, 0);    // 45为顺时针旋转角度
    Keels_Drawing_Matrix* matrix_b = Keels_Drawing_MatrixCreateTranslation(-10, -10); // -10为水平方向平移距离
    Keels_Drawing_Matrix* total = Keels_Drawing_MatrixCreate();
    Keels_Drawing_CanvasSetMatrix(canvas, matrix_a);
    Keels_Drawing_CanvasConcatMatrix(canvas, matrix_b);
    for (int i = 0; i < testCount_; i++) {
        Keels_Drawing_CanvasGetTotalMatrix(canvas, total);
    }
    Keels_Drawing_CanvasDrawRect(canvas, rect);
    Keels_Drawing_RectDestroy(rect);
    Keels_Drawing_MatrixDestroy(matrix_a);
    Keels_Drawing_MatrixDestroy(matrix_b);
    Keels_Drawing_MatrixDestroy(total);
}

void CanvasRestore::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    Keels_Drawing_CanvasScale(canvas, 2, 2); // 2, 2 缩放比例
    for (int i = 0; i < testCount_; i++) {
        Keels_Drawing_CanvasSave(canvas);
        Keels_Drawing_CanvasRestore(canvas);
    }
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(0, 0, 100, 100); // 0, 0, 100, 100 创建矩形 // 100, 100 创建矩形
    Keels_Drawing_CanvasDrawRect(canvas, rect);
    Keels_Drawing_RectDestroy(rect);
}

void CanvasGetLocalClipBounds::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(0, 0, 400, 400);      // 0, 0, 400, 400 创建矩形
    Keels_Drawing_Rect* rect1 = Keels_Drawing_RectCreate(100, 100, 200, 200); // 100, 100, 200, 200 剪切矩形
    Keels_Drawing_Rect* rect2 = Keels_Drawing_RectCreate(300, 300, 400, 400); // 300, 300, 400, 400 剪切矩形
    Keels_Drawing_CanvasClipRect(canvas, rect1, Keels_Drawing_CanvasClipOp::KEELS_DIFFERENCE, true);
    Keels_Drawing_CanvasDrawRect(canvas, rect);
    for (int i = 0; i < testCount_; i++) {
        Keels_Drawing_CanvasGetLocalClipBounds(canvas, rect);
    }
    Keels_Drawing_CanvasClipRect(canvas, rect2, Keels_Drawing_CanvasClipOp::KEELS_DIFFERENCE, true);
    Keels_Drawing_RectDestroy(rect1);
    Keels_Drawing_RectDestroy(rect);
    Keels_Drawing_RectDestroy(rect2);
}

void CanvasGetSaveCount::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    Keels_Drawing_CanvasSave(canvas);
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(0, 0, 100, 100); // 0, 0, 100, 100 创建矩形 // 0, 0, 100, 100 创建矩形
    Keels_Drawing_CanvasScale(canvas, 2, 2);                          // 2, 2 缩放因子
    Keels_Drawing_CanvasSave(canvas);
    Keels_Drawing_CanvasScale(canvas, 0.5, 0.5); // 0.5, 0.5 缩放因子
    Keels_Drawing_CanvasSave(canvas);
    uint32_t fSave_Count = 0;
    for (int i = 0; i < testCount_; i++) {
        fSave_Count = Keels_Drawing_CanvasGetSaveCount(canvas);
    }
    Keels_Drawing_CanvasRestoreToCount(canvas, fSave_Count);
    Keels_Drawing_CanvasDrawRect(canvas, rect);
    Keels_Drawing_RectDestroy(rect);
}

void CanvasGetWidth::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    int32_t canvas_width = 0;
    for (int i = 0; i < testCount_; i++) {
        canvas_width = Keels_Drawing_CanvasGetWidth(canvas);
    }
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(0, 0, canvas_width, 100); // 100 矩形高度
    Keels_Drawing_CanvasDrawRect(canvas, rect);
    Keels_Drawing_RectDestroy(rect);
}

void CanvasGetHeight::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    int32_t canvas_height = 0;
    for (int i = 0; i < testCount_; i++) {
        canvas_height = Keels_Drawing_CanvasGetHeight(canvas);
    }
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(0, 0, 100, canvas_height); // 100 矩形宽度
    Keels_Drawing_CanvasDrawRect(canvas, rect);
    Keels_Drawing_RectDestroy(rect);
}
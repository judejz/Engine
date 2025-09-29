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
#include "drawbitmaprect.h"
#include <linux/cyclades.h>
#include <multimedia/image_framework/image_mdk_common.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_color_filter.h>
#include <native_drawing/drawing_filter.h>
#include <native_drawing/drawing_image.h>
#include <native_drawing/drawing_mask_filter.h>
#include <native_drawing/drawing_matrix.h>
#include <native_drawing/drawing_path.h>
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_round_rect.h>
#include <native_drawing/drawing_round_rect.h>
#include <native_drawing/drawing_shader_effect.h>
#include <native_drawing/drawing_point.h>
#include <native_drawing/drawing_sampling_options.h>
#include <native_drawing/drawing_rect.h>
#include <native_drawing/drawing_shader_effect.h>
#include "test_common.h"
#include "common/log_common.h"

DrawBitmapRect2::DrawBitmapRect2()
{
    bitmapWidth_ = 640;  // 640宽度
    bitmapHeight_ = 480; // 480高度
    fileName_ = "bitmaprect";
}

DrawBitmapRect2::~DrawBitmapRect2() {}

// Keels_Drawing_Image *PrecondItions():创建了一个位图（bitmap），并在其上绘制了一个圆形，然后生成了一个图像（image）对象
Keels_Drawing_Image* PrecondItions()
{
    DRAWING_LOGI("DrawBitmapRect2::PrecondItions start");
    // 初始化位图对象
    uint32_t w = 64;
    uint32_t h = 64;
    Keels_Drawing_Bitmap* bm = Keels_Drawing_BitmapCreate();
    Keels_Drawing_BitmapFormat format = { Keels_Drawing_ColorFormat::KEELS_COLOR_FORMAT_RGBA_8888,
        Keels_Drawing_AlphaFormat::KEELS_ALPHA_FORMAT_PREMUL };
    Keels_Drawing_BitmapBuild(bm, w, h, &format);
    Keels_Drawing_Canvas* bitcanvas = Keels_Drawing_CanvasCreate();
    Keels_Drawing_CanvasBind(bitcanvas, bm);
    Keels_Drawing_CanvasClear(bitcanvas, Keels_Drawing_ColorSetArgb(0xFF, 0xFF, 0x00, 0x00));
    // 创建一个画刷brush对象设置抗锯齿属性
    Keels_Drawing_Brush* brush = Keels_Drawing_BrushCreate();
    Keels_Drawing_BrushSetAntiAlias(brush, true);
    // 着色器
    Keels_Drawing_Point* startPt = Keels_Drawing_PointCreate(0.f, 0.f);
    Keels_Drawing_Point* endPt = Keels_Drawing_PointCreate(64.f, 64.f);
    const uint32_t Color[] = {
        0xFFFFFFFF,
        0xFF0000FF,
    };
    Keels_Drawing_ShaderEffect* shaderEffect =
        Keels_Drawing_ShaderEffectCreateLinearGradient(startPt, endPt, Color, nullptr, 2, Keels_Drawing_TileMode::CLAMP);
    Keels_Drawing_BrushSetShaderEffect(brush, shaderEffect);
    Keels_Drawing_CanvasAttachBrush(bitcanvas, brush);
    // 画圆形
    Keels_Drawing_Point* center = Keels_Drawing_PointCreate(32.f, 32.f);
    float radius = 32;
    Keels_Drawing_CanvasDrawCircle(bitcanvas, center, radius);
    Keels_Drawing_Image* image = Keels_Drawing_ImageCreate();
    Keels_Drawing_ImageBuildFromBitmap(image, bm);
    // 释放内存
    Keels_Drawing_BitmapDestroy(bm);
    Keels_Drawing_ShaderEffectDestroy(shaderEffect);
    Keels_Drawing_CanvasDetachBrush(bitcanvas);
    Keels_Drawing_BrushDestroy(brush);
    Keels_Drawing_CanvasDestroy(bitcanvas);
    Keels_Drawing_PointDestroy(startPt);
    Keels_Drawing_PointDestroy(endPt);
    Keels_Drawing_PointDestroy(center);
    DRAWING_LOGI("DrawBitmapRect2::The prerequisite ends and returns the OH-Drawing-Image pointer");
    return image;
}

// 用例名: bitmaprect
// 测试Keels_Drawing_CanvasDrawImageRectWithSrc迁移基于源码 gm\bitmaprect.cpp->dm\drawbitmaprect.cpp
void DrawBitmapRect2::OnTestFunction(Keels_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("DrawBitmapRect2::OnTestFunction start");
    Keels_Drawing_CanvasClear(canvas, 0xFFCCCCCC);

    // 其中Keels_Drawing_CanvasDrawRect接口实现有问题并未用画笔画出而是用画刷，故这边多了画笔的操作
    Keels_Drawing_Pen* pen = Keels_Drawing_PenCreate();
    Keels_Drawing_CanvasAttachPen(canvas, pen);

    // 创建矩形指针数组
    Keels_Drawing_Rect* arrayRect[4];
    arrayRect[0] = Keels_Drawing_RectCreate(0, 0, 32, 32);     // 0, 0, 32, 32指针数组
    arrayRect[1] = Keels_Drawing_RectCreate(0, 0, 80, 80);     // 0, 0, 80, 80指针数组
    arrayRect[2] = Keels_Drawing_RectCreate(32, 32, 96, 96);   // 32, 32, 96, 96指针数组
    arrayRect[3] = Keels_Drawing_RectCreate(-32, -32, 32, 32); // -32, -32, 32, 32指针数组
    const size_t ARRAY_SIZE = sizeof(arrayRect) / sizeof(arrayRect[0]);
    // 创建采样选项对象
    Keels_Drawing_SamplingOptions* option = Keels_Drawing_SamplingOptionsCreate(
        Keels_Drawing_FilterMode::KEELS_FILTER_MODE_NEAREST, Keels_Drawing_MipmapMode::KEELS_MIPMAP_MODE_NONE);
    // 调用PrecondItions()内返回的（image）对象
    auto image = PrecondItions();
    // 开始创建矩形对象并平移
    Keels_Drawing_Rect* dstR = Keels_Drawing_RectCreate(0, 200, 128, 380); // 200, 128, 380坐标
    Keels_Drawing_CanvasTranslate(canvas, 16, 40);                      // 16, 40平移距离
    Keels_Drawing_Rect* dst = Keels_Drawing_RectCreate(0, 0, 64, 64);      // 64正方形
    for (size_t i = 0; i < ARRAY_SIZE; ++i) {
        Keels_Drawing_Rect* srcR = arrayRect[i];
        Keels_Drawing_CanvasDrawImageRect(canvas, image, dst, option);
        Keels_Drawing_CanvasDrawImageRectWithSrc(
            canvas, image, srcR, dstR, option, Keels_Drawing_SrcRectConstraint::KEELS_STRICT_SRC_RECT_CONSTRAINT);
        // 画矩形
        Keels_Drawing_CanvasDrawRect(canvas, dstR);
        Keels_Drawing_CanvasDrawRect(canvas, srcR);
        Keels_Drawing_CanvasTranslate(canvas, 160, 0); // 160, 0平移距离
    }
    Keels_Drawing_CanvasDetachPen(canvas);
    // 释放内存
    Keels_Drawing_RectDestroy(arrayRect[0]);
    Keels_Drawing_RectDestroy(arrayRect[1]); // 1数组
    Keels_Drawing_RectDestroy(arrayRect[2]); // 2数组
    Keels_Drawing_RectDestroy(arrayRect[3]); // 3数组
    Keels_Drawing_SamplingOptionsDestroy(option);
    Keels_Drawing_RectDestroy(dst);
    Keels_Drawing_RectDestroy(dstR);
    Keels_Drawing_ImageDestroy(image);
    // 释放画笔内存
    Keels_Drawing_PenDestroy(pen);
    DRAWING_LOGI("DrawBitmapRect2::OnTestFunction end");
}

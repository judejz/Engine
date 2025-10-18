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

#include "color_test.h"

#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_color_filter.h>
#include <native_drawing/drawing_color_space.h>
#include <native_drawing/drawing_filter.h>
#include <native_drawing/drawing_image.h>
#include <native_drawing/drawing_matrix.h>
#include <native_drawing/drawing_path.h>
#include <native_drawing/drawing_path_effect.h>
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_point.h>
#include <native_drawing/drawing_round_rect.h>
#include <native_drawing/drawing_sampling_options.h>
#include <native_drawing/drawing_shader_effect.h>

#include "test_common.h"

void ColorFilterCreateBlendMode::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    Keels_Drawing_ColorFilter* colorFilter;

    for (int i = 0; i < testCount_; i++) {
        colorFilter = Keels_Drawing_ColorFilterCreateBlendMode(0x11, KEELS_BLEND_MODE_DST_ATOP);
        Keels_Drawing_ColorFilterDestroy(colorFilter);
    }
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(0, 0, 100, 100); // 0, 0, 100, 100 创建矩形
    colorFilter = Keels_Drawing_ColorFilterCreateBlendMode(0x11, KEELS_BLEND_MODE_DST_ATOP);
    Keels_Drawing_FilterSetColorFilter(styleFilter_, colorFilter);
    Keels_Drawing_PenSetFilter(stylePen_, styleFilter_);
    Keels_Drawing_CanvasDrawRect(canvas, rect);
    Keels_Drawing_ColorFilterDestroy(colorFilter);
    Keels_Drawing_RectDestroy(rect);
}

void ColorFilterCreateCompose::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    Keels_Drawing_ColorFilter* colorFilter1 = Keels_Drawing_ColorFilterCreateBlendMode(0xFF, KEELS_BLEND_MODE_DST_ATOP);
    Keels_Drawing_ColorFilter* colorFilter2 = Keels_Drawing_ColorFilterCreateBlendMode(0x11, KEELS_BLEND_MODE_DST_ATOP);
    Keels_Drawing_ColorFilter* colorFilter;

    for (int i = 0; i < testCount_; i++) {
        colorFilter = Keels_Drawing_ColorFilterCreateCompose(colorFilter1, colorFilter2);
        Keels_Drawing_ColorFilterDestroy(colorFilter);
    }
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(0, 0, 100, 100); // 0, 0, 100, 100 创建矩形
    colorFilter = Keels_Drawing_ColorFilterCreateCompose(colorFilter1, colorFilter2);
    Keels_Drawing_FilterSetColorFilter(styleFilter_, colorFilter);
    Keels_Drawing_PenSetFilter(stylePen_, styleFilter_);
    Keels_Drawing_CanvasDrawRect(canvas, rect);
    Keels_Drawing_RectDestroy(rect);
    Keels_Drawing_ColorFilterDestroy(colorFilter);
    Keels_Drawing_ColorFilterDestroy(colorFilter1);
    Keels_Drawing_ColorFilterDestroy(colorFilter2);
}

void ColorFilterCreateMatrix::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    float colorMatrix[20] = { 1, 0, 0, 0, 0, // 1, 0, 0, 0, 0, 颜色矩阵参数
        0, 1, 0, 0, 0,                       // 0, 1, 0, 0, 0, 颜色矩阵参数
        0, 0, 0.5, 0.5, 0,                   // 0, 0, 0.5, 0.5, 0, 颜色矩阵参数
        0, 0, 0.5, 0.5, 0 };                 // 0, 0, 0.5, 0.5, 0 颜色矩阵参数
    Keels_Drawing_ColorFilter* colorFilter;

    for (int i = 0; i < testCount_; i++) {
        colorFilter = Keels_Drawing_ColorFilterCreateMatrix(colorMatrix);
        Keels_Drawing_ColorFilterDestroy(colorFilter);
    }
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(0, 0, 100, 100); // 0, 0, 100, 100 创建矩形
    colorFilter = Keels_Drawing_ColorFilterCreateMatrix(colorMatrix);
    Keels_Drawing_FilterSetColorFilter(styleFilter_, colorFilter);
    Keels_Drawing_PenSetFilter(stylePen_, styleFilter_);
    Keels_Drawing_CanvasDrawRect(canvas, rect);
    Keels_Drawing_RectDestroy(rect);
    Keels_Drawing_ColorFilterDestroy(colorFilter);
}

void ColorFilterCreateLinearToSrgbGamma::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    Keels_Drawing_ColorFilter* colorFilter;

    for (int i = 0; i < testCount_; i++) {
        colorFilter = Keels_Drawing_ColorFilterCreateLinearToSrgbGamma();
        Keels_Drawing_ColorFilterDestroy(colorFilter);
    }
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(0, 0, 100, 100); // 0, 0, 100, 100 创建矩形
    colorFilter = Keels_Drawing_ColorFilterCreateLinearToSrgbGamma();
    Keels_Drawing_FilterSetColorFilter(styleFilter_, colorFilter);
    Keels_Drawing_PenSetFilter(stylePen_, styleFilter_);
    Keels_Drawing_CanvasDrawRect(canvas, rect);
    Keels_Drawing_RectDestroy(rect);
    Keels_Drawing_ColorFilterDestroy(colorFilter);
}

void ColorFilterCreateSrgbGammaToLinear::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    Keels_Drawing_ColorFilter* colorFilter;

    for (int i = 0; i < testCount_; i++) {
        colorFilter = Keels_Drawing_ColorFilterCreateSrgbGammaToLinear();
        Keels_Drawing_ColorFilterDestroy(colorFilter);
    }
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(0, 0, 100, 100); // 0, 0, 100, 100 创建矩形
    colorFilter = Keels_Drawing_ColorFilterCreateSrgbGammaToLinear();
    Keels_Drawing_FilterSetColorFilter(styleFilter_, colorFilter);
    Keels_Drawing_PenSetFilter(stylePen_, styleFilter_);
    Keels_Drawing_CanvasDrawRect(canvas, rect);
    Keels_Drawing_RectDestroy(rect);
    Keels_Drawing_ColorFilterDestroy(colorFilter);
}

void ColorFilterCreateLuma::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    Keels_Drawing_ColorFilter* colorFilter;

    for (int i = 0; i < testCount_; i++) {
        colorFilter = Keels_Drawing_ColorFilterCreateLuma();
        Keels_Drawing_ColorFilterDestroy(colorFilter);
    }
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(0, 0, 100, 100); // 0, 0, 100, 100 创建矩形
    colorFilter = Keels_Drawing_ColorFilterCreateLuma();
    Keels_Drawing_FilterSetColorFilter(styleFilter_, colorFilter);
    Keels_Drawing_PenSetFilter(stylePen_, styleFilter_);
    Keels_Drawing_CanvasDrawRect(canvas, rect);
    Keels_Drawing_RectDestroy(rect);
    Keels_Drawing_ColorFilterDestroy(colorFilter);
}

// 接口使用方法暂未开放
void ColorSpaceCreateSrgb::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    for (int i = 0; i < testCount_; i++) {
        Keels_Drawing_ColorSpace* colorSpace = Keels_Drawing_ColorSpaceCreateSrgb();
        Keels_Drawing_ColorSpaceDestroy(colorSpace);
    }
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(0, 0, 100, 100); // 0, 0, 100, 100 创建矩形
    Keels_Drawing_CanvasDrawRect(canvas, rect);
    Keels_Drawing_RectDestroy(rect);
}

// 接口使用方法暂未开放
void ColorSpaceCreateSrgbLinear::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    for (int i = 0; i < testCount_; i++) {
        Keels_Drawing_ColorSpace* colorSpace = Keels_Drawing_ColorSpaceCreateSrgbLinear();
        Keels_Drawing_ColorSpaceDestroy(colorSpace);
    }
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(0, 0, 100, 100); // 0, 0, 100, 100 创建矩形
    Keels_Drawing_CanvasDrawRect(canvas, rect);
    Keels_Drawing_RectDestroy(rect);
}

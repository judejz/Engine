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

#include "shader_effect_test.h"

#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_color.h>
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

#include "shader_effect_test.h"
#include "test_common.h"

#include "common/log_common.h"

const int NUM_2 = 2;
const int NUM_20 = 20;
const int NUM_50 = 50;
const int NUM_300 = 300;

void ShaderEffectCreateLinearGradient::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    Keels_Drawing_Point* startPt = Keels_Drawing_PointCreate(NUM_20, NUM_20);
    Keels_Drawing_Point* endPt = Keels_Drawing_PointCreate(NUM_300, NUM_300);
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(NUM_20, NUM_20, NUM_300, NUM_300); // 创建一个矩形
    uint32_t colors[] = { 0xFFFFFFFF };
    float pos[] = { 0.0f, 1.0f };
    Keels_Drawing_ShaderEffect* ShaderEffect;
    Keels_Drawing_Brush* brush = Keels_Drawing_BrushCreate();
    for (int i = 0; i < testCount_; i++) {
        ShaderEffect = Keels_Drawing_ShaderEffectCreateLinearGradient(startPt, endPt, colors, pos, NUM_2, KEELS_CLAMP);
        Keels_Drawing_ShaderEffectDestroy(ShaderEffect);
    }
    ShaderEffect = Keels_Drawing_ShaderEffectCreateLinearGradient(startPt, endPt, colors, pos, NUM_2, KEELS_CLAMP);
    Keels_Drawing_BrushSetShaderEffect(brush, ShaderEffect);
    Keels_Drawing_CanvasAttachBrush(canvas, brush);
    Keels_Drawing_CanvasDrawRect(canvas, rect);

    Keels_Drawing_ShaderEffectDestroy(ShaderEffect);
    Keels_Drawing_BrushDestroy(brush);
    Keels_Drawing_RectDestroy(rect);
    Keels_Drawing_PointDestroy(startPt);
    Keels_Drawing_PointDestroy(endPt);
}

void ShaderEffectCreateRadialGradient::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    Keels_Drawing_Point* centerPt = Keels_Drawing_PointCreate(NUM_20, NUM_20);
    float pos[] = { 0.0f, 1.0f };
    uint32_t colors[] = { 0xFFFFFFFF }; // 白色到黑色的渐变
    uint32_t size = NUM_20;
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(NUM_50, NUM_50, NUM_300, NUM_300); // 创建一个矩形
    Keels_Drawing_ShaderEffect* ShaderEffect;
    Keels_Drawing_Brush* brush = Keels_Drawing_BrushCreate();
    for (int i = 0; i < testCount_; i++) {
        ShaderEffect = Keels_Drawing_ShaderEffectCreateRadialGradient(centerPt, NUM_20, colors, pos, size, KEELS_CLAMP);
        Keels_Drawing_ShaderEffectDestroy(ShaderEffect);
    }
    ShaderEffect = Keels_Drawing_ShaderEffectCreateRadialGradient(centerPt, NUM_20, colors, pos, size, KEELS_CLAMP);
    Keels_Drawing_BrushSetShaderEffect(brush, ShaderEffect);
    Keels_Drawing_CanvasAttachBrush(canvas, brush);
    Keels_Drawing_CanvasDrawRect(canvas, rect);

    Keels_Drawing_ShaderEffectDestroy(ShaderEffect);
    Keels_Drawing_RectDestroy(rect);
    Keels_Drawing_BrushDestroy(brush);
    Keels_Drawing_PointDestroy(centerPt);
}

void ShaderEffectCreateImageShader::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    Keels_Drawing_SamplingOptions* option = Keels_Drawing_SamplingOptionsCreate(KEELS_FILTER_MODE_NEAREST, KEELS_MIPMAP_MODE_NONE);

    Keels_Drawing_Image* image = Keels_Drawing_ImageCreate();
    Keels_Drawing_Matrix* matrix = Keels_Drawing_MatrixCreateTranslation(100, 100); // 100 平移
    Keels_Drawing_ShaderEffect* ShaderEffect;
    Keels_Drawing_Brush* brush = Keels_Drawing_BrushCreate();
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(NUM_20, NUM_50, NUM_300, NUM_300);
    for (int i = 0; i < testCount_; i++) {
        ShaderEffect = Keels_Drawing_ShaderEffectCreateImageShader(image, KEELS_CLAMP, KEELS_CLAMP, option, matrix);
        Keels_Drawing_ShaderEffectDestroy(ShaderEffect);
    }

    ShaderEffect = Keels_Drawing_ShaderEffectCreateImageShader(image, KEELS_CLAMP, KEELS_CLAMP, option, matrix);
    Keels_Drawing_BrushSetShaderEffect(brush, ShaderEffect);
    Keels_Drawing_CanvasAttachBrush(canvas, brush);
    Keels_Drawing_CanvasDrawRect(canvas, rect);

    Keels_Drawing_ShaderEffectDestroy(ShaderEffect);
    Keels_Drawing_BrushDestroy(brush);
    Keels_Drawing_MatrixDestroy(matrix);
    Keels_Drawing_RectDestroy(rect);
    Keels_Drawing_ImageDestroy(image);
    Keels_Drawing_SamplingOptionsDestroy(option);
}

void ShaderEffectCreateSweepGradient::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    Keels_Drawing_Point* centerPt = Keels_Drawing_PointCreate(NUM_20, NUM_20);
    int fCount = NUM_50;
    float positions[NUM_50];

    positions[0] = 0.0f;
    positions[1] = 0.1f; // 0.1 位置值
    Keels_Drawing_ShaderEffect* ShaderEffect;
    Keels_Drawing_Brush* brush = Keels_Drawing_BrushCreate();
    uint32_t colors[] = { 0xFFFFFFFF };
    for (int i = 2; i < fCount; ++i) {
        positions[i] = static_cast<float>(i) / (fCount - 1.0f); // 1.0 边界值 -1
    }
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(NUM_20, NUM_50, NUM_300, NUM_300);
    for (int i = 0; i < testCount_; i++) {
        ShaderEffect = Keels_Drawing_ShaderEffectCreateSweepGradient(centerPt, colors, positions, fCount, KEELS_CLAMP);
        Keels_Drawing_ShaderEffectDestroy(ShaderEffect);
    }

    ShaderEffect = Keels_Drawing_ShaderEffectCreateSweepGradient(centerPt, colors, positions, fCount, KEELS_CLAMP);
    Keels_Drawing_BrushSetShaderEffect(brush, ShaderEffect);
    Keels_Drawing_CanvasAttachBrush(canvas, brush);
    Keels_Drawing_CanvasDrawOval(canvas, rect);

    Keels_Drawing_ShaderEffectDestroy(ShaderEffect);
    Keels_Drawing_RectDestroy(rect);
    Keels_Drawing_PointDestroy(centerPt);
    Keels_Drawing_BrushDestroy(brush);
}
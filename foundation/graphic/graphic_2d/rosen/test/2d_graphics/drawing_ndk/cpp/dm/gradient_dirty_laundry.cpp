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
#include "gradient_dirty_laundry.h"

#include <array>
#include <ctime>
#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_font.h>
#include <native_drawing/drawing_matrix.h>
#include <native_drawing/drawing_path.h>
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_point.h>
#include <native_drawing/drawing_rect.h>
#include <native_drawing/drawing_shader_effect.h>
#include <native_drawing/drawing_text_blob.h>

#include "test_common.h"

#include "common/log_common.h"

enum { WIDTH = 640, HEIGHT = 615 }; // 640,615 定义了位图的宽度和高度

Gradients::Gradients()
{
    bitmapWidth_ = WIDTH;
    bitmapHeight_ = HEIGHT;
    fileName_ = "gradient_dirty_laundry";
}

struct GradData {
    int fCount = 40; // 40  表示颜色数量
    const uint32_t* fColors;
    const float* fPos;
};

constexpr int K_NUM_COLOR_CHOICES = 40; // 40 定义了颜色数组的大小
uint32_t g_colors[K_NUM_COLOR_CHOICES] = {
    0xFFFF0000, 0xFF00FF00, 0xFF0000FF, 0xFFFFFFFF, 0xFF000000, 0xFFFF0000, 0xFF00FF00, 0xFF0000FF, 0xFFFFFFFF,
    0xFF000000, 0xFFFF0000, 0xFF00FF00, 0xFF0000FF, 0xFFFFFFFF, 0xFF000000, 0xFFFF0000, 0xFF00FF00, 0xFF0000FF,
    0xFFFFFFFF, 0xFF000000, 0xFFFF0000, 0xFF00FF00, 0xFF0000FF, 0xFFFFFFFF, 0xFF000000, 0xFFFF0000, 0xFF00FF00,
    0xFF0000FF, 0xFFFFFFFF, 0xFF000000, 0xFFFF0000, 0xFF00FF00, 0xFF0000FF, 0xFFFFFFFF, 0xFF000000, 0xFFFF0000,
    0xFF00FF00, 0xFF0000FF, 0xFFFFFFFF, 0xFF000000, // 8 lines, 40 colors
};

constexpr GradData G_GRAD_DATA[] = { { 40, g_colors, nullptr } }; // 40  表示颜色数量
GradData g_data = G_GRAD_DATA[0];

// 定义三种着色器
Keels_Drawing_ShaderEffect* MakeLinear(const Keels_Drawing_Point* firstPoint, const Keels_Drawing_Point* secondPoint,
    const GradData& g_data, Keels_Drawing_TileMode tileMode)
{
    DRAWING_LOGI("GradientsGM MakeLinear");
    Keels_Drawing_ShaderEffect* MakeLinear = Keels_Drawing_ShaderEffectCreateLinearGradient(
        firstPoint, secondPoint, g_data.fColors, g_data.fPos, g_data.fCount, tileMode);
    return MakeLinear;
}
Keels_Drawing_ShaderEffect* MakeRadial(const Keels_Drawing_Point* firstPoint, const Keels_Drawing_Point* secondPoint,
    const GradData& g_data, Keels_Drawing_TileMode tileMode)
{
    DRAWING_LOGI("GradientsGM MakeRadial");

    // 圆心和圆半径坐标
    Keels_Drawing_Point2D pts[] = { { 0, 0 }, { 100.0, 100.0 } };                           // 100.0, 100.0 坐标点
    Keels_Drawing_Point2D Point = { (pts[0].x + pts[1].x) / 2, (pts[0].y + pts[1].y) / 2 }; // 取[0] 和[2] 的元素中点
    Keels_Drawing_Point* centerPt = Keels_Drawing_PointCreate(Point.x, Point.y);
    Keels_Drawing_ShaderEffect* MakeRadial = Keels_Drawing_ShaderEffectCreateRadialGradient(
        centerPt, Point.x, g_data.fColors, g_data.fPos, g_data.fCount, tileMode);
    Keels_Drawing_PointDestroy(centerPt);
    return MakeRadial;
}
Keels_Drawing_ShaderEffect* MakeSweep(const Keels_Drawing_Point* firstPoint, const Keels_Drawing_Point* secondPoint,
    const GradData& g_data, Keels_Drawing_TileMode tileMode)
{
    DRAWING_LOGI("GradientsGM MakeSweep");
    // 圆心和圆半径坐标
    Keels_Drawing_Point2D pts[] = { { 0, 0 }, { 100.0, 100.0 } };                           // 100 设置点
    Keels_Drawing_Point2D Point = { (pts[0].x + pts[1].x) / 2, (pts[0].y + pts[1].y) / 2 }; // 取[0] 和[2] 的元素中点
    Keels_Drawing_Point* centerPt = Keels_Drawing_PointCreate(Point.x, Point.y);
    Keels_Drawing_ShaderEffect* MakeSweep =
        Keels_Drawing_ShaderEffectCreateSweepGradient(centerPt, g_data.fColors, g_data.fPos, g_data.fCount, tileMode);
    Keels_Drawing_PointDestroy(centerPt);
    return MakeSweep;
}

typedef Keels_Drawing_ShaderEffect* (*GradMaker)(
    const Keels_Drawing_Point* firstPoint, const Keels_Drawing_Point* secondPoint, const GradData&, Keels_Drawing_TileMode);
constexpr GradMaker G_GRAD_MAKERS[] = {
    MakeLinear,
    MakeRadial,
    MakeSweep,
};

void Gradients::OnTestFunction(Keels_Drawing_Canvas* canvas)
{
    DRAWING_LOGI("GradientsGM::OnTestFunction start");
    //  渐变的起点和终点坐标
    Keels_Drawing_Point* firstPoint = Keels_Drawing_PointCreate(0, 0);          // 0, 0  创建Point
    Keels_Drawing_Point* secondPoint = Keels_Drawing_PointCreate(100.0, 100.0); // 100.0, 100.0 创建点
    // 使用指定颜色设置清空画布底色
    Keels_Drawing_CanvasClear(canvas, 0xFFDDDDDD);
    // 创建一个画刷brush对象设置抗锯齿属性
    Keels_Drawing_Brush* brush = Keels_Drawing_BrushCreate();
    Keels_Drawing_BrushSetAntiAlias(brush, true);

    Keels_Drawing_Rect* rectAngLe = Keels_Drawing_RectCreate(0, 0, (100), (100)); // 100 创建一个矩形对象
    // 平移画布
    Keels_Drawing_CanvasTranslate(canvas, 20, 20); // x平移20  y平移20

    for (size_t i = 0; i < sizeof(G_GRAD_DATA) / sizeof(G_GRAD_DATA[0]); i++) {
        Keels_Drawing_CanvasSave(canvas);
        for (size_t j = 0; j < sizeof(G_GRAD_MAKERS) / sizeof(G_GRAD_MAKERS[0]); j++) {
            Keels_Drawing_ShaderEffect* effect =
                G_GRAD_MAKERS[j](firstPoint, secondPoint, G_GRAD_DATA[i], Keels_Drawing_TileMode::CLAMP);
            Keels_Drawing_BrushSetShaderEffect(brush, effect);
            Keels_Drawing_CanvasAttachBrush(canvas, brush);
            Keels_Drawing_CanvasDrawRect(canvas, rectAngLe);
            Keels_Drawing_CanvasDetachBrush(canvas);
            Keels_Drawing_CanvasTranslate(canvas, 0, 120); // y平移 120
            Keels_Drawing_ShaderEffectDestroy(effect);
        }
        Keels_Drawing_CanvasRestore(canvas);
        Keels_Drawing_CanvasTranslate(canvas, 120, 0); // x平移 120
    }
    DRAWING_LOGI("GradientsGM::OnTestFunction end");
    Keels_Drawing_RectDestroy(rectAngLe);
    Keels_Drawing_BrushDestroy(brush);
    Keels_Drawing_PointDestroy(firstPoint);
    Keels_Drawing_PointDestroy(secondPoint);
    brush = nullptr;
}

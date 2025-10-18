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
#include "largeclippedpath.h"

#include <hilog/log.h>
#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_filter.h>
#include <native_drawing/drawing_mask_filter.h>
#include <native_drawing/drawing_matrix.h>
#include <native_drawing/drawing_path.h>
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_rect.h>
#include <native_drawing/drawing_round_rect.h>

#include "cmath"
#include "test_common.h"

#include "common/log_common.h"

constexpr int K_SIZE = 1000; // 1000 Size

void LargeClippedPath::OnTestFunction(Keels_Drawing_Canvas* canvas)
{
    // 使用指定颜色清空画布
    Keels_Drawing_CanvasClear(canvas, Keels_Drawing_ColorSetArgb(0xFF, 0x00, 0xFF, 0xFF));
    // 创建一个画刷brush对象
    Keels_Drawing_Brush* brush = Keels_Drawing_BrushCreate();
    Keels_Drawing_BrushSetColor(brush, Keels_Drawing_ColorSetArgb(0xFF, 0xFF, 0x00, 0xFF));
    Keels_Drawing_BrushSetAntiAlias(brush, true);
    // 创建两个path对象
    Keels_Drawing_Path* path = Keels_Drawing_PathCreate();
    Keels_Drawing_Path* pathQuad = Keels_Drawing_PathCreate();
    Keels_Drawing_PathSetFillType(path, Keels_Drawing_PathFillType::KEELS_PATH_FILL_TYPE_WINDING);
    // 按指定方向，向路径添加矩形轮廓
    // x和y源代码执行了位操作,x和y是偶数时执行顺时针,x和y是奇数时执行逆时针.
    constexpr static int kGridCount = 50; // 50 是网格的数量
    constexpr static float kCellSize = static_cast<float>(K_SIZE) / kGridCount;
    constexpr static int kNumPetals = 9;          // 9 是控制点数量
    constexpr static int kEvenOddCheckModulo = 2; // 2 用于在循环中检查索引的奇偶性
    for (int y = 0; y < kGridCount; ++y) {
        Keels_Drawing_PathAddRect(path, 0, y * kCellSize, K_SIZE, (y + 1) * kCellSize,
            (y % kEvenOddCheckModulo == 0) ? Keels_Drawing_PathDirection::KEELS_PATH_DIRECTION_CW
                                           : Keels_Drawing_PathDirection::KEELS_PATH_DIRECTION_CCW);
    } // 0、y * kCellSize、kSize、(y + 1) * kCellSize用于确定垂直矩形的位置和大小
    for (int x = 0; x < kGridCount; ++x) {
        Keels_Drawing_PathAddRect(path, x * kCellSize, 0, (x + 1) * kCellSize, K_SIZE,
            (x % 2 == 0) ? KEELS_PATH_DIRECTION_CW : KEELS_PATH_DIRECTION_CCW); // 2 取偶数
    } // 2 是用于确定水平矩形的位置和大小。
    // 裁剪一个自定义路径，源代码并未说是取交集还是差集DIFFERENCE，这里暂定取交集INTERSECT
    bool doAntiAlias = false;
    Keels_Drawing_CanvasClipPath(canvas, path, Keels_Drawing_CanvasClipOp::KEELS_INTERSECT, doAntiAlias);
    // 画一个二阶贝塞尔圆滑曲线
    Keels_Drawing_PathSetFillType(pathQuad, fType);

    Keels_Drawing_PathMoveTo(pathQuad, 1, 0); // 1、0是贝塞尔曲线的起始坐标
    float n = 2;
    for (int i = 1; i <= kNumPetals; ++i) {
        float c = n * M_PI * (i - 0.5f) / kNumPetals; // 0.5f 曲线参数
        float theta = n * M_PI * i / kNumPetals;
        Keels_Drawing_PathQuadTo(pathQuad, cosf(c) * n, sinf(c) * n, cosf(theta), sinf(theta));
    } // 2 * M_PI、i - .5f、i、kNumPetals用于计算贝塞尔曲线上的控制点,2 是用于PathQuadTo参数控制
    Keels_Drawing_PathClose(pathQuad);
    // 创建矩形对象并将弧添加到路径中
    Keels_Drawing_Rect* rect =
        Keels_Drawing_RectCreate(-.75f, -.75f, .75f, .75f); // -.75f、.75f定义了矩形的左上角和右下角的坐标
    Keels_Drawing_PathAddArc(pathQuad, rect, 0, 360);       // 0、360表示弧的起始角度和扫过角度
    Keels_Drawing_CanvasTranslate(canvas, K_SIZE / 2.f, K_SIZE / 2.f); // K_SIZE / 2.f是用于平移画布的数值

    Keels_Drawing_CanvasScale(canvas, K_SIZE / 3.f, K_SIZE / 3.f); // K_SIZE / 3.f是用于缩放画布的数值
    // 上画布
    Keels_Drawing_CanvasAttachBrush(canvas, brush);
    Keels_Drawing_CanvasDrawPath(canvas, pathQuad);
    // 释放内存
    Keels_Drawing_PathDestroy(path);
    Keels_Drawing_PathDestroy(pathQuad);
    Keels_Drawing_RectDestroy(rect);
    Keels_Drawing_CanvasDetachBrush(canvas);
    Keels_Drawing_BrushDestroy(brush);
    brush = nullptr;
}

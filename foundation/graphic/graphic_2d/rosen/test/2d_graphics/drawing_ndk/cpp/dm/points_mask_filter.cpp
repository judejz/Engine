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

#include "points_mask_filter.h"

#include <bits/alltypes.h>
#include <hilog/log.h>
#include <native_drawing/drawing_filter.h>
#include <native_drawing/drawing_mask_filter.h>
#include <native_drawing/drawing_path_effect.h>
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_rect.h>

#include "test_common.h"

#include "common/log_common.h"

enum {
    K_W = 512,
    K_H = 256,
    N = 30,
};

PointsMaskFilter::PointsMaskFilter()
{
    bitmapWidth_ = K_W;
    bitmapHeight_ = K_H;
    fileName_ = "points_maskfilter"; // 对标 points.cpp
}

// 用例名: pointsmaskfilter 测试 Keels_Drawing_MaskFilterCreateBlur
void PointsMaskFilter::OnTestFunction(Keels_Drawing_Canvas* canvas)
{
    float fRange = 220.0f;   // 点的x坐标范围
    float fOffset = 18.0f;   // 点的x坐标偏移量
    float fRadius = 6.0f;    // 模糊半径
    float fOffsetX = 256.0f; // 画布平移的x坐标量
    float fWidth = 10.0f;
    Keels_Drawing_Point2D pts[N];
    TestRend testRend;
    for (Keels_Drawing_Point2D& p : pts) {
        p.x = testRend.nextF() * fRange + fOffset;
        p.y = testRend.nextF() * fRange + fOffset;
    }

    Keels_Drawing_MaskFilter* maskFilter = Keels_Drawing_MaskFilterCreateBlur(Keels_Drawing_BlurType::KEELS_NORMAL, fRadius, true);

    const Keels_Drawing_PenLineCapStyle caps[] = { Keels_Drawing_PenLineCapStyle::KEELS_LINE_SQUARE_CAP,
        Keels_Drawing_PenLineCapStyle::KEELS_LINE_ROUND_CAP };
    // 创建一个pen对象
    Keels_Drawing_Pen* pen = Keels_Drawing_PenCreate();
    Keels_Drawing_PenSetAntiAlias(pen, true);
    Keels_Drawing_PenSetWidth(pen, fWidth);
    Keels_Drawing_Filter* filter = Keels_Drawing_FilterCreate();
    for (auto cap : caps) {
        Keels_Drawing_PenSetCap(pen, cap);
        Keels_Drawing_FilterSetMaskFilter(filter, maskFilter);
        Keels_Drawing_PenSetFilter(pen, filter);
        Keels_Drawing_PenSetColor(pen, Keels_Drawing_ColorSetArgb(0xFF, 0x00, 0x00, 0x00));

        Keels_Drawing_CanvasAttachPen(canvas, pen);
        Keels_Drawing_CanvasDrawPoints(canvas, Keels_Drawing_PointMode::KEELS_POINT_MODE_POINTS, N, pts);
        Keels_Drawing_FilterSetMaskFilter(filter, nullptr);
        Keels_Drawing_PenSetFilter(pen, filter);
        Keels_Drawing_PenSetColor(pen, Keels_Drawing_ColorSetArgb(0xFF, 0xFF, 0x00, 0x00));

        Keels_Drawing_CanvasAttachPen(canvas, pen);
        Keels_Drawing_CanvasDrawPoints(canvas, Keels_Drawing_PointMode::KEELS_POINT_MODE_POINTS, N, pts);
        Keels_Drawing_CanvasTranslate(canvas, fOffsetX, 0);
    }
    Keels_Drawing_PenDestroy(pen);
    Keels_Drawing_FilterDestroy(filter);
    Keels_Drawing_MaskFilterDestroy(maskFilter);

    DRAWING_LOGI("pointsmaskfilter::OnTestFunction end");
}

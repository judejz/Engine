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
#include "blur_circles.h"

#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_canvas.h>
#include <native_drawing/drawing_filter.h>
#include <native_drawing/drawing_mask_filter.h>
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_point.h>

#include "common/log_common.h"
#include "test_common.h"

BlurCircles::BlurCircles()
{
    bitmapWidth_ = 950;  // 950宽度
    bitmapHeight_ = 950; // 950高度
    fileName_ = "blurcircles";
}

BlurCircles::~BlurCircles() {}

float BlurCircles::ConvertRadiusToSigma(float radius)
{
    const float r = radius > 0 ? 0.57735f * radius + 0.5f : 0.0f;
    return r;
}

void BlurCircles::OnTestFunction(Keels_Drawing_Canvas* canvas)
{
    const float blurRadii[4] = { 1.f, 5.f, 10.f, 20.f };
    const float circleRadii[4] = { 5.f, 10.f, 25.f, 50.f };
    const int loops = 4;
    // 画布保存状态数量
    uint32_t fSaveCount = 0;
    Keels_Drawing_CanvasScale(canvas, 1.5f, 1.5f);
    Keels_Drawing_CanvasTranslate(canvas, 50.f, 50.f); // 50.f距离
    for (int i = 0; i < loops; ++i) {
        // 创建一个模板滤波器
        Keels_Drawing_MaskFilter* mask = Keels_Drawing_MaskFilterCreateBlur(KEELS_NORMAL, ConvertRadiusToSigma(blurRadii[i]), true);
        // 创建一个滤波器对象
        Keels_Drawing_Filter* filter = Keels_Drawing_FilterCreate();
        // 为滤波器设置模板
        Keels_Drawing_FilterSetMaskFilter(filter, mask);
        fSaveCount = Keels_Drawing_CanvasGetSaveCount(canvas);
        Keels_Drawing_CanvasSave(canvas);
        Keels_Drawing_CanvasTranslate(canvas, 0, 150.f * i); // 150.f * i距离

        for (int j = 0; j < loops; ++j) {
            Keels_Drawing_Brush* brush = Keels_Drawing_BrushCreate();
            Keels_Drawing_BrushSetColor(brush, 0xFF000000);
            // 设置画笔滤波器
            Keels_Drawing_BrushSetFilter(brush, filter);
            Keels_Drawing_CanvasAttachBrush(canvas, brush);
            Keels_Drawing_Point* point = Keels_Drawing_PointCreate(50.f, 50.f);
            Keels_Drawing_CanvasSave(canvas);
            // 旋转画布
            Keels_Drawing_CanvasRotate(canvas, j * 22.f, 50.f, 50.f);
            Keels_Drawing_CanvasDrawCircle(canvas, point, circleRadii[j]);
            Keels_Drawing_CanvasRestore(canvas);
            Keels_Drawing_CanvasTranslate(canvas, 150.f, 0); // 150.f距离
            // 释放内存
            Keels_Drawing_CanvasDetachBrush(canvas);
            Keels_Drawing_BrushDestroy(brush);
            Keels_Drawing_PointDestroy(point);
        }
        // 恢复画布状态
        int n = Keels_Drawing_CanvasGetSaveCount(canvas) - fSaveCount;
        for (int j = 0; j < n; ++j) {
            Keels_Drawing_CanvasRestore(canvas);
        }
        // 释放内存
        Keels_Drawing_MaskFilterDestroy(mask);
        Keels_Drawing_FilterDestroy(filter);
    }
}
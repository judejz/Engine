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

#include "mask_filter_test.h"

#include <multimedia/image_framework/image_pixel_map_mdk.h>
#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_filter.h>
#include <native_drawing/drawing_font.h>
#include <native_drawing/drawing_image.h>
#include <native_drawing/drawing_mask_filter.h>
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

void MaskFilterCreateBlur::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    Keels_Drawing_Rect* rect = Keels_Drawing_RectCreate(0, 0, 100, 100); // 0, 0, 100, 100 创建矩形
    // 创建画刷brush对象
    Keels_Drawing_Brush* brush = Keels_Drawing_BrushCreate();
    Keels_Drawing_BrushSetAntiAlias(brush, true);
    // 创建一个滤波器对象
    Keels_Drawing_Filter* filter = Keels_Drawing_FilterCreate();
    // 创建一个模板滤波器
    Keels_Drawing_MaskFilter* maskFilter;
    for (int i = 0; i < testCount_; i++) {
        float sigma = 10.f; // 10.f 高斯模糊的标准偏差
        maskFilter = Keels_Drawing_MaskFilterCreateBlur(Keels_Drawing_BlurType::KEELS_NORMAL, sigma, true);
    }
    // 为滤波器设置模板
    Keels_Drawing_FilterSetMaskFilter(filter, maskFilter);
    // 设置画笔滤波器
    Keels_Drawing_BrushSetFilter(brush, filter);
    Keels_Drawing_CanvasAttachBrush(canvas, brush);
    // 上画布
    Keels_Drawing_CanvasDrawOval(canvas, rect);
    // 释放
    Keels_Drawing_MaskFilterDestroy(maskFilter);
    Keels_Drawing_CanvasDetachBrush(canvas);
    Keels_Drawing_RectDestroy(rect);
    Keels_Drawing_FilterDestroy(filter);
    Keels_Drawing_BrushDestroy(brush);
}
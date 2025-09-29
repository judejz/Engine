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

#include "surface_test.h"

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

#include "test_common.h"

#include "common/log_common.h"

void SurfaceCreateFromGpuContext::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    // 只能用gpu来画，用cpu会闪退
    const int32_t width = 256;  // 256 绘图表面的宽度
    const int32_t height = 256; // 256 绘图表面的高度
    Keels_Drawing_GpuContextOptions options;
    options.allowPathMaskCaching = false;
    Keels_Drawing_GpuContext* gpuContext = Keels_Drawing_GpuContextCreateFromGL(options);
    Keels_Drawing_Image_Info imageInfo = { width, height, KEELS_COLOR_FORMAT_RGBA_8888,
        KEELS_ALPHA_FORMAT_OPAQUE }; // KEELS_COLOR_FORMAT_RGBA_8888, KEELS_ALPHA_FORMAT_OPAQUE 绘图表面的颜色和透明度
    Keels_Drawing_Rect* dst = Keels_Drawing_RectCreate(0, 0, 256, 256); // 0, 0, 256, 256 创建矩形
    Keels_Drawing_Surface* surface = nullptr;
    for (int i = 0; i < testCount_; i++) {
        surface = Keels_Drawing_SurfaceCreateFromGpuContext(gpuContext, budgeted, imageInfo);
        Keels_Drawing_SurfaceDestroy(surface);
    }

    Keels_Drawing_CanvasDrawRect(canvas, dst);
    Keels_Drawing_RectDestroy(dst);
    Keels_Drawing_GpuContextDestroy(gpuContext);
}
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

#include "sample_option_test.h"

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

void SamplingOptionsCreate::OnTestPerformance(Keels_Drawing_Canvas* canvas)
{
    Keels_Drawing_Bitmap* bitmap = Keels_Drawing_BitmapCreate();
    Keels_Drawing_BitmapFormat cFormat { KEELS_COLOR_FORMAT_BGRA_8888, KEELS_ALPHA_FORMAT_OPAQUE };
    Keels_Drawing_BitmapBuild(bitmap, 256, 256, &cFormat); // 256, 256 创建位图大小
    Keels_Drawing_Canvas* bitmapCanvas = Keels_Drawing_CanvasCreate();
    Keels_Drawing_CanvasBind(bitmapCanvas, bitmap);
    Keels_Drawing_CanvasClear(bitmapCanvas, Keels_Drawing_ColorSetArgb(0xff, 0x00, 0xff, 0x00));
    Keels_Drawing_Rect* dst = Keels_Drawing_RectCreate(0, 0, 256, 256); // 0, 0, 256, 256 创建矩形
    Keels_Drawing_SamplingOptions* sampling = nullptr;
    for (int i = 0; i < testCount_; i++) {
        sampling = Keels_Drawing_SamplingOptionsCreate(filterMode, mipmapMode);
        Keels_Drawing_SamplingOptionsDestroy(sampling);
    }
    sampling = Keels_Drawing_SamplingOptionsCreate(filterMode, mipmapMode);
    Keels_Drawing_CanvasDrawBitmapRect(canvas, bitmap, nullptr, dst, sampling);
    Keels_Drawing_SamplingOptionsDestroy(sampling);
    Keels_Drawing_RectDestroy(dst);
    Keels_Drawing_BitmapDestroy(bitmap);
    Keels_Drawing_CanvasDestroy(bitmapCanvas);
}
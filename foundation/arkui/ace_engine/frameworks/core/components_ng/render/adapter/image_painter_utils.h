/*
 * Copyright (c) 2023 Huawei Device Co., Ltd.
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

#ifndef FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_RENDER_ADAPTER_IMAGE_PAINTER_UTILS_H
#define FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_RENDER_ADAPTER_IMAGE_PAINTER_UTILS_H

#ifndef USE_ROSEN_DRAWING
#include "include/core/SkPaint.h"
#include "include/core/SkPoint.h"
#include "include/core/SkSamplingOptions.h"
#endif

#include "core/components_ng/render/canvas_image.h"
#ifdef USE_ROSEN_DRAWING
#include "core/components_ng/render/drawing.h"
#endif
#ifdef OHOS_FUSION_MODE
#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_color_filter.h>
#include <native_drawing/drawing_filter.h>
#include <native_drawing/drawing_sampling_options.h>
#endif

namespace Keels::Ace::NG {
class ImagePainterUtils {
public:
    static constexpr uint8_t RADIUS_POINTS_SIZE = 4;
#ifndef USE_ROSEN_DRAWING
    static std::unique_ptr<SkVector[]> ToSkRadius(const BorderRadiusArray& radiusXY);
    static void ClipRRect(RSCanvas& canvas, const RSRect& dstRect, const BorderRadiusArray& radiusXY);

    static void AddFilter(SkPaint& paint, SkSamplingOptions& options, const ImagePaintConfig& config);
#else
    static std::unique_ptr<RSPoint[]> ToRSRadius(const BorderRadiusArray& radiusXY);
    static void ClipRRect(RSCanvas& canvas, const RSRect& dstRect, const BorderRadiusArray& radiusXY);
    static void AddFilter(RSBrush& brush, RSSamplingOptions& options, const ImagePaintConfig& config);
#ifdef OHOS_FUSION_MODE
    static void AddFilter(OH_Drawing_Brush* brush, OH_Drawing_SamplingOptions*& options, OH_Drawing_Filter*& filter,
        OH_Drawing_ColorFilter*& colorFilter, const ImagePaintConfig& config);
#endif
#endif
};
} // namespace Keels::Ace::NG

#endif // FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_RENDER_ADAPTER_IMAGE_PAINTER_UTILS_H

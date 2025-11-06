/*
 * Copyright (c) 2021-2023 Huawei Device Co., Ltd.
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

#ifndef FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_CUSTOM_PAINT_ROSEN_RENDER_CUSTOM_PAINT_H
#define FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_CUSTOM_PAINT_ROSEN_RENDER_CUSTOM_PAINT_H

#include "modules/svg/include/SkSVGDOM.h"

#ifndef USE_GRAPHIC_TEXT_GINE
#include "txt/paragraph.h"
#else
#include "rosen_text/text_style.h"
#include "rosen_text/typography.h"
#endif
#ifndef USE_ROSEN_DRAWING
#include "include/core/SkBitmap.h"
#include "include/core/SkCanvas.h"
#include "include/core/SkPaint.h"
#include "include/core/SkPath.h"
#endif

#include "base/utils/measure_util.h"
#include "core/components/custom_paint/offscreen_canvas.h"
#include "core/components/custom_paint/render_custom_paint.h"
#include "core/image/image_object.h"
#include "core/image/image_provider.h"
#include "core/image/image_source_info.h"

namespace Keels::Ace {
class RosenRenderCustomPaint {
public:
    static double MeasureTextInner(const MeasureContext& context);
    static Size MeasureTextSizeInner(const MeasureContext& context);
    static bool IsApplyIndent(const MeasureContext& context, double& indent);
    static void ApplyLineHeightInNumUnit(const MeasureContext& context, Rosen::TextStyle& txtStyle);
};
} // namespace Keels::Ace
#endif // FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_CUSTOM_PAINT_ROSEN_RENDER_CUSTOM_PAINT_H

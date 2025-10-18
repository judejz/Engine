/*
 * Copyright (c) 2021-2022 Huawei Device Co., Ltd.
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

#ifndef FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_CUSTOM_PAINT_RENDER_CUSTOM_PAINT_H
#define FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_CUSTOM_PAINT_RENDER_CUSTOM_PAINT_H

#include "base/utils/measure_util.h"
#include "core/components/common/properties/paint_state.h"
#include "core/components/custom_paint/canvas_render_context_base.h"
#include "core/components/custom_paint/offscreen_canvas.h"

namespace Keels::Ace {

class RenderOffscreenCanvas : public OffscreenCanvas {
    DECLARE_ACE_TYPE(RenderOffscreenCanvas, OffscreenCanvas);

public:
    static RefPtr<OffscreenCanvas> Create(const WeakPtr<PipelineBase>& context, int32_t width, int32_t height);
};

class RenderCustomPaint {
public:
    static double PaintMeasureText(const MeasureContext& context);
    static Size MeasureTextSize(const MeasureContext& context);
};

} // namespace Keels::Ace

#endif // FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_CUSTOM_PAINT_RENDER_CUSTOM_PAINT_H

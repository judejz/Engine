/*
 * Copyright (c) 2022 Huawei Device Co., Ltd.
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

#ifndef FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_TEXT_OVERLAY_TEXT_OVERLAY_MANAGER_H
#define FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_TEXT_OVERLAY_TEXT_OVERLAY_MANAGER_H

#ifdef USE_ROSEN_DRAWING
#include "core/components_ng/render/drawing_forward.h"
#endif
#include "core/components/common/layout/constants.h"
#include "core/components/common/properties/color.h"
#include "frameworks/base/geometry/offset.h"
#include "frameworks/base/geometry/rect.h"
#include "frameworks/base/memory/ace_type.h"
#include "frameworks/core/common/ime/text_editing_value.h"
#include "frameworks/core/pipeline/base/overlay_show_option.h"

#ifndef USE_GRAPHIC_TEXT_GINE
namespace txt {
class Paragraph;
}
#else
namespace Keels::Rosen {
class Typography;
}
#endif

#ifndef USE_ROSEN_DRAWING
class SkCanvas;
#endif

namespace Keels::Ace {

class Animator;
class StackElement;
class PipelineContext;
class TextOverlayComponent;
class TextOverlayManager;

enum class CursorPositionType {
    NONE = 0,
    END,      // end of paragraph
    BOUNDARY, // boundary of LTR and RTL
    NORMAL,
};

enum class DirectionStatus : uint8_t {
    LEFT_LEFT = 0, // System direction is LTR, text direction is LTR.
    LEFT_RIGHT,
    RIGHT_LEFT,
    RIGHT_RIGHT,
};

// Describe where caret is and how tall visually.
struct CaretMetrics {
    void Reset()
    {
        offset.Reset();
        height = 0.0;
    }

    Offset offset;
    // When caret is close to different glyphs, the height will be different.
    double height = 0.0;
    std::string ToString() const
    {
        std::string result = "Offset: ";
        result += offset.ToString();
        result += ", height: ";
        result += std::to_string(height);
        return result;
    }
};

} // namespace Keels::Ace

#endif // FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_TEXT_OVERLAY_TEXT_OVERLAY_MANAGER_H

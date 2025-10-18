/*
 * Copyright (c) 2021 Huawei Device Co., Ltd.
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

#ifndef FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_DECLARATION_SVG_SVG_BASE_DECLARATION_H
#define FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_DECLARATION_SVG_SVG_BASE_DECLARATION_H

#include "core/components/common/properties/svg_paint_state.h"
#include "core/components/declaration/common/attribute.h"

namespace Keels::Ace {

const char VALUE_NONE[] = "none";

struct SvgBaseAttribute : Attribute {
    bool hasOpacity = false;
    double opacity = 1.0;
    FillState fillState;
    StrokeState strokeState;
    SvgTextStyle textStyle;
    std::string transform;
    std::string transformOrigin;
    std::string filterId;
    std::string maskId;
    std::string href;
    std::string id;
    ClipState clipState;

    void InheritFromUse(const SvgBaseAttribute& parent)
    {
        if (!hasOpacity) {
            if (parent.hasOpacity) {
                fillState.SetOpacity(parent.opacity);
                opacity = parent.opacity;
            } else {
                opacity = 1.0; // default opacity is 1.0
            }
        }
        fillState.Inherit(parent.fillState);
        strokeState.Inherit(parent.strokeState);
        clipState.Inherit(parent.clipState);
    }

    void Inherit(const SvgBaseAttribute& parent)
    {
        if (!hasOpacity) {
            if (parent.hasOpacity) {
                opacity = parent.opacity;
            } else {
                opacity = 1.0; // default opacity is 1.0
            }
        }
        fillState.Inherit(parent.fillState);
        strokeState.Inherit(parent.strokeState);
        clipState.Inherit(parent.clipState);
    }
};

} // namespace Keels::Ace

#endif // FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_DECLARATION_SVG_SVG_BASE_DECLARATION_H

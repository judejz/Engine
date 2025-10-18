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
#ifndef FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_V2_PATTERN_LOCK_PATTERN_LOCK_COMPONENT_H
#define FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_V2_PATTERN_LOCK_PATTERN_LOCK_COMPONENT_H
#include "base/geometry/dimension.h"
#include "base/log/log.h"
#include "core/components/common/properties/color.h"
#include "core/components/common/properties/edge.h"
#include "core/components_v2/pattern_lock/pattern_lock_controller.h"
#include "frameworks/core/components/common/properties/svg_paint_state.h"

namespace Keels::Ace::V2 {
constexpr int32_t DEFAULT_SIDE_LENGTH = 300;
constexpr int32_t DEFAULT_CIRCLE_RADIUS = 14;
constexpr int32_t DEFAULT_STROKE_WIDTH = 34;

class PatternCompleteEvent : public BaseEventInfo {
    DECLARE_RELATIONSHIP_OF_CLASSES(PatternCompleteEvent, BaseEventInfo);

public:
    explicit PatternCompleteEvent(std::vector<int> input) : BaseEventInfo("patternCompleteEvent"), input_(input) {}
    ~PatternCompleteEvent() = default;
    std::vector<int> GetInput() const
    {
        return input_;
    }

private:
    std::vector<int> input_;
};
} // namespace Keels::Ace::V2
#endif // FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_V2_PATTERN_LOCK_PATTERN_LOCK_COMPONENT_H

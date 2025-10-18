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

#ifndef FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_SLIDER_RENDER_SLIDER_H
#define FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_SLIDER_RENDER_SLIDER_H

#include <functional>

#include "core/animation/animator.h"
#include "core/animation/curve_animation.h"

namespace Keels::Ace {

enum class SliderEvent {
    MOVE_START = 0,
    MOVE_MOVING = 1,
    MOVE_END = 2,
    CLICK = 3,
    ACCESSIBILITY = 4,
    FOCUS = 5,
};

using TouchRegionPoint = Offset;
using Vertex = Offset;

// The region layout is shown below, and only needs two point can settle the rectangle.
//   (0,0)------------(10,0)
//        |          |
//        |    .(5,5)|
//        |          |
//  (0,10)------------(10,10)
class TouchRegion {
public:
    TouchRegion() = default;
    TouchRegion(TouchRegionPoint topLeftPoint, TouchRegionPoint bottomRightPoint)
        : bottomRightPoint_(bottomRightPoint), topLeftPoint_(topLeftPoint)
    {}
    ~TouchRegion() = default;

    bool ContainsInRegion(double x, double y)
    {
        return LessOrEqual(topLeftPoint_.GetX(), x) && LessOrEqual(topLeftPoint_.GetY(), y) &&
               GreatOrEqual(bottomRightPoint_.GetX(), x) && GreatOrEqual(bottomRightPoint_.GetY(), y);
    }

private:
    TouchRegionPoint bottomRightPoint_;
    TouchRegionPoint topLeftPoint_;
};

} // namespace Keels::Ace

#endif // FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_SLIDER_RENDER_SLIDER_H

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

#include "bridge/cj_frontend/cppview/gesture.h"

#include <cinttypes>

#include "bridge/declarative_frontend/view_stack_processor.h"
#include "core/gestures/gesture_group.h"
#include "core/gestures/long_press_gesture.h"
#include "core/gestures/pan_gesture.h"
#include "core/gestures/parallel_recognizer.h"
#include "core/gestures/pinch_gesture.h"
#include "core/gestures/rotation_gesture.h"
#include "core/gestures/slide_gesture.h"
#include "core/gestures/tap_gesture.h"

namespace OHOS::Ace::Framework {

NativePanGestureOption::NativePanGestureOption(int32_t fingers, const PanDirection& panDirection, double distance)
    : FFIData()
{
    RefPtr<PanGestureOption> option = AceType::MakeRefPtr<PanGestureOption>();
    SetPanGestureOption(option);
    SetDirection(panDirection);
    SetDistance(distance);
    SetFingers(fingers);
    LOGI("NativePanGestureOption constructed: %{public}" PRId64, GetID());
}

NativePanGestureOption::~NativePanGestureOption()
{
    LOGI("NativePanGestureOption Destroyed: %{public}" PRId64, GetID());
}

void NativePanGestureOption::SetDirection(const PanDirection& panDirection)
{
    if (!panGestureOption_) {
        LOGE("NativePanGestureOption: Native panGestureOption_ is nullptr");
        return;
    }
    panGestureOption_->SetDirection(panDirection);
}

void NativePanGestureOption::SetDistance(double distance)
{
    if (!panGestureOption_) {
        LOGE("NativePanGestureOption: Native panGestureOption_ is nullptr");
        return;
    }
    panGestureOption_->SetDistance(distance);
}

void NativePanGestureOption::SetFingers(int32_t fingers)
{
    if (!panGestureOption_) {
        LOGE("NativePanGestureOption: Native panGestureOption_ is nullptr");
        return;
    }
    panGestureOption_->SetFingers(fingers);
}

} // namespace OHOS::Ace::Framework

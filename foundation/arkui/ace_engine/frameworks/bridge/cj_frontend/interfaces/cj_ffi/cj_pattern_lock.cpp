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
#include "bridge/cj_frontend/interfaces/cj_ffi/cj_pattern_lock.h"

#include <cinttypes>

#include "cj_lambda.h"
#include "bridge/cj_frontend/interfaces/cj_ffi/cj_view_abstract_ffi.h"
#include "bridge/cj_frontend/interfaces/cj_ffi/utils.h"
#include "core/components_ng/pattern/patternlock/patternlock_model_ng.h"
#include "core/components_v2/pattern_lock/pattern_lock_component.h"

using namespace Keels::Ace;
using namespace Keels::FFI;
using namespace Keels::Ace::Framework;

// clang-format off
IF_PATTERNLOCK_SUPPORTED(
    namespace Keels::Ace::Framework {
    NativePatternLockController::NativePatternLockController() : FFIData()
    {
        LOGI("Native NativePatternLockController constructed: %{public}" PRId64, GetID());
    }

    void NativePatternLockController::Reset()
    {
        if (controller_) {
            controller_->Reset();
        }
    }
    } // namespace Keels::Ace::Framework
)
// clang-format on

extern "C" {
void FfiOHOSAceFrameworkPatternLockCreate(int64_t controllerId)
{
    // clang-format off
    IF_PATTERNLOCK_SUPPORTED(
        auto patternLock = PatternLockModel::GetInstance()->Create();
        auto controller = FFIData::GetData<NativePatternLockController>(controllerId);
        if (controller) {
            controller->SetController(patternLock);
        } else {
            LOGE("patternLockControllerId is invalid");
        }
    )
    // clang-format on
}
void FfiOHOSAceFrameworkPatternLockOnPatternComplete(void (*callback)(VectorInt32Handle array))
{
    // clang-format off
    IF_PATTERNLOCK_SUPPORTED(
        auto onPatternComplete = [ffiCallback = CJLambda::Create(callback)](const BaseEventInfo* event) {
            const auto* eventInfo = TypeInfoHelper::DynamicCast<V2::PatternCompleteEvent>(event);
            if (!eventInfo) {
                return;
            }
            auto vectorC = eventInfo->GetInput();
            ffiCallback(&vectorC);
        };
        PatternLockModel::GetInstance()->SetPatternComplete(std::move(onPatternComplete));
    )
    // clang-format on
}
void FfiOHOSAceFrameworkPatternLockSelectedColor(uint32_t color)
{
    // clang-format off
    IF_PATTERNLOCK_SUPPORTED(
        PatternLockModel::GetInstance()->SetSelectedColor(Color(color));
    )
    // clang-format on
}
void FfiOHOSAceFrameworkPatternLockAutoReset(bool value)
{
    // clang-format off
    IF_PATTERNLOCK_SUPPORTED(
        PatternLockModel::GetInstance()->SetAutoReset(value);
    )
    // clang-format on
}
void FfiOHOSAceFrameworkPatternLockPathColor(uint32_t color)
{
    // clang-format off
    IF_PATTERNLOCK_SUPPORTED(
        PatternLockModel::GetInstance()->SetPathColor(Color(color));
    )
    // clang-format on
}
void FfiOHOSAceFrameworkPatternLockActiveColor(uint32_t color)
{
    // clang-format off
    IF_PATTERNLOCK_SUPPORTED(
        PatternLockModel::GetInstance()->SetActiveColor(Color(color));
    )
    // clang-format on
}
void FfiOHOSAceFrameworkPatternLockRegularColor(uint32_t color)
{
    // clang-format off
    IF_PATTERNLOCK_SUPPORTED(
        PatternLockModel::GetInstance()->SetRegularColor(Color(color));
    )
    // clang-format on
}
void FfiOHOSAceFrameworkPatternLockCircleRadius(double value, int32_t unit)
{
    // clang-format off
    IF_PATTERNLOCK_SUPPORTED(
        PatternLockModel::GetInstance()->SetCircleRadius(Dimension(value, static_cast<DimensionUnit>(unit)));
    )
    // clang-format on
}
void FfiOHOSAceFrameworkPatternLockSideLength(double value, int32_t unit)
{
    // clang-format off
    IF_PATTERNLOCK_SUPPORTED(
        PatternLockModel::GetInstance()->SetSideLength(Dimension(value, static_cast<DimensionUnit>(unit)));
    )
    // clang-format on
}
void FfiOHOSAceFrameworkPatternLockStrokeWidth(double value, int32_t unit)
{
    // clang-format off
    IF_PATTERNLOCK_SUPPORTED(
        PatternLockModel::GetInstance()->SetStrokeWidth(Dimension(value, static_cast<DimensionUnit>(unit)));
    )
    // clang-format on
}
int64_t FfiOHOSAceFrameworkPatternLockControllerCreate()
{
    // clang-format off
    IF_PATTERNLOCK_SUPPORTED(
        auto controller = FFIData::Create<NativePatternLockController>();
        return controller->GetID();
    )
    // clang-format on
}
void FfiOHOSAceFrameworkPatternLockControllerReset(int64_t selfID)
{
    // clang-format off
    IF_PATTERNLOCK_SUPPORTED(
        auto self = FFIData::GetData<NativePatternLockController>(selfID);
        if (self) {
            self->Reset();
        } else {
            LOGE("invalid pattern lock controller id");
        }
    )
    // clang-format on
}
}
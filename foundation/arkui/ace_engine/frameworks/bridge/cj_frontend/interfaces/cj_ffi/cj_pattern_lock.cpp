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

#include "cj_fn_invoker.h"
#include "cj_lambda.h"
#include "bridge/cj_frontend/interfaces/cj_ffi/cj_view_abstract_ffi.h"
#include "bridge/cj_frontend/interfaces/cj_ffi/utils.h"
#include "core/components_ng/pattern/patternlock/patternlock_model_ng.h"
#include "core/components_v2/pattern_lock/pattern_lock_component.h"

using namespace Keels::Ace;
using namespace Keels::FFI;
using namespace Keels::Ace::Framework;

#ifdef PATTERNLOCK_SUPPORTED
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
#endif

extern "C" {
void FfiOHOSAceFrameworkPatternLockCreate(int64_t controllerId)
{
#ifdef PATTERNLOCK_SUPPORTED
    auto patternLock = PatternLockModel::GetInstance()->Create();
    auto controller = FFIData::GetData<NativePatternLockController>(controllerId);
    if (controller) {
        controller->SetController(patternLock);
    } else {
        LOGE("patternLockControllerId is invalid");
    }
#endif
}
void FfiOHOSAceFrameworkPatternLockOnPatternComplete(void (*callback)(VectorInt32Handle array))
{
#ifdef PATTERNLOCK_SUPPORTED
    auto onPatternComplete = [ffiCallback = CJLambda::Create(callback)](const BaseEventInfo* event) {
        const auto* eventInfo = TypeInfoHelper::DynamicCast<V2::PatternCompleteEvent>(event);
        if (!eventInfo) {
            return;
        }
        auto vectorC = eventInfo->GetInput();
        ffiCallback(&vectorC);
    };
    PatternLockModel::GetInstance()->SetPatternComplete(std::move(onPatternComplete));
#endif
}
void FfiOHOSAceFrameworkPatternLockSelectedColor(uint32_t color)
{
#ifdef PATTERNLOCK_SUPPORTED
    PatternLockModel::GetInstance()->SetSelectedColor(Color(color));
#endif
}
void FfiOHOSAceFrameworkPatternLockAutoReset(bool value)
{
#ifdef PATTERNLOCK_SUPPORTED
    PatternLockModel::GetInstance()->SetAutoReset(value);
#endif
}
void FfiOHOSAceFrameworkPatternLockPathColor(uint32_t color)
{
#ifdef PATTERNLOCK_SUPPORTED
    PatternLockModel::GetInstance()->SetPathColor(Color(color));
#endif
}
void FfiOHOSAceFrameworkPatternLockActiveColor(uint32_t color)
{
#ifdef PATTERNLOCK_SUPPORTED
    PatternLockModel::GetInstance()->SetActiveColor(Color(color));
#endif
}
void FfiOHOSAceFrameworkPatternLockRegularColor(uint32_t color)
{
#ifdef PATTERNLOCK_SUPPORTED
    PatternLockModel::GetInstance()->SetRegularColor(Color(color));
#endif
}
void FfiOHOSAceFrameworkPatternLockCircleRadius(double value, int32_t unit)
{
#ifdef PATTERNLOCK_SUPPORTED
    PatternLockModel::GetInstance()->SetCircleRadius(Dimension(value, static_cast<DimensionUnit>(unit)));
#endif
}
void FfiOHOSAceFrameworkPatternLockSideLength(double value, int32_t unit)
{
#ifdef PATTERNLOCK_SUPPORTED
    PatternLockModel::GetInstance()->SetSideLength(Dimension(value, static_cast<DimensionUnit>(unit)));
#endif
}
void FfiOHOSAceFrameworkPatternLockStrokeWidth(double value, int32_t unit)
{
#ifdef PATTERNLOCK_SUPPORTED
    PatternLockModel::GetInstance()->SetStrokeWidth(Dimension(value, static_cast<DimensionUnit>(unit)));
#endif
}
int64_t FfiOHOSAceFrameworkPatternLockControllerCreate()
{
#ifdef PATTERNLOCK_SUPPORTED
    auto controller = FFIData::Create<NativePatternLockController>();
    return controller->GetID();
#endif
}
void FfiOHOSAceFrameworkPatternLockControllerReset(int64_t selfID)
{
#ifdef PATTERNLOCK_SUPPORTED
    auto self = FFIData::GetData<NativePatternLockController>(selfID);
    if (self) {
        self->Reset();
    } else {
        LOGE("invalid pattern lock controller id");
    }
#endif
}
void FfiOHOSAceFrameworkPatternLockonDotConnect(int64_t callbackId)
{
#ifdef PATTERNLOCK_SUPPORTED
    auto* invoker = CJFFIFnInvoker::GetInstance();
    if (!invoker->CJFuncsLoaded() || !invoker->GetCJFuncs().atCOHOSFFICallbackInvoker) {
        auto onDotConnect = [](int32_t /* dotIndex */) {};
        PatternLockModel::GetInstance()->SetDotConnect(std::move(onDotConnect));
        return;
    }
    auto onDotConnect = [callbackId, invoker](int32_t dotIndex) {
        int32_t arg = dotIndex;
        void* argv[1] = { &arg };
        invoker->InvokeLambda(callbackId, 1, argv, nullptr);
    };
    PatternLockModel::GetInstance()->SetDotConnect(std::move(onDotConnect));
#endif
}

void FfiOHOSAceFrameworkPatternLockActivateCircleStyle(CJCircleStyleOptions options)
{
#ifdef PATTERNLOCK_SUPPORTED
    PatternLockModel::GetInstance()->SetActiveCircleColor(Color(options.color));
    PatternLockModel::GetInstance()->SetActiveCircleRadius(
        Dimension(options.radius, static_cast<DimensionUnit>(options.radiusUnit)));
    PatternLockModel::GetInstance()->SetEnableWaveEffect(options.enableWaveEffect);
#endif
}

void FfiOHOSAceFrameworkPatternLockControllerSetChallengeResult(int64_t selfID, int64_t challengeResult)
{
#ifdef PATTERNLOCK_SUPPORTED
    auto self = FFIData::GetData<NativePatternLockController>(selfID);
    if (self) {
        V2::PatternLockChallengeResult result = (challengeResult == 0)
            ? V2::PatternLockChallengeResult::CORRECT
            : V2::PatternLockChallengeResult::WRONG;
        self->SetChallengeResult(result);
    } else {
        LOGE("invalid pattern lock controller id");
    }
#endif
}
}
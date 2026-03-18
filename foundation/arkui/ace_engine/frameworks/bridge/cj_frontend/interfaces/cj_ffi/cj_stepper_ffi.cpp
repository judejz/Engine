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

#include "bridge/cj_frontend/interfaces/cj_ffi/cj_stepper_ffi.h"

#include "cj_lambda.h"
#include "bridge/cj_frontend/interfaces/cj_ffi/cj_view_abstract_ffi.h"
#include "bridge/cj_frontend/interfaces/cj_ffi/utils.h"
#ifdef STEPPER_SUPPORTED
#include "core/components_ng/pattern/stepper/stepper_model_ng.h"
#endif

using namespace Keels::Ace;
using namespace Keels::Ace::Framework;

extern "C" {
void FfiOHOSAceFrameworkStepperCreate(uint32_t value)
{
#ifdef STEPPER_SUPPORTED
    StepperModel::GetInstance()->Create(value);
#endif
}

void FfiOHOSAceFrameworkStepperOnFinish(int64_t callback)
{
#ifdef STEPPER_SUPPORTED
    if (callback == 0) {
        return;
    }
    auto callbackFunc = reinterpret_cast<void (*)()>(callback);
    StepperModel::GetInstance()->SetOnFinish(CJLambda::Create(callbackFunc));
#endif
}

void FfiOHOSAceFrameworkStepperOnSkip(int64_t callback)
{
#ifdef STEPPER_SUPPORTED
    if (callback == 0) {
        return;
    }
    auto callbackFunc = reinterpret_cast<void (*)()>(callback);
    StepperModel::GetInstance()->SetOnSkip(CJLambda::Create(callbackFunc));
#endif
}

void FfiOHOSAceFrameworkStepperOnChange(int64_t callback)
{
#ifdef STEPPER_SUPPORTED
    if (callback == 0) {
        return;
    }
    auto callbackFunc = reinterpret_cast<void (*)(int32_t, int32_t)>(callback);
    StepperModel::GetInstance()->SetOnChange(CJLambda::Create(callbackFunc));
#endif
}

void FfiOHOSAceFrameworkStepperOnNext(int64_t callback)
{
#ifdef STEPPER_SUPPORTED
    if (callback == 0) {
        return;
    }
    auto callbackFunc = reinterpret_cast<void (*)(int32_t, int32_t)>(callback);
    StepperModel::GetInstance()->SetOnNext(CJLambda::Create(callbackFunc));
#endif
}

void FfiOHOSAceFrameworkStepperOnPrevious(int64_t callback)
{
#ifdef STEPPER_SUPPORTED
    if (callback == 0) {
        return;
    }
    auto callbackFunc = reinterpret_cast<void (*)(int32_t, int32_t)>(callback);
    StepperModel::GetInstance()->SetOnPrevious(CJLambda::Create(callbackFunc));
#endif
}
}

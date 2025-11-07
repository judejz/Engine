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
#include "core/components_ng/components_support.h"
#ifdef STEPPER_SUPPORTED
#include "core/components_ng/pattern/stepper/stepper_model_ng.h"
#endif

using namespace Keels::Ace;
using namespace Keels::Ace::Framework;

extern "C" {
void FfiOHOSAceFrameworkStepperCreate(uint32_t value)
{
    // clang-format off
    IF_STEPPER_SUPPORTED(
        StepperModel::GetInstance()->Create(value);
    )
    // clang-format on
}

void FfiOHOSAceFrameworkStepperOnFinish(void (*callback)())
{
    // clang-format off
    IF_STEPPER_SUPPORTED(
        StepperModel::GetInstance()->SetOnFinish(CJLambda::Create(callback));
    )
    // clang-format on
}

void FfiOHOSAceFrameworkStepperOnSkip(void (*callback)())
{
    // clang-format off
    IF_STEPPER_SUPPORTED(
        StepperModel::GetInstance()->SetOnSkip(CJLambda::Create(callback));
    )
    // clang-format on
}

void FfiOHOSAceFrameworkStepperOnChange(void (*callback)(int32_t prevIndex, int32_t index))
{
    // clang-format off
    IF_STEPPER_SUPPORTED(
        StepperModel::GetInstance()->SetOnChange(CJLambda::Create(callback));
    )
    // clang-format on
}

void FfiOHOSAceFrameworkStepperOnNext(void (*callback)(int32_t index, int32_t pendingIndex))
{
    // clang-format off
    IF_STEPPER_SUPPORTED(
        StepperModel::GetInstance()->SetOnNext(CJLambda::Create(callback));
    )
    // clang-format on
}

void FfiOHOSAceFrameworkStepperOnPrevious(void (*callback)(int32_t index, int32_t pendingIndex))
{
    // clang-format off
    IF_STEPPER_SUPPORTED(
        StepperModel::GetInstance()->SetOnPrevious(CJLambda::Create(callback));
    )
    // clang-format on
}
}

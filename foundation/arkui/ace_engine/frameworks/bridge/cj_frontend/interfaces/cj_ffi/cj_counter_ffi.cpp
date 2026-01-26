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

#include "bridge/cj_frontend/interfaces/cj_ffi/cj_counter_ffi.h"

#include "cj_lambda.h"
#include "bridge/cj_frontend/interfaces/cj_ffi/cj_view_abstract_ffi.h"
#ifdef COUNTER_SUPPORTED
#include "core/components_ng/pattern/counter/counter_model.h"
#include "core/components_ng/pattern/counter/counter_model_ng.h"
#endif

using namespace Keels::Ace;
using namespace Keels::Ace::Framework;

extern "C" {
void FfiOHOSAceFrameworkCounterCreate()
{
#ifdef COUNTER_SUPPORTED
    if (CounterModel::GetInstance() != nullptr) {
        CounterModel::GetInstance()->Create();
    } else {
        LOGE( "Counter Instance is null");
    }
#endif
}

void FfiOHOSAceFrameworkCounterSetWidth(double value, int32_t unit)
{
#ifdef COUNTER_SUPPORTED
    Dimension dValue(value, static_cast<DimensionUnit>(unit));
    if (LessNotEqual(dValue.Value(), 0.0)) {
        dValue.SetValue(0.0);
    }
    if (CounterModel::GetInstance() != nullptr) {
        CounterModel::GetInstance()->SetWidth(dValue);
    } else {
        LOGE( "Counter Instance is null");
    }
#endif
}

void FfiOHOSAceFrameworkCounterSetHeight(double value, int32_t unit)
{
#ifdef COUNTER_SUPPORTED
    Dimension dValue(value, static_cast<DimensionUnit>(unit));
    if (LessNotEqual(dValue.Value(), 0.0)) {
        dValue.SetValue(0.0);
    }
    if (CounterModel::GetInstance() != nullptr) {
        CounterModel::GetInstance()->SetHeight(dValue);
    } else {
        LOGE( "Counter Instance is null");
    }
#endif
}

void FfiOHOSAceFrameworkCounterSetSize(double width, int32_t widthUnit, double height, int32_t heightUnit)
{
#ifdef COUNTER_SUPPORTED
    FfiOHOSAceFrameworkCounterSetWidth(width, widthUnit);
    FfiOHOSAceFrameworkCounterSetHeight(height, heightUnit);
#endif
}

void FfiOHOSAceFrameworkCounterSetControlWidth(double value, int32_t unit)
{
#ifdef COUNTER_SUPPORTED
    Dimension dValue(value, static_cast<DimensionUnit>(unit));
    if (LessNotEqual(dValue.Value(), 0.0)) {
        dValue.SetValue(0.0);
    }
    if (CounterModel::GetInstance() != nullptr) {
        CounterModel::GetInstance()->SetControlWidth(dValue);
    } else {
        LOGE( "Counter Instance is null");
    }
#endif
}

void FfiOHOSAceFrameworkCounterSetStateChange(bool state)
{
#ifdef COUNTER_SUPPORTED
    if (CounterModel::GetInstance() != nullptr) {
        CounterModel::GetInstance()->SetStateChange(state);
    } else {
        LOGE( "Counter Instance is null");
    }
#endif
}

void FfiOHOSAceFrameworkCounterSetBackgroundColor(uint32_t color)
{
#ifdef COUNTER_SUPPORTED
    if (CounterModel::GetInstance() != nullptr) {
        CounterModel::GetInstance()->SetBackgroundColor(Color(color));
    } else {
        LOGE( "Counter Instance is null");
    }
#endif
}

void FfiOHOSAceFrameworkCounterEnableDec(bool enable)
{
#ifdef COUNTER_SUPPORTED
    if (CounterModel::GetInstance() != nullptr) {
        CounterModel::GetInstance()->SetEnableDec(enable);
    } else {
        LOGE( "Counter Instance is null");
    }
#endif
}

void FfiOHOSAceFrameworkCounterEnableInc(bool enable)
{
#ifdef COUNTER_SUPPORTED
    if (CounterModel::GetInstance() != nullptr) {
        CounterModel::GetInstance()->SetEnableInc(enable);
    } else {
        LOGE( "Counter Instance is null");
    }
#endif
}

void FfiOHOSAceFrameworkCounterSetOnInc(void (*callback)())
{
#ifdef COUNTER_SUPPORTED
    if (CounterModel::GetInstance() != nullptr) {
        CounterModel::GetInstance()->SetOnInc(CJLambda::Create(callback));
    } else {
        LOGE( "Counter Instance is null");
    }
#endif
}

void FfiOHOSAceFrameworkCounterSetOnDec(void (*callback)())
{
#ifdef COUNTER_SUPPORTED
    if (CounterModel::GetInstance() != nullptr) {
        CounterModel::GetInstance()->SetOnDec(CJLambda::Create(callback));
    } else {
        LOGE( "Counter Instance is null");
    }
#endif
}
}

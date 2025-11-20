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

#include "bridge/cj_frontend/interfaces/cj_ffi/cj_marquee_ffi.h"

#include "cj_lambda.h"
#include "bridge/common/utils/utils.h"
#ifdef MARQUEE_SUPPORTED
#include "core/components_ng/pattern/marquee/marquee_model_ng.h"
#endif

using namespace Keels::Ace;
using namespace Keels::Ace::Framework;

extern "C" {
void FfiOHOSAceFrameworkMarqueeCreate(bool start, const char* src, double step, int32_t loop, bool fromStart)
{
#ifdef MARQUEE_SUPPORTED
    MarqueeModel::GetInstance()->Create();
    MarqueeModel::GetInstance()->SetValue(src);
    MarqueeModel::GetInstance()->SetPlayerStatus(start);
    MarqueeModel::GetInstance()->SetScrollAmount(step);
    MarqueeModel::GetInstance()->SetLoop(loop);
    if (fromStart) {
        MarqueeModel::GetInstance()->SetDirection(MarqueeDirection::LEFT);
    } else {
        MarqueeModel::GetInstance()->SetDirection(MarqueeDirection::RIGHT);
    }
#endif
}

void FfiOHOSAceFrameworkMarqueeSetAllowScale(bool value)
{
#ifdef MARQUEE_SUPPORTED
    MarqueeModel::GetInstance()->SetAllowScale(value);
#endif
}

void FfiOHOSAceFrameworkMarqueeSetFontColor(uint32_t color)
{
#ifdef MARQUEE_SUPPORTED
    MarqueeModel::GetInstance()->SetTextColor(Color(color));
#endif
}

void FfiOHOSAceFrameworkMarqueeSetFontSize(double value, int32_t unit)
{
#ifdef MARQUEE_SUPPORTED
    Dimension fontSize(value, static_cast<DimensionUnit>(unit));
    MarqueeModel::GetInstance()->SetFontSize(fontSize);
#endif
}

void FfiOHOSAceFrameworkMarqueeSetFontWeight(const char* fontWeight)
{
#ifdef MARQUEE_SUPPORTED
    MarqueeModel::GetInstance()->SetFontWeight(ConvertStrToFontWeight(fontWeight));
#endif
}

void FfiOHOSAceFrameworkMarqueeSetFontFamily(const char* fontFamily)
{
#ifdef MARQUEE_SUPPORTED
    std::vector<std::string> fontFamilies;
    fontFamilies = ConvertStrToFontFamilies(fontFamily);
    MarqueeModel::GetInstance()->SetFontFamily(fontFamilies);
#endif
}

void FfiOHOSAceFrameworkMarqueeSetMarqueeUpdateStrategy(int32_t value)
{
#ifdef MARQUEE_SUPPORTED
    if (value == 0) {
        MarqueeModel::GetInstance()->SetMarqueeUpdateStrategy(MarqueeUpdateStrategy::DEFAULT);
    }
    if (value == 1) {
        MarqueeModel::GetInstance()->SetMarqueeUpdateStrategy(MarqueeUpdateStrategy::PRESERVE_POSITION);
    }
#endif
}

void FfiOHOSAceFrameworkMarqueeOnStart(void (*callback)())
{
#ifdef MARQUEE_SUPPORTED
    auto onStart = [lambda = CJLambda::Create(callback)]() { lambda(); };
    MarqueeModel::GetInstance()->SetOnStart(std::move(onStart));
#endif
}

void FfiOHOSAceFrameworkMarqueeOnBounce(void (*callback)())
{
#ifdef MARQUEE_SUPPORTED
    auto onBounce = [lambda = CJLambda::Create(callback)]() { lambda(); };
    MarqueeModel::GetInstance()->SetOnBounce(std::move(onBounce));
#endif
}

void FfiOHOSAceFrameworkMarqueeOnFinish(void (*callback)())
{
#ifdef MARQUEE_SUPPORTED
    auto onFinish = [lambda = CJLambda::Create(callback)]() { lambda(); };
    MarqueeModel::GetInstance()->SetOnFinish(std::move(onFinish));
#endif
}
}

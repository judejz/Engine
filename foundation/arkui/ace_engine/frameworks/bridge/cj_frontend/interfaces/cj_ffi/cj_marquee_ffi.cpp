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
    // clang-format off
    IF_MARQUEE_SUPPORTED(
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
    )
    // clang-format on
}

void FfiOHOSAceFrameworkMarqueeSetAllowScale(bool value)
{
    // clang-format off
    IF_MARQUEE_SUPPORTED(
        MarqueeModel::GetInstance()->SetAllowScale(value);
    )
    // clang-format on
}

void FfiOHOSAceFrameworkMarqueeSetFontColor(uint32_t color)
{
    // clang-format off
    IF_MARQUEE_SUPPORTED(
        MarqueeModel::GetInstance()->SetTextColor(Color(color));
    )
    // clang-format on
}

void FfiOHOSAceFrameworkMarqueeSetFontSize(double value, int32_t unit)
{
    // clang-format off
    IF_MARQUEE_SUPPORTED(
        Dimension fontSize(value, static_cast<DimensionUnit>(unit));
        MarqueeModel::GetInstance()->SetFontSize(fontSize);
    )
    // clang-format on
}

void FfiOHOSAceFrameworkMarqueeSetFontWeight(const char* fontWeight)
{
    // clang-format off
    IF_MARQUEE_SUPPORTED(
        MarqueeModel::GetInstance()->SetFontWeight(ConvertStrToFontWeight(fontWeight));
    )
    // clang-format on
}

void FfiOHOSAceFrameworkMarqueeSetFontFamily(const char* fontFamily)
{
    // clang-format off
    IF_MARQUEE_SUPPORTED(
        std::vector<std::string> fontFamilies;
        fontFamilies = ConvertStrToFontFamilies(fontFamily);
        MarqueeModel::GetInstance()->SetFontFamily(fontFamilies);
    )
    // clang-format on
}

void FfiOHOSAceFrameworkMarqueeSetMarqueeUpdateStrategy(int32_t value)
{
    if (value == 0) {
        MarqueeModel::GetInstance()->SetMarqueeUpdateStrategy(MarqueeUpdateStrategy::DEFAULT);
    }
    if (value == 1) {
        MarqueeModel::GetInstance()->SetMarqueeUpdateStrategy(MarqueeUpdateStrategy::PRESERVE_POSITION);
    }
}

void FfiOHOSAceFrameworkMarqueeOnStart(void (*callback)())
{
    // clang-format off
    IF_MARQUEE_SUPPORTED(
        auto onStart = [lambda = CJLambda::Create(callback)]() { lambda(); };
        MarqueeModel::GetInstance()->SetOnStart(std::move(onStart));
    )
    // clang-format on
}

void FfiOHOSAceFrameworkMarqueeOnBounce(void (*callback)())
{
    // clang-format off
    IF_MARQUEE_SUPPORTED(
        auto onBounce = [lambda = CJLambda::Create(callback)]() { lambda(); };
        MarqueeModel::GetInstance()->SetOnBounce(std::move(onBounce));
    )
    // clang-format on
}

void FfiOHOSAceFrameworkMarqueeOnFinish(void (*callback)())
{
    // clang-format off
    IF_MARQUEE_SUPPORTED(
        auto onFinish = [lambda = CJLambda::Create(callback)]() { lambda(); };
        MarqueeModel::GetInstance()->SetOnFinish(std::move(onFinish));
    )
    // clang-format on
}
}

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

#include "bridge/cj_frontend/interfaces/cj_ffi/cj_toggle_ffi.h"

#include "cj_lambda.h"
#include "bridge/cj_frontend/interfaces/cj_ffi/cj_button_ffi.h"
#include "bridge/cj_frontend/interfaces/cj_ffi/cj_view_abstract_ffi.h"
#include "core/components_ng/base/view_abstract_model_ng.h"
#include "core/components_ng/components_support.h"
#include "core/components_ng/pattern/toggle/toggle_model_ng.h"

using namespace Keels::Ace;
using namespace Keels::Ace::NG;
using namespace Keels::Ace::Framework;

// clang-format off
IF_TOGGLE_SUPPORTED(
    namespace {
    const std::vector<ToggleType> TOGGOLE_TYPES = { ToggleType::CHECKBOX, ToggleType::SWITCH, ToggleType::BUTTON };
    int32_t toggleType_ = 1;
    } // namespace
)
// clang-format on

extern "C" {
void FfiOHOSAceFrameworkToggleCreate(int type, bool isOn)
{
    // clang-format off
    IF_TOGGLE_SUPPORTED(
        if (!Utils::CheckParamsValid(type, TOGGOLE_TYPES.size())) {
            LOGE("invalid value for toggle type");
            return;
        }
        toggleType_ = type;
        ToggleModel::GetInstance()->Create(NG::ToggleType(type), isOn);
    )
    // clang-format on
}

void FfiOHOSAceFrameworkToggleWidth(double width, int32_t unit)
{
    // clang-format off
    IF_TOGGLE_SUPPORTED(
        Dimension value(width, static_cast<DimensionUnit>(unit));
        ViewAbstractModel::GetInstance()->SetWidth(value);
    )
    // clang-format on
}

void FfiOHOSAceFrameworkToggleHeight(double height, int32_t unit)
{
    // clang-format off
    IF_TOGGLE_SUPPORTED(
        Dimension value(height, static_cast<DimensionUnit>(unit));
        ViewAbstractModel::GetInstance()->SetHeight(value);
    )
    // clang-format on
}

void FfiOHOSAceFrameworkToggleSize(double width, int32_t widthUnit, double height, int32_t heightUnit)
{
    // clang-format off
    IF_TOGGLE_SUPPORTED(
        Dimension widthDime(width, static_cast<DimensionUnit>(widthUnit));
        Dimension heightDime(height, static_cast<DimensionUnit>(heightUnit));
        ViewAbstractModel::GetInstance()->SetWidth(widthDime);
        ViewAbstractModel::GetInstance()->SetHeight(heightDime);
    )
    // clang-format on
}

void FfiOHOSAceFrameworkTogglePadding(double left, int32_t leftUnit, double top, int32_t topUnit, double right,
    int32_t rightUnit, double bottom, int32_t bottomUnit)
{
    // clang-format off
    IF_TOGGLE_SUPPORTED(
        FfiOHOSAceFrameworkViewAbstractSetPaddings(CJEdge{
            .top = top,
            .topUnit = topUnit,
            .right = right,
            .rightUnit = rightUnit,
            .bottom = bottom,
            .bottomUnit = bottomUnit,
            .left = left,
            .leftUnit = leftUnit
        });
    )
    // clang-format on
}

void FfiOHOSAceFrameworkToggleSelectedColor(uint32_t color)
{
    // clang-format off
    IF_TOGGLE_SUPPORTED(
        ToggleModel::GetInstance()->SetSelectedColor(Color(color));
    )
    // clang-format on
}

void FfiOHOSAceFrameworkToggleSwitchPointColor(uint32_t color)
{
    // clang-format off
    IF_TOGGLE_SUPPORTED(
        ToggleModel::GetInstance()->SetSwitchPointColor(Color(color));
    )
    // clang-format on
}

void FfiOHOSAceFrameworkToggleOnChange(void (*callback)(bool isOn))
{
    // clang-format off
    IF_TOGGLE_SUPPORTED(
        auto lambda = CJLambda::Create(callback);
        auto onChange = [lambda](bool isOn) { 
            lambda(isOn); 
        };
        ToggleModel::GetInstance()->OnChange(std::move(onChange));
    )
    // clang-format on
}

void FfiOHOSAceFrameworkTogglePop()
{
    // clang-format off
    IF_TOGGLE_SUPPORTED(
        ToggleModel::GetInstance()->Pop();
    )
    // clang-format on
}

void FfiToggleSetResponseRegion(CJResponseRegion value)
{
    // clang-format off
    IF_TOGGLE_SUPPORTED(
        std::vector<DimensionRect> result;
        ParseCJResponseRegion(value, result);
        ToggleModel::GetInstance()->SetResponseRegion(result);
    )
    // clang-format on
}

void FfiToggleSetResponseRegionArray(VectorStringPtr vecContent)
{
    // clang-format off
    IF_TOGGLE_SUPPORTED(
        std::vector<DimensionRect> result;
        ParseVectorStringPtr(vecContent, result);
        ToggleModel::GetInstance()->SetResponseRegion(result);
    )
    // clang-format on
}

void FfiOHOSAceFrameworkToggleSwitchStyle(
    double pointRadius,
    uint32_t unselectedColor,
    uint32_t pointColor,
    double trackBorderRadius)
{
    Dimension pointRadiusValue = Dimension(pointRadius, DimensionUnit::VP);
    ToggleModel::GetInstance()->SetPointRadius(pointRadiusValue);
    ToggleModel::GetInstance()->SetUnselectedColor(Color(unselectedColor));
    ToggleModel::GetInstance()->SetSwitchPointColor(Color(pointColor));
    Dimension trackBorderRadiusValue = Dimension(trackBorderRadius, DimensionUnit::VP);
    ToggleModel::GetInstance()->SetTrackBorderRadius(trackBorderRadiusValue);
}

void FfiOHOSAceFrameworkToggleBackgroundColor(uint32_t color)
{
    ToggleModel::GetInstance()->SetBackgroundColor(Color(color), true);
}

void FfiOHOSAceFrameworkToggleHoverEffect(int32_t value)
{
    ToggleModel::GetInstance()->SetHoverEffect(static_cast<HoverEffectType>(value));
}

void FfiOHOSAceFrameworkToggleRadius(double radius, int32_t unit)
{
    Dimension value(radius, static_cast<DimensionUnit>(unit));
    // when toggle equels button should follow button model.
    if (static_cast<NG::ToggleType>(toggleType_) == NG::ToggleType::BUTTON) {
        FfiOHOSAceFrameworkButtonSetRadius(radius, unit);
    } else {
        ViewAbstractModel::GetInstance()->SetBorderRadius(value);
    }
}
}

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

#include "bridge/cj_frontend/interfaces/cj_ffi/cj_radio_ffi.h"

#include "cj_lambda.h"

#include "core/components_ng/base/view_abstract_model.h"
#include "core/components_ng/components_support.h"
#ifdef RADIO_SUPPORTED
#include "core/components_ng/pattern/radio/radio_model_ng.h"
#endif

using namespace Keels::Ace;

extern "C" {
void FfiOHOSAceFrameworkRadioCreate(const char* group, const char* value)
{
    // clang-format off
    IF_RADIO_SUPPORTED(
        std::optional<int32_t> indicator;
        RadioModel::GetInstance()->Create(std::optional<std::string>(value), std::optional<std::string>(group), indicator);
    )
    // clang-format on
}

void FfiOHOSAceFrameworkRadioWithIndicatorCreate(
    const char* group, const char* value, int32_t indicatorType, void (*indicatorBuilder)())
{
    // clang-format off
    IF_RADIO_SUPPORTED(
        std::optional<int32_t> indicator(indicatorType);
        RadioModel::GetInstance()->Create(std::optional<std::string>(value), std::optional<std::string>(group), indicator);
        RadioModel::GetInstance()->SetBuilder(CJLambda::Create(indicatorBuilder));
    )
    // clang-format on
}

void FfiOHOSAceFrameworkRadioChecked(bool value)
{
    // clang-format off
    IF_RADIO_SUPPORTED(
        RadioModel::GetInstance()->SetChecked(value);
    )
    // clang-format on
}

void FfiOHOSAceFrameworkRadioSetStyle(
    uint32_t checkedBackgroundColor, uint32_t uncheckedBorderColor, uint32_t indicatorColor)
{
    // clang-format off
    IF_RADIO_SUPPORTED(
        RadioModel::GetInstance()->SetCheckedBackgroundColor(Color(checkedBackgroundColor));
        RadioModel::GetInstance()->SetUncheckedBorderColor(Color(uncheckedBorderColor));
        RadioModel::GetInstance()->SetIndicatorColor(Color(indicatorColor));
    )
    // clang-format on
}

void FfiOHOSAceFrameworkRadioSetSize(double width, int32_t widthUnit, double height, int32_t heightUnit)
{
    // clang-format off
    IF_RADIO_SUPPORTED(
        Dimension widthValue(width, static_cast<DimensionUnit>(widthUnit));
        Dimension heightValue(height, static_cast<DimensionUnit>(heightUnit));
        ViewAbstractModel::GetInstance()->SetWidth(widthValue);
        ViewAbstractModel::GetInstance()->SetHeight(heightValue);
    )
    // clang-format on
}

void FfiOHOSAceFrameworkRadioSetPaddings(CJEdge params)
{
    // clang-format off
    IF_RADIO_SUPPORTED(
        NG::PaddingPropertyF oldPaddings({ 0.0f, 0.0f, 0.0f, 0.0f });
        NG::PaddingProperty paddings;
        paddings.top = NG::CalcLength(Dimension(params.top, static_cast<DimensionUnit>(params.topUnit)));
        paddings.right = NG::CalcLength(Dimension(params.right, static_cast<DimensionUnit>(params.rightUnit)));
        paddings.bottom = NG::CalcLength(Dimension(params.bottom, static_cast<DimensionUnit>(params.bottomUnit)));
        paddings.left = NG::CalcLength(Dimension(params.left, static_cast<DimensionUnit>(params.leftUnit)));
        RadioModel::GetInstance()->SetPadding(oldPaddings, paddings);
    )
    // clang-format on
}

void FfiOHOSAceFrameworkRadioSetPadding(double padding, uint32_t unit)
{
    // clang-format off
    IF_RADIO_SUPPORTED(
        Dimension value(padding, static_cast<DimensionUnit>(unit));
        NG::ViewAbstract::SetPadding(NG::CalcLength(value));
    )
    // clang-format on
}

void FfiOHOSAceFrameworkRadioSetHoverEffect(int32_t value)
{
    // clang-format off
    IF_RADIO_SUPPORTED(
        RadioModel::GetInstance()->SetHoverEffect(static_cast<HoverEffectType>(value));
    )
    // clang-format on
}

void FfiOHOSAceFrameworkRadioOnChange(void (*callback)(bool isChecked))
{
    // clang-format off
    IF_RADIO_SUPPORTED(
        RadioModel::GetInstance()->SetOnChange(CJLambda::Create(callback));
    )
    // clang-format on
}

void FfiRadioSetResponseRegion(CJResponseRegion value)
{
    // clang-format off
    IF_RADIO_SUPPORTED(
        std::vector<DimensionRect> result;
        ParseCJResponseRegion(value, result);
        RadioModel::GetInstance()->SetResponseRegion(result);
    )
    // clang-format on
}

void FfiRadioSetResponseRegionArray(VectorStringPtr vecContent)
{
    // clang-format off
    IF_RADIO_SUPPORTED(
        std::vector<DimensionRect> result;
        ParseVectorStringPtr(vecContent, result);
        RadioModel::GetInstance()->SetResponseRegion(result);
    )
    // clang-format on
}
}

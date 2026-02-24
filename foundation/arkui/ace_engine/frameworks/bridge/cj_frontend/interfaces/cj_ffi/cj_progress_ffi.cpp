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

#include "bridge/cj_frontend/interfaces/cj_ffi/cj_progress_ffi.h"

#include <utility>

#include "bridge/common/utils/utils.h"
#ifdef PROGRESS_COMPONENTS_SUPPORTED
#include "core/components_ng/pattern/progress/progress_model_ng.h"
#include "core/components/progress/progress_theme.h"
#endif

using namespace Keels::Ace;
using namespace Keels::Ace::NG;
using namespace Keels::Ace::Framework;

#ifdef PROGRESS_COMPONENTS_SUPPORTED
namespace {
const std::vector<ProgressType> PROGRESS_TYPES = { ProgressType::LINEAR, ProgressType::RING, ProgressType::MOON,
    ProgressType::SCALE, ProgressType::CAPSULE };

const std::vector<NG::ProgressType> PROGRESS_TYPES_NG = { NG::ProgressType::LINEAR, NG::ProgressType::RING,
    NG::ProgressType::MOON, NG::ProgressType::SCALE, NG::ProgressType::CAPSULE };

} // namespace
#endif

extern "C" {
void FfiOHOSAceFrameworkProgressCreate(double value, double total, int32_t type)
{
#ifdef PROGRESS_COMPONENTS_SUPPORTED
    if (!Utils::CheckParamsValid(type, PROGRESS_TYPES.size())) {
        LOGE("invalid value for progress type");
        return;
    }

    double realValue = value;
    if (value > total) {
        realValue = total;
    } else if (value < 0) {
        realValue = 0;
    }

    ProgressModel::GetInstance()->Create(0.0, realValue, 0.0, total, PROGRESS_TYPES_NG[type]);
#endif
}

void FfiOHOSAceFrameworkProgressSetValue(double value)
{
#ifdef PROGRESS_COMPONENTS_SUPPORTED
    double realValue = value;
    if (value < 0) {
        realValue = 0;
    }

    ProgressModel::GetInstance()->SetValue(realValue);
#endif
}

void FfiOHOSAceFrameworkProgressSetColor(uint32_t color)
{
#ifdef PROGRESS_COMPONENTS_SUPPORTED
    ProgressModel::GetInstance()->SetColor(Color(color));
#endif
}

void FfiOHOSAceFrameworkProgressResetColor(int32_t type)
{
#ifdef PROGRESS_COMPONENTS_SUPPORTED
    if (!Utils::CheckParamsValid(type, PROGRESS_TYPES.size())) {
        LOGE("invalid value for progress type");
        return;
    }
    Color colorVal;
    NG::Gradient gradient;
    RefPtr<ProgressTheme> theme = GetTheme<ProgressTheme>();
    CHECK_NULL_VOID(theme);
    Color endColor;
    Color beginColor;
    colorVal = (PROGRESS_TYPES[type] == ProgressType::CAPSULE) ? theme->GetCapsuleSelectColor()
                                                               : theme->GetTrackSelectedColor();

    endColor = theme->GetRingProgressEndSideColor();
    beginColor = theme->GetRingProgressBeginSideColor();
    NG::GradientColor endSideColor;
    NG::GradientColor beginSideColor;
    endSideColor.SetLinearColor(LinearColor(endColor));
    endSideColor.SetDimension(Dimension(0.0f));
    beginSideColor.SetLinearColor(LinearColor(beginColor));
    beginSideColor.SetDimension(Dimension(1.0f));
    gradient.AddColor(endSideColor);
    gradient.AddColor(beginSideColor);
    ProgressModel::GetInstance()->SetGradientColor(gradient);
    ProgressModel::GetInstance()->SetColor(colorVal);
#endif
}

void FfiOHOSAceFrameworkProgressSetBackgroundColor(uint32_t color)
{
#ifdef PROGRESS_COMPONENTS_SUPPORTED
    ProgressModel::GetInstance()->SetBackgroundColor(Color(color));
#endif
}

void FfiOHOSAceFrameworkProgressResetBackgroundColor(int32_t type)
{
#ifdef PROGRESS_COMPONENTS_SUPPORTED
    if (!Utils::CheckParamsValid(type, PROGRESS_TYPES.size())) {
        LOGE("invalid value for progress type");
        return;
    }
    Color colorVal;
    RefPtr<ProgressTheme> theme = GetTheme<ProgressTheme>();
    CHECK_NULL_VOID(theme);
    colorVal = (PROGRESS_TYPES[type] == ProgressType::CAPSULE) ? theme->GetCapsuleBgColor()
               : (PROGRESS_TYPES[type] == ProgressType::RING)  ? theme->GetRingProgressBgColor()
                                                               : theme->GetTrackBgColor();
    ProgressModel::GetInstance()->SetBackgroundColor(colorVal);
#endif
}

void FfiOHOSAceFrameworkProgressSetGradientColor(
    std::vector<uint32_t> color, std::vector<double> number, std::vector<int32_t> unitType)
{
#ifdef PROGRESS_COMPONENTS_SUPPORTED
    auto colors = std::move(color);
    auto numbers = std::move(number);
    auto unitTypes = std::move(unitType);
    if (colors.size() != numbers.size() || colors.size() != unitTypes.size()) {
        LOGE("invalid gradient color params");
        return;
    }

    size_t size = colors.size();
    NG::Gradient gradient;
    if (size == 1) {
        NG::GradientColor gradientColor;
        gradientColor.SetLinearColor(LinearColor(colors[0]));
        CalcDimension colorDimension(numbers[0], static_cast<DimensionUnit>(unitTypes[0]));
        gradientColor.SetDimension(colorDimension);
        gradient.AddColor(gradientColor);
        gradient.AddColor(gradientColor);
        ProgressModel::GetInstance()->SetGradientColor(gradient);
        return;
    }

    for (size_t colorIndex = 0; colorIndex < size; colorIndex++) {
        NG::GradientColor gradientColor;
        gradientColor.SetLinearColor(LinearColor(colors[colorIndex]));
        CalcDimension colorDimension(numbers[colorIndex], static_cast<DimensionUnit>(unitTypes[colorIndex]));
        gradientColor.SetDimension(colorDimension);
        gradient.AddColor(gradientColor);
    }
    ProgressModel::GetInstance()->SetGradientColor(gradient);
#endif
}

void FfiOHOSAceFrameworkProgressSetStyle(
    double strokeWidth, int32_t strokeWidthUnit, int32_t scaleCount, double scaleWidth, int32_t scaleWidthUnit)
{
#ifdef PROGRESS_COMPONENTS_SUPPORTED
    Dimension strokeWidthValue(strokeWidth, static_cast<DimensionUnit>(strokeWidthUnit));
    Dimension scaleWidthValue(scaleWidth, static_cast<DimensionUnit>(scaleWidthUnit));

    ProgressModel::GetInstance()->SetStrokeWidth(strokeWidthValue);
    ProgressModel::GetInstance()->SetScaleCount(scaleCount);
    ProgressModel::GetInstance()->SetScaleWidth(scaleWidthValue);
#endif
}

void FfiOHOSAceFrameworkProgressSetLinearStyle(LinearStyle linearStyle)
{
#ifdef PROGRESS_COMPONENTS_SUPPORTED
    CalcDimension strokeWidthDimension(linearStyle.widthValue, static_cast<DimensionUnit>(linearStyle.widthUnitType));
    ProgressModel::GetInstance()->SetStrokeWidth(strokeWidthDimension);
    ProgressModel::GetInstance()->SetLinearSweepingEffect(linearStyle.enableScanEffect);
    CalcDimension strokeRadiusDimension(
        linearStyle.radiusValue, static_cast<DimensionUnit>(linearStyle.radiusUnitType));
    if (LessNotEqual(strokeRadiusDimension.Value(), 0.0f) || strokeRadiusDimension.Unit() == DimensionUnit::PERCENT) {
        ProgressModel::GetInstance()->ResetStrokeRadius();
        return;
    }
    ProgressModel::GetInstance()->SetStrokeRadius(strokeRadiusDimension);
#endif
}

void FfiOHOSAceFrameworkProgressSetCapsuleStyle(CapsuleStyle capsuleStyle, const char* family)
{
#ifdef PROGRESS_COMPONENTS_SUPPORTED
    CalcDimension borderWidth(capsuleStyle.borderWidthValue, static_cast<DimensionUnit>(capsuleStyle.borderWidthUnit));
    ProgressModel::GetInstance()->SetBorderWidth(borderWidth);
    ProgressModel::GetInstance()->SetBorderColor(static_cast<const Keels::Ace::Color>(capsuleStyle.borderColor));
    ProgressModel::GetInstance()->SetSweepingEffect(capsuleStyle.enableScanEffect);
    ProgressModel::GetInstance()->SetShowText(capsuleStyle.showDefaultPercentage);
    capsuleStyle.content == NULL ? ProgressModel::GetInstance()->SetText(std::nullopt)
                                 : ProgressModel::GetInstance()->SetText(capsuleStyle.content);
    ProgressModel::GetInstance()->SetFontColor(Color(capsuleStyle.fontColor));
    CalcDimension fontSize(capsuleStyle.fontSizeValue, static_cast<DimensionUnit>(capsuleStyle.fontSizeUnit));
    ProgressModel::GetInstance()->SetFontSize(fontSize);
    ProgressModel::GetInstance()->SetFontWeight(static_cast<FontWeight>(capsuleStyle.fontWeight));
    ProgressModel::GetInstance()->SetFontFamily(ConvertStrToFontFamilies(family));
    ProgressModel::GetInstance()->SetItalicFontStyle(static_cast<Keels::Ace::FontStyle>(capsuleStyle.fontStyle));
    ProgressModel::GetInstance()->SetSmoothEffect(capsuleStyle.enableSmoothEffect);
#endif
}

void FfiOHOSAceFrameworkProgressSetScaleRingStyle(ScaleRingStyle scaleRingStyle)
{
#ifdef PROGRESS_COMPONENTS_SUPPORTED
    CalcDimension strokeWidthDimension(
        scaleRingStyle.strokeWidthValue, static_cast<DimensionUnit>(scaleRingStyle.strokeWidthUnit));
    ProgressModel::GetInstance()->SetStrokeWidth(strokeWidthDimension);
    ProgressModel::GetInstance()->SetScaleCount(scaleRingStyle.scaleCount);

    ProgressModel::GetInstance()->SetSmoothEffect(scaleRingStyle.enableSmoothEffect);
    CalcDimension scaleWidthDimension(
        scaleRingStyle.scaleWidthValue, static_cast<DimensionUnit>(scaleRingStyle.scaleWidthUnit));
    ProgressModel::GetInstance()->SetScaleWidth(scaleWidthDimension);
#endif
}

void FfiOHOSAceFrameworkProgressSetRingStyle(RingStyle ringStyle)
{
#ifdef PROGRESS_COMPONENTS_SUPPORTED
    CalcDimension strokeWidthDimension(ringStyle.value, static_cast<DimensionUnit>(ringStyle.unitType));
    ProgressModel::GetInstance()->SetStrokeWidth(strokeWidthDimension);
    ProgressModel::GetInstance()->SetPaintShadow(ringStyle.shadow);

    ProgressModel::GetInstance()->SetProgressStatus(static_cast<ProgressStatus>(ringStyle.status));
    ProgressModel::GetInstance()->SetRingSweepingEffect(ringStyle.enableScanEffect);
    ProgressModel::GetInstance()->SetSmoothEffect(ringStyle.enableSmoothEffect);
#endif
}

void FfiOHOSAceFrameworkProgressSetEclipseStyle(bool enableSmoothEffect)
{
#ifdef PROGRESS_COMPONENTS_SUPPORTED
    ProgressModel::GetInstance()->SetSmoothEffect(enableSmoothEffect);
#endif
}
}

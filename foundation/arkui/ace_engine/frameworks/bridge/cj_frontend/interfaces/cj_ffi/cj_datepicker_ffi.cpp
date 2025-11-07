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

#include "bridge/cj_frontend/interfaces/cj_ffi/cj_datepicker_ffi.h"

#include <vector>

#include "cj_lambda.h"
#include "bridge/common/utils/utils.h"
#include "bridge/cj_frontend/interfaces/cj_ffi/utils.h"
#include "bridge/cj_frontend/interfaces/cj_ffi/cj_view_abstract_ffi.h"
#include "core/components/chart/chart_component.h"
#include "core/components_ng/base/view_stack_processor.h"
#ifdef PICKER_SUPPORTED
#include "core/components_ng/pattern/picker/datepicker_model_ng.h"
#endif

using namespace Keels::Ace;
using namespace Keels::Ace::Framework;

// clang-format off
IF_PICKER_SUPPORTED(
    namespace {
    const int MAX_YEAR = 2100;
    const int MIN_YEAR = 1900;

    PickerDate ParseDate(FfiTime data)
    {
        auto pickerDate = PickerDate();
        pickerDate.SetYear(data.year);
        pickerDate.SetMonth(data.month);
        pickerDate.SetDay(data.day);

        return pickerDate;
    }

    FFiDatePickerResult DatePickerChangeEventToFfi(const DatePickerChangeEvent& eventInfo)
    {
        FFiDatePickerResult result;
        auto infoStr = eventInfo.GetSelectedStr();
        std::unique_ptr<JsonValue> argsPtr = JsonUtil::ParseJsonString(eventInfo.GetSelectedStr());
        if (!argsPtr) {
            LOGW("selectedStr is not exist.");
            return result;
        }
        const auto year = argsPtr->GetValue("year")->GetInt();
        const auto month = argsPtr->GetValue("month")->GetInt() + 1; // 0-11 means 1 to 12 months
        const auto day = argsPtr->GetValue("day")->GetInt();

        result.year = year;
        result.month = month;
        result.day = day;

        return result;
    }
    } // namespace
)
// clang-format on

extern "C" {
void ConvertToNoramlDate(PickerDate& date)
{
    // clang-format off
    IF_PICKER_SUPPORTED(
        auto theme = GetTheme<PickerTheme>();
        if (date.GetYear() < MIN_YEAR) {
            date = theme->GetDefaultStartDate();
        }
        if (date.GetYear() > MAX_YEAR) {
            date = theme->GetDefaultEndDate();
        }
    )
    // clang-format on
}

void FfiOHOSAceFrameworkDatePickerCreate(FfiTime startDate, FfiTime endDate, FfiTime selectedDate)
{
    // clang-format off
    IF_PICKER_SUPPORTED(
        auto theme = GetTheme<PickerTheme>();
        CHECK_NULL_VOID(theme);
        auto parseStartDate = ParseDate(startDate);
        auto parseEndDate = ParseDate(endDate);
        auto parseSelectedDate = ParseDate(selectedDate);

        ConvertToNoramlDate(parseStartDate);
        ConvertToNoramlDate(parseEndDate);
        ConvertToNoramlDate(parseSelectedDate);

        auto startDays = parseStartDate.ToDays();
        auto endDays = parseEndDate.ToDays();
        auto selectedDays = parseSelectedDate.ToDays();
        if (startDays > endDays) {
            parseStartDate = theme->GetDefaultStartDate();
            parseEndDate = theme->GetDefaultEndDate();
            startDays = parseStartDate.ToDays();
            endDays = parseEndDate.ToDays();
        }
        if (selectedDays > endDays) {
            parseSelectedDate = parseEndDate;
        }
        if (selectedDays < startDays) {
            parseSelectedDate = parseStartDate;
        }

        DatePickerModel::GetInstance()->CreateDatePicker(theme);
        DatePickerModel::GetInstance()->SetStartDate(parseStartDate);
        DatePickerModel::GetInstance()->SetEndDate(parseEndDate);
        DatePickerModel::GetInstance()->SetSelectedDate(parseSelectedDate);
        FfiOHOSAceFrameworkDatePickerSetDefaultAttributes();
    )
    // clang-format on
}

void FfiOHOSAceFrameworkDatePickerSetLunar(bool isLunar)
{
    // clang-format off
    IF_PICKER_SUPPORTED(
        DatePickerModel::GetInstance()->SetShowLunar(isLunar);
    )
    // clang-format on
}

void FfiOHOSAceFrameworkDatePickerUseMilitaryTime(bool isUseMilitaryTime)
{
    // clang-format off
    IF_PICKER_SUPPORTED(
        DatePickerModel::GetInstance()->SetHour24(isUseMilitaryTime);
    )
    // clang-format on
}

void FfiOHOSAceFrameworkDatePickerSetOnChange(void (*callback)(int32_t year, int32_t month, int32_t day))
{
    // clang-format off
    IF_PICKER_SUPPORTED(
        auto onChange = [lambda = CJLambda::Create(callback)](const BaseEventInfo* index) -> void {
            auto* eventInfo = TypeInfoHelper::DynamicCast<DatePickerChangeEvent>(index);
            const auto infoResult = DatePickerChangeEventToFfi(*eventInfo);
            lambda(infoResult.year, infoResult.month, infoResult.day);
        };
        auto* getInstance = NG::ViewStackProcessor::GetInstance();

        CHECK_NULL_VOID(getInstance);
        auto getMainFrameNode = getInstance->GetMainFrameNode();
        CHECK_NULL_VOID(getMainFrameNode);

        DatePickerModel::GetInstance()->SetOnChange(std::move(onChange));
    )
    // clang-format on
}

void FfiOHOSAceFrameworkDatePickerSetOnDateChange(void (*callback)(int32_t year, int32_t month, int32_t day))
{
    // clang-format off
    IF_PICKER_SUPPORTED(
        auto onDateChange = [lambda = CJLambda::Create(callback)](const BaseEventInfo* index) -> void {
            auto* eventInfo = TypeInfoHelper::DynamicCast<DatePickerChangeEvent>(index);
            const auto infoResult = DatePickerChangeEventToFfi(*eventInfo);
            lambda(infoResult.year, infoResult.month, infoResult.day);
        };
        auto* getInstance = NG::ViewStackProcessor::GetInstance();

        CHECK_NULL_VOID(getInstance);
        auto getMainFrameNode = getInstance->GetMainFrameNode();
        CHECK_NULL_VOID(getMainFrameNode);

        DatePickerModel::GetInstance()->SetOnDateChange(std::move(onDateChange));
    )
    // clang-format on
}

void FfiOHOSAceFrameworkDatePickerSetDefaultAttributes(void)
{
    // clang-format off
    IF_PICKER_SUPPORTED(
        auto theme = GetTheme<PickerTheme>();
        CHECK_NULL_VOID(theme);
        NG::PickerTextStyle textStyle;
        auto selectedStyle = theme->GetOptionStyle(true, false);
        textStyle.textColor = selectedStyle.GetTextColor();
        textStyle.fontSize = selectedStyle.GetFontSize();
        textStyle.fontWeight = selectedStyle.GetFontWeight();
        DatePickerModel::GetInstance()->SetSelectedTextStyle(theme, textStyle);

        auto disappearStyle = theme->GetDisappearOptionStyle();
        textStyle.textColor = disappearStyle.GetTextColor();
        textStyle.fontSize = disappearStyle.GetFontSize();
        textStyle.fontWeight = disappearStyle.GetFontWeight();
        DatePickerModel::GetInstance()->SetDisappearTextStyle(theme, textStyle);

        auto normalStyle = theme->GetOptionStyle(false, false);
        textStyle.textColor = normalStyle.GetTextColor();
        textStyle.fontSize = normalStyle.GetFontSize();
        textStyle.fontWeight = normalStyle.GetFontWeight();
        DatePickerModel::GetInstance()->SetNormalTextStyle(theme, textStyle);
    )
    // clang-format on
}

void FfiOHOSAceFrameworkDatePickerSetBackgroundColor(uint32_t color)
{
    // clang-format off
    IF_PICKER_SUPPORTED(
        DatePickerModel::GetInstance()->SetBackgroundColor(Color(color));
    )
    // clang-format on
}

void FfiOHOSAceFrameworkDatePickerSetDisappearTextStyle(
    uint32_t color, double size, int32_t unit, const char* weight, const char* family, uint32_t style)
{
    // clang-format off
    IF_PICKER_SUPPORTED(
        auto theme = GetTheme<PickerTheme>();
        CHECK_NULL_VOID(theme);
        NG::PickerTextStyle textStyle;

        textStyle.textColor = Color(color);
        CalcDimension fontSize = CalcDimension(size, DimensionUnit(unit));
        textStyle.fontSize = fontSize;

        std::string weightVal = weight;
        textStyle.fontWeight = ConvertStrToFontWeight(weightVal);

        std::string familyVal = family;
        textStyle.fontFamily = ConvertStrToFontFamilies(familyVal);
        textStyle.fontStyle = static_cast<FontStyle>(style);

        DatePickerModel::GetInstance()->SetDisappearTextStyle(theme, textStyle);
    )
    // clang-format on
}

void FfiOHOSAceFrameworkDatePickerSetTextStyle(
    uint32_t color, double size, int32_t unit, const char* weight, const char* family, uint32_t style)
{
    // clang-format off
    IF_PICKER_SUPPORTED(
        auto theme = GetTheme<PickerTheme>();
        CHECK_NULL_VOID(theme);
        NG::PickerTextStyle textStyle;

        textStyle.textColor = Color(color);
        CalcDimension fontSize = CalcDimension(size, DimensionUnit(unit));
        textStyle.fontSize = fontSize;

        std::string weightVal = weight;
        textStyle.fontWeight = ConvertStrToFontWeight(weightVal);

        std::string familyVal = family;
        textStyle.fontFamily = ConvertStrToFontFamilies(familyVal);
        textStyle.fontStyle = static_cast<FontStyle>(style);

        DatePickerModel::GetInstance()->SetNormalTextStyle(theme, textStyle);
    )
    // clang-format on
}

void FfiOHOSAceFrameworkDatePickerSetSelectedTextStyle(
    uint32_t color, double size, int32_t unit, const char* weight, const char* family, uint32_t style)
{
    // clang-format off
    IF_PICKER_SUPPORTED(
        auto theme = GetTheme<PickerTheme>();
        CHECK_NULL_VOID(theme);
        NG::PickerTextStyle textStyle;

        textStyle.textColor = Color(color);
        CalcDimension fontSize = CalcDimension(size, DimensionUnit(unit));
        textStyle.fontSize = fontSize;

        std::string weightVal = weight;
        textStyle.fontWeight = ConvertStrToFontWeight(weightVal);

        std::string familyVal = family;
        textStyle.fontFamily = ConvertStrToFontFamilies(familyVal);
        textStyle.fontStyle = static_cast<FontStyle>(style);

        DatePickerModel::GetInstance()->SetSelectedTextStyle(theme, textStyle);
    )
    // clang-format on
}
}

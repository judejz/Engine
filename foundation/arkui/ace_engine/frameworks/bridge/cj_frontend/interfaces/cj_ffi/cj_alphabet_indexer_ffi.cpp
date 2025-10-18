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

#include "bridge/cj_frontend/interfaces/cj_ffi/cj_alphabet_indexer_ffi.h"

#include "cj_lambda.h"

#include "bridge/common/utils/utils.h"
#include "core/components_ng/pattern/indexer/indexer_model.h"

using namespace Keels::Ace;
using namespace Keels::Ace::Framework;

#ifdef INDEXER_SUPPORTED
namespace {
const std::vector<FontStyle> FONT_STYLES = { FontStyle::NORMAL, FontStyle::ITALIC };
const std::vector<V2::AlignStyle> ALIGN_STYLE_ = { V2::AlignStyle::LEFT, V2::AlignStyle::RIGHT };
const std::vector<NG::AlignStyle> NG_ALIGN_STYLE_ = { NG::AlignStyle::LEFT, NG::AlignStyle::RIGHT };
}; // namespace
#endif

extern "C" {
void FfiOHOSAceFrameworkAlphabetIndexerAutoCollapse(bool autoCollapse)
{
#ifdef INDEXER_SUPPORTED
    IndexerModel::GetInstance()->SetAutoCollapse(autoCollapse);
#endif
}
void FfiOHOSAceFrameworkAlphabetIndexerCreate(VectorStringPtr vecContent, int32_t selected)
{
#ifdef INDEXER_SUPPORTED
    auto actualVec = reinterpret_cast<std::vector<std::string>*>(vecContent);
    IndexerModel::GetInstance()->Create(*actualVec, selected);
#endif
}
void FfiOHOSAceFrameworkAlphabetIndexerColor(int32_t color)
{
#ifdef INDEXER_SUPPORTED
    IndexerModel::GetInstance()->SetColor(Color(color));
#endif
}
void FfiOHOSAceFrameworkAlphabetIndexerSelectedColor(int32_t color)
{
#ifdef INDEXER_SUPPORTED
    IndexerModel::GetInstance()->SetSelectedColor(Color(color));
#endif
}
void FfiOHOSAceFrameworkAlphabetIndexerPopupColor(int32_t color)
{
#ifdef INDEXER_SUPPORTED
    IndexerModel::GetInstance()->SetPopupColor(Color(color));
#endif
}
void FfiOHOSAceFrameworkAlphabetIndexerSelectedBackgroundColor(int32_t color)
{
#ifdef INDEXER_SUPPORTED
    IndexerModel::GetInstance()->SetSelectedBackgroundColor(Color(color));
#endif
}
void FfiOHOSAceFrameworkAlphabetIndexerPopupBackground(int32_t color)
{
#ifdef INDEXER_SUPPORTED
    IndexerModel::GetInstance()->SetPopupBackground(Color(color));
#endif
}
void FfiOHOSAceFrameworkAlphabetIndexerPopupTitleBackground(int32_t color)
{
#ifdef INDEXER_SUPPORTED
    IndexerModel::GetInstance()->SetPopupTitleBackground(Color(color));
#endif
}
void FfiOHOSAceFrameworkAlphabetIndexerPopupItemBackground(int32_t color)
{
#ifdef INDEXER_SUPPORTED
    IndexerModel::GetInstance()->SetPopupItemBackground(Color(color));
#endif
}
void FfiOHOSAceFrameworkAlphabetIndexerPopupUnselectedColor(int32_t color)
{
#ifdef INDEXER_SUPPORTED
    IndexerModel::GetInstance()->SetPopupUnselectedColor(Color(color));
#endif
}
void FfiOHOSAceFrameworkAlphabetIndexerPopupSelectedColor(int32_t color)
{
#ifdef INDEXER_SUPPORTED
    IndexerModel::GetInstance()->SetPopupSelectedColor(Color(color));
#endif
}
void FfiOHOSAceFrameworkAlphabetIndexerUsingPopup(bool usingPop)
{
#ifdef INDEXER_SUPPORTED
    IndexerModel::GetInstance()->SetUsingPopup(usingPop);
#endif
}
void FfiOHOSAceFrameworkAlphabetIndexerPopupBackgroundBlurStyle(int32_t indexerBlurStyle)
{
#ifdef INDEXER_SUPPORTED
    BlurStyleOption styleOption;
    if (indexerBlurStyle >= static_cast<int>(BlurStyle::NO_MATERIAL) &&
        indexerBlurStyle <= static_cast<int>(BlurStyle::COMPONENT_ULTRA_THICK)) {
        styleOption.blurStyle = static_cast<BlurStyle>(indexerBlurStyle);
    }
    IndexerModel::GetInstance()->SetPopupBackgroundBlurStyle(styleOption);
#endif
}
void FfiOHOSAceFrameworkAlphabetIndexerSelectedFont(
    double size, int32_t unit, const char* weight, const char* family, int32_t style)
{
#ifdef INDEXER_SUPPORTED
    std::optional<Dimension> fontSize = Dimension(size, DimensionUnit(unit));
    std::string weightVal = weight;
    std::optional<FontWeight> fontWeight = ConvertStrToFontWeight(weightVal);
    std::optional<std::vector<std::string>> fontFamily = std::vector<std::string> { family };
    std::optional<FontStyle> fontStyle = static_cast<FontStyle>(style);
    IndexerModel::GetInstance()->SetSelectedFont(fontSize, fontWeight, fontFamily, fontStyle);
#endif
}
void FfiOHOSAceFrameworkAlphabetIndexerPopupFont(
    double size, int32_t unit, const char* weight, const char* family, int32_t style)
{
#ifdef INDEXER_SUPPORTED
    std::optional<Dimension> fontSize = Dimension(size, DimensionUnit(unit));
    std::string weightVal = weight;
    std::optional<FontWeight> fontWeight = ConvertStrToFontWeight(weightVal);
    std::optional<std::vector<std::string>> fontFamily = std::vector<std::string> { family };
    std::optional<FontStyle> fontStyle = static_cast<FontStyle>(style);
    IndexerModel::GetInstance()->SetPopupFont(fontSize, fontWeight, fontFamily, fontStyle);
#endif
}
void FfiOHOSAceFrameworkAlphabetIndexerFont(
    double size, int32_t unit, const char* weight, const char* family, int32_t style)
{
#ifdef INDEXER_SUPPORTED
    std::optional<Dimension> fontSize = Dimension(size, DimensionUnit(unit));
    std::string weightVal = weight;
    std::optional<FontWeight> fontWeight = ConvertStrToFontWeight(weightVal);
    std::optional<std::vector<std::string>> fontFamily = std::vector<std::string> { family };
    std::optional<FontStyle> fontStyle = static_cast<FontStyle>(style);
    IndexerModel::GetInstance()->SetFont(fontSize, fontWeight, fontFamily, fontStyle);
#endif
}
void FfiOHOSAceFrameworkAlphabetIndexerPopupItemFont(double size, int32_t unit, const char* weight)
{
#ifdef INDEXER_SUPPORTED
    Dimension fontSize(size, static_cast<DimensionUnit>(unit));
    std::string weightVal = weight;
    IndexerModel::GetInstance()->SetFontSize(fontSize);
    IndexerModel::GetInstance()->SetFontWeight(ConvertStrToFontWeight(weightVal));
#endif
}
void FfiOHOSAceFrameworkAlphabetIndexerItemSize(double size, int32_t unit)
{
#ifdef INDEXER_SUPPORTED
    IndexerModel::GetInstance()->SetItemSize(Dimension(size, static_cast<DimensionUnit>(unit)));
#endif
}
void FfiOHOSAceFrameworkAlphabetIndexerAlignStyle(int32_t alignStyle)
{
#ifdef INDEXER_SUPPORTED
    if (alignStyle >= 0 && alignStyle < static_cast<int32_t>(ALIGN_STYLE_.size())) {
        IndexerModel::GetInstance()->SetAlignStyle(static_cast<int32_t>(NG_ALIGN_STYLE_[alignStyle]));
    }
#endif
}
void FfiOHOSAceFrameworkAlphabetIndexerSelected(int32_t selected)
{
#ifdef INDEXER_SUPPORTED
    IndexerModel::GetInstance()->SetSelected(selected);
#endif
}
void FfiOHOSAceFrameworkAlphabetIndexerPopupPosition(double x, double y)
{
#ifdef INDEXER_SUPPORTED
    IndexerModel::GetInstance()->SetPopupPositionX(Dimension(x));
    IndexerModel::GetInstance()->SetPopupPositionY(Dimension(y));
#endif
}
void FfiOHOSAceFrameworkAlphabetIndexerPopupPositionWithUnit(double x, int32_t xUnit, double y, int32_t yUnit)
{
#ifdef INDEXER_SUPPORTED
    IndexerModel::GetInstance()->SetPopupPositionX(Dimension(x, static_cast<DimensionUnit>(xUnit)));
    IndexerModel::GetInstance()->SetPopupPositionY(Dimension(y, static_cast<DimensionUnit>(yUnit)));
#endif
}
void FfiOHOSAceFrameworkAlphabetIndexerOnSelected(void (*callback)(int32_t idx))
{
#ifdef INDEXER_SUPPORTED
    auto onSelected = [ffiCallback = CJLambda::Create(callback)](int64_t idx) { ffiCallback(idx); };
    IndexerModel::GetInstance()->SetOnSelected(std::move(onSelected));
#endif
}
void FfiOHOSAceFrameworkAlphabetIndexerOnRequestPopupData(VectorStringHandle (*callback)(int32_t idx))
{
#ifdef INDEXER_SUPPORTED
    auto onRequestPopupData = [ffiCallback = CJLambda::Create(callback)](int64_t idx) {
        auto callbackRes = ffiCallback(idx);
        auto resPtr = reinterpret_cast<std::vector<std::string>*>(callbackRes);
        auto result = *resPtr;
        FFICJCommonVectorStringDelete(callbackRes);
        return result;
    };
    IndexerModel::GetInstance()->SetOnRequestPopupData(std::move(onRequestPopupData));
#endif
}
void FfiOHOSAceFrameworkAlphabetIndexerOnPopupSelected(void (*callback)(int32_t idx))
{
#ifdef INDEXER_SUPPORTED
    auto onSelected = [ffiCallback = CJLambda::Create(callback)](int64_t idx) { ffiCallback(idx); };
    IndexerModel::GetInstance()->SetOnPopupSelected(std::move(onSelected));
#endif
}
void FfiOHOSAceFrameworkAlphabetIndexerItemBorderRadius(double radius)
{
#ifdef INDEXER_SUPPORTED
    IndexerModel::GetInstance()->SetItemBorderRadius(Dimension(radius));
#endif
}
void FfiOHOSAceFrameworkAlphabetIndexerPopupItemBorderRadius(double radius)
{
#ifdef INDEXER_SUPPORTED
    IndexerModel::GetInstance()->SetPopupItemBorderRadius(Dimension(radius));
#endif
}
void FfiOHOSAceFrameworkAlphabetIndexerEnableHapticFeedback(bool state)
{
#ifdef INDEXER_SUPPORTED
    IndexerModel::GetInstance()->SetEnableHapticFeedback(state);
#endif
}
}

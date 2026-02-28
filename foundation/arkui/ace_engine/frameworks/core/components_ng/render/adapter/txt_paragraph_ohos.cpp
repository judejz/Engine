/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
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

#include "core/components_ng/render/adapter/txt_paragraph_ohos.h"

#include <memory>

#include "base/log/ace_performance_monitor.h"
#include "base/log/ace_trace.h"
#include "base/utils/utils.h"
#include "base/geometry/dimension.h"
#include "core/components/font/constants_converter.h"
#include "core/components_ng/render/adapter/pixelmap_image.h"
#include "core/components_ng/render/adapter/txt_font_collection.h"
#include "core/components_ng/render/drawing.h"
#include "core/components_ng/render/drawing_prop_convertor.h"
#include "core/components/common/properties/text_layout_info.h"

#include <native_drawing/drawing_canvas.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_path.h>
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_canvas.h>
#include <native_drawing/drawing_brush.h>
#include <native_drawing/drawing_pen.h>
#include <native_drawing/drawing_color.h>
#include <native_drawing/drawing_font_collection.h>
#include <native_drawing/drawing_register_font.h>
#include <native_drawing/drawing_text_declaration.h>
#include <native_drawing/drawing_text_typography.h>
#include <native_drawing/drawing_record_cmd.h>
#include "recording/recording_canvas.h"

namespace Keels::Ace::NG {
namespace {
const std::u16string ELLIPSIS = u"\u2026";
const std::u16string SYMBOL_TRANS = u"\uF0001";
const int32_t LENGTH_INCREMENT = 2;
constexpr char16_t NEWLINE_CODE = u'\n';
constexpr float TEXT_SPLIT_RATIO = 0.6f;
} // namespace

RefPtr<Paragraph> Paragraph::Create(const ParagraphStyle& paraStyle, const RefPtr<FontCollection>& fontCollection)
{
    auto txtFontCollection = DynamicCast<TxtFontCollection>(fontCollection);
    CHECK_NULL_RETURN(txtFontCollection, nullptr);
    auto sharedFontCollection = txtFontCollection->GetRawFontCollection();
    return AceType::MakeRefPtr<TxtParagraphOhos>(paraStyle, sharedFontCollection);
}

RefPtr<Paragraph> Paragraph::Create(void* rsParagraph)
{
    return AceType::MakeRefPtr<TxtParagraphOhos>(rsParagraph);
}

OH_Drawing_RectHeightStyle ConvertRectHeightStyle(RectHeightPolicy policy)
{
    return policy == RectHeightPolicy::COVER_TEXT ? RECT_HEIGHT_STYLE_TIGHT : RECT_HEIGHT_STYLE_MAX;
}

float GetBoxLeft(OH_Drawing_TextBox* textBox, size_t index)
{
    return OH_Drawing_GetLeftFromTextBox(textBox, static_cast<int>(index));
}

float GetBoxRight(OH_Drawing_TextBox* textBox, size_t index)
{
    return OH_Drawing_GetRightFromTextBox(textBox, static_cast<int>(index));
}

float GetBoxTop(OH_Drawing_TextBox* textBox, size_t index)
{
    return OH_Drawing_GetTopFromTextBox(textBox, static_cast<int>(index));
}

float GetBoxBottom(OH_Drawing_TextBox* textBox, size_t index)
{
    return OH_Drawing_GetBottomFromTextBox(textBox, static_cast<int>(index));
}

bool IsLtrBox(OH_Drawing_TextBox* textBox, size_t index)
{
    return OH_Drawing_GetTextDirectionFromTextBox(textBox, static_cast<int>(index)) == TEXT_DIRECTION_LTR;
}

void FillLineMetrics(LineMetrics& dst, const OH_Drawing_LineMetrics& src)
{
    dst.x = src.x;
    dst.y = src.y;
    dst.ascender = src.ascender;
    dst.descender = src.descender;
    dst.capHeight = src.capHeight;
    dst.xHeight = src.xHeight;
    dst.width = src.width;
    dst.height = src.height;
}

bool TxtParagraphOhos::IsValid()
{
    return GetParagraph() != nullptr;
}

void TxtParagraphOhos::CreateBuilder()
{
    ACE_TEXT_SCOPED_TRACE("TxtParagraphOhos::CreateBuilder");
    CHECK_NULL_VOID(!hasExternalParagraph_);
    placeholderPosition_.clear();
#ifdef OHOS_FUSION_MODE
    ohFontCollection_ = OH_Drawing_CreateSharedFontCollection();
    ohParagraphStyle_ = OH_Drawing_CreateTypographyStyle();
    ohBuilder_ = OH_Drawing_CreateTypographyHandler(ohParagraphStyle_, ohFontCollection_);
#endif
}

void TxtParagraphOhos::PushStyle(const TextStyle& style)
{
    textAlign_ = style.GetTextAlign();
    Rosen::TextStyle txtStyle;
    Constants::ConvertTxtStyle(style, PipelineContext::GetCurrentContext(), txtStyle);
#ifdef OHOS_FUSION_MODE
    if (!ohBuilder_) {
        CreateBuilder();
    }
    OH_Drawing_TextStyle* textStyle = OH_Drawing_CreateTextStyle();
    OH_Drawing_SetTextStyleFontSize(textStyle, txtStyle.fontSize);
    OH_Drawing_SetTextStyleColor(textStyle, txtStyle.color.CastToColorQuad());
    // Set other text style properties to textStyle here if needed
    OH_Drawing_TypographyHandlerPushTextStyle(ohBuilder_, textStyle);
    ohTextStyles_.emplace_back(textStyle);
#endif
}

void TxtParagraphOhos::PopStyle()
{
#ifdef OHOS_FUSION_MODE
    if (ohBuilder_) {
        OH_Drawing_TypographyHandlerPopTextStyle(ohBuilder_);
    }
#endif
}

void TxtParagraphOhos::AddText(const std::u16string& text)
{
#ifdef OHOS_FUSION_MODE
    if (!ohBuilder_) {
        CreateBuilder();
    }
    OH_Drawing_TypographyHandlerAddEncodedText(
        ohBuilder_, text.data(), text.size() * sizeof(char16_t), OH_Drawing_TextEncoding::TEXT_ENCODING_UTF16);
#endif
}

void TxtParagraphOhos::AddSymbol(const std::uint32_t& symbolId)
{
#ifdef OHOS_FUSION_MODE
    if (!ohBuilder_) {
        CreateBuilder();
    }
    OH_Drawing_TypographyHandlerAddSymbol(ohBuilder_, symbolId);
#endif
}

int32_t TxtParagraphOhos::AddPlaceholder(const PlaceholderRun& span)
{
#ifdef OHOS_FUSION_MODE
    if (!ohBuilder_) {
        CreateBuilder();
    }
    OH_Drawing_PlaceholderSpan placeholder {};
    placeholder.width = span.width;
    placeholder.height = span.height;
    placeholder.alignment = static_cast<OH_Drawing_PlaceholderVerticalAlignment>(span.alignment);
    placeholder.baseline = static_cast<OH_Drawing_TextBaseline>(span.baseline);
    placeholder.baselineOffset = span.baseline_offset;
    OH_Drawing_TypographyHandlerAddPlaceholder(ohBuilder_, &placeholder);
#endif
    auto position = static_cast<size_t>(placeholderCnt_) + text_.length();
    placeholderPosition_.emplace_back(position);
    return placeholderCnt_++;
}

void TxtParagraphOhos::Build()
{
#ifdef OHOS_FUSION_MODE
    if (ohParagraph_) {
        OH_Drawing_DestroyTypography(ohParagraph_);
        ohParagraph_ = nullptr;
    }
    if (ohBuilder_) {
        ohParagraph_ = OH_Drawing_CreateTypography(ohBuilder_);
    }
#endif
}

uint32_t TxtParagraphOhos::destructCount = 0;

TxtParagraphOhos::~TxtParagraphOhos()
{
    if (destructCount % 100 == 0) {
        TAG_LOGI(AceLogTag::ACE_TEXT_FIELD,
            "destroy TxtParagraphOhos with placeholderCnt_ %{public}d, textAlign_ %{public}d, count %{public}u",
            placeholderCnt_, static_cast<int>(textAlign_), destructCount);
    }
    destructCount++;
#ifdef OHOS_FUSION_MODE
    if (ohParagraph_) {
        OH_Drawing_DestroyTypography(ohParagraph_);
        ohParagraph_ = nullptr;
    }
    for (auto* textStyle : ohTextStyles_) {
        OH_Drawing_DestroyTextStyle(textStyle);
    }
    ohTextStyles_.clear();
 	OH_Drawing_DestroyTypographyHandler(ohBuilder_);
 	OH_Drawing_DestroyTypographyStyle(ohParagraphStyle_);
 	OH_Drawing_DestroyFontCollection(ohFontCollection_);
#endif
}

void TxtParagraphOhos::Reset()
{
#ifdef OHOS_FUSION_MODE
    if (ohParagraph_) {
        OH_Drawing_DestroyTypography(ohParagraph_);
        ohParagraph_ = nullptr;
    }
#endif
}

void TxtParagraphOhos::Layout(float width)
{
    OTHER_DURATION();
    ACE_TEXT_SCOPED_TRACE("TxtParagraphOhos::Layout");
    auto* paragraph = GetParagraph();
    CHECK_NULL_VOID(!hasExternalParagraph_ && paragraph);
    OH_Drawing_TypographyLayout(reinterpret_cast<OH_Drawing_Typography*>(paragraph), width);
}

float TxtParagraphOhos::GetHeight()
{
    auto* paragraph = GetParagraph();
    CHECK_NULL_RETURN(paragraph, 0.0f);
    return static_cast<float>(OH_Drawing_TypographyGetHeight(reinterpret_cast<OH_Drawing_Typography*>(paragraph)));
}

float TxtParagraphOhos::GetTextWidth()
{
    auto* paragraph = GetParagraph();
    CHECK_NULL_RETURN(paragraph, 0.0f);
    if (GetLineCount() == 1) {
        return std::max(GetLongestLine(), GetMaxIntrinsicWidth());
    }
    return GetLongestLine();
}

size_t TxtParagraphOhos::GetLineCount()
{
    auto* paragraph = GetParagraph();
    CHECK_NULL_RETURN(paragraph, 0);
    return OH_Drawing_TypographyGetLineCount(reinterpret_cast<OH_Drawing_Typography*>(paragraph));
}

float TxtParagraphOhos::GetMaxIntrinsicWidth()
{
    auto* paragraph = GetParagraph();
    CHECK_NULL_RETURN(paragraph, 0.0f);
    return static_cast<float>(OH_Drawing_TypographyGetMaxIntrinsicWidth(reinterpret_cast<OH_Drawing_Typography*>(paragraph)));
}

bool TxtParagraphOhos::DidExceedMaxLines()
{
    auto* paragraph = GetParagraph();
    CHECK_NULL_RETURN(paragraph, false);
    return OH_Drawing_TypographyDidExceedMaxLines(reinterpret_cast<OH_Drawing_Typography*>(paragraph));
}

float TxtParagraphOhos::GetLongestLine()
{
    auto* paragraph = GetParagraph();
    CHECK_NULL_RETURN(paragraph, 0.0f);
    return static_cast<float>(OH_Drawing_TypographyGetLongestLine(reinterpret_cast<OH_Drawing_Typography*>(paragraph)));
}

float TxtParagraphOhos::GetLongestLineWithIndent()
{
    auto* paragraph = GetParagraph();
    CHECK_NULL_RETURN(paragraph, 0.0f);
    return static_cast<float>(OH_Drawing_TypographyGetLongestLineWithIndent(reinterpret_cast<OH_Drawing_Typography*>(paragraph)));
}

float TxtParagraphOhos::GetMaxWidth()
{
    auto* paragraph = GetParagraph();
    CHECK_NULL_RETURN(paragraph, 0.0f);
    return static_cast<float>(OH_Drawing_TypographyGetMaxWidth(reinterpret_cast<OH_Drawing_Typography*>(paragraph)));
}

float TxtParagraphOhos::GetAlphabeticBaseline()
{
    auto* paragraph = GetParagraph();
    CHECK_NULL_RETURN(paragraph, 0.0f);
    return static_cast<float>(OH_Drawing_TypographyGetAlphabeticBaseline(reinterpret_cast<OH_Drawing_Typography*>(paragraph)));
}

float TxtParagraphOhos::GetCharacterWidth(int32_t index)
{
    auto* paragraph = GetParagraph();
    CHECK_NULL_RETURN(paragraph, 0.0f);
    auto* boxes =
        OH_Drawing_TypographyGetRectsForRange(reinterpret_cast<OH_Drawing_Typography*>(paragraph), index, index + 1, RECT_HEIGHT_STYLE_MAX, RECT_WIDTH_STYLE_TIGHT);
    if (!boxes || OH_Drawing_GetSizeOfTextBox(boxes) == 0) {
        OH_Drawing_TypographyDestroyTextBox(boxes);
        return 0.0f;
    }
    auto width = OH_Drawing_GetRightFromTextBox(boxes, 0) - OH_Drawing_GetLeftFromTextBox(boxes, 0);
    OH_Drawing_TypographyDestroyTextBox(boxes);
    return width;
}

void TxtParagraphOhos::Paint(RSCanvas& canvas, float x, float y)
{
    ACE_TEXT_SCOPED_TRACE("TxtParagraphOhos::Paint");
    auto paragrah = GetParagraph();
    CHECK_NULL_VOID(paragrah);
#ifndef USE_ROSEN_DRAWING
    SkCanvas* skCanvas = canvas.GetImpl<RSSkCanvas>()->ExportSkCanvas();
    CHECK_NULL_VOID(skCanvas);
    paragrah->Paint(skCanvas, x, y);
#else
#ifdef OHOS_FUSION_MODE
    auto recordingCanvas = reinterpret_cast<Rosen::Drawing::RecordingCanvas*>(&canvas);
    CHECK_NULL_VOID(recordingCanvas);
    CHECK_NULL_VOID(recordingCanvas->ohRecordCanvas);
    auto typography = reinterpret_cast<Keels::Rosen::Typography*>(paragrah);
    if (typography && animationFunc_) {
        typography->SetAnimation(animationFunc_);
    }
    OH_Drawing_TypographyPaint(reinterpret_cast<OH_Drawing_Typography*>(paragrah), recordingCanvas->ohRecordCanvas, x, y);
#else
    paragrah->Paint(&canvas, x, y);
#endif
#endif
    if (paraStyle_.leadingMargin && paraStyle_.leadingMargin->pixmap) {
        auto size = paraStyle_.leadingMargin->size;
        CaretMetricsF metrics;
        auto flag = ComputeOffsetForCaretUpstream(0, metrics) || ComputeOffsetForCaretDownstream(0, metrics);
        if (flag) {
            x += metrics.offset.GetX() - size.Width().ConvertToPx();
            auto sizeRect = SizeF(size.Width().ConvertToPx(), size.Height().ConvertToPx());
            y += Alignment::GetAlignPosition(
                SizeF(sizeRect.Width(), metrics.height), sizeRect, paraStyle_.leadingMarginAlign)
                     .GetY();
        }
        auto canvasImage = PixelMapImage::Create(paraStyle_.leadingMargin->pixmap);
        auto pixelMapImage = DynamicCast<PixelMapImage>(canvasImage);
        CHECK_NULL_VOID(pixelMapImage);
        auto& rsCanvas = const_cast<RSCanvas&>(canvas);
        auto width = size.Width().ConvertToPx();
        auto height = size.Height().ConvertToPx();
        pixelMapImage->DrawRect(rsCanvas, ToRSRect(RectF(x, y, width, height)));
    }
}

#ifndef USE_ROSEN_DRAWING
void TxtParagraphOhos::Paint(SkCanvas* skCanvas, float x, float y)
{
    auto paragrah = GetParagraph();
    CHECK_NULL_VOID(skCanvas && paragrah);
    paragrah->Paint(skCanvas, x, y);
}
#endif

// ToDo:adjust index
int32_t TxtParagraphOhos::GetGlyphIndexByCoordinate(const Offset& offset, bool isSelectionPos)
{
    auto result = GetGlyphPositionAtCoordinate(offset);
    auto index = static_cast<int32_t>(result.position_);
    if (isSelectionPos) {
        AdjustIndexForward(offset, true, index);
    }
    return index;
}

PositionWithAffinity TxtParagraphOhos::GetGlyphPositionAtCoordinate(const Offset& offset)
{
    PositionWithAffinity finalResult(0, TextAffinity::UPSTREAM);
    auto* paragraph = GetParagraph();
    CHECK_NULL_RETURN(paragraph, finalResult);
    auto* result = OH_Drawing_TypographyGetGlyphPositionAtCoordinate(paragraph, offset.GetX(), offset.GetY());
    CHECK_NULL_RETURN(result, finalResult);
    finalResult.position_ = OH_Drawing_GetPositionFromPositionAndAffinity(result);
    finalResult.affinity_ = static_cast<TextAffinity>(OH_Drawing_GetAffinityFromPositionAndAffinity(result));
    return finalResult;
}

void TxtParagraphOhos::AdjustIndexForward(const Offset& offset, bool compareOffset, int32_t& index)
{
   if (index < 0) {
        index = 0;
        return;
    }
    auto totalLen = static_cast<size_t>(placeholderCnt_) + text_.length();
    if (static_cast<unsigned int>(index) == totalLen) {
        --index;
        AdjustIndexForward(offset, false, index);
        return;
    }
    auto next = index + 1;
    auto start = 0;
    auto end = 0;
    if (IsIndexInEmoji(index, start, end)) {
        index = start;
        next = end;
    }
    auto* paragraph = GetParagraph();
    CHECK_NULL_VOID(paragraph);
    auto* boxes = OH_Drawing_TypographyGetRectsForRange(
        reinterpret_cast<OH_Drawing_Typography*>(paragraph), index, next, RECT_HEIGHT_STYLE_MAX, RECT_WIDTH_STYLE_TIGHT);
    if (!boxes || OH_Drawing_GetSizeOfTextBox(boxes) == 0) {
        OH_Drawing_TypographyDestroyTextBox(boxes);
        --index;
        AdjustIndexForward(offset, false, index);
        return;
    }
    auto left = OH_Drawing_GetLeftFromTextBox(boxes, 0);
    auto right = OH_Drawing_GetRightFromTextBox(boxes, 0);
    auto top = OH_Drawing_GetTopFromTextBox(boxes, 0);
    OH_Drawing_TypographyDestroyTextBox(boxes);
    if (compareOffset && (LessNotEqual(offset.GetY(), top) || LessNotEqual(offset.GetX(), left))) {
        --index;
        AdjustIndexForward(offset, false, index);
    } else if (NearEqual(left, right)) {
        --index;
        AdjustIndexForward(offset, false, index);
    }
}

bool TxtParagraphOhos::CalCulateAndCheckPreIsPlaceholder(int32_t index, int32_t& extent)
{
    for (auto placeholderIndex : placeholderPosition_) {
        if (placeholderIndex == static_cast<size_t>(index)) {
            return true;
        } else if (placeholderIndex < static_cast<size_t>(index)) {
            extent--;
        }
    }
    return false;
}

bool TxtParagraphOhos::ComputeOffsetForCaretUpstream(int32_t extent, CaretMetricsF& result, bool needLineHighest)
{
   auto* paragraph = GetParagraph();
    if (!paragraph) {
        return false;
    }
    if (empty()) {
        return HandleCaretWhenEmpty(result);
    }
    if (static_cast<size_t>(extent) > GetParagraphLength()) {
        extent = static_cast<int32_t>(GetParagraphLength());
    }
    extent = AdjustIndexForEmoji(extent);
    char16_t prevChar = 0;
    if (static_cast<size_t>(extent) <= text_.length() && extent > 0) {
        prevChar = text_[std::max(0, extent - 1)];
    }
    result.Reset();
    int32_t graphemeClusterLength = StringUtils::NotInUtf16Bmp(prevChar) ? 2 : 1;
    int32_t prev = extent - graphemeClusterLength;
    auto heightStyle = needLineHighest ? RECT_HEIGHT_STYLE_MAX : RECT_HEIGHT_STYLE_TIGHT;
    auto* boxes = OH_Drawing_TypographyGetRectsForRange(paragraph, std::max(prev, 0), extent, heightStyle, RECT_WIDTH_STYLE_TIGHT);
    while ((!boxes || OH_Drawing_GetSizeOfTextBox(boxes) == 0) && !text_.empty()) {
        OH_Drawing_TypographyDestroyTextBox(boxes);
        graphemeClusterLength *= 2;
        prev = extent - graphemeClusterLength;
        boxes = OH_Drawing_TypographyGetRectsForRange(
            paragraph, std::max(prev, 0), extent, heightStyle, RECT_WIDTH_STYLE_TIGHT);
        if (prev < 0) {
            break;
        }
    }
    if (!boxes || OH_Drawing_GetSizeOfTextBox(boxes) == 0) {
        OH_Drawing_TypographyDestroyTextBox(boxes);
        return false;
    }
    size_t lastIndex = OH_Drawing_GetSizeOfTextBox(boxes) - 1;
    auto preIsPlaceholder = CalCulateAndCheckPreIsPlaceholder(extent - 1, extent);
    prevChar = (extent > 0 && static_cast<size_t>(extent - 1) < text_.length()) ? text_[extent - 1] : 0;
    bool hasNextChar = static_cast<size_t>(extent) < text_.length() && text_[extent] != 0;
    if (prevChar == NEWLINE_CODE && !hasNextChar && !preIsPlaceholder) {
        float y = GetBoxBottom(boxes, lastIndex);
        result.height = GetBoxBottom(boxes, lastIndex) - GetBoxTop(boxes, lastIndex);
        if (LessNotEqual(y, OH_Drawing_TypographyGetHeight(paragraph))) {
            result.offset.SetX(MakeEmptyOffsetX());
            result.offset.SetY(y);
            OH_Drawing_TypographyDestroyTextBox(boxes);
            return true;
        }
    }
    auto isLtr = IsLtrBox(boxes, lastIndex);
    double caretStart = isLtr ? GetBoxRight(boxes, lastIndex) : GetBoxLeft(boxes, lastIndex);
    float offsetX = std::min(static_cast<float>(caretStart),
        std::max(GetLongestLine(), static_cast<float>(OH_Drawing_TypographyGetMaxWidth(paragraph))));
    result.offset.SetX(offsetX);
    result.offset.SetY(GetBoxTop(boxes, lastIndex));
    result.height = GetBoxBottom(boxes, lastIndex) - GetBoxTop(boxes, lastIndex);
    OH_Drawing_TypographyDestroyTextBox(boxes);
    return true;
}

float TxtParagraphOhos::MakeEmptyOffsetX()
{
    auto width = GetMaxWidth();
    switch (textAlign_) {
        case TextAlign::CENTER:
            return width * 0.5f;
        case TextAlign::END:
            return width;
        case TextAlign::START:
        default:
            return 0.0f;
    }
}

bool TxtParagraphOhos::ComputeOffsetForCaretDownstream(int32_t extent, CaretMetricsF& result, bool needLineHighest)
{
   auto* paragraph = GetParagraph();
    if (!paragraph || static_cast<size_t>(extent) >= GetParagraphLength()) {
        return false;
    }
    result.Reset();
    auto heightStyle = needLineHighest ? RECT_HEIGHT_STYLE_MAX : RECT_HEIGHT_STYLE_TIGHT;
    auto getTextRects = [paragraph, heightStyle](int32_t start, int32_t end) {
        return OH_Drawing_TypographyGetRectsForRange(reinterpret_cast<OH_Drawing_Typography*>(paragraph), start, end, heightStyle, RECT_WIDTH_STYLE_TIGHT);
    };
    extent = AdjustIndexForEmoji(extent);
    auto* boxes = getTextRects(extent, extent + 1);
    if ((!boxes || OH_Drawing_GetSizeOfTextBox(boxes) == 0) && !text_.empty()) {
        OH_Drawing_TypographyDestroyTextBox(boxes);
        boxes = getTextRects(extent, extent + LENGTH_INCREMENT);
        int32_t start = 0;
        int32_t end = 0;
        if ((!boxes || OH_Drawing_GetSizeOfTextBox(boxes) == 0) && GetWordBoundary(extent, start, end)) {
            OH_Drawing_TypographyDestroyTextBox(boxes);
            boxes = getTextRects(extent, end);
        }
    }
    if (!boxes || OH_Drawing_GetSizeOfTextBox(boxes) == 0) {
        OH_Drawing_TypographyDestroyTextBox(boxes);
        return false;
    }
    auto isLtr = IsLtrBox(boxes, 0);
    double caretStart = isLtr ? GetBoxLeft(boxes, 0) : GetBoxRight(boxes, 0);
    double offsetX = std::min(caretStart, OH_Drawing_TypographyGetMaxWidth(reinterpret_cast<OH_Drawing_Typography*>(paragraph)));
    result.offset.SetX(offsetX);
    result.offset.SetY(GetBoxTop(boxes, 0));
    result.height = GetBoxBottom(boxes, 0) - GetBoxTop(boxes, 0);
    OH_Drawing_TypographyDestroyTextBox(boxes);
    return true;
}

void TxtParagraphOhos::GetRectsForRange(int32_t start, int32_t end, std::vector<RectF>& selectedRects)
{
    auto adjustStart = AdjustIndexForEmoji(start);
    auto adjustEnd = AdjustIndexForEmoji(end);
    GetRectsForRangeInner(adjustStart, adjustEnd, selectedRects, RectHeightPolicy::COVER_LINE);
}

void TxtParagraphOhos::GetTightRectsForRange(int32_t start, int32_t end, std::vector<RectF>& selectedRects)
{
    auto adjustStart = AdjustIndexForEmoji(start);
    auto adjustEnd = AdjustIndexForEmoji(end);
    GetRectsForRangeInner(adjustStart, adjustEnd, selectedRects, RectHeightPolicy::COVER_TEXT);
}

void TxtParagraphOhos::GetRectsForRangeInner(
    int32_t start, int32_t end, std::vector<RectF>& selectedRects, RectHeightPolicy rectHeightPolicy)
{
   auto* paragraph = GetParagraph();
    CHECK_NULL_VOID(paragraph);
    auto* boxes = OH_Drawing_TypographyGetRectsForRange(
        reinterpret_cast<OH_Drawing_Typography*>(paragraph), start, end, ConvertRectHeightStyle(rectHeightPolicy), RECT_WIDTH_STYLE_TIGHT);
    if (!boxes) {
        return;
    }
    auto size = OH_Drawing_GetSizeOfTextBox(boxes);
    for (size_t i = 0; i < size; ++i) {
        selectedRects.emplace_back(GetBoxLeft(boxes, i), GetBoxTop(boxes, i), GetBoxRight(boxes, i) - GetBoxLeft(boxes, i),
            GetBoxBottom(boxes, i) - GetBoxTop(boxes, i));
    }
    OH_Drawing_TypographyDestroyTextBox(boxes);
}

int32_t TxtParagraphOhos::AdjustIndexForEmoji(int32_t index)
{
    int32_t start = 0;
    int32_t end = 0;
    if (IsIndexInEmoji(index, start, end)) {
        return end;
    }
    return index;
}

bool TxtParagraphOhos::IsIndexInEmoji(int32_t index, int32_t& emojiStart, int32_t& emojiEnd)
{
    auto paragrah = GetParagraph();
    CHECK_NULL_RETURN(paragrah, false);
    int32_t start = 0;
    int32_t end = 0;
    if (!GetWordBoundary(index, start, end)) {
        return false;
    }
    std::vector<RectF> selectedRects;
    // if index in emoji or the first or the last, selectedRects is empty and
    // 'end' will be emoji's end index or 0 or the max index.
    GetRectsForRangeInner(index, end, selectedRects);
    if (selectedRects.empty()) {
        emojiStart = start;
        emojiEnd = end;
        return true;
    }
    return false;
}

void TxtParagraphOhos::GetRectsForPlaceholders(std::vector<RectF>& selectedRects)
{
    auto* paragraph = GetParagraph();
    CHECK_NULL_VOID(paragraph);
    auto* boxes = OH_Drawing_TypographyGetRectsForPlaceholders(reinterpret_cast<OH_Drawing_Typography*>(paragraph));
    if (!boxes) {
        return;
    }
    auto size = OH_Drawing_GetSizeOfTextBox(boxes);
    for (size_t i = 0; i < size; ++i) {
        selectedRects.emplace_back(GetBoxLeft(boxes, i), GetBoxTop(boxes, i), GetBoxRight(boxes, i) - GetBoxLeft(boxes, i),
            GetBoxBottom(boxes, i) - GetBoxTop(boxes, i));
    }
    OH_Drawing_TypographyDestroyTextBox(boxes);
}

bool TxtParagraphOhos::CalcCaretMetricsByPosition(
    int32_t extent, CaretMetricsF& caretCaretMetric, TextAffinity textAffinity, bool needLineHighest)
{
    CaretMetricsF metrics;
    bool computeSuccess = false;
    if (textAffinity == TextAffinity::DOWNSTREAM) {
        computeSuccess = ComputeOffsetForCaretDownstream(extent, metrics, needLineHighest) ||
                         ComputeOffsetForCaretUpstream(extent, metrics, needLineHighest);
    } else {
        computeSuccess = ComputeOffsetForCaretUpstream(extent, metrics, needLineHighest) ||
                         ComputeOffsetForCaretDownstream(extent, metrics, needLineHighest);
    }
    if (computeSuccess) {
        if (metrics.height <= 0 || std::isnan(metrics.height)) {
            // The reason may be text lines is exceed the paragraph maxline.
            return false;
        }
        caretCaretMetric = metrics;
        return true;
    }
    return false;
}

bool TxtParagraphOhos::CalcCaretMetricsByPosition(
    int32_t extent, CaretMetricsF& caretCaretMetric, const OffsetF& lastTouchOffset, TextAffinity& textAffinity)
{
    CaretMetricsF metricsUpstream;
    CaretMetricsF metricsDownstream;
    auto downStreamSuccess = ComputeOffsetForCaretDownstream(extent, metricsDownstream);
    auto upStreamSuccess = ComputeOffsetForCaretUpstream(extent, metricsUpstream);
    if (downStreamSuccess || upStreamSuccess) {
        if ((metricsDownstream.offset.GetY() < lastTouchOffset.GetY()) && downStreamSuccess) {
            caretCaretMetric = metricsDownstream;
            textAffinity = TextAffinity::DOWNSTREAM;
        } else if (upStreamSuccess) {
            caretCaretMetric = metricsUpstream;
            textAffinity = TextAffinity::UPSTREAM;
        } else {
            caretCaretMetric = metricsDownstream;
            textAffinity = TextAffinity::DOWNSTREAM;
        }
        return true;
    }
    textAffinity = TextAffinity::DOWNSTREAM;
    return false;
}

void TxtParagraphOhos::SetIndents(const std::vector<float>& indents)
{
    auto* paragraph = GetParagraph();
    CHECK_NULL_VOID(paragraph);
    OH_Drawing_TypographySetIndents(paragraph, static_cast<int>(indents.size()), indents.data());
}

bool TxtParagraphOhos::GetWordBoundary(int32_t offset, int32_t& start, int32_t& end)
{
    auto* paragraph = GetParagraph();
    CHECK_NULL_RETURN(paragraph, false);
    auto* range = OH_Drawing_TypographyGetWordBoundary(paragraph, static_cast<size_t>(offset));
    CHECK_NULL_RETURN(range, false);
    start = static_cast<int32_t>(OH_Drawing_GetStartFromRange(range));
    end = static_cast<int32_t>(OH_Drawing_GetEndFromRange(range));
    return true;
}

void TxtParagraphOhos::HandleTextAlign(CaretMetricsF& result, TextAlign align)
{
    auto width = GetMaxWidth();
    float offsetX = 0.0f;
    switch (align) {
        case TextAlign::CENTER:
            offsetX = width * 0.5f;
            break;
        case TextAlign::END:
            offsetX = width;
            break;
        case TextAlign::START:
        default:
            break;
    }
    result.offset.SetX(offsetX);
}

void TxtParagraphOhos::HandleLeadingMargin(CaretMetricsF& result, LeadingMargin leadingMargin)
{
    result.offset.SetX(leadingMargin.size.Width().ConvertToPx());
}

bool TxtParagraphOhos::HandleCaretWhenEmpty(CaretMetricsF& result)
{
    auto* paragraph = GetParagraph();
    if (!paragraph || OH_Drawing_TypographyGetLineCount(paragraph) == 0) {
        return false;
    }
    result.offset.Reset();
    auto* boxes = OH_Drawing_TypographyGetRectsForRange(paragraph, 0, 1, RECT_HEIGHT_STYLE_TIGHT, RECT_WIDTH_STYLE_TIGHT);
    if (!boxes || OH_Drawing_GetSizeOfTextBox(boxes) == 0) {
        result.height = OH_Drawing_TypographyGetHeight(paragraph);
        auto lineHeight = paraStyle_.lineHeight;
        if (lineHeight.IsValid()) {
            result.offset.SetY(std::max(lineHeight.ConvertToPx() - result.height, 0.0));
        }
        OH_Drawing_TypographyDestroyTextBox(boxes);
    } else {
        result.height = GetBoxBottom(boxes, 0) - GetBoxTop(boxes, 0);
        result.offset.SetY(GetBoxTop(boxes, 0));
        OH_Drawing_TypographyDestroyTextBox(boxes);
    }
    if (paraStyle_.align != TextAlign::START) {
        HandleTextAlign(result, paraStyle_.align);
    } else {
        if (paraStyle_.leadingMargin) {
            HandleLeadingMargin(result, *(paraStyle_.leadingMargin));
        }
        result.offset.SetX(result.offset.GetX() + paraStyle_.indent.ConvertToPx());
    }
    return true;
}

LineMetrics TxtParagraphOhos::GetLineMetricsByRectF(RectF& rect)
{
    LineMetrics lineMetrics;
    auto* paragraph = GetParagraph();
    CHECK_NULL_RETURN(paragraph, lineMetrics);
    auto* metrics = OH_Drawing_TypographyGetLineMetrics(paragraph);
    CHECK_NULL_RETURN(metrics, lineMetrics);
    auto size = OH_Drawing_LineMetricsGetSize(metrics);
    if (size == 0) {
        OH_Drawing_DestroyLineMetrics(metrics);
        return lineMetrics;
    }
    auto top = std::floor(rect.Top() + 0.5);
    auto bottom = std::floor(rect.Bottom() + 0.5);
    size_t res = size - 1;
    for (size_t index = 0; index + 1 < size; index++) {
        if (metrics[index].y <= top && metrics[index + 1].y >= bottom) {
            res = index;
            break;
        }
    }
    FillLineMetrics(lineMetrics, metrics[res]);
    OH_Drawing_DestroyLineMetrics(metrics);
    return lineMetrics;
}

TextLineMetrics TxtParagraphOhos::GetLineMetrics(size_t lineNumber)
{
    TextLineMetrics lineMetrics;
    auto* paragraph = GetParagraph();
    CHECK_NULL_RETURN(paragraph, lineMetrics);
    OH_Drawing_LineMetrics metric {};
    if (!OH_Drawing_TypographyGetLineMetricsAt(paragraph, static_cast<int>(lineNumber), &metric)) {
        return lineMetrics;
    }
    lineMetrics.ascender = metric.ascender;
    lineMetrics.descender = metric.descender;
    lineMetrics.capHeight = metric.capHeight;
    lineMetrics.xHeight = metric.xHeight;
    lineMetrics.width = metric.width;
    lineMetrics.height = metric.height;
    lineMetrics.x = metric.x;
    lineMetrics.y = metric.y;
    lineMetrics.startIndex = metric.startIndex;
    lineMetrics.endIndex = metric.endIndex;
    lineMetrics.baseline = metric.y + metric.ascender;
    lineMetrics.lineNumber = lineNumber;
    lineMetrics.firstCharMetrics.fFlags = metric.firstCharMetrics.flags;
    lineMetrics.firstCharMetrics.fTop = metric.firstCharMetrics.top;
    lineMetrics.firstCharMetrics.fAscent = metric.firstCharMetrics.ascent;
    lineMetrics.firstCharMetrics.fDescent = metric.firstCharMetrics.descent;
    lineMetrics.firstCharMetrics.fBottom = metric.firstCharMetrics.bottom;
    lineMetrics.firstCharMetrics.fLeading = metric.firstCharMetrics.leading;
    lineMetrics.firstCharMetrics.fAvgCharWidth = metric.firstCharMetrics.avgCharWidth;
    lineMetrics.firstCharMetrics.fMaxCharWidth = metric.firstCharMetrics.maxCharWidth;
    lineMetrics.firstCharMetrics.fXMin = metric.firstCharMetrics.xMin;
    lineMetrics.firstCharMetrics.fXMax = metric.firstCharMetrics.xMax;
    lineMetrics.firstCharMetrics.fXHeight = metric.firstCharMetrics.xHeight;
    lineMetrics.firstCharMetrics.fCapHeight = metric.firstCharMetrics.capHeight;
    lineMetrics.firstCharMetrics.fUnderlineThickness = metric.firstCharMetrics.underlineThickness;
    lineMetrics.firstCharMetrics.fUnderlinePosition = metric.firstCharMetrics.underlinePosition;
    lineMetrics.firstCharMetrics.fStrikeoutThickness = metric.firstCharMetrics.strikeoutThickness;
    lineMetrics.firstCharMetrics.fStrikeoutPosition = metric.firstCharMetrics.strikeoutPosition;
    return lineMetrics;
}

void TxtParagraphOhos::SetRunMetrics(RunMetrics& runMetrics, const Keels::Rosen::RunMetrics& runMetricsRes)
{
    auto textStyleRes = runMetricsRes.textStyle;
    runMetrics.textStyle.SetTextDecoration(static_cast<TextDecoration>(textStyleRes->decoration));
    Color color;
    color.SetValue(textStyleRes->color.CastToColorQuad());
    runMetrics.textStyle.SetTextColor(color);
    runMetrics.textStyle.SetFontWeight(static_cast<FontWeight>(textStyleRes->fontWeight));
    runMetrics.textStyle.SetFontStyle(static_cast<FontStyle>(textStyleRes->fontStyle));
    runMetrics.textStyle.SetTextBaseline(static_cast<TextBaseline>(textStyleRes->baseline));
    runMetrics.textStyle.SetFontFamilies(textStyleRes->fontFamilies);
    runMetrics.textStyle.SetFontSize(Dimension(textStyleRes->fontSize, DimensionUnit::VP));
    runMetrics.textStyle.SetLetterSpacing(Dimension(textStyleRes->letterSpacing, DimensionUnit::VP));
    runMetrics.textStyle.SetWordSpacing(Dimension(textStyleRes->wordSpacing, DimensionUnit::VP));
    runMetrics.textStyle.SetHeightScale(textStyleRes->heightScale);
    runMetrics.textStyle.SetHalfLeading(textStyleRes->halfLeading);
    runMetrics.textStyle.SetHeightOnly(textStyleRes->heightOnly);
    auto& ellipsis = textStyleRes->ellipsis;
    if (ellipsis == StringUtils::DEFAULT_USTRING || ellipsis.empty()) {
        runMetrics.textStyle.SetEllipsis(u"");
    } else {
        runMetrics.textStyle.SetEllipsis(ellipsis);
    }
    runMetrics.textStyle.SetEllipsisMode(static_cast<EllipsisMode>(textStyleRes->ellipsisModal));
    runMetrics.textStyle.SetLocale(textStyleRes->locale);

    auto fontMetricsRes = runMetricsRes.fontMetrics;
    runMetrics.fontMetrics.fFlags = fontMetricsRes.fFlags;
    runMetrics.fontMetrics.fTop = fontMetricsRes.fTop;
    runMetrics.fontMetrics.fAscent = fontMetricsRes.fAscent;
    runMetrics.fontMetrics.fDescent = fontMetricsRes.fDescent;
    runMetrics.fontMetrics.fBottom = fontMetricsRes.fBottom;
    runMetrics.fontMetrics.fLeading = fontMetricsRes.fLeading;
    runMetrics.fontMetrics.fAvgCharWidth = fontMetricsRes.fAvgCharWidth;
    runMetrics.fontMetrics.fMaxCharWidth = fontMetricsRes.fMaxCharWidth;
    runMetrics.fontMetrics.fXMin = fontMetricsRes.fXMin;
    runMetrics.fontMetrics.fXMax = fontMetricsRes.fXMax;
    runMetrics.fontMetrics.fXHeight = fontMetricsRes.fXHeight;
    runMetrics.fontMetrics.fCapHeight = fontMetricsRes.fCapHeight;
    runMetrics.fontMetrics.fUnderlineThickness = fontMetricsRes.fUnderlineThickness;
    runMetrics.fontMetrics.fUnderlinePosition = fontMetricsRes.fUnderlinePosition;
    runMetrics.fontMetrics.fStrikeoutThickness = fontMetricsRes.fStrikeoutThickness;
    runMetrics.fontMetrics.fStrikeoutPosition = fontMetricsRes.fStrikeoutPosition;
}

bool TxtParagraphOhos::GetLineMetricsByCoordinate(const Offset& offset, LineMetrics& lineMetrics)
{
   auto lineCount = static_cast<int32_t>(GetLineCount());
    if (lineCount <= 0) {
        return false;
    }
    auto height = GetHeight();
    if (height <= 0) {
        return false;
    }
    auto* paragraph = GetParagraph();
    CHECK_NULL_RETURN(paragraph, false);
    auto averageLineHeight = height / lineCount;
    auto lineNumber = std::clamp(static_cast<int32_t>(offset.GetY() / averageLineHeight), 0, lineCount - 1);
    OH_Drawing_LineMetrics metric {};
    auto ret = OH_Drawing_TypographyGetLineMetricsAt(paragraph, lineNumber, &metric);
    while (ret) {
        if (GreatOrEqual(offset.GetY(), metric.y) && LessOrEqual(offset.GetY(), metric.y + metric.height)) {
            break;
        }
        if (LessNotEqual(offset.GetY(), metric.y)) {
            lineNumber--;
            ret = OH_Drawing_TypographyGetLineMetricsAt(paragraph, lineNumber, &metric);
            continue;
        }
        if (GreatNotEqual(offset.GetY(), metric.y + metric.height)) {
            lineNumber++;
            ret = OH_Drawing_TypographyGetLineMetricsAt(paragraph, lineNumber, &metric);
            continue;
        }
        ret = false;
    }
    if (ret) {
        FillLineMetrics(lineMetrics, metric);
    }
    return ret;
}

std::u16string TxtParagraphOhos::GetParagraphText()
{
    return text_;
}

const ParagraphStyle& TxtParagraphOhos::GetParagraphStyle() const
{
    return paraStyle_;
}

#ifndef USE_GRAPHIC_TEXT_GINE
txt::Paragraph* TxtParagraphOhos::GetParagraph()
{
    return paragraph_.get();
}
#else
OH_Drawing_Typography* TxtParagraphOhos::GetParagraph()
{
    if (ohParagraph_) {
        return ohParagraph_;
    }
    return nullptr;
}
#endif

void TxtParagraphOhos::UpdateColor(size_t from, size_t to, const Color& color)
{
#ifndef USE_GRAPHIC_TEXT_GINE
#else
    //auto paragrah = GetParagraph();
    //CHECK_NULL_VOID(paragrah);
    //auto* paragraphTxt = static_cast<Keels::Rosen::Typography*>(paragrah);
    //CHECK_NULL_VOID(paragraphTxt);
    //paragraphTxt->UpdateColor(from, to, ToRSColor(color));
#endif
}
} // namespace Keels::Ace::NG

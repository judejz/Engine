
/*
 * Copyright (c) 2021-2024 Huawei Device Co., Ltd.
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

#include "drawing_text_typography.h"

#include "utils/log.h"
#include "utils/object_mgr.h"

#ifndef USE_GRAPHIC_TEXT_GINE
#include "rosen_text/ui/font_collection.h"
#include "rosen_text/ui/typography.h"
#include "rosen_text/ui/typography_create.h"
#else
#include "rosen_text/font_collection.h"
#include "rosen_text/typography.h"
#include "rosen_text/typography_create.h"
#include "unicode/putil.h"
#endif
#include <codecvt>
#include <locale>
#include <shared_mutex>
#include <string>
#include <unicode/brkiter.h>
#include <vector>

#include "font_config.h"
#include "font_parser.h"

#ifndef USE_GRAPHIC_TEXT_GINE
using namespace rosen;
#else
using namespace Keels::Rosen;

namespace {
__attribute__((constructor)) void init()
{
#ifndef _WIN32
    u_setDataDirectory("/system/usr/ohos_icu");
#else
    u_setDataDirectory(".");
#endif
}
} // namespace
#endif

static std::shared_ptr<Keels::Rosen::Drawing::ObjectMgr> objectMgr = Keels::Rosen::Drawing::ObjectMgr::GetInstance();
static std::map<void*, size_t> arrSizeMgr;
static std::shared_mutex arrSizeMgrMutex;

static size_t GetArrSizeFromMgr(void* arrPtr)
{
    std::shared_lock<std::shared_mutex> lock(arrSizeMgrMutex);
    auto itr = arrSizeMgr.find(arrPtr);
    return itr != arrSizeMgr.end() ? itr->second : 0;
}

static void MgrSetArrSize(void* arrPtr, size_t arrSize)
{
    std::unique_lock<std::shared_mutex> lock(arrSizeMgrMutex);
    arrSizeMgr[arrPtr] = arrSize;
}

static void MgrRemoveSize(void* arrPtr)
{
    std::unique_lock<std::shared_mutex> lock(arrSizeMgrMutex);
    arrSizeMgr.erase(arrPtr);
}

template<typename T1, typename T2>
inline T1* ConvertToOriginalText(T2* ptr)
{
    return reinterpret_cast<T1*>(ptr);
}

template<typename T1, typename T2>
inline T1* ConvertToNDKText(T2* ptr)
{
    return reinterpret_cast<T1*>(ptr);
}

KEELS_DRAWING_EXPORT Keels_Drawing_TypographyStyle* Keels_Drawing_CreateTypographyStyle(void)
{
    return (Keels_Drawing_TypographyStyle*)new TypographyStyle;
}

KEELS_DRAWING_EXPORT void Keels_Drawing_DestroyTypographyStyle(Keels_Drawing_TypographyStyle* style)
{
    // __android_log_print(ANDROID_LOG_ERROR, "[CJMP]", "%s", "Keels_Drawing_DestroyTypographyStyle");
    delete ConvertToOriginalText<TypographyStyle>(style);
}

KEELS_DRAWING_EXPORT void Keels_Drawing_SetTypographyTextDirection(Keels_Drawing_TypographyStyle* style, int direction)
{
    // __android_log_print(ANDROID_LOG_ERROR, "[CJMP]", "%s", "Keels_Drawing_SetTypographyTextDirection");
    TextDirection textDirection;
    switch (direction) {
        case KEELS_TEXT_DIRECTION_RTL: {
            textDirection = TextDirection::RTL;
            break;
        }
        case KEELS_TEXT_DIRECTION_LTR: {
            textDirection = TextDirection::LTR;
            break;
        }
        default: {
            textDirection = TextDirection::LTR;
            break;
        }
    }
#ifndef USE_GRAPHIC_TEXT_GINE
    ConvertToOriginalText<TypographyStyle>(style)->textDirection_ = textDirection;
#else
    ConvertToOriginalText<TypographyStyle>(style)->textDirection = textDirection;
#endif
}

KEELS_DRAWING_EXPORT void Keels_Drawing_SetTypographyTextAlign(Keels_Drawing_TypographyStyle* style, int align)
{
    // __android_log_print(ANDROID_LOG_ERROR, "[CJMP]", "%s", "Keels_Drawing_SetTypographyTextAlign");
    TextAlign textAlign;
    switch (align) {
        case KEELS_TEXT_ALIGN_LEFT: {
            textAlign = TextAlign::LEFT;
            break;
        }
        case KEELS_TEXT_ALIGN_RIGHT: {
            textAlign = TextAlign::RIGHT;
            break;
        }
        case KEELS_TEXT_ALIGN_CENTER: {
            textAlign = TextAlign::CENTER;
            break;
        }
        case KEELS_TEXT_ALIGN_JUSTIFY: {
            textAlign = TextAlign::JUSTIFY;
            break;
        }
        case KEELS_TEXT_ALIGN_START: {
            textAlign = TextAlign::START;
            break;
        }
        case KEELS_TEXT_ALIGN_END: {
            textAlign = TextAlign::END;
            break;
        }
        default: {
            textAlign = TextAlign::LEFT;
        }
    }
#ifndef USE_GRAPHIC_TEXT_GINE
    ConvertToOriginalText<TypographyStyle>(style)->textAlign_ = textAlign;
#else
    ConvertToOriginalText<TypographyStyle>(style)->textAlign = textAlign;
#endif
}

KEELS_DRAWING_EXPORT void Keels_Drawing_SetTypographyTextMaxLines(Keels_Drawing_TypographyStyle* style, int lineNumber)
{
    // __android_log_print(ANDROID_LOG_ERROR, "[CJMP]", "%s", "Keels_Drawing_SetTypographyTextMaxLines");
    if (!style) {
        return;
    }
    lineNumber = lineNumber < 0 ? 0 : lineNumber;
    ConvertToOriginalText<TypographyStyle>(style)->maxLines = static_cast<size_t>(lineNumber);
}

KEELS_DRAWING_EXPORT Keels_Drawing_TextStyle* Keels_Drawing_CreateTextStyle(void)
{
    return (Keels_Drawing_TextStyle*)new TextStyle;
}

KEELS_DRAWING_EXPORT void Keels_Drawing_DestroyTextStyle(Keels_Drawing_TextStyle* style)
{
    delete ConvertToOriginalText<TextStyle>(style);
}

KEELS_DRAWING_EXPORT void Keels_Drawing_SetTextStyleColor(Keels_Drawing_TextStyle* style, uint32_t color)
{
#ifndef USE_GRAPHIC_TEXT_GINE
    ConvertToOriginalText<TextStyle>(style)->color_.SetColorQuad(color);
#else
    ConvertToOriginalText<TextStyle>(style)->color.SetColorQuad(color);
#endif
}

KEELS_DRAWING_EXPORT void Keels_Drawing_SetTextStyleFontSize(Keels_Drawing_TextStyle* style, double fontSize)
{
#ifndef USE_GRAPHIC_TEXT_GINE
    ConvertToOriginalText<TextStyle>(style)->fontSize_ = fontSize;
#else
    ConvertToOriginalText<TextStyle>(style)->fontSize = fontSize;
#endif
}

void Keels_Drawing_SetTextStyleFontWeight(Keels_Drawing_TextStyle* style, int fontWeight)
{
    FontWeight rosenFontWeight;
    switch (fontWeight) {
        case KEELS_FONT_WEIGHT_100: {
            rosenFontWeight = FontWeight::W100;
            break;
        }
        case KEELS_FONT_WEIGHT_200: {
            rosenFontWeight = FontWeight::W200;
            break;
        }
        case KEELS_FONT_WEIGHT_300: {
            rosenFontWeight = FontWeight::W300;
            break;
        }
        case KEELS_FONT_WEIGHT_400: {
            rosenFontWeight = FontWeight::W400;
            break;
        }
        case KEELS_FONT_WEIGHT_500: {
            rosenFontWeight = FontWeight::W500;
            break;
        }
        case KEELS_FONT_WEIGHT_600: {
            rosenFontWeight = FontWeight::W600;
            break;
        }
        case KEELS_FONT_WEIGHT_700: {
            rosenFontWeight = FontWeight::W700;
            break;
        }
        case KEELS_FONT_WEIGHT_800: {
            rosenFontWeight = FontWeight::W800;
            break;
        }
        case KEELS_FONT_WEIGHT_900: {
            rosenFontWeight = FontWeight::W900;
            break;
        }
        default: {
            rosenFontWeight = FontWeight::W400;
        }
    }
#ifndef USE_GRAPHIC_TEXT_GINE
    ConvertToOriginalText<TextStyle>(style)->fontWeight_ = rosenFontWeight;
#else
    ConvertToOriginalText<TextStyle>(style)->fontWeight = rosenFontWeight;
#endif
}

void Keels_Drawing_SetTextStyleBaseLine(Keels_Drawing_TextStyle* style, int baseline)
{
    TextBaseline rosenBaseLine;
    switch (baseline) {
        case KEELS_TEXT_BASELINE_ALPHABETIC: {
            rosenBaseLine = TextBaseline::ALPHABETIC;
            break;
        }
        case KEELS_TEXT_BASELINE_IDEOGRAPHIC: {
            rosenBaseLine = TextBaseline::IDEOGRAPHIC;
            break;
        }
        default: {
            rosenBaseLine = TextBaseline::ALPHABETIC;
        }
    }
#ifndef USE_GRAPHIC_TEXT_GINE
    ConvertToOriginalText<TextStyle>(style)->textBaseline_ = rosenBaseLine;
#else
    ConvertToOriginalText<TextStyle>(style)->baseline = rosenBaseLine;
#endif
}

KEELS_DRAWING_EXPORT void Keels_Drawing_SetTextStyleDecoration(Keels_Drawing_TextStyle* style, int decoration)
{
    TextDecoration rosenDecoration;
    switch (decoration) {
        case KEELS_TEXT_DECORATION_NONE: {
            rosenDecoration = TextDecoration::NONE;
            break;
        }
        case KEELS_TEXT_DECORATION_UNDERLINE: {
            rosenDecoration = TextDecoration::UNDERLINE;
            break;
        }
        case KEELS_TEXT_DECORATION_OVERLINE: {
            rosenDecoration = TextDecoration::OVERLINE;
            break;
        }
        case KEELS_TEXT_DECORATION_LINE_THROUGH: {
#ifndef USE_GRAPHIC_TEXT_GINE
            rosenDecoration = TextDecoration::LINETHROUGH;
#else
            rosenDecoration = TextDecoration::LINE_THROUGH;
#endif
            break;
        }
        case KEELS_TEXT_DECORATION_UNDERLINE | KEELS_TEXT_DECORATION_LINE_THROUGH: {
            rosenDecoration = static_cast<TextDecoration>(TextDecoration::UNDERLINE | TextDecoration::LINE_THROUGH);
            break;
        }
        default: {
            rosenDecoration = TextDecoration::NONE;
        }
    }
#ifndef USE_GRAPHIC_TEXT_GINE
    ConvertToOriginalText<TextStyle>(style)->decoration_ = rosenDecoration;
#else
    ConvertToOriginalText<TextStyle>(style)->decoration = rosenDecoration;
#endif
}

void Keels_Drawing_SetTextStyleDecorationColor(Keels_Drawing_TextStyle* style, uint32_t color)
{
#ifndef USE_GRAPHIC_TEXT_GINE
    ConvertToOriginalText<TextStyle>(style)->decorationColor_.SetColorQuad(color);
#else
    ConvertToOriginalText<TextStyle>(style)->decorationColor.SetColorQuad(color);
#endif
}

KEELS_DRAWING_EXPORT void Keels_Drawing_SetTextStyleFontHeight(Keels_Drawing_TextStyle* style, double fontHeight)
{
#ifndef USE_GRAPHIC_TEXT_GINE
    ConvertToOriginalText<TextStyle>(style)->height_ = fontHeight;
    ConvertToOriginalText<TextStyle>(style)->hasHeightOverride_ = true;
#else
    ConvertToOriginalText<TextStyle>(style)->heightScale = fontHeight;
    ConvertToOriginalText<TextStyle>(style)->heightOnly = true;
#endif
}

KEELS_DRAWING_EXPORT void Keels_Drawing_SetTextStyleFontFamilies(
    Keels_Drawing_TextStyle* style, int fontFamiliesNumber, const char* fontFamilies[])
{
    std::vector<std::string> rosenFontFamilies;
    for (int i = 0; i < fontFamiliesNumber; i++) {
        rosenFontFamilies.emplace_back(fontFamilies[i]);
    }
#ifndef USE_GRAPHIC_TEXT_GINE
    ConvertToOriginalText<TextStyle>(style)->fontFamilies_ = rosenFontFamilies;
#else
    ConvertToOriginalText<TextStyle>(style)->fontFamilies = rosenFontFamilies;
#endif
}

void Keels_Drawing_SetTextStyleFontStyle(Keels_Drawing_TextStyle* style, int fontStyle)
{
#ifndef USE_GRAPHIC_TEXT_GINE
    rosen::FontStyle rosenFontStyle;
    switch (fontStyle) {
        case KEELS_FONT_STYLE_NORMAL: {
            rosenFontStyle = rosen::FontStyle::NORMAL;
            break;
        }
        case KEELS_FONT_STYLE_ITALIC: {
            rosenFontStyle = rosen::FontStyle::ITALIC;
            break;
        }
        default: {
            rosenFontStyle = rosen::FontStyle::NORMAL;
        }
    }
    ConvertToOriginalText<TextStyle>(style)->fontStyle_ = rosenFontStyle;
#else
    FontStyle rosenFontStyle;
    switch (fontStyle) {
        case KEELS_FONT_STYLE_NORMAL: {
            rosenFontStyle = FontStyle::NORMAL;
            break;
        }
        case KEELS_FONT_STYLE_ITALIC:
        case KEELS_FONT_STYLE_OBLIQUE: {
            rosenFontStyle = FontStyle::ITALIC;
            break;
        }
        default: {
            rosenFontStyle = FontStyle::NORMAL;
        }
    }
    ConvertToOriginalText<TextStyle>(style)->fontStyle = rosenFontStyle;
#endif
}

void Keels_Drawing_SetTextStyleLocale(Keels_Drawing_TextStyle* style, const char* locale)
{
#ifndef USE_GRAPHIC_TEXT_GINE
    ConvertToOriginalText<TextStyle>(style)->locale_ = locale;
#else
    ConvertToOriginalText<TextStyle>(style)->locale = locale;
#endif
}

Keels_Drawing_TypographyCreate* Keels_Drawing_CreateTypographyHandler(
    Keels_Drawing_TypographyStyle* style, Keels_Drawing_FontCollection* fontCollection)
{
    if (!style || !fontCollection) {
        return nullptr;
    }

    std::unique_ptr<TypographyCreate> handler;
    const TypographyStyle* typoStyle = ConvertToOriginalText<TypographyStyle>(style);

    if (auto fc = Keels::Rosen::Drawing::FontCollectionMgr::GetInstance().Find(fontCollection)) {
#ifndef USE_GRAPHIC_TEXT_GINE
        handler = TypographyCreate::CreateRosenBuilder(*typoStyle, fc);
#else
        handler = TypographyCreate::Create(*typoStyle, fc);
#endif
    } else {
        objectMgr->RemoveObject(fontCollection);

#ifndef USE_GRAPHIC_TEXT_GINE
        handler = TypographyCreate::CreateRosenBuilder(
            *typoStyle, std::shared_ptr<FontCollection>(ConvertToOriginalText<FontCollection>(fontCollection)));
#else
        handler = TypographyCreate::Create(
            *typoStyle, std::shared_ptr<FontCollection>(ConvertToOriginalText<FontCollection>(fontCollection)));
#endif
    }

    return ConvertToNDKText<Keels_Drawing_TypographyCreate>(handler.release());
}

void Keels_Drawing_DestroyTypographyHandler(Keels_Drawing_TypographyCreate* handler)
{
    // __android_log_print(ANDROID_LOG_ERROR, "[CJMP]", "%s", "Keels_Drawing_DestroyTypographyHandler");
    delete ConvertToOriginalText<TypographyCreate>(handler);
}

void Keels_Drawing_TypographyHandlerPushTextStyle(
    Keels_Drawing_TypographyCreate* handler, Keels_Drawing_TextStyle* style)
{
    if (!handler || !style) {
        return;
    }
    const TextStyle* rosenTextStyle = ConvertToOriginalText<TextStyle>(style);
    ConvertToOriginalText<TypographyCreate>(handler)->PushStyle(*rosenTextStyle);
}

static bool IsUtf8(const char* text)
{
    int len = strlen(text);
    int n;
    for (int i = 0; i < len; i++) {
        uint32_t c = text[i];
        if (c <= 0x7F) { // 0x00 and 0x7F is the range of utf-8
            n = 0;
        } else if ((c & 0xE0) == 0xC0) { // 0xE0 and 0xC0 is the range of utf-8
            n = 1;
        } else if (c == 0xED && i < (len - 1) && (text[i + 1] & 0xA0) == 0xA0) { // 0xA0 and 0xED is the range of utf-8
            return false;
        } else if ((c & 0xF0) == 0xE0) { // 0xE0 and 0xF0 is the range of utf-8
            n = 2;                       // 2 means the size of range
        } else if ((c & 0xF8) == 0xF0) { // 0xF0 and 0xF8 is the range of utf-8
            n = 3;                       // 3 means the size of range
        } else {
            return false;
        }

        for (int j = 0; j < n && i < len; j++) {
            // 0x80 and 0xC0 is the range of utf-8
            if ((++i == len) || ((text[i] & 0xC0) != 0x80)) {
                return false;
            }
        }
    }
    return true;
}

void Keels_Drawing_TypographyHandlerAddText(Keels_Drawing_TypographyCreate* handler, const char* text)
{
    if (!text) {
        LOGE("null text");
        return;
    } else if (!IsUtf8(text)) {
        LOGE("text is not utf-8, text: %{public}s", text);
        return;
    }

    const std::u16string wideText =
        std::wstring_convert<std::codecvt_utf8_utf16<char16_t>, char16_t> {}.from_bytes(text);
#ifndef USE_GRAPHIC_TEXT_GINE
    ConvertToOriginalText<TypographyCreate>(handler)->AddText(wideText);
#else
    ConvertToOriginalText<TypographyCreate>(handler)->AppendText(wideText);
#endif
}

void Keels_Drawing_TypographyHandlerPopTextStyle(Keels_Drawing_TypographyCreate* handler)
{
#ifndef USE_GRAPHIC_TEXT_GINE
    ConvertToOriginalText<TypographyCreate>(handler)->Pop();
#else
    ConvertToOriginalText<TypographyCreate>(handler)->PopStyle();
#endif
}

Keels_Drawing_Typography* Keels_Drawing_CreateTypography(Keels_Drawing_TypographyCreate* handler)
{
    TypographyCreate* rosenHandler = ConvertToOriginalText<TypographyCreate>(handler);
#ifndef USE_GRAPHIC_TEXT_GINE
    std::unique_ptr<Typography> typography = rosenHandler->Build();
#else
    std::unique_ptr<Typography> typography = rosenHandler->CreateTypography();
#endif
    return ConvertToNDKText<Keels_Drawing_Typography>(typography.release());
}

KEELS_DRAWING_EXPORT void Keels_Drawing_DestroyTypography(Keels_Drawing_Typography* typography)
{
    delete ConvertToOriginalText<Typography>(typography);
}

KEELS_DRAWING_EXPORT void Keels_Drawing_TypographyLayout(Keels_Drawing_Typography* typography, double maxWidth)
{
    ConvertToOriginalText<Typography>(typography)->Layout(maxWidth);
}

void Keels_Drawing_TypographyPaint(
    Keels_Drawing_Typography* typography, Keels_Drawing_Canvas* canvas, double potisionX, double potisionY)
{
    ConvertToOriginalText<Typography>(typography)
        ->Paint(reinterpret_cast<Keels::Rosen::Drawing::Canvas*>(canvas), potisionX, potisionY);
}

void Keels_Drawing_TypographyPaintOnPath(Keels_Drawing_Typography* typography, Keels_Drawing_Canvas* canvas,
    Keels_Drawing_Path* path, double hOffset, double vOffset)
{
    auto drawingCanvas = reinterpret_cast<Keels::Rosen::Drawing::Canvas*>(canvas);
    if (!path) {
        return;
    }
    auto drawingpath = reinterpret_cast<Keels::Rosen::Drawing::Path*>(path);
    if (drawingCanvas && drawingCanvas->GetDrawingType() == Keels::Rosen::Drawing::DrawingType::RECORDING) {
        (static_cast<Keels::Rosen::Drawing::RecordingCanvas*>(drawingCanvas))->SetIsCustomTypeface(true);
    }
    ConvertToOriginalText<Typography>(typography)->Paint(drawingCanvas, drawingpath, hOffset, vOffset);
}

double Keels_Drawing_TypographyGetMaxWidth(Keels_Drawing_Typography* typography)
{
    return ConvertToOriginalText<Typography>(typography)->GetMaxWidth();
}

KEELS_DRAWING_EXPORT double Keels_Drawing_TypographyGetHeight(Keels_Drawing_Typography* typography)
{
    return ConvertToOriginalText<Typography>(typography)->GetHeight();
}

double Keels_Drawing_TypographyGetLongestLine(Keels_Drawing_Typography* typography)
{
#ifndef USE_GRAPHIC_TEXT_GINE
    return ConvertToOriginalText<Typography>(typography)->GetLongestLine();
#else
    return ConvertToOriginalText<Typography>(typography)->GetActualWidth();
#endif
}
KEELS_DRAWING_EXPORT double Keels_Drawing_TypographyGetLongestLineWithIndent(Keels_Drawing_Typography* typography)
{
    if (typography == nullptr) {
        return 0.0;
    }
    return ConvertToOriginalText<Typography>(typography)->GetLongestLineWithIndent();
}
double Keels_Drawing_TypographyGetMinIntrinsicWidth(Keels_Drawing_Typography* typography)
{
    return ConvertToOriginalText<Typography>(typography)->GetMinIntrinsicWidth();
}

double Keels_Drawing_TypographyGetMaxIntrinsicWidth(Keels_Drawing_Typography* typography)
{
    return ConvertToOriginalText<Typography>(typography)->GetMaxIntrinsicWidth();
}

double Keels_Drawing_TypographyGetAlphabeticBaseline(Keels_Drawing_Typography* typography)
{
    return ConvertToOriginalText<Typography>(typography)->GetAlphabeticBaseline();
}

double Keels_Drawing_TypographyGetIdeographicBaseline(Keels_Drawing_Typography* typography)
{
    return ConvertToOriginalText<Typography>(typography)->GetIdeographicBaseline();
}

void Keels_Drawing_TypographyHandlerAddPlaceholder(
    Keels_Drawing_TypographyCreate* handler, Keels_Drawing_PlaceholderSpan* span)
{
#ifndef USE_GRAPHIC_TEXT_GINE
    auto originalAlignment = ConvertToOriginalText<PlaceholderAlignment>(&span->alignment);
    auto originalBaseline = ConvertToOriginalText<TextBaseline>(&span->baseline);
    PlaceholderRun rosenPlaceholderRun(
        span->width, span->height, originalAlignment, originalBaseline, span->baselineOffset);
    ConvertToOriginalText<TypographyCreate>(handler)->AddPlaceholder(rosenPlaceholderRun);
#else
    auto originalPlaceholderSpan = ConvertToOriginalText<PlaceholderSpan>(span);
    ConvertToOriginalText<TypographyCreate>(handler)->AppendPlaceholder(*originalPlaceholderSpan);
#endif
}

bool Keels_Drawing_TypographyDidExceedMaxLines(Keels_Drawing_Typography* typography)
{
    return ConvertToOriginalText<Typography>(typography)->DidExceedMaxLines();
}

Keels_Drawing_TextBox* Keels_Drawing_TypographyGetRectsForRange(Keels_Drawing_Typography* typography, size_t start,
    size_t end, Keels_Drawing_RectHeightStyle heightStyle, Keels_Drawing_RectWidthStyle widthStyle)
{
#ifndef USE_GRAPHIC_TEXT_GINE
    std::vector<TypographyProperties::TextBox>* originalVector = new std::vector<TypographyProperties::TextBox>;
    auto originalRectHeightStyle = ConvertToOriginalText<TypographyProperties::RectHeightStyle>(&heightStyle);
    auto originalRectWidthStyle = ConvertToOriginalText<TypographyProperties::RectWidthStyle>(&widthStyle);
    *originalVector = ConvertToOriginalText<Typography>(typography)
                          ->GetRectsForRange(start, end, *originalRectHeightStyle, *originalRectWidthStyle);
#else
    std::vector<TextRect>* originalVector = new std::vector<TextRect>;
    auto originalRectHeightStyle = ConvertToOriginalText<TextRectHeightStyle>(&heightStyle);
    auto originalRectWidthStyle = ConvertToOriginalText<TextRectWidthStyle>(&widthStyle);
    *originalVector = ConvertToOriginalText<Typography>(typography)
                          ->GetTextRectsByBoundary(start, end, *originalRectHeightStyle, *originalRectWidthStyle);
#endif
    return (Keels_Drawing_TextBox*)originalVector;
}

Keels_Drawing_TextBox* Keels_Drawing_TypographyGetRectsForPlaceholders(Keels_Drawing_Typography* typography)
{
#ifndef USE_GRAPHIC_TEXT_GINE
    std::vector<TypographyProperties::TextBox>* originalVector = new std::vector<TypographyProperties::TextBox>;
    *originalVector = ConvertToOriginalText<Typography>(typography)->GetRectsForPlaceholders();
#else
    std::vector<TextRect>* originalVector = new std::vector<TextRect>;
    *originalVector = ConvertToOriginalText<Typography>(typography)->GetTextRectsOfPlaceholders();
#endif
    return (Keels_Drawing_TextBox*)originalVector;
}

float Keels_Drawing_GetLeftFromTextBox(Keels_Drawing_TextBox* textbox, int index)
{
#ifndef USE_GRAPHIC_TEXT_GINE
    std::vector<TypographyProperties::TextBox>* textboxVector =
        ConvertToOriginalText<std::vector<TypographyProperties::TextBox>>(textbox);
    if (index >= 0 && index < static_cast<int>(textboxVector->size())) {
        return (*textboxVector)[index].rect_.left_;
    } else {
        return 0.0;
    }
#else
    std::vector<TextRect>* textboxVector = ConvertToOriginalText<std::vector<TextRect>>(textbox);
    if (index >= 0 && index < static_cast<int>(textboxVector->size())) {
        return (*textboxVector)[index].rect.left_;
    } else {
        return 0.0;
    }
#endif
}

float Keels_Drawing_GetRightFromTextBox(Keels_Drawing_TextBox* textbox, int index)
{
#ifndef USE_GRAPHIC_TEXT_GINE
    std::vector<TypographyProperties::TextBox>* textboxVector =
        ConvertToOriginalText<std::vector<TypographyProperties::TextBox>>(textbox);
    if (index >= 0 && index < static_cast<int>(textboxVector->size())) {
        return (*textboxVector)[index].rect_.right_;
    } else {
        return 0.0;
    }
#else
    std::vector<TextRect>* textboxVector = ConvertToOriginalText<std::vector<TextRect>>(textbox);
    if (index >= 0 && index < static_cast<int>(textboxVector->size())) {
        return (*textboxVector)[index].rect.right_;
    } else {
        return 0.0;
    }
#endif
}

float Keels_Drawing_GetTopFromTextBox(Keels_Drawing_TextBox* textbox, int index)
{
#ifndef USE_GRAPHIC_TEXT_GINE
    std::vector<TypographyProperties::TextBox>* textboxVector =
        ConvertToOriginalText<std::vector<TypographyProperties::TextBox>>(textbox);
    if (index >= 0 && index < static_cast<int>(textboxVector->size())) {
        return (*textboxVector)[index].rect_.top_;
    } else {
        return 0.0;
    }
#else
    std::vector<TextRect>* textboxVector = ConvertToOriginalText<std::vector<TextRect>>(textbox);
    if (index >= 0 && index < static_cast<int>(textboxVector->size())) {
        return (*textboxVector)[index].rect.top_;
    } else {
        return 0.0;
    }
#endif
}

float Keels_Drawing_GetBottomFromTextBox(Keels_Drawing_TextBox* textbox, int index)
{
#ifndef USE_GRAPHIC_TEXT_GINE
    std::vector<TypographyProperties::TextBox>* textboxVector =
        ConvertToOriginalText<std::vector<TypographyProperties::TextBox>>(textbox);
    if (index >= 0 && index < static_cast<int>(textboxVector->size())) {
        return (*textboxVector)[index].rect_.bottom_;
    } else {
        return 0.0;
    }
#else
    std::vector<TextRect>* textboxVector = ConvertToOriginalText<std::vector<TextRect>>(textbox);
    if (index >= 0 && index < static_cast<int>(textboxVector->size())) {
        return (*textboxVector)[index].rect.bottom_;
    } else {
        return 0.0;
    }
#endif
}

int Keels_Drawing_GetTextDirectionFromTextBox(Keels_Drawing_TextBox* textbox, int index)
{
#ifndef USE_GRAPHIC_TEXT_GINE
    std::vector<TypographyProperties::TextBox>* textboxVector =
        ConvertToOriginalText<std::vector<TypographyProperties::TextBox>>(textbox);
    if (index >= 0 && index < static_cast<int>(textboxVector->size())) {
        TextDirection textDirection = (*textboxVector)[index].direction_;
        switch (textDirection) {
            case TextDirection::RTL: {
                return 0;
            }
            case TextDirection::LTR: {
                return 1;
            }
            default: {
                return 0;
            }
        }
    } else {
        return 0;
    }
#else
    std::vector<TextRect>* textboxVector = ConvertToOriginalText<std::vector<TextRect>>(textbox);
    if (index >= 0 && index < static_cast<int>(textboxVector->size())) {
        TextDirection textDirection = (*textboxVector)[index].direction;
        switch (textDirection) {
            case TextDirection::RTL: {
                return 0;
            }
            case TextDirection::LTR: {
                return 1;
            }
            default: {
                return 0;
            }
        }
    } else {
        return 0;
    }
#endif
}

size_t Keels_Drawing_GetSizeOfTextBox(Keels_Drawing_TextBox* textbox)
{
#ifndef USE_GRAPHIC_TEXT_GINE
    std::vector<TypographyProperties::TextBox>* textboxVector =
        ConvertToOriginalText<std::vector<TypographyProperties::TextBox>>(textbox);
    return textboxVector->size();
#else
    std::vector<TextRect>* textboxVector = ConvertToOriginalText<std::vector<TextRect>>(textbox);
    return textboxVector->size();
#endif
}

Keels_Drawing_PositionAndAffinity* Keels_Drawing_TypographyGetGlyphPositionAtCoordinate(
    Keels_Drawing_Typography* typography, double dx, double dy)
{
#ifndef USE_GRAPHIC_TEXT_GINE
    TypographyProperties::PositionAndAffinity* originalPositionAndAffinity =
        new TypographyProperties::PositionAndAffinity(0, TypographyProperties::Affinity::UPSTREAM);
    *originalPositionAndAffinity = ConvertToOriginalText<Typography>(typography)->GetGlyphPositionAtCoordinate(dx, dy);
#else
    IndexAndAffinity* originalPositionAndAffinity = new IndexAndAffinity(0, Affinity::PREV);
#endif
    return (Keels_Drawing_PositionAndAffinity*)originalPositionAndAffinity;
}

Keels_Drawing_PositionAndAffinity* Keels_Drawing_TypographyGetGlyphPositionAtCoordinateWithCluster(
    Keels_Drawing_Typography* typography, double dx, double dy)
{
#ifndef USE_GRAPHIC_TEXT_GINE
    TypographyProperties::PositionAndAffinity* originalPositionAndAffinity =
        new TypographyProperties::PositionAndAffinity(0, TypographyProperties::Affinity::UPSTREAM);
    *originalPositionAndAffinity =
        ConvertToOriginalText<Typography>(typography)->GetGlyphPositionAtCoordinateWithCluster(dx, dy);
#else
    IndexAndAffinity* originalPositionAndAffinity = new IndexAndAffinity(0, Affinity::PREV);
    *originalPositionAndAffinity = ConvertToOriginalText<Typography>(typography)->GetGlyphIndexByCoordinate(dx, dy);
#endif
    return (Keels_Drawing_PositionAndAffinity*)originalPositionAndAffinity;
}

size_t Keels_Drawing_GetPositionFromPositionAndAffinity(Keels_Drawing_PositionAndAffinity* positionandaffinity)
{
#ifndef USE_GRAPHIC_TEXT_GINE
    TypographyProperties::PositionAndAffinity* textPositionAndAffinity =
        ConvertToOriginalText<TypographyProperties::PositionAndAffinity>(positionandaffinity);
    return textPositionAndAffinity->pos_;
#else
    IndexAndAffinity* textIndexAndAffinity = ConvertToOriginalText<IndexAndAffinity>(positionandaffinity);
    return textIndexAndAffinity->index;
#endif
}

int Keels_Drawing_GetAffinityFromPositionAndAffinity(Keels_Drawing_PositionAndAffinity* positionandaffinity)
{
#ifndef USE_GRAPHIC_TEXT_GINE
    TypographyProperties::PositionAndAffinity* textPositionAndAffinity =
        ConvertToOriginalText<TypographyProperties::PositionAndAffinity>(positionandaffinity);
    switch (textPositionAndAffinity->affinity_) {
        case TypographyProperties::Affinity::UPSTREAM: {
            return 0;
        }
        case TypographyProperties::Affinity::DOWNSTREAM: {
            return 1;
        }
        default: {
            return 0;
        }
    }
#else
    IndexAndAffinity* textIndexAndAffinity = ConvertToOriginalText<IndexAndAffinity>(positionandaffinity);
    switch (textIndexAndAffinity->affinity) {
        case Affinity::PREV: {
            return 0;
        }
        case Affinity::NEXT: {
            return 1;
        }
        default: {
            return 0;
        }
    }
#endif
}

Keels_Drawing_Range* Keels_Drawing_TypographyGetWordBoundary(Keels_Drawing_Typography* typography, size_t offset)
{
#ifndef USE_GRAPHIC_TEXT_GINE
    TypographyProperties::Range<size_t>* originalRange = new TypographyProperties::Range<size_t>;
    *originalRange = ConvertToOriginalText<Typography>(typography)->GetWordBoundary(offset);
#else
    Boundary* originalRange = new Boundary(0, 0);
    *originalRange = ConvertToOriginalText<Typography>(typography)->GetWordBoundaryByIndex(offset);
#endif
    return (Keels_Drawing_Range*)originalRange;
}

size_t Keels_Drawing_GetStartFromRange(Keels_Drawing_Range* range)
{
#ifndef USE_GRAPHIC_TEXT_GINE
    TypographyProperties::Range<size_t>* textRange = ConvertToOriginalText<TypographyProperties::Range<size_t>>(range);
    return textRange->start_;
#else
    Boundary* boundary = ConvertToOriginalText<Boundary>(range);
    return boundary->leftIndex;
#endif
}

size_t Keels_Drawing_GetEndFromRange(Keels_Drawing_Range* range)
{
#ifndef USE_GRAPHIC_TEXT_GINE
    TypographyProperties::Range<size_t>* textRange = ConvertToOriginalText<TypographyProperties::Range<size_t>>(range);
    return textRange->end_;
#else
    Boundary* boundary = ConvertToOriginalText<Boundary>(range);
    return boundary->rightIndex;
#endif
}

KEELS_DRAWING_EXPORT size_t Keels_Drawing_TypographyGetLineCount(Keels_Drawing_Typography* typography)
{
    return ConvertToOriginalText<Typography>(typography)->GetLineCount();
}

void Keels_Drawing_SetTextStyleDecorationStyle(Keels_Drawing_TextStyle* style, int decorationStyle)
{
    TextDecorationStyle rosenDecorationStyle;
    switch (decorationStyle) {
        case KEELS_TEXT_DECORATION_STYLE_SOLID: {
            rosenDecorationStyle = TextDecorationStyle::SOLID;
            break;
        }
        case KEELS_TEXT_DECORATION_STYLE_DOUBLE: {
            rosenDecorationStyle = TextDecorationStyle::DOUBLE;
            break;
        }
        case KEELS_TEXT_DECORATION_STYLE_DOTTED: {
            rosenDecorationStyle = TextDecorationStyle::DOTTED;
            break;
        }
        case KEELS_TEXT_DECORATION_STYLE_DASHED: {
            rosenDecorationStyle = TextDecorationStyle::DASHED;
            break;
        }
        case KEELS_TEXT_DECORATION_STYLE_WAVY: {
            rosenDecorationStyle = TextDecorationStyle::WAVY;
            break;
        }
        default: {
            rosenDecorationStyle = TextDecorationStyle::SOLID;
        }
    }
#ifndef USE_GRAPHIC_TEXT_GINE
    ConvertToOriginalText<TextStyle>(style)->decorationStyle_ = rosenDecorationStyle;
#else
    ConvertToOriginalText<TextStyle>(style)->decorationStyle = rosenDecorationStyle;
#endif
}

void Keels_Drawing_SetTextStyleDecorationThicknessScale(Keels_Drawing_TextStyle* style, double decorationThicknessScale)
{
#ifndef USE_GRAPHIC_TEXT_GINE
    ConvertToOriginalText<TextStyle>(style)->decorationThicknessMultiplier_ = decorationThicknessScale;
#else
    ConvertToOriginalText<TextStyle>(style)->decorationThicknessScale = decorationThicknessScale;
#endif
}

void Keels_Drawing_SetTextStyleLetterSpacing(Keels_Drawing_TextStyle* style, double letterSpacing)
{
#ifndef USE_GRAPHIC_TEXT_GINE
    ConvertToOriginalText<TextStyle>(style)->letterSpacing_ = letterSpacing;
#else
    ConvertToOriginalText<TextStyle>(style)->letterSpacing = letterSpacing;
#endif
}

void Keels_Drawing_SetTextStyleWordSpacing(Keels_Drawing_TextStyle* style, double wordSpacing)
{
#ifndef USE_GRAPHIC_TEXT_GINE
    ConvertToOriginalText<TextStyle>(style)->wordSpacing_ = wordSpacing;
#else
    ConvertToOriginalText<TextStyle>(style)->wordSpacing = wordSpacing;
#endif
}

KEELS_DRAWING_EXPORT void Keels_Drawing_SetTextStyleHalfLeading(Keels_Drawing_TextStyle* style, bool halfLeading)
{
#ifndef USE_GRAPHIC_TEXT_GINE
#else
    ConvertToOriginalText<TextStyle>(style)->halfLeading = halfLeading;
#endif
}

void Keels_Drawing_SetTextStyleEllipsis(Keels_Drawing_TextStyle* style, const char* ellipsis)
{
    std::wstring_convert<std::codecvt_utf8_utf16<char16_t>, char16_t> converter;
    std::u16string u16Ellipsis = converter.from_bytes(ellipsis);
#ifndef USE_GRAPHIC_TEXT_GINE
    ConvertToOriginalText<TextStyle>(style)->ellipsis_ = u16Ellipsis;
#else
    ConvertToOriginalText<TextStyle>(style)->ellipsis = u16Ellipsis;
#endif
}

void Keels_Drawing_SetTextStyleEllipsisModal(Keels_Drawing_TextStyle* style, int ellipsisModal)
{
    EllipsisModal rosenEllipsisModal;
    switch (ellipsisModal) {
        case KEELS_ELLIPSIS_MODAL_HEAD: {
            rosenEllipsisModal = EllipsisModal::HEAD;
            break;
        }
        case KEELS_ELLIPSIS_MODAL_MIDDLE: {
            rosenEllipsisModal = EllipsisModal::MIDDLE;
            break;
        }
        case KEELS_ELLIPSIS_MODAL_TAIL: {
            rosenEllipsisModal = EllipsisModal::TAIL;
            break;
        }
        default: {
            rosenEllipsisModal = EllipsisModal::TAIL;
        }
    }
#ifndef USE_GRAPHIC_TEXT_GINE
    ConvertToOriginalText<TextStyle>(style)->ellipsisModal_ = rosenEllipsisModal;
#else
    ConvertToOriginalText<TextStyle>(style)->ellipsisModal = rosenEllipsisModal;
#endif
}

void Keels_Drawing_SetTypographyTextBreakStrategy(Keels_Drawing_TypographyStyle* style, int breakStrategy)
{
    BreakStrategy rosenBreakStrategy;
#ifndef USE_GRAPHIC_TEXT_GINE
    switch (breakStrategy) {
        case KEELS_BREAK_STRATEGY_GREEDY: {
            rosenBreakStrategy = BreakStrategy::BreakStrategyGreedy;
            break;
        }
        case KEELS_BREAK_STRATEGY_HIGH_QUALITY: {
            rosenBreakStrategy = BreakStrategy::BreakStrategyHighQuality;
            break;
        }
        case KEELS_BREAK_STRATEGY_BALANCED: {
            rosenBreakStrategy = BreakStrategy::BreakStrategyBalanced;
            break;
        }
        default: {
            rosenBreakStrategy = BreakStrategy::BreakStrategyGreedy;
        }
    }
    ConvertToOriginalText<TypographyStyle>(style)->breakStrategy_ = rosenBreakStrategy;
#else
    switch (breakStrategy) {
        case KEELS_BREAK_STRATEGY_GREEDY: {
            rosenBreakStrategy = BreakStrategy::GREEDY;
            break;
        }
        case KEELS_BREAK_STRATEGY_HIGH_QUALITY: {
            rosenBreakStrategy = BreakStrategy::HIGH_QUALITY;
            break;
        }
        case KEELS_BREAK_STRATEGY_BALANCED: {
            rosenBreakStrategy = BreakStrategy::BALANCED;
            break;
        }
        default: {
            rosenBreakStrategy = BreakStrategy::GREEDY;
        }
    }
    ConvertToOriginalText<TypographyStyle>(style)->breakStrategy = rosenBreakStrategy;
#endif
}

KEELS_DRAWING_EXPORT void Keels_Drawing_SetTypographyTextWordBreakType(
    Keels_Drawing_TypographyStyle* style, int wordBreakType)
{
    // __android_log_print(ANDROID_LOG_ERROR, "[CJMP]", "%s", "Keels_Drawing_SetTypographyTextWordBreakType");
    WordBreakType rosenWordBreakType;
#ifndef USE_GRAPHIC_TEXT_GINE
    switch (wordBreakType) {
        case KEELS_WORD_BREAK_TYPE_NORMAL: {
            rosenWordBreakType = WordBreakType::WordBreakTypeNormal;
            break;
        }
        case KEELS_WORD_BREAK_TYPE_BREAK_ALL: {
            rosenWordBreakType = WordBreakType::WordBreakTypeBreakAll;
            break;
        }
        case KEELS_WORD_BREAK_TYPE_BREAK_WORD: {
            rosenWordBreakType = WordBreakType::WordBreakTypeBreakWord;
            break;
        }
        default: {
            rosenWordBreakType = WordBreakType::WordBreakTypeBreakWord;
        }
    }
    ConvertToOriginalText<TypographyStyle>(style)->wordBreakType_ = rosenWordBreakType;
#else
    switch (wordBreakType) {
        case KEELS_WORD_BREAK_TYPE_NORMAL: {
            rosenWordBreakType = WordBreakType::NORMAL;
            break;
        }
        case KEELS_WORD_BREAK_TYPE_BREAK_ALL: {
            rosenWordBreakType = WordBreakType::BREAK_ALL;
            break;
        }
        case KEELS_WORD_BREAK_TYPE_BREAK_WORD: {
            rosenWordBreakType = WordBreakType::BREAK_WORD;
            break;
        }
        default: {
            rosenWordBreakType = WordBreakType::BREAK_WORD;
        }
    }
    ConvertToOriginalText<TypographyStyle>(style)->wordBreakType = rosenWordBreakType;
#endif
}

KEELS_DRAWING_EXPORT void Keels_Drawing_SetTypographyTextEllipsisModal(
    Keels_Drawing_TypographyStyle* style, int ellipsisModal)
{
    // __android_log_print(ANDROID_LOG_ERROR, "[CJMP]", "%s", "Keels_Drawing_SetTypographyTextEllipsisModal");
    EllipsisModal rosenEllipsisModal;
    switch (ellipsisModal) {
        case KEELS_ELLIPSIS_MODAL_HEAD: {
            rosenEllipsisModal = EllipsisModal::HEAD;
            break;
        }
        case KEELS_ELLIPSIS_MODAL_MIDDLE: {
            rosenEllipsisModal = EllipsisModal::MIDDLE;
            break;
        }
        case KEELS_ELLIPSIS_MODAL_TAIL: {
            rosenEllipsisModal = EllipsisModal::TAIL;
            break;
        }
        default: {
            rosenEllipsisModal = EllipsisModal::TAIL;
        }
    }
#ifndef USE_GRAPHIC_TEXT_GINE
    ConvertToOriginalText<TypographyStyle>(style)->ellipsisModal_ = rosenEllipsisModal;
#else
    ConvertToOriginalText<TypographyStyle>(style)->ellipsisModal = rosenEllipsisModal;
#endif
}

double Keels_Drawing_TypographyGetLineHeight(Keels_Drawing_Typography* typography, int lineNumber)
{
    Typography* typographyInner = ConvertToOriginalText<Typography>(typography);
    return typographyInner->GetLineHeight(lineNumber);
}

double Keels_Drawing_TypographyGetLineWidth(Keels_Drawing_Typography* typography, int lineNumber)
{
    Typography* typographyInner = ConvertToOriginalText<Typography>(typography);
    return typographyInner->GetLineWidth(lineNumber);
}

Keels_Drawing_Range* Keels_Drawing_TypographyGetLineTextRange(
    Keels_Drawing_Typography* typography, int lineNumber, bool includeSpaces)
{
#ifndef USE_GRAPHIC_TEXT_GINE
    TypographyProperties::Range<size_t>* originalRange = new TypographyProperties::Range<size_t>;
    *originalRange = ConvertToOriginalText<Typography>(typography)->GetActualTextRange(lineNumber, includeSpaces);
#else
    Boundary* originalRange = new Boundary(0, 0);
    *originalRange = ConvertToOriginalText<Typography>(typography)->GetActualTextRange(lineNumber, includeSpaces);
#endif
    return (Keels_Drawing_Range*)originalRange;
}

static void ConvertFontMetrics(const Drawing::FontMetrics& fontMetrics, Keels_Drawing_Font_Metrics& drawingFontMetrics)
{
    drawingFontMetrics.flags = fontMetrics.fFlags;
    drawingFontMetrics.top = fontMetrics.fTop;
    drawingFontMetrics.ascent = fontMetrics.fAscent;
    drawingFontMetrics.descent = fontMetrics.fDescent;
    drawingFontMetrics.bottom = fontMetrics.fBottom;
    drawingFontMetrics.leading = fontMetrics.fLeading;
    drawingFontMetrics.avgCharWidth = fontMetrics.fAvgCharWidth;
    drawingFontMetrics.maxCharWidth = fontMetrics.fMaxCharWidth;
    drawingFontMetrics.xMin = fontMetrics.fXMin;
    drawingFontMetrics.xMax = fontMetrics.fXMax;
    drawingFontMetrics.xHeight = fontMetrics.fXHeight;
    drawingFontMetrics.capHeight = fontMetrics.fCapHeight;
    drawingFontMetrics.underlineThickness = fontMetrics.fUnderlineThickness;
    drawingFontMetrics.underlinePosition = fontMetrics.fUnderlinePosition;
    drawingFontMetrics.strikeoutThickness = fontMetrics.fStrikeoutThickness;
    drawingFontMetrics.strikeoutPosition = fontMetrics.fStrikeoutPosition;
}

static void ConvertLineMetrics(const LineMetrics& lineMetrics, Keels_Drawing_LineMetrics& drawingLineMetrics)
{
    drawingLineMetrics.ascender = lineMetrics.ascender;
    drawingLineMetrics.descender = lineMetrics.descender;
    drawingLineMetrics.capHeight = lineMetrics.capHeight;
    drawingLineMetrics.xHeight = lineMetrics.xHeight;
    drawingLineMetrics.width = lineMetrics.width;
    drawingLineMetrics.height = lineMetrics.height;
    drawingLineMetrics.x = lineMetrics.x;
    drawingLineMetrics.y = lineMetrics.y;
    drawingLineMetrics.startIndex = lineMetrics.startIndex;
    drawingLineMetrics.endIndex = lineMetrics.endIndex;

    ConvertFontMetrics(lineMetrics.firstCharMetrics, drawingLineMetrics.firstCharMetrics);
}

bool Keels_Drawing_TypographyGetLineInfo(Keels_Drawing_Typography* typography, int lineNumber, bool oneLine,
    bool includeWhitespace, Keels_Drawing_LineMetrics* drawingLineMetrics)
{
    Typography* typographyInner = ConvertToOriginalText<Typography>(typography);
    if (typographyInner == nullptr || drawingLineMetrics == nullptr) {
        return false;
    }

    LineMetrics lineMetrics;
    if (!typographyInner->GetLineInfo(lineNumber, oneLine, includeWhitespace, &lineMetrics)) {
        return false;
    }

    ConvertLineMetrics(lineMetrics, *drawingLineMetrics);
    return true;
}

void Keels_Drawing_SetTextStyleForegroundBrush(Keels_Drawing_TextStyle* style, Keels_Drawing_Brush* foregroundBrush)
{
    if (style == nullptr || foregroundBrush == nullptr) {
        return;
    }
    ConvertToOriginalText<TextStyle>(style)->foregroundBrush = *reinterpret_cast<Drawing::Brush*>(foregroundBrush);
}

void Keels_Drawing_TextStyleGetForegroundBrush(Keels_Drawing_TextStyle* style, Keels_Drawing_Brush* foregroundBrush)
{
    if (style == nullptr || foregroundBrush == nullptr) {
        return;
    }

    Drawing::Brush* brush = reinterpret_cast<Drawing::Brush*>(foregroundBrush);
    *brush = *ConvertToOriginalText<TextStyle>(style)->foregroundBrush;
}

void Keels_Drawing_SetTextStyleForegroundPen(Keels_Drawing_TextStyle* style, Keels_Drawing_Pen* foregroundPen)
{
    if (style == nullptr || foregroundPen == nullptr) {
        return;
    }
    ConvertToOriginalText<TextStyle>(style)->foregroundPen = *reinterpret_cast<Drawing::Pen*>(foregroundPen);
}

void Keels_Drawing_TextStyleGetForegroundPen(Keels_Drawing_TextStyle* style, Keels_Drawing_Pen* foregroundPen)
{
    if (style == nullptr || foregroundPen == nullptr) {
        return;
    }

    Drawing::Pen* pen = reinterpret_cast<Drawing::Pen*>(foregroundPen);
    *pen = *ConvertToOriginalText<TextStyle>(style)->foregroundPen;
}

void Keels_Drawing_SetTextStyleBackgroundBrush(Keels_Drawing_TextStyle* style, Keels_Drawing_Brush* backgroundBrush)
{
    if (style == nullptr || backgroundBrush == nullptr) {
        return;
    }
    ConvertToOriginalText<TextStyle>(style)->backgroundBrush = *reinterpret_cast<Drawing::Brush*>(backgroundBrush);
}

void Keels_Drawing_TextStyleGetBackgroundBrush(Keels_Drawing_TextStyle* style, Keels_Drawing_Brush* backgroundBrush)
{
    if (style == nullptr || backgroundBrush == nullptr) {
        return;
    }

    Drawing::Brush* brush = reinterpret_cast<Drawing::Brush*>(backgroundBrush);
    *brush = *ConvertToOriginalText<TextStyle>(style)->backgroundBrush;
}

void Keels_Drawing_SetTextStyleBackgroundPen(Keels_Drawing_TextStyle* style, Keels_Drawing_Pen* backgroundPen)
{
    if (style == nullptr || backgroundPen == nullptr) {
        return;
    }
    ConvertToOriginalText<TextStyle>(style)->backgroundPen = *reinterpret_cast<Drawing::Pen*>(backgroundPen);
}

void Keels_Drawing_TextStyleGetBackgroundPen(Keels_Drawing_TextStyle* style, Keels_Drawing_Pen* backgroundPen)
{
    if (style == nullptr || backgroundPen == nullptr) {
        return;
    }

    Drawing::Pen* pen = reinterpret_cast<Drawing::Pen*>(backgroundPen);
    *pen = *ConvertToOriginalText<TextStyle>(style)->backgroundPen;
}

Keels_Drawing_FontDescriptor* Keels_Drawing_CreateFontDescriptor(void)
{
    auto fontDescriptor = new TextEngine::FontParser::FontDescriptor;
    if (fontDescriptor == nullptr) {
        return nullptr;
    }
    return (Keels_Drawing_FontDescriptor*)fontDescriptor;
}

void Keels_Drawing_DestroyFontDescriptor(Keels_Drawing_FontDescriptor* descriptor)
{
    if (descriptor) {
        delete ConvertToOriginalText<TextEngine::FontParser::FontDescriptor>(descriptor);
        descriptor = nullptr;
    }
}

Keels_Drawing_FontParser* Keels_Drawing_CreateFontParser(void)
{
    auto fontParser = new TextEngine::FontParser;
    if (fontParser == nullptr) {
        return nullptr;
    }
    return (Keels_Drawing_FontParser*)fontParser;
}

void Keels_Drawing_DestroyFontParser(Keels_Drawing_FontParser* parser)
{
    if (parser) {
        delete ConvertToOriginalText<TextEngine::FontParser>(parser);
        parser = nullptr;
    }
}

static void SetFontConfigInfoErrorCode(
    const Keels_Drawing_FontConfigInfoErrorCode srcCode, Keels_Drawing_FontConfigInfoErrorCode* dstCode)
{
    if (!dstCode) {
        return;
    }
    *dstCode = srcCode;
}

static bool CopyStrData(
    char** destination, const std::string& source, Keels_Drawing_FontConfigInfoErrorCode* code = nullptr)
{
    if (destination == nullptr || source.empty()) {
        SetFontConfigInfoErrorCode(
            Keels_Drawing_FontConfigInfoErrorCode::KEELS_ERROR_FONT_CONFIG_INFO_COPY_STRING_DATA, code);
        return false;
    }
    size_t destinationSize = source.size() + 1;
    *destination = new char[destinationSize];
    if (!(*destination)) {
        SetFontConfigInfoErrorCode(
            Keels_Drawing_FontConfigInfoErrorCode::KEELS_ERROR_FONT_CONFIG_INFO_ALLOC_MEMORY, code);
        return false;
    }
    auto retCopy = strcpy_s(*destination, destinationSize, source.c_str());
    if (retCopy != 0) {
        delete[] *destination;
        *destination = nullptr;
        SetFontConfigInfoErrorCode(
            Keels_Drawing_FontConfigInfoErrorCode::KEELS_ERROR_FONT_CONFIG_INFO_COPY_STRING_DATA, code);
        return false;
    }
    SetFontConfigInfoErrorCode(Keels_Drawing_FontConfigInfoErrorCode::KEELS_SUCCESS_FONT_CONFIG_INFO, code);
    return true;
}

char** Keels_Drawing_FontParserGetSystemFontList(Keels_Drawing_FontParser* fontParser, size_t* num)
{
    if (fontParser == nullptr || num == nullptr) {
        return nullptr;
    }
    char** fontList = nullptr;
    icu::Locale locale = icu::Locale::getDefault();
    std::vector<TextEngine::FontParser::FontDescriptor> systemFontList =
        ConvertToOriginalText<TextEngine::FontParser>(fontParser)->GetVisibilityFonts(std::string(locale.getName()));
    fontList = new char*[systemFontList.size()];
    if (fontList == nullptr) {
        return nullptr;
    }
    for (size_t i = 0; i < systemFontList.size(); ++i) {
        fontList[i] = nullptr;
        bool res = CopyStrData(&fontList[i], systemFontList[i].fullName);
        if (!res) {
            for (size_t j = i; j >= 0; j--) {
                delete fontList[j];
                fontList[j] = nullptr;
            }
            delete[] fontList;
            fontList = nullptr;
            return nullptr;
        }
    }
    *num = systemFontList.size();
    return fontList;
}

void Keels_Drawing_DestroySystemFontList(char** fontList, size_t num)
{
    if (fontList == nullptr) {
        return;
    }
    for (size_t i = 0; i < num; ++i) {
        if (fontList[i] == nullptr) {
            continue;
        }
        delete[] fontList[i];
        fontList[i] = nullptr;
    }
    delete[] fontList;
    fontList = nullptr;
}

Keels_Drawing_FontDescriptor* Keels_Drawing_FontParserGetFontByName(
    Keels_Drawing_FontParser* fontParser, const char* name)
{
    if (fontParser == nullptr || name == nullptr) {
        return nullptr;
    }
    std::vector<TextEngine::FontParser::FontDescriptor> systemFontList =
        ConvertToOriginalText<TextEngine::FontParser>(fontParser)->GetVisibilityFonts();
    TextEngine::FontParser::FontDescriptor* descriptor = new TextEngine::FontParser::FontDescriptor;
    for (size_t i = 0; i < systemFontList.size(); ++i) {
        if (strcmp(name, systemFontList[i].fullName.c_str()) == 0) {
            *descriptor = systemFontList[i];
            return (Keels_Drawing_FontDescriptor*)descriptor;
        }
    }
    delete descriptor;
    return nullptr;
}

Keels_Drawing_LineMetrics* Keels_Drawing_TypographyGetLineMetrics(Keels_Drawing_Typography* typography)
{
    if (typography == nullptr) {
        return nullptr;
    }
    auto lineMetrics = ConvertToOriginalText<Typography>(typography)->GetLineMetrics();
    if (lineMetrics.size() == 0) {
        return nullptr;
    }
    Keels_Drawing_LineMetrics* lineMetricsArr = new Keels_Drawing_LineMetrics[lineMetrics.size()];
    if (lineMetricsArr == nullptr) {
        return nullptr;
    }
    for (size_t i = 0; i < lineMetrics.size(); ++i) {
        ConvertLineMetrics(lineMetrics[i], lineMetricsArr[i]);
    }
    MgrSetArrSize(static_cast<void*>(lineMetricsArr), lineMetrics.size());
    return lineMetricsArr;
}

size_t Keels_Drawing_LineMetricsGetSize(Keels_Drawing_LineMetrics* lineMetrics)
{
    if (lineMetrics == nullptr) {
        return 0;
    }
    return GetArrSizeFromMgr(static_cast<void*>(lineMetrics));
}

void Keels_Drawing_DestroyLineMetrics(Keels_Drawing_LineMetrics* lineMetrics)
{
    if (lineMetrics) {
        MgrRemoveSize(static_cast<void*>(lineMetrics));
        delete[] lineMetrics;
        lineMetrics = nullptr;
    }
}

bool Keels_Drawing_TypographyGetLineMetricsAt(
    Keels_Drawing_Typography* typography, int lineNumber, Keels_Drawing_LineMetrics* lineMetric)
{
    if (typography == nullptr || lineMetric == nullptr) {
        return false;
    }
    LineMetrics metric;
    if (ConvertToOriginalText<Typography>(typography)->GetLineMetricsAt(lineNumber, &metric)) {
        ConvertLineMetrics(metric, *lineMetric);
        return true;
    }
    return false;
}

float Keels_Drawing_TypographyGetIndentsWithIndex(Keels_Drawing_Typography* typography, int index)
{
    if (typography == nullptr || index < 0) {
        return 0.0;
    }
    Typography* innerTypography = ConvertToOriginalText<Typography>(typography);
    if (innerTypography == nullptr) {
        return 0.0;
    }
    return innerTypography->DetectIndents(static_cast<size_t>(index));
}

void Keels_Drawing_TypographySetIndents(Keels_Drawing_Typography* typography, int indentsNumber, const float indents[])
{
    if (typography == nullptr || indents == nullptr) {
        return;
    }
    std::vector<float> rosenIndents;
    for (int i = 0; i < indentsNumber; i++) {
        rosenIndents.emplace_back(indents[i]);
    }
    ConvertToOriginalText<Typography>(typography)->SetIndents(rosenIndents);
}

Keels_Drawing_TextShadow* Keels_Drawing_CreateTextShadow(void)
{
    return (Keels_Drawing_TextShadow*)new TextShadow;
}

void Keels_Drawing_DestroyTextShadow(Keels_Drawing_TextShadow* shadow)
{
    if (shadow == nullptr) {
        return;
    }
    delete ConvertToOriginalText<TextShadow>(shadow);
    shadow = NULL;
}

int Keels_Drawing_TextStyleGetShadowCount(Keels_Drawing_TextStyle* style)
{
    if (style == nullptr) {
        return 0;
    }
    return ConvertToOriginalText<TextStyle>(style)->shadows.size();
}

Keels_Drawing_TextShadow* Keels_Drawing_TextStyleGetShadows(Keels_Drawing_TextStyle* style)
{
    if (style) {
        std::vector<TextShadow>* originalShadows = new std::vector<TextShadow>;
        *originalShadows = ConvertToOriginalText<TextStyle>(style)->shadows;
        return (Keels_Drawing_TextShadow*)originalShadows;
    }
    return nullptr;
}

void Keels_Drawing_SetTextShadow(
    Keels_Drawing_TextShadow* shadow, uint32_t color, Keels_Drawing_Point* offset, double blurRadius)
{
    if (!shadow || !offset) {
        return;
    }

    auto* tailoredShadow = reinterpret_cast<TextShadow*>(shadow);
    tailoredShadow->blurRadius = blurRadius;
    tailoredShadow->color = Drawing::Color(color);
    tailoredShadow->offset = *reinterpret_cast<Drawing::Point*>(offset);
    return;
}

void Keels_Drawing_TextStyleAddShadow(Keels_Drawing_TextStyle* style, Keels_Drawing_TextShadow* shadow)
{
    if (shadow == nullptr || style == nullptr) {
        return;
    }
    ConvertToOriginalText<TextStyle>(style)->shadows.emplace_back(*(ConvertToOriginalText<TextShadow>(shadow)));
}

void Keels_Drawing_TextStyleClearShadows(Keels_Drawing_TextStyle* style)
{
    if (style) {
        ConvertToOriginalText<TextStyle>(style)->shadows.clear();
    }
}

Keels_Drawing_TextShadow* Keels_Drawing_TextStyleGetShadowWithIndex(Keels_Drawing_TextStyle* style, int index)
{
    if (style == nullptr || index < 0) {
        return nullptr;
    }
    if (index >= static_cast<int>(ConvertToOriginalText<TextStyle>(style)->shadows.size())) {
        return nullptr;
    }
    return (Keels_Drawing_TextShadow*)(&(ConvertToOriginalText<TextStyle>(style)->shadows.at(index)));
}

void Keels_Drawing_DestroyTextShadows(Keels_Drawing_TextShadow* shadow)
{
    if (shadow == nullptr) {
        return;
    }
    delete ConvertToOriginalText<std::vector<TextShadow>>(shadow);
    shadow = NULL;
}

void Keels_Drawing_SetTypographyTextFontWeight(Keels_Drawing_TypographyStyle* style, int weight)
{
    if (style == nullptr) {
        return;
    }
    FontWeight fontWeight;
    switch (weight) {
        case KEELS_FONT_WEIGHT_100: {
            fontWeight = FontWeight::W100;
            break;
        }
        case KEELS_FONT_WEIGHT_200: {
            fontWeight = FontWeight::W200;
            break;
        }
        case KEELS_FONT_WEIGHT_300: {
            fontWeight = FontWeight::W300;
            break;
        }
        case KEELS_FONT_WEIGHT_400: {
            fontWeight = FontWeight::W400;
            break;
        }
        case KEELS_FONT_WEIGHT_500: {
            fontWeight = FontWeight::W500;
            break;
        }
        case KEELS_FONT_WEIGHT_600: {
            fontWeight = FontWeight::W600;
            break;
        }
        case KEELS_FONT_WEIGHT_700: {
            fontWeight = FontWeight::W700;
            break;
        }
        case KEELS_FONT_WEIGHT_800: {
            fontWeight = FontWeight::W800;
            break;
        }
        case KEELS_FONT_WEIGHT_900: {
            fontWeight = FontWeight::W900;
            break;
        }
        default: {
            fontWeight = FontWeight::W400;
        }
    }
    ConvertToOriginalText<TypographyStyle>(style)->fontWeight = fontWeight;
}

void Keels_Drawing_SetTypographyTextFontStyle(Keels_Drawing_TypographyStyle* style, int fontStyle)
{
    if (style == nullptr) {
        return;
    }
    FontStyle rosenFontStyle;
    switch (fontStyle) {
        case KEELS_FONT_STYLE_NORMAL: {
            rosenFontStyle = FontStyle::NORMAL;
            break;
        }
        case KEELS_FONT_STYLE_ITALIC: {
            rosenFontStyle = FontStyle::ITALIC;
            break;
        }
        default: {
            rosenFontStyle = FontStyle::NORMAL;
        }
    }
    ConvertToOriginalText<TypographyStyle>(style)->fontStyle = rosenFontStyle;
}

void Keels_Drawing_SetTypographyTextFontFamily(Keels_Drawing_TypographyStyle* style, const char* fontFamily)
{
    if (style) {
        ConvertToOriginalText<TypographyStyle>(style)->fontFamily = fontFamily;
    }
}

void Keels_Drawing_SetTypographyTextFontSize(Keels_Drawing_TypographyStyle* style, double fontSize)
{
    if (style) {
        ConvertToOriginalText<TypographyStyle>(style)->fontSize = fontSize;
    }
}

void Keels_Drawing_SetTypographyTextFontHeight(Keels_Drawing_TypographyStyle* style, double fontHeight)
{
    if (style) {
        ConvertToOriginalText<TypographyStyle>(style)->heightScale = fontHeight < 0 ? 0 : fontHeight;
        ConvertToOriginalText<TypographyStyle>(style)->heightOnly = true;
    }
}

void Keels_Drawing_SetTypographyTextHalfLeading(Keels_Drawing_TypographyStyle* style, bool halfLeading)
{
    if (style) {
        ConvertToOriginalText<TypographyStyle>(style)->halfLeading = halfLeading;
    }
}

void Keels_Drawing_SetTypographyTextUseLineStyle(Keels_Drawing_TypographyStyle* style, bool useLineStyle)
{
    if (style) {
        ConvertToOriginalText<TypographyStyle>(style)->useLineStyle = useLineStyle;
    }
}

void Keels_Drawing_SetTypographyTextLineStyleFontWeight(Keels_Drawing_TypographyStyle* style, int weight)
{
    if (style == nullptr) {
        return;
    }
    FontWeight fontWeight;
    switch (weight) {
        case KEELS_FONT_WEIGHT_100: {
            fontWeight = FontWeight::W100;
            break;
        }
        case KEELS_FONT_WEIGHT_200: {
            fontWeight = FontWeight::W200;
            break;
        }
        case KEELS_FONT_WEIGHT_300: {
            fontWeight = FontWeight::W300;
            break;
        }
        case KEELS_FONT_WEIGHT_400: {
            fontWeight = FontWeight::W400;
            break;
        }
        case KEELS_FONT_WEIGHT_500: {
            fontWeight = FontWeight::W500;
            break;
        }
        case KEELS_FONT_WEIGHT_600: {
            fontWeight = FontWeight::W600;
            break;
        }
        case KEELS_FONT_WEIGHT_700: {
            fontWeight = FontWeight::W700;
            break;
        }
        case KEELS_FONT_WEIGHT_800: {
            fontWeight = FontWeight::W800;
            break;
        }
        case KEELS_FONT_WEIGHT_900: {
            fontWeight = FontWeight::W900;
            break;
        }
        default: {
            fontWeight = FontWeight::W400;
        }
    }
    ConvertToOriginalText<TypographyStyle>(style)->lineStyleFontWeight = fontWeight;
}

void Keels_Drawing_SetTypographyTextLineStyleFontStyle(Keels_Drawing_TypographyStyle* style, int fontStyle)
{
    if (style == nullptr) {
        return;
    }
    FontStyle rosenFontStyle;
    switch (fontStyle) {
        case KEELS_FONT_STYLE_NORMAL: {
            rosenFontStyle = FontStyle::NORMAL;
            break;
        }
        case KEELS_FONT_STYLE_ITALIC: {
            rosenFontStyle = FontStyle::ITALIC;
            break;
        }
        default: {
            rosenFontStyle = FontStyle::NORMAL;
        }
    }
    ConvertToOriginalText<TypographyStyle>(style)->lineStyleFontStyle = rosenFontStyle;
}

void Keels_Drawing_SetTypographyTextLineStyleFontFamilies(
    Keels_Drawing_TypographyStyle* style, int fontFamiliesNumber, const char* fontFamilies[])
{
    if (style != nullptr && fontFamilies != nullptr) {
        std::vector<std::string> rosenFontFamilies;
        for (int i = 0; i < fontFamiliesNumber; i++) {
            rosenFontFamilies.emplace_back(fontFamilies[i]);
        }
        ConvertToOriginalText<TypographyStyle>(style)->lineStyleFontFamilies = rosenFontFamilies;
    }
}

void Keels_Drawing_SetTypographyTextLineStyleFontSize(Keels_Drawing_TypographyStyle* style, double lineStyleFontSize)
{
    if (style == nullptr) {
        return;
    }
    TypographyStyle* typoStyle = ConvertToOriginalText<TypographyStyle>(style);
    if (typoStyle == nullptr) {
        return;
    }
    typoStyle->lineStyleFontSize = lineStyleFontSize;
}

void Keels_Drawing_SetTypographyTextLineStyleFontHeight(
    Keels_Drawing_TypographyStyle* style, double lineStyleFontHeight)
{
    if (style == nullptr) {
        return;
    }
    TypographyStyle* typographyStyle = ConvertToOriginalText<TypographyStyle>(style);
    if (typographyStyle == nullptr) {
        return;
    }
    typographyStyle->lineStyleHeightScale = lineStyleFontHeight;
    if (!typographyStyle->lineStyleHeightOnlyInit) {
        typographyStyle->lineStyleHeightOnly = true;
    }
}

void Keels_Drawing_SetTypographyTextLineStyleHalfLeading(
    Keels_Drawing_TypographyStyle* style, bool lineStyleHalfLeading)
{
    if (style == nullptr) {
        return;
    }
    TypographyStyle* typoStyle = ConvertToOriginalText<TypographyStyle>(style);
    if (typoStyle == nullptr) {
        return;
    }
    typoStyle->lineStyleHalfLeading = lineStyleHalfLeading;
}

void Keels_Drawing_SetTypographyTextLineStyleSpacingScale(Keels_Drawing_TypographyStyle* style, double spacingScale)
{
    if (style) {
        ConvertToOriginalText<TypographyStyle>(style)->lineStyleSpacingScale = spacingScale;
    }
}

void Keels_Drawing_SetTypographyTextLineStyleOnly(Keels_Drawing_TypographyStyle* style, bool lineStyleOnly)
{
    if (style) {
        ConvertToOriginalText<TypographyStyle>(style)->lineStyleOnly = lineStyleOnly;
    }
}

bool Keels_Drawing_TextStyleGetFontMetrics(
    Keels_Drawing_Typography* typography, Keels_Drawing_TextStyle* style, Keels_Drawing_Font_Metrics* fontmetrics)
{
    bool startGetMetrics = false;
    if (!typography || !style || !fontmetrics) {
        return false;
    }
    auto textstyle = ConvertToOriginalText<const Keels::Rosen::TextStyle>(style);
    auto txtSKTypograph = ConvertToOriginalText<Typography>(typography);
    const Keels::Rosen::Drawing::FontMetrics fontmetricsResult = txtSKTypograph->GetFontMetrics(*textstyle);
    ConvertFontMetrics(fontmetricsResult, *fontmetrics);
    startGetMetrics = true;
    return startGetMetrics;
}

void Keels_Drawing_SetTypographyTextStyle(Keels_Drawing_TypographyStyle* handler, Keels_Drawing_TextStyle* style)
{
    if (!handler || !style) {
        return;
    }
    auto rosenTypographStyle = ConvertToOriginalText<Keels::Rosen::TypographyStyle>(handler);
    auto rosenTextStyle = ConvertToOriginalText<Keels::Rosen::TextStyle>(style);
    rosenTypographStyle->SetTextStyle(*rosenTextStyle);
    return;
}

void Keels_Drawing_SetTypographyTextLocale(Keels_Drawing_TypographyStyle* style, const char* locale)
{
#ifndef USE_GRAPHIC_TEXT_GINE
    ConvertToOriginalText<TypographyStyle>(style)->locale_ = locale;
#else
    ConvertToOriginalText<TypographyStyle>(style)->locale = locale;
#endif
}

KEELS_DRAWING_EXPORT void Keels_Drawing_SetTypographyTextSplitRatio(
    Keels_Drawing_TypographyStyle* style, float textSplitRatio)
{
    // __android_log_print(ANDROID_LOG_ERROR, "[CJMP]", "%s", "Keels_Drawing_SetTypographyTextSplitRatio");
    ConvertToOriginalText<TypographyStyle>(style)->textSplitRatio = textSplitRatio;
}

Keels_Drawing_TextStyle* Keels_Drawing_TypographyGetTextStyle(Keels_Drawing_TypographyStyle* style)
{
#ifndef USE_GRAPHIC_TEXT_GINE
    TextStyle* originalTextStyle = new TextStyle;
    *originalTextStyle = ConvertToOriginalText<TypographyStyle>(style)->GetTextStyle();
#else
    TextStyle* originalTextStyle = new TextStyle;
    *originalTextStyle = ConvertToOriginalText<TypographyStyle>(style)->GetTextStyle();
#endif
    return (Keels_Drawing_TextStyle*)originalTextStyle;
}

int Keels_Drawing_TypographyGetEffectiveAlignment(Keels_Drawing_TypographyStyle* style)
{
#ifndef USE_GRAPHIC_TEXT_GINE
    TextAlign originalTextAlign = ConvertToOriginalText<TypographyStyle>(style)->EffectiveAlign();
#else
    TextAlign originalTextAlign = ConvertToOriginalText<TypographyStyle>(style)->GetEffectiveAlign();
#endif
    return static_cast<int>(originalTextAlign);
}

bool Keels_Drawing_TypographyIsLineUnlimited(Keels_Drawing_TypographyStyle* style)
{
#ifndef USE_GRAPHIC_TEXT_GINE
    return ConvertToOriginalText<TypographyStyle>(style)->UnlimitedLines();
#else
    return ConvertToOriginalText<TypographyStyle>(style)->IsUnlimitedLines();
#endif
}

bool Keels_Drawing_TypographyIsEllipsized(Keels_Drawing_TypographyStyle* style)
{
#ifndef USE_GRAPHIC_TEXT_GINE
    return ConvertToOriginalText<TypographyStyle>(style)->Ellipsized();
#else
    return ConvertToOriginalText<TypographyStyle>(style)->IsEllipsized();
#endif
}

KEELS_DRAWING_EXPORT void Keels_Drawing_SetTypographyTextEllipsis(
    Keels_Drawing_TypographyStyle* style, const char* ellipsis)
{
    // __android_log_print(ANDROID_LOG_ERROR, "[CJMP]", "%s", "Keels_Drawing_SetTypographyTextEllipsis");
    std::wstring_convert<std::codecvt_utf8_utf16<char16_t>, char16_t> converter;
    std::u16string u16Ellipsis = converter.from_bytes(ellipsis);
#ifndef USE_GRAPHIC_TEXT_GINE
    ConvertToOriginalText<TypographyStyle>(style)->ellipsis_ = u16Ellipsis;
#else
    ConvertToOriginalText<TypographyStyle>(style)->ellipsis = u16Ellipsis;
#endif
}

void Keels_Drawing_TextStyleSetBackgroundRect(
    Keels_Drawing_TextStyle* style, const Keels_Drawing_RectStyle_Info* rectStyleInfo, int styleId)
{
    if (style == nullptr || rectStyleInfo == nullptr) {
        return;
    }
    TextStyle* convertStyle = ConvertToOriginalText<TextStyle>(style);
    if (convertStyle == nullptr) {
        return;
    }
    RectStyle& rectStyle = convertStyle->backgroundRect;
    rectStyle.color = rectStyleInfo->color;
    rectStyle.leftTopRadius = rectStyleInfo->leftTopRadius;
    rectStyle.rightTopRadius = rectStyleInfo->rightTopRadius;
    rectStyle.rightBottomRadius = rectStyleInfo->rightBottomRadius;
    rectStyle.leftBottomRadius = rectStyleInfo->leftBottomRadius;
    convertStyle->styleId = styleId;
}

void Keels_Drawing_TypographyHandlerAddSymbol(Keels_Drawing_TypographyCreate* handler, uint32_t symbol)
{
    if (!handler) {
        return;
    }
    TypographyCreate* convertHandler = ConvertToOriginalText<TypographyCreate>(handler);
    if (convertHandler) {
        convertHandler->AppendSymbol(symbol);
    }
}

void Keels_Drawing_TextStyleAddFontFeature(Keels_Drawing_TextStyle* style, const char* tag, int value)
{
    if (style == nullptr || tag == nullptr) {
        return;
    }
    TextStyle* convertStyle = ConvertToOriginalText<TextStyle>(style);
    if (convertStyle) {
        convertStyle->fontFeatures.SetFeature(tag, value);
    }
}

size_t Keels_Drawing_TextStyleGetFontFeatureSize(Keels_Drawing_TextStyle* style)
{
    if (style == nullptr) {
        return 0;
    }
    TextStyle* convertStyle = ConvertToOriginalText<TextStyle>(style);
    if (convertStyle) {
        return (convertStyle->fontFeatures.GetFontFeatures()).size();
    }
    return 0;
}

void Keels_Drawing_TextStyleClearFontFeature(Keels_Drawing_TextStyle* style)
{
    if (style == nullptr) {
        return;
    }
    TextStyle* convertStyle = ConvertToOriginalText<TextStyle>(style);
    if (convertStyle == nullptr) {
        return;
    }
    convertStyle->fontFeatures.Clear();
}

Keels_Drawing_FontFeature* Keels_Drawing_TextStyleGetFontFeatures(Keels_Drawing_TextStyle* style)
{
    TextStyle* convertStyle = ConvertToOriginalText<TextStyle>(style);
    if (style == nullptr || convertStyle == nullptr) {
        return nullptr;
    }
    auto& originMap = convertStyle->fontFeatures.GetFontFeatures();
    size_t fontFeatureSize = originMap.size();
    if (fontFeatureSize <= 0) {
        return nullptr;
    }
    Keels_Drawing_FontFeature* fontFeatureArray = new Keels_Drawing_FontFeature[fontFeatureSize];
    size_t index = 0;
    for (auto& kv : originMap) {
        (fontFeatureArray + index)->tag = new char[(kv.first).size() + 1];
        auto result = strcpy_s((fontFeatureArray + index)->tag, ((kv.first).size() + 1), (kv.first).c_str());
        if (result != 0) {
            Keels_Drawing_TextStyleDestroyFontFeatures(fontFeatureArray, index);
            return nullptr;
        }
        (fontFeatureArray + index)->value = kv.second;
        index++;
    }
    return fontFeatureArray;
}

void Keels_Drawing_TextStyleDestroyFontFeatures(Keels_Drawing_FontFeature* fontFeature, size_t fontFeatureSize)
{
    if (fontFeature == nullptr) {
        return;
    }
    for (int i = 0; i < static_cast<int>(fontFeatureSize); i++) {
        if ((fontFeature + i)->tag == nullptr) {
            continue;
        }
        delete[] (fontFeature + i)->tag;
        (fontFeature + i)->tag = nullptr;
    }
    delete[] fontFeature;
    fontFeature = nullptr;
}

void Keels_Drawing_TextStyleSetBaselineShift(Keels_Drawing_TextStyle* style, double lineShift)
{
    if (style == nullptr) {
        return;
    }
    TextStyle* convertStyle = ConvertToOriginalText<TextStyle>(style);
    if (convertStyle) {
        convertStyle->baseLineShift = lineShift;
    }
}

double Keels_Drawing_TextStyleGetBaselineShift(Keels_Drawing_TextStyle* style)
{
    TextStyle* convertStyle = ConvertToOriginalText<TextStyle>(style);
    if (convertStyle == nullptr) {
        return 0.0;
    }
    return convertStyle->baseLineShift;
}

uint32_t Keels_Drawing_TextStyleGetColor(Keels_Drawing_TextStyle* style)
{
    if (style == nullptr) {
        return 0xFFFFFFFF;
    }
    TextStyle* textStyle = ConvertToOriginalText<TextStyle>(style);
    if (textStyle == nullptr) {
        return 0xFFFFFFFF;
    }
    return textStyle->color.CastToColorQuad();
}

Keels_Drawing_TextDecorationStyle Keels_Drawing_TextStyleGetDecorationStyle(Keels_Drawing_TextStyle* style)
{
    if (style == nullptr) {
        return KEELS_TEXT_DECORATION_STYLE_SOLID;
    }
    TextStyle* textStyle = ConvertToOriginalText<TextStyle>(style);
    if (textStyle == nullptr) {
        return KEELS_TEXT_DECORATION_STYLE_SOLID;
    }
    return static_cast<Keels_Drawing_TextDecorationStyle>(textStyle->decorationStyle);
}

Keels_Drawing_FontWeight Keels_Drawing_TextStyleGetFontWeight(Keels_Drawing_TextStyle* style)
{
    if (style == nullptr) {
        return KEELS_FONT_WEIGHT_400;
    }
    TextStyle* textStyle = ConvertToOriginalText<TextStyle>(style);
    if (textStyle == nullptr) {
        return KEELS_FONT_WEIGHT_400;
    }
    return static_cast<Keels_Drawing_FontWeight>(textStyle->fontWeight);
}

Keels_Drawing_FontStyle Keels_Drawing_TextStyleGetFontStyle(Keels_Drawing_TextStyle* style)
{
    if (style == nullptr) {
        return KEELS_FONT_STYLE_NORMAL;
    }
    TextStyle* textStyle = ConvertToOriginalText<TextStyle>(style);
    if (textStyle == nullptr) {
        return KEELS_FONT_STYLE_NORMAL;
    }
    return static_cast<Keels_Drawing_FontStyle>(textStyle->fontStyle);
}

Keels_Drawing_TextBaseline Keels_Drawing_TextStyleGetBaseline(Keels_Drawing_TextStyle* style)
{
    if (style == nullptr) {
        return KEELS_TEXT_BASELINE_ALPHABETIC;
    }
    TextStyle* textStyle = ConvertToOriginalText<TextStyle>(style);
    if (textStyle == nullptr) {
        return KEELS_TEXT_BASELINE_ALPHABETIC;
    }
    return static_cast<Keels_Drawing_TextBaseline>(textStyle->baseline);
}

char** Keels_Drawing_TextStyleGetFontFamilies(Keels_Drawing_TextStyle* style, size_t* num)
{
    if (style == nullptr || num == nullptr || ConvertToOriginalText<TextStyle>(style) == nullptr) {
        return nullptr;
    }
    TextStyle* textStyle = ConvertToOriginalText<TextStyle>(style);
    char** fontFamilies = nullptr;
    std::vector<std::string>& textStyleFontFamilies = textStyle->fontFamilies;
    fontFamilies = new char*[textStyleFontFamilies.size()];
    if (fontFamilies == nullptr) {
        return nullptr;
    }
    for (size_t i = 0; i < textStyleFontFamilies.size(); ++i) {
        bool res = CopyStrData(&fontFamilies[i], textStyleFontFamilies[i]);
        if (!res) {
            for (size_t j = 0; j < i; j++) {
                delete[] fontFamilies[j];
                fontFamilies[j] = nullptr;
            }
            delete[] fontFamilies;
            fontFamilies = nullptr;
            return nullptr;
        }
    }
    *num = textStyleFontFamilies.size();
    return fontFamilies;
}

void Keels_Drawing_TextStyleDestroyFontFamilies(char** fontFamilies, size_t num)
{
    if (fontFamilies == nullptr) {
        return;
    }
    for (size_t i = 0; i < num; ++i) {
        if (fontFamilies[i] != nullptr) {
            delete[] fontFamilies[i];
            fontFamilies[i] = nullptr;
        }
    }
    delete[] fontFamilies;
    fontFamilies = nullptr;
}

double Keels_Drawing_TextStyleGetFontSize(Keels_Drawing_TextStyle* style)
{
    if (style == nullptr) {
        return 0.0;
    }
    TextStyle* textStyle = ConvertToOriginalText<TextStyle>(style);
    if (textStyle == nullptr) {
        return 0.0;
    }
    return textStyle->fontSize;
}

double Keels_Drawing_TextStyleGetLetterSpacing(Keels_Drawing_TextStyle* style)
{
    if (style == nullptr) {
        return 0.0;
    }
    TextStyle* textStyle = ConvertToOriginalText<TextStyle>(style);
    if (textStyle == nullptr) {
        return 0.0;
    }
    return textStyle->letterSpacing;
}

double Keels_Drawing_TextStyleGetWordSpacing(Keels_Drawing_TextStyle* style)
{
    if (style == nullptr) {
        return 0.0;
    }
    TextStyle* textStyle = ConvertToOriginalText<TextStyle>(style);
    if (textStyle == nullptr) {
        return 0.0;
    }
    return textStyle->wordSpacing;
}

double Keels_Drawing_TextStyleGetFontHeight(Keels_Drawing_TextStyle* style)
{
    if (style == nullptr) {
        return 0.0;
    }
    TextStyle* textStyle = ConvertToOriginalText<TextStyle>(style);
    if (textStyle == nullptr) {
        return 0.0;
    }
    return textStyle->heightScale;
}

bool Keels_Drawing_TextStyleGetHalfLeading(Keels_Drawing_TextStyle* style)
{
    if (style == nullptr) {
        return false;
    }
    TextStyle* textStyle = ConvertToOriginalText<TextStyle>(style);
    if (textStyle == nullptr) {
        return false;
    }
    return textStyle->halfLeading;
}

const char* Keels_Drawing_TextStyleGetLocale(Keels_Drawing_TextStyle* style)
{
    if (style == nullptr) {
        return nullptr;
    }
    TextStyle* textStyle = ConvertToOriginalText<TextStyle>(style);
    if (textStyle == nullptr) {
        return nullptr;
    }
    return textStyle->locale.c_str();
}

void Keels_Drawing_TypographyTextSetHeightBehavior(
    Keels_Drawing_TypographyStyle* style, Keels_Drawing_TextHeightBehavior heightMode)
{
    TypographyStyle* convertStyle = ConvertToOriginalText<TypographyStyle>(style);
    if (convertStyle == nullptr) {
        return;
    }
    TextHeightBehavior rosenHeightBehavior;
    switch (heightMode) {
        case KEELS_TEXT_HEIGHT_ALL: {
            rosenHeightBehavior = TextHeightBehavior::ALL;
            break;
        }
        case KEELS_TEXT_HEIGHT_DISABLE_FIRST_ASCENT: {
            rosenHeightBehavior = TextHeightBehavior::DISABLE_FIRST_ASCENT;
            break;
        }
        case KEELS_TEXT_HEIGHT_DISABLE_LAST_ASCENT: {
            rosenHeightBehavior = TextHeightBehavior::DISABLE_LAST_ASCENT;
            break;
        }
        case KEELS_TEXT_HEIGHT_DISABLE_ALL: {
            rosenHeightBehavior = TextHeightBehavior::DISABLE_ALL;
            break;
        }
        default: {
            rosenHeightBehavior = TextHeightBehavior::ALL;
        }
    }
    convertStyle->textHeightBehavior = rosenHeightBehavior;
}

Keels_Drawing_TextHeightBehavior Keels_Drawing_TypographyTextGetHeightBehavior(Keels_Drawing_TypographyStyle* style)
{
    TypographyStyle* convertStyle = ConvertToOriginalText<TypographyStyle>(style);
    if (convertStyle == nullptr) {
        return KEELS_TEXT_HEIGHT_ALL;
    }
    TextHeightBehavior innerHeightBehavior = ConvertToOriginalText<TypographyStyle>(style)->textHeightBehavior;
    return static_cast<Keels_Drawing_TextHeightBehavior>(innerHeightBehavior);
}

void Keels_Drawing_TypographyMarkDirty(Keels_Drawing_Typography* typography)
{
    if (typography == nullptr || ConvertToOriginalText<Typography>(typography) == nullptr) {
        return;
    }
    ConvertToOriginalText<Typography>(typography)->MarkDirty();
}

int32_t Keels_Drawing_TypographyGetUnresolvedGlyphsCount(Keels_Drawing_Typography* typography)
{
    if (typography == nullptr || ConvertToOriginalText<Typography>(typography) == nullptr) {
        return 0;
    }
    return ConvertToOriginalText<Typography>(typography)->GetUnresolvedGlyphsCount();
}

void Keels_Drawing_TypographyUpdateFontSize(
    Keels_Drawing_Typography* typography, size_t from, size_t to, float fontSize)
{
    if (typography == nullptr || ConvertToOriginalText<Typography>(typography) == nullptr) {
        return;
    }
    ConvertToOriginalText<Typography>(typography)->UpdateFontSize(from, to, fontSize);
}

bool Keels_Drawing_TypographyTextGetLineStyle(Keels_Drawing_TypographyStyle* style)
{
    if (style == nullptr || ConvertToOriginalText<TypographyStyle>(style) == nullptr) {
        return false;
    }
    return ConvertToOriginalText<TypographyStyle>(style)->useLineStyle;
}

Keels_Drawing_FontWeight Keels_Drawing_TypographyTextlineStyleGetFontWeight(Keels_Drawing_TypographyStyle* style)
{
    if (style == nullptr || ConvertToOriginalText<TypographyStyle>(style) == nullptr) {
        return KEELS_FONT_WEIGHT_400;
    }
    return static_cast<Keels_Drawing_FontWeight>(ConvertToOriginalText<TypographyStyle>(style)->lineStyleFontWeight);
}

Keels_Drawing_FontStyle Keels_Drawing_TypographyTextlineStyleGetFontStyle(Keels_Drawing_TypographyStyle* style)
{
    if (style == nullptr || ConvertToOriginalText<TypographyStyle>(style) == nullptr) {
        return KEELS_FONT_STYLE_NORMAL;
    }
    return static_cast<Keels_Drawing_FontStyle>(ConvertToOriginalText<TypographyStyle>(style)->lineStyleFontStyle);
}

char** Keels_Drawing_TypographyTextlineStyleGetFontFamilies(Keels_Drawing_TypographyStyle* style, size_t* num)
{
    if (style == nullptr || num == nullptr || ConvertToOriginalText<TypographyStyle>(style) == nullptr) {
        return nullptr;
    }
    char** fontFamilie = nullptr;
    const std::vector<std::string>& systemFontFamilies =
        ConvertToOriginalText<TypographyStyle>(style)->lineStyleFontFamilies;
    if (systemFontFamilies.empty()) {
        *num = 0;
        return nullptr;
    }
    fontFamilie = new char*[systemFontFamilies.size()];
    for (size_t i = 0; i < systemFontFamilies.size(); ++i) {
        fontFamilie[i] = new char[systemFontFamilies[i].size() + 1];
        auto retMemset =
            memset_s(fontFamilie[i], systemFontFamilies[i].size() + 1, '\0', systemFontFamilies[i].size() + 1);
        auto retCopy = strcpy_s(fontFamilie[i], systemFontFamilies[i].size() + 1, systemFontFamilies[i].c_str());
        if (retMemset != 0 || retCopy != 0) {
            for (size_t j = 0; j <= i; j++) {
                delete[] fontFamilie[j];
                fontFamilie[j] = nullptr;
            }
            delete[] fontFamilie;
            fontFamilie = nullptr;
            return nullptr;
        }
    }
    *num = systemFontFamilies.size();
    return fontFamilie;
}

void Keels_Drawing_TypographyTextlineStyleDestroyFontFamilies(char** fontFamilies, size_t num)
{
    if (fontFamilies == nullptr) {
        return;
    }
    for (size_t i = 0; i < num; ++i) {
        if (fontFamilies[i] == nullptr) {
            continue;
        }
        delete[] fontFamilies[i];
        fontFamilies[i] = nullptr;
    }
    delete[] fontFamilies;
    fontFamilies = nullptr;
}

double Keels_Drawing_TypographyTextlineStyleGetFontSize(Keels_Drawing_TypographyStyle* style)
{
    if (style == nullptr || ConvertToOriginalText<TypographyStyle>(style) == nullptr) {
        return 0;
    }
    return ConvertToOriginalText<TypographyStyle>(style)->lineStyleFontSize;
}

double Keels_Drawing_TypographyTextlineStyleGetHeightScale(Keels_Drawing_TypographyStyle* style)
{
    if (style == nullptr || ConvertToOriginalText<TypographyStyle>(style) == nullptr) {
        return 0;
    }
    return ConvertToOriginalText<TypographyStyle>(style)->lineStyleHeightScale;
}

bool Keels_Drawing_TypographyTextlineStyleGetHeightOnly(Keels_Drawing_TypographyStyle* style)
{
    if (style == nullptr || ConvertToOriginalText<TypographyStyle>(style) == nullptr) {
        return false;
    }
    return ConvertToOriginalText<TypographyStyle>(style)->lineStyleHeightOnly;
}

bool Keels_Drawing_TypographyTextlineStyleGetHalfLeading(Keels_Drawing_TypographyStyle* style)
{
    if (style == nullptr || ConvertToOriginalText<TypographyStyle>(style) == nullptr) {
        return false;
    }
    return ConvertToOriginalText<TypographyStyle>(style)->lineStyleHalfLeading;
}

double Keels_Drawing_TypographyTextlineStyleGetSpacingScale(Keels_Drawing_TypographyStyle* style)
{
    if (style == nullptr || ConvertToOriginalText<TypographyStyle>(style) == nullptr) {
        return 0;
    }
    return ConvertToOriginalText<TypographyStyle>(style)->lineStyleSpacingScale;
}

bool Keels_Drawing_TypographyTextlineGetStyleOnly(Keels_Drawing_TypographyStyle* style)
{
    if (style == nullptr || ConvertToOriginalText<TypographyStyle>(style) == nullptr) {
        return false;
    }
    return ConvertToOriginalText<TypographyStyle>(style)->lineStyleOnly;
}

Keels_Drawing_TextAlign Keels_Drawing_TypographyGetTextAlign(Keels_Drawing_TypographyStyle* style)
{
    if (style == nullptr || ConvertToOriginalText<TypographyStyle>(style) == nullptr) {
        return KEELS_TEXT_ALIGN_LEFT;
    }
    return static_cast<Keels_Drawing_TextAlign>(ConvertToOriginalText<TypographyStyle>(style)->textAlign);
}

Keels_Drawing_TextDirection Keels_Drawing_TypographyGetTextDirection(Keels_Drawing_TypographyStyle* style)
{
    if (style == nullptr || ConvertToOriginalText<TypographyStyle>(style) == nullptr) {
        return KEELS_TEXT_DIRECTION_LTR;
    }
    return static_cast<Keels_Drawing_TextDirection>(ConvertToOriginalText<TypographyStyle>(style)->textDirection);
}

size_t Keels_Drawing_TypographyGetTextMaxLines(Keels_Drawing_TypographyStyle* style)
{
    if (style == nullptr || ConvertToOriginalText<TypographyStyle>(style) == nullptr) {
        return 0;
    }
    return ConvertToOriginalText<TypographyStyle>(style)->maxLines;
}

char* Keels_Drawing_TypographyGetTextEllipsis(Keels_Drawing_TypographyStyle* style)
{
    if (style == nullptr || ConvertToOriginalText<TypographyStyle>(style) == nullptr) {
        return nullptr;
    }
    std::u16string ellipsis = ConvertToOriginalText<TypographyStyle>(style)->ellipsis;
    const char16_t* buffer = ellipsis.c_str();
    std::wstring_convert<std::codecvt_utf8_utf16<char16_t>, char16_t> convert;
    std::string str = convert.to_bytes(buffer);
    char* result = new char[str.size() + 1];
    if (strcpy_s(result, str.size() + 1, str.c_str()) != 0) {
        delete[] result;
        return nullptr;
    }
    return result;
}

void Keels_Drawing_TypographyDestroyEllipsis(char* ellipsis)
{
    if (ellipsis == nullptr) {
        return;
    }
    delete[] ellipsis;
    ellipsis = nullptr;
}

bool Keels_Drawing_TypographyStyleEquals(Keels_Drawing_TypographyStyle* from, Keels_Drawing_TypographyStyle* to)
{
    if (from == to) {
        return true;
    }
    if (from == nullptr || to == nullptr) {
        return false;
    }
    return *ConvertToOriginalText<TypographyStyle>(from) == *ConvertToOriginalText<TypographyStyle>(to);
}

static Keels_Drawing_FontAliasInfo* InitDrawingAliasInfoSet(
    const size_t aliasInfoSize, Keels_Drawing_FontConfigInfoErrorCode& code)
{
    if (!aliasInfoSize) {
        code = KEELS_SUCCESS_FONT_CONFIG_INFO;
        return nullptr;
    }
    if (aliasInfoSize >= std::numeric_limits<int16_t>::max()) {
        code = KEELS_ERROR_FONT_CONFIG_INFO_ALLOC_MEMORY;
        return nullptr;
    }
    Keels_Drawing_FontAliasInfo* aliasInfoArray = new Keels_Drawing_FontAliasInfo[aliasInfoSize];
    if (aliasInfoArray == nullptr) {
        code = KEELS_ERROR_FONT_CONFIG_INFO_ALLOC_MEMORY;
        return nullptr;
    }

    for (size_t i = 0; i < aliasInfoSize;) {
        aliasInfoArray[i].familyName = nullptr;
        aliasInfoArray[i].weight = 0;
        i++;
    }
    code = KEELS_SUCCESS_FONT_CONFIG_INFO;
    return aliasInfoArray;
}

static void ResetString(char** ptr)
{
    if (!ptr || !(*ptr)) {
        return;
    }
    delete[] (*ptr);
    (*ptr) = nullptr;
}

static void ResetDrawingAliasInfoSet(Keels_Drawing_FontAliasInfo** aliasInfoArray, size_t& aliasInfoSize)
{
    if (aliasInfoArray == nullptr || *aliasInfoArray == nullptr) {
        return;
    }

    for (size_t i = 0; i < aliasInfoSize; i++) {
        ResetString(&((*aliasInfoArray)[i].familyName));
    }

    delete[] (*aliasInfoArray);
    (*aliasInfoArray) = nullptr;
    aliasInfoSize = 0;
}

static Keels_Drawing_FontAdjustInfo* InitDrawingAdjustInfoSet(
    const size_t adjustInfoSize, Keels_Drawing_FontConfigInfoErrorCode& code)
{
    if (!adjustInfoSize) {
        code = KEELS_SUCCESS_FONT_CONFIG_INFO;
        return nullptr;
    }
    if (adjustInfoSize >= std::numeric_limits<int16_t>::max()) {
        code = KEELS_ERROR_FONT_CONFIG_INFO_ALLOC_MEMORY;
        return nullptr;
    }
    Keels_Drawing_FontAdjustInfo* adjustInfoArray = new Keels_Drawing_FontAdjustInfo[adjustInfoSize];
    if (adjustInfoArray == nullptr) {
        code = KEELS_ERROR_FONT_CONFIG_INFO_ALLOC_MEMORY;
        return nullptr;
    }

    for (size_t i = 0; i < adjustInfoSize;) {
        adjustInfoArray[i].weight = 0;
        adjustInfoArray[i].to = 0;
        i++;
    }
    code = KEELS_SUCCESS_FONT_CONFIG_INFO;
    return adjustInfoArray;
}

static void ResetDrawingAdjustInfo(Keels_Drawing_FontAdjustInfo** adjustInfoArray, size_t& adjustInfoSize)
{
    if (adjustInfoArray == nullptr || *adjustInfoArray == nullptr) {
        return;
    }
    delete[] (*adjustInfoArray);
    (*adjustInfoArray) = nullptr;
    adjustInfoSize = 0;
}

static Keels_Drawing_FontGenericInfo* InitDrawingFontGenericInfoSet(
    const size_t fontGenericInfoSize, Keels_Drawing_FontConfigInfoErrorCode& code)
{
    if (!fontGenericInfoSize) {
        code = KEELS_ERROR_FONT_CONFIG_INFO_PARSE_FILE;
        return nullptr;
    }
    if (fontGenericInfoSize >= std::numeric_limits<int16_t>::max()) {
        code = KEELS_ERROR_FONT_CONFIG_INFO_ALLOC_MEMORY;
        return nullptr;
    }

    Keels_Drawing_FontGenericInfo* fontGenericInfoArray = new Keels_Drawing_FontGenericInfo[fontGenericInfoSize];
    if (fontGenericInfoArray == nullptr) {
        code = KEELS_ERROR_FONT_CONFIG_INFO_ALLOC_MEMORY;
        return nullptr;
    }

    for (size_t index = 0; index < fontGenericInfoSize;) {
        fontGenericInfoArray[index].familyName = nullptr;
        fontGenericInfoArray[index].aliasInfoSize = 0;
        fontGenericInfoArray[index].adjustInfoSize = 0;
        fontGenericInfoArray[index].aliasInfoSet = nullptr;
        fontGenericInfoArray[index].adjustInfoSet = nullptr;
        index++;
    }
    code = KEELS_SUCCESS_FONT_CONFIG_INFO;
    return fontGenericInfoArray;
}

static void ResetDrawingFontGenericInfo(Keels_Drawing_FontGenericInfo& fontGenericInfo)
{
    ResetString(&fontGenericInfo.familyName);
    ResetDrawingAliasInfoSet(&fontGenericInfo.aliasInfoSet, fontGenericInfo.aliasInfoSize);
    ResetDrawingAdjustInfo(&fontGenericInfo.adjustInfoSet, fontGenericInfo.adjustInfoSize);
}

static void ResetDrawingFontGenericInfoSet(
    Keels_Drawing_FontGenericInfo** fontGenericInfoArray, size_t& fontGenericInfoSize)
{
    if (fontGenericInfoArray == nullptr || *fontGenericInfoArray == nullptr) {
        return;
    }

    for (size_t i = 0; i < fontGenericInfoSize; i++) {
        ResetDrawingFontGenericInfo((*fontGenericInfoArray)[i]);
    }

    delete[] (*fontGenericInfoArray);
    (*fontGenericInfoArray) = nullptr;
    fontGenericInfoSize = 0;
}

static Keels_Drawing_FontFallbackInfo* InitDrawingDrawingFallbackInfoSet(
    const size_t fallbackInfoSize, Keels_Drawing_FontConfigInfoErrorCode& code)
{
    if (!fallbackInfoSize) {
        code = KEELS_SUCCESS_FONT_CONFIG_INFO;
        return nullptr;
    }
    if (fallbackInfoSize >= std::numeric_limits<int16_t>::max()) {
        code = KEELS_ERROR_FONT_CONFIG_INFO_ALLOC_MEMORY;
        return nullptr;
    }
    Keels_Drawing_FontFallbackInfo* fallbackInfoArray = new Keels_Drawing_FontFallbackInfo[fallbackInfoSize];
    if (fallbackInfoArray == nullptr) {
        code = KEELS_ERROR_FONT_CONFIG_INFO_ALLOC_MEMORY;
        return nullptr;
    }

    for (size_t i = 0; i < fallbackInfoSize;) {
        fallbackInfoArray[i].language = nullptr;
        fallbackInfoArray[i].familyName = nullptr;
        i++;
    }
    code = KEELS_SUCCESS_FONT_CONFIG_INFO;
    return fallbackInfoArray;
}

static void ResetDrawingFallbackInfo(Keels_Drawing_FontFallbackInfo& fallbackInfo)
{
    ResetString(&fallbackInfo.language);
    ResetString(&fallbackInfo.familyName);
}

static void ResetDrawingFallbackInfoSet(Keels_Drawing_FontFallbackInfo** fallbackInfoArray, size_t& fallbackInfoSize)
{
    if (fallbackInfoArray == nullptr || *fallbackInfoArray == nullptr) {
        return;
    }

    for (size_t i = 0; i < fallbackInfoSize; i++) {
        ResetDrawingFallbackInfo((*fallbackInfoArray)[i]);
    }
    delete[] (*fallbackInfoArray);
    (*fallbackInfoArray) = nullptr;
    fallbackInfoSize = 0;
}

static Keels_Drawing_FontFallbackGroup* InitDrawingFallbackGroupSet(
    const size_t fallbackGroupSize, Keels_Drawing_FontConfigInfoErrorCode& code)
{
    if (!fallbackGroupSize) {
        code = KEELS_SUCCESS_FONT_CONFIG_INFO;
        return nullptr;
    }
    if (fallbackGroupSize >= std::numeric_limits<int16_t>::max()) {
        code = KEELS_ERROR_FONT_CONFIG_INFO_ALLOC_MEMORY;
        return nullptr;
    }
    Keels_Drawing_FontFallbackGroup* fallbackGroupArray = new Keels_Drawing_FontFallbackGroup[fallbackGroupSize];
    if (fallbackGroupArray == nullptr) {
        code = KEELS_ERROR_FONT_CONFIG_INFO_ALLOC_MEMORY;
        return nullptr;
    }

    for (size_t i = 0; i < fallbackGroupSize;) {
        fallbackGroupArray[i].groupName = nullptr;
        fallbackGroupArray[i].fallbackInfoSize = 0;
        fallbackGroupArray[i].fallbackInfoSet = nullptr;
        i++;
    }
    code = KEELS_SUCCESS_FONT_CONFIG_INFO;
    return fallbackGroupArray;
}

static void ResetDrawingFallbackGroup(Keels_Drawing_FontFallbackGroup& fallbackGroup)
{
    ResetString(&fallbackGroup.groupName);
    ResetDrawingFallbackInfoSet(&fallbackGroup.fallbackInfoSet, fallbackGroup.fallbackInfoSize);
}

static void ResetDrawingFallbackGroupSet(
    Keels_Drawing_FontFallbackGroup** fallbackGroupArray, size_t& fallbackGroupSize)
{
    if (fallbackGroupArray == nullptr || *fallbackGroupArray == nullptr) {
        return;
    }

    for (size_t i = 0; i < fallbackGroupSize; i++) {
        ResetDrawingFallbackGroup((*fallbackGroupArray)[i]);
    }
    delete[] (*fallbackGroupArray);
    (*fallbackGroupArray) = nullptr;
    fallbackGroupSize = 0;
}

static Keels_Drawing_FontConfigInfo* InitDrawingFontConfigJsonInfo()
{
    Keels_Drawing_FontConfigInfo* drawFontCfgInfo = new Keels_Drawing_FontConfigInfo;
    if (drawFontCfgInfo == nullptr) {
        return nullptr;
    }

    drawFontCfgInfo->fontDirSize = 0;
    drawFontCfgInfo->fontGenericInfoSize = 0;
    drawFontCfgInfo->fallbackGroupSize = 0;
    drawFontCfgInfo->fontDirSet = nullptr;
    drawFontCfgInfo->fontGenericInfoSet = nullptr;
    drawFontCfgInfo->fallbackGroupSet = nullptr;

    return drawFontCfgInfo;
}

static char** InitStringArray(const size_t charArraySize)
{
    if (!charArraySize || charArraySize >= std::numeric_limits<int16_t>::max()) {
        return nullptr;
    }

    char** ptr = new char*[charArraySize];
    if (!ptr) {
        return nullptr;
    }

    for (size_t i = 0; i < charArraySize; i++) {
        ptr[i] = nullptr;
    }
    return ptr;
}

static void ResetStringArray(char*** ptr, size_t& charArraySize)
{
    if (ptr == nullptr || *ptr == nullptr) {
        return;
    }
    for (size_t i = 0; i < charArraySize; i++) {
        if (!((*ptr)[i])) {
            continue;
        }
        delete[] ((*ptr)[i]);
        ((*ptr)[i]) = nullptr;
    }
    delete[] (*ptr);
    (*ptr) = nullptr;
    charArraySize = 0;
}

static void ResetDrawingFontConfigJsonInfo(Keels_Drawing_FontConfigInfo** drawFontCfgInfo)
{
    if (drawFontCfgInfo == nullptr || *drawFontCfgInfo == nullptr) {
        return;
    }
    delete (*drawFontCfgInfo);
    (*drawFontCfgInfo) = nullptr;
}

static bool CopyDrawingFontDirSet(char*** drawFontDirSet, size_t& fontDirSize,
    const std::vector<std::string>& fontDirSet, Keels_Drawing_FontConfigInfoErrorCode& code)
{
    if (!drawFontDirSet) {
        code = KEELS_ERROR_FONT_CONFIG_INFO_ALLOC_MEMORY;
        return false;
    }
    if (fontDirSet.empty()) {
        code = KEELS_ERROR_FONT_CONFIG_INFO_PARSE_FILE;
        return false;
    }

    size_t size = fontDirSet.size();
    (*drawFontDirSet) = InitStringArray(size);
    if (!(*drawFontDirSet)) {
        code = KEELS_ERROR_FONT_CONFIG_INFO_ALLOC_MEMORY;
        return false;
    }

    for (size_t i = 0; i < size; ++i) {
        bool result = CopyStrData(&((*drawFontDirSet)[i]), fontDirSet.at(i), &code);
        if (result) {
            fontDirSize++;
        } else {
            break;
        }
    }
    if (fontDirSize != size) {
        ResetStringArray(drawFontDirSet, fontDirSize);
        return false;
    }
    return true;
}

static bool CopyDrawingAliasInfo(Keels_Drawing_FontAliasInfo& drawAliasInfo, const TextEngine::AliasInfo& aliasInfo,
    Keels_Drawing_FontConfigInfoErrorCode& code)
{
    bool result = CopyStrData(&drawAliasInfo.familyName, aliasInfo.familyName, &code);
    if (!result) {
        return false;
    }
    drawAliasInfo.weight = aliasInfo.weight;
    code = KEELS_SUCCESS_FONT_CONFIG_INFO;
    return true;
}

static bool CopyDrawingAliasInfoSet(Keels_Drawing_FontAliasInfo** drawAliasInfoSet, size_t& aliasInfoSize,
    const std::vector<TextEngine::AliasInfo>& aliasSet, Keels_Drawing_FontConfigInfoErrorCode& code)
{
    if (!drawAliasInfoSet) {
        code = KEELS_ERROR_FONT_CONFIG_INFO_ALLOC_MEMORY;
        return false;
    }

    if (!aliasSet.empty()) {
        (*drawAliasInfoSet) = InitDrawingAliasInfoSet(aliasSet.size(), code);
        if (!(*drawAliasInfoSet)) {
            return false;
        }
        size_t aliasInfoCount = 0;
        for (; aliasInfoCount < aliasSet.size();) {
            bool result = CopyDrawingAliasInfo((*drawAliasInfoSet)[aliasInfoCount], aliasSet.at(aliasInfoCount), code);
            if (result) {
                ++aliasInfoCount;
            } else {
                break;
            }
        }
        aliasInfoSize = aliasInfoCount;
        if (aliasInfoSize != aliasSet.size()) {
            return false;
        }
    }
    return true;
}

static void CopyDrawingAdjustInfo(
    Keels_Drawing_FontAdjustInfo& drawAdjustInfo, const TextEngine::AdjustInfo& adjustInfo)
{
    drawAdjustInfo.weight = adjustInfo.origValue;
    drawAdjustInfo.to = adjustInfo.newValue;
}

static bool CopyDrawingAdjustSet(Keels_Drawing_FontAdjustInfo** drawAdjustInfoSet, size_t& adjustInfoSize,
    const std::vector<TextEngine::AdjustInfo>& adjustSet, Keels_Drawing_FontConfigInfoErrorCode& code)
{
    if (!drawAdjustInfoSet) {
        code = KEELS_ERROR_FONT_CONFIG_INFO_ALLOC_MEMORY;
        return false;
    }

    if (!adjustSet.empty()) {
        (*drawAdjustInfoSet) = InitDrawingAdjustInfoSet(adjustSet.size(), code);
        if (!(*drawAdjustInfoSet)) {
            return false;
        }
        size_t adjustInfoCount = 0;
        for (; adjustInfoCount < adjustSet.size();) {
            CopyDrawingAdjustInfo((*drawAdjustInfoSet)[adjustInfoCount], adjustSet.at(adjustInfoCount));
            ++adjustInfoCount;
        }
        adjustInfoSize = adjustInfoCount;
        if (adjustInfoSize != adjustSet.size()) {
            return false;
        }
    }
    code = KEELS_SUCCESS_FONT_CONFIG_INFO;
    return true;
}

static bool CopyDrawingFontGenericInfo(Keels_Drawing_FontGenericInfo& drawFontGenericInfo,
    const TextEngine::FontGenericInfo& genericInfo, Keels_Drawing_FontConfigInfoErrorCode& code)
{
    bool result = CopyStrData(&drawFontGenericInfo.familyName, genericInfo.familyName, &code);
    if (!result) {
        return false;
    }

    result = CopyDrawingAliasInfoSet(
        &drawFontGenericInfo.aliasInfoSet, drawFontGenericInfo.aliasInfoSize, genericInfo.aliasSet, code);
    if (!result) {
        return false;
    }

    result = CopyDrawingAdjustSet(
        &drawFontGenericInfo.adjustInfoSet, drawFontGenericInfo.adjustInfoSize, genericInfo.adjustSet, code);
    if (!result) {
        return false;
    }
    return true;
}

static bool CopyDrawingFontGenericInfoSetInner(Keels_Drawing_FontGenericInfo** fontGenericInfoSet,
    size_t& fontGenericInfoSize, const std::vector<TextEngine::FontGenericInfo>& genericSet,
    Keels_Drawing_FontConfigInfoErrorCode& code)
{
    if (!fontGenericInfoSet || !(*fontGenericInfoSet)) {
        code = KEELS_ERROR_FONT_CONFIG_INFO_ALLOC_MEMORY;
        return false;
    }
    size_t genericInfoNum = 0;
    for (; genericInfoNum < genericSet.size();) {
        auto& fontGenericInfo = (*fontGenericInfoSet)[genericInfoNum];
        bool result = CopyDrawingFontGenericInfo(fontGenericInfo, genericSet.at(genericInfoNum), code);
        if (!result) {
            ResetDrawingFontGenericInfo(fontGenericInfo);
            break;
        } else {
            ++genericInfoNum;
        }
    }
    fontGenericInfoSize = genericInfoNum;
    if (fontGenericInfoSize != genericSet.size()) {
        ResetDrawingFontGenericInfoSet(fontGenericInfoSet, fontGenericInfoSize);
        return false;
    }
    code = KEELS_SUCCESS_FONT_CONFIG_INFO;
    return true;
}

static bool CopyDrawingFallbackInfo(Keels_Drawing_FontFallbackInfo& drawFallbackInfo,
    const TextEngine::FallbackInfo& fallbackInfo, Keels_Drawing_FontConfigInfoErrorCode& code)
{
    if (!fallbackInfo.font.empty() && !CopyStrData(&drawFallbackInfo.language, fallbackInfo.font, &code)) {
        return false;
    }
    if (!fallbackInfo.familyName.empty() &&
        !CopyStrData(&drawFallbackInfo.familyName, fallbackInfo.familyName, &code)) {
        return false;
    }
    return true;
}

static bool CopyDrawingFallbackGroup(Keels_Drawing_FontFallbackGroup& drawFallbackGroup,
    const TextEngine::FallbackGroup& fallbackGroup, Keels_Drawing_FontConfigInfoErrorCode& code)
{
    if (!fallbackGroup.groupName.empty()) {
        if (!CopyStrData(&drawFallbackGroup.groupName, fallbackGroup.groupName, &code)) {
            return false;
        }
    }
    auto& fallbackInfoSet = fallbackGroup.fallbackInfoSet;
    if (fallbackInfoSet.empty()) {
        code = KEELS_SUCCESS_FONT_CONFIG_INFO;
        return true;
    }
    drawFallbackGroup.fallbackInfoSet = InitDrawingDrawingFallbackInfoSet(fallbackInfoSet.size(), code);
    if (!drawFallbackGroup.fallbackInfoSet) {
        return false;
    }
    size_t fallbackInfoCount = 0;
    for (; fallbackInfoCount < fallbackInfoSet.size();) {
        auto& fallbackInfo = drawFallbackGroup.fallbackInfoSet[fallbackInfoCount];
        bool res = CopyDrawingFallbackInfo(fallbackInfo, fallbackInfoSet[fallbackInfoCount], code);
        if (res) {
            ++fallbackInfoCount;
        } else {
            ResetDrawingFallbackInfo(fallbackInfo);
            break;
        }
    }
    drawFallbackGroup.fallbackInfoSize = fallbackInfoCount;
    if (drawFallbackGroup.fallbackInfoSize != fallbackInfoSet.size()) {
        return false;
    }
    return true;
}

static bool CopyDrawingFallbackGroupSetInner(Keels_Drawing_FontFallbackGroup** drawFallbackGroupSet,
    size_t& fallbackGroupSize, const std::vector<TextEngine::FallbackGroup>& fallbackGroupSet,
    Keels_Drawing_FontConfigInfoErrorCode& code)
{
    if (!drawFallbackGroupSet) {
        code = KEELS_ERROR_FONT_CONFIG_INFO_ALLOC_MEMORY;
        return false;
    }
    (*drawFallbackGroupSet) = InitDrawingFallbackGroupSet(fallbackGroupSet.size(), code);
    if (!(*drawFallbackGroupSet)) {
        return false;
    }
    size_t fallbackGroupNum = 0;
    for (; fallbackGroupNum < fallbackGroupSet.size();) {
        auto& fallbackGroup = (*drawFallbackGroupSet)[fallbackGroupNum];
        bool res = CopyDrawingFallbackGroup(fallbackGroup, fallbackGroupSet.at(fallbackGroupNum), code);
        if (res) {
            fallbackGroupNum++;
        } else {
            ResetDrawingFallbackGroup(fallbackGroup);
            break;
        }
    }
    fallbackGroupSize = fallbackGroupNum;
    if (fallbackGroupSize != fallbackGroupSet.size()) {
        ResetDrawingFallbackGroupSet(drawFallbackGroupSet, fallbackGroupSize);
        return false;
    }
    return true;
}

static bool CopyDrawingFontGenericInfoSet(Keels_Drawing_FontConfigInfo** drawFontCfgInfo,
    const std::vector<TextEngine::FontGenericInfo>& genericSet, Keels_Drawing_FontConfigInfoErrorCode& code)
{
    if (!drawFontCfgInfo || !(*drawFontCfgInfo)) {
        code = KEELS_ERROR_FONT_CONFIG_INFO_ALLOC_MEMORY;
        return false;
    }

    size_t size = genericSet.size();
    (*drawFontCfgInfo)->fontGenericInfoSet = InitDrawingFontGenericInfoSet(size, code);
    if (!(*drawFontCfgInfo)->fontGenericInfoSet) {
        ResetStringArray(&((*drawFontCfgInfo)->fontDirSet), (*drawFontCfgInfo)->fontDirSize);
        ResetDrawingFontConfigJsonInfo(drawFontCfgInfo);
        return false;
    }

    bool result = CopyDrawingFontGenericInfoSetInner(
        &((*drawFontCfgInfo)->fontGenericInfoSet), (*drawFontCfgInfo)->fontGenericInfoSize, genericSet, code);
    if (!result) {
        ResetStringArray(&((*drawFontCfgInfo)->fontDirSet), (*drawFontCfgInfo)->fontDirSize);
        ResetDrawingFontConfigJsonInfo(drawFontCfgInfo);
        return false;
    }
    return true;
}

static bool CopyDrawingFallbackGroupSet(Keels_Drawing_FontConfigInfo** drawFontCfgInfo,
    const std::vector<TextEngine::FallbackGroup>& fallbackGroupSet, Keels_Drawing_FontConfigInfoErrorCode& code)
{
    if (!drawFontCfgInfo || !(*drawFontCfgInfo)) {
        code = KEELS_ERROR_FONT_CONFIG_INFO_ALLOC_MEMORY;
        return false;
    }

    if (fallbackGroupSet.empty()) {
        code = KEELS_SUCCESS_FONT_CONFIG_INFO;
        return true;
    }
    bool result = CopyDrawingFallbackGroupSetInner(
        &((*drawFontCfgInfo)->fallbackGroupSet), (*drawFontCfgInfo)->fallbackGroupSize, fallbackGroupSet, code);
    if (!result) {
        ResetDrawingFontGenericInfoSet(
            &((*drawFontCfgInfo)->fontGenericInfoSet), (*drawFontCfgInfo)->fontGenericInfoSize);
        ResetStringArray(&((*drawFontCfgInfo)->fontDirSet), (*drawFontCfgInfo)->fontDirSize);
        ResetDrawingFontConfigJsonInfo(drawFontCfgInfo);
        return false;
    }
    return true;
}

Keels_Drawing_FontConfigInfo* Keels_Drawing_GetSystemFontConfigInfo(Keels_Drawing_FontConfigInfoErrorCode* errorCode)
{
    Keels_Drawing_FontConfigInfoErrorCode code = KEELS_ERROR_FONT_CONFIG_INFO_UNKNOWN;
    TextEngine::FontConfigJson fontConfigJson;
    int res = fontConfigJson.ParseFile();
    if (res) {
        code = KEELS_ERROR_FONT_CONFIG_INFO_PARSE_FILE;
        SetFontConfigInfoErrorCode(code, errorCode);
        return nullptr;
    }
    auto fontCfgJsonInfo = fontConfigJson.GetFontConfigJsonInfo();
    if (!fontCfgJsonInfo) {
        SetFontConfigInfoErrorCode(
            Keels_Drawing_FontConfigInfoErrorCode::KEELS_ERROR_FONT_CONFIG_INFO_PARSE_FILE, errorCode);
        return nullptr;
    }

    Keels_Drawing_FontConfigInfo* drawFontCfgInfo = InitDrawingFontConfigJsonInfo();
    if (!drawFontCfgInfo) {
        SetFontConfigInfoErrorCode(
            Keels_Drawing_FontConfigInfoErrorCode::KEELS_ERROR_FONT_CONFIG_INFO_ALLOC_MEMORY, errorCode);
        return nullptr;
    }

    bool result = CopyDrawingFontDirSet(
        &drawFontCfgInfo->fontDirSet, drawFontCfgInfo->fontDirSize, fontCfgJsonInfo->fontDirSet, code);
    if (!result) {
        ResetDrawingFontConfigJsonInfo(&drawFontCfgInfo);
        SetFontConfigInfoErrorCode(code, errorCode);
        return drawFontCfgInfo;
    }

    result = CopyDrawingFontGenericInfoSet(&drawFontCfgInfo, fontCfgJsonInfo->genericSet, code);
    if (!result) {
        SetFontConfigInfoErrorCode(code, errorCode);
        return drawFontCfgInfo;
    }

    CopyDrawingFallbackGroupSet(&drawFontCfgInfo, fontCfgJsonInfo->fallbackGroupSet, code);
    SetFontConfigInfoErrorCode(code, errorCode);
    return drawFontCfgInfo;
}

void Keels_Drawing_DestroySystemFontConfigInfo(Keels_Drawing_FontConfigInfo* drawFontCfgInfo)
{
    if (drawFontCfgInfo == nullptr) {
        return;
    }

    ResetDrawingFallbackGroupSet(&drawFontCfgInfo->fallbackGroupSet, drawFontCfgInfo->fallbackGroupSize);
    ResetDrawingFontGenericInfoSet(&drawFontCfgInfo->fontGenericInfoSet, drawFontCfgInfo->fontGenericInfoSize);
    ResetStringArray(&drawFontCfgInfo->fontDirSet, drawFontCfgInfo->fontDirSize);
    delete drawFontCfgInfo;
}

bool Keels_Drawing_TextStyleIsEqual(const Keels_Drawing_TextStyle* style, const Keels_Drawing_TextStyle* comparedStyle)
{
    auto convertStyle = ConvertToOriginalText<const Keels::Rosen::TextStyle>(style);
    auto convertComparedStyle = ConvertToOriginalText<const Keels::Rosen::TextStyle>(comparedStyle);
    if ((convertStyle == nullptr && convertComparedStyle != nullptr) ||
        (convertStyle != nullptr && convertComparedStyle == nullptr)) {
        return false;
    }
    if (convertStyle == nullptr && convertComparedStyle == nullptr) {
        return true;
    }
    return convertStyle == convertComparedStyle || *convertStyle == *convertComparedStyle;
}

bool Keels_Drawing_TextStyleIsEqualByFont(
    const Keels_Drawing_TextStyle* style, const Keels_Drawing_TextStyle* comparedStyle)
{
    auto convertStyle = ConvertToOriginalText<const Keels::Rosen::TextStyle>(style);
    auto convertComparedStyle = ConvertToOriginalText<const Keels::Rosen::TextStyle>(comparedStyle);
    if (convertStyle == nullptr || convertComparedStyle == nullptr) {
        return false;
    }
    return convertStyle->EqualByFonts(*convertComparedStyle);
}

bool Keels_Drawing_TextStyleIsAttributeMatched(const Keels_Drawing_TextStyle* style,
    const Keels_Drawing_TextStyle* comparedStyle, Keels_Drawing_TextStyleType textStyleType)
{
    auto convertStyle = ConvertToOriginalText<const Keels::Rosen::TextStyle>(style);
    auto convertComparedStyle = ConvertToOriginalText<const Keels::Rosen::TextStyle>(comparedStyle);
    if (convertStyle == nullptr || convertComparedStyle == nullptr) {
        return false;
    }
    return convertStyle->MatchOneAttribute(static_cast<StyleType>(textStyleType), *convertComparedStyle);
}

void Keels_Drawing_TextStyleSetPlaceholder(Keels_Drawing_TextStyle* style)
{
    TextStyle* textStyle = ConvertToOriginalText<TextStyle>(style);
    if (textStyle == nullptr) {
        return;
    }
    textStyle->isPlaceholder = true;
}

bool Keels_Drawing_TextStyleIsPlaceholder(Keels_Drawing_TextStyle* style)
{
    TextStyle* textStyle = ConvertToOriginalText<TextStyle>(style);
    if (textStyle == nullptr) {
        return false;
    }
    return textStyle->isPlaceholder;
}

Keels_Drawing_TextAlign Keels_Drawing_TypographyStyleGetEffectiveAlignment(Keels_Drawing_TypographyStyle* style)
{
    TypographyStyle* typographyStyle = ConvertToOriginalText<TypographyStyle>(style);
    if (typographyStyle == nullptr) {
        return KEELS_TEXT_ALIGN_START;
    }
    return static_cast<Keels_Drawing_TextAlign>(typographyStyle->GetEffectiveAlign());
}

bool Keels_Drawing_TypographyStyleIsHintEnabled(Keels_Drawing_TypographyStyle* style)
{
    TypographyStyle* typographyStyle = ConvertToOriginalText<TypographyStyle>(style);
    if (typographyStyle == nullptr) {
        return false;
    }
    return typographyStyle->hintingIsOn;
}

void Keels_Drawing_SetTypographyStyleTextStrutStyle(
    Keels_Drawing_TypographyStyle* style, Keels_Drawing_StrutStyle* strutstyle)
{
    if (style == nullptr || strutstyle == nullptr) {
        return;
    }
    Keels_Drawing_SetTypographyTextLineStyleFontWeight(style, strutstyle->weight);
    Keels_Drawing_SetTypographyTextLineStyleFontStyle(style, strutstyle->style);
    Keels_Drawing_SetTypographyTextLineStyleFontFamilies(
        style, strutstyle->familiesSize, const_cast<const char**>(strutstyle->families));
    Keels_Drawing_SetTypographyTextLineStyleFontSize(style, strutstyle->size);
    Keels_Drawing_SetTypographyTextLineStyleFontHeight(style, strutstyle->heightScale);
    Keels_Drawing_SetTypographyTextLineStyleHalfLeading(style, strutstyle->halfLeading);
    Keels_Drawing_SetTypographyTextLineStyleSpacingScale(style, strutstyle->leading);
    Keels_Drawing_SetTypographyTextLineStyleOnly(style, strutstyle->forceStrutHeight);
}

void Keels_Drawing_TypographyStyleDestroyStrutStyle(Keels_Drawing_StrutStyle* strutstyle)
{
    if (strutstyle == nullptr) {
        return;
    }
    if (strutstyle->familiesSize == 0 || strutstyle->families == nullptr) {
        delete strutstyle;
        strutstyle = nullptr;
        return;
    }
    for (size_t i = 0; i < strutstyle->familiesSize; i++) {
        if (strutstyle->families[i] != nullptr) {
            delete[] strutstyle->families[i];
        }
    }
    delete[] strutstyle->families;
    delete strutstyle;
    strutstyle = nullptr;
}

Keels_Drawing_StrutStyle* Keels_Drawing_TypographyStyleGetStrutStyle(Keels_Drawing_TypographyStyle* style)
{
    TypographyStyle* typographyStyle = ConvertToOriginalText<TypographyStyle>(style);
    if (typographyStyle == nullptr) {
        return nullptr;
    }
    Keels_Drawing_StrutStyle* strutstyle = new Keels_Drawing_StrutStyle();
    if (strutstyle == nullptr) {
        return nullptr;
    }
    strutstyle->weight = (Keels_Drawing_FontWeight)(typographyStyle->lineStyleFontWeight);
    strutstyle->style = (Keels_Drawing_FontStyle)(typographyStyle->lineStyleFontStyle);
    strutstyle->size = typographyStyle->lineStyleFontSize;
    strutstyle->heightScale = typographyStyle->lineStyleHeightScale;
    strutstyle->heightOverride = typographyStyle->lineStyleHeightOnly;
    strutstyle->halfLeading = typographyStyle->lineStyleHalfLeading;
    strutstyle->leading = typographyStyle->lineStyleSpacingScale;
    strutstyle->forceStrutHeight = typographyStyle->lineStyleOnly;
    strutstyle->familiesSize = typographyStyle->lineStyleFontFamilies.size();
    if (strutstyle->familiesSize == 0) {
        strutstyle->families = nullptr;
        return strutstyle;
    }
    strutstyle->families = new char*[strutstyle->familiesSize];
    if (strutstyle->families == nullptr) {
        delete strutstyle;
        return nullptr;
    }
    for (size_t i = 0; i < strutstyle->familiesSize; i++) {
        int size = static_cast<int>(typographyStyle->lineStyleFontFamilies[i].size()) + 1;
        strutstyle->families[i] = new char[size];
        if (!strutstyle->families[i]) {
            for (size_t j = 0; j < i; j++) {
                delete[] strutstyle->families[j];
            }
            delete[] strutstyle->families;
            delete strutstyle;
            return nullptr;
        }
        if (strcpy_s(strutstyle->families[i], size, typographyStyle->lineStyleFontFamilies[i].c_str()) != 0) {
            for (size_t j = 0; j <= i; j++) {
                delete[] strutstyle->families[j];
            }
            delete[] strutstyle->families;
            delete strutstyle;
            return nullptr;
        }
    }
    return strutstyle;
}

bool Keels_Drawing_TypographyStyleStrutStyleEquals(Keels_Drawing_StrutStyle* from, Keels_Drawing_StrutStyle* to)
{
    if (from == nullptr || to == nullptr) {
        return false;
    }
    if (from->weight == to->weight && from->style == to->style && from->size == to->size &&
        from->heightScale == to->heightScale && from->heightOverride == to->heightOverride &&
        from->halfLeading == to->halfLeading && from->leading == to->leading &&
        from->forceStrutHeight == to->forceStrutHeight && from->familiesSize == to->familiesSize) {
        for (size_t i = 0; i < from->familiesSize; i++) {
            if (strcmp(from->families[i], to->families[i]) != 0) {
                return false;
            }
        }
        return true;
    }
    return false;
}

void Keels_Drawing_TypographyStyleSetHintsEnabled(Keels_Drawing_TypographyStyle* style, bool hintsEnabled)
{
    TypographyStyle* typographyStyle = ConvertToOriginalText<TypographyStyle>(style);
    if (typographyStyle == nullptr) {
        return;
    }
    typographyStyle->hintingIsOn = hintsEnabled;
}

Keels_Drawing_Font_Metrics* Keels_Drawing_TypographyGetLineFontMetrics(
    Keels_Drawing_Typography* typography, size_t lineNumber, size_t* fontMetricsSize)
{
    if (!typography || !fontMetricsSize || !lineNumber) {
        return nullptr;
    }

    auto txtSKTypograph = ConvertToOriginalText<Typography>(typography);
    std::vector<Drawing::FontMetrics> grabFontMetrics;
    if (!txtSKTypograph->GetLineFontMetrics(lineNumber, *fontMetricsSize, grabFontMetrics)) {
        return nullptr;
    }

    Keels_Drawing_Font_Metrics* fontMetrics = new Keels_Drawing_Font_Metrics[grabFontMetrics.size()];
    if (fontMetrics == nullptr || !grabFontMetrics.size()) {
        if (fontMetrics != nullptr) {
            delete[] fontMetrics;
        }
        return nullptr;
    }

    for (size_t further = 0; further < grabFontMetrics.size(); further++) {
        ConvertFontMetrics(grabFontMetrics[further], fontMetrics[further]);
    }
    return fontMetrics;
}

void Keels_Drawing_TypographyDestroyLineFontMetrics(Keels_Drawing_Font_Metrics* lineFontMetric)
{
    if (!lineFontMetric) {
        return;
    }
    delete[] lineFontMetric;
    lineFontMetric = nullptr;
}

static FontStyle GetFontStyle(Keels_Drawing_FontStyle style)
{
    FontStyle fontStyle;
    switch (style) {
        case KEELS_FONT_STYLE_NORMAL: {
            fontStyle = FontStyle::NORMAL;
            break;
        }
        case KEELS_FONT_STYLE_ITALIC:
        case KEELS_FONT_STYLE_OBLIQUE: {
            fontStyle = FontStyle::ITALIC;
            break;
        }
        default: {
            fontStyle = FontStyle::NORMAL;
        }
    }
    return fontStyle;
}

static FontWeight GetFontWeight(Keels_Drawing_FontWeight weight)
{
    FontWeight fontWeight;
    switch (weight) {
        case KEELS_FONT_WEIGHT_100: {
            fontWeight = FontWeight::W100;
            break;
        }
        case KEELS_FONT_WEIGHT_200: {
            fontWeight = FontWeight::W200;
            break;
        }
        case KEELS_FONT_WEIGHT_300: {
            fontWeight = FontWeight::W300;
            break;
        }
        case KEELS_FONT_WEIGHT_400: {
            fontWeight = FontWeight::W400;
            break;
        }
        case KEELS_FONT_WEIGHT_500: {
            fontWeight = FontWeight::W500;
            break;
        }
        case KEELS_FONT_WEIGHT_600: {
            fontWeight = FontWeight::W600;
            break;
        }
        case KEELS_FONT_WEIGHT_700: {
            fontWeight = FontWeight::W700;
            break;
        }
        case KEELS_FONT_WEIGHT_800: {
            fontWeight = FontWeight::W800;
            break;
        }
        case KEELS_FONT_WEIGHT_900: {
            fontWeight = FontWeight::W900;
            break;
        }
        default: {
            fontWeight = FontWeight::W400;
        }
    }
    return fontWeight;
}

static FontWidth GetFontWidth(Keels_Drawing_FontWidth width)
{
    FontWidth fontWidth;
    switch (width) {
        case KEELS_FONT_WIDTH_ULTRA_CONDENSED: {
            fontWidth = FontWidth::ULTRA_CONDENSED;
            break;
        }
        case KEELS_FONT_WIDTH_EXTRA_CONDENSED: {
            fontWidth = FontWidth::EXTRA_CONDENSED;
            break;
        }
        case KEELS_FONT_WIDTH_CONDENSED: {
            fontWidth = FontWidth::CONDENSED;
            break;
        }
        case KEELS_FONT_WIDTH_SEMI_CONDENSED: {
            fontWidth = FontWidth::SEMI_CONDENSED;
            break;
        }
        case KEELS_FONT_WIDTH_NORMAL: {
            fontWidth = FontWidth::NORMAL;
            break;
        }
        case KEELS_FONT_WIDTH_SEMI_EXPANDED: {
            fontWidth = FontWidth::SEMI_EXPANDED;
            break;
        }
        case KEELS_FONT_WIDTH_EXPANDED: {
            fontWidth = FontWidth::EXPANDED;
            break;
        }
        case KEELS_FONT_WIDTH_EXTRA_EXPANDED: {
            fontWidth = FontWidth::EXTRA_EXPANDED;
            break;
        }
        case KEELS_FONT_WIDTH_ULTRA_EXPANDED: {
            fontWidth = FontWidth::ULTRA_EXPANDED;
            break;
        }
        default: {
            fontWidth = FontWidth::NORMAL;
        }
    }
    return fontWidth;
}
KEELS_DRAWING_EXPORT void Keels_Drawing_SetTextStyleFontStyleStruct(
    Keels_Drawing_TextStyle* drawingTextStyle, Keels_Drawing_FontStyleStruct fontStyle)
{
    TextStyle* style = ConvertToOriginalText<TextStyle>(drawingTextStyle);
    if (style == nullptr) {
        return;
    }
    style->fontWeight = GetFontWeight(fontStyle.weight);
    style->fontWidth = GetFontWidth(fontStyle.width);
    style->fontStyle = GetFontStyle(fontStyle.slant);
}

Keels_Drawing_FontStyleStruct Keels_Drawing_TextStyleGetFontStyleStruct(Keels_Drawing_TextStyle* drawingTextStyle)
{
    Keels_Drawing_FontStyleStruct fontStyle;
    TextStyle* style = ConvertToOriginalText<TextStyle>(drawingTextStyle);
    if (style == nullptr) {
        fontStyle.weight = KEELS_FONT_WEIGHT_400;
        fontStyle.width = KEELS_FONT_WIDTH_NORMAL;
        fontStyle.slant = KEELS_FONT_STYLE_NORMAL;
        return fontStyle;
    }
    fontStyle.weight = static_cast<Keels_Drawing_FontWeight>(style->fontWeight);
    fontStyle.width = static_cast<Keels_Drawing_FontWidth>(style->fontWidth);
    fontStyle.slant = static_cast<Keels_Drawing_FontStyle>(style->fontStyle);
    return fontStyle;
}

void Keels_Drawing_SetTypographyStyleFontStyleStruct(
    Keels_Drawing_TypographyStyle* drawingStyle, Keels_Drawing_FontStyleStruct fontStyle)
{
    TypographyStyle* style = ConvertToOriginalText<TypographyStyle>(drawingStyle);
    if (style == nullptr) {
        return;
    }
    style->fontWeight = GetFontWeight(fontStyle.weight);
    style->fontWidth = GetFontWidth(fontStyle.width);
    style->fontStyle = GetFontStyle(fontStyle.slant);
}

Keels_Drawing_FontStyleStruct Keels_Drawing_TypographyStyleGetFontStyleStruct(
    Keels_Drawing_TypographyStyle* drawingStyle)
{
    Keels_Drawing_FontStyleStruct fontStyle;
    TypographyStyle* style = ConvertToOriginalText<TypographyStyle>(drawingStyle);
    if (style == nullptr) {
        fontStyle.weight = KEELS_FONT_WEIGHT_400;
        fontStyle.width = KEELS_FONT_WIDTH_NORMAL;
        fontStyle.slant = KEELS_FONT_STYLE_NORMAL;
        return fontStyle;
    }
    fontStyle.weight = static_cast<Keels_Drawing_FontWeight>(style->fontWeight);
    fontStyle.width = static_cast<Keels_Drawing_FontWidth>(style->fontWidth);
    fontStyle.slant = static_cast<Keels_Drawing_FontStyle>(style->fontStyle);
    return fontStyle;
}

void Keels_Drawing_TypographyDestroyTextBox(Keels_Drawing_TextBox* textBox)
{
    if (!textBox) {
        return;
    }

#ifndef USE_GRAPHIC_TEXT_GINE
    std::vector<TypographyProperties::TextBox>* textRectArr =
        ConvertToOriginalText<std::vector<TypographyProperties::TextBox>>(textBox);
#else
    std::vector<TextRect>* textRectArr = ConvertToOriginalText<std::vector<TextRect>>(textBox);
#endif

    if (!textRectArr) {
        return;
    }
    delete textRectArr;
    textRectArr = nullptr;
}

void Keels_Drawing_TextStyleAddFontVariation(Keels_Drawing_TextStyle* style, const char* axis, const float value)
{
    if (style == nullptr || axis == nullptr) {
        return;
    }
    TextStyle* convertStyle = ConvertToOriginalText<TextStyle>(style);
    if (convertStyle) {
        convertStyle->fontVariations.SetAxisValue(axis, value);
    }
}
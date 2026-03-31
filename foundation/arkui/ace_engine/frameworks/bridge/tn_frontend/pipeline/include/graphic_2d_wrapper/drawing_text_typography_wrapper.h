/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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

#ifndef TNFRONTEND_PIPELINEAPIWRAPPER_NATIVEDRAWINGWRAPPER_DRAWINGTEXTTYPOGRAPHYWRAPPER_H
#define TNFRONTEND_PIPELINEAPIWRAPPER_NATIVEDRAWINGWRAPPER_DRAWINGTEXTTYPOGRAPHYWRAPPER_H

#include "drawing_text_declaration_wrapper.h"

#ifndef USE_SELF_RENDERING_PIPELINE
#include <native_drawing/drawing_text_typography.h>
#else
#include "pipeline/internal/cjmp_graphic_2d/drawing_text_typography.h"
#endif

#ifndef USE_SELF_RENDERING_PIPELINE
#ifdef __cplusplus
extern "C" {
#endif

typedef OH_Drawing_EllipsisModal Keels_Drawing_EllipsisModal;
const Keels_Drawing_EllipsisModal KEELS_ELLIPSIS_MODAL_MIDDLE = ELLIPSIS_MODAL_MIDDLE;
const Keels_Drawing_EllipsisModal KEELS_ELLIPSIS_MODAL_TAIL = ELLIPSIS_MODAL_TAIL;

typedef OH_Drawing_TextDirection Keels_Drawing_TextDirection;
const Keels_Drawing_TextDirection KEELS_TEXT_DIRECTION_LTR = TEXT_DIRECTION_LTR;

typedef OH_Drawing_TextAlign Keels_Drawing_TextAlign;
const Keels_Drawing_TextAlign KEELS_TEXT_ALIGN_START = TEXT_ALIGN_START;
const Keels_Drawing_TextAlign KEELS_TEXT_ALIGN_END = TEXT_ALIGN_END;
const Keels_Drawing_TextAlign KEELS_TEXT_ALIGN_CENTER = TEXT_ALIGN_CENTER;
const Keels_Drawing_TextAlign KEELS_TEXT_ALIGN_RIGHT = TEXT_ALIGN_RIGHT;
const Keels_Drawing_TextAlign KEELS_TEXT_ALIGN_JUSTIFY = TEXT_ALIGN_JUSTIFY;
const Keels_Drawing_TextAlign KEELS_TEXT_ALIGN_LEFT = TEXT_ALIGN_LEFT;

typedef OH_Drawing_FontStyleStruct Keels_Drawing_FontStyleStruct;

typedef OH_Drawing_FontWeight Keels_Drawing_FontWeight;
const Keels_Drawing_FontWeight KEELS_FONT_WEIGHT_100 = FONT_WEIGHT_100;
const Keels_Drawing_FontWeight KEELS_FONT_WEIGHT_200 = FONT_WEIGHT_200;
const Keels_Drawing_FontWeight KEELS_FONT_WEIGHT_300 = FONT_WEIGHT_300;
const Keels_Drawing_FontWeight KEELS_FONT_WEIGHT_400 = FONT_WEIGHT_400;
const Keels_Drawing_FontWeight KEELS_FONT_WEIGHT_500 = FONT_WEIGHT_500;
const Keels_Drawing_FontWeight KEELS_FONT_WEIGHT_600 = FONT_WEIGHT_600;
const Keels_Drawing_FontWeight KEELS_FONT_WEIGHT_700 = FONT_WEIGHT_700;
const Keels_Drawing_FontWeight KEELS_FONT_WEIGHT_800 = FONT_WEIGHT_800;
const Keels_Drawing_FontWeight KEELS_FONT_WEIGHT_900 = FONT_WEIGHT_900;

typedef OH_Drawing_FontStyle Keels_Drawing_FontStyle;
const Keels_Drawing_FontStyle KEELS_FONT_STYLE_NORMAL = FONT_STYLE_NORMAL;
const Keels_Drawing_FontStyle KEELS_FONT_STYLE_ITALIC = FONT_STYLE_ITALIC;

typedef OH_Drawing_FontWidth Keels_Drawing_FontWidth;
const Keels_Drawing_FontWidth KEELS_FONT_WIDTH_NORMAL = FONT_WIDTH_NORMAL;

typedef OH_Drawing_TextDecoration Keels_Drawing_TextDecoration;
const Keels_Drawing_TextDecoration KEELS_TEXT_DECORATION_LINE_THROUGH = TEXT_DECORATION_LINE_THROUGH;
const Keels_Drawing_TextDecoration KEELS_TEXT_DECORATION_NONE = TEXT_DECORATION_NONE;
const Keels_Drawing_TextDecoration KEELS_TEXT_DECORATION_UNDERLINE = TEXT_DECORATION_UNDERLINE;
const Keels_Drawing_TextDecoration KEELS_TEXT_DECORATION_OVERLINE = TEXT_DECORATION_OVERLINE;

typedef OH_Drawing_TextDecorationStyle Keels_Drawing_TextDecorationStyle;
const Keels_Drawing_TextDecorationStyle KEELS_TEXT_DECORATION_STYLE_SOLID = TEXT_DECORATION_STYLE_SOLID;
const Keels_Drawing_TextDecorationStyle KEELS_TEXT_DECORATION_STYLE_DOUBLE = TEXT_DECORATION_STYLE_DOUBLE;
const Keels_Drawing_TextDecorationStyle KEELS_TEXT_DECORATION_STYLE_DOTTED = TEXT_DECORATION_STYLE_DOTTED;
const Keels_Drawing_TextDecorationStyle KEELS_TEXT_DECORATION_STYLE_DASHED = TEXT_DECORATION_STYLE_DASHED;
const Keels_Drawing_TextDecorationStyle KEELS_TEXT_DECORATION_STYLE_WAVY = TEXT_DECORATION_STYLE_WAVY;

typedef OH_Drawing_TextBaseline Keels_Drawing_TextBaseline;
const Keels_Drawing_TextBaseline KEELS_TEXT_BASELINE_ALPHABETIC = TEXT_BASELINE_ALPHABETIC;

typedef OH_Drawing_PlaceholderSpan Keels_Drawing_PlaceholderSpan;

typedef OH_Drawing_TextBox Keels_Drawing_TextBox;

typedef OH_Drawing_PlaceholderVerticalAlignment Keels_Drawing_PlaceholderVerticalAlignment;
const Keels_Drawing_PlaceholderVerticalAlignment KEELS_ALIGNMENT_OFFSET_AT_BASELINE = ALIGNMENT_OFFSET_AT_BASELINE;
const Keels_Drawing_PlaceholderVerticalAlignment KEELS_ALIGNMENT_CENTER_OF_ROW_BOX = ALIGNMENT_CENTER_OF_ROW_BOX;
const Keels_Drawing_PlaceholderVerticalAlignment KEELS_ALIGNMENT_BOTTOM_OF_ROW_BOX = ALIGNMENT_BOTTOM_OF_ROW_BOX;
const Keels_Drawing_PlaceholderVerticalAlignment KEELS_ALIGNMENT_TOP_OF_ROW_BOX = ALIGNMENT_TOP_OF_ROW_BOX;

typedef OH_Drawing_LineMetrics Keels_Drawing_LineMetrics;

static inline Keels_Drawing_LineMetrics* Keels_Drawing_TypographyGetLineMetrics(Keels_Drawing_Typography* typography)
{
    return OH_Drawing_TypographyGetLineMetrics(typography);
}

static inline Keels_Drawing_TypographyStyle* Keels_Drawing_CreateTypographyStyle(void)
{
    return OH_Drawing_CreateTypographyStyle();
}

static inline void Keels_Drawing_DestroyTypographyStyle(Keels_Drawing_TypographyStyle* style)
{
    OH_Drawing_DestroyTypographyStyle(style);
}

static inline void Keels_Drawing_SetTypographyTextSplitRatio(Keels_Drawing_TypographyStyle* style, float textSplitRatio)
{
    OH_Drawing_SetTypographyTextSplitRatio(style, textSplitRatio);
}

static inline void Keels_Drawing_SetTypographyTextWordBreakType(Keels_Drawing_TypographyStyle* style, int wordBreakType)
{
    OH_Drawing_SetTypographyTextWordBreakType(style, wordBreakType);
}

static inline void Keels_Drawing_SetTypographyTextMaxLines(Keels_Drawing_TypographyStyle* style, int lineNumber)
{
    OH_Drawing_SetTypographyTextMaxLines(style, lineNumber);
}

static inline void Keels_Drawing_SetTypographyTextEllipsis(Keels_Drawing_TypographyStyle* style, const char* ellipsis)
{
    OH_Drawing_SetTypographyTextEllipsis(style, ellipsis);
}

static inline void Keels_Drawing_SetTypographyTextEllipsisModal(Keels_Drawing_TypographyStyle* style, int ellipsisModal)
{
    OH_Drawing_SetTypographyTextEllipsisModal(style, ellipsisModal);
}

static inline void Keels_Drawing_SetTypographyTextDirection(Keels_Drawing_TypographyStyle* style, int direction)
{
    OH_Drawing_SetTypographyTextDirection(style, direction);
}

static inline void Keels_Drawing_SetTypographyTextAlign(Keels_Drawing_TypographyStyle* style, int align)
{
    OH_Drawing_SetTypographyTextAlign(style, align);
}

static inline void Keels_Drawing_DestroyTypography(Keels_Drawing_Typography* typography)
{
    OH_Drawing_DestroyTypography(typography);
}

static inline void Keels_Drawing_TypographyLayout(Keels_Drawing_Typography* typography, double maxWidth)
{
    OH_Drawing_TypographyLayout(typography, maxWidth);
}

static inline double Keels_Drawing_TypographyGetHeight(Keels_Drawing_Typography* typography)
{
    return OH_Drawing_TypographyGetHeight(typography);
}

static inline double Keels_Drawing_TypographyGetLongestLineWithIndent(Keels_Drawing_Typography* typography)
{
    return OH_Drawing_TypographyGetLongestLineWithIndent(typography);
}

static inline size_t Keels_Drawing_TypographyGetLineCount(Keels_Drawing_Typography* typography)
{
    return OH_Drawing_TypographyGetLineCount(typography);
}

static inline Keels_Drawing_TextStyle* Keels_Drawing_CreateTextStyle(void)
{
    return OH_Drawing_CreateTextStyle();
}

static inline void Keels_Drawing_DestroyTextStyle(Keels_Drawing_TextStyle* style)
{
    OH_Drawing_DestroyTextStyle(style);
}

static inline void Keels_Drawing_SetTextStyleFontSize(Keels_Drawing_TextStyle* style, double fontSize)
{
    OH_Drawing_SetTextStyleFontSize(style, fontSize);
}

static inline void Keels_Drawing_SetTextStyleFontStyleStruct(
    Keels_Drawing_TextStyle* drawingTextStyle, Keels_Drawing_FontStyleStruct fontStyle)
{
    OH_Drawing_SetTextStyleFontStyleStruct(drawingTextStyle, fontStyle);
}

static inline void Keels_Drawing_SetTextStyleFontFamilies(
    Keels_Drawing_TextStyle* style, int fontFamiliesNumber, const char* fontFamilies[])
{
    OH_Drawing_SetTextStyleFontFamilies(style, fontFamiliesNumber, fontFamilies);
}

static inline void Keels_Drawing_SetTextStyleDecoration(Keels_Drawing_TextStyle* style, int decoration)
{
    OH_Drawing_SetTextStyleDecoration(style, decoration);
}

static inline void Keels_Drawing_SetTextStyleFontHeight(Keels_Drawing_TextStyle* style, double fontHeight)
{
    OH_Drawing_SetTextStyleFontHeight(style, fontHeight);
}

static inline void Keels_Drawing_SetTextStyleHalfLeading(Keels_Drawing_TextStyle* style, bool halfLeading)
{
    OH_Drawing_SetTextStyleHalfLeading(style, halfLeading);
}

static inline void Keels_Drawing_SetTextStyleColor(Keels_Drawing_TextStyle* style, uint32_t color)
{
    OH_Drawing_SetTextStyleColor(style, color);
}

static inline Keels_Drawing_TextBox* Keels_Drawing_TypographyGetRectsForPlaceholders(
    Keels_Drawing_Typography* typography)
{
    return OH_Drawing_TypographyGetRectsForPlaceholders(typography);
}

static inline size_t Keels_Drawing_GetSizeOfTextBox(Keels_Drawing_TextBox* textBox)
{
    return OH_Drawing_GetSizeOfTextBox(textBox);
}

static inline float Keels_Drawing_GetLeftFromTextBox(Keels_Drawing_TextBox* textbox, int index)
{
    return OH_Drawing_GetLeftFromTextBox(textbox, index);
}

static inline float Keels_Drawing_GetTopFromTextBox(Keels_Drawing_TextBox* textbox, int index)
{
    return OH_Drawing_GetTopFromTextBox(textbox, index);
}

static inline void Keels_Drawing_TypographyDestroyTextBox(Keels_Drawing_TextBox* textBox)
{
    OH_Drawing_TypographyDestroyTextBox(textBox);
}

static inline void Keels_Drawing_SetTypographyTextStyle(
    Keels_Drawing_TypographyStyle* handler, Keels_Drawing_TextStyle* style)
{
    OH_Drawing_SetTypographyTextStyle(handler, style);
}

static inline void Keels_Drawing_SetTextStyleDecorationStyle(Keels_Drawing_TextStyle* style, int decorationStyle)
{
    OH_Drawing_SetTextStyleDecorationStyle(style, decorationStyle);
}

static inline void Keels_Drawing_SetTextStyleDecorationColor(Keels_Drawing_TextStyle* style, uint32_t color)
{
    OH_Drawing_SetTextStyleDecorationColor(style, color);
}

static inline void Keels_Drawing_SetTextStyleDecorationThicknessScale(
    Keels_Drawing_TextStyle* style, double decorationThicknessScale)
{
    OH_Drawing_SetTextStyleDecorationThicknessScale(style, decorationThicknessScale);
}
#ifdef __cplusplus
};
#endif
#endif

#endif // TNFRONTEND_PIPELINEAPIWRAPPER_NATIVEDRAWINGWRAPPER_DRAWINGTEXTTYPOGRAPHYWRAPPER_H

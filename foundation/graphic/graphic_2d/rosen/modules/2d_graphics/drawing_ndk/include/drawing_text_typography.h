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

#ifndef KEELS_C_INCLUDE_DRAWING_TEXT_TYPOGRAPHY_H
#define KEELS_C_INCLUDE_DRAWING_TEXT_TYPOGRAPHY_H

/**
 * @addtogroup Drawing
 * @{
 *
 * @brief Provides the 2D drawing capability.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 *
 * @since 8
 * @version 1.0
 */

/**
 * @file drawing_text_typography.h
 *
 * @brief Declares functions related to <b>typography</b> in the drawing module.
 *
 * @since 8
 * @version 1.0
 */

#include "cstddef"
#include "drawing_canvas.h"
#include "drawing_color.h"
#include "drawing_font.h"
#include "drawing_text_declaration.h"
#include "drawing_types.h"
#include "stdint.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Enumerates text directions.
 */
enum Keels_Drawing_TextDirection {
    /** Right to left (RTL) */
    KEELS_TEXT_DIRECTION_RTL,
    /** Left to right (LTR) */
    KEELS_TEXT_DIRECTION_LTR,
};

/**
 * @brief Enumerates text alignment modes.
 */
enum Keels_Drawing_TextAlign {
    /** Left-aligned */
    KEELS_TEXT_ALIGN_LEFT,
    /** Right-aligned */
    KEELS_TEXT_ALIGN_RIGHT,
    /** Center-aligned */
    KEELS_TEXT_ALIGN_CENTER,
    /**
     * Justified, which means that each line (except the last line) is stretched so that every line has equal width,
     * and the left and right margins are straight.
     */
    KEELS_TEXT_ALIGN_JUSTIFY,
    /**
     * <b>KEELS_TEXT_ALIGN_START</b> achieves the same effect as <b>KEELS_TEXT_ALIGN_LEFT</b>
     * when <b>Keels_Drawing_TextDirection</b> is <b>KEELS_TEXT_DIRECTION_LTR</b>;
     * it achieves the same effect as <b>KEELS_TEXT_ALIGN_RIGHT</b>
     * when <b>Keels_Drawing_TextDirection</b> is <b>KEELS_TEXT_DIRECTION_RTL</b>.
     */
    KEELS_TEXT_ALIGN_START,
    /**
     * <b>KEELS_TEXT_ALIGN_END</b> achieves the same effect as <b>KEELS_TEXT_ALIGN_RIGHT</b>
     * when <b>Keels_Drawing_TextDirection</b> is <b>KEELS_TEXT_DIRECTION_LTR</b>;
     * it achieves the same effect as <b>KEELS_TEXT_ALIGN_LEFT</b>
     * when <b>Keels_Drawing_TextDirection</b> is <b>KEELS_TEXT_DIRECTION_RTL</b>.
     */
    KEELS_TEXT_ALIGN_END,
};

/**
 * @brief Enumerates font weights.
 */
enum Keels_Drawing_FontWeight {
    /** Thin */
    KEELS_FONT_WEIGHT_100,
    /** Extra-light */
    KEELS_FONT_WEIGHT_200,
    /** Light */
    KEELS_FONT_WEIGHT_300,
    /** Normal/Regular */
    KEELS_FONT_WEIGHT_400,
    /** Medium*/
    KEELS_FONT_WEIGHT_500,
    /** Semi-bold */
    KEELS_FONT_WEIGHT_600,
    /** Bold */
    KEELS_FONT_WEIGHT_700,
    /** Extra-bold */
    KEELS_FONT_WEIGHT_800,
    /** Black */
    KEELS_FONT_WEIGHT_900,
};

/**
 * @brief Enumerates text baselines.
 */
enum Keels_Drawing_TextBaseline {
    /** Alphabetic, where the letters in alphabets like English sit on. */
    KEELS_TEXT_BASELINE_ALPHABETIC,
    /** Ideographic. The baseline is at the bottom of the text area. */
    KEELS_TEXT_BASELINE_IDEOGRAPHIC,
};

/**
 * @brief Enumerates text decorations.
 */
enum Keels_Drawing_TextDecoration {
    /** No decoration. */
    KEELS_TEXT_DECORATION_NONE = 0x0,
    /** A underline is used for decoration. */
    KEELS_TEXT_DECORATION_UNDERLINE = 0x1,
    /** An overline is used for decoration. */
    KEELS_TEXT_DECORATION_OVERLINE = 0x2,
    /** A strikethrough is used for decoration. */
    KEELS_TEXT_DECORATION_LINE_THROUGH = 0x4,
};

/**
 * @brief Enumerates font styles.
 */
enum Keels_Drawing_FontStyle {
    /** Normal style */
    KEELS_FONT_STYLE_NORMAL,
    /** Italic style */
    KEELS_FONT_STYLE_ITALIC,
    /** Oblique style */
    KEELS_FONT_STYLE_OBLIQUE,
};

/**
 * @brief Enumerates placeholder vertical alignment.
 *
 * @since 11
 * @version 1.0
 */
typedef enum {
    /** Offset At Baseline */
    KEELS_ALIGNMENT_OFFSET_AT_BASELINE,
    /** Above Baseline */
    KEELS_ALIGNMENT_ABOVE_BASELINE,
    /** Below Baseline */
    KEELS_ALIGNMENT_BELOW_BASELINE,
    /** Top of Row Box */
    KEELS_ALIGNMENT_TOP_OF_ROW_BOX,
    /** Bottom of Row Box */
    KEELS_ALIGNMENT_BOTTOM_OF_ROW_BOX,
    /** Center of Row Box */
    KEELS_ALIGNMENT_CENTER_OF_ROW_BOX,
} Keels_Drawing_PlaceholderVerticalAlignment;

/**
 * @brief Defines the placeholder span.
 *
 * @since 11
 * @version 1.0
 */
typedef struct {
    /** width of placeholder */
    double width;
    /** height of placeholder */
    double height;
    /** alignment of placeholder */
    Keels_Drawing_PlaceholderVerticalAlignment alignment;
    /** baseline of placeholder */
    Keels_Drawing_TextBaseline baseline;
    /** baselineoffset of placeholder */
    double baselineOffset;
} Keels_Drawing_PlaceholderSpan;

/**
 * @brief Describes the font information.
 *
 * @since 12
 * @version 1.0
 */
typedef struct Keels_Drawing_FontDescriptor {
    /** The file path of System font */
    char* path;
    /** A name that uniquely identifies the font */
    char* postScriptName;
    /** The name of System font */
    char* fullName;
    /** The family of System font */
    char* fontFamily;
    /** The subfont family of the system font */
    char* fontSubfamily;
    /** The weight of System font */
    int weight;
    /** The width of System font */
    int width;
    /** Whether the system font is tilted */
    int italic;
    /** Whether the system font is compact */
    bool monoSpace;
    /** whether symbolic fonts are supported */
    bool symbolic;
} Keels_Drawing_FontDescriptor;

/**
 * @brief The metrics of line.
 *
 * @since 12
 * @version 1.0
 */
typedef struct Keels_Drawing_LineMetrics {
    /** Text ascender height */
    double ascender;
    /** Tex descender height */
    double descender;
    /** The height of a capital letter */
    double capHeight;
    /** The height of a lowercase letter */
    double xHeight;
    /** Text width */
    double width;
    /** Line height */
    double height;
    /**
     * The distance from the left end of the text to the left end of the container,
     * aligned to 0, is the width of the container minus the width of the line of text
     */
    double x;
    /**
     * The height from the top of the text to the top of the container, the first line is 0,
     * and the second line is the height of the first line
     */
    double y;
    /** Start Index */
    size_t startIndex;
    /** End Index */
    size_t endIndex;
    /** The metrics information of the first character */
    Keels_Drawing_Font_Metrics firstCharMetrics;
} Keels_Drawing_LineMetrics;

/**
 * @brief Fallback font information.
 *
 * @since 12
 * @version 1.0
 */
typedef struct Keels_Drawing_FontFallbackInfo {
    /** The type of language supported by the font set. The language format is bcp47 */
    char* language;
    /** Font family name */
    char* familyName;
} Keels_Drawing_FontFallbackInfo;

/**
 * @brief Fallback font group.
 *
 * @since 12
 * @version 1.0
 */
typedef struct Keels_Drawing_FontFallbackGroup {
    /**
     * The name of the font set corresponding to the fallback font set. If the value is null,
     * all fonts can be set using the fallback font set list.
     */
    char* groupName;
    /** Fallback font Info Size */
    size_t fallbackInfoSize;
    /** A list of font sets for fallback fonts */
    Keels_Drawing_FontFallbackInfo* fallbackInfoSet;
} Keels_Drawing_FontFallbackGroup;

/**
 * @brief Font weight mapping information.
 *
 * @since 12
 * @version 1.0
 */
typedef struct Keels_Drawing_FontAdjustInfo {
    /** The font's original weight value */
    int weight;
    /** The font weight displayed in the application */
    int to;
} Keels_Drawing_FontAdjustInfo;

/**
 * @brief Alias font information.
 *
 * @since 12
 * @version 1.0
 */
typedef struct Keels_Drawing_FontAliasInfo {
    /** Font family name */
    char* familyName;
    /**
     * Font weight value. When the weight value is greater than 0,
     * the font set contains only fonts with the specified weight.
     * When the weight value is equal to 0, the font set contains all fonts.
     */
    int weight;
} Keels_Drawing_FontAliasInfo;

/**
 * @brief General font set information supported by the system.
 *
 * @since 12
 * @version 1.0
 */
typedef struct Keels_Drawing_FontGenericInfo {
    /** Font family name */
    char* familyName;
    /** The size of alias font lists */
    size_t aliasInfoSize;
    /** The size of font weight mapping information lists */
    size_t adjustInfoSize;
    /** List of alias fonts */
    Keels_Drawing_FontAliasInfo* aliasInfoSet;
    /** Font weight mapping information lists */
    Keels_Drawing_FontAdjustInfo* adjustInfoSet;
} Keels_Drawing_FontGenericInfo;

/**
 * @brief System font configuration information.
 *
 * @since 12
 * @version 1.0
 */
typedef struct Keels_Drawing_FontConfigInfo {
    /** Count of system font file paths */
    size_t fontDirSize;
    /** List size of generic font sets */
    size_t fontGenericInfoSize;
    /** Count of fallback font set lists */
    size_t fallbackGroupSize;
    /** List of system font file paths */
    char** fontDirSet;
    /** List of generic font sets */
    Keels_Drawing_FontGenericInfo* fontGenericInfoSet;
    /** List of fallback font sets */
    Keels_Drawing_FontFallbackGroup* fallbackGroupSet;
} Keels_Drawing_FontConfigInfo;

/**
 * @brief Enumerates text decoration style.
 *
 * @since 11
 * @version 1.0
 */
typedef enum {
    /** Solid style */
    KEELS_TEXT_DECORATION_STYLE_SOLID,
    /** Double style */
    KEELS_TEXT_DECORATION_STYLE_DOUBLE,
    /** Dotted style */
    KEELS_TEXT_DECORATION_STYLE_DOTTED,
    /** Dashed style */
    KEELS_TEXT_DECORATION_STYLE_DASHED,
    /** Wavy style */
    KEELS_TEXT_DECORATION_STYLE_WAVY,
} Keels_Drawing_TextDecorationStyle;

/**
 * @brief Enumerates ellipsis modal.
 *
 * @since 11
 * @version 1.0
 */
typedef enum {
    /** Head modal */
    KEELS_ELLIPSIS_MODAL_HEAD = 0,
    /** Middle modal */
    KEELS_ELLIPSIS_MODAL_MIDDLE = 1,
    /** Tail modal */
    KEELS_ELLIPSIS_MODAL_TAIL = 2,
} Keels_Drawing_EllipsisModal;

/**
 * @brief Enumerates break strategy.
 *
 * @since 11
 * @version 1.0
 */
typedef enum {
    /** Greedy strategy */
    KEELS_BREAK_STRATEGY_GREEDY = 0,
    /** Quality strategy */
    KEELS_BREAK_STRATEGY_HIGH_QUALITY = 1,
    /** Balanced strategy */
    KEELS_BREAK_STRATEGY_BALANCED = 2,
} Keels_Drawing_BreakStrategy;

/**
 * @brief Enumerates word break type.
 *
 * @since 11
 * @version 1.0
 */
typedef enum {
    /** Normal type */
    KEELS_WORD_BREAK_TYPE_NORMAL = 0,
    /** Break All type */
    KEELS_WORD_BREAK_TYPE_BREAK_ALL = 1,
    /** Break Word type */
    KEELS_WORD_BREAK_TYPE_BREAK_WORD = 2,
} Keels_Drawing_WordBreakType;

/**
 * @brief Enumerates rect height style.
 *
 * @since 11
 * @version 1.0
 */
typedef enum {
    /** Tight style */
    KEELS_RECT_HEIGHT_STYLE_TIGHT,
    /** Max style */
    KEELS_RECT_HEIGHT_STYLE_MAX,
    /** Includelinespacemiddle style */
    KEELS_RECT_HEIGHT_STYLE_INCLUDELINESPACEMIDDLE,
    /** Includelinespacetop style */
    KEELS_RECT_HEIGHT_STYLE_INCLUDELINESPACETOP,
    /** Includelinespacebottom style */
    KEELS_RECT_HEIGHT_STYLE_INCLUDELINESPACEBOTTOM,
    /** Struct style */
    KEELS_RECT_HEIGHT_STYLE_STRUCT,
} Keels_Drawing_RectHeightStyle;

/**
 * @brief Enumerates rect Width style.
 *
 * @since 11
 * @version 1.0
 */
typedef enum {
    /** Tight style */
    KEELS_RECT_WIDTH_STYLE_TIGHT,
    /** Max style */
    KEELS_RECT_WIDTH_STYLE_MAX,
} Keels_Drawing_RectWidthStyle;

/**
 * @brief Gets system font configuration information list result enum.
 *
 * @since 12
 * @version 1.0
 */
enum Keels_Drawing_FontConfigInfoErrorCode {
    /** The list of system font configuration information was successfully obtained */
    KEELS_SUCCESS_FONT_CONFIG_INFO = 0,
    /** Unknown error */
    KEELS_ERROR_FONT_CONFIG_INFO_UNKNOWN = 1,
    /** Parse system config file error */
    KEELS_ERROR_FONT_CONFIG_INFO_PARSE_FILE = 2,
    /** Alloc memory error */
    KEELS_ERROR_FONT_CONFIG_INFO_ALLOC_MEMORY = 3,
    /** Copy string data error */
    KEELS_ERROR_FONT_CONFIG_INFO_COPY_STRING_DATA = 4,
};

/**
 * @brief Defines StrutStyle info struct.
 *
 * @since 12
 * @version 1.0
 */
typedef struct {
    /** The font weight to use when calculating the strut */
    Keels_Drawing_FontWeight weight;
    /** The font style to use when calculating the strut */
    Keels_Drawing_FontStyle style;
    /** The size of the ascent plus descent in logical pixels */
    double size;
    /** The minimum height of the strut, as a multiple of fontSize */
    double heightScale;
    /** Whether the height is override */
    bool heightOverride;
    /** Whether the halfleading is enable */
    bool halfLeading;
    /** The additional leading to apply to the strut as a multiple of Size */
    double leading;
    /** Whether the strut height should be forced */
    bool forceStrutHeight;
    /** The size of font families */
    size_t familiesSize;
    /** The families of the font to use when calculating the strut */
    char** families;
} Keels_Drawing_StrutStyle;

/**
 * @brief Defines the fontfeature.
 *
 * @since 12
 * @version 1.0
 */
typedef struct {
    /** key of fontfeature */
    char* tag;
    /** value of fontfeature */
    int value;
} Keels_Drawing_FontFeature;

/**
 * @brief Enumerates of heightmode of text.
 *
 * @since 12
 * @version 1.0
 */
enum Keels_Drawing_TextHeightBehavior {
    /** both ascend of first row and last row style */
    KEELS_TEXT_HEIGHT_ALL = 0x0,
    /** forbidding ascend of first row style*/
    KEELS_TEXT_HEIGHT_DISABLE_FIRST_ASCENT = 0x1,
    /** forbidding ascend of last row style */
    KEELS_TEXT_HEIGHT_DISABLE_LAST_ASCENT = 0x2,
    /** neither ascend of first row nor last row style */
    KEELS_TEXT_HEIGHT_DISABLE_ALL = 0x1 | 0x2,
};

/**
 * @brief Enumerates font width.
 *
 * @since 12
 * @version 1.0
 */
enum Keels_Drawing_FontWidth {
    /* Ultra condensed font width */
    KEELS_FONT_WIDTH_ULTRA_CONDENSED = 1,
    /* Extra condensed font width */
    KEELS_FONT_WIDTH_EXTRA_CONDENSED = 2,
    /* condensed font width */
    KEELS_FONT_WIDTH_CONDENSED = 3,
    /* Semi condensed font width */
    KEELS_FONT_WIDTH_SEMI_CONDENSED = 4,
    /* Normal font width */
    KEELS_FONT_WIDTH_NORMAL = 5,
    /* Semi expanded font width */
    KEELS_FONT_WIDTH_SEMI_EXPANDED = 6,
    /* Expanded font width */
    KEELS_FONT_WIDTH_EXPANDED = 7,
    /* Extra expanded font width */
    KEELS_FONT_WIDTH_EXTRA_EXPANDED = 8,
    /* Ultra expanded font width */
    KEELS_FONT_WIDTH_ULTRA_EXPANDED = 9,
};

/**
 * @brief Defines the font style struct.
 *
 * @since 12
 * @version 1.0
 */
typedef struct Keels_Drawing_FontStyleStruct {
    /** Font weight */
    Keels_Drawing_FontWeight weight;
    /** Font width */
    Keels_Drawing_FontWidth width;
    /** Font slant */
    Keels_Drawing_FontStyle slant;
} Keels_Drawing_FontStyleStruct;

/**
 * @brief Enumerates text style type.
 *
 * @since 12
 * @version 1.0
 */
enum Keels_Drawing_TextStyleType {
    /** None style */
    KEELS_TEXT_STYLE_NONE,
    /** All attributes style */
    KEELS_TEXT_STYLE_ALL_ATTRIBUTES,
    /** Font style */
    KEELS_TEXT_STYLE_FONT,
    /** Foreground style */
    KEELS_TEXT_STYLE_FOREGROUND,
    /** Background style */
    KEELS_TEXT_STYLE_BACKGROUND,
    /** Shadow style */
    KEELS_TEXT_STYLE_SHADOW,
    /** Decorations style */
    KEELS_TEXT_STYLE_DECORATIONS,
    /** Letter spacing style */
    KEELS_TEXT_STYLE_LETTER_SPACING,
    /** Word spacing style */
    KEELS_TEXT_STYLE_WORD_SPACING
};

/**
 * @brief Creates an <b>Keels_Drawing_TypographyStyle</b> object.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @return Returns the pointer to the <b>Keels_Drawing_TypographyStyle</b> object created.
 * @since 8
 * @version 1.0
 */
KEELS_EXPORT Keels_Drawing_TypographyStyle* Keels_Drawing_CreateTypographyStyle(void);

/**
 * @brief Releases the memory occupied by an <b>Keels_Drawing_TypographyStyle</b> object.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TypographyStyle Indicates the pointer to an <b>Keels_Drawing_TypographyStyle</b> object.
 * @since 8
 * @version 1.0
 */
KEELS_EXPORT void Keels_Drawing_DestroyTypographyStyle(Keels_Drawing_TypographyStyle*);

/**
 * @brief Sets the text direction.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TypographyStyle Indicates the pointer to an <b>Keels_Drawing_TypographyStyle</b> object.
 * @param int Indicates the text direction to set. For details, see the enum <b>Keels_Drawing_TextDirection</b>.
 * @since 8
 * @version 1.0
 */
void Keels_Drawing_SetTypographyTextDirection(Keels_Drawing_TypographyStyle*, int /* Keels_Drawing_TextDirection */);

/**
 * @brief Sets the text alignment mode.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TypographyStyle Indicates the pointer to an <b>Keels_Drawing_TypographyStyle</b> object.
 * @param int Indicates the text alignment mode to set. For details, see the enum <b>Keels_Drawing_TextAlign</b>.
 * @since 8
 * @version 1.0
 */
void Keels_Drawing_SetTypographyTextAlign(Keels_Drawing_TypographyStyle*, int /* Keels_Drawing_TextAlign */);

/**
 * @brief Sets the maximum number of lines in a text file.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TypographyStyle Indicates the pointer to an <b>Keels_Drawing_TypographyStyle</b> object.
 * @param int Indicates the maximum number of lines to set.
 * @since 8
 * @version 1.0
 */
void Keels_Drawing_SetTypographyTextMaxLines(Keels_Drawing_TypographyStyle*, int /* maxLines */);

/**
 * @brief Creates an <b>Keels_Drawing_TextStyle</b> object.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @return Returns the pointer to the <b>Keels_Drawing_TextStyle</b> object created.
 * @since 8
 * @version 1.0
 */
KEELS_EXPORT Keels_Drawing_TextStyle* Keels_Drawing_CreateTextStyle(void);

/**
 * @brief Releases the memory occupied by an <b>Keels_Drawing_TextStyle</b> object.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextStyle Indicates the pointer to an <b>Keels_Drawing_TextStyle</b> object.
 * @since 8
 * @version 1.0
 */
KEELS_EXPORT void Keels_Drawing_DestroyTextStyle(Keels_Drawing_TextStyle*);

/**
 * @brief Sets the text color.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextStyle Indicates the pointer to an <b>Keels_Drawing_TextStyle</b> object.
 * @param uint32_t Indicates the color to set.
 * @since 8
 * @version 1.0
 */
void Keels_Drawing_SetTextStyleColor(Keels_Drawing_TextStyle*, uint32_t /* color */);

/**
 * @brief Sets the font size.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextStyle Indicates the pointer to an <b>Keels_Drawing_TextStyle</b> object.
 * @param double Indicates the font size to set.
 * @since 8
 * @version 1.0
 */
KEELS_EXPORT void Keels_Drawing_SetTextStyleFontSize(Keels_Drawing_TextStyle*, double /* fontSize */);

/**
 * @brief Sets the font weight.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextStyle Indicates the pointer to an <b>Keels_Drawing_TextStyle</b> object.
 * @param int Indicates the font weight to set. For details, see the enum <b>Keels_Drawing_FontWeight</b>.
 * @since 8
 * @version 1.0
 */
KEELS_EXPORT void Keels_Drawing_SetTextStyleFontWeight(Keels_Drawing_TextStyle*, int /* Keels_Drawing_FontWeight */);

/**
 * @brief Sets the text baseline.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextStyle Indicates the pointer to an <b>Keels_Drawing_TextStyle</b> object.
 * @param int Indicates the text baseline to set. For details, see the enum <b>Keels_Drawing_TextBaseline</b>.
 * @since 8
 * @version 1.0
 */
void Keels_Drawing_SetTextStyleBaseLine(Keels_Drawing_TextStyle*, int /* Keels_Drawing_TextBaseline */);

/**
 * @brief Sets the text decoration.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextStyle Indicates the pointer to an <b>Keels_Drawing_TextStyle</b> object.
 * @param int Indicates the text decoration to set. For details, see the enum <b>Keels_Drawing_TextDecoration</b>.
 * @since 8
 * @version 1.0
 */
void Keels_Drawing_SetTextStyleDecoration(Keels_Drawing_TextStyle*, int /* Keels_Drawing_TextDecoration */);

/**
 * @brief Sets the color for the text decoration.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextStyle Indicates the pointer to an <b>Keels_Drawing_TextStyle</b> object.
 * @param uint32_t Indicates the color to set.
 * @since 8
 * @version 1.0
 */
void Keels_Drawing_SetTextStyleDecorationColor(Keels_Drawing_TextStyle*, uint32_t /* color */);

/**
 * @brief Sets the font height.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextStyle Indicates the pointer to an <b>Keels_Drawing_TextStyle</b> object.
 * @param double Indicates the font height to set.
 * @since 8
 * @version 1.0
 */
void Keels_Drawing_SetTextStyleFontHeight(Keels_Drawing_TextStyle*, double /* fontHeight */);

/**
 * @brief Sets the font families.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextStyle Indicates the pointer to an <b>Keels_Drawing_TextStyle</b> object.
 * @param int Indicates the number of font families to set.
 * @param char Indicates the pointer to the font families to set.
 * @since 8
 * @version 1.0
 */
KEELS_EXPORT void Keels_Drawing_SetTextStyleFontFamilies(
    Keels_Drawing_TextStyle*, int /* fontFamiliesNumber */, const char* fontFamilies[]);

/**
 * @brief Sets the font style.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextStyle Indicates the pointer to an <b>Keels_Drawing_TextStyle</b> object.
 * @param int Indicates the font style to set. For details, see the enum <b>Keels_Drawing_FontStyle</b>.
 * @since 8
 * @version 1.0
 */
void Keels_Drawing_SetTextStyleFontStyle(Keels_Drawing_TextStyle*, int /* Keels_Drawing_FontStyle */);

/**
 * @brief Sets the locale.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextStyle Indicates the pointer to an <b>Keels_Drawing_TextStyle</b> object.
 * @param char Indicates the pointer to the locale to set.
 * @since 8
 * @version 1.0
 */
void Keels_Drawing_SetTextStyleLocale(Keels_Drawing_TextStyle*, const char*);

/**
 * @brief Sets the foreground brush style.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextStyle Indicates the pointer to an <b>Keels_Drawing_TextStyle</b> object.
 * @param Keels_Drawing_Brush Indicates the pointer to an <b>Keels_Drawing_Brush</b> object.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_SetTextStyleForegroundBrush(Keels_Drawing_TextStyle*, Keels_Drawing_Brush*);

/**
 * @brief Gets the foreground brush style.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextStyle Indicates the pointer to an <b>Keels_Drawing_TextStyle</b> object.
 * @param Keels_Drawing_Brush Indicates the pointer to an <b>Keels_Drawing_Brush</b> object.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_TextStyleGetForegroundBrush(Keels_Drawing_TextStyle*, Keels_Drawing_Brush*);

/**
 * @brief Sets the foreground pen style.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextStyle Indicates the pointer to an <b>Keels_Drawing_TextStyle</b> object.
 * @param Keels_Drawing_Pen Indicates the pointer to an <b>Keels_Drawing_Pen</b> object.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_SetTextStyleForegroundPen(Keels_Drawing_TextStyle*, Keels_Drawing_Pen*);

/**
 * @brief Gets the foreground pen style.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextStyle Indicates the pointer to an <b>Keels_Drawing_TextStyle</b> object.
 * @param Keels_Drawing_Pen Indicates the pointer to an <b>Keels_Drawing_Pen</b> object.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_TextStyleGetForegroundPen(Keels_Drawing_TextStyle*, Keels_Drawing_Pen*);

/**
 * @brief Sets the background brush style.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextStyle Indicates the pointer to an <b>Keels_Drawing_TextStyle</b> object.
 * @param Keels_Drawing_Brush Indicates the pointer to an <b>Keels_Drawing_Brush</b> object.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_SetTextStyleBackgroundBrush(Keels_Drawing_TextStyle*, Keels_Drawing_Brush*);

/**
 * @brief Gets the background brush style.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextStyle Indicates the pointer to an <b>Keels_Drawing_TextStyle</b> object.
 * @param Keels_Drawing_Brush Indicates the pointer to an <b>Keels_Drawing_Brush</b> object.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_TextStyleGetBackgroundBrush(Keels_Drawing_TextStyle*, Keels_Drawing_Brush*);

/**
 * @brief Sets the background pen style.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextStyle Indicates the pointer to an <b>Keels_Drawing_TextStyle</b> object.
 * @param Keels_Drawing_Pen Indicates the pointer to an <b>Keels_Drawing_Pen</b> object.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_SetTextStyleBackgroundPen(Keels_Drawing_TextStyle*, Keels_Drawing_Pen*);

/**
 * @brief Gets the background pen style.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextStyle Indicates the pointer to an <b>Keels_Drawing_TextStyle</b> object.
 * @param Keels_Drawing_Pen Indicates the pointer to an <b>Keels_Drawing_Pen</b> object.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_TextStyleGetBackgroundPen(Keels_Drawing_TextStyle*, Keels_Drawing_Pen*);

/**
 * @brief Creates a pointer to an <b>Keels_Drawing_TypographyCreate</b> object.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TypographyStyle Indicates the pointer to an <b>Keels_Drawing_TypographyStyle</b> object.
 * @param Keels_Drawing_FontCollection Indicates the pointer to an <b>Keels_Drawing_FontCollection</b> object.
 * @return Returns the pointer to the <b>Keels_Drawing_TypographyCreate</b> object created.
 * @since 8
 * @version 1.0
 */
KEELS_EXPORT Keels_Drawing_TypographyCreate* Keels_Drawing_CreateTypographyHandler(
    Keels_Drawing_TypographyStyle*, Keels_Drawing_FontCollection*);

/**
 * @brief Releases the memory occupied by an <b>Keels_Drawing_TypographyCreate</b> object.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TypographyCreate Indicates the pointer to an <b>Keels_Drawing_TypographyCreate</b> object.
 * @since 8
 * @version 1.0
 */
KEELS_EXPORT void Keels_Drawing_DestroyTypographyHandler(Keels_Drawing_TypographyCreate*);

/**
 * @brief Sets the text style.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TypographyCreate Indicates the pointer to an <b>Keels_Drawing_TypographyCreate</b> object.
 * @param Keels_Drawing_TextStyle Indicates the pointer to an <b>Keels_Drawing_TextStyle</b> object.
 * @since 8
 * @version 1.0
 */
KEELS_EXPORT void Keels_Drawing_TypographyHandlerPushTextStyle(Keels_Drawing_TypographyCreate*, Keels_Drawing_TextStyle*);

/**
 * @brief Sets the text content.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TypographyCreate Indicates the pointer to an <b>Keels_Drawing_TypographyCreate</b> object.
 * @param char Indicates the pointer to the text content to set.
 * @since 8
 * @version 1.0
 */
KEELS_EXPORT void Keels_Drawing_TypographyHandlerAddText(Keels_Drawing_TypographyCreate*, const char*);

/**
 * @brief Removes the topmost style in the stack, leaving the remaining styles in effect.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TypographyCreate Indicates the pointer to an <b>Keels_Drawing_TypographyCreate</b> object.
 * @since 8
 * @version 1.0
 */
KEELS_EXPORT void Keels_Drawing_TypographyHandlerPopTextStyle(Keels_Drawing_TypographyCreate*);

/**
 * @brief Creates an <b>Keels_Drawing_Typography</b> object.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TypographyCreate Indicates the pointer to an <b>Keels_Drawing_TypographyCreate</b> object.
 * @return Returns the pointer to the <b>Keels_Drawing_Typography</b> object created.
 * @since 8
 * @version 1.0
 */
KEELS_EXPORT Keels_Drawing_Typography* Keels_Drawing_CreateTypography(Keels_Drawing_TypographyCreate*);

/**
 * @brief Releases the memory occupied by an <b>Keels_Drawing_Typography</b> object.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Typography Indicates the pointer to an <b>Keels_Drawing_Typography</b> object.
 * @since 8
 * @version 1.0
 */
void Keels_Drawing_DestroyTypography(Keels_Drawing_Typography*);

/**
 * @brief Lays out the typography.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Typography Indicates the pointer to an <b>Keels_Drawing_Typography</b> object.
 * @param double Indicates the maximum text width to set.
 * @since 8
 * @version 1.0
 */
KEELS_EXPORT void Keels_Drawing_TypographyLayout(Keels_Drawing_Typography*, double /* maxWidth */);

/**
 * @brief Paints text on the canvas.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Typography Indicates the pointer to an <b>Keels_Drawing_Typography</b> object.
 * @param Keels_Drawing_Canvas Indicates the pointer to an <b>Keels_Drawing_Canvas</b> object.
 * @param double Indicates the x coordinate.
 * @param double Indicates the y coordinate.
 * @since 8
 * @version 1.0
 */
KEELS_EXPORT void Keels_Drawing_TypographyPaint(
    Keels_Drawing_Typography*, Keels_Drawing_Canvas*, double /* potisionX */, double /* potisionY */);

/**
 * @brief Paints path text on the canvas.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Typography Indicates the pointer to an <b>Keels_Drawing_Typography</b> object.
 * @param Keels_Drawing_Canvas Indicates the pointer to an <b>Keels_Drawing_Canvas</b> object.
 * @param Keels_Drawing_Path Indicates path information.
 * @param double Indicates the distance along the path to add to the text's starting position.
 * @param double Indicates the distance above(-) or below(+) the path to position the text.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_TypographyPaintOnPath(
    Keels_Drawing_Typography*, Keels_Drawing_Canvas*, Keels_Drawing_Path*, double /* hOffset */, double /* vOffset */);

/**
 * @brief Gets the max width.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Typography Indicates the pointer to an <b>Keels_Drawing_Typography</b> object.
 * @return Returns the max width.
 * @since 9
 * @version 1.1
 */
double Keels_Drawing_TypographyGetMaxWidth(Keels_Drawing_Typography*);

/**
 * @brief Gets the height.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Typography Indicates the pointer to an <b>Keels_Drawing_Typography</b> object.
 * @return Returns the height.
 * @since 9
 * @version 1.1
 */
double Keels_Drawing_TypographyGetHeight(Keels_Drawing_Typography*);

/**
 * @brief Gets the longest line.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Typography Indicates the pointer to an <b>Keels_Drawing_Typography</b> object.
 * @return Returns the length of the longest line.
 * @since 9
 * @version 1.1
 */
double Keels_Drawing_TypographyGetLongestLine(Keels_Drawing_Typography*);

/**
 * @brief Obtains the width of the longest line with indent. You are advised to
 * round up the return value in actual use. When the text content is empty, the
 * minimum float value, that is, 0.0, is returned.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param typography Pointer to an <b>Keels_Drawing_Typography</b> object, which is obtained by
 * {@link Keels_Drawing_CreateTypography}.
 * @return Returns the width of the longest line with indent.
 * @since 13
 * @version 1.1
 */
double Keels_Drawing_TypographyGetLongestLineWithIndent(Keels_Drawing_Typography* typography);

/**
 * @brief Gets the min intrinsic width.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Typography Indicates the pointer to an <b>Keels_Drawing_Typography</b> object.
 * @return Returns the min intrinsic width.
 * @since 9
 * @version 1.1
 */
double Keels_Drawing_TypographyGetMinIntrinsicWidth(Keels_Drawing_Typography*);

/**
 * @brief Gets the max intrinsic width.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Typography Indicates the pointer to an <b>Keels_Drawing_Typography</b> object.
 * @return Returns the max intrinsic width.
 * @since 9
 * @version 1.1
 */
double Keels_Drawing_TypographyGetMaxIntrinsicWidth(Keels_Drawing_Typography*);

/**
 * @brief Gets the alphabetic baseline.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Typography Indicates the pointer to an <b>Keels_Drawing_Typography</b> object.
 * @return Returns the alphabetic baseline.
 * @since 9
 * @version 1.1
 */
double Keels_Drawing_TypographyGetAlphabeticBaseline(Keels_Drawing_Typography*);

/**
 * @brief Gets the ideographic baseline.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Typography Indicates the pointer to an <b>Keels_Drawing_Typography</b> object.
 * @return Returns the ideographic baseline.
 * @since 9
 * @version 1.1
 */
double Keels_Drawing_TypographyGetIdeographicBaseline(Keels_Drawing_Typography*);

/**
 * @brief Sets the placeholder.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TypographyCreate Indicates the pointer to an <b>Keels_Drawing_TypographyCreate</b> object.
 * @param Keels_Drawing_PlaceholderSpan Indicates the pointer to an <b>Keels_Drawing_PlaceholderSpan</b> object.
 * @since 11
 * @version 1.0
 */
KEELS_EXPORT void Keels_Drawing_TypographyHandlerAddPlaceholder(Keels_Drawing_TypographyCreate*, Keels_Drawing_PlaceholderSpan*);

/**
 * @brief Gets the exceed maxLines.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Typography Indicates the pointer to an <b>Keels_Drawing_Typography</b> object.
 * @return Returns the exceed maxLines.
 * @since 11
 * @version 1.0
 */
bool Keels_Drawing_TypographyDidExceedMaxLines(Keels_Drawing_Typography*);

/**
 * @brief Gets the rects for range.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Typography Indicates the pointer to an <b>Keels_Drawing_Typography</b> object.
 * @param size_t Indicates the start of range to set.
 * @param size_t Indicates the end of range to set.
 * @param Keels_Drawing_RectHeightStyle Indicates the height style to set.
 * For details, see the enum <b>Keels_Drawing_RectHeightStyle</b>.
 * @param Keels_Drawing_RectWidthStyle Indicates the width style to set.
 * For details, see the enum <b>Keels_Drawing_RectWidthStyle</b>.
 * @return Returns the rects for range.
 * @since 11
 * @version 1.0
 */
KEELS_EXPORT Keels_Drawing_TextBox* Keels_Drawing_TypographyGetRectsForRange(
    Keels_Drawing_Typography*, size_t, size_t, Keels_Drawing_RectHeightStyle, Keels_Drawing_RectWidthStyle);

/**
 * @brief Gets the rects for placeholders.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Typography Indicates the pointer to an <b>Keels_Drawing_Typography</b> object.
 * @return Returns the rects for placeholders.
 * @since 11
 * @version 1.0
 */
Keels_Drawing_TextBox* Keels_Drawing_TypographyGetRectsForPlaceholders(Keels_Drawing_Typography*);

/**
 * @brief Gets left from textbox.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextBox Indicates the pointer to an <b>Keels_Drawing_TextBox</b> object.
 * @param int Indicates the index of textbox.
 * @return Returns left from textbox.
 * @since 11
 * @version 1.0
 */
float Keels_Drawing_GetLeftFromTextBox(Keels_Drawing_TextBox*, int);

/**
 * @brief Gets right from textbox.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextBox Indicates the pointer to an <b>Keels_Drawing_TextBox</b> object.
 * @param int Indicates the index of textbox.
 * @return Returns right from textbox.
 * @since 11
 * @version 1.0
 */
KEELS_EXPORT float Keels_Drawing_GetRightFromTextBox(Keels_Drawing_TextBox*, int);

/**
 * @brief Gets top from textbox.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextBox Indicates the pointer to an <b>Keels_Drawing_TextBox</b> object.
 * @param int Indicates the index of textbox.
 * @return Returns top from textbox.
 * @since 11
 * @version 1.0
 */
float Keels_Drawing_GetTopFromTextBox(Keels_Drawing_TextBox*, int);

/**
 * @brief Gets bottom from textbox.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextBox Indicates the pointer to an <b>Keels_Drawing_TextBox</b> object.
 * @param int Indicates the index of textbox.
 * @return Returns bottom from textbox.
 * @since 11
 * @version 1.0
 */
KEELS_EXPORT float Keels_Drawing_GetBottomFromTextBox(Keels_Drawing_TextBox*, int);

/**
 * @brief Gets direction from textbox.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextBox Indicates the pointer to an <b>Keels_Drawing_TextBox</b> object.
 * @param int Indicates the index of textbox.
 * @return Returns direction from textbox.
 * @since 11
 * @version 1.0
 */
int Keels_Drawing_GetTextDirectionFromTextBox(Keels_Drawing_TextBox*, int);

/**
 * @brief Gets size of textbox.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextBox Indicates the pointer to an <b>Keels_Drawing_TextBox</b> object.
 * @return Returns size of textbox.
 * @since 11
 * @version 1.0
 */
size_t Keels_Drawing_GetSizeOfTextBox(Keels_Drawing_TextBox*);

/**
 * @brief Gets the glyphposition at coordinate.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Typography Indicates the pointer to an <b>Keels_Drawing_Typography</b> object.
 * @param double Indicates the positionX of typography to set.
 * @param double Indicates the positionY of typography to set.
 * @return Returns the glyphposition at coordinate.
 * @since 11
 * @version 1.0
 */
Keels_Drawing_PositionAndAffinity* Keels_Drawing_TypographyGetGlyphPositionAtCoordinate(
    Keels_Drawing_Typography*, double, double);

/**
 * @brief Gets the glyphposition at coordinate with cluster.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Typography Indicates the pointer to an <b>Keels_Drawing_Typography</b> object.
 * @param double Indicates the positionX of typography to set.
 * @param double Indicates the positionY of typography to set.
 * @return Returns the glyphposition at coordinate with cluster.
 * @since 11
 * @version 1.0
 */
Keels_Drawing_PositionAndAffinity* Keels_Drawing_TypographyGetGlyphPositionAtCoordinateWithCluster(
    Keels_Drawing_Typography*, double, double);

/**
 * @brief Gets position from positionandaffinity.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_PositionAndAffinity Indicates the pointer to an <b>Keels_Drawing_PositionAndAffinity</b> object.
 * @return Returns position from positionandaffinity.
 * @since 11
 * @version 1.0
 */
size_t Keels_Drawing_GetPositionFromPositionAndAffinity(Keels_Drawing_PositionAndAffinity*);

/**
 * @brief Gets affinity from positionandaffinity.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_PositionAndAffinity Indicates the pointer to an <b>Keels_Drawing_PositionAndAffinity</b> object.
 * @return Returns affinity from positionandaffinity.
 * @since 11
 * @version 1.0
 */
int Keels_Drawing_GetAffinityFromPositionAndAffinity(Keels_Drawing_PositionAndAffinity*);

/**
 * @brief Gets the word boundary.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Typography Indicates the pointer to an <b>Keels_Drawing_Typography</b> object.
 * @param size_t Indicates the size of text to set.
 * @return Returns the word boundary.
 * @since 11
 * @version 1.0
 */
Keels_Drawing_Range* Keels_Drawing_TypographyGetWordBoundary(Keels_Drawing_Typography*, size_t);

/**
 * @brief Gets start from range.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Range Indicates the pointer to an <b>Keels_Drawing_Range</b> object.
 * @return Returns start from range.
 * @since 11
 * @version 1.0
 */
size_t Keels_Drawing_GetStartFromRange(Keels_Drawing_Range*);

/**
 * @brief Gets end from range.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Range Indicates the pointer to an <b>Keels_Drawing_Range</b> object.
 * @return Returns end from range.
 * @since 11
 * @version 1.0
 */
size_t Keels_Drawing_GetEndFromRange(Keels_Drawing_Range*);

/**
 * @brief Gets the line count.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Typography Indicates the pointer to an <b>Keels_Drawing_Typography</b> object.
 * @return Returns the line count.
 * @since 11
 * @version 1.0
 */
size_t Keels_Drawing_TypographyGetLineCount(Keels_Drawing_Typography*);

/**
 * @brief Sets the decoration style.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextStyle Indicates the pointer to an <b>Keels_Drawing_TextStyle</b> object.
 * @param int Indicates the text decoration style to set.
 * For details, see the enum <b>Keels_Drawing_TextDecorationStyle</b>.
 * @since 11
 * @version 1.0
 */
void Keels_Drawing_SetTextStyleDecorationStyle(Keels_Drawing_TextStyle*, int);

/**
 * @brief Sets the decoration thickness scale.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextStyle Indicates the pointer to an <b>Keels_Drawing_TextStyle</b> object.
 * @param double Indicates the thickness scale of text decoration to set.
 * @since 11
 * @version 1.0
 */
void Keels_Drawing_SetTextStyleDecorationThicknessScale(Keels_Drawing_TextStyle*, double);

/**
 * @brief Sets the letter spacing.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextStyle Indicates the pointer to an <b>Keels_Drawing_TextStyle</b> object.
 * @param double Indicates the letter space to set.
 * @since 11
 * @version 1.0
 */
void Keels_Drawing_SetTextStyleLetterSpacing(Keels_Drawing_TextStyle*, double);

/**
 * @brief Sets the word spacing.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextStyle Indicates the pointer to an <b>Keels_Drawing_TextStyle</b> object.
 * @param double Indicates the word space to set.
 * @since 11
 * @version 1.0
 */
void Keels_Drawing_SetTextStyleWordSpacing(Keels_Drawing_TextStyle*, double);

/**
 * @brief Sets the half leading.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextStyle Indicates the pointer to an <b>Keels_Drawing_TextStyle</b> object.
 * @param bool Indicates the half leading to set.
 * @since 11
 * @version 1.0
 */
KEELS_EXPORT void Keels_Drawing_SetTextStyleHalfLeading(Keels_Drawing_TextStyle*, bool);

/**
 * @brief Sets the ellipsis.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextStyle Indicates the pointer to an <b>Keels_Drawing_TextStyle</b> object.
 * @param char* Indicates the pointer to ellipsis style.
 * @since 11
 * @version 1.0
 */
void Keels_Drawing_SetTextStyleEllipsis(Keels_Drawing_TextStyle*, const char*);

/**
 * @brief Sets the ellipsis modal.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextStyle Indicates the pointer to an <b>Keels_Drawing_TextStyle</b> object.
 * @param int Indicates the ellipsis model to set. For details, see the enum <b>Keels_Drawing_EllipsisModal</b>.
 * @since 11
 * @version 1.0
 */
void Keels_Drawing_SetTextStyleEllipsisModal(Keels_Drawing_TextStyle*, int);

/**
 * @brief Sets the break strategy.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TypographyStyle Indicates the pointer to an <b>Keels_Drawing_TypographyStyle</b> object.
 * @param int Indicates the break strategy to set. For details, see the enum <b>Keels_Drawing_BreakStrategy</b>.
 * @since 11
 * @version 1.0
 */
void Keels_Drawing_SetTypographyTextBreakStrategy(Keels_Drawing_TypographyStyle*, int);

/**
 * @brief Sets the word break type.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TypographyStyle Indicates the pointer to an <b>Keels_Drawing_TypographyStyle</b> object.
 * @param int Indicates the word break type to set. For details, see the enum <b>Keels_Drawing_WordBreakType</b>.
 * @since 11
 * @version 1.0
 */
void Keels_Drawing_SetTypographyTextWordBreakType(Keels_Drawing_TypographyStyle*, int);

/**
 * @brief Sets the ellipsis modal.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TypographyStyle Indicates the pointer to an <b>Keels_Drawing_TypographyStyle</b> object.
 * @param int Indicates the ellipsis modal to set. For details, see the enum <b>Keels_Drawing_EllipsisModal</b>.
 * @since 11
 * @version 1.0
 */
void Keels_Drawing_SetTypographyTextEllipsisModal(Keels_Drawing_TypographyStyle*, int);

/**
 * @brief get line height.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Typography Indicates the pointer to an <b>Keels_Drawing_Typography</b> object.
 * @param int Indicates the line number.
 * @return Returns line height.
 * @since 11
 * @version 1.0
 */
double Keels_Drawing_TypographyGetLineHeight(Keels_Drawing_Typography*, int);

/**
 * @brief get line width.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Typography Indicates the pointer to an <b>Keels_Drawing_Typography</b> object.
 * @param int Indicates the line number.
 * @return Returns line width.
 * @since 11
 * @version 1.0
 */
double Keels_Drawing_TypographyGetLineWidth(Keels_Drawing_Typography*, int);

/**
 * @brief get line text range.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Typography Indicates the pointer to an <b>Keels_Drawing_Typography</b> object.
 * @param int Indicates the line number.
 * @param bool Indicates whether spaces are contained.
 * @return Returns line text range.
 * @since 12
 * @version 1.0
 */
Keels_Drawing_Range* Keels_Drawing_TypographyGetLineTextRange(Keels_Drawing_Typography*, int, bool);

/**
 * @brief Gets the position of the specified line or the first text of the specified line
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Typography Indicates the pointer to an <b>Keels_Drawing_Typography</b> object.
 * @param int Line number
 * @param bool True is the information for the whole line, and false is the information to get the first character
 * @param bool Whether the text width contains whitespace
 * @param Keels_Drawing_LineMetrics Indicates the pointer to an <b>Keels_Drawing_LineMetrics</b> object.
 * @return return whether the information was successfully fetched.
 * @since 12
 * @version 1.0
 */
bool Keels_Drawing_TypographyGetLineInfo(Keels_Drawing_Typography*, int, bool, bool, Keels_Drawing_LineMetrics*);

/**
 * @brief Creates an <b>Keels_Drawing_FontDescriptor</b> object.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @return Returns the pointer to the font descriptor object <b>Keels_Drawing_FontDescriptor</b> created.
 * @since 12
 * @version 1.0
 */
Keels_Drawing_FontDescriptor* Keels_Drawing_CreateFontDescriptor(void);

/**
 * @brief Releases the memory occupied by an <b>Keels_Drawing_FontDescriptor</b> object.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_FontDescriptor the pointer to the font descriptor object <b>Keels_Drawing_FontDescriptor</b>.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_DestroyFontDescriptor(Keels_Drawing_FontDescriptor*);

/**
 * @brief Creates an <b>Keels_Drawing_FontParser</b> object.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @return Returns the pointer to the font parser object <b>Keels_Drawing_FontParser</b>.
 * @since 12
 * @version 1.0
 */
Keels_Drawing_FontParser* Keels_Drawing_CreateFontParser(void);

/**
 * @brief Releases the memory occupied by an <b>Keels_Drawing_FontParser</b> object.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_FontParser Indicates the pointer to the font parser object <b>Keels_Drawing_FontParser</b>.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_DestroyFontParser(Keels_Drawing_FontParser*);

/**
 * @brief Gets a list of system font names.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_FontParser Indicates the pointer to the font parser object <b>Keels_Drawing_FontParser</b>.
 * @param size_t Returns the number of obtained system font names.
 * @return Returns a list of obtained system fonts.
 * @since 12
 * @version 1.0
 */
char** Keels_Drawing_FontParserGetSystemFontList(Keels_Drawing_FontParser*, size_t*);

/**
 * @brief Releases the memory occupied by a list of system font names.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param char** Indicates the pointer to a list of system font names.
 * @param size_t The number of obtained system font names.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_DestroySystemFontList(char**, size_t);

/**
 * @brief Gets information about the system font by font name.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_FontParser Indicates the pointer to the font parser object <b>Keels_Drawing_FontParser</b>.
 * @param char** font name.
 * @return Returns system fonts information.
 * @since 12
 * @version 1.0
 */
Keels_Drawing_FontDescriptor* Keels_Drawing_FontParserGetFontByName(Keels_Drawing_FontParser*, const char*);

/**
 * @brief Get line metrics information.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Typography Indicates the pointer to a typography object <b>Keels_Drawing_Typography</b>.
 * @return Indicates the pointer to a line metrics object <b>Keels_Drawing_LineMetrics</b>.
 * @since 12
 * @version 1.0
 */
Keels_Drawing_LineMetrics* Keels_Drawing_TypographyGetLineMetrics(Keels_Drawing_Typography*);

/**
 * @brief Get the number of lines.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_LineMetrics Indicates the pointer to a line metrics object <b>Keels_Drawing_LineMetrics</b>.
 * @return Returns the number of lines.
 * @since 12
 * @version 1.0
 */
size_t Keels_Drawing_LineMetricsGetSize(Keels_Drawing_LineMetrics*);

/**
 * @brief Releases the memory occupied by line metrics.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_LineMetrics Indicates the pointer to a line metrics object <b>Keels_Drawing_LineMetrics</b>.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_DestroyLineMetrics(Keels_Drawing_LineMetrics*);

/**
 * @brief Gets the specified line by line number.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Typography Indicates the pointer to a typography object <b>Keels_Drawing_Typography</b>.
 * @param int Line number.
 * @param Keels_Drawing_LineMetrics Indicates the pointer to a line metrics object <b>Keels_Drawing_LineMetrics</b>.
 * @return Whether the line metrics was obtained.
 * @since 12
 * @version 1.0
 */
bool Keels_Drawing_TypographyGetLineMetricsAt(Keels_Drawing_Typography*, int, Keels_Drawing_LineMetrics*);

/**
 * @brief Gets element with index in vector of Indents.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Typography Indicates the pointer to an <b>Keels_Drawing_Typography</b> object.
 * @param int Indicates the index to set.
 * @return float Indicates the element with the index in vector of Indents.
 * @since 12
 * @version 1.0
 */
float Keels_Drawing_TypographyGetIndentsWithIndex(Keels_Drawing_Typography*, int);

/**
 * @brief Set indents of the typography.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Typography Indicates the pointer to an <b>Keels_Drawing_Typography</b> object.
 * @param float Indicates the pointer to the indents to set.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_TypographySetIndents(Keels_Drawing_Typography*, int, const float indents[]);

/**
 * @brief Creates an <b>Keels_Drawing_TextShadow</b> object.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @return Returns the pointer to the <b>Keels_Drawing_TextShadow</b> object created.
 * @since 12
 * @version 1.0
 */
Keels_Drawing_TextShadow* Keels_Drawing_CreateTextShadow(void);

/**
 * @brief Releases the memory occupied by an <b>Keels_Drawing_TextShadow</b> object.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextShadow Indicates the pointer to an <b>Keels_Drawing_TextShadow</b> object.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_DestroyTextShadow(Keels_Drawing_TextShadow*);

/**
 * @brief Gets the size of vector of TextShadow in TextStyle.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextStyle Indicates the pointer to an <b>Keels_Drawing_TextStyle</b> object.
 * @return Returns the size of vector.
 * @since 12
 * @version 1.0
 */
int Keels_Drawing_TextStyleGetShadowCount(Keels_Drawing_TextStyle*);

/**
 * @brief Gets the vector of TextShadow in TextStyle.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextStyle Indicates the pointer to an <b>Keels_Drawing_TextStyle</b> object.
 * @return Returns the pointer to vector of <b>Keels_Drawing_TextShadow</b> objects.
 * @since 12
 * @version 1.0
 */
Keels_Drawing_TextShadow* Keels_Drawing_TextStyleGetShadows(Keels_Drawing_TextStyle*);

/**
 * @brief Adds element in vector of TextShadow in TextStyle.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextStyle Indicates the pointer to an <b>Keels_Drawing_TextStyle</b> object.
 * @param Keels_Drawing_TextShadow Indicates the pointer to an <b>Keels_Drawing_TextShadow</b> object.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_TextStyleAddShadow(Keels_Drawing_TextStyle*, Keels_Drawing_TextShadow*);

/**
 * @brief Clears elements in vector of TextShadow in TextStyle.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextStyle Indicates the pointer to an <b>Keels_Drawing_TextStyle</b> object.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_TextStyleClearShadows(Keels_Drawing_TextStyle*);

/**
 * @brief Gets element in vector of TextShadow with index.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextStyle Indicates the pointer to an <b>Keels_Drawing_TextStyle</b> object.
 * @param int Indicates the index to set.
 * @return Returns the pointer to element with the index in vector of <b>Keels_Drawing_TextShadow</b> objects.
 * @since 12
 * @version 1.0
 */
Keels_Drawing_TextShadow* Keels_Drawing_TextStyleGetShadowWithIndex(Keels_Drawing_TextStyle*, int);

/**
 * @brief Releases the memory occupied by  vector with <b>Keels_Drawing_TextShadow</b> objects.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextShadow Indicates the pointer to an <b>Keels_Drawing_TextShadow</b> object.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_DestroyTextShadows(Keels_Drawing_TextShadow*);

/**
 * @brief Sets the font weight of text typography.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TypographyStyle Indicates the pointer to an <b>Keels_Drawing_TypographyStyle</b> object.
 * @param int Indicates the font weight of text typography to set.
 * For details, see the enum <b>Keels_Drawing_FontWeight</b>.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_SetTypographyTextFontWeight(Keels_Drawing_TypographyStyle*, int);

/**
 * @brief Sets the font style of text typography.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TypographyStyle Indicates the pointer to an <b>Keels_Drawing_TypographyStyle</b> object.
 * @param int Indicates the font style of text typography to set. For details, see the enum
 * <b>Keels_Drawing_FontStyle</b>.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_SetTypographyTextFontStyle(Keels_Drawing_TypographyStyle*, int);

/**
 * @brief Sets the font family of text typography.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TypographyStyle Indicates the pointer to an <b>Keels_Drawing_TypographyStyle</b> object.
 * @param char Indicates the pointer to the font family of text typography to set.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_SetTypographyTextFontFamily(Keels_Drawing_TypographyStyle*, const char*);

/**
 * @brief Sets the font size of text typography.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TypographyStyle Indicates the pointer to an <b>Keels_Drawing_TypographyStyle</b> object.
 * @param double Indicates the font size of text typography to set.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_SetTypographyTextFontSize(Keels_Drawing_TypographyStyle*, double);

/**
 * @brief Sets the font height of text typography.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TypographyStyle Indicates the pointer to an <b>Keels_Drawing_TypographyStyle</b> object.
 * @param double Indicates the font height of text typography to set.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_SetTypographyTextFontHeight(Keels_Drawing_TypographyStyle*, double /* fontHeight */);

/**
 * @brief Sets the half leading of text typography.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TypographyStyle Indicates the pointer to an <b>Keels_Drawing_TypographyStyle</b> object.
 * @param bool Indicates the half leading of text typography to set.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_SetTypographyTextHalfLeading(Keels_Drawing_TypographyStyle*, bool);

/**
 * @brief Sets whether to enable line style for text typography.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TypographyStyle Indicates the pointer to an <b>Keels_Drawing_TypographyStyle</b> object.
 * @param bool Indicates whether the line style for text typography is used.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_SetTypographyTextUseLineStyle(Keels_Drawing_TypographyStyle*, bool);

/**
 * @brief Sets the font weight of line style for text typography.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TypographyStyle Indicates the pointer to an <b>Keels_Drawing_TypographyStyle</b> object.
 * @param int Indicates the font weight of line style for text typography to set.
 * For details, see the enum <b>Keels_Drawing_FontWeight</b>.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_SetTypographyTextLineStyleFontWeight(Keels_Drawing_TypographyStyle*, int);

/**
 * @brief Sets the font style of line style for text typography.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TypographyStyle Indicates the pointer to an <b>Keels_Drawing_TypographyStyle</b> object.
 * @param int Indicates the font style of line style for text typography to set.
 * For details, see the enum <b>Keels_Drawing_FontStyle</b>.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_SetTypographyTextLineStyleFontStyle(Keels_Drawing_TypographyStyle*, int);

/**
 * @brief Sets the font families of line style for text typography.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TypographyStyle Indicates the pointer to an <b>Keels_Drawing_TypographyStyle</b> object.
 * @param int Indicates the number of font families to set.
 * @param char Indicates the pointer to the font families of line style for text typography to set.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_SetTypographyTextLineStyleFontFamilies(
    Keels_Drawing_TypographyStyle*, int /* fontFamiliesNumber */, const char* fontFamilies[]);

/**
 * @brief Sets the font size of line style for text typography.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TypographyStyle Indicates the pointer to an <b>Keels_Drawing_TypographyStyle</b> object.
 * @param double Indicates the font size of line style for text typography to set.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_SetTypographyTextLineStyleFontSize(Keels_Drawing_TypographyStyle*, double);

/**
 * @brief Sets the font height of line style for text typography.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TypographyStyle Indicates the pointer to an <b>Keels_Drawing_TypographyStyle</b> object.
 * @param double Indicates the font height of line style for text typography to set.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_SetTypographyTextLineStyleFontHeight(Keels_Drawing_TypographyStyle*, double /* fontHeight */);

/**
 * @brief Sets the half leading of line style for text typography.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TypographyStyle Indicates the pointer to an <b>Keels_Drawing_TypographyStyle</b> object.
 * @param bool Indicates the half leading of line for text typography to set.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_SetTypographyTextLineStyleHalfLeading(Keels_Drawing_TypographyStyle*, bool);

/**
 * @brief Sets the spacing scale of line style for text typography.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TypographyStyle Indicates the pointer to an <b>Keels_Drawing_TypographyStyle</b> object.
 * @param double Indicates the space scale of line for text typography to set.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_SetTypographyTextLineStyleSpacingScale(Keels_Drawing_TypographyStyle*, double);

/**
 * @brief Sets whether only line style is enabled for text typography.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TypographyStyle Indicates the pointer to an <b>Keels_Drawing_TypographyStyle</b> object.
 * @param bool Indicates the line style for text typography to set only.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_SetTypographyTextLineStyleOnly(Keels_Drawing_TypographyStyle*, bool);

/**
 * @brief get line fontmetrics.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Typography Indicates the pointer to a typography object {@link Keels_Drawing_Typography}.
 * @param Keels_Drawing_TextStyle Indicates the pointer to a text style object {@link Keels_Drawing_TextStyle}.
 * @param Keels_Drawing_Font_Metrics Indicates the pointer to a font metrics object {@link Keels_Drawing_Font_Metrics}.
 * @return Whether the font metrics was obtained.
 * @since 12
 * @version 1.0
 */
bool Keels_Drawing_TextStyleGetFontMetrics(
    Keels_Drawing_Typography*, Keels_Drawing_TextStyle*, Keels_Drawing_Font_Metrics*);

/**
 * @brief get line fontmetrics.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TypographyStyle Indicates the pointer to an <b>Keels_Drawing_TypographyStyle</b> object.
 * @param Keels_Drawing_TextStyle Indicates the pointer to a text style object {@link Keels_Drawing_TextStyle}.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_SetTypographyTextStyle(Keels_Drawing_TypographyStyle*, Keels_Drawing_TextStyle*);

/**
 * @brief set line text range.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Typography Indicates the pointer to an <b>Keels_Drawing_Typography</b> object.
 * @param char Indicates the line textellipsis.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_SetTypographyTextEllipsis(Keels_Drawing_TypographyStyle*, const char*);

/**
 * @brief Sets the locale of lines in a text file.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TypographyStyle Indicates the pointer to an <b>Keels_Drawing_TypographyStyle</b> object.
 * @param char Indicates the pointer to the locale to set.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_SetTypographyTextLocale(Keels_Drawing_TypographyStyle*, const char*);

/**
 * @brief Sets the textSplitRatio of lines in a text file.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TypographyStyle Indicates the pointer to an <b>Keels_Drawing_TypographyStyle</b> object.
 * @param float Indicates the textSplitRatio of lines to set..
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_SetTypographyTextSplitRatio(Keels_Drawing_TypographyStyle*, float);

/**
 * @brief Gets the TextStyle of lines in a text file.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TypographyStyle Indicates the pointer to an <b>Keels_Drawing_TypographyStyle</b> object.
 * @since 12
 * @version 1.0
 */
Keels_Drawing_TextStyle* Keels_Drawing_TypographyGetTextStyle(Keels_Drawing_TypographyStyle*);

/**
 * @brief Gets the EffectiveAlign of lines in a text file.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TypographyStyle Indicates the pointer to an <b>Keels_Drawing_TypographyStyle</b> object.
 * @since 12
 * @version 1.0
 */
int Keels_Drawing_TypographyGetEffectiveAlignment(Keels_Drawing_TypographyStyle*);

/**
 * @brief Gets the IsUnlimitedLines of lines in a text file.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TypographyStyle Indicates the pointer to an <b>Keels_Drawing_TypographyStyle</b> object.
 * @since 12
 * @version 1.0
 */
bool Keels_Drawing_TypographyIsLineUnlimited(Keels_Drawing_TypographyStyle*);

/**
 * @brief Gets the IsEllipsized of lines in a text file.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TypographyStyle Indicates the pointer to an <b>Keels_Drawing_TypographyStyle</b> object.
 * @return Returns IsEllipsized of text.
 * @since 12
 * @version 1.0
 */
bool Keels_Drawing_TypographyIsEllipsized(Keels_Drawing_TypographyStyle*);

/**
 * @brief Set struct of background rect and styleId of text.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextStyle Indicates the pointer to an <b>Keels_Drawing_TextStyle</b> object.
 * @param Keels_Drawing_RectStyle_Info Indicates the pointer to an <b>Keels_Drawing_RectStyle_Info</b> object.
 * @param styleId Indicates the styleId of text to set.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_TextStyleSetBackgroundRect(
    Keels_Drawing_TextStyle*, const Keels_Drawing_RectStyle_Info*, int styleId);

/**
 * @brief Add symbols in creating typography.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TypographyCreate Indicates the pointer to an <b>Keels_Drawing_TypographyCreate</b> object.
 * @param symbol Indicates the symbol to add.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_TypographyHandlerAddSymbol(Keels_Drawing_TypographyCreate*, uint32_t symbol);

/**
 * @brief Add font feature.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextStyle Indicates the pointer to an <b>Keels_Drawing_TextStyle</b> object.
 * @param tag Indicates the pointer to the tag to set.
 * @param value Indicates the value to set.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_TextStyleAddFontFeature(Keels_Drawing_TextStyle*, const char* tag, int value);

/**
 * @brief Add font variation.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextStyle Indicates the pointer to an <b>Keels_Drawing_TextStyle</b> object.
 * @param char* Indicates the pointer to font variation axis.
 * @param float Indicates the font variation value to set.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_TextStyleAddFontVariation(Keels_Drawing_TextStyle*, const char* /* axis */, const float /* value */);

/**
 * @brief Get all font features.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextStyle Indicates the pointer to an <b>Keels_Drawing_TextStyle</b> object.
 * @return Keels_Drawing_FontFeature Indicates the pointer to an array of structures of Keels_Drawing_FontFeature.
 * Get size of font feature by Keels_Drawing_TextStyleGetFontFeatureSize.
 * @since 12
 * @version 1.0
 */
Keels_Drawing_FontFeature* Keels_Drawing_TextStyleGetFontFeatures(Keels_Drawing_TextStyle*);

/**
 * @brief Release the memory occupied by array of structures of font features.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_FontFeature Indicates the pointer to an array of structures of Keels_Drawing_FontFeature.
 * @param fontFeatureSize Indicates the size of array of structures of Keels_Drawing_FontFeature.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_TextStyleDestroyFontFeatures(Keels_Drawing_FontFeature*, size_t fontFeatureSize);

/**
 * @brief Get size of font features.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextStyle Indicates the pointer to an <b>Keels_Drawing_TextStyle</b> object.
 * @return Returns the size of fontfeatures map.
 * @since 12
 * @version 1.0
 */
size_t Keels_Drawing_TextStyleGetFontFeatureSize(Keels_Drawing_TextStyle*);

/**
 * @brief Clear elements of font features.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextStyle Indicates the pointer to an <b>Keels_Drawing_TextStyle</b> object.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_TextStyleClearFontFeature(Keels_Drawing_TextStyle*);

/**
 * @brief Set baseline shift of text.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextStyle Indicates the pointer to an <b>Keels_Drawing_TextStyle</b> object.
 * @param lineShift Indicates the baseline shift to set.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_TextStyleSetBaselineShift(Keels_Drawing_TextStyle*, double lineShift);

/**
 * @brief Get baseline shift of text.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextStyle Indicates the pointer to an <b>Keels_Drawing_TextStyle</b> object.
 * @return Returns the baseline shift.
 * @since 12
 * @version 1.0
 */
double Keels_Drawing_TextStyleGetBaselineShift(Keels_Drawing_TextStyle*);

/**
 * @brief Gets the text color.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextStyle Indicates the pointer to an <b>Keels_Drawing_TextStyle</b> object.
 * @return Returns the text color.
 * @since 12
 * @version 1.0
 */
uint32_t Keels_Drawing_TextStyleGetColor(Keels_Drawing_TextStyle*);

/**
 * @brief Gets text decoration style.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextStyle Indicates the pointer to an <b>Keels_Drawing_TextStyle</b> object.
 * @return Returns text decoration style.
 * @since 12
 * @version 1.0
 */
Keels_Drawing_TextDecorationStyle Keels_Drawing_TextStyleGetDecorationStyle(Keels_Drawing_TextStyle*);

/**
 * @brief Gets font weight.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextStyle Indicates the pointer to an <b>Keels_Drawing_TextStyle</b> object.
 * @return Returns font Weight.
 * @since 12
 * @version 1.0
 */
Keels_Drawing_FontWeight Keels_Drawing_TextStyleGetFontWeight(Keels_Drawing_TextStyle*);

/**
 * @brief Gets font style.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextStyle Indicates the pointer to an <b>Keels_Drawing_TextStyle</b> object.
 * @return Returns font style.
 * @since 12
 * @version 1.0
 */
Keels_Drawing_FontStyle Keels_Drawing_TextStyleGetFontStyle(Keels_Drawing_TextStyle*);

/**
 * @brief Gets the font baseline.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextStyle Indicates the pointer to an <b>Keels_Drawing_TextStyle</b> object.
 * @return Returns the font baseline.
 * @since 12
 * @version 1.0
 */
Keels_Drawing_TextBaseline Keels_Drawing_TextStyleGetBaseline(Keels_Drawing_TextStyle*);

/**
 * @brief Gets a list of font families.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextStyle Indicates the pointer to an <b>Keels_Drawing_TextStyle</b> object.
 * @param num Indicates count of font families result.
 * @return Returns a list of font families.
 * @since 12
 * @version 1.0
 */
char** Keels_Drawing_TextStyleGetFontFamilies(Keels_Drawing_TextStyle*, size_t* num);

/**
 * @brief Releases the memory occupied by a list of font families.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param fontFamilies Indicates the pointer to a list of font families.
 * @param num Indicates the count of obtained font families.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_TextStyleDestroyFontFamilies(char** fontFamilies, size_t num);

/**
 * @brief Gets font size.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextStyle Indicates the pointer to an <b>Keels_Drawing_TextStyle</b> object.
 * @return Returns font size.
 * @since 12
 * @version 1.0
 */
double Keels_Drawing_TextStyleGetFontSize(Keels_Drawing_TextStyle*);

/**
 * @brief Gets the letter spacing of the text.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextStyle Indicates the pointer to an <b>Keels_Drawing_TextStyle</b> object.
 * @return Returns the size of the letter spacing.
 * @since 12
 * @version 1.0
 */
double Keels_Drawing_TextStyleGetLetterSpacing(Keels_Drawing_TextStyle*);

/**
 * @brief Gets the word spacing of the text.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextStyle Indicates the pointer to an <b>Keels_Drawing_TextStyle</b> object.
 * @return Returns word spacing size.
 * @since 12
 * @version 1.0
 */
double Keels_Drawing_TextStyleGetWordSpacing(Keels_Drawing_TextStyle*);

/**
 * @brief Gets font height.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextStyle Indicates the pointer to an <b>Keels_Drawing_TextStyle</b> object.
 * @return Returns font height.
 * @since 12
 * @version 1.0
 */
double Keels_Drawing_TextStyleGetFontHeight(Keels_Drawing_TextStyle*);

/**
 * @brief Gets whether to set the text to half line spacing.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextStyle Indicates the pointer to an <b>Keels_Drawing_TextStyle</b> object.
 * @return Returns true indicates that the spacing takes effect, false indicates that the spacing does not take effect.
 * @since 12
 * @version 1.0
 */
bool Keels_Drawing_TextStyleGetHalfLeading(Keels_Drawing_TextStyle*);

/**
 * @brief Gets the locale.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextStyle Indicates the pointer to an <b>Keels_Drawing_TextStyle</b> object.
 * @return Returns a locale of data type as a pointer to a char. As with the TextStyle lifecycle.
 * No release is required and the return value is invalidated after the set method is called.
 * @since 12
 * @version 1.0
 */
const char* Keels_Drawing_TextStyleGetLocale(Keels_Drawing_TextStyle*);

/**
 * @brief Set mode of applying the leading over and under text.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TypographyStyle Indicates the pointer to an <b>Keels_Drawing_TypographyStyle</b> object.
 * @param heightMode Indicates the mode to set.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_TypographyTextSetHeightBehavior(
    Keels_Drawing_TypographyStyle*, Keels_Drawing_TextHeightBehavior heightMode);

/**
 * @brief Get mode of applying the leading over and under text.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TypographyStyle Indicates the pointer to an <b>Keels_Drawing_TypographyStyle</b> object.
 * @return Returns the mode.
 * @since 12
 * @version 1.0
 */
Keels_Drawing_TextHeightBehavior Keels_Drawing_TypographyTextGetHeightBehavior(Keels_Drawing_TypographyStyle*);

/**
 * @brief Mark the Typography as dirty, and initially state the Typography.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Typography Indicates the pointer to the text <b>Keels_Drawing_Typography</b> object.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_TypographyMarkDirty(Keels_Drawing_Typography*);

/**
 * @brief Get the unresolved Glyphs count of lines in a text.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Typography Indicates the pointer to the text <b>Keels_Drawing_Typography</b> object.
 * @return Returns unresolved Glyphs count.
 * @since 12
 * @version 1.0
 */
int32_t Keels_Drawing_TypographyGetUnresolvedGlyphsCount(Keels_Drawing_Typography*);

/**
 * @brief Update the font size of lines in a text.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Typography Indicates the pointer to the text <b>Keels_Drawing_Typography</b> object.
 * @param from Indicates the source of the original font size.
 * @param to Indicates the destination of the updated font size.
 * @param fontSize Indicates the size of the font.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_TypographyUpdateFontSize(Keels_Drawing_Typography*, size_t from, size_t to, float fontSize);

/**
 * @brief Get whether the text layout enables line styles.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TypographyStyle Indicates the pointer to the text <b>Keels_Drawing_TypographyStyle</b> object.
 * @return Whether or not to enable line styles in text layout only, true means enable, false means disable.
 * @since 12
 * @version 1.0
 */
bool Keels_Drawing_TypographyTextGetLineStyle(Keels_Drawing_TypographyStyle*);

/**
 * @brief Get the font weight of line style for text typography.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TypographyStyle Indicates the pointer to a typography style object
 * <b>Keels_Drawing_TypographyStyle</b>.
 * @return Return the font weight of line style for text typography. For details,
 * see the enum <b>Keels_Drawing_FontWeight</b>.
 * @since 12
 * @version 1.0
 */
Keels_Drawing_FontWeight Keels_Drawing_TypographyTextlineStyleGetFontWeight(Keels_Drawing_TypographyStyle*);

/**
 * @brief Get the font style of line style for text typography.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TypographyStyle Indicates the pointer to a typography style object
 * <b>Keels_Drawing_TypographyStyle</b>.
 * @return Return the font style of line style for text typography. For details,
 * see the enum <b>Keels_Drawing_FontStyle</b>.
 * @since 12
 * @version 1.0
 */
Keels_Drawing_FontStyle Keels_Drawing_TypographyTextlineStyleGetFontStyle(Keels_Drawing_TypographyStyle*);

/**
 * @brief Get the font families of line style for text typography.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TypographyStyle Indicates the pointer to a typography style object
 * <b>Keels_Drawing_TypographyStyle</b>.
 * @param num The number of obtained font names.
 * @return Return the font families of line style for text typography.
 * @since 12
 * @version 1.0
 */
char** Keels_Drawing_TypographyTextlineStyleGetFontFamilies(Keels_Drawing_TypographyStyle*, size_t* num);

/**
 * @brief Releases the memory occupied by a list of font families names.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param fontFamilies Indicates the pointer to a list of font families names.
 * @param fontFamiliesNum Indicates the number of obtained font names.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_TypographyTextlineStyleDestroyFontFamilies(char** fontFamilies, size_t fontFamiliesNum);

/**
 * @brief Get the font size of font size for text typography.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TypographyStyle Indicates the pointer to a typography style object
 * <b>Keels_Drawing_TypographyStyle</b>.
 * @return Return the font size of font size for text typography.
 * @since 12
 * @version 1.0
 */
double Keels_Drawing_TypographyTextlineStyleGetFontSize(Keels_Drawing_TypographyStyle*);

/**
 * @brief Get the font height scale in text layout.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TypographyStyle Indicates the pointer to a typography style object
 * <b>Keels_Drawing_TypographyStyle</b>.
 * @return Retrun the font height scale in text layout.
 * @since 12
 * @version 1.0
 */
double Keels_Drawing_TypographyTextlineStyleGetHeightScale(Keels_Drawing_TypographyStyle*);

/**
 * @brief Get whether to enable font height for line styles in text layout only.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TypographyStyle Indicates the pointer to a typography style object
 * <b>Keels_Drawing_TypographyStyle</b>.
 * @return Whether or not to enable the font height for line styles in text layout only,
 * true means enable, false means disable.
 * @since 12
 * @version 1.0
 */
bool Keels_Drawing_TypographyTextlineStyleGetHeightOnly(Keels_Drawing_TypographyStyle*);

/**
 * @brief Get the half leading of line style for text typography.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TypographyStyle Indicates the pointer to a typography style object
 * <b>Keels_Drawing_TypographyStyle</b>.
 * @return Whether to enable the text line half leading style, true means enable, false means disable.
 * @since 12
 * @version 1.0
 */
bool Keels_Drawing_TypographyTextlineStyleGetHalfLeading(Keels_Drawing_TypographyStyle*);

/**
 * @brief Get the spacing scale of line style for text typography.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TypographyStyle Indicates the pointer to a typography style object
 * <b>Keels_Drawing_TypographyStyle</b>.
 * @return Return the spacing scale of line style for text typography.
 * @since 12
 * @version 1.0
 */
double Keels_Drawing_TypographyTextlineStyleGetSpacingScale(Keels_Drawing_TypographyStyle*);

/**
 * @brief Get whether only line style is enabled for text typography.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TypographyStyle Indicates the pointer to a typography style object
 * <b>Keels_Drawing_TypographyStyle</b>.
 * @return Returns whether only line style is enabled for text layout, true means it is enabled, false means it is not.
 * @since 12
 * @version 1.0
 */
bool Keels_Drawing_TypographyTextlineGetStyleOnly(Keels_Drawing_TypographyStyle*);

/**
 * @brief Get the text alignment mode.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TypographyStyle Indicates the pointer to a typography style object
 * <b>Keels_Drawing_TypographyStyle</b>.
 * @return Return the text alignment mode. For details, see the enum <b>Keels_Drawing_TextAlign</b>.
 * @since 12
 * @version 1.0
 */
Keels_Drawing_TextAlign Keels_Drawing_TypographyGetTextAlign(Keels_Drawing_TypographyStyle*);

/**
 * @brief Get the text direction.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TypographyStyle Indicates the pointer to a typography style object
 * <b>Keels_Drawing_TypographyStyle</b>.
 * @return Return the text direction. For details, see the enum <b>Keels_Drawing_TextDirection</b>.
 * @since 12
 * @version 1.0
 */
Keels_Drawing_TextDirection Keels_Drawing_TypographyGetTextDirection(Keels_Drawing_TypographyStyle*);

/**
 * @brief Sets the maximum number of lines in a text.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TypographyStyle Indicates the pointer to a typography style object
 * <b>Keels_Drawing_TypographyStyle</b>.
 * @return Return the maximum number of lines in a text.
 * @since 12
 * @version 1.0
 */
size_t Keels_Drawing_TypographyGetTextMaxLines(Keels_Drawing_TypographyStyle*);

/**
 * @brief Get the ellipsis of lines in a text.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TypographyStyle Indicates the pointer to a typography style object
 * <b>Keels_Drawing_TypographyStyle</b>.
 * @return Return the ellipsis of lines in a text.
 * @since 12
 * @version 1.0
 */
char* Keels_Drawing_TypographyGetTextEllipsis(Keels_Drawing_TypographyStyle*);

/**
 * @brief Releases the memory occupied by a list of Ellipsis names.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param ellipsis Indicates the pointer to a list of Ellipsis names.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_TypographyDestroyEllipsis(char* ellipsis);

/**
 * @brief Overriding the class ParagraphStyle equals operator.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param from Indicates source of comparison object.
 * @param to Indicates comparison object.
 * @return Compare result.
 * @since 12
 * @version 1.0
 */
bool Keels_Drawing_TypographyStyleEquals(Keels_Drawing_TypographyStyle* from, Keels_Drawing_TypographyStyle* to);

/**
 * @brief Gets system font configuration information.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_FontConfigInfoErrorCode Indicates error code returned, based on the error code to
 * release the memory of system font configuration information.
 * For details, see the enum <b>Keels_Drawing_FontConfigInfoErrorCode</b>.
 * @return Returns a pointer to system font configuration information.
 * Indicates the pointer to an <b>Keels_Drawing_FontConfigInfo</b> object.
 * @since 12
 * @version 1.0
 */
Keels_Drawing_FontConfigInfo* Keels_Drawing_GetSystemFontConfigInfo(Keels_Drawing_FontConfigInfoErrorCode*);

/**
 * @brief Releases the memory occupied by system font configuration information.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_FontConfigInfo Indicates the pointer to an <b>Keels_Drawing_FontConfigInfo</b> object.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_DestroySystemFontConfigInfo(Keels_Drawing_FontConfigInfo*);

/**
 * @brief Sets the strut style for text typography.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TypographyStyle Indicates the pointer to an <b>Keels_Drawing_TypographyStyle</b> object.
 * @param Keels_Drawing_StrutStyle Indicates the pointer of <b>Keels_Drawing_StrutStyle</b> object.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_SetTypographyStyleTextStrutStyle(Keels_Drawing_TypographyStyle*, Keels_Drawing_StrutStyle*);

/**
 * @brief Releases the memory occupied by an <b>Keels_Drawing_StrutStyle</b> object.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_StrutStyle Indicates the pointer of <b>Keels_Drawing_StrutStyle</b> object.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_TypographyStyleDestroyStrutStyle(Keels_Drawing_StrutStyle*);

/**
 * @brief Gets the strut style for text typography.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TypographyStyle Indicates the pointer to an <b>Keels_Drawing_TypographyStyle</b> object.
 * @return Returns the pointer of <b>Keels_Drawing_StrutStyle</b> object.
 * @since 12
 * @version 1.0
 */
Keels_Drawing_StrutStyle* Keels_Drawing_TypographyStyleGetStrutStyle(Keels_Drawing_TypographyStyle*);

/**
 * @brief Overriding the struct StrutStyle equals operator.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param from Indicates source of comparison object.
 * @param to Indicates comparison object.
 * @since 12
 * @version 1.0
 */
bool Keels_Drawing_TypographyStyleStrutStyleEquals(Keels_Drawing_StrutStyle* from, Keels_Drawing_StrutStyle* to);

/**
 * @brief Sets the hinting of text typography.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TypographyStyle Indicates the pointer to an <b>Keels_Drawing_TypographyStyle</b> object.
 * @param hintsEnabled Indicates the hinting of text typography.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_TypographyStyleSetHintsEnabled(Keels_Drawing_TypographyStyle* style, bool hintsEnabled);

/**
 * @brief Getting all font metrics from target row.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Typography Indicates a pointer to a typesetting object.
 * @param lineNumber Indicates specifies the number of rows.
 * @param fontMetricsSize Indicates the return size of font metrics struct from current line.
 * @return Returns all character measures for the current row.
 * @since 12
 * @version 1.0
 */
Keels_Drawing_Font_Metrics* Keels_Drawing_TypographyGetLineFontMetrics(
    Keels_Drawing_Typography*, size_t lineNumber, size_t* fontMetricsSize);

/**
 * @brief Free up all the space taken up by the lineFontMetric.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Font_Metrics Indicates the first address of the lineFontMetric gather to be destroyed.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_TypographyDestroyLineFontMetrics(Keels_Drawing_Font_Metrics*);

/**
 * @brief Sets the text style, including font weight, font width and font slant.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextStyle Indicates the pointer to an <b>Keels_Drawing_TextStyle</b> object.
 * @param Keels_Drawing_FontStyleStruct Indicates an <b>Keels_Drawing_FontStyleStruct</b> object.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_SetTextStyleFontStyleStruct(
    Keels_Drawing_TextStyle* drawingTextStyle, Keels_Drawing_FontStyleStruct fontStyle);

/**
 * @brief Gets the text style, including font weight, font width and font slant.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextStyle Indicates the pointer to an <b>Keels_Drawing_TextStyle</b> object.
 * @return Returns the <b>Keels_Drawing_FontStyleStruct</b> object getted.
 * @since 12
 * @version 1.0
 */
Keels_Drawing_FontStyleStruct Keels_Drawing_TextStyleGetFontStyleStruct(Keels_Drawing_TextStyle* drawingTextStyle);

/**
 * @brief Sets the typography style, including font weight, font width and font slant.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TypographyStyle Indicates the pointer to an <b>Keels_Drawing_TypographyStyle</b> object.
 * @param Keels_Drawing_FontStyleStruct Indicates an <b>Keels_Drawing_FontStyleStruct</b> object.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_SetTypographyStyleFontStyleStruct(
    Keels_Drawing_TypographyStyle* drawingStyle, Keels_Drawing_FontStyleStruct fontStyle);

/**
 * @brief Gets the typography style, including font weight, font width and font slant.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TypographyStyle Indicates the pointer to an <b>Keels_Drawing_TypographyStyle</b> object.
 * @return Returns the <b>Keels_Drawing_FontStyleStruct</b> object getted.
 * @since 12
 * @version 1.0
 */
Keels_Drawing_FontStyleStruct Keels_Drawing_TypographyStyleGetFontStyleStruct(
    Keels_Drawing_TypographyStyle* drawingStyle);

/**
 * @brief Gets whether the two TextStyle objects are equal.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param style Indicates source of comparison <b>Keels_Drawing_TextStyle</b> object.
 * @param comparedStyle Indicates comparison <b>Keels_Drawing_TextStyle</b> object.
 * @return Compare result.
 * @since 12
 * @version 1.0
 */
bool Keels_Drawing_TextStyleIsEqual(const Keels_Drawing_TextStyle* style, const Keels_Drawing_TextStyle* comparedStyle);

/**
 * @brief Gets whether the font properties of two TextStyle objects are equal.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param style Indicates source of <b>comparison Keels_Drawing_TextStyle</b> object.
 * @param comparedStyle Indicates comparison <b>Keels_Drawing_TextStyle</b> object.
 * @return Compare result.
 * @since 12
 * @version 1.0
 */
bool Keels_Drawing_TextStyleIsEqualByFont(
    const Keels_Drawing_TextStyle* style, const Keels_Drawing_TextStyle* comparedStyle);

/**
 * @brief Gets whether two TextStyle objects match attributes
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param textStyleType Indicates enumerates of text style type.
 * @param style Indicates source of comparison <b>Keels_Drawing_TextStyle</b> object.
 * @param comparedStyle Indicates comparison <b>Keels_Drawing_TextStyle</b> object.
 * @return Match attributes result.
 * @since 12
 * @version 1.0
 */
bool Keels_Drawing_TextStyleIsAttributeMatched(const Keels_Drawing_TextStyle* style,
    const Keels_Drawing_TextStyle* comparedStyle, Keels_Drawing_TextStyleType textStyleType);

/**
 * @brief Set placeholder of TextStyle.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextStyle Indicates the pointer to an <b>Keels_Drawing_TextStyle</b> object.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_TextStyleSetPlaceholder(Keels_Drawing_TextStyle* style);

/**
 * @brief Gets whether placeholder is enable.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextStyle Indicates the pointer to an <b>Keels_Drawing_TextStyle</b> object.
 * @return Whether placeholder is enable.
 * @since 12
 * @version 1.0
 */
bool Keels_Drawing_TextStyleIsPlaceholder(Keels_Drawing_TextStyle* style);

/**
 * @brief Gets text alignment mode.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TypographyStyle Indicates the pointer to an <b>Keels_Drawing_TypographyStyle</b> object.
 * @return Returns text alignment mode.
 * @since 12
 * @version 1.0
 */
Keels_Drawing_TextAlign Keels_Drawing_TypographyStyleGetEffectiveAlignment(Keels_Drawing_TypographyStyle* style);

/**
 * @brief Gets whether the hinting is enabled.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TypographyStyle Indicates the pointer to an <b>Keels_Drawing_TypographyStyle</b> object.
 * @return True, if the hinting takes effect; False, if the hinting does not take effect.
 * @since 12
 * @version 1.0
 */
bool Keels_Drawing_TypographyStyleIsHintEnabled(Keels_Drawing_TypographyStyle* style);

/**
 * @brief Releases the memory occupied by text box.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextBox Indicates the pointer to a text box object <b>Keels_Drawing_TextBox</b>.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_TypographyDestroyTextBox(Keels_Drawing_TextBox*);

/** @brief Sets the parameter of text-shadow.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextShadow Indicates the pointer to an <b>Keels_Drawing_TextShadow</b> object.
 * @param color Indicates the color setting of text-shadow.
 * @param Keels_Drawing_Point Indicates the pointer to an <b>Keels_Drawing_Point</b> object.
 * @param blurRadius Indicates the radius of blur for text-shadow.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_SetTextShadow(
    Keels_Drawing_TextShadow* shadow, uint32_t color, Keels_Drawing_Point* offset, double blurRadius);

#ifdef __cplusplus
}
#endif
/** @} */
#endif
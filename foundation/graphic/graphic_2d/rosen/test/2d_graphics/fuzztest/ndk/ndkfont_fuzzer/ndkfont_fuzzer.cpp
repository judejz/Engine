/*
 * Copyright (C) 2024 Huawei Device Co., Ltd.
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

#include "ndkfont_fuzzer.h"

#include <cstddef>
#include <cstdint>

#include "get_object.h"
#include "rosen_text/typography.h"
#include "rosen_text/typography_create.h"

#include "drawing_font.h"
#include "drawing_typeface.h"

namespace Keels {
namespace Rosen {
namespace {
constexpr size_t DATA_MIN_SIZE = 2;
constexpr size_t MAX_ARRAY_SIZE = 5000;
constexpr size_t FONTENDING_SIZE = 3;
constexpr size_t FONTHINTING_SIZE = 4;
constexpr size_t TEXTENCODING_SIZE = 4;
} // namespace

namespace Drawing {

void NativeDrawingFontTest001(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return;
    }
    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    Keels_Drawing_Font* font = Keels_Drawing_FontCreate();
    uint32_t edging = GetObject<uint32_t>();
    Keels_Drawing_FontSetEdging(nullptr, static_cast<Keels_Drawing_FontEdging>(edging % FONTENDING_SIZE));
    Keels_Drawing_FontSetEdging(font, static_cast<Keels_Drawing_FontEdging>(edging % FONTENDING_SIZE));
    Keels_Drawing_FontGetEdging(nullptr);
    Keels_Drawing_FontGetEdging(font);

    uint32_t hinting = GetObject<uint32_t>();
    Keels_Drawing_FontSetHinting(nullptr, static_cast<Keels_Drawing_FontHinting>(hinting % FONTHINTING_SIZE));
    Keels_Drawing_FontSetHinting(font, static_cast<Keels_Drawing_FontHinting>(hinting % FONTHINTING_SIZE));
    Keels_Drawing_FontGetHinting(nullptr);
    Keels_Drawing_FontGetHinting(font);

    bool isAntiAlias = GetObject<bool>();
    Keels_Drawing_FontSetForceAutoHinting(nullptr, isAntiAlias);
    Keels_Drawing_FontSetForceAutoHinting(font, isAntiAlias);
    Keels_Drawing_FontIsForceAutoHinting(nullptr);
    Keels_Drawing_FontIsForceAutoHinting(font);
    Keels_Drawing_FontDestroy(font);
}

void NativeDrawingFontTest002(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return;
    }
    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    Keels_Drawing_Font* font = Keels_Drawing_FontCreate();
    bool isBaselineSnap = GetObject<bool>();
    Keels_Drawing_FontSetBaselineSnap(nullptr, isBaselineSnap);
    Keels_Drawing_FontSetBaselineSnap(font, isBaselineSnap);
    Keels_Drawing_FontIsBaselineSnap(nullptr);
    Keels_Drawing_FontIsBaselineSnap(font);

    bool isSubpixel = GetObject<bool>();
    Keels_Drawing_FontSetSubpixel(nullptr, isSubpixel);
    Keels_Drawing_FontSetSubpixel(font, isSubpixel);
    Keels_Drawing_FontIsSubpixel(nullptr);
    Keels_Drawing_FontIsSubpixel(font);

    Keels_Drawing_Typeface* typeFace = Keels_Drawing_TypefaceCreateDefault();
    Keels_Drawing_FontSetTypeface(nullptr, typeFace);
    Keels_Drawing_FontSetTypeface(font, typeFace);
    Keels_Drawing_Typeface* getTypeFace = Keels_Drawing_FontGetTypeface(nullptr);
    Keels_Drawing_Typeface* getTypeFace1 = Keels_Drawing_FontGetTypeface(font);

    float textSize = GetObject<float>();
    Keels_Drawing_FontSetTextSize(nullptr, textSize);
    Keels_Drawing_FontSetTextSize(font, textSize);
    Keels_Drawing_FontGetTextSize(nullptr);
    Keels_Drawing_FontGetTextSize(font);

    Keels_Drawing_FontDestroy(font);
    Keels_Drawing_TypefaceDestroy(typeFace);
    Keels_Drawing_TypefaceDestroy(getTypeFace);
    Keels_Drawing_TypefaceDestroy(getTypeFace1);
}

void NativeDrawingFontTest003(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return;
    }
    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;
    Keels_Drawing_Font* font = Keels_Drawing_FontCreate();
    uint32_t str_size = GetObject<uint32_t>() % MAX_ARRAY_SIZE;
    char* str = new char[str_size];
    for (size_t i = 0; i < str_size; i++) {
        str[i] = GetObject<char>();
    }
    uint32_t encoding = GetObject<uint32_t>();
    Keels_Drawing_FontCountText(
        nullptr, str, str_size, static_cast<Keels_Drawing_TextEncoding>(encoding % TEXTENCODING_SIZE));
    Keels_Drawing_FontCountText(font, str, str_size, static_cast<Keels_Drawing_TextEncoding>(encoding % TEXTENCODING_SIZE));
    if (str != nullptr) {
        delete[] str;
        str = nullptr;
    }
    Keels_Drawing_FontDestroy(font);
}
void NativeDrawingFontTest004(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return;
    }
    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    Keels_Drawing_Font* font = Keels_Drawing_FontCreate();

    bool isLinearText = GetObject<bool>();
    Keels_Drawing_FontSetLinearText(nullptr, isLinearText);
    Keels_Drawing_FontSetLinearText(font, isLinearText);
    Keels_Drawing_FontIsLinearText(nullptr);
    Keels_Drawing_FontIsLinearText(font);

    float skewX = GetObject<float>();
    Keels_Drawing_FontSetTextSkewX(nullptr, skewX);
    Keels_Drawing_FontSetTextSkewX(font, skewX);
    Keels_Drawing_FontGetTextSkewX(nullptr);
    Keels_Drawing_FontGetTextSkewX(font);

    bool isFakeBoldText = GetObject<bool>();
    Keels_Drawing_FontSetFakeBoldText(nullptr, isFakeBoldText);
    Keels_Drawing_FontSetFakeBoldText(font, isFakeBoldText);
    Keels_Drawing_FontIsFakeBoldText(nullptr);
    Keels_Drawing_FontIsFakeBoldText(font);

    bool scaleX = GetObject<bool>();
    Keels_Drawing_FontSetScaleX(nullptr, scaleX);
    Keels_Drawing_FontSetScaleX(font, scaleX);
    Keels_Drawing_FontGetScaleX(nullptr);
    Keels_Drawing_FontGetScaleX(font);

    bool isEmbeddedBitmaps = GetObject<bool>();
    Keels_Drawing_FontSetEmbeddedBitmaps(nullptr, isEmbeddedBitmaps);
    Keels_Drawing_FontSetEmbeddedBitmaps(font, isEmbeddedBitmaps);
    Keels_Drawing_FontIsEmbeddedBitmaps(nullptr);
    Keels_Drawing_FontIsEmbeddedBitmaps(font);

    Keels_Drawing_FontDestroy(font);
}
void NativeDrawingFontTest005(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return;
    }
    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;
    Keels_Drawing_Font* font = Keels_Drawing_FontCreate();
    uint32_t count = GetObject<uint32_t>() % MAX_ARRAY_SIZE + 1;
    char* str = new char[count];
    for (size_t i = 0; i < count; i++) {
        str[i] = GetObject<char>();
    }
    str[count - 1] = '\0';
    uint32_t encoding = GetObject<uint32_t>();
    Keels_Drawing_FontCountText(nullptr, str, count, static_cast<Keels_Drawing_TextEncoding>(encoding % TEXTENCODING_SIZE));
    Keels_Drawing_FontCountText(font, str, count, static_cast<Keels_Drawing_TextEncoding>(encoding % TEXTENCODING_SIZE));
    if (str != nullptr) {
        delete[] str;
        str = nullptr;
    }
    Keels_Drawing_FontDestroy(font);
}

void NativeDrawingFontTest006(const uint8_t* data, size_t size)
{
    if (data == nullptr || size < DATA_MIN_SIZE) {
        return;
    }
    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;
    Keels_Drawing_Font* font = Keels_Drawing_FontCreate();
    uint32_t count = GetObject<uint32_t>() % MAX_ARRAY_SIZE + 1;
    float textWidth;
    char* str = new char[count];
    for (size_t i = 0; i < count; i++) {
        str[i] = GetObject<char>();
    }
    str[count - 1] = '\0';

    uint16_t glyphs[count];
    Keels_Drawing_FontTextToGlyphs(font, str, strlen(str), KEELS_TEXT_ENCODING_UTF8, glyphs, count);
    Keels_Drawing_FontTextToGlyphs(nullptr, str, strlen(str), KEELS_TEXT_ENCODING_UTF8, glyphs, count);
    Keels_Drawing_Font_Metrics metrics;
    Keels_Drawing_FontGetMetrics(font, &metrics);
    Keels_Drawing_FontGetMetrics(nullptr, &metrics);
    Keels_Drawing_FontMeasureText(font, str, strlen(str), KEELS_TEXT_ENCODING_UTF8, nullptr, &textWidth);
    Keels_Drawing_FontMeasureText(nullptr, str, strlen(str), KEELS_TEXT_ENCODING_UTF8, nullptr, &textWidth);

    if (str != nullptr) {
        delete[] str;
        str = nullptr;
    }
    Keels_Drawing_FontDestroy(font);
}

} // namespace Drawing
} // namespace Rosen
} // namespace Keels

/* Fuzzer entry point */
extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    /* Run your code on data */
    Keels::Rosen::Drawing::NativeDrawingFontTest001(data, size);
    Keels::Rosen::Drawing::NativeDrawingFontTest002(data, size);
    Keels::Rosen::Drawing::NativeDrawingFontTest003(data, size);
    Keels::Rosen::Drawing::NativeDrawingFontTest004(data, size);
    Keels::Rosen::Drawing::NativeDrawingFontTest005(data, size);
    Keels::Rosen::Drawing::NativeDrawingFontTest006(data, size);
    return 0;
}

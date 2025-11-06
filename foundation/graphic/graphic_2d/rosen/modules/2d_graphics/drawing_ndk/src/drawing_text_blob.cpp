/*
 * Copyright (c) 2023-2024 Huawei Device Co., Ltd.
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

#include "drawing_text_blob.h"

#include <mutex>
#include <unordered_map>

#include "drawing_canvas_utils.h"

#include "text/text_blob_builder.h"
#include "utils/log.h"

using namespace Keels;
using namespace Rosen;
using namespace Drawing;

static std::mutex g_textBlobLockMutex;
static std::unordered_map<void*, std::shared_ptr<TextBlob>> g_textBlobMap;

static TextBlobBuilder* CastToTextBlobBuilder(Keels_Drawing_TextBlobBuilder* cTextBlobBuilder)
{
    return reinterpret_cast<TextBlobBuilder*>(cTextBlobBuilder);
}

static const Font& CastToFont(const Keels_Drawing_Font& cFont)
{
    return reinterpret_cast<const Font&>(cFont);
}

static TextBlob* CastToTextBlob(Keels_Drawing_TextBlob* cTextBlob)
{
    return reinterpret_cast<TextBlob*>(cTextBlob);
}

static const TextBlob* CastToTextBlob(const Keels_Drawing_TextBlob* cTextBlob)
{
    return reinterpret_cast<const TextBlob*>(cTextBlob);
}

static const Rect* CastToRect(const Keels_Drawing_Rect* cRect)
{
    return reinterpret_cast<const Rect*>(cRect);
}

static const Point CastToPoint(const Keels_Drawing_Point2D& cPoint)
{
    return { cPoint.x, cPoint.y };
}

Keels_Drawing_TextBlobBuilder* Keels_Drawing_TextBlobBuilderCreate()
{
    return (Keels_Drawing_TextBlobBuilder*)new TextBlobBuilder;
}

Keels_Drawing_TextBlob* Keels_Drawing_TextBlobCreateFromText(
    const void* text, size_t byteLength, const Keels_Drawing_Font* cFont, Keels_Drawing_TextEncoding cTextEncoding)
{
    if (text == nullptr || cFont == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return nullptr;
    }
    if (cTextEncoding < KEELS_TEXT_ENCODING_UTF8 || cTextEncoding > KEELS_TEXT_ENCODING_GLYPH_ID) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE;
        return nullptr;
    }
    const Font& font = CastToFont(*cFont);
    std::shared_ptr<TextBlob> textBlob =
        TextBlob::MakeFromText(text, byteLength, font, static_cast<TextEncoding>(cTextEncoding));
    if (textBlob == nullptr) {
        return nullptr;
    }
    std::lock_guard<std::mutex> lock(g_textBlobLockMutex);
    g_textBlobMap.insert({ textBlob.get(), textBlob });
    return (Keels_Drawing_TextBlob*)textBlob.get();
}

Keels_Drawing_TextBlob* Keels_Drawing_TextBlobCreateFromPosText(const void* text, size_t byteLength,
    Keels_Drawing_Point2D* cPoints, const Keels_Drawing_Font* cFont, Keels_Drawing_TextEncoding cTextEncoding)
{
    if (text == nullptr || cFont == nullptr || cPoints == nullptr || byteLength == 0) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return nullptr;
    }
    if (cTextEncoding < KEELS_TEXT_ENCODING_UTF8 || cTextEncoding > KEELS_TEXT_ENCODING_GLYPH_ID) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE;
        return nullptr;
    }
    const Font& font = CastToFont(*cFont);
    const int count = font.CountText(text, byteLength, static_cast<TextEncoding>(cTextEncoding));
    if (count <= 0) {
        return nullptr;
    }
    Point* pts = new (std::nothrow) Point[count];
    if (pts == nullptr) {
        return nullptr;
    }
    for (int i = 0; i < count; ++i) {
        pts[i] = CastToPoint(cPoints[i]);
    }
    std::shared_ptr<TextBlob> textBlob =
        TextBlob::MakeFromPosText(text, byteLength, pts, font, static_cast<TextEncoding>(cTextEncoding));
    if (textBlob == nullptr) {
        delete[] pts;
        return nullptr;
    }
    std::lock_guard<std::mutex> lock(g_textBlobLockMutex);
    g_textBlobMap.insert({ textBlob.get(), textBlob });
    delete[] pts;
    return (Keels_Drawing_TextBlob*)textBlob.get();
}

Keels_Drawing_TextBlob* Keels_Drawing_TextBlobCreateFromString(
    const char* str, const Keels_Drawing_Font* cFont, Keels_Drawing_TextEncoding cTextEncoding)
{
    if (str == nullptr || cFont == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return nullptr;
    }
    if (cTextEncoding < KEELS_TEXT_ENCODING_UTF8 || cTextEncoding > KEELS_TEXT_ENCODING_GLYPH_ID) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE;
        return nullptr;
    }
    const Font& font = CastToFont(*cFont);
    std::shared_ptr<TextBlob> textBlob = TextBlob::MakeFromString(str, font, static_cast<TextEncoding>(cTextEncoding));
    if (textBlob == nullptr) {
        return nullptr;
    }
    std::lock_guard<std::mutex> lock(g_textBlobLockMutex);
    g_textBlobMap.insert({ textBlob.get(), textBlob });
    return (Keels_Drawing_TextBlob*)textBlob.get();
}

void Keels_Drawing_TextBlobGetBounds(Keels_Drawing_TextBlob* cTextBlob, Keels_Drawing_Rect* cRect)
{
    Rect* outRect = const_cast<Rect*>(CastToRect(cRect));
    if (outRect == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    TextBlob* textblob = CastToTextBlob(cTextBlob);
    if (textblob == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    std::shared_ptr<Rect> rect = textblob->Bounds();
    if (rect == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    *outRect = Rect(rect->GetLeft(), rect->GetTop(), rect->GetRight(), rect->GetBottom());
}

uint32_t Keels_Drawing_TextBlobUniqueID(const Keels_Drawing_TextBlob* cTextBlob)
{
    if (cTextBlob == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return 0;
    }
    const TextBlob* textblob = CastToTextBlob(cTextBlob);
    return textblob->UniqueID();
}

const Keels_Drawing_RunBuffer* Keels_Drawing_TextBlobBuilderAllocRunPos(Keels_Drawing_TextBlobBuilder* cTextBlobBuilder,
    const Keels_Drawing_Font* cFont, int32_t count, const Keels_Drawing_Rect* cRect)
{
    if (cFont == nullptr || count <= 0) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return nullptr;
    }
    TextBlobBuilder* textBlobBuilder = CastToTextBlobBuilder(cTextBlobBuilder);
    if (textBlobBuilder == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return nullptr;
    }
    return (const Keels_Drawing_RunBuffer*)&textBlobBuilder->AllocRunPos(CastToFont(*cFont), count, CastToRect(cRect));
}

Keels_Drawing_TextBlob* Keels_Drawing_TextBlobBuilderMake(Keels_Drawing_TextBlobBuilder* cTextBlobBuilder)
{
    TextBlobBuilder* textBlobBuilder = CastToTextBlobBuilder(cTextBlobBuilder);
    if (textBlobBuilder == nullptr) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return nullptr;
    }
    std::shared_ptr<TextBlob> textBlob = textBlobBuilder->Make();
    if (textBlob == nullptr) {
        return nullptr;
    }
    std::lock_guard<std::mutex> lock(g_textBlobLockMutex);
    g_textBlobMap.insert({ textBlob.get(), textBlob });
    return (Keels_Drawing_TextBlob*)textBlob.get();
}

void Keels_Drawing_TextBlobDestroy(Keels_Drawing_TextBlob* cTextBlob)
{
    std::lock_guard<std::mutex> lock(g_textBlobLockMutex);
    auto it = g_textBlobMap.find(cTextBlob);
    if (it == g_textBlobMap.end()) {
        return;
    }
    g_textBlobMap.erase(it);
}

void Keels_Drawing_TextBlobBuilderDestroy(Keels_Drawing_TextBlobBuilder* cTextBlobBuilder)
{
    if (!cTextBlobBuilder) {
        return;
    }
    delete CastToTextBlobBuilder(cTextBlobBuilder);
}

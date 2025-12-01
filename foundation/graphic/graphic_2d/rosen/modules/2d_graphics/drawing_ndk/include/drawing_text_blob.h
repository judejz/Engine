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

#ifndef KEELS_C_INCLUDE_DRAWING_TEXT_BLOB_H
#define KEELS_C_INCLUDE_DRAWING_TEXT_BLOB_H

/**
 * @addtogroup Drawing
 * @{
 *
 * @brief Provides functions such as 2D graphics rendering, text drawing, and image display.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 *
 * @since 11
 * @version 1.0
 */

/**
 * @file drawing_text_blob.h
 *
 * @brief Declares functions related to the <b>textBlob</b> object in the drawing module.
 *
 * @since 11
 * @version 1.0
 */

#include "drawing_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Creates an <b>Keels_Drawing_TextBlobBuilder</b> object.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @return Returns the pointer to the <b>Keels_Drawing_TextBlobBuilder</b> object created.
 * @since 11
 * @version 1.0
 */
Keels_Drawing_TextBlobBuilder* Keels_Drawing_TextBlobBuilderCreate(void);

/**
 * @brief Creates an <b>Keels_Drawing_TextBlob</b> object from text.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param text Indicates the the pointer to text.
 * @param byteLength Indicates the text length.
 * @param Keels_Drawing_Font Indicates the pointer to an <b>Keels_Drawing_Font</b> object.
 * @param Keels_Drawing_TextEncoding Indicates the pointer to an <b>Keels_Drawing_TextEncoding</b> object.
 * @return Returns the pointer to the <b>Keels_Drawing_TextBlob</b> object created.
 * @since 12
 * @version 1.0
 */
Keels_Drawing_TextBlob* Keels_Drawing_TextBlobCreateFromText(
    const void* text, size_t byteLength, const Keels_Drawing_Font*, Keels_Drawing_TextEncoding);

/**
 * @brief Creates an <b>Keels_Drawing_TextBlob</b> object from pos text.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param text Indicates the the pointer to text.
 * @param byteLength Indicates the text length.
 * @param Keels_Drawing_Point2D Indicates the pointer to an <b>Keels_Drawing_Point2D</b> array object.
 * @param Keels_Drawing_Font Indicates the pointer to an <b>Keels_Drawing_Font</b> object.
 * @param Keels_Drawing_TextEncoding Indicates the pointer to an <b>Keels_Drawing_TextEncoding</b> object.
 * @return Returns the pointer to the <b>Keels_Drawing_TextBlob</b> object created.
 * @since 12
 * @version 1.0
 */
Keels_Drawing_TextBlob* Keels_Drawing_TextBlobCreateFromPosText(
    const void* text, size_t byteLength, Keels_Drawing_Point2D*, const Keels_Drawing_Font*, Keels_Drawing_TextEncoding);

/**
 * @brief Creates an <b>Keels_Drawing_TextBlob</b> object from pos text.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param str Indicates the the pointer to text.
 * @param Keels_Drawing_Font Indicates the pointer to an <b>Keels_Drawing_Font</b> object.
 * @param Keels_Drawing_TextEncoding Indicates the pointer to an <b>Keels_Drawing_TextEncoding</b> object.
 * @return Returns the pointer to the <b>Keels_Drawing_TextBlob</b> object created.
 * @since 12
 * @version 1.0
 */
KEELS_DRAWING_EXPORT Keels_Drawing_TextBlob* Keels_Drawing_TextBlobCreateFromString(
    const char* str, const Keels_Drawing_Font*, Keels_Drawing_TextEncoding);

/**
 * @brief Gets the bounds of textblob, assigned to the pointer to an <b>Keels_Drawing_Rect</b> object.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextBlob Indicates the pointer to an <b>Keels_Drawing_TextBlob</b> object.
 * @param Keels_Drawing_Rect Indicates the pointer to an <b>Keels_Drawing_Rect</b> object.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_TextBlobGetBounds(Keels_Drawing_TextBlob*, Keels_Drawing_Rect*);

/**
 * @brief Gets a non-zero value unique among all <b>Keels_Drawing_TextBlob</b> objects.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextBlob Indicates the pointer to an <b>Keels_Drawing_TextBlob</b> object.
 * @return Returns identifier for the <b>Keels_Drawing_TextBlob</b> object.
 * @since 12
 * @version 1.0
 */
uint32_t Keels_Drawing_TextBlobUniqueID(const Keels_Drawing_TextBlob*);

/**
 * @brief Defines a run, supplies storage for glyphs and positions.
 *
 * @since 11
 * @version 1.0
 */
typedef struct {
    /** storage for glyph indexes in run */
    uint16_t* glyphs;
    /** storage for glyph positions in run */
    float* pos;
    /** storage for text UTF-8 code units in run */
    char* utf8text;
    /** storage for glyph clusters (index of UTF-8 code unit) */
    uint32_t* clusters;
} Keels_Drawing_RunBuffer;

/**
 * @brief Alloc run with storage for glyphs and positions. The returned pointer does not need to be managed
 * by the caller and is forbidden to be used after Keels_Drawing_TextBlobBuilderMake is called.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextBlobBuilder Indicates the pointer to an <b>Keels_Drawing_TextBlobBuilder</b> object.
 * @param Keels_Drawing_Font Indicates the pointer to an <b>Keels_Drawing_Font</b> object.
 * @param count Indicates the number of glyphs.
 * @param Keels_Drawing_Rect Indicates the optional run bounding box.
 * @since 11
 * @version 1.0
 */
const Keels_Drawing_RunBuffer* Keels_Drawing_TextBlobBuilderAllocRunPos(
    Keels_Drawing_TextBlobBuilder*, const Keels_Drawing_Font*, int32_t count, const Keels_Drawing_Rect*);

/**
 * @brief Make an <b>Keels_Drawing_TextBlob</b> from <b>Keels_Drawing_TextBlobBuilder</b>.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextBlobBuilder Indicates the pointer to an <b>Keels_Drawing_TextBlobBuilder</b> object.
 * @return Returns the pointer to the <b>Keels_Drawing_TextBlob</b> object.
 * @since 11
 * @version 1.0
 */
Keels_Drawing_TextBlob* Keels_Drawing_TextBlobBuilderMake(Keels_Drawing_TextBlobBuilder*);

/**
 * @brief Destroys an <b>Keels_Drawing_TextBlob</b> object and reclaims the memory occupied by the object.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextBlob Indicates the pointer to an <b>Keels_Drawing_TextBlob</b> object.
 * @since 11
 * @version 1.0
 */
KEELS_DRAWING_EXPORT void Keels_Drawing_TextBlobDestroy(Keels_Drawing_TextBlob*);

/**
 * @brief Destroys an <b>Keels_Drawing_TextBlobBuilder</b> object and reclaims the memory occupied by the object.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_TextBlobBuilder Indicates the pointer to an <b>Keels_Drawing_TextBlobBuilder</b> object.
 * @since 11
 * @version 1.0
 */
void Keels_Drawing_TextBlobBuilderDestroy(Keels_Drawing_TextBlobBuilder*);

#ifdef __cplusplus
}
#endif
/** @} */
#endif

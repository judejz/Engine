
/*
 * Copyright (c) 2021-2022 Huawei Device Co., Ltd.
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

#ifndef KEELS_C_INCLUDE_DRAWING_FONT_COLLECTION_H
#define KEELS_C_INCLUDE_DRAWING_FONT_COLLECTION_H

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
 * @file drawing_font_collection.h
 *
 * @brief Declares functions related to <b>FontCollection</b> in the drawing module.
 *
 * @since 8
 * @version 1.0
 */

#include "drawing_text_declaration.h"

#define KEELS_EXPORT __attribute__((visibility("default")))

#ifdef __cplusplus
extern "C" {
#endif
/**
 * @brief Creates an <b>Keels_Drawing_FontCollection</b> object.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @return Returns the pointer to the <b>Keels_Drawing_FontCollection</b> object created.
 * @since 8
 * @version 1.0
 */
KEELS_EXPORT Keels_Drawing_FontCollection* Keels_Drawing_CreateFontCollection(void);

/**
 * @brief Creates an <b>Keels_Drawing_FontCollection</b> object with shared usage between
 * <b>Keels_Drawing_TypographyCreate</b>.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @return Returns the pointer to the <b>Keels_Drawing_FontCollection</b> object created.
 * @since 12
 * @version 1.0
 */
KEELS_EXPORT Keels_Drawing_FontCollection* Keels_Drawing_CreateSharedFontCollection(void);

/**
 * @brief Releases the memory occupied by an <b>Keels_Drawing_FontCollection</b> object.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_FontCollection Indicates the pointer to an <b>Keels_Drawing_FontCollection</b> object.
 * @since 8
 * @version 1.0
 */
KEELS_EXPORT void Keels_Drawing_DestroyFontCollection(Keels_Drawing_FontCollection*);

/**
 * @brief Disable the font collection fallback.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_FontCollection Indicates the pointer to an <b>Keels_Drawing_FontCollection</b> object.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_DisableFontCollectionFallback(Keels_Drawing_FontCollection*);

/**
 * @brief Disable the font collection systemfont.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_FontCollection Indicates the pointer to an <b>Keels_Drawing_FontCollection</b> object.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_DisableFontCollectionSystemFont(Keels_Drawing_FontCollection*);

/**
 * @brief Clear font caches.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_FontCollection Indicates the pointer to an <b>Keels_Drawing_FontCollection</b> object.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_ClearFontCaches(Keels_Drawing_FontCollection*);
#ifdef __cplusplus
}
#endif
/** @} */
#endif

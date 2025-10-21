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

#ifndef KEELS_C_INCLUDE_DRAWING_FILTER_H
#define KEELS_C_INCLUDE_DRAWING_FILTER_H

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
 * @file drawing_filter.h
 *
 * @brief Declares functions related to the <b>filter</b> object in the drawing module.
 *
 * @since 11
 * @version 1.0
 */

#include "drawing_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Creates an <b>Keels_Drawing_Filter</b> object.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @return Returns the pointer to the <b>Keels_Drawing_Filter</b> object created.
 * @since 11
 * @version 1.0
 */
Keels_Drawing_Filter* Keels_Drawing_FilterCreate(void);

/**
 * @brief Sets an <b>Keels_Drawing_ImageFilter</b> object for an <b>Keels_Drawing_Filter</b> object.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Filter Indicates the pointer to an <b>Keels_Drawing_Filter</b> object.
 * @param Keels_Drawing_ImageFilter Indicates the pointer to an <b>Keels_Drawing_ImageFilter</b> object.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_FilterSetImageFilter(Keels_Drawing_Filter*, Keels_Drawing_ImageFilter*);

/**
 * @brief Sets an <b>Keels_Drawing_MaskFilter</b> object for an <b>Keels_Drawing_Filter</b> object.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Filter Indicates the pointer to an <b>Keels_Drawing_Filter</b> object.
 * @param Keels_Drawing_MaskFilter Indicates the pointer to an <b>Keels_Drawing_MaskFilter</b> object.
 * @since 11
 * @version 1.0
 */
void Keels_Drawing_FilterSetMaskFilter(Keels_Drawing_Filter*, Keels_Drawing_MaskFilter*);

/**
 * @brief Sets an <b>Keels_Drawing_ColorFilter</b> object for an <b>Keels_Drawing_Filter</b> object.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Filter Indicates the pointer to an <b>Keels_Drawing_Filter</b> object.
 * @param Keels_Drawing_ColorFilter Indicates the pointer to an <b>Keels_Drawing_ColorFilter</b> object.
 * @since 11
 * @version 1.0
 */
void Keels_Drawing_FilterSetColorFilter(Keels_Drawing_Filter*, Keels_Drawing_ColorFilter*);

/**
 * @brief Gets an <b>Keels_Drawing_ColorFilter</b> object from an <b>Keels_Drawing_Filter</b> object.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Filter Indicates the pointer to an <b>Keels_Drawing_Filter</b> object.
 * @param Keels_Drawing_ColorFilter Indicates the pointer to an <b>Keels_Drawing_ColorFilter</b> object.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_FilterGetColorFilter(Keels_Drawing_Filter*, Keels_Drawing_ColorFilter*);

/**
 * @brief Destroys an <b>Keels_Drawing_Filter</b> object and reclaims the memory occupied by the object.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Filter Indicates the pointer to an <b>Keels_Drawing_Filter</b> object.
 * @since 11
 * @version 1.0
 */
void Keels_Drawing_FilterDestroy(Keels_Drawing_Filter*);

#ifdef __cplusplus
}
#endif
/** @} */
#endif

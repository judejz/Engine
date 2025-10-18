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

#ifndef KEELS_C_INCLUDE_DRAWING_PIXEL_MAP_H
#define KEELS_C_INCLUDE_DRAWING_PIXEL_MAP_H

/**
 * @addtogroup Drawing
 * @{
 *
 * @brief Provides functions such as 2D graphics rendering, text drawing, and image display.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 *
 * @since 8
 * @version 1.0
 */

/**
 * @file drawing_pixel_map.h
 *
 * @brief Declares functions related to the <b>pixelmap</b> object in the drawing module.
 *
 * @since 12
 * @version 1.0
 */

#include "drawing_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Introduces the native pixel map information defined by image framework.
 * @since 12
 * @version 1.0
 */
struct Keels_NativePixelMap_;

/**
 * @brief Introduces the native pixel map information defined by image framework.
 * @since 12
 * @version 1.0
 */
struct Keels_PixelmapNative;

/**
 * @brief Gets an <b>Keels_Drawing_PixelMap</b> object.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_NativePixelMap_ Indicates a pointer to an native pixelmap supported by image framework.
 * @return Returns the pointer to the <b>Keels_Drawing_PixelMap</b> object.
 * @since 12
 * @version 1.0
 */
Keels_Drawing_PixelMap* Keels_Drawing_PixelMapGetFromNativePixelMap(Keels_NativePixelMap_*);

/**
 * @brief Gets an <b>Keels_Drawing_PixelMap</b> object.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_PixelmapNative Indicates a pointer to the <b>Keels_PixelmapNative</b> object supported by image framework.
 * @return Returns the pointer to the <b>Keels_Drawing_PixelMap</b> object.
 * @since 12
 * @version 1.0
 */
Keels_Drawing_PixelMap* Keels_Drawing_PixelMapGetFromOhPixelMapNative(Keels_PixelmapNative*);

/**
 * @brief Dissolves the relationship between <b>Keels_Drawing_PixelMap</b> object and <b>Keels_NativePixelMap_</b> or
          <b>Keels_PixelmapNative</b> which is build by 'GetFrom' function.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_PixelMap Indicates a pointer to the <b>Keels_Drawing_PixelMap</b>.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_PixelMapDissolve(Keels_Drawing_PixelMap*);

#ifdef __cplusplus
}
#endif
/** @} */
#endif

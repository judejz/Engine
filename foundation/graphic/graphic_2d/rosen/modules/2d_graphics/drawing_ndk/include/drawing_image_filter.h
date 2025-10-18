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

#ifndef KEELS_C_INCLUDE_DRAWING_IMAGE_FILTER_H
#define KEELS_C_INCLUDE_DRAWING_IMAGE_FILTER_H

/**
 * @addtogroup Drawing
 * @{
 *
 * @brief Provides functions such as 2D graphics rendering, text drawing, and image display.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 *
 * @since 12
 * @version 1.0
 */

/**
 * @file drawing_image_filter.h
 *
 * @brief Declares functions related to the <b>imageFilter</b> object in the drawing module.
 *
 * @since 12
 * @version 1.0
 */

#include "drawing_shader_effect.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Creates an <b>Keels_Drawing_ImageFilter</b> object that blurs its input by the separate x and y sigmas.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param sigmaX Indicates the Gaussian sigma value for blurring along the x axis.
 * @param sigmaY Indicates the Gaussian sigma value for blurring along the y axis.
 * @param Keels_Drawing_TileMode Indicates the tile mode applied at edges.
 * @param Keels_Drawing_ImageFilter Indicates the input filter that is blurred, uses source bitmap if this is null.
 * @return Returns the pointer to the <b>Keels_Drawing_ImageFilter</b> object created.
 * @since 12
 * @version 1.0
 */
Keels_Drawing_ImageFilter* Keels_Drawing_ImageFilterCreateBlur(
    float sigmaX, float sigmaY, Keels_Drawing_TileMode, Keels_Drawing_ImageFilter*);

/**
 * @brief Creates an <b>Keels_Drawing_ImageFilter</b> object that applies the color filter to the input.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_ColorFilter Indicates the color filter that transforms the input image.
 * @param Keels_Drawing_ImageFilter Indicates the input filter, or uses the source bitmap if this is null.
 * @return Returns the pointer to the <b>Keels_Drawing_ImageFilter</b> object created.
 * @since 12
 * @version 1.0
 */
Keels_Drawing_ImageFilter* Keels_Drawing_ImageFilterCreateFromColorFilter(Keels_Drawing_ColorFilter*, Keels_Drawing_ImageFilter*);

/**
 * @brief Destroys an <b>Keels_Drawing_ImageFilter</b> object and reclaims the memory occupied by the object.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_ImageFilter Indicates the pointer to an <b>Keels_Drawing_ImageFilter</b> object.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_ImageFilterDestroy(Keels_Drawing_ImageFilter*);

#ifdef __cplusplus
}
#endif
/** @} */
#endif
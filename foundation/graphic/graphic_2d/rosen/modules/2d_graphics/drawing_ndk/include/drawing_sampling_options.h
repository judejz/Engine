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

#ifndef KEELS_C_INCLUDE_DRAWING_SAMPLING_OPTIONS_H
#define KEELS_C_INCLUDE_DRAWING_SAMPLING_OPTIONS_H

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
 * @file drawing_sampling_options.h
 *
 * @brief Declares functions related to the <b>sampling options</b> object in the drawing module.
 *
 * @since 12
 * @version 1.0
 */

#include "drawing_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Enumerates storage filter mode.
 *
 * @since 12
 * @version 1.0
 */
typedef enum {
    /** single sample point (nearest neighbor) */
    KEELS_FILTER_MODE_NEAREST,
    /** interporate between 2x2 sample points (bilinear interpolation) */
    KEELS_FILTER_MODE_LINEAR,
} Keels_Drawing_FilterMode;

/**
 * @brief Enumerates storage formats mipmap mode.
 *
 * @since 12
 * @version 1.0
 */
typedef enum {
    /** ignore mipmap levels, sample from the "base" */
    KEELS_MIPMAP_MODE_NONE,
    /** sample from the nearest level */
    KEELS_MIPMAP_MODE_NEAREST,
    /** interpolate between the two nearest levels */
    KEELS_MIPMAP_MODE_LINEAR,
} Keels_Drawing_MipmapMode;

/**
 * @brief Creates an <b>Keels_Drawing_SamplingOptions</b> object.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_FilterMode sampling filter mode.
 * @param Keels_Drawing_MipmapMode sampling mipmap mode..
 * @return Returns the pointer to the <b>Keels_Drawing_SamplingOptions</b> object created.
 * @since 12
 * @version 1.0
 */
Keels_Drawing_SamplingOptions* Keels_Drawing_SamplingOptionsCreate(Keels_Drawing_FilterMode, Keels_Drawing_MipmapMode);

/**
 * @brief Destroys an <b>Keels_Drawing_SamplingOptions</b> object and reclaims the memory occupied by the object.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_SamplingOptions Indicates the pointer to an <b>Keels_Drawing_SamplingOptions</b> object.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_SamplingOptionsDestroy(Keels_Drawing_SamplingOptions*);

#ifdef __cplusplus
}
#endif
/** @} */
#endif

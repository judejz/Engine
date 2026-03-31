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

#ifndef KEELS_C_INCLUDE_DRAWING_REGION_H
#define KEELS_C_INCLUDE_DRAWING_REGION_H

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
 * @file drawing_region.h
 *
 * @brief Declares functions related to the <b>region</b> object in the drawing module.
 *
 * @since 12
 * @version 1.0
 */

#include "drawing_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Enumerates of operations when two regions are combined.
 *
 * @since 12
 * @version 1.0
 */
typedef enum {
    /**
     * Difference operation.
     */
    KEELS_REGION_OP_MODE_DIFFERENCE,
    /**
     * Intersect operation.
     */
    KEELS_REGION_OP_MODE_INTERSECT,
    /**
     * Union operation.
     */
    KEELS_REGION_OP_MODE_UNION,
    /**
     * Xor operation.
     */
    KEELS_REGION_OP_MODE_XOR,
    /**
     * Reverse difference operation.
     */
    KEELS_REGION_OP_MODE_REVERSE_DIFFERENCE,
    /**
     * Replace operation.
     */
    KEELS_REGION_OP_MODE_REPLACE,
} Keels_Drawing_RegionOpMode;

/**
 * @brief Creates an <b>Keels_Drawing_Region</b> object.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @return Returns the pointer to the <b>Keels_Drawing_Region</b> object created.
 * @since 12
 * @version 1.0
 */
Keels_Drawing_Region* Keels_Drawing_RegionCreate(void);

/**
 * @brief Determines whether the region contains the specified coordinates.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param region Indicates the pointer to an <b>Keels_Drawing_Region</b> object.
 * @param int32_t x-coordinate.
 * @param int32_t y-coordinate.
 * @return Returns <b>true</b> if (x, y) is inside region; returns <b>false</b> otherwise.
 * @since 12
 * @version 1.0
 */
bool Keels_Drawing_RegionContains(Keels_Drawing_Region* region, int32_t x, int32_t y);

/**
 * @brief Combines two regions.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param region Indicates the pointer to an <b>Keels_Drawing_Region</b> object.
 * @param dst Indicates the pointer to an <b>Keels_Drawing_Region</b> object.
 * @param op Indicates the operation to apply to combine.
 * @return Returns <b>true</b> if constructed region is not empty; returns <b>false</b> otherwise.
 * @since 12
 * @version 1.0
 */
bool Keels_Drawing_RegionOp(Keels_Drawing_Region* region, const Keels_Drawing_Region* dst, Keels_Drawing_RegionOpMode op);

/**
 * @brief Set the region to the specified rect.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Region Indicates the pointer to an <b>Keels_Drawing_Region</b> object.
 * @param Keels_Drawing_Rect Indicates the pointer to an <b>Keels_Drawing_Rect</b> object.
 * @return Return true if constructed Region is not empty.
 * @since 12
 * @version 1.0
 */
bool Keels_Drawing_RegionSetRect(Keels_Drawing_Region* region, const Keels_Drawing_Rect* rect);

/**
 * @brief Constructs region that matchs outline of path within clip.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param region Indicates the pointer to an <b>Keels_Drawing_Region</b> object.
 * @param path Indicates the pointer to an <b>Keels_Drawing_Path</b> object.
 * @param clip Indicates the pointer to an <b>Keels_Drawing_Region</b> object.
 * @return Returns <b>true</b> if constructed region is not empty; returns <b>false</b> otherwise.
 * @since 12
 * @version 1.0
 */
bool Keels_Drawing_RegionSetPath(Keels_Drawing_Region* region, const Keels_Drawing_Path* path, const Keels_Drawing_Region* clip);

/**
 * @brief Destroys an <b>Keels_Drawing_Region</b> object and reclaims the memory occupied by the object.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_Region Indicates the pointer to an <b>Keels_Drawing_Region</b> object.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_RegionDestroy(Keels_Drawing_Region*);

#ifdef __cplusplus
}
#endif
/** @} */
#endif

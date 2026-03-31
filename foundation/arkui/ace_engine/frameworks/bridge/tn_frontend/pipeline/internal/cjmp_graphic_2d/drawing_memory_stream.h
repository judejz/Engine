/*
 * Copyright (c) 2023 Huawei Device Co., Ltd.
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

#ifndef KEELS_C_INCLUDE_DRAWING_MEMORY_STREAM_H
#define KEELS_C_INCLUDE_DRAWING_MEMORY_STREAM_H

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
 * @file drawing_memory_stream.h
 *
 * @brief Declares functions related to the <b>memoryStream</b> object in the drawing module.
 *
 * @since 12
 * @version 1.0
 */

#include "drawing_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Creates a <b>Keels_Drawing_MemoryStream</b> object.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @return Returns the pointer to the <b>Keels_Drawing_MemoryStream</b> object created.
 * @param data  file path.
 * @param length  Data length.
 * @param copyData  Copy data or not.
 * @since 12
 * @version 1.0
 */
Keels_Drawing_MemoryStream* Keels_Drawing_MemoryStreamCreate(const void* data, size_t length, bool copyData);

/**
 * @brief Destroys an <b>Keels_Drawing_MemoryStream</b> object and reclaims the memory occupied by the object.
 *
 * @syscap SystemCapability.Graphic.Graphic2D.NativeDrawing
 * @param Keels_Drawing_MemoryStream Indicates the pointer to an <b>Keels_Drawing_MemoryStream</b> object.
 * @since 12
 * @version 1.0
 */
void Keels_Drawing_MemoryStreamDestroy(Keels_Drawing_MemoryStream*);

#ifdef __cplusplus
}
#endif
/** @} */
#endif

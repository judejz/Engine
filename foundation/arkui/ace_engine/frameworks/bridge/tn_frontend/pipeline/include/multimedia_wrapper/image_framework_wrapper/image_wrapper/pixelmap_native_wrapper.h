/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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

#ifndef TNFRONTEND_PIPELINEAPIWRAPPER_MULTIMEDIAWRAPPER_IMAGEFRAMEWORKWRAPPER_IMAGEWRAPPER_PIXELMAPNATIVEWRAPPER_H
#define TNFRONTEND_PIPELINEAPIWRAPPER_MULTIMEDIAWRAPPER_IMAGEFRAMEWORKWRAPPER_IMAGEWRAPPER_PIXELMAPNATIVEWRAPPER_H

#include "image_common_wrapper.h"

#ifndef USE_SELF_RENDERING_PIPELINE
#include <multimedia/image_framework/image/pixelmap_native.h>
#else
// [TODO]
// #include "pipeline/internal/cjmp_multimedia/image_framework/image/pixelmap_native.h"
#endif

#ifndef USE_SELF_RENDERING_PIPELINE
#ifdef __cplusplus
extern "C" {
#endif

typedef OH_PixelmapNative Keels_PixelmapNative;

typedef OH_Pixelmap_ImageInfo Keels_Pixelmap_ImageInfo;

static inline Keels_Image_ErrorCode Keels_PixelmapNative_ConvertPixelmapNativeFromNapi(
    napi_env env, napi_value pixelmapNapi, Keels_PixelmapNative** pixelmapNative)
{
    return OH_PixelmapNative_ConvertPixelmapNativeFromNapi(env, pixelmapNapi, pixelmapNative);
}

static inline Keels_Image_ErrorCode Keels_PixelmapImageInfo_Create(Keels_Pixelmap_ImageInfo** info)
{
    return OH_PixelmapImageInfo_Create(info);
}

static inline Keels_Image_ErrorCode Keels_PixelmapNative_GetImageInfo(
    Keels_PixelmapNative* pixelmap, Keels_Pixelmap_ImageInfo* imageInfo)
{
    return OH_PixelmapNative_GetImageInfo(pixelmap, imageInfo);
}

static inline Keels_Image_ErrorCode Keels_PixelmapImageInfo_GetWidth(Keels_Pixelmap_ImageInfo* info, uint32_t* width)
{
    return OH_PixelmapImageInfo_GetWidth(info, width);
}

static inline Keels_Image_ErrorCode Keels_PixelmapImageInfo_GetHeight(Keels_Pixelmap_ImageInfo* info, uint32_t* height)
{
    return OH_PixelmapImageInfo_GetHeight(info, height);
}

static inline Keels_Image_ErrorCode Keels_PixelmapImageInfo_Release(Keels_Pixelmap_ImageInfo* info)
{
    return OH_PixelmapImageInfo_Release(info);
}

static inline Keels_Image_ErrorCode Keels_PixelmapNative_Release(Keels_PixelmapNative* pixelmap)
{
    return OH_PixelmapNative_Release(pixelmap);
}

#ifdef __cplusplus
};
#endif
#endif

#endif // TNFRONTEND_PIPELINEAPIWRAPPER_MULTIMEDIAWRAPPER_IMAGEFRAMEWORKWRAPPER_IMAGEWRAPPER_PIXELMAPNATIVEWRAPPER_H

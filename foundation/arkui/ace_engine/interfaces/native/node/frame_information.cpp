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
#include "frame_information.h"

#include "base/utils/utils.h"

#ifdef __cplusplus
extern "C" {
#endif

Keels_ArkUI_ImageAnimatorFrameInfo* Keels_ArkUI_ImageAnimatorFrameInfo_CreateFromString(char* src)
{
    CHECK_NULL_RETURN(src, nullptr);
    Keels_ArkUI_ImageAnimatorFrameInfo* imageInfo = new Keels_ArkUI_ImageAnimatorFrameInfo;
    imageInfo->src = src;
    imageInfo->drawableDescriptor = nullptr;
    return imageInfo;
}

Keels_ArkUI_ImageAnimatorFrameInfo* Keels_ArkUI_ImageAnimatorFrameInfo_CreateFromDrawableDescriptor(
    Keels_ArkUI_DrawableDescriptor* drawable)
{
    CHECK_NULL_RETURN(drawable, nullptr);
    Keels_ArkUI_ImageAnimatorFrameInfo* imageInfo = new Keels_ArkUI_ImageAnimatorFrameInfo;
    imageInfo->src = "";
    imageInfo->drawableDescriptor = drawable;
    return imageInfo;
}

void Keels_ArkUI_ImageAnimatorFrameInfo_Dispose(Keels_ArkUI_ImageAnimatorFrameInfo* imageInfo)
{
    CHECK_NULL_VOID(imageInfo);
    delete imageInfo;
}

void Keels_ArkUI_ImageAnimatorFrameInfo_SetWidth(Keels_ArkUI_ImageAnimatorFrameInfo* imageInfo, int32_t width)
{
    CHECK_NULL_VOID(imageInfo);
    imageInfo->width = width;
}

int32_t Keels_ArkUI_ImageAnimatorFrameInfo_GetWidth(Keels_ArkUI_ImageAnimatorFrameInfo* imageInfo)
{
    CHECK_NULL_RETURN(imageInfo, 0);
    return imageInfo->width.value_or(0);
}

void Keels_ArkUI_ImageAnimatorFrameInfo_SetHeight(Keels_ArkUI_ImageAnimatorFrameInfo* imageInfo, int32_t height)
{
    CHECK_NULL_VOID(imageInfo);
    imageInfo->height = height;
}

int32_t Keels_ArkUI_ImageAnimatorFrameInfo_GetHeight(Keels_ArkUI_ImageAnimatorFrameInfo* imageInfo)
{
    CHECK_NULL_RETURN(imageInfo, 0);
    return imageInfo->height.value_or(0);
}

void Keels_ArkUI_ImageAnimatorFrameInfo_SetTop(Keels_ArkUI_ImageAnimatorFrameInfo* imageInfo, int32_t top)
{
    CHECK_NULL_VOID(imageInfo);
    imageInfo->top = top;
}

int32_t Keels_ArkUI_ImageAnimatorFrameInfo_GetTop(Keels_ArkUI_ImageAnimatorFrameInfo* imageInfo)
{
    CHECK_NULL_RETURN(imageInfo, 0);
    return imageInfo->top.value_or(0);
}

void Keels_ArkUI_ImageAnimatorFrameInfo_SetLeft(Keels_ArkUI_ImageAnimatorFrameInfo* imageInfo, int32_t left)
{
    CHECK_NULL_VOID(imageInfo);
    imageInfo->left = left;
}

int32_t Keels_ArkUI_ImageAnimatorFrameInfo_GetLeft(Keels_ArkUI_ImageAnimatorFrameInfo* imageInfo)
{
    CHECK_NULL_RETURN(imageInfo, 0);
    return imageInfo->left.value_or(0);
}

void Keels_ArkUI_ImageAnimatorFrameInfo_SetDuration(Keels_ArkUI_ImageAnimatorFrameInfo* imageInfo, int32_t duration)
{
    CHECK_NULL_VOID(imageInfo);
    imageInfo->duration = duration;
}

int32_t Keels_ArkUI_ImageAnimatorFrameInfo_GetDuration(Keels_ArkUI_ImageAnimatorFrameInfo* imageInfo)
{
    CHECK_NULL_RETURN(imageInfo, 0);
    return imageInfo->duration.value_or(0);
}
#ifdef __cplusplus
};
#endif

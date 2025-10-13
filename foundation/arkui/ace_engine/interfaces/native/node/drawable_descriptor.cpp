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

#include <cstdint>

#include "native_type.h"
#include "node_extened.h"

#include "base/utils/utils.h"

#ifdef __cplusplus
extern "C" {
#endif

CJMP_ArkUI_DrawableDescriptor* CJMP_ArkUI_DrawableDescriptor_CreateFromPixelMap(CJMP_PixelmapNativeHandle pixelMap)
{
    CHECK_NULL_RETURN(pixelMap, nullptr);
    CJMP_ArkUI_DrawableDescriptor* drawableDescriptor =
        new CJMP_ArkUI_DrawableDescriptor { nullptr, nullptr, 0, nullptr, nullptr, nullptr, nullptr };
    drawableDescriptor->pixelMap = pixelMap;
    drawableDescriptor->drawableDescriptor =
        std::make_shared<OHOS::Ace::Napi::DrawableDescriptor>(pixelMap->GetInnerPixelmap());
    return drawableDescriptor;
}

CJMP_ArkUI_DrawableDescriptor* CJMP_ArkUI_DrawableDescriptor_CreateFromAnimatedPixelMap(
    CJMP_PixelmapNativeHandle* array, int32_t size)
{
    CHECK_NULL_RETURN(array, nullptr);
    CJMP_ArkUI_DrawableDescriptor* drawableDescriptor =
        new CJMP_ArkUI_DrawableDescriptor { nullptr, nullptr, 0, nullptr, nullptr, nullptr, nullptr };
    drawableDescriptor->pixelMapArray = array;
    drawableDescriptor->size = size;
    std::vector<std::shared_ptr<OHOS::Media::PixelMap>> pixelMapList;
    for (int32_t index = 0; index < size; index++) {
        if (!array[index]) {
            continue;
        }
        pixelMapList.push_back(array[index]->GetInnerPixelmap());
    }
    int32_t duration = -1;
    int32_t iteration = 1;
    drawableDescriptor->animatedDrawableDescriptor =
        std::make_shared<OHOS::Ace::Napi::AnimatedDrawableDescriptor>(pixelMapList, duration, iteration);
    return drawableDescriptor;
}

void CJMP_ArkUI_DrawableDescriptor_Dispose(CJMP_ArkUI_DrawableDescriptor* drawableDescriptor)
{
    delete drawableDescriptor;
}

CJMP_PixelmapNativeHandle CJMP_ArkUI_DrawableDescriptor_GetStaticPixelMap(CJMP_ArkUI_DrawableDescriptor* drawableDescriptor)
{
    CHECK_NULL_RETURN(drawableDescriptor, nullptr);
    return drawableDescriptor->pixelMap;
}

CJMP_PixelmapNativeHandle* CJMP_ArkUI_DrawableDescriptor_GetAnimatedPixelMapArray(
    CJMP_ArkUI_DrawableDescriptor* drawableDescriptor)
{
    CHECK_NULL_RETURN(drawableDescriptor, nullptr);
    return drawableDescriptor->pixelMapArray;
}

int32_t CJMP_ArkUI_DrawableDescriptor_GetAnimatedPixelMapArraySize(CJMP_ArkUI_DrawableDescriptor* drawableDescriptor)
{
    CHECK_NULL_RETURN(drawableDescriptor, 0);
    return drawableDescriptor->size;
}

void CJMP_ArkUI_DrawableDescriptor_SetAnimationDuration(CJMP_ArkUI_DrawableDescriptor* drawableDescriptor, int32_t duration)
{
    CHECK_NULL_VOID(drawableDescriptor);
    CHECK_NULL_VOID(drawableDescriptor->animatedDrawableDescriptor);
    drawableDescriptor->animatedDrawableDescriptor->SetDuration(duration);
}

int32_t CJMP_ArkUI_DrawableDescriptor_GetAnimationDuration(CJMP_ArkUI_DrawableDescriptor* drawableDescriptor)
{
    CHECK_NULL_RETURN(drawableDescriptor, -1);
    CHECK_NULL_RETURN(drawableDescriptor->animatedDrawableDescriptor, -1);
    return drawableDescriptor->animatedDrawableDescriptor->GetDuration();
}

void CJMP_ArkUI_DrawableDescriptor_SetAnimationIteration(CJMP_ArkUI_DrawableDescriptor* drawableDescriptor, int32_t iteration)
{
    CHECK_NULL_VOID(drawableDescriptor);
    CHECK_NULL_VOID(drawableDescriptor->animatedDrawableDescriptor);
    drawableDescriptor->animatedDrawableDescriptor->SetIterations(iteration);
}

int32_t CJMP_ArkUI_DrawableDescriptor_GetAnimationIteration(CJMP_ArkUI_DrawableDescriptor* drawableDescriptor)
{
    CHECK_NULL_RETURN(drawableDescriptor, 1);
    CHECK_NULL_RETURN(drawableDescriptor->animatedDrawableDescriptor, 1);
    return drawableDescriptor->animatedDrawableDescriptor->GetIterations();
}

#ifdef __cplusplus
};
#endif

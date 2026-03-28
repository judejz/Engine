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

#ifndef TNFRONTEND_PIPELINEAPIWRAPPER_ARKUIWRAPPER_DRAWABLEDESCRIPTORWRAPPER_H
#define TNFRONTEND_PIPELINEAPIWRAPPER_ARKUIWRAPPER_DRAWABLEDESCRIPTORWRAPPER_H

#include "../multimedia_wrapper/image_framework_wrapper/image_wrapper/pixelmap_native_wrapper.h"
#include "native_type_wrapper.h"

#ifndef USE_SELF_RENDERING_PIPELINE
#include <arkui/drawable_descriptor.h>
#else
#include "pipeline/internal/cjmp_arkui/drawable_descriptor.h"
#endif

#ifndef USE_SELF_RENDERING_PIPELINE
#ifdef __cplusplus
extern "C" {
#endif

typedef ArkUI_DrawableDescriptor Keels_ArkUI_DrawableDescriptor;

typedef Keels_PixelmapNative* Keels_OH_PixelmapNativeHandle;

static inline Keels_ArkUI_DrawableDescriptor* Keels_ArkUI_DrawableDescriptor_CreateFromPixelMap(
    Keels_OH_PixelmapNativeHandle pixelMap)
{
    return OH_ArkUI_DrawableDescriptor_CreateFromPixelMap(pixelMap);
}

#ifdef __cplusplus
};
#endif
#endif

#endif // TNFRONTEND_PIPELINEAPIWRAPPER_ARKUIWRAPPER_DRAWABLEDESCRIPTORWRAPPER_H

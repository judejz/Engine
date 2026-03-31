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

#ifndef TNFRONTEND_PIPELINEAPIWRAPPER_ARKUIWRAPPER_UIINPUTEVENTWRAPPER_H
#define TNFRONTEND_PIPELINEAPIWRAPPER_ARKUIWRAPPER_UIINPUTEVENTWRAPPER_H

#include "native_type_wrapper.h"

#ifndef USE_SELF_RENDERING_PIPELINE
#include <arkui/ui_input_event.h>
#else
#include "pipeline/internal/cjmp_arkui/ui_input_event.h"
#endif

#ifndef USE_SELF_RENDERING_PIPELINE
#ifdef __cplusplus
extern "C" {
#endif

typedef ArkUI_UIInputEvent Keels_ArkUI_UIInputEvent;

static inline int32_t Keels_ArkUI_PointerEvent_SetStopPropagation(
    const Keels_ArkUI_UIInputEvent* event, bool stopPropagation)
{
    return OH_ArkUI_PointerEvent_SetStopPropagation(event, stopPropagation);
}

static inline float Keels_ArkUI_PointerEvent_GetX(const Keels_ArkUI_UIInputEvent* event)
{
    return OH_ArkUI_PointerEvent_GetX(event);
}

static inline float Keels_ArkUI_PointerEvent_GetY(const Keels_ArkUI_UIInputEvent* event)
{
    return OH_ArkUI_PointerEvent_GetY(event);
}

static inline float Keels_ArkUI_PointerEvent_GetWindowX(const Keels_ArkUI_UIInputEvent* event)
{
    return OH_ArkUI_PointerEvent_GetWindowX(event);
}

static inline float Keels_ArkUI_PointerEvent_GetWindowY(const Keels_ArkUI_UIInputEvent* event)
{
    return OH_ArkUI_PointerEvent_GetWindowY(event);
}

static inline float Keels_ArkUI_PointerEvent_GetDisplayX(const Keels_ArkUI_UIInputEvent* event)
{
    return OH_ArkUI_PointerEvent_GetDisplayX(event);
}

static inline float Keels_ArkUI_PointerEvent_GetDisplayY(const Keels_ArkUI_UIInputEvent* event)
{
    return OH_ArkUI_PointerEvent_GetDisplayY(event);
}

static inline int32_t Keels_ArkUI_UIInputEvent_GetAction(const Keels_ArkUI_UIInputEvent* event)
{
    return OH_ArkUI_UIInputEvent_GetAction(event);
}

#ifdef __cplusplus
};
#endif
#endif

#endif // TNFRONTEND_PIPELINEAPIWRAPPER_ARKUIWRAPPER_UIINPUTEVENTWRAPPER_H

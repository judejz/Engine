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

#ifndef TNFRONTEND_PIPELINEAPIWRAPPER_ARKUIWRAPPER_NATIVEINTERFACEWRAPPER_H
#define TNFRONTEND_PIPELINEAPIWRAPPER_ARKUIWRAPPER_NATIVEINTERFACEWRAPPER_H

#ifndef USE_SELF_RENDERING_PIPELINE
// using system native rendering pipeline
#include <arkui/native_interface.h>
#define KEELS_GET_NATIVE_NODE_API(api) OH_ArkUI_GetModuleInterface(ARKUI_NATIVE_NODE, ArkUI_NativeNodeAPI_1, api);
#define KEELS_GET_NATIVE_GESTURE_API(api) \
    OH_ArkUI_GetModuleInterface(ARKUI_NATIVE_GESTURE, ArkUI_NativeGestureAPI_1, api);
#else
// using self rendering pipeline
#include "pipeline/internal/cjmp_arkui/native_interface.h"
#define KEELS_GET_NATIVE_NODE_API(api) \
    OH_ArkUI_GetModuleInterface(KEELS_ARKUI_NATIVE_NODE, Keels_ArkUI_NativeNodeAPI_1, api);
#define KEELS_GET_NATIVE_GESTURE_API(api) \
    OH_ArkUI_GetModuleInterface(KEELS_ARKUI_GESTURE_NODE, Keels_ArkUI_NativeGestureAPI_1, api);
#endif

#endif // TNFRONTEND_PIPELINEAPIWRAPPER_ARKUIWRAPPER_NATIVEINTERFACEWRAPPER_H

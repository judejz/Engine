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

#ifndef TNFRONTEND_PIPELINEAPIWRAPPER_ARKUIWRAPPER_NATIVEGESTUREWRAPPER_H
#define TNFRONTEND_PIPELINEAPIWRAPPER_ARKUIWRAPPER_NATIVEGESTUREWRAPPER_H

#include "native_type_wrapper.h"
#include "ui_input_event_wrapper.h"

#ifndef USE_SELF_RENDERING_PIPELINE
#include <arkui/native_gesture.h>
#else
#include "pipeline/internal/cjmp_arkui/native_gesture.h"
#endif

#ifndef USE_SELF_RENDERING_PIPELINE
#ifdef __cplusplus
extern "C" {
#endif

typedef ArkUI_NativeGestureAPI_1 Keels_ArkUI_NativeGestureAPI_1;
typedef ArkUI_GestureRecognizer Keels_ArkUI_GestureRecognizer;

typedef ArkUI_GestureEventActionTypeMask Keels_ArkUI_GestureEventActionTypeMask;
typedef ArkUI_GestureEventActionType Keels_ArkUI_GestureEventActionType;
const Keels_ArkUI_GestureEventActionType KEELS_GESTURE_EVENT_ACTION_ACCEPT = GESTURE_EVENT_ACTION_ACCEPT;
const Keels_ArkUI_GestureEventActionType KEELS_GESTURE_EVENT_ACTION_UPDATE = GESTURE_EVENT_ACTION_UPDATE;
const Keels_ArkUI_GestureEventActionType KEELS_GESTURE_EVENT_ACTION_END = GESTURE_EVENT_ACTION_END;
const Keels_ArkUI_GestureEventActionType KEELS_GESTURE_EVENT_ACTION_CANCEL = GESTURE_EVENT_ACTION_CANCEL;

typedef ArkUI_GestureEvent Keels_ArkUI_GestureEvent;

typedef ArkUI_GesturePriority Keels_ArkUI_GesturePriority;
const Keels_ArkUI_GesturePriority KEELS_NORMAL = NORMAL;
const Keels_ArkUI_GesturePriority KEELS_PRIORITY = PRIORITY;
const Keels_ArkUI_GesturePriority KEELS_PARALLEL = PARALLEL;

typedef ArkUI_GestureMask Keels_ArkUI_GestureMask;
const Keels_ArkUI_GestureMask KEELS_NORMAL_GESTURE_MASK = NORMAL_GESTURE_MASK;
const Keels_ArkUI_GestureMask KEELS_IGNORE_INTERNAL_GESTURE_MASK = IGNORE_INTERNAL_GESTURE_MASK;

typedef ArkUI_GestureDirectionMask Keels_ArkUI_GestureDirectionMask;
typedef ArkUI_GestureDirection Keels_ArkUI_GestureDirection;
const Keels_ArkUI_GestureDirection KEELS_GESTURE_DIRECTION_ALL = GESTURE_DIRECTION_ALL;
const Keels_ArkUI_GestureDirection KEELS_GESTURE_DIRECTION_HORIZONTAL = GESTURE_DIRECTION_HORIZONTAL;
const Keels_ArkUI_GestureDirection KEELS_GESTURE_DIRECTION_VERTICAL = GESTURE_DIRECTION_VERTICAL;
const Keels_ArkUI_GestureDirection KEELS_GESTURE_DIRECTION_LEFT = GESTURE_DIRECTION_LEFT;
const Keels_ArkUI_GestureDirection KEELS_GESTURE_DIRECTION_RIGHT = GESTURE_DIRECTION_RIGHT;
const Keels_ArkUI_GestureDirection KEELS_GESTURE_DIRECTION_UP = GESTURE_DIRECTION_UP;
const Keels_ArkUI_GestureDirection KEELS_GESTURE_DIRECTION_DOWN = GESTURE_DIRECTION_DOWN;
const Keels_ArkUI_GestureDirection KEELS_GESTURE_DIRECTION_NONE = GESTURE_DIRECTION_NONE;

static inline Keels_ArkUI_NodeHandle Keels_ArkUI_GestureEvent_GetNode(const Keels_ArkUI_GestureEvent* event)
{
    return OH_ArkUI_GestureEvent_GetNode(event);
}

static inline Keels_ArkUI_GestureEventActionType Keels_ArkUI_GestureEvent_GetActionType(
    const Keels_ArkUI_GestureEvent* event)
{
    return OH_ArkUI_GestureEvent_GetActionType(event);
}

static inline const Keels_ArkUI_UIInputEvent* Keels_ArkUI_GestureEvent_GetRawInputEvent(
    const Keels_ArkUI_GestureEvent* event)
{
    return OH_ArkUI_GestureEvent_GetRawInputEvent(event);
}

#ifdef __cplusplus
};
#endif
#endif

#endif // TNFRONTEND_PIPELINEAPIWRAPPER_ARKUIWRAPPER_NATIVEGESTUREWRAPPER_H

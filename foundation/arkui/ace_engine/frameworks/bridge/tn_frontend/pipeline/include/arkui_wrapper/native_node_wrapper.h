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

#ifndef TNFRONTEND_PIPELINEAPIWRAPPER_ARKUIWRAPPER_NATIVENODEWRAPPER_H
#define TNFRONTEND_PIPELINEAPIWRAPPER_ARKUIWRAPPER_NATIVENODEWRAPPER_H

#include "native_type_wrapper.h"

#ifndef USE_SELF_RENDERING_PIPELINE
#include <arkui/native_node.h>
#else
#include "pipeline/internal/cjmp_arkui/native_node.h"
#endif

#ifndef USE_SELF_RENDERING_PIPELINE
#ifdef __cplusplus
extern "C" {
#endif

typedef ArkUI_NodeType Keels_ArkUI_NodeType;
const Keels_ArkUI_NodeType KEELS_ARKUI_NODE_BUTTON = ARKUI_NODE_BUTTON;
const Keels_ArkUI_NodeType KEELS_ARKUI_NODE_IMAGE = ARKUI_NODE_IMAGE;
const Keels_ArkUI_NodeType KEELS_ARKUI_NODE_LIST = ARKUI_NODE_LIST;
const Keels_ArkUI_NodeType KEELS_ARKUI_NODE_LIST_ITEM = ARKUI_NODE_LIST_ITEM;
const Keels_ArkUI_NodeType KEELS_ARKUI_NODE_STACK = ARKUI_NODE_STACK;
const Keels_ArkUI_NodeType KEELS_ARKUI_NODE_CUSTOM = ARKUI_NODE_CUSTOM;
const Keels_ArkUI_NodeType KEELS_ARKUI_NODE_SWIPER = ARKUI_NODE_SWIPER;
const Keels_ArkUI_NodeType KEELS_ARKUI_NODE_SCROLL = ARKUI_NODE_SCROLL;
const Keels_ArkUI_NodeType KEELS_ARKUI_NODE_TEXT = ARKUI_NODE_TEXT;
const Keels_ArkUI_NodeType KEELS_ARKUI_NODE_TEXT_INPUT = ARKUI_NODE_TEXT_INPUT;
const Keels_ArkUI_NodeType KEELS_ARKUI_NODE_TEXT_AREA = ARKUI_NODE_TEXT_AREA;
const Keels_ArkUI_NodeType KEELS_ARKUI_NODE_UNDEFINED = ARKUI_NODE_UNDEFINED;

typedef ArkUI_NodeAttributeType Keels_ArkUI_NodeAttributeType;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_ACCESSIBILITY_MODE = NODE_ACCESSIBILITY_MODE;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_ACCESSIBILITY_ROLE = NODE_ACCESSIBILITY_ROLE;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_ACCESSIBILITY_TEXT = NODE_ACCESSIBILITY_TEXT;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_ALIGNMENT = NODE_ALIGNMENT;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_BACKGROUND_COLOR = NODE_BACKGROUND_COLOR;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_BACKGROUND_IMAGE = NODE_BACKGROUND_IMAGE;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_BORDER_COLOR = NODE_BORDER_COLOR;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_BORDER_RADIUS = NODE_BORDER_RADIUS;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_BORDER_STYLE = NODE_BORDER_STYLE;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_BORDER_WIDTH = NODE_BORDER_WIDTH;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_CLIP = NODE_CLIP;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_HEIGHT = NODE_HEIGHT;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_HIT_TEST_BEHAVIOR = NODE_HIT_TEST_BEHAVIOR;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_IMAGE_ALT = NODE_IMAGE_ALT;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_IMAGE_DRAGGABLE = NODE_IMAGE_DRAGGABLE;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_IMAGE_OBJECT_FIT = NODE_IMAGE_OBJECT_FIT;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_IMAGE_SRC = NODE_IMAGE_SRC;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_LINEAR_GRADIENT = NODE_LINEAR_GRADIENT;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_LIST_CACHED_COUNT = NODE_LIST_CACHED_COUNT;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_LIST_DIRECTION = NODE_LIST_DIRECTION;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_LIST_INITIAL_INDEX = NODE_LIST_INITIAL_INDEX;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_LIST_LANES = NODE_LIST_LANES;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_LIST_NODE_ADAPTER = NODE_LIST_NODE_ADAPTER;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_LIST_SCROLL_TO_INDEX = NODE_LIST_SCROLL_TO_INDEX;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_LIST_SPACE = NODE_LIST_SPACE;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_LIST_STICKY = NODE_LIST_STICKY;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_MARGIN = NODE_MARGIN;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_OPACITY = NODE_OPACITY;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_PADDING = NODE_PADDING;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_RADIAL_GRADIENT = NODE_RADIAL_GRADIENT;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_SCROLL_BAR_DISPLAY_MODE = NODE_SCROLL_BAR_DISPLAY_MODE;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_SCROLL_EDGE_EFFECT = NODE_SCROLL_EDGE_EFFECT;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_SCROLL_ENABLE_SCROLL_INTERACTION = NODE_SCROLL_ENABLE_SCROLL_INTERACTION;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_SCROLL_NESTED_SCROLL = NODE_SCROLL_NESTED_SCROLL;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_SCROLL_OFFSET = NODE_SCROLL_OFFSET;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_SCROLL_SCROLL_DIRECTION = NODE_SCROLL_SCROLL_DIRECTION;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_SWIPER_SWIPE_TO_INDEX = NODE_SWIPER_SWIPE_TO_INDEX;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_SWIPER_CURVE = NODE_SWIPER_CURVE;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_SWIPER_INDEX = NODE_SWIPER_INDEX;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_SWIPER_LOOP = NODE_SWIPER_LOOP;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_SWIPER_DURATION = NODE_SWIPER_DURATION;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_SWIPER_INTERVAL = NODE_SWIPER_INTERVAL;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_SWIPER_VERTICAL = NODE_SWIPER_VERTICAL;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_SWIPER_AUTO_PLAY = NODE_SWIPER_AUTO_PLAY;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_SWIPER_SHOW_INDICATOR = NODE_SWIPER_SHOW_INDICATOR;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_SWIPER_DISABLE_SWIPE = NODE_SWIPER_DISABLE_SWIPE;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_POSITION = NODE_POSITION;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_SCROLL_FRICTION = NODE_SCROLL_FRICTION;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_TEXT_CONTENT_WITH_STYLED_STRING = NODE_TEXT_CONTENT_WITH_STYLED_STRING;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_TRANSLATE = NODE_TRANSLATE;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_WIDTH = NODE_WIDTH;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_VISIBILITY = NODE_VISIBILITY;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_Z_INDEX = NODE_Z_INDEX;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_BLUR = NODE_BLUR;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_TRANSFORM = NODE_TRANSFORM;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_TRANSFORM_CENTER = NODE_TRANSFORM_CENTER;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_FOCUS_STATUS = NODE_FOCUS_STATUS;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_ENABLED = NODE_ENABLED;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_TEXT_INPUT_TEXT = NODE_TEXT_INPUT_TEXT;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_TEXT_INPUT_PLACEHOLDER = NODE_TEXT_INPUT_PLACEHOLDER;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_TEXT_INPUT_MAX_LENGTH = NODE_TEXT_INPUT_MAX_LENGTH;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_TEXT_INPUT_PLACEHOLDER_FONT = NODE_TEXT_INPUT_PLACEHOLDER_FONT;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_TEXT_INPUT_PLACEHOLDER_COLOR = NODE_TEXT_INPUT_PLACEHOLDER_COLOR;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_TEXT_INPUT_ENTER_KEY_TYPE = NODE_TEXT_INPUT_ENTER_KEY_TYPE;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_TEXT_INPUT_TYPE = NODE_TEXT_INPUT_TYPE;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_TEXT_AREA_TEXT = NODE_TEXT_AREA_TEXT;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_TEXT_AREA_PLACEHOLDER = NODE_TEXT_AREA_PLACEHOLDER;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_TEXT_AREA_MAX_LENGTH = NODE_TEXT_AREA_MAX_LENGTH;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_TEXT_AREA_PLACEHOLDER_FONT = NODE_TEXT_AREA_PLACEHOLDER_FONT;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_TEXT_AREA_PLACEHOLDER_COLOR = NODE_TEXT_AREA_PLACEHOLDER_COLOR;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_TEXT_AREA_ENTER_KEY_TYPE = NODE_TEXT_AREA_ENTER_KEY_TYPE;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_TEXT_AREA_TYPE = NODE_TEXT_AREA_TYPE;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_FONT_SIZE = NODE_FONT_SIZE;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_TEXT_ALIGN = NODE_TEXT_ALIGN;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_FONT_COLOR = NODE_FONT_COLOR;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_FONT_WEIGHT = NODE_FONT_WEIGHT;
const Keels_ArkUI_NodeAttributeType KEELS_NODE_TEXT_LINE_HEIGHT = NODE_TEXT_LINE_HEIGHT;

typedef ArkUI_NodeEventType Keels_ArkUI_NodeEventType;
const Keels_ArkUI_NodeEventType KEELS_NODE_EVENT_ON_APPEAR = NODE_EVENT_ON_APPEAR;
const Keels_ArkUI_NodeEventType KEELS_NODE_EVENT_ON_ATTACH = NODE_EVENT_ON_ATTACH;
const Keels_ArkUI_NodeEventType KEELS_NODE_ON_CLICK = NODE_ON_CLICK;
const Keels_ArkUI_NodeEventType KEELS_NODE_SWIPER_EVENT_ON_CONTENT_DID_SCROLL = NODE_SWIPER_EVENT_ON_CONTENT_DID_SCROLL;
const Keels_ArkUI_NodeEventType KEELS_NODE_SWIPER_EVENT_ON_CHANGE = NODE_SWIPER_EVENT_ON_CHANGE;
const Keels_ArkUI_NodeEventType KEELS_NODE_SWIPER_EVENT_ON_ANIMATION_START = NODE_SWIPER_EVENT_ON_ANIMATION_START;
const Keels_ArkUI_NodeEventType KEELS_NODE_SWIPER_EVENT_ON_ANIMATION_END = NODE_SWIPER_EVENT_ON_ANIMATION_END;
const Keels_ArkUI_NodeEventType KEELS_NODE_SWIPER_EVENT_ON_GESTURE_SWIPE = NODE_SWIPER_EVENT_ON_GESTURE_SWIPE;
const Keels_ArkUI_NodeEventType KEELS_NODE_SCROLL_EVENT_ON_SCROLL = NODE_SCROLL_EVENT_ON_SCROLL;
const Keels_ArkUI_NodeEventType KEELS_NODE_SCROLL_EVENT_ON_SCROLL_START = NODE_SCROLL_EVENT_ON_SCROLL_START;
const Keels_ArkUI_NodeEventType KEELS_NODE_SCROLL_EVENT_ON_SCROLL_STOP = NODE_SCROLL_EVENT_ON_SCROLL_STOP;
const Keels_ArkUI_NodeEventType KEELS_NODE_IMAGE_ON_COMPLETE = NODE_IMAGE_ON_COMPLETE;
const Keels_ArkUI_NodeEventType KEELS_NODE_IMAGE_ON_ERROR = NODE_IMAGE_ON_ERROR;
const Keels_ArkUI_NodeEventType KEELS_NODE_LIST_ON_DID_SCROLL = NODE_LIST_ON_DID_SCROLL;
const Keels_ArkUI_NodeEventType KEELS_NODE_LIST_ON_SCROLL_INDEX = NODE_LIST_ON_SCROLL_INDEX;
const Keels_ArkUI_NodeEventType KEELS_NODE_NODE_ON_BLUR = NODE_ON_BLUR;
const Keels_ArkUI_NodeEventType KEELS_NODE_NODE_ON_FOCUS = NODE_ON_FOCUS;
const Keels_ArkUI_NodeEventType KEELS_NODE_TEXT_INPUT_ON_CHANGE = NODE_TEXT_INPUT_ON_CHANGE;
const Keels_ArkUI_NodeEventType KEELS_NODE_TEXT_INPUT_ON_SUBMIT = NODE_TEXT_INPUT_ON_SUBMIT;
const Keels_ArkUI_NodeEventType KEELS_NODE_TEXT_AREA_ON_CHANGE = NODE_TEXT_AREA_ON_CHANGE;
const Keels_ArkUI_NodeEventType KEELS_NODE_TEXT_AREA_ON_SUBMIT = NODE_TEXT_AREA_ON_SUBMIT;
const Keels_ArkUI_NodeEventType KEELS_NODE_SCROLL_EVENT_ON_REACH_START = NODE_SCROLL_EVENT_ON_REACH_START;
const Keels_ArkUI_NodeEventType KEELS_NODE_SCROLL_EVENT_ON_REACH_END = NODE_SCROLL_EVENT_ON_REACH_END;
const Keels_ArkUI_NodeEventType KEELS_NODE_TOUCH_EVENT = NODE_TOUCH_EVENT;

typedef ArkUI_ScrollNestedMode Keels_ArkUI_ScrollNestedMode;
const Keels_ArkUI_ScrollNestedMode KEELS_ARKUI_SCROLL_NESTED_MODE_SELF_ONLY = ARKUI_SCROLL_NESTED_MODE_SELF_ONLY;
const Keels_ArkUI_ScrollNestedMode KEELS_ARKUI_SCROLL_NESTED_MODE_SELF_FIRST = ARKUI_SCROLL_NESTED_MODE_SELF_FIRST;
const Keels_ArkUI_ScrollNestedMode KEELS_ARKUI_SCROLL_NESTED_MODE_PARENT_FIRST = ARKUI_SCROLL_NESTED_MODE_PARENT_FIRST;
const Keels_ArkUI_ScrollNestedMode KEELS_ARKUI_SCROLL_NESTED_MODE_PARALLEL = ARKUI_SCROLL_NESTED_MODE_PARALLEL;

typedef ArkUI_NodeAdapterEventType Keels_ArkUI_NodeAdapterEventType;
const Keels_ArkUI_NodeAdapterEventType KEELS_NODE_ADAPTER_EVENT_WILL_ATTACH_TO_NODE =
    NODE_ADAPTER_EVENT_WILL_ATTACH_TO_NODE;
const Keels_ArkUI_NodeAdapterEventType KEELS_NODE_ADAPTER_EVENT_WILL_DETACH_FROM_NODE =
    NODE_ADAPTER_EVENT_WILL_DETACH_FROM_NODE;
const Keels_ArkUI_NodeAdapterEventType KEELS_NODE_ADAPTER_EVENT_ON_GET_NODE_ID = NODE_ADAPTER_EVENT_ON_GET_NODE_ID;
const Keels_ArkUI_NodeAdapterEventType KEELS_NODE_ADAPTER_EVENT_ON_ADD_NODE_TO_ADAPTER =
    NODE_ADAPTER_EVENT_ON_ADD_NODE_TO_ADAPTER;
const Keels_ArkUI_NodeAdapterEventType KEELS_NODE_ADAPTER_EVENT_ON_REMOVE_NODE_FROM_ADAPTER =
    NODE_ADAPTER_EVENT_ON_REMOVE_NODE_FROM_ADAPTER;

typedef ArkUI_AttributeItem Keels_ArkUI_AttributeItem;
typedef ArkUI_NativeNodeAPI_1 Keels_ArkUI_NativeNodeAPI_1;
typedef ArkUI_NodeEvent Keels_ArkUI_NodeEvent;
typedef ArkUI_NodeComponentEvent Keels_ArkUI_NodeComponentEvent;
typedef ArkUI_NodeAdapterHandle Keels_ArkUI_NodeAdapterHandle;
typedef ArkUI_NodeAdapterEvent Keels_ArkUI_NodeAdapterEvent;
typedef ArkUI_StringAsyncEvent Keels_ArkUI_StringAsyncEvent;
typedef ArkUI_UIInputEvent Keels_ArkUI_UIInputEvent;

static inline Keels_ArkUI_NodeComponentEvent* Keels_ArkUI_NodeEvent_GetNodeComponentEvent(Keels_ArkUI_NodeEvent* event)
{
    return OH_ArkUI_NodeEvent_GetNodeComponentEvent(event);
}

static inline Keels_ArkUI_NodeHandle Keels_ArkUI_NodeEvent_GetNodeHandle(Keels_ArkUI_NodeEvent* event)
{
    return OH_ArkUI_NodeEvent_GetNodeHandle(event);
}

static inline Keels_ArkUI_NodeEventType Keels_ArkUI_NodeEvent_GetEventType(Keels_ArkUI_NodeEvent* event)
{
    return OH_ArkUI_NodeEvent_GetEventType(event);
}

static inline int32_t Keels_ArkUI_NodeEvent_GetTargetId(Keels_ArkUI_NodeEvent* event)
{
    return OH_ArkUI_NodeEvent_GetTargetId(event);
}

static inline Keels_ArkUI_NodeAdapterHandle Keels_ArkUI_NodeAdapter_Create(void)
{
    return OH_ArkUI_NodeAdapter_Create();
}

static inline void Keels_ArkUI_NodeAdapter_UnregisterEventReceiver(Keels_ArkUI_NodeAdapterHandle handle)
{
    return OH_ArkUI_NodeAdapter_UnregisterEventReceiver(handle);
}

static inline void Keels_ArkUI_NodeAdapter_Dispose(Keels_ArkUI_NodeAdapterHandle handle)
{
    return OH_ArkUI_NodeAdapter_Dispose(handle);
}

static inline int32_t Keels_ArkUI_NodeAdapter_RegisterEventReceiver(
    Keels_ArkUI_NodeAdapterHandle handle, void* userData, void (*receiver)(Keels_ArkUI_NodeAdapterEvent* event))
{
    return OH_ArkUI_NodeAdapter_RegisterEventReceiver(handle, userData, receiver);
}

static inline int32_t Keels_ArkUI_NodeAdapter_SetTotalNodeCount(Keels_ArkUI_NodeAdapterHandle handle, uint32_t size)
{
    return OH_ArkUI_NodeAdapter_SetTotalNodeCount(handle, size);
}

static inline void* Keels_ArkUI_NodeAdapterEvent_GetUserData(Keels_ArkUI_NodeAdapterEvent* event)
{
    return OH_ArkUI_NodeAdapterEvent_GetUserData(event);
}

static inline Keels_ArkUI_NodeAdapterEventType Keels_ArkUI_NodeAdapterEvent_GetType(Keels_ArkUI_NodeAdapterEvent* event)
{
    return OH_ArkUI_NodeAdapterEvent_GetType(event);
}

static inline uint32_t Keels_ArkUI_NodeAdapterEvent_GetItemIndex(Keels_ArkUI_NodeAdapterEvent* event)
{
    return OH_ArkUI_NodeAdapterEvent_GetItemIndex(event);
}

static inline int32_t Keels_ArkUI_NodeAdapterEvent_SetNodeId(Keels_ArkUI_NodeAdapterEvent* event, int32_t id)
{
    return OH_ArkUI_NodeAdapterEvent_SetNodeId(event, id);
}

static inline int32_t Keels_ArkUI_NodeAdapterEvent_SetItem(
    Keels_ArkUI_NodeAdapterEvent* event, Keels_ArkUI_NodeHandle node)
{
    return OH_ArkUI_NodeAdapterEvent_SetItem(event, node);
}

static inline int32_t Keels_OH_ArkUI_NodeUtils_GetPositionWithTranslateInScreen(
    Keels_ArkUI_NodeHandle node, Keels_ArkUI_IntOffset* translateOffset)
{
    return OH_ArkUI_NodeUtils_GetPositionWithTranslateInScreen(node, translateOffset);
}

static inline Keels_ArkUI_StringAsyncEvent* Keels_OH_ArkUI_NodeEvent_GetStringAsyncEvent(Keels_ArkUI_NodeEvent* event)
{
    return OH_ArkUI_NodeEvent_GetStringAsyncEvent(event);
}

static inline int32_t Keels_ArkUI_NodeAdapter_ReloadAllItems(Keels_ArkUI_NodeAdapterHandle handle)
{
    return OH_ArkUI_NodeAdapter_ReloadAllItems(handle);
}

static inline Keels_ArkUI_UIInputEvent* Keels_ArkUI_NodeEvent_GetInputEvent(Keels_ArkUI_NodeEvent* event)
{
    return OH_ArkUI_NodeEvent_GetInputEvent(event);
}

#ifdef __cplusplus
};
#endif
#endif

#endif // TNFRONTEND_PIPELINEAPIWRAPPER_ARKUIWRAPPER_NATIVENODEWRAPPER_H

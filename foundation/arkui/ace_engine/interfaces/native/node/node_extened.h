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

#ifndef CJMP_FOUNDATION_ACE_FRAMEWORKS_CORE_INTERFACES_NATIVE_NODE_NODE_EXTENED_H
#define CJMP_FOUNDATION_ACE_FRAMEWORKS_CORE_INTERFACES_NATIVE_NODE_NODE_EXTENED_H

#include "drawable_descriptor.h"
#include "native_node.h"
#include "native_type.h"
#include "resource.h"

#include "frameworks/core/interfaces/arkoala/arkoala_api.h"
#include "interfaces/inner_api/drawable_descriptor/drawable_descriptor.h"
#ifdef OHOS_PLATFORM
#include "pixelmap_native_impl.h"
#else
#include "drawable_descriptor.h"
#endif

#ifdef __cplusplus
extern "C" {
#endif
struct CJMP_ArkUI_LayoutConstraint {
    /** 元素最小宽度。 */
    int32_t minWidth;
    /** 元素最小高度。 */
    int32_t minHeight;
    /** 元素最大宽度。 */
    int32_t maxWidth;
    /** 元素最小宽度。 */
    int32_t maxHeight;
    /** 元素宽度百分比基准。 */
    int32_t percentReferWidth;
    /** 元素高度百分比基准。*/
    int32_t percentReferHeight;
};

/**
 * @brief 定义自定义组件回调事件的参数类型。
 *
 * @since 12
 */
struct CJMP_ArkUI_CustomNodeAsyncEvent {
    /** 数据数组对象。*/
    CJMP_ArkUI_NumberValue data[CJMP_MAX_COMPONENT_EVENT_ARG_NUM];
};

/**
 * 定义组件绘制上下文类型结构。
 *
 * @since 12
 */
struct CJMP_ArkUI_DrawContext {
    /** 画布宽度。*/
    int32_t width;
    /** 画布高度。*/
    int32_t height;
    /** 绘制的画布。*/
    void* canvas;
};

/**
 * @brief 定义自定义组件事件的通用结构类型。
 *
 * @since 12
 */
struct CJMP_ArkUI_NodeCustomEvent {
    int32_t targetId;
    CJMP_ArkUI_NodeHandle node;
    CJMP_ArkUICustomNodeEvent* event;
    CJMP_ArkUI_LayoutConstraint constraint;
    void* userData;
};

struct CJMP_ArkUI_OptionalFloat {
    int32_t isSet;
    float value;
};

struct CJMP_ArkUI_OptionalInt {
    int32_t isSet;
    int32_t value;
};

struct CJMP_ArkUI_OptionalUint {
    int32_t isSet;
    uint32_t value;
};

struct CJMP_ArkUI_OptionalCharPtr {
    int32_t isSet;
    const char* value;
};

struct CJMP_ArkUI_SwiperIndicator {
    CJMP_ArkUI_SwiperIndicatorType type;
    CJMP_ArkUI_OptionalFloat dimLeft;
    CJMP_ArkUI_OptionalFloat dimTop;
    CJMP_ArkUI_OptionalFloat dimRight;
    CJMP_ArkUI_OptionalFloat dimBottom;
    CJMP_ArkUI_OptionalFloat itemWidth;
    CJMP_ArkUI_OptionalFloat itemHeight;
    CJMP_ArkUI_OptionalFloat selectedItemWidth;
    CJMP_ArkUI_OptionalFloat selectedItemHeight;
    CJMP_ArkUI_OptionalInt maskValue;
    CJMP_ArkUI_OptionalUint colorValue;
    CJMP_ArkUI_OptionalUint selectedColorValue;
    CJMP_ArkUI_OptionalInt maxDisplayCount;
};

struct CJMP_ArkUI_DrawableDescriptor {
    CJMP_PixelmapNativeHandle pixelMap;
    CJMP_PixelmapNativeHandle* pixelMapArray;
    CJMP_ArkUI_Int32 size;
    std::shared_ptr<OHOS::Ace::Napi::DrawableDescriptor> drawableDescriptor;
    std::shared_ptr<OHOS::Ace::Napi::AnimatedDrawableDescriptor> animatedDrawableDescriptor;
    std::shared_ptr<OHOS::Ace::Napi::LayeredDrawableDescriptor> layeredDrawableDescriptor;
    std::shared_ptr<CJMP_ArkUI_Resource> resource;
};

struct CJMP_ArkUI_AccessibilityState {
    CJMP_ArkUI_OptionalInt isDisabled;
    CJMP_ArkUI_OptionalInt isSelected;
    CJMP_ArkUI_OptionalInt checkedType;
};

struct CJMP_ArkUI_AccessibilityValue {
    CJMP_ArkUI_OptionalInt min;
    CJMP_ArkUI_OptionalInt max;
    CJMP_ArkUI_OptionalInt current;
    CJMP_ArkUI_OptionalCharPtr text;
};

struct CJMP_ArkUI_CustomSpanMeasureInfo {
    float fontSize;
};

struct CJMP_ArkUI_CustomSpanMetrics {
    float width;
    float height;
};

struct CJMP_ArkUI_CustomSpanDrawInfo {
    float optionsX;
    float optionsLineTop;
    float optionsLineBottom;
    float optionsBaseLine;
};

#ifdef __cplusplus
};
#endif

namespace OHOS::Ace::NodeModel {

void NodeAddExtraData(CJMP_ArkUI_NodeHandle node, CJMP_ArkUI_NodeCustomEventType eventType, int32_t targetId, void* userData);
int32_t RegisterNodeCustomEvent(
    CJMP_ArkUI_NodeHandle node, CJMP_ArkUI_NodeCustomEventType eventType, int32_t targetId, void* userData);
void NodeRemoveExtraData(CJMP_ArkUI_NodeHandle node, CJMP_ArkUI_NodeCustomEventType eventType);
void UnregisterNodeCustomEvent(CJMP_ArkUI_NodeHandle node, CJMP_ArkUI_NodeCustomEventType eventType);
void RegisterNodeCustomReceiver(void (*eventReceiver)(CJMP_ArkUI_NodeCustomEvent* event));
void UnregisterNodeCustomEventReceiver();
void HandleInnerCustomEvent(CJMP_ArkUICustomNodeEvent* origin);
void HandleCustomEvent(CJMP_ArkUI_NodeCustomEvent* event);
int32_t AddNodeCustomEventReceiver(CJMP_ArkUI_NodeHandle nodePtr, void (*eventReceiver)(CJMP_ArkUI_NodeCustomEvent* event));
int32_t RemoveNodeCustomEventReceiver(CJMP_ArkUI_NodeHandle nodePtr, void (*eventReceiver)(CJMP_ArkUI_NodeCustomEvent* event));
int32_t SetMeasuredSize(CJMP_ArkUI_NodeHandle node, int32_t width, int32_t height);
int32_t SetLayoutPosition(CJMP_ArkUI_NodeHandle node, int32_t positionX, int32_t positionY);
int32_t GetLayoutConstraint(CJMP_ArkUI_NodeHandle node, CJMP_ArkUI_LayoutConstraint* layoutConstraint);
CJMP_ArkUI_IntSize GetMeasuredSize(CJMP_ArkUI_NodeHandle node);
CJMP_ArkUI_IntOffset GetLayoutPosition(CJMP_ArkUI_NodeHandle node);
int32_t MeasureNode(CJMP_ArkUI_NodeHandle node, CJMP_ArkUI_LayoutConstraint* constraint);
int32_t LayoutNode(CJMP_ArkUI_NodeHandle node, int32_t positionX, int32_t positionY);

uint32_t GetTotalChildCount(CJMP_ArkUI_NodeHandle node);
CJMP_ArkUI_NodeHandle GetChildAt(CJMP_ArkUI_NodeHandle node, int32_t position);
CJMP_ArkUI_NodeHandle GetFirstChild(CJMP_ArkUI_NodeHandle node);
CJMP_ArkUI_NodeHandle GetLastChild(CJMP_ArkUI_NodeHandle node);
CJMP_ArkUI_NodeHandle GetPreviousSibling(CJMP_ArkUI_NodeHandle node);
CJMP_ArkUI_NodeHandle GetNextSibling(CJMP_ArkUI_NodeHandle node);
CJMP_ArkUI_NodeHandle GetParent(CJMP_ArkUI_NodeHandle node);
int32_t RemoveAllChildren(CJMP_ArkUI_NodeHandle parentNode);
} // namespace OHOS::Ace::NodeModel
#endif // CJMP_FOUNDATION_ACE_FRAMEWORKS_CORE_INTERFACES_NATIVE_NODE_NODE_EXTENED_H
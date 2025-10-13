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

#ifndef CJMP_FOUNDATION_ACE_FRAMEWORKS_CORE_INTERFACES_NATIVE_NODE_NODE_MODEL_H
#define CJMP_FOUNDATION_ACE_FRAMEWORKS_CORE_INTERFACES_NATIVE_NODE_NODE_MODEL_H

#include <cstdint>
#include <set>
#include <vector>
#include <string>

#include "native_compatible.h"
#include "native_node.h"
#include "native_type.h"

#include "frameworks/core/interfaces/arkoala/arkoala_api.h"

#ifdef __cplusplus
extern "C" {
#endif

struct CJMP_ArkUI_Node {
    int32_t type;
    CJMP_ArkUINodeHandle uiNodeHandle = nullptr;
    void* extraData = nullptr;
    void* extraCustomData = nullptr;
    CJMP_ArkUI_LengthMetricUnit lengthMetricUnit = CJMP_ARKUI_LENGTH_METRIC_UNIT_DEFAULT;
    void* eventListeners = nullptr;
    void* barrierOption = nullptr;
    void* guidelineOption = nullptr;
    void* alignRuleOption = nullptr;
    void* userData = nullptr;
    void* swiperIndicator = nullptr;
    int32_t linearGradientDirection = -1;
    void* customEventListeners = nullptr;
    void* altDrawableDescriptor = nullptr;
    void* drawableDescriptor = nullptr;
    void* imageFrameInfos = nullptr;
    CJMP_ArkUI_AttributeItem* areaChangeRadio = nullptr;
    void* transitionOption = nullptr;
};

struct CJMP_ArkUI_Context {
    int32_t id;
};

constexpr int BASIC_COMPONENT_NUM = 20;
struct CJMP_ArkUI_GuidelineStyle {
    std::string id;
    CJMP_ArkUI_Axis direction;
    float start;
    bool hasStart;
    float end;
    bool hasEnd;
};

struct CJMP_ArkUI_GuidelineOption {
    std::vector<CJMP_ArkUI_GuidelineStyle> styles;
};

struct CJMP_ArkUI_BarrierStyle {
    std::string id;
    CJMP_ArkUI_BarrierDirection direction;
    std::vector<std::string> referencedId;
};

struct CJMP_ArkUI_BarrierOption {
    std::vector<CJMP_ArkUI_BarrierStyle> styles;
};

struct CJMP_ArkUI_HorizontalAlignRule {
    bool hasValue;
    std::string anchor;
    CJMP_ArkUI_HorizontalAlignment align;
};

struct CJMP_ArkUI_VerticalAlignRule {
    bool hasValue;
    std::string anchor;
    CJMP_ArkUI_VerticalAlignment align;
};

struct CJMP_ArkUI_AlignmentRuleOption {
    CJMP_ArkUI_HorizontalAlignRule left;
    CJMP_ArkUI_HorizontalAlignRule middle;
    CJMP_ArkUI_HorizontalAlignRule right;
    CJMP_ArkUI_VerticalAlignRule top;
    CJMP_ArkUI_VerticalAlignRule center;
    CJMP_ArkUI_VerticalAlignRule bottom;
    float biasHorizontal;
    float biasVertical;
};
#ifdef __cplusplus
};
#endif

struct CJMP_ArkUIFullNodeAPI;

namespace OHOS::Ace::NodeModel {

inline bool UsePXUnit(CJMP_ArkUI_NodeHandle nodePtr)
{
    return nodePtr && (nodePtr->lengthMetricUnit == CJMP_ARKUI_LENGTH_METRIC_UNIT_PX);
}

bool InitialFullImpl();
CJMP_ArkUIFullNodeAPI* GetFullImpl();
CJMP_ArkUI_NodeHandle CreateNode(CJMP_ArkUI_NodeType type);
void DisposeNode(CJMP_ArkUI_NodeHandle nativePtr);
bool IsValidArkUINode(CJMP_ArkUI_NodeHandle nodePtr);

int32_t AddChild(CJMP_ArkUI_NodeHandle parentNode, CJMP_ArkUI_NodeHandle childNode);
int32_t RemoveChild(CJMP_ArkUI_NodeHandle parentNode, CJMP_ArkUI_NodeHandle childNode);
int32_t InsertChildAfter(CJMP_ArkUI_NodeHandle parentNode, CJMP_ArkUI_NodeHandle childNode, CJMP_ArkUI_NodeHandle siblingNode);
int32_t InsertChildBefore(CJMP_ArkUI_NodeHandle parentNode, CJMP_ArkUI_NodeHandle childNode, CJMP_ArkUI_NodeHandle siblingNode);
int32_t InsertChildAt(CJMP_ArkUI_NodeHandle parentNode, CJMP_ArkUI_NodeHandle childNode, int32_t position);

// deprecated.
[[deprecated]] void SetAttribute(CJMP_ArkUI_NodeHandle node, CJMP_ArkUI_NodeAttributeType attribute, const char* value);

int32_t SetAttribute(CJMP_ArkUI_NodeHandle node, CJMP_ArkUI_NodeAttributeType attribute, const CJMP_ArkUI_AttributeItem* value);
const CJMP_ArkUI_AttributeItem* GetAttribute(CJMP_ArkUI_NodeHandle node, CJMP_ArkUI_NodeAttributeType attribute);
int32_t ResetAttribute(CJMP_ArkUI_NodeHandle node, CJMP_ArkUI_NodeAttributeType attribute);

int32_t RegisterNodeEvent(CJMP_ArkUI_NodeHandle nodePtr, CJMP_ArkUI_NodeEventType eventType, int32_t targetId);
int32_t RegisterNodeEvent(CJMP_ArkUI_NodeHandle nodePtr, CJMP_ArkUI_NodeEventType eventType, int32_t targetId, void* userData);
void UnregisterNodeEvent(CJMP_ArkUI_NodeHandle nodePtr, CJMP_ArkUI_NodeEventType eventType);
void RegisterOnEvent(void (*eventReceiver)(CJMP_ArkUI_NodeEvent* event));
void RegisterOnEvent(void (*eventReceiver)(CJMP_ArkUI_CompatibleNodeEvent* event));
void UnregisterOnEvent();
int32_t CheckEvent(CJMP_ArkUI_NodeEvent* event);
void HandleInnerNodeEvent(CJMP_ArkUINodeEvent* innerEvent);
int32_t GetNativeNodeEventType(CJMP_ArkUINodeEvent* innerEvent);
void HandleNodeEvent(CJMP_ArkUI_NodeEvent* event);
void TriggerNodeEvent(CJMP_ArkUI_NodeEvent* event, std::set<void (*)(CJMP_ArkUI_NodeEvent*)>* eventListenersSet);
void ApplyModifierFinish(CJMP_ArkUI_NodeHandle nodePtr);
void MarkDirty(CJMP_ArkUI_NodeHandle nodePtr, CJMP_ArkUI_NodeDirtyFlag dirtyFlag);

int32_t SetUserData(CJMP_ArkUI_NodeHandle node, void* userData);
void* GetUserData(CJMP_ArkUI_NodeHandle node);
int32_t SetLengthMetricUnit(CJMP_ArkUI_NodeHandle nodePtr, CJMP_ArkUI_LengthMetricUnit unit);
int32_t AddNodeEventReceiver(CJMP_ArkUI_NodeHandle node, void (*eventReceiver)(CJMP_ArkUI_NodeEvent* event));
int32_t RemoveNodeEventReceiver(CJMP_ArkUI_NodeHandle node, void (*eventReceiver)(CJMP_ArkUI_NodeEvent* event));
void* GetParseJsMedia();
};     // namespace OHOS::Ace::NodeModel
#endif // CJMP_FOUNDATION_ACE_FRAMEWORKS_CORE_INTERFACES_NATIVE_NODE_NODE_MODEL_H

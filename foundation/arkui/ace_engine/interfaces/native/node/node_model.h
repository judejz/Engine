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

#ifndef FOUNDATION_ACE_FRAMEWORKS_CORE_INTERFACES_NATIVE_NODE_NODE_MODEL_H
#define FOUNDATION_ACE_FRAMEWORKS_CORE_INTERFACES_NATIVE_NODE_NODE_MODEL_H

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

struct Keels_ArkUI_Node {
    int32_t type;
    ArkUINodeHandle uiNodeHandle = nullptr;
    void* extraData = nullptr;
    void* extraCustomData = nullptr;
    Keels_ArkUI_LengthMetricUnit lengthMetricUnit = KEELS_ARKUI_LENGTH_METRIC_UNIT_DEFAULT;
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
    Keels_ArkUI_AttributeItem* areaChangeRadio = nullptr;
    void* transitionOption = nullptr;
};

struct Keels_ArkUI_Context {
    int32_t id;
};

constexpr int BASIC_COMPONENT_NUM = 20;
struct ArkUI_GuidelineStyle {
    std::string id;
    Keels_ArkUI_Axis direction;
    float start;
    bool hasStart;
    float end;
    bool hasEnd;
};

struct Keels_ArkUI_GuidelineOption {
    std::vector<ArkUI_GuidelineStyle> styles;
};

struct ArkUI_BarrierStyle {
    std::string id;
    Keels_ArkUI_BarrierDirection direction;
    std::vector<std::string> referencedId;
};

struct Keels_ArkUI_BarrierOption {
    std::vector<ArkUI_BarrierStyle> styles;
};

struct ArkUI_HorizontalAlignRule {
    bool hasValue;
    std::string anchor;
    Keels_ArkUI_HorizontalAlignment align;
};

struct ArkUI_VerticalAlignRule {
    bool hasValue;
    std::string anchor;
    Keels_ArkUI_VerticalAlignment align;
};

struct Keels_ArkUI_AlignmentRuleOption {
    ArkUI_HorizontalAlignRule left;
    ArkUI_HorizontalAlignRule middle;
    ArkUI_HorizontalAlignRule right;
    ArkUI_VerticalAlignRule top;
    ArkUI_VerticalAlignRule center;
    ArkUI_VerticalAlignRule bottom;
    float biasHorizontal;
    float biasVertical;
};
#ifdef __cplusplus
};
#endif

struct ArkUIFullNodeAPI;

namespace Keels::Ace::NodeModel {

inline bool UsePXUnit(Keels_ArkUI_NodeHandle nodePtr)
{
    return nodePtr && (nodePtr->lengthMetricUnit == KEELS_ARKUI_LENGTH_METRIC_UNIT_PX);
}

bool InitialFullImpl();
ArkUIFullNodeAPI* GetFullImpl();
Keels_ArkUI_NodeHandle CreateNode(KEELS_ArkUI_NodeType type);
void DisposeNode(Keels_ArkUI_NodeHandle nativePtr);
bool IsValidArkUINode(Keels_ArkUI_NodeHandle nodePtr);

int32_t AddChild(Keels_ArkUI_NodeHandle parentNode, Keels_ArkUI_NodeHandle childNode);
int32_t RemoveChild(Keels_ArkUI_NodeHandle parentNode, Keels_ArkUI_NodeHandle childNode);
int32_t InsertChildAfter(Keels_ArkUI_NodeHandle parentNode, Keels_ArkUI_NodeHandle childNode, Keels_ArkUI_NodeHandle siblingNode);
int32_t InsertChildBefore(Keels_ArkUI_NodeHandle parentNode, Keels_ArkUI_NodeHandle childNode, Keels_ArkUI_NodeHandle siblingNode);
int32_t InsertChildAt(Keels_ArkUI_NodeHandle parentNode, Keels_ArkUI_NodeHandle childNode, int32_t position);

// deprecated.
[[deprecated]] void SetAttribute(Keels_ArkUI_NodeHandle node, Keels_ArkUI_NodeAttributeType attribute, const char* value);

int32_t SetAttribute(Keels_ArkUI_NodeHandle node, Keels_ArkUI_NodeAttributeType attribute, const Keels_ArkUI_AttributeItem* value);
const Keels_ArkUI_AttributeItem* GetAttribute(Keels_ArkUI_NodeHandle node, Keels_ArkUI_NodeAttributeType attribute);
int32_t ResetAttribute(Keels_ArkUI_NodeHandle node, Keels_ArkUI_NodeAttributeType attribute);

int32_t RegisterNodeEvent(Keels_ArkUI_NodeHandle nodePtr, Keels_ArkUI_NodeEventType eventType, int32_t targetId);
int32_t RegisterNodeEvent(Keels_ArkUI_NodeHandle nodePtr, Keels_ArkUI_NodeEventType eventType, int32_t targetId, void* userData);
void UnregisterNodeEvent(Keels_ArkUI_NodeHandle nodePtr, Keels_ArkUI_NodeEventType eventType);
void RegisterOnEvent(void (*eventReceiver)(Keels_ArkUI_NodeEvent* event));
void RegisterOnEvent(void (*eventReceiver)(ArkUI_CompatibleNodeEvent* event));
void UnregisterOnEvent();
int32_t CheckEvent(Keels_ArkUI_NodeEvent* event);
void HandleInnerNodeEvent(ArkUINodeEvent* innerEvent);
int32_t GetNativeNodeEventType(ArkUINodeEvent* innerEvent);
void HandleNodeEvent(Keels_ArkUI_NodeEvent* event);
void TriggerNodeEvent(Keels_ArkUI_NodeEvent* event, std::set<void (*)(Keels_ArkUI_NodeEvent*)>* eventListenersSet);
void ApplyModifierFinish(Keels_ArkUI_NodeHandle nodePtr);
void MarkDirty(Keels_ArkUI_NodeHandle nodePtr, Keels_ArkUI_NodeDirtyFlag dirtyFlag);

int32_t SetUserData(Keels_ArkUI_NodeHandle node, void* userData);
void* GetUserData(Keels_ArkUI_NodeHandle node);
int32_t SetLengthMetricUnit(Keels_ArkUI_NodeHandle nodePtr, Keels_ArkUI_LengthMetricUnit unit);
int32_t AddNodeEventReceiver(Keels_ArkUI_NodeHandle node, void (*eventReceiver)(Keels_ArkUI_NodeEvent* event));
int32_t RemoveNodeEventReceiver(Keels_ArkUI_NodeHandle node, void (*eventReceiver)(Keels_ArkUI_NodeEvent* event));
void* GetParseJsMedia();
};     // namespace Keels::Ace::NodeModel
#endif // FOUNDATION_ACE_FRAMEWORKS_CORE_INTERFACES_NATIVE_NODE_NODE_MODEL_H

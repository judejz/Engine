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

#include "core/components_ng/base/distributed_ui.h"

#include <chrono>
#include <unordered_map>

#include "base/ressched/ressched_report.h"
#include "core/components_ng/base/inspector_filter.h"
#include "core/components_ng/pattern/common_view/common_view_pattern.h"
#include "core/components_ng/pattern/custom/custom_node.h"
#include "core/components_ng/pattern/divider/divider_pattern.h"
#include "core/components_ng/pattern/flex/flex_layout_pattern.h"
#include "core/components_ng/pattern/image/image_pattern.h"
#include "core/components_ng/pattern/linear_layout/linear_layout_pattern.h"
#include "core/components_ng/pattern/linear_layout/linear_layout_property.h"
#include "core/components_ng/pattern/list/list_item_pattern.h"
#include "core/components_ng/pattern/list/list_pattern.h"
#include "core/components_ng/pattern/stack/stack_pattern.h"
#include "core/components_ng/pattern/stage/page_pattern.h"
#include "core/components_ng/pattern/swiper/swiper_pattern.h"
#include "core/components_ng/pattern/tabs/tab_bar_pattern.h"
#include "core/components_ng/pattern/tabs/tab_content_node.h"
#include "core/components_ng/pattern/tabs/tab_content_pattern.h"
#include "core/components_ng/pattern/tabs/tabs_model_ng.h"
#include "core/components_ng/pattern/tabs/tabs_pattern.h"
#include "core/components_ng/pattern/text/text_model_ng.h"
#include "core/components_ng/pattern/text/text_pattern.h"
#include "core/components_ng/pattern/text_field/text_field_pattern.h"
#include "core/components_ng/syntax/for_each_node.h"
#include "core/components_ng/syntax/if_else_node.h"
#include "core/components_ng/syntax/lazy_for_each_node.h"
#include "core/components_ng/syntax/syntax_item.h"
#include "core/components_v2/inspector/inspector_constants.h"
#include "core/pipeline/base/element_register.h"
#include "core/pipeline_ng/pipeline_context.h"

namespace Keels::Ace::NG {
namespace {
const char DISTRIBUTE_UI_TYPE[] = "$type";
const char DISTRIBUTE_UI_ID[] = "$ID";
const char DISTRIBUTE_UI_ATTRS[] = "$attrs";
const char DISTRIBUTE_UI_PARENT[] = "$parent";
const char DISTRIBUTE_UI_DEPTH[] = "$depth";
const char DISTRIBUTE_UI_OPERATION[] = "$op";

const int32_t HANDLE_UPDATE_PER_VSYNC = 1;

} // namespace

SerializeableObjectArray DistributedUI::DumpUITree()
{
    ResetDirtyNodes();

    auto context = NG::PipelineContext::GetCurrentContext();
    CHECK_NULL_RETURN(context, SerializeableObjectArray());
    auto pageRootNode = currentPageId_ ? context->GetStageManager()->GetPageById(currentPageId_)
                                       : context->GetStageManager()->GetLastPage();
    CHECK_NULL_RETURN(pageRootNode, SerializeableObjectArray());

    SerializeableObjectArray objectArray;
    auto children = pageRootNode->GetChildren();
    for (const auto& uiNode : children) {
        DumpTreeInner(uiNode, objectArray, 1);
    }

    status_ = StateMachine::SOURCE_START;

    return objectArray;
}

void DistributedUI::SubscribeUpdate(const std::function<void(int32_t, SerializeableObjectArray&)>& onUpdate)
{
    onUpdateCb_ = std::move(onUpdate);
}

void DistributedUI::UnSubscribeUpdate()
{
    onUpdateCb_ = nullptr;
    status_ = StateMachine::STOP;
}

void DistributedUI::ProcessSerializeableInputEvent(const SerializeableObjectArray& array)
{
    auto context = NG::PipelineContext::GetCurrentContext();
    CHECK_NULL_VOID(context);

    TouchEvent event;
    std::unique_ptr<JsonValue>& json = (std::unique_ptr<JsonValue>&)array.front();
    event.FromJson(json);
    bool isSubPipe = json->GetBool("sub");

    context->OnTouchEvent(event, isSubPipe);
}

void DistributedUI::UpdateUITree(const SerializeableObjectArray& array)
{
    if (status_ != StateMachine::SINK_START) {
        return;
    }
    pendingUpdates_.emplace_back(std::move((SerializeableObjectArray&)array));

    auto context = NG::PipelineContext::GetCurrentContext();
    CHECK_NULL_VOID(context);
    context->RequestFrame();
}

void DistributedUI::SubscribeInputEventProcess(const std::function<void(SerializeableObjectArray&)>& onEvent)
{
    onEventCb_ = std::move(onEvent);
}

void DistributedUI::UnSubscribeInputEventProcess()
{
    onEventCb_ = nullptr;
    status_ = StateMachine::STOP;
    pendingUpdates_.clear();
}

void DistributedUI::AddDeletedNode(int32_t nodeId)
{
    if (!ReadyToDumpUpdate()) {
        return;
    }
    deletedNodes_.emplace(nodeId);
}

void DistributedUI::AddNewNode(int32_t nodeId)
{
    if (!ReadyToDumpUpdate()) {
        return;
    }
    newNodes_.emplace(nodeId);
}

void DistributedUI::AddDirtyCustomNode(int32_t nodeId)
{
    if (!ReadyToDumpUpdate()) {
        return;
    }
    dirtyCustomNodes_.emplace(nodeId);
}

void DistributedUI::AddDirtyRenderNode(int32_t nodeId)
{
    if (!ReadyToDumpUpdate()) {
        return;
    }
    dirtyRenderNodes_.emplace(nodeId);
}

void DistributedUI::AddDirtyLayoutNode(int32_t nodeId)
{
    if (!ReadyToDumpUpdate()) {
        return;
    }
    dirtyLayoutNodes_.emplace(nodeId);
}

void DistributedUI::OnTreeUpdate()
{
    if (!ReadyToDumpUpdate()) {
        return;
    }

#ifdef ACE_DEBUG
    auto timeStart = std::chrono::high_resolution_clock::now();
#endif

    DistributedUI::UpdateType updateType;
    SerializeableObjectArray update;
    if (pageChangeFlag_) {
        pageChangeFlag_ = false;
        ResetDirtyNodes();
        update = DumpUITree();
        updateType = UpdateType::PAGE_CHANGE;
    } else {
        update = DumpUpdate();
        if (update.empty()) {
            return;
        }
        updateType = UpdateType::PAGE_UPDATE;
    }

#ifdef ACE_DEBUG
    auto timeEnd = std::chrono::high_resolution_clock::now();
    timeStart = timeEnd;
#endif

    if (onUpdateCb_) {
        onUpdateCb_(updateType, update);
    }

#ifdef ACE_DEBUG
    timeEnd = std::chrono::high_resolution_clock::now();
#endif
}

void DistributedUI::OnPageChanged(int32_t pageId)
{
    if (status_ == StateMachine::SOURCE_START) {
        pageChangeFlag_ = true;
    }
    currentPageId_ = pageId;
}

int32_t DistributedUI::GetCurrentPageId()
{
    return currentPageId_;
}

void DistributedUI::BypassEvent(const TouchEvent& point, bool isSubPipe)
{
#ifdef ACE_DEBUG
    auto timeStart = std::chrono::high_resolution_clock::now();
#endif

    std::unique_ptr<JsonValue> json = NodeObject::Create();
    point.ToJsonValue(json);
    json->Put("sub", isSubPipe);
    SerializeableObjectArray eventArray;
    eventArray.push_back(std::move((std::unique_ptr<NodeObject>&)json));

#ifdef ACE_DEBUG
    auto timeEnd = std::chrono::high_resolution_clock::now();
    timeStart = timeEnd;
#endif

    if (onEventCb_) {
        onEventCb_(eventArray);
    }

#ifdef ACE_DEBUG
    timeEnd = std::chrono::high_resolution_clock::now();
#endif
}

bool DistributedUI::IsSinkMode()
{
    if (onEventCb_ && status_ == StateMachine::SINK_START) {
        return true;
    }
    return false;
}

void DistributedUI::DumpDirtyRenderNodes(SerializeableObjectArray& objectArray)
{
    for (const auto& nodeId : dirtyRenderNodes_) {
        auto node = ElementRegister::GetInstance()->GetUINodeById(nodeId);
        if (!node || !IsInCurrentPage(node, currentPageId_) || node->GetTag() == V2::PAGE_ETS_TAG) {
            continue;
        }
        if (IsNewNode(nodeId)) {
            continue;
        }
        auto nodeObject = NodeObject::Create();
        DumpNode(node, -1, OperationType::OP_MODIFY, nodeObject);
        if (IsRecordHash(nodeId, nodeObject->Hash())) {
            objectArray.push_back(std::move(nodeObject));
        }
    }
}

void DistributedUI::DumpDirtyLayoutNodes(SerializeableObjectArray& objectArray)
{
    for (const auto& nodeId : dirtyLayoutNodes_) {
        auto node = ElementRegister::GetInstance()->GetUINodeById(nodeId);
        if (!node || !IsInCurrentPage(node, currentPageId_)) {
            continue;
        }
        if (IsNewNode(nodeId)) {
            continue;
        }
        auto nodeObject = NodeObject::Create();
        DumpNode(node, -1, OperationType::OP_MODIFY, nodeObject);
        if (IsRecordHash(nodeId, nodeObject->Hash())) {
            objectArray.push_back(std::move(nodeObject));
        }
    }
}

void DistributedUI::DumpNewNodes(SerializeableObjectArray& objectArray)
{
    for (const auto& nodeId : newNodes_) {
        auto node = ElementRegister::GetInstance()->GetUINodeById(nodeId);
        if (!node || !IsInCurrentPage(node, currentPageId_)) {
            continue;
        }
        auto nodeObject = NodeObject::Create();
        DumpNode(node, -1, OperationType::OP_ADD, nodeObject);
        AddNodeHash(nodeId, nodeObject->Hash());
        objectArray.push_back(std::move(nodeObject));
    }
}

void DistributedUI::DumpDelNodes(SerializeableObjectArray& objectArray)
{
    for (const auto& nodeId : deletedNodes_) {
        auto nodeObject = NodeObject::Create();
        nodeObject->Put(DISTRIBUTE_UI_ID, nodeId);
        nodeObject->Put(DISTRIBUTE_UI_OPERATION, static_cast<int32_t>(OperationType::OP_DELETE));
        objectArray.push_back(std::move(nodeObject));
        DelNodeHash(nodeId);
    }
}

SerializeableObjectArray DistributedUI::DumpUpdate()
{
    if (newNodes_.size() + dirtyRenderNodes_.size() + deletedNodes_.size() + dirtyLayoutNodes_.size() == 0) {
        return SerializeableObjectArray();
    }
    SerializeableObjectArray objectArray;

    DumpDirtyRenderNodes(objectArray);
    DumpDirtyLayoutNodes(objectArray);
    DumpNewNodes(objectArray);
    DumpDelNodes(objectArray);
    ResetDirtyNodes();
    return objectArray;
}

void DistributedUI::ResetDirtyNodes()
{
    newNodes_.clear();
    dirtyRenderNodes_.clear();
    deletedNodes_.clear();
    dirtyLayoutNodes_.clear();
}

bool DistributedUI::IsNewNode(int32_t nodeId)
{
    if (newNodes_.find(nodeId) != newNodes_.end()) {
        return true;
    }
    return false;
}

bool DistributedUI::ReadyToDumpUpdate()
{
    if (onUpdateCb_ && status_ == StateMachine::SOURCE_START) {
        return true;
    }
    return false;
}

void DistributedUI::SetIdMapping(int32_t srcNodeId, int32_t sinkNodeId)
{
    nodeIdMapping_[srcNodeId] = sinkNodeId;
}

int32_t DistributedUI::GetIdMapping(int32_t srcNodeId)
{
    int32_t sinkNodeId = ElementRegister::UndefinedElementId;
    auto iter = nodeIdMapping_.find(srcNodeId);
    if (iter != nodeIdMapping_.end()) {
        sinkNodeId = iter->second;
    }
    return sinkNodeId;
}

void DistributedUI::AddNodeHash(int32_t nodeId, std::size_t hashValue)
{
    nodeHashs_[nodeId] = hashValue;
}

void DistributedUI::DelNodeHash(int32_t nodeId)
{
    auto iter = nodeHashs_.find(nodeId);
    if (iter != nodeHashs_.end()) {
        nodeHashs_.erase(iter);
    }
}

bool DistributedUI::IsRecordHash(int32_t nodeId, std::size_t hashValue)
{
    auto iter = nodeHashs_.find(nodeId);
    if (iter != nodeHashs_.end() && iter->second == hashValue) {
        return false;
    }
    AddNodeHash(nodeId, hashValue);
    return true;
}

void DistributedUI::DumpNode(
    const RefPtr<NG::UINode>& node, int depth, OperationType op, std::unique_ptr<NodeObject>& nodeObject)
{
    nodeObject->Put(DISTRIBUTE_UI_TYPE, node->GetTag().c_str());
    nodeObject->Put(DISTRIBUTE_UI_ID, node->GetId());
    auto parent = node->GetParent();
    if (!parent) {
        nodeObject->Put(DISTRIBUTE_UI_PARENT, -1);
    } else {
        nodeObject->Put(DISTRIBUTE_UI_PARENT, parent->GetId());
    }
    nodeObject->Put(DISTRIBUTE_UI_DEPTH, depth);
    nodeObject->Put(DISTRIBUTE_UI_OPERATION, static_cast<int32_t>(op));

    std::unique_ptr<JsonValue> childObject = NodeObject::Create();
    InspectorFilter filter = InspectorFilter();
    node->ToJsonValue(childObject, filter);
    nodeObject->Put(DISTRIBUTE_UI_ATTRS, (std::unique_ptr<NodeObject>&)childObject);
}

void DistributedUI::DumpTreeInner(const RefPtr<NG::UINode>& node, SerializeableObjectArray& objectArray, int depth)
{
    auto nodeObject = NodeObject::Create();
    DumpNode(node, depth, OperationType::OP_ADD, nodeObject);
    AddNodeHash(node->GetId(), nodeObject->Hash());
    objectArray.push_back(std::move(nodeObject));

    auto children = node->GetChildren();
    for (const auto& uiNode : children) {
        DumpTreeInner(uiNode, objectArray, depth + 1);
    }
}

void DistributedUI::AttachToTree(
    RefPtr<UINode> root, RefPtr<UINode> uiNode, const std::unique_ptr<NodeObject>& nodeObject)
{
    auto depth = nodeObject->GetInt(DISTRIBUTE_UI_DEPTH);
    auto sinkParentNodeId = GetIdMapping(nodeObject->GetInt(DISTRIBUTE_UI_PARENT));

    if (depth == 1) {
        root->AddChild(uiNode);
    } else {
        auto parent = ElementRegister::GetInstance()->GetUINodeById(sinkParentNodeId);
        if (!parent) {
            return;
        }
        parent->AddChild(uiNode);
    }
}

void DistributedUI::ModNode(const std::unique_ptr<NodeObject>& nodeObject)
{
    auto sinkNodeId = GetIdMapping(nodeObject->GetInt(DISTRIBUTE_UI_ID));
    auto sinkNode = ElementRegister::GetInstance()->GetUINodeById(sinkNodeId);
    if (!sinkNode) {
        return;
    }
    auto attrs = nodeObject->GetValue(DISTRIBUTE_UI_ATTRS);
    sinkNode->FromJson(attrs);
    sinkNode->MarkDirtyNode();
}

void DistributedUI::DelNode(const std::unique_ptr<NodeObject>& nodeObject)
{
    auto sinkNodeId = GetIdMapping(nodeObject->GetInt(DISTRIBUTE_UI_ID));
    auto sinkNode = ElementRegister::GetInstance()->GetUINodeById(sinkNodeId);
    if (!sinkNode) {
        return;
    }
    auto parent = sinkNode->GetParent();
    if (!parent) {
        return;
    }
    parent->RemoveChild(sinkNode);
}

bool DistributedUI::IsInCurrentPage(RefPtr<NG::UINode> node, int32_t pageId)
{
    if (node->GetTag() == V2::JS_SYNTAX_ITEM_ETS_TAG) {
        return true;
    }
    if (pageId != 0 && node->GetPageId() != pageId) {
        return false;
    }
    return true;
}
} // namespace Keels::Ace::NG

#include "scroll_obj.h"

#include "render/list_node.h"
#include "render/render_node.h"
#include "render/render_node_register.h"
#include "third_party/nlohmann/json.hpp"

namespace OHOS::Ace::Framework::TNFrontend {
void ScrollObj::ParseEventParams(ArkUI_NodeEvent* event)
{
    auto comp_event = Keels_ArkUI_NodeEvent_GetNodeComponentEvent(event);
    if (comp_event == nullptr) {
        // [TODO] log error
        return;
    }

    const ArkUI_AttributeItem* offset =
        NativeNodeApi::GetAttribute(Keels_ArkUI_NodeEvent_GetNodeHandle(event), KEELS_NODE_SCROLL_OFFSET);
    scrollX_ = offset->value[0].f32;
    scrollY_ = offset->value[1].f32;
    deltaY_ = comp_event->data[0].f32;
    scrollState_ = comp_event->data[1].i32;
    nodeHandle_ = Keels_ArkUI_NodeEvent_GetNodeHandle(event);
    return;
}

std::string ScrollObj::ParamsToJsonString()
{
    nlohmann::json jsonObj;
    jsonObj["state"] = scrollState_;
    jsonObj["scrollX"] = scrollX_;
    jsonObj["scrollY"] = scrollY_;
    auto renderNode = RenderNodeRegister::GetRenderNodeByNodeHandle(nodeHandle_);
    auto listNode = std::static_pointer_cast<ListNode>(renderNode);
    if (listNode->GetOrientation() == ListOrientation::VERTICAL) {
        jsonObj["offsetY"] = deltaY_;
        jsonObj["offsetX"] = 0;
        jsonObj["maxDistanceX"] = 0;
        jsonObj["proportionX"] = 0;
    } else {
        jsonObj["offsetX"] = deltaY_;
        jsonObj["offsetY"] = 0;
        jsonObj["maxDistanceY"] = 0;
        jsonObj["proportionY"] = 0;
    }
    return jsonObj.dump();
}

void ListScrollIndexObj::ParseEventParams(ArkUI_NodeEvent* event)
{
    auto comp_event = Keels_ArkUI_NodeEvent_GetNodeComponentEvent(event);
    if (comp_event == nullptr) {
        // [TODO] log error
        return;
    }
    startIndex_ = comp_event->data[0].i32;
    endIndex_ = comp_event->data[1].i32;
    nodeHandle_ = Keels_ArkUI_NodeEvent_GetNodeHandle(event);
    return;
}

std::string ListScrollIndexObj::ParamsToJsonString()
{
    nlohmann::json jsonObj;
    jsonObj["firstVisible"] = startIndex_;
    jsonObj["lastVisible"] = endIndex_;
    auto renderNode = RenderNodeRegister::GetRenderNodeByNodeHandle(nodeHandle_);
    auto listNode = std::static_pointer_cast<ListNode>(renderNode);
    if (listNode) {
        float firstVisibleRatio = listNode->CalculateVisibleRatio(startIndex_);
        float lastVisibleRatio = listNode->CalculateVisibleRatio(endIndex_);
        jsonObj["firstVisibleRatio"] = firstVisibleRatio;
        jsonObj["lastVisibleRatio"] = lastVisibleRatio;
        jsonObj["firstFullyVisible"] =
            (std::fabs(firstVisibleRatio - 1.0f) > LIST_FULLY_VISIBLE_EPSILON) ? startIndex_ + 1 : startIndex_;
        jsonObj["lastFullyVisible"] =
            (std::fabs(lastVisibleRatio - 1.0f) > LIST_FULLY_VISIBLE_EPSILON) ? endIndex_ - 1 : endIndex_;
    } else {
        jsonObj["firstVisibleRatio"] = 0.0f;
        jsonObj["lastVisibleRatio"] = 0.0f;
        jsonObj["firstFullyVisible"] = startIndex_;
        jsonObj["lastFullyVisible"] = endIndex_;
    }
    return jsonObj.dump();
}

} // namespace OHOS::Ace::Framework::TNFrontend
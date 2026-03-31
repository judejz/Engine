#include "swiper_obj.h"

#include "render/render_node_register.h"

#include "render/swiper_node.h"
#include "third_party/nlohmann/json.hpp"

namespace OHOS::Ace::Framework::TNFrontend {
constexpr static int MOVE_STATE_IDLE = 0;
constexpr static int MOVE_STATE_DRAG = 1;
constexpr static int MOVE_STATE_SLIDING = 2;
void SwiperChangedObj::ParseEventParams(Keels_ArkUI_NodeEvent* event)
{
    auto params = Keels_ArkUI_NodeEvent_GetNodeComponentEvent(event);
    if (params == nullptr) {
        // [TODO] log error
        return;
    }
    current_ = params->data[0].i32;
    auto nodeHandle = Keels_ArkUI_NodeEvent_GetNodeHandle(event);
    auto renderNode = RenderNodeRegister::GetRenderNodeByNodeHandle(nodeHandle);
    if (auto swiperNode = std::static_pointer_cast<SwiperNode>(renderNode)) {
        autoPlay_ = swiperNode.get()->GetAutoPlay();
    }
    return;
}

std::string SwiperChangedObj::ParamsToJsonString()
{
    nlohmann::json jsonObj;
    jsonObj["position"] = current_;
    jsonObj["scrollType"] = autoPlay_ ? 2 : 1;
    return jsonObj.dump();
}

void SwiperTransitionObj::ParseEventParams(Keels_ArkUI_NodeEvent* event)
{
    auto nodeHandle = Keels_ArkUI_NodeEvent_GetNodeHandle(event);
    auto params = Keels_ArkUI_NodeEvent_GetNodeComponentEvent(event);
    if (params == nullptr) {
        // [TODO] log error
        return;
    }
    curIndex = params->data[0].i32;
    otherIndex = params->data[1].i32;
    removeRatio = params->data[2].f32;
    if (std::fabs(removeRatio) < 1e-3) {
        removeRatio = 0;
    }
    if (std::fabs(1 - removeRatio) < 1e-3) {
        removeRatio = 1;
    }
    itemLength = params->data[3].f32;
    // Based on the ratio and otherIndex, the index (decimal) of the center can be calculated.
    // If the center is greater than curIndex, it is left sliding. Otherwise, it's a right swipe.
    count_ = NativeNodeApi::GetTotalChildCount(nodeHandle);
    center = otherIndex - removeRatio;
    if (center < 0) {
        center += count_;
    }
    // Determine the direction of sliding settings
    // Consider the special case of 0->max
    direction = center >= curIndex ? SwiperTransitionObj::LEFT : SwiperTransitionObj::RIGHT;
    if (ceil(center) == count_ && curIndex == 0) {
        direction = SwiperTransitionObj::RIGHT;
    }
    move_val_ = params->data[2].f32;
    return;
}

std::string SwiperTransitionObj::ParamsToJsonString()
{
    if (removeRatio < 0) {
        return "";
    }
    nlohmann::json jsonObj;
    int from, to;
    float ratio;
    if (direction == SwiperTransitionObj::LEFT) {
        from = floor(center);
        to = from;
        ratio = fmod(center, 1);
    } else {
        // Handle right swipe
        from = ceil(center);
        from %= count_;
        to = from;
        ratio = fmod(center, 1);
        if (ratio != 0) {
            to = from - 1;
        }
        if (to < 0) {
            to += count_;
        }
    }
    jsonObj["position"] = to;
    jsonObj["currentPosition"] = from;
    jsonObj["positionOffset"] = ratio;
    jsonObj["positionOffsetPixels"] = ratio * itemLength;
    return jsonObj.dump();
}

void SwiperAnimationStartObj::ParseEventParams(Keels_ArkUI_NodeEvent* event)
{
    auto params = Keels_ArkUI_NodeEvent_GetNodeComponentEvent(event);
    if (params == nullptr) {
        // [TODO] log error
        return;
    }
    curIndex = params->data[0].i32;
    targetIndex = params->data[1].i32;
    offset = params->data[2].f32;
    return;
}

std::string SwiperAnimationStartObj::ParamsToJsonString()
{
    nlohmann::json jsonObj;
    jsonObj["state"] = MOVE_STATE_SLIDING;
    jsonObj["currentPosition"] = curIndex;
    return jsonObj.dump();
}

void SwiperAnimationEndObj::ParseEventParams(Keels_ArkUI_NodeEvent* event)
{
    auto params = Keels_ArkUI_NodeEvent_GetNodeComponentEvent(event);
    if (params == nullptr) {
        // [TODO] log error
        return;
    }
    curIndex = params->data[0].i32;
    offset = params->data[2].f32;
    return;
}

std::string SwiperAnimationEndObj::ParamsToJsonString()
{
    nlohmann::json jsonObj;
    jsonObj["state"] = MOVE_STATE_IDLE;
    jsonObj["currentPosition"] = curIndex;
    return jsonObj.dump();
}

void SwiperGestureObj::ParseEventParams(Keels_ArkUI_NodeEvent* event)
{
    auto params = Keels_ArkUI_NodeEvent_GetNodeComponentEvent(event);
    if (params == nullptr) {
        // [TODO] log error
        return;
    }
    curIndex = params->data[0].i32;
    offset = params->data[1].f32;
    return;
}

std::string SwiperGestureObj::ParamsToJsonString()
{
    nlohmann::json jsonObj;
    jsonObj["state"] = MOVE_STATE_DRAG;
    jsonObj["currentPosition"] = curIndex;
    return jsonObj.dump();
}
} // namespace OHOS::Ace::Framework::TNFrontend

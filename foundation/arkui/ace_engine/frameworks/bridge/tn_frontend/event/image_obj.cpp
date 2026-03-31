#include "image_obj.h"

#include "third_party/nlohmann/json.hpp"

namespace OHOS::Ace::Framework::TNFrontend {
void ImageCompleteObj::ParseEventParams(Keels_ArkUI_NodeEvent* event)
{
    auto params = Keels_ArkUI_NodeEvent_GetNodeComponentEvent(event);
    if (params == nullptr) {
        return;
    }

    loadingStatus_ = params->data[0].i32;
    width_ = params->data[1].f32;
    height_ = params->data[2].f32;
    componentWidth_ = params->data[3].f32;
    componentHeight_ = params->data[4].f32;
    contentOffsetX_ = params->data[5].f32;
    contentOffsetY_ = params->data[6].f32;
    contentWidth_ = params->data[7].f32;
    contentHeight_ = params->data[8].f32;
}

std::string ImageCompleteObj::ParamsToJsonString()
{
    nlohmann::json jsonObj;
    jsonObj["loadingStatus_"] = loadingStatus_;
    jsonObj["width_"] = width_;
    jsonObj["height_"] = height_;
    jsonObj["componentWidth_"] = componentWidth_;
    jsonObj["componentHeight_"] = componentHeight_;
    jsonObj["contentOffsetX_"] = contentOffsetX_;
    jsonObj["contentOffsetY_"] = contentOffsetY_;
    jsonObj["contentWidth_"] = contentWidth_;
    jsonObj["contentHeight_"] = contentHeight_;
    return jsonObj.dump();
}

void ImageErrorObj::ParseEventParams(Keels_ArkUI_NodeEvent* event)
{
    return;
}

std::string ImageErrorObj::ParamsToJsonString()
{
    return "{}";
}
} // namespace OHOS::Ace::Framework::TNFrontend

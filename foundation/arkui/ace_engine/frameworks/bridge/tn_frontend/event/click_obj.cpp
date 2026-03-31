#include "click_obj.h"

#include "third_party/nlohmann/json.hpp"

namespace OHOS::Ace::Framework::TNFrontend {
void ClickObj::ParseEventParams(Keels_ArkUI_NodeEvent* event)
{
    auto params = Keels_ArkUI_NodeEvent_GetNodeComponentEvent(event);
    if (params == nullptr) {
        // [TODO] log error
        return;
    }
    screenX_ = params->data[6].f32;
    screenY_ = params->data[7].f32;
}

std::string ClickObj::ParamsToJsonString()
{
    nlohmann::json jsonObj;
    jsonObj["screenX_"] = screenX_;
    jsonObj["screenY_"] = screenY_;
    return jsonObj.dump();
}
} // namespace OHOS::Ace::Framework::TNFrontend

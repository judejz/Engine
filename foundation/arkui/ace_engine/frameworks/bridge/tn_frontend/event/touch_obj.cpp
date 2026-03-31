#include "touch_obj.h"

#include "api/native_node_api.h"
#include "render/render_node.h"
#include "third_party/nlohmann/json.hpp"

namespace OHOS::Ace::Framework::TNFrontend {
void TouchObj::ParseEventParams(Keels_ArkUI_NodeEvent* event)
{
    if (event == nullptr) {
        return;
    }

    auto inputEvent = Keels_ArkUI_NodeEvent_GetInputEvent(event);
    if (inputEvent == nullptr) {
        return;
    }

    Keels_ArkUI_PointerEvent_SetStopPropagation(inputEvent, true);

    auto touchAction = Keels_ArkUI_UIInputEvent_GetAction(inputEvent);
    switch (touchAction) {
        case UI_TOUCH_EVENT_ACTION_DOWN:
            actionType_ = GestureEventActionType::ACCEPT;
            break;
        case UI_TOUCH_EVENT_ACTION_MOVE:
            actionType_ = GestureEventActionType::UPDATE;
            break;
        case UI_TOUCH_EVENT_ACTION_UP:
            actionType_ = GestureEventActionType::END;
            break;
        case UI_TOUCH_EVENT_ACTION_CANCEL:
            actionType_ = GestureEventActionType::CANCEL;
            break;
        default:
            break;
    }

    screenX_ = Keels_ArkUI_PointerEvent_GetDisplayX(inputEvent);
    screenY_ = Keels_ArkUI_PointerEvent_GetDisplayY(inputEvent);
}

std::string TouchObj::ParamsToJsonString()
{
    nlohmann::json params;
    params["actionType_"] = static_cast<int>(actionType_);
    params["screenX"] = screenX_;
    params["screenY"] = screenY_;
    return params.dump();
}
} // namespace OHOS::Ace::Framework::TNFrontend

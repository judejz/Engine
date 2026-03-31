#include "gesture_obj.h"

#include "third_party/nlohmann/json.hpp"
#include "utility/utils.h"

namespace OHOS::Ace::Framework::TNFrontend {
void GestureObj::ParseEventParams(Keels_ArkUI_GestureEvent* event)
{
    auto inputEvent = Keels_ArkUI_GestureEvent_GetRawInputEvent(event);
    if (inputEvent == nullptr) {
        OH_LOG_Print(LOG_APP, LOG_ERROR, DEFAULT_LOG_DOMAIN, DEFAULT_LOG_TAG,
            "[EventReceiver::ReceiveGesture] get raw ui input event failed");
        return;
    }
    Keels_ArkUI_PointerEvent_SetStopPropagation(inputEvent, true);
    actionType_ = static_cast<GestureEventActionType>(Keels_ArkUI_GestureEvent_GetActionType(event));
    clientX_ = Utils::PXToVP(Keels_ArkUI_PointerEvent_GetX(inputEvent));
    clientY_ = Utils::PXToVP(Keels_ArkUI_PointerEvent_GetY(inputEvent));
    pageX_ = Utils::PXToVP(Keels_ArkUI_PointerEvent_GetWindowX(inputEvent));
    pageY_ = Utils::PXToVP(Keels_ArkUI_PointerEvent_GetWindowY(inputEvent));
    screenX_ = Utils::PXToVP(Keels_ArkUI_PointerEvent_GetDisplayX(inputEvent));
    screenY_ = Utils::PXToVP(Keels_ArkUI_PointerEvent_GetDisplayY(inputEvent));
}

std::string GestureObj::ParamsToJsonString()
{
    nlohmann::json jsonObj;
    jsonObj["actionType_"] = static_cast<std::underlying_type_t<GestureEventActionType>>(actionType_);
    jsonObj["clientX"] = clientX_;
    jsonObj["clientY"] = clientY_;
    jsonObj["pageX"] = pageX_;
    jsonObj["pageY"] = pageY_;
    jsonObj["screenX"] = screenX_;
    jsonObj["screenY"] = screenY_;
    return jsonObj.dump();
}
} // namespace OHOS::Ace::Framework::TNFrontend

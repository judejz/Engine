//
// Created on 2025/12/26.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".

#include "input_obj.h"
#include "third_party/nlohmann/json.hpp"

namespace OHOS::Ace::Framework::TNFrontend {
void InputObj::ParseEventParams(Keels_ArkUI_NodeEvent* event)
{
    Keels_ArkUI_StringAsyncEvent* ptr_ev_string = Keels_ArkUI_NodeEvent_GetStringAsyncEvent(event);
    if (ptr_ev_string != nullptr && ptr_ev_string->pStr != nullptr) {
        value_ = ptr_ev_string->pStr;
    }
}

std::string InputObj::ParamsToJsonString()
{
    nlohmann::json jsonObj;
    jsonObj["text"] = value_;
    return jsonObj.dump();
}

} // namespace OHOS::Ace::Framework::TNFrontend
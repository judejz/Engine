//
// Created on 2025/12/26.
//
// Node APIs are not fully supported. To solve the compilation error of the interface cannot be found,
// please include "napi/native_api.h".

#ifndef TNFRONTEND_EVENT_INPUT_OBJ_H
#define TNFRONTEND_EVENT_INPUT_OBJ_H

#include "event_obj.h"

namespace OHOS::Ace::Framework::TNFrontend {
class InputObj : public EventObj {
public:
    InputObj() = default;
    ~InputObj() = default;

    void ParseEventParams(Keels_ArkUI_NodeEvent* event) override;
    std::string ParamsToJsonString() override;

private:
    std::string value_;
};
} // namespace OHOS::Ace::Framework::TNFrontend
#endif // TNFRONTEND_EVENT_INPUT_OBJ_H
#ifndef TNFRONTEND_EVENT_GESTUREOBJ_H
#define TNFRONTEND_EVENT_GESTUREOBJ_H

#include <string>

#include "event_common_types.h"
#include "native_gesture_api.h"

namespace OHOS::Ace::Framework::TNFrontend {
class GestureObj {
public:
    GestureObj() = default;
    virtual ~GestureObj() = default;

    virtual void ParseEventParams(Keels_ArkUI_GestureEvent* event);
    virtual std::string ParamsToJsonString();

private:
    GestureEventActionType actionType_ = GestureEventActionType::ACCEPT;
    float clientX_ = 0.0f;
    float clientY_ = 0.0f;
    float pageX_ = 0.0f;
    float pageY_ = 0.0f;
    float screenX_ = 0.0f;
    float screenY_ = 0.0f;
};
} // namespace OHOS::Ace::Framework::TNFrontend

#endif // TNFRONTEND_EVENT_GESTUREOBJ_H
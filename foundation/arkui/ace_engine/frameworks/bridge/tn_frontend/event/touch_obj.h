#ifndef TNFRONTEND_EVENT_TOUCHOBJ_H
#define TNFRONTEND_EVENT_TOUCHOBJ_H

#include <string>
#include "event_obj.h"
#include "event_common_types.h"

namespace OHOS::Ace::Framework::TNFrontend {
class TouchObj : public EventObj {
public:
    TouchObj() = default;
    virtual ~TouchObj() = default;

    void ParseEventParams(Keels_ArkUI_NodeEvent* event) override;
    std::string ParamsToJsonString() override;

private:
    GestureEventActionType actionType_ = GestureEventActionType::ACCEPT;
    float screenX_ = 0.0f;
    float screenY_ = 0.0f;
};
} // namespace OHOS::Ace::Framework::TNFrontend

#endif // TNFRONTEND_EVENT_TOUCHOBJ_H

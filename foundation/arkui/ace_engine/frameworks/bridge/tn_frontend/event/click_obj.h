#ifndef TNFRONTEND_EVENT_CLICKOBJ_H
#define TNFRONTEND_EVENT_CLICKOBJ_H

#include "event_obj.h"

namespace OHOS::Ace::Framework::TNFrontend {
class ClickObj : public EventObj {
public:
    ClickObj() = default;
    ~ClickObj() = default;

    void ParseEventParams(Keels_ArkUI_NodeEvent* event) override;
    std::string ParamsToJsonString() override;

private:
    float screenX_ = 0.0f;
    float screenY_ = 0.0f;
};
} // namespace OHOS::Ace::Framework::TNFrontend

#endif // TNFRONTEND_EVENT_CLICKOBJ_H
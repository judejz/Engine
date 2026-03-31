#ifndef TNFRONTEND_EVENT_EVENTOBJ_H
#define TNFRONTEND_EVENT_EVENTOBJ_H

#include <string>
#include "api/native_node_api.h"

namespace OHOS::Ace::Framework::TNFrontend {
class EventObj {
public:
    EventObj() = default;
    virtual ~EventObj() = default;

    virtual void ParseEventParams(Keels_ArkUI_NodeEvent* event) = 0;
    virtual std::string ParamsToJsonString() = 0;
};

class CommonObj : public EventObj {
public:
    CommonObj() = default;
    ~CommonObj() = default;

    void ParseEventParams(Keels_ArkUI_NodeEvent* event) override {}
    std::string ParamsToJsonString() override
    {
        return "{}";
    }
};
} // namespace OHOS::Ace::Framework::TNFrontend

#endif // TNFRONTEND_EVENT_EVENTOBJ_H
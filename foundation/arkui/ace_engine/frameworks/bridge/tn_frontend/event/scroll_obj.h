#ifndef TNFRONTEND_EVENT_SCROLLOBJ_H
#define TNFRONTEND_EVENT_SCROLLOBJ_H

#include "event_obj.h"
#include "render/render_node.h"

namespace OHOS::Ace::Framework::TNFrontend {
class ScrollObj : public EventObj {
public:
    ScrollObj() = default;
    ~ScrollObj() = default;

    void ParseEventParams(ArkUI_NodeEvent* event) override;
    std::string ParamsToJsonString() override;

private:
    float scrollX_;
    float scrollY_;
    float deltaY_ = 0;
    int32_t scrollState_;
    Keels_ArkUI_NodeHandle nodeHandle_ = nullptr;
};

class ListScrollIndexObj : public EventObj {
public:
    ListScrollIndexObj() = default;
    ~ListScrollIndexObj() = default;

    void ParseEventParams(Keels_ArkUI_NodeEvent* event) override;
    std::string ParamsToJsonString() override;

private:
    int32_t startIndex_;
    int32_t endIndex_;
    Keels_ArkUI_NodeHandle nodeHandle_ = nullptr;
};
} // namespace OHOS::Ace::Framework::TNFrontend

#endif // TNFRONTEND_EVENT_SCROLLOBJ_H

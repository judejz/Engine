#ifndef TNFRONTEND_EVENT_IMAGEOBJ_H
#define TNFRONTEND_EVENT_IMAGEOBJ_H

#include "event_obj.h"

namespace OHOS::Ace::Framework::TNFrontend {
class ImageCompleteObj : public EventObj {
public:
    ImageCompleteObj() = default;
    ~ImageCompleteObj() = default;

    void ParseEventParams(Keels_ArkUI_NodeEvent* event) override;
    std::string ParamsToJsonString() override;

    int32_t loadingStatus_ = 0.0f;
    float width_ = 0.0f;
    float height_ = 0.0f;
    float componentWidth_ = 0.0f;
    float componentHeight_ = 0.0f;
    float contentOffsetX_ = 0.0f;
    float contentOffsetY_ = 0.0f;
    float contentWidth_ = 0.0f;
    float contentHeight_ = 0.0f;
};

class ImageErrorObj : public EventObj {
public:
    ImageErrorObj() = default;
    ~ImageErrorObj() = default;

    void ParseEventParams(Keels_ArkUI_NodeEvent* event) override;
    std::string ParamsToJsonString() override;
};
} // namespace OHOS::Ace::Framework::TNFrontend

#endif // TNFRONTEND_EVENT_IMAGEOBJ_H
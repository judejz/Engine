#ifndef TNFRONTEND_EVENT_SWIPEROBJ_H
#define TNFRONTEND_EVENT_SWIPEROBJ_H

#include "event_obj.h"

namespace OHOS::Ace::Framework::TNFrontend {
class SwiperChangedObj : public EventObj {
public:
    SwiperChangedObj() = default;
    ~SwiperChangedObj() = default;

    void ParseEventParams(Keels_ArkUI_NodeEvent* event) override;
    std::string ParamsToJsonString() override;

private:
    int32_t current_;
    bool autoPlay_ = false;
};

class SwiperTransitionObj : public EventObj {
public:
    enum Direction { UNDEFINED = -1, LEFT, RIGHT };

    SwiperTransitionObj() = default;
    ~SwiperTransitionObj() = default;

    void ParseEventParams(Keels_ArkUI_NodeEvent* event) override;
    std::string ParamsToJsonString() override;

private:
    int count_;
    int32_t curIndex;
    int32_t otherIndex;
    float removeRatio;
    float itemLength;
    float move_val_ = 0.0;
    float center;
    Direction direction = UNDEFINED;
};

class SwiperAnimationStartObj : public EventObj {
public:
    SwiperAnimationStartObj() = default;
    ~SwiperAnimationStartObj() = default;

    void ParseEventParams(Keels_ArkUI_NodeEvent* event) override;
    std::string ParamsToJsonString() override;

private:
    int32_t curIndex;
    int32_t targetIndex;
    float offset;
};

class SwiperAnimationEndObj : public EventObj {
public:
    SwiperAnimationEndObj() = default;
    ~SwiperAnimationEndObj() = default;

    void ParseEventParams(Keels_ArkUI_NodeEvent* event) override;
    std::string ParamsToJsonString() override;

private:
    int32_t curIndex;
    float offset;
};

class SwiperGestureObj : public EventObj {
public:
    SwiperGestureObj() = default;
    ~SwiperGestureObj() = default;

    void ParseEventParams(Keels_ArkUI_NodeEvent* event) override;
    std::string ParamsToJsonString() override;

private:
    int32_t curIndex;
    float offset;
};
} // namespace OHOS::Ace::Framework::TNFrontend

#endif // TNFRONTEND_EVENT_SWIPEROBJ_H
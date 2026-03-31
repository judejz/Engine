#ifndef TNFRONTEND_RENDER_SWIPERNODE_H
#define TNFRONTEND_RENDER_SWIPERNODE_H

#include "render_node.h"
#include "timer/ui_timer.h"

namespace OHOS::Ace::Framework::TNFrontend {
enum class LoopEndDirection : uint8_t {
    FORWARD = 1,
    BACK_AND_FORTH,
};

struct SwiperAttributes {
    int index = 0;
    LoopEndDirection loopEndDirection = LoopEndDirection::FORWARD;
    float interval = SWIPER_DEFAULT_INTERVAL_TIME;
    bool disableSwiping = false;
    bool autoPlay = false;
    bool circle = false;
    bool vertical = false;
};

class SwiperNode : public RenderNode {
public:
    SwiperNode(NodeID id);
    ~SwiperNode() {};

    NodeKind GetKind() const override;
    void SetSwiperAttributes(const SwiperAttributes& attrs, bool isFirstSet, int64_t dataWrapId);
    int GetCurMoveState() const;
    void SetCurMoveState(const int val);
    bool GetAutoPlay() const;
    void FlipPage(int index, bool animated);
    void StartAutoPlay();
    void StopAutoPlay();

private:
    struct CycleParams {
        int32_t index = 0;
        int32_t jumpCount = 1;
        int32_t loopBase = 1;
        int32_t flag = 1;
        std::shared_ptr<SwiperNode> swiperNode;
        bool ready = false;
    };

    void CheckAutoPlay(const SwiperAttributes& attrs);
    void IntervalAutoPlay(const SwiperAttributes& attrs, uint32_t intervalTime);

    std::shared_ptr<UITimer> uiTimer_;
    SwiperAttributes attrs_ {};
    int curMoveState_ = -1;
    int64_t prevDataWrapId_ = -1;
};
} // namespace OHOS::Ace::Framework::TNFrontend

#endif // TNFRONTEND_RENDER_SWIPERNODE_H

#include "swiper_node.h"

#include <cstdint>

#include "api/native_node_api.h"

namespace OHOS::Ace::Framework::TNFrontend {
SwiperNode::SwiperNode(NodeID id) : RenderNode(id, NativeNodeApi::CreateNode(KEELS_ARKUI_NODE_SWIPER)) {}

NodeKind SwiperNode::GetKind() const
{
    return NodeKind::SWIPER;
}

void SwiperNode::SetSwiperAttributes(const SwiperAttributes& attrs, bool isFirstSet, int64_t dataWrapId)
{
    // default attributs
    if (isFirstSet) {
        auto indicatorItem = Utils::GetAttributeItemByNumberValue(false);
        NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_SWIPER_SHOW_INDICATOR, &indicatorItem);
        auto alignmentItem = Utils::GetAttributeItemByNumberValue(KEELS_ARKUI_ALIGNMENT_TOP_START);
        NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_ALIGNMENT, &alignmentItem);
        auto curveItem = Utils::GetAttributeItemByNumberValue(KEELS_ARKUI_CURVE_LINEAR);
        NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_SWIPER_CURVE, &curveItem);
        auto durationItem = Utils::GetAttributeItemByNumberValue(SWIPER_DEFAULT_DURATION);
        NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_SWIPER_DURATION, &durationItem);
    }

    // set index only when first set or dataWrapId changed
    if (isFirstSet || dataWrapId != prevDataWrapId_) {
        auto indexItem = Utils::GetAttributeItemByNumberValue(std::isnan(attrs.index) ? 0 : attrs.index);
        NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_SWIPER_INDEX, &indexItem);
    }

    if (isFirstSet || attrs_.autoPlay != attrs.autoPlay || attrs_.loopEndDirection != attrs.loopEndDirection) {
        CheckAutoPlay(attrs);
        auto autoPlayItem =
            Utils::GetAttributeItemByNumberValue(attrs.autoPlay && attrs.loopEndDirection == LoopEndDirection::FORWARD);
        NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_SWIPER_AUTO_PLAY, &autoPlayItem);
    }

    if (isFirstSet || attrs_.circle != attrs.circle) {
        auto loopItem = Utils::GetAttributeItemByNumberValue(attrs.circle);
        NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_SWIPER_LOOP, &loopItem);
    }

    if (isFirstSet || attrs_.interval != attrs.interval) {
        auto intervalItem = Utils::GetAttributeItemByNumberValue(attrs.interval);
        NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_SWIPER_INTERVAL, &intervalItem);
    }

    if (isFirstSet || attrs_.interval != attrs.interval) {
        auto verticalItem = Utils::GetAttributeItemByNumberValue(attrs.vertical);
        NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_SWIPER_VERTICAL, &verticalItem);
    }

    if (isFirstSet || attrs_.disableSwiping != attrs.disableSwiping) {
        auto disableSwipingItem = Utils::GetAttributeItemByNumberValue(attrs.disableSwiping);
        NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_SWIPER_DISABLE_SWIPE, &disableSwipingItem);
    }

    prevDataWrapId_ = dataWrapId;
    // [TODO]: isIndicator_/nextMargin/prevMargin/displayCount
    attrs_ = attrs;
}

void SwiperNode::CheckAutoPlay(const SwiperAttributes& attrs)
{
    if (!attrs.autoPlay || attrs.loopEndDirection == LoopEndDirection::FORWARD) {
        uiTimer_ = nullptr;
        return;
    }

    uint32_t intervalTime = attrs.interval >= 1000 ? attrs.interval : 2000;
    if (uiTimer_) {
        // If there was a timer before and two timers had the same time (time and direction), skipped.
        if (uiTimer_->GetTime() == intervalTime &&
            uiTimer_->GetDirection() == static_cast<uint32_t>(attrs.loopEndDirection)) {
            return;
        }
        // If there was a timer before and the two timers had different times, the old timer needs to be removed.
        uiTimer_ = nullptr;
    }

    IntervalAutoPlay(attrs, intervalTime);
}

void SwiperNode::IntervalAutoPlay(const SwiperAttributes& attrs, uint32_t intervalTime)
{
    CycleParams* params = new CycleParams();
    params->index = attrs.index;
    params->jumpCount = 1;
    params->swiperNode = std::static_pointer_cast<SwiperNode>(shared_from_this());
    uiTimer_ = std::make_shared<UITimer>();
    uiTimer_->TimerStart(
        NapiEnvironment::GetEnv(), params, intervalTime, static_cast<int>(attrs.loopEndDirection), [](void* userdata) {
            CycleParams* params = (CycleParams*)userdata;
            auto swiperNode = params->swiperNode;
            if (params->ready) {
                auto item = Utils::GetAttributeItemByNumberValue(params->index, params->flag);
                NativeNodeApi::SetAttribute(swiperNode->GetNodeHandle(), KEELS_NODE_SWIPER_SWIPE_TO_INDEX, &item);
            }
            params->ready = true;
            int count = NativeNodeApi::GetTotalChildCount(params->swiperNode->GetNodeHandle());
            if (params->jumpCount == 1 && params->index + 1 >= count) {
                params->jumpCount = -1;
            }
            if (params->jumpCount == -1 && params->index - 1 < 0) {
                params->jumpCount = 1;
            }
            params->index += params->jumpCount;
        });
}

int SwiperNode::GetCurMoveState() const
{
    return curMoveState_;
}

void SwiperNode::SetCurMoveState(const int val)
{
    curMoveState_ = val;
}

bool SwiperNode::GetAutoPlay() const
{
    return attrs_.autoPlay;
}

void SwiperNode::FlipPage(int index, bool animated)
{
    auto item = Utils::GetAttributeItemByNumberValue(index, animated);
    NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_SWIPER_SWIPE_TO_INDEX, &item);
}

void SwiperNode::StartAutoPlay()
{
    attrs_.autoPlay = true;
    auto autoPlayItem = Utils::GetAttributeItemByNumberValue(attrs_.autoPlay);
    NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_SWIPER_AUTO_PLAY, &autoPlayItem);
    CheckAutoPlay(attrs_);
}

void SwiperNode::StopAutoPlay()
{
    attrs_.autoPlay = false;
    auto autoPlayItem = Utils::GetAttributeItemByNumberValue(attrs_.autoPlay);
    NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_SWIPER_AUTO_PLAY, &autoPlayItem);
    CheckAutoPlay(attrs_);
}

} // namespace OHOS::Ace::Framework::TNFrontend

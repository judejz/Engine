#include "event_factory.h"

#include "click_obj.h"
#include "image_obj.h"
#include "swiper_obj.h"
#include "scroll_obj.h"
#include "input_obj.h"
#include "touch_obj.h"

namespace OHOS::Ace::Framework::TNFrontend {
static FactoryRegister g_factoryRegister {};
#define REGISTER_EVENT_INFO(eventKind, arkEventType, eventObjT) \
    EventFactory::GetInstance().RegisterEventInfo(              \
        eventKind, arkEventType, []() { return std::make_shared<eventObjT>(); });

FactoryRegister::FactoryRegister()
{
    // [TODO] register other events, not gestures
    REGISTER_EVENT_INFO(EventKind::ON_CLICK, KEELS_NODE_ON_CLICK, ClickObj);
    REGISTER_EVENT_INFO(EventKind::ON_BLUR, KEELS_NODE_NODE_ON_BLUR, CommonObj);
    REGISTER_EVENT_INFO(EventKind::ON_FOCUS, KEELS_NODE_NODE_ON_FOCUS, CommonObj);
    REGISTER_EVENT_INFO(EventKind::ON_APPEAR, KEELS_NODE_EVENT_ON_APPEAR, CommonObj);
    REGISTER_EVENT_INFO(EventKind::ON_ATTACHED, KEELS_NODE_EVENT_ON_ATTACH, CommonObj);
    REGISTER_EVENT_INFO(
        EventKind::ON_SWIPER_DID_SCROLL, KEELS_NODE_SWIPER_EVENT_ON_CONTENT_DID_SCROLL, SwiperTransitionObj);
    REGISTER_EVENT_INFO(EventKind::ON_SWIPER_CHANGE, KEELS_NODE_SWIPER_EVENT_ON_CHANGE, SwiperChangedObj);
    REGISTER_EVENT_INFO(
        EventKind::ON_SWIPER_ANIMATION_START, KEELS_NODE_SWIPER_EVENT_ON_ANIMATION_START, SwiperAnimationStartObj);
    REGISTER_EVENT_INFO(
        EventKind::ON_SWIPER_ANIMATION_END, KEELS_NODE_SWIPER_EVENT_ON_ANIMATION_END, SwiperAnimationEndObj);
    REGISTER_EVENT_INFO(EventKind::ON_SWIPER_GESTURE_SWIPE, KEELS_NODE_SWIPER_EVENT_ON_GESTURE_SWIPE, SwiperGestureObj);
    REGISTER_EVENT_INFO(EventKind::ON_SCROLL, KEELS_NODE_SCROLL_EVENT_ON_SCROLL, ScrollObj);
    REGISTER_EVENT_INFO(EventKind::ON_SCROLL_START, KEELS_NODE_SCROLL_EVENT_ON_SCROLL_START, ScrollObj);
    REGISTER_EVENT_INFO(EventKind::ON_SCROLL_END, KEELS_NODE_SCROLL_EVENT_ON_SCROLL_STOP, ScrollObj);
    REGISTER_EVENT_INFO(EventKind::ON_IMAGE_COMPLETE, KEELS_NODE_IMAGE_ON_COMPLETE, ImageCompleteObj);
    REGISTER_EVENT_INFO(EventKind::ON_IMAGE_ERROR, KEELS_NODE_IMAGE_ON_ERROR, ImageErrorObj);
    REGISTER_EVENT_INFO(
        EventKind::ON_TEXT_INPUT_CHANGE, KEELS_NODE_TEXT_INPUT_ON_CHANGE, InputObj); // share event with text_area
    REGISTER_EVENT_INFO(
        EventKind::ON_TEXT_INPUT_SUBMIT, KEELS_NODE_TEXT_INPUT_ON_SUBMIT, CommonObj); // share event with text_area
    REGISTER_EVENT_INFO(EventKind::ON_LIST_SCROLL_INDEX, KEELS_NODE_LIST_ON_SCROLL_INDEX, ListScrollIndexObj);
    REGISTER_EVENT_INFO(EventKind::ON_LIST_DID_SCROLL, KEELS_NODE_LIST_ON_DID_SCROLL, ScrollObj);
    REGISTER_EVENT_INFO(EventKind::ON_REACH_START, KEELS_NODE_SCROLL_EVENT_ON_REACH_START, CommonObj);
    REGISTER_EVENT_INFO(EventKind::ON_REACH_END, KEELS_NODE_SCROLL_EVENT_ON_REACH_END, CommonObj);
    REGISTER_EVENT_INFO(EventKind::ON_TOUCH, KEELS_NODE_TOUCH_EVENT, TouchObj);
}

EventFactory& EventFactory::GetInstance()
{
    static EventFactory instance {};
    return instance;
}

EventKind EventFactory::ToEventKind(Keels_ArkUI_NodeEventType type) const
{
    static const std::unordered_map<Keels_ArkUI_NodeEventType, EventKind> toEventKindMap = {
        { KEELS_NODE_ON_CLICK, EventKind::ON_CLICK },
        { KEELS_NODE_NODE_ON_BLUR, EventKind::ON_BLUR },
        { KEELS_NODE_NODE_ON_FOCUS, EventKind::ON_FOCUS },
        { KEELS_NODE_EVENT_ON_APPEAR, EventKind::ON_APPEAR },
        { KEELS_NODE_EVENT_ON_ATTACH, EventKind::ON_ATTACHED },
        { KEELS_NODE_SWIPER_EVENT_ON_CONTENT_DID_SCROLL, EventKind::ON_SWIPER_DID_SCROLL },
        { KEELS_NODE_SWIPER_EVENT_ON_CHANGE, EventKind::ON_SWIPER_CHANGE },
        { KEELS_NODE_SWIPER_EVENT_ON_ANIMATION_START, EventKind::ON_SWIPER_ANIMATION_START },
        { KEELS_NODE_SWIPER_EVENT_ON_ANIMATION_END, EventKind::ON_SWIPER_ANIMATION_END },
        { KEELS_NODE_SWIPER_EVENT_ON_GESTURE_SWIPE, EventKind::ON_SWIPER_GESTURE_SWIPE },
        { KEELS_NODE_SCROLL_EVENT_ON_SCROLL, EventKind::ON_SCROLL },
        { KEELS_NODE_SCROLL_EVENT_ON_SCROLL_START, EventKind::ON_SCROLL_START },
        { KEELS_NODE_SCROLL_EVENT_ON_SCROLL_STOP, EventKind::ON_SCROLL_END },
        { KEELS_NODE_IMAGE_ON_COMPLETE, EventKind::ON_IMAGE_COMPLETE },
        { KEELS_NODE_IMAGE_ON_ERROR, EventKind::ON_IMAGE_ERROR },
        { KEELS_NODE_TOUCH_EVENT, EventKind::ON_TOUCH },
        { KEELS_NODE_TEXT_INPUT_ON_CHANGE, EventKind::ON_TEXT_INPUT_CHANGE }, // share event with text_area
        { KEELS_NODE_TEXT_INPUT_ON_SUBMIT, EventKind::ON_TEXT_INPUT_SUBMIT }, // share event with text_area
        { KEELS_NODE_LIST_ON_SCROLL_INDEX, EventKind::ON_LIST_SCROLL_INDEX },
        { KEELS_NODE_LIST_ON_DID_SCROLL, EventKind::ON_LIST_DID_SCROLL },
        { KEELS_NODE_SCROLL_EVENT_ON_REACH_START, EventKind::ON_REACH_START },
        { KEELS_NODE_SCROLL_EVENT_ON_REACH_END, EventKind::ON_REACH_END },
    };
    auto it = toEventKindMap.find(type);
    if (it == toEventKindMap.end()) {
        // [TODO] log error
        return EventKind::UNKNOWN;
    }
    return it->second;
}

std::pair<Keels_ArkUI_NodeEventType, bool> EventFactory::ToArkUIEventType(EventKind kind) const
{
    auto idx = static_cast<std::underlying_type_t<EventKind>>(kind);
    if (idx == 0 || idx >= factory_.size()) {
        // [TODO] log error
        Keels_ArkUI_NodeEventType dummy {};
        return { dummy, false };
    }
    return { factory_[idx].type, true };
}

std::shared_ptr<EventObj> EventFactory::GenEventObj(EventKind kind)
{
    auto idx = static_cast<std::underlying_type_t<EventKind>>(kind);
    if (idx >= factory_.size()) {
        // [TODO] log error
        return {};
    }
    return factory_[idx].generator();
}

void EventFactory::RegisterEventInfo(EventKind kind, Keels_ArkUI_NodeEventType type, const EventObjGenerator& generator)
{
    auto idx = static_cast<std::underlying_type_t<EventKind>>(kind);
    if (idx >= factory_.size()) {
        return;
    }
    factory_[idx].type = type;
    factory_[idx].generator = generator;
}
} // namespace OHOS::Ace::Framework::TNFrontend

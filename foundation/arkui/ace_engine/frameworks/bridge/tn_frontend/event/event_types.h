#ifndef TNFRONTEND_EVENT_EVENTCOMMONTYPES_H
#define TNFRONTEND_EVENT_EVENTCOMMONTYPES_H

#include <functional>
#include <unordered_map>

#include "general/constants.h"

namespace OHOS::Ace::Framework::TNFrontend {
using EventCallbackID = uint32_t;
using EventCallback = std::function<void(const std::string&)>;
using EventCallbacksMap = std::unordered_map<EventCallbackID, EventCallback>;

enum class EventKind : uint8_t {
    UNKNOWN = 0,
    // common
    ON_CLICK,
    ON_BLUR,
    ON_FOCUS,
    ON_TOUCH,
    ON_APPEAR,
    ON_ATTACHED,
    // swiper
    ON_SWIPER_DID_SCROLL,
    ON_SWIPER_CHANGE,
    ON_SWIPER_ANIMATION_START,
    ON_SWIPER_ANIMATION_END,
    ON_SWIPER_GESTURE_SWIPE,
    // scroll
    ON_SCROLL,
    ON_SCROLL_START,
    ON_SCROLL_END,
    ON_REACH_START,
    ON_REACH_END,
    // image
    ON_IMAGE_COMPLETE,
    ON_IMAGE_ERROR,
    // text input
    ON_TEXT_INPUT_CHANGE,
    ON_TEXT_INPUT_SUBMIT,
    // list
    ON_LIST_SCROLL_INDEX,
    ON_LIST_DID_SCROLL,
    EVENT_END,

    // gesture
    GESTURE_START,
    LONG_PRESS,
    PAN,
    GESTURE_END,
};

enum class GestureDirection : uint8_t {
    ALL = 0b1111,
    HORIZONTAL = 0b0011,
    VERTICAL = 0b1100,
    LEFT = 0b0001,
    RIGHT = 0b0010,
    UP = 0b0100,
    DOWN = 0b1000,
    NONE = 0,
};
// support '&' and '|' operation on GestureDirection
using GestureDirectionMask = uint8_t;

enum class GestureEventActionType : uint8_t {
    ACCEPT = 0x01,
    UPDATE = 0x02,
    END = 0x04,
    CANCEL = 0x08,
};

struct EventParam {};

struct GestureLongPressParam final : public EventParam {
    int32_t fingersNum = DEFAULT_FINGERS_NUM;
    bool repeatResult = DEFAULT_LONG_PRESS_REPEAT_RESULT;
    int32_t durationNum = DEFAULT_LONG_PRESS_DURATION_NUM;
};

struct GesturePanParam final : public EventParam {
    int32_t fingersNum = DEFAULT_FINGERS_NUM;
    GestureDirectionMask directions = DEFAULT_PAN_DIRECTIONS;
    double distanceNum = DEFAULT_PAN_DISTANCE_NUM;
};

struct GesturePinchParam final : public EventParam {
    int32_t fingersNum = DEFAULT_PINCH_FINGERS_NUM;
    double distanceNum = DEFAULT_PINCH_DISTANCE_NUM;
};

struct GestureTapParam final : public EventParam {
    int32_t countNum = DEFAULT_TAP_COUNT_NUM;
    int32_t fingersNum = DEFAULT_FINGERS_NUM;
};
} // namespace OHOS::Ace::Framework::TNFrontend

#endif // TNFRONTEND_EVENT_EVENTCOMMONTYPES_H

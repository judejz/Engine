#ifndef TNFRONTEND_CONSTANTS_H
#define TNFRONTEND_CONSTANTS_H

#include <cstddef>
#include <cstdint>

namespace OHOS::Ace::Framework::TNFrontend {
const unsigned int DEFAULT_LOG_DOMAIN = 0xFF00;
const constexpr char DEFAULT_LOG_TAG[] = "[TN&CJMP]";

const constexpr uint32_t DEFAULT_COLOR = 0xFF000000;
const constexpr uint64_t DEFAULT_RESERVED_ID_INITIAL_VALUE = 0x0000000100000000;
const constexpr size_t TRANSFORM_ARRAY_SIZE = 16;

// inner event callback id
const constexpr uint32_t INNER_EVENT_ID_ON_IMAGE_COMPLETE = 0xFFFF0000;
const constexpr uint32_t INNER_EVENT_ID_ON_LIST_DID_SCROLL = 0xFFFF0100;
const constexpr uint32_t INNER_EVENT_ID_ON_LIST_DID_SCROLL_FOR_PAGING_ENABLE = 0xFFFF101;
const constexpr uint32_t INNER_EVENT_ID_ON_LIST_SCROLL_START = 0xFFFF102;
const constexpr uint32_t INNER_EVENT_ID_ON_LIST_SCROLL_END = 0xFFFF103;
const constexpr uint32_t INNER_EVENT_ID_ON_LIST_SCROLL_INDEX = 0xFFFF104;
const constexpr uint32_t INNER_EVENT_ID_ON_LIST_SCROLL_START_FOR_AUTO_PLAY = 0xFFFF105;
const constexpr uint32_t INNER_EVENT_ID_ON_LIST_SCROLL_END_FOR_AUTO_PLAY = 0xFFFF106;
const constexpr uint32_t INNER_EVENT_ID_ON_LIST_SCROLL_INDEX_FOR_AUTO_PLAY = 0xFFFF107;
const constexpr uint32_t INNER_EVENT_ID_ON_LIST_REACH_START = 0xFFFF108;
const constexpr uint32_t INNER_EVENT_ID_ON_LIST_REACH_END = 0xFFFF109;
const constexpr uint32_t INNER_EVENT_ID_ON_LIST_TOUCH = 0xFFFF110;
const constexpr uint32_t INNER_EVENT_ID_ON_TEXT_INPUT_CHANGE = 0xFFFF0200;
const constexpr uint32_t INNER_EVENT_ID_ON_TEXT_INPUT_ON_FOCUS = 0xFFFF0201;
const constexpr uint32_t INNER_EVENT_ID_ON_TEXT_INPUT_ON_BLUR = 0xFFFF0202;

// gesture
const constexpr int32_t DEFAULT_FINGERS_NUM = 1;
const constexpr bool DEFAULT_LONG_PRESS_REPEAT_RESULT = false;
const constexpr int32_t DEFAULT_LONG_PRESS_DURATION_NUM = 500;
const constexpr uint32_t DEFAULT_PAN_DIRECTIONS = 0b1111;
const constexpr double DEFAULT_PAN_DISTANCE_NUM = 5;
const constexpr int32_t DEFAULT_PINCH_FINGERS_NUM = 2;
const constexpr double DEFAULT_PINCH_DISTANCE_NUM = 5;
const constexpr int32_t DEFAULT_TAP_COUNT_NUM = 1;

// text
const constexpr float DEFAULT_FONT_SIZE = 14.0f;
const constexpr uint32_t DEFAULT_FONT_COLOR = DEFAULT_COLOR;
const constexpr char DEFAULT_FONT_FAMILY[] = "HarmonyOS Sans";
const constexpr char PUNCTUATION_ELLIPSIS[] = "...";

// swiper
const constexpr float SWIPER_DEFAULT_INTERVAL_TIME = 5000;
const constexpr float SWIPER_DEFAULT_DURATION = 500;

// list
const constexpr uint32_t CIRCLE_INITIAL_INDEX_DIVISOR = 100;
const constexpr uint32_t LIST_DEFAULT_INTERVAL_TIME = 2000;
const constexpr float LIST_DEFAULT_FRICTION = 0.85f;
const constexpr int32_t LIST_DEFAULT_SPAN_COUNT = 1;
const constexpr float LIST_DEFAULT_SPACE = 0.0;
const constexpr uint32_t LIST_INTERVAL_MIN = 500;
const constexpr uint32_t MAX_CIRCLE_COUNT = 100000;
const constexpr float LIST_MAX_OVERSCROLL = 100;
const constexpr float LIST_BOUNCE_BACK_SPEED = 0.8f;
const constexpr float LIST_FULLY_VISIBLE_EPSILON = 0.001f;

// image
const constexpr char IMAGE_APP[] = "app";
const constexpr char IMAGE_APP_PREFIX[] = "app://";
const constexpr char IMAGE_ASSETS_PREFIX[] = "assets://";
const constexpr char IMAGE_DEFAULT_MODE[] = "fit";
const constexpr char IMAGE_FILE_PREFIX[] = "file://";
const constexpr char IMAGE_HTTP_PREFIX[] = "http";
const constexpr char IMAGE_LEGO[] = "lego";
const constexpr char IMAGE_LEGO_INFO[] = "legoInfo:";
const constexpr char IMAGE_LEGO_PREFIX[] = "lego://";
const constexpr char IMAGE_LEGO_TEXT[] = "text";
const constexpr char IMAGE_MODE_ASPECT_FILL[] = "aspectFill";
const constexpr char IMAGE_MODE_ASPECT_FIT[] = "aspectFit";
const constexpr char IMAGE_MODE_HEIGHT_FIX[] = "heightFix";
const constexpr char IMAGE_MODE_WIDTH_FIX[] = "widthFix";
const constexpr char IMAGE_MODE_SCALE_TO_FILL[] = "scaleToFill";
const constexpr char IMAGE_QRCODE[] = "QRCode";
const constexpr char IMAGE_QRCODE_PREFIX[] = "QRCode://";
const constexpr char IMAGE_RESOURCE_PREFIX[] = "resource://base/media/";

// input
const constexpr float DEFAULT_PLACEHOLDER_FONT_SIZE = 14.0f;
const constexpr int DEFAULT_PLACEHOLDER_FONT_COLOR = 0xFFA9A9A9;

} // namespace OHOS::Ace::Framework::TNFrontend

#endif // TNFRONTEND_CONSTANTS_H
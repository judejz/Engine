/*
 * Copyright (c) 2021-2022 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef FOUNDATION_ACE_FRAMEWORKS_BRIDGE_COMMON_DOM_DOM_TYPE_H
#define FOUNDATION_ACE_FRAMEWORKS_BRIDGE_COMMON_DOM_DOM_TYPE_H

#include <cstdint>

#include "base/utils/macros.h"

namespace OHOS::Ace {

using NodeId = int32_t;
ACE_FORCE_EXPORT extern const NodeId DOM_ROOT_NODE_ID_BASE;
ACE_EXPORT extern const char DOM_DEFAULT_ROOT_NODE_ID[];
// // node tag defines
// ACE_EXPORT extern const char DOM_NODE_TAG_CALENDAR[];
ACE_EXPORT extern const char DOM_NODE_TAG_SVG[];
// common attribute constants
ACE_EXPORT extern const char DOM_ID[];

// common style constants
ACE_EXPORT extern const char DOM_BACKGROUND_IMAGE_POSITION[];
ACE_EXPORT extern const char DOM_BACKGROUND_IMAGE_POSITION_LEFT[];
ACE_EXPORT extern const char DOM_BACKGROUND_IMAGE_POSITION_CENTER[];
ACE_EXPORT extern const char DOM_BACKGROUND_IMAGE_POSITION_RIGHT[];
ACE_EXPORT extern const char DOM_BACKGROUND_IMAGE_POSITION_TOP[];
ACE_EXPORT extern const char DOM_BACKGROUND_IMAGE_POSITION_BOTTOM[];
ACE_EXPORT extern const char DOM_BACKGROUND_IMAGE_REPEAT[];
ACE_EXPORT extern const char DOM_TRANSFORM[];
ACE_EXPORT extern const char DOM_ANIMATION_TIMING_FUNCTION_EASE[];
ACE_EXPORT extern const char DOM_ANIMATION_TIMING_FUNCTION_EASE_IN[];
ACE_EXPORT extern const char DOM_ANIMATION_TIMING_FUNCTION_EASE_OUT[];
ACE_EXPORT extern const char DOM_ANIMATION_TIMING_FUNCTION_EASE_IN_OUT[];
ACE_EXPORT extern const char DOM_ANIMATION_TIMING_FUNCTION_LINEAR[];
ACE_EXPORT extern const char DOM_ANIMATION_TIMING_FUNCTION_FAST_OUT_SLOW_IN[];
ACE_EXPORT extern const char DOM_ANIMATION_TIMING_FUNCTION_LINEAR_OUT_SLOW_IN[];
ACE_EXPORT extern const char DOM_ANIMATION_TIMING_FUNCTION_FAST_OUT_LINEAR_IN[];
ACE_EXPORT extern const char DOM_ANIMATION_TIMING_FUNCTION_FRICTION[];
ACE_EXPORT extern const char DOM_ANIMATION_TIMING_FUNCTION_EXTREME_DECELERATION[];
ACE_EXPORT extern const char DOM_ANIMATION_TIMING_FUNCTION_SHARP[];
ACE_EXPORT extern const char DOM_ANIMATION_TIMING_FUNCTION_RHYTHM[];
ACE_EXPORT extern const char DOM_ANIMATION_TIMING_FUNCTION_SMOOTH[];
ACE_EXPORT extern const char DOM_ANIMATION_TIMING_FUNCTION_STEPS[];
ACE_EXPORT extern const char DOM_ANIMATION_TIMING_FUNCTION_CUSTOM[];
ACE_EXPORT extern const char DOM_ANIMATION_TIMING_FUNCTION_CUBIC_BEZIER[];
ACE_EXPORT extern const char DOM_ANIMATION_TIMING_FUNCTION_SPRING[];
ACE_EXPORT extern const char DOM_ANIMATION_TIMING_FUNCTION_SPRING_MOTION[];
ACE_EXPORT extern const char DOM_ANIMATION_TIMING_FUNCTION_RESPONSIVE_SPRING_MOTION[];
ACE_EXPORT extern const char DOM_ANIMATION_TIMING_FUNCTION_INTERPOLATING_SPRING[];
ACE_EXPORT extern const char DOM_ANIMATION_FILL_MODE_NONE[];
ACE_EXPORT extern const char DOM_ANIMATION_FILL_MODE_FORWARDS[];
ACE_EXPORT extern const char DOM_ANIMATION_FILL_MODE_BACKWARDS[];
ACE_EXPORT extern const char DOM_ANIMATION_FILL_MODE_BOTH[];
ACE_EXPORT extern const char DOM_ANIMATION_NAME_TIME[];
ACE_EXPORT extern const char DOM_ANIMATION_OFFSET[];
ACE_EXPORT extern const char DOM_CLIP_PATH[];

// div node style constants
ACE_EXPORT extern const char DOM_ALIGN_CONTENT[];
ACE_EXPORT extern const char DOM_ALIGN_CONTENT_STRETCH[];
ACE_EXPORT extern const char DOM_ALIGN_CONTENT_START[];
ACE_EXPORT extern const char DOM_ALIGN_CONTENT_CENTER[];
ACE_EXPORT extern const char DOM_ALIGN_CONTENT_END[];
ACE_EXPORT extern const char DOM_ALIGN_CONTENT_BETWEEN[];
ACE_EXPORT extern const char DOM_ALIGN_CONTENT_AROUND[];
ACE_EXPORT extern const char DOM_ALIGN_ITEMS[];
ACE_EXPORT extern const char DOM_ALIGN_ITEMS_START[];
ACE_EXPORT extern const char DOM_ALIGN_ITEMS_CENTER[];
ACE_EXPORT extern const char DOM_ALIGN_ITEMS_END[];
ACE_EXPORT extern const char DOM_ALIGN_ITEMS_STRETCH[];
ACE_EXPORT extern const char DOM_ALIGN_ITEMS_BASELINE[];
ACE_EXPORT extern const char DOM_JUSTIFY_CONTENT[];
ACE_EXPORT extern const char DOM_JUSTIFY_CONTENT_START[];
ACE_EXPORT extern const char DOM_JUSTIFY_CONTENT_CENTER[];
ACE_EXPORT extern const char DOM_JUSTIFY_CONTENT_END[];
ACE_EXPORT extern const char DOM_JUSTIFY_CONTENT_BETWEEN[];
ACE_EXPORT extern const char DOM_JUSTIFY_CONTENT_AROUND[];
ACE_EXPORT extern const char DOM_JUSTIFY_CONTENT_EVENLY[];
ACE_EXPORT extern const char DOM_FLEX_WRAP[];
ACE_EXPORT extern const char DOM_WRAP[];
ACE_EXPORT extern const char DOM_DIV_CARD_TYPE[];
ACE_EXPORT extern const char DOM_DIV_CARD_BLUR[];
ACE_EXPORT extern const char DOM_DIV_EVENT_REACH_TOP[];
ACE_EXPORT extern const char DOM_DIV_EVENT_REACH_BOTTOM[];
ACE_EXPORT extern const char DOM_DIV_EVENT_REACH_START[];
ACE_EXPORT extern const char DOM_DIV_EVENT_REACH_END[];

// // objectPosition
// ACE_EXPORT extern const char DOM_IMAGE_POSITION[];
// ACE_EXPORT extern const char DOM_IMAGE_POSITION_LEFT[];
// ACE_EXPORT extern const char DOM_IMAGE_POSITION_CENTER[];
// ACE_EXPORT extern const char DOM_IMAGE_POSITION_RIGHT[];
// ACE_EXPORT extern const char DOM_IMAGE_POSITION_TOP[];
// ACE_EXPORT extern const char DOM_IMAGE_POSITION_BOTTOM[];
// ACE_EXPORT extern const char DOM_CJMP_TEXT_DECORATION_UNDERLINE[];
// ACE_EXPORT extern const char DOM_CJMP_TEXT_DECORATION_OVERLINE[];
// ACE_EXPORT extern const char DOM_CJMP_TEXT_DECORATION_LINETHROUGH[];
// ACE_EXPORT extern const char DOM_CJMP_TEXT_DECORATION_INHERIT[];
// ACE_EXPORT extern const char DOM_CJMP_TEXT_DECORATION_NONE[];
// ACE_EXPORT extern const char DOM_CJMP_TEXT_DECORATION_STYLE_SOLID[];
// ACE_EXPORT extern const char DOM_CJMP_TEXT_DECORATION_STYLE_DOUBLE[];
// ACE_EXPORT extern const char DOM_CJMP_TEXT_DECORATION_STYLE_DOTTED[];
// ACE_EXPORT extern const char DOM_CJMP_TEXT_DECORATION_STYLE_DASHED[];
// ACE_EXPORT extern const char DOM_CJMP_TEXT_DECORATION_STYLE_WAVY[];
// ACE_EXPORT extern const char DOM_CJMP_TEXT_DECORATION_STYLE_INITIAL[];
// ACE_EXPORT extern const char DOM_CJMP_TEXT_DECORATION_STYLE_INHERIT[];
// ACE_EXPORT extern const char DOM_WHITE_SPACE_NORMAL[];
// ACE_EXPORT extern const char DOM_WHITE_SPACE_PRELINE[];
// ACE_EXPORT extern const char DOM_WHITE_SPACE_PREWRAP[];
// ACE_EXPORT extern const char DOM_WHITE_SPACE_NOWRAP[];
// ACE_EXPORT extern const char DOM_WHITE_SPACE_PRE[];
// ACE_EXPORT extern const char DOM_WHITE_SPACE_INHERIT[];
// svg
ACE_EXPORT extern const char DOM_SVG_ID[];
ACE_EXPORT extern const char DOM_SVG_ANIMATION_BEGIN[];
ACE_EXPORT extern const char DOM_SVG_ANIMATION_DUR[];
ACE_EXPORT extern const char DOM_SVG_ANIMATION_END[];
ACE_EXPORT extern const char DOM_SVG_ANIMATION_MIN[];
ACE_EXPORT extern const char DOM_SVG_ANIMATION_MAX[];
ACE_EXPORT extern const char DOM_SVG_ANIMATION_RESTART[];
ACE_EXPORT extern const char DOM_SVG_ANIMATION_REPEAT_COUNT[];
ACE_EXPORT extern const char DOM_SVG_ANIMATION_REPEAT_DUR[];
ACE_EXPORT extern const char DOM_SVG_ANIMATION_FILL[];
ACE_EXPORT extern const char DOM_SVG_ANIMATION_CALC_MODE[];
ACE_EXPORT extern const char DOM_SVG_ANIMATION_VALUES[];
ACE_EXPORT extern const char DOM_SVG_ANIMATION_KEY_TIMES[];
ACE_EXPORT extern const char DOM_SVG_ANIMATION_KEY_SPLINES[];
ACE_EXPORT extern const char DOM_SVG_ANIMATION_FROM[];
ACE_EXPORT extern const char DOM_SVG_ANIMATION_TO[];
ACE_EXPORT extern const char DOM_SVG_ANIMATION_BY[];
ACE_EXPORT extern const char DOM_SVG_ANIMATION_ATTRIBUTE_NAME[];
ACE_EXPORT extern const char DOM_SVG_ANIMATION_ADDITIVE[];
ACE_EXPORT extern const char DOM_SVG_ANIMATION_ACCUMULATE[];
ACE_EXPORT extern const char DOM_SVG_ANIMATION_TYPE[];
ACE_EXPORT extern const char DOM_SVG_ANIMATION_KEY_POINTS[];
ACE_EXPORT extern const char DOM_SVG_ANIMATION_PATH[];
ACE_EXPORT extern const char DOM_SVG_ANIMATION_ROTATE[];
ACE_EXPORT extern const char DOM_SVG_ATTR_PATH[];
ACE_EXPORT extern const char DOM_SVG_START_OFFSET[];
ACE_EXPORT extern const char DOM_SVG_FILL[];
ACE_EXPORT extern const char DOM_SVG_FILL_OPACITY[];
ACE_EXPORT extern const char DOM_SVG_FILL_RULE[];
ACE_EXPORT extern const char DOM_SVG_FILTER[];
ACE_EXPORT extern const char DOM_SVG_FONT_FAMILY[];
ACE_EXPORT extern const char DOM_SVG_FONT_SIZE[];
ACE_EXPORT extern const char DOM_SVG_FONT_STYLE[];
ACE_EXPORT extern const char DOM_SVG_FONT_WEIGHT[];
ACE_EXPORT extern const char DOM_SVG_LETTER_SPACING[];
ACE_EXPORT extern const char DOM_SVG_MASK[];
ACE_EXPORT extern const char DOM_SVG_TEXT_DECORATION[];
ACE_EXPORT extern const char DOM_SVG_TEXT_LENGTH[];
ACE_EXPORT extern const char DOM_SVG_STROKE[];
ACE_EXPORT extern const char DOM_SVG_STROKE_DASHARRAY[];
ACE_EXPORT extern const char DOM_SVG_STROKE_DASHOFFSET[];
ACE_EXPORT extern const char DOM_SVG_STROKE_LINECAP[];
ACE_EXPORT extern const char DOM_SVG_STROKE_LINEJOIN[];
ACE_EXPORT extern const char DOM_SVG_STROKE_MITERLIMIT[];
ACE_EXPORT extern const char DOM_SVG_STROKE_OPACITY[];
ACE_EXPORT extern const char DOM_SVG_STROKE_WIDTH[];
ACE_EXPORT extern const char DOM_SVG_OPACITY[];
ACE_EXPORT extern const char DOM_SVG_VIEW_BOX[];
ACE_EXPORT extern const char DOM_SVG_X[];
ACE_EXPORT extern const char DOM_SVG_Y[];
ACE_EXPORT extern const char DOM_SVG_WIDTH[];
ACE_EXPORT extern const char DOM_SVG_HEIGHT[];
ACE_EXPORT extern const char DOM_SVG_DX[];
ACE_EXPORT extern const char DOM_SVG_DY[];
ACE_EXPORT extern const char DOM_SVG_RX[];
ACE_EXPORT extern const char DOM_SVG_RY[];
ACE_EXPORT extern const char DOM_SVG_D[];
ACE_EXPORT extern const char DOM_SVG_X1[];
ACE_EXPORT extern const char DOM_SVG_X2[];
ACE_EXPORT extern const char DOM_SVG_Y1[];
ACE_EXPORT extern const char DOM_SVG_Y2[];
ACE_EXPORT extern const char DOM_SVG_POINTS[];
ACE_EXPORT extern const char DOM_SVG_CX[];
ACE_EXPORT extern const char DOM_SVG_CY[];
ACE_EXPORT extern const char DOM_SVG_R[];
ACE_EXPORT extern const char DOM_SVG_ROTATE[];
ACE_EXPORT extern const char DOM_SVG_LENGTH_ADJUST[];
ACE_EXPORT extern const char DOM_SVG_MIRROR[];
ACE_EXPORT extern const char DOM_SVG_MASK_CONTENT_UNITS[];
ACE_EXPORT extern const char DOM_SVG_MASK_UNITS[];
ACE_EXPORT extern const char DOM_SVG_PATTERN_CONTENT_UNITS[];
ACE_EXPORT extern const char DOM_SVG_PATTERN_UNITS[];
ACE_EXPORT extern const char DOM_SVG_PATTERN_TRANSFORM[];
ACE_EXPORT extern const char DOM_SVG_OFFSET[];
ACE_EXPORT extern const char DOM_SVG_STOP_COLOR[];
ACE_EXPORT extern const char DOM_SVG_STOP_OPACITY[];
ACE_EXPORT extern const char DOM_SVG_GRADIENT_TRANSFORM[];
ACE_EXPORT extern const char DOM_SVG_SPREAD_METHOD[];
ACE_EXPORT extern const char DOM_SVG_FX[];
ACE_EXPORT extern const char DOM_SVG_FY[];
ACE_EXPORT extern const char DOM_SVG_FR[];
ACE_EXPORT extern const char DOM_SVG_HREF[];
ACE_EXPORT extern const char DOM_SVG_XLINK_HREF[];
ACE_EXPORT extern const char DOM_SVG_CLIP_RULE[];
ACE_EXPORT extern const char DOM_SVG_FE_IN[];
ACE_EXPORT extern const char DOM_SVG_FE_IN2[];
ACE_EXPORT extern const char DOM_SVG_FE_MODE[];
ACE_EXPORT extern const char DOM_SVG_FE_RESULT[];
ACE_EXPORT extern const char DOM_SVG_FE_COLOR_INTERPOLATION_FILTERS[];
ACE_EXPORT extern const char DOM_SVG_FE_TYPE[];
ACE_EXPORT extern const char DOM_SVG_FE_VALUES[];
ACE_EXPORT extern const char DOM_SVG_FE_FLOOD_COLOR[];
ACE_EXPORT extern const char DOM_SVG_FE_FLOOD_OPACITY[];
ACE_EXPORT extern const char DOM_SVG_FE_EDGE_MODE[];
ACE_EXPORT extern const char DOM_SVG_FE_STD_DEVIATION[];
ACE_EXPORT extern const char DOM_SVG_FE_AMPLITUDE[];
ACE_EXPORT extern const char DOM_SVG_FE_EXPONENT[];
ACE_EXPORT extern const char DOM_SVG_FE_INTERCEPT[];
ACE_EXPORT extern const char DOM_SVG_FE_SLOPE[];
ACE_EXPORT extern const char DOM_SVG_FE_TABLE_VALUES[];
ACE_EXPORT extern const char DOM_SVG_FE_K1[];
ACE_EXPORT extern const char DOM_SVG_FE_K2[];
ACE_EXPORT extern const char DOM_SVG_FE_K3[];
ACE_EXPORT extern const char DOM_SVG_FE_K4[];
ACE_EXPORT extern const char DOM_SVG_FE_OPERATOR_TYPE[];
} // namespace OHOS::Ace

#endif // FOUNDATION_ACE_FRAMEWORKS_BRIDGE_COMMON_DOM_DOM_TYPE_H

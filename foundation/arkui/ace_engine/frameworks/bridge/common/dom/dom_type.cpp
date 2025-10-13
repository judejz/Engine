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

#include "frameworks/bridge/common/dom/dom_type.h"

namespace OHOS::Ace {

// Use DOM_ROOT_NODE_ID_BASE plus page id as the root node id, to ensure it is unique,
// if not, composedElementMap_ in PipelineContext would have problem when doing page
// routing, such as pageA --> PageB --> PageA.
const NodeId DOM_ROOT_NODE_ID_BASE = 1000000;
const char DOM_DEFAULT_ROOT_NODE_ID[] = "_root";
const char DOM_NODE_TAG_SVG[] = "svg";

// common attribute constants
const char DOM_ID[] = "id";

// common style constants
const char DOM_BACKGROUND_IMAGE_POSITION[] = "backgroundPosition";
const char DOM_BACKGROUND_IMAGE_POSITION_LEFT[] = "left";
const char DOM_BACKGROUND_IMAGE_POSITION_CENTER[] = "center";
const char DOM_BACKGROUND_IMAGE_POSITION_RIGHT[] = "right";
const char DOM_BACKGROUND_IMAGE_POSITION_TOP[] = "top";
const char DOM_BACKGROUND_IMAGE_POSITION_BOTTOM[] = "bottom";
const char DOM_TRANSFORM[] = "transform";
const char DOM_ANIMATION_TIMING_FUNCTION_EASE[] = "ease";
const char DOM_ANIMATION_TIMING_FUNCTION_EASE_IN[] = "ease-in";
const char DOM_ANIMATION_TIMING_FUNCTION_EASE_OUT[] = "ease-out";
const char DOM_ANIMATION_TIMING_FUNCTION_EASE_IN_OUT[] = "ease-in-out";
const char DOM_ANIMATION_TIMING_FUNCTION_LINEAR[] = "linear";
const char DOM_ANIMATION_TIMING_FUNCTION_FAST_OUT_SLOW_IN[] = "fast-out-slow-in";
const char DOM_ANIMATION_TIMING_FUNCTION_LINEAR_OUT_SLOW_IN[] = "linear-out-slow-in";
const char DOM_ANIMATION_TIMING_FUNCTION_FAST_OUT_LINEAR_IN[] = "fast-out-linear-in";
const char DOM_ANIMATION_TIMING_FUNCTION_FRICTION[] = "friction";
const char DOM_ANIMATION_TIMING_FUNCTION_EXTREME_DECELERATION[] = "extreme-deceleration";
const char DOM_ANIMATION_TIMING_FUNCTION_SHARP[] = "sharp";
const char DOM_ANIMATION_TIMING_FUNCTION_RHYTHM[] = "rhythm";
const char DOM_ANIMATION_TIMING_FUNCTION_SMOOTH[] = "smooth";
const char DOM_ANIMATION_TIMING_FUNCTION_STEPS[] = "steps";
const char DOM_ANIMATION_TIMING_FUNCTION_CUSTOM[] = "customCallback";
const char DOM_ANIMATION_TIMING_FUNCTION_CUBIC_BEZIER[] = "cubic-bezier";
const char DOM_ANIMATION_TIMING_FUNCTION_SPRING[] = "spring";
const char DOM_ANIMATION_TIMING_FUNCTION_SPRING_MOTION[] = "spring-motion";
const char DOM_ANIMATION_TIMING_FUNCTION_RESPONSIVE_SPRING_MOTION[] = "responsive-spring-motion";
const char DOM_ANIMATION_TIMING_FUNCTION_INTERPOLATING_SPRING[] = "interpolating-spring";
const char DOM_ANIMATION_FILL_MODE_NONE[] = "none";
const char DOM_ANIMATION_FILL_MODE_FORWARDS[] = "forwards";
const char DOM_ANIMATION_FILL_MODE_BACKWARDS[] = "backwards";
const char DOM_ANIMATION_FILL_MODE_BOTH[] = "both";
const char DOM_ANIMATION_NAME_TIME[] = "time";
const char DOM_ANIMATION_OFFSET[] = "offset";
const char DOM_CLIP_PATH[] = "clipPath";

// div node style constants
const char DOM_ALIGN_CONTENT[] = "alignContent";
const char DOM_ALIGN_CONTENT_STRETCH[] = "stretch";
const char DOM_ALIGN_CONTENT_START[] = "flex-start";
const char DOM_ALIGN_CONTENT_CENTER[] = "center";
const char DOM_ALIGN_CONTENT_END[] = "flex-end";
const char DOM_ALIGN_CONTENT_BETWEEN[] = "space-between";
const char DOM_ALIGN_CONTENT_AROUND[] = "space-around";
const char DOM_ALIGN_ITEMS[] = "alignItems";
const char DOM_ALIGN_ITEMS_START[] = "flex-start";
const char DOM_ALIGN_ITEMS_CENTER[] = "center";
const char DOM_ALIGN_ITEMS_END[] = "flex-end";
const char DOM_ALIGN_ITEMS_STRETCH[] = "stretch";
const char DOM_ALIGN_ITEMS_BASELINE[] = "baseline";
const char DOM_JUSTIFY_CONTENT[] = "justifyContent";
const char DOM_JUSTIFY_CONTENT_START[] = "flex-start";
const char DOM_JUSTIFY_CONTENT_CENTER[] = "center";
const char DOM_JUSTIFY_CONTENT_END[] = "flex-end";
const char DOM_JUSTIFY_CONTENT_BETWEEN[] = "space-between";
const char DOM_JUSTIFY_CONTENT_AROUND[] = "space-around";
const char DOM_JUSTIFY_CONTENT_EVENLY[] = "space-evenly";
const char DOM_FLEX_WRAP[] = "flexWrap";
const char DOM_WRAP[] = "wrap";
const char DOM_DIV_CARD_TYPE[] = "card";
const char DOM_DIV_CARD_BLUR[] = "blureffect";
const char DOM_DIV_EVENT_REACH_TOP[] = "reachtop";
const char DOM_DIV_EVENT_REACH_BOTTOM[] = "reachbottom";
const char DOM_DIV_EVENT_REACH_START[] = "reachstart";
const char DOM_DIV_EVENT_REACH_END[] = "reachend";

// // objectPosition
// const char DOM_IMAGE_POSITION[] = "objectPosition";
// const char DOM_IMAGE_POSITION_LEFT[] = "left";
// const char DOM_IMAGE_POSITION_CENTER[] = "center";
// const char DOM_IMAGE_POSITION_RIGHT[] = "right";
// const char DOM_IMAGE_POSITION_TOP[] = "top";
// const char DOM_IMAGE_POSITION_BOTTOM[] = "bottom";
// const char DOM_CJMP_TEXT_DECORATION_UNDERLINE[] = "underline";
// const char DOM_CJMP_TEXT_DECORATION_OVERLINE[] = "overline";
// const char DOM_CJMP_TEXT_DECORATION_LINETHROUGH[] = "line-through";
// const char DOM_CJMP_TEXT_DECORATION_INHERIT[] = "inherit";
// const char DOM_CJMP_TEXT_DECORATION_NONE[] = "none";
// const char DOM_CJMP_TEXT_DECORATION_STYLE_SOLID[] = "solid";
// const char DOM_CJMP_TEXT_DECORATION_STYLE_DOUBLE[] = "double";
// const char DOM_CJMP_TEXT_DECORATION_STYLE_DOTTED[] = "dotted";
// const char DOM_CJMP_TEXT_DECORATION_STYLE_DASHED[] = "dashed";
// const char DOM_CJMP_TEXT_DECORATION_STYLE_WAVY[] = "wavy";
// const char DOM_CJMP_TEXT_DECORATION_STYLE_INITIAL[] = "initial";
// const char DOM_CJMP_TEXT_DECORATION_STYLE_INHERIT[] = "inherit";
// const char DOM_TEXT_CJMP_FONT_STYLE_ITALIC[] = "italic";
// const char DOM_TEXT_CJMP_FONT_STYLE_NORMAL[] = "normal";
// const char DOM_TEXT_WORD_BREAK[] = "wordBreak";
// const char DOM_TEXT_FONT_VARIANT[] = "fontVariant";
// const char DOM_TEXT_FONT_FEATURE_SETTINGS[] = "fontFeatureSettings";
// const char DOM_TEXT_ADAPT_HEIGHT[] = "adaptHeight";
// const char DOM_TEXT_VERTICAL_ALIGN[] = "textValign";
// const char DOM_WHITE_SPACE_NORMAL[] = "normal";
// const char DOM_WHITE_SPACE_PRELINE[] = "pre-line";
// const char DOM_WHITE_SPACE_PREWRAP[] = "pre-wrap";
// const char DOM_WHITE_SPACE_NOWRAP[] = "nowrap";
// const char DOM_WHITE_SPACE_PRE[] = "pre";
// const char DOM_WHITE_SPACE_INHERIT[] = "inherit";
// svg
const char DOM_SVG_ID[] = "svgId";
const char DOM_SVG_ANIMATION_BEGIN[] = "begin";
const char DOM_SVG_ANIMATION_DUR[] = "dur";
const char DOM_SVG_ANIMATION_END[] = "end";
const char DOM_SVG_ANIMATION_MIN[] = "min";
const char DOM_SVG_ANIMATION_MAX[] = "max";
const char DOM_SVG_ANIMATION_RESTART[] = "restart";
const char DOM_SVG_ANIMATION_REPEAT_COUNT[] = "repeatcount";
const char DOM_SVG_ANIMATION_REPEAT_DUR[] = "repeatdur";
const char DOM_SVG_ANIMATION_FILL[] = "fill";
const char DOM_SVG_ANIMATION_CALC_MODE[] = "calcmode";
const char DOM_SVG_ANIMATION_VALUES[] = "values";
const char DOM_SVG_ANIMATION_KEY_TIMES[] = "keytimes";
const char DOM_SVG_ANIMATION_KEY_SPLINES[] = "keysplines";
const char DOM_SVG_ANIMATION_FROM[] = "from";
const char DOM_SVG_ANIMATION_TO[] = "to";
const char DOM_SVG_ANIMATION_BY[] = "by";
const char DOM_SVG_ANIMATION_ATTRIBUTE_NAME[] = "attributename";
const char DOM_SVG_ANIMATION_ADDITIVE[] = "additive";
const char DOM_SVG_ANIMATION_ACCUMULATE[] = "accumulate";
const char DOM_SVG_ANIMATION_TYPE[] = "type";
const char DOM_SVG_ANIMATION_KEY_POINTS[] = "keypoints";
const char DOM_SVG_ANIMATION_PATH[] = "path";
const char DOM_SVG_ANIMATION_ROTATE[] = "rotate";
const char DOM_SVG_ATTR_PATH[] = "path";
const char DOM_SVG_START_OFFSET[] = "startoffset";
const char DOM_SVG_FILL[] = "fill";
const char DOM_SVG_FILL_OPACITY[] = "fillOpacity";
const char DOM_SVG_FILL_RULE[] = "fillRule";
const char DOM_SVG_FILTER[] = "filter";
const char DOM_SVG_FONT_FAMILY[] = "fontFamily";
const char DOM_SVG_FONT_SIZE[] = "fontSize";
const char DOM_SVG_FONT_STYLE[] = "fontStyle";
const char DOM_SVG_FONT_WEIGHT[] = "fontWeight";
const char DOM_SVG_LETTER_SPACING[] = "letterSpacing";
const char DOM_SVG_TEXT_DECORATION[] = "textDecoration";
const char DOM_SVG_TEXT_LENGTH[] = "textlength";
const char DOM_SVG_MASK[] = "mask";
const char DOM_SVG_STROKE[] = "stroke";
const char DOM_SVG_STROKE_DASHARRAY[] = "strokeDasharray";
const char DOM_SVG_STROKE_DASHOFFSET[] = "strokeDashoffset";
const char DOM_SVG_STROKE_LINECAP[] = "strokeLinecap";
const char DOM_SVG_STROKE_LINEJOIN[] = "strokeLinejoin";
const char DOM_SVG_STROKE_MITERLIMIT[] = "strokeMiterlimit";
const char DOM_SVG_STROKE_OPACITY[] = "strokeOpacity";
const char DOM_SVG_STROKE_WIDTH[] = "strokeWidth";
const char DOM_SVG_OPACITY[] = "opacity";
const char DOM_SVG_VIEW_BOX[] = "viewbox";
const char DOM_SVG_X[] = "x";
const char DOM_SVG_Y[] = "y";
const char DOM_SVG_WIDTH[] = "width";
const char DOM_SVG_HEIGHT[] = "height";
const char DOM_SVG_DX[] = "dx";
const char DOM_SVG_DY[] = "dy";
const char DOM_SVG_RX[] = "rx";
const char DOM_SVG_RY[] = "ry";
const char DOM_SVG_D[] = "d";
const char DOM_SVG_X1[] = "x1";
const char DOM_SVG_X2[] = "x2";
const char DOM_SVG_Y1[] = "y1";
const char DOM_SVG_Y2[] = "y2";
const char DOM_SVG_POINTS[] = "points";
const char DOM_SVG_CX[] = "cx";
const char DOM_SVG_CY[] = "cy";
const char DOM_SVG_R[] = "r";
const char DOM_SVG_ROTATE[] = "rotate";
const char DOM_SVG_LENGTH_ADJUST[] = "lengthadjust";
const char DOM_SVG_MIRROR[] = "automirror";
const char DOM_SVG_MASK_CONTENT_UNITS[] = "maskcontentunits";
const char DOM_SVG_MASK_UNITS[] = "maskunits";
const char DOM_SVG_PATTERN_CONTENT_UNITS[] = "patterncontentunits";
const char DOM_SVG_PATTERN_UNITS[] = "patternunits";
const char DOM_SVG_PATTERN_TRANSFORM[] = "patterntransform";
const char DOM_SVG_OFFSET[] = "offset";
const char DOM_SVG_STOP_COLOR[] = "stopColor";
const char DOM_SVG_STOP_OPACITY[] = "stopOpacity";
const char DOM_SVG_GRADIENT_TRANSFORM[] = "gradienttransform";
const char DOM_SVG_SPREAD_METHOD[] = "spreadmethod";
const char DOM_SVG_FX[] = "fx";
const char DOM_SVG_FY[] = "fy";
const char DOM_SVG_FR[] = "fr";
const char DOM_SVG_HREF[] = "href";
const char DOM_SVG_XLINK_HREF[] = "xlink:href";
const char DOM_SVG_CLIP_RULE[] = "clipRule";
const char DOM_SVG_FE_IN[] = "in";
const char DOM_SVG_FE_IN2[] = "in2";
const char DOM_SVG_FE_MODE[] = "mode";
const char DOM_SVG_FE_RESULT[] = "result";
const char DOM_SVG_FE_COLOR_INTERPOLATION_FILTERS[] = "color-interpolation-filters";
const char DOM_SVG_FE_TYPE[] = "type";
const char DOM_SVG_FE_VALUES[] = "values";
const char DOM_SVG_FE_FLOOD_COLOR[] = "flood-color";
const char DOM_SVG_FE_FLOOD_OPACITY[] = "flood-opacity";
const char DOM_SVG_FE_EDGE_MODE[] = "edgemode";
const char DOM_SVG_FE_STD_DEVIATION[] = "stddeviation";
const char DOM_SVG_FE_AMPLITUDE[] = "amplitude";
const char DOM_SVG_FE_EXPONENT[] = "exponent";
const char DOM_SVG_FE_INTERCEPT[] = "intercept";
const char DOM_SVG_FE_SLOPE[] = "slope";
const char DOM_SVG_FE_TABLE_VALUES[] = "tablevalues";
const char DOM_SVG_FE_K1[] = "k1";
const char DOM_SVG_FE_K2[] = "k2";
const char DOM_SVG_FE_K3[] = "k3";
const char DOM_SVG_FE_K4[] = "k4";
const char DOM_SVG_FE_OPERATOR_TYPE[] = "operator";
} // namespace OHOS::Ace

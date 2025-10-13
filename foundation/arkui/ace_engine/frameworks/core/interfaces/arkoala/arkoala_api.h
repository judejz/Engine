/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef FOUNDATION_ACE_FRAMEWORKS_CORE_INTERFACES_ARKOALA_API_H
#define FOUNDATION_ACE_FRAMEWORKS_CORE_INTERFACES_ARKOALA_API_H

/*
 * ATTENTION. Keep this file self contained.
 * Make sure it has all necessary type declarations.
 * Do not include anything to this header file.
 */

#ifdef __cplusplus
extern "C" {
#endif

#define ARKUI_FULL_API_VERSION 123
// When changing ARKUI_BASIC_API_VERSION, ARKUI_FULL_API_VERSION must be
// increased as well.
#define ARKUI_NODE_API_VERSION 123

#define ARKUI_BASIC_API_VERSION 8
#define ARKUI_EXTENDED_API_VERSION 8
#define ARKUI_NODE_GRAPHICS_API_VERSION 5
#define ARKUI_NODE_MODIFIERS_API_VERSION 7
#define ARKUI_AUTO_GENERATE_NODE_ID (-2)
#define ARKUI_MAX_ANCHOR_ID_SIZE 50

enum ArkUIAPIVariantKind {
    BASIC = 1,
    FULL = 2,
    GRAPHICS = 3,
    EXTENDED = 4,
    COUNT = EXTENDED + 1,
};

typedef enum {
    ARKUI_NODE_FLAG_TS = 0,
    ARKUI_NODE_FLAG_C = 1,
} ArkUINodeFlag;

typedef int ArkUI_Bool;
typedef int CJMP_ArkUI_Int32;
typedef unsigned int ArkUI_Uint32;
typedef long long ArkUI_Int64;
typedef float ArkUI_Float32;
typedef double ArkUI_Float64;
typedef const char* ArkUI_CharPtr;
typedef unsigned long long ArkUI_Uint64;

// Several opaque struct declarations.
struct _ArkUIVMContext;
struct _ArkUIPipelineContext;
struct _ArkUIVMObject;
struct _ArkUINode;
struct _ArkUICanvas;
struct _ArkUIPaint;
struct _ArkUIFont;
struct _KeelsComponentController;
struct _ArkUINodeAdapter;
struct CJMP_ArkUI_SystemFontStyleEvent;
struct CJMP_ArkUI_WaterFlowSectionOption;
struct CJMP_ArkUI_ListItemSwipeActionOption;
struct CJMP_ArkUI_ListItemSwipeActionItem;
struct CJMP_ArkUI_ListChildrenMainSize;
struct _ArkUINodeContent;

typedef _ArkUINode* CJMP_ArkUINodeHandle;
typedef _ArkUIVMContext* ArkUIVMContext;
typedef _ArkUIPipelineContext* ArkUIPipelineContext;
typedef _ArkUIVMObject* ArkUIVMObject;
typedef _ArkUICanvas* ArkUICanvasHandle;
typedef _ArkUIPaint* ArkUIPaintHandle;
typedef _ArkUIFont* ArkUIFontHandle;
typedef _KeelsComponentController* KeelsComponentControllerHandle;
typedef _ArkUINodeAdapter* ArkUINodeAdapterHandle;
typedef CJMP_ArkUI_WaterFlowSectionOption* ArkUIWaterFlowSectionOption;
typedef CJMP_ArkUI_ListItemSwipeActionOption* ArkUIListItemSwipeActionOptionHandle;
typedef CJMP_ArkUI_ListItemSwipeActionItem* ArkUIListItemSwipeActionItemHandle;
typedef CJMP_ArkUI_ListChildrenMainSize* ArkUIListChildrenMainSize;
typedef _ArkUINodeContent* ArkUINodeContentHandle;

struct ArkUICanvasArcOptions {
    ArkUI_Float32 x;
    ArkUI_Float32 y;
    ArkUI_Float32 radius;
    ArkUI_Float32 startAngle;
    ArkUI_Float32 endAngle;
    ArkUI_Bool counterclockwise;
};

struct _ArkUICurve;
typedef _ArkUICurve* CJMP_ArkUICurveHandle;

struct ArkUIRect {
    ArkUI_Float32 x;
    ArkUI_Float32 y;
    ArkUI_Float32 width;
    ArkUI_Float32 height;
};

struct ArkUICornerRadius {
    ArkUI_Float32 topLeft;
    ArkUI_Float32 topRight;
    ArkUI_Float32 bottomLeft;
    ArkUI_Float32 bottomRight;
};

typedef struct _ArkUIDialog* CJMP_ArkUIDialogHandle;

struct ArkUITouchPoint {
    CJMP_ArkUI_Int32 id;
    ArkUI_Int64 pressedTime;
    ArkUI_Float32 screenX;
    ArkUI_Float32 screenY;
    ArkUI_Float32 windowX;
    ArkUI_Float32 windowY;
    ArkUI_Float32 nodeX;
    ArkUI_Float32 nodeY;
    ArkUI_Float64 pressure;
    ArkUI_Float32 contactAreaWidth;
    ArkUI_Float32 contactAreaHeight;
    ArkUI_Float64 tiltX;
    ArkUI_Float64 tiltY;
    ArkUI_Float32 toolX;
    ArkUI_Float32 toolY;
    ArkUI_Float32 toolWidth;
    ArkUI_Float32 toolHeight;
    ArkUI_Float32 rawX;
    ArkUI_Float32 rawY;
    CJMP_ArkUI_Int32 toolType;
};

struct ArkUIOffsetType {
    ArkUI_Float32 xComponent;
    ArkUI_Float32 yComponent;
};

struct ArkUIEventTarget {
    ArkUI_CharPtr id;
    ArkUI_CharPtr type;
    ArkUIRect area;
    ArkUIOffsetType origin;
};

/**
 * @brief 定义手势事件类型。
 *
 * @since 12
 */
typedef enum {
    /** 手势事件触发。 */
    ARKUI_GESTURE_EVENT_ACTION_ACCEPT = 0x01,

    /** 手势事件更新。 */
    ARKUI_GESTURE_EVENT_ACTION_UPDATE = 0x02,

    /** 手势事件结束。 */
    ARKUI_GESTURE_EVENT_ACTION_END = 0x04,

    /** 手势事件取消。 */
    ARKUI_GESTURE_EVENT_ACTION_CANCEL = 0x08,
} ArkUIGestureEventActionType;

struct ArkUIHistoryTouchEvent {
    CJMP_ArkUI_Int32 action;
    CJMP_ArkUI_Int32 sourceType;
    ArkUI_Int64 timeStamp;
    ArkUITouchPoint actionTouchPoint;
    ArkUITouchPoint* touchPointes;
    ArkUI_Uint32 touchPointSize;
};

struct ArkUITouchEvent {
    CJMP_ArkUI_Int32 action;
    /** Time stamp of the current event. */
    ArkUI_Int64 timeStamp;
    ArkUITouchPoint actionTouchPoint;
    ArkUITouchPoint* touchPointes;
    ArkUI_Uint32 touchPointSize;
    ArkUIHistoryTouchEvent* historyEvents;
    ArkUI_Uint32 historySize;
    CJMP_ArkUI_Int32 sourceType;
    ArkUIEventTarget target;

    /**
     * @brief Prevents events from bubbling further to the parent node for processing.
     *
     */
    bool stopPropagation;

    /**
     * @brief Blocks the current node's default event handling behavior, allowing events
     * to bubble up further.
     *
     */
    bool preventDefault;

    CJMP_ArkUI_Int32 subKind; // CJMP_ArkUIEventSubKind actually
    CJMP_ArkUI_Int32 interceptResult;
};

struct ArkUIMouseEvent {
    CJMP_ArkUI_Int32 action;
    CJMP_ArkUI_Int32 button;
    ArkUI_Int64 timeStamp;
    ArkUITouchPoint actionTouchPoint;
    CJMP_ArkUI_Int32 subKind;
    CJMP_ArkUI_Int32 sourceType;
    CJMP_ArkUI_Int32 interceptResult;
};

struct ArkUIDragEvent {
    void* unifiedData;
    void* unifiedDataSummary;
    bool isSuitGetData;
    CJMP_ArkUI_Int32 dragResult;
    ArkUI_Float64 touchPointX;
    ArkUI_Float64 touchPointY;
    ArkUI_Float64 previewRectWidth;
    ArkUI_Float64 previewRectHeight;
    ArkUI_Float64 velocityX;
    ArkUI_Float64 velocityY;
    ArkUI_Float64 velocity;
    ArkUI_Float64 windowX;
    ArkUI_Float64 windowY;
    ArkUI_Float64 displayX;
    ArkUI_Float64 displayY;
    ArkUI_Float64 screenX;
    ArkUI_Float64 screenY;
    ArkUI_Uint64 modifierKeyState;
    CJMP_ArkUI_Int32 dragBehavior;
    bool useCustomDropAnimation;
    CJMP_ArkUI_Int32 subKind;
    CJMP_ArkUI_Int32 preDragStatus;
    CJMP_ArkUI_Int32 dataTypesCount;
    ArkUI_CharPtr* dataTypes;
    CJMP_ArkUI_Int32 dataTypesMaxStrLength;
};

struct ArkUIStringAndFloat {
    ArkUI_Float32 value;
    ArkUI_CharPtr valueStr;
};

struct ArkUIResourceColorType {
    ArkUI_Uint32 number;
    ArkUI_CharPtr string;
};

struct ArkUIIconsStruct {
    ArkUI_CharPtr ShowIconInfo;
    ArkUI_CharPtr HiddenIconInfo;
    ArkUI_CharPtr SwitchingIconInfo;
};

struct ArkUIIconOptionsStruct {
    ArkUI_Float32 value;
    CJMP_ArkUI_Int32 unit;
    CJMP_ArkUI_Int32 color;
    ArkUI_CharPtr src;
};

struct ArkUIFontStruct {
    ArkUI_Float32 fontSizeNumber;
    CJMP_ArkUI_Int32 fontSizeUnit;
    CJMP_ArkUI_Int32 fontWeight;
    CJMP_ArkUI_Int32 fontStyle;
    ArkUI_CharPtr* fontFamilies;
    ArkUI_Uint32 familyLength;
};

struct ArkUIFontWithOptionsStruct {
    ArkUI_Float32 fontSizeNumber;
    CJMP_ArkUI_Int32 fontSizeUnit;
    CJMP_ArkUI_Int32 fontWeight;
    CJMP_ArkUI_Int32 fontStyle;
    ArkUI_CharPtr* fontFamilies;
    ArkUI_Uint32 familyLength;
    CJMP_ArkUI_Int32 variableFontWeight;
    ArkUI_Bool enableVariableFontWeight;
};

struct ArkUIFontWeightWithOptionsStruct {
    ArkUI_CharPtr weight;
    CJMP_ArkUI_Int32 variableFontWeight;
    ArkUI_Bool enableVariableFontWeight;
};

struct ArkUISearchButtonOptionsStruct {
    ArkUI_CharPtr value;
    ArkUI_Float32 sizeValue;
    CJMP_ArkUI_Int32 sizeUnit;
    CJMP_ArkUI_Int32 fontColor;
};

struct ArkUISizeType {
    ArkUI_Float32 value;
    CJMP_ArkUI_Int32 unit;
    ArkUI_CharPtr string;
};

struct ArkUITextShadowStruct {
    ArkUI_Float32 radius;
    ArkUI_Uint32 type;
    ArkUI_Uint32 color;
    ArkUI_Float32 offsetX;
    ArkUI_Float32 offsetY;
    ArkUI_Uint32 fill;
};

struct ArkUITextDetectConfigStruct {
    ArkUI_CharPtr types;
    void* onResult;
    ArkUI_Uint32 entityColor;
    CJMP_ArkUI_Int32 entityDecorationType;
    ArkUI_Uint32 entityDecorationColor;
    CJMP_ArkUI_Int32 entityDecorationStyle;
};

struct ArkUIImagePropertiesStruct {
    ArkUI_CharPtr src;
    ArkUI_Float32 number[4];
    CJMP_ArkUI_Int32 unit[4];
    char* calc[4];
    CJMP_ArkUI_Int32 duration;
};

struct ArkUILengthType {
    ArkUI_CharPtr string;
    ArkUI_Float32 number;
    CJMP_ArkUI_Int32 unit;
};

struct ArkUIResourceLength {
    ArkUI_Float32 value;
    CJMP_ArkUI_Int32 unit;
    ArkUI_CharPtr string;
};
struct ArkUIPasswordIconType {
    ArkUI_CharPtr showResult;
    ArkUI_CharPtr showBundleName;
    ArkUI_CharPtr showModuleName;
    ArkUI_CharPtr hideResult;
    ArkUI_CharPtr hideBundleName;
    ArkUI_CharPtr hideModuleName;
};

struct ArkUIPlaceholderFontType {
    const struct ArkUILengthType* size;
    ArkUI_CharPtr weight;
    ArkUI_CharPtr* fontFamilies;
    ArkUI_Uint32 length;
    CJMP_ArkUI_Int32 style;
    CJMP_ArkUI_Int32 weightEnum;
};

struct ArkUIProgressStyle {
    ArkUI_Float32 strokeWidthValue;
    CJMP_ArkUI_Int32 strokeWidthUnit;
    ArkUI_Float32 borderWidthValue;
    CJMP_ArkUI_Int32 borderWidthUnit;
    CJMP_ArkUI_Int32 scaleCount;
    CJMP_ArkUI_Int32 status;
    ArkUI_Float32 scaleWidthValue;
    CJMP_ArkUI_Int32 scaleWidthUnit;
    ArkUI_Float32 strokeRadiusValue;
    CJMP_ArkUI_Int32 strokeRadiusUnit;
    ArkUI_Bool enableSmoothEffect;
    ArkUI_Float32 borderColor;
    ArkUI_CharPtr content;
    ArkUI_Float32 fontColor;
    ArkUI_Bool enableScanEffect;
    ArkUI_Bool shadow;
    ArkUI_Bool showDefaultPercentage;
    ArkUIFontStruct fontInfo;
};

struct ArkUIGradientType {
    const ArkUI_Uint32* color;
    const ArkUILengthType* offset;
    const ArkUI_Float32* weight;
    const ArkUI_Uint32* gradientLength;
    ArkUI_Uint32 length;
    ArkUI_Uint32 type;
};

struct ArkUIDimensionType {
    ArkUI_Float32 value;
    CJMP_ArkUI_Int32 units;
};

struct ArkUIChainAnimationOptionsType {
    ArkUI_Float32 minSpace;
    ArkUI_Float32 maxSpace;
    ArkUI_Float32 conductivity;
    ArkUI_Float32 intensity;
    ArkUI_Float32 stiffness;
    ArkUI_Float32 damping;
    CJMP_ArkUI_Int32 edgeEffect;
    CJMP_ArkUI_Int32 minSpaceUnits;
    CJMP_ArkUI_Int32 maxSpaceUnits;
};

struct ArkUIClipShapeOptions {
    CJMP_ArkUI_Int32 type;
    ArkUI_Float32 width;
    ArkUI_Float32 height;
    ArkUI_Float32 radiusWidth;
    ArkUI_Float32 radiusHeight;
    ArkUI_Float32 topLeftRadius;
    ArkUI_Float32 bottomLeftRadius;
    ArkUI_Float32 topRightRadius;
    ArkUI_Float32 bottomRightRadius;
    ArkUI_CharPtr commands;
};

struct ArkUIPositionOptions {
    ArkUI_Float32 x;
    ArkUI_Float32 y;
};

struct ArkUICustomShadowOptions {
    ArkUI_Float32 radius;
    ArkUI_Float32 offsetX;
    ArkUI_Float32 offsetY;
    CJMP_ArkUI_Int32 shadowType;
    ArkUI_Uint32 color;
    CJMP_ArkUI_Int32 colorStrategy;
    CJMP_ArkUI_Int32 fill;
};

struct ArkUIMaskOptions {
    ArkUI_Uint32 fill;
    ArkUI_Uint32 strokeColor;
    ArkUI_Float32 strokeWidth;
    CJMP_ArkUI_Int32 type;
    ArkUI_Float32 width;
    ArkUI_Float32 height;
    ArkUI_Float32 radiusWidth;
    ArkUI_Float32 radiusHeight;
    ArkUI_CharPtr commands;
    ArkUI_Uint32 color;
    ArkUI_Float32 value;
    ArkUI_Float32 maxValue;
    ArkUI_Float32 topLeftRadius;
    ArkUI_Float32 bottomLeftRadius;
    ArkUI_Float32 topRightRadius;
    ArkUI_Float32 bottomRightRadius;
};

struct ArkUIConstraintSizeOptions {
    ArkUI_Float32 minWidth;
    ArkUI_Float32 maxWidth;
    ArkUI_Float32 minHeight;
    ArkUI_Float32 maxHeight;
};

struct ArkUIGeometryTransitionOptions {
    ArkUI_Bool follow;
    CJMP_ArkUI_Int32 hierarchyStrategy;
};

struct ArkUIFlexOptions {
    CJMP_ArkUI_Int32 direction;
    CJMP_ArkUI_Int32 wrap;
    CJMP_ArkUI_Int32 justifyContent;
    CJMP_ArkUI_Int32 alignItems;
    CJMP_ArkUI_Int32 alignContent;
};

struct ArkUIAnimationOptionType {
    CJMP_ArkUI_Int32 duration;
    CJMP_ArkUI_Int32 curve;
    CJMP_ArkUI_Int32 delay;
    CJMP_ArkUI_Int32 iteration;
    CJMP_ArkUI_Int32 playMode;
    ArkUI_Float32 tempo;
};

struct ArkUITransformCenterType {
    ArkUI_Float32 centerX;
    ArkUI_Float32 centerY;
    ArkUI_Float32 centerZ;
};

struct ArkUIOpacityTransitionType {
    ArkUI_Float32 opacity;
    ArkUIAnimationOptionType animation;
};

struct ArkUIRotateTransitionType {
    ArkUI_Float32 xRotation;
    ArkUI_Float32 yRotation;
    ArkUI_Float32 zRotation;
    ArkUI_Float32 angle;
    ArkUI_Float32 perspective;
    ArkUIAnimationOptionType animation;
};

struct ArkUIScaleTransitionType {
    ArkUI_Float32 xScale;
    ArkUI_Float32 yScale;
    ArkUI_Float32 zScale;
    ArkUIAnimationOptionType animation;
};

struct ArkUITranslateTransitionType {
    ArkUI_Float32 xTransition;
    ArkUI_Float32 yTransition;
    ArkUI_Float32 zTransition;
    ArkUIAnimationOptionType animation;
};

struct ArkUIMoveTransitionType {
    CJMP_ArkUI_Int32 edgeType;
    ArkUIAnimationOptionType animation;
};

struct ArkUIAnchorType {
    ArkUI_Float32 xCoordinate;
    ArkUI_Float32 yCoordinate;
};

struct ArkUIAlignRulesType {
    char (*anchorIds)[ARKUI_MAX_ANCHOR_ID_SIZE];
    CJMP_ArkUI_Int32* alignTypes;
    CJMP_ArkUI_Int32 anchorCount;
    ArkUI_Float32 biasHorizontalValue;
    ArkUI_Float32 biasVerticalValue;
};

struct ArkUIImageSizeType {
    ArkUI_Float32 xValue;
    ArkUI_Float32 yValue;
    CJMP_ArkUI_Int32 xType;
    CJMP_ArkUI_Int32 yType;
};

struct ArkUIScaleType {
    ArkUI_Float32 xValue;
    ArkUI_Float32 yValue;
};

struct ArkUIRotateType {
    ArkUI_Float32 xCoordinate;
    ArkUI_Float32 yCoordinate;
    ArkUI_Float32 zCoordinate;
    ArkUI_Float32 angle;
    ArkUI_Float32 sightDistance;
};

struct ArkUIBlurStyleOptionType {
    CJMP_ArkUI_Int32 blurStyle;
    CJMP_ArkUI_Int32 colorMode;
    CJMP_ArkUI_Int32 adaptiveColor;
    ArkUI_Float32 scale;
    ArkUI_Float32 grayScaleStart;
    ArkUI_Float32 grayScaleEnd;
};

struct ArkUITextDecorationType {
    CJMP_ArkUI_Int32 decorationType;
    ArkUI_Uint32 color;
    CJMP_ArkUI_Int32 style;
};

struct ArkUIFilterColorType {
    ArkUI_Float32* filterArray;
    CJMP_ArkUI_Int32 filterSize;
};

struct ArkUISelectedDateType {
    ArkUI_Uint32 year;
    ArkUI_Uint32 month;
    ArkUI_Uint32 day;
};

struct ArkUICalendarTextStyleType {
    ArkUI_Uint32 fontColor;
    ArkUI_Float32 fontSize;
    CJMP_ArkUI_Int32 fontWeight;
};

struct ArkUIEdgeAlignType {
    CJMP_ArkUI_Int32 alignType;
    ArkUI_Float32 offsetX;
    ArkUI_Float32 offsetY;
};

struct ArkUITextBackgroundStyleOptions {
    ArkUI_Uint32 color;
    ArkUI_Float32 topLeft;
    ArkUI_Float32 topRight;
    ArkUI_Float32 bottomLeft;
    ArkUI_Float32 bottomRight;
};

struct ArkUIWaterFlowNestedScrollOptions {
    CJMP_ArkUI_Int32 scrollForward;
    CJMP_ArkUI_Int32 scrollBackward;
};

struct ArkUIBlendModeOptions {
    CJMP_ArkUI_Int32 blendMode;
    CJMP_ArkUI_Int32 blendApplyType;
};

struct ArkUIScrollerAnimationType {
    ArkUI_Float32 duration;
    CJMP_ArkUI_Int32 curve;
};

struct CJMP_ArkUI_AnimatorEvent {
    void* userData;
};

struct CJMP_ArkUI_AnimatorOnFrameEvent {
    float progress;
    void* userData;
};

struct ArkUIPopupParam {
    ArkUI_Bool isShow;
    ArkUI_Bool useCustomComponent;
    CJMP_ArkUI_Int32 placement;
    ArkUI_Uint32 maskColor;
    ArkUI_Uint32 backgroundColor;
    ArkUI_Bool enableArrow;
    ArkUI_Bool autoCancel;
    ArkUI_CharPtr message;
    void (*onStateChange)(ArkUI_Int64, ArkUI_Bool);
    ArkUI_Int64 onStateChangeId;
    ArkUI_CharPtr primaryString;
    void (*primaryAction)(ArkUI_Int64);
    ArkUI_Int64 primaryActionId;
    ArkUI_CharPtr secondaryString;
    void (*secondaryAction)(ArkUI_Int64);
    ArkUI_Int64 secondaryActionId;
};

struct ArkUISwiperMarginOptions {
    ArkUI_Float32 margin;
    ArkUI_Bool ignoreBlank;
};

struct ArkUIdividerOptions {
    ArkUI_Uint32 color;
    ArkUI_Float32 strokeWidth;
    ArkUI_Float32 startMargin;
    ArkUI_Float32 endMargin;
};

struct ArkUIMenuDividerOptions {
    ArkUIDimensionType strokeWidth;
    ArkUI_Uint32 color;
    ArkUIDimensionType startMargin;
    ArkUIDimensionType endMargin;
};

enum ArkUINodeType {
    ARKUI_TEXT = 1,
    ARKUI_SPAN,
    ARKUI_IMAGE_SPAN,
    ARKUI_IMAGE,
    ARKUI_TOGGLE,
    ARKUI_LOADING_PROGRESS,
    ARKUI_TEXT_INPUT,
    ARKUI_STACK,
    ARKUI_SCROLL,
    ARKUI_LIST,
    ARKUI_SWIPER,
    ARKUI_TEXTAREA,
    ARKUI_BUTTON,
    ARKUI_PROGRESS,
    ARKUI_CHECKBOX,
    ARKUI_COLUMN,
    ARKUI_ROW,
    ARKUI_FLEX,
    ARKUI_LIST_ITEM,
    ARKUI_TABS,
    ARKUI_NAVIGATOR,
    ARKUI_WEB,
    ARKUI_SLIDER,
    ARKUI_CANVAS,
    ARKUI_RADIO,
    ARKUI_GRID,
    KEELSCOMPONENT,
    ARKUI_SIDEBAR,
    ARKUI_REFRESH,
    ARKUI_ROOT,
    ARKUI_COMPONENT_ROOT,
    ARKUI_LIST_ITEM_GROUP,
    ARKUI_DATE_PICKER,
    ARKUI_TIME_PICKER,
    ARKUI_TEXT_PICKER,
    ARKUI_CALENDAR_PICKER,
    ARKUI_GRID_ITEM,
    ARKUI_CUSTOM,
    ARKUI_WATER_FLOW,
    ARKUI_FLOW_ITEM,
    ARKUI_RELATIVE_CONTAINER,
    ARKUI_BLANK,
    ARKUI_DIVIDER,
    ARKUI_SEARCH,
    ARKUI_GRID_ROW,
    ARKUI_GRID_COL,
    ARKUI_IMAGE_ANIMATOR,
    ARKUI_CIRCLE,
    ARKUI_TAB_CONTENT,
    ARKUI_ALPHABET_INDEXER,
    ARKUI_SELECT,
    ARKUI_NAVIGATION,
    ARKUI_CUSTOM_SPAN,
};

enum ArkUIEventCategory {
    INVALID = 0,
    SINGLE_POINTER_INPUT = 1,
    MULTI_POINTER_INPUT = 2,
    CALLBACK_EVENT = 3,
    COMPONENT_ASYNC_EVENT = 4,
    TEXT_INPUT = 5,
    GESTURE_ASYNC_EVENT = 6,
    TOUCH_EVENT = 7,
    MOUSE_INPUT_EVENT = 9,
    TEXT_ARRAY = 10,
    MIXED_EVENT = 11,
    DRAG_EVENT = 12,
};

#define ARKUI_MAX_EVENT_NUM 1000

enum CJMP_ArkUIEventSubKind {
    // common events
    ON_APPEAR = 0,
    ON_DISAPPEAR = 1,
    ON_TOUCH = 2,
    ON_CLICK = 3,
    ON_HOVER = 4,
    ON_BLUR = 5,
    ON_KEY_EVENT = 6,
    ON_MOUSE = 7,
    ON_AREA_CHANGE = 8,
    ON_VISIBLE_AREA_CHANGE = 9,
    ON_GESTURE = 10,
    ON_FOCUS = 11,
    ON_TOUCH_INTERCEPT = 12,
    ON_ATTACH,
    ON_DETACH,
    ON_ACCESSIBILITY_ACTIONS,
    ON_DRAG_START,
    ON_DRAG_ENTER,
    ON_DRAG_DROP,
    ON_DRAG_MOVE,
    ON_DRAG_LEAVE,
    ON_DRAG_END,
    ON_PRE_DRAG,
    ON_DETECT_RESULT_UPDATE = ARKUI_MAX_EVENT_NUM * ARKUI_TEXT,
    ON_IMAGE_COMPLETE = ARKUI_MAX_EVENT_NUM * ARKUI_IMAGE,
    ON_IMAGE_ERROR,
    ON_IMAGE_SVG_PLAY_FINISH,
    ON_IMAGE_DOWNLOAD_PROGRESS,
    // components events
    ON_LIST_SCROLL = ARKUI_MAX_EVENT_NUM * ARKUI_LIST,
    ON_LIST_SCROLL_INDEX,
    ON_LIST_SCROLL_START,
    ON_LIST_SCROLL_STOP,
    ON_LIST_SCROLL_FRAME_BEGIN,
    ON_LIST_WILL_SCROLL,
    ON_LIST_DID_SCROLL,
    ON_LIST_REACH_START,
    ON_LIST_REACH_END,

    ON_LIST_ITEM_SELECTED = ARKUI_MAX_EVENT_NUM * ARKUI_LIST_ITEM,

    ON_TOGGLE_CHANGE = ARKUI_MAX_EVENT_NUM * ARKUI_TOGGLE,

    ON_CHECKBOX_CHANGE = ARKUI_MAX_EVENT_NUM * ARKUI_CHECKBOX,

    ON_TEXT_INPUT_EDIT_CHANGE = ARKUI_MAX_EVENT_NUM * ARKUI_TEXT_INPUT,
    ON_TEXT_INPUT_SUBMIT,
    ON_TEXT_INPUT_CHANGE,
    ON_TEXT_INPUT_CUT,
    ON_TEXT_INPUT_PASTE,
    ON_TEXT_INPUT_TEXT_SELECTION_CHANGE,
    ON_TEXT_INPUT_CONTENT_SIZE_CHANGE,
    ON_TEXT_INPUT_INPUT_FILTER_ERROR,
    ON_TEXT_INPUT_CONTENT_SCROLL,
    ON_TEXT_INPUT_WILL_INSERT,
    ON_TEXT_INPUT_DID_INSERT,
    ON_TEXT_INPUT_WILL_DELETE,
    ON_TEXT_INPUT_DID_DELETE,

    ON_TEXTAREA_EDIT_CHANGE = ARKUI_MAX_EVENT_NUM * ARKUI_TEXTAREA,
    ON_TEXTAREA_SUBMIT,
    ON_TEXTAREA_CHANGE,
    ON_TEXTAREA_PASTE,
    ON_TEXTAREA_TEXT_SELECTION_CHANGE,
    ON_TEXTAREA_ON_SUBMIT,
    ON_TEXTAREA_CONTENT_SIZE_CHANGE,
    ON_TEXT_AREA_INPUT_FILTER_ERROR,
    ON_TEXT_AREA_CONTENT_SCROLL,
    ON_TEXT_AREA_WILL_INSERT,
    ON_TEXT_AREA_DID_INSERT,
    ON_TEXT_AREA_WILL_DELETE,
    ON_TEXT_AREA_DID_DELETE,

    ON_SWIPER_CHANGE = ARKUI_MAX_EVENT_NUM * ARKUI_SWIPER,
    ON_SWIPER_ANIMATION_START,
    ON_SWIPER_ANIMATION_END,
    ON_SWIPER_GESTURE_SWIPE,
    ON_SWIPER_DID_CONTENT_SCROLL,

    ON_SCROLL = ARKUI_MAX_EVENT_NUM * ARKUI_SCROLL,
    ON_SCROLL_FRAME_BEGIN,
    ON_SCROLL_WILL_SCROLL,
    ON_SCROLL_DID_SCROLL,
    ON_SCROLL_START,
    ON_SCROLL_STOP,
    ON_SCROLL_EDGE,
    ON_SCROLL_REACH_START,
    ON_SCROLL_REACH_END,

    ON_TABS_CHANGE = ARKUI_MAX_EVENT_NUM * ARKUI_TABS,
    ON_NAVIGATOR_CLICK = ARKUI_MAX_EVENT_NUM * ARKUI_NAVIGATOR,
    ON_WEB_INTERCEPT = ARKUI_MAX_EVENT_NUM * ARKUI_WEB,
    ON_SLIDER_CHANGE = ARKUI_MAX_EVENT_NUM * ARKUI_SLIDER,
    ON_CANVAS_READY = ARKUI_MAX_EVENT_NUM * ARKUI_CANVAS,

    ON_RADIO_CHANGE = ARKUI_MAX_EVENT_NUM * ARKUI_RADIO,

    ON_IMAGE_ANIMATOR_ON_START = ARKUI_MAX_EVENT_NUM * ARKUI_IMAGE_ANIMATOR,
    ON_IMAGE_ANIMATOR_ON_PAUSE,
    ON_IMAGE_ANIMATOR_ON_REPEAT,
    ON_IMAGE_ANIMATOR_ON_CANCEL,
    ON_IMAGE_ANIMATOR_ON_FINISH,

    ON_GRID_SCROLL = ARKUI_MAX_EVENT_NUM * ARKUI_GRID,
    ON_GRID_START,
    ON_GRID_STOP,
    ON_GRID_SCROLL_TO_INDEX,

    ON_SIDEBAR_CHANGE = ARKUI_MAX_EVENT_NUM * ARKUI_SIDEBAR,

    ON_XCOMPONENT_LOAD = ARKUI_MAX_EVENT_NUM * KEELSCOMPONENT,
    ON_XCOMPONENT_DESTROY,

    ON_REFRESH_STATE_CHANGE = ARKUI_MAX_EVENT_NUM * ARKUI_REFRESH,
    ON_REFRESH_REFRESHING,
    ON_REFRESH_ON_OFFSET_CHANGE,
    ON_REFRESH_CHANGE_EVENT,

    ON_DATE_PICKER_DATE_CHANGE = ARKUI_MAX_EVENT_NUM * ARKUI_DATE_PICKER,
    ON_TIME_PICKER_CHANGE = ARKUI_MAX_EVENT_NUM * ARKUI_TIME_PICKER,
    ON_TEXT_PICKER_CHANGE = ARKUI_MAX_EVENT_NUM * ARKUI_TEXT_PICKER,
    ON_CALENDAR_PICKER_CHANGE = ARKUI_MAX_EVENT_NUM * ARKUI_CALENDAR_PICKER,
    ON_WATER_FLOW_WILL_SCROLL = ARKUI_MAX_EVENT_NUM * ARKUI_WATER_FLOW,
    ON_WATER_FLOW_REACH_END,
    ON_WATER_FLOW_DID_SCROLL,
    ON_WATER_FLOW_SCROLL_START,
    ON_WATER_FLOW_SCROLL_STOP,
    ON_WATER_FLOW_SCROLL_FRAME_BEGIN,
    ON_WATER_FLOW_SCROLL_INDEX,
    ON_WATER_FLOW_REACH_START,

    ON_SEARCH_SUBMIT = ARKUI_MAX_EVENT_NUM * ARKUI_SEARCH,
    ON_SEARCH_CHANGE,
    ON_SEARCH_COPY,
    ON_SEARCH_CUT,
    ON_SEARCH_PASTE,

    ON_ALPHABET_INDEXER_SELECTED = ARKUI_MAX_EVENT_NUM * ARKUI_ALPHABET_INDEXER,
    ON_ALPHABET_INDEXER_REQUEST_POPUP_DATA,
    ON_ALPHABET_INDEXER_POPUP_SELECTED,
    ON_ALPHABET_INDEXER_CHANGE_EVENT,
    ON_ALPHABET_INDEXER_CREAT_CHANGE_EVENT,

    ON_SELECT_SELECT = ARKUI_MAX_EVENT_NUM * ARKUI_SELECT,
};

enum ArkUIAPIGestureAsyncEventSubKind {
    ON_ACTION = 0,
    ON_ACTION_START = 1,
    ON_ACTION_UPDATE = 2,
    ON_ACTION_END = 3,
    ON_ACTION_CANCEL = 4
};

union ArkUIAPIValue {
    CJMP_ArkUI_Int32 i32;
    ArkUI_Int64 i64;
    ArkUI_Float32 f32;
    ArkUI_Float32 f64;
};

enum ArkUIAPIValueKind {
    VALUE_KIND_INT32 = 0,
    VALUE_KIND_FLOAT32 = 1,
    VALUE_KIND_INT64 = 2,
    VALUE_KIND_FLOAT64 = 3,
};

enum ArkUIAPIEventCallbackType {
    VOID_TYPE = 0, // VOID conflicts VOID define in winnt.h
    INT_32 = 1,
    FLOAT_32 = 2,
    INT_32_ARRAY = 3,
    FLOAT_32_ARRAY = 4
};

enum ArkUIAPINodeFlags {
    NONE = 0,
    CUSTOM_MEASURE = 1 << 0,
    CUSTOM_LAYOUT = 1 << 1,
    CUSTOM_DRAW = 1 << 2,
    CUSTOM_FOREGROUND_DRAW = 1 << 3,
    CUSTOM_OVERLAY_DRAW = 1 << 4,
};

enum ArkUIGestureDirection {
    ArkUI_GESTURE_DIRECTION_NONE = 0,
    ArkUI_GESTURE_DIRECTION_LEFT = 1,
    ArkUI_GESTURE_DIRECTION_RIGHT = 2,
    ArkUI_GESTURE_DIRECTION_HORIZONTAL = 3,
    ArkUI_GESTURE_DIRECTION_UP = 4,
    ArkUI_GESTURE_DIRECTION_DOWN = 8,
    ArkUI_GESTURE_DIRECTION_VERTICAL = 12,
    ArkUI_GESTURE_DIRECTION_ALL = 15,
};

enum ArkUISwipeGestureDirection {
    ArkUI_SWIPE_GESTURE_DIRECTION_NONE = 0,
    ArkUI_SWIPE_GESTURE_DIRECTION_HORIZONTAL = 1,
    ArkUI_SWIPE_GESTURE_DIRECTION_VERTICAL = 2,
    ArkUI_SWIPE_GESTURE_DIRECTION_ALL = 3,
};

enum ArkUIScrollAlign {
    SCROLL_ALIGN_START = 0,
    SCROLL_ALIGN_CENTER,
    SCROLL_ALIGN_END,
    SCROLL_ALIGN_AUTO,
};

enum ArkUIAPICustomOp { MEASURE = 1, LAYOUT = 2, DRAW = 3 };

enum ArkUIVMKind {
    VM_JS = 1,
    VM_STS = 2,
};

// Current implementation assumes that each argument is 4 bytes,
// fix decodeEvent() in TS if it will change.
union ArkUIEventCallbackArg {
    CJMP_ArkUI_Int32 i32;
    ArkUI_Uint32 u32;
    ArkUI_Float32 f32;
};

struct ArkUIAPIEventSinglePointer {
    CJMP_ArkUI_Int32 x;
    CJMP_ArkUI_Int32 y;
    CJMP_ArkUI_Int32 state; // 0 - down, 1 - up, 2 - move
};

struct ArkUIImageSourceInfo {
    ArkUI_CharPtr url;
    void* resource;
    void* pixelMap;
    void* pixelMapArray;
};

#define ARKUI_MULTIPOINTER_ARGS_COUNT 10

struct ArkUIAPIEventMultiPointer {
    CJMP_ArkUI_Int32 count;
    CJMP_ArkUI_Int32 xs[ARKUI_MULTIPOINTER_ARGS_COUNT];
    CJMP_ArkUI_Int32 ys[ARKUI_MULTIPOINTER_ARGS_COUNT];
    CJMP_ArkUI_Int32 state[ARKUI_MULTIPOINTER_ARGS_COUNT];
};

struct ArkUIAPIEventTextInput {
    // used by c-api, should be the first place.
    ArkUI_Int64 nativeStringPtr;
    CJMP_ArkUI_Int32 subKind; // CJMP_ArkUIEventSubKind actually
};

#define ARKUI_CALLBACK_ARGS_COUNT 12

struct ArkUIAPIEventCallback {
    CJMP_ArkUI_Int32 id;
    CJMP_ArkUI_Int32 numArgs;
    CJMP_ArkUI_Int32 continuationId;
    ArkUIEventCallbackArg args[ARKUI_CALLBACK_ARGS_COUNT];
};

#define ARKUI_ASYNC_EVENT_ARGS_COUNT 12

struct ArkUINodeAsyncEvent {
    // used by c-api, should be the first place.
    ArkUIEventCallbackArg data[ARKUI_ASYNC_EVENT_ARGS_COUNT];
    CJMP_ArkUI_Int32 subKind; // CJMP_ArkUIEventSubKind actually
};

struct CJMP_ArkUIAPIEventGestureAsyncEvent {
    CJMP_ArkUI_Int32 subKind;
    CJMP_ArkUI_Int32 repeat;
    ArkUI_Float32 x;
    ArkUI_Float32 y;
    ArkUI_Float32 angle;
    ArkUI_Float32 scale;
    ArkUI_Float32 pinchCenterX;
    ArkUI_Float32 pinchCenterY;
    ArkUI_Float32 speed;
    CJMP_ArkUI_Int32 timestamp;
    CJMP_ArkUI_Int32 source;
    CJMP_ArkUI_Int32 pressure;
    CJMP_ArkUI_Int32 tiltX;
    CJMP_ArkUI_Int32 tiltY;
    CJMP_ArkUI_Int32 sourceTool;
    ArkUI_Float32 velocityX;
    ArkUI_Float32 velocityY;
    ArkUI_Float32 velocity;
    void* rawPointerEvent;
};

struct ArkUIAPIEventTextArray {
    ArkUI_Int64 nativeStringArrayPtr;
    CJMP_ArkUI_Int32 length;
    CJMP_ArkUI_Int32 subKind; // CJMP_ArkUIEventSubKind actually
};

struct ArkUIMixedEvent {
    ArkUIEventCallbackArg numberData[ARKUI_ASYNC_EVENT_ARGS_COUNT];
    CJMP_ArkUI_Int32 numberDataLength;
    ArkUI_Int64 stringPtrData[ARKUI_ASYNC_EVENT_ARGS_COUNT];
    CJMP_ArkUI_Int32 stringPtrDataLength;
    ArkUIEventCallbackArg numberReturnData[ARKUI_ASYNC_EVENT_ARGS_COUNT];
    CJMP_ArkUI_Int32 subKind; // CJMP_ArkUIEventSubKind actually
};

struct CJMP_ArkUINodeEvent {
    CJMP_ArkUI_Int32 kind; // Actually ArkUIEventCategory.
    CJMP_ArkUI_Int32 nodeId;
    ArkUI_Int64 extraParam;
    union {
        ArkUIAPIEventSinglePointer singlePointer;
        ArkUIAPIEventMultiPointer multiPointer;
        ArkUIAPIEventCallback callback;
        ArkUINodeAsyncEvent componentAsyncEvent;
        ArkUIAPIEventTextInput textInputEvent;
        CJMP_ArkUIAPIEventGestureAsyncEvent gestureAsyncEvent;
        ArkUITouchEvent touchEvent;
        ArkUIMouseEvent mouseEvent;
        ArkUIAPIEventTextArray textArrayEvent;
        ArkUIMixedEvent mixedEvent;
        ArkUIDragEvent dragEvent;
    };
};

struct ArkUIAPIAnimationSpec {
    CJMP_ArkUI_Int32 duration;
    CJMP_ArkUI_Int32 delay;
    CJMP_ArkUI_Int32 valueKind; // of ArkUIAPIValueKind
    ArkUIAPIValue initial;
    ArkUIAPIValue target;
};

struct ArkUIAPICallbackMethod {
    CJMP_ArkUI_Int32 (*CallInt)(
        ArkUIVMContext vmContext, CJMP_ArkUI_Int32 methodId, CJMP_ArkUI_Int32 numArgs, ArkUIEventCallbackArg* args);
};

struct ArkUIBorderOptions {
    ArkUI_Float32* widthValues;
    CJMP_ArkUI_Int32* widthUnits;
    CJMP_ArkUI_Int32* colors;
    ArkUI_Float32* radiusValues;
    CJMP_ArkUI_Int32* radiusUnits;
    CJMP_ArkUI_Int32* styles;
};

struct ArkUITextFont {
    CJMP_ArkUI_Int32 fontWeight;
    ArkUI_Float32 fontSize;
    CJMP_ArkUI_Int32 fontStyle;
    ArkUI_CharPtr fontFamilies;
    CJMP_ArkUI_Int32 fontSizeUnit;
};

struct ArkUIOverlayOptions {
    CJMP_ArkUI_Int32 align;
    ArkUI_Float32 x;
    ArkUI_Float32 y;
    ArkUI_CharPtr content;
};

union ArkUIInt32orFloat32 {
    ArkUI_Float32 f32;
    ArkUI_Uint32 u32;
    CJMP_ArkUI_Int32 i32;
};

struct ArkUIBackgroundImage {
    ArkUI_CharPtr src;
    CJMP_ArkUI_Int32 repeat;
};

struct ArkUIShowCountOptions {
    ArkUI_Bool open;
    CJMP_ArkUI_Int32 thresholdPercentage;
    ArkUI_Bool highlightBorder;
};

struct CJMP_ArkUICustomNodeEvent {
    CJMP_ArkUI_Int32 kind;
    ArkUI_Int64 extraParam;
    ArkUI_Int64 canvas;
    CJMP_ArkUI_Int32 data[8];
    ArkUIEventCallbackArg numberData[ARKUI_ASYNC_EVENT_ARGS_COUNT];
    ArkUIEventCallbackArg numberReturnData[ARKUI_ASYNC_EVENT_ARGS_COUNT];
};

struct ArkUIExpectedFrameRateRange {
    ArkUI_Uint32 min;
    ArkUI_Uint32 max;
    ArkUI_Uint32 expected;
};

struct ArkUIAnimateOption {
    ArkUI_Uint32 duration;
    ArkUI_Float32 tempo;
    CJMP_ArkUI_Int32 curve;
    CJMP_ArkUI_Int32 delay;
    CJMP_ArkUI_Int32 iterations;
    CJMP_ArkUI_Int32 playMode;
    ArkUIExpectedFrameRateRange* expectedFrameRateRange;
    void* onFinishCallback;
    void* user;
    CJMP_ArkUI_Int32 finishCallbackType;
    CJMP_ArkUICurveHandle iCurve;
    CJMP_ArkUI_Int32 curveType;
};

struct ArkUIContext {
    CJMP_ArkUI_Int32 id;
};

struct ArkUIGuidelineStyle {
    ArkUI_CharPtr id;
    CJMP_ArkUI_Int32 direction;
    ArkUI_Bool hasStart;
    ArkUI_Float32 start;
    ArkUI_Bool hasEnd;
    ArkUI_Float32 end;
};

struct ArkUIBarrierStyle {
    ArkUI_CharPtr id;
    CJMP_ArkUI_Int32 direction;
    ArkUI_CharPtr* referencedId;
    CJMP_ArkUI_Int32 referencedIdSize;
};

enum ArkUISwiperIndicatorType {
    DOT,
    DIGIT,
};

struct ArkUIOptionalFloat {
    CJMP_ArkUI_Int32 isSet;
    ArkUI_Float32 value;
};

struct ArkUIOptionalInt {
    CJMP_ArkUI_Int32 isSet;
    CJMP_ArkUI_Int32 value;
};

struct ArkUIOptionalUint {
    CJMP_ArkUI_Int32 isSet;
    ArkUI_Uint32 value;
};

struct ArkUIOptionalCharPtr {
    CJMP_ArkUI_Int32 isSet;
    ArkUI_CharPtr value;
};

struct ArkUISwiperIndicator {
    ArkUISwiperIndicatorType type;
    CJMP_ArkUI_Int32 dimUnit;
    ArkUIOptionalFloat dimLeft;
    ArkUIOptionalFloat dimTop;
    ArkUIOptionalFloat dimRight;
    ArkUIOptionalFloat dimBottom;
    ArkUIOptionalFloat itemWidth;
    ArkUIOptionalFloat itemHeight;
    ArkUIOptionalFloat selectedItemWidth;
    ArkUIOptionalFloat selectedItemHeight;
    ArkUIOptionalInt maskValue;
    ArkUIOptionalUint colorValue;
    ArkUIOptionalUint selectedColorValue;
    ArkUIOptionalInt maxDisplayCount;
};

struct ArkUIRadioStyleOption {
    ArkUI_Uint32 checkedBackgroundColor;
    ArkUI_Uint32 uncheckedBorderColor;
    ArkUI_Uint32 indicatorColor;
};

struct CJMP_ArkUI_StyledString;

struct ArkUISliderValidSlideRange {
    ArkUI_Float32 from;
    ArkUI_Float32 to;
};

struct ArkUIKeyframeState {
    CJMP_ArkUI_Int32 duration;
    CJMP_ArkUICurveHandle curve;
    CJMP_ArkUI_Int32 curveType;
    void (*event)(void* userData);
    void* userData;
};

struct ArkUIKeyframeAnimateOption {
    CJMP_ArkUI_Int32 delay;
    CJMP_ArkUI_Int32 iterations;
    void (*onFinish)(void* userData);
    void* userData;
    ArkUIKeyframeState* keyframes;
    CJMP_ArkUI_Int32 keyframeSize;
};

struct ArkUIKeyframe {
    ArkUI_Float32 keyTime;
    ArkUI_Float32 keyValue;
    CJMP_ArkUICurveHandle curve;
    CJMP_ArkUI_Int32 curveType;
};

struct CJMP_ArkUIAnimatorOption {
    CJMP_ArkUI_Int32 duration;
    CJMP_ArkUI_Int32 delay;
    CJMP_ArkUI_Int32 iterations;
    ArkUI_Float32 begin;
    ArkUI_Float32 end;
    CJMP_ArkUI_Int32 fill;
    CJMP_ArkUI_Int32 direction;
    CJMP_ArkUICurveHandle easing;
    CJMP_ArkUI_Int32 curveType;
    ArkUI_Bool isHasExpectedFrameRateRange;
    ArkUIExpectedFrameRateRange expectedFrameRateRange;
    ArkUIKeyframe* keyframes;
    CJMP_ArkUI_Int32 keyframeSize;
    void (*onFrame)(CJMP_ArkUI_AnimatorOnFrameEvent* event);
    void* frameUserData;
    void (*onFinish)(CJMP_ArkUI_AnimatorEvent* event);
    void* finishUserData;
    void (*onCancel)(CJMP_ArkUI_AnimatorEvent* event);
    void* cancelUserData;
    void (*onRepeat)(CJMP_ArkUI_AnimatorEvent* event);
    void* repeatUserData;
};

struct ArkUIAnimator {
    void* animator;
    void* context;
    void* animatorOption;
};

typedef struct {
    ArkUIDragEvent* dragEvent;
    CJMP_ArkUI_Int32 status;
} ArkUIDragAndDropInfo;

typedef ArkUIAnimator* CJMP_ArkUIAnimatorHandle;

typedef void (*DragStatusCallback)(ArkUIDragAndDropInfo* dragAndDropInfo, void* userData);

struct ArkUIDragPreViewOptions {
    CJMP_ArkUI_Int32 mode;
    CJMP_ArkUI_Int32 modeArrayLength;
    CJMP_ArkUI_Int32 badgeNumber;
    CJMP_ArkUI_Int32* modeArray;
    ArkUI_Bool isModeArray;
    ArkUI_Bool isShowBadge;
    ArkUI_Bool isBadgeNumber;
};

struct ArkUIDragInteractionOptions {
    ArkUI_Bool isMultiSelectionEnabled;
    ArkUI_Bool defaultAnimationBeforeLifting;
};

struct ArkUIImageFrameInfo {
    ArkUI_CharPtr src;
    CJMP_ArkUI_Int32 width;
    CJMP_ArkUI_Int32 height;
    CJMP_ArkUI_Int32 top;
    CJMP_ArkUI_Int32 left;
    CJMP_ArkUI_Int32 unit;
    CJMP_ArkUI_Int32 duration;
    void* drawable;
};

struct ArkUIAccessibilityState {
    ArkUIOptionalInt isDisabled;
    ArkUIOptionalInt isSelected;
    ArkUIOptionalInt checkedType;
};

struct ArkUIAccessibilityValue {
    ArkUIOptionalInt min;
    ArkUIOptionalInt max;
    ArkUIOptionalInt current;
    ArkUIOptionalCharPtr text;
};

struct ArkUITranslateOption {
    ArkUI_Float32 x;
    ArkUI_Float32 y;
    ArkUI_Float32 z;
};

struct ArkUIScaleOption {
    ArkUI_Float32 x;
    ArkUI_Float32 y;
    ArkUI_Float32 z;
    ArkUI_Float32 centerX;
    ArkUI_Float32 centerY;
};

struct ArkUIRotateOption {
    ArkUI_Float32 x;
    ArkUI_Float32 y;
    ArkUI_Float32 z;
    ArkUI_Float32 angle;
    ArkUI_Float32 centerX;
    ArkUI_Float32 centerY;
    ArkUI_Float32 centerZ;
    ArkUI_Float32 perspective;
};

struct CJMP_ArkUITransitionEffectOption {
    CJMP_ArkUI_Int32 type;
    ArkUI_Float32 opacity;
    ArkUITranslateOption translate;
    ArkUIScaleOption scale;
    ArkUIRotateOption rotate;
    CJMP_ArkUI_Int32 move;
    CJMP_ArkUITransitionEffectOption* appear;
    CJMP_ArkUITransitionEffectOption* disappear;
    CJMP_ArkUITransitionEffectOption* combine;
    ArkUI_Bool hasAnimation;
    ArkUIAnimateOption animation;
};
struct ArkUIDragPreview {
    ArkUI_CharPtr inspectorId;
};

struct ArkUIDragPreViewAndInteractionOptions {
    bool isScaleEnabled = false;
    bool defaultAnimationBeforeLifting = false;
    bool isMultiSelectionEnabled = false;
    bool isNumberBadgeEnabled = false;
    bool isDefaultShadowEnabled = false;
    bool isDefaultRadiusEnabled = false;
    CJMP_ArkUI_Int32 badgeNumber = 0;
    bool isShowBadge = true;
};

struct CJMP_ArkUI_DialogDismissEvent;
typedef CJMP_ArkUI_DialogDismissEvent* ArkUIDialogDismissEvent;

struct ArkUIDragAction {
    CJMP_ArkUI_Int32 instanceId = -1;
    CJMP_ArkUI_Int32 pointerId = 0;
    ArkUI_Float64 touchPointX = 0.0f;
    ArkUI_Float64 touchPointY = 0.0f;
    void** pixelmapArray;
    CJMP_ArkUI_Int32 size = -1;
    ArkUIDragPreViewAndInteractionOptions dragPreviewOption;
    void* userData;
    DragStatusCallback listener;
    void* unifiedData;
    bool hasTouchPoint = false;
    void** pixelmapNativeList;
};

struct CJMP_ArkUI_SystemFontStyleEvent {
    ArkUI_Float64 fontSize;
    ArkUI_Float64 fontWeight;
};
typedef CJMP_ArkUI_SystemFontStyleEvent* ArkUISystemFontStyleEvent;

typedef struct ArkUI_Params {
    ArkUINodeType nodeType;
} ArkUI_Params;

struct ArkUICommonModifier {
    void (*setBackgroundColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color);
    void (*resetBackgroundColor)(CJMP_ArkUINodeHandle node);
    void (*setWidth)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit, ArkUI_CharPtr calcValue);
    void (*resetWidth)(CJMP_ArkUINodeHandle node);
    void (*setHeight)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit, ArkUI_CharPtr calcValue);
    void (*resetHeight)(CJMP_ArkUINodeHandle node);
    void (*setBorderRadius)(
        CJMP_ArkUINodeHandle node, const ArkUI_Float32* values, const CJMP_ArkUI_Int32* units, CJMP_ArkUI_Int32 length);
    void (*resetBorderRadius)(CJMP_ArkUINodeHandle node);
    void (*setBorderWidth)(
        CJMP_ArkUINodeHandle node, const ArkUI_Float32* values, const CJMP_ArkUI_Int32* units, CJMP_ArkUI_Int32 length);
    void (*resetBorderWidth)(CJMP_ArkUINodeHandle node);
    void (*setTransform)(CJMP_ArkUINodeHandle node, const ArkUI_Float32* matrix, CJMP_ArkUI_Int32 length);
    void (*resetTransform)(CJMP_ArkUINodeHandle node);
    void (*setBorderColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 leftColorInt, ArkUI_Uint32 rightColorInt,
        ArkUI_Uint32 topColorInt, ArkUI_Uint32 bottomColorInt);
    void (*resetBorderColor)(CJMP_ArkUINodeHandle node);
    void (*setPosition)(
        CJMP_ArkUINodeHandle node, ArkUI_Float32 xValue, CJMP_ArkUI_Int32 xUnit, ArkUI_Float32 yValue, CJMP_ArkUI_Int32 yUnit);
    void (*resetPosition)(CJMP_ArkUINodeHandle node);
    void (*setPositionEdges)(CJMP_ArkUINodeHandle node, ArkUI_Bool useEdges, const ArkUIStringAndFloat* options);
    void (*resetPositionEdges)(CJMP_ArkUINodeHandle node);
    void (*setBorderStyle)(CJMP_ArkUINodeHandle node, const CJMP_ArkUI_Int32* styles, CJMP_ArkUI_Int32 length);
    void (*resetBorderStyle)(CJMP_ArkUINodeHandle node);
    void (*setBackShadow)(CJMP_ArkUINodeHandle node, const ArkUIInt32orFloat32* shadows, CJMP_ArkUI_Int32 length);
    void (*resetBackShadow)(CJMP_ArkUINodeHandle node);
    void (*setHitTestBehavior)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 value);
    void (*resetHitTestBehavior)(CJMP_ArkUINodeHandle node);
    void (*setZIndex)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value);
    void (*resetZIndex)(CJMP_ArkUINodeHandle node);
    void (*setOpacity)(CJMP_ArkUINodeHandle node, ArkUI_Float32 opacity);
    void (*resetOpacity)(CJMP_ArkUINodeHandle node);
    void (*setAlign)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 align);
    void (*resetAlign)(CJMP_ArkUINodeHandle node);
    void (*setBackdropBlur)(
        CJMP_ArkUINodeHandle node, ArkUI_Float32 value, const ArkUI_Float32* blurValues, CJMP_ArkUI_Int32 blurValuesSize);
    void (*resetBackdropBlur)(CJMP_ArkUINodeHandle node);
    void (*setHueRotate)(CJMP_ArkUINodeHandle node, ArkUI_Float32 deg);
    void (*resetHueRotate)(CJMP_ArkUINodeHandle node);
    void (*setInvert)(CJMP_ArkUINodeHandle node, ArkUI_Float32* invert, CJMP_ArkUI_Int32 length);
    void (*resetInvert)(CJMP_ArkUINodeHandle node);
    void (*setSepia)(CJMP_ArkUINodeHandle node, ArkUI_Float32 sepia);
    void (*resetSepia)(CJMP_ArkUINodeHandle node);
    void (*setSaturate)(CJMP_ArkUINodeHandle node, ArkUI_Float32 saturate);
    void (*resetSaturate)(CJMP_ArkUINodeHandle node);
    void (*setColorBlend)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color);
    void (*resetColorBlend)(CJMP_ArkUINodeHandle node);
    void (*setGrayscale)(CJMP_ArkUINodeHandle node, ArkUI_Float64 grayScale);
    void (*resetGrayscale)(CJMP_ArkUINodeHandle node);
    void (*setContrast)(CJMP_ArkUINodeHandle node, ArkUI_Float64 contrast);
    void (*resetContrast)(CJMP_ArkUINodeHandle node);
    void (*setBrightness)(CJMP_ArkUINodeHandle node, ArkUI_Float64 brightness);
    void (*resetBrightness)(CJMP_ArkUINodeHandle node);
    void (*setBlur)(
        CJMP_ArkUINodeHandle node, ArkUI_Float32 value, const ArkUI_Float32* blurValues, CJMP_ArkUI_Int32 blurValuesSize);
    void (*resetBlur)(CJMP_ArkUINodeHandle node);
    void (*setLinearGradient)(CJMP_ArkUINodeHandle node, const ArkUIInt32orFloat32* values, CJMP_ArkUI_Int32 valuesLength,
        const ArkUIInt32orFloat32* colors, CJMP_ArkUI_Int32 colorsLength);
    void (*resetLinearGradient)(CJMP_ArkUINodeHandle node);
    void (*setSweepGradient)(CJMP_ArkUINodeHandle node, const ArkUIInt32orFloat32* values, CJMP_ArkUI_Int32 valuesLength,
        const ArkUIInt32orFloat32* colors, CJMP_ArkUI_Int32 colorsLength);
    void (*resetSweepGradient)(CJMP_ArkUINodeHandle node);
    void (*setRadialGradient)(CJMP_ArkUINodeHandle node, const ArkUIInt32orFloat32* values, CJMP_ArkUI_Int32 valuesLength,
        const ArkUIInt32orFloat32* colors, CJMP_ArkUI_Int32 colorsLength);
    void (*resetRadialGradient)(CJMP_ArkUINodeHandle node);
    void (*setOverlay)(
        CJMP_ArkUINodeHandle node, ArkUI_CharPtr text, const ArkUI_Float32* options, CJMP_ArkUI_Int32 optionsLength);
    void (*resetOverlay)(CJMP_ArkUINodeHandle node);
    void (*setBorderImage)(
        CJMP_ArkUINodeHandle node, ArkUI_CharPtr src, const ArkUIStringAndFloat* options, CJMP_ArkUI_Int32 optionsLength);
    void (*resetBorderImage)(CJMP_ArkUINodeHandle node);
    void (*setBorderImageGradient)(CJMP_ArkUINodeHandle node, const ArkUIInt32orFloat32* values, CJMP_ArkUI_Int32 valuesLength,
        const ArkUIInt32orFloat32* colors, CJMP_ArkUI_Int32 colorsLength);
    void (*setForegroundBlurStyle)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 (*intArray)[3], ArkUI_Float32 scale,
        const ArkUI_Float32* blurValues, CJMP_ArkUI_Int32 blurValuesSize);
    void (*resetForegroundBlurStyle)(CJMP_ArkUINodeHandle node);
    void (*setLinearGradientBlur)(CJMP_ArkUINodeHandle node, ArkUI_Float32 blurRadius, const ArkUI_Float32* stops,
        ArkUI_Uint32 stopsLength, CJMP_ArkUI_Int32 directionValue);
    void (*resetLinearGradientBlur)(CJMP_ArkUINodeHandle node);
    void (*setBackgroundBlurStyle)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 (*intArray)[3], ArkUI_Float32 scale,
        const ArkUI_Float32* blurValues, CJMP_ArkUI_Int32 blurValuesSize);
    void (*resetBackgroundBlurStyle)(CJMP_ArkUINodeHandle node);
    void (*setBorder)(CJMP_ArkUINodeHandle node, const ArkUI_Float32* values, CJMP_ArkUI_Int32 valuesSize,
        const ArkUI_Uint32* colorAndStyle, CJMP_ArkUI_Int32 colorAndStyleSize);
    void (*resetBorder)(CJMP_ArkUINodeHandle node);
    void (*setBackgroundImagePosition)(CJMP_ArkUINodeHandle node, const ArkUI_Float32* values, const CJMP_ArkUI_Int32* types,
        ArkUI_Bool isAlign, CJMP_ArkUI_Int32 size);
    void (*resetBackgroundImagePosition)(CJMP_ArkUINodeHandle node);
    void (*setBackgroundImageSize)(CJMP_ArkUINodeHandle node, ArkUI_Float32 valueWidth, ArkUI_Float32 valueHeight,
        CJMP_ArkUI_Int32 typeWidth, CJMP_ArkUI_Int32 typeHeight);
    void (*resetBackgroundImageSize)(CJMP_ArkUINodeHandle node);
    void (*setBackgroundImage)(
        CJMP_ArkUINodeHandle node, ArkUI_CharPtr src, ArkUI_CharPtr bundle, ArkUI_CharPtr module, CJMP_ArkUI_Int32 repeatIndex);
    void (*resetBackgroundImage)(CJMP_ArkUINodeHandle node);
    void (*setTranslate)(
        CJMP_ArkUINodeHandle node, const ArkUI_Float32* values, const CJMP_ArkUI_Int32* units, CJMP_ArkUI_Int32 length);
    void (*resetTranslate)(CJMP_ArkUINodeHandle node);
    void (*setScale)(CJMP_ArkUINodeHandle node, const ArkUI_Float32* values, CJMP_ArkUI_Int32 valLength, const CJMP_ArkUI_Int32* units,
        CJMP_ArkUI_Int32 unitLength);
    void (*setScaleWithoutTransformCenter)(CJMP_ArkUINodeHandle node, const ArkUI_Float32* values, CJMP_ArkUI_Int32 valLength);
    void (*resetScale)(CJMP_ArkUINodeHandle node);
    void (*setRotate)(CJMP_ArkUINodeHandle node, const ArkUI_Float32* values, CJMP_ArkUI_Int32 valLength,
        const CJMP_ArkUI_Int32* units, CJMP_ArkUI_Int32 unitLength);
    void (*setRotateWithoutTransformCenter)(CJMP_ArkUINodeHandle node, const ArkUI_Float32* values, CJMP_ArkUI_Int32 valLength);
    void (*resetRotate)(CJMP_ArkUINodeHandle node);
    void (*setGeometryTransition)(
        CJMP_ArkUINodeHandle node, ArkUI_CharPtr id, const ArkUIGeometryTransitionOptions* options);
    void (*resetGeometryTransition)(CJMP_ArkUINodeHandle node);
    void (*setPixelStretchEffect)(
        CJMP_ArkUINodeHandle node, const ArkUI_Float32* values, const CJMP_ArkUI_Int32* units, CJMP_ArkUI_Int32 length);
    void (*resetPixelStretchEffect)(CJMP_ArkUINodeHandle node);
    void (*setLightUpEffect)(CJMP_ArkUINodeHandle node, ArkUI_Float32 radio);
    void (*resetLightUpEffect)(CJMP_ArkUINodeHandle node);
    void (*setSphericalEffect)(CJMP_ArkUINodeHandle node, ArkUI_Float64 radio);
    void (*resetSphericalEffect)(CJMP_ArkUINodeHandle node);
    void (*setRenderGroup)(CJMP_ArkUINodeHandle node, ArkUI_Bool isRenderGroup);
    void (*resetRenderGroup)(CJMP_ArkUINodeHandle node);
    void (*setRenderFit)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 renderFit);
    void (*resetRenderFit)(CJMP_ArkUINodeHandle node);
    void (*setUseEffect)(CJMP_ArkUINodeHandle node, ArkUI_Bool useEffect);
    void (*resetUseEffect)(CJMP_ArkUINodeHandle node);
    void (*setForegroundColor)(CJMP_ArkUINodeHandle node, ArkUI_Bool isColor, ArkUI_Uint32 color);
    void (*resetForegroundColor)(CJMP_ArkUINodeHandle node);
    void (*setMotionPath)(
        CJMP_ArkUINodeHandle node, ArkUI_CharPtr path, ArkUI_Float32 from, ArkUI_Float32 to, ArkUI_Bool rotatable);
    void (*resetMotionPath)(CJMP_ArkUINodeHandle node);
    void (*setMotionBlur)(CJMP_ArkUINodeHandle node, ArkUI_Float32 radius, ArkUI_Float32 anchorX, ArkUI_Float32 anchorY);
    void (*resetMotionBlur)(CJMP_ArkUINodeHandle node);
    void (*setGroupDefaultFocus)(CJMP_ArkUINodeHandle node, ArkUI_Bool groupDefaultFocus);
    void (*resetGroupDefaultFocus)(CJMP_ArkUINodeHandle node);
    void (*setFocusOnTouch)(CJMP_ArkUINodeHandle node, ArkUI_Bool focusOnTouch);
    void (*resetFocusOnTouch)(CJMP_ArkUINodeHandle node);
    void (*setFocusable)(CJMP_ArkUINodeHandle node, ArkUI_Bool focusable);
    void (*resetFocusable)(CJMP_ArkUINodeHandle node);
    void (*setTouchable)(CJMP_ArkUINodeHandle node, ArkUI_Bool touchable);
    void (*resetTouchable)(CJMP_ArkUINodeHandle node);
    void (*setDefaultFocus)(CJMP_ArkUINodeHandle node, ArkUI_Bool defaultFocus);
    void (*resetDefaultFocus)(CJMP_ArkUINodeHandle node);
    void (*setDisplayPriority)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value);
    void (*resetDisplayPriority)(CJMP_ArkUINodeHandle node);
    void (*setOffset)(CJMP_ArkUINodeHandle node, const ArkUI_Float32* number, const CJMP_ArkUI_Int32* unit);
    void (*setOffsetEdges)(CJMP_ArkUINodeHandle node, ArkUI_Bool useEdges, const ArkUIStringAndFloat* options);
    void (*resetOffset)(CJMP_ArkUINodeHandle node);
    void (*setPadding)(CJMP_ArkUINodeHandle node, const struct ArkUISizeType* top, const struct ArkUISizeType* right,
        const struct ArkUISizeType* bottom, const struct ArkUISizeType* left);
    void (*resetPadding)(CJMP_ArkUINodeHandle node);
    void (*setMargin)(CJMP_ArkUINodeHandle node, const struct ArkUISizeType* top, const struct ArkUISizeType* right,
        const struct ArkUISizeType* bottom, const struct ArkUISizeType* left);
    void (*resetMargin)(CJMP_ArkUINodeHandle node);
    void (*setMarkAnchor)(
        CJMP_ArkUINodeHandle node, ArkUI_Float32 xValue, CJMP_ArkUI_Int32 xUnit, ArkUI_Float32 yValue, CJMP_ArkUI_Int32 yUnit);
    void (*resetMarkAnchor)(CJMP_ArkUINodeHandle node);
    void (*setVisibility)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value);
    void (*resetVisibility)(CJMP_ArkUINodeHandle node);
    void (*setAccessibilityText)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr value);
    void (*resetAccessibilityText)(CJMP_ArkUINodeHandle node);
    void (*setAllowDrop)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr* value, CJMP_ArkUI_Int32 length);
    void (*resetAllowDrop)(CJMP_ArkUINodeHandle node);
    void (*setAccessibilityLevel)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr value);
    void (*resetAccessibilityLevel)(CJMP_ArkUINodeHandle node);
    void (*setDirection)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 direction);
    void (*resetDirection)(CJMP_ArkUINodeHandle node);
    void (*setLayoutWeight)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 layoutWeight);
    void (*resetLayoutWeight)(CJMP_ArkUINodeHandle node);
    void (*setMinWidth)(CJMP_ArkUINodeHandle node, const struct ArkUISizeType* minWidth);
    void (*resetMinWidth)(CJMP_ArkUINodeHandle node);
    void (*setMaxWidth)(CJMP_ArkUINodeHandle node, const struct ArkUISizeType* maxWidth);
    void (*resetMaxWidth)(CJMP_ArkUINodeHandle node);
    void (*setMinHeight)(CJMP_ArkUINodeHandle node, const struct ArkUISizeType* minHeight);
    void (*resetMinHeight)(CJMP_ArkUINodeHandle node);
    void (*setMaxHeight)(CJMP_ArkUINodeHandle node, const struct ArkUISizeType* maxHeight);
    void (*resetMaxHeight)(CJMP_ArkUINodeHandle node);
    void (*setSize)(CJMP_ArkUINodeHandle node, const ArkUI_Float32* number, const CJMP_ArkUI_Int32* unit, ArkUI_CharPtr* calc);
    void (*resetSize)(CJMP_ArkUINodeHandle node);
    void (*clearWidthOrHeight)(CJMP_ArkUINodeHandle node, ArkUI_Bool isWidth);
    void (*setAlignSelf)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value);
    void (*resetAlignSelf)(CJMP_ArkUINodeHandle node);
    void (*setAspectRatio)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value);
    void (*resetAspectRatio)(CJMP_ArkUINodeHandle node);
    void (*setFlexGrow)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value);
    void (*resetFlexGrow)(CJMP_ArkUINodeHandle node);
    void (*setFlexShrink)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value);
    void (*resetFlexShrink)(CJMP_ArkUINodeHandle node);
    void (*setGridOffset)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 offset);
    void (*resetGridOffset)(CJMP_ArkUINodeHandle node);
    void (*setGridSpan)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value);
    void (*resetGridSpan)(CJMP_ArkUINodeHandle node);
    void (*setExpandSafeArea)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 typeStr, ArkUI_Uint32 edgesStr);
    void (*resetExpandSafeArea)(CJMP_ArkUINodeHandle node);
    void (*setFlexBasis)(CJMP_ArkUINodeHandle node, const struct ArkUIStringAndFloat* flexBasisValue);
    void (*resetFlexBasis)(CJMP_ArkUINodeHandle node);
    void (*setAlignRules)(CJMP_ArkUINodeHandle node, char** anchors, const CJMP_ArkUI_Int32* direction, CJMP_ArkUI_Int32 length);
    void (*resetAlignRules)(CJMP_ArkUINodeHandle node);
    void (*setAccessibilityDescription)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr value);
    void (*resetAccessibilityDescription)(CJMP_ArkUINodeHandle node);
    void (*setId)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr id);
    void (*resetId)(CJMP_ArkUINodeHandle node);
    void (*setKey)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr key);
    void (*resetKey)(CJMP_ArkUINodeHandle node);
    void (*setRestoreId)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 id);
    void (*resetRestoreId)(CJMP_ArkUINodeHandle node);
    void (*setTabIndex)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 index);
    void (*resetTabIndex)(CJMP_ArkUINodeHandle node);
    void (*setObscured)(CJMP_ArkUINodeHandle node, const CJMP_ArkUI_Int32* reasons, CJMP_ArkUI_Int32 length);
    void (*resetObscured)(CJMP_ArkUINodeHandle node);
    void (*setResponseRegion)(
        CJMP_ArkUINodeHandle node, const ArkUI_Float32* values, const CJMP_ArkUI_Int32* units, CJMP_ArkUI_Int32 length);
    void (*resetResponseRegion)(CJMP_ArkUINodeHandle node);
    void (*setForegroundEffect)(CJMP_ArkUINodeHandle node, ArkUI_Float32 radius);
    void (*resetForegroundEffect)(CJMP_ArkUINodeHandle node);
    void (*setBackgroundEffect)(CJMP_ArkUINodeHandle node, ArkUI_Float32 radius, ArkUI_Float32 saturation,
        ArkUI_Float32 brightness, ArkUI_Uint32 color, CJMP_ArkUI_Int32 adaptiveColor, const ArkUI_Float32* blurValues,
        CJMP_ArkUI_Int32 blurValuesSize);
    void (*resetBackgroundEffect)(CJMP_ArkUINodeHandle node);
    void (*setBackgroundBrightness)(CJMP_ArkUINodeHandle node, ArkUI_Float32 rate, ArkUI_Float32 lightUpDegree);
    void (*resetBackgroundBrightness)(CJMP_ArkUINodeHandle node);
    void (*setBackgroundBrightnessInternal)(CJMP_ArkUINodeHandle node, ArkUI_Float32 rate, ArkUI_Float32 lightUpDegree,
        ArkUI_Float32 cubicCoeff, ArkUI_Float32 quadCoeff, ArkUI_Float32 saturation, const ArkUI_Float32* posRGBValues,
        CJMP_ArkUI_Int32 posRGBValuesSize, const ArkUI_Float32* negRGBValues, CJMP_ArkUI_Int32 negRGBValuesSize,
        ArkUI_Float32 fraction);
    void (*resetBackgroundBrightnessInternal)(CJMP_ArkUINodeHandle node);
    void (*setForegroundBrightness)(CJMP_ArkUINodeHandle node, ArkUI_Float32 rate, ArkUI_Float32 lightUpDegree,
        ArkUI_Float32 cubicCoeff, ArkUI_Float32 quadCoeff, ArkUI_Float32 saturation, const ArkUI_Float32* posRGBValues,
        CJMP_ArkUI_Int32 posRGBValuesSize, const ArkUI_Float32* negRGBValues, CJMP_ArkUI_Int32 negRGBValuesSize,
        ArkUI_Float32 fraction);
    void (*resetForegroundBrightness)(CJMP_ArkUINodeHandle node);
    void (*setDragPreviewOptions)(CJMP_ArkUINodeHandle node, ArkUIDragPreViewOptions dragPreviewOptions,
        ArkUIDragInteractionOptions dragInteractionOptions);
    void (*resetDragPreviewOptions)(CJMP_ArkUINodeHandle node);
    void (*setMouseResponseRegion)(
        CJMP_ArkUINodeHandle node, const ArkUI_Float32* values, const CJMP_ArkUI_Int32* units, CJMP_ArkUI_Int32 length);
    void (*resetMouseResponseRegion)(CJMP_ArkUINodeHandle node);
    void (*setEnabled)(CJMP_ArkUINodeHandle node, ArkUI_Bool value);
    void (*resetEnabled)(CJMP_ArkUINodeHandle node);
    void (*setUseShadowBatching)(CJMP_ArkUINodeHandle node, ArkUI_Bool value);
    void (*resetUseShadowBatching)(CJMP_ArkUINodeHandle node);
    void (*setDraggable)(CJMP_ArkUINodeHandle node, ArkUI_Bool value);
    void (*resetDraggable)(CJMP_ArkUINodeHandle node);
    void (*setAccessibilityGroup)(CJMP_ArkUINodeHandle node, ArkUI_Bool value);
    void (*resetAccessibilityGroup)(CJMP_ArkUINodeHandle node);
    void (*setHoverEffect)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 hoverEffectValue);
    void (*resetHoverEffect)(CJMP_ArkUINodeHandle node);
    void (*setClickEffect)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 level, ArkUI_Float32 scaleValue);
    void (*resetClickEffect)(CJMP_ArkUINodeHandle node);
    void (*setKeyBoardShortCut)(
        CJMP_ArkUINodeHandle node, ArkUI_CharPtr value, const CJMP_ArkUI_Int32* keysIntArray, CJMP_ArkUI_Int32 length);
    void (*resetKeyBoardShortCut)(CJMP_ArkUINodeHandle node);
    void (*setPointLightPosition)(CJMP_ArkUINodeHandle node, const struct ArkUISizeType* positionX,
        const struct ArkUISizeType* positionY, const struct ArkUISizeType* positionZ);
    void (*resetPointLightPosition)(CJMP_ArkUINodeHandle node);
    void (*setPointLightIntensity)(CJMP_ArkUINodeHandle node, ArkUI_Float32 intensity);
    void (*resetPointLightIntensity)(CJMP_ArkUINodeHandle node);
    void (*setPointLightColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color);
    void (*resetPointLightColor)(CJMP_ArkUINodeHandle node);
    void (*setPointLightIlluminated)(
        CJMP_ArkUINodeHandle node, ArkUI_Uint32 illuminated, const struct ArkUISizeType* illuminatedBorderWidth);
    void (*resetPointLightIlluminated)(CJMP_ArkUINodeHandle node);
    void (*setPointLightBloom)(
        CJMP_ArkUINodeHandle node, ArkUI_Float32 bloom, ArkUI_Float32 bloomRadius, ArkUI_Uint32 bloomColor);
    void (*resetPointLightBloom)(CJMP_ArkUINodeHandle node);
    void (*setClip)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 isClip);
    void (*setClipShape)(
        CJMP_ArkUINodeHandle node, ArkUI_CharPtr type, const ArkUI_Float32* attribute, CJMP_ArkUI_Int32 length, CJMP_ArkUI_Int32 unit);
    void (*setClipPath)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr type, const ArkUI_Float32 (*attribute)[2],
        ArkUI_CharPtr commands, CJMP_ArkUI_Int32 unit);
    void (*resetClip)(CJMP_ArkUINodeHandle node);
    void (*setTransitionCenter)(CJMP_ArkUINodeHandle node, ArkUI_Float32 centerX, CJMP_ArkUI_Int32 centerXUnit,
        ArkUI_Float32 centerY, CJMP_ArkUI_Int32 centerYUnit, ArkUI_Float32 centerZValue, CJMP_ArkUI_Int32 centerZUnit);
    void (*setOpacityTransition)(
        CJMP_ArkUINodeHandle node, ArkUI_Float32 value, const ArkUIAnimationOptionType* opacityOption);
    void (*setRotateTransition)(CJMP_ArkUINodeHandle node, ArkUI_Float32* arrayValue, CJMP_ArkUI_Int32 length,
        ArkUI_Float32 perspective, ArkUI_Float32 angle, const ArkUIAnimationOptionType* opacityOption);
    void (*setScaleTransition)(CJMP_ArkUINodeHandle node, ArkUI_Float32* arrayValue, CJMP_ArkUI_Int32 length,
        const ArkUIAnimationOptionType* opacityOption);
    void (*setTranslateTransition)(CJMP_ArkUINodeHandle node, ArkUI_Float32 xValue, CJMP_ArkUI_Int32 xUnit, ArkUI_Float32 yValue,
        CJMP_ArkUI_Int32 yUnit, ArkUI_Float32 zValue, CJMP_ArkUI_Int32 zUnit, const ArkUIAnimationOptionType* opacityOption);
    void (*setMaskShape)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr type, ArkUI_Uint32 fill, ArkUI_Uint32 stroke,
        ArkUI_Float32 strokeWidth, const ArkUI_Float32* attribute, CJMP_ArkUI_Int32 length, CJMP_ArkUI_Int32 unit);
    void (*setMaskPath)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr type, ArkUI_Uint32 fill, ArkUI_Uint32 stroke,
        ArkUI_Float32 strokeWidth, const ArkUI_Float32 (*attribute)[2], ArkUI_CharPtr commands, CJMP_ArkUI_Int32 unit);
    void (*setProgressMask)(CJMP_ArkUINodeHandle node, const ArkUI_Float32* attribute, ArkUI_Uint32 color);
    void (*setBlendMode)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 blendMode, CJMP_ArkUI_Int32 blendApplyTypeValue);
    void (*resetBlendMode)(CJMP_ArkUINodeHandle node);
    void (*setMonopolizeEvents)(CJMP_ArkUINodeHandle node, ArkUI_Bool value);
    void (*resetMonopolizeEvents)(CJMP_ArkUINodeHandle node);
    void (*setConstraintSize)(CJMP_ArkUINodeHandle node, const ArkUI_Float32* values, const CJMP_ArkUI_Int32* units);
    void (*resetConstraintSize)(CJMP_ArkUINodeHandle node);
    void (*setOutlineColor)(CJMP_ArkUINodeHandle node, const ArkUI_Uint32* values, CJMP_ArkUI_Int32 valuesSize);
    void (*resetOutlineColor)(CJMP_ArkUINodeHandle node);
    void (*setOutlineRadius)(CJMP_ArkUINodeHandle node, const ArkUI_Float32* values, CJMP_ArkUI_Int32 valuesSize);
    void (*resetOutlineRadius)(CJMP_ArkUINodeHandle node);
    void (*setOutlineWidth)(CJMP_ArkUINodeHandle node, const ArkUI_Float32* values, CJMP_ArkUI_Int32 valuesSize);
    void (*resetOutlineWidth)(CJMP_ArkUINodeHandle node);
    void (*setOutlineStyle)(CJMP_ArkUINodeHandle node, const ArkUI_Uint32* values, CJMP_ArkUI_Int32 valuesSize);
    void (*resetOutlineStyle)(CJMP_ArkUINodeHandle node);
    void (*setOutline)(CJMP_ArkUINodeHandle node, const ArkUI_Float32* values, CJMP_ArkUI_Int32 valuesSize,
        const ArkUI_Uint32* colorAndStyle, CJMP_ArkUI_Int32 colorAndStyleSize);
    void (*resetOutline)(CJMP_ArkUINodeHandle node);
    void (*setBindPopup)(CJMP_ArkUINodeHandle node, ArkUIPopupParam* param, CJMP_ArkUINodeHandle customNode);
    void (*resetBindPopup)(CJMP_ArkUINodeHandle node);
    ArkUI_Bool (*getFocusable)(CJMP_ArkUINodeHandle node);
    ArkUI_Bool (*getDefaultFocus)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getResponseRegion)(CJMP_ArkUINodeHandle node, ArkUI_Float32 (*values)[32]);
    ArkUI_CharPtr (*getOverlay)(CJMP_ArkUINodeHandle node, ArkUIOverlayOptions* options, CJMP_ArkUI_Int32 unit);
    ArkUI_Bool (*getAccessibilityGroup)(CJMP_ArkUINodeHandle node);
    ArkUI_CharPtr (*getAccessibilityText)(CJMP_ArkUINodeHandle node);
    ArkUI_CharPtr (*getAccessibilityDescription)(CJMP_ArkUINodeHandle node);
    ArkUI_CharPtr (*getAccessibilityLevel)(CJMP_ArkUINodeHandle node);
    void (*setNeedFocus)(CJMP_ArkUINodeHandle node, ArkUI_Bool value);
    ArkUI_Bool (*getNeedFocus)(CJMP_ArkUINodeHandle node);
    ArkUI_Float32 (*getOpacity)(CJMP_ArkUINodeHandle node);
    void (*getBorderWidth)(CJMP_ArkUINodeHandle node, ArkUI_Float32 (*values)[4], CJMP_ArkUI_Int32 unit);
    void (*getBorderWidthDimension)(CJMP_ArkUINodeHandle node, ArkUI_Float32 (*values)[4], CJMP_ArkUI_Int32 (*units)[4]);
    void (*getBorderRadius)(CJMP_ArkUINodeHandle node, ArkUI_Float32 (*values)[4], CJMP_ArkUI_Int32 unit);
    void (*getBorderColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 (*values)[4]);
    void (*getBorderStyle)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 (*values)[4]);
    CJMP_ArkUI_Int32 (*getZIndex)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getVisibility)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getClip)(CJMP_ArkUINodeHandle node);
    void (*getClipShape)(CJMP_ArkUINodeHandle node, ArkUIClipShapeOptions* options, CJMP_ArkUI_Int32 unit);
    void (*getTransform)(CJMP_ArkUINodeHandle node, ArkUI_Float32 (*values)[16]);
    CJMP_ArkUI_Int32 (*getHitTestBehavior)(CJMP_ArkUINodeHandle node);
    void (*getPosition)(CJMP_ArkUINodeHandle node, ArkUIPositionOptions* options, CJMP_ArkUI_Int32 unit);
    CJMP_ArkUI_Int32 (*getShadow)(CJMP_ArkUINodeHandle node);
    void (*getCustomShadow)(CJMP_ArkUINodeHandle node, ArkUICustomShadowOptions* options);
    CJMP_ArkUI_Int32 (*getSweepGradient)(CJMP_ArkUINodeHandle node, ArkUI_Float32 (*values)[6], ArkUI_Uint32 (*colors)[10],
        ArkUI_Float32 (*stops)[10], CJMP_ArkUI_Int32 unit);
    CJMP_ArkUI_Int32 (*getRadialGradient)(CJMP_ArkUINodeHandle node, ArkUI_Float32 (*values)[4], ArkUI_Uint32 (*colors)[10],
        ArkUI_Float32 (*stops)[10], CJMP_ArkUI_Int32 unit);
    void (*getMask)(CJMP_ArkUINodeHandle node, ArkUIMaskOptions* options, CJMP_ArkUI_Int32 unit);
    void (*getBlendMode)(CJMP_ArkUINodeHandle node, ArkUIBlendModeOptions* options);
    CJMP_ArkUI_Int32 (*getDirection)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getAlignSelf)(CJMP_ArkUINodeHandle node);
    ArkUITransformCenterType (*getTransformCenter)(CJMP_ArkUINodeHandle node);
    ArkUIOpacityTransitionType (*getOpacityTransition)(CJMP_ArkUINodeHandle node);
    ArkUIRotateTransitionType (*getRotateTransition)(CJMP_ArkUINodeHandle node);
    ArkUIScaleTransitionType (*getScaleTransition)(CJMP_ArkUINodeHandle node);
    ArkUITranslateTransitionType (*getTranslateTransition)(CJMP_ArkUINodeHandle node);
    ArkUIOffsetType (*getOffset)(CJMP_ArkUINodeHandle node);
    ArkUIAnchorType (*getMarkAnchor)(CJMP_ArkUINodeHandle node);
    void (*getAlignRules)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr* anchors, CJMP_ArkUI_Int32* direction, CJMP_ArkUI_Int32 length);
    ArkUIBlurStyleOptionType (*getBackgroundBlurStyle)(CJMP_ArkUINodeHandle node);
    ArkUIImageSizeType (*getBackgroundImageSize)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 unit);
    CJMP_ArkUI_Int32 (*getBackgroundImageSizeWithStyle)(CJMP_ArkUINodeHandle node);
    void (*setOutlineWidthFloat)(
        CJMP_ArkUINodeHandle node, ArkUI_Float32 left, ArkUI_Float32 top, ArkUI_Float32 right, ArkUI_Float32 bottom);
    void (*getOutlineWidthFloat)(CJMP_ArkUINodeHandle node, ArkUI_Float32* borderWidthVector, CJMP_ArkUI_Int32 borderWidthSize);
    CJMP_ArkUI_Int32 (*getDisplayPriority)(CJMP_ArkUINodeHandle node);
    void (*setAlignRulesWidthType)(CJMP_ArkUINodeHandle node, const ArkUIAlignRulesType* alignRulesType);
    ArkUI_Float32 (*getLayoutWeight)(CJMP_ArkUINodeHandle node);
    void (*getScale)(CJMP_ArkUINodeHandle node, ArkUIScaleType* scaleType);
    void (*getRotate)(CJMP_ArkUINodeHandle node, ArkUIRotateType* rotateType);
    ArkUI_Float32 (*getBrightness)(CJMP_ArkUINodeHandle node);
    ArkUI_Float32 (*getSaturate)(CJMP_ArkUINodeHandle node);
    void (*getBackgroundImagePosition)(CJMP_ArkUINodeHandle node, ArkUIPositionOptions* position, CJMP_ArkUI_Int32 unit);
    ArkUI_Float32 (*getFlexGrow)(CJMP_ArkUINodeHandle node);
    ArkUI_Float32 (*getFlexShrink)(CJMP_ArkUINodeHandle node);
    ArkUI_Float32 (*getFlexBasis)(CJMP_ArkUINodeHandle node);
    void (*getConstraintSize)(CJMP_ArkUINodeHandle node, ArkUIConstraintSizeOptions* options, CJMP_ArkUI_Int32 unit);
    ArkUI_Float32 (*getGrayScale)(CJMP_ArkUINodeHandle node);
    ArkUI_Float32 (*getInvert)(CJMP_ArkUINodeHandle node);
    ArkUI_Float32 (*getSepia)(CJMP_ArkUINodeHandle node);
    ArkUI_Float32 (*getContrast)(CJMP_ArkUINodeHandle node);
    ArkUI_Uint32 (*getForegroundColor)(CJMP_ArkUINodeHandle node);
    ArkUI_Float32 (*getBlur)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getLinearGradient)(
        CJMP_ArkUINodeHandle node, ArkUI_Float32 (*values)[3], ArkUI_Uint32 (*colors)[10], ArkUI_Float32 (*stop)[10]);
    CJMP_ArkUI_Int32 (*getAlign)(CJMP_ArkUINodeHandle node);
    ArkUI_Float32 (*getWidth)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 unit);
    ArkUI_Float32 (*getHeight)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 unit);
    ArkUI_Uint32 (*getBackgroundColor)(CJMP_ArkUINodeHandle node);
    void (*getBackgroundImage)(CJMP_ArkUINodeHandle node, ArkUIBackgroundImage* options);
    void (*getPadding)(CJMP_ArkUINodeHandle node, ArkUI_Float32 (*values)[4], CJMP_ArkUI_Int32 length, CJMP_ArkUI_Int32 unit);
    void (*getPaddingDimension)(CJMP_ArkUINodeHandle node, ArkUI_Float32 (*values)[4], CJMP_ArkUI_Int32 (*units)[4]);
    void (*getConfigSize)(CJMP_ArkUINodeHandle node, ArkUI_Float32 (*values)[2], CJMP_ArkUI_Int32 (*units)[2]);
    ArkUI_CharPtr (*getKey)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getEnabled)(CJMP_ArkUINodeHandle node);
    void (*getMargin)(CJMP_ArkUINodeHandle node, ArkUI_Float32 (*values)[4], CJMP_ArkUI_Int32 length, CJMP_ArkUI_Int32 unit);
    void (*getMarginDimension)(CJMP_ArkUINodeHandle node, ArkUI_Float32 (*values)[4], CJMP_ArkUI_Int32 (*units)[4]);
    void (*getTranslate)(CJMP_ArkUINodeHandle node, ArkUI_Float32 (*values)[3], CJMP_ArkUI_Int32 unit);
    void (*setMoveTransition)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value, const ArkUIAnimationOptionType* opacityOption);
    ArkUIMoveTransitionType (*getMoveTransition)(CJMP_ArkUINodeHandle node);
    void (*resetMask)(CJMP_ArkUINodeHandle node);
    ArkUI_Float32 (*getAspectRatio)(CJMP_ArkUINodeHandle node);
    void (*setBackgroundImageResizable)(CJMP_ArkUINodeHandle node, ArkUIStringAndFloat* options);
    void (*resetBackgroundImageResizable)(CJMP_ArkUINodeHandle node);
    void (*setBackgroundImageSizeWithUnit)(
        CJMP_ArkUINodeHandle node, ArkUI_Float32 valueWidth, ArkUI_Float32 valueHeight, CJMP_ArkUI_Int32 unit);
    CJMP_ArkUI_Int32 (*getRenderFit)(CJMP_ArkUINodeHandle node);
    void (*getOutlineColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 (*values)[4]);
    void (*getSize)(CJMP_ArkUINodeHandle node, ArkUI_Float32 (*values)[2], CJMP_ArkUI_Int32 unit);
    ArkUI_Bool (*getRenderGroup)(CJMP_ArkUINodeHandle node);
    void (*setOnVisibleAreaChange)(
        CJMP_ArkUINodeHandle node, ArkUI_Int64 extraParam, ArkUI_Float32* values, CJMP_ArkUI_Int32 size);
    ArkUI_CharPtr (*getGeometryTransition)(CJMP_ArkUINodeHandle node, ArkUIGeometryTransitionOptions* options);
    void (*setChainStyle)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 direction, CJMP_ArkUI_Int32 style);
    void (*getChainStyle)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 (*values)[2]);
    void (*resetChainStyle)(CJMP_ArkUINodeHandle node);
    void (*setBias)(CJMP_ArkUINodeHandle node, ArkUI_Float32 horizontal, ArkUI_Float32 vertical);
    void (*getBias)(CJMP_ArkUINodeHandle node, ArkUI_Float32* values);
    void (*resetBias)(CJMP_ArkUINodeHandle node);
    ArkUI_Uint32 (*getColorBlend)(CJMP_ArkUINodeHandle node);
    ArkUIBlurStyleOptionType (*getForegroundBlurStyle)(CJMP_ArkUINodeHandle node);
    void (*setBackgroundImagePixelMap)(CJMP_ArkUINodeHandle node, void* drawableDescriptor, CJMP_ArkUI_Int32 repeatIndex);
    void (*setBackgroundImagePixelMapByPixelMapPtr)(CJMP_ArkUINodeHandle node, void* pixelMapPtr, CJMP_ArkUI_Int32 repeatIndex);
    void (*setLayoutRect)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 (*values)[4]);
    void (*getLayoutRect)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 (*values)[4]);
    void (*resetLayoutRect)(CJMP_ArkUINodeHandle node);
    ArkUI_Bool (*getFocusOnTouch)(CJMP_ArkUINodeHandle node);
    void (*setSystemBarEffect)(CJMP_ArkUINodeHandle node, ArkUI_Bool enable);
    CJMP_ArkUI_Int32 (*getAccessibilityID)(CJMP_ArkUINodeHandle node);
    void (*setAccessibilityState)(CJMP_ArkUINodeHandle node, const ArkUIAccessibilityState& state);
    void (*getAccessibilityState)(CJMP_ArkUINodeHandle node, ArkUIAccessibilityState& state);
    void (*resetAccessibilityState)(CJMP_ArkUINodeHandle node);
    void (*setAccessibilityValue)(CJMP_ArkUINodeHandle node, const ArkUIAccessibilityValue& value);
    void (*getAccessibilityValue)(CJMP_ArkUINodeHandle node, ArkUIAccessibilityValue& value);
    void (*resetAccessibilityValue)(CJMP_ArkUINodeHandle node);
    void (*setAccessibilityActions)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 actions);
    void (*resetAccessibilityActions)(CJMP_ArkUINodeHandle node);
    ArkUI_Uint32 (*getAccessibilityActions)(CJMP_ArkUINodeHandle node);
    void (*setAccessibilityRole)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr role);
    void (*resetAccessibilityRole)(CJMP_ArkUINodeHandle node);
    ArkUI_CharPtr (*getAccessibilityRole)(CJMP_ArkUINodeHandle node);
    void (*setFocusScopeId)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr id, ArkUI_Bool isGroup);
    void (*resetFocusScopeId)(CJMP_ArkUINodeHandle node);
    void (*setFocusScopePriority)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr scopeId, CJMP_ArkUI_Int32 priority);
    void (*resetFocusScopePriority)(CJMP_ArkUINodeHandle node);
    void (*setPixelRound)(CJMP_ArkUINodeHandle node, const CJMP_ArkUI_Int32* values, CJMP_ArkUI_Int32 length);
    void (*resetPixelRound)(CJMP_ArkUINodeHandle node);
    void (*setBorderDashParams)(CJMP_ArkUINodeHandle node, const ArkUI_Float32* values, CJMP_ArkUI_Int32 valuesSize);
    void (*getExpandSafeArea)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 (*values)[2]);
    void (*setTransition)(CJMP_ArkUINodeHandle node, CJMP_ArkUITransitionEffectOption* option);
    void (*setDragPreview)(CJMP_ArkUINodeHandle node, ArkUIDragPreview dragPreview);
    void (*resetDragPreview)(CJMP_ArkUINodeHandle node);
    void (*setFocusBoxStyle)(CJMP_ArkUINodeHandle node, ArkUI_Float32 valueMargin, CJMP_ArkUI_Int32 marginUnit,
        ArkUI_Float32 valueStrokeWidth, CJMP_ArkUI_Int32 widthUnit, ArkUI_Uint32 valueColor, ArkUI_Uint32 hasValue);
    void (*resetFocusBoxStyle)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getNodeUniqueId)(CJMP_ArkUINodeHandle node);
    void (*setDisAllowDrop)(CJMP_ArkUINodeHandle node);
    void (*resetEnableAnalyzer)(CJMP_ArkUINodeHandle node);
    void (*setEnableAnalyzer)(CJMP_ArkUINodeHandle node, ArkUI_Bool enable);
};

struct ArkUICommonShapeModifier {
    void (*setStrokeDashArray)(
        CJMP_ArkUINodeHandle node, const ArkUI_Float32* dashArray, CJMP_ArkUI_Int32* dimUnits, CJMP_ArkUI_Int32 size);
    void (*resetStrokeDashArray)(CJMP_ArkUINodeHandle node);
    void (*setStrokeMiterLimit)(CJMP_ArkUINodeHandle node, const ArkUI_Float32 miterLimit);
    void (*resetStrokeMiterLimit)(CJMP_ArkUINodeHandle node);
    void (*setFillOpacity)(CJMP_ArkUINodeHandle node, const ArkUI_Float32 fillOpacity);
    void (*resetFillOpacity)(CJMP_ArkUINodeHandle node);
    void (*setStrokeOpacity)(CJMP_ArkUINodeHandle node, const ArkUI_Float32 strokeOpacity);
    void (*resetStrokeOpacity)(CJMP_ArkUINodeHandle node);
    void (*setStrokeWidth)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*resetStrokeWidth)(CJMP_ArkUINodeHandle node);
    void (*setAntiAlias)(CJMP_ArkUINodeHandle node, const ArkUI_Bool antiAlias);
    void (*resetAntiAlias)(CJMP_ArkUINodeHandle node);
    void (*setStroke)(CJMP_ArkUINodeHandle node, const ArkUI_Uint32 stroke);
    void (*resetStroke)(CJMP_ArkUINodeHandle node);
    void (*setFill)(CJMP_ArkUINodeHandle node, const ArkUI_Uint32 fill);
    void (*resetFill)(CJMP_ArkUINodeHandle node);
    void (*setStrokeDashOffset)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*resetStrokeDashOffset)(CJMP_ArkUINodeHandle node);
    void (*setStrokeLineCap)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 strokeLineCap);
    void (*resetStrokeLineCap)(CJMP_ArkUINodeHandle node);
    void (*setStrokeLineJoin)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 lineJoinStyle);
    void (*resetStrokeLineJoin)(CJMP_ArkUINodeHandle node);
    void (*setShapeWidth)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*resetShapeWidth)(CJMP_ArkUINodeHandle node);
    void (*setShapeHeight)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*resetShapeHeight)(CJMP_ArkUINodeHandle node);
    void (*setShapeForegroundColor)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 isColor, ArkUI_Uint32 color);
    void (*resetShapeForegroundColor)(CJMP_ArkUINodeHandle node);
};

struct ArkUILineModifier {
    void (*setStartPoint)(CJMP_ArkUINodeHandle node, const ArkUI_Float32* pointValues, const CJMP_ArkUI_Int32* pointUnits,
        ArkUI_CharPtr pointStr[]);
    void (*resetStartPoint)(CJMP_ArkUINodeHandle node);
    void (*setEndPoint)(CJMP_ArkUINodeHandle node, const ArkUI_Float32* pointValues, const CJMP_ArkUI_Int32* pointUnits,
        ArkUI_CharPtr pointStr[]);
    void (*resetEndPoint)(CJMP_ArkUINodeHandle node);
};

struct ArkUIPathModifier {
    void (*setPathCommands)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr commands);
    void (*resetPathCommands)(CJMP_ArkUINodeHandle node);
};

struct ArkUIPolygonModifier {
    void (*setPolygonPoints)(
        CJMP_ArkUINodeHandle node, const ArkUI_Float32* pointX, const ArkUI_Float32* pointY, CJMP_ArkUI_Int32 length);
    void (*resetPolygonPoints)(CJMP_ArkUINodeHandle node);
};

struct ArkUIPolylineModifier {
    void (*setPoints)(
        CJMP_ArkUINodeHandle node, const ArkUI_Float32* pointX, const ArkUI_Float32* pointY, CJMP_ArkUI_Int32 length);
    void (*resetPoints)(CJMP_ArkUINodeHandle node);
};

struct ArkUIRectModifier {
    void (*setRectRadiusWidth)(CJMP_ArkUINodeHandle node, ArkUI_Float32 radiusWidthValue, CJMP_ArkUI_Int32 radiusWidthUnit);
    void (*resetRectRadiusWidth)(CJMP_ArkUINodeHandle node);
    void (*setRectRadiusHeight)(CJMP_ArkUINodeHandle node, ArkUI_Float32 radiusHeightValue, CJMP_ArkUI_Int32 radiusHeightUnit);
    void (*resetRectRadiusHeight)(CJMP_ArkUINodeHandle node);
    void (*setRectRadiusWithArray)(CJMP_ArkUINodeHandle node, ArkUI_Float32* radiusValues, CJMP_ArkUI_Int32* radiusUnits,
        ArkUI_Uint32* radiusValidPairs, ArkUI_Uint32 radiusValidPairsSize);
    void (*setRectRadiusWithValue)(CJMP_ArkUINodeHandle node, ArkUI_Float32 radiusValue, CJMP_ArkUI_Int32 radiusUnit);
    void (*resetRectRadius)(CJMP_ArkUINodeHandle node);
};

struct ArkUIShapeModifier {
    void (*setShapeViewPort)(CJMP_ArkUINodeHandle node, const ArkUI_Float32* dimValues, const CJMP_ArkUI_Int32* dimUnits);
    void (*resetShapeViewPort)(CJMP_ArkUINodeHandle node);
    void (*setShapeMesh)(CJMP_ArkUINodeHandle node, const ArkUI_Float32* mesh, ArkUI_Uint32 arrayItemCount,
        CJMP_ArkUI_Int32 column, CJMP_ArkUI_Int32 row);
    void (*resetShapeMesh)(CJMP_ArkUINodeHandle node);
};

struct ArkUITextModifier {
    void (*setContent)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr value);
    void (*setFontWeight)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 weight);
    void (*resetFontWeight)(CJMP_ArkUINodeHandle node);
    void (*setFontStyle)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 fontStyle);
    void (*resetFontStyle)(CJMP_ArkUINodeHandle node);
    void (*setTextAlign)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 testAlign);
    void (*resetTextAlign)(CJMP_ArkUINodeHandle node);
    void (*setFontColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color);
    void (*resetFontColor)(CJMP_ArkUINodeHandle node);
    void (*setTextForegroundColor)(CJMP_ArkUINodeHandle node, ArkUI_Bool isColor, ArkUI_Uint32 color);
    void (*resetTextForegroundColor)(CJMP_ArkUINodeHandle node);
    void (*setFontSize)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*resetFontSize)(CJMP_ArkUINodeHandle node);
    void (*setTextLineHeight)(CJMP_ArkUINodeHandle node, ArkUI_Float32 number, CJMP_ArkUI_Int32 unit);
    void (*resetTextLineHeight)(CJMP_ArkUINodeHandle node);
    void (*setTextOverflow)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value);
    void (*resetTextOverflow)(CJMP_ArkUINodeHandle node);
    void (*setTextDecoration)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 decoration, ArkUI_Uint32 color, CJMP_ArkUI_Int32 style);
    void (*resetTextDecoration)(CJMP_ArkUINodeHandle node);
    void (*setTextCase)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value);
    void (*resetTextCase)(CJMP_ArkUINodeHandle node);
    void (*setTextMaxLines)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 maxLine);
    void (*resetTextMaxLines)(CJMP_ArkUINodeHandle node);
    void (*setTextMinFontSize)(CJMP_ArkUINodeHandle node, const ArkUI_Float32 number, CJMP_ArkUI_Int32 unit);
    void (*resetTextMinFontSize)(CJMP_ArkUINodeHandle node);
    void (*setTextDraggable)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 draggable);
    void (*resetTextDraggable)(CJMP_ArkUINodeHandle node);
    void (*setTextPrivacySensitive)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 sensitive);
    void (*resetTextPrivacySensitive)(CJMP_ArkUINodeHandle node);
    void (*setTextMaxFontSize)(CJMP_ArkUINodeHandle node, const ArkUI_Float32 number, CJMP_ArkUI_Int32 unit);
    void (*resetTextMaxFontSize)(CJMP_ArkUINodeHandle node);
    void (*setTextFontFamily)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr* fontFamilies, ArkUI_Uint32 length);
    void (*resetTextFontFamily)(CJMP_ArkUINodeHandle node);
    void (*setTextCopyOption)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 copyOption);
    void (*resetTextCopyOption)(CJMP_ArkUINodeHandle node);
    void (*setTextShadow)(CJMP_ArkUINodeHandle node, struct ArkUITextShadowStruct* shadows, ArkUI_Uint32 length);
    void (*resetTextShadow)(CJMP_ArkUINodeHandle node);
    void (*setTextHeightAdaptivePolicy)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value);
    void (*resetTextHeightAdaptivePolicy)(CJMP_ArkUINodeHandle node);
    void (*setTextIndent)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*resetTextIndent)(CJMP_ArkUINodeHandle node);
    void (*setTextBaselineOffset)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*resetTextBaselineOffset)(CJMP_ArkUINodeHandle node);
    void (*setTextLetterSpacing)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*resetTextLetterSpacing)(CJMP_ArkUINodeHandle node);
    void (*setTextFont)(CJMP_ArkUINodeHandle node, const struct ArkUIFontWithOptionsStruct* fontInfo);
    void (*resetTextFont)(CJMP_ArkUINodeHandle node);
    void (*setFontWeightStr)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr weight);
    void (*setFontWeightWithOption)(CJMP_ArkUINodeHandle node, const struct ArkUIFontWeightWithOptionsStruct* weightInfo);
    void (*setWordBreak)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 wordBreak);
    void (*resetWordBreak)(CJMP_ArkUINodeHandle node);
    ArkUI_CharPtr (*getFontFamily)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getCopyOption)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getHeightAdaptivePolicy)(CJMP_ArkUINodeHandle node);
    ArkUI_Float32 (*getTextMinFontSize)(CJMP_ArkUINodeHandle node);
    ArkUI_Float32 (*getTextMaxFontSize)(CJMP_ArkUINodeHandle node);
    void (*getFont)(CJMP_ArkUINodeHandle node, ArkUITextFont* font);
    ArkUI_Float32 (*getFontSize)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 unit);
    CJMP_ArkUI_Int32 (*getFontWeight)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getItalicFontStyle)(CJMP_ArkUINodeHandle node);
    void (*setEllipsisMode)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 ellipsisMode);
    void (*resetEllipsisMode)(CJMP_ArkUINodeHandle node);
    void (*setEnableDataDetector)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 enableDataDetector);
    void (*resetEnableDataDetector)(CJMP_ArkUINodeHandle node);
    ArkUI_CharPtr (*getTextContent)(CJMP_ArkUINodeHandle node);
    ArkUI_Float32 (*getTextLineHeight)(CJMP_ArkUINodeHandle node);
    void (*getTextDecoration)(CJMP_ArkUINodeHandle node, ArkUITextDecorationType* decoration);
    CJMP_ArkUI_Int32 (*getTextTextCase)(CJMP_ArkUINodeHandle node);
    ArkUI_Float32 (*getTextLetterSpacing)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getTextMaxLines)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getTextAlign)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getTextTextOverflow)(CJMP_ArkUINodeHandle node);
    ArkUI_Float32 (*getTextTextIndent)(CJMP_ArkUINodeHandle node);
    ArkUI_Uint32 (*getFontColor)(CJMP_ArkUINodeHandle node);
    ArkUI_Float32 (*getTextBaselineOffset)(CJMP_ArkUINodeHandle node);
    ArkUI_Uint32 (*getTextShadowsCount)(CJMP_ArkUINodeHandle node);
    void (*getTextShadows)(CJMP_ArkUINodeHandle node, ArkUITextShadowStruct* textShadow, ArkUI_Uint32 size);
    CJMP_ArkUI_Int32 (*getTextWordBreak)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getTextEllipsisMode)(CJMP_ArkUINodeHandle node);
    void (*setTextFontFeature)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr value);
    void (*resetTextFontFeature)(CJMP_ArkUINodeHandle node);
    ArkUI_CharPtr (*getTextFontFeature)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getEnableDataDetector)(CJMP_ArkUINodeHandle node);
    void (*setTextDataDetectorConfig)(CJMP_ArkUINodeHandle node, ArkUI_Uint32* values, CJMP_ArkUI_Int32 size);
    CJMP_ArkUI_Int32 (*getTextDataDetectorConfig)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 (*values)[32]);
    void (*resetTextDataDetectorConfig)(CJMP_ArkUINodeHandle node);
    void (*setTextLineSpacing)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    ArkUI_Float32 (*getTextLineSpacing)(CJMP_ArkUINodeHandle node);
    void (*resetTextLineSpacing)(CJMP_ArkUINodeHandle node);
    void (*setTextSelectedBackgroundColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color);
    ArkUI_Uint32 (*getTextSelectedBackgroundColor)(CJMP_ArkUINodeHandle node);
    void (*resetTextSelectedBackgroundColor)(CJMP_ArkUINodeHandle node);
    void (*setLineBreakStrategy)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 lineBreakStrategy);
    void (*resetLineBreakStrategy)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getTextLineBreakStrategy)(CJMP_ArkUINodeHandle node);
    void (*setTextContentWithStyledString)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_StyledString* styledString);
    void (*resetTextContentWithStyledString)(CJMP_ArkUINodeHandle node);
    void (*setTextSelection)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 startIndex, CJMP_ArkUI_Int32 endIndex);
    void (*resetTextSelection)(CJMP_ArkUINodeHandle node);
    void (*setTextSelectableMode)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 textSelectableMode);
    void (*resetTextSelectableMode)(CJMP_ArkUINodeHandle node);
    void (*setTextDataDetectorConfigWithEvent)(
        CJMP_ArkUINodeHandle node, const struct ArkUITextDetectConfigStruct* arkUITextDetectConfig);
    void (*resetTextDataDetectorConfigWithEvent)(CJMP_ArkUINodeHandle node);
    void (*setTextOnCopy)(CJMP_ArkUINodeHandle node, void* callback);
    void (*resetTextOnCopy)(CJMP_ArkUINodeHandle node);
    void (*setTextOnTextSelectionChange)(CJMP_ArkUINodeHandle node, void* callback);
    void (*resetTextOnTextSelectionChange)(CJMP_ArkUINodeHandle node);
    void (*setTextSelectionMenuOptions)(
        CJMP_ArkUINodeHandle node, void* onCreateMenuCallback, void* onMenuItemClickCallback);
    void (*resetTextSelectionMenuOptions)(CJMP_ArkUINodeHandle node);
    void (*setTextMinFontScale)(CJMP_ArkUINodeHandle node, ArkUI_Float32 number);
    void (*resetTextMinFontScale)(CJMP_ArkUINodeHandle node);
    void (*setTextMaxFontScale)(CJMP_ArkUINodeHandle node, ArkUI_Float32 number);
    void (*resetTextMaxFontScale)(CJMP_ArkUINodeHandle node);
    void (*setTextHalfLeading)(CJMP_ArkUINodeHandle node, ArkUI_Bool value);
    void (*resetTextHalfLeading)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getTextHalfLeading)(CJMP_ArkUINodeHandle node);
    void (*setTextOnClick)(CJMP_ArkUINodeHandle node, void* callback);
    void (*resetTextOnClick)(CJMP_ArkUINodeHandle node);
    void (*setTextResponseRegion)(
        CJMP_ArkUINodeHandle node, const ArkUI_Float32* values, const CJMP_ArkUI_Int32* units, CJMP_ArkUI_Int32 lengthk);
    void (*resetTextResponseRegion)(CJMP_ArkUINodeHandle node);
};

struct ArkUIButtonModifier {
    void (*setButtonLabel)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr label);
    void (*resetButtonLabel)(CJMP_ArkUINodeHandle node);
    void (*setButtonType)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 type);
    void (*resetButtonType)(CJMP_ArkUINodeHandle node);
    void (*setButtonStateEffect)(CJMP_ArkUINodeHandle node, ArkUI_Bool stateEffect);
    void (*resetButtonStateEffect)(CJMP_ArkUINodeHandle node);
    void (*setButtonFontColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 fontColor);
    void (*resetButtonFontColor)(CJMP_ArkUINodeHandle node);
    void (*setButtonFontSize)(CJMP_ArkUINodeHandle node, ArkUI_Float32 fontSizeValue, CJMP_ArkUI_Int32 fontSizeUnit);
    void (*resetButtonFontSize)(CJMP_ArkUINodeHandle node);
    void (*setButtonFontWeight)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr fontWeight);
    void (*resetButtonFontWeight)(CJMP_ArkUINodeHandle node);
    void (*setButtonFontStyle)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 fontStyle);
    void (*resetButtonFontStyle)(CJMP_ArkUINodeHandle node);
    void (*setButtonFontFamily)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr fontFamily);
    void (*resetButtonFontFamily)(CJMP_ArkUINodeHandle node);
    void (*setButtonLabelStyle)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr* stringParameters, const CJMP_ArkUI_Int32* valueArray,
        const ArkUI_Float32* dimensionArray, const ArkUI_Uint32* dataCountArray);
    void (*resetButtonLabelStyle)(CJMP_ArkUINodeHandle node);
    void (*setButtonBackgroundColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color);
    void (*resetButtonBackgroundColor)(CJMP_ArkUINodeHandle node);
    void (*setButtonBorderRadius)(CJMP_ArkUINodeHandle node, const ArkUI_Float32* values, CJMP_ArkUI_Int32 valuesSize);
    void (*resetButtonBorderRadius)(CJMP_ArkUINodeHandle node);
    void (*setButtonFontWeightEnum)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 fontWeight);
    void (*setButtonSize)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr widthValue, CJMP_ArkUI_Int32 widthUnit,
        ArkUI_CharPtr heightValue, CJMP_ArkUI_Int32 heightUnit);
    void (*resetButtonSize)(CJMP_ArkUINodeHandle node);
    ArkUI_CharPtr (*getButtonLabel)(CJMP_ArkUINodeHandle node);
    ArkUI_Float32 (*getButtonFontSize)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 unit);
    CJMP_ArkUI_Int32 (*getButtonFontWeight)(CJMP_ArkUINodeHandle node);
    ArkUI_Uint32 (*getButtonFontColor)(CJMP_ArkUINodeHandle node);
    void (*setButtonRole)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 buttonRole);
    void (*resetButtonRole)(CJMP_ArkUINodeHandle node);
    void (*setButtonStyle)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 buttonStyle);
    void (*resetButtonStyle)(CJMP_ArkUINodeHandle node);
    void (*setButtonControlSize)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 controlSize);
    void (*resetButtonControlSize)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getButtonType)(CJMP_ArkUINodeHandle node);
    void (*setButtonLabelWithCheck)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr label);
    void (*resetButtonLabelWithCheck)(CJMP_ArkUINodeHandle node);
    void (*setButtonOptions)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 buttonStyle, ArkUI_Uint32 buttonRole);
    void (*resetButtonOptions)(CJMP_ArkUINodeHandle node);
    void (*setCreateWithLabel)(CJMP_ArkUINodeHandle node, bool createWithLabel);
};

struct ArkUIImageModifier {
    void (*setSrc)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr value);
    // Do we need resetSrc() ?
    void (*setImageShowSrc)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr src, ArkUI_CharPtr bundleName, ArkUI_CharPtr moduleName,
        ArkUI_Bool isUriPureNumber);
    void (*setCopyOption)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 copyOption);
    void (*resetCopyOption)(CJMP_ArkUINodeHandle node);
    void (*setAutoResize)(CJMP_ArkUINodeHandle node, ArkUI_Bool autoResize);
    void (*resetAutoResize)(CJMP_ArkUINodeHandle node);
    void (*setObjectRepeat)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 imageRepeat);
    void (*resetObjectRepeat)(CJMP_ArkUINodeHandle node);
    void (*setRenderMode)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 imageRenderMode);
    void (*resetRenderMode)(CJMP_ArkUINodeHandle node);
    void (*setSyncLoad)(CJMP_ArkUINodeHandle node, ArkUI_Bool syncLoadValue);
    void (*resetSyncLoad)(CJMP_ArkUINodeHandle node);
    void (*setObjectFit)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 objectFitNumber);
    void (*resetObjectFit)(CJMP_ArkUINodeHandle node);
    void (*setFitOriginalSize)(CJMP_ArkUINodeHandle node, ArkUI_Bool fitOriginalSizeValue);
    void (*resetFitOriginalSize)(CJMP_ArkUINodeHandle node);
    void (*setSourceSize)(CJMP_ArkUINodeHandle node, ArkUI_Float32 width, ArkUI_Float32 height);
    void (*resetSourceSize)(CJMP_ArkUINodeHandle node);
    void (*setMatchTextDirection)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 value);
    void (*resetMatchTextDirection)(CJMP_ArkUINodeHandle node);
    void (*setFillColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 value);
    void (*resetFillColor)(CJMP_ArkUINodeHandle node);
    void (*setAlt)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr src, ArkUI_CharPtr bundleName, ArkUI_CharPtr moduleName);
    void (*resetAlt)(CJMP_ArkUINodeHandle node);
    void (*setImageInterpolation)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value);
    void (*resetImageInterpolation)(CJMP_ArkUINodeHandle node);
    void (*setColorFilter)(CJMP_ArkUINodeHandle node, const ArkUI_Float32* array, CJMP_ArkUI_Int32 length);
    void (*resetColorFilter)(CJMP_ArkUINodeHandle node);
    void (*setImageSyncLoad)(CJMP_ArkUINodeHandle node, ArkUI_Bool syncLoadValue);
    void (*resetImageSyncLoad)(CJMP_ArkUINodeHandle node);
    void (*setImageObjectFit)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 objectFitNumber);
    void (*resetImageObjectFit)(CJMP_ArkUINodeHandle node);
    void (*setImageFitOriginalSize)(CJMP_ArkUINodeHandle node, ArkUI_Bool fitOriginalSizeValue);
    void (*resetImageFitOriginalSize)(CJMP_ArkUINodeHandle node);
    void (*setImageDraggable)(CJMP_ArkUINodeHandle node, ArkUI_Bool value);
    void (*resetImageDraggable)(CJMP_ArkUINodeHandle node);
    void (*setImageBorderRadius)(
        CJMP_ArkUINodeHandle node, const ArkUI_Float32* values, const CJMP_ArkUI_Int32* units, CJMP_ArkUI_Int32 length);
    void (*resetImageBorderRadius)(CJMP_ArkUINodeHandle node);
    void (*setImageBorder)(CJMP_ArkUINodeHandle node);
    void (*resetImageBorder)(CJMP_ArkUINodeHandle node);
    void (*setImageOpacity)(CJMP_ArkUINodeHandle node, ArkUI_Float32 opacity);
    void (*resetImageOpacity)(CJMP_ArkUINodeHandle node);
    void (*setEdgeAntialiasing)(CJMP_ArkUINodeHandle node, ArkUI_Float32 edgeAntialiasing);
    void (*resetEdgeAntialiasing)(CJMP_ArkUINodeHandle node);
    void (*setResizable)(CJMP_ArkUINodeHandle node, const ArkUIStringAndFloat* options);
    void (*resetResizable)(CJMP_ArkUINodeHandle node);
    void (*setDynamicRangeMode)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 dynamicRangeMode);
    void (*resetDynamicRangeMode)(CJMP_ArkUINodeHandle node);
    void (*setEnhancedImageQuality)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 imageQuality);
    void (*resetEnhancedImageQuality)(CJMP_ArkUINodeHandle node);
    ArkUI_CharPtr (*getImageSrc)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getAutoResize)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getObjectRepeat)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getObjectFit)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getImageInterpolation)(CJMP_ArkUINodeHandle node);
    void (*getColorFilter)(CJMP_ArkUINodeHandle node, ArkUIFilterColorType* colorFilter);
    ArkUI_CharPtr (*getAlt)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getImageDraggable)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getRenderMode)(CJMP_ArkUINodeHandle node);
    void (*setImageResizable)(
        CJMP_ArkUINodeHandle node, ArkUI_Float32 left, ArkUI_Float32 top, ArkUI_Float32 right, ArkUI_Float32 bottom);
    void (*getImageResizable)(CJMP_ArkUINodeHandle node, ArkUI_Float32* arrayValue, CJMP_ArkUI_Int32 size);
    CJMP_ArkUI_Int32 (*getFitOriginalSize)(CJMP_ArkUINodeHandle node);
    ArkUI_Uint32 (*getFillColor)(CJMP_ArkUINodeHandle node);
    void (*setPixelMap)(CJMP_ArkUINodeHandle node, void* drawableDescriptor);
    void (*setPixelMapArray)(CJMP_ArkUINodeHandle node, void* animatedDrawableDescriptor);
    void (*setResourceSrc)(CJMP_ArkUINodeHandle node, void* resource);
    void (*enableAnalyzer)(CJMP_ArkUINodeHandle node, ArkUI_Bool enable);
    void (*setImagePrivacySensitive)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 sensitive);
    void (*resetImagePrivacySensitive)(CJMP_ArkUINodeHandle node);
    void (*analyzerConfig)(CJMP_ArkUINodeHandle node, void* config);
    void (*setDrawingColorFilter)(CJMP_ArkUINodeHandle node, void* colorFilter);
    void* (*getDrawingColorFilter)(CJMP_ArkUINodeHandle node);
    void (*resetImageContent)(CJMP_ArkUINodeHandle node);
    void (*resetImageSrc)(CJMP_ArkUINodeHandle node);
    void (*setInitialPixelMap)(CJMP_ArkUINodeHandle node, ArkUI_Int64 pixelMap);
    void (*setAltSourceInfo)(CJMP_ArkUINodeHandle node, const ArkUIImageSourceInfo* sourceInfo);
    void (*setOnComplete)(CJMP_ArkUINodeHandle node, void* callback);
    void (*setOnError)(CJMP_ArkUINodeHandle node, void* callback);
    void (*resetOnError)(CJMP_ArkUINodeHandle node);
    void (*setImageOnFinish)(CJMP_ArkUINodeHandle node, void* callback);
    void (*resetImageOnFinish)(CJMP_ArkUINodeHandle node);
};

struct ArkUIColumnModifier {
    void (*setColumnJustifyContent)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 flexAlign);
    void (*resetColumnJustifyContent)(CJMP_ArkUINodeHandle node);
    void (*setColumnAlignItems)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value);
    void (*resetColumnAlignItems)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getColumnJustifyContent)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getColumnAlignItems)(CJMP_ArkUINodeHandle node);
    void (*setColumnSpace)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*resetColumnSpace)(CJMP_ArkUINodeHandle node);
    void (*setColumnReverse)(CJMP_ArkUINodeHandle node, ArkUI_Bool value);
    void (*resetColumnReverse)(CJMP_ArkUINodeHandle node);
};

struct ArkUIRowModifier {
    void (*setRowJustifyContent)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 flexAlign);
    void (*resetRowJustifyContent)(CJMP_ArkUINodeHandle node);
    void (*setRowAlignItems)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 verticalAlign);
    void (*resetRowAlignItems)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getRowJustifyContent)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getRowAlignItems)(CJMP_ArkUINodeHandle node);
    void (*setRowSpace)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*resetRowSpace)(CJMP_ArkUINodeHandle node);
    void (*setRowReverse)(CJMP_ArkUINodeHandle node, ArkUI_Bool value);
    void (*resetRowReverse)(CJMP_ArkUINodeHandle node);
};

struct ArkUIDividerModifier {
    void (*setDividerStrokeWidth)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*resetDividerStrokeWidth)(CJMP_ArkUINodeHandle node);
    void (*setDividerLineCap)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 lineCap);
    void (*resetDividerLineCap)(CJMP_ArkUINodeHandle node);
    void (*setDividerColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color);
    void (*resetDividerColor)(CJMP_ArkUINodeHandle node);
    void (*setDividerVertical)(CJMP_ArkUINodeHandle node, ArkUI_Bool value);
    void (*resetDividerVertical)(CJMP_ArkUINodeHandle node);
};

struct ArkUIFlexModifier {
    void (*setFlexOptions)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32* options, CJMP_ArkUI_Int32 length);
    void (*resetFlexOptions)(CJMP_ArkUINodeHandle node);
    void (*getFlexOptions)(CJMP_ArkUINodeHandle node, ArkUIFlexOptions* options);
    void (*setFlexCrossSpace)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*setFlexMainSpace)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
};

struct ArkUIListModifier {
    void (*setListLanes)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 lanesNum, const struct ArkUIDimensionType* minLength,
        const struct ArkUIDimensionType* maxLength, const struct ArkUIDimensionType* gutter);
    void (*resetListLanes)(CJMP_ArkUINodeHandle node);
    void (*setEditMode)(CJMP_ArkUINodeHandle node, ArkUI_Bool editMode);
    void (*resetEditMode)(CJMP_ArkUINodeHandle node);
    void (*setMultiSelectable)(CJMP_ArkUINodeHandle node, ArkUI_Bool selectable);
    void (*resetMultiSelectable)(CJMP_ArkUINodeHandle node);
    void (*setChainAnimation)(CJMP_ArkUINodeHandle node, ArkUI_Bool chainAnimation);
    void (*resetChainAnimation)(CJMP_ArkUINodeHandle node);
    void (*setCachedCount)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 cachedCount);
    void (*resetCachedCount)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getEnableScrollInteraction)(CJMP_ArkUINodeHandle node);
    void (*setEnableScrollInteraction)(CJMP_ArkUINodeHandle node, ArkUI_Bool enableScrollInteraction);
    void (*resetEnableScrollInteraction)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getSticky)(CJMP_ArkUINodeHandle node);
    void (*setSticky)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 stickyStyle);
    void (*resetSticky)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getListEdgeEffect)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 (*values)[2]);
    void (*setListEdgeEffect)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 edgeEffect, ArkUI_Bool alwaysEnabled);
    void (*resetListEdgeEffect)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getListDirection)(CJMP_ArkUINodeHandle node);
    void (*setListDirection)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 axis);
    void (*resetListDirection)(CJMP_ArkUINodeHandle node);
    ArkUI_Float32 (*getListFriction)(CJMP_ArkUINodeHandle node);
    void (*setListFriction)(CJMP_ArkUINodeHandle node, ArkUI_Float32 friction);
    void (*resetListFriction)(CJMP_ArkUINodeHandle node);
    void (*getListNestedScroll)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 (*values)[2]);
    void (*setListNestedScroll)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 forward, CJMP_ArkUI_Int32 backward);
    void (*resetListNestedScroll)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getListScrollBar)(CJMP_ArkUINodeHandle node);
    void (*setListScrollBar)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 barState);
    void (*resetListScrollBar)(CJMP_ArkUINodeHandle node);
    ArkUI_Float32 (*getListScrollBarWidth)(CJMP_ArkUINodeHandle node);
    void (*setListScrollBarWidth)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr value);
    void (*resetListScrollBarWidth)(CJMP_ArkUINodeHandle node);
    ArkUI_Uint32 (*getListScrollBarColor)(CJMP_ArkUINodeHandle node);
    void (*setListScrollBarColor)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr value);
    void (*resetListScrollBarColor)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getAlignListItem)(CJMP_ArkUINodeHandle node);
    void (*setAlignListItem)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 listItemAlign);
    void (*resetAlignListItem)(CJMP_ArkUINodeHandle node);
    void (*setScrollSnapAlign)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 scrollSnapAlign);
    void (*resetScrollSnapAlign)(CJMP_ArkUINodeHandle node);
    void (*setContentStartOffset)(CJMP_ArkUINodeHandle node, ArkUI_Float32 startOffset);
    void (*resetContentStartOffset)(CJMP_ArkUINodeHandle node);
    void (*setContentEndOffset)(CJMP_ArkUINodeHandle node, ArkUI_Float32 endOffset);
    void (*resetContentEndOffset)(CJMP_ArkUINodeHandle node);
    void (*listSetDivider)(CJMP_ArkUINodeHandle node, const ArkUI_Uint32 color, const ArkUI_Float32* values,
        const CJMP_ArkUI_Int32* units, CJMP_ArkUI_Int32 length);
    void (*listResetDivider)(CJMP_ArkUINodeHandle node);
    void (*setChainAnimationOptions)(
        CJMP_ArkUINodeHandle node, const struct ArkUIChainAnimationOptionsType* chainAnimationOptions);
    void (*resetChainAnimationOptions)(CJMP_ArkUINodeHandle node);
    ArkUI_Float32 (*getListSpace)(CJMP_ArkUINodeHandle node);
    void (*setListSpace)(CJMP_ArkUINodeHandle node, ArkUI_Float32 space);
    void (*resetListSpace)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*setNodeAdapter)(CJMP_ArkUINodeHandle node, ArkUINodeAdapterHandle handle);
    void (*resetNodeAdapter)(CJMP_ArkUINodeHandle node);
    ArkUINodeAdapterHandle (*getNodeAdapter)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getCachedCount)(CJMP_ArkUINodeHandle node);
    void (*setScrollToIndex)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 index, CJMP_ArkUI_Int32 animation, CJMP_ArkUI_Int32 alignment);
    void (*setScrollBy)(CJMP_ArkUINodeHandle node, ArkUI_Float64 x, ArkUI_Float64 y);
    void (*setInitialIndex)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 index);
    void (*resetInitialIndex)(CJMP_ArkUINodeHandle node);
    void (*setListChildrenMainSize)(CJMP_ArkUINodeHandle node, ArkUIListChildrenMainSize option, CJMP_ArkUI_Int32 unit);
    void (*resetListChildrenMainSize)(CJMP_ArkUINodeHandle node);
    void (*setListCloseAllSwipeActions)(CJMP_ArkUINodeHandle node, void* userData, void(onFinish)(void* userData));
    void (*setListFlingSpeedLimit)(CJMP_ArkUINodeHandle node, ArkUI_Float32 maxSpeed);
    void (*resetListFlingSpeedLimit)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getInitialIndex)(CJMP_ArkUINodeHandle node);
    void (*getlistDivider)(CJMP_ArkUINodeHandle node, ArkUIdividerOptions* option, CJMP_ArkUI_Int32 unit);
    void (*setInitialScroller)(CJMP_ArkUINodeHandle node, CJMP_ArkUINodeHandle controller, CJMP_ArkUINodeHandle proxy);
    void (*resetInitialScroller)(CJMP_ArkUINodeHandle node);
    void (*setListMaintainVisibleContentPosition)(CJMP_ArkUINodeHandle node, ArkUI_Bool enabled);
    void (*resetListMaintainVisibleContentPosition)(CJMP_ArkUINodeHandle node);
};

struct ArkUIListItemGroupModifier {
    void (*listItemGroupSetDivider)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color, const ArkUI_Float32* values,
        const CJMP_ArkUI_Int32* units, CJMP_ArkUI_Int32 length);
    void (*listItemGroupResetDivider)(CJMP_ArkUINodeHandle node);
    void (*listItemGroupSetHeader)(CJMP_ArkUINodeHandle node, CJMP_ArkUINodeHandle header);
    void (*listItemGroupSetFooter)(CJMP_ArkUINodeHandle node, CJMP_ArkUINodeHandle footer);
    void (*setListItemGroupChildrenMainSize)(CJMP_ArkUINodeHandle node, ArkUIListChildrenMainSize option, CJMP_ArkUI_Int32 unit);
    void (*resetListItemGroupChildrenMainSize)(CJMP_ArkUINodeHandle node);
    void (*getlistItemGroupDivider)(CJMP_ArkUINodeHandle node, ArkUIdividerOptions* option, CJMP_ArkUI_Int32 unit);
    void (*setListItemGroupSpace)(CJMP_ArkUINodeHandle node, ArkUI_Float64 space);
    void (*resetListItemGroupSpace)(CJMP_ArkUINodeHandle node);
    void (*setListItemGroupStyle)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 style);
    void (*resetListItemGroupStyle)(CJMP_ArkUINodeHandle node);
};

struct ArkUIParticleModifier {
    void (*SetDisturbanceField)(CJMP_ArkUINodeHandle node, const ArkUIInt32orFloat32* valuesArray, CJMP_ArkUI_Int32 length);
    void (*ResetDisturbanceField)(CJMP_ArkUINodeHandle node);
    void (*SetEmitter)(CJMP_ArkUINodeHandle node, const ArkUIInt32orFloat32* valuesArray, CJMP_ArkUI_Int32 length);
    void (*ResetEmitter)(CJMP_ArkUINodeHandle node);
};

struct ArkUISwiperModifier {
    void (*setSwiperNextMargin)(
        CJMP_ArkUINodeHandle node, ArkUI_Float32 nextMarginValue, CJMP_ArkUI_Int32 nextMarginUnit, ArkUI_Bool ignoreBlank);
    void (*resetSwiperNextMargin)(CJMP_ArkUINodeHandle node);
    void (*setSwiperPrevMargin)(
        CJMP_ArkUINodeHandle node, ArkUI_Float32 prevMarginValue, CJMP_ArkUI_Int32 prevMarginUnit, ArkUI_Bool ignoreBlank);
    void (*resetSwiperPrevMargin)(CJMP_ArkUINodeHandle node);
    void (*setSwiperDisplayCount)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr displayCountChar, ArkUI_CharPtr displayCountType);
    void (*resetSwiperDisplayCount)(CJMP_ArkUINodeHandle node);
    void (*setSwiperSwipeByGroup)(CJMP_ArkUINodeHandle node, ArkUI_Bool swipeByGroup);
    void (*resetSwiperSwipeByGroup)(CJMP_ArkUINodeHandle node);
    void (*setSwiperDisplayArrow)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr displayArrowStr);
    void (*resetSwiperDisplayArrow)(CJMP_ArkUINodeHandle node);
    void (*setSwiperCurve)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr curveChar);
    void (*resetSwiperCurve)(CJMP_ArkUINodeHandle node);
    void (*setSwiperDisableSwipe)(CJMP_ArkUINodeHandle node, ArkUI_Bool disableSwipe);
    void (*resetSwiperDisableSwipe)(CJMP_ArkUINodeHandle node);
    void (*setSwiperEffectMode)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 edgeEffect);
    void (*resetSwiperEffectMode)(CJMP_ArkUINodeHandle node);
    void (*setSwiperCachedCount)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 cachedCount);
    void (*resetSwiperCachedCount)(CJMP_ArkUINodeHandle node);
    void (*setSwiperDisplayMode)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 displayMode);
    void (*resetSwiperDisplayMode)(CJMP_ArkUINodeHandle node);
    void (*setSwiperItemSpace)(CJMP_ArkUINodeHandle node, ArkUI_Float32 itemSpaceValue, CJMP_ArkUI_Int32 itemSpaceUnit);
    void (*resetSwiperItemSpace)(CJMP_ArkUINodeHandle node);
    void (*setSwiperVertical)(CJMP_ArkUINodeHandle node, ArkUI_Bool isVertical);
    void (*resetSwiperVertical)(CJMP_ArkUINodeHandle node);
    void (*setSwiperLoop)(CJMP_ArkUINodeHandle node, ArkUI_Bool loop);
    void (*resetSwiperLoop)(CJMP_ArkUINodeHandle node);
    void (*setSwiperInterval)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 interval);
    void (*resetSwiperInterval)(CJMP_ArkUINodeHandle node);
    void (*setSwiperAutoPlay)(CJMP_ArkUINodeHandle node, ArkUI_Bool autoPlay);
    void (*resetSwiperAutoPlay)(CJMP_ArkUINodeHandle node);
    void (*setSwiperIndex)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 index);
    void (*resetSwiperIndex)(CJMP_ArkUINodeHandle node);
    void (*setSwiperIndicator)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr indicatorStr);
    void (*resetSwiperIndicator)(CJMP_ArkUINodeHandle node);
    void (*setSwiperDuration)(CJMP_ArkUINodeHandle node, ArkUI_Float32 duration);
    void (*resetSwiperDuration)(CJMP_ArkUINodeHandle node);
    void (*setSwiperEnabled)(CJMP_ArkUINodeHandle node, ArkUI_Bool enabled);
    void (*resetSwiperEnabled)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getSwiperLoop)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getSwiperAutoPlay)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getSwiperIndex)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getSwiperVertical)(CJMP_ArkUINodeHandle node);
    ArkUI_Float32 (*getSwiperDuration)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getSwiperDisplayCount)(CJMP_ArkUINodeHandle node);
    ArkUI_Float32 (*getSwiperInterval)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getSwiperCurve)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getSwiperDisableSwipe)(CJMP_ArkUINodeHandle node);
    ArkUI_Float32 (*getSwiperItemSpace)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getSwiperShowIndicator)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getSwiperShowDisplayArrow)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getSwiperEffectMode)(CJMP_ArkUINodeHandle node);
    void (*setIndicatorInteractive)(CJMP_ArkUINodeHandle node, ArkUI_Bool enabled);
    void (*resetIndicatorInteractive)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*setNodeAdapter)(CJMP_ArkUINodeHandle node, ArkUINodeAdapterHandle handle);
    void (*resetNodeAdapter)(CJMP_ArkUINodeHandle node);
    ArkUINodeAdapterHandle (*getNodeAdapter)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getCachedCount)(CJMP_ArkUINodeHandle node);
    void (*setSwiperNestedScroll)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 (*value)[1]);
    void (*resetSwiperNestedScroll)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getSwiperNestedScroll)(CJMP_ArkUINodeHandle node);
    void (*setSwiperToIndex)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 (*values)[2]);
    void (*getSwiperPrevMargin)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 unit, ArkUISwiperMarginOptions* options);
    void (*getSwiperNextMargin)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 unit, ArkUISwiperMarginOptions* options);
    void (*setSwiperIndicatorStyle)(CJMP_ArkUINodeHandle node, ArkUISwiperIndicator* swiperIndicator);
    void (*getSwiperIndicator)(CJMP_ArkUINodeHandle node, ArkUISwiperIndicator* swiperIndicator);
    CJMP_ArkUINodeHandle (*getSwiperController)(CJMP_ArkUINodeHandle node);
    void (*setSwiperOnChange)(CJMP_ArkUINodeHandle node, void* callback);
    void (*resetSwiperOnChange)(CJMP_ArkUINodeHandle node);
    void (*setSwiperOnAnimationStart)(CJMP_ArkUINodeHandle node, void* callback);
    void (*resetSwiperOnAnimationStart)(CJMP_ArkUINodeHandle node);
    void (*setSwiperOnAnimationEnd)(CJMP_ArkUINodeHandle node, void* callback);
    void (*resetSwiperOnAnimationEnd)(CJMP_ArkUINodeHandle node);
    void (*setSwiperOnGestureSwipe)(CJMP_ArkUINodeHandle node, void* callback);
    void (*resetSwiperOnGestureSwipe)(CJMP_ArkUINodeHandle node);
    void (*setSwiperOnContentDidScroll)(CJMP_ArkUINodeHandle node, void* callback);
    void (*resetSwiperOnContentDidScroll)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getIndicatorInteractive)(CJMP_ArkUINodeHandle node);
};

struct ArkUISwiperControllerModifier {
    CJMP_ArkUINodeHandle (*getSwiperController)(CJMP_ArkUINodeHandle node);
    void (*showNext)(CJMP_ArkUINodeHandle node);
    void (*showPrevious)(CJMP_ArkUINodeHandle node);
};

struct ArkUIStackModifier {
    void (*setAlignContent)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 alignment);
    void (*resetAlignContent)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getAlignContent)(CJMP_ArkUINodeHandle node);
};

struct ArkUIFolderStackModifier {
    void (*setEnableAnimation)(CJMP_ArkUINodeHandle node, ArkUI_Bool value);
    void (*resetEnableAnimation)(CJMP_ArkUINodeHandle node);
    void (*setAutoHalfFold)(CJMP_ArkUINodeHandle node, ArkUI_Bool value);
    void (*resetAutoHalfFold)(CJMP_ArkUINodeHandle node);
};

struct ArkUINavigatorModifier {
    void (*setTarget)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr value);
    void (*resetTarget)(CJMP_ArkUINodeHandle node);
    void (*setType)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value);
    void (*resetType)(CJMP_ArkUINodeHandle node);
    void (*setActive)(CJMP_ArkUINodeHandle node, ArkUI_Bool active);
    void (*resetActive)(CJMP_ArkUINodeHandle node);
    void (*setParams)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr args);
    void (*resetParams)(CJMP_ArkUINodeHandle node);
};

struct ArkUINodeContainerModifier {
    void (*rebuild)(CJMP_ArkUI_Int32 nodeId);
    void (*clean)(CJMP_ArkUINodeHandle node);
};

struct ArkUITimepickerModifier {
    ArkUI_CharPtr (*getTimepickerSelected)(CJMP_ArkUINodeHandle node);
    void (*setTimepickerSelected)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 hour, ArkUI_Uint32 minute);
    void (*resetTimepickerSelected)(CJMP_ArkUINodeHandle node);
    ArkUI_Uint32 (*getTimepickerBackgroundColor)(CJMP_ArkUINodeHandle node);
    void (*setTimepickerBackgroundColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color);
    ArkUI_CharPtr (*getTimepickerDisappearTextStyle)(CJMP_ArkUINodeHandle node);
    void (*setTimepickerDisappearTextStyle)(
        CJMP_ArkUINodeHandle node, ArkUI_Uint32 color, ArkUI_CharPtr fontInfo, CJMP_ArkUI_Int32 styleVal);
    ArkUI_CharPtr (*getTimepickerTextStyle)(CJMP_ArkUINodeHandle node);
    void (*setTimepickerTextStyle)(
        CJMP_ArkUINodeHandle node, ArkUI_Uint32 color, ArkUI_CharPtr fontInfo, CJMP_ArkUI_Int32 styleVal);
    ArkUI_CharPtr (*getTimepickerSelectedTextStyle)(CJMP_ArkUINodeHandle node);
    void (*setTimepickerSelectedTextStyle)(
        CJMP_ArkUINodeHandle node, ArkUI_Uint32 color, ArkUI_CharPtr fontInfo, CJMP_ArkUI_Int32 styleVal);
    void (*resetTimepickerDisappearTextStyle)(CJMP_ArkUINodeHandle node);
    void (*resetTimepickerTextStyle)(CJMP_ArkUINodeHandle node);
    void (*resetTimepickerSelectedTextStyle)(CJMP_ArkUINodeHandle node);
    void (*resetTimepickerBackgroundColor)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getTimepickerUseMilitaryTime)(CJMP_ArkUINodeHandle node);
    void (*setTimepickerUseMilitaryTime)(CJMP_ArkUINodeHandle node, ArkUI_Bool isUseMilitaryTime);
    void (*resetTimepickerUseMilitaryTime)(CJMP_ArkUINodeHandle node);
    void (*setTimepickerLoop)(CJMP_ArkUINodeHandle node, ArkUI_Bool isLoop);
    void (*resetTimepickerLoop)(CJMP_ArkUINodeHandle node);
    void (*setTimepickerDateTimeOptions)(
        CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 hourType, CJMP_ArkUI_Int32 minuteType, CJMP_ArkUI_Int32 secondType);
    void (*resetTimepickerDateTimeOptions)(CJMP_ArkUINodeHandle node);
};

struct ArkUIVideoModifier {
    void (*setAutoPlay)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 autoPlay);
    void (*resetAutoPlay)(CJMP_ArkUINodeHandle node);
    void (*setVideoObjectFit)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 objectFit);
    void (*resetVideoObjectFit)(CJMP_ArkUINodeHandle node);
    void (*setVideoControls)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 controlsValue);
    void (*resetVideoControls)(CJMP_ArkUINodeHandle node);
    void (*setVideoLoop)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 value);
    void (*resetVideoLoop)(CJMP_ArkUINodeHandle node);
    void (*setVideoMuted)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 value);
    void (*resetVideoMuted)(CJMP_ArkUINodeHandle node);
    void (*setVideoOpacity)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value);
    void (*resetVideoOpacity)(CJMP_ArkUINodeHandle node);
};

struct ArkUIVideoControllerModifier {
    CJMP_ArkUINodeHandle (*getVideoController)(CJMP_ArkUINodeHandle node);
    void (*setVideoStart)(CJMP_ArkUINodeHandle node);
    void (*setVideoStop)(CJMP_ArkUINodeHandle node);
    void (*setVideoPause)(CJMP_ArkUINodeHandle node);
};

struct ArkUIGridModifier {
    void (*setGridColumnsTemplate)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr columnsTemplate);
    void (*resetGridColumnsTemplate)(CJMP_ArkUINodeHandle node);
    void (*setGridRowsTemplate)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr rowsTemplate);
    void (*resetGridRowsTemplate)(CJMP_ArkUINodeHandle node);
    void (*setGridColumnsGap)(CJMP_ArkUINodeHandle node, const struct ArkUIResourceLength* columnsGap);
    void (*resetGridColumnsGap)(CJMP_ArkUINodeHandle node);
    void (*setGridRowsGap)(CJMP_ArkUINodeHandle node, const struct ArkUIResourceLength* rowsGap);
    void (*resetGridRowsGap)(CJMP_ArkUINodeHandle node);
    void (*setGridScrollBar)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 scrollBar);
    void (*resetGridScrollBar)(CJMP_ArkUINodeHandle node);
    void (*setGridScrollBarWidth)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*resetGridScrollBarWidth)(CJMP_ArkUINodeHandle node);
    void (*setGridScrollBarColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 scrollBarColor);
    void (*resetGridScrollBarColor)(CJMP_ArkUINodeHandle node);
    void (*setGridCachedCount)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 cachedCount);
    void (*resetGridCachedCount)(CJMP_ArkUINodeHandle node);
    void (*setGridEditMode)(CJMP_ArkUINodeHandle node, ArkUI_Bool editMode);
    void (*resetGridEditMode)(CJMP_ArkUINodeHandle node);
    void (*setGridMultiSelectable)(CJMP_ArkUINodeHandle node, ArkUI_Bool multiSelectable);
    void (*resetGridMultiSelectable)(CJMP_ArkUINodeHandle node);
    void (*setGridMaxCount)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 maxCount);
    void (*resetGridMaxCount)(CJMP_ArkUINodeHandle node);
    void (*setGridMinCount)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 minCount);
    void (*resetGridMinCount)(CJMP_ArkUINodeHandle node);
    void (*setGridCellLength)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 cellLength);
    void (*resetGridCellLength)(CJMP_ArkUINodeHandle node);
    void (*setGridLayoutDirection)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 layoutDirection);
    void (*resetGridLayoutDirection)(CJMP_ArkUINodeHandle node);
    void (*setGridSupportAnimation)(CJMP_ArkUINodeHandle node, ArkUI_Bool supportAnimation);
    void (*resetGridSupportAnimation)(CJMP_ArkUINodeHandle node);

    void (*setEdgeEffect)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 edgeEffect, ArkUI_Bool alwaysEnabled);
    void (*resetEdgeEffect)(CJMP_ArkUINodeHandle node);
    void (*setNestedScroll)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 forward, CJMP_ArkUI_Int32 backward);
    void (*resetNestedScroll)(CJMP_ArkUINodeHandle node);
    void (*setEnableScroll)(CJMP_ArkUINodeHandle node, ArkUI_Bool scrollEnabled);
    void (*resetEnableScroll)(CJMP_ArkUINodeHandle node);
    void (*setFriction)(CJMP_ArkUINodeHandle node, ArkUI_Float32 friction);
    void (*resetFriction)(CJMP_ArkUINodeHandle node);
    ArkUI_CharPtr (*getGridColumnsTemplate)(CJMP_ArkUINodeHandle node);
    ArkUI_CharPtr (*getGridRowsTemplate)(CJMP_ArkUINodeHandle node);
    ArkUI_Float32 (*getGridColumnsGap)(CJMP_ArkUINodeHandle node);
    ArkUI_Float32 (*getGridRowsGap)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*setNodeAdapter)(CJMP_ArkUINodeHandle node, ArkUINodeAdapterHandle handle);
    void (*resetNodeAdapter)(CJMP_ArkUINodeHandle node);
    ArkUINodeAdapterHandle (*getNodeAdapter)(CJMP_ArkUINodeHandle node);
    void (*setCachedCount)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 cachedCount);
    void (*resetCachedCount)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getCachedCount)(CJMP_ArkUINodeHandle node);
    void (*setFlingSpeedLimit)(CJMP_ArkUINodeHandle node, ArkUI_Float32 flingSpeedLimit);
    void (*resetFlingSpeedLimit)(CJMP_ArkUINodeHandle node);
    void (*setGridAlignItems)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 alignItems);
    void (*resetGridAlignItems)(CJMP_ArkUINodeHandle node);
};

struct ArkUIGridItemModifier {
    void (*setGridItemSelectable)(CJMP_ArkUINodeHandle node, ArkUI_Bool selectable);
    void (*resetGridItemSelectable)(CJMP_ArkUINodeHandle node);
    void (*setGridItemSelected)(CJMP_ArkUINodeHandle node, ArkUI_Bool selected);
    void (*resetGridItemSelected)(CJMP_ArkUINodeHandle node);
    void (*setGridItemRowStart)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 rowStart);
    void (*resetGridItemRowStart)(CJMP_ArkUINodeHandle node);
    void (*setGridItemRowEnd)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 rowEnd);
    void (*resetGridItemRowEnd)(CJMP_ArkUINodeHandle node);
    void (*setGridItemColumnStart)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 columnStart);
    void (*resetGridItemColumnStart)(CJMP_ArkUINodeHandle node);
    void (*setGridItemColumnEnd)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 columnEnd);
    void (*resetGridItemColumnEnd)(CJMP_ArkUINodeHandle node);
};

struct ArkUIScrollModifier {
    void (*setScrollNestedScroll)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 scrollForward, CJMP_ArkUI_Int32 scrollBackward);
    void (*resetScrollNestedScroll)(CJMP_ArkUINodeHandle node);
    ArkUI_Bool (*getScrollEnableScroll)(CJMP_ArkUINodeHandle node);
    void (*setScrollEnableScroll)(CJMP_ArkUINodeHandle node, ArkUI_Bool value);
    void (*resetScrollEnableScroll)(CJMP_ArkUINodeHandle node);
    ArkUI_Float32 (*getScrollFriction)(CJMP_ArkUINodeHandle node);
    void (*setScrollFriction)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value);
    void (*resetScrollFriction)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getScrollScrollSnap)(CJMP_ArkUINodeHandle node, ArkUI_Float32 (*values)[32]);
    void (*setScrollScrollSnap)(CJMP_ArkUINodeHandle node, const ArkUI_Float32* paginationValue, CJMP_ArkUI_Int32 paginationSize,
        const CJMP_ArkUI_Int32* paginationParam, CJMP_ArkUI_Int32 paramSize);
    void (*resetScrollScrollSnap)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getScrollScrollBar)(CJMP_ArkUINodeHandle node);
    void (*setScrollScrollBar)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value);
    void (*resetScrollScrollBar)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getScrollScrollable)(CJMP_ArkUINodeHandle node);
    void (*setScrollScrollable)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 scrollDirection);
    void (*resetScrollScrollable)(CJMP_ArkUINodeHandle node);
    ArkUI_Uint32 (*getScrollScrollBarColor)(CJMP_ArkUINodeHandle node);
    void (*setScrollScrollBarColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 scrollBarColor);
    void (*resetScrollScrollBarColor)(CJMP_ArkUINodeHandle node);
    ArkUI_Float32 (*getScrollScrollBarWidth)(CJMP_ArkUINodeHandle node);
    void (*setScrollScrollBarWidth)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*resetScrollScrollBarWidth)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getScrollEdgeEffect)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 (*values)[2]);
    void (*setScrollEdgeEffect)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 edgeEffect, ArkUI_Bool alwaysEnabled);
    void (*resetScrollEdgeEffect)(CJMP_ArkUINodeHandle node);
    ArkUI_Bool (*getEnableScrollInteraction)(CJMP_ArkUINodeHandle node);
    void (*setEnableScrollInteraction)(CJMP_ArkUINodeHandle node, ArkUI_Bool enableScrollInteraction);
    void (*resetEnableScrollInteraction)(CJMP_ArkUINodeHandle node);
    void (*setScrollTo)(CJMP_ArkUINodeHandle node, const ArkUI_Float32 (*values)[8]);
    void (*setScrollEdge)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value);
    void (*resetScrollTo)(CJMP_ArkUINodeHandle node);
    void (*resetScrollEdge)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getScrollEnablePaging)(CJMP_ArkUINodeHandle node);
    void (*setScrollEnablePaging)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value);
    void (*resetScrollEnablePaging)(CJMP_ArkUINodeHandle node);
    void (*getScrollNestedScroll)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 (*values)[2]);
    void (*getScrollOffset)(CJMP_ArkUINodeHandle node, ArkUI_Float32 (*values)[2]);
    CJMP_ArkUI_Int32 (*getScrollEdge)(CJMP_ArkUINodeHandle node);
    void (*setScrollInitialOffset)(CJMP_ArkUINodeHandle node, ArkUI_Float32 xOffsetValue, CJMP_ArkUI_Int32 xOffsetUnit,
        ArkUI_Float32 yOffsetValue, CJMP_ArkUI_Int32 yOffsetUnit);
    void (*resetScrollInitialOffset)(CJMP_ArkUINodeHandle node);
    void (*setScrollFlingSpeedLimit)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value);
    void (*resetScrollFlingSpeedLimit)(CJMP_ArkUINodeHandle node);
    void (*setScrollPage)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 next, CJMP_ArkUI_Int32 animation);
    void (*setScrollBy)(CJMP_ArkUINodeHandle node, ArkUI_Float64 x, ArkUI_Float64 y);
    CJMP_ArkUINodeHandle (*getScroll)(CJMP_ArkUINodeHandle node);
    void (*setScrollBarProxy)(CJMP_ArkUINodeHandle node, CJMP_ArkUINodeHandle proxy);
    void (*setScrollToIndex)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 index, CJMP_ArkUI_Int32 smooth, CJMP_ArkUI_Int32 align);
    void (*setScrollOnScrollStart)(CJMP_ArkUINodeHandle node, void* callback);
    void (*resetScrollOnScrollStart)(CJMP_ArkUINodeHandle node);
    void (*setScrollOnScrollEnd)(CJMP_ArkUINodeHandle node, void* callback);
    void (*resetScrollOnScrollEnd)(CJMP_ArkUINodeHandle node);
    void (*setScrollOnScrollStop)(CJMP_ArkUINodeHandle node, void* callback);
    void (*resetScrollOnScrollStop)(CJMP_ArkUINodeHandle node);
    void (*setScrollOnScroll)(CJMP_ArkUINodeHandle node, void* callback);
    void (*resetScrollOnScroll)(CJMP_ArkUINodeHandle node);
    void (*setScrollOnScrollEdge)(CJMP_ArkUINodeHandle node, void* callback);
    void (*resetScrollOnScrollEdge)(CJMP_ArkUINodeHandle node);
    void (*setScrollOnDidScrollCallBack)(CJMP_ArkUINodeHandle node, void* callback);
    void (*resetScrollOnDidScroll)(CJMP_ArkUINodeHandle node);
    void (*setScrollOnWillScrollCallBack)(CJMP_ArkUINodeHandle node, void* callback);
    void (*resetScrollOnWillScrollCallBack)(CJMP_ArkUINodeHandle node);
    void (*setOnScrollFrameBeginCallBack)(CJMP_ArkUINodeHandle node, void* callback);
    void (*resetOnScrollFrameBeginCallBack)(CJMP_ArkUINodeHandle node);
};

struct ArkUIListItemModifier {
    void (*setListItemSelected)(CJMP_ArkUINodeHandle node, ArkUI_Bool selected);
    void (*resetListItemSelected)(CJMP_ArkUINodeHandle node);
    void (*setSelectable)(CJMP_ArkUINodeHandle node, ArkUI_Bool selectable);
    void (*resetSelectable)(CJMP_ArkUINodeHandle node);
    void (*setListItemSwipeAction)(CJMP_ArkUINodeHandle node, ArkUIListItemSwipeActionOptionHandle option);
    void (*resetListItemSwipeAction)(CJMP_ArkUINodeHandle node);
};

struct ArkUIScrollBarModifier {
    void (*setScrollBarDirection)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 direction);
    void (*resetScrollBarDirection)(CJMP_ArkUINodeHandle node);
    void (*setScrollBarState)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 state);
    void (*resetScrollBarState)(CJMP_ArkUINodeHandle node);
    void (*setScrollBarScroller)(CJMP_ArkUINodeHandle node, CJMP_ArkUINodeHandle controller);
};

struct ArkUIScrollerModifier {
    CJMP_ArkUINodeHandle (*getScroller)(CJMP_ArkUINodeHandle node, CJMP_ArkUINodeHandle proxy);
    CJMP_ArkUINodeHandle (*getScrollerProxy)(CJMP_ArkUINodeHandle node);
    void (*scrollToIndex)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value, ArkUI_Bool smooth, ArkUIScrollAlign align);
    void (*scrollBy)(CJMP_ArkUINodeHandle node, ArkUI_Float32* values, CJMP_ArkUI_Int32* units);
    void (*getCurrentOffset)(CJMP_ArkUINodeHandle node, ArkUI_Float32* out);
    void (*scrollTo)(CJMP_ArkUINodeHandle node, ArkUI_Float32* xOffsetArray, ArkUI_Float32* yOffsetArray,
        ArkUI_Bool animation, const struct ArkUIScrollerAnimationType* animationType);
};

struct ArkUITabsModifier {
    void (*setTabBarMode)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 tabsBarMode);
    void (*setScrollableBarModeOptions)(
        CJMP_ArkUINodeHandle node, const ArkUI_Float32 value, CJMP_ArkUI_Int32 unit, CJMP_ArkUI_Int32 layoutStyle);
    void (*setBarGridAlign)(CJMP_ArkUINodeHandle node, const ArkUI_Float32* values, CJMP_ArkUI_Int32 valuesLength,
        const CJMP_ArkUI_Int32* units, CJMP_ArkUI_Int32 unitsLength);
    void (*setDivider)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color, const ArkUI_Float32* values, const CJMP_ArkUI_Int32* units,
        CJMP_ArkUI_Int32 length);
    void (*setFadingEdge)(CJMP_ArkUINodeHandle node, ArkUI_Bool fadingEdge);
    void (*setBarBackgroundColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color);
    void (*setBarBackgroundBlurStyle)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 blurStyle);
    void (*setBarOverlap)(CJMP_ArkUINodeHandle node, ArkUI_Bool overlap);
    void (*setIsVertical)(CJMP_ArkUINodeHandle node, ArkUI_Bool isVertical);
    void (*setTabBarPosition)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 barVal);
    void (*setScrollable)(CJMP_ArkUINodeHandle node, ArkUI_Bool scrollable);
    void (*setTabBarWidth)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*setTabBarHeight)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*setBarAdaptiveHeight)(CJMP_ArkUINodeHandle node, ArkUI_Bool value);
    void (*setAnimationDuration)(CJMP_ArkUINodeHandle node, ArkUI_Float32 duration);
    void (*resetTabBarMode)(CJMP_ArkUINodeHandle node);
    void (*resetScrollableBarModeOptions)(CJMP_ArkUINodeHandle node);
    void (*resetBarGridAlign)(CJMP_ArkUINodeHandle node);
    void (*resetDivider)(CJMP_ArkUINodeHandle node);
    void (*resetFadingEdge)(CJMP_ArkUINodeHandle node);
    void (*resetBarBackgroundColor)(CJMP_ArkUINodeHandle node);
    void (*resetBarBackgroundBlurStyle)(CJMP_ArkUINodeHandle node);
    void (*resetBarOverlap)(CJMP_ArkUINodeHandle node);
    void (*resetIsVertical)(CJMP_ArkUINodeHandle node);
    void (*resetTabBarPosition)(CJMP_ArkUINodeHandle node);
    void (*resetScrollable)(CJMP_ArkUINodeHandle node);
    void (*resetTabBarWidth)(CJMP_ArkUINodeHandle node);
    void (*resetTabBarHeight)(CJMP_ArkUINodeHandle node);
    void (*resetBarAdaptiveHeight)(CJMP_ArkUINodeHandle node);
    void (*resetAnimationDuration)(CJMP_ArkUINodeHandle node);
    void (*setTabClip)(CJMP_ArkUINodeHandle node, ArkUI_Bool clipEdge);
    void (*resetTabClip)(CJMP_ArkUINodeHandle node);
    void (*setTabEdgeEffect)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 edgeEffect);
    void (*resetTabEdgeEffect)(CJMP_ArkUINodeHandle node);
    void (*setTabWidthAuto)(CJMP_ArkUINodeHandle node);
    void (*resetTabWidthAuto)(CJMP_ArkUINodeHandle node);
    void (*setTabHeightAuto)(CJMP_ArkUINodeHandle node);
    void (*resetTabHeightAuto)(CJMP_ArkUINodeHandle node);
    void (*setAnimateMode)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 mode);
    void (*resetAnimateMode)(CJMP_ArkUINodeHandle node);
};

struct ArkUIStepperItemModifier {
    void (*setNextLabel)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr rightLabel);
    void (*resetNextLabel)(CJMP_ArkUINodeHandle node);
    void (*setPrevLabel)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr rightLabel);
    void (*resetPrevLabel)(CJMP_ArkUINodeHandle node);
    void (*setStatus)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr labelStatus);
    void (*resetStatus)(CJMP_ArkUINodeHandle node);
};

struct ArkUITabContentModifier {
    void (*setTabContentBuilder)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 methodId);
    void (*setTabContentLabel)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr label);
};

struct ArkUITabsControllerModifier {
    CJMP_ArkUINodeHandle (*getTabsController)(CJMP_ArkUINodeHandle node);
};

struct ArkUIGesture;

struct ArkUIGestureEventTargetInfo {
    void* uiNode = nullptr;
};

struct CJMP_ArkUIGestureRecognizer {
    CJMP_ArkUI_Int32 type = -1;
    ArkUIGesture* gesture = nullptr;
    void* extraData = nullptr;
    void* attachNode = nullptr;
    bool capi = true;
    void* recognizer = nullptr;
    ArkUIGestureEventTargetInfo targetInfo = {};
};

struct ArkUIGestureEvent {
    CJMP_ArkUIAPIEventGestureAsyncEvent eventData;
    void* attachNode;
};

struct CJMP_ArkUIGestureInterruptInfo {
    bool isSystemGesture;
    CJMP_ArkUI_Int32 systemRecognizerType;
    CJMP_ArkUIAPIEventGestureAsyncEvent* event = nullptr;
    void* userData = nullptr;
    void* inputEvent = nullptr;
    void* gestureEvent = nullptr;
    CJMP_ArkUIGestureRecognizer** responseLinkRecognizer = nullptr;
    CJMP_ArkUI_Int32 count = 0;
};

enum ArkUIGestureRecognizerState {
    RECOGNIZER_STATE_READY = 0,
    RECOGNIZER_STATE_DETECTING = 1,
    RECOGNIZER_STATE_PENDING = 2,
    RECOGNIZER_STATE_BLOCKED = 3,
    RECOGNIZER_STATE_SUCCESSFUL = 4,
    RECOGNIZER_STATE_FAILED = 5,
};

struct ArkUIParallelInnerGestureEvent {
    CJMP_ArkUIGestureRecognizer* current = nullptr;
    CJMP_ArkUIGestureRecognizer** responseLinkRecognizer = nullptr;
    void* userData = nullptr;
    CJMP_ArkUI_Int32 count = 0;
};

struct ArkUIGestureModifier {
    ArkUIGesture* (*createTapGesture)(CJMP_ArkUI_Int32 count, CJMP_ArkUI_Int32 fingers, void* userData);
    ArkUIGesture* (*createTapGestureWithDistanceThreshold)(
        CJMP_ArkUI_Int32 count, CJMP_ArkUI_Int32 fingers, ArkUI_Float64 distanceThreshold, void* userData);
    ArkUIGesture* (*createLongPressGesture)(CJMP_ArkUI_Int32 fingers, bool repeat, CJMP_ArkUI_Int32 duration, void* userData);
    ArkUIGesture* (*createPanGesture)(
        CJMP_ArkUI_Int32 fingers, CJMP_ArkUI_Int32 direction, ArkUI_Float64 distance, void* userData);
    ArkUIGesture* (*createPinchGesture)(CJMP_ArkUI_Int32 fingers, ArkUI_Float64 distance, void* userData);
    ArkUIGesture* (*createRotationGesture)(CJMP_ArkUI_Int32 fingers, ArkUI_Float64 angle, void* userData);
    ArkUIGesture* (*createSwipeGesture)(
        CJMP_ArkUI_Int32 fingers, CJMP_ArkUI_Int32 directions, ArkUI_Float64 speed, void* userData);
    ArkUIGesture* (*createSwipeGestureByModifier)(CJMP_ArkUI_Int32 fingers, CJMP_ArkUI_Int32 direction, ArkUI_Float64 speed);
    ArkUIGesture* (*createGestureGroup)(CJMP_ArkUI_Int32 mode);
    void (*addGestureToGestureGroup)(ArkUIGesture* group, ArkUIGesture* child);
    void (*removeGestureFromGestureGroup)(ArkUIGesture* group, ArkUIGesture* child);
    void (*dispose)(ArkUIGesture* recognizer);
    // gesture event will received in common async event queue.
    void (*registerGestureEvent)(ArkUIGesture* gesture, ArkUI_Uint32 actionTypeMask, void* extraParam);
    void (*addGestureToNode)(CJMP_ArkUINodeHandle node, ArkUIGesture* gesture, CJMP_ArkUI_Int32 priorityNum, CJMP_ArkUI_Int32 mask);
    void (*removeGestureFromNode)(CJMP_ArkUINodeHandle node, ArkUIGesture* recognizer);
    void (*removeGestureFromNodeByTag)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr gestureTag);
    void (*clearGestures)(CJMP_ArkUINodeHandle node);
    void (*setGestureInterrupterToNode)(
        CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 (*interrupter)(CJMP_ArkUIGestureInterruptInfo* interrupterInfo));
    CJMP_ArkUI_Int32 (*setInnerGestureParallelTo)(CJMP_ArkUINodeHandle node, void* userData,
        CJMP_ArkUIGestureRecognizer* (*parallelInnerGesture)(ArkUIParallelInnerGestureEvent* event));
    CJMP_ArkUI_Int32 (*setGestureRecognizerEnabled)(CJMP_ArkUIGestureRecognizer* recognizer, bool enabled);
    ArkUI_Bool (*getGestureRecognizerEnabled)(CJMP_ArkUIGestureRecognizer* recognizer);
    CJMP_ArkUI_Int32 (*getGestureRecognizerState)(CJMP_ArkUIGestureRecognizer* recognizer, ArkUIGestureRecognizerState* state);
    CJMP_ArkUI_Int32 (*gestureEventTargetInfoIsScrollBegin)(ArkUIGestureEventTargetInfo* info, bool* ret);
    CJMP_ArkUI_Int32 (*gestureEventTargetInfoIsScrollEnd)(ArkUIGestureEventTargetInfo* info, bool* ret);
    CJMP_ArkUI_Int32 (*getPanGestureDirectionMask)(CJMP_ArkUIGestureRecognizer* recognizer, ArkUIGestureDirection* direction);
    ArkUI_Bool (*isBuiltInGesture)(CJMP_ArkUIGestureRecognizer* recognizer);
    CJMP_ArkUI_Int32 (*getGestureTag)(
        CJMP_ArkUIGestureRecognizer* recognizer, char* buffer, CJMP_ArkUI_Int32 bufferSize, CJMP_ArkUI_Int32* result);
    CJMP_ArkUI_Int32 (*getGestureBindNodeId)(
        CJMP_ArkUIGestureRecognizer* recognizer, char* nodeId, CJMP_ArkUI_Int32 size, CJMP_ArkUI_Int32* result);
    ArkUI_Bool (*isGestureRecognizerValid)(CJMP_ArkUIGestureRecognizer* recognizer);
    CJMP_ArkUI_Int32 (*setArkUIGestureRecognizerDisposeNotify)(CJMP_ArkUIGestureRecognizer* recognizer, void* userData,
        void (*callback)(CJMP_ArkUIGestureRecognizer* recognizer, void* userData));
    void (*addGestureToGestureGroupWithRefCountDecrease)(ArkUIGesture* group, ArkUIGesture* child);
    void (*addGestureToNodeWithRefCountDecrease)(
        CJMP_ArkUINodeHandle node, ArkUIGesture* gesture, CJMP_ArkUI_Int32 priorityNum, CJMP_ArkUI_Int32 mask);
};

struct ArkUISliderModifier {
    void (*setShowTips)(CJMP_ArkUINodeHandle node, ArkUI_Bool isShow, ArkUI_CharPtr value);
    void (*resetShowTips)(CJMP_ArkUINodeHandle node);
    void (*setSliderStepSize)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*resetSliderStepSize)(CJMP_ArkUINodeHandle node);
    void (*setBlockSize)(CJMP_ArkUINodeHandle node, ArkUI_Float32 widthVal, CJMP_ArkUI_Int32 widthUnit, ArkUI_Float32 heightVal,
        CJMP_ArkUI_Int32 heightUnit);
    void (*resetBlockSize)(CJMP_ArkUINodeHandle node);
    void (*setTrackBorderRadius)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*resetTrackBorderRadius)(CJMP_ArkUINodeHandle node);
    void (*setStepColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color);
    void (*resetStepColor)(CJMP_ArkUINodeHandle node);
    void (*setBlockBorderColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color);
    void (*resetBlockBorderColor)(CJMP_ArkUINodeHandle node);
    void (*setBlockBorderWidth)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*resetBlockBorderWidth)(CJMP_ArkUINodeHandle node);
    void (*setBlockColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color);
    void (*resetBlockColor)(CJMP_ArkUINodeHandle node);
    void (*setTrackBackgroundColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color);
    void (*resetTrackBackgroundColor)(CJMP_ArkUINodeHandle node);
    void (*setSelectColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color);
    void (*resetSelectColor)(CJMP_ArkUINodeHandle node);
    void (*setShowSteps)(CJMP_ArkUINodeHandle node, ArkUI_Bool showSteps);
    void (*resetShowSteps)(CJMP_ArkUINodeHandle node);
    void (*setThickness)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*resetThickness)(CJMP_ArkUINodeHandle node);
    void (*setSliderValue)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value);
    void (*setMinLabel)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value);
    void (*setMaxLabel)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value);
    void (*setDirection)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value);
    void (*setStep)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value);
    void (*setReverse)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value);
    void (*setSliderStyle)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value);
    void (*resetSliderValue)(CJMP_ArkUINodeHandle node);
    void (*resetMinLabel)(CJMP_ArkUINodeHandle node);
    void (*resetMaxLabel)(CJMP_ArkUINodeHandle node);
    void (*resetDirection)(CJMP_ArkUINodeHandle node);
    void (*resetStep)(CJMP_ArkUINodeHandle node);
    void (*resetReverse)(CJMP_ArkUINodeHandle node);
    void (*resetSliderStyle)(CJMP_ArkUINodeHandle node);
    void (*setSliderBlockImage)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr src, ArkUI_CharPtr bundle, ArkUI_CharPtr module);
    void (*resetSliderBlockImage)(CJMP_ArkUINodeHandle node);
    void (*setSliderBlockPath)(
        CJMP_ArkUINodeHandle node, ArkUI_CharPtr type, const ArkUI_Float32 (*attribute)[2], ArkUI_CharPtr commands);
    void (*setSliderBlockShape)(
        CJMP_ArkUINodeHandle node, ArkUI_CharPtr type, const ArkUI_Float32* attribute, CJMP_ArkUI_Int32 length);
    void (*resetSliderBlockShape)(CJMP_ArkUINodeHandle node);
    void (*setSliderBlockType)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value);
    void (*resetSliderBlockType)(CJMP_ArkUINodeHandle node);
    void (*setSliderValidSlideRange)(CJMP_ArkUINodeHandle node, ArkUI_Float32 from, ArkUI_Float32 to);
    void (*resetSliderValidSlideRange)(CJMP_ArkUINodeHandle node);
    void (*setSelectedBorderRadius)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*resetSelectedBorderRadius)(CJMP_ArkUINodeHandle node);
    void (*setInteractionMode)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value);
    void (*resetInteractionMode)(CJMP_ArkUINodeHandle node);
    void (*setMinResponsiveDistance)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value);
    void (*resetMinResponsiveDistance)(CJMP_ArkUINodeHandle node);

    ArkUI_Uint32 (*getBlockColor)(CJMP_ArkUINodeHandle node);
    ArkUI_Uint32 (*getTrackBackgroundColor)(CJMP_ArkUINodeHandle node);
    ArkUI_Uint32 (*getSelectColor)(CJMP_ArkUINodeHandle node);
    ArkUI_Bool (*getShowSteps)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getBlockType)(CJMP_ArkUINodeHandle node);
    ArkUI_Float32 (*getSliderValue)(CJMP_ArkUINodeHandle node);
    ArkUI_Float32 (*getMinLabel)(CJMP_ArkUINodeHandle node);
    ArkUI_Float32 (*getMaxLabel)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getDirection)(CJMP_ArkUINodeHandle node);
    ArkUI_Float32 (*getStep)(CJMP_ArkUINodeHandle node);
    ArkUI_Bool (*getReverse)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getSliderStyle)(CJMP_ArkUINodeHandle node);
    ArkUI_CharPtr (*getBlockImageValue)(CJMP_ArkUINodeHandle node);
    ArkUI_CharPtr (*getSliderBlockShape)(CJMP_ArkUINodeHandle node, ArkUI_Float32 (*value)[5]);
    ArkUI_Float32 (*getThickness)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 unit);
    ArkUISliderValidSlideRange (*getSliderValidSlideRange)(CJMP_ArkUINodeHandle node);
};

struct ArkUIProgressModifier {
    void (*setProgressValue)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value);
    void (*resetProgressValue)(CJMP_ArkUINodeHandle node);
    void (*setProgressGradientColor)(
        CJMP_ArkUINodeHandle node, const struct ArkUIGradientType* gradient, CJMP_ArkUI_Int32 length);
    void (*setProgressColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color);
    void (*resetProgressColor)(CJMP_ArkUINodeHandle node);
    void (*setProgressStyle)(CJMP_ArkUINodeHandle node, ArkUIProgressStyle* value);
    void (*resetProgressStyle)(CJMP_ArkUINodeHandle node);
    void (*setProgressBackgroundColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color);
    void (*resetProgressBackgroundColor)(CJMP_ArkUINodeHandle node);
    void (*setProgressTotal)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value);
    void (*setProgressType)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 type);
    void (*resetProgressType)(CJMP_ArkUINodeHandle node);

    ArkUI_Float32 (*getProgressValue)(CJMP_ArkUINodeHandle node);
    ArkUI_Float32 (*getProgressTotal)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getProgressType)(CJMP_ArkUINodeHandle node);
    ArkUI_Uint32 (*getProgressColor)(CJMP_ArkUINodeHandle node);
    void (*setProgressInitialize)(
        CJMP_ArkUINodeHandle node, ArkUI_Float32 value, ArkUI_Float32 total, CJMP_ArkUI_Int32 progressStyle);
    void (*resetProgressInitialize)(CJMP_ArkUINodeHandle node);
};

struct ArkUIPluginModifier {
    void (*setPluginWidth)(CJMP_ArkUINodeHandle node, ArkUI_Float32 widthVal, CJMP_ArkUI_Int32 widthUnit);
    void (*setPluginHeight)(CJMP_ArkUINodeHandle node, ArkUI_Float32 heightVal, CJMP_ArkUI_Int32 heightUnit);
    void (*setPluginSize)(CJMP_ArkUINodeHandle node, ArkUI_Float32 widthVal, ArkUI_Float32 heightVal, CJMP_ArkUI_Int32 widthUnit,
        CJMP_ArkUI_Int32 heightUnit);
    void (*resetPluginWidth)(CJMP_ArkUINodeHandle node);
    void (*resetPluginHeight)(CJMP_ArkUINodeHandle node);
    void (*resetPluginSize)(CJMP_ArkUINodeHandle node);
};

struct ArkUINavDestinationModifier {
    void (*setHideTitleBar)(CJMP_ArkUINodeHandle node, ArkUI_Bool hideTitle);
    void (*resetHideTitleBar)(CJMP_ArkUINodeHandle node);
    void (*setNavDestinationMode)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value);
    void (*resetNavDestinationMode)(CJMP_ArkUINodeHandle node);
    void (*setIgnoreLayoutSafeArea)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr typeStr, ArkUI_CharPtr edgesStr);
    void (*resetIgnoreLayoutSafeArea)(CJMP_ArkUINodeHandle node);
};

struct ArkUITextAreaModifier {
    void (*setTextAreaStyle)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 style);
    void (*resetTextAreaStyle)(CJMP_ArkUINodeHandle node);
    void (*setTextAreaSelectionMenuHidden)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 contextMenuHidden);
    void (*resetTextAreaSelectionMenuHidden)(CJMP_ArkUINodeHandle node);
    void (*setTextAreaMaxLines)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 maxLine);
    void (*resetTextAreaMaxLines)(CJMP_ArkUINodeHandle node);
    void (*setTextAreaCopyOption)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 copyOptions);
    void (*resetTextAreaCopyOption)(CJMP_ArkUINodeHandle node);
    void (*setTextAreaPlaceholderColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color);
    void (*resetTextAreaPlaceholderColor)(CJMP_ArkUINodeHandle node);
    void (*setTextAreaTextAlign)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value);
    void (*resetTextAreaTextAlign)(CJMP_ArkUINodeHandle node);
    void (*setTextAreaPlaceholderFont)(CJMP_ArkUINodeHandle node, const struct ArkUIResourceLength* size,
        ArkUI_CharPtr weight, ArkUI_CharPtr family, CJMP_ArkUI_Int32 style);
    void (*resetTextAreaPlaceholderFont)(CJMP_ArkUINodeHandle node);
    void (*setTextAreaBarState)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 barStateValue);
    void (*resetTextAreaBarState)(CJMP_ArkUINodeHandle node);
    void (*setTextAreaEnableKeyboardOnFocus)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 keyboardOnFocusValue);
    void (*resetTextAreaEnableKeyboardOnFocus)(CJMP_ArkUINodeHandle node);
    void (*setTextAreaFontFamily)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr fontFamily);
    void (*resetTextAreaFontFamily)(CJMP_ArkUINodeHandle node);
    void (*setTextAreaShowCounter)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 value);
    void (*resetTextAreaShowCounter)(CJMP_ArkUINodeHandle node);
    void (*setTextAreaCaretColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color);
    void (*resetTextAreaCaretColor)(CJMP_ArkUINodeHandle node);
    void (*setTextAreaMaxLength)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value);
    void (*resetTextAreaMaxLength)(CJMP_ArkUINodeHandle node);
    void (*setTextAreaFontColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color);
    void (*resetTextAreaFontColor)(CJMP_ArkUINodeHandle node);
    void (*setTextAreaFontStyle)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 value);
    void (*resetTextAreaFontStyle)(CJMP_ArkUINodeHandle node);
    void (*setTextAreaFontWeight)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 fontWeight);
    void (*resetTextAreaFontWeight)(CJMP_ArkUINodeHandle node);
    void (*setTextAreaFontSize)(CJMP_ArkUINodeHandle node, const struct ArkUIResourceLength* size);
    void (*resetTextAreaFontSize)(CJMP_ArkUINodeHandle node);
    void (*setCounterType)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value);
    void (*setTextAreaPlaceholderString)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr value);
    void (*setTextAreaTextString)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr value);
    void (*stopTextAreaTextEditing)(CJMP_ArkUINodeHandle node);
    void (*setTextAreaFontWeightStr)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr fontWeight);
    void (*setTextAreaPlaceholderFontEnum)(CJMP_ArkUINodeHandle node, const struct ArkUIResourceLength* size,
        CJMP_ArkUI_Int32 weight, ArkUI_CharPtr family, CJMP_ArkUI_Int32 style);
    ArkUI_CharPtr (*getTextAreaPlaceholder)(CJMP_ArkUINodeHandle node);
    ArkUI_CharPtr (*getTextAreaText)(CJMP_ArkUINodeHandle node);
    ArkUI_Uint32 (*getTextAreaCaretColor)(CJMP_ArkUINodeHandle node);
    ArkUI_Uint32 (*getTextAreaMaxLength)(CJMP_ArkUINodeHandle node);
    ArkUI_Uint32 (*getTextAreaPlaceholderColor)(CJMP_ArkUINodeHandle node);
    void (*getTextAreaPlaceholderFont)(CJMP_ArkUINodeHandle node, ArkUITextFont* font);
    ArkUI_Bool (*getTextAreaEditing)(CJMP_ArkUINodeHandle node);
    void (*setTextAreaBackgroundColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color);
    void (*resetTextAreaBackgroundColor)(CJMP_ArkUINodeHandle node);
    void (*setTextAreaType)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 type);
    void (*resetTextAreaType)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getTextAreaType)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getTextAreaTextAlign)(CJMP_ArkUINodeHandle node);
    void (*setTextAreaShowCounterOptions)(
        CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 open, CJMP_ArkUI_Int32 thresholdPercentage, CJMP_ArkUI_Int32 highlightBorder);
    void (*resetTextAreaShowCounterOptions)(CJMP_ArkUINodeHandle node);
    void (*getTextAreaShowCounterOptions)(CJMP_ArkUINodeHandle node, ArkUIShowCountOptions* options);
    void (*setTextAreaDecoration)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 decoration, ArkUI_Uint32 color, CJMP_ArkUI_Int32 style);
    void (*resetTextAreaDecoration)(CJMP_ArkUINodeHandle node);
    void (*setTextAreaLetterSpacing)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*resetTextAreaLetterSpacing)(CJMP_ArkUINodeHandle node);
    void (*setTextAreaLineHeight)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*resetTextAreaLineHeight)(CJMP_ArkUINodeHandle node);
    void (*setTextAreaFontFeature)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr value);
    void (*resetTextAreaFontFeature)(CJMP_ArkUINodeHandle node);
    void (*setTextAreaWordBreak)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 wordBreak);
    void (*resetTextAreaWordBreak)(CJMP_ArkUINodeHandle node);
    void (*setTextAreaAdaptMinFontSize)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*resetTextAreaAdaptMinFontSize)(CJMP_ArkUINodeHandle node);
    void (*setTextAreaAdaptMaxFontSize)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*resetTextAreaAdaptMaxFontSize)(CJMP_ArkUINodeHandle node);
    void (*setTextAreaHeightAdaptivePolicy)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value);
    void (*resetTextAreaHeightAdaptivePolicy)(CJMP_ArkUINodeHandle node);
    void (*setTextAreaSelectedBackgroundColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color);
    void (*resetTextAreaSelectedBackgroundColor)(CJMP_ArkUINodeHandle node);
    void (*setTextAreaCaretStyle)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit, ArkUI_Uint32 caretColor);
    void (*resetTextAreaCaretStyle)(CJMP_ArkUINodeHandle node);
    void (*setTextAreaTextOverflow)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value);
    void (*resetTextAreaTextOverflow)(CJMP_ArkUINodeHandle node);
    void (*setTextAreaTextIndent)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*resetTextAreaTextIndent)(CJMP_ArkUINodeHandle node);
    void (*setTextAreaLineSpacing)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*resetTextAreaLineSpacing)(CJMP_ArkUINodeHandle node);
    ArkUI_Bool (*getTextAreaSelectionMenuHidden)(CJMP_ArkUINodeHandle node);
    ArkUI_Float32 (*getTextAreaAdaptMinFontSize)(CJMP_ArkUINodeHandle node);
    ArkUI_Float32 (*getTextAreaAdaptMaxFontSize)(CJMP_ArkUINodeHandle node);
    ArkUI_Float32 (*getTextAreaLineHeight)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getTextAreaMaxLines)(CJMP_ArkUINodeHandle node);
    void (*setTextAreaPadding)(CJMP_ArkUINodeHandle node, const struct ArkUISizeType* top, const struct ArkUISizeType* right,
        const struct ArkUISizeType* bottom, const struct ArkUISizeType* left);
    void (*resetTextAreaPadding)(CJMP_ArkUINodeHandle node);
    ArkUI_CharPtr (*getTextAreaFontFeature)(CJMP_ArkUINodeHandle node);
    void (*setTextAreaOnChange)(CJMP_ArkUINodeHandle node, void* callback);
    void (*resetTextAreaOnChange)(CJMP_ArkUINodeHandle node);
    void (*setTextAreaEnterKeyType)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value);
    void (*resetTextAreaEnterKeyType)(CJMP_ArkUINodeHandle node);
    void (*setTextAreaInputFilter)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr value, void* callback);
    void (*resetTextAreaInputFilter)(CJMP_ArkUINodeHandle node);
    void (*setTextAreaOnTextSelectionChange)(CJMP_ArkUINodeHandle node, void* callback);
    void (*resetTextAreaOnTextSelectionChange)(CJMP_ArkUINodeHandle node);
    void (*setTextAreaOnContentScroll)(CJMP_ArkUINodeHandle node, void* callback);
    void (*resetTextAreaOnContentScroll)(CJMP_ArkUINodeHandle node);
    void (*setTextAreaOnEditChange)(CJMP_ArkUINodeHandle node, void* callback);
    void (*resetTextAreaOnEditChange)(CJMP_ArkUINodeHandle node);
    void (*setTextAreaOnCopy)(CJMP_ArkUINodeHandle node, void* callback);
    void (*resetTextAreaOnCopy)(CJMP_ArkUINodeHandle node);
    void (*setTextAreaOnCut)(CJMP_ArkUINodeHandle node, void* callback);
    void (*resetTextAreaOnCut)(CJMP_ArkUINodeHandle node);
    void (*setTextAreaOnPaste)(CJMP_ArkUINodeHandle node, void* callback);
    void (*resetTextAreaOnPaste)(CJMP_ArkUINodeHandle node);
    void (*setTextAreaLineBreakStrategy)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 lineBreakStrategy);
    void (*resetTextAreaLineBreakStrategy)(CJMP_ArkUINodeHandle node);
    void (*setTextAreaOnSubmitWithEvent)(CJMP_ArkUINodeHandle node, void* callback);
    void (*resetTextAreaOnSubmitWithEvent)(CJMP_ArkUINodeHandle node);
    void (*setTextAreaContentType)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 contentType);
    void (*resetTextAreaContentType)(CJMP_ArkUINodeHandle node);
    void (*setTextAreaEnableAutoFill)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 enableAutoFill);
    void (*resetTextAreaEnableAutoFill)(CJMP_ArkUINodeHandle node);
    void (*setTextAreaBorder)(CJMP_ArkUINodeHandle node, const ArkUI_Float32* values, CJMP_ArkUI_Int32 valuesSize,
        const ArkUI_Uint32* colorAndStyle, CJMP_ArkUI_Int32 colorAndStyleSize);
    void (*resetTextAreaBorder)(CJMP_ArkUINodeHandle node);
    void (*setTextAreaBorderWidth)(
        CJMP_ArkUINodeHandle node, const ArkUI_Float32* values, const CJMP_ArkUI_Int32* units, CJMP_ArkUI_Int32 length);
    void (*resetTextAreaBorderWidth)(CJMP_ArkUINodeHandle node);
    void (*setTextAreaBorderColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 topColorInt, ArkUI_Uint32 rightColorInt,
        ArkUI_Uint32 bottomColorInt, ArkUI_Uint32 leftColorInt);
    void (*resetTextAreaBorderColor)(CJMP_ArkUINodeHandle node);
    void (*setTextAreaBorderStyle)(CJMP_ArkUINodeHandle node, const CJMP_ArkUI_Int32* styles, CJMP_ArkUI_Int32 length);
    void (*resetTextAreaBorderStyle)(CJMP_ArkUINodeHandle node);
    void (*setTextAreaBorderRadius)(
        CJMP_ArkUINodeHandle node, const ArkUI_Float32* values, const CJMP_ArkUI_Int32* units, CJMP_ArkUI_Int32 length);
    void (*resetTextAreaBorderRadius)(CJMP_ArkUINodeHandle node);
    void (*setTextAreaMargin)(CJMP_ArkUINodeHandle node, const struct ArkUISizeType* top, const struct ArkUISizeType* right,
        const struct ArkUISizeType* bottom, const struct ArkUISizeType* left);
    void (*resetTextAreaMargin)(CJMP_ArkUINodeHandle node);
    void (*getTextAreaMargin)(CJMP_ArkUINodeHandle node, ArkUI_Float32 (*values)[4], CJMP_ArkUI_Int32 length, CJMP_ArkUI_Int32 unit);
    void (*setTextAreaCaret)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*setTextAreaOnWillInsert)(CJMP_ArkUINodeHandle node, ArkUI_Int64 callback);
    void (*resetTextAreaOnWillInsert)(CJMP_ArkUINodeHandle node);
    void (*setTextAreaOnDidInsert)(CJMP_ArkUINodeHandle node, ArkUI_Int64 callback);
    void (*resetTextAreaOnDidInsert)(CJMP_ArkUINodeHandle node);
    void (*setTextAreaOnWillDelete)(CJMP_ArkUINodeHandle node, ArkUI_Int64 callback);
    void (*resetTextAreaOnWillDelete)(CJMP_ArkUINodeHandle node);
    void (*setTextAreaOnDidDelete)(CJMP_ArkUINodeHandle node, ArkUI_Int64 callback);
    void (*resetTextAreaOnDidDelete)(CJMP_ArkUINodeHandle node);
    void (*setTextAreaEnablePreviewText)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 value);
    void (*resetTextAreaEnablePreviewText)(CJMP_ArkUINodeHandle node);
    void (*getTextAreaPadding)(CJMP_ArkUINodeHandle node, ArkUI_Float32 (*values)[4], CJMP_ArkUI_Int32 length, CJMP_ArkUI_Int32 unit);
    void (*setTextAreaSelectionMenuOptions)(
        CJMP_ArkUINodeHandle node, void* onCreateMenuCallback, void* onMenuItemClickCallback);
    void (*resetTextAreaSelectionMenuOptions)(CJMP_ArkUINodeHandle node);
};

struct ArkUITextInputModifier {
    void (*setTextInputCaretColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color);
    void (*resetTextInputCaretColor)(CJMP_ArkUINodeHandle node);
    void (*setTextInputType)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value);
    void (*resetTextInputType)(CJMP_ArkUINodeHandle node);
    void (*setTextInputMaxLines)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value);
    void (*resetTextInputMaxLines)(CJMP_ArkUINodeHandle node);
    void (*setTextInputPlaceholderColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color);
    void (*resetTextInputPlaceholderColor)(CJMP_ArkUINodeHandle node);
    void (*setTextInputCaretPosition)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 caretPosition);
    void (*resetTextInputCaretPosition)(CJMP_ArkUINodeHandle node);
    void (*setTextInputCopyOption)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 copyOption);
    void (*resetTextInputCopyOption)(CJMP_ArkUINodeHandle node);
    void (*setTextInputShowPasswordIcon)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 showPasswordIcon);
    void (*resetTextInputShowPasswordIcon)(CJMP_ArkUINodeHandle node);
    void (*setTextInputPasswordIcon)(CJMP_ArkUINodeHandle node, const struct ArkUIPasswordIconType* passwordIcon);
    void (*resetTextInputPasswordIcon)(CJMP_ArkUINodeHandle node);
    void (*setTextInputTextAlign)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 textAlign);
    void (*resetTextInputTextAlign)(CJMP_ArkUINodeHandle node);
    void (*setTextInputStyle)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 style);
    void (*resetTextInputStyle)(CJMP_ArkUINodeHandle node);
    void (*setTextInputSelectionMenuHidden)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 menuHiddenValue);
    void (*resetTextInputSelectionMenuHidden)(CJMP_ArkUINodeHandle node);
    void (*setTextInputShowUnderline)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 showUnderLine);
    void (*resetTextInputShowUnderline)(CJMP_ArkUINodeHandle node);
    void (*setTextInputCaretStyle)(
        CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit, ArkUI_Uint32 caretColor);
    void (*resetTextInputCaretStyle)(CJMP_ArkUINodeHandle node);
    void (*setTextInputEnableKeyboardOnFocus)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 value);
    void (*resetTextInputEnableKeyboardOnFocus)(CJMP_ArkUINodeHandle node);
    void (*setTextInputBarState)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value);
    void (*resetTextInputBarState)(CJMP_ArkUINodeHandle node);
    void (*setTextInputEnterKeyType)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value);
    void (*resetTextInputEnterKeyType)(CJMP_ArkUINodeHandle node);
    void (*setTextInputFontWeight)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 fontWeight);
    void (*resetTextInputFontWeight)(CJMP_ArkUINodeHandle node);
    void (*setTextInputFontSize)(CJMP_ArkUINodeHandle node, const struct ArkUILengthType* value);
    void (*resetTextInputFontSize)(CJMP_ArkUINodeHandle node);
    void (*setTextInputMaxLength)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 value);
    void (*resetTextInputMaxLength)(CJMP_ArkUINodeHandle node);
    void (*setTextInputSelectedBackgroundColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color);
    void (*resetTextInputSelectedBackgroundColor)(CJMP_ArkUINodeHandle node);
    void (*setTextInputShowError)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr error, ArkUI_Uint32 visible);
    void (*resetTextInputShowError)(CJMP_ArkUINodeHandle node);
    void (*setTextInputPlaceholderFont)(CJMP_ArkUINodeHandle node, const struct ArkUIPlaceholderFontType* placeholderFont);
    void (*resetTextInputPlaceholderFont)(CJMP_ArkUINodeHandle node);
    void (*setTextInputFontColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color);
    void (*resetTextInputFontColor)(CJMP_ArkUINodeHandle node);
    void (*setTextInputFontStyle)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 value);
    void (*resetTextInputFontStyle)(CJMP_ArkUINodeHandle node);
    void (*setTextInputFontFamily)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr* fontFamilies, ArkUI_Uint32 length);
    void (*resetTextInputFontFamily)(CJMP_ArkUINodeHandle node);
    void (*setTextInputPlaceholderString)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr value);
    void (*setTextInputTextString)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr value);
    void (*setTextInputFontWeightStr)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr fontWeight);
    void (*stopTextInputTextEditing)(CJMP_ArkUINodeHandle node);
    void (*setTextInputCancelButton)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 style, const struct ArkUISizeType* size,
        ArkUI_Uint32 color, ArkUI_CharPtr src);
    void (*resetTextInputCancelButton)(CJMP_ArkUINodeHandle node);
    ArkUI_CharPtr (*getTextInputPlaceholder)(CJMP_ArkUINodeHandle node);
    ArkUI_CharPtr (*getTextInputText)(CJMP_ArkUINodeHandle node);
    ArkUI_Uint32 (*getTextInputCaretColor)(CJMP_ArkUINodeHandle node);
    ArkUI_Float32 (*getTextInputCaretStyle)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 unit);
    ArkUI_Bool (*getTextInputShowUnderline)(CJMP_ArkUINodeHandle node);
    ArkUI_Uint32 (*getTextInputMaxLength)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getTextInputEnterKeyType)(CJMP_ArkUINodeHandle node);
    ArkUI_Uint32 (*getTextInputPlaceholderColor)(CJMP_ArkUINodeHandle node);
    void (*getTextInputPlaceholderFont)(CJMP_ArkUINodeHandle node, ArkUITextFont* font);
    ArkUI_Bool (*getTextInputRequestKeyboardOnFocus)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getTextInputType)(CJMP_ArkUINodeHandle node);
    ArkUI_Uint32 (*getTextInputSelectedBackgroundColor)(CJMP_ArkUINodeHandle node);
    ArkUI_Bool (*getTextInputShowPasswordIcon)(CJMP_ArkUINodeHandle node);
    ArkUI_Bool (*getTextInputEditing)(CJMP_ArkUINodeHandle node);
    ArkUI_Bool (*getTextInputShowCancelButton)(CJMP_ArkUINodeHandle node);
    ArkUI_Float32 (*getTextInputCancelIconSize)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 unit);
    ArkUI_CharPtr (*getTextInputTextCancelIconSrc)(CJMP_ArkUINodeHandle node);
    ArkUI_Uint32 (*getTextInputTextCancelIconColor)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getTextInputTextAlign)(CJMP_ArkUINodeHandle node);
    ArkUI_Uint32 (*getTextInputFontColor)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getTextInputFontStyle)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getTextInputFontWeight)(CJMP_ArkUINodeHandle node);
    ArkUI_Float32 (*getTextInputFontSize)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 unit);
    CJMP_ArkUI_Int32 (*getTextInputCancelButtonStyle)(CJMP_ArkUINodeHandle node);
    void (*setTextInputBackgroundColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color);
    void (*resetTextInputBackgroundColor)(CJMP_ArkUINodeHandle node);
    void (*setTextInputTextSelection)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 start, CJMP_ArkUI_Int32 end);
    CJMP_ArkUI_Int32 (*getTextInputTextSelectionIndex)(CJMP_ArkUINodeHandle node, ArkUI_Bool isEnd);
    void (*setTextInputPasswordRules)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr passwordRules);
    void (*resetTextInputPasswordRules)(CJMP_ArkUINodeHandle node);
    void (*setTextInputEnableAutoFill)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 enableAutoFill);
    void (*resetTextInputEnableAutoFill)(CJMP_ArkUINodeHandle node);
    void (*setTextInputPadding)(CJMP_ArkUINodeHandle node, const struct ArkUISizeType* top,
        const struct ArkUISizeType* right, const struct ArkUISizeType* bottom, const struct ArkUISizeType* left);
    void (*resetTextInputPadding)(CJMP_ArkUINodeHandle node);
    void (*setTextInputFontFeature)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr value);
    void (*resetTextInputFontFeature)(CJMP_ArkUINodeHandle node);
    void (*setTextInputDecoration)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 decoration, ArkUI_Uint32 color, CJMP_ArkUI_Int32 style);
    void (*resetTextInputDecoration)(CJMP_ArkUINodeHandle node);
    void (*setTextInputLetterSpacing)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*resetTextInputLetterSpacing)(CJMP_ArkUINodeHandle node);
    void (*setTextInputLineHeight)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*resetTextInputLineHeight)(CJMP_ArkUINodeHandle node);
    void (*setTextInputNormalUnderlineColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 typingColor);
    void (*setTextInputUserUnderlineColor)(
        CJMP_ArkUINodeHandle node, const ArkUI_Uint32* values, const ArkUI_Bool* hasValues, CJMP_ArkUI_Int32 length);
    void (*resetTextInputUserUnderlineColor)(CJMP_ArkUINodeHandle node);
    void (*setTextInputWordBreak)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 wordBreak);
    void (*resetTextInputWordBreak)(CJMP_ArkUINodeHandle node);
    void (*setTextInputPlaceholderFontEnum)(CJMP_ArkUINodeHandle node, const struct ArkUIResourceLength* size,
        CJMP_ArkUI_Int32 weight, ArkUI_CharPtr family, CJMP_ArkUI_Int32 style);
    void (*setTextInputAdaptMinFontSize)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*resetTextInputAdaptMinFontSize)(CJMP_ArkUINodeHandle node);
    void (*setTextInputAdaptMaxFontSize)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*resetTextInputAdaptMaxFontSize)(CJMP_ArkUINodeHandle node);
    void (*setTextInputHeightAdaptivePolicy)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value);
    void (*resetTextInputHeightAdaptivePolicy)(CJMP_ArkUINodeHandle node);
    void (*setTextInputTextOverflow)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value);
    void (*resetTextInputTextOverflow)(CJMP_ArkUINodeHandle node);
    void (*setTextInputTextIndent)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*resetTextInputTextIndent)(CJMP_ArkUINodeHandle node);
    ArkUI_Bool (*getTextInputSelectionMenuHidden)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getTextInputWordBreak)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getTextInputEnableAutoFill)(CJMP_ArkUINodeHandle node);
    void (*setTextInputContentType)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 contentType);
    void (*resetTextInputContentType)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getTextInputContentType)(CJMP_ArkUINodeHandle node);
    void (*getTextInputUserUnderlineColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 (*values)[4]);
    ArkUI_CharPtr (*getTextInputPasswordRules)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getTextInputSelectAll)(CJMP_ArkUINodeHandle node);
    void (*setTextInputInputFilter)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr inputFilter);
    ArkUI_CharPtr (*getTextInputInputFilter)(CJMP_ArkUINodeHandle node);
    void (*resetTextInputInputFilter)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getTextInputCaretIndex)(CJMP_ArkUINodeHandle node);
    void (*getTextInputCaretOffset)(CJMP_ArkUINodeHandle node, ArkUI_Float32 (*values)[2]);
    CJMP_ArkUI_Int32 (*getTextInputStyle)(CJMP_ArkUINodeHandle node);
    void (*getTextInputContentRect)(CJMP_ArkUINodeHandle node, ArkUI_Float32 (*values)[4]);
    CJMP_ArkUI_Int32 (*getTextInputContentLinesNum)(CJMP_ArkUINodeHandle node);
    void (*setBlurOnSubmit)(CJMP_ArkUINodeHandle node, ArkUI_Bool blurOnSubmit);
    ArkUI_Bool (*getBlurOnSubmit)(CJMP_ArkUINodeHandle node);
    ArkUI_Float32 (*getTextInputAdaptMinFontSize)(CJMP_ArkUINodeHandle node);
    ArkUI_Float32 (*getTextInputAdaptMaxFontSize)(CJMP_ArkUINodeHandle node);
    ArkUI_Float32 (*getTextInputLineHeight)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getTextInputMaxLines)(CJMP_ArkUINodeHandle node);
    ArkUI_CharPtr (*getTextInputFontFeature)(CJMP_ArkUINodeHandle node);
    void (*setTextInputCustomKeyboard)(CJMP_ArkUINodeHandle node, CJMP_ArkUINodeHandle customKeyboard, bool supportAvoidance);
    CJMP_ArkUINodeHandle (*getTextInputCustomKeyboard)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getTextInputCustomKeyboardOption)(CJMP_ArkUINodeHandle node);
    void (*resetTextInputCustomKeyboard)(CJMP_ArkUINodeHandle node);
    void (*setTextInputSelectAll)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 enableSelectAll);
    void (*resetTextInputSelectAll)(CJMP_ArkUINodeHandle node);
    void (*setTextInputShowCounter)(
        CJMP_ArkUINodeHandle node, ArkUI_Uint32 open, CJMP_ArkUI_Int32 thresholdPercentage, ArkUI_Uint32 highlightBorder);
    void (*resetTextInputShowCounter)(CJMP_ArkUINodeHandle node);
    void (*setTextInputOnEditChange)(CJMP_ArkUINodeHandle node, void* callback);
    void (*resetTextInputOnEditChange)(CJMP_ArkUINodeHandle node);
    void (*setTextInputFilter)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr value, void* callback);
    void (*resetTextInputFilter)(CJMP_ArkUINodeHandle node);
    void (*setTextInputOnSubmitWithEvent)(CJMP_ArkUINodeHandle node, void* callback);
    void (*resetTextInputOnSubmitWithEvent)(CJMP_ArkUINodeHandle node);
    void (*setTextInputOnChange)(CJMP_ArkUINodeHandle node, void* callback);
    void (*resetTextInputOnChange)(CJMP_ArkUINodeHandle node);
    void (*setTextInputOnTextSelectionChange)(CJMP_ArkUINodeHandle node, void* callback);
    void (*resetTextInputOnTextSelectionChange)(CJMP_ArkUINodeHandle node);
    void (*setTextInputOnContentScroll)(CJMP_ArkUINodeHandle node, void* callback);
    void (*resetTextInputOnContentScroll)(CJMP_ArkUINodeHandle node);
    void (*setTextInputOnCopy)(CJMP_ArkUINodeHandle node, void* callback);
    void (*resetTextInputOnCopy)(CJMP_ArkUINodeHandle node);
    void (*setTextInputOnCut)(CJMP_ArkUINodeHandle node, void* callback);
    void (*resetTextInputOnCut)(CJMP_ArkUINodeHandle node);
    void (*setTextInputOnPaste)(CJMP_ArkUINodeHandle node, void* callback);
    void (*resetTextInputOnPaste)(CJMP_ArkUINodeHandle node);
    void (*setTextInputShowKeyBoardOnFocus)(CJMP_ArkUINodeHandle node, ArkUI_Bool value);
    ArkUI_Bool (*getTextInputShowKeyBoardOnFocus)(CJMP_ArkUINodeHandle node);
    void (*resetTextInputShowKeyBoardOnFocus)(CJMP_ArkUINodeHandle node);
    void (*setTextInputNumberOfLines)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value);
    CJMP_ArkUI_Int32 (*getTextInputNumberOfLines)(CJMP_ArkUINodeHandle node);
    void (*resetTextInputNumberOfLines)(CJMP_ArkUINodeHandle node);
    void (*setTextInputShowPassword)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 showPassword);
    void (*resetTextInputShowPassword)(CJMP_ArkUINodeHandle node);
    ArkUI_Bool (*getTextInputShowPassword)(CJMP_ArkUINodeHandle node);
    void (*setTextInputLineBreakStrategy)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 lineBreakStrategy);
    void (*resetTextInputLineBreakStrategy)(CJMP_ArkUINodeHandle node);
    void (*setTextInputMargin)(CJMP_ArkUINodeHandle node, const struct ArkUISizeType* top, const struct ArkUISizeType* right,
        const struct ArkUISizeType* bottom, const struct ArkUISizeType* left);
    void (*resetTextInputMargin)(CJMP_ArkUINodeHandle node);
    void (*getTextInputMargin)(CJMP_ArkUINodeHandle node, ArkUI_Float32 (*values)[4], CJMP_ArkUI_Int32 length, CJMP_ArkUI_Int32 unit);
    void (*setTextInputCaret)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    CJMP_ArkUINodeHandle (*getTextInputController)(CJMP_ArkUINodeHandle node);
    void (*setTextInputEnablePreviewText)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 value);
    void (*resetTextInputEnablePreviewText)(CJMP_ArkUINodeHandle node);
    void (*setTextInputSelectionMenuOptions)(
        CJMP_ArkUINodeHandle node, void* onCreateMenuCallback, void* onMenuItemClickCallback);
    void (*resetTextInputSelectionMenuOptions)(CJMP_ArkUINodeHandle node);
};

struct ArkUIWebModifier {
    CJMP_ArkUINodeHandle (*getWebController)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUINodeHandle (*getWebviewController)(CJMP_ArkUINodeHandle node);
    void (*setWebOptions)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr value);
    void (*setWebSrcResources)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 id, CJMP_ArkUI_Int32 type, ArkUI_CharPtr name,
        ArkUI_CharPtr bundleName, ArkUI_CharPtr moduleName);
    void (*setWebMixedMode)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value);
};

struct ArkUIBlankModifier {
    void (*setColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 value);
    void (*resetColor)(CJMP_ArkUINodeHandle node);
    void (*setBlankHeight)(CJMP_ArkUINodeHandle node, ArkUI_Float32 heightValue, CJMP_ArkUI_Int32 heightUnit);
    void (*resetBlankHeight)(CJMP_ArkUINodeHandle node);
    void (*setBlankMin)(CJMP_ArkUINodeHandle node, ArkUI_Float32 minValue, CJMP_ArkUI_Int32 minUnit);
    void (*resetBlankMin)(CJMP_ArkUINodeHandle node);
};

struct ArkUICounterModifier {
    void (*setEnableInc)(CJMP_ArkUINodeHandle node, ArkUI_Bool value);
    void (*resetEnableInc)(CJMP_ArkUINodeHandle node);
    void (*setEnableDec)(CJMP_ArkUINodeHandle node, ArkUI_Bool value);
    void (*resetEnableDec)(CJMP_ArkUINodeHandle node);
    void (*setCounterHeight)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*resetCounterHeight)(CJMP_ArkUINodeHandle node);
    void (*setCounterWidth)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*resetCounterWidth)(CJMP_ArkUINodeHandle node);
    void (*setCounterBackgroundColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color);
    void (*resetCounterBackgroundColor)(CJMP_ArkUINodeHandle node);
};

struct ArkUICheckboxModifier {
    void (*setSelect)(CJMP_ArkUINodeHandle node, ArkUI_Bool isSelected);
    void (*setSelectedColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color);
    void (*setUnSelectedColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color);
    void (*setCheckboxWidth)(CJMP_ArkUINodeHandle node, ArkUI_Float32 widthVal, CJMP_ArkUI_Int32 widthUnit);
    void (*setCheckboxHeight)(CJMP_ArkUINodeHandle node, ArkUI_Float32 heightVal, CJMP_ArkUI_Int32 heightUnit);
    void (*setMark)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color, ArkUI_Float32 sizeValue, CJMP_ArkUI_Int32 sizeUnit,
        ArkUI_Float32 widthValue, CJMP_ArkUI_Int32 widthUnit);

    void (*setCheckboxPadding)(
        CJMP_ArkUINodeHandle node, const ArkUI_Float32* values, const CJMP_ArkUI_Int32* units, ArkUI_Uint32 length);
    void (*setCheckboxResponseRegion)(
        CJMP_ArkUINodeHandle node, const ArkUI_Float32* values, const CJMP_ArkUI_Int32* units, ArkUI_Uint32 length);

    void (*resetSelect)(CJMP_ArkUINodeHandle node);
    void (*resetSelectedColor)(CJMP_ArkUINodeHandle node);
    void (*resetUnSelectedColor)(CJMP_ArkUINodeHandle node);
    void (*resetCheckboxWidth)(CJMP_ArkUINodeHandle node);
    void (*resetCheckboxHeight)(CJMP_ArkUINodeHandle node);
    void (*resetMark)(CJMP_ArkUINodeHandle node);
    void (*setCheckboxShape)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value);
    void (*resetCheckboxShape)(CJMP_ArkUINodeHandle node);

    void (*resetCheckboxPadding)(CJMP_ArkUINodeHandle node);
    void (*resetCheckboxResponseRegion)(CJMP_ArkUINodeHandle node);

    ArkUI_Bool (*getSelect)(CJMP_ArkUINodeHandle node);
    ArkUI_Uint32 (*getSelectedColor)(CJMP_ArkUINodeHandle node);
    ArkUI_Uint32 (*getUnSelectedColor)(CJMP_ArkUINodeHandle node);
    ArkUI_Uint32 (*getCheckMarkColor)(CJMP_ArkUINodeHandle node);
    ArkUI_Float64 (*getCheckMarkSize)(CJMP_ArkUINodeHandle node);
    ArkUI_Float64 (*getCheckMarkWidth)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getCheckboxShape)(CJMP_ArkUINodeHandle node);
};

struct ArkUICheckboxGroupModifier {
    void (*setCheckboxGroupSelectedColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color);
    void (*resetCheckboxGroupSelectedColor)(CJMP_ArkUINodeHandle node);
    void (*setCheckboxGroupUnSelectedColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color);
    void (*resetCheckboxGroupUnSelectedColor)(CJMP_ArkUINodeHandle node);
    void (*setCheckboxGroupSelectAll)(CJMP_ArkUINodeHandle node, ArkUI_Bool isSelected);
    void (*resetCheckboxGroupSelectAll)(CJMP_ArkUINodeHandle node);
    void (*setCheckboxGroupWidth)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit, ArkUI_CharPtr calcValue);
    void (*resetCheckboxGroupWidth)(CJMP_ArkUINodeHandle node);
    void (*setCheckboxGroupHeight)(
        CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit, ArkUI_CharPtr calcValue);
    void (*resetCheckboxGroupHeight)(CJMP_ArkUINodeHandle node);
    void (*setCheckboxGroupMark)(
        CJMP_ArkUINodeHandle node, ArkUI_Uint32 color, ArkUI_Float32 sizeValue, ArkUI_Float32 widthValue);
    void (*resetCheckboxGroupMark)(CJMP_ArkUINodeHandle node);
    void (*setCheckboxGroupStyle)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value);
    void (*resetCheckboxGroupStyle)(CJMP_ArkUINodeHandle node);
};

struct ArkUIImageSpanModifier {
    void (*setImageSpanVerticalAlign)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value);
    void (*resetImageSpanVerticalAlign)(CJMP_ArkUINodeHandle node);
    void (*setImageSpanObjectFit)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value);
    void (*resetImageSpanObjectFit)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getImageSpanVerticalAlign)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getImageSpanObjectFit)(CJMP_ArkUINodeHandle node);
    void (*setImageSpanTextBackgroundStyle)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color, const ArkUI_Float32* values,
        const CJMP_ArkUI_Int32* units, CJMP_ArkUI_Int32 length);
    void (*resetImageSpanTextBackgroundStyle)(CJMP_ArkUINodeHandle node);
    void (*getImageSpanTextBackgroundStyle)(CJMP_ArkUINodeHandle node, ArkUITextBackgroundStyleOptions* options);
    void (*setImageSpanBaselineOffset)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*resetImageSpanBaselineOffset)(CJMP_ArkUINodeHandle node);
    void (*setImageSpanOnComplete)(CJMP_ArkUINodeHandle node, void* callback);
    void (*resetImageSpanOnComplete)(CJMP_ArkUINodeHandle node);
    void (*setImageSpanOnError)(CJMP_ArkUINodeHandle node, void* callback);
    void (*resetImageSpanOnError)(CJMP_ArkUINodeHandle node);
};

struct ArkUIMenuModifier {
    void (*setMenuFontColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 colorVal);
    void (*resetMenuFontColor)(CJMP_ArkUINodeHandle node);
    void (*setFont)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr fontInfo, CJMP_ArkUI_Int32 styleVal);
    void (*resetFont)(CJMP_ArkUINodeHandle node);
    void (*setRadius)(CJMP_ArkUINodeHandle node, const ArkUI_Float32* values, const CJMP_ArkUI_Int32* units);
    void (*resetRadius)(CJMP_ArkUINodeHandle node);
    void (*setMenuWidth)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*resetMenuWidth)(CJMP_ArkUINodeHandle node);
    void (*setMenuItemDivider)(CJMP_ArkUINodeHandle node, ArkUIMenuDividerOptions* menuItemDividerInfo);
    void (*resetMenuItemDivider)(CJMP_ArkUINodeHandle node);
    void (*setMenuItemGroupDivider)(CJMP_ArkUINodeHandle node, ArkUIMenuDividerOptions* menuItemGroupDividerInfo);
    void (*resetMenuItemGroupDivider)(CJMP_ArkUINodeHandle node);
    void (*setSubMenuExpandingMode)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 modeParam);
    void (*resetSubMenuExpandingMode)(CJMP_ArkUINodeHandle node);
};

struct ArkUIWaterFlowModifier {
    void (*resetColumnsTemplate)(CJMP_ArkUINodeHandle node);
    void (*setColumnsTemplate)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr value);
    void (*resetRowsTemplate)(CJMP_ArkUINodeHandle node);
    void (*setRowsTemplate)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr value);
    void (*resetWaterFlowEnableScrollInteraction)(CJMP_ArkUINodeHandle node);
    void (*setWaterFlowEnableScrollInteraction)(CJMP_ArkUINodeHandle node, ArkUI_Bool value);
    void (*setColumnsGap)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit, ArkUI_CharPtr calcValue);
    void (*resetColumnsGap)(CJMP_ArkUINodeHandle node);
    void (*setRowsGap)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit, ArkUI_CharPtr calcValue);
    void (*resetRowsGap)(CJMP_ArkUINodeHandle node);
    void (*setItemMinWidth)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit, ArkUI_CharPtr calcValue);
    void (*resetItemMinWidth)(CJMP_ArkUINodeHandle node);
    void (*setItemMaxWidth)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit, ArkUI_CharPtr calcValue);
    void (*resetItemMaxWidth)(CJMP_ArkUINodeHandle node);
    void (*setItemMinHeight)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit, ArkUI_CharPtr calcValue);
    void (*resetItemMinHeight)(CJMP_ArkUINodeHandle node);
    void (*setItemMaxHeight)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit, ArkUI_CharPtr calcValue);
    void (*resetItemMaxHeight)(CJMP_ArkUINodeHandle node);
    void (*setLayoutDirection)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value);
    void (*resetLayoutDirection)(CJMP_ArkUINodeHandle node);
    void (*setWaterFlowNestedScroll)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 scrollForward, CJMP_ArkUI_Int32 scrollBackward);
    void (*resetWaterFlowNestedScroll)(CJMP_ArkUINodeHandle node);
    void (*setWaterFlowFriction)(CJMP_ArkUINodeHandle node, ArkUI_Float32 friction);
    void (*resetWaterFlowFriction)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getLayoutDirection)(CJMP_ArkUINodeHandle node);
    ArkUI_CharPtr (*getColumnsTemplate)(CJMP_ArkUINodeHandle node);
    ArkUI_CharPtr (*getRowsTemplate)(CJMP_ArkUINodeHandle node);
    ArkUI_Float32 (*getColumnsGap)(CJMP_ArkUINodeHandle node);
    ArkUI_Float32 (*getRowsGap)(CJMP_ArkUINodeHandle node);
    void (*getWaterFlowNestedScroll)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 (*value)[2]);
    CJMP_ArkUI_Int32 (*setNodeAdapter)(CJMP_ArkUINodeHandle node, ArkUINodeAdapterHandle handle);
    void (*resetNodeAdapter)(CJMP_ArkUINodeHandle node);
    ArkUINodeAdapterHandle (*getNodeAdapter)(CJMP_ArkUINodeHandle node);
    void (*setCachedCount)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 cachedCount);
    void (*resetCachedCount)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getCachedCount)(CJMP_ArkUINodeHandle node);
    void (*setEdgeEffect)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 edgeEffect, ArkUI_Bool alwaysEnabled);
    void (*resetEdgeEffect)(CJMP_ArkUINodeHandle node);
    void (*setWaterFlowScrollBar)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 barState);
    void (*resetWaterFlowScrollBar)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getWaterFlowScrollBar)(CJMP_ArkUINodeHandle node);
    void (*setWaterFlowScrollBarWidth)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr value);
    void (*resetWaterFlowScrollBarWidth)(CJMP_ArkUINodeHandle node);
    ArkUI_Float32 (*getWaterFlowScrollBarWidth)(CJMP_ArkUINodeHandle node);
    void (*setWaterFlowScrollBarColor)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr value);
    void (*resetWaterFlowScrollBarColor)(CJMP_ArkUINodeHandle node);
    ArkUI_Uint32 (*getWaterFlowScrollBarColor)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getEdgeEffect)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 (*values)[2]);
    void (*setSectionOption)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 start, ArkUIWaterFlowSectionOption option);
    void (*resetSectionOption)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_WaterFlowSectionOption (*getSectionOption)(CJMP_ArkUINodeHandle node);
    ArkUI_Float32 (*getItemMinWidth)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 unit);
    ArkUI_Float32 (*getItemMaxWidth)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 unit);
    ArkUI_Float32 (*getItemMinHeight)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 unit);
    ArkUI_Float32 (*getItemMaxHeight)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 unit);
    CJMP_ArkUI_Int32 (*getWaterFlowEnableScrollInteraction)(CJMP_ArkUINodeHandle node);
    ArkUI_Float32 (*getWaterFlowFriction)(CJMP_ArkUINodeHandle node);
    void (*setWaterflowFooter)(CJMP_ArkUINodeHandle node, CJMP_ArkUINodeHandle footer);
    void (*resetWaterflowFooter)(CJMP_ArkUINodeHandle node);
    void (*setScrollToIndex)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 index, CJMP_ArkUI_Int32 animation, CJMP_ArkUI_Int32 alignment);
    void (*setWaterFlowFlingSpeedLimit)(CJMP_ArkUINodeHandle node, ArkUI_Float32 maxSpeed);
    void (*resetWaterFlowFlingSpeedLimit)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUINodeHandle (*getScrollController)(CJMP_ArkUINodeHandle node);
    void (*setWaterFlowScroller)(CJMP_ArkUINodeHandle node, CJMP_ArkUINodeHandle controller, CJMP_ArkUINodeHandle proxy);
    void (*setWaterFlowLayoutMode)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 layoutMode);
    void (*resetWaterFlowLayoutMode)(CJMP_ArkUINodeHandle node);
    void (*resetWaterFlowSections)(CJMP_ArkUINodeHandle node);
};

struct ArkUIMenuItemModifier {
    void (*setMenuItemSelected)(CJMP_ArkUINodeHandle node, ArkUI_Bool value);
    void (*resetMenuItemSelected)(CJMP_ArkUINodeHandle node);
    void (*setLabelFontColor)(CJMP_ArkUINodeHandle node, const ArkUI_Uint32 colorVal);
    void (*resetLabelFontColor)(CJMP_ArkUINodeHandle node);
    void (*setContentFontColor)(CJMP_ArkUINodeHandle node, const ArkUI_Uint32 colorVal);
    void (*resetContentFontColor)(CJMP_ArkUINodeHandle node);
    void (*setLabelFont)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr fontInfo, CJMP_ArkUI_Int32 styleVal);
    void (*resetLabelFont)(CJMP_ArkUINodeHandle node);
    void (*setContentFont)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr fontInfo, CJMP_ArkUI_Int32 styleVal);
    void (*resetContentFont)(CJMP_ArkUINodeHandle node);
    void (*setSelectIcon)(CJMP_ArkUINodeHandle node, ArkUI_Bool showIcon);
    void (*resetSelectIcon)(CJMP_ArkUINodeHandle node);
    void (*setSelectIconSrc)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr iconSrc);
    void (*resetSelectIconSrc)(CJMP_ArkUINodeHandle node);
    void (*setSelectIconSymbol)(CJMP_ArkUINodeHandle node, void* symbolFunction);
    void (*resetSelectIconSymbol)(CJMP_ArkUINodeHandle node);
};

struct ArkUIMenuItemGroupModifier {
    void (*setMenuItemGroupHeader)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr value);
    void (*setMenuItemGroupFooter)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr value);
};

struct ArkUIToggleModifier {
    void (*setToggleSelectedColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 selectedColor);
    void (*resetToggleSelectedColor)(CJMP_ArkUINodeHandle node);
    void (*setToggleSwitchPointColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 switchPointColor);
    void (*resetToggleSwitchPointColor)(CJMP_ArkUINodeHandle node);
    void (*setToggleHeight)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*resetToggleHeight)(CJMP_ArkUINodeHandle node);
    void (*setToggleResponseRegion)(
        CJMP_ArkUINodeHandle node, const ArkUI_Float32* values, const CJMP_ArkUI_Int32* units, ArkUI_Uint32 length);
    void (*resetToggleResponseRegion)(CJMP_ArkUINodeHandle node);
    void (*setTogglePadding)(CJMP_ArkUINodeHandle node, const ArkUI_Float32* values, const ArkUI_Uint32 length);
    void (*resetTogglePadding)(CJMP_ArkUINodeHandle node);
    void (*setToggleBackgroundColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color);
    void (*resetToggleBackgroundColor)(CJMP_ArkUINodeHandle node);
    void (*setToggleHoverEffect)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 hoverEffectValue);
    void (*resetToggleHoverEffect)(CJMP_ArkUINodeHandle node);
    ArkUI_Uint32 (*getToggleSelectedColor)(CJMP_ArkUINodeHandle node);
    ArkUI_Uint32 (*getToggleSwitchPointColor)(CJMP_ArkUINodeHandle node);
    void (*setToggleIsOn)(CJMP_ArkUINodeHandle node, ArkUI_Bool isOn);
    void (*resetToggleIsOn)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getToggleIsOn)(CJMP_ArkUINodeHandle node);
    void (*setTogglePointRadius)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*resetTogglePointRadius)(CJMP_ArkUINodeHandle node);
    void (*setToggleUnselectedColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 unselectedColor);
    void (*resetToggleUnselectedColor)(CJMP_ArkUINodeHandle node);
    void (*setToggleTrackBorderRadius)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*resetToggleTrackBorderRadius)(CJMP_ArkUINodeHandle node);
    ArkUI_Uint32 (*getToggleUnselectedColor)(CJMP_ArkUINodeHandle node);
};

struct ArkUINavigationModifier {
    void (*setHideToolBar)(CJMP_ArkUINodeHandle node, ArkUI_Bool hide);
    void (*resetHideToolBar)(CJMP_ArkUINodeHandle node);
    void (*setHideNavBar)(CJMP_ArkUINodeHandle node, ArkUI_Bool hideNavBar);
    void (*resetHideNavBar)(CJMP_ArkUINodeHandle node);
    void (*setTitleMode)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value);
    void (*resetTitleMode)(CJMP_ArkUINodeHandle node);
    void (*setHideBackButton)(CJMP_ArkUINodeHandle node, ArkUI_Bool hideBackButton);
    void (*resetHideBackButton)(CJMP_ArkUINodeHandle node);
    void (*setSubtitle)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr subtitle);
    void (*resetSubtitle)(CJMP_ArkUINodeHandle node);
    void (*resetUsrNavigationMode)(CJMP_ArkUINodeHandle node);
    void (*setUsrNavigationMode)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value);
    void (*setNavHideTitleBar)(CJMP_ArkUINodeHandle node, ArkUI_Bool hideTitle);
    void (*resetNavHideTitleBar)(CJMP_ArkUINodeHandle node);
    void (*setNavBarPosition)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value);
    void (*resetNavBarPosition)(CJMP_ArkUINodeHandle node);
    void (*setMinContentWidth)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*resetMinContentWidth)(CJMP_ArkUINodeHandle node);
    void (*setMaxNavBarWidth)(CJMP_ArkUINodeHandle node, ArkUI_Float32 maxValue, CJMP_ArkUI_Int32 maxUnit);
    void (*resetMaxNavBarWidth)(CJMP_ArkUINodeHandle node);
    void (*setMinNavBarWidth)(CJMP_ArkUINodeHandle node, ArkUI_Float32 minValue, CJMP_ArkUI_Int32 minUnit);
    void (*resetMinNavBarWidth)(CJMP_ArkUINodeHandle node);
    void (*setNavBarWidth)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*resetNavBarWidth)(CJMP_ArkUINodeHandle node);
    void (*setNavIgnoreLayoutSafeArea)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr typeStr, ArkUI_CharPtr edgesStr);
    void (*resetNavIgnoreLayoutSafeArea)(CJMP_ArkUINodeHandle node);
};

struct ArkUINavRouterModifier {
    void (*setNavRouteMode)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 mode);
    void (*resetNavRouteMode)(CJMP_ArkUINodeHandle node);
};

struct ArkUIGaugeModifier {
    void (*setGaugeValue)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value);
    void (*resetGaugeValue)(CJMP_ArkUINodeHandle node);
    void (*setGaugeStartAngle)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value);
    void (*resetGaugeStartAngle)(CJMP_ArkUINodeHandle node);
    void (*setGaugeEndAngle)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value);
    void (*resetGaugeEndAngle)(CJMP_ArkUINodeHandle node);
    void (*setGaugeStrokeWidth)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*resetGaugeStrokeWidth)(CJMP_ArkUINodeHandle node);
    void (*setShadowOptions)(CJMP_ArkUINodeHandle node, ArkUI_Float32 radius, ArkUI_Float32 offsetX, ArkUI_Float32 offsetY,
        ArkUI_Bool isShadowVisible);
    void (*resetShadowOptions)(CJMP_ArkUINodeHandle node);
    void (*setIsShowIndicator)(CJMP_ArkUINodeHandle node, ArkUI_Bool isShowIndicator);
    void (*setIndicatorIconPath)(
        CJMP_ArkUINodeHandle node, ArkUI_CharPtr iconPath, ArkUI_CharPtr bundleName, ArkUI_CharPtr moduleName);
    void (*resetIndicatorIconPath)(CJMP_ArkUINodeHandle node);
    void (*setIndicatorSpace)(
        CJMP_ArkUINodeHandle node, ArkUI_CharPtr spaceStrValue, ArkUI_Float32 spaceValue, CJMP_ArkUI_Int32 spaceUnit);
    void (*resetIndicatorSpace)(CJMP_ArkUINodeHandle node);
    void (*setColors)(
        CJMP_ArkUINodeHandle node, const ArkUI_Uint32* colors, const ArkUI_Float32* weight, ArkUI_Uint32 length);
    void (*resetColors)(CJMP_ArkUINodeHandle node);
    void (*setGradientColors)(
        CJMP_ArkUINodeHandle node, const struct ArkUIGradientType* gradient, ArkUI_Uint32 weightLength);
    void (*resetGradientColors)(CJMP_ArkUINodeHandle node);
};

struct ArkUIBadgeModifier {
    void (*setBadgeParameters)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32* intValue, ArkUI_Float32* floatValue);
    void (*setBadgeValue)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr value);
    void (*setBadgeCount)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value);
    void (*setBadgeMaxCount)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value);
    void (*setBadgeFontWeight)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value);
};

struct ArkUIRefreshModifier {
    void (*setRefreshing)(CJMP_ArkUINodeHandle node, ArkUI_Bool value);
    ArkUI_Bool (*getRefreshing)(CJMP_ArkUINodeHandle node);
    void (*setRefreshOffset)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*resetRefreshOffset)(CJMP_ArkUINodeHandle node);
    void (*setPullToRefresh)(CJMP_ArkUINodeHandle node, ArkUI_Bool value);
    void (*resetPullToRefresh)(CJMP_ArkUINodeHandle node);
    void (*setRefreshContent)(CJMP_ArkUINodeHandle node, CJMP_ArkUINodeHandle content);
    void (*setPullDownRatio)(CJMP_ArkUINodeHandle node, ArkUI_Float32 ratio);
    void (*resetPullDownRatio)(CJMP_ArkUINodeHandle node);
    ArkUI_Float32 (*getPullDownRatio)(CJMP_ArkUINodeHandle node);
    ArkUI_Float32 (*getRefreshOffset)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 unit);
    ArkUI_Bool (*getPullToRefresh)(CJMP_ArkUINodeHandle node);
};

struct ArkUIHyperlinkModifier {
    void (*setHyperlinkColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color);
    void (*resetHyperlinkColor)(CJMP_ArkUINodeHandle node);
    void (*setHyperlinkDraggable)(CJMP_ArkUINodeHandle node, ArkUI_Bool draggable);
    void (*resetHyperlinkDraggable)(CJMP_ArkUINodeHandle node);
};

struct ArkUIAlphabetIndexerModifier {
    void (*setPopupItemFont)(CJMP_ArkUINodeHandle node, ArkUI_Float32 size, CJMP_ArkUI_Int32 unit, ArkUI_CharPtr weight);
    void (*resetPopupItemFont)(CJMP_ArkUINodeHandle node);
    void (*setSelectedFont)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr fontInfo, CJMP_ArkUI_Int32 style);
    void (*resetSelectedFont)(CJMP_ArkUINodeHandle node);
    void (*setPopupFont)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr fontInfo, CJMP_ArkUI_Int32 style);
    void (*resetPopupFont)(CJMP_ArkUINodeHandle node);
    void (*setAlphabetIndexerFont)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr fontInfo, CJMP_ArkUI_Int32 style);
    void (*resetAlphabetIndexerFont)(CJMP_ArkUINodeHandle node);
    void (*setPopupItemBackgroundColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color);
    void (*resetPopupItemBackgroundColor)(CJMP_ArkUINodeHandle node);
    void (*setAlphabetIndexerColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color);
    void (*resetAlphabetIndexerColor)(CJMP_ArkUINodeHandle node);
    void (*setPopupColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color);
    void (*resetPopupColor)(CJMP_ArkUINodeHandle node);
    void (*setAlphabetIndexerSelectedColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color);
    void (*resetAlphabetIndexerSelectedColor)(CJMP_ArkUINodeHandle node);
    void (*setPopupBackground)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color);
    void (*resetPopupBackground)(CJMP_ArkUINodeHandle node);
    void (*setSelectedBackgroundColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color);
    void (*resetSelectedBackgroundColor)(CJMP_ArkUINodeHandle node);
    void (*setPopupUnselectedColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color);
    void (*resetPopupUnselectedColor)(CJMP_ArkUINodeHandle node);
    void (*setAlignStyle)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value);
    void (*resetAlignStyle)(CJMP_ArkUINodeHandle node);
    void (*setUsingPopup)(CJMP_ArkUINodeHandle node, ArkUI_Bool value);
    void (*resetUsingPopup)(CJMP_ArkUINodeHandle node);
    void (*setAlphabetIndexerSelected)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value);
    void (*resetAlphabetIndexerSelected)(CJMP_ArkUINodeHandle node);
    void (*setPopupHorizontalSpace)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*resetPopupHorizontalSpace)(CJMP_ArkUINodeHandle node);
    void (*setPopupSelectedColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color);
    void (*resetPopupSelectedColor)(CJMP_ArkUINodeHandle node);
    void (*setItemSize)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*resetItemSize)(CJMP_ArkUINodeHandle node);
    void (*setPopupPosition)(
        CJMP_ArkUINodeHandle node, ArkUI_Float32 xValue, CJMP_ArkUI_Int32 xUnit, ArkUI_Float32 yValue, CJMP_ArkUI_Int32 yUnit);
    void (*resetPopupPosition)(CJMP_ArkUINodeHandle node);
    void (*setPopupItemBorderRadius)(CJMP_ArkUINodeHandle node, ArkUI_Float32 radiusValue, CJMP_ArkUI_Int32 radiusUnit,
        ArkUI_Float32 popupValue, CJMP_ArkUI_Int32 popupUnit);
    void (*resetPopupItemBorderRadius)(CJMP_ArkUINodeHandle node);
    void (*setItemBorderRadius)(CJMP_ArkUINodeHandle node, ArkUI_Float32 radiusValue, CJMP_ArkUI_Int32 radiusUnit,
        ArkUI_Float32 indexerValue, CJMP_ArkUI_Int32 indexerUnit);
    void (*resetItemBorderRadius)(CJMP_ArkUINodeHandle node);
    void (*setPopupBackgroundBlurStyle)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 value);
    void (*resetPopupBackgroundBlurStyle)(CJMP_ArkUINodeHandle node);
    void (*setPopupTitleBackground)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color);
    void (*resetPopupTitleBackground)(CJMP_ArkUINodeHandle node);
    void (*setAdaptiveWidth)(CJMP_ArkUINodeHandle node);
    void (*resetAdaptiveWidth)(CJMP_ArkUINodeHandle node);
    void (*setArrayValue)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr* value, ArkUI_Uint32 length);
    void (*resetArrayValue)(CJMP_ArkUINodeHandle node);
    void (*setAutoCollapse)(CJMP_ArkUINodeHandle node, ArkUI_Bool value);
    void (*resetAutoCollapse)(CJMP_ArkUINodeHandle node);
    void (*setEnableHapticFeedback)(CJMP_ArkUINodeHandle node, ArkUI_Bool value);
    void (*resetEnableHapticFeedback)(CJMP_ArkUINodeHandle node);
};

struct ArkUILoadingProgressModifier {
    ArkUI_Uint32 (*getColor)(CJMP_ArkUINodeHandle node);
    void (*setColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color);
    void (*resetColor)(CJMP_ArkUINodeHandle node);
    ArkUI_Bool (*getEnableLoading)(CJMP_ArkUINodeHandle node);
    void (*setEnableLoading)(CJMP_ArkUINodeHandle node, ArkUI_Bool value);
    void (*resetEnableLoading)(CJMP_ArkUINodeHandle node);
    void (*setForegroundColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color);
    void (*resetForegroundColor)(CJMP_ArkUINodeHandle node);
};

struct ArkUIImageAnimatorModifier {
    void (*setState)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 state);
    void (*resetState)(CJMP_ArkUINodeHandle node);
    void (*setDuration)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 duration);
    void (*setFixedSize)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 fixedSize);
    void (*resetFixedSize)(CJMP_ArkUINodeHandle node);
    void (*setFillMode)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 fillMode);
    void (*resetFillMode)(CJMP_ArkUINodeHandle node);
    void (*setReverse)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 value);
    void (*resetReverse)(CJMP_ArkUINodeHandle node);
    void (*setImages)(CJMP_ArkUINodeHandle node, struct ArkUIImagePropertiesStruct* images, CJMP_ArkUI_Int32 length);
    void (*resetImages)(CJMP_ArkUINodeHandle node);
    void (*setImageAnimatorIteration)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value);
    void (*resetImageAnimatorIteration)(CJMP_ArkUINodeHandle node);
    void (*setImageAnimatorSrc)(CJMP_ArkUINodeHandle node, ArkUIImageFrameInfo* imageInfos, CJMP_ArkUI_Int32 size);
    void (*resetDuration)(CJMP_ArkUINodeHandle node);
    ArkUI_Bool (*getIsReverse)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getDuration)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getState)(CJMP_ArkUINodeHandle node);
    ArkUI_Bool (*getFixedSize)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getFillMode)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getIteration)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getImagesSize)(CJMP_ArkUINodeHandle node);
};

struct ArkUISideBarContainerModifier {
    void (*setSideBarWidth)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*resetSideBarWidth)(CJMP_ArkUINodeHandle node);
    void (*setMinSideBarWidth)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*resetMinSideBarWidth)(CJMP_ArkUINodeHandle node);
    void (*setControlButton)(CJMP_ArkUINodeHandle node, const ArkUI_Float32* values, CJMP_ArkUI_Int32 valueLength,
        const struct ArkUIIconsStruct* sideBarWidth);
    void (*resetControlButton)(CJMP_ArkUINodeHandle node);
    void (*setShowControlButton)(CJMP_ArkUINodeHandle node, ArkUI_Bool isShow);
    void (*resetShowControlButton)(CJMP_ArkUINodeHandle node);
    void (*setAutoHide)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 value);
    void (*resetAutoHide)(CJMP_ArkUINodeHandle node);
    void (*setSideBarContainerMaxSideBarWidth)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*resetSideBarContainerMaxSideBarWidth)(CJMP_ArkUINodeHandle node);
    void (*setSideBarContainerMinContentWidth)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*resetSideBarContainerMinContentWidth)(CJMP_ArkUINodeHandle node);
    void (*setSideBarPosition)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 sideBarPosition);
    void (*resetSideBarPosition)(CJMP_ArkUINodeHandle node);
    void (*setShowSideBar)(CJMP_ArkUINodeHandle node, ArkUI_Bool isShow);
    void (*resetShowSideBar)(CJMP_ArkUINodeHandle node);
    void (*setSideBarContainerDivider)(CJMP_ArkUINodeHandle node, const ArkUI_Float32* values, const CJMP_ArkUI_Int32* units,
        CJMP_ArkUI_Int32 length, ArkUI_Uint32 color);
    void (*resetSideBarContainerDivider)(CJMP_ArkUINodeHandle node);
};

struct ArkUICalendarPickerModifier {
    void (*setHintRadius)(CJMP_ArkUINodeHandle node, ArkUI_Float32 radius, CJMP_ArkUI_Int32 unit);
    void (*setSelectDate)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 year, ArkUI_Uint32 month, ArkUI_Uint32 day);
    void (*resetSelectDate)(CJMP_ArkUINodeHandle node);
    void (*setTextStyleWithWeightEnum)(
        CJMP_ArkUINodeHandle node, ArkUI_Uint32 color, ArkUI_Float32 fontSize, CJMP_ArkUI_Int32 unit, CJMP_ArkUI_Int32 fontWeight);
    void (*setTextStyle)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color, ArkUI_CharPtr fontSize, ArkUI_CharPtr fontWeight);
    void (*resetTextStyle)(CJMP_ArkUINodeHandle node);
    void (*setEdgeAlign)(CJMP_ArkUINodeHandle node, const ArkUI_Float32* values, const CJMP_ArkUI_Int32* units, CJMP_ArkUI_Int32 size,
        CJMP_ArkUI_Int32 alignType);
    void (*resetEdgeAlign)(CJMP_ArkUINodeHandle node);
    void (*setCalendarPickerPadding)(CJMP_ArkUINodeHandle node, const struct ArkUISizeType* top,
        const struct ArkUISizeType* right, const struct ArkUISizeType* bottom, const struct ArkUISizeType* left);
    void (*resetCalendarPickerPadding)(CJMP_ArkUINodeHandle node);
    void (*setCalendarPickerBorder)(CJMP_ArkUINodeHandle node, const ArkUI_Uint32 color);
    void (*resetCalendarPickerBorder)(CJMP_ArkUINodeHandle node);
    ArkUI_Float32 (*getHintRadius)(CJMP_ArkUINodeHandle node);
    ArkUISelectedDateType (*getSelectedDate)(CJMP_ArkUINodeHandle node);
    ArkUICalendarTextStyleType (*getCalendarPickerTextStyle)(CJMP_ArkUINodeHandle node);
    ArkUIEdgeAlignType (*getEdgeAlign)(CJMP_ArkUINodeHandle node);
};

struct ArkUIRatingModifier {
    void (*setStars)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value);
    void (*setRatingStepSize)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value);
    void (*setStarStyle)(
        CJMP_ArkUINodeHandle node, ArkUI_CharPtr backgroundUri, ArkUI_CharPtr foregroundUri, ArkUI_CharPtr secondaryUri);
    void (*resetStars)(CJMP_ArkUINodeHandle node);
    void (*resetRatingStepSize)(CJMP_ArkUINodeHandle node);
    void (*resetStarStyle)(CJMP_ArkUINodeHandle node);
};

struct ArkUIRowSplitModifier {
    void (*setRowSplitResizable)(CJMP_ArkUINodeHandle node, ArkUI_Bool resizable);
    void (*resetRowSplitResizable)(CJMP_ArkUINodeHandle node);
};

struct ArkUISearchModifier {
    void (*setSearchPlaceholderColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color);
    void (*resetSearchPlaceholderColor)(CJMP_ArkUINodeHandle node);
    void (*setSearchTextFont)(CJMP_ArkUINodeHandle node, const struct ArkUIFontStruct* value);
    void (*resetSearchTextFont)(CJMP_ArkUINodeHandle node);
    void (*setSearchSelectionMenuHidden)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 selectionMenuHidden);
    void (*resetSearchSelectionMenuHidden)(CJMP_ArkUINodeHandle node);
    void (*setSearchCaretStyle)(
        CJMP_ArkUINodeHandle node, const ArkUI_Float32 number, CJMP_ArkUI_Int32 unit, ArkUI_Uint32 caretColor);
    void (*resetSearchCaretStyle)(CJMP_ArkUINodeHandle node);
    void (*setSearchTextAlign)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value);
    void (*resetSearchTextAlign)(CJMP_ArkUINodeHandle node);
    void (*setSearchCancelButton)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 style, const struct ArkUISizeType* size,
        ArkUI_Uint32 color, ArkUI_CharPtr src);
    void (*resetSearchCancelButton)(CJMP_ArkUINodeHandle node);
    void (*setSearchEnableKeyboardOnFocus)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 value);
    void (*resetSearchEnableKeyboardOnFocus)(CJMP_ArkUINodeHandle node);
    void (*setSearchPlaceholderFont)(CJMP_ArkUINodeHandle node, const struct ArkUIFontStruct* value);
    void (*resetSearchPlaceholderFont)(CJMP_ArkUINodeHandle node);
    void (*setSearchSearchIcon)(CJMP_ArkUINodeHandle node, const struct ArkUIIconOptionsStruct* value);
    void (*resetSearchSearchIcon)(CJMP_ArkUINodeHandle node);
    void (*setSearchSearchButton)(CJMP_ArkUINodeHandle node, const struct ArkUISearchButtonOptionsStruct* value);
    void (*resetSearchSearchButton)(CJMP_ArkUINodeHandle node);
    void (*setSearchFontColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 value);
    void (*resetSearchFontColor)(CJMP_ArkUINodeHandle node);
    void (*setSearchCopyOption)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 value);
    void (*resetSearchCopyOption)(CJMP_ArkUINodeHandle node);
    void (*setSearchEnterKeyType)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value);
    void (*resetSearchEnterKeyType)(CJMP_ArkUINodeHandle node);
    void (*setSearchHeight)(CJMP_ArkUINodeHandle node, ArkUI_Float32 heightValue, CJMP_ArkUI_Int32 heightUnit);
    void (*resetSearchHeight)(CJMP_ArkUINodeHandle node);
    void (*setSearchFontFeature)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr value);
    void (*resetSearchFontFeature)(CJMP_ArkUINodeHandle node);
    void (*setSearchDecoration)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 decoration, ArkUI_Uint32 color, CJMP_ArkUI_Int32 style);
    void (*resetSearchDecoration)(CJMP_ArkUINodeHandle node);
    void (*setSearchLetterSpacing)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*resetSearchLetterSpacing)(CJMP_ArkUINodeHandle node);
    void (*setSearchLineHeight)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*resetSearchLineHeight)(CJMP_ArkUINodeHandle node);
    void (*setSearchAdaptMinFontSize)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*resetSearchAdaptMinFontSize)(CJMP_ArkUINodeHandle node);
    void (*setSearchAdaptMaxFontSize)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*resetSearchAdaptMaxFontSize)(CJMP_ArkUINodeHandle node);
    void (*setSearchSelectedBackgroundColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color);
    void (*resetSearchSelectedBackgroundColor)(CJMP_ArkUINodeHandle node);
    void (*setSearchTextIndent)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*resetSearchTextIndent)(CJMP_ArkUINodeHandle node);
    void (*setSearchMaxLength)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value);
    void (*resetSearchMaxLength)(CJMP_ArkUINodeHandle node);
    void (*setSearchType)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value);
    void (*resetSearchType)(CJMP_ArkUINodeHandle node);
    void (*setSearchOnEditChange)(CJMP_ArkUINodeHandle node, void* callback);
    void (*resetSearchOnEditChange)(CJMP_ArkUINodeHandle node);
    void (*setSearchOnSubmitWithEvent)(CJMP_ArkUINodeHandle node, void* callback);
    void (*resetSearchOnSubmitWithEvent)(CJMP_ArkUINodeHandle node);
    void (*setSearchOnCopy)(CJMP_ArkUINodeHandle node, void* callback);
    void (*resetSearchOnCopy)(CJMP_ArkUINodeHandle node);
    void (*setSearchOnCut)(CJMP_ArkUINodeHandle node, void* callback);
    void (*resetSearchOnCut)(CJMP_ArkUINodeHandle node);
    void (*setSearchOnPaste)(CJMP_ArkUINodeHandle node, void* callback);
    void (*resetSearchOnPaste)(CJMP_ArkUINodeHandle node);
    void (*setSearchOnChange)(CJMP_ArkUINodeHandle node, void* callback);
    void (*resetSearchOnChange)(CJMP_ArkUINodeHandle node);
    void (*setSearchOnTextSelectionChange)(CJMP_ArkUINodeHandle node, void* callback);
    void (*resetSearchOnTextSelectionChange)(CJMP_ArkUINodeHandle node);
    void (*setSearchOnContentScroll)(CJMP_ArkUINodeHandle node, void* callback);
    void (*resetSearchOnContentScroll)(CJMP_ArkUINodeHandle node);
    void (*setSearchShowCounter)(
        CJMP_ArkUINodeHandle node, ArkUI_Bool open, CJMP_ArkUI_Int32 thresholdPercentage, ArkUI_Bool highlightBorderr);
    void (*resetSearchShowCounter)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUINodeHandle (*getSearchController)(CJMP_ArkUINodeHandle node);
    void (*setSearchValue)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr value);
    void (*resetSearchValue)(CJMP_ArkUINodeHandle node);
    void (*setSearchPlaceholder)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr placeholder);
    void (*resetSearchPlaceholder)(CJMP_ArkUINodeHandle node);
    void (*setSearchIcon)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr icon);
    void (*resetSearchIcon)(CJMP_ArkUINodeHandle node);
    void (*setSearchOnWillInsert)(CJMP_ArkUINodeHandle node, ArkUI_Int64 callback);
    void (*resetSearchOnWillInsert)(CJMP_ArkUINodeHandle node);
    void (*setSearchOnDidInsert)(CJMP_ArkUINodeHandle node, ArkUI_Int64 callback);
    void (*resetSearchOnDidInsert)(CJMP_ArkUINodeHandle node);
    void (*setSearchOnWillDelete)(CJMP_ArkUINodeHandle node, ArkUI_Int64 callback);
    void (*resetSearchOnWillDelete)(CJMP_ArkUINodeHandle node);
    void (*setSearchOnDidDelete)(CJMP_ArkUINodeHandle node, ArkUI_Int64 callback);
    void (*resetSearchOnDidDelete)(CJMP_ArkUINodeHandle node);
    void (*setSearchEnablePreviewText)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 value);
    void (*resetSearchEnablePreviewText)(CJMP_ArkUINodeHandle node);
    void (*setSearchCaretPosition)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value);
    void (*resetSearchCaretPosition)(CJMP_ArkUINodeHandle node);
    void (*setSearchSelectionMenuOptions)(
        CJMP_ArkUINodeHandle node, void* onCreateMenuCallback, void* onMenuItemClickCallback);
    void (*resetSearchSelectionMenuOptions)(CJMP_ArkUINodeHandle node);
};

struct ArkUISearchControllerModifier {
    CJMP_ArkUINodeHandle (*getSearchController)(CJMP_ArkUINodeHandle node);
    void (*setSearchCaretPosition)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value);
    void (*setSearchStopEditing)(CJMP_ArkUINodeHandle node);
};

struct ArkUITextClockModifier {
    void (*setFormat)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr format);
    void (*resetFormat)(CJMP_ArkUINodeHandle node);
    void (*setFontColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color);
    void (*resetFontColor)(CJMP_ArkUINodeHandle node);
    void (*setFontSize)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*resetFontSize)(CJMP_ArkUINodeHandle node);
    void (*setFontStyle)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 fontStyle);
    void (*resetFontStyle)(CJMP_ArkUINodeHandle node);
    void (*setFontWeight)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr weight);
    void (*resetFontWeight)(CJMP_ArkUINodeHandle node);
    void (*setFontFamily)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr fontFamily);
    void (*resetFontFamily)(CJMP_ArkUINodeHandle node);
    void (*setTextShadow)(CJMP_ArkUINodeHandle node, struct ArkUITextShadowStruct* shadows, ArkUI_Uint32 length);
    void (*resetTextShadow)(CJMP_ArkUINodeHandle node);
    void (*setFontFeature)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr value);
    void (*resetFontFeature)(CJMP_ArkUINodeHandle node);
    void (*setDateTimeOptions)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 hourType);
    void (*resetDateTimeOptions)(CJMP_ArkUINodeHandle node);
};

struct ArkUITextClockControllerModifier {
    CJMP_ArkUINodeHandle (*getTextClockController)(CJMP_ArkUINodeHandle node);
    void (*setTextClockStart)(CJMP_ArkUINodeHandle node);
    void (*setTextClockStop)(CJMP_ArkUINodeHandle node);
};

struct ArkUITextPickerModifier {
    void (*setTextPickerBackgroundColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color);
    void (*setTextPickerCanLoop)(CJMP_ArkUINodeHandle node, ArkUI_Bool value);
    void (*getTextPickerSelectedIndex)(CJMP_ArkUINodeHandle node, ArkUI_Uint32* values, CJMP_ArkUI_Int32 size);
    void (*setTextPickerSelectedIndex)(CJMP_ArkUINodeHandle node, ArkUI_Uint32* values, CJMP_ArkUI_Int32 size);
    ArkUI_CharPtr (*getTextPickerTextStyle)(CJMP_ArkUINodeHandle node);
    void (*setTextPickerTextStyle)(
        CJMP_ArkUINodeHandle node, ArkUI_Uint32 color, ArkUI_CharPtr fontInfo, CJMP_ArkUI_Int32 styleVal);
    ArkUI_CharPtr (*getTextPickerSelectedTextStyle)(CJMP_ArkUINodeHandle node);
    void (*setTextPickerSelectedTextStyle)(
        CJMP_ArkUINodeHandle node, ArkUI_Uint32 color, ArkUI_CharPtr fontInfo, CJMP_ArkUI_Int32 styleVal);
    ArkUI_CharPtr (*getTextPickerDisappearTextStyle)(CJMP_ArkUINodeHandle node);
    void (*setTextPickerDisappearTextStyle)(
        CJMP_ArkUINodeHandle node, ArkUI_Uint32 color, ArkUI_CharPtr fontInfo, CJMP_ArkUI_Int32 styleVal);
    void (*setTextPickerDefaultPickerItemHeight)(CJMP_ArkUINodeHandle node, ArkUI_Float32 dVal, CJMP_ArkUI_Int32 dUnit);
    void (*resetTextPickerCanLoop)(CJMP_ArkUINodeHandle node);
    void (*resetTextPickerSelectedIndex)(CJMP_ArkUINodeHandle node);
    void (*resetTextPickerTextStyle)(CJMP_ArkUINodeHandle node);
    void (*resetTextPickerSelectedTextStyle)(CJMP_ArkUINodeHandle node);
    void (*resetTextPickerDisappearTextStyle)(CJMP_ArkUINodeHandle node);
    void (*resetTextPickerDefaultPickerItemHeight)(CJMP_ArkUINodeHandle node);
    void (*resetTextPickerBackgroundColor)(CJMP_ArkUINodeHandle node);
    ArkUI_CharPtr (*getTextPickerRangeStr)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getTextPickerSingleRange)(CJMP_ArkUINodeHandle node);
    void (*setTextPickerRangeStr)(
        CJMP_ArkUINodeHandle node, ArkUI_CharPtr rangeStr, ArkUI_Bool isSingleRange, CJMP_ArkUI_Int32 rangeType);
    ArkUI_CharPtr (*getTextPickerValue)(CJMP_ArkUINodeHandle node);
    void (*setTextPickerValue)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr valueStr);
    void (*setTextPickerDivider)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color, const ArkUI_Float32* values,
        const CJMP_ArkUI_Int32* units, CJMP_ArkUI_Int32 length);
    void (*resetTextPickerDivider)(CJMP_ArkUINodeHandle node);
    void (*setTextPickerGradientHeight)(CJMP_ArkUINodeHandle node, ArkUI_Float32 dVal, CJMP_ArkUI_Int32 dUnit);
    void (*resetTextPickerGradientHeight)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getTextPickerSelectedSize)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getTextPickerCanLoop)(CJMP_ArkUINodeHandle node);
    ArkUI_Float32 (*getTextPickerDefaultPickerItemHeight)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 dUnit);
};

struct ArkUITextTimerModifier {
    void (*setFontColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color);
    void (*resetFontColor)(CJMP_ArkUINodeHandle node);
    void (*setFontSize)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*resetFontSize)(CJMP_ArkUINodeHandle node);
    void (*setFontStyle)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 fontStyle);
    void (*resetFontStyle)(CJMP_ArkUINodeHandle node);
    void (*setFontWeight)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr weight);
    void (*resetFontWeight)(CJMP_ArkUINodeHandle node);
    void (*setFontFamily)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr fontFamily);
    void (*resetFontFamily)(CJMP_ArkUINodeHandle node);
    void (*setFormat)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr format);
    void (*resetFormat)(CJMP_ArkUINodeHandle node);
    void (*setTextShadow)(CJMP_ArkUINodeHandle node, struct ArkUITextShadowStruct* shadows, ArkUI_Uint32 length);
    void (*resetTextShadow)(CJMP_ArkUINodeHandle node);
};

struct ArkUISymbolGlyphModifier {
    void (*setFontColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32* color, CJMP_ArkUI_Int32 size);
    void (*resetFontColor)(CJMP_ArkUINodeHandle node);
    void (*setFontSize)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*resetFontSize)(CJMP_ArkUINodeHandle node);
    void (*setFontWeightStr)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr weight);
    void (*setFontWeight)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 weight);
    void (*resetFontWeight)(CJMP_ArkUINodeHandle node);
    void (*setRenderingStrategy)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 renderingStrategy);
    void (*resetRenderingStrategy)(CJMP_ArkUINodeHandle node);
    void (*setEffectStrategy)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 effectStrategy);
    void (*resetEffectStrategy)(CJMP_ArkUINodeHandle node);
    void (*setSymbolId)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 copyOption);
};

struct ArkUISymbolSpanModifier {
    void (*setSymbolSpanFontColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32* color, CJMP_ArkUI_Int32 size);
    void (*resetSymbolSpanFontColor)(CJMP_ArkUINodeHandle node);
    void (*setSymbolSpanFontSize)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*resetSymbolSpanFontSize)(CJMP_ArkUINodeHandle node);
    void (*setSymbolSpanFontWeightStr)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr weight);
    void (*setSymbolSpanFontWeight)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 weight);
    void (*resetSymbolSpanFontWeight)(CJMP_ArkUINodeHandle node);
    void (*setSymbolSpanRenderingStrategy)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 renderingStrategy);
    void (*resetSymbolSpanRenderingStrategy)(CJMP_ArkUINodeHandle node);
    void (*setSymbolSpanEffectStrategy)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 effectStrategy);
    void (*resetSymbolSpanEffectStrategy)(CJMP_ArkUINodeHandle node);
    void (*setSymbolSpanId)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 symbolId);
};

struct ArkUIComponent3DModifier {
    void (*setShaderInputBuffer)(CJMP_ArkUINodeHandle node, ArkUI_Float32* buffer, CJMP_ArkUI_Int32 size);
    void (*resetShaderInputBuffer)(CJMP_ArkUINodeHandle node);
};

struct ArkUITextTimerControllerModifier {
    CJMP_ArkUINodeHandle (*getTextTimerController)(CJMP_ArkUINodeHandle node);
    void (*setTextTimerStart)(CJMP_ArkUINodeHandle node);
    void (*setTextTimerPause)(CJMP_ArkUINodeHandle node);
    void (*setTextTimerReset)(CJMP_ArkUINodeHandle node);
};

struct ArkUIMarqueeModifier {
    void (*setMarqueeFontSize)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*resetMarqueeFontSize)(CJMP_ArkUINodeHandle node);
    void (*setMarqueeFontColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color);
    void (*resetMarqueeFontColor)(CJMP_ArkUINodeHandle node);
    void (*setMarqueeAllowScale)(CJMP_ArkUINodeHandle node, ArkUI_Bool allowScale);
    void (*resetMarqueeAllowScale)(CJMP_ArkUINodeHandle node);
    void (*setMarqueeFontWeight)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr fontWeight);
    void (*resetMarqueeFontWeight)(CJMP_ArkUINodeHandle node);
    void (*setMarqueeFontFamily)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr fontFamily);
    void (*resetMarqueeFontFamily)(CJMP_ArkUINodeHandle node);
    void (*setMarqueeUpdateStrategy)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 value);
    void (*resetMarqueeUpdateStrategy)(CJMP_ArkUINodeHandle node);
    void (*setMarqueeOnStart)(CJMP_ArkUINodeHandle node, void* callback);
    void (*resetMarqueeOnStart)(CJMP_ArkUINodeHandle node);
    void (*setMarqueeOnBounce)(CJMP_ArkUINodeHandle node, void* callback);
    void (*resetMarqueeOnBounce)(CJMP_ArkUINodeHandle node);
    void (*setMarqueeOnFinish)(CJMP_ArkUINodeHandle node, void* callback);
    void (*resetMarqueeOnFinish)(CJMP_ArkUINodeHandle node);
};

struct ArkUIDatePickerModifier {
    ArkUI_CharPtr (*getSelectedTextStyle)(CJMP_ArkUINodeHandle node);
    void (*setSelectedTextStyle)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr fontInfo, ArkUI_Uint32 color, CJMP_ArkUI_Int32 style);
    void (*resetSelectedTextStyle)(CJMP_ArkUINodeHandle node);
    ArkUI_CharPtr (*getDatePickerTextStyle)(CJMP_ArkUINodeHandle node);
    void (*setDatePickerTextStyle)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr fontInfo, ArkUI_Uint32 color, CJMP_ArkUI_Int32 style);
    void (*resetDatePickerTextStyle)(CJMP_ArkUINodeHandle node);
    ArkUI_CharPtr (*getDisappearTextStyle)(CJMP_ArkUINodeHandle node);
    void (*setDisappearTextStyle)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr fontInfo, ArkUI_Uint32 color, CJMP_ArkUI_Int32 style);
    void (*resetDisappearTextStyle)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getLunar)(CJMP_ArkUINodeHandle node);
    void (*setLunar)(CJMP_ArkUINodeHandle node, ArkUI_Bool isLunar);
    void (*resetLunar)(CJMP_ArkUINodeHandle node);
    ArkUI_CharPtr (*getStartDate)(CJMP_ArkUINodeHandle node);
    void (*setStartDate)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 year, ArkUI_Uint32 month, ArkUI_Uint32 day);
    void (*resetStartDate)(CJMP_ArkUINodeHandle node);
    ArkUI_CharPtr (*getEndDate)(CJMP_ArkUINodeHandle node);
    void (*setEndDate)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 year, ArkUI_Uint32 month, ArkUI_Uint32 day);
    void (*resetEndDate)(CJMP_ArkUINodeHandle node);
    ArkUI_CharPtr (*getSelectedDate)(CJMP_ArkUINodeHandle node);
    void (*setSelectedDate)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 year, ArkUI_Uint32 month, ArkUI_Uint32 day);
    void (*resetSelectedDate)(CJMP_ArkUINodeHandle node);
    ArkUI_Uint32 (*getDatePickerBackgroundColor)(CJMP_ArkUINodeHandle node);
    void (*setDatePickerBackgroundColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color);
    void (*resetDatePickerBackgroundColor)(CJMP_ArkUINodeHandle node);
};

struct ArkUISpanModifier {
    void (*setSpanSrc)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr src);
    void (*setContent)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr value);
    void (*setSpanTextCase)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value);
    void (*resetSpanTextCase)(CJMP_ArkUINodeHandle node);
    void (*setSpanFontWeight)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value);
    void (*resetSpanFontWeight)(CJMP_ArkUINodeHandle node);
    void (*setSpanLineHeight)(CJMP_ArkUINodeHandle node, ArkUI_Float32 number, CJMP_ArkUI_Int32 unit);
    void (*resetSpanLineHeight)(CJMP_ArkUINodeHandle node);
    void (*setSpanFontStyle)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 fontStyle);
    void (*resetSpanFontStyle)(CJMP_ArkUINodeHandle node);
    void (*setSpanFontSize)(CJMP_ArkUINodeHandle node, ArkUI_Float32 number, CJMP_ArkUI_Int32 unit);
    void (*resetSpanFontSize)(CJMP_ArkUINodeHandle node);
    void (*setSpanFontFamily)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr* fontFamilies, ArkUI_Uint32 length);
    void (*resetSpanFontFamily)(CJMP_ArkUINodeHandle node);
    void (*setSpanDecoration)(
        CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 decoration, ArkUI_Uint32 color, const CJMP_ArkUI_Int32 style);
    void (*resetSpanDecoration)(CJMP_ArkUINodeHandle node);
    void (*setSpanFontColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 textColor);
    void (*resetSpanFontColor)(CJMP_ArkUINodeHandle node);
    void (*setSpanLetterSpacing)(CJMP_ArkUINodeHandle node, const struct ArkUIStringAndFloat* letterSpacingValue);
    void (*resetSpanLetterSpacing)(CJMP_ArkUINodeHandle node);
    void (*setSpanBaselineOffset)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*resetSpanBaselineOffset)(CJMP_ArkUINodeHandle node);
    void (*setSpanFont)(CJMP_ArkUINodeHandle node, const struct ArkUIFontStruct* fontInfo);
    void (*resetSpanFont)(CJMP_ArkUINodeHandle node);
    void (*setSpanFontWeightStr)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr value);
    ArkUI_CharPtr (*getSpanContent)(CJMP_ArkUINodeHandle node);
    void (*getSpanDecoration)(CJMP_ArkUINodeHandle node, ArkUITextDecorationType* decorationType);
    ArkUI_Uint32 (*getSpanFontColor)(CJMP_ArkUINodeHandle node);
    ArkUI_Float32 (*getSpanFontSize)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 unit);
    CJMP_ArkUI_Int32 (*getSpanFontStyle)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getSpanFontWeight)(CJMP_ArkUINodeHandle node);
    ArkUI_Float32 (*getSpanLineHeight)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getSpanTextCase)(CJMP_ArkUINodeHandle node);
    ArkUI_Float32 (*getSpanLetterSpacing)(CJMP_ArkUINodeHandle node);
    ArkUI_Float32 (*getSpanBaselineOffset)(CJMP_ArkUINodeHandle node);
    void (*setSpanTextBackgroundStyle)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color, const ArkUI_Float32* values,
        const CJMP_ArkUI_Int32* units, CJMP_ArkUI_Int32 length);
    void (*resetSpanTextBackgroundStyle)(CJMP_ArkUINodeHandle node);
    void (*getSpanTextBackgroundStyle)(CJMP_ArkUINodeHandle node, ArkUITextBackgroundStyleOptions* options);
    void (*setTextShadow)(CJMP_ArkUINodeHandle node, struct ArkUITextShadowStruct* shadows, ArkUI_Uint32 length);
    void (*resetTextShadow)(CJMP_ArkUINodeHandle node);
    void (*getTextShadows)(CJMP_ArkUINodeHandle node, ArkUITextShadowStruct* textShadow, ArkUI_Uint32 size);
};

struct ArkUISelectModifier {
    void (*setSpace)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*setValue)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr value);
    void (*setSelected)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 idx);
    void (*setSelectFontColor)(CJMP_ArkUINodeHandle node, const ArkUI_Uint32 colorVal);
    void (*setSelectedOptionBgColor)(CJMP_ArkUINodeHandle node, const ArkUI_Uint32 colorVal);
    void (*setOptionBgColor)(CJMP_ArkUINodeHandle node, const ArkUI_Uint32 colorVal);
    void (*setOptionFontColor)(CJMP_ArkUINodeHandle node, const ArkUI_Uint32 colorVal);
    void (*setSelectedOptionFontColor)(CJMP_ArkUINodeHandle node, const ArkUI_Uint32 colorVal);
    void (*setArrowPosition)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 arrowPosition);
    void (*setMenuAlign)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 alignType, const ArkUI_Float32* values,
        const CJMP_ArkUI_Int32* units, CJMP_ArkUI_Int32 size);
    void (*setFont)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr fontInfo, CJMP_ArkUI_Int32 style);
    void (*setOptionFont)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr fontInfo, CJMP_ArkUI_Int32 style);
    void (*setSelectedOptionFont)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr fontInfo, CJMP_ArkUI_Int32 style);
    void (*resetSpace)(CJMP_ArkUINodeHandle node);
    void (*resetValue)(CJMP_ArkUINodeHandle node);
    void (*resetSelected)(CJMP_ArkUINodeHandle node);
    void (*resetSelectFontColor)(CJMP_ArkUINodeHandle node);
    void (*resetSelectedOptionBgColor)(CJMP_ArkUINodeHandle node);
    void (*resetOptionBgColor)(CJMP_ArkUINodeHandle node);
    void (*resetOptionFontColor)(CJMP_ArkUINodeHandle node);
    void (*resetSelectedOptionFontColor)(CJMP_ArkUINodeHandle node);
    void (*resetArrowPosition)(CJMP_ArkUINodeHandle node);
    void (*resetMenuAlign)(CJMP_ArkUINodeHandle node);
    void (*resetFont)(CJMP_ArkUINodeHandle node);
    void (*resetOptionFont)(CJMP_ArkUINodeHandle node);
    void (*resetSelectedOptionFont)(CJMP_ArkUINodeHandle node);

    void (*setSelectWidth)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit, ArkUI_CharPtr calcValue);
    void (*resetSelectWidth)(CJMP_ArkUINodeHandle node);
    void (*setSelectHeight)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit, ArkUI_CharPtr calcValue);
    void (*resetSelectHeight)(CJMP_ArkUINodeHandle node);
    void (*setSelectSize)(
        CJMP_ArkUINodeHandle node, const ArkUI_Float32* number, const CJMP_ArkUI_Int32* unit, ArkUI_CharPtr* calc);
    void (*resetSelectSize)(CJMP_ArkUINodeHandle node);
    void (*setOptionWidthFitTrigger)(CJMP_ArkUINodeHandle node, ArkUI_Bool trigger);
    void (*setSelectOptionWidth)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*resetSelectOptionWidth)(CJMP_ArkUINodeHandle node);
    void (*setSelectOptionHeight)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*resetSelectOptionHeight)(CJMP_ArkUINodeHandle node);
    void (*setControlSize)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 controlSize);
    void (*resetControlSize)(CJMP_ArkUINodeHandle node);
    void (*setMenuBgColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color);
    void (*resetMenuBgColor)(CJMP_ArkUINodeHandle node);
    void (*setMenuBgBlurStyle)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 style);
    void (*resetMenuBgBlurStyle)(CJMP_ArkUINodeHandle node);
    void (*setSelectValue)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr* values, ArkUI_CharPtr* icons, ArkUI_Uint32 length);
    void (*resetSelectValue)(CJMP_ArkUINodeHandle node);
    void (*setSelectDivider)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color, const ArkUI_Float32* values,
        const CJMP_ArkUI_Int32* units, CJMP_ArkUI_Int32 length);
    void (*resetSelectDivider)(CJMP_ArkUINodeHandle node);
    void (*resetSelectDividerNull)(CJMP_ArkUINodeHandle node);
};

/** Common for all API variants.*/
struct ArkUIAny {
    CJMP_ArkUI_Int32 version;
    void (*setCallbackMethod)(ArkUIAPICallbackMethod* method);
};

struct ArkUIGridColModifier {
    void (*setSpan)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32* containerSizeArray, CJMP_ArkUI_Int32 size);
    void (*resetSpan)(CJMP_ArkUINodeHandle node);
    void (*setGridColOffset)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32* containerSizeArray, CJMP_ArkUI_Int32 size);
    void (*resetGridColOffset)(CJMP_ArkUINodeHandle node);
    void (*setOrder)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32* containerSizeArray, CJMP_ArkUI_Int32 size);
    void (*resetOrder)(CJMP_ArkUINodeHandle node);
};

struct ArkUIGridRowModifier {
    void (*setAlignItems)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 alignItems);
    void (*resetAlignItems)(CJMP_ArkUINodeHandle node);
    void (*setDirection)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 direction);
    void (*resetDirection)(CJMP_ArkUINodeHandle node);
    void (*setBreakpoints)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 reference, const ArkUI_Float32* pointValues,
        ArkUI_CharPtr pointStr[], CJMP_ArkUI_Int32 size);
    void (*resetBreakpoints)(CJMP_ArkUINodeHandle node);
    void (*setColumns)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32* containerSizeArray, CJMP_ArkUI_Int32 size);
    void (*resetColumns)(CJMP_ArkUINodeHandle node);
    void (*setGutter)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32* containerSizeArray, CJMP_ArkUI_Int32 size);
    void (*resetGutter)(CJMP_ArkUINodeHandle node);
    void (*setOnBreakpointChange)(CJMP_ArkUINodeHandle node, void* callback);
    void (*resetOnBreakpointChange)(CJMP_ArkUINodeHandle node);
};

struct ArkUIPanelModifier {
    void (*setPanelMode)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 mode);
    void (*resetPanelMode)(CJMP_ArkUINodeHandle node);
    void (*setPanelFullHeight)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*resetPanelFullHeight)(CJMP_ArkUINodeHandle node);
    void (*setPanelHalfHeight)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*resetPanelHalfHeight)(CJMP_ArkUINodeHandle node);
    void (*setPanelMiniHeight)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*resetPanelMiniHeight)(CJMP_ArkUINodeHandle node);
    void (*setPanelBackgroundMask)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color);
    void (*resetPanelBackgroundMask)(CJMP_ArkUINodeHandle node);
    void (*setPanelType)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 type);
    void (*resetPanelType)(CJMP_ArkUINodeHandle node);
    void (*setPanelCustomHeight)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*setPanelCustomHeightByString)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr value);
    void (*resetPanelCustomHeight)(CJMP_ArkUINodeHandle node);
    void (*setShowCloseIcon)(CJMP_ArkUINodeHandle node, ArkUI_Bool value);
    void (*resetShowCloseIcon)(CJMP_ArkUINodeHandle node);
    void (*setDragBar)(CJMP_ArkUINodeHandle node, ArkUI_Bool value);
    void (*resetDragBar)(CJMP_ArkUINodeHandle node);
    void (*setShow)(CJMP_ArkUINodeHandle node, ArkUI_Bool value);
    void (*resetShow)(CJMP_ArkUINodeHandle node);
};

struct ArkUIRadioModifier {
    void (*setRadioChecked)(CJMP_ArkUINodeHandle node, ArkUI_Bool isCheck);
    void (*resetRadioChecked)(CJMP_ArkUINodeHandle node);
    void (*setRadioStyle)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 checkedBackgroundColor, ArkUI_Uint32 uncheckedBorderColor,
        ArkUI_Uint32 indicatorColor);
    void (*resetRadioStyle)(CJMP_ArkUINodeHandle node);
    void (*setRadioWidth)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit, ArkUI_CharPtr calcValue);
    void (*resetRadioWidth)(CJMP_ArkUINodeHandle node);
    void (*setRadioHeight)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit, ArkUI_CharPtr calcValue);
    void (*resetRadioHeight)(CJMP_ArkUINodeHandle node);
    void (*setRadioSize)(CJMP_ArkUINodeHandle node, ArkUI_Float32 widthValue, CJMP_ArkUI_Int32 widthUnit,
        ArkUI_Float32 heightValue, CJMP_ArkUI_Int32 heightUnit);
    void (*resetRadioSize)(CJMP_ArkUINodeHandle node);
    void (*setRadioHoverEffect)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 hoverEffectValue);
    void (*resetRadioHoverEffect)(CJMP_ArkUINodeHandle node);
    void (*setRadioPadding)(CJMP_ArkUINodeHandle node, const struct ArkUISizeType* top, const struct ArkUISizeType* right,
        const struct ArkUISizeType* bottom, const struct ArkUISizeType* left);
    void (*resetRadioPadding)(CJMP_ArkUINodeHandle node);
    void (*setRadioResponseRegion)(
        CJMP_ArkUINodeHandle node, const ArkUI_Float32* values, const CJMP_ArkUI_Int32* units, ArkUI_Uint32 length);
    void (*resetRadioResponseRegion)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getRadioChecked)(CJMP_ArkUINodeHandle node);
    void (*getRadioStyle)(CJMP_ArkUINodeHandle node, ArkUIRadioStyleOption* options);
    void (*setRadioValue)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr value);
    void (*resetRadioValue)(CJMP_ArkUINodeHandle node);
    ArkUI_CharPtr (*getRadioValue)(CJMP_ArkUINodeHandle node);
    void (*setRadioGroup)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr value);
    void (*resetRadioGroup)(CJMP_ArkUINodeHandle node);
    ArkUI_CharPtr (*getRadioGroup)(CJMP_ArkUINodeHandle node);
};

struct ArkUIPatternLockControllerModifier {
    CJMP_ArkUINodeHandle (*getPatternLockController)(CJMP_ArkUINodeHandle node);
    void (*setPatternLockReset)(CJMP_ArkUINodeHandle node);
};

struct ArkUIPatternLockModifier {
    void (*setPatternLockActiveColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 value);
    void (*resetPatternLockActiveColor)(CJMP_ArkUINodeHandle node);
    void (*setPatternLockCircleRadius)(CJMP_ArkUINodeHandle node, ArkUI_Float32 number, CJMP_ArkUI_Int32 unit);
    void (*resetPatternLockCircleRadius)(CJMP_ArkUINodeHandle node);
    void (*setPatternLockSelectedColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 value);
    void (*resetPatternLockSelectedColor)(CJMP_ArkUINodeHandle node);
    void (*setPatternLockSideLength)(CJMP_ArkUINodeHandle node, ArkUI_Float32 number, CJMP_ArkUI_Int32 unit);
    void (*resetPatternLockSideLength)(CJMP_ArkUINodeHandle node);
    void (*setPatternLockAutoReset)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 value);
    void (*resetPatternLockAutoReset)(CJMP_ArkUINodeHandle node);
    void (*setPatternLockPathStrokeWidth)(CJMP_ArkUINodeHandle node, ArkUI_Float32 number, CJMP_ArkUI_Int32 unit);
    void (*resetPatternLockPathStrokeWidth)(CJMP_ArkUINodeHandle node);
    void (*setPatternLockRegularColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color);
    void (*resetPatternLockRegularColor)(CJMP_ArkUINodeHandle node);
    void (*setPatternLockPathColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color);
    void (*resetPatternLockPathColor)(CJMP_ArkUINodeHandle node);
    void (*setPatternLockActiveCircleColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 value);
    void (*resetPatternLockActiveCircleColor)(CJMP_ArkUINodeHandle node);
    void (*setPatternLockActiveCircleRadius)(CJMP_ArkUINodeHandle node, ArkUI_Float32 number, CJMP_ArkUI_Int32 unit);
    void (*resetPatternLockActiveCircleRadius)(CJMP_ArkUINodeHandle node);
    void (*setPatternLockEnableWaveEffect)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 value);
    void (*resetPatternLockEnableWaveEffect)(CJMP_ArkUINodeHandle node);
};

struct ArkUIColumnSplitModifier {
    void (*setColumnSplitDivider)(
        CJMP_ArkUINodeHandle node, ArkUI_Float32 stVal, CJMP_ArkUI_Int32 stUnit, ArkUI_Float32 endVal, CJMP_ArkUI_Int32 endUnit);
    void (*resetColumnSplitDivider)(CJMP_ArkUINodeHandle node);
    void (*setColumnSplitResizable)(CJMP_ArkUINodeHandle node, ArkUI_Bool resizable);
    void (*resetColumnSplitResizable)(CJMP_ArkUINodeHandle node);
};

struct ArkUIRichEditorModifier {
    void (*setRichEditorEnableDataDetector)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 enableDataDetector);
    void (*resetRichEditorEnableDataDetector)(CJMP_ArkUINodeHandle node);
    void (*setRichEditorDataDetectorConfigWithEvent)(
        CJMP_ArkUINodeHandle node, const struct ArkUITextDetectConfigStruct* arkUITextDetectConfig);
    void (*resetRichEditorDataDetectorConfigWithEvent)(CJMP_ArkUINodeHandle node);
    void (*setRichEditorOnIMEInputComplete)(CJMP_ArkUINodeHandle node, void* callback);
    void (*resetRichEditorOnIMEInputComplete)(CJMP_ArkUINodeHandle node);
    void (*setRichEditorCopyOptions)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 copyOptionsValue);
    void (*resetRichEditorCopyOptions)(CJMP_ArkUINodeHandle node);
    void (*setRichEditorOnSelectionChange)(CJMP_ArkUINodeHandle node, void* callback);
    void (*resetRichEditorOnSelectionChange)(CJMP_ArkUINodeHandle node);
    void (*setRichEditorCaretColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color);
    void (*resetRichEditorCaretColor)(CJMP_ArkUINodeHandle node);

    void (*setRichEditorOnSelect)(CJMP_ArkUINodeHandle node, void* callback);
    void (*resetRichEditorOnSelect)(CJMP_ArkUINodeHandle node);
    void (*setRichEditorOnSubmit)(CJMP_ArkUINodeHandle node, void* callback);
    void (*resetRichEditorOnSubmit)(CJMP_ArkUINodeHandle node);
    void (*setRichEditorAboutToIMEInput)(CJMP_ArkUINodeHandle node, void* callback);
    void (*resetRichEditorAboutToIMEInput)(CJMP_ArkUINodeHandle node);
    void (*setOnReady)(CJMP_ArkUINodeHandle node, void* callback);
    void (*resetOnReady)(CJMP_ArkUINodeHandle node);
    void (*setOnDeleteComplete)(CJMP_ArkUINodeHandle node, void* callback);
    void (*resetOnDeleteComplete)(CJMP_ArkUINodeHandle node);
    void (*setOnEditingChange)(CJMP_ArkUINodeHandle node, void* callback);
    void (*resetOnEditingChange)(CJMP_ArkUINodeHandle node);
    void (*setRichEditorSelectedBackgroundColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color);
    void (*resetRichEditorSelectedBackgroundColor)(CJMP_ArkUINodeHandle node);
    void (*setRichEditorOnPaste)(CJMP_ArkUINodeHandle node, void* callback);
    void (*resetRichEditorOnPaste)(CJMP_ArkUINodeHandle node);
    void (*setRichEditorOnCut)(CJMP_ArkUINodeHandle node, void* callback);
    void (*resetRichEditorOnCut)(CJMP_ArkUINodeHandle node);
    void (*setRichEditorOnCopy)(CJMP_ArkUINodeHandle node, void* callback);
    void (*resetRichEditorOnCopy)(CJMP_ArkUINodeHandle node);
    void (*setRichEditorEnterKeyType)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 enterKeyType);
    void (*resetRichEditorEnterKeyType)(CJMP_ArkUINodeHandle node);
};

struct ArkUIRichEditorControllerModifier {
    CJMP_ArkUINodeHandle (*getRichEditorController)(CJMP_ArkUINodeHandle node);
};

struct ArkUIDataPanelModifier {
    void (*setCloseEffect)(CJMP_ArkUINodeHandle node, ArkUI_Bool value);
    void (*resetCloseEffect)(CJMP_ArkUINodeHandle node);
    void (*setDataPanelTrackBackgroundColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 value);
    void (*resetDataPanelTrackBackgroundColor)(CJMP_ArkUINodeHandle node);
    void (*setDataPanelStrokeWidth)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*resetDataPanelStrokeWidth)(CJMP_ArkUINodeHandle node);
    void (*setValueColors)(CJMP_ArkUINodeHandle node, const struct ArkUIGradientType* gradient);
    void (*resetValueColors)(CJMP_ArkUINodeHandle node);
    void (*setTrackShadow)(CJMP_ArkUINodeHandle node, const struct ArkUIGradientType* gradient, ArkUI_Float32 radius,
        ArkUI_Float32 offsetX, ArkUI_Float32 offsetY);
    void (*setNullTrackShadow)(CJMP_ArkUINodeHandle node);
    void (*resetTrackShadow)(CJMP_ArkUINodeHandle node);
};

struct ArkUIQRCodeModifier {
    void (*setQRColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color);
    void (*resetQRColor)(CJMP_ArkUINodeHandle node);
    void (*setQRBackgroundColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color);
    void (*resetQRBackgroundColor)(CJMP_ArkUINodeHandle node);
    void (*setContentOpacity)(CJMP_ArkUINodeHandle node, ArkUI_Float32 opacity);
    void (*resetContentOpacity)(CJMP_ArkUINodeHandle node);
};

struct ArkUIFormComponentModifier {
    void (*setFormVisibility)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 visible);
    void (*allowUpdate)(CJMP_ArkUINodeHandle node, ArkUI_Bool value);
    void (*setDimension)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 dimension);
    void (*setModuleName)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr value);
    void (*setFormSize)(CJMP_ArkUINodeHandle node, ArkUI_Float32 widthValue, CJMP_ArkUI_Int32 widthUnit,
        ArkUI_Float32 heightValue, CJMP_ArkUI_Int32 heightUnit);
    void (*resetFormVisibility)(CJMP_ArkUINodeHandle node);
    void (*disallowUpdate)(CJMP_ArkUINodeHandle node);
    void (*resetDimension)(CJMP_ArkUINodeHandle node);
    void (*resetModuleName)(CJMP_ArkUINodeHandle node);
    void (*resetFormSize)(CJMP_ArkUINodeHandle node);
};

struct ArkUITextAreaControllerModifier {
    CJMP_ArkUINodeHandle (*getTextAreaController)(CJMP_ArkUINodeHandle node);
};

struct ArkUICanvasRenderingContext2DModifier {
    CJMP_ArkUINodeHandle (*getCanvasRenderingContext2D)(CJMP_ArkUINodeHandle node);
    void (*setCanvasBeginPath)(CJMP_ArkUINodeHandle node);
    void (*setCanvasClosePath)(CJMP_ArkUINodeHandle node);
    void (*setCanvasFill)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr value);
    void (*setCanvasMoveTo)(CJMP_ArkUINodeHandle node, ArkUI_Float32 x, ArkUI_Float32 y);
    void (*setCanvasArc)(CJMP_ArkUINodeHandle node, ArkUICanvasArcOptions* options);
    void (*setCanvasLineTo)(CJMP_ArkUINodeHandle node, ArkUI_Float32 x, ArkUI_Float32 y);
    void (*setCanvasStrokeStyle)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 color);
    CJMP_ArkUI_Int32 (*getCanvasStrokeStyle)(CJMP_ArkUINodeHandle node);
    void (*setCanvasLineWidth)(CJMP_ArkUINodeHandle node, ArkUI_Float32 width);
    ArkUI_Float32 (*getCanvasLineWidth)(CJMP_ArkUINodeHandle node);
    void (*setCanvasStroke)(CJMP_ArkUINodeHandle node);
    void (*setCanvasAntiAlias)(CJMP_ArkUINodeHandle node, ArkUI_Bool antialias);
    void (*setCanvasFillColor)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 color);
    CJMP_ArkUI_Int32 (*getCanvasFillColor)(CJMP_ArkUINodeHandle node);
    void (*setCanvasGlobalAlpha)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value);
    ArkUI_Float32 (*getCanvasGlobalAlpha)(CJMP_ArkUINodeHandle node);
    void (*setCanvasFillRect)(CJMP_ArkUINodeHandle node, ArkUI_Float32 x, ArkUI_Float32 y, ArkUI_Float32 w, ArkUI_Float32 h);
    void (*setCanvasFillText)(
        CJMP_ArkUINodeHandle node, ArkUI_CharPtr value, ArkUI_Float32 x, ArkUI_Float32 y, ArkUI_Float32 maxWidth);
};

struct ArkUIUtilsModifier {
    ArkUI_Float32 (*getDensity)(CJMP_ArkUI_Int32 deviceId);
    ArkUI_Float32 (*getFontScale)(CJMP_ArkUI_Int32 deviceId);
    ArkUI_Float32 (*getDesignWidthScale)(CJMP_ArkUI_Int32 deviceId);
};

struct ArkUISideBarModifier {
    void (*setShowSideBar)(CJMP_ArkUINodeHandle node, ArkUI_Bool value);
    void (*setControlButton)(CJMP_ArkUINodeHandle node, ArkUI_Float32* position, CJMP_ArkUI_Int32 positionArrayLength,
        ArkUI_CharPtr* showIcon, CJMP_ArkUI_Int32 showArrayLength, ArkUI_CharPtr* hiddenIcon, CJMP_ArkUI_Int32 hiddenArrayLength,
        ArkUI_CharPtr* switchingIcon, CJMP_ArkUI_Int32 switchingArrayLength);
    void (*setShowControlButton)(CJMP_ArkUINodeHandle node, ArkUI_Bool value);
    void (*setSideBarWidth)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*setMinSideBarWidth)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*setMaxSideBarWidth)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
    void (*setAutoHide)(CJMP_ArkUINodeHandle node, ArkUI_Bool value);
    void (*setSideBarPosition)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 unit);
    void (*setSideBarDivider)(CJMP_ArkUINodeHandle node, ArkUI_Float32* strokeWidth, CJMP_ArkUI_Int32 color,
        ArkUI_Float32* startMargin, ArkUI_Float32* endMargin);
    void (*setMinContentWidth)(CJMP_ArkUINodeHandle node, ArkUI_Float32 value, CJMP_ArkUI_Int32 unit);
};

struct KeelsComponentModifier {
    // loadXComponent() returns VM-specific handle produced by
    // ArkNativeEngine::LoadModuleByName(). vmKind parameters allows to
    // differentiate which VM shall be used to load. Embedder code must use kind
    // matching VM we're embedding into. errorCallbackId is invoked if operation
    // cannot be completed.
    ArkUIVMObject (*loadXComponent)(ArkUIVMContext vmContext, CJMP_ArkUINodeHandle node, ArkUIVMKind vmKind,
        ArkUI_CharPtr libraryName, CJMP_ArkUI_Int32 errorCallbackId);
    void (*setXComponentOptions)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr id, ArkUI_CharPtr type, ArkUI_CharPtr libraryName);
    ArkUI_CharPtr (*getXComponentSurfaceId)(KeelsComponentControllerHandle controller);
    KeelsComponentControllerHandle (*getXComponentController)(CJMP_ArkUINodeHandle node);
    void (*setXComponentEnableAnalyzer)(CJMP_ArkUINodeHandle node, ArkUI_Bool enable);
    void (*resetXComponentEnableAnalyzer)(CJMP_ArkUINodeHandle node);
    void (*setXComponentBackgroundColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color);
    void (*resetXComponentBackgroundColor)(CJMP_ArkUINodeHandle node);
    void (*setXComponentOpacity)(CJMP_ArkUINodeHandle node, ArkUI_Float32 opacity);
    void (*resetXComponentOpacity)(CJMP_ArkUINodeHandle node);
    void (*setXComponentId)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr id);
    void (*setXComponentType)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 type);
    void (*setXComponentSurfaceSize)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 width, ArkUI_Uint32 height);
    ArkUI_CharPtr (*getXComponentId)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getXComponentType)(CJMP_ArkUINodeHandle node);
    ArkUI_Uint32 (*getXComponentSurfaceWidth)(CJMP_ArkUINodeHandle node);
    ArkUI_Uint32 (*getXComponentSurfaceHeight)(CJMP_ArkUINodeHandle node);
    void* (*getNativeXComponent)(CJMP_ArkUINodeHandle node);
    void (*setXComponentLibraryname)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr libraryname);
    void (*setImageAIOptions)(CJMP_ArkUINodeHandle node, void* options);
    void (*initXComponent)(CJMP_ArkUINodeHandle node);
};

struct ArkUIStateModifier {
    ArkUI_Int64 (*getUIState)(CJMP_ArkUINodeHandle node);
    void (*setSupportedUIState)(CJMP_ArkUINodeHandle node, ArkUI_Int64 state);
};

struct ArkUIRenderNodeModifier {
    void (*appendChild)(CJMP_ArkUINodeHandle node, CJMP_ArkUINodeHandle child);
    void (*insertChildAfter)(CJMP_ArkUINodeHandle node, CJMP_ArkUINodeHandle child, CJMP_ArkUINodeHandle sibling);
    void (*removeChild)(CJMP_ArkUINodeHandle node, CJMP_ArkUINodeHandle child);
    void (*clearChildren)(CJMP_ArkUINodeHandle node);
    void (*setClipToFrame)(CJMP_ArkUINodeHandle node, ArkUI_Bool useClip);
    void (*setRotation)(CJMP_ArkUINodeHandle node, ArkUI_Float32 rotationX, ArkUI_Float32 rotationY, ArkUI_Float32 rotationZ,
        CJMP_ArkUI_Int32 unitValue);
    void (*setShadowColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color);
    void (*setShadowOffset)(CJMP_ArkUINodeHandle node, ArkUI_Float32 offsetX, ArkUI_Float32 offsetY, CJMP_ArkUI_Int32 unitValue);
    void (*setLabel)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr label);
    void (*setShadowAlpha)(CJMP_ArkUINodeHandle node, ArkUI_Float32 alpha);
    void (*setShadowElevation)(CJMP_ArkUINodeHandle node, ArkUI_Float32 elevation);
    void (*setShadowRadius)(CJMP_ArkUINodeHandle node, ArkUI_Float32 radius);
    void (*invalidate)(CJMP_ArkUINodeHandle node);
    void (*setScale)(CJMP_ArkUINodeHandle node, ArkUI_Float32 scaleX, ArkUI_Float32 scaleY);
    void (*setRenderNodeBackgroundColor)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 colorValue);
    void (*setPivot)(CJMP_ArkUINodeHandle node, ArkUI_Float32 pivotX, ArkUI_Float32 pivotY);
    void (*setFrame)(CJMP_ArkUINodeHandle node, ArkUI_Float32 positionX, ArkUI_Float32 positionY, ArkUI_Float32 width,
        ArkUI_Float32 height);
    void (*setSize)(CJMP_ArkUINodeHandle node, ArkUI_Float32 width, ArkUI_Float32 height, CJMP_ArkUI_Int32 unitValue);
    void (*setOpacity)(CJMP_ArkUINodeHandle node, ArkUI_Float32 opacity);
    void (*setTranslate)(
        CJMP_ArkUINodeHandle node, ArkUI_Float32 translateX, ArkUI_Float32 translateY, ArkUI_Float32 translateZ);
    void (*setBorderStyle)(
        CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 left, CJMP_ArkUI_Int32 top, CJMP_ArkUI_Int32 right, CJMP_ArkUI_Int32 bottom);
    void (*setBorderWidth)(CJMP_ArkUINodeHandle node, ArkUI_Float32 left, ArkUI_Float32 top, ArkUI_Float32 right,
        ArkUI_Float32 bottom, CJMP_ArkUI_Int32 unitValue);
    void (*setBorderColor)(
        CJMP_ArkUINodeHandle node, ArkUI_Uint32 left, ArkUI_Uint32 top, ArkUI_Uint32 right, ArkUI_Uint32 bottom);
    void (*setBorderRadius)(CJMP_ArkUINodeHandle node, ArkUI_Float32 topLeft, ArkUI_Float32 topRight,
        ArkUI_Float32 bottomLeft, ArkUI_Float32 bottomRight, CJMP_ArkUI_Int32 unitValue);
    void (*setRectMask)(CJMP_ArkUINodeHandle node, ArkUI_Float32 rectX, ArkUI_Float32 rectY, ArkUI_Float32 rectW,
        ArkUI_Float32 rectH, ArkUI_Uint32 fillColor, ArkUI_Uint32 strokeColor, ArkUI_Float32 strokeWidth);
    void (*setCircleMask)(CJMP_ArkUINodeHandle node, ArkUI_Float32 centerXValue, ArkUI_Float32 centerYValue,
        ArkUI_Float32 radiusValue, ArkUI_Uint32 fillColor, ArkUI_Uint32 strokeColor, ArkUI_Float32 strokeWidth);
    void (*setRoundRectMask)(CJMP_ArkUINodeHandle node, const ArkUI_Float32* roundRect, const ArkUI_Uint32 roundRectSize,
        ArkUI_Uint32 fillColor, ArkUI_Uint32 strokeColor, ArkUI_Float32 strokeWidth);
    void (*setOvalMask)(CJMP_ArkUINodeHandle node, ArkUI_Float32 rectX, ArkUI_Float32 rectY, ArkUI_Float32 rectW,
        ArkUI_Float32 rectH, ArkUI_Uint32 fillColor, ArkUI_Uint32 strokeColor, ArkUI_Float32 strokeWidth);
    void (*setCommandPathMask)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr commands, ArkUI_Uint32 fillColor,
        ArkUI_Uint32 strokeColor, ArkUI_Float32 strokeWidth);
    void (*setRectClip)(
        CJMP_ArkUINodeHandle node, ArkUI_Float32 rectX, ArkUI_Float32 rectY, ArkUI_Float32 rectW, ArkUI_Float32 rectH);
    void (*setCircleClip)(
        CJMP_ArkUINodeHandle node, ArkUI_Float32 centerXValue, ArkUI_Float32 centerYValue, ArkUI_Float32 radiusValue);
    void (*setRoundRectClip)(CJMP_ArkUINodeHandle node, const ArkUI_Float32* roundRect, const ArkUI_Uint32 roundRectSize);
    void (*setOvalClip)(
        CJMP_ArkUINodeHandle node, ArkUI_Float32 rectX, ArkUI_Float32 rectY, ArkUI_Float32 rectW, ArkUI_Float32 rectH);
    void (*setCommandPathClip)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr commands);
    void (*setPosition)(CJMP_ArkUINodeHandle node, ArkUI_Float32 xAxis, ArkUI_Float32 yAxis, CJMP_ArkUI_Int32 unitValue);
    void (*setMarkNodeGroup)(CJMP_ArkUINodeHandle node, ArkUI_Bool isNodeGroup);
};

struct ArkUIFrameNodeModifier {
    ArkUI_Bool (*isModifiable)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUINodeHandle (*createFrameNode)();
    void (*invalidate)(CJMP_ArkUINodeHandle node);
    ArkUI_Bool (*appendChild)(CJMP_ArkUINodeHandle node, CJMP_ArkUINodeHandle child);
    ArkUI_Bool (*insertChildAfter)(CJMP_ArkUINodeHandle node, CJMP_ArkUINodeHandle child, CJMP_ArkUINodeHandle sibling);
    void (*removeChild)(CJMP_ArkUINodeHandle node, CJMP_ArkUINodeHandle child);
    void (*clearChildren)(CJMP_ArkUINodeHandle node);
    ArkUI_Uint32 (*getChildrenCount)(CJMP_ArkUINodeHandle node, ArkUI_Bool isExpanded);
    CJMP_ArkUINodeHandle (*getChild)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 index, ArkUI_Bool isExpanded);
    CJMP_ArkUINodeHandle (*getFirst)(CJMP_ArkUINodeHandle node, ArkUI_Bool isExpanded);
    CJMP_ArkUINodeHandle (*getNextSibling)(CJMP_ArkUINodeHandle node, ArkUI_Bool isExpanded);
    CJMP_ArkUINodeHandle (*getPreviousSibling)(CJMP_ArkUINodeHandle node, ArkUI_Bool isExpanded);
    CJMP_ArkUINodeHandle (*getParent)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getIdByNodePtr)(CJMP_ArkUINodeHandle node);
    void (*propertyUpdate)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUINodeHandle (*getLast)(CJMP_ArkUINodeHandle node, ArkUI_Bool isExpanded);
    void (*getPositionToParent)(CJMP_ArkUINodeHandle node, ArkUI_Float32 (*parentOffset)[2], ArkUI_Bool useVp);
    void (*getPositionToScreen)(CJMP_ArkUINodeHandle node, ArkUI_Float32 (*screenPosition)[2], ArkUI_Bool useVp);
    void (*getPositionToWindow)(CJMP_ArkUINodeHandle node, ArkUI_Float32 (*windowOffset)[2], ArkUI_Bool useVp);
    void (*getPositionToParentWithTransform)(
        CJMP_ArkUINodeHandle node, ArkUI_Float32 (*parentPosition)[2], ArkUI_Bool useVp);
    void (*getPositionToScreenWithTransform)(
        CJMP_ArkUINodeHandle node, ArkUI_Float32 (*screenPosition)[2], ArkUI_Bool useVp);
    void (*getPositionToWindowWithTransform)(
        CJMP_ArkUINodeHandle node, ArkUI_Float32 (*windowPosition)[2], ArkUI_Bool useVp);
    ArkUI_Float32* (*getMeasuredSize)(CJMP_ArkUINodeHandle node);
    ArkUI_Float32* (*getLayoutPosition)(CJMP_ArkUINodeHandle node);
    ArkUI_CharPtr (*getInspectorId)(CJMP_ArkUINodeHandle node);
    ArkUI_CharPtr (*getNodeType)(CJMP_ArkUINodeHandle node);
    ArkUI_Bool (*isVisible)(CJMP_ArkUINodeHandle node);
    ArkUI_Bool (*isAttached)(CJMP_ArkUINodeHandle node);
    ArkUI_CharPtr (*getInspectorInfo)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUINodeHandle (*getFrameNodeById)(CJMP_ArkUI_Int32 nodeId);
    CJMP_ArkUINodeHandle (*getFrameNodeByUniqueId)(CJMP_ArkUI_Int32 uniqueId);
    CJMP_ArkUINodeHandle (*getFrameNodeByKey)(ArkUI_CharPtr key);
    CJMP_ArkUINodeHandle (*getAttachedFrameNodeById)(ArkUI_CharPtr key);
    CJMP_ArkUINodeHandle (*getFirstUINode)(CJMP_ArkUINodeHandle node);
    void (*getLayoutSize)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32* size);
    ArkUI_Float32* (*getLayoutPositionWithoutMargin)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*setSystemColorModeChangeEvent)(CJMP_ArkUINodeHandle node, void* userData, void* onColorModeChange);
    void (*resetSystemColorModeChangeEvent)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*setSystemFontStyleChangeEvent)(CJMP_ArkUINodeHandle node, void* userData, void* onFontStyleChange);
    void (*resetSystemFontStyleChangeEvent)(CJMP_ArkUINodeHandle node);
};

struct ArkUINodeContentEvent {
    CJMP_ArkUI_Int32 type;
    void* userData;
    ArkUINodeContentHandle nodeContent;
};

struct ArkUINodeContentModifier {
    CJMP_ArkUI_Int32 (*addChild)(ArkUINodeContentHandle content, CJMP_ArkUINodeHandle child);
    CJMP_ArkUI_Int32 (*insertChild)(ArkUINodeContentHandle content, CJMP_ArkUINodeHandle child, CJMP_ArkUI_Int32 position);
    CJMP_ArkUI_Int32 (*removeChild)(ArkUINodeContentHandle content, CJMP_ArkUINodeHandle child);
    CJMP_ArkUI_Int32 (*registerEvent)(
        ArkUINodeContentHandle content, void* userData, void (*receiver)(ArkUINodeContentEvent* event));
    CJMP_ArkUI_Int32 (*setUserData)(ArkUINodeContentHandle content, void* userData);
    void* (*getUserData)(ArkUINodeContentHandle content);
};

struct ArkUIAnimation {
    CJMP_ArkUI_Int32 (*startAnimation)(const ArkUIAPIAnimationSpec* spec, CJMP_ArkUI_Int32 callbackId);
    void (*openImplicitAnimation)(
        ArkUIVMContext vmContext, CJMP_ArkUI_Int32 curve, ArkUI_Float32* options, CJMP_ArkUI_Int32 callbackId);
    void (*closeImplicitAnimation)();
    void (*animateTo)(ArkUIContext* context, ArkUIAnimateOption option, void* event, void* userData);
    void (*keyframeAnimateTo)(ArkUIContext* context, ArkUIKeyframeAnimateOption* option);
    CJMP_ArkUIAnimatorHandle (*createAnimator)(ArkUIContext* context, CJMP_ArkUIAnimatorOption* option);
    void (*disposeAnimator)(CJMP_ArkUIAnimatorHandle animator);
    CJMP_ArkUI_Int32 (*animatorReset)(CJMP_ArkUIAnimatorHandle animator, CJMP_ArkUIAnimatorOption* option);
    CJMP_ArkUI_Int32 (*animatorPlay)(CJMP_ArkUIAnimatorHandle animator);
    CJMP_ArkUI_Int32 (*animatorFinish)(CJMP_ArkUIAnimatorHandle animator);
    CJMP_ArkUI_Int32 (*animatorPause)(CJMP_ArkUIAnimatorHandle animator);
    CJMP_ArkUI_Int32 (*animatorCancel)(CJMP_ArkUIAnimatorHandle animator);
    CJMP_ArkUI_Int32 (*animatorReverse)(CJMP_ArkUIAnimatorHandle animator);
    CJMP_ArkUICurveHandle (*initCurve)(CJMP_ArkUI_Int32 curve);
    CJMP_ArkUICurveHandle (*stepsCurve)(CJMP_ArkUI_Int32 count, ArkUI_Bool end);
    CJMP_ArkUICurveHandle (*cubicBezierCurve)(ArkUI_Float32 x1, ArkUI_Float32 y1, ArkUI_Float32 x2, ArkUI_Float32 y2);
    CJMP_ArkUICurveHandle (*springCurve)(
        ArkUI_Float32 velocity, ArkUI_Float32 mass, ArkUI_Float32 stiffness, ArkUI_Float32 damping);
    CJMP_ArkUICurveHandle (*springMotion)(
        ArkUI_Float32 response, ArkUI_Float32 dampingFraction, ArkUI_Float32 overlapDuration);
    CJMP_ArkUICurveHandle (*responsiveSpringMotion)(
        ArkUI_Float32 response, ArkUI_Float32 dampingFraction, ArkUI_Float32 overlapDuration);
    CJMP_ArkUICurveHandle (*interpolatingSpring)(
        ArkUI_Float32 velocity, ArkUI_Float32 mass, ArkUI_Float32 stiffness, ArkUI_Float32 damping);
    CJMP_ArkUICurveHandle (*customCurve)(
        ArkUI_Float32 (*interpolate)(ArkUI_Float32 fraction, void* userdata), void* userdata);
    void (*disposeCurve)(CJMP_ArkUICurveHandle curve);
};
struct ArkUINavigation {
    void (*popPageToIndex)(CJMP_ArkUI_Int32 index);
    void (*setNavDestinationBackPressed)(ArkUIVMContext vmContext, CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 indexerId);
    CJMP_ArkUI_Int32 (*getNavigationId)(CJMP_ArkUINodeHandle node, char* buffer, CJMP_ArkUI_Int32 bufferSize, CJMP_ArkUI_Int32* writeLen);
    CJMP_ArkUI_Int32 (*getNavDestinationName)(
        CJMP_ArkUINodeHandle node, char* buffer, CJMP_ArkUI_Int32 bufferSize, CJMP_ArkUI_Int32* writeLen);
    CJMP_ArkUI_Int32 (*getStackLength)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getNavDesNameByIndex)(
        CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 index, char* buffer, CJMP_ArkUI_Int32 bufferSize, CJMP_ArkUI_Int32* writeLen);
    CJMP_ArkUI_Int32 (*getNavDestinationId)(
        CJMP_ArkUINodeHandle node, char* buffer, CJMP_ArkUI_Int32 bufferSize, CJMP_ArkUI_Int32* writeLen);
    CJMP_ArkUI_Int32 (*getNavDestinationState)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getNavDestinationIndex)(CJMP_ArkUINodeHandle node);
    void* (*getNavDestinationParam)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getRouterPageIndex)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getRouterPageName)(CJMP_ArkUINodeHandle node, char* buffer, CJMP_ArkUI_Int32 bufferSize, CJMP_ArkUI_Int32* writeLen);
    CJMP_ArkUI_Int32 (*getRouterPagePath)(CJMP_ArkUINodeHandle node, char* buffer, CJMP_ArkUI_Int32 bufferSize, CJMP_ArkUI_Int32* writeLen);
    CJMP_ArkUI_Int32 (*getRouterPageState)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getRouterPageId)(CJMP_ArkUINodeHandle node, char* buffer, CJMP_ArkUI_Int32 bufferSize, CJMP_ArkUI_Int32* writeLen);
};

struct ArkUIGraphicsCanvas {
    void (*finalize)(ArkUICanvasHandle canvas);

    void (*drawPoint)(ArkUICanvasHandle canvas, ArkUI_Float32 x, ArkUI_Float32 y, ArkUIPaintHandle paint);
    void (*drawPoints)(
        ArkUICanvasHandle canvas, CJMP_ArkUI_Int32 mode, ArkUI_Float32* coords, CJMP_ArkUI_Int32 count, ArkUIPaintHandle paint);
    void (*drawLine)(ArkUICanvasHandle canvas, ArkUI_Float32 x0, ArkUI_Float32 y0, ArkUI_Float32 x1, ArkUI_Float32 y1,
        ArkUIPaintHandle paint);
    void (*drawArc)(ArkUICanvasHandle canvas, ArkUI_Float32 left, ArkUI_Float32 top, ArkUI_Float32 right,
        ArkUI_Float32 bottom, ArkUI_Float32 startAngle, ArkUI_Float32 sweepAngle, ArkUI_Bool includeCenter,
        ArkUIPaintHandle paint);
    void (*drawRect)(ArkUICanvasHandle canvas, ArkUI_Float32 left, ArkUI_Float32 top, ArkUI_Float32 right,
        ArkUI_Float32 bottom, ArkUIPaintHandle paint);
    void (*drawOval)(ArkUICanvasHandle canvas, ArkUI_Float32 left, ArkUI_Float32 top, ArkUI_Float32 right,
        ArkUI_Float32 bottom, ArkUIPaintHandle paint);
    void (*drawCircle)(
        ArkUICanvasHandle canvas, ArkUI_Float32 x, ArkUI_Float32 y, ArkUI_Float32 radius, ArkUIPaintHandle paintPtr);
    void (*drawRRect)(ArkUICanvasHandle canvas, ArkUI_Float32 left, ArkUI_Float32 top, ArkUI_Float32 right,
        ArkUI_Float32 bottom, ArkUI_Float32* jradii, CJMP_ArkUI_Int32 jradiiSize, ArkUIPaintHandle paintPtr);
    void (*drawDRRect)(ArkUICanvasHandle canvas, ArkUI_Float32 ol, ArkUI_Float32 ot, ArkUI_Float32 oright,
        ArkUI_Float32 ob, ArkUI_Float32* ojradii, CJMP_ArkUI_Int32 ojradiiSize, ArkUI_Float32 il, ArkUI_Float32 it,
        ArkUI_Float32 ir, ArkUI_Float32 ib, ArkUI_Float32* ijradii, CJMP_ArkUI_Int32 ijradiiSize, ArkUIPaintHandle paint);
    void (*drawString)(ArkUICanvasHandle canvas, ArkUI_CharPtr string, ArkUI_Float32 x, ArkUI_Float32 y,
        ArkUIFontHandle font, ArkUIPaintHandle paint);
};

struct ArkUIGraphicsPaint {
    ArkUIPaintHandle (*make)();
    void (*finalize)(ArkUIPaintHandle handle);

    void (*setColor)(ArkUIPaintHandle paint, CJMP_ArkUI_Int32 color);
    CJMP_ArkUI_Int32 (*getColor)(ArkUIPaintHandle paint);
    void (*setAlpha)(ArkUIPaintHandle paint, ArkUI_Float32 alpha);
    ArkUI_Float32 (*getAlpha)(ArkUIPaintHandle paint);
};

struct ArkUIGraphicsFont {
    ArkUIFontHandle (*makeDefault)();
    void (*finalize)(ArkUIPaintHandle handle);
};

struct ArkUIGraphicsAPI {
    CJMP_ArkUI_Int32 version;
    void (*setCallbackMethod)(ArkUIAPICallbackMethod* method);

    /**
     * Graphics.
     */
    const ArkUIGraphicsCanvas* (*getCanvasAPI)();
    const ArkUIGraphicsPaint* (*getPaintAPI)();
    const ArkUIGraphicsFont* (*getFontAPI)();
};

struct ArkUIRelativeContainerModifier {
    void (*setGuideLine)(CJMP_ArkUINodeHandle node, ArkUIGuidelineStyle* values, CJMP_ArkUI_Int32 size);
    void (*setBarrier)(CJMP_ArkUINodeHandle node, ArkUIBarrierStyle* values, CJMP_ArkUI_Int32 size);
    void (*getGuideLine)(CJMP_ArkUINodeHandle node, ArkUIGuidelineStyle* values, CJMP_ArkUI_Int32* size);
    void (*getBarrier)(CJMP_ArkUINodeHandle node, ArkUIBarrierStyle* values, CJMP_ArkUI_Int32* size);
    void (*resetGuideline)(CJMP_ArkUINodeHandle node);
    void (*resetBarrier)(CJMP_ArkUINodeHandle node);
};

struct ArkUIContainerSpanModifier {
    void (*setContainerSpanTextBackgroundStyle)(CJMP_ArkUINodeHandle node, ArkUI_Uint32 color, const ArkUI_Float32* values,
        const CJMP_ArkUI_Int32* units, CJMP_ArkUI_Int32 length);
    void (*resetContainerSpanTextBackgroundStyle)(CJMP_ArkUINodeHandle node);
};

/**
 * An API to control an implementation. When making changes modifying binary
 * layout, i.e. adding new events - increase ARKUI_API_VERSION above for binary
 * layout checks.
 */
struct ArkUINodeModifiers {
    CJMP_ArkUI_Int32 version;
    const ArkUICommonModifier* (*getCommonModifier)();
    const ArkUICheckboxGroupModifier* (*getCheckboxGroupModifier)();
    const ArkUICounterModifier* (*getCounterModifier)();
    const ArkUIRowModifier* (*getRowModifier)();
    const ArkUIRowSplitModifier* (*getRowSplitModifier)();
    const ArkUITextModifier* (*getTextModifier)();
    const ArkUIButtonModifier* (*getButtonModifier)();
    const ArkUIToggleModifier* (*getToggleModifier)();
    const ArkUIImageSpanModifier* (*getImageSpanModifier)();
    const ArkUIBlankModifier* (*getBlankModifier)();
    const ArkUISearchModifier* (*getSearchModifier)();
    const ArkUISelectModifier* (*getSelectModifier)();
    const ArkUIRadioModifier* (*getRadioModifier)();
    const ArkUICheckboxModifier* (*getCheckboxModifier)();
    const ArkUITimepickerModifier* (*getTimepickerModifier)();
    const ArkUITextPickerModifier* (*getTextPickerModifier)();
    const ArkUIRatingModifier* (*getRatingModifier)();
    const ArkUISliderModifier* (*getSliderModifier)();
    const ArkUIDividerModifier* (*getDividerModifier)();
    const ArkUIStackModifier* (*getStackModifier)();
    const ArkUIFolderStackModifier* (*getFolderStackModifier)();
    const ArkUINavDestinationModifier* (*getNavDestinationModifier)();
    const ArkUIGridModifier* (*getGridModifier)();
    const ArkUIGridColModifier* (*getGridColModifier)();
    const ArkUIGridRowModifier* (*getGridRowModifier)();
    const ArkUIPanelModifier* (*getPanelModifier)();
    const ArkUITextAreaModifier* (*getTextAreaModifier)();
    const ArkUINavigationModifier* (*getNavigationModifier)();
    const ArkUIColumnModifier* (*getColumnModifier)();
    const ArkUIRichEditorModifier* (*getRichEditorModifier)();
    const ArkUIImageModifier* (*getImageModifier)();
    const ArkUIVideoModifier* (*getVideoModifier)();
    const ArkUIVideoControllerModifier* (*getVideoControllerModifier)();
    const ArkUINavigatorModifier* (*getNavigatorModifier)();
    const ArkUINavRouterModifier* (*getNavRouterModifier)();
    const ArkUINodeContainerModifier* (*getNodeContainerModifier)();
    const ArkUIPatternLockModifier* (*getPatternLockModifier)();
    const ArkUIColumnSplitModifier* (*getColumnSplitModifier)();
    const ArkUILineModifier* (*getLineModifier)();
    const ArkUIPathModifier* (*getPathModifier)();
    const ArkUIPolygonModifier* (*getPolygonModifier)();
    const ArkUIPolylineModifier* (*getPolylineModifier)();
    const ArkUISpanModifier* (*getSpanModifier)();
    const ArkUIImageAnimatorModifier* (*getImageAnimatorModifier)();
    const ArkUISideBarContainerModifier* (*getSideBarContainerModifier)();
    const ArkUICalendarPickerModifier* (*getCalendarPickerModifier)();
    const ArkUITextInputModifier* (*getTextInputModifier)();
    const ArkUITabsModifier* (*getTabsModifier)();
    const ArkUIStepperItemModifier* (*getStepperItemModifier)();
    const ArkUIHyperlinkModifier* (*getHyperlinkModifier)();
    const ArkUIMarqueeModifier* (*getMarqueeModifier)();
    const ArkUIMenuItemModifier* (*getMenuItemModifier)();
    const ArkUIMenuModifier* (*getMenuModifier)();
    const ArkUIDatePickerModifier* (*getDatePickerModifier)();
    const ArkUIWaterFlowModifier* (*getWaterFlowModifier)();
    const ArkUIAlphabetIndexerModifier* (*getAlphabetIndexerModifier)();
    const ArkUIDataPanelModifier* (*getDataPanelModifier)();
    const ArkUIGaugeModifier* (*getGaugeModifier)();
    const ArkUIScrollModifier* (*getScrollModifier)();
    const ArkUIGridItemModifier* (*getGridItemModifier)();
    const ArkUIProgressModifier* (*getProgressModifier)();
    const ArkUICommonShapeModifier* (*getCommonShapeModifier)();
    const ArkUIShapeModifier* (*getShapeModifier)();
    const ArkUIRectModifier* (*getRectModifier)();
    const ArkUISwiperModifier* (*getSwiperModifier)();
    const ArkUIListItemModifier* (*getListItemModifier)();
    const ArkUIListModifier* (*getListModifier)();
    const ArkUIListItemGroupModifier* (*getListItemGroupModifier)();
    const ArkUIQRCodeModifier* (*getQRCodeModifier)();
    const ArkUILoadingProgressModifier* (*getLoadingProgressModifier)();
    const ArkUITextClockModifier* (*getTextClockModifier)();
    const ArkUITextTimerModifier* (*getTextTimerModifier)();
    const ArkUIRenderNodeModifier* (*getRenderNodeModifier)();
    const ArkUIFrameNodeModifier* (*getFrameNodeModifier)();
    const ArkUIPluginModifier* (*getPluginModifier)();
    const KeelsComponentModifier* (*getXComponentModifier)();
    const ArkUIStateModifier* (*getUIStateModifier)();
    const ArkUIFormComponentModifier* (*getFormComponentModifier)();
    const ArkUIFlexModifier* (*getFlexModifier)();
    const ArkUIScrollBarModifier* (*getScrollBarModifier)();
    const ArkUIScrollerModifier* (*getScrollerModifier)();
    const ArkUITabContentModifier* (*getTabContentModifier)();
    const ArkUITabsControllerModifier* (*getTabsControllerModifier)();
    const ArkUISwiperControllerModifier* (*getSwiperControllerModifier)();
    const ArkUIGestureModifier* (*getGestureModifier)();
    const ArkUIBadgeModifier* (*getBadgeModifier)();
    const ArkUIWebModifier* (*getWebModifier)();
    const ArkUIRefreshModifier* (*getRefreshModifier)();
    const ArkUIMenuItemGroupModifier* (*getMenuItemGroupModifier)();
    const ArkUISearchControllerModifier* (*getSearchControllerModifier)();
    const ArkUISideBarModifier* (*getSideBarModifier)();
    const ArkUIPatternLockControllerModifier* (*getPatternLockControllerModifier)();
    const ArkUITextTimerControllerModifier* (*getTextTimerControllerModifier)();
    const ArkUITextClockControllerModifier* (*getTextClockControllerModifier)();
    const ArkUIRichEditorControllerModifier* (*getRichEditorControllerModifier)();
    const ArkUITextAreaControllerModifier* (*getTextAreaControllerModifier)();
    const ArkUIRelativeContainerModifier* (*getRelativeContainerModifier)();
    const ArkUINodeContentModifier* (*getNodeContentModifier)();
    const ArkUIParticleModifier* (*getParticleModifier)();
    const ArkUISymbolGlyphModifier* (*getSymbolGlyphModifier)();
    const ArkUISymbolSpanModifier* (*getSymbolSpanModifier)();
    const ArkUIComponent3DModifier* (*getComponent3DModifier)();
    const ArkUIContainerSpanModifier* (*getContainerSpanModifier)();
};

// same as inner defines in property.h
typedef enum {
    ARKUI_DIRTY_FLAG_MEASURE = 0b1,
    ARKUI_DIRTY_FLAG_LAYOUT = 0b10,
    /** mark the node need to do attribute diff to drive update. */
    ARKUI_DIRTY_FLAG_ATTRIBUTE_DIFF = 0b100,
    ARKUI_DIRTY_FLAG_MEASURE_SELF = 0b1000,
    ARKUI_DIRTY_FLAG_MEASURE_SELF_AND_PARENT = 0b10000,
    ARKUI_DIRTY_FLAG_MEASURE_BY_CHILD_REQUEST = 0b100000,
    ARKUI_DIRTY_FLAG_RENDER = 0b1000000,
    ARKUI_DIRTY_FLAG_MEASURE_SELF_AND_CHILD = 0b1000000000,
} ArkUIDirtyFlag;

typedef void (*EventReceiver)(CJMP_ArkUINodeEvent* event);

struct ArkUIBasicAPI {
    /// Tree operations.
    CJMP_ArkUINodeHandle (*createNode)(ArkUINodeType type, CJMP_ArkUI_Int32 id, CJMP_ArkUI_Int32 flags);
    CJMP_ArkUINodeHandle (*createNodeWithParams)(
        ArkUINodeType type, CJMP_ArkUI_Int32 id, CJMP_ArkUI_Int32 flags, const ArkUI_Params& params);
    void (*disposeNode)(CJMP_ArkUINodeHandle node);
    // Returned pointer is valid only till node is alive.
    ArkUI_CharPtr (*getName)(CJMP_ArkUINodeHandle node);
    void (*dump)(CJMP_ArkUINodeHandle node);

    CJMP_ArkUI_Int32 (*addChild)(CJMP_ArkUINodeHandle parent, CJMP_ArkUINodeHandle child);
    void (*removeChild)(CJMP_ArkUINodeHandle parent, CJMP_ArkUINodeHandle child);
    CJMP_ArkUI_Int32 (*insertChildAfter)(CJMP_ArkUINodeHandle parent, CJMP_ArkUINodeHandle child, CJMP_ArkUINodeHandle sibling);
    CJMP_ArkUI_Int32 (*insertChildBefore)(CJMP_ArkUINodeHandle parent, CJMP_ArkUINodeHandle child, CJMP_ArkUINodeHandle sibling);
    CJMP_ArkUI_Int32 (*insertChildAt)(CJMP_ArkUINodeHandle parent, CJMP_ArkUINodeHandle child, CJMP_ArkUI_Int32 position);

    // Returned pointer is valid only till node is alive.
    ArkUI_CharPtr (*getAttribute)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr attribute);
    void (*setAttribute)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr attribute, ArkUI_CharPtr value);
    void (*resetAttribute)(CJMP_ArkUINodeHandle node, ArkUI_CharPtr attribute);

    /**
     * notify the node to send node event back
     */
    void (*registerNodeAsyncEvent)(CJMP_ArkUINodeHandle nodePtr, CJMP_ArkUIEventSubKind kind, ArkUI_Int64 extraParam);
    void (*unRegisterNodeAsyncEvent)(CJMP_ArkUINodeHandle nodePtr, CJMP_ArkUIEventSubKind kind);
    /* registerNodeAsyncEventReceiver() must be redesigned */
    void (*registerNodeAsyncEventReceiver)(EventReceiver eventReceiver);
    void (*unRegisterNodeAsyncEventReceiver)();
    CJMP_ArkUI_Int32 (*checkAsyncEvent)(CJMP_ArkUINodeEvent* event);

    // Commit attributes updates for node.
    void (*applyModifierFinish)(CJMP_ArkUINodeHandle nodePtr);
    // the flag can combine different flag like ARKUI_DIRTY_FLAG_MEASURE | ARKUI_DIRTY_FLAG_RENDER
    void (*markDirty)(CJMP_ArkUINodeHandle nodePtr, ArkUI_Uint32 dirtyFlag);
    ArkUI_Bool (*isBuilderNode)(CJMP_ArkUINodeHandle node);

    ArkUI_Float64 (*convertLengthMetricsUnit)(ArkUI_Float64 value, CJMP_ArkUI_Int32 originUnit, CJMP_ArkUI_Int32 targetUnit);

    CJMP_ArkUI_Int32 (*getContextByNode)(CJMP_ArkUINodeHandle node);
};

struct ArkUIDialogAPI {
    CJMP_ArkUIDialogHandle (*create)();
    void (*dispose)(CJMP_ArkUIDialogHandle handle);
    CJMP_ArkUI_Int32 (*setContent)(CJMP_ArkUIDialogHandle handle, CJMP_ArkUINodeHandle contentNode);
    CJMP_ArkUI_Int32 (*removeContent)(CJMP_ArkUIDialogHandle handle);
    CJMP_ArkUI_Int32 (*setContentAlignment)(
        CJMP_ArkUIDialogHandle handle, CJMP_ArkUI_Int32 alignment, ArkUI_Float32 offsetX, ArkUI_Float32 offsetY);
    CJMP_ArkUI_Int32 (*resetContentAlignment)(CJMP_ArkUIDialogHandle handle);
    CJMP_ArkUI_Int32 (*setModalMode)(CJMP_ArkUIDialogHandle handle, ArkUI_Bool isModal);
    CJMP_ArkUI_Int32 (*setAutoCancel)(CJMP_ArkUIDialogHandle handle, ArkUI_Bool autoCancel);
    CJMP_ArkUI_Int32 (*setMask)(CJMP_ArkUIDialogHandle handle, ArkUI_Uint32 maskColor, ArkUIRect* rect);
    CJMP_ArkUI_Int32 (*setBackgroundColor)(CJMP_ArkUIDialogHandle handle, ArkUI_Uint32 backgroundColor);
    CJMP_ArkUI_Int32 (*setCornerRadius)(CJMP_ArkUIDialogHandle handle, ArkUI_Float32 topLeft, ArkUI_Float32 topRight,
        ArkUI_Float32 bottomLeft, ArkUI_Float32 bottomRight);
    CJMP_ArkUI_Int32 (*setGridColumnCount)(CJMP_ArkUIDialogHandle handle, CJMP_ArkUI_Int32 gridCount);
    CJMP_ArkUI_Int32 (*enableCustomStyle)(CJMP_ArkUIDialogHandle handle, ArkUI_Bool enableCustomStyle);
    CJMP_ArkUI_Int32 (*enableCustomAnimation)(CJMP_ArkUIDialogHandle handle, ArkUI_Bool enableCustomAnimation);
    // show dialog
    CJMP_ArkUI_Int32 (*show)(CJMP_ArkUIDialogHandle handle, ArkUI_Bool showInSubWindow);
    CJMP_ArkUI_Int32 (*close)(CJMP_ArkUIDialogHandle handle);
    CJMP_ArkUI_Int32 (*registerOnWillDismiss)(CJMP_ArkUIDialogHandle handle, bool (*eventHandler)(CJMP_ArkUI_Int32));
    CJMP_ArkUI_Int32 (*registerOnWillDismissWithUserData)(
        CJMP_ArkUIDialogHandle handler, void* userData, void (*callback)(CJMP_ArkUI_DialogDismissEvent* event));
};

struct ArkUIBasicNodeAPI {
    CJMP_ArkUI_Int32 version;
    void (*setCallbackMethod)(ArkUIAPICallbackMethod* method);
    const ArkUIBasicAPI* (*getBasicModifier)();
};

struct ArkUIExtendedNodeAPI {
    CJMP_ArkUI_Int32 version;

    const ArkUIUtilsModifier* (*getUtilsModifier)();
    const ArkUICanvasRenderingContext2DModifier* (*getCanvasRenderingContext2DModifier)();

    void (*setCallbackMethod)(ArkUIAPICallbackMethod* method);

    // for ndk side, the custom method is not set in create.
    void (*setCustomMethodFlag)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 flag);
    CJMP_ArkUI_Int32 (*getCustomMethodFlag)(CJMP_ArkUINodeHandle node);

    void (*registerCustomNodeAsyncEvent)(CJMP_ArkUINodeHandle nodePtr, CJMP_ArkUI_Int32 kind, void* extraParam);
    void (*registerCustomSpanAsyncEvent)(CJMP_ArkUINodeHandle nodePtr, CJMP_ArkUI_Int32 kind, void* extraParam);
    CJMP_ArkUI_Int32 (*unregisterCustomNodeAsyncEvent)(CJMP_ArkUINodeHandle nodePtr, CJMP_ArkUI_Int32 kind);
    void (*registerCustomNodeAsyncEventReceiver)(void (*eventReceiver)(CJMP_ArkUICustomNodeEvent* event));

    void (*setCustomCallback)(ArkUIVMContext vmContext, CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 callbackId);
    CJMP_ArkUI_Int32 (*measureLayoutAndDraw)(ArkUIVMContext vmContext, CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*measureNode)(ArkUIVMContext vmContext, CJMP_ArkUINodeHandle node, ArkUI_Float32* data);
    CJMP_ArkUI_Int32 (*layoutNode)(ArkUIVMContext vmContext, CJMP_ArkUINodeHandle node, ArkUI_Float32 (*data)[2]);
    CJMP_ArkUI_Int32 (*drawNode)(ArkUIVMContext vmContext, CJMP_ArkUINodeHandle node, ArkUI_Float32* data);

    void (*setAttachNodePtr)(CJMP_ArkUINodeHandle node, void* value);
    void* (*getAttachNodePtr)(CJMP_ArkUINodeHandle node);

    // maybe better to use int in px unit.
    void (*setMeasureWidth)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value);
    CJMP_ArkUI_Int32 (*getMeasureWidth)(CJMP_ArkUINodeHandle node);
    void (*setMeasureHeight)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value);
    CJMP_ArkUI_Int32 (*getMeasureHeight)(CJMP_ArkUINodeHandle node);
    void (*setX)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value);
    void (*setY)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value);
    CJMP_ArkUI_Int32 (*getX)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*getY)(CJMP_ArkUINodeHandle node);
    void (*getLayoutConstraint)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32* value);
    void (*setAlignment)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 value);
    CJMP_ArkUI_Int32 (*getAlignment)(CJMP_ArkUINodeHandle node);
    CJMP_ArkUI_Int32 (*indexerChecker)(ArkUIVMContext context, CJMP_ArkUINodeHandle node);
    void (*setRangeUpdater)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 updaterId);
    void (*setLazyItemIndexer)(ArkUIVMContext vmContext, CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 indexerId);
    /// Vsync support.
    ArkUIPipelineContext (*getPipelineContext)(CJMP_ArkUINodeHandle node);
    void (*setVsyncCallback)(ArkUIVMContext vmContext, ArkUIPipelineContext pipelineContext, CJMP_ArkUI_Int32 callbackId);
    void (*unblockVsyncWait)(ArkUIVMContext vmContext, ArkUIPipelineContext pipelineContext);
    /// Events.
    /**
     * Returns != 0 if an event was received,
     * fills in supplied buffer in such a case.
     * Must not block, blocking is performed by
     * ArkoalaHostApi.waitForVsync().
     */
    CJMP_ArkUI_Int32 (*checkEvent)(CJMP_ArkUINodeEvent* event);
    /**
     * Add an event to the event queue, so that
     * it will be picked up later by checkEvent().
     */
    void (*sendEvent)(CJMP_ArkUINodeEvent* event);

    /// Continuations on native side.
    void (*callContinuation)(CJMP_ArkUI_Int32 continuationId, CJMP_ArkUI_Int32 argCount, ArkUIEventCallbackArg* args);
    void (*setChildTotalCount)(CJMP_ArkUINodeHandle node, CJMP_ArkUI_Int32 totalCount);

    /// Error reporting.
    void (*showCrash)(ArkUI_CharPtr message);
};

typedef enum {
    ON_ATTACH_TO_NODE = 1,
    ON_DETACH_FROM_NODE = 2,
    ON_GET_NODE_ID = 3,
    ON_ADD_NODE_TO_ADAPTER = 4,
    ON_REMOVE_NODE_FROM_ADAPTER = 5,
    ON_UPDATE_NODE = 6,
} ArkUINodeAdapterEventType;

typedef struct {
    ArkUI_Uint32 index;
    CJMP_ArkUI_Int32 id;
    ArkUI_Int64 extraParam;
    ArkUI_Bool idSet;
    ArkUINodeAdapterEventType type;
    CJMP_ArkUINodeHandle handle;
    ArkUI_Bool nodeSet;
} ArkUINodeAdapterEvent;

typedef struct {
    ArkUINodeAdapterHandle (*create)();
    void (*dispose)(ArkUINodeAdapterHandle handle);
    CJMP_ArkUI_Int32 (*setTotalNodeCount)(ArkUINodeAdapterHandle handle, ArkUI_Uint32 size);
    ArkUI_Uint32 (*getTotalNodeCount)(ArkUINodeAdapterHandle handle);
    CJMP_ArkUI_Int32 (*registerEventReceiver)(
        ArkUINodeAdapterHandle handle, void* userData, void (*receiver)(ArkUINodeAdapterEvent* event));
    void (*unregisterEventReceiver)(ArkUINodeAdapterHandle handle);

    CJMP_ArkUI_Int32 (*notifyItemReloaded)(ArkUINodeAdapterHandle handle);
    CJMP_ArkUI_Int32 (*notifyItemChanged)(ArkUINodeAdapterHandle handle, ArkUI_Uint32 startPosition, ArkUI_Uint32 itemCount);
    CJMP_ArkUI_Int32 (*notifyItemRemoved)(ArkUINodeAdapterHandle handle, ArkUI_Uint32 startPosition, ArkUI_Uint32 itemCount);
    CJMP_ArkUI_Int32 (*notifyItemInserted)(
        ArkUINodeAdapterHandle handle, ArkUI_Uint32 startPosition, ArkUI_Uint32 itemCount);
    CJMP_ArkUI_Int32 (*notifyItemMoved)(ArkUINodeAdapterHandle handle, ArkUI_Uint32 from, ArkUI_Uint32 to);
    CJMP_ArkUI_Int32 (*getAllItem)(ArkUINodeAdapterHandle handle, CJMP_ArkUINodeHandle** items, ArkUI_Uint32* size);

    void (*attachHostNode)(ArkUINodeAdapterHandle handle, CJMP_ArkUINodeHandle host);
    void (*detachHostNode)(CJMP_ArkUINodeHandle host);
    ArkUINodeAdapterHandle (*getNodeAdapter)(CJMP_ArkUINodeHandle host);
} ArkUINodeAdapterAPI;

typedef struct {
    CJMP_ArkUI_Int32 (*startDrag)(ArkUIDragAction* dragAction);
    void (*registerStatusListener)(ArkUIDragAction* dragAction, void* userData, DragStatusCallback listener);
    void (*unregisterStatusListener)(ArkUIDragAction* dragAction);
    ArkUIDragAction* (*createDragActionWithNode)(CJMP_ArkUINodeHandle node);
    ArkUIDragAction* (*createDragActionWithContext)(ArkUIContext* context);
    void (*setDragPreview)(CJMP_ArkUINodeHandle node, void* dragPreview);
    void (*setDragEventStrictReportingEnabledWithNode)(bool enabled);
    void (*setDragEventStrictReportingEnabledWithContext)(CJMP_ArkUI_Int32 instanceId, bool enabled);
} ArkUIDragAdapterAPI;

/**
 * An API to control an implementation. When making changes modifying binary
 * layout, i.e. adding new events - increase ARKUI_NODE_API_VERSION above for binary
 * layout checks.
 */
struct CJMP_ArkUIFullNodeAPI {
    CJMP_ArkUI_Int32 version;
    void (*setCallbackMethod)(ArkUIAPICallbackMethod* method);
    const ArkUIBasicAPI* (*getBasicAPI)();
    const ArkUINodeModifiers* (*getNodeModifiers)();
    const ArkUIAnimation* (*getAnimation)();
    const ArkUINavigation* (*getNavigation)();
    const ArkUIGraphicsAPI* (*getGraphicsAPI)();
    const ArkUIDialogAPI* (*getDialogAPI)();
    const ArkUIExtendedNodeAPI* (*getExtendedAPI)();
    const ArkUINodeAdapterAPI* (*getNodeAdapterAPI)();
    const ArkUIDragAdapterAPI* (*getDragAdapterAPI)();
};

struct ArkUIAnyAPI {
    CJMP_ArkUI_Int32 version;
};

#ifdef __cplusplus
};
#endif

#endif // FOUNDATION_ACE_FRAMEWORKS_CORE_INTERFACES_ARKOALA_API_H

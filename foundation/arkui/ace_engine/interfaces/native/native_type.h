/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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

/**
 * @addtogroup ArkUI_NativeModule
 * @{
 *
 * @brief Provides UI capabilities of ArkUI on the native side, such as UI component creation and destruction,
 * tree node operations, attribute setting, and event listening.
 *
 * @since 12
 */

/**
 * @file native_type.h
 *
 * @brief Defines the common types for the native module.
 *
 * @library libace_ndk.z.so
 * @syscap SystemCapability.ArkUI.ArkUI.Full
 * @since 12
 */

#ifndef KEELS_NATIVE_TYPE_H
#define KEELS_NATIVE_TYPE_H

#include <cstdint>

#include "drawable_descriptor.h"

#define KEELS_ARKUI_EXPORT __attribute__((visibility("default")))

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Defines the ArkUI native component object.
 *
 * @since 12
 */
struct Keels_ArkUI_Node;
/**
 * @brief Defines the custom dialog box controller of ArkUI on the native side.
 *
 * @since 12
 */
struct Keels_ArkUI_NativeDialog;

/**
 * @brief Sets the size constraints of a component during component layout.
 *
 * @since 12
 */
typedef struct Keels_ArkUI_LayoutConstraint Keels_ArkUI_LayoutConstraint;

/**
 * @brief Defines the structure of the component drawing context.
 *
 * @since 12
 */
typedef struct Keels_ArkUI_DrawContext Keels_ArkUI_DrawContext;

/**
 * @brief Defines the pointer to the ArkUI native component object.
 *
 * @since 12
 */
typedef struct Keels_ArkUI_Node* Keels_ArkUI_NodeHandle;

/**
 * @brief Defines the pointer to the custom dialog box controller of ArkUI on the native side.
 *
 * @since 12
 */
typedef struct Keels_ArkUI_NativeDialog* Keels_ArkUI_NativeDialogHandle;

/**
 * @brief 提供ArkUI native UI的上下文实例对象定义。
 *
 * @since 12
 */

struct Keels_ArkUI_Context;

/**
 * @brief 定义ArkUI native UI的上下文实例对象指针定义。
 *
 * @since 12
 */
typedef struct Keels_ArkUI_Context* Keels_ArkUI_ContextHandle;

/**
 * @brief Defines the pointer type of the ArkUI native node content object.
 *
 * @since 12
 */
typedef struct Keels_ArkUI_NodeContent* Keels_ArkUI_NodeContentHandle;

/**
 * @brief Defines the event callback type.
 *
 * @since 12
 */
typedef struct {
    /** Custom type. */
    void* userData;
    /** Event callback. */
    void (*callback)(void* userData);
} Keels_ArkUI_ContextCallback;

/**
 * @brief Defines the water flow section configuration.
 *
 * @since 12
 */
typedef struct Keels_ArkUI_WaterFlowSectionOption Keels_ArkUI_WaterFlowSectionOption;

/**
 * @brief Define the configuration information of the Item within the ListitemSwipeActionOption method.
 *
 * @since 12
 */
typedef struct Keels_ArkUI_ListItemSwipeActionItem Keels_ArkUI_ListItemSwipeActionItem;

/**
 * @brief Define the configuration information for the ListitemSwipeActionOption method.
 *
 * @since 12
 */
typedef struct Keels_ArkUI_ListItemSwipeActionOption Keels_ArkUI_ListItemSwipeActionOption;

/**
 * @brief 指定设置在相对容器中子组件的对齐规则。
 *
 * @since 12
 */
typedef struct Keels_ArkUI_AlignmentRuleOption Keels_ArkUI_AlignmentRuleOption;

/**
 * @brief guideLine参数，用于定义guideline的id、方向和位置。
 *
 * @since 12
 */
typedef struct Keels_ArkUI_GuidelineOption Keels_ArkUI_GuidelineOption;

/**
 * @brief barrier参数，用于定义barrier的id、方向和生成时所依赖的组件。
 *
 * @since 12
 */
typedef struct Keels_ArkUI_BarrierOption Keels_ArkUI_BarrierOption;

/**
 * @brief Defines the navigation indicator style for the swiper.
 *
 * @since 12
 */
typedef struct Keels_ArkUI_SwiperIndicator Keels_ArkUI_SwiperIndicator;

/**
 * @brief Defines formatted string data objects supported by the text component.
 *
 * @since 12
 */
typedef struct Keels_ArkUI_StyledString Keels_ArkUI_StyledString;

/**
 * @brief Defines image animator frame infomation.
 *
 * @since 12
 */
typedef struct Keels_ArkUI_ImageAnimatorFrameInfo Keels_ArkUI_ImageAnimatorFrameInfo;

/**
 * @brief Define the ChildrenMainSize class information for a List.
 *
 * @since 12
 */
typedef struct Keels_ArkUI_ListChildrenMainSize Keels_ArkUI_ListChildrenMainSize;

/**
 * @brief Provides the number types of ArkUI in the native code.
 *
 * @since 12
 */
typedef union {
    /** Floating-point type. */
    float f32;
    /** Signed integer. */
    int32_t i32;
    /** Unsigned integer. */
    uint32_t u32;
} Keels_ArkUI_NumberValue;

/**
 * @brief Enumerates the alignment modes.
 *
 * @since 12
 */
typedef enum {
    /** Top start. */
    KEELS_ARKUI_ALIGNMENT_TOP_START = 0,
    /** Top center. */
    KEELS_ARKUI_ALIGNMENT_TOP,
    /** Top end. */
    KEELS_ARKUI_ALIGNMENT_TOP_END,
    /** Vertically centered start. */
    KEELS_ARKUI_ALIGNMENT_START,
    /** Horizontally and vertically centered. */
    KEELS_ARKUI_ALIGNMENT_CENTER,
    /** Vertically centered end. */
    KEELS_ARKUI_ALIGNMENT_END,
    /** Bottom start. */
    KEELS_ARKUI_ALIGNMENT_BOTTOM_START,
    /** Horizontally centered on the bottom. */
    KEELS_ARKUI_ALIGNMENT_BOTTOM,
    /** Bottom end. */
    KEELS_ARKUI_ALIGNMENT_BOTTOM_END,
} Keels_ArkUI_Alignment;

/**
 * @brief Enumerates the image repeat patterns.
 *
 * @since 12
 */
typedef enum {
    /** The image is not repeatedly drawn. */
    KEELS_ARKUI_IMAGE_REPEAT_NONE = 0,
    /** The image is repeatedly drawn only along the x-axis. */
    KEELS_ARKUI_IMAGE_REPEAT_X,
    /** The image is repeatedly drawn only along the y-axis. */
    KEELS_ARKUI_IMAGE_REPEAT_Y,
    /** The image is repeatedly drawn along both axes. */
    KEELS_ARKUI_IMAGE_REPEAT_XY,
} Keels_ArkUI_ImageRepeat;

/**
 * @brief Enumerates the font styles.
 *
 * @since 12
 */
typedef enum {
    /** Standard font style. */
    KEELS_ARKUI_FONT_STYLE_NORMAL = 0,
    /** Italic font style. */
    KEELS_ARKUI_FONT_STYLE_ITALIC
} Keels_ArkUI_FontStyle;

/**
 * @brief Enumerates the font weights.
 *
 * @since 12
 */
typedef enum {
    /** 100 */
    KEELS_ARKUI_FONT_WEIGHT_W100 = 0,
    /** 200 */
    KEELS_ARKUI_FONT_WEIGHT_W200,
    /** 300 */
    KEELS_ARKUI_FONT_WEIGHT_W300,
    /** 400 */
    KEELS_ARKUI_FONT_WEIGHT_W400,
    /** 500 */
    KEELS_ARKUI_FONT_WEIGHT_W500,
    /** 600 */
    KEELS_ARKUI_FONT_WEIGHT_W600,
    /** 700 */
    KEELS_ARKUI_FONT_WEIGHT_W700,
    /** 800 */
    KEELS_ARKUI_FONT_WEIGHT_W800,
    /** 900 */
    KEELS_ARKUI_FONT_WEIGHT_W900,
    /** The font weight is bold. */
    KEELS_ARKUI_FONT_WEIGHT_BOLD,
    /** The font weight is normal. */
    KEELS_ARKUI_FONT_WEIGHT_NORMAL,
    /** The font weight is bolder. */
    KEELS_ARKUI_FONT_WEIGHT_BOLDER,
    /** The font weight is lighter. */
    KEELS_ARKUI_FONT_WEIGHT_LIGHTER,
    /** The font weight is medium. */
    KEELS_ARKUI_FONT_WEIGHT_MEDIUM,
    /** The font weight is normal. */
    KEELS_ARKUI_FONT_WEIGHT_REGULAR,
} Keels_ArkUI_FontWeight;

/**
 * @brief Enumerates the text alignment mode.
 *
 * @since 12
 */
typedef enum {
    /** Aligned with the start. */
    KEELS_ARKUI_TEXT_ALIGNMENT_START = 0,
    /** Horizontally centered. */
    KEELS_ARKUI_TEXT_ALIGNMENT_CENTER,
    /** Aligned with the end. */
    KEELS_ARKUI_TEXT_ALIGNMENT_END,
    /** Aligned with both margins. */
    KEELS_ARKUI_TEXT_ALIGNMENT_JUSTIFY,
} Keels_ArkUI_TextAlignment;

/**
 * @brief Enumerates the types of the Enter key for a single-line text box.
 *
 * @since 12
 */
typedef enum {
    /** The Enter key is labeled "Go." */
    KEELS_ARKUI_ENTER_KEY_TYPE_GO = 2,
    /** The Enter key is labeled "Search." */
    KEELS_ARKUI_ENTER_KEY_TYPE_SEARCH = 3,
    /** The Enter key is labeled "Send." */
    KEELS_ARKUI_ENTER_KEY_TYPE_SEND,
    /** The Enter key is labeled "Next." */
    KEELS_ARKUI_ENTER_KEY_TYPE_NEXT,
    /** The Enter key is labeled "Done." */
    KEELS_ARKUI_ENTER_KEY_TYPE_DONE,
    /** The Enter key is labeled "Previous." */
    KEELS_ARKUI_ENTER_KEY_TYPE_PREVIOUS,
    /** The Enter key is labeled "New Line." */
    KEELS_ARKUI_ENTER_KEY_TYPE_NEW_LINE,
} Keels_ArkUI_EnterKeyType;

/**
 * @brief Enumerates the text input types.
 *
 * @since 12
 */
typedef enum {
    /** Normal input mode. */
    KEELS_ARKUI_TEXTINPUT_TYPE_NORMAL = 0,
    /** Number input mode. */
    KEELS_ARKUI_TEXTINPUT_TYPE_NUMBER = 2,
    /** Phone number input mode. */
    KEELS_ARKUI_TEXTINPUT_TYPE_PHONE_NUMBER = 3,
    /** Email address input mode. */
    KEELS_ARKUI_TEXTINPUT_TYPE_EMAIL = 5,
    /** Password input mode. */
    KEELS_ARKUI_TEXTINPUT_TYPE_PASSWORD = 7,
    /** Numeric password input mode. */
    KEELS_ARKUI_TEXTINPUT_TYPE_NUMBER_PASSWORD = 8,
    /** Lock screen password input mode. */
    KEELS_ARKUI_TEXTINPUT_TYPE_SCREEN_LOCK_PASSWORD = 9,
    /** Username input mode. */
    KEELS_ARKUI_TEXTINPUT_TYPE_USER_NAME = 10,
    /** New password input mode. */
    KEELS_ARKUI_TEXTINPUT_TYPE_NEW_PASSWORD = 11,
    /** Number input mode with a decimal point. */
    KEELS_ARKUI_TEXTINPUT_TYPE_NUMBER_DECIMAL = 12,
} Keels_ArkUI_TextInputType;

/**
 * @brief Enumerates the text box types.
 *
 * @since 12
 */
typedef enum {
    /** Normal input mode. */
    KEELS_ARKUI_TEXTAREA_TYPE_NORMAL = 0,
    /** Number input mode. */
    KEELS_ARKUI_TEXTAREA_TYPE_NUMBER = 2,
    /** Phone number input mode. */
    KEELS_ARKUI_TEXTAREA_TYPE_PHONE_NUMBER = 3,
    /** Email address input mode. */
    KEELS_ARKUI_TEXTAREA_TYPE_EMAIL = 5,
} Keels_ArkUI_TextAreaType;

/**
 * @brief Enumerates the styles of the Cancel button.
 *
 * @since 12
 */
typedef enum {
    /** The Cancel button is always displayed. */
    KEELS_ARKUI_CANCELBUTTON_STYLE_CONSTANT = 0,
    /** The Cancel button is always hidden. */
    KEELS_ARKUI_CANCELBUTTON_STYLE_INVISIBLE,
    /** The Cancel button is displayed when there is text input. */
    KEELS_ARKUI_CANCELBUTTON_STYLE_INPUT,
} Keels_ArkUI_CancelButtonStyle;

/**
 * @brief Enumerates the types of the <b><XComponent></b> component.
 *
 * @since 12
 */
typedef enum {
    /** The custom content of EGL/OpenGL ES and media data is displayed individually on the screen. */
    KEELSCOMPONENT_TYPE_SURFACE = 0,
    /** The custom content of EGL/OpenGL ES and media data is grouped and displayed together with content
     * of the component.
     */
    KEELSCOMPONENT_TYPE_TEXTURE = 2,
} KeelsComponentType;

/**
 * @brief Enumerates the styles of the progress indicator.
 *
 * @since 12
 */
typedef enum {
    /** Linear style. */
    KEELS_ARKUI_PROGRESS_TYPE_LINEAR = 0,
    /** Indeterminate ring style. */
    KEELS_ARKUI_PROGRESS_TYPE_RING,
    /** Eclipse style. */
    KEELS_ARKUI_PROGRESS_TYPE_ECLIPSE,
    /** Determinate ring style. */
    KEELS_ARKUI_PROGRESS_TYPE_SCALE_RING,
    /** Capsule style. */
    KEELS_ARKUI_PROGRESS_TYPE_CAPSULE,
} Keels_ArkUI_ProgressType;

/**
 * @brief Enumerates the text decoration types.
 *
 * @since 12
 */
typedef enum {
    /** No text decoration. */
    KEELS_ARKUI_TEXT_DECORATION_TYPE_NONE = 0,
    /** Line under the text. */
    KEELS_ARKUI_TEXT_DECORATION_TYPE_UNDERLINE,
    /** Line over the text. */
    KEELS_ARKUI_TEXT_DECORATION_TYPE_OVERLINE,
    /** Line through the text. */
    KEELS_ARKUI_TEXT_DECORATION_TYPE_LINE_THROUGH,
} Keels_ArkUI_TextDecorationType;

/**
 * @brief Enumerates the text decoration styles.
 *
 * @since 12
 */
typedef enum {
    /** Single solid line. */
    KEELS_ARKUI_TEXT_DECORATION_STYLE_SOLID = 0,
    /** Double solid line. */
    KEELS_ARKUI_TEXT_DECORATION_STYLE_DOUBLE,
    /** Dotted line. */
    KEELS_ARKUI_TEXT_DECORATION_STYLE_DOTTED,
    /** Dashed line. */
    KEELS_ARKUI_TEXT_DECORATION_STYLE_DASHED,
    /** Wavy line. */
    KEELS_ARKUI_TEXT_DECORATION_STYLE_WAVY,
} Keels_ArkUI_TextDecorationStyle;

/**
 * @brief Enumerates the text cases.
 *
 * @since 12
 */
typedef enum {
    /** The original case of the text is retained. */
    KEELS_ARKUI_TEXT_CASE_NORMAL = 0,
    /** All letters in the text are in lowercase. */
    KEELS_ARKUI_TEXT_CASE_LOWER,
    /** All letters in the text are in uppercase. */
    KEELS_ARKUI_TEXT_CASE_UPPER,
} Keels_ArkUI_TextCase;

/**
 * @brief Enumerates the text copy and paste modes.
 *
 * @since 12
 */
typedef enum {
    /** Copy is not allowed. */
    KEELS_ARKUI_COPY_OPTIONS_NONE = 0,
    /** Intra-application copy is allowed. */
    KEELS_ARKUI_COPY_OPTIONS_IN_APP,
    /** Intra-device copy is allowed. */
    KEELS_ARKUI_COPY_OPTIONS_LOCAL_DEVICE,
    /** Cross-device copy is allowed. */
    KEELS_ARKUI_COPY_OPTIONS_CROSS_DEVICE,
} Keels_ArkUI_CopyOptions;

/**
 * @brief Enumerates the shadow types.
 *
 * @since 12
 */
typedef enum {
    /** Color. */
    KEELS_ARKUI_SHADOW_TYPE_COLOR = 0,
    /** Blur. */
    KEELS_ARKUI_SHADOW_TYPE_BLUR
} Keels_ArkUI_ShadowType;

/**
 * @brief Enumerates the types of the text picker.
 *
 * @since 12
 */
typedef enum {
    /** Single-column text picker. */
    KEELS_ARKUI_TEXTPICKER_RANGETYPE_SINGLE = 0,
    /** Multi-column text picker. */
    KEELS_ARKUI_TEXTPICKER_RANGETYPE_MULTI,
    /** Single-column text picker with image resources. */
    KEELS_ARKUI_TEXTPICKER_RANGETYPE_RANGE_CONTENT,
    /** Interconnected multi-column text picker. */
    KEELS_ARKUI_TEXTPICKER_RANGETYPE_CASCADE_RANGE_CONTENT,
} Keels_ArkUI_TextPickerRangeType;

/**
 * @brief Defines the input structure of the single-column text picker with image resources.
 *
 * @since 12
 */
typedef struct {
    /** Image resource. */
    const char* icon;
    /** Text information. */
    const char* text;
} Keels_ARKUI_TextPickerRangeContent;

/**
 * @brief Defines the input structure of the interconnected multi-column text picker.
 *
 * @since 12
 */
typedef struct {
    /** Text information. */
    const char* text;
    /** Interconnected data. */
    const Keels_ARKUI_TextPickerRangeContent* children;
    /** Size of the interconnected data array. */
    int32_t size;
} Keels_ARKUI_TextPickerCascadeRangeContent;

/**
 * @brief 定义无障碍复选框状态类型枚举值。
 *
 * @since 12
 */
typedef enum {
    /** 复选框未被选中。*/
    KEELS_ARKUI_ACCESSIBILITY_UNCHECKED = 0,
    /** 复选框被选中。*/
    KEELS_ARKUI_ACCESSIBILITY_CHECKED,
} Keels_ArkUI_AccessibilityCheckedState;

/**
 * @brief Define accessible action types.
 *
 * @since 12
 */
typedef enum {
    /** click action. */
    KEELS_ARKUI_ACCESSIBILITY_ACTION_CLICK = 1 << 0,
    /** long click action. */
    KEELS_ARKUI_ACCESSIBILITY_ACTION_LONG_CLICK = 1 << 1,
    /** cut action. */
    KEELS_ARKUI_ACCESSIBILITY_ACTION_CUT = 1 << 2,
    /** copy action. */
    KEELS_ARKUI_ACCESSIBILITY_ACTION_COPY = 1 << 3,
    /** paste action. */
    KEELS_ARKUI_ACCESSIBILITY_ACTION_PASTE = 1 << 4,
} Keels_ArkUI_AccessibilityActionType;

/**
 * @brief 定义组件无障碍状态。
 *
 * @since 12
 */
typedef struct Keels_ArkUI_AccessibilityState Keels_ArkUI_AccessibilityState;

/**
 * @brief 定义组件无障碍信息值。
 *
 * @since 12
 */
typedef struct Keels_ArkUI_AccessibilityValue Keels_ArkUI_AccessibilityValue;

/**
 * @brief Enumerates the effects used at the edges of the component when the boundary of the
 * scrollable content is reached.
 *
 * @since 12
 */
typedef enum {
    /** Spring effect. When at one of the edges, the component can move beyond the bounds based on the
     * initial speed or through touches, and produces a bounce effect when the user releases their finger.
     */
    KEELS_ARKUI_EDGE_EFFECT_SPRING = 0,
    /** Fade effect. When at one of the edges, the component produces a fade effect. */
    KEELS_ARKUI_EDGE_EFFECT_FADE,
    /** No effect after the scrollbar is moved to the edge. */
    KEELS_ARKUI_EDGE_EFFECT_NONE,
} Keels_ArkUI_EdgeEffect;

/**
 * @brief Enumerates the scroll directions for the <b><Scroll></b> component.
 *
 * @since 12
 */
typedef enum {
    /** Only vertical scrolling is supported. */
    KEELS_ARKUI_SCROLL_DIRECTION_VERTICAL = 0,
    /** Only horizontal scrolling is supported. */
    KEELS_ARKUI_SCROLL_DIRECTION_HORIZONTAL,
    /** Scrolling is not allowed. */
    KEELS_ARKUI_SCROLL_DIRECTION_NONE = 3,
} Keels_ArkUI_ScrollDirection;

/**
 * @brief Enumerates the alignment modes of list items when scrolling ends.
 *
 * @since 12
 */
typedef enum {
    /** No alignment. This is the default value. */
    KEELS_ARKUI_SCROLL_SNAP_ALIGN_NONE = 0,
    /** The first item in the view is aligned at the start of the list. */
    KEELS_ARKUI_SCROLL_SNAP_ALIGN_START,
    /** The middle items in the view are aligned in the center of the list. */
    KEELS_ARKUI_SCROLL_SNAP_ALIGN_CENTER,
    /** The last item in the view is aligned at the end of the list. */
    KEELS_ARKUI_SCROLL_SNAP_ALIGN_END,
} Keels_ArkUI_ScrollSnapAlign;

/**
 * @brief Enumerates the scrollbar display modes.
 *
 * @since 12
 */
typedef enum {
    /** Hide. */
    KEELS_ARKUI_SCROLL_BAR_DISPLAY_MODE_OFF = 0,
    /** Display on demand (displays when the screen is touched and disappears after 2s). */
    KEELS_ARKUI_SCROLL_BAR_DISPLAY_MODE_AUTO,
    /** Always display. */
    KEELS_ARKUI_SCROLL_BAR_DISPLAY_MODE_ON,
} Keels_ArkUI_ScrollBarDisplayMode;

/**
 * @brief Enumerates the scroll directions for the <b><List></b> component.
 *
 * @since 12
 */
typedef enum {
    /** Only vertical scrolling is supported. */
    KEELS_ARKUI_AXIS_VERTICAL = 0,
    /** Only horizontal scrolling is supported. */
    KEELS_ARKUI_AXIS_HORIZONTAL,
} Keels_ArkUI_Axis;

/**
 * @brief Enumerates the modes for pinning the header to the top or the footer to the bottom.
 *
 * @since 12
 */
typedef enum {
    /** In the list item group, the header is not pinned to the top, and the footer is not pinned to the bottom. */
    KEELS_ARKUI_STICKY_STYLE_NONE = 0,
    /** In the list item group, the header is pinned to the top, and the footer is not pinned to the bottom. */
    KEELS_ARKUI_STICKY_STYLE_HEADER = 1,
    /** In the list item group, the footer is pinned to the bottom, and the header is not pinned to the top. */
    KEELS_ARKUI_STICKY_STYLE_FOOTER = 2,
    /** In the list item group, the footer is pinned to the bottom, and the header is pinned to the top. */
    KEELS_ARKUI_STICKY_STYLE_BOTH = 3,
} Keels_ArkUI_StickyStyle;

/**
 * @brief Enumerates the border styles.
 *
 * @since 12
 */
typedef enum {
    /** Solid border. */
    KEELS_ARKUI_BORDER_STYLE_SOLID = 0,
    /** Dashed border. */
    KEELS_ARKUI_BORDER_STYLE_DASHED,
    /** Dotted border. */
    KEELS_ARKUI_BORDER_STYLE_DOTTED,
} Keels_ArkUI_BorderStyle;

/**
 * @brief Enumerates the hit test modes.
 *
 * @since 12
 */
typedef enum {
    /** Both the node and its child node respond to the hit test of a touch event,
     * but its sibling node is blocked from the hit test.
     */
    KEELS_ARKUI_HIT_TEST_MODE_DEFAULT = 0,
    /** The node responds to the hit test of a touch event, but its child node and sibling node are blocked from
     * the hit test.
     */
    KEELS_ARKUI_HIT_TEST_MODE_BLOCK,
    /** Both the node and its child node respond to the hit test of a touch event, and its sibling node is also
     * considered during the hit test.
     */
    KEELS_ARKUI_HIT_TEST_MODE_TRANSPARENT,
    /** The node does not respond to the hit test of a touch event. */
    KEELS_ARKUI_HIT_TEST_MODE_NONE
} Keels_ArkUI_HitTestMode;

/**
 * @brief Enumerates the shadow styles.
 *
 * @since 12
 */
typedef enum {
    /** Mini shadow. */
    KEELS_ARKUI_SHADOW_STYLE_OUTER_DEFAULT_XS = 0,
    /** Little shadow. */
    KEELS_ARKUI_SHADOW_STYLE_OUTER_DEFAULT_SM,
    /** Medium shadow. */
    KEELS_ARKUI_SHADOW_STYLE_OUTER_DEFAULT_MD,
    /** Large shadow. */
    KEELS_ARKUI_SHADOW_STYLE_OUTER_DEFAULT_LG,
    /** Floating small shadow. */
    KEELS_ARKUI_SHADOW_STYLE_OUTER_FLOATING_SM,
    /** Floating medium shadow. */
    KEELS_ARKUI_SHADOW_STYLE_OUTER_FLOATING_MD,
} Keels_ArkUI_ShadowStyle;

/**
 * @brief Enumerates the animation curves.
 *
 * @since 12
 */
typedef enum {
    /** The animation speed keeps unchanged. */
    KEELS_ARKUI_CURVE_LINEAR = 0,
    /** The animation starts slowly, accelerates, and then slows down towards the end. */
    KEELS_ARKUI_CURVE_EASE,
    /** The animation starts at a low speed and then picks up speed until the end. */
    KEELS_ARKUI_CURVE_EASE_IN,
    /** The animation ends at a low speed. */
    KEELS_ARKUI_CURVE_EASE_OUT,
    /** The animation starts and ends at a low speed. */
    KEELS_ARKUI_CURVE_EASE_IN_OUT,
    /** The animation uses the standard curve */
    KEELS_ARKUI_CURVE_FAST_OUT_SLOW_IN,
    /** The animation uses the deceleration curve. */
    KEELS_ARKUI_CURVE_LINEAR_OUT_SLOW_IN,
    /** The animation uses the acceleration curve. */
    KEELS_ARKUI_CURVE_FAST_OUT_LINEAR_IN,
    /** The animation uses the extreme deceleration curve. */
    KEELS_ARKUI_CURVE_EXTREME_DECELERATION,
    /** The animation uses the sharp curve. */
    KEELS_ARKUI_CURVE_SHARP,
    /** The animation uses the rhythm curve. */
    KEELS_ARKUI_CURVE_RHYTHM,
    /** The animation uses the smooth curve. */
    KEELS_ARKUI_CURVE_SMOOTH,
    /** The animation uses the friction curve */
    KEELS_ARKUI_CURVE_FRICTION,
} Keels_ArkUI_AnimationCurve;

/**
 * @brief Enumerates arrow styles of the navigation point indicator.
 *
 * @since 12
 */
typedef enum {
    /** The arrow is not displayed for the navigation point indicator. */
    KEELS_ARKUI_SWIPER_ARROW_HIDE = 0,
    /** The arrow is displayed for the navigation point indicator. */
    KEELS_ARKUI_SWIPER_ARROW_SHOW,
    /** The arrow is displayed only when the mouse pointer hovers over the navigation point indicator. */
    KEELS_ARKUI_SWIPER_ARROW_SHOW_ON_HOVER,
} Keels_ArkUI_SwiperArrow;

/**
 * @brief Nested scrolling mode for Swiper components and parent components.
 *
 * @since 12
 */
typedef enum {
    /** Swiper only scrolls on its own and is not linked to its parent component. */
    KEELS_ARKUI_SWIPER_NESTED_SRCOLL_SELF_ONLY = 0,
    /** The Swiper itself scrolls first, and the parent component scrolls after it reaches the edge. After the parent
     * component scrolls to the edge, if the parent component has an edge effect, the parent component triggers the edge
     * effect; otherwise, the Swiper triggers the edge effect. */
    KEELS_ARKUI_SWIPER_NESTED_SRCOLL_SELF_FIRST,
} Keels_ArkUI_SwiperNestedScrollMode;

/**
 * @brief Enumerates the accessibility modes.
 *
 * @since 12
 */
typedef enum {
    /** Whether the component can be identified by the accessibility service is dependent on the component. */
    KEELS_ARKUI_ACCESSIBILITY_MODE_AUTO = 0,
    /** The component can be identified by the accessibility service. */
    KEELS_ARKUI_ACCESSIBILITY_MODE_ENABLED,
    /** The component cannot be identified by the accessibility service. */
    KEELS_ARKUI_ACCESSIBILITY_MODE_DISABLED,
    /** The component and all its child components cannot be identified by the accessibility service. */
    KEELS_ARKUI_ACCESSIBILITY_MODE_DISABLED_FOR_DESCENDANTS,
} Keels_ArkUI_AccessibilityMode;

/**
 * @brief Defines whether copy and paste is allowed for text content.
 *
 * @since 12
 */
typedef enum {
    /** Copy is not allowed. */
    KEELS_ARKUI_TEXT_COPY_OPTIONS_NONE = 0,
    /** Intra-application copy is allowed. */
    KEELS_ARKUI_TEXT_COPY_OPTIONS_IN_APP,
    /** Intra-device copy is allowed. */
    KEELS_ARKUI_TEXT_COPY_OPTIONS_LOCAL_DEVICE,
    /** Cross-device copy is allowed. */
    KEELS_ARKUI_TEXT_COPY_OPTIONS_CROSS_DEVICE,
} Keels_ArkUI_TextCopyOptions;

/**
 * @brief Defines how the adaptive height is determined for the text.
 *
 * @since 12
 */
typedef enum {
    /** Prioritize the <b>maxLines</b> settings. */
    KEELS_ARKUI_TEXT_HEIGHT_ADAPTIVE_POLICY_MAX_LINES_FIRST = 0,
    /** Prioritize the <b>minFontSize</b> settings. */
    KEELS_ARKUI_TEXT_HEIGHT_ADAPTIVE_POLICY_MIN_FONT_SIZE_FIRST,
    /** Prioritize the layout constraint settings in terms of height. */
    KEELS_ARKUI_TEXT_HEIGHT_ADAPTIVE_POLICY_LAYOUT_CONSTRAINT_FIRST,
} Keels_ArkUI_TextHeightAdaptivePolicy;

/**
 * @brief Defines nested scrolling options.
 *
 * @since 12
 */
typedef enum {
    /** The scrolling is contained within the component, and no scroll chaining occurs, that is, the parent component
     * does not scroll when the component scrolling reaches the boundary.
     */
    KEELS_ARKUI_SCROLL_NESTED_MODE_SELF_ONLY = 0,
    /** The component scrolls first, and when it hits the boundary, the parent component scrolls.
     * When the parent component hits the boundary, its edge effect is displayed. If no edge effect is specified for
     * the parent component, the edge effect of the child component is displayed instead.
     */
    KEELS_ARKUI_SCROLL_NESTED_MODE_SELF_FIRST,
    /** The parent component scrolls first, and when it hits the boundary, the component scrolls.
     * When the component hits the boundary, its edge effect is displayed. If no edge effect is specified for the
     * component, the edge effect of the parent component is displayed instead.
     */
    KEELS_ARKUI_SCROLL_NESTED_MODE_PARENT_FIRST,
    /** The component and its parent component scroll at the same time. When both the component and its parent component
     * hit the boundary, the edge effect of the component is displayed. If no edge effect is specified for the
     * component, the edge effect of the parent component is displayed instead.
     */
    KEELS_ARKUI_SCROLL_NESTED_MODE_PARALLEL,
} Keels_ArkUI_ScrollNestedMode;

/**
 * @brief Defines the edge to which the component scrolls.
 *
 * @since 12
 */
typedef enum {
    /** Top edge in the vertical direction. */
    KEELS_ARKUI_SCROLL_EDGE_TOP = 0,
    /** Bottom edge in the vertical direction. */
    KEELS_ARKUI_SCROLL_EDGE_BOTTOM,
    /** Start position in the horizontal direction. */
    KEELS_ARKUI_SCROLL_EDGE_START,
    /** End position in the horizontal direction. */
    KEELS_ARKUI_SCROLL_EDGE_END,
} Keels_ArkUI_ScrollEdge;

/**
 * @brief Alignment when scrolling to specific items.
 *
 * @since 12
 */
typedef enum {
    /** Align the head. Align the head of the specified item with the head of the container.*/
    KEELS_ARKUI_SCROLL_ALIGNMENT_START = 0,
    /** Center alignment. Align the axis direction of the specified item to the center of the container.*/
    KEELS_ARKUI_SCROLL_ALIGNMENT_CENTER,
    /** Tail alignment. Align the tail of the specified item with the tail of the container.*/
    KEELS_ARKUI_SCROLL_ALIGNMENT_END,
    /** Automatic alignment. If the specified item is completely in the display area, no adjustments will be made.
     * Otherwise, according to the principle of the shortest sliding distance, align the head or tail of the specified
     * item with the container, so that the specified item is completely in the display area.*/
    KEELS_ARKUI_SCROLL_ALIGNMENT_AUTO,
    /** None alignment. Use default alignment by default*/
    KEELS_ARKUI_SCROLL_ALIGNMENT_NONE,
} Keels_ArkUI_ScrollAlignment;

/**
 * @brief Define the current scrolling state.
 *
 * @since 12
 */
typedef enum {
    /** Idle state. Trigger when using the method provided by the controller to control scrolling, and trigger when
     * dragging the scroll bar to scroll.*/
    KEELS_ARKUI_SCROLL_STATE_IDLE = 0,
    /** Scroll state. Triggered when dragging the container with fingers to scroll.*/
    KEELS_ARKUI_SCROLL_STATE_SCROLL,
    /** Inertial rolling state. Triggered when inertia rolling and bouncing back to the edge are performed after
     * releasing the hand quickly.*/
    KEELS_ARKUI_SCROLL_STATE_FLING,
} Keels_ArkUI_ScrollState;

/**
 * @brief Enumerates the types of the slider in the block direction.
 *
 * @since 12
 */
typedef enum {
    /** Round slider. */
    KEELS_ARKUI_SLIDER_BLOCK_STYLE_DEFAULT = 0,
    /** Slider with an image background. */
    KEELS_ARKUI_SLIDER_BLOCK_STYLE_IMAGE,
    /** Slider in a custom shape. */
    KEELS_ARKUI_SLIDER_BLOCK_STYLE_SHAPE,
} Keels_ArkUI_SliderBlockStyle;

/**
 * @brief Enumerates the scroll directions of the slider.
 *
 * @since 12
 */
typedef enum {
    /** Vertical direction. */
    KEELS_ARKUI_SLIDER_DIRECTION_VERTICAL = 0,
    /** Horizontal direction. */
    KEELS_ARKUI_SLIDER_DIRECTION_HORIZONTAL,
} Keels_ArkUI_SliderDirection;

/**
 * @brief Enumerates the slider styles.
 *
 * @since 12
 */
typedef enum {
    /** The slider is on the slider track. */
    KEELS_ARKUI_SLIDER_STYLE_OUT_SET = 0,
    /** The slider is in the slider track. */
    KEELS_ARKUI_SLIDER_STYLE_IN_SET,
    /** No slider. */
    KEELS_ARKUI_SLIDER_STYLE_NONE,
} Keels_ArkUI_SliderStyle;

/**
 * @brief Enumerates the shapes of the check box
 *
 * @since 12
 */
typedef enum {
    /** Circle. */
    KEELS_ARKUI_CHECKBOX_SHAPE_CIRCLE = 0,
    /** Rounded square. */
    KEELS_ARKUI_CHECKBOX_SHAPE_ROUNDED_SQUARE,
} Keels_ArkUI_CheckboxShape;

/**
 * @brief Enumerates the animation playback modes.
 *
 * @since 12
 */
typedef enum {
    /** The animation is played forwards. */
    KEELS_ARKUI_ANIMATION_PLAY_MODE_NORMAL = 0,
    /** The animation is played reversely. */
    KEELS_ARKUI_ANIMATION_PLAY_MODE_REVERSE,
    /** The animation is played normally for an odd number of times (1, 3, 5...) and reversely for an even number of
     * times (2, 4, 6...).
     */
    KEELS_ARKUI_ANIMATION_PLAY_MODE_ALTERNATE,
    /** The animation is played reversely for an odd number of times (1, 3, 5...) and normally for an even number of
     * times (2, 4, 6...).
     */
    KEELS_ARKUI_ANIMATION_PLAY_MODE_ALTERNATE_REVERSE,
} Keels_ArkUI_AnimationPlayMode;

/**
 * @brief Defines the image size.
 *
 * @since 12
 */
typedef enum {
    /** The original image aspect ratio is retained. */
    KEELS_ARKUI_IMAGE_SIZE_AUTO = 0,
    /** Default value. The image is scaled with its aspect ratio retained for both sides to be greater than or equal to
     * the display boundaries.
     */
    KEELS_ARKUI_IMAGE_SIZE_COVER,
    /** The image is scaled with its aspect ratio retained for the content to be completely displayed within the
     * display boundaries.
     */
    KEELS_ARKUI_IMAGE_SIZE_CONTAIN,
} Keels_ArkUI_ImageSize;

/**
 * @brief Enumerates the adaptive color modes.
 *
 * @since 12
 */
typedef enum {
    /** Adaptive color mode is not used. */
    KEELS_ARKUI_ADAPTIVE_COLOR_DEFAULT = 0,
    /** Adaptive color mode is used. */
    KEELS_ARKUI_ADAPTIVE_COLOR_AVERAGE,
} Keels_ArkUI_AdaptiveColor;

/**
 * @brief Enumerates the color modes.
 *
 * @since 12
 */
typedef enum {
    /** Following the system color mode. */
    KEELS_ARKUI_COLOR_MODE_SYSTEM = 0,
    /** Light color mode. */
    KEELS_ARKUI_COLOR_MODE_LIGHT,
    /** Dark color mode. */
    KEELS_ARKUI_COLOR_MODE_DARK,
} Keels_ArkUI_ColorMode;

/**
 * @brief Enumerates the system color modes.
 *
 * @since 12
 */
typedef enum {
    /** Light color mode. */
    KEELS_ARKUI_SYSTEM_COLOR_MODE_LIGHT = 0,
    /** Dark color mode. */
    KEELS_ARKUI_SYSTEM_COLOR_MODE_DARK,
} Keels_ArkUI_SystemColorMode;

/**
 * @brief Enumerates the blur styles.
 *
 * @since 12
 */
typedef enum {
    /** Thin material. */
    KEELS_ARKUI_BLUR_STYLE_THIN = 0,
    /** Regular material. */
    KEELS_ARKUI_BLUR_STYLE_REGULAR,
    /** Thick material. */
    KEELS_ARKUI_BLUR_STYLE_THICK,
    /** Material that creates the minimum depth of field effect. */
    KEELS_ARKUI_BLUR_STYLE_BACKGROUND_THIN,
    /** Material that creates a medium shallow depth of field effect. */
    KEELS_ARKUI_BLUR_STYLE_BACKGROUND_REGULAR,
    /** Material that creates a high shallow depth of field effect. */
    KEELS_ARKUI_BLUR_STYLE_BACKGROUND_THICK,
    /** Material that creates the maximum depth of field effect. */
    KEELS_ARKUI_BLUR_STYLE_BACKGROUND_ULTRA_THICK,
    /** No blur. */
    KEELS_ARKUI_BLUR_STYLE_NONE,
    /** Component ultra-thin material. */
    KEELS_ARKUI_BLUR_STYLE_COMPONENT_ULTRA_THIN,
    /** Component thin material. */
    KEELS_ARKUI_BLUR_STYLE_COMPONENT_THIN,
    /** Component regular material. */
    KEELS_ARKUI_BLUR_STYLE_COMPONENT_REGULAR,
    /** Component thick material. */
    KEELS_ARKUI_BLUR_STYLE_COMPONENT_THICK,
    /** Component ultra-thick material. */
    KEELS_ARKUI_BLUR_STYLE_COMPONENT_ULTRA_THICK,
} Keels_ArkUI_BlurStyle;

/**
 * @brief Enumerates the vertical alignment modes.
 *
 * @since 12
 */
typedef enum {
    /** Top aligned. */
    KEELS_ARKUI_VERTICAL_ALIGNMENT_TOP = 0,
    /** Center aligned. This is the default alignment mode. */
    KEELS_ARKUI_VERTICAL_ALIGNMENT_CENTER,
    /** Bottom aligned. */
    KEELS_ARKUI_VERTICAL_ALIGNMENT_BOTTOM,
} Keels_ArkUI_VerticalAlignment;

/**
 * @brief Enumerates the alignment mode in the horizontal direction.
 *
 * @since 12
 */
typedef enum {
    /** Aligned with the start edge in the same direction as the language in use. */
    KEELS_ARKUI_HORIZONTAL_ALIGNMENT_START = 0,
    /** Center aligned. This is the default alignment mode. */
    KEELS_ARKUI_HORIZONTAL_ALIGNMENT_CENTER,
    /** Aligned with the end edge in the same direction as the language in use. */
    KEELS_ARKUI_HORIZONTAL_ALIGNMENT_END,
} Keels_ArkUI_HorizontalAlignment;

/**
 * @brief Enumerates the display modes when the text is too long.
 *
 * @since 12
 */
typedef enum {
    /** Extra-long text is not clipped. */
    KEELS_ARKUI_TEXT_OVERFLOW_NONE = 0,
    /** Extra-long text is clipped. */
    KEELS_ARKUI_TEXT_OVERFLOW_CLIP,
    /** An ellipsis (...) is used to represent text overflow. */
    KEELS_ARKUI_TEXT_OVERFLOW_ELLIPSIS,
    /** Text continuously scrolls when text overflow occurs. */
    KEELS_ARKUI_TEXT_OVERFLOW_MARQUEE,
} Keels_ArkUI_TextOverflow;

/**
 * @brief Enumerates the alignment mode of the image with the text.
 *
 * @since 12
 */
typedef enum {
    /** The image is bottom aligned with the text baseline. */
    KEELS_ARKUI_IMAGE_SPAN_ALIGNMENT_BASELINE = 0,
    /** The image is bottom aligned with the text. */
    KEELS_ARKUI_IMAGE_SPAN_ALIGNMENT_BOTTOM,
    /** The image is centered aligned with the text. */
    KEELS_ARKUI_IMAGE_SPAN_ALIGNMENT_CENTER,
    /** The image is top aligned with the text. */
    KEELS_ARKUI_IMAGE_SPAN_ALIGNMENT_TOP,
} Keels_ArkUI_ImageSpanAlignment;

/**
 * @brief Defines how the image is resized to fit its container.
 *ImageSpanAlignment
 * @since 12
 */
typedef enum {
    /** The image is scaled with its aspect ratio retained for the content to be completely displayed within the
     * display boundaries.
     */
    KEELS_ARKUI_OBJECT_FIT_CONTAIN = 0,
    /** The image is scaled with its aspect ratio retained for both sides to be greater than or equal to the
     * display boundaries.
     */
    KEELS_ARKUI_OBJECT_FIT_COVER,
    /** The image is scaled automatically to fit the display area. */
    KEELS_ARKUI_OBJECT_FIT_AUTO,
    /** The image is scaled to fill the display area, and its aspect ratio is not retained. */
    KEELS_ARKUI_OBJECT_FIT_FILL,
    /** The image content is displayed with its aspect ratio retained. The size is smaller than or equal to the
     * original size.
     */
    KEELS_ARKUI_OBJECT_FIT_SCALE_DOWN,
    /** The original size is retained. */
    AKEELS_RKUI_OBJECT_FIT_NONE,
    /** Not resized, the image is aligned with the start edge of the top of the container. */
    KEELS_ARKUI_OBJECT_FIT_NONE_AND_ALIGN_TOP_START,
    /** Not resized, the image is horizontally centered at the top of the container. */
    KEELS_ARKUI_OBJECT_FIT_NONE_AND_ALIGN_TOP,
    /** Not resized, the image is aligned with the end edge at the top of the container. */
    KEELS_ARKUI_OBJECT_FIT_NONE_AND_ALIGN_TOP_END,
    /** Not resized, the image is vertically centered on the start edge of the container. */
    KEELS_ARKUI_OBJECT_FIT_NONE_AND_ALIGN_START,
    /** Not resized, the image is horizontally and vertically centered in the container. */
    KEELS_ARKUI_OBJECT_FIT_NONE_AND_ALIGN_CENTER,
    /** Not resized, the image is vertically centered on the end edge of the container. */
    KEELS_ARKUI_OBJECT_FIT_NONE_AND_ALIGN_END,
    /** Not resized, the image is aligned with the start edge at the bottom of the container. */
    KEELS_ARKUI_OBJECT_FIT_NONE_AND_ALIGN_BOTTOM_START,
    /** Not resized, the image is horizontally centered at the bottom of the container. */
    KEELS_ARKUI_OBJECT_FIT_NONE_AND_ALIGN_BOTTOM,
    /** Not resized, the image is aligned with the end edge at the bottom of the container. */
    KEELS_ARKUI_OBJECT_FIT_NONE_AND_ALIGN_BOTTOM_END,
} Keels_ArkUI_ObjectFit;

/**
 * @brief Enumerates the image interpolation effect.
 *
 * @since 12
 */
typedef enum {
    /** No image interpolation. */
    KEELS_ARKUI_IMAGE_INTERPOLATION_NONE = 0,
    /** Low quality interpolation. */
    KEELS_ARKUI_IMAGE_INTERPOLATION_LOW,
    /** Medium quality interpolation. */
    KEELS_ARKUI_IMAGE_INTERPOLATION_MEDIUM,
    /** High quality interpolation. This mode produces scaled images of the highest possible quality. */
    KEELS_ARKUI_IMAGE_INTERPOLATION_HIGH,
} Keels_ArkUI_ImageInterpolation;

/**
 * @brief Enumerates the blend modes.
 *
 * @since 12
 */
typedef enum {
    /** The top image is superimposed on the bottom image without any blending. */
    KEELS_ARKUI_BLEND_MODE_NONE = 0,
    /** The target pixels covered by the source pixels are erased by being turned to completely transparent. */
    KEELS_ARKUI_BLEND_MODE_CLEAR,
    /** r = s: Only the source pixels are displayed. */
    KEELS_ARKUI_BLEND_MODE_SRC,
    /** r = d: Only the target pixels are displayed. */
    KEELS_ARKUI_BLEND_MODE_DST,
    /** r = s + (1 - sa) * d: The source pixels are blended based on opacity and cover the target pixels. */
    KEELS_ARKUI_BLEND_MODE_SRC_OVER,
    /** r = d + (1 - da) * s: The target pixels are blended based on opacity and cover on the source pixels. */
    KEELS_ARKUI_BLEND_MODE_DST_OVER,
    /** r = s * da: Only the part of the source pixels that overlap with the target pixels is displayed. */
    KEELS_ARKUI_BLEND_MODE_SRC_IN,
    /** r = d * sa: Only the part of the target pixels that overlap with the source pixels is displayed. */
    KEELS_ARKUI_BLEND_MODE_DST_IN,
    /** r = s * (1 - da): Only the part of the source pixels that do not overlap with the target pixels is displayed. */
    KEELS_ARKUI_BLEND_MODE_SRC_OUT,
    /** r = d * (1 - sa): Only the part of the target pixels that do not overlap with the source pixels is displayed. */
    KEELS_ARKUI_BLEND_MODE_DST_OUT,
    /** r = s * da + d * (1 - sa): The part of the source pixels that overlap with the target pixels is displayed and
     * the part of the target pixels that do not overlap with the source pixels are displayed.
     */
    KEELS_ARKUI_BLEND_MODE_SRC_ATOP,
    /** r = d * sa + s * (1 - da): The part of the target pixels that overlap with the source pixels and the part of
     * the source pixels that do not overlap with the target pixels are displayed.
     */
    KEELS_ARKUI_BLEND_MODE_DST_ATOP,
    /** r = s * (1 - da) + d * (1 - sa): Only the non-overlapping part between the source pixels and the target pixels
     * is displayed.
     */
    KEELS_ARKUI_BLEND_MODE_XOR,
    /** r = min(s + d, 1): New pixels resulting from adding the source pixels to the target pixels are displayed. */
    KEELS_ARKUI_BLEND_MODE_PLUS,
    /** r = s * d: New pixels resulting from multiplying the source pixels with the target pixels are displayed. */
    KEELS_ARKUI_BLEND_MODE_MODULATE,
    /** r = s + d - s * d: Pixels are blended by adding the source pixels to the target pixels and subtracting the
     * product of their multiplication.
     */
    KEELS_ARKUI_BLEND_MODE_SCREEN,
    /** The MULTIPLY or SCREEN mode is used based on the target pixels. */
    KEELS_ARKUI_BLEND_MODE_OVERLAY,
    /** rc = s + d - max(s * da, d * sa), ra = kSrcOver: When two colors overlap, whichever is darker is used. */
    KEELS_ARKUI_BLEND_MODE_DARKEN,
    /** rc = s + d - min(s * da, d * sa), ra =
     * kSrcOver: The final pixels are composed of the lightest values of pixels.
     */
    KEELS_ARKUI_BLEND_MODE_LIGHTEN,
    /** The colors of the target pixels are lightened to reflect the source pixels. */
    KEELS_ARKUI_BLEND_MODE_COLOR_DODGE,
    /** The colors of the target pixels are darkened to reflect the source pixels. */
    KEELS_ARKUI_BLEND_MODE_COLOR_BURN,
    /** The MULTIPLY or SCREEN mode is used, depending on the source pixels. */
    KEELS_ARKUI_BLEND_MODE_HARD_LIGHT,
    /** The LIGHTEN or DARKEN mode is used, depending on the source pixels. */
    KEELS_ARKUI_BLEND_MODE_SOFT_LIGHT,
    /** rc = s + d - 2 * (min(s * da, d * sa)), ra =
       kSrcOver: The final pixel is the result of subtracting the darker of the two pixels (source and target) from
       the lighter one. */
    KEELS_ARKUI_BLEND_MODE_DIFFERENCE,
    /** rc = s + d - two(s * d), ra = kSrcOver: The final pixel is similar to <b>DIFFERENCE</b>, but with less contrast.
     */
    KEELS_ARKUI_BLEND_MODE_EXCLUSION,
    /** r = s * (1 - da) + d * (1 - sa) + s * d: The final pixel is the result of multiplying the source pixel
     *  by the target pixel.	 */
    KEELS_ARKUI_BLEND_MODE_MULTIPLY,
    /** The resultant image is created with the luminance and saturation of the source image and the hue of the target
     *  image. */
    KEELS_ARKUI_BLEND_MODE_HUE,
    /** The resultant image is created with the luminance and hue of the target image and the saturation of the source
     *  image. */
    KEELS_ARKUI_BLEND_MODE_SATURATION,
    /** The resultant image is created with the saturation and hue of the source image and the luminance of the target
     *  image. */
    KEELS_ARKUI_BLEND_MODE_COLOR,
    /** The resultant image is created with the saturation and hue of the target image and the luminance of the source
     *  image. */
    KEELS_ARKUI_BLEND_MODE_LUMINOSITY,
} Keels_ArkUI_BlendMode;

/**
 * @brief Enumerates the modes in which components are laid out along the main axis of the container.
 *
 * @since 12
 */
typedef enum {
    /** Components are arranged from left to right. */
    KEELS_ARKUI_DIRECTION_LTR = 0,
    /** Components are arranged from right to left. */
    KEELS_ARKUI_DIRECTION_RTL,
    /** The default layout direction is used. */
    KEELS_ARKUI_DIRECTION_AUTO = 3,
} Keels_ArkUI_Direction;

/**
 * @brief Enumerates the modes in which components are laid out along the cross axis of the container.
 *
 * @since 12
 */
typedef enum {
    /** The default configuration in the container is used. */
    KEELS_ARKUI_ITEM_ALIGNMENT_AUTO = 0,
    /** The items in the container are aligned with the cross-start edge. */
    KEELS_ARKUI_ITEM_ALIGNMENT_START,
    /** The items in the container are centered along the cross axis. */
    KEELS_ARKUI_ITEM_ALIGNMENT_CENTER,
    /** The items in the container are aligned with the cross-end edge. */
    KEELS_ARKUI_ITEM_ALIGNMENT_END,
    /** The items in the container are stretched and padded along the cross axis. */
    KEELS_ARKUI_ITEM_ALIGNMENT_STRETCH,
    /** The items in the container are aligned in such a manner that their text baselines are aligned along the
     *  cross axis. */
    KEELS_ARKUI_ITEM_ALIGNMENT_BASELINE,
} Keels_ArkUI_ItemAlignment;

/**
 * @brief Enumerates the foreground colors.
 *
 * @since 12
 */
typedef enum {
    /** The foreground colors are the inverse of the component background colors. */
    KEELS_ARKUI_COLOR_STRATEGY_INVERT = 0,
    /** The shadow colors of the component are the average color obtained from the component background shadow area. */
    KEELS_ARKUI_COLOR_STRATEGY_AVERAGE,
    /** The shadow colors of the component are the primary color obtained from the component background shadow area. */
    KEELS_ARKUI_COLOR_STRATEGY_PRIMARY,
} Keels_ArkUI_ColorStrategy;

/**
 * @brief Enumerates the vertical alignment modes.
 *
 * @since 12
 */
typedef enum {
    /** The child components are aligned with the start edge of the main axis. */
    KEELS_ARKUI_FLEX_ALIGNMENT_START = 1,
    /** The child components are aligned in the center of the main axis. */
    KEELS_ARKUI_FLEX_ALIGNMENT_CENTER = 2,
    /** The child components are aligned with the end edge of the main axis. */
    KEELS_ARKUI_FLEX_ALIGNMENT_END = 3,
    /** The child components are evenly distributed along the main axis. The space between any two adjacent components
     * is the same. The first component is aligned with the main-start, and the last component is aligned with
     * the main-end.
     */
    KEELS_ARKUI_FLEX_ALIGNMENT_SPACE_BETWEEN = 6,
    /** The child components are evenly distributed along the main axis. The space between any two adjacent components
     * is the same. The space between the first component and main-start, and that between the last component and
     * cross-main are both half the size of the space between two adjacent components.
     */
    KEELS_ARKUI_FLEX_ALIGNMENT_SPACE_AROUND = 7,
    /** The child components are evenly distributed along the main axis. The space between the first component
     * and main-start, the space between the last component and main-end, and the space between any two adjacent
     * components are the same.
     */
    KEELS_ARKUI_FLEX_ALIGNMENT_SPACE_EVENLY = 8,
} Keels_ArkUI_FlexAlignment;

/**
 * @brief Enumerates the directions of the main axis in the flex container.
 *
 * @since 12
 */
typedef enum {
    /** The child components are arranged in the same direction as the main axis runs along the rows. */
    KEELS_ARKUI_FLEX_DIRECTION_ROW = 0,
    /** The child components are arranged in the same direction as the main axis runs down the columns. */
    KEELS_ARKUI_FLEX_DIRECTION_COLUMN,
    /** The child components are arranged opposite to the <b>ROW</b> direction. */
    KEELS_ARKUI_FLEX_DIRECTION_ROW_REVERSE,
    /** The child components are arranged opposite to the <b>COLUMN</b> direction. */
    KEELS_ARKUI_FLEX_DIRECTION_COLUMN_REVERSE,
} Keels_ArkUI_FlexDirection;

/**
 * @brief Defines whether the flex container has a single line or multiple lines.
 *
 * @since 12
 */
typedef enum {
    /** The child components in the flex container are arranged in a single line, and they cannot overflow. */
    KEELS_ARKUI_FLEX_WRAP_NO_WRAP = 0,
    /** The child components in the flex container are arranged in multiple lines, and they may overflow. */
    KEELS_ARKUI_FLEX_WRAP_WRAP,
    /** The child components in the flex container are reversely arranged in multiple lines, and they may overflow. */
    KEELS_ARKUI_FLEX_WRAP_WRAP_REVERSE,
} Keels_ArkUI_FlexWrap;

/**
 * @brief Enumerates the visibility values.
 *
 * @since 12
 */
typedef enum {
    /** The component is visible. */
    KEELS_ARKUI_VISIBILITY_VISIBLE = 0,
    /** The component is hidden, and a placeholder is used for it in the layout. */
    KEELS_ARKUI_VISIBILITY_HIDDEN,
    /** The component is hidden. It is not involved in the layout, and no placeholder is used for it. */
    KEELS_ARKUI_VISIBILITY_NONE,
} Keels_ArkUI_Visibility;

/**
 * @brief Enumerates the alignment modes between the calendar picker and the entry component.
 *
 * @since 12
 */
typedef enum {
    /** Left aligned. */
    KEELS_ARKUI_CALENDAR_ALIGNMENT_START = 0,
    /** Center aligned. */
    KEELS_ARKUI_CALENDAR_ALIGNMENT_CENTER,
    /** Right aligned. */
    KEELS_ARKUI_CALENDAR_ALIGNMENT_END,
} Keels_ArkUI_CalendarAlignment;

/**
 * @brief Enumerates the mask types.
 *
 * @since 12
 */
typedef enum {
    /** Rectangle. */
    KEELS_ARKUI_MASK_TYPE_RECTANGLE = 0,
    /** Circle. */
    KEELS_ARKUI_MASK_TYPE_CIRCLE,
    /** Ellipse. */
    KEELS_ARKUI_MASK_TYPE_ELLIPSE,
    /** Path. */
    KEELS_ARKUI_MASK_TYPE_PATH,
    /** Progress indicator. */
    KEELS_ARKUI_MASK_TYPE_PROGRESS,
} Keels_ArkUI_MaskType;

/**
 * @brief Enumerates the clipping region types.
 *
 * @since 12
 */
typedef enum {
    /** Rectangle. */
    KEELS_ARKUI_CLIP_TYPE_RECTANGLE = 0,
    /** Circle. */
    KEELS_ARKUI_CLIP_TYPE_CIRCLE,
    /** Ellipse. */
    KEELS_ARKUI_CLIP_TYPE_ELLIPSE,
    /** Path. */
    KEELS_ARKUI_CLIP_TYPE_PATH,
} Keels_ArkUI_ClipType;

/**
 * @brief Defines the gradient color stop structure.
 *
 * @since 12
 */
typedef struct {
    /** Color array. */
    const uint32_t* colors;
    /** Position array. */
    float* stops;
    /** Length array. */
    int size;
} Keels_ArkUI_ColorStop;

/**
 * @brief Enumerates the custom shapes.
 *
 * @since 12
 */
typedef enum {
    /** Rectangle. */
    KEELS_ARKUI_SHAPE_TYPE_RECTANGLE = 0,
    /** Circle. */
    KEELS_ARKUI_SHAPE_TYPE_CIRCLE,
    /** Ellipse. */
    KEELS_ARKUI_SHAPE_TYPE_ELLIPSE,
    /** Path. */
    KEELS_ARKUI_SHAPE_TYPE_PATH,
} Keels_ArkUI_ShapeType;

/**
 * @brief Enumerates the gradient directions.
 *
 * @since 12
 */
typedef enum {
    /** From right to left. */
    KEELS_ARKUI_LINEAR_GRADIENT_DIRECTION_LEFT = 0,
    /** From bottom to top. */
    KEELS_ARKUI_LINEAR_GRADIENT_DIRECTION_TOP,
    /** From left to right. */
    KEELS_ARKUI_LINEAR_GRADIENT_DIRECTION_RIGHT,
    /** From top to bottom. */
    KEELS_ARKUI_LINEAR_GRADIENT_DIRECTION_BOTTOM,
    /** From lower right to upper left. */
    KEELS_ARKUI_LINEAR_GRADIENT_DIRECTION_LEFT_TOP,
    /** From upper right to lower left. */
    KEELS_ARKUI_LINEAR_GRADIENT_DIRECTION_LEFT_BOTTOM,
    /** From lower left to upper right. */
    KEELS_ARKUI_LINEAR_GRADIENT_DIRECTION_RIGHT_TOP,
    /** From upper left to lower right. */
    KEELS_ARKUI_LINEAR_GRADIENT_DIRECTION_RIGHT_BOTTOM,
    /** No gradient. */
    KEELS_ARKUI_LINEAR_GRADIENT_DIRECTION_NONE,
    /** Custom direction. */
    KEELS_ARKUI_LINEAR_GRADIENT_DIRECTION_CUSTOM,
} Keels_ArkUI_LinearGradientDirection;

/**
 * @brief Enumerates the word break rules.
 *
 * @since 12
 */
typedef enum {
    /** Word breaks can occur between any two characters for Chinese, Japanese, and Korean (CJK) text, but can occur
     *  only at a space character for non-CJK text (such as English). */
    KEELS_ARKUI_WORD_BREAK_NORMAL = 0,
    /** Word breaks can occur between any two characters for non-CJK text. CJK text behavior is the same as for
     *  <b>NORMAL</b>. */
    KEELS_ARKUI_WORD_BREAK_BREAK_ALL,
    /** This option has the same effect as <b>BREAK_ALL</b> for non-CJK text, except that if it preferentially wraps
     *  lines at appropriate characters (for example, spaces) whenever possible.
        CJK text behavior is the same as for <b>NORMAL</b>. */
    KEELS_ARKUI_WORD_BREAK_BREAK_WORD,
} Keels_ArkUI_WordBreak;

/**
 * @brief Enumerates the ellipsis positions.
 *
 * @since 12
 */
typedef enum {
    /** An ellipsis is used at the start of the line of text. */
    KEELS_ARKUI_ELLIPSIS_MODE_START = 0,
    /** An ellipsis is used at the center of the line of text. */
    KEELS_ARKUI_ELLIPSIS_MODE_CENTER,
    /** An ellipsis is used at the end of the line of text. */
    KEELS_ARKUI_ELLIPSIS_MODE_END,
} Keels_ArkUI_EllipsisMode;

/**
 * @brief Enumerates the image rendering modes.
 *
 * @since 12
 */
typedef enum {
    /** Render image pixels as they are in the original source image. */
    KEELS_ARKUI_IMAGE_RENDER_MODE_ORIGINAL = 0,
    /** Render image pixels to create a monochrome template image. */
    KEELS_ARKUI_IMAGE_RENDER_MODE_TEMPLATE,
} Keels_ArkUI_ImageRenderMode;

/**
 * @brief Enumerates the slide-in and slide-out positions of the component from the screen edge during transition.
 *
 * @since 12
 */
typedef enum {
    /** Top edge of the window. */
    KEELS_ARKUI_TRANSITION_EDGE_TOP = 0,
    /** Bottom edge of the window. */
    KEELS_ARKUI_TRANSITION_EDGE_BOTTOM,
    /** Left edge of the window. */
    KEELS_ARKUI_TRANSITION_EDGE_START,
    /** Right edge of the window. */
    KEELS_ARKUI_TRANSITION_EDGE_END,
} Keels_ArkUI_TransitionEdge;

/**
 * @brief Defines how the specified blend mode is applied.
 *
 * @since 12
 */
typedef enum {
    /** The content of the view is blended in sequence on the target image. */
    KEELS_BLEND_APPLY_TYPE_FAST = 0,
    /** The content of the component and its child components are drawn on the offscreen canvas, and then blended with
    the existing content on the canvas. */
    KEELS_BLEND_APPLY_TYPE_OFFSCREEN,
} Keels_ArkUI_BlendApplyType;

/**
 * @brief Defines a mask area.
 *
 * @since 12
 */
typedef struct {
    /** X coordinate of the mask area. */
    float x;
    /** Y coordinate of the mask area. */
    float y;
    /** Width of the mask area. */
    float width;
    /** Height of the mask area. */
    float height;
} Keels_ArkUI_Rect;

/**
 * @brief Describes the width and height of a component.
 *
 * @since 12
 */
typedef struct {
    /** Width, in px. */
    int32_t width;
    /** Height, in px. */
    int32_t height;
} Keels_ArkUI_IntSize;

/**
 * @brief Describes the position of a component.
 *
 * @since 12
 */
typedef struct {
    /** Horizontal coordinate, in px. */
    int32_t x;
    /** Vertical coordinate, in px. */
    int32_t y;
} Keels_ArkUI_IntOffset;

/**
 * @brief Describes the margins of a component.
 *
 * @since 12
 */
typedef struct {
    /** Top margin, in vp. */
    float top;
    /** Right margin, in vp. */
    float right;
    /** Bottom margin, in vp. */
    float bottom;
    /** Left margin, in vp. */
    float left;
} Keels_ArkUI_Margin;

/**
 * @brief Enumerates the animation onFinish callback types.
 *
 * @since 12
 */
typedef enum {
    /** The callback is invoked when the entire animation is removed once it has finished. */
    KEELS_ARKUI_FINISH_CALLBACK_REMOVED = 0,
    /** The callback is invoked when the animation logically enters the falling state, though it may still be in its
     * long tail state. */
    KEELS_ARKUI_FINISH_CALLBACK_LOGICALLY,
} Keels_ArkUI_FinishCallbackType;

/**
 * @brief defines the direction of the barrier line.
 *
 * @since 12
 */
typedef enum {
    /** The barrier is the leftmost of all its referencedIds. */
    KEELS_ARKUI_BARRIER_DIRECTION_START = 0,
    /** The barrier is on the rightmost side of all its referencedIds. */
    KEELS_ARKUI_BARRIER_DIRECTION_END,
    /** The barrier is at the top of all its referencedIds. */
    KEELS_ARKUI_BARRIER_DIRECTION_TOP,
    /** The barrier is at the bottom of all its referencedIds. */
    KEELS_ARKUI_BARRIER_DIRECTION_BOTTOM
} Keels_ArkUI_BarrierDirection;

/**
 * @brief defines the style of the chain.
 *
 * @since 12
 */
typedef enum {
    /** Components are evenly distributed among constraint anchor points. */
    KEELS_ARKUI_RELATIVE_LAYOUT_CHAIN_STYLE_SPREAD = 0,
    /** Except for the first and last two sub-components,
     * other components are evenly distributed between the constraint anchor points. */
    KEELS_ARKUI_RELATIVE_LAYOUT_CHAIN_STYLE_SPREAD_INSIDE,
    /** No gaps in subcomponents within the chain. */
    KEELS_ARKUI_RELATIVE_LAYOUT_CHAIN_STYLE_PACKED,
} Keels_ArkUI_RelativeLayoutChainStyle;

/**
 * @brief Enumerates the alignment modes of items along the cross axis.
 *
 * @since 12
 */
typedef enum {
    /** The list items are packed toward the start edge of the list container along the cross axis. */
    KEELS_ARKUI_LIST_ITEM_ALIGNMENT_START = 0,
    /** The list items are centered in the list container along the cross axis. */
    KEELS_ARKUI_LIST_ITEM_ALIGNMENT_CENTER,
    /** The list items are packed toward the end edge of the list container along the cross axis. */
    KEELS_ARKUI_LIST_ITEM_ALIGNMENT_END,
} Keels_ArkUI_ListItemAlignment;

/**
 * @brief Enumerates the component units.
 *
 * @since 12
 */
typedef enum {
    /** Default, which is fp for fonts and vp for non-fonts. */
    KEELS_ARKUI_LENGTH_METRIC_UNIT_DEFAULT = -1,
    /** px. */
    KEELS_ARKUI_LENGTH_METRIC_UNIT_PX = 0,
    /** vp. */
    KEELS_ARKUI_LENGTH_METRIC_UNIT_VP,
    /** fp. */
    KEELS_ARKUI_LENGTH_METRIC_UNIT_FP
} Keels_ArkUI_LengthMetricUnit;

typedef enum {
    KEELS_ARKUI_RENDER_FIT_CENTER = 0,
    KEELS_ARKUI_RENDER_FIT_TOP,
    KEELS_ARKUI_RENDER_FIT_BOTTOM,
    KEELS_ARKUI_RENDER_FIT_LEFT,
    KEELS_ARKUI_RENDER_FIT_RIGHT,
    KEELS_ARKUI_RENDER_FIT_TOP_LEFT,
    KEELS_ARKUI_RENDER_FIT_TOP_RIGHT,
    KEELS_ARKUI_RENDER_FIT_BOTTOM_LEFT,
    KEELS_ARKUI_RENDER_FIT_BOTTOM_RIGHT,
    KEELS_ARKUI_RENDER_FIT_RESIZE_FILL,
    KEELS_ARKUI_RENDER_FIT_RESIZE_CONTAIN,
    KEELS_ARKUI_RENDER_FIT_RESIZE_CONTAIN_TOP_LEFT,
    KEELS_ARKUI_RENDER_FIT_RESIZE_CONTAIN_BOTTOM_RIGHT,
    KEELS_ARKUI_RENDER_FIT_RESIZE_COVER,
    KEELS_ARKUI_RENDER_FIT_RESIZE_COVER_TOP_LEFT,
    KEELS_ARKUI_RENDER_FIT_RESIZE_COVER_BOTTOM_RIGHT
} Keels_ArkUI_RenderFit;

/**
 * @brief Enumerates the autofill types.
 *
 * @since 12
 */
typedef enum {
    /** Username. Password Vault, when enabled, can automatically save and fill in usernames. */
    KEELS_ARKUI_TEXTINPUT_CONTENT_TYPE_USER_NAME = 0,
    /** Password. Password Vault, when enabled, can automatically save and fill in passwords. */
    KEELS_ARKUI_TEXTINPUT_CONTENT_TYPE_PASSWORD,
    /** New password. Password Vault, when enabled, can automatically generate a new password. */
    KEELS_ARKUI_TEXTINPUT_CONTENT_TYPE_NEW_PASSWORD,
    /** Full street address. The scenario-based autofill feature, when enabled, can automatically save and fill in full
     *  street addresses. */
    KEELS_ARKUI_TEXTINPUT_CONTENT_TYPE_FULL_STREET_ADDRESS,
    /** House number. The scenario-based autofill feature, when enabled, can automatically save and fill in house
     *  numbers. */
    KEELS_ARKUI_TEXTINPUT_CONTENT_TYPE_HOUSE_NUMBER,
    /** District and county. The scenario-based autofill feature, when enabled, can automatically save and fill in
     *  districts and counties. */
    KEELS_ARKUI_TEXTINPUT_CONTENT_TYPE_DISTRICT_ADDRESS,
    /** City. The scenario-based autofill feature, when enabled, can automatically save and fill in cities. */
    KEELS_ARKUI_TEXTINPUT_CONTENT_TYPE_CITY_ADDRESS,
    /** Province. The scenario-based autofill feature, when enabled, can automatically save and fill in provinces. */
    KEELS_ARKUI_TEXTINPUT_CONTENT_TYPE_PROVINCE_ADDRESS,
    /** Country. The scenario-based autofill feature, when enabled, can automatically save and fill in countries. */
    KEELS_ARKUI_TEXTINPUT_CONTENT_TYPE_COUNTRY_ADDRESS,
    /** Full name. The scenario-based autofill feature, when enabled, can automatically save and fill in full names. */
    KEELS_ARKUI_TEXTINPUT_CONTENT_TYPE_PERSON_FULL_NAME,
    /** Last name. The scenario-based autofill feature, when enabled, can automatically save and fill in last names. */
    KEELS_ARKUI_TEXTINPUT_CONTENT_TYPE_PERSON_LAST_NAME,
    /** First name. The scenario-based autofill feature, when enabled, can automatically save and fill in first names.
     */
    KEELS_ARKUI_TEXTINPUT_CONTENT_TYPE_PERSON_FIRST_NAME,
    /** Phone number. The scenario-based autofill feature, when enabled, can automatically save and fill in phone
     *  numbers. */
    KEELS_ARKUI_TEXTINPUT_CONTENT_TYPE_PHONE_NUMBER,
    /** Country code. The scenario-based autofill feature, when enabled, can automatically save and fill in country
     *  codes. */
    KEELS_ARKUI_TEXTINPUT_CONTENT_TYPE_PHONE_COUNTRY_CODE,
    /** Phone number with country code. The scenario-based autofill feature, when enabled, can automatically save and
     *  fill in phone numbers with country codes. */
    KEELS_ARKUI_TEXTINPUT_CONTENT_TYPE_FULL_PHONE_NUMBER,
    /** Email address. The scenario-based autofill feature, when enabled, can automatically save and fill in email
     *  addresses. */
    KEELS_ARKUI_TEXTINPUT_CONTENT_EMAIL_ADDRESS,
    /** Bank card number. The scenario-based autofill feature, when enabled, can automatically save and fill in bank
     *  card numbers. */
    KEELS_ARKUI_TEXTINPUT_CONTENT_TYPE_BANK_CARD_NUMBER,
    /** ID card number. The scenario-based autofill feature, when enabled, can automatically save and fill in ID card
     *  numbers. */
    KEELS_ARKUI_TEXTINPUT_CONTENT_TYPE_ID_CARD_NUMBER,
    /** Nickname. The scenario-based autofill feature, when enabled, can automatically save and fill in nicknames. */
    KEELS_ARKUI_TEXTINPUT_CONTENT_TYPE_NICKNAME,
    /** Address information without street address. The scenario-based autofill feature, when enabled, can automatically
     *  save and fill in address information without street addresses. */
    KEELS_ARKUI_TEXTINPUT_CONTENT_TYPE_DETAIL_INFO_WITHOUT_STREET,
    /** Standard address. The scenario-based autofill feature, when enabled, can automatically save and fill in standard
     *  addresses. */
    KEELS_ARKUI_TEXTINPUT_CONTENT_TYPE_FORMAT_ADDRESS,
} Keels_ArkUI_TextInputContentType;

/**
 * @brief Defines the text input style.
 *
 * @since 12
 */
typedef enum {
    /** Default style. The caret width is fixed at 1.5 vp, and the caret height is subject to the background height and
     *  font size of the selected text. */
    KEELS_ARKUI_TEXTINPUT_STYLE_DEFAULT = 0,
    /** Inline input style. The background height of the selected text is the same as the height of the text box. */
    KEELS_ARKUI_TEXTINPUT_STYLE_INLINE
} Keels_ArkUI_TextInputStyle;

/**
 * @brief Defines the state of the NavDestination component.
 *
 * @since 12
 */
typedef enum {
    /** The NavDestination show. */
    KEELS_ARKUI_NAV_DESTINATION_STATE_ON_SHOW = 0,
    /** The NavDestination hide. */
    KEELS_ARKUI_NAV_DESTINATION_STATE_ON_HIDE = 1,
    /** The NavDestination is mounted to the component tree. */
    KEELS_ARKUI_NAV_DESTINATION_STATE_ON_APPEAR = 2,
    /** The NavDestination removed from the component tree. */
    KEELS_ARKUI_NAV_DESTINATION_STATE_ON_DISAPPEAR = 3,
    /** Before the NavDestination show. */
    KEELS_ARKUI_NAV_DESTINATION_STATE_ON_WILL_SHOW = 4,
    /** Before the NavDestination hide. */
    KEELS_ARKUI_NAV_DESTINATION_STATE_ON_WILL_HIDE = 5,
    /** Before the NavDestination mount to the component tree. */
    KEELS_ARKUI_NAV_DESTINATION_STATE_ON_WILL_APPEAR = 6,
    /** Before the NavDestination removed from the component tree. */
    KEELS_ARKUI_NAV_DESTINATION_STATE_ON_WILL_DISAPPEAR = 7,
    /** The NavDestination returns from the component.*/
    KEELS_ARKUI_NAV_DESTINATION_STATE_ON_BACK_PRESS = 100,
} Keels_ArkUI_NavDestinationState;

/**
 * @brief Define the state of Router Page.
 *
 * @since 12
 */
typedef enum {
    /** The Router Page is about to be created. */
    KEELS_ARKUI_ROUTER_PAGE_STATE_ABOUT_TO_APPEAR = 0,
    /** The Router Page is about to be destroyed. */
    KEELS_ARKUI_ROUTER_PAGE_STATE_ABOUT_TO_DISAPPEAR = 1,
    /** The Router Page show. */
    KEELS_ARKUI_ROUTER_PAGE_STATE_ON_SHOW = 2,
    /** The Router Page hide. */
    KEELS_ARKUI_ROUTER_PAGE_STATE_ON_HIDE = 3,
    /** The Router Page returns. */
    KEELS_ARKUI_ROUTER_PAGE_STATE_ON_BACK_PRESS = 4,
} Keels_ArkUI_RouterPageState;

/**
 * @brief 定义文本识别的实体类型。
 *
 * @since 12
 */
typedef enum {
    /** 电话号码。*/
    KEELS_ARKUI_TEXT_DATA_DETECTOR_TYPE_PHONE_NUMBER = 0,
    /** 链接。 */
    KEELS_ARKUI_TEXT_DATA_DETECTOR_TYPE_URL,
    /** 邮箱。 */
    KEELS_ARKUI_TEXT_DATA_DETECTOR_TYPE_EMAIL,
    /** 地址。 */
    KEELS_ARKUI_TEXT_DATA_DETECTOR_TYPE_ADDRESS,
} Keels_ArkUI_TextDataDetectorType;

/**
 * @brief Enumerates the button types.
 *
 * @since 12
 */
typedef enum {
    /** Normal button (without rounded corners by default). */
    KEELS_ARKUI_BUTTON_TYPE_NORMAL = 0,
    /** Capsule-type button (the round corner is half of the height by default). */
    KEELS_ARKUI_BUTTON_TYPE_CAPSULE,
    /** Circle button. */
    KEELS_ARKUI_BUTTON_TYPE_CIRCLE,
} Keels_ArkUI_ButtonType;

/**
 * @brief Define the navigation indicator type of the swiper.
 *
 * @since 12
 */
typedef enum {
    /** dot type. */
    KEELS_ARKUI_SWIPER_INDICATOR_TYPE_DOT,
    /** digit type. */
    KEELS_ARKUI_SWIPER_INDICATOR_TYPE_DIGIT,
} Keels_ArkUI_SwiperIndicatorType;

typedef enum {
    KEELS_ARKUI_ANIMATION_DIRECTION_NORMAL = 0,
    KEELS_ARKUI_ANIMATION_DIRECTION_REVERSE,
    KEELS_ARKUI_ANIMATION_DIRECTION_ALTERNATE,
    KEELS_ARKUI_ANIMATION_DIRECTION_ALTERNATE_REVERSE,
} Keels_ArkUI_AnimationDirection;

typedef enum {
    /** In the folded state, when the ListItem slides in the opposite direction to the main axis,
     * the operation item is hidden.*/
    KEELS_ARKUI_LIST_ITEM_SWIPE_ACTION_STATE_COLLAPSED = 0,
    /** In the folded state, when the ListItem slides in the opposite direction to the spindle,
     * the operation item is displayed.*/
    KEELS_ARKUI_LIST_ITEM_SWIPE_ACTION_STATE_EXPANDED,
    /** Long distance state, the state of deleting a ListItem after it enters the long distance deletion area.*/
    KEELS_ARKUI_LIST_ITEM_SWIPE_ACTION_STATE_ACTIONING,
} Keels_ArkUI_ListItemSwipeActionState;

typedef enum {
    /** The ListItem can continue to be scratched after the distance exceeds the size of the scratched component.*/
    KEELS_ARKUI_LIST_ITEM_SWIPE_EDGE_EFFECT_SPRING = 0,
    /** The sliding distance of the ListItem cannot exceed the size of the scratched component.*/
    KEELS_ARKUI_LIST_ITEM_SWIPE_EDGE_EFFECT_NONE,
} Keels_ArkUI_ListItemSwipeEdgeEffect;

/**
 * @brief 定义帧动画的播放状态。
 *
 * @since 12
 */
typedef enum {
    /** 动画初始状态。 */
    KEELS_ARKUI_ANIMATION_STATUS_INITIAL,
    /** 动画处于播放状态。*/
    KEELS_ARKUI_ANIMATION_STATUS_RUNNING,
    /** 动画处于暂停状态。*/
    KEELS_ARKUI_ANIMATION_STATUS_PAUSED,
    /** 动画处于停止状态。*/
    KEELS_ARKUI_ANIMATION_STATUS_STOPPED,
} Keels_ArkUI_AnimationStatus;

/**
 * @brief Enumerates the states before and after execution of the frame-by-frame animation.
 *
 * @since 12
 */
typedef enum {
    /** Before execution, the animation does not apply any styles to the target component. After execution, the
     *  animation restores the target component to its default state. */
    KEELS_ARKUI_ANIMATION_FILL_MODE_NONE,
    /** The target component retains the state set by the last keyframe encountered during execution of the
     *  animation. */
    KEELS_ARKUI_ANIMATION_FILL_MODE_FORWARDS,
    /** The animation applies the values defined in the first relevant keyframe once it is applied to the target
     *  component, and retains the values during the period set by <b>delay</b>. */
    KEELS_ARKUI_ANIMATION_FILL_MODE_BACKWARDS,
    /** The animation follows the rules for both <b><b>Forwards</b></b> and <b><b>Backwards</b></b>, extending the
     *  animation attributes in both directions. */
    KEELS_ARKUI_ANIMATION_FILL_MODE_BOTH,
} Keels_ArkUI_AnimationFillMode;

/**
 * @brief Enumerates the error codes.
 *
 * @since 12
 */
typedef enum {
    /** No error. */
    KEELS_ARKUI_ERROR_CODE_NO_ERROR = 0,
    /** Invalid parameters. */
    KEELS_ARKUI_ERROR_CODE_PARAM_INVALID = 401,
    /** The component does not support specific attributes or events. */
    KEELS_ARKUI_ERROR_CODE_ATTRIBUTE_OR_EVENT_NOT_SUPPORTED = 106102,
    /** The specific operation is not allowed on the node created by ArkTS. */
    KEELS_ARKUI_ERROR_CODE_NOT_SUPPROTED_FOR_ARKTS_NODE = 106103,
    /** The adapter for lazy loading is not bound to the component. */
    KEELS_ARKUI_ERROR_CODE_NODE_ADAPTER_NONE_HOST = 106104,
    /** The adapter already exists. */
    KEELS_ARKUI_ERROR_CODE_NODE_ADAPTER_EXIST_IN_HOST = 106105,
    /** Failed to add the adapter because the corresponding node already has a subnode. */
    KEELS_ARKUI_ERROR_CODE_NODE_ADAPTER_CHILD_NODE_EXIST = 106106,
    /** The index value is invalid. */
    KEELS_ARKUI_ERROR_CODE_NODE_INDEX_INVALID = 106200,
    /**  Failed to query route navigation information. */
    KEELS_ARKUI_ERROR_CODE_GET_INFO_FAILED = 106201,
    /** The buffer size is not large enough. */
    KEELS_ARKUI_ERROR_CODE_BUFFER_SIZE_ERROR = 106202,
    /** The component is not a scroll container. */
    KEELS_ARKUI_ERROR_CODE_NON_SCROLLABLE_CONTAINER = 180001,
    /** The buffer is not large enough. */
    KEELS_ARKUI_ERROR_CODE_BUFFER_SIZE_NOT_ENOUGH = 180002,
} Keels_ArkUI_ErrorCode;

/**
 * @brief defines the enumerated value of the extended security zone.
 *
 * @since 12
 */
typedef enum {
    /** The default security zone includes the status bar and navigation bar. */
    KEELS_ARKUI_SAFE_AREA_TYPE_SYSTEM = 1,
    /** Non-secure areas of the device, such as bangs or hole holes. */
    KEELS_ARKUI_SAFE_AREA_TYPE_CUTOUT = 1 << 1,
    /** Soft keyboard area. */
    KEELS_ARKUI_SAFE_AREA_TYPE_KEYBOARD = 1 << 2,
} Keels_ArkUI_SafeAreaType;

/**
 * @brief defines the enumerated value of the direction of the extended security zone.
 *
 * @since 12
 */
typedef enum {
    /** Upper area. */
    KEELS_ARKUI_SAFE_AREA_EDGE_TOP = 1,
    /** Lower area. */
    KEELS_ARKUI_SAFE_AREA_EDGE_BOTTOM = 1 << 1,
    /** Front area. */
    KEELS_ARKUI_SAFE_AREA_EDGE_START = 1 << 2,
    /** Tail area. */
    KEELS_ARKUI_SAFE_AREA_EDGE_END = 1 << 3,
} Keels_ArkUI_SafeAreaEdge;

/**
 * @brief Defines parameter used by the system font style callback event.
 *
 * @since 12
 */
typedef struct Keels_ArkUI_SystemFontStyleEvent Keels_ArkUI_SystemFontStyleEvent;

typedef struct {
    float x;
    float y;
    float z;
} Keels_ArkUI_TranslationOptions;

typedef struct {
    float x;
    float y;
    float z;
    float centerX;
    float centerY;
} Keels_ArkUI_ScaleOptions;

typedef struct {
    float x;
    float y;
    float z;
    float angle;
    float centerX;
    float centerY;
    float centerZ;
    float perspective;
} Keels_ArkUI_RotationOptions;

/**
 * @brief defines the measure info of the custom span.
 *
 * @since 12
 */
typedef struct Keels_ArkUI_CustomSpanMeasureInfo Keels_ArkUI_CustomSpanMeasureInfo;

/**
 * @brief defines the metrics of the custom span.
 *
 * @since 12
 */
typedef struct Keels_ArkUI_CustomSpanMetrics Keels_ArkUI_CustomSpanMetrics;

/**
 * @brief defines the draw info of the custom span.
 *
 * @since 12
 */
typedef struct Keels_ArkUI_CustomSpanDrawInfo Keels_ArkUI_CustomSpanDrawInfo;

/**
 * @brief Creates a size constraint.
 *
 * @since 12
 */
Keels_ArkUI_LayoutConstraint* Keels_ArkUI_LayoutConstraint_Create(void);

/**
 * @brief Creates a deep copy of a size constraint.
 *
 * @param Constraint Indicates the pointer to the size constraint.
 * @return Returns the pointer to the new size constraint.
 * @since 12
 */
Keels_ArkUI_LayoutConstraint* Keels_ArkUI_LayoutConstraint_Copy(const Keels_ArkUI_LayoutConstraint* Constraint);

/**
 * @brief Destroys the pointer to a size constraint.
 *
 * @param Constraint Indicates the pointer to the size constraint.
 * @since 12
 */
void* Keels_ArkUI_LayoutConstraint_Dispose(Keels_ArkUI_LayoutConstraint* Constraint);

/**
 * @brief Obtains the maximum width for a size constraint, in px.
 *
 * @param Constraint Indicates the pointer to the size constraint.
 * @return Returns the maximum width.
 * @since 12
 */
int32_t Keels_ArkUI_LayoutConstraint_GetMaxWidth(const Keels_ArkUI_LayoutConstraint* Constraint);

/**
 * @brief Obtains the minimum width for a size constraint, in px.
 *
 * @param Constraint Indicates the pointer to the size constraint.
 * @return Returns the minimum width.
 * @since 12
 */
int32_t Keels_ArkUI_LayoutConstraint_GetMinWidth(const Keels_ArkUI_LayoutConstraint* Constraint);

/**
 * @brief Obtains the maximum height for a size constraint, in px.
 *
 * @param Constraint Indicates the pointer to the size constraint.
 * @return Returns the maximum height.
 * @since 12
 */
int32_t Keels_ArkUI_LayoutConstraint_GetMaxHeight(const Keels_ArkUI_LayoutConstraint* Constraint);

/**
 * @brief Obtains the minimum height for a size constraint, in px.
 *
 * @param Constraint Indicates the pointer to the size constraint.
 * @return Returns the minimum height.
 * @since 12
 */
int32_t Keels_ArkUI_LayoutConstraint_GetMinHeight(const Keels_ArkUI_LayoutConstraint* Constraint);

/**
 * @brief Obtains the width percentage reference for a size constraint, in px.
 *
 * @param Constraint Indicates the pointer to the size constraint.
 * @return Returns the width percentage reference.
 * @since 12
 */
int32_t Keels_ArkUI_LayoutConstraint_GetPercentReferenceWidth(const Keels_ArkUI_LayoutConstraint* Constraint);

/**
 * @brief Obtains the height percentage reference for a size constraint, in px.
 *
 * @param Constraint Indicates the pointer to the size constraint.
 * @return Returns the height percentage reference.
 * @since 12
 */
int32_t Keels_ArkUI_LayoutConstraint_GetPercentReferenceHeight(const Keels_ArkUI_LayoutConstraint* Constraint);

/**
 * @brief Sets the maximum width.
 *
 * @param Constraint Indicates the pointer to the size constraint.
 * @param value Indicates the maximum width, in px.
 * @since 12
 */
void Keels_ArkUI_LayoutConstraint_SetMaxWidth(Keels_ArkUI_LayoutConstraint* Constraint, int32_t value);

/**
 * @brief Sets the minimum width.
 *
 * @param Constraint Indicates the pointer to the size constraint.
 * @param value Indicates the minimum width, in px.
 * @since 12
 */
void Keels_ArkUI_LayoutConstraint_SetMinWidth(Keels_ArkUI_LayoutConstraint* Constraint, int32_t value);

/**
 * @brief Sets the maximum height.
 *
 * @param Constraint Indicates the pointer to the size constraint.
 * @param value Indicates the maximum height, in px.
 * @since 12
 */
void Keels_ArkUI_LayoutConstraint_SetMaxHeight(Keels_ArkUI_LayoutConstraint* Constraint, int32_t value);

/**
 * @brief Sets the minimum height.
 *
 * @param Constraint Indicates the pointer to the size constraint.
 * @param value Indicates the minimum height, in px.
 * @since 12
 */
void Keels_ArkUI_LayoutConstraint_SetMinHeight(Keels_ArkUI_LayoutConstraint* Constraint, int32_t value);

/**
 * @brief Sets the width percentage reference.
 *
 * @param Constraint Indicates the pointer to the size constraint.
 * @param value Indicates the width percentage reference, in px.
 * @since 12
 */
void Keels_ArkUI_LayoutConstraint_SetPercentReferenceWidth(Keels_ArkUI_LayoutConstraint* Constraint, int32_t value);

/**
 * @brief Sets the height percentage reference.
 *
 * @param Constraint Indicates the pointer to the size constraint.
 * @param value Indicates the height percentage reference, in px.
 * @since 12
 */
void Keels_ArkUI_LayoutConstraint_SetPercentReferenceHeight(Keels_ArkUI_LayoutConstraint* Constraint, int32_t value);

/**
 * @brief Obtains the pointer to a canvas for drawing, which can be converted into the <b>Keels_Drawing_Canvas</b>
 * pointer in the <b>Drawing</b> module.
 *
 * @param context Indicates the pointer to the drawing context.
 * @return Returns the pointer to the canvas for drawing.
 * @since 12
 */
void* Keels_ArkUI_DrawContext_GetCanvas(Keels_ArkUI_DrawContext* context);

/**
 * @brief Obtains the size of a drawing area.
 *
 * @param context Indicates the pointer to the drawing context.
 * @return Returns the size of the drawing area.
 * @since 12
 */
Keels_ArkUI_IntSize Keels_ArkUI_DrawContext_GetSize(Keels_ArkUI_DrawContext* context);

/**
 * @brief Creates water flow section configuration.
 *
 * @return Returns the water flow section configuration.
 * @since 12
 */
Keels_ArkUI_WaterFlowSectionOption* Keels_ArkUI_WaterFlowSectionOption_Create(void);

/**
 * @brief Destroys the pointer to a water flow section configuration.
 *
 * @param option Indicates the pointer to a water flow section configuration.
 * @since 12
 */
void Keels_ArkUI_WaterFlowSectionOption_Dispose(Keels_ArkUI_WaterFlowSectionOption* option);

/**
 * @brief Sets the FlowItem block configuration information array length.
 *
 * @param option FlowItem Indicates the packet configuration.
 * @param size Array Length.
 * @since 12
 */
void Keels_ArkUI_WaterFlowSectionOption_SetSize(Keels_ArkUI_WaterFlowSectionOption* option, int32_t size);

/**
 * @brief Sets the number of items in a water flow section.
 *
 * @param option Indicates the pointer to a water flow section configuration.
 * @param index Indicates the index of the target water flow section.
 * @param itemCount Indicates the number of items in the water flow section.
 * @since 12
 */
void Keels_ArkUI_WaterFlowSectionOption_SetItemCount(
    Keels_ArkUI_WaterFlowSectionOption* option, int32_t index, int32_t itemCount);

/**
 * @brief Gets the FlowItem grouping configuration information array length.
 *
 * @param option FlowItem Indicates the packet configuration.
 * @return array size.
 * @since 12
 */
int32_t Keels_ArkUI_WaterFlowSectionOption_GetSize(Keels_ArkUI_WaterFlowSectionOption* option);

/**
 * @brief Obtains the number of items in the water flow section that matches the specified index.
 *
 * @param option Indicates the pointer to a water flow section configuration.
 * @param index Indicates the index of the target water flow section.
 * @return Returns the number of items in the water flow section.
 * @since 12
 */
int32_t Keels_ArkUI_WaterFlowSectionOption_GetItemCount(Keels_ArkUI_WaterFlowSectionOption* option, int32_t index);

/**
 * @brief Sets the number of columns (in a vertical layout) or rows (in a horizontal layout) of a water flow.
 *
 * @param option Indicates the pointer to a water flow section configuration.
 * @param index Indicates the index of the target water flow section.
 * @param crossCount Indicates the number of columns or rows, depending on the layout direction.
 * @since 12
 */
void Keels_ArkUI_WaterFlowSectionOption_SetCrossCount(
    Keels_ArkUI_WaterFlowSectionOption* option, int32_t index, int32_t crossCount);

/**
 * @brief Obtains the number of columns (in a vertical layout) or rows (in a horizontal layout) in the water flow
 * section that matches the specified index.
 *
 * @param option Indicates the pointer to a water flow section configuration.
 * @param index Indicates the index of the target water flow section.
 * @return Returns the number of columns or rows.
 * @since 12
 */
int32_t Keels_ArkUI_WaterFlowSectionOption_GetCrossCount(Keels_ArkUI_WaterFlowSectionOption* option, int32_t index);

/**
 * @brief Sets the gap between columns in the specified water flow section.
 *
 * @param option Indicates the pointer to a water flow section configuration.
 * @param index Indicates the index of the target water flow section.
 * @param columnGap Indicates the gap between columns to set.
 * @since 12
 */
void Keels_ArkUI_WaterFlowSectionOption_SetColumnGap(
    Keels_ArkUI_WaterFlowSectionOption* option, int32_t index, float columnGap);

/**
 * @brief Obtains the gap between columns in the water flow section that matches the specified index.
 *
 * @param option Indicates the pointer to a water flow section configuration.
 * @param index Indicates the index of the target water flow section.
 * @return Returns the gap between columns.
 * @since 12
 */
float Keels_ArkUI_WaterFlowSectionOption_GetColumnGap(Keels_ArkUI_WaterFlowSectionOption* option, int32_t index);

/**
 * @brief Sets the gap between rows in the specified water flow section.
 *
 * @param option Indicates the pointer to a water flow section configuration.
 * @param index Indicates the index of the target water flow section.
 * @param rowGap Indicates the gap between rows to set.
 * @since 12
 */
void Keels_ArkUI_WaterFlowSectionOption_SetRowGap(
    Keels_ArkUI_WaterFlowSectionOption* option, int32_t index, float rowGap);

/**
 * @brief Obtains the gap between rows in the water flow section that matches the specified index.
 *
 * @param option Indicates the pointer to a water flow section configuration.
 * @param index Indicates the index of the target water flow section.
 * @return Returns the gap between rows.
 * @since 12
 */
float Keels_ArkUI_WaterFlowSectionOption_GetRowGap(Keels_ArkUI_WaterFlowSectionOption* option, int32_t index);

/**
 * @brief Sets the margins for the specified water flow section.
 *
 * @param option Indicates the pointer to a water flow section configuration.
 * @param index Indicates the index of the target water flow section.
 * @param marginTop Indicates the top margin of the water flow section.
 * @param marginRight Indicates the right margin of the water flow section.
 * @param marginBottom Indicates the bottom margin of the water flow section.
 * @param marginLeft Indicates the left margin of the water flow section.
 * @since 12
 */
void Keels_ArkUI_WaterFlowSectionOption_SetMargin(Keels_ArkUI_WaterFlowSectionOption* option, int32_t index,
    float marginTop, float marginRight, float marginBottom, float marginLeft);

/**
 * @brief Obtains the margins of the water flow section that matches the specified index.
 *
 * @param option Indicates the pointer to a water flow section configuration.
 * @param index Indicates the index of the target water flow section.
 * @return Returns the margins.
 * @since 12
 */
Keels_ArkUI_Margin Keels_ArkUI_WaterFlowSectionOption_GetMargin(
    Keels_ArkUI_WaterFlowSectionOption* option, int32_t index);

/**
 * @brief 通过FlowItem分组配置信息根据flowItemIndex获取指定Item的主轴大小。
 *
 * @param option FlowItem分组配置信息。
 * @param index FlowItem索引值。
 * @param callback 根据index获取指定Item的主轴大小。
 * @since 12
 */
void Keels_ArkUI_WaterFlowSectionOption_RegisterGetItemMainSizeCallbackByIndex(
    Keels_ArkUI_WaterFlowSectionOption* option, int32_t index, float (*callback)(int32_t itemIndex));

/**
 * @brief 通过FlowItem分组配置信息根据flowItemIndex获取指定Item的主轴大小。
 *
 * @param option FlowItem分组配置信息。
 * @param index FlowItem索引值。
 * @param userData FlowItem自定义数据。
 * @param callback 根据index获取指定Item的主轴大小。
 * @since 12
 */
void Keels_ArkUI_WaterFlowSectionOption_RegisterGetItemMainSizeCallbackByIndexWithUserData(
    Keels_ArkUI_WaterFlowSectionOption* option, int32_t index, void* userData,
    float (*callback)(int32_t itemIndex, void* userData));

/**
 * @brief Create auxiliary line information in the RelativeContaine container.
 *
 * @param size The number of auxiliary lines.
 * @return auxiliary line information.
 * @since 12
 */
Keels_ArkUI_GuidelineOption* Keels_ArkUI_GuidelineOption_Create(int32_t size);

/**
 * @brief Destroy auxiliary line information.
 *
 * @param guideline auxiliary line information.
 * @since 12
 */
void Keels_ArkUI_GuidelineOption_Dispose(Keels_ArkUI_GuidelineOption* guideline);

/**
 * @brief Set the Id of the auxiliary line.
 *
 * @param guideline auxiliary line information.
 * @param value id, must be unique and cannot have the same name as the component in the container.
 * @param index auxiliary line index value.
 * @since 12
 */
void Keels_ArkUI_GuidelineOption_SetId(Keels_ArkUI_GuidelineOption* guideline, const char* value, int32_t index);

/**
 * @brief Set the direction of the auxiliary line.
 *
 * @param guideline auxiliary line information.
 * @param value direction.
 * @param index auxiliary line index value.
 * @since 12
 */
void Keels_ArkUI_GuidelineOption_SetDirection(
    Keels_ArkUI_GuidelineOption* guideline, Keels_ArkUI_Axis value, int32_t index);

/**
 * @brief Set the distance from the left or top of the container.
 *
 * @param guideline auxiliary line information.
 * @param value The distance from the left or top of the container.
 * @param index auxiliary line index value.
 * @since 12
 */
void Keels_ArkUI_GuidelineOption_SetPositionStart(Keels_ArkUI_GuidelineOption* guideline, float value, int32_t index);

/**
 * @brief Set the distance from the right or bottom of the container.
 *
 * @param guideline auxiliary line information.
 * @param value The distance from the right side or bottom of the container.
 * @param index auxiliary line index value.
 * @since 12
 */
void Keels_ArkUI_GuidelineOption_SetPositionEnd(Keels_ArkUI_GuidelineOption* guideline, float value, int32_t index);

/**
 * @brief Get the Id of the auxiliary line.
 *
 * @param guideline auxiliary line information.
 * @param index auxiliary line index value.
 * @return Id.
 * @since 12
 */
const char* Keels_ArkUI_GuidelineOption_GetId(Keels_ArkUI_GuidelineOption* guideline, int32_t index);

/**
 * @brief Get the direction of the auxiliary line.
 *
 * @param guideline auxiliary line information.
 * @param index auxiliary line index value.
 * @return direction.
 * @since 12
 */
Keels_ArkUI_Axis Keels_ArkUI_GuidelineOption_GetDirection(Keels_ArkUI_GuidelineOption* guideline, int32_t index);

/**
 * @brief Get the distance from the left or top of the container.
 *
 * @param guideline auxiliary line information.
 * @param index auxiliary line index value.
 * @return The distance from the left or top of the container.
 * @since 12
 */
float Keels_ArkUI_GuidelineOption_GetPositionStart(Keels_ArkUI_GuidelineOption* guideline, int32_t index);

/**
 * @brief Get the distance from the right side or bottom of the container.
 *
 * @param guideline auxiliary line information.
 * @param index auxiliary line index value.
 * @return The distance from the right side or bottom of the container.
 * @since 12
 */
float Keels_ArkUI_GuidelineOption_GetPositionEnd(Keels_ArkUI_GuidelineOption* guideline, int32_t index);

/**
 * @brief creates barrier information within the RelativeContaine container.
 *
 * @param size Number of barriers.
 * @return barrier information.
 * @since 12
 */
Keels_ArkUI_BarrierOption* Keels_ArkUI_BarrierOption_Create(int32_t size);

/**
 * @brief Destroy barrier information.
 *
 * @param barrierStyle barrier information.
 * @since 12
 */
void Keels_ArkUI_BarrierOption_Dispose(Keels_ArkUI_BarrierOption* barrierStyle);

/**
 * @brief Set the Id of the barrier.
 *
 * @param barrierStyle barrier information.
 * @param value id, must be unique and cannot have the same name as the component in the container.
 * @param index Barrier index value.
 * @since 12
 */
void Keels_ArkUI_BarrierOption_SetId(Keels_ArkUI_BarrierOption* barrierStyle, const char* value, int32_t index);

/**
 * @brief Set the direction of the barrier.
 *
 * @param barrierStyle barrier information.
 * @param value direction.
 * @param index Barrier index value.
 * @since 12
 */
void Keels_ArkUI_BarrierOption_SetDirection(
    Keels_ArkUI_BarrierOption* barrierStyle, Keels_ArkUI_BarrierDirection value, int32_t index);

/**
 * @brief Sets the dependent component of the barrier.
 *
 * @param barrierStyle barrier information.
 * @param value The ID of the dependent component.
 * @param index Barrier index value.
 * @since 12
 */
void Keels_ArkUI_BarrierOption_SetReferencedId(
    Keels_ArkUI_BarrierOption* barrierStyle, const char* value, int32_t index);

/**
 * @brief Get the Id of the barrier.
 *
 * @param barrierStyle auxiliary line information.
 * @param index auxiliary line index value.
 * @return The Id of the barrier.
 * @since 12
 */
const char* Keels_ArkUI_BarrierOption_GetId(Keels_ArkUI_BarrierOption* barrierStyle, int32_t index);

/**
 * @brief Gets the direction of the barrier.
 *
 * @param barrierStyle auxiliary line information.
 * @param index auxiliary line index value.
 * @return The direction of the barrier.
 * @since 12
 */
Keels_ArkUI_BarrierDirection Keels_ArkUI_BarrierOption_GetDirection(
    Keels_ArkUI_BarrierOption* barrierStyle, int32_t index);

/**
 * @brief Get the dependent components of the barrier.
 *
 * @param barrierStyle auxiliary line information.
 * @param index auxiliary line index value.
 * @param referencedIndex dependent component Id index value.
 * @return The barrier's dependent components.
 * @since 12
 */
const char* Keels_ArkUI_BarrierOption_GetReferencedId(
    Keels_ArkUI_BarrierOption* barrierStyle, int32_t index, int32_t referencedIndex);

/**
 * @brief Gets the number of dependent components of the barrier.
 *
 * @param barrierStyle auxiliary line information.
 * @param index auxiliary line index value.
 * @return The number of dependent components of the barrier.
 * @since 12
 */
int32_t Keels_ArkUI_BarrierOption_GetReferencedIdSize(Keels_ArkUI_BarrierOption* barrierStyle, int32_t index);

/**
 * @brief creates alignment rule information for subcomponents in relative containers.
 *
 * @return Alignment rule information.
 * @since 12
 */
Keels_ArkUI_AlignmentRuleOption* Keels_ArkUI_AlignmentRuleOption_Create(void);

/**
 * @brief Destroys the alignment rule information of subcomponents in relative containers.
 *
 * @param option Alignment rule information of subcomponents in the relative container.
 * @since 12
 */
void Keels_ArkUI_AlignmentRuleOption_Dispose(Keels_ArkUI_AlignmentRuleOption* option);

/**
 * @brief Set the start alignment parameter.
 *
 * @param option Alignment rule information of subcomponents in the relative container.
 * @param id The id value of the anchor component.
 * @param value Alignment relative to the anchor component.
 * @since 12
 */
void Keels_ArkUI_AlignmentRuleOption_SetStart(
    Keels_ArkUI_AlignmentRuleOption* option, const char* id, Keels_ArkUI_HorizontalAlignment alignment);

/**
 * @brief Set the end alignment parameter.
 *
 * @param option Alignment rule information of subcomponents in the relative container.
 * @param id The id value of the anchor component.
 * @param value Alignment relative to the anchor component.
 * @since 12
 */
void Keels_ArkUI_AlignmentRuleOption_SetEnd(
    Keels_ArkUI_AlignmentRuleOption* option, const char* id, Keels_ArkUI_HorizontalAlignment alignment);

/**
 * @brief Set the parameters for horizontal center alignment.
 *
 * @param option Alignment rule information of subcomponents in the relative container.
 * @param id The id value of the anchor component.
 * @param value Alignment relative to anchor component
 * @since 12
 */
void Keels_ArkUI_AlignmentRuleOption_SetCenterHorizontal(
    Keels_ArkUI_AlignmentRuleOption* option, const char* id, Keels_ArkUI_HorizontalAlignment alignment);

/**
 * @brief Set the parameters for top alignment.
 *
 * @param option Alignment rule information of subcomponents in the relative container.
 * @param id The id value of the anchor component.
 * @param value Alignment relative to anchor component
 * @since 12
 */
void Keels_ArkUI_AlignmentRuleOption_SetTop(
    Keels_ArkUI_AlignmentRuleOption* option, const char* id, Keels_ArkUI_VerticalAlignment alignment);

/**
 * @brief Set the bottom alignment parameters.
 *
 * @param option Alignment rule information of subcomponents in the relative container.
 * @param id The id value of the anchor component.
 * @param value Alignment relative to anchor component
 * @since 12
 */
void Keels_ArkUI_AlignmentRuleOption_SetBottom(
    Keels_ArkUI_AlignmentRuleOption* option, const char* id, Keels_ArkUI_VerticalAlignment alignment);

/**
 * @brief Set the parameters for vertical center alignment.
 *
 * @param option Alignment rule information of subcomponents in the relative container.
 * @param id The id value of the anchor component.
 * @param value Alignment relative to the anchor component.
 * @since 12
 */
void Keels_ArkUI_AlignmentRuleOption_SetCenterVertical(
    Keels_ArkUI_AlignmentRuleOption* option, const char* id, Keels_ArkUI_VerticalAlignment alignment);

/**
 * @brief Sets the horizontal offset parameter of the component under the anchor point constraint.
 *
 * @param option Alignment rule information of subcomponents in the relative container.
 * @param horizontal bias value in the horizontal direction.
 * @since 12
 */
void Keels_ArkUI_AlignmentRuleOption_SetBiasHorizontal(Keels_ArkUI_AlignmentRuleOption* option, float horizontal);

/**
 * @brief Set the vertical offset parameter of the component under the anchor point constraint.
 *
 * @param option Alignment rule information of subcomponents in the relative container.
 * @param horizontal bias value in the vertical direction.
 * @since 12
 */
void Keels_ArkUI_AlignmentRuleOption_SetBiasVertical(Keels_ArkUI_AlignmentRuleOption* option, float vertical);

/**
 * @brief Get the Id of the start-aligned parameter.
 *
 * @param option Alignment rule information of subcomponents in the relative container.
 * @return The id value of the anchor component.
 * @since 12
 */
const char* Keels_ArkUI_AlignmentRuleOption_GetStartId(Keels_ArkUI_AlignmentRuleOption* option);

/**
 * @brief Gets the alignment of the start-aligned parameter.
 *
 * @param option Alignment rule information of subcomponents in the relative container.
 * @return The alignment of the parameters.
 * @since 12
 */
Keels_ArkUI_HorizontalAlignment Keels_ArkUI_AlignmentRuleOption_GetStartAlignment(
    Keels_ArkUI_AlignmentRuleOption* option);

/**
 * @brief Get the end alignment parameter.
 *
 * @param option Alignment rule information of subcomponents in the relative container.
 * @return End-aligned parameter id.
 * @since 12
 */
const char* Keels_ArkUI_AlignmentRuleOption_GetEndId(Keels_ArkUI_AlignmentRuleOption* option);

/**
 * @brief Get the end alignment parameter.
 *
 * @param option Alignment rule information of subcomponents in the relative container.
 * @return The alignment of the end-aligned parameter.
 * @since 12
 */
Keels_ArkUI_HorizontalAlignment Keels_ArkUI_AlignmentRuleOption_GetEndAlignment(
    Keels_ArkUI_AlignmentRuleOption* option);

/**
 * @brief Gets the parameters of horizontal center alignment.
 *
 * @param option Alignment rule information of subcomponents in the relative container.
 * @return The id of the parameter of horizontal center alignment.
 * @since 12
 */
const char* Keels_ArkUI_AlignmentRuleOption_GetCenterIdHorizontal(Keels_ArkUI_AlignmentRuleOption* option);

/**
 * @brief Gets the parameters of horizontal center alignment.
 *
 * @param option Alignment rule information of subcomponents in the relative container.
 * @return The alignment of the horizontally centered alignment parameter.
 * @since 12
 */
Keels_ArkUI_HorizontalAlignment Keels_ArkUI_AlignmentRuleOption_GetCenterAlignmentHorizontal(
    Keels_ArkUI_AlignmentRuleOption* option);

/**
 * @brief Get the top-aligned parameters.
 *
 * @param option Alignment rule information of subcomponents in the relative container.
 * @return Top aligned parameter id.
 * @since 12
 */
const char* Keels_ArkUI_AlignmentRuleOption_GetTopId(Keels_ArkUI_AlignmentRuleOption* option);

/**
 * @brief Get the top-aligned parameters.
 *
 * @param option Alignment rule information of subcomponents in the relative container.
 * @return The alignment of the top-aligned parameter.
 * @since 12
 */
Keels_ArkUI_VerticalAlignment Keels_ArkUI_AlignmentRuleOption_GetTopAlignment(Keels_ArkUI_AlignmentRuleOption* option);

/**
 * @brief Get the bottom alignment parameters.
 *
 * @param option Alignment rule information of subcomponents in the relative container.
 * @return The id of the bottom-aligned parameter.
 * @since 12
 */
const char* Keels_ArkUI_AlignmentRuleOption_GetBottomId(Keels_ArkUI_AlignmentRuleOption* option);

/**
 * @brief Get the bottom alignment parameters.
 *
 * @param option Alignment rule information of subcomponents in the relative container.
 * @return The alignment of the bottom-aligned parameter.
 * @since 12
 */
Keels_ArkUI_VerticalAlignment Keels_ArkUI_AlignmentRuleOption_GetBottomAlignment(
    Keels_ArkUI_AlignmentRuleOption* option);

/**
 * @brief Gets the parameters of vertical center alignment.
 *
 * @param option Alignment rule information of subcomponents in the relative container.
 * @return The id of the vertical center alignment parameter.
 * @since 12
 */
const char* Keels_ArkUI_AlignmentRuleOption_GetCenterIdVertical(Keels_ArkUI_AlignmentRuleOption* option);

/**
 * @brief Gets the parameters of vertical center alignment.
 *
 * @param option Alignment rule information of subcomponents in the relative container.
 * @return The alignment of the vertical center alignment parameter.
 * @since 12
 */
Keels_ArkUI_VerticalAlignment Keels_ArkUI_AlignmentRuleOption_GetCenterAlignmentVertical(
    Keels_ArkUI_AlignmentRuleOption* option);

/**
 * @brief Get the bias value in the horizontal direction.
 *
 * @param option Alignment rule information of subcomponents in the relative container.
 * @return The bias value in the horizontal direction.
 * @since 12
 */
float Keels_ArkUI_AlignmentRuleOption_GetBiasHorizontal(Keels_ArkUI_AlignmentRuleOption* option);

/**
 * @brief Get the bias value in the vertical direction.
 *
 * @param option Alignment rule information of subcomponents in the relative container.
 * @return bias value in vertical direction.
 * @since 12
 */
float Keels_ArkUI_AlignmentRuleOption_GetBiasVertical(Keels_ArkUI_AlignmentRuleOption* option);

/**
 * @brief Creates a navigation indicator.
 *
 * @param type Indicates the type of the indicator.
 * @return Returns the pointer to the new indicator.
 * @since 12
 */
Keels_ArkUI_SwiperIndicator* Keels_ArkUI_SwiperIndicator_Create(Keels_ArkUI_SwiperIndicatorType type);

/**
 * @brief Destroys the pointer to the indicator.
 *
 * @param indicator Indicates the pointer to the indicator.
 * @since 12
 */
void Keels_ArkUI_SwiperIndicator_Dispose(Keels_ArkUI_SwiperIndicator* indicator);

/**
 * @brief Sets the distance between the navigation point and the start of the swiper.
 *
 * @param indicator Indicates the pointer to the indicator.
 * @param value Indicates the distance between the navigation point and the start of the swiper.
 * @since 12
 */
void Keels_ArkUI_SwiperIndicator_SetStartPosition(Keels_ArkUI_SwiperIndicator* indicator, float value);

/**
 * @brief Obtains the distance between the navigation point and the start of the swiper.
 *
 * @param indicator Indicates the pointer to the indicator.
 * @return Returns the distance between the navigation point and the start of the swiper.
 * @since 12
 */
float Keels_ArkUI_SwiperIndicator_GetStartPosition(Keels_ArkUI_SwiperIndicator* indicator);

/**
 * @brief Sets the distance between the navigation point and the top of the swiper.
 *
 * @param indicator Indicates the pointer to the indicator.
 * @param value Indicates the distance between the navigation point and the top of the swiper.
 * @since 12
 */
void Keels_ArkUI_SwiperIndicator_SetTopPosition(Keels_ArkUI_SwiperIndicator* indicator, float value);

/**
 * @brief Obtains the distance between the navigation point and the top of the swiper.
 *
 * @param indicator Indicates the pointer to the indicator.
 * @return Returns the distance between the navigation point and the top of the swiper.
 * @since 12
 */
float Keels_ArkUI_SwiperIndicator_GetTopPosition(Keels_ArkUI_SwiperIndicator* indicator);

/**
 * @brief Sets the distance between the navigation point and the end of the swiper.
 *
 * @param indicator Indicates the pointer to the indicator.
 * @param value Indicates the distance between the navigation point and the end of the swiper.
 * @since 12
 */
void Keels_ArkUI_SwiperIndicator_SetEndPosition(Keels_ArkUI_SwiperIndicator* indicator, float value);

/**
 * @brief Obtains the distance between the navigation point and the end of the swiper.
 *
 * @param indicator Indicates the pointer to the indicator.
 * @return Returns the distance between the navigation point and the end of the swiper.
 * @since 12
 */
float Keels_ArkUI_SwiperIndicator_GetEndPosition(Keels_ArkUI_SwiperIndicator* indicator);

/**
 * @brief Sets the distance between the navigation point and the bottom of the swiper.
 *
 * @param indicator Indicates the pointer to the indicator.
 * @param value Indicates the distance between the navigation point and the bottom of the swiper.
 * @since 12
 */
void Keels_ArkUI_SwiperIndicator_SetBottomPosition(Keels_ArkUI_SwiperIndicator* indicator, float value);

/**
 * @brief Obtains the distance between the navigation point and the bottom of the swiper.
 *
 * @param indicator Indicates the pointer to the indicator.
 * @return Returns the distance between the navigation point and the bottom of the swiper.
 * @since 12
 */
float Keels_ArkUI_SwiperIndicator_GetBottomPosition(Keels_ArkUI_SwiperIndicator* indicator);

/**
 * @brief Sets the width of the dot for the dot indicator.
 *
 * @param indicator Indicates the pointer to the indicator.
 * @param value Indicates the width of the dot for the dot indicator.
 * @since 12
 */
void Keels_ArkUI_SwiperIndicator_SetItemWidth(Keels_ArkUI_SwiperIndicator* indicator, float value);

/**
 * @brief Obtains the width of the dot for the dot indicator.
 *
 * @param indicator Indicates the pointer to the indicator.
 * @return Returns the width of the dot for the dot indicator.
 * @since 12
 */
float Keels_ArkUI_SwiperIndicator_GetItemWidth(Keels_ArkUI_SwiperIndicator* indicator);

/**
 * @brief Sets the height of the dot for the dot indicator.
 *
 * @param indicator Indicates the pointer to the indicator.
 * @param value Indicates the height of the dot for the dot indicator.
 * @since 12
 */
void Keels_ArkUI_SwiperIndicator_SetItemHeight(Keels_ArkUI_SwiperIndicator* indicator, float value);

/**
 * @brief  Obtains the height of the dot for the dot indicator.
 *
 * @param indicator Indicates the pointer to the indicator.
 * @return Returns the height of the dot for the dot indicator.
 * @since 12
 */
float Keels_ArkUI_SwiperIndicator_GetItemHeight(Keels_ArkUI_SwiperIndicator* indicator);

/**
 * @brief Sets the width of the selected dot for the dot indicator.
 *
 * @param indicator Indicates the pointer to the indicator.
 * @param value Indicates the width of the selected dot for the dot indicator.
 * @since 12
 */
void Keels_ArkUI_SwiperIndicator_SetSelectedItemWidth(Keels_ArkUI_SwiperIndicator* indicator, float value);

/**
 * @brief  Obtains the width of the selected dot for the dot indicator.
 *
 * @param indicator Indicates the pointer to the indicator.
 * @return Returns the width of the selected dot for the dot indicator.
 * @since 12
 */
float Keels_ArkUI_SwiperIndicator_GetSelectedItemWidth(Keels_ArkUI_SwiperIndicator* indicator);

/**
 * @brief Sets the height of the selected dot for the dot indicator.
 *
 * @param indicator Indicates the pointer to the indicator.
 * @param value Indicates the height of the selected dot for the dot indicator.
 * @since 12
 */
void Keels_ArkUI_SwiperIndicator_SetSelectedItemHeight(Keels_ArkUI_SwiperIndicator* indicator, float value);

/**
 * @brief  Obtains the height of the selected dot for the dot indicator.
 *
 * @param indicator Indicates the pointer to the indicator.
 * @return Returns the height of the selected dot for the dot indicator.
 * @since 12
 */
float Keels_ArkUI_SwiperIndicator_GetSelectedItemHeight(Keels_ArkUI_SwiperIndicator* indicator);

/**
 * @brief Sets whether to display the mask style of the dot navigation indicator.
 *
 * @param indicator Indicates the pointer to the indicator.
 * @param mask Whether to display the mask style. True means to display.
 * @since 12
 */
void Keels_ArkUI_SwiperIndicator_SetMask(Keels_ArkUI_SwiperIndicator* indicator, int32_t mask);

/**
 * @brief Obtains whether to display the mask style of the dot navigation indicator.
 *
 * @param indicator Indicates the pointer to the indicator.
 * @return Returns whether to display the mask style. True means to display.
 * @since 12
 */
int32_t Keels_ArkUI_SwiperIndicator_GetMask(Keels_ArkUI_SwiperIndicator* indicator);

/**
 * @brief Sets the color of the dot navigation indicator.
 *
 * @param indicator Indicates the pointer to the indicator.
 * @param color the color of the dot navigation indicator, in 0xARGB format.
 * @since 12
 */
void Keels_ArkUI_SwiperIndicator_SetColor(Keels_ArkUI_SwiperIndicator* indicator, uint32_t color);

/**
 * @brief Obtains the color of the dot navigation indicator.
 *
 * @param indicator Indicates the pointer to the indicator.
 * @return Returns the color of the dot navigation indicator, in 0xARGB format.
 * @since 12
 */
uint32_t Keels_ArkUI_SwiperIndicator_GetColor(Keels_ArkUI_SwiperIndicator* indicator);

/**
 * @brief Sets the color of the selected dot for the navigation indicator.
 *
 * @param indicator Indicates the pointer to the indicator.
 * @param color the color of the selected dot, in 0xARGB format.
 * @since 12
 */
void Keels_ArkUI_SwiperIndicator_SetSelectedColor(Keels_ArkUI_SwiperIndicator* indicator, uint32_t selectedColor);

/**
 * @brief Obtains the color of the selected dot for the dot navigation indicator.
 *
 * @param indicator Indicates the pointer to the indicator.
 * @return Returns the color of the selected dot, in 0xARGB format.
 * @since 12
 */
uint32_t Keels_ArkUI_SwiperIndicator_GetSelectedColor(Keels_ArkUI_SwiperIndicator* indicator);

/**
 * @brief Sets the number of maxDisplayCount for the dot navigation indicator.
 *
 * @param indicator Indicates the pointer to the indicator.
 * @param maxDisplayCount the maxDisplayCount of the navigation dot, span is 6-9.
 * @return Error code.
 *         {@link KEELS_ARKUI_ERROR_CODE_NO_ERROR} Success.
 *         {@link KEELS_ARKUI_ERROR_CODE_PARAM_INVALID} Function parameter exception.
 * @since 12
 */
int32_t Keels_ArkUI_SwiperIndicator_SetMaxDisplayCount(Keels_ArkUI_SwiperIndicator* indicator, int32_t maxDisplayCount);

/**
 * @brief Obtains the number of maxDisplayCount for the dot navigation indicator.
 *
 * @param indicator Indicates the pointer to the indicator.
 * @return Returns the number of the maxDisplayCount, span is 6-9.
 * @since 12
 */
int32_t Keels_ArkUI_SwiperIndicator_GetMaxDisplayCount(Keels_ArkUI_SwiperIndicator* indicator);

/**
 * @brief Create a configuration item for the ListitemSwipeActionItem interface settings.
 *
 * @return List Item SwipeActionItem configuration item instance.
 * @since 12
 */
Keels_ArkUI_ListItemSwipeActionItem* Keels_ArkUI_ListItemSwipeActionItem_Create();

/**
 * @brief Destroy the ListitemSwipeActionItem instance.
 *
 * @param item List Item SwipeActionItem instance to be destroyed.
 * @since 12
 */
void Keels_ArkUI_ListItemSwipeActionItem_Dispose(Keels_ArkUI_ListItemSwipeActionItem* item);

/**
 * @brief Set the layout content of ListItem SwipeActionItem.
 *
 * @param item List Item SwipeActionItem instance.
 * @param node Layout information.
 * @since 12
 */
void Keels_ArkUI_ListItemSwipeActionItem_SetContent(
    Keels_ArkUI_ListItemSwipeActionItem* item, Keels_ArkUI_NodeHandle node);

/**
 * @brief Set the threshold for long-distance sliding deletion distance of components.
 *
 * @param item List Item SwipeActionItem instance.
 * @param distance Component long-distance sliding deletion distance threshold.
 * @since 12
 */
void Keels_ArkUI_ListItemSwipeActionItem_SetActionAreaDistance(
    Keels_ArkUI_ListItemSwipeActionItem* item, float distance);

/**
 * @brief Obtain the threshold for long-distance sliding deletion distance of components.
 *
 * @param item List Item SwipeActionItem instance.
 * @return Component long-distance sliding deletion distance threshold. Return value on exception: 0.
 * @since 12
 */
float Keels_ArkUI_ListItemSwipeActionItem_GetActionAreaDistance(Keels_ArkUI_ListItemSwipeActionItem* item);

/**
 * @brief Set the event to be called when a sliding entry enters the deletion area.
 *
 * @param item List Item SwipeActionItem instance.
 * @param callback Callback Events.
 * @since 12
 */
void Keels_ArkUI_ListItemSwipeActionItem_SetOnEnterActionArea(
    Keels_ArkUI_ListItemSwipeActionItem* item, void (*callback)());

/**
 * @brief Set the event triggered when a sliding entry enters the deletion area.
 *
 * @param option List Item SwipeActionItem instance.
 * @param userData User defined data.
 * @param callback Callback Events.
 * @since 12
 */
void Keels_ArkUI_ListItemSwipeActionItem_SetOnEnterActionAreaWithUserData(
    Keels_ArkUI_ListItemSwipeActionItem* item, void* userData, void (*callback)(void* userData));

/**
 * @brief Set the event to be called when a component enters the long-range deletion area and deletes a ListItem.
 *
 * @param item List Item SwipeActionItem instance.
 * @param callback Callback Events.
 * @since 12
 */
void Keels_ArkUI_ListItemSwipeActionItem_SetOnAction(Keels_ArkUI_ListItemSwipeActionItem* item, void (*callback)());

/**
 * @brief Set the event triggered when a component enters the long-range deletion area and deletes a ListItem.
 *
 * @param option List Item SwipeActionItem instance.
 * @param userData User defined data.
 * @param callback Callback Events.
 * @since 12
 */
void Keels_ArkUI_ListItemSwipeActionItem_SetOnActionWithUserData(
    Keels_ArkUI_ListItemSwipeActionItem* item, void* userData, void (*callback)(void* userData));

/**
 * @brief Set the event to be called when a sliding entry exits the deletion area.
 *
 * @param item List Item SwipeActionItem instance.
 * @param callback Callback Events.
 * @since 12
 */
void Keels_ArkUI_ListItemSwipeActionItem_SetOnExitActionArea(
    Keels_ArkUI_ListItemSwipeActionItem* item, void (*callback)());

/**
 * @brief Set the event triggered when a sliding entry exits the deletion area.
 *
 * @param option List Item SwipeActionItem instance.
 * @param userData User defined data.
 * @param callback Callback Events.
 * @since 12
 */
void Keels_ArkUI_ListItemSwipeActionItem_SetOnExitActionAreaWithUserData(
    Keels_ArkUI_ListItemSwipeActionItem* item, void* userData, void (*callback)(void* userData));

/**
 * @brief Set the event triggered when the sliding state of a list item changes.
 *
 * @param item List Item SwipeActionItem instance.
 * @param callback Callback Events.
 *        swipeActionState The changed state.
 * @since 12
 */
void Keels_ArkUI_ListItemSwipeActionItem_SetOnStateChange(
    Keels_ArkUI_ListItemSwipeActionItem* item, void (*callback)(Keels_ArkUI_ListItemSwipeActionState swipeActionState));

/**
 * @brief Set the event triggered when the sliding state of a list item changes.
 *
 * @param option List Item SwipeActionItem instance.
 * @param userData User defined data.
 * @param callback Callback Events.
 *        swipeActionState The changed state.
 * @since 12
 */
void Keels_ArkUI_ListItemSwipeActionItem_SetOnStateChangeWithUserData(Keels_ArkUI_ListItemSwipeActionItem* item,
    void* userData, void (*callback)(Keels_ArkUI_ListItemSwipeActionState swipeActionState, void* userData));

/**
 * @brief Create a configuration item for the ListitemSwipeActionOption interface settings.
 *
 * @return List Item SwipeActionOption configuration item instance.
 * @since 12
 */
Keels_ArkUI_ListItemSwipeActionOption* Keels_ArkUI_ListItemSwipeActionOption_Create();

/**
 * @brief Destroy the ListitemSwipeActionOption instance.
 *
 * @param option List Item SwipeActionOption instance to be destroyed.
 * @since 12
 */
void Keels_ArkUI_ListItemSwipeActionOption_Dispose(Keels_ArkUI_ListItemSwipeActionOption* option);

/**
 * @brief Set the layout content on the left (vertical layout) or top (horizontal layout)
 * of the ListItem SwipeActionItem.
 *
 * @param option List Item SwipeActionItem instance.
 * @param builder Layout information.
 * @since 12
 */
void Keels_ArkUI_ListItemSwipeActionOption_SetStart(
    Keels_ArkUI_ListItemSwipeActionOption* option, Keels_ArkUI_ListItemSwipeActionItem* item);

/**
 * @brief Set the layout content on the right (vertical layout) or bottom (horizontal layout)
 * of the ListItem SwipeActionItem.
 *
 * @param option List Item SwipeActionItem instance.
 * @param builder Layout information.
 * @since 12
 */
void Keels_ArkUI_ListItemSwipeActionOption_SetEnd(
    Keels_ArkUI_ListItemSwipeActionOption* option, Keels_ArkUI_ListItemSwipeActionItem* item);

/**
 * @brief Set the sliding effect.
 *
 * @param option List Item SwipeActionItem instance.
 * @param edgeEffect Sliding effect.
 * @since 12
 */
void Keels_ArkUI_ListItemSwipeActionOption_SetEdgeEffect(
    Keels_ArkUI_ListItemSwipeActionOption* option, Keels_ArkUI_ListItemSwipeEdgeEffect edgeEffect);

/**
 * @brief Get the sliding effect.
 *
 * @param option List Item SwipeActionItem instance.
 * @return Sliding effect. The default return value is ARKUI-LIST-ITEM-SWIPE-EDGE-EFFECT SPRING.
 * @since 12
 */
int32_t Keels_ArkUI_ListItemSwipeActionOption_GetEdgeEffect(Keels_ArkUI_ListItemSwipeActionOption* option);

/**
 * @brief The event called when the sliding operation offset changes.
 *
 * @param option List Item SwipeActionItem instance.
 * @param callback Callback Events.
 *        offset Slide offset.
 * @since 12
 */
void Keels_ArkUI_ListItemSwipeActionOption_SetOnOffsetChange(
    Keels_ArkUI_ListItemSwipeActionOption* option, void (*callback)(float offset));

/**
 * @brief Set the event triggered when the sliding operation offset changes.
 *
 * @param option List Item SwipeActionItem instance.
 * @param userData User defined data.
 * @param callback Callback Events.
 *        offset Slide offset.
 * @since 12
 */
void Keels_ArkUI_ListItemSwipeActionOption_SetOnOffsetChangeWithUserData(
    Keels_ArkUI_ListItemSwipeActionOption* option, void* userData, void (*callback)(float offset, void* userData));

/**
 * @brief 使用图片路径创建帧图片信息，图片格式为svg，png和jpg。
 *
 * @param src 图片路径。
 * @return 帧图片对象指针。
 * @since 12
 */
Keels_ArkUI_ImageAnimatorFrameInfo* Keels_ArkUI_ImageAnimatorFrameInfo_CreateFromString(char* src);

/**
 * @brief 使用 DrawableDescriptor 对象创建帧图片信息，图片格式为Resource和PixelMap。
 *
 * @param drawable 使用Resource或PixelMap创建的ArkUI_DrawableDescriptor对象指针。
 * @return 帧图片对象指针。
 * @since 12
 */
Keels_ArkUI_ImageAnimatorFrameInfo* Keels_ArkUI_ImageAnimatorFrameInfo_CreateFromDrawableDescriptor(
    Keels_ArkUI_DrawableDescriptor* drawable);

/**
 * @brief 销毁帧图片对象指针。
 *
 * @param imageInfo 帧图片对象指针。
 * @since 12
 */
void Keels_ArkUI_ImageAnimatorFrameInfo_Dispose(Keels_ArkUI_ImageAnimatorFrameInfo* imageInfo);

/**
 * @brief 设置图片宽度。
 *
 * @param imageInfo 帧图片对象指针。
 * @param width 图片宽度，单位为PX。
 * @since 12
 */
void Keels_ArkUI_ImageAnimatorFrameInfo_SetWidth(Keels_ArkUI_ImageAnimatorFrameInfo* imageInfo, int32_t width);

/**
 * @brief 获取图片宽度。
 *
 * @param imageInfo 帧图片对象指针。
 * @return 图片宽度，单位为PX，imageInfo为空指针时返回0。
 * @since 12
 */
int32_t Keels_ArkUI_ImageAnimatorFrameInfo_GetWidth(Keels_ArkUI_ImageAnimatorFrameInfo* imageInfo);

/**
 * @brief 设置图片高度。
 *
 * @param imageInfo 帧图片对象指针。
 * @param height 图片高度，单位为PX。
 * @since 12
 */
void Keels_ArkUI_ImageAnimatorFrameInfo_SetHeight(Keels_ArkUI_ImageAnimatorFrameInfo* imageInfo, int32_t height);

/**
 * @brief 获取图片高度。
 *
 * @param imageInfo 帧图片对象指针。
 * @return 图片高度，单位为PX，imageInfo为空指针时返回0。
 * @since 12
 */
int32_t Keels_ArkUI_ImageAnimatorFrameInfo_GetHeight(Keels_ArkUI_ImageAnimatorFrameInfo* imageInfo);

/**
 * @brief 设置图片相对于组件左上角的纵向坐标。
 *
 * @param imageInfo 帧图片对象指针。
 * @param top 图片相对于组件左上角的纵向坐标，单位为PX。
 * @since 12
 */
void Keels_ArkUI_ImageAnimatorFrameInfo_SetTop(Keels_ArkUI_ImageAnimatorFrameInfo* imageInfo, int32_t top);

/**
 * @brief 获取图片相对于组件左上角的纵向坐标。
 *
 * @param imageInfo 帧图片对象指针。
 * @return 图片相对于组件左上角的纵向坐标，单位为PX，imageInfo为空指针时返回0。
 * @since 12
 */
int32_t Keels_ArkUI_ImageAnimatorFrameInfo_GetTop(Keels_ArkUI_ImageAnimatorFrameInfo* imageInfo);

/**
 * @brief 设置图片相对于组件左上角的横向坐标。
 *
 * @param imageInfo 帧图片对象指针。
 * @param left 图片相对于组件左上角的横向坐标，单位为PX。
 * @since 12
 */
void Keels_ArkUI_ImageAnimatorFrameInfo_SetLeft(Keels_ArkUI_ImageAnimatorFrameInfo* imageInfo, int32_t left);

/**
 * @brief 获取图片相对于组件左上角的横向坐标。
 *
 * @param imageInfo 帧图片对象指针。
 * @return 图片相对于组件左上角的横向坐标，单位为PX，imageInfo为空指针时返回0。
 * @since 12
 */
int32_t Keels_ArkUI_ImageAnimatorFrameInfo_GetLeft(Keels_ArkUI_ImageAnimatorFrameInfo* imageInfo);

/**
 * @brief 设置图片的播放时长。
 *
 * @param imageInfo 帧图片对象指针。
 * @param duration 图片的播放时长，单位为毫秒。
 * @since 12
 */
void Keels_ArkUI_ImageAnimatorFrameInfo_SetDuration(Keels_ArkUI_ImageAnimatorFrameInfo* imageInfo, int32_t duration);

/**
 * @brief 获取图片的播放时长。
 *
 * @param imageInfo 帧图片对象指针。
 * @return 图片的播放时长，单位为毫秒，imageInfo为空指针时返回0。
 * @since 12
 */
int32_t Keels_ArkUI_ImageAnimatorFrameInfo_GetDuration(Keels_ArkUI_ImageAnimatorFrameInfo* imageInfo);

/**
 * @brief Create accessibility state.
 *
 * @return accessibility state object. If the object returns a null pointer,
 *         it indicates a creation failure, and the reason for the failure may be that the address space is full.
 * @since 12
 */
Keels_ArkUI_AccessibilityState* Keels_ArkUI_AccessibilityState_Create();

/**
 * @brief Dispose accessibility state.
 *
 * @param state accessibility state object.
 * @since 12
 */
void Keels_ArkUI_AccessibilityState_Dispose(Keels_ArkUI_AccessibilityState* state);

/**
 * @brief Set accessibility state disabled.
 *
 * @param state accessibility state object.
 * @param isDisabled accessibility state disabled， Value 1 indicates disabled and 0 indicates enbled.
 * @since 12
 */
void Keels_ArkUI_AccessibilityState_SetDisabled(Keels_ArkUI_AccessibilityState* state, int32_t isDisabled);

/**
 * @brief Get accessibility state disabled.
 *
 * @param state accessibility state object.
 * @return accessibility state disabled， Value 1 indicates disabled and 0 indicates enbled. The default value is 0.
 *         If the function parameter is abnormal, return the default value.
 * @since 12
 */
int32_t Keels_ArkUI_AccessibilityState_IsDisabled(Keels_ArkUI_AccessibilityState* state);

/**
 * @brief Set accessibility state selected.
 *
 * @param state accessibility state object.
 * @param isSelected accessibility state selected， Value 1 indicates selected， and 0 indicates not selected.
 *        The default value is 0.
 * @since 12
 */
void Keels_ArkUI_AccessibilityState_SetSelected(Keels_ArkUI_AccessibilityState* state, int32_t isSelected);

/**
 * @brief Get accessibility state selected.
 *
 * @param state accessibility state object.
 * @return accessibility state selected， Value 1 indicates selected， and 0 indicates not selected.
 *         The default value is 0.
 *         If the function parameter is abnormal, return the default value.
 * @since 12
 */
int32_t Keels_ArkUI_AccessibilityState_IsSelected(Keels_ArkUI_AccessibilityState* state);

/**
 * @brief Set accessibility checked state.
 *
 * @param state accessibility state object.
 * @param checkedState checked state，and uses the {@link Keels_ArkUI_AccessibilityCheckedState} enumeration value,
 *        The default value is ARKUI_ACCESSIBILITY_UNCHECKED.
 * @since 12
 */
void Keels_ArkUI_AccessibilityState_SetCheckedState(Keels_ArkUI_AccessibilityState* state, int32_t checkedState);

/**
 * @brief Get accessibility checked state.
 *
 * @param state accessibility state object.
 * @return checked state，and uses the {@link Keels_ArkUI_AccessibilityCheckedState} enumeration value,
 *         The default value is ARKUI_ACCESSIBILITY_UNCHECKED.
 *         If the function parameter is abnormal, return the default value.
 * @since 12
 */
int32_t Keels_ArkUI_AccessibilityState_GetCheckedState(Keels_ArkUI_AccessibilityState* state);

/**
 * @brief Create accessibility value.
 *
 * @return accessibility value object. If the object returns a null pointer,
 *         it indicates a creation failure, and the reason for the failure may be that the address space is full.
 * @since 12
 */
Keels_ArkUI_AccessibilityValue* Keels_ArkUI_AccessibilityValue_Create();

/**
 * @brief Dispose accessibility value.
 *
 * @param state accessibility value object.
 * @since 12
 */
void Keels_ArkUI_AccessibilityValue_Dispose(Keels_ArkUI_AccessibilityValue* value);

/**
 * @brief Set accessibility minimum value.
 *
 * @param value accessibility value object.
 * @param min minimum value based on range components, The default value is -1。
 * @since 12
 */
void Keels_ArkUI_AccessibilityValue_SetMin(Keels_ArkUI_AccessibilityValue* value, int32_t min);

/**
 * @brief Get accessibility minimum value.
 *
 * @param value accessibility value object.
 * @return minimum value based on range components, The default value is -1。
 *         If the function parameter is abnormal, return -1.
 * @since 12
 */
int32_t Keels_ArkUI_AccessibilityValue_GetMin(Keels_ArkUI_AccessibilityValue* value);

/**
 * @brief Set accessibility minimum value.
 *
 * @param value accessibility value object.
 * @param max maximum value based on range components, The default value is -1。
 * @since 12
 */
void Keels_ArkUI_AccessibilityValue_SetMax(Keels_ArkUI_AccessibilityValue* value, int32_t max);

/**
 * @brief Get accessibility minimum value.
 *
 * @param value accessibility value object.
 * @return maximum value based on range components, The default value is -1。
 *         If the function parameter is abnormal, return -1.
 * @since 12
 */
int32_t Keels_ArkUI_AccessibilityValue_GetMax(Keels_ArkUI_AccessibilityValue* value);

/**
 * @brief Set accessibility current value.
 *
 * @param value accessibility value object.
 * @param current value based on range components, The default value is -1。
 * @since 12
 */
void Keels_ArkUI_AccessibilityValue_SetCurrent(Keels_ArkUI_AccessibilityValue* value, int32_t current);

/**
 * @brief Get accessibility current value.
 *
 * @param value accessibility value object.
 * @return current value based on range components, The default value is -1。
 *         If the function parameter is abnormal, return -1.
 * @since 12
 */
int32_t Keels_ArkUI_AccessibilityValue_GetCurrent(Keels_ArkUI_AccessibilityValue* value);

/**
 * @brief Set accessibility text value.
 *
 * @param value accessibility value object.
 * @param text The textual description information of the component, which defaults to an empty string。
 * @since 12
 */
void Keels_ArkUI_AccessibilityValue_SetText(Keels_ArkUI_AccessibilityValue* value, const char* text);

/**
 * @brief Get accessibility text value。
 *
 * @param value accessibility value object.
 * @return The textual description information of the component, which defaults to an empty string;
 *         If the function parameter is abnormal, return null.
 * @since 12
 */
const char* Keels_ArkUI_AccessibilityValue_GetText(Keels_ArkUI_AccessibilityValue* value);
/**
 * @brief Create configuration items for the ListChildrenMainSize interface settings.
 *
 * @return ListChildrenMainSize configuration item instance.If the object returns a null pointer,
 *         it indicates a creation failure, and the reason for the failure may be that the address space is full.
 * @since 12
 */
Keels_ArkUI_ListChildrenMainSize* Keels_ArkUI_ListChildrenMainSizeOption_Create();

/**
 * @brief Destroy the ListChildrenMainSize instance.
 *
 * @param option The ListChildrenMainSize instance to be destroyed.
 * @since 12
 */
void Keels_ArkUI_ListChildrenMainSizeOption_Dispose(Keels_ArkUI_ListChildrenMainSize* option);

/**
 * @brief Set the default size of ChildrenMainSizeOption for the List component.
 *
 * @param option ListChildrenMainSize instance.
 * @param defaultMainSize The default size of the ListItem under the List, measured in vp.
 * @return Error code.
 *         {@link KEELS_ARKUI_ERROR_CODE_NO_ERROR} Success.
 *         {@link KEELS_ARKUI_ERROR_CODE_PARAM_INVALID} Function parameter exception.
 * @since 12
 */
int32_t Keels_ArkUI_ListChildrenMainSizeOption_SetDefaultMainSize(
    Keels_ArkUI_ListChildrenMainSize* option, float defaultMainSize);

/**
 * @brief Get the default size of ChildrenMainSizeOption for the List component.
 *
 * @param option ListChildrenMainSize instance.
 * @return The default size of the ListItem under the List is 0, measured in vp.
 *         When the option is a null pointer, it returns -1.
 * @since 12
 */
float Keels_ArkUI_ListChildrenMainSizeOption_GetDefaultMainSize(Keels_ArkUI_ListChildrenMainSize* option);

/**
 * @brief Reset the array size of ChildrenMainSizeOption for the List component.
 *
 * @param option ListChildrenMainSize instance.
 * @param totalSize Array size.
 * @since 12
 */
void Keels_ArkUI_ListChildrenMainSizeOption_Resize(Keels_ArkUI_ListChildrenMainSize* option, int32_t totalSize);

/**
 * @brief Resize the ChildrenMainSizeOption array operation on the List component.
 *
 * @param option ListChildrenMainSize instance.
 * @param index To modify the starting position of the MainSize array.
 * @param deleteCount The number of MainSize arrays to be deleted starting from index.
 * @param addCount The number of MainSize arrays to be added starting from index.
 * @return Error code.
 *         {@link KEELS_ARKUI_ERROR_CODE_NO_ERROR} Success.
 *         {@link KEELS_ARKUI_ERROR_CODE_PARAM_INVALID} Function parameter exception.
 * @since 12
 */
int32_t Keels_ArkUI_ListChildrenMainSizeOption_Splice(
    Keels_ArkUI_ListChildrenMainSize* option, int32_t index, int32_t deleteCount, int32_t addCount);

/**
 * @brief Update the value of the ChildrenMainSizeOption array in the List component.
 *
 * @param option ListChildrenMainSize instance.
 * @param index To modify the starting position of the MainSize array.
 * @param mainSize The actual modified value.
 * @return Error code.
 *         {@link KEELS_ARKUI_ERROR_CODE_NO_ERROR} Success.
 *         {@link KEELS_ARKUI_ERROR_CODE_PARAM_INVALID} Function parameter exception.
 * @since 12
 */
int32_t Keels_ArkUI_ListChildrenMainSizeOption_UpdateSize(
    Keels_ArkUI_ListChildrenMainSize* option, int32_t index, float mainSize);

/**
 * @brief Get the value of the ChildrenMainSizeOption array for the List component.
 *
 * @param option ListChildrenMainSize instance.
 * @param index The index position of the value to be obtained.
 * @return The value of the specific position of the array. If the function parameter is abnormal, return -1.
 * @since 12
 */
float Keels_ArkUI_ListChildrenMainSizeOption_GetMainSize(Keels_ArkUI_ListChildrenMainSize* option, int32_t index);

/**
 * @brief 创建自定义段落组件测量信息。
 *
 * @return CustomSpanMeasureInfo实例。
 * @since 12
 */
Keels_ArkUI_CustomSpanMeasureInfo* Keels_ArkUI_CustomSpanMeasureInfo_Create();

/**
 * @brief 销毁自定义段落组件测量信息。
 *
 * @since 12
 */
void Keels_ArkUI_CustomSpanMeasureInfo_Dispose(Keels_ArkUI_CustomSpanMeasureInfo* info);

/**
 * @brief 获取自定义段落组件的字体大小。
 *
 * @param info  自定义段落组件测量信息指针。
 * @return 字体大小。若函数参数异常，返回-1.0f。
 * @since 12
 */
float Keels_ArkUI_CustomSpanMeasureInfo_GetFontSize(Keels_ArkUI_CustomSpanMeasureInfo* info);

/**
 * @brief 创建自定义段落组件度量信息。
 *
 * @return CustomSpanMetrics实例。
 * @since 12
 */
Keels_ArkUI_CustomSpanMetrics* Keels_ArkUI_CustomSpanMetrics_Create();

/**
 * @brief 销毁自定义段落组件度量信息。
 *
 * @since 12
 */
void Keels_ArkUI_CustomSpanMetrics_Dispose(Keels_ArkUI_CustomSpanMetrics* metrics);

/**
 * @brief 设置自定义段落组件的宽度。
 *
 * @param metrics CustomSpanMetrics实例。
 * @param width 宽度大小，单位为px。
 * @return 错误码。
 *         {@link KEELS_ARKUI_ERROR_CODE_NO_ERROR} 成功。
 *         {@link KEELS_ARKUI_ERROR_CODE_PARAM_INVALID} 函数参数异常。
 * @since 12
 */
int32_t Keels_ArkUI_CustomSpanMetrics_SetWidth(Keels_ArkUI_CustomSpanMetrics* metrics, float width);

/**
 * @brief 设置自定义段落组件的高度。
 *
 * @param metrics CustomSpanMetrics实例。
 * @param height 高度大小，单位为px。
 * @return 错误码。
 *         {@link KEELS_ARKUI_ERROR_CODE_NO_ERROR} 成功。
 *         {@link KEELS_ARKUI_ERROR_CODE_PARAM_INVALID} 函数参数异常。
 * @since 12
 */
int32_t Keels_ArkUI_CustomSpanMetrics_SetHeight(Keels_ArkUI_CustomSpanMetrics* metrics, float height);

/**
 * @brief 创建自定义段落组件绘制信息。
 *
 * @return CustomSpanDrawInfo实例。
 * @since 12
 */
Keels_ArkUI_CustomSpanDrawInfo* Keels_ArkUI_CustomSpanDrawInfo_Create();

/**
 * @brief 销毁自定义段落组件绘制信息。
 *
 * @since 12
 */
void Keels_ArkUI_CustomSpanDrawInfo_Dispose(Keels_ArkUI_CustomSpanDrawInfo* info);

/**
 * @brief 获取自定义段落组件相对于挂载组件的x轴偏移值。
 *
 * @param info  自定义段落组件绘制信息指针。
 * @return x轴偏移值。若函数参数异常，返回0.0f。
 * @since 12
 */
float Keels_ArkUI_CustomSpanDrawInfo_GetXOffset(Keels_ArkUI_CustomSpanDrawInfo* info);

/**
 * @brief 获取自定义段落组件相对于挂载组件的上边距。
 *
 * @param info  自定义段落组件绘制信息指针。
 * @return 上边距值。若函数参数异常，返回0.0f。
 * @since 12
 */
float Keels_ArkUI_CustomSpanDrawInfo_GetLineTop(Keels_ArkUI_CustomSpanDrawInfo* info);

/**
 * @brief 获取自定义段落组件相对于挂载组件的下边距。
 *
 * @param info  自定义段落组件绘制信息指针。
 * @return 下边距值。若函数参数异常，返回0.0f。
 * @since 12
 */
float Keels_ArkUI_CustomSpanDrawInfo_GetLineBottom(Keels_ArkUI_CustomSpanDrawInfo* info);

/**
 * @brief 获取自定义段落组件相对于挂载组件的基线偏移量。
 *
 * @param info  自定义段落组件绘制信息指针。
 * @return 基线偏移量值。若函数参数异常，返回0.0f。
 * @since 12
 */
float Keels_ArkUI_CustomSpanDrawInfo_GetBaseline(Keels_ArkUI_CustomSpanDrawInfo* info);
#ifdef __cplusplus
};
#endif

#endif // KEELS_NATIVE_TYPE_H
/** @} */

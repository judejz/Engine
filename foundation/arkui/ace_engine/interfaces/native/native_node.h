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
 * @file native_node.h
 *
 * @brief Provides type definitions for <b>NativeNode</b> APIs.
 *
 * @library libace_ndk.z.so
 * @syscap SystemCapability.ArkUI.ArkUI.Full
 * @since 12
 */

#ifndef KEELS_NATIVE_NODE_H
#define KEELS_NATIVE_NODE_H

#include "native_type.h"
#include "ui_input_event.h"

#ifdef __cplusplus
extern "C" {
#endif

#define KEELS_MAX_NODE_SCOPE_NUM 1000

/**
 * @brief Enumerates ArkUI component types that can be created on the native side.
 *
 * @since 12
 */
typedef enum {
    /** Custom node. */
    KEELS_ARKUI_NODE_CUSTOM = 0,
    /** Text. */
    KEELS_ARKUI_NODE_TEXT = 1,
    /** Text span. */
    KEELS_ARKUI_NODE_SPAN = 2,
    /** Image span. */
    KEELS_ARKUI_NODE_IMAGE_SPAN = 3,
    /** Image. */
    KEELS_ARKUI_NODE_IMAGE = 4,
    /** Toggle. */
    KEELS_ARKUI_NODE_TOGGLE = 5,
    /** Loading icon. */
    KEELS_ARKUI_NODE_LOADING_PROGRESS = 6,
    /** Single-line text input. */
    KEELS_ARKUI_NODE_TEXT_INPUT = 7,
    /** Multi-line text input. */
    KEELS_ARKUI_NODE_TEXT_AREA = 8,
    /** Button. */
    KEELS_ARKUI_NODE_BUTTON = 9,
    /** Progress indicator. */
    KEELS_ARKUI_NODE_PROGRESS = 10,
    /** Check box. */
    KEELS_ARKUI_NODE_CHECKBOX = 11,
    /** XComponent. */
    KEELS_ARKUI_NODE_XCOMPONENT = 12,
    /** Date picker. */
    KEELS_ARKUI_NODE_DATE_PICKER = 13,
    /** Time picker. */
    KEELS_ARKUI_NODE_TIME_PICKER = 14,
    /** Text picker. */
    KEELS_ARKUI_NODE_TEXT_PICKER = 15,
    /** Calendar picker. */
    KEELS_ARKUI_NODE_CALENDAR_PICKER = 16,
    /** Slider. */
    KEELS_ARKUI_NODE_SLIDER = 17,
    /** Radio button. */
    KEELS_ARKUI_NODE_RADIO = 18,
    /** Frame-by-frame animation component. */
    KEELS_ARKUI_NODE_IMAGE_ANIMATOR = 19,
    /** Stack container. */
    KEELS_ARKUI_NODE_STACK = KEELS_MAX_NODE_SCOPE_NUM,
    /** Swiper. */
    KEELS_ARKUI_NODE_SWIPER,
    /** Scrolling container. */
    KEELS_ARKUI_NODE_SCROLL,
    /** List. */
    KEELS_ARKUI_NODE_LIST,
    /** List item. */
    KEELS_ARKUI_NODE_LIST_ITEM,
    /** List item group. */
    KEELS_ARKUI_NODE_LIST_ITEM_GROUP,
    /** Column container. */
    KEELS_ARKUI_NODE_COLUMN,
    /** Row container. */
    KEELS_ARKUI_NODE_ROW,
    /** Flex container. */
    KEELS_ARKUI_NODE_FLEX,
    /** Refresh component. */
    KEELS_ARKUI_NODE_REFRESH,
    /** Water flow container. */
    KEELS_ARKUI_NODE_WATER_FLOW,
    /** Water flow item. */
    KEELS_ARKUI_NODE_FLOW_ITEM,
    /** Relative layout component. */
    KEELS_ARKUI_NODE_RELATIVE_CONTAINER,
    /** Grid. */
    KEELS_ARKUI_NODE_GRID,
    /** Grid item. */
    KEELS_ARKUI_NODE_GRID_ITEM,
    /** Custom_Span. */
    KEELS_ARKUI_NODE_CUSTOM_SPAN,
} Keels_ArkUI_NodeType;

/**
 * @brief Defines the general input parameter structure of the {@link setAttribute} function.
 *
 * @since 12
 */
typedef struct {
    /** Numeric array. */
    const Keels_ArkUI_NumberValue* value;
    /** Size of the numeric array. */
    int32_t size;
    /** String type. */
    const char* string;
    /** Object type. */
    void* object;
} Keels_ArkUI_AttributeItem;

/**
 * @brief Defines the ArkUI style attributes that can be set on the native side.
 *
 * @since 12
 */
typedef enum {
    /**
     * @brief Defines the width attribute, which can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: width, in vp.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: width, in vp.
     *
     */
    KEELS_NODE_WIDTH = 0,
    /**
     * @brief Defines the height attribute, which can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: height, in vp.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: height, in vp.
     *
     */
    KEELS_NODE_HEIGHT,
    /**
     * @brief Defines the background color attribute, which can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].u32: background color. The value is in 0xARGB format. For example, 0xFFFF0000 indicates red.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].u32: background color. The value is in 0xARGB format. For example, 0xFFFF0000 indicates red.
     *
     */
    KEELS_NODE_BACKGROUND_COLOR,
    /**
     * @brief Defines the background image attribute, which can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .string: image address;
     * .value[0]?.i32: whether to repeat the image. Optional. The parameter type is {@link ArkUI_ImageRepeat}.
     * The default value is <b>KEELS_ARKUI_IMAGE_REPEAT_NONE</b>.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .string: image address;
     * .value[0].i32: whether to repeat the image. The parameter type is {@link ArkUI_ImageRepeat}.
     *
     */
    KEELS_NODE_BACKGROUND_IMAGE,
    /**
     * @brief Defines the padding attribute, which can be set, reset, and obtained as required through APIs.
     *
     * There are two formats of {@link Keels_ArkUI_AttributeItem} for setting the attribute value:
     * 1: Specify the same padding for the four directions.
     * .value[0].f32: padding, in vp.
     * 2: Specify different paddings for different directions.
     * .value[0].f32: top padding, in vp.
     * .value[1].f32: right padding, in vp.
     * .value[2].f32: bottom padding, in vp.
     * .value[3].f32: left padding, in vp.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: top padding, in vp.
     * .value[1].f32: right padding, in vp.
     * .value[2].f32: bottom padding, in vp.
     * .value[3].f32: left padding, in vp.
     *
     */
    KEELS_NODE_PADDING,
    /**
     * @brief Defines the component ID attribute, which can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .string: component ID.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .string: component ID.
     *
     */
    KEELS_NODE_ID,
    /**
     * @brief Defines the interactivity attribute, which can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: The value <b>true</b> means that the component can interact with users, and <b>false</b> means
     * the opposite.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: The value <b>1</b> means that the component can interact with users, and <b>0</b> means
     * the opposite.
     *
     */
    KEELS_NODE_ENABLED,
    /**
     * @brief Defines the margin attribute, which can be set, reset, and obtained as required through APIs.
     *
     * There are two formats of {@link Keels_ArkUI_AttributeItem} for setting the attribute value:
     * 1: Specify the same margin for the four directions.
     * .value[0].f32: margin, in vp.
     * 2: Specify different margins for different directions.
     * .value[0].f32: top margin, in vp.
     * .value[1].f32: right margin, in vp.
     * .value[2].f32: bottom margin, in vp.
     * .value[3].f32: left margin, in vp.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: top margin, in vp.
     * .value[1].f32: right margin, in vp.
     * .value[2].f32: bottom margin, in vp.
     * .value[3].f32: left margin, in vp.
     *
     */
    KEELS_NODE_MARGIN,
    /**
     * @brief Defines the translate attribute, which can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: distance to translate along the x-axis, in vp. The default value is <b>0</b>.
     * .value[1].f32: distance to translate along the y-axis, in vp. The default value is <b>0</b>.
     * .value[2].f32: distance to translate along the z-axis, in vp. The default value is <b>0</b>.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: distance to translate along the x-axis, in vp.
     * .value[1].f32: distance to translate along the y-axis, in vp.
     * .value[2].f32: distance to translate along the z-axis, in vp.
     *
     */
    KEELS_NODE_TRANSLATE,
    /**
     * @brief Defines the scale attribute, which can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: scale factor along the x-axis. The default value is <b>1</b>.
     * .value[1].f32: scale factor along the y-axis. The default value is <b>1</b>.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: scale factor along the x-axis.
     * .value[1].f32: scale factor along the y-axis.
     *
     */
    KEELS_NODE_SCALE,
    /**
     * @brief Defines the rotate attribute, which can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: X coordinate of the rotation axis vector. The default value is <b>0</b>.
     * .value[1].f32: Y coordinate of the rotation axis vector. The default value is <b>0</b>.
     * .value[2].f32: Z coordinate of the rotation axis vector. The default value is <b>0</b>.
     * .value[3].f32: rotation angle. The default value is <b>0</b>.
     * .value[4].f32: line of sight, that is, the distance from the viewpoint to the z=0 plane, in vp.
     * The default value is <b>0</b>.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: X coordinate of the rotation axis vector.
     * .value[1].f32: Y coordinate of the rotation axis vector.
     * .value[2].f32: Z coordinate of the rotation axis vector.
     * .value[3].f32: rotation angle.
     * .value[4].f32: line of sight, that is, the distance from the viewpoint to the z=0 plane, in vp.
     *
     */
    KEELS_NODE_ROTATE,
    /**
     * @brief Sets the brightness attribute, which can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: brightness value. The default value is <b>1.0</b>, and the recommended value range is [0, 2].
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: brightness value.
     *
     */
    KEELS_NODE_BRIGHTNESS,
    /**
     * @brief Sets the saturation attribute, which can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: saturation value. The default value is <b>1.0</b>, and the recommended value range is [0, 50].
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: saturation value.
     *
     */
    KEELS_NODE_SATURATION,
    /**
     * @brief Sets the blur attribute, which can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: blur radius. A larger value indicates a higher blur degree. If the value is <b>0</b>,
     * the component is not blurred. The unit is vp. The default value is <b>0.0</b>.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: blur radius. The larger the fuzzy radius, the more blurred the image. If the value is <b>0</b>,
     * the image is not blurred. The unit is vp.
     *
     */
    KEELS_NODE_BLUR,
    /**
     * @brief Sets the gradient attribute, which can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: start angle of the linear gradient. A positive value indicates a clockwise rotation from the
     * origin, (0, 0). The default value is <b>180</b>.
     * .value[1].i32: direction of the linear gradient. It does not take effect when <b>angle</b> is set.
     * The parameter type is {@link Keels_ArkUI_LinearGradientDirection}.
     * .value[2].i32: whether the colors are repeated. The default value is <b>false</b>.
     * .object: array of color stops, each of which consists of a color and its stop position.
     * The parameter type is {@link Keels_ArkUI_ColorStop}. Invalid colors are automatically skipped.
     * colors: colors of the color stops.
     * stops: stop positions of the color stops.
     * size: number of colors.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: start angle of the linear gradient.
     * .value[1].i32: direction of the linear gradient. It does not take effect when <b>angle</b> is set.
     * .value[2].i32: whether the colors are repeated.
     * .object: array of color stops, each of which consists of a color and its stop position.
     * The parameter type is {@link Keels_ArkUI_ColorStop}. Invalid colors are automatically skipped.
     * colors: colors of the color stops.
     * stops: stop positions of the color stops.
     * size: number of colors.
     *
     */
    KEELS_NODE_LINEAR_GRADIENT,
    /**
     * @brief Sets the alignment attribute, which can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: alignment mode. The data type is {@link Keels_ArkUI_Alignment}.
     * The default value is <b>KEELS_ARKUI_ALIGNMENT_CENTER</b>.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: alignment mode. The data type is {@link Keels_ArkUI_Alignment}.
     *
     */
    KEELS_NODE_ALIGNMENT,
    /**
     * @brief Defines the opacity attribute, which can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: opacity value. The value ranges from 0 to 1.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: opacity value. The value ranges from 0 to 1.
     *
     */
    KEELS_NODE_OPACITY,
    /**
     * @brief Defines the border width attribute, which can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * 1: .value[0].f32: width of the four borders.
     * 2: .value[0].f32: width of the top border.
     * .value[1].f32: width of the right border.
     * .value[2].f32: width of the bottom border.
     * .value[3].f32: width of the left border.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: width of the top border.
     * .value[1].f32: width of the right border.
     * .value[2].f32: width of the bottom border.
     * .value[3].f32: width of the left border.
     *
     */
    KEELS_NODE_BORDER_WIDTH,
    /**
     * @brief Defines the border corner radius attribute, which can be set, reset, and obtained as required through
     * APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * 1: .value[0].f32: radius of the four corners.
     * 2: .value[0].f32: radius of the upper left corner.
     * .value[1].f32: radius of the upper right corner.
     * .value[2].f32: radius of the lower left corner.
     * .value[3].f32: radius of the lower right corner.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: radius of the upper left corner.
     * .value[1].f32: radius of the upper right corner.
     * .value[2].f32: radius of the lower left corner.
     * .value[3].f32: radius of the lower right corner.
     *
     */
    KEELS_NODE_BORDER_RADIUS,
    /**
     * @brief Defines the border color attribute, which can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * 1: .value[0].u32: color of the four borders, in 0xARGB format, for example, <b>0xFFFF11FF</b>.
     * 2: .value[0].u32: color of the top border, in 0xARGB format, for example, <b>0xFFFF11FF</b>.
     * .value[1].u32: color of the right border, in 0xARGB format, for example, <b>0xFFFF11FF</b>.
     * .value[2].u32: color of the lower border, in 0xARGB format, for example, <b>0xFFFF11FF</b>.
     * .value[3].u32: color of the left border, in 0xARGB format, for example, <b>0xFFFF11FF</b>.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].u32: color of the top border, in 0xARGB format, for example, <b>0xFFFF11FF</b>.
     * .value[1].u32: color of the right border, in 0xARGB format, for example, <b>0xFFFF11FF</b>.
     * .value[2].u32: color of the lower border, in 0xARGB format, for example, <b>0xFFFF11FF</b>.
     * .value[3].u32: color of the left border, in 0xARGB format, for example, <b>0xFFFF11FF</b>.
     *
     */
    KEELS_NODE_BORDER_COLOR,
    /**
     * @brief Defines the border line style attribute, which can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * 1: .value[0].i32: line style of the four borders. The parameter type is {@link Keels_ArkUI_BorderStyle}.
     * The default value is <b>KEELS_ARKUI_BORDER_STYLE_SOLID</b>.
     * 2: .value[0].i32: line style of the top border. The parameter type is {@link Keels_ArkUI_BorderStyle}.
     * The default value is <b>KEELS_ARKUI_BORDER_STYLE_SOLID</b>.
     * .value[1].i32: line style of the right border. The parameter type is {@link Keels_ArkUI_BorderStyle}.
     * The default value is <b>KEELS_ARKUI_BORDER_STYLE_SOLID</b>.
     * .value[2].i32: line style of the bottom border. The parameter type is {@link Keels_ArkUI_BorderStyle}.
     * The default value is <b>KEELS_ARKUI_BORDER_STYLE_SOLID</b>.
     * .value[3].i32: line style of the left border. The parameter type is {@link Keels_ArkUI_BorderStyle}.
     * The default value is <b>KEELS_ARKUI_BORDER_STYLE_SOLID</b>.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: line style of the top border.
     * .value[1].i32: line style of the right border.
     * .value[2].i32: line style of the bottom border.
     * .value[3].i32: line style of the left border.
     *
     */
    KEELS_NODE_BORDER_STYLE,
    /**
     * @brief Defines the z-index attribute for the stack sequence.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: z-index value.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: z-index value.
     *
     */
    KEELS_NODE_Z_INDEX,
    /**
     * @brief Defines the visibility attribute, which can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: whether to show or hide the component. The parameter type is {@link Keels_ArkUI_Visibility}.
     * The default value is <b>ARKUI_VISIBILITY_VISIBLE</b>.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: whether to show or hide the component. The parameter type is {@link Keels_ArkUI_Visibility}.
     * The default value is <b>ARKUI_VISIBILITY_VISIBLE</b>.
     *
     */
    KEELS_NODE_VISIBILITY,
    /**
     * @brief Defines the clip attribute, which can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: whether to clip the component based on the parent container bounds.
     * The value <b>0</b> means to clip the component, and <b>1</b> means the opposite.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: whether to clip the component based on the parent container bounds.
     * The value <b>0</b> means to clip the component, and <b>1</b> means the opposite.
     *
     */
    KEELS_NODE_CLIP,
    /**
     * @brief Defines the clipping region on the component.
     * This attribute can be set and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute,
     * which supports five types of shapes:
     * 1. Rectangle:
     * .value[0].i32: type of shape. The parameter type is {@link Keels_ArkUI_ClipType}.
     * The value is <b>ARKUI_CLIP_TYPE_RECTANGLE</b> for the rectangle shape.
     * .value[1].f32: width of the rectangle.
     * .value[2].f32: height of rectangle.
     * .value[3].f32: width of the rounded corner of the rectangle.
     * .value[4].f32: height of the rounded corner of the rectangle.
     * 2. Circle:
     * .value[0].i32: type of shape. The parameter type is {@link Keels_ArkUI_ClipType}.
     * The value is <b>ARKUI_CLIP_TYPE_CIRCLE</b> for the circle shape.
     * .value[1].f32: width of the circle.
     * .value[2].f32: height of the circle.
     * 3. Ellipse:
     * .value[0].i32: type of shape. The parameter type is {@link Keels_ArkUI_ClipType}.
     * The value is <b>ARKUI_CLIP_TYPE_ELLIPSE</b> for the ellipse shape.
     * .value[1].f32: width of the ellipse.
     * .value[2].f32: height of the ellipse.
     * 4. Path:
     * .value[0].i32: type of shape. The parameter type is {@link Keels_ArkUI_ClipType}.
     * The value is <b>ARKUI_CLIP_TYPE_PATH</b> for the path shape.
     * .value[1].f32: width of the path.
     * .value[2].f32: height of the path.
     * .string: command for drawing the path.
     * Format of the return value {@link Keels_ArkUI_AttributeItem}, which supports five types of shapes:
     * 1. Rectangle:
     * .value[0].i32: type of shape. The parameter type is {@link Keels_ArkUI_ClipType}.
     * The value is <b>ARKUI_CLIP_TYPE_RECTANGLE</b> for the rectangle shape.
     * .value[1].f32: width of the rectangle.
     * .value[2].f32: height of rectangle.
     * .value[3].f32: width of the rounded corner of the rectangle.
     * .value[4].f32: height of the rounded corner of the rectangle.
     * 2. Circle:
     * .value[0].i32: type of shape. The parameter type is {@link Keels_ArkUI_ClipType}.
     * The value is <b>ARKUI_CLIP_TYPE_CIRCLE</b> for the circle shape.
     * .value[1].f32: width of the circle.
     * .value[2].f32: height of the circle.
     * 3. Ellipse:
     * .value[0].i32: type of shape. The parameter type is {@link Keels_ArkUI_ClipType}.
     * The value is <b>ARKUI_CLIP_TYPE_ELLIPSE</b> for the ellipse shape.
     * .value[1].f32: width of the ellipse.
     * .value[2].f32: height of the ellipse.
     * 4. Path:
     * .value[0].i32: type of shape. The parameter type is {@link Keels_ArkUI_ClipType}.
     * The value is <b>ARKUI_CLIP_TYPE_PATH</b> for the path shape.
     * .value[1].f32: width of the path.
     * .value[2].f32: height of the path.
     * .string: command for drawing the path.
     *
     */
    KEELS_NODE_CLIP_SHAPE,
    /**
     * @brief Defines the transform attribute, which can be used to translate, rotate, and scale images.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .data[0...15].f32: 16 floating-point numbers.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .data[0...15].f32: 16 floating-point numbers.
     *
     */
    KEELS_NODE_TRANSFORM,
    /**
     * @brief Defines the hit test behavior attribute, which can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: hit test mode. The parameter type is {@link Keels_ArkUI_HitTestMode}.
     * The default value is <b>KEELS_ARKUI_HIT_TEST_MODE_DEFAULT</b>.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: hit test mode. The parameter type is {@link Keels_ArkUI_HitTestMode}.
     * The default value is <b>KEELS_ARKUI_HIT_TEST_MODE_DEFAULT</b>.
     *
     */
    KEELS_NODE_HIT_TEST_BEHAVIOR,
    /**
     * @brief Defines the offset attribute, which specifies the offset of the component's upper left corner relative
     * to the parent container's. This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: X coordinate.
     * .value[1].f32: Y coordinate.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: X coordinate.
     * .value[1].f32: Y coordinate.
     *
     */
    KEELS_NODE_POSITION,
    /**
     * @brief Defines the shadow attribute, which can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: shadow effect. The parameter type is {@link Keels_ArkUI_ShadowStyle}.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: shadow effect. The parameter type is {@link Keels_ArkUI_ShadowStyle}.
     *
     */
    KEELS_NODE_SHADOW,
    /**
     * @brief Defines the custom shadow effect. This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0]?.f32: blur radius of the shadow, in vp.
     * .value[1]?.i32: whether to enable the coloring strategy. The value <b>1</b> means to enable the coloring
     * strategy, and <b>0</b> (default value) means the opposite.
     * .value[2]?.f32: offset of the shadow along the x-axis, in px.
     * .value[3]?.f32: offset of the shadow along the y-axis, in px.
     * .value[4]?.i32: shadow type {@link Keels_ArkUI_ShadowType}. The default value is
     * <b>KEELS_ARKUI_SHADOW_TYPE_COLOR</b>. .value[5]?.u32: shadow color, in 0xARGB format. For example, 0xFFFF0000
     * indicates red. .value[6]?.u32: whether to fill the shadow. The value <b>1</b> means to fill the shadow, and
     * <b>0</b> means the opposite.
     *
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: blur radius of the shadow, in vp.
     * .value[1].i32: whether to enable the coloring strategy.
     * .value[2].f32: offset of the shadow along the x-axis, in px.
     * .value[3].f32: offset of the shadow along the y-axis, in px.
     * .value[4].i32: shadow type {@link Keels_ArkUI_ShadowType}. The default value is
     * <b>KEELS_ARKUI_SHADOW_TYPE_COLOR</b>. .value[5].u32: shadow color, in 0xARGB format. For example, 0xFFFF0000
     * indicates red. .value[6].u32: whether to fill the shadow. The value <b>1</b> means to fill the shadow, and
     * <b>0</b> means the opposite.
     *
     */
    KEELS_NODE_CUSTOM_SHADOW,
    /**
     * @brief Defines the background image width and height.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: width of the image. The value range is [0, +∞), and the unit is vp.
     * .value[1].f32: height of the image. The value range is [0, +∞), and the unit is vp.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: width of the image, in vp.
     * .value[1].f32: height of the image, in vp.
     *
     */
    KEELS_NODE_BACKGROUND_IMAGE_SIZE,
    /**
     * @brief Defines the background image size.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: size of the background image. The value is an enum of {@link Keels_ArkUI_ImageSize}.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: size of the background image. The value is an enum of {@link Keels_ArkUI_ImageSize}.
     *
     */
    KEELS_NODE_BACKGROUND_IMAGE_SIZE_WITH_STYLE,
    /**
     * @brief Defines the background blur attribute, which can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: blue type. The value is an enum of {@link Keels_ArkUI_BlurStyle}.
     * .value[1]?.i32: color mode. The value is an enum of {@link Keels_ArkUI_ColorMode}.
     * .value[2]?.i32: adaptive color mode. The value is an enum of {@link Keels_ArkUI_AdaptiveColor}.
     * .value[3]?.f32: blur degree. The value range is [0.0, 1.0].
     * .value[4]?.f32: start boundary of grayscale blur.
     * .value[5]?.f32: end boundary of grayscale blur.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: blue type. The value is an enum of {@link Keels_ArkUI_BlurStyle}.
     * .value[1].i32: color mode. The value is an enum of {@link Keels_ArkUI_ColorMode}.
     * .value[2].i32: adaptive color mode. The value is an enum of {@link Keels_ArkUI_AdaptiveColor}.
     * .value[3].f32: blur degree. The value range is [0.0, 1.0].
     * .value[4].f32: start boundary of grayscale blur.
     * .value[5].f32: end boundary of grayscale blur.
     *
     */
    KEELS_NODE_BACKGROUND_BLUR_STYLE,
    /**
     * @brief Defines the transform center attribute, which can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0]?.f32: X coordinate of the center point, in vp.
     * .value[1]?.f32: Y coordinate of the center point, in vp.
     * .value[2]?.f32: Z coordinate of the center point, in vp.
     * .value[3]?.f32 : X coordinate of the center point, expressed in a number that represents a percentage.
     * For example, 0.2 indicates 20%. This attribute overwrites value[0].f32. The default value is <b>0.5f</b>.
     * .value[4]?.f32 : Y coordinate of the center point, expressed in a number that represents a percentage.
     * For example, 0.2 indicates 20%. This attribute overwrites value[1].f32. The default value is <b>0.5f</b>.
     * .value[5]?.f32 : Z coordinate of the center point, expressed in a number that represents a percentage.
     * For example, 0.2 indicates 20%. This attribute overwrites value[2].f32. The default value is <b>0.0f</b>.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: X coordinate of the center point, in vp.
     * .value[1].f32: Y coordinate of the center point, in vp.
     * .value[2].f32: Z coordinate of the center point, in vp.
     * Note: If the coordinate is expressed in a number that represents a percentage, the attribute obtaining API
     * returns the calculated value in vp.
     *
     */
    KEELS_NODE_TRANSFORM_CENTER,
    /**
     * @brief Defines the transition opacity attribute, which can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: opacity values of the start and end points.
     * .value[1].i32: animation duration, in milliseconds.
     * .value[2].i32: animation curve type. The value is an enum of {@link Keels_ArkUI_AnimationCurve}.
     * .value[3]?.i32: animation delay duration, in milliseconds.
     * .value[4]?.i32: number of times that the animation is played.
     * .value[5]?.i32: animation playback mode. The value is an enum of {@link Keels_ArkUI_AnimationPlayMode}.
     * .value[6]?.f32: animation playback speed.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: opacity values of the start and end points.
     * .value[1].i32: animation duration, in milliseconds.
     * .value[2].i32: animation curve type. The value is an enum of {@link Keels_ArkUI_AnimationCurve}.
     * .value[3].i32: animation delay duration, in milliseconds.
     * .value[4].i32: number of times that the animation is played.
     * .value[5].i32: animation playback mode. The value is an enum of {@link Keels_ArkUI_AnimationPlayMode}.
     * .value[6].f32: animation playback speed.
     *
     */
    KEELS_NODE_OPACITY_TRANSITION,
    /**
     * @brief Defines the transition rotation attribute, which can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: X-component of the rotation vector.
     * .value[1].f32: Y-component of the rotation vector.
     * .value[2].f32: Z-component of the rotation vector
     * .value[3].f32: angle.
     * .value[4].f32: line of sight. The default value is <b>0.0f</b>.
     * .value[5].i32: animation duration, in milliseconds.
     * .value[6].i32: animation curve type. The value is an enum of {@link Keels_ArkUI_AnimationCurve}.
     * .value[7]?.i32: animation delay duration, in milliseconds.
     * .value[8]?.i32: number of times that the animation is played.
     * .value[9]?.i32: animation playback mode. The value is an enum of {@link Keels_ArkUI_AnimationPlayMode}.
     * .value[10]?.f32: animation playback speed.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: X-component of the rotation vector.
     * .value[1].f32: Y-component of the rotation vector.
     * .value[2].f32: Z-component of the rotation vector
     * .value[3].f32: angle.
     * .value[4].f32: line of sight.
     * .value[5].i32: animation duration, in milliseconds.
     * .value[6].i32: animation curve type. The value is an enum of {@link Keels_ArkUI_AnimationCurve}.
     * .value[7].i32: animation delay duration, in milliseconds.
     * .value[8].i32: number of times that the animation is played.
     * .value[9].i32: animation playback mode. The value is an enum of {@link Keels_ArkUI_AnimationPlayMode}.
     * .value[10].f32: animation playback speed.
     *
     */
    KEELS_NODE_ROTATE_TRANSITION,
    /**
     * @brief Defines the transition scaling attribute, which can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: scale factor along the x-axis.
     * .value[1].f32: scale factor along the y-axis.
     * .value[2].f32: scale factor along the z-axis.
     * .value[3].i32: animation duration, in milliseconds.
     * .value[4].i32: animation curve type. The value is an enum of {@link Keels_ArkUI_AnimationCurve}.
     * .value[5]?.i32: animation delay duration, in milliseconds.
     * .value[6]?.i32: number of times that the animation is played.
     * .value[7]?.i32: animation playback mode. The value is an enum of {@link Keels_ArkUI_AnimationPlayMode}.
     * .value[8]?.f32: animation playback speed.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: scale factor along the x-axis.
     * .value[1].f32: scale factor along the y-axis.
     * .value[2].f32: scale factor along the z-axis.
     * .value[3].i32: animation duration, in milliseconds.
     * .value[4].i32: animation curve type. The value is an enum of {@link Keels_ArkUI_AnimationCurve}.
     * .value[5].i32: animation delay duration, in milliseconds.
     * .value[6].i32: number of times that the animation is played.
     * .value[7].i32: animation playback mode. The value is an enum of {@link Keels_ArkUI_AnimationPlayMode}.
     * .value[8].f32: animation playback speed.
     *
     */
    KEELS_NODE_SCALE_TRANSITION,
    /**
     * @brief Defines the transition translation attribute.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * value[0].f32: translation distance along the x-axis, in vp.
     * value[1].f32: translation distance along the y-axis, in vp.
     * value[2].f32: translation distance along the z-axis, in vp.
     * value[3].i32: animation duration, in milliseconds.
     * value[4].i32: animation curve type. The value is an enum of {@link Keels_ArkUI_AnimationCurve}.
     * value[5]?.i32: animation delay duration, in milliseconds.
     * value[6]?.i32: number of times that the animation is played.
     * value[7]?.i32: animation playback mode. The value is an enum of {@link Keels_ArkUI_AnimationPlayMode}.
     * value[8]?.f32: animation playback speed.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * value[0].f32: translation distance along the x-axis, in vp.
     * value[1].f32: translation distance along the y-axis, in vp.
     * value[2].f32: translation distance along the z-axis, in vp.
     * value[3].i32: animation duration, in milliseconds.
     * value[4].i32: animation curve type. The value is an enum of {@link Keels_ArkUI_AnimationCurve}.
     * value[5].i32: animation delay duration, in milliseconds.
     * value[6].i32: number of times that the animation is played.
     * value[7].i32: animation playback mode. The value is an enum of {@link Keels_ArkUI_AnimationPlayMode}.
     * value[8].f32: animation playback speed.
     *
     */
    KEELS_NODE_TRANSLATE_TRANSITION,
    /**
     * @brief Defines the slide-in and slide-out of the component from the screen edge during transition.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: The parameter type is {@link Keels_ArkUI_TransitionEdge}.
     * .value[1].i32: animation duration, in milliseconds.
     * .value[2].i32: animation curve type. The value is an enum of {@link Keels_ArkUI_AnimationCurve}.
     * .value[3]?.i32: animation delay duration, in milliseconds.
     * .value[4]?.i32: number of times that the animation is played.
     * .value[5]?.i32: animation playback mode. The value is an enum of {@link Keels_ArkUI_AnimationPlayMode}.
     * .value[6]?.f32: animation playback speed.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: The parameter type is {@link Keels_ArkUI_TransitionEdge}.
     * .value[1].i32: animation duration, in milliseconds.
     * .value[2].i32: animation curve type. The value is an enum of {@link Keels_ArkUI_AnimationCurve}.
     * .value[3].i32: animation delay duration, in milliseconds.
     * .value[4].i32: number of times that the animation is played.
     * .value[5].i32: animation playback mode. The value is an enum of {@link Keels_ArkUI_AnimationPlayMode}.
     * .value[6].f32: animation playback speed.
     *
     */
    KEELS_NODE_MOVE_TRANSITION,

    /**
     * @brief Defines the focus attribute, which can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: The parameter type is 1 or 0.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: The parameter type is 1 or 0.
     *
     */
    KEELS_NODE_FOCUSABLE,

    /**
     * @brief Defines the default focus attribute, which can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * value[0].i32: The parameter type is 1 or 0.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * value[0].i32: The parameter type is 1 or 0.
     *
     */
    KEELS_NODE_DEFAULT_FOCUS,

    /**
     * @brief Defines the touch target attribute, which can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .data[0].f32: X coordinate of the touch point relative to the upper left corner of the component, in vp.
     * .data[1].f32: Y coordinate of the touch point relative to the upper left corner of the component, in vp.
     * .data[2].f32: width of the touch target, in %.
     * .data[3].f32: height of the touch target, in %.
     * .data[4...].f32: Multiple touch targets can be set. The sequence of the parameters is the same as the preceding.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .data[0].f32: X coordinate of the touch point relative to the upper left corner of the component, in vp.
     * .data[1].f32: Y coordinate of the touch point relative to the upper left corner of the component, in vp.
     * .data[2].f32: width of the touch target, in %.
     * .data[3].f32: height of the touch target, in %.
     * .data[4...].f32: Multiple touch targets can be set. The sequence of the parameters is the same as the preceding.
     *
     */
    KEELS_NODE_RESPONSE_REGION,

    /**
     * @brief Defines the overlay attribute, which can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .string: mask text.
     * .value[0]?.i32: position of the overlay relative to the component. Optional.
     * The parameter type is {@link Keels_ArkUI_Alignment}.
     * The default value is <b>KEELS_ARKUI_ALIGNMENT_TOP_START.</b>
     * .value[1]?.f32: offset of the overlay relative to the upper left corner of itself on the x-axis, in vp. Optional.
     *  .value[2]?.f32: offset of the overlay relative to the upper left corner of itself on the y-axis, in vp.
     * Optional.  Format of the return value {@link Keels_ArkUI_AttributeItem}: .string: mask text. .value[0].i32:
     * position of the overlay relative to the component. The parameter type is {@link Keels_ArkUI_Alignment}. The
     * default value is <b>KEELS_ARKUI_ALIGNMENT_TOP_START.</b>  .value[1].f32: offset of the overlay relative to the
     * upper left corner of itself on the x-axis, in vp.  .value[2].f32: offset of the overlay relative to the upper
     * left corner of itself on the y-axis, in vp.
     *
     *
     */
    KEELS_NODE_OVERLAY,
    /**
     * @brief Defines the sweep gradient effect.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0]?.f32: X coordinate of the sweep gradient center relative to the upper left corner of the component.
     * .value[1]?.f32: Y coordinate of the sweep gradient center relative to the upper left corner of the component.
     * .value[2]?.f32: start point of the sweep gradient. The default value is <b>0</b>.
     * .value[3]?.f32: end point of the sweep gradient. The default value is <b>0</b>.
     * .value[4]?.f32: rotation angle of the sweep gradient. The default value is <b>0</b>.
     * .value[5]?.i32: whether the colors are repeated. The value <b>1</b> means that the colors are repeated,
     * and <b>0</b> means the opposite.
     * .object: array of color stops, each of which consists of a color and its stop position.
     * The parameter type is {@link Keels_ArkUI_ColorStop}. Invalid colors are automatically skipped.
     * colors: colors of the color stops.
     * stops: stop positions of the color stops.
     * size: number of colors.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: X coordinate of the sweep gradient center relative to the upper left corner of the component.
     * .value[1].f32: Y coordinate of the sweep gradient center relative to the upper left corner of the component.
     * .value[2].f32: start point of the sweep gradient. The default value is <b>0</b>.
     * .value[3].f32: end point of the sweep gradient. The default value is <b>0</b>.
     * .value[4].f32: rotation angle of the sweep gradient. The default value is <b>0</b>.
     * .value[5].i32: whether the colors are repeated. The value <b>1</b> means that the colors are repeated,
     * and <b>0</b> means the opposite.
     * .object: array of color stops, each of which consists of a color and its stop position.
     * The parameter type is {@link Keels_ArkUI_ColorStop}. Invalid colors are automatically skipped.
     * colors: colors of the color stops.
     * stops: stop positions of the color stops.
     * size: number of colors.
     *
     */
    KEELS_NODE_SWEEP_GRADIENT,
    /**
     * @brief Defines the radial gradient effect.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0]?.f32: X coordinate of the radial gradient center relative to the upper left corner of the component.
     * .value[1]?.f32: Y coordinate of the radial gradient center relative to the upper left corner of the component.
     * .value[2]?.f32: radius of the radial gradient. The default value is <b>0</b>.
     * .value[3]?.i32: whether the colors are repeated. The value <b>1</b> means that the colors are repeated,
     * and <b>0</b> means the opposite.
     * .object: array of color stops, each of which consists of a color and its stop position.
     * The parameter type is {@link Keels_ArkUI_ColorStop}. Invalid colors are automatically skipped.
     * colors: colors of the color stops.
     * stops: stop positions of the color stops.
     * size: number of colors.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: X coordinate of the radial gradient center relative to the upper left corner of the component.
     * .value[1].f32: Y coordinate of the radial gradient center relative to the upper left corner of the component.
     * .value[2].f32: radius of the radial gradient. The default value is <b>0</b>.
     * .value[3].i32: whether the colors are repeated. The value <b>1</b> means that the colors are repeated,
     * and <b>0</b> means the opposite.
     * .object: array of color stops, each of which consists of a color and its stop position.
     * The parameter type is {@link Keels_ArkUI_ColorStop}. Invalid colors are automatically skipped.
     * colors: colors of the color stops.
     * stops: stop positions of the color stops.
     * size: number of colors.
     *
     */
    KEELS_NODE_RADIAL_GRADIENT,
    /**
     * @brief Adds a mask of the specified shape to the component.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute, which supports five types of
     * shapes:
     * 1. Rectangle:
     * .value[0].u32 fill color, in 0xARGB format.
     * .value[1].u32: stroke color, in 0xARGB format.
     * .value[2].f32: stroke width, in vp.
     * .value[3].i32: mask type. The parameter type is {@link Keels_ArkUI_MaskType}.
     * The value is <b>ARKUI_MASK_TYPE_RECTANGLE</b> for the rectangle shape.
     * .value[4].f32: width of the rectangle.
     * .value[5].f32: height of the rectangle.
     * .value[6].f32: width of the rounded corner of the rectangle.
     * .value[7].f32: height of the rounded corner of the rectangle.
     * 2. Circle:
     * .value[0].u32 fill color, in 0xARGB format.
     * .value[1].u32: stroke color, in 0xARGB format.
     * .value[2].f32: stroke width, in vp.
     * .value[3].i32: mask type. The parameter type is {@link Keels_ArkUI_MaskType}.
     * The value is <b>ARKUI_MASK_TYPE_CIRCLE</b> for the circle shape.
     * .value[4].f32: width of the circle.
     * .value[5].f32: height of the circle.
     * 3. Ellipse:
     * .value[0].u32 fill color, in 0xARGB format.
     * .value[1].u32: stroke color, in 0xARGB format.
     * .value[2].f32: stroke width, in vp.
     * .value[3].i32: mask type. The parameter type is {@link Keels_ArkUI_MaskType}.
     * The value is <b>ARKUI_MASK_TYPE_ELLIPSE</b> for the ellipse shape.
     * .value[4].f32: width of the ellipse.
     * .value[5].f32: height of the ellipse.
     * 4. Path:
     * .value[0].u32 fill color, in 0xARGB format.
     * .value[1].u32: stroke color, in 0xARGB format.
     * .value[2].f32: stroke width, in vp.
     * .value[3].i32: mask type. The parameter type is {@link Keels_ArkUI_MaskType}.
     * The value is <b>ARKUI_MASK_TYPE_PATH</b> for the path shape.
     * .value[4].f32: width of the path.
     * .value[5].f32: height of the path.
     * .string: command for drawing the path.
     * 5. Progress:
     * .value[0].i32: mask type. The parameter type is {@link Keels_ArkUI_MaskType}.
     * The value is <b>ARKUI_MASK_TYPE_PROSGRESS</b> for the progress shape.
     * .value[1].f32: current value of the progress indicator.
     * .value[2].f32: maximum value of the progress indicator.
     * .value[3].u32: color of the progress indicator.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}, which supports five types of shapes:
     * 1. Rectangle:
     * .value[0].u32 fill color, in 0xARGB format.
     * .value[1].u32: stroke color, in 0xARGB format.
     * .value[2].f32: stroke width, in vp.
     * .value[3].i32: mask type.
     * .value[4].f32: width of the rectangle.
     * .value[5].f32: height of the rectangle.
     * .value[6].f32: width of the rounded corner of the rectangle.
     * .value[7].f32: height of the rounded corner of the rectangle.
     * 2. Circle:
     * .value[0].u32 fill color, in 0xARGB format.
     * .value[1].u32: stroke color, in 0xARGB format.
     * .value[2].f32: stroke width, in vp.
     * .value[3].i32: mask type.
     * .value[4].f32: width of the circle.
     * .value[5].f32: height of the circle.
     * 3. Ellipse:
     * .value[0].u32 fill color, in 0xARGB format.
     * .value[1].u32: stroke color, in 0xARGB format.
     * .value[2].f32: stroke width, in vp.
     * .value[3].i32: mask type.
     * .value[4].f32: width of the ellipse.
     * .value[5].f32: height of the ellipse.
     * 4. Path:
     * .value[0].u32 fill color, in 0xARGB format.
     * .value[1].u32: stroke color, in 0xARGB format.
     * .value[2].f32: stroke width, in vp.
     * .value[3].i32: mask type.
     * .value[4].f32: width of the path.
     * .value[5].f32: height of the path.
     * .string: command for drawing the path.
     * 5. Progress:
     * .value[0].i32: mask type.
     * .value[1].f32: current value of the progress indicator.
     * .value[2].f32: maximum value of the progress indicator.
     * .value[3].u32: color of the progress indicator.
     *
     */
    KEELS_NODE_MASK,
    /**
     * @brief Blends the component's background with the content of the component's child node.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: blend mode. The parameter type is {@link Keels_ArkUI_BlendMode}. The default value is
     * <b>ARKUI_BLEND_MODE_NONE</b>.
     * .value[1].?i32: how the specified blend mode is applied. The parameter type is {@link
     * Keels_ArkUI_BlendApplyType}. The default value is <b>ARKUI_BLEND_APPLY_TYPE_FAST</b>.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: blend mode. The parameter type is {@link Keels_ArkUI_BlendMode}. The default value is
     * <b>ARKUI_BLEND_MODE_NONE</b>.
     * .value[1].i32: how the specified blend mode is applied. The parameter type is {@link Keels_ArkUI_BlendApplyType}.
     * The default value is <b>ARKUI_BLEND_APPLY_TYPE_FAST</b>.
     *
     */
    KEELS_NODE_BLEND_MODE,
    /**
     * @brief Sets the direction of the main axis.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: direction of the main axis.
     * The parameter type is {@link Keels_ArkUI_Direction}. The default value is <b>ARKUI_DIRECTION_AUTO</b>.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: direction of the main axis.
     * The parameter type is {@link Keels_ArkUI_Direction}. The default value is <b>ARKUI_DIRECTION_AUTO</b>.
     *
     */
    KEELS_NODE_DIRECTION,
    /**
     * @brief Defines the size constraints.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: minimum width, in vp.
     * .value[1].f32: maximum width, in vp.
     * .value[2].f32: minimum height, in vp.
     * .value[3].f32: maximum height, in vp.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: minimum width, in vp.
     * .value[1].f32: maximum width, in vp.
     * .value[2].f32: minimum height, in vp.
     * .value[3].f32: maximum height, in vp.
     *
     */
    KEELS_NODE_CONSTRAINT_SIZE,
    /**
     * @brief Defines the grayscale effect.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: grayscale conversion ratio. The value ranges from 0 to 1.
     * For example, 0.5 indicates a 50% grayscale conversion ratio.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: grayscale conversion ratio. The value ranges from 0 to 1.
     *
     */
    KEELS_NODE_GRAY_SCALE,
    /**
     * @brief Inverts the image.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: image inversion ratio. The value ranges from 0 to 1.
     * For example, 0.5 indicates a 50% image inversion ratio.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: image inversion ratio. The value ranges from 0 to 1.
     *
     */
    KEELS_NODE_INVERT,
    /**
     * @brief Defines the sepia conversion ratio.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: sepia conversion ratio. The value ranges from 0 to 1.
     * For example, 0.5 indicates that a 50% sepia conversion ratio.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: sepia conversion ratio. The value ranges from 0 to 1.
     *
     */
    KEELS_NODE_SEPIA,
    /**
     * @brief Defines the contrast attribute, which can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: contrast. If the value is <b>1</b>, the source image is displayed.
     * A larger value indicates a higher contrast. Value range: [0, 10).
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: contrast. Value range: [0, 10).
     *
     */
    KEELS_NODE_CONTRAST,
    /**
     * @brief Defines the foreground color attribute, which can be set, reset, and obtained as required through APIs.
     *
     * There are two formats of {@link Keels_ArkUI_AttributeItem} for setting the attribute value:
     * 1: .value[0].u32: color value, in 0xARGB format. For example, 0xFFFF0000 indicates red.
     * 2: .value[0].i32: color enum {@link ArkUI_ColoringStrategy}.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].u32: color value, in 0xARGB format.
     *
     */
    KEELS_NODE_FOREGROUND_COLOR,

    /**
     * @brief Defines the offset of the component's child relative to the component.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32 : offset along the x-axis, in vp.
     * .value[1].f32 : offset along the y-axis, in vp.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32 : offset along the x-axis, in vp.
     * .value[1].f32 : offset along the y-axis, in vp.
     *
     */
    KEELS_NODE_OFFSET,
    /**
     * @brief Sets the anchor for locating the component's child.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: X coordinate of the anchor, in vp.
     * .value[1].f32: Y coordinate of the anchor, in vp.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: X coordinate of the anchor, in vp.
     * .value[1].f32: Y coordinate of the anchor, in vp.
     *
     */
    KEELS_NODE_MARK_ANCHOR,
    /**
     * @brief Defines the position of the background image in the component, that is, the coordinates relative to
     * the upper left corner of the component. This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: position along the x-axis, in px.
     * .value[1].f32: position along the y-axis, in px.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: position along the x-axis, in px.
     * .value[1].f32: position along the y-axis, in px.
     *
     */
    KEELS_NODE_BACKGROUND_IMAGE_POSITION,
    /**
     * @brief Sets the alignment rules in the relative container.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0]?.i32: ID of the component that functions as the anchor point for left alignment.
     * .value[1]?.i32: alignment mode relative to the anchor component for left alignment.
     * The value is an enum of {@link Keels_ArkUI_HorizontalAlignment}.
     * .value[2]?.i32: ID of the component that functions as the anchor point for center alignment.
     * .value[3]?.i32: alignment mode relative to the anchor component for center alignment.
     * The value is an enum of {@link Keels_ArkUI_HorizontalAlignment}.
     * .value[4]?.i32: ID of the component that functions as the anchor point for right alignment.
     * .value[5]?.i32: alignment mode relative to the anchor component for right alignment.
     * The value is an enum of {@link Keels_ArkUI_HorizontalAlignment}.
     * .value[6]?.i32: ID of the component that functions as the anchor point for top alignment.
     * .value[7]?.i32: alignment mode relative to the anchor component for top alignment.
     * The value is an enum of {@link Keels_ArkUI_VerticalAlignment}.
     * .value[8]?.i32: ID of the component that functions as the anchor point for center alignment in the
     * vertical direction.
     * .value[9]?.i32: alignment mode relative to the anchor component forcenter alignment in the vertical direction.
     * The value is an enum of {@link Keels_ArkUI_VerticalAlignment}.
     * .value[10]?.i32: ID of the component that functions as the anchor point for bottom alignment.
     * .value[11]?.i32: alignment mode relative to the anchor component for bottom alignment.
     * The value is an enum of {@link Keels_ArkUI_VerticalAlignment}.
     * .value[12]?.f32: bias value in the horizontal direction.
     * .value[13]?.f32: bias value in the vertical direction.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: ID of the component that functions as the anchor point for left alignment.
     * .value[1].i32: alignment mode relative to the anchor component for left alignment.
     * The value is an enum of {@link Keels_ArkUI_HorizontalAlignment}.
     * .value[2].i32: ID of the component that functions as the anchor point for center alignment.
     * .value[3].i32: alignment mode relative to the anchor component for center alignment.
     * The value is an enum of {@link Keels_ArkUI_HorizontalAlignment}.
     * .value[4].i32: ID of the component that functions as the anchor point for right alignment.
     * .value[5].i32: alignment mode relative to the anchor component for right alignment.
     * The value is an enum of {@link Keels_ArkUI_HorizontalAlignment}.
     * .value[6].i32: ID of the component that functions as the anchor point for top alignment.
     * .value[7].i32: alignment mode relative to the anchor component for top alignment.
     * The value is an enum of {@link Keels_ArkUI_VerticalAlignment}.
     * .value[8].i32: ID of the component that functions as the anchor point for center alignment in the
     * vertical direction.
     * .value[9].i32: alignment mode relative to the anchor component forcenter alignment in the vertical direction.
     * The value is an enum of {@link Keels_ArkUI_VerticalAlignment}.
     * .value[10].i32: ID of the component that functions as the anchor point for bottom alignment.
     * .value[11].i32: alignment mode relative to the anchor component for bottom alignment.
     * The value is an enum of {@link Keels_ArkUI_VerticalAlignment}.
     * .value[12].f32: bias value in the horizontal direction.
     * .value[13].f32: bias value in the vertical direction.
     *
     */
    KEELS_NODE_ALIGN_RULES,
    /**
     * @brief Sets the alignment mode of the child components along the cross axis of the parent container.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: alignment mode of the child components along the cross axis of the parent container.
     * The parameter type is {@link Keels_ArkUI_ItemAlignment}. The default value is <b>ARKUI_ITEM_ALIGNMENT_AUTO</b>.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: alignment mode of the child components along the cross axis of the parent container.
     * The parameter type is {@link Keels_ArkUI_ItemAlignment}. The default value is <b>ARKUI_ITEM_ALIGNMENT_AUTO</b>.
     *
     */
    KEELS_NODE_ALIGN_SELF,
    /**
     * @brief Sets the percentage of the parent container's remaining space that is allocated to the component.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: percentage of the parent container's remaining space that is allocated to the component.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: percentage of the parent container's remaining space that is allocated to the component.
     *
     */
    KEELS_NODE_FLEX_GROW,
    /**
     * @brief Sets the percentage of the parent container's shrink size that is allocated to the component.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: percentage of the parent container's shrink size that is allocated to the component.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: percentage of the parent container's shrink size that is allocated to the component.
     *
     */
    KEELS_NODE_FLEX_SHRINK,
    /**
     * @brief Sets the base size of the component.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: percentage of the parent container's remaining space that is allocated to the component.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: percentage of the parent container's remaining space that is allocated to the component.
     *
     */
    KEELS_NODE_FLEX_BASIS,
    /**
     * @brief Sets the accessibility group. This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: Accessibility group. The value <b>1</b> means that the component and all its child components
     * form an entire selectable component.
     * In this case, the accessibility service will no longer be available for the content of its child components.
     * The value is <b>1</b> or <b>0</b>.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: Accessibility group. The value <b>1</b> means that the component and all its child components
     * form an entire selectable component.
     * In this case, the accessibility service will no longer be available for the content of its child components.
     * The value is <b>1</b> or <b>0</b>.
     *
     */
    KEELS_NODE_ACCESSIBILITY_GROUP,

    /**
     * @brief Sets the accessibility text. This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .string: accessibility text.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .string: accessibility text.
     *
     */
    KEELS_NODE_ACCESSIBILITY_TEXT,

    /**
     * @brief Sets the accessibility mode. This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: accessibility mode. The parameter type is {@link Keels_ArkUI_AccessibilityMode}.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: accessibility mode. The parameter type is {@link Keels_ArkUI_AccessibilityMode}.
     *
     */
    KEELS_NODE_ACCESSIBILITY_MODE,

    /**
     * @brief Sets the accessibility description.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .string: accessibility description.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .string: accessibility description.
     *
     */
    KEELS_NODE_ACCESSIBILITY_DESCRIPTION,

    /**
     * @brief Defines the focused state. This attribute can be set and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: The parameter type is 1 or 0.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: The parameter type is 1 or 0.
     *
     */
    KEELS_NODE_FOCUS_STATUS,
    /**
     * @brief Defines the aspect ratio attribute, which can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: aspect ratio of the component, in width/height format.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: aspect ratio of the component, in width/height format.
     *
     */
    KEELS_NODE_ASPECT_RATIO,
    /**
     * @brief Defines the weight of the component within its row, column, or flex container for proportional
     * distribution of available space within the container.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: weight of the component along the main axis.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: weight of the component along the main axis.
     *
     */
    KEELS_NODE_LAYOUT_WEIGHT,
    KEELS_NODE_DISPLAY_PRIORITY,
    KEELS_NODE_OUTLINE_WIDTH,
    /**
     * @brief 宽度属性，支持属性设置，属性重置和属性获取接口。
     *
     * 属性设置方法参数{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0].f32：宽度数值，单位为百分比；
     *
     * 属性获取方法返回值{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0].f32：宽度数值，单位为百分比；
     *
     */
    KEELS_NODE_WIDTH_PERCENT,
    /**
     * @brief 高度属性，支持属性设置，属性重置和属性获取接口。
     *
     * 属性设置方法参数{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0].f32：高度数值，单位为百分比；
     *
     * 属性获取方法返回值{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0].f32：高度数值，单位为百分比；
     *
     */
    KEELS_NODE_HEIGHT_PERCENT,
    /**
     * @brief 内间距属性，支持属性设置，属性重置和属性获取接口。
     *
     * 属性设置方法参数{@link Keels_ArkUI_AttributeItem}格式有两种：
     * 1：上下左右四个位置的内间距值相等。
     * .value[0].f32：内间距数值，单位为百分比；
     * 2：分别指定上下左右四个位置的内间距值。
     * .value[0].f32：上内间距数值，单位为百分比；
     * .value[1].f32：右内间距数值，单位为百分比；
     * .value[2].f32：下内间距数值，单位为百分比；
     * .value[3].f32：左内间距数值，单位为百分比；
     *
     * 属性获取方法返回值{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0].f32：上内间距数值，单位为百分比；
     * .value[1].f32：右内间距数值，单位为百分比；
     * .value[2].f32：下内间距数值，单位为百分比；
     * .value[3].f32：左内间距数值，单位为百分比；
     *
     */
    KEELS_NODE_PADDING_PERCENT,
    /**
     * @brief 外间距属性，支持属性设置，属性重置和属性获取接口。
     *
     * 属性设置方法参数{@link Keels_ArkUI_AttributeItem}格式有两种：
     * 1：上下左右四个位置的外间距值相等。
     * .value[0].f32：外间距数值，单位为百分比；
     * 2：分别指定上下左右四个位置的外间距值。
     * .value[0].f32：上外间距数值，单位为百分比；
     * .value[1].f32：右外间距数值，单位为百分比；
     * .value[2].f32：下外间距数值，单位为百分比；
     * .value[3].f32：左外间距数值，单位为百分比；
     *
     * 属性获取方法返回值{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0].f32：上外间距数值，单位为百分比；
     * .value[1].f32：右外间距数值，单位为百分比；
     * .value[2].f32：下外间距数值，单位为百分比；
     * .value[3].f32：左外间距数值，单位为百分比；
     *
     */
    KEELS_NODE_MARGIN_PERCENT,

    KEELS_NODE_GEOMETRY_TRANSITION,

    /**
     * @brief 指定以该组件为链头所构成的链的参数，支持属性设置、属性重置和属性获取接口。
     *
     * 仅当父容器为RelativeContainer时生效
     *
     * 属性设置方法参数{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0].i32：链的方向。枚举{@link Keels_ArkUI_Axis}。
     * .value[1].i32：链的样式。枚举{@link Keels_ArkUI_RelativeLayoutChainStyle}。
     *
     * .value[0].i32：链的方向。枚举{@link Keels_ArkUI_Axis}。
     * .value[1].i32：链的样式。枚举{@link Keels_ArkUI_RelativeLayoutChainStyle}。
     */
    KEELS_NODE_RELATIVE_LAYOUT_CHAIN_MODE,

    KEELS_NODE_RENDER_FIT,

    KEELS_NODE_OUTLINE_COLOR,

    KEELS_NODE_SIZE,

    KEELS_NODE_RENDER_GROUP,

    KEELS_NODE_COLOR_BLEND,

    KEELS_NODE_FOREGROUND_BLUR_STYLE,

    KEELS_NODE_LAYOUT_RECT,

    KEELS_NODE_FOCUS_ON_TOUCH,

    /**
     * @brief 边框宽度属性，支持属性设置，属性重置和属性获取接口。
     *
     * 属性设置方法参数{@link Keels_ArkUI_AttributeItem}格式：
     * 1: .value[0].f32：统一设置四条边的边框宽度，单位为百分比。
     * 2: .value[0].f32：设置上边框的边框宽度，单位为百分比。
     * .value[1].f32：设置右边框的边框宽度，单位为百分比。
     * .value[2].f32：设置下边框的边框宽度，单位为百分比。
     * .value[3].f32：设置左边框的边框宽度，单位为百分比。
     *
     * 属性获取方法返回值{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0].f32：设置上边框的边框宽度，单位为百分比。
     * .value[1].f32：设置右边框的边框宽度，单位为百分比。
     * .value[2].f32：设置下边框的边框宽度，单位为百分比。
     * .value[3].f32：设置左边框的边框宽度，单位为百分比。
     *
     */
    KEELS_NODE_BORDER_WIDTH_PERCENT,
    /**
     * @brief 边框圆角属性，支持属性设置，属性重置和属性获取接口。
     *
     * 属性设置方法参数{@link Keels_ArkUI_AttributeItem}格式：
     * 1: .value[0].f32：统一设置四条边的边框圆角半径，单位为百分比。
     * 2: .value[0].f32：设置左上角圆角半径，单位为百分比。
     * .value[1].f32：设置右上角圆角半径，单位为百分比。
     * .value[2].f32：设置左下角圆角半径，单位为百分比。
     * .value[3].f32：设置右下角圆角半径，单位为百分比。
     *
     * 属性获取方法返回值{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0].f32：设置左上角圆角半径，单位为百分比。
     * .value[1].f32：设置右上角圆角半径，单位为百分比。
     * .value[2].f32：设置左下角圆角半径，单位为百分比。
     * .value[3].f32：设置右下角圆角半径，单位为百分比。
     *
     */
    KEELS_NODE_BORDER_RADIUS_PERCENT,

    /**
     * @brief Accessible ID, which can be obtained as required through APIs.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32：Accessible ID。
     *
     */
    KEELS_NODE_ACCESSIBILITY_ID = 87,

    /**
     * @brief Define accessible actions, which can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].u32：accessible action types，and uses the {@link Keels_ArkUI_AccessibilityActionType} enumeration
     * value.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].u32：accessible action types，and uses the {@link Keels_ArkUI_AccessibilityActionType} enumeration
     * value.
     *
     */
    KEELS_NODE_ACCESSIBILITY_ACTIONS = 88,

    /**
     * @brief Define accessible role, which can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].u32：accessible role type，and uses the {@link Keels_ArkUI_NodeType} enumeration value.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].u32：accessible role type，and uses the {@link Keels_ArkUI_NodeType} enumeration value.
     *
     */
    KEELS_NODE_ACCESSIBILITY_ROLE = 89,

    /**
     * @brief Define accessible state, which can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .object：the parameter type is {@link Keels_ArkUI_AccessibilityState}.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .object：the parameter type is {@link Keels_ArkUI_AccessibilityState}.
     *
     */
    KEELS_NODE_ACCESSIBILITY_STATE = 90,

    /**
     * @brief Define accessible value, which can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .object：the parameter type is {@link Keels_ArkUI_AccessibilityValue}.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .object：the parameter type is {@link Keels_ArkUI_AccessibilityValue}.
     *
     */
    KEELS_NODE_ACCESSIBILITY_VALUE = 91,

    /**
     * @brief 定义控制组件扩展其安全区域，支持属性设置，属性重置和属性获取。
     *
     * 属性设置方法{@link Keels_ArkUI_AttributeItem}参数格式：
     * .value[0]?.u32：扩展安全区域的枚举值集合{@link Keels_ArkUI_SafeAreaType}，
     * 例如：ARKUI_SAFE_AREA_TYPE_SYSTEM | ARKUI_SAFE_AREA_TYPE_CUTOUT；
     * .value[1]?.u32：扩展安全区域的方向枚举值集合{@link Keels_ArkUI_SafeAreaEdge}；
     * 例如：ARKUI_SAFE_AREA_EDGE_TOP | ARKUI_SAFE_AREA_EDGE_BOTTOM；
     *
     * 属性获取方法返回值{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0].u32：扩展安全区域；。
     * .value[1].u32：扩展安全区域的方向；。
     *
     */
    KEELS_NODE_EXPAND_SAFE_AREA = 92,
    /**
     * @brief Defines the visible area ratio (visible area/total area of the component) threshold for invoking the
     * visible area change event of the component.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[...].f32: threshold array. The value range is 0 to 1.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[...].f32: threshold array.
     *
     */
    KEELS_NODE_VISIBLE_AREA_CHANGE_RATIO = 93,

    /**
     * @brief 定义组件插入和删除时显示过渡动效，支持属性设置，属性获取。
     *
     * 属性设置方法{@link Keels_ArkUI_AttributeItem}参数格式：
     * .object：参数类型为{@link Keels_ArkUI_TransitionEffect}。
     *
     * 属性获取方法返回值{@link Keels_ArkUI_AttributeItem}格式：
     * .object：参数类型为{@link Keels_ArkUI_TransitionEffect}。
     *
     */
    KEELS_NODE_TRANSITION = 94,

    /**
     * @brief Defines the component ID.
     * This attribute can be obtained through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for obtaining the attribute:
     * .value[0].i32: component ID.
     *
     */
    KEELS_NODE_UNIQUE_ID = 95,

    /**
     * @brief Set the current component system focus box style.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: The distance between the focus box and the edge of the component.
     * Positive numbers represent the outer side, negative numbers represent the inner side.
     * Percentage is not supported.
     * .value[1].f32: Focus box width. Negative numbers and percentages are not supported.
     * .value[2].u32: Focus box color.
     *
     *
     */
    KEELS_NODE_FOCUS_BOX = 96,

    /**
     * @brief Defines the text content attribute, which can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .string: text content.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .string: text content.
     */
    KEELS_NODE_TEXT_CONTENT = KEELS_MAX_NODE_SCOPE_NUM * KEELS_ARKUI_NODE_TEXT,
    /**
     * @brief Defines the font color attribute, which can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].u32: font color, in 0xARGB format. For example, 0xFFFF0000 indicates red.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].u32: font color value, in 0xARGB format.
     *
     */
    KEELS_NODE_FONT_COLOR,
    /**
     * @brief Defines the font size attribute, which can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: font size, in fp.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: font size, in fp.
     *
     */
    KEELS_NODE_FONT_SIZE,
    /**
     * @brief Defines the font style attribute, which can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: font style {@link ArkUI_FontStyle}. The default value is <b>KEELS_ARKUI_FONT_STYLE_NORMAL</b>.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: font style {@link ArkUI_FontStyle}.
     *
     */
    KEELS_NODE_FONT_STYLE,
    /**
     * @brief Defines the font weight attribute, which can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: font weight {@link ArkUI_FontWeight}. The default value is <b>KEELS_ARKUI_FONT_WEIGHT_NORMAL</b>.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: font weight {@link ArkUI_FontWeight}.
     *
     */
    KEELS_NODE_FONT_WEIGHT,
    /**
     * @brief Defines the text line height attribute, which can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: line height, in fp.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: line height, in fp.
     *
     */
    KEELS_NODE_TEXT_LINE_HEIGHT,
    /**
     * @brief Defines the text decoration style and color.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: text decoration type {@link Keels_ArkUI_TextDecorationType}.
     * The default value is <b>KEELS_ARKUI_TEXT_DECORATION_TYPE_NONE</b>.
     * .value[1]?.u32: text decoration color, in 0xARGB format. For example, 0xFFFF0000 indicates red. Optional.
     * .value[2]?.i32: text decoration style {@link Keels_ArkUI_TextDecorationStyle}.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: text decoration type {@link Keels_ArkUI_TextDecorationType}.
     * .value[1].u32: text decoration color, in 0xARGB format.
     * .value[2].i32: text decoration style {@link Keels_ArkUI_TextDecorationStyle}.
     *
     */
    KEELS_NODE_TEXT_DECORATION,
    /**
     * @brief Defines the text case attribute, which can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: text case.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: text case.
     *
     */
    KEELS_NODE_TEXT_CASE,
    /**
     * @brief Defines the letter spacing attribute, which can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: letter spacing, in fp.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: letter spacing, in fp.
     *
     */
    KEELS_NODE_TEXT_LETTER_SPACING,
    /**
     * @brief Sets the maximum number of lines in the text.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: maximum number of lines in the text.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: maximum number of lines in the text.
     *
     */
    KEELS_NODE_TEXT_MAX_LINES,
    /**
     * @brief Horizontal alignment mode of the text.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: horizontal alignment mode of the text. The value is an enum of {@link ArkUI_TextAlignment}.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: horizontal alignment mode of the text. The value is an enum of {@link ArkUI_TextAlignment}.
     *
     */
    KEELS_NODE_TEXT_ALIGN,
    /**
     * @brief Defines the text overflow attribute, which can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: display mode when the text is too long {@link Keels_ArkUI_TextOverflow}.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: display mode when the text is too long {@link Keels_ArkUI_TextOverflow}.
     *
     */
    KEELS_NODE_TEXT_OVERFLOW,
    /**
     * @brief Defines the font family attribute, which can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .string: fonts, separated by commas (,).
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .string: fonts, separated by commas (,).
     *
     */
    KEELS_NODE_FONT_FAMILY,
    /**
     * @brief Defines the copy option attribute, which can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: copy option {@link Keels_ArkUI_CopyOptions}. The default value is
     * <b>KEELS_ARKUI_COPY_OPTIONS_NONE</b>.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: copy option {@link Keels_ArkUI_CopyOptions.
     *
     */
    KEELS_NODE_TEXT_COPY_OPTION,
    /**
     * @brief Defines the text baseline offset attribute
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: baseline offset, in fp.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: baseline offset, in fp.
     *
     */
    KEELS_NODE_TEXT_BASELINE_OFFSET,
    /**
     * @brief Defines the text shadow attribute, which can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: blur radius of the shadow, in vp.
     * .value[1].i32: shadow type {@link Keels_ArkUI_ShadowType}. The default value is
     * <b>KEELS_ARKUI_SHADOW_TYPE_COLOR</b>. .value[2].u32: shadow color, in 0xARGB format. For example, 0xFFFF0000
     * indicates red. .value[3].f32: offset of the shadow along the x-axis, in vp. .value[4].f32: offset of the shadow
     * along the y-axis, in vp.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: blur radius of the shadow, in vp.
     * .value[1].i32: shadow type {@link Keels_ArkUI_ShadowType}.
     * .value[2].u32: shadow color, in 0xARGB format.
     * .value[3].f32: offset of the shadow along the x-axis, in vp.
     * .value[4].f32: offset of the shadow along the y-axis, in vp.
     *
     */
    KEELS_NODE_TEXT_TEXT_SHADOW,
    /**
     * @brief Defines the minimum font size attribute, which can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: minimum font size, in fp.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: minimum font size, in fp.
     *
     */
    KEELS_NODE_TEXT_MIN_FONT_SIZE,

    /**
     * @brief Defines the maximum font size attribute, which can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: maximum font size, in fp.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: maximum font size, in fp.
     *
     */
    KEELS_NODE_TEXT_MAX_FONT_SIZE,

    /**
     * @brief Defines the text style attribute, which can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .string?: font family. Optional. Use commas (,) to separate multiple fonts.
     * .value[0].f32: font size, in fp.
     * .value[1]?.i32: font weight. Optional. The parameter type is {@link ArkUI_FontWeight}.
     * The default value is <b>KEELS_ARKUI_FONT_WEIGHT_NORMAL</b>.
     * .value[2]?.i32: font style. Optional. The parameter type is {@link ArkUI_FontStyle}.
     * The default value is <b>KEELS_ARKUI_FONT_STYLE_NORMAL</b>.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .string: font family. Use commas (,) to separate multiple fonts.
     * .value[0].f32: font size, in fp.
     * .value[1].i32: font weight. The parameter type is {@link ArkUI_FontWeight}.
     * The default value is <b>KEELS_ARKUI_FONT_WEIGHT_NORMAL</b>.
     * .value[2].i32: font style. The parameter type is {@link ArkUI_FontStyle}.
     * The default value is <b>KEELS_ARKUI_FONT_STYLE_NORMAL</b>.
     *
     */
    KEELS_NODE_TEXT_FONT,

    /**
     * @brief Defines how the adaptive height is determined for the text.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: how the adaptive height is determined for the text.
     * The parameter type is {@link Keels_ArkUI_TextHeightAdaptivePolicy}.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: how the adaptive height is determined for the text.
     * The parameter type is {@link Keels_ArkUI_TextHeightAdaptivePolicy}
     *
     */
    KEELS_NODE_TEXT_HEIGHT_ADAPTIVE_POLICY,
    /**
     * @brief Defines the indentation of the first line.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: indentation of the first line.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: indentation of the first line.
     *
     */
    KEELS_NODE_TEXT_INDENT,
    /**
     * @brief Defines the line break rule. This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: The parameter type is {@link Keels_ArkUI_WordBreak}.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: The parameter type is {@link Keels_ArkUI_WordBreak}.
     *
     */
    KEELS_NODE_TEXT_WORD_BREAK,
    /**
     * @brief Defines the ellipsis position. This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: The parameter type is {@link Keels_ArkUI_EllipsisMode}.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: The parameter type is {@link Keels_ArkUI_EllipsisMode}.
     *
     */
    KEELS_NODE_TEXT_ELLIPSIS_MODE,
    /**
     * @brief Defines the text line spacing attribute, which can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: line spacing, in fp.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: line spacing, in fp.
     *
     */
    KEELS_NODE_TEXT_LINE_SPACING,
    /**
     * @brief  Set the text feature effect and the NODE_FONT_FEATURE attribute,
     * NODE_FONT_FEATURE is the advanced typesetting capability of OpenType
     * Features such as ligatures and equal-width digits are generally used in customized fonts.
     * The capabilities need to be supported by the fonts,
     * Interfaces for setting, resetting, and obtaining attributes are supported.
     * Attribute setting method parameter {@Link Keels_ArkUI_AttributeItem} format:
     * .string: complies with the text feature format. The format is normal |
     * is in the format of [ | on | off],.
     * There can be multiple values separated by commas (,).
     * For example, the input format of a number with the same width is ss01 on.
     *
     * Attribute obtaining method return value {@Link Keels_ArkUI_AttributeItem} format:
     * .string indicates the content of the text feature. Multiple text features are separated by commas (,).
     */
    KEELS_NODE_TEXT_FONT_FEATURE,

    /**
     * @brief 设置使能文本识别。
     *
     * 属性设置方法参数{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0].i32：使能文本识别，默认值false。
     *
     * 属性获取方法返回值{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0].i32：使能文本识别。
     *
     */
    KEELS_NODE_TEXT_ENABLE_DATA_DETECTOR,
    /**
     * @brief 设置文本识别配置。
     *
     * 属性设置方法参数{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0...].i32: 实体类型数组，参数类型{@link Keels_ArkUI_TextDataDetectorType}。
     *
     * 属性获取方法返回值{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0...].i32：实体类型数组，参数类型{@link Keels_ArkUI_TextDataDetectorType}。
     *
     */
    KEELS_NODE_TEXT_ENABLE_DATA_DETECTOR_CONFIG,
    /**
     * @brief 文本选中时的背景色属性，支持属性设置，属性重置和属性获取接口。
     *
     * 属性设置方法参数{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0].u32：颜色数值，0xargb格式，形如 0xFFFF0000 表示红色。
     *
     * 属性获取方法返回值{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0].u32：颜色数值，0xargb格式。
     *
     */
    KEELS_NODE_TEXT_SELECTED_BACKGROUND_COLOR,

    /**
     * @brief The text component uses a formatted string object to set text content properties,
     * and supports property setting, property reset, and property acquisition interfaces.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .object indicates Keels_ArkUI_StyledString formatted string data. The parameter type is {@link
     * Keels_ArkUI_StyledString}.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .object indicates Keels_ArkUI_StyledString formatted string data. The parameter type is {@link
     * Keels_ArkUI_StyledString}.
     */
    KEELS_NODE_TEXT_CONTENT_WITH_STYLED_STRING,

    /**
     * @brief 设置文本居中显示。
     *
     * 属性设置方法参数{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0].i32：文本是否居中，默认值false。
     *
     * 属性获取方法返回值{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0].i32：文本是否居中。
     *
     */
    KEELS_NODE_TEXT_HALF_LEADING = 1029,

    /**
     * @brief Defines the text content attribute, which can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .string: content of the text span.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .string: content of the text span.
     *
     */
    KEELS_NODE_SPAN_CONTENT = KEELS_MAX_NODE_SCOPE_NUM * KEELS_ARKUI_NODE_SPAN,
    /**
     * @brief Defines the text background style.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].u32: color of the text background, in 0xARGB format, for example, <b>0xFFFF0000</b> indicating red.
     * The second parameter indicates the rounded corners of the text background. Two setting modes are available:
     * 1: .value[1].f32: radius of the four corners, in vp.
     * 2: .value[1].f32: radius of the upper left corner, in vp.
     * .value[2].f32: radius of the upper right corner, in vp.
     * .value[3].f32: radius of the lower left corner, in vp.
     * .value[4].f32: radius of the lower right corner, in vp.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].u32: color of the text background, in 0xARGB format.
     * .value[1].f32: radius of the upper left corner, in vp.
     * .value[2].f32: radius of the upper right corner, in vp.
     * .value[3].f32: radius of the lower left corner, in vp.
     * .value[4].f32: radius of the lower right corner, in vp.
     *
     */
    KEELS_NODE_SPAN_TEXT_BACKGROUND_STYLE,
    KEELS_NODE_SPAN_BASELINE_OFFSET,
    /**
     * @brief Defines the image source of the image span.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .string: image address of the image span.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .string: image address of the image span.
     *
     */
    KEELS_NODE_IMAGE_SPAN_SRC = KEELS_MAX_NODE_SCOPE_NUM * KEELS_ARKUI_NODE_IMAGE_SPAN,
    /**
     * @brief Defines the alignment mode of the image with the text.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: alignment mode of the image with the text.
     * The value is an enum of {@link Keels_ArkUI_ImageSpanAlignment}.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: alignment mode of the image with the text.
     * The value is an enum of {@link Keels_ArkUI_ImageSpanAlignment}.
     *
     */
    KEELS_NODE_IMAGE_SPAN_VERTICAL_ALIGNMENT,
    KEELS_NODE_IMAGE_SPAN_ALT,
    /**
     * @brief Defines the image source of the <Image> component.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .string: image source.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .string: image source.
     *
     */
    KEELS_NODE_IMAGE_SRC = KEELS_MAX_NODE_SCOPE_NUM * KEELS_ARKUI_NODE_IMAGE,
    /**
     * @brief Defines how the image is resized to fit its container.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: how the image is resized to fit its container. The value is an enum of {@link
     * Keels_ArkUI_ObjectFit}.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: how the image is resized to fit its container. The value is an enum of {@link
     * Keels_ArkUI_ObjectFit}.
     *
     */
    KEELS_NODE_IMAGE_OBJECT_FIT,
    /**
     * @brief Defines the interpolation effect of the image.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: interpolation effect of the image. The value is an enum of {@link Keels_ArkUI_ImageInterpolation}.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: interpolation effect of the image. The value is an enum of {@link Keels_ArkUI_ImageInterpolation}.
     *
     */
    KEELS_NODE_IMAGE_INTERPOLATION,
    /**
     * @brief Defines how the image is repeated.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: how the image is repeated. The value is an enum of {@link ArkUI_ImageRepeat}.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: how the image is repeated. The value is an enum of {@link ArkUI_ImageRepeat}.
     *
     */
    KEELS_NODE_IMAGE_OBJECT_REPEAT,
    /**
     * @brief Defines the color filter of the image.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32 to .value[19].f32: filter matrix array.
     * .size: 5 x 4 filter array size.
     * .object: the pointer to Keels_Drawing_ColorFilter. Either .value or .object is set.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32 to .value[19].f32: filter matrix array.
     * .size: 5 x 4 filter array size.
     * .object: the pointer to Keels_Drawing_ColorFilter.
     *
     */
    KEELS_NODE_IMAGE_COLOR_FILTER,
    /**
     * @brief Defines the auto resize attribute, which can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32 : whether to resize the image source.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32 : whether to resize the image source.
     *
     */
    KEELS_NODE_IMAGE_AUTO_RESIZE,
    /**
     * @brief Defines the placeholder image source.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .string: placeholder image source.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .string: placeholder image source.
     *
     */
    KEELS_NODE_IMAGE_ALT,
    /**
     * @brief Defines whether the image is draggable.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: whether the image is draggable. The value <b>true</b> means that the image is draggable.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: whether the image is draggable.
     *
     */
    KEELS_NODE_IMAGE_DRAGGABLE,
    /**
     * @brief Defines the image rendering mode. This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: The parameter type is {@link Keels_ArkUI_ImageRenderMode}.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: The parameter type is {@link Keels_ArkUI_ImageRenderMode}.
     *
     */
    KEELS_NODE_IMAGE_RENDER_MODE,
    /**
     * @brief 设置图片的显示尺寸是否跟随图源尺寸，支持属性设置，属性重置和属性获取接口。
     *
     * 属性设置方法参数{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0].i32，设置图片的显示尺寸是否跟随图源尺寸，1表示跟随，0表示不跟随，默认值为0。
     *
     * 属性获取方法返回值{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0].i32，1表示图片的显示尺寸跟随图源尺寸，0表示图片的显示尺寸不跟随图源尺寸。
     *
     */
    KEELS_NODE_IMAGE_FIT_ORIGINAL_SIZE,
    /**
     * @brief 设置填充颜色，设置后填充颜色会覆盖在图片上，支持属性设置，属性重置和属性获取接口。
     *
     * 属性设置方法参数{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0].u32：填充色数值，0xargb格式，形如 0xFFFF0000 表示红色。
     *
     * 属性获取方法返回值{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0].u32：填充色数值，0xargb格式。
     *
     */
    KEELS_NODE_IMAGE_FILL_COLOR,
    /**
     * @brief Sets the resizable image options.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: width of the left edge. The unit is vp.
     * .value[1].f32: width of the top edge. The unit is vp.
     * .value[2].f32: width of the right edge. The unit is vp.
     * .value[3].f32: width of the bottom edge. The unit is vp.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: width of the left edge. The unit is vp.
     * .value[1].f32: width of the top edge. The unit is vp.
     * .value[2].f32: width of the right edge. The unit is vp.
     * .value[3].f32: width of the bottom edge. The unit is vp.
     *
     */
    KEELS_NODE_IMAGE_RESIZABLE,
    /**
     * @brief Defines the color of the component when it is selected.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].u32: background color, in 0xARGB format. For example, 0xFFFF0000 indicates red.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].u32: background color, in 0xARGB format.
     *
     */
    KEELS_NODE_TOGGLE_SELECTED_COLOR = KEELS_MAX_NODE_SCOPE_NUM * KEELS_ARKUI_NODE_TOGGLE,
    /**
     * @brief Defines the color of the circular slider for the component of the switch type.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].u32: color of the circular slider, in 0xARGB format. For example, 0xFFFF0000 indicates red.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].u32: color of the circular slider, in 0xARGB format.
     *
     */
    KEELS_NODE_TOGGLE_SWITCH_POINT_COLOR,
    /**
     * @brief Defines the toggle switch value. This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: whether to enable the toggle. The value <b>true</b> means to enable the toggle.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: whether to enable the toggle.
     *
     */
    KEELS_NODE_TOGGLE_VALUE,
    /**
     * @brief Defines the color of the component when it is deselected.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].u32: background color, in 0xARGB format. For example, 0xFFFF0000 indicates red.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].u32: background color, in 0xARGB format.
     *
     */
    KEELS_NODE_TOGGLE_UNSELECTED_COLOR,

    /**
     * @brief Defines the foreground color of the loading progress bar.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].u32: foreground color, in 0xARGB format. For example, 0xFFFF0000 indicates red.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].u32: foreground color, in 0xARGB format.
     *
     */
    KEELS_NODE_LOADING_PROGRESS_COLOR = KEELS_MAX_NODE_SCOPE_NUM * KEELS_ARKUI_NODE_LOADING_PROGRESS,
    /**
     * @brief Defines whether to show the loading animation for the <LoadingProgress> component.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: whether to show the loading animation.
     * The value <b>true</b> means to show the loading animation, and <b>false</b> means the opposite.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: The value <b>1</b> means to show the loading animation, and <b>0</b> means the opposite.
     *
     */
    KEELS_NODE_LOADING_PROGRESS_ENABLE_LOADING,

    /**
     * @brief Defines the default placeholder text of the single-line text box.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .string: default placeholder text.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .string: default placeholder text.
     *
     */
    KEELS_NODE_TEXT_INPUT_PLACEHOLDER = KEELS_MAX_NODE_SCOPE_NUM * KEELS_ARKUI_NODE_TEXT_INPUT,
    /**
     * @brief Defines the default text content of the single-line text box.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .string: default text content.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .string: default text content.
     *
     */
    KEELS_NODE_TEXT_INPUT_TEXT,
    /**
     * @brief Defines the caret color attribute.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].u32: caret color, in 0xARGB format. For example, 0xFFFF0000 indicates red.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].u32: caret color, in 0xARGB format.
     *
     */
    KEELS_NODE_TEXT_INPUT_CARET_COLOR,
    /**
     * @brief Defines the caret style attribute.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: caret width, in vp.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: caret width, in vp.
     *
     */
    KEELS_NODE_TEXT_INPUT_CARET_STYLE,
    /**
     * @brief Defines the underline attribute of the single-line text box.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: whether to show an underline.
     * The value <b>true</b> means to show an underline, and <b>false</b> means the opposite.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: The value <b>1</b> means to show an underline, and <b>0</b> means the opposite.
     *
     */
    KEELS_NODE_TEXT_INPUT_SHOW_UNDERLINE,
    /**
     * @brief Defines the maximum number of characters in the text input.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: maximum number of characters in the text input, without a unit.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: maximum number of characters in the text input.
     *
     */
    KEELS_NODE_TEXT_INPUT_MAX_LENGTH,
    /**
     * @brief Defines the type of the Enter key.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: type of the Enter key{@link ArkUI_EnterKeyType}. The default value is
     * <b>KEELS_ARKUI_ENTER_KEY_TYPE_DONE</b>.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: type of the Enter key{@link ArkUI_EnterKeyType}.
     *
     */
    KEELS_NODE_TEXT_INPUT_ENTER_KEY_TYPE,
    /**
     * @brief Defines the placeholder text color.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].u32: color value, in 0xARGB format. For example, 0xFFFF0000 indicates red.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].u32: color value, in 0xARGB format.
     *
     */
    KEELS_NODE_TEXT_INPUT_PLACEHOLDER_COLOR,
    /**
     * @brief Defines the placeholder text font.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0]?.f32: font size, in fp. Optional. The default value is <b>16.0</b>.
     * .value[1]?.i32: font style {@link ArkUI_FontStyle}. Optional.
     * The default value is <b>KEELS_ARKUI_FONT_STYLE_NORMAL</b>.
     * .value[2]?.i32: font weight {@link ArkUI_FontWeight}. Optional.
     * The default value is <b>KEELS_ARKUI_FONT_WEIGHT_NORMAL</b>.
     * ?.string: font family. Multiple font families are separated by commas (,).
     * Example: "font weight; font family 1, font family 2".
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: font size, in fp.
     * .value[1].i32: font style {@link ArkUI_FontStyle}.
     * .value[2].i32: font weight {@link ArkUI_FontWeight}.
     * .string: font family. Multiple font families are separated by commas (,).
     *
     */
    KEELS_NODE_TEXT_INPUT_PLACEHOLDER_FONT,
    /**
     * @brief Defines whether to enable the input method when the component obtains focus.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: whether to enable the input method when the component obtains focus.
     * The value <b>true</b> means to enable the input method, and <b>false</b> means the opposite.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: The value <b>1</b> means to enable the input method when the component obtains focus,
     * and <b>0</b> means the opposite.
     *
     */
    KEELS_NODE_TEXT_INPUT_ENABLE_KEYBOARD_ON_FOCUS,
    /**
     * @brief Defines the text box type. This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: text box type {@link Keels_ArkUI_TextInputType}.
     * The default value is <b>KEELS_ARKUI_TEXTINPUT_TYPE_NORMAL</b>.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: text box type {@link Keels_ArkUI_TextInputType}.
     *
     */
    KEELS_NODE_TEXT_INPUT_TYPE,
    /**
     * @brief Defines the background color of the selected text.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].u32: color value, in 0xARGB format. For example, 0xFFFF0000 indicates red.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].u32: color value, in 0xARGB format.
     *
     */
    KEELS_NODE_TEXT_INPUT_SELECTED_BACKGROUND_COLOR,
    /**
     * @brief Defines whether to display the password icon at the end of the password text box.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: whether to display the password icon at the end of the password text box.
     * The value <b>true</b> means to display the password icon, and <b>false</b> means the opposite.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: The value <b>1</b> means to display the password icon at the end of the password text box,
     * and <b>0</b> means the opposite.
     *
     */
    KEELS_NODE_TEXT_INPUT_SHOW_PASSWORD_ICON,
    /**
     * @brief Defines the editable state for the single-line text box.
     * This attribute can be set as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: whether to remain in the editable state. The value
     * <b>true</b> means to remain in the editable state, and <b>false</b> means to exit the editable state.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for obtaining the attribute:
     * .value[0].i32: whether to remain in the editable state. The value <b>true</b> means to remain in the editable
     * state, and <b>false</b> means to exit the editable state.
     *
     */
    KEELS_NODE_TEXT_INPUT_EDITING,
    /**
     * @brief Defines the style of the cancel button on the right of the single-line text box.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: button style {@link Keels_ArkUI_CancelButtonStyle}.
     * The default value is <b>KEELS_ARKUI_CANCELBUTTON_STYLE_INPUT</b>.
     * .value[1]?.f32: button icon size, in vp.
     * .value[2]?.u32: button icon color, in 0xARGB format. For example, 0xFFFF0000 indicates red.
     * ?.string: button icon image source. The value is the local address of the image, for example, /pages/icon.png.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: button style {@link Keels_ArkUI_CancelButtonStyle}.
     * .value[1].f32: icon size, in vp.
     * .value[2].u32: button icon color, in 0xARGB format.
     * .string: button icon image source.
     *
     */
    KEELS_NODE_TEXT_INPUT_CANCEL_BUTTON,
    /**
     * @brief Sets the text selection area, which will be highlighted.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: start position of the text selection.
     * .value[1].i32: end position of the text selection.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: start position of the text selection.
     * .value[1].i32: end position of the text selection.
     *
     */
    KEELS_NODE_TEXT_INPUT_TEXT_SELECTION,
    /**
     * @brief Sets the color of the text underline when it is enabled.
     *
     * The default underline color configured for the theme is <b>'0x33182431'</b>.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].u32: color of the underline applied to the text being typed in.
     * The value is in 0xARGB format.
     * .value[1].u32: color of the underline applied to the text in the normal state.
     * The value is in 0xARGB format.
     * .value[2].u32: color of the underline applied to the text when an error is detected.
     * The value is in 0xARGB format.
     * .value[3].u32: color of the underline applied to the text when it is disabled.
     * The value is in 0xARGB format.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].u32: color of the underline applied to the text being typed in. The value is in 0xARGB format.
     * .value[1].u32: color of the underline applied to the text in the normal state. The value is in 0xARGB format.
     * .value[2].u32: color of the underline applied to the text when an error is detected.
     * The value is in 0xARGB format.
     * .value[3].u32: color of the underline applied to the text when it is disabled. The value is in 0xARGB format.
     *
     */
    KEELS_NODE_TEXT_INPUT_UNDERLINE_COLOR,
    /**
     * @brief Sets whether to enable autofill.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: whether to enable autofill. The default value is <b>true</b>.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: whether to enable autofill.
     *
     */
    KEELS_NODE_TEXT_INPUT_ENABLE_AUTO_FILL,
    /**
     * @brief Sets the autofill type.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: autofill type. The parameter type is {@link Keels_ArkUI_TextInputContentType}.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: autofill type. The parameter type is {@link Keels_ArkUI_TextInputContentType}.
     *
     */
    KEELS_NODE_TEXT_INPUT_CONTENT_TYPE,
    /**
     * @brief Defines the rules for generating passwords. When autofill is used, these rules are transparently
     * transmitted to Password Vault for generating a new password.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .string: rules for generating passwords.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .string: rules for generating passwords.
     *
     */
    KEELS_NODE_TEXT_INPUT_PASSWORD_RULES,
    /**
     * @brief Sets whether to select all text in the initial state. The inline mode is not supported.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: whether to select all text in the initial state. The default value is b>false</b>.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: whether to select all text in the initial state.
     *
     */
    KEELS_NODE_TEXT_INPUT_SELECT_ALL,
    /**
     * @brief Sets the regular expression for input filtering. Only inputs that comply with the regular expression can
     * be displayed. Other inputs are filtered out. The specified regular expression can match single characters, but
     * not strings.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .string: regular expression.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .string: regular expression.
     *
     */
    KEELS_NODE_TEXT_INPUT_INPUT_FILTER,
    /**
     * @brief Sets the text box to the default style or inline input style.
     *
     * For the inline input style, only <b>InputType.Normal</b> is supported.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: text input style. The parameter type is {@link Keels_ArkUI_TextInputStyle}.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: text input style. The parameter type is {@link Keels_ArkUI_TextInputStyle}.
     *
     */
    KEELS_NODE_TEXT_INPUT_STYLE,
    /**
     * @brief Sets or obtains the caret position.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * In the case of setting the caret position:
     * .value[0].i32: character count from the beginning of a string to the caret position.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * In the case of obtaining the caret position: If this API is called when the caret position is updated in the
     * current frame, it will not take effect.
     * .value[0].i32: index of the caret position.
     * .value[1].f32: X coordinate of the caret relative to the text box.
     * .value[2].f32: Y coordinate of the caret relative to the text box.
     */
    KEELS_NODE_TEXT_INPUT_CARET_OFFSET,
    /**
     * @brief Obtains the position of the edited text area relative to the component and its size.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: horizontal coordinate.
     * .value[1].f32: vertical coordinate.
     * .value[2].f32: content width.
     * .value[3].f32: content height.
     *
     */
    KEELS_NODE_TEXT_INPUT_CONTENT_RECT,
    /**
     * @brief Obtains the number of lines of the edited text.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: number of lines of the edited text.
     *
     */
    KEELS_NODE_TEXT_INPUT_CONTENT_LINE_COUNT,
    /**
     * @brief 设置长按、双击输入框或者右键输入框时，是否不弹出文本选择菜单，支持属性设置，属性重置和属性获取接口。
     *
     * 属性设置方法参数{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0].i32： 长按、双击输入框或者右键输入框时，是否不弹出文本选择菜单。默认值false。
     *
     * 属性获取方法返回值{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0].i32： 长按、双击输入框或者右键输入框时，是否不弹出文本选择菜单。
     *
     */
    KEELS_NODE_TEXT_INPUT_SELECTION_MENU_HIDDEN,
    /**
     * @brief Sets whether the text box loses focus after the Enter key is pressed to submit information.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: whether the text box loses focus.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: whether the text box loses focus.
     *
     */
    KEELS_NODE_TEXT_INPUT_BLUR_ON_SUBMIT,
    /**
     * @brief 设置自定义键盘。
     *
     * 属性设置方法参数{@link Keels_ArkUI_AttributeItem}格式：
     * .object：自定义键盘，参数类型{@Link Keels_ArkUI_NodeHandle}。
     * .value[0]?.i32：设置自定义键盘是否支持避让功能，默认值false。
     *
     * 属性获取方法返回值{@link Keels_ArkUI_AttributeItem}格式：
     * .object：自定义键盘，参数类型{@Link Keels_ArkUI_NodeHandle}。
     * .value[0].i32：设置自定义键盘是否支持避让功能。
     *
     */
    KEELS_NODE_TEXT_INPUT_CUSTOM_KEYBOARD,
    /**
     * @brief 文本断行规则属性，支持属性设置，属性重置，属性获取接口。
     *
     * 属性设置方法参数{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0].i32: 参数类型{@link Keels_ArkUI_WordBreak}。
     *
     * 属性获取方法返回值{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0].i32: 参数类型{@link Keels_ArkUI_WordBreak}。
     *
     */
    KEELS_NODE_TEXT_INPUT_WORD_BREAK,

    /**
     * @brief 设置输入框获取焦点时是否弹出键盘，支持属性设置，属性重置和属性获取接口。
     *
     * 属性设置方法参数{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0].i32： 是否弹出键盘。
     *
     * 属性获取方法返回值{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0].i32： 是否弹出键盘。
     *
     */
    KEELS_NODE_TEXT_INPUT_SHOW_KEYBOARD_ON_FOCUS,

    /**
     * @brief 设置该属性后，通过该属性计算textInput组件的高度。
     *
     * 属性设置方法参数{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0].i32: 设置numberOfLines的值。
     *
     * 属性获取方法返回值{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0].i32: 设置numberOfLines的值。
     *
     */
    KEELS_NODE_TEXT_INPUT_NUMBER_OF_LINES,
    /**
     * @brief Defines the default placeholder text for the multi-line text box.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .string: default placeholder text.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .string: default placeholder text.
     *
     */
    KEELS_NODE_TEXT_AREA_PLACEHOLDER = KEELS_MAX_NODE_SCOPE_NUM * KEELS_ARKUI_NODE_TEXT_AREA,
    /**
     * @brief Defines the default text content for the multi-line text box.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .string: default text content.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .string: default text content.
     *
     */
    KEELS_NODE_TEXT_AREA_TEXT,
    /**
     * @brief Defines the maximum number of characters in the text input.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: maximum number of characters in the text input.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: maximum number of characters in the text input.
     *
     */
    KEELS_NODE_TEXT_AREA_MAX_LENGTH,
    /**
     * @brief Defines the placeholder text color.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].u32: color value, in 0xARGB format. For example, 0xFFFF0000 indicates red.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].u32: color value, in 0xARGB format.
     *
     */
    KEELS_NODE_TEXT_AREA_PLACEHOLDER_COLOR,
    /**
     * @brief Defines the placeholder text font.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0]?.f32: font size, in fp. Optional. The default value is <b>16.0</b>.
     * .value[1]?.i32: font style {@link ArkUI_FontStyle}. Optional. The default value is
     * <b>KEELS_ARKUI_FONT_STYLE_NORMAL</b>.
     * .value[2]?.i32: font weight {@link ArkUI_FontWeight}. Optional. The default value is
     * <b>KEELS_ARKUI_FONT_WEIGHT_NORMAL</b>.
     * ?.string: font family. Multiple font families are separated by commas (,).
     * For example, "font weight; font family 1, font family 2".
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: font size, in fp.
     * .value[1].i32: font style {@link ArkUI_FontStyle}.
     * .value[2].i32: font weight {@link ArkUI_FontWeight}.
     * .string: font family. Multiple font families are separated by commas (,).
     *
     */
    KEELS_NODE_TEXT_AREA_PLACEHOLDER_FONT,
    /**
     * @brief Defines the caret color attribute.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].u32: background color, in 0xARGB format. For example, 0xFFFF0000 indicates red.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].u32: background color, in 0xARGB format.
     *
     */
    KEELS_NODE_TEXT_AREA_CARET_COLOR,
    /**
     * @brief Defines the editable state for the multi-line text box.
     * This attribute can be set as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: whether to remain in the editable state. The value <b>true</b> means to remain in the
     * editable state, and <b>false</b> means to exit the editable state.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for obtaining the attribute:
     * .value[0].i32: whether to remain in the editable state. The value <b>true</b> means to remain in the editable
     * state, and <b>false</b> means to exit the editable state.
     *
     */
    KEELS_NODE_TEXT_AREA_EDITING,
    /**
     * @brief Defines the text box type. This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: text box type {@link Keels_ArkUI_TextAreaType}.
     * The default value is <b>KEELS_ARKUI_TEXTAREA_TYPE_NORMAL</b>.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: text box type {@link Keels_ArkUI_TextAreaType}.
     *
     */
    KEELS_NODE_TEXT_AREA_TYPE,
    /**
     * @brief Defines the counter settings. This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: whether to show a character counter. The value <b>true</b> means to show a character counter.
     * .value[1]?.f32: threshold percentage for displaying the character counter. The character counter is displayed
     * when the number of characters that have been entered is greater than the maximum number of characters multiplied
     * by the threshold percentage value. The value range is 1 to 100. If the value is a decimal, it is rounded down.
     * .value[2]?.i32: whether to highlight the border when the number of entered characters reaches the maximum.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: whether to show a character counter.
     * .value[1].f32: threshold percentage for displaying the character counter. The character counter is displayed
     * when the number of characters that have been entered is greater than the maximum number of characters multiplied
     * by the threshold percentage value. The value range is 1 to 100.
     * .value[2].i32: whether to highlight the border when the number of entered characters reaches the maximum.
     * The default value is <b>true</b>.
     *
     */
    KEELS_NODE_TEXT_AREA_SHOW_COUNTER,

    /**
     * @brief 设置长按、双击输入框或者右键输入框时，是否不弹出文本选择菜单，支持属性设置，属性重置和属性获取接口。
     *
     * 属性设置方法参数{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0].i32： 长按、双击输入框或者右键输入框时，是否不弹出文本选择菜单。默认值false。
     *
     * 属性获取方法返回值{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0].i32： 长按、双击输入框或者右键输入框时，是否不弹出文本选择菜单。
     *
     */
    KEELS_NODE_TEXT_AREA_SELECTION_MENU_HIDDEN,
    /**
     * @brief Sets whether the multi-line text box loses focus after the Enter key is pressed to submit information.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: whether the text box loses focus.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: whether the text box loses focus.
     *
     */
    KEELS_NODE_TEXT_AREA_BLUR_ON_SUBMIT,
    /**
     * @brief
     * 通过正则表达式设置输入过滤器。匹配表达式的输入允许显示，不匹配的输入将被过滤。仅支持单个字符匹配，不支持字符串匹配。
     *
     * 属性设置方法参数{@link Keels_ArkUI_AttributeItem}格式：
     * .string： 正则表达式。
     *
     * 属性获取方法返回值{@link Keels_ArkUI_AttributeItem}格式：
     * .string： 正则表达式。
     *
     */
    KEELS_NODE_TEXT_AREA_INPUT_FILTER,
    /**
     * @brief 设置文本选中底板颜色，支持属性设置，属性重置和属性获取接口。
     *
     * 属性设置方法参数{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0].u32：颜色数值，0xargb格式，形如 0xFFFF0000 表示红色。
     *
     * 属性获取方法返回值{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0].u32：颜色数值，0xargb格式。
     *
     */
    KEELS_NODE_TEXT_AREA_SELECTED_BACKGROUND_COLOR,
    /**
     * @brief 设置输入法回车键类型，支持属性设置，属性重置和属性获取接口。
     *
     * 属性设置方法参数{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0].i32：回车键类型枚举{@link ArkUI_EnterKeyType}，默认值为ARKUI_ENTER_KEY_TYPE_DONE。
     *
     * 属性获取方法返回值{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0].i32：回车键类型枚举{@link ArkUI_EnterKeyType}。
     *
     */
    KEELS_NODE_TEXT_AREA_ENTER_KEY_TYPE,
    /**
     * @brief 设置TextArea通过点击以外的方式获焦时，是否绑定输入法，支持属性设置，属性重置和属性获取接口。
     *
     * 属性设置方法参数{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0].i32：false表示聚焦不拉起输入法，true表示拉起，默认值为true。
     *
     * 属性获取方法返回值{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0].i32：0表示聚焦不拉起输入法，1表示拉起。
     *
     */
    KEELS_NODE_TEXT_AREA_ENABLE_KEYBOARD_ON_FOCUS,
    /**
     * @brief 设置或获取光标所在位置信息。
     *
     * 属性设置方法参数{@link Keels_ArkUI_AttributeItem}格式：
     * 设置输入光标的位置。
     * .value[0].i32： 从字符串开始到光标所在位置的字符长度。
     *
     * 属性获取方法返回值{@link Keels_ArkUI_AttributeItem}格式：
     * 返回当前光标所在位置信息。在当前帧更新光标位置同时调用该接口，该接口不生效
     * value[0].i32：光标所在位置的索引值。
     * value[1].f32：光标相对输入框的x坐标位值。
     * value[2].f32：光标相对输入框的y坐标位值。
     */
    KEELS_NODE_TEXT_AREA_CARET_OFFSET,
    /**
     * @brief 获取已编辑文本内容区域相对组件的位置和大小。
     *
     * 属性获取方法返回值{@link Keels_ArkUI_AttributeItem}格式：
     * value[0].f32：水平方向横坐标。
     * value[1].f32：竖直方向纵坐标。
     * value[2].f32：内容宽度大小。
     * value[3].f32：内容高度大小。
     *
     */
    KEELS_NODE_TEXT_AREA_CONTENT_RECT,
    /**
     * @brief 获取已编辑文本内容的行数。
     *
     * 属性获取方法返回值{@link Keels_ArkUI_AttributeItem}格式：
     * value[0].i32：已编辑文本内容行数。
     *
     */
    KEELS_NODE_TEXT_AREA_CONTENT_LINE_COUNT,
    /**
     * @brief
     * 组件在获焦状态下，调用该接口设置文本选择区域并高亮显示，且只有在selectionStart小于selectionEnd时，文字才会被选取、高亮显示。
     *
     * 属性设置方法参数{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0].i32：选中文本的起始位置；
     * .value[1].i32：选中文本的终止位置；
     *
     * 属性获取方法返回值{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0].i32：选中文本的起始位置；
     * .value[1].i32：选中文本的终止位置；
     *
     */
    KEELS_NODE_TEXT_AREA_TEXT_SELECTION,
    /**
     * @brief 设置是否启用自动填充。
     *
     * 属性设置方法参数{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0].i32： 是否启用自动填充，默认值true。
     *
     * 属性获取方法返回值{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0].i32： 是否启用自动填充。
     *
     */
    KEELS_NODE_TEXT_AREA_ENABLE_AUTO_FILL,
    /**
     * @brief 自动填充类型。
     *
     * 属性设置方法参数{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0].i32： 参数类型{@link Keels_ArkUI_TextInputContentType}。
     *
     * 属性获取方法返回值{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0].i32： 参数类型{@link Keels_ArkUI_TextInputContentType}。
     *
     */
    KEELS_NODE_TEXT_AREA_CONTENT_TYPE,

    /**
     * @brief 设置输入框获取焦点时是否弹出键盘，支持属性设置，属性重置和属性获取接口。
     *
     * 属性设置方法参数{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0].i32： 是否弹出键盘。
     *
     * 属性获取方法返回值{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0].i32： 是否弹出键盘。
     *
     */
    KEELS_NODE_TEXT_AREA_SHOW_KEYBOARD_ON_FOCUS,

    /**
     * @brief 设置该属性后，通过该属性计算textArea组件的高度。
     *
     * 属性设置方法参数{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0].i32: 设置numberOfLines的值。
     *
     * 属性获取方法返回值{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0].i32: 设置numberOfLines的值。
     *
     */
    KEELS_NODE_TEXT_AREA_NUMBER_OF_LINES,
    /**
     * @brief Defines the button text content. This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .string: default text content.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .string: default text content.
     *
     */
    KEELS_NODE_BUTTON_LABEL = KEELS_MAX_NODE_SCOPE_NUM * KEELS_ARKUI_NODE_BUTTON,

    /**
     * @brief Sets the button type. This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: button type. The parameter type is {@link Keels_ArkUI_ButtonType}.
     * The default value is <b>ARKUI_BUTTON_TYPE_CAPSULE</b>.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: button type. The parameter type is {@link Keels_ArkUI_ButtonType}.
     * The default value is <b>ARKUI_BUTTON_TYPE_CAPSULE</b>.
     *
     */
    KEELS_NODE_BUTTON_TYPE,

    /**
     * @brief Defines the current value of the progress indicator.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: current value of the progress indicator.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: current value of the progress indicator.
     *
     */
    KEELS_NODE_PROGRESS_VALUE = KEELS_MAX_NODE_SCOPE_NUM * KEELS_ARKUI_NODE_PROGRESS,
    /**
     * @brief Defines the total value of the progress indicator.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: total value of the progress indicator.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: total value of the progress indicator.
     *
     */
    KEELS_NODE_PROGRESS_TOTAL,
    /**
     * @brief Defines the color for the progress value on the progress indicator.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].u32: color value, in 0xARGB format. For example, 0xFFFF0000 indicates red.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].u32: color value, in 0xARGB format.
     *
     */
    KEELS_NODE_PROGRESS_COLOR,
    /**
     * @brief Defines the type of the progress indicator.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: type of the progress indicator {@link Keels_ArkUI_ProgressType}.
     * The default value is <b>KEELS_ARKUI_PROGRESS_TYPE_LINEAR</b>.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: type of the progress indicator {@link Keels_ArkUI_ProgressType}.
     *
     */
    KEELS_NODE_PROGRESS_TYPE,

    /**
     * @brief Defines whether the check box is selected.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: whether the check box is selected.
     * The value <b>1</b> means that the check box is selected, and <b>0</b> means the opposite.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: The value <b>1</b> means that the check box is selected, and <b>0</b> means the opposite.
     *
     */
    KEELS_NODE_CHECKBOX_SELECT = KEELS_MAX_NODE_SCOPE_NUM * KEELS_ARKUI_NODE_CHECKBOX,

    /**
     * @brief Defines the color of the check box when it is selected.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].u32: color of the check box when it is selected, in 0xARGB format, for example, <b>0xFF1122FF</b>.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].u32: color of the check box when it is selected, in 0xARGB format, for example, <b>0xFF1122FF</b>.
     *
     */
    KEELS_NODE_CHECKBOX_SELECT_COLOR,

    /**
     * @brief Defines the border color of the check box when it is not selected.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].u32: border color, in 0xARGB format, for example, <b>0xFF1122FF</b>.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].u32: border color, in 0xARGB format, for example, <b>0xFF1122FF</b>.
     *
     */
    KEELS_NODE_CHECKBOX_UNSELECT_COLOR,

    /**
     * @brief Defines the internal icon style of the check box.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].u32: border color, in 0xARGB format, for example, <b>0xFF1122FF</b>.
     * .value[1]?.f32: size of the internal mark, in vp. Optional.
     * .value[2]?.f32: stroke width of the internal mark, in vp. Optional. The default value is <b>2</b>.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].u32: border color, in 0xARGB format, for example, <b>0xFF1122FF</b>.
     * .value[1].f32: size of the internal mark, in vp.
     * .value[2].f32: stroke width of the internal mark, in vp. The default value is <b>2</b>.
     *
     */
    KEELS_NODE_CHECKBOX_MARK,

    /**
     * @brief Defines the shape of the check box.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: component shape. The parameter type is {@link Keels_ArkUI_CheckboxShape}.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: component shape. The parameter type is {@link Keels_ArkUI_CheckboxShape}.
     *
     */
    KEELS_NODE_CHECKBOX_SHAPE,

    /**
     * @brief Defines the ID of the <b><XComponent></b> component.
     * This attribute can be set and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .string: component ID.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .string: component ID.
     *
     */
    KEELS_NODE_XCOMPONENT_ID = KEELS_MAX_NODE_SCOPE_NUM * KEELS_ARKUI_NODE_XCOMPONENT,
    /**
     * @brief Defines the type of the <b><XComponent></b> component.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: type {@link KeelsComponentType}. The default value is <b>KEELSCOMPONENT_TYPE_SURFACE</b>.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: type {@link KeelsComponentType}.
     *
     */
    KEELS_NODE_XCOMPONENT_TYPE,
    /**
     * @brief Defines the width and height of the <b><XComponent></b> component.
     * This attribute can be set and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].u32: width, in px.
     * .value[1].u32: height, in px.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].u32: width, in px.
     * .value[1].u32: height, in px.
     *
     */
    KEELS_NODE_XCOMPONENT_SURFACE_SIZE,

    /**
     * @brief Defines whether to display the lunar calendar in the date picker.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: whether to display the lunar calendar in the date picker. The default value is <b>false</b>.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: whether to display the lunar calendar in the date picker.
     *
     */
    KEELS_NODE_DATE_PICKER_LUNAR = KEELS_MAX_NODE_SCOPE_NUM * KEELS_ARKUI_NODE_DATE_PICKER,
    /**
     * @brief Defines the start date of the date picker.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .string: date. The default value is <b>"1970-1-1"</b>.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .string: date.
     *
     */
    KEELS_NODE_DATE_PICKER_START,
    /**
     * @brief Defines the end date of the date picker.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .string: date. The default value is <b>"2100-12-31"</b>.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .string: date.
     *
     */
    KEELS_NODE_DATE_PICKER_END,
    /**
     * @brief Defines the selected date of the date picker.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .string: date. The default value is <b>"2024-01-22"</b>.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .string: date.
     *
     */
    KEELS_NODE_DATE_PICKER_SELECTED,
    /**
     * @brief Defines the font color, font size, and font weight for the top and bottom items in the date picker.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .string: array of five parameters of the string type, separated by semicolons (;).
     * Parameter 1: font color, in #ARGB format.
     * Parameter 2: font size, in fp. The value is a number.
     * Parameter 3: font weight. Available options are ("bold", "normal", "bolder", "lighter", "medium", "regular")..
     * Parameter 4: fonts, separated by commas (,).
     * Parameter 5: font style. Available options are ("normal", "italic").
     * Example: "#ff182431;14;normal;Arial,HarmonyOS Sans;normal".
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .string: array of five parameters of the string type, separated by semicolons (;).
     * Parameter 1: font color, in #ARGB format.
     * Parameter 2: font size, in fp. The value is a number.
     * Parameter 3: font weight. Available options are ("bold", "normal", "bolder", "lighter", "medium", "regular")..
     * Parameter 4: fonts, separated by commas (,).
     * Parameter 5: font style. Available options are ("normal", "italic").
     * Example: "#ff182431;14;normal;Arial,HarmonyOS Sans;normal".
     *
     */
    KEELS_NODE_DATE_PICKER_DISAPPEAR_TEXT_STYLE,
    /**
     * @brief Defines the font color, font size, and font weight of all items except the top, bottom, and selected
     * items in the date picker. This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .string: array of five parameters of the string type, separated by semicolons (;).
     * Parameter 1: font color, in #ARGB format.
     * Parameter 2: font size, in fp. The value is a number.
     * Parameter 3: font weight. Available options are ("bold", "normal", "bolder", "lighter", "medium", "regular")..
     * Parameter 4: fonts, separated by commas (,).
     * Parameter 5: font style. Available options are ("normal", "italic").
     * Example: "#ff182431;14;normal;Arial,HarmonyOS Sans;normal".
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .string: array of five parameters of the string type, separated by semicolons (;).
     * Parameter 1: font color, in #ARGB format.
     * Parameter 2: font size, in fp. The value is a number.
     * Parameter 3: font weight. Available options are ("bold", "normal", "bolder", "lighter", "medium", "regular")..
     * Parameter 4: fonts, separated by commas (,).
     * Parameter 5: font style. Available options are ("normal", "italic").
     * Example: "#ff182431;14;normal;Arial,HarmonyOS Sans;normal".
     *
     */
    KEELS_NODE_DATE_PICKER_TEXT_STYLE,
    /**
     * @brief Defines the font color, font size, and font weight of the selected item in the date picker.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .string: array of five parameters of the string type, separated by semicolons (;).
     * Parameter 1: font color, in #ARGB format.
     * Parameter 2: font size, in fp. The value is a number.
     * Parameter 3: font weight. Available options are ("bold", "normal", "bolder", "lighter", "medium", "regular")..
     * Parameter 4: fonts, separated by commas (,).
     * Parameter 5: font style. Available options are ("normal", "italic").
     * Example: "#ff182431;14;normal;Arial,HarmonyOS Sans;normal".
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .string: array of five parameters of the string type, separated by semicolons (;).
     * Parameter 1: font color, in #ARGB format.
     * Parameter 2: font size, in fp. The value is a number.
     * Parameter 3: font weight. Available options are ("bold", "normal", "bolder", "lighter", "medium", "regular")..
     * Parameter 4: fonts, separated by commas (,).
     * Parameter 5: font style. Available options are ("normal", "italic").
     * Example: "#ff182431;14;normal;Arial,HarmonyOS Sans;normal".
     *
     */
    KEELS_NODE_DATE_PICKER_SELECTED_TEXT_STYLE,
    /**
     * @brief Defines the time of the selected item. in the timer picker.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .string: time. The default value is the current system time.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .string: time.
     *
     */

    KEELS_NODE_TIME_PICKER_SELECTED = KEELS_MAX_NODE_SCOPE_NUM * KEELS_ARKUI_NODE_TIME_PICKER,
    /**
     * @brief Defines whether the display time is in 24-hour format.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: whether the display time is in 24-hour format. The default value is <b>false</b>.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: whether the display time is in 24-hour format.
     *
     */
    KEELS_NODE_TIME_PICKER_USE_MILITARY_TIME,
    /**
     * @brief Defines the font color, font size, and font weight for the top and bottom items in the time picker.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .string: array of five parameters of the string type, separated by semicolons (;).
     * Parameter 1: font color, in #ARGB format.
     * Parameter 2: font size, in fp. The value is a number.
     * Parameter 3: font weight. Available options are ("bold", "normal", "bolder", "lighter", "medium", "regular")..
     * Parameter 4: fonts, separated by commas (,).
     * Parameter 5: font style. Available options are ("normal", "italic").
     * Example: "#ff182431;14;normal;Arial,HarmonyOS Sans;normal".
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .string: array of five parameters of the string type, separated by semicolons (;).
     * Parameter 1: font color, in #ARGB format.
     * Parameter 2: font size, in fp. The value is a number.
     * Parameter 3: font weight. Available options are ("bold", "normal", "bolder", "lighter", "medium", "regular")..
     * Parameter 4: fonts, separated by commas (,).
     * Parameter 5: font style. Available options are ("normal", "italic").
     * Example: "#ff182431;14;normal;Arial,HarmonyOS Sans;normal".
     *
     */
    KEELS_NODE_TIME_PICKER_DISAPPEAR_TEXT_STYLE,
    /**
     * @brief Defines the font color, font size, and font weight of all items except the top, bottom, and selected items
     * in the time picker. This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .string: array of five parameters of the string type, separated by semicolons (;).
     * Parameter 1: font color, in #ARGB format.
     * Parameter 2: font size, in fp. The value is a number.
     * Parameter 3: font weight. Available options are ("bold", "normal", "bolder", "lighter", "medium", "regular")..
     * Parameter 4: fonts, separated by commas (,).
     * Parameter 5: font style. Available options are ("normal", "italic").
     * Example: "#ff182431;14;normal;Arial,HarmonyOS Sans;normal".
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .string: array of five parameters of the string type, separated by semicolons (;).
     * Parameter 1: font color, in #ARGB format.
     * Parameter 2: font size, in fp. The value is a number.
     * Parameter 3: font weight. Available options are ("bold", "normal", "bolder", "lighter", "medium", "regular")..
     * Parameter 4: fonts, separated by commas (,).
     * Parameter 5: font style. Available options are ("normal", "italic").
     * Example: "#ff182431;14;normal;Arial,HarmonyOS Sans;normal".
     *
     */
    KEELS_NODE_TIME_PICKER_TEXT_STYLE,
    /**
     * @brief Defines the font color, font size, and font weight of the selected item in the time picker.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .string: array of five parameters of the string type, separated by semicolons (;).
     * Parameter 1: font color, in #ARGB format.
     * Parameter 2: font size, in fp. The value is a number.
     * Parameter 3: font weight. Available options are ("bold", "normal", "bolder", "lighter", "medium", "regular")..
     * Parameter 4: fonts, separated by commas (,).
     * Parameter 5: font style. Available options are ("normal", "italic").
     * Example: "#ff182431;14;normal;Arial,HarmonyOS Sans;normal".
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .string: array of five parameters of the string type, separated by semicolons (;).
     * Parameter 1: font color, in #ARGB format.
     * Parameter 2: font size, in fp. The value is a number.
     * Parameter 3: font weight. Available options are ("bold", "normal", "bolder", "lighter", "medium", "regular")..
     * Parameter 4: fonts, separated by commas (,).
     * Parameter 5: font style. Available options are ("normal", "italic").
     * Example: "#ff182431;14;normal;Arial,HarmonyOS Sans;normal".
     *
     */
    KEELS_NODE_TIME_PICKER_SELECTED_TEXT_STYLE,

    /**
     * @brief Defines the data selection range of the text picker.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: type of the text picker {@link Keels_ArkUI_TextPickerRangeType}.
     * The default value is <b>KEELS_ARKUI_TEXTPICKER_RANGETYPE_SINGLE</b>.
     * ?.string: string input, whose format varies by picker type.
     * 1: single-column picker. The input format is a group of strings separated by semicolons (;).
     * 2: multi-column picker. Multiple pairs of plain text strings are supported. The pairs are separated by
     * semicolons (;), and strings within each pair are separated by commas (,).
     * ?.object: Object input, whose format varies by picker type.
     * 1: single-column picker with image support. The input structure is {@link Keels_ARKUI_TextPickerRangeContent}.
     * 2: multi-column interconnected picker. The input structure is {@link Keels_ARKUI_TextPickerCascadeRangeContent}.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: type of the text picker {@link Keels_ArkUI_TextPickerRangeType}.
     * ?.string: string output, whose format varies by picker type.
     * 1: single-column picker. The output format is a group of strings separated by semicolons (;).
     * 2: multi-column picker. Multiple pairs of plain text strings are supported. The pairs are separated by
     * semicolons (;), and strings within each pair are separated by commas (,).
     * ?.string: Object output, whose format varies by picker type.
     * 1: single-column picker with image support. The output structure is {@link Keels_ARKUI_TextPickerRangeContent}.
     * 2: multi-column interconnected picker. The output structure is {@link Keels_ARKUI_TextPickerCascadeRangeContent}.
     *
     */
    KEELS_NODE_TEXT_PICKER_OPTION_RANGE = KEELS_MAX_NODE_SCOPE_NUM * KEELS_ARKUI_NODE_TEXT_PICKER,
    /**
     * @brief Defines the index of the default selected item in the data selection range of the text picker.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].u32: index. If there are multiple index values, add them one by one.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].u32: index. If there are multiple index values, add them one by one.
     *
     */
    KEELS_NODE_TEXT_PICKER_OPTION_SELECTED,
    /**
     * @brief Defines the value of the default selected item in the text picker.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .string: value of the selected item. If there are multiple values, add them one by one and
     * separate them with semicolons (;).
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .string: value of the selected item. If there are multiple values, add them one by one and
     * separate them with semicolons (;).
     *
     */
    KEELS_NODE_TEXT_PICKER_OPTION_VALUE,
    /**
     * @brief Defines the font color, font size, and font weight for the top and bottom items in the text picker.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .string: array of five parameters of the string type, separated by semicolons (;).
     * Parameter 1: font color, in #ARGB format.
     * Parameter 2: font size, in fp. The value is a number.
     * Parameter 3: font weight. Available options are ("bold", "normal", "bolder", "lighter", "medium", "regular")..
     * Parameter 4: fonts, separated by commas (,).
     * Parameter 5: font style. Available options are ("normal", "italic").
     * Example: "#ff182431;14;normal;Arial,HarmonyOS Sans;normal".
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .string: array of five parameters of the string type, separated by semicolons (;).
     * Parameter 1: font color, in #ARGB format.
     * Parameter 2: font size, in fp. The value is a number.
     * Parameter 3: font weight. Available options are ("bold", "normal", "bolder", "lighter", "medium", "regular")..
     * Parameter 4: fonts, separated by commas (,).
     * Parameter 5: font style. Available options are ("normal", "italic").
     * Example: "#ff182431;14;normal;Arial,HarmonyOS Sans;normal".
     *
     */
    KEELS_NODE_TEXT_PICKER_DISAPPEAR_TEXT_STYLE,
    /**
     * @brief Defines the font color, font size, and font weight for all items except the top, bottom, and selected
     * items in the text picker. This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .string: array of five parameters of the string type, separated by semicolons (;).
     * Parameter 1: font color, in #ARGB format.
     * Parameter 2: font size, in fp. The value is a number.
     * Parameter 3: font weight. Available options are ("bold", "normal", "bolder", "lighter", "medium", "regular")..
     * Parameter 4: fonts, separated by commas (,).
     * Parameter 5: font style. Available options are ("normal", "italic").
     * Example: "#ff182431;14;normal;Arial,HarmonyOS Sans;normal".
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .string: array of five parameters of the string type, separated by semicolons (;).
     * Parameter 1: font color, in #ARGB format.
     * Parameter 2: font size, in fp. The value is a number.
     * Parameter 3: font weight. Available options are ("bold", "normal", "bolder", "lighter", "medium", "regular")..
     * Parameter 4: fonts, separated by commas (,).
     * Parameter 5: font style. Available options are ("normal", "italic").
     * Example: "#ff182431;14;normal;Arial,HarmonyOS Sans;normal".
     *
     */
    KEELS_NODE_TEXT_PICKER_TEXT_STYLE,
    /**
     * @brief Defines the font color, font size, and font weight for the selected item in the text picker.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .string: array of five parameters of the string type, separated by semicolons (;).
     * Parameter 1: font color, in #ARGB format.
     * Parameter 2: font size, in fp. The value is a number.
     * Parameter 3: font weight. Available options are ("bold", "normal", "bolder", "lighter", "medium", "regular")..
     * Parameter 4: fonts, separated by commas (,).
     * Parameter 5: font style. Available options are ("normal", "italic").
     * Example: "#ff182431;14;normal;Arial,HarmonyOS Sans;normal".
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .string: array of five parameters of the string type, separated by semicolons (;).
     * Parameter 1: font color, in #ARGB format.
     * Parameter 2: font size, in fp. The value is a number.
     * Parameter 3: font weight. Available options are ("bold", "normal", "bolder", "lighter", "medium", "regular")..
     * Parameter 4: fonts, separated by commas (,).
     * Parameter 5: font style. Available options are ("normal", "italic").
     * Example: "#ff182431;14;normal;Arial,HarmonyOS Sans;normal".
     *
     */
    KEELS_NODE_TEXT_PICKER_SELECTED_TEXT_STYLE,
    /**
     * @brief Defines the index of the default selected item in the data selection range of the text picker.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0...].i32: index of the default item in the data selection range.
     *
     */
    KEELS_NODE_TEXT_PICKER_SELECTED_INDEX,
    /**
     * @brief Defines whether to support scroll looping for the text picker.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: whether to support scroll looping. The value <b>true</b> means to support scroll looping, and
     * <b>false</b> means the opposite.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * value[0].i32: The value <b>1</b> means to support scroll looping, and <b>0</b> means the opposite.
     *
     */
    KEELS_NODE_TEXT_PICKER_CAN_LOOP,
    /**
     * @brief Defines the height of each item in the picker. This attribute can be set, reset, and obtained as required
     * through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: item height, in vp.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * value[0].f32: item height, in vp.
     *
     */
    KEELS_NODE_TEXT_PICKER_DEFAULT_PICKER_ITEM_HEIGHT,
    /**
     * @brief Defines the style of the background in the selected state of the calendar picker.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: style of the background in the selected state of the calendar picker.
     * The value range is [0, +∞). If the value is <b>0</b>, the background is a rectangle with square corners.
     If the value is in the 0–16 range, the background is a rectangle with rounded corners. If the value is equal to
     * or greater than 16, the background is a circle.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: style of the background in the selected state of the calendar picker. The value range is [0, +∞).
     * If the value is <b>0</b>, the background is a rectangle with square corners.
     If the value is in the 0–16 range, the background is a rectangle with rounded corners. If the value is equal to or
     * greater than 16, the background is a circle.
     *
     */
    KEELS_NODE_CALENDAR_PICKER_HINT_RADIUS = KEELS_MAX_NODE_SCOPE_NUM * KEELS_ARKUI_NODE_CALENDAR_PICKER,
    /**
     * @brief Defines the date of the selected item in the calendar picker.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].u32: year of the selected date.
     * .value[1].u32: month of the selected date.
     * .value[2].u32: day of the selected date.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].u32: year of the selected date.
     * .value[1].u32: month of the selected date.
     * .value[2].u32: day of the selected date.
     *
     */
    KEELS_NODE_CALENDAR_PICKER_SELECTED_DATE,
    /**
     * @brief Defines how the calendar picker is aligned with the entry component.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: alignment mode. The parameter type is {@link Keels_ArkUI_CalendarAlignment}.
     * .value[1]?.f32: offset of the picker relative to the entry component along the x-axis after alignment based on
     * the specified alignment mode.
     * .value[2]?.f32: offset of the picker relative to the entry component along the y-axis after alignment based on
     * the specified alignment mode.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: alignment mode. The parameter type is {@link Keels_ArkUI_CalendarAlignment}.
     * .value[1]?.f32: offset of the picker relative to the entry component along the x-axis after alignment based on
     * the specified alignment mode.
     * .value[2]?.f32: offset of the picker relative to the entry component along the y-axis after alignment based on
     * the specified alignment mode.
     *
     */
    KEELS_NODE_CALENDAR_PICKER_EDGE_ALIGNMENT,
    /**
     * @brief Defines the font color, font size, and font weight in the entry area of the calendar picker.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0]?.u32: font color of the entry area.
     * .value[1]?.f32: font size of the entry area, in fp.
     * .value[2]?.i32: font weight of the entry area. The parameter type is {@link ArkUI_FontWeight}.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].u32: font color of the entry area.
     * .value[1].f32: font size of the entry area, in fp.
     * .value[2].i32: font weight of the entry area. The parameter type is {@link ArkUI_FontWeight}.
     *
     */
    KEELS_NODE_CALENDAR_PICKER_TEXT_STYLE,
    /**
     * @brief Defines the color of the slider. This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].u32: color of the slider, in 0xARGB format, for example, <b>0xFF1122FF</b>.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].u32: color of the slider, in 0xARGB format, for example, <b>0xFF1122FF</b>.
     *
     */
    KEELS_NODE_SLIDER_BLOCK_COLOR = KEELS_MAX_NODE_SCOPE_NUM * KEELS_ARKUI_NODE_SLIDER,

    /**
     * @brief Defines the background color of the slider. This attribute can be set, reset, and obtained as required
     * through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].u32: background color, in 0xARGB format, for example, <b>0xFF1122FF</b>.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].u32: background color, in 0xARGB format, for example, <b>0xFF1122FF</b>.
     *
     */
    KEELS_NODE_SLIDER_TRACK_COLOR,

    /**
     * @brief Defines the color of the selected part of the slider track. This attribute can be set, reset, and obtained
     * as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].u32: color of the selected part of the slider track, in 0xARGB format, for example, <b>0xFF1122FF</b>.
     *   Format of the return value {@link Keels_ArkUI_AttributeItem}: .value[0].u32: color of the selected part of the
     * slider track, in 0xARGB format, for example, <b>0xFF1122FF</b>.
     *
     */
    KEELS_NODE_SLIDER_SELECTED_COLOR,

    /**
     * @brief Sets whether to display the stepping value. This attribute can be set, reset, and obtained as required
     * through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: whether to display the stepping value. The value <b>1</b> means to display the stepping value,
     * and <b>0</b> (default value) means the opposite.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: whether to display the stepping value. The value <b>1</b> means to display the stepping value,
     * and <b>0</b> (default value) means the opposite.
     *
     */
    KEELS_NODE_SLIDER_SHOW_STEPS,

    /**
     * @brief Defines the slider shape, which can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: shape. The parameter type is {@link Keels_ArkUI_SliderBlockStyle}.
     * .string?: depending on the shape. Optional.
     * KEELS_ARKUI_SLIDER_BLOCK_STYLE_IMAGE: image resource of the slider. Example: /pages/common/icon.png.
     * KEELS_ARKUI_SLIDER_BLOCK_STYLE_SHAPE: custom shape of the slider.
     * There are five types:
     * 1. Rectangle:
     * .value[1].i32: type of shape. The parameter type is {@link Keels_ArkUI_ShapeType}.
     * The value is <b>ARKUI_SHAPE_TYPE_RECTANGLE</b> for the rectangle shape.
     * .value[2].f32: width of the rectangle.
     * .value[3].f32: height of the rectangle.
     * .value[4].f32: width of the rounded corner of the rectangle.
     * .value[5].f32: height of the rounded corner of the rectangle.
     * 2. Circle:
     * .value[1].i32: type of shape. The parameter type is {@link Keels_ArkUI_ShapeType}.
     * The value is <b>ARKUI_SHAPE_TYPE_CIRCLE</b> for the circle shape.
     * .value[2].f32: width of the circle.
     * .value[3].f32: height of the circle.
     * 3.Ellipse:
     * .value[1].i32: type of shape. The parameter type is {@link Keels_ArkUI_ShapeType}.
     * The value is <b>ARKUI_SHAPE_TYPE_ELLIPSE</b> for the ellipse shape.
     * .value[2].f32: width of the ellipse.
     * .value[3].f32: height of the ellipse;
     * 4. Path:
     * .value[1].i32: type of shape. The parameter type is {@link Keels_ArkUI_ShapeType}.
     * The value is <b>ARKUI_SHAPE_TYPE_PATH</b> for the path shape.
     * .value[2].f32: width of the path.
     * .value[3].f32: height of the path.
     * .string: command for drawing the path.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: shape. The parameter type is {@link Keels_ArkUI_SliderBlockStyle}.
     * .string?: depending on the shape. Optional.
     * KEELS_ARKUI_SLIDER_BLOCK_STYLE_IMAGE: image resource of the slider. Example: /pages/common/icon.png.
     * KEELS_ARKUI_SLIDER_BLOCK_STYLE_SHAPE: custom shape of the slider.
     * There are five types:
     * 1. Rectangle:
     * .value[1].i32: type of shape. The parameter type is {@link Keels_ArkUI_ShapeType}.
     * The value is <b>ARKUI_SHAPE_TYPE_RECTANGLE</b> for the rectangle shape.
     * .value[2].f32: width of the rectangle.
     * .value[3].f32: height of the rectangle.
     * .value[4].f32: width of the rounded corner of the rectangle.
     * .value[5].f32: height of the rounded corner of the rectangle.
     * 2. Circle:
     * .value[1].i32: type of shape. The parameter type is {@link Keels_ArkUI_ShapeType}.
     * The value is <b>ARKUI_SHAPE_TYPE_CIRCLE</b> for the circle shape.
     * .value[2].f32: width of the circle.
     * .value[3].f32: height of the circle.
     * 3.Ellipse:
     * .value[1].i32: type of shape. The parameter type is {@link Keels_ArkUI_ShapeType}.
     * The value is <b>ARKUI_SHAPE_TYPE_ELLIPSE</b> for the ellipse shape.
     * .value[2].f32: width of the ellipse.
     * .value[3].f32: height of the ellipse;
     * 4. Path:
     * .value[1].i32: type of shape. The parameter type is {@link Keels_ArkUI_ShapeType}.
     * The value is <b>ARKUI_SHAPE_TYPE_PATH</b> for the path shape.
     * .value[2].f32: width of the path.
     * .value[3].f32: height of the path.
     * .string: command for drawing the path.
     *
     */
    KEELS_NODE_SLIDER_BLOCK_STYLE,

    /**
     * @brief Defines the current value of the slider. This attribute can be set, reset, and obtained as required
     * through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: current value.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: current value.
     *
     */
    KEELS_NODE_SLIDER_VALUE,

    /**
     * @brief Defines the minimum value of the slider. This attribute can be set, reset, and obtained as required
     * through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: minimum value.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: minimum value.
     *
     */
    KEELS_NODE_SLIDER_MIN_VALUE,

    /**
     * @brief Defines the maximum value of the slider. This attribute can be set, reset, and obtained as required
     * through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: maximum value.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: maximum value.
     *
     */
    KEELS_NODE_SLIDER_MAX_VALUE,

    /**
     * @brief Defines the step of the slider. This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: step. The value range is [0.01, 100].
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: step. The value range is [0.01, 100].
     *
     */
    KEELS_NODE_SLIDER_STEP,

    /**
     * @brief Defines whether the slider moves horizontally or vertically. This attribute can be set, reset, and
     * obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: whether the slider moves horizontally or vertically.
     * The parameter type is {@link Keels_ArkUI_SliderDirection}.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: whether the slider moves horizontally or vertically.
     *
     */
    KEELS_NODE_SLIDER_DIRECTION,

    /**
     * @brief Defines whether the slider values are reversed. This attribute can be set, reset, and obtained as required
     * through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: whether the slider values are reversed. The value <b>1</b> means that the slider values are
     * reversed, and <b>0</b> means the opposite.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: whether the slider values are reversed. The value <b>1</b> means that the slider values are
     * reversed, and <b>0</b> means the opposite.
     *
     */
    KEELS_NODE_SLIDER_REVERSE,

    /**
     * @brief Defines the style of the slider thumb and track. This attribute can be set, reset, and obtained
     * as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: style of the slider thumb and track. The parameter type is {@link Keels_ArkUI_SliderStyle}.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: style of the slider thumb and track. The parameter type is {@link Keels_ArkUI_SliderStyle}.
     *
     */
    KEELS_NODE_SLIDER_STYLE,

    /**
     * @brief Sets the track thickness of the slider.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: track thickness of the slider, in vp. The default value is 4.0 vp when
     * <b>KEELS_NODE_SLIDER_STYLE</b> is set to <b>KEELS_ARKUI_SLIDER_STYLE_OUT_SET</b> and 20.0 vp when
     * <b>KEELS_NODE_SLIDER_STYLE</b> is set to <b>KEELS_ARKUI_SLIDER_STYLE_IN_SET</b>.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: track thickness of the slider, in vp.
     *
     */
    KEELS_NODE_SLIDER_TRACK_THICKNESS,

    /**
     * @brief Sets whether the radio button is selected.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: whether the radio button is selected. The default value is <b>false</b>.
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: whether the radio button is selected.
     *
     */
    KEELS_NODE_RADIO_CHECKED = KEELS_MAX_NODE_SCOPE_NUM * KEELS_ARKUI_NODE_RADIO,
    /**
     * @brief Sets the style of the radio button in selected or deselected state.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0]?.u32: color of the background when the radio button is selected, in 0xARGB format.
     * The default value is <b>0xFF007DFF</b>.
     * .value[1]?.u32: color of the border when the radio button is deselected, in 0xARGB format.
     * The default value is <b>0xFF182431</b>.
     * .value[2]?.u32: color of the indicator when the radio button is selected, in 0xARGB format.
     * The default value is <b>0xFFFFFFFF</b>.
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].u32: color of the background when the radio button is selected, in 0xARGB format.
     * The default value is <b>0xFF007DFF</b>.
     * .value[1].u32: color of the border when the radio button is deselected, in 0xARGB format.
     * The default value is <b>0xFF182431</b>.
     * .value[2].u32: color of the indicator when the radio button is selected, in 0xARGB format.
     * The default value is <b>0xFFFFFFFF</b>.
     *
     */
    KEELS_NODE_RADIO_STYLE,
    /**
     * @brief Sets the current value of the radio button.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .string: value of the radio button.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .string: value of the radio button.
     *
     */
    KEELS_NODE_RADIO_VALUE,
    /**
     * @brief Sets the name of the group to which the radio button belongs. Only one radio button in a given group can
     * be selected at a time. This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .string: name of the group to which the radio button belongs.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .string: name of the group to which the radio button belongs.
     *
     */
    KEELS_NODE_RADIO_GROUP,

    /**
     * @brief Defines the alignment mode of the child components in the container. This attribute can be set, reset,
     * and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: alignment mode. The data type is {@link Keels_ArkUI_Alignment}.
     * The default value is <b>KEELS_ARKUI_ALIGNMENT_CENTER</b>.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: alignment mode. The data type is {@link Keels_ArkUI_Alignment}.
     *
     */
    KEELS_NODE_STACK_ALIGN_CONTENT = KEELS_MAX_NODE_SCOPE_NUM * KEELS_ARKUI_NODE_STACK,

    /**
     * @brief Defines the scrollbar status. This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: scrollbar status. The parameter type is {@link Keels_ArkUI_ScrollBarDisplayMode}. The default
     * value is <b>KEELS_ARKUI_SCROLL_BAR_DISPLAY_MODE_AUTO</b>.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: scrollbar status. The parameter type is {@link Keels_ArkUI_ScrollBarDisplayMode}.
     *
     */
    KEELS_NODE_SCROLL_BAR_DISPLAY_MODE = KEELS_MAX_NODE_SCOPE_NUM * KEELS_ARKUI_NODE_SCROLL,
    /**
     * @brief Defines the width of the scrollbar. This attribute can be set, reset, and obtained as required
     * through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: width of the scrollbar, in vp. The default value is <b>4</b>.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: width of the scrollbar, in vp.
     *
     */
    KEELS_NODE_SCROLL_BAR_WIDTH,
    /**
     * @brief Defines the color of the scrollbar. This attribute can be set, reset, and obtained as required
     * through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .data[0].u32: color of the scrollbar, in 0xARGB format.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .data[0].u32: color of the scrollbar, in 0xARGB format.
     *
     */
    KEELS_NODE_SCROLL_BAR_COLOR,
    /**
     * @brief Defines the scroll direction. This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: scroll direction. The parameter type is {@link Keels_ArkUI_ScrollDirection}.
     * The default value is <b>KEELS_ARKUI_SCROLL_DIRECTION_VERTICAL</b>.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: scroll direction. The parameter type is {@link Keels_ArkUI_ScrollDirection}.
     *
     */
    KEELS_NODE_SCROLL_SCROLL_DIRECTION,
    /**
     * @brief Defines the effect used at the edges of the component when the boundary of the scrollable content is
     * reached. This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: effect used at the edges of the component when the boundary of the scrollable content is reached.
     * The parameter type is {@link Keels_ArkUI_EdgeEffect}. The default value is <b>KEELS_ARKUI_EDGE_EFFECT_NONE</b>.
     * .value[1]?.i32: whether to enable the scroll effect when the component content size is smaller than the
     * component itself. Optional. The value <b>1</b> means to enable the scroll effect, and <b>0</b> means the
     * opposite. The default value is <b>1</b>.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: effect used at the edges of the component when the boundary of the scrollable content is reached.
     * The parameter type is {@link Keels_ArkUI_EdgeEffect}.
     * .value[1].i32: whether to enable the scroll effect when the component content size is smaller than the component
     * itself. Optional. The value <b>1</b> means to enable the scroll effect, and <b>0</b> means the opposite.
     *
     */
    KEELS_NODE_SCROLL_EDGE_EFFECT,
    /**
     * @brief Defines whether to support scroll gestures. When this attribute is set to <b>false</b>, scrolling by
     * finger or mouse is not supported, but the scroll controller API is not affected.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: whether to support scroll gestures. The default value is <b>true</b>.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: whether to support scroll gestures.
     *
     */
    KEELS_NODE_SCROLL_ENABLE_SCROLL_INTERACTION,
    /**
     * @brief Defines the friction coefficient. It applies only to gestures in the scrolling area, and it affects only
     * indirectly the scroll chaining during the inertial scrolling process.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: friction coefficient. The default value is <b>0.6</b> for non-wearable devices and <b>0.9</b>
     * for wearable devices.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: friction coefficient.
     *
     */
    KEELS_NODE_SCROLL_FRICTION,
    /**
     * @brief Defines the scroll snapping mode. This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: alignment mode for the scroll snap position. The parameter type is {@link
     * Keels_ArkUI_ScrollSnapAlign}. The default value is <b>KEELS_ARKUI_SCROLL_SNAP_ALIGN_NONE</b>. .value[1].i32:
     * whether to enable the snap to start feature. When scroll snapping is defined for the <b><Scroll></b> component,
     * setting this attribute to <b>false</b> enables the component to scroll between the start edge and the first snap
     * point. The default value is <b>true</b>. It is valid only when there are multiple snap points. .value[2].i32:
     * Whether to enable the snap to end feature. When scroll snapping is defined for the <b><Scroll></b> component,
     * setting this attribute to <b>false</b> enables the component to scroll between the end edge and the last snap
     * point. The default value is <b>true</b>. It is valid only when there are multiple snap points. .value[3...].f32:
     * snap points for the <b><Scroll></b> component. Each snap point defines the offset from an edge to which the
     * <b><Scroll></b> component can scroll.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: alignment mode for the scroll snap position. The parameter type is {@link
     * Keels_ArkUI_ScrollSnapAlign}. .value[1].i32: whether to enable the snap to start feature. When scroll snapping is
     * defined for the <b><Scroll></b> component, setting this attribute to <b>false</b> enables the component to scroll
     * between the start edge and the first snap point. .value[2].i32: Whether to enable the snap to end feature. When
     * scroll snapping is defined for the <b><Scroll></b> component, setting this attribute to <b>false</b> enables the
     * component to scroll between the end edge and the last snap point. .value[3...].f32: snap points for the
     * <b><Scroll></b> component. Each snap point defines the offset from an edge to which the <b><Scroll></b> component
     * can scroll.
     *
     */
    KEELS_NODE_SCROLL_SNAP,

    /**
     * @brief Defines the nested scrolling options. This attribute can be set, reset, and obtained as required
     * through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: nested scrolling option when the component scrolls forward.
     * The parameter type is {@link Keels_ArkUI_ScrollNestedMode}.
     * .value[1].i32: nested scrolling option when the component scrolls backward.
     * The parameter type is {@link Keels_ArkUI_ScrollNestedMode}.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: nested scrolling option when the component scrolls forward.
     * The parameter type is {@link Keels_ArkUI_ScrollNestedMode}.
     * .value[1].i32: nested scrolling option when the component scrolls backward.
     * The parameter type is {@link Keels_ArkUI_ScrollNestedMode}.
     *
     */
    KEELS_NODE_SCROLL_NESTED_SCROLL,
    /**
     * @brief Defines the specified position to scroll to. This attribute can be set, reset, and obtained as required
     * through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: horizontal scrolling offset, in vp.
     * .value[1].f32: vertical scrolling offset, in vp.
     * .value[2]?.i32: scrolling duration, in milliseconds. Optional.
     * .value[3]?.i32: scrolling curve. Optional. The parameter type is {@link Keels_ArkUI_AnimationCurve}.
     * The default value is <b>KEELS_ARKUI_CURVE_EASE</b>.
     * .value[4]?.i32: whether to enable the default spring animation. Optional. The default value <b>0</b> means not
     * to enable the default spring animation.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: horizontal scrolling offset, in vp.
     * .value[1].f32: vertical scrolling offset, in vp.
     *
     */
    KEELS_NODE_SCROLL_OFFSET,

    /**
     * @brief Defines the edge position to scroll to. This attribute can be set and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: edge position to scroll to. The parameter type is {@link Keels_ArkUI_ScrollEdge}.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: whether the container at the edge position. The value <b>-1</b> means that the container is not
     * at the edge position. If the container is at the edge position, the parameter type is {@link
     * Keels_ArkUI_ScrollEdge}.
     *
     */
    KEELS_NODE_SCROLL_EDGE,

    /**
     * @brief Defines whether to enable the swipe-to-turn-pages feature. This attribute can be set, reset, and obtained
     * as required through APIs.
     *
     * If both <b>enablePaging</b> and <b>scrollSnap</b> are set, <b>scrollSnap</b> takes effect, but
     * <b>enablePaging</b> does not.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: whether to enable the swipe-to-turn-pages feature. The default value is <b>false</b>.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: whether to enable the swipe-to-turn-pages feature.
     *
     */
    KEELS_NODE_SCROLL_ENABLE_PAGING,

    /**
     * @brief Scroll to the next or previous page.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32 Indicates whether to scroll to next page. Value 1 indicates scroll to next page and value 0
     * indicates scroll to previous page.
     * .value[1]?.i32 Indicates whether to enable animation. Value 1 indicates enable and 0 indicates disable.
     *
     */
    KEELS_NODE_SCROLL_PAGE,

    /**
     * @brief Scroll a specified distance.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32：Horizontal scrolling distance in vp;
     * .value[1].f32: Vertical scrolling distance in vp;
     *
     */
    KEELS_NODE_SCROLL_BY,

    /**
     * @brief Defines the direction in which the list items are arranged. This attribute can be set, reset, and
     * obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: direction in which the list items are arranged. The parameter type is {@link Keels_ArkUI_Axis}.
     * The default value is <b>KEELS_ARKUI_AXIS_VERTICAL</b>.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: direction in which the list items are arranged. The parameter type is {@link Keels_ArkUI_Axis}.
     *
     */
    KEELS_NODE_LIST_DIRECTION = KEELS_MAX_NODE_SCOPE_NUM * KEELS_ARKUI_NODE_LIST,
    /**
     * @brief Defines whether to pin the header to the top or the footer to the bottom in the <b><ListItemGroup></b>
     * component. This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: whether to pin the header to the top or the footer to the bottom in the <b><ListItemGroup></b>
     * component. It is used together with the <b><ListItemGroup></b> component. The parameter type is
     * {@link Keels_ArkUI_StickyStyle}. The default value is <b>KEELS_ARKUI_STICKY_STYLE_NONE</b>.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: whether to pin the header to the top or the footer to the bottom in the <b><ListItemGroup></b>
     * component. It is used together with the <b><ListItemGroup></b> component. The parameter type is
     * {@link Keels_ArkUI_StickyStyle}.
     *
     */
    KEELS_NODE_LIST_STICKY,
    /**
     * @brief Defines the spacing between list items. This attribute can be set, reset, and obtained as required
     * through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: spacing between list items along the main axis. The default value is <b>0</b>.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: spacing between list items along the main axis.
     *
     */
    KEELS_NODE_LIST_SPACE,

    /**
     * @brief Defines the list adapter. The attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .object: {@link Keels_ArkUI_NodeAdapter} object as the adapter.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .object: {@link Keels_ArkUI_NodeAdapter} object.
     */
    KEELS_NODE_LIST_NODE_ADAPTER,

    /**
     * @brief Sets the number of cached items in the list adapter.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: number of cached items in the list adapter.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: number of cached items in the list adapter.
     */
    KEELS_NODE_LIST_CACHED_COUNT,

    /**
     * @brief Scroll to the specified index.
     *
     * When activating the smooth animation, all items passed through will be loaded and layout calculated, which can
     * lead to performance issues when loading a large number of items.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32：The index value of the target element to be slid to in the current container.
     * .value[1]?.i32：Set whether there is an action when sliding to the index value of a list item in the list, where
     * 1 indicates an action and 0 indicates no action. Default value: 0。
     * .value[2]?.i32：Specify the alignment of the sliding element with the current container,The parameter type is
     * {@link Keels_ArkUI_ScrollAlignment}, default value is KEELS_ARKUI_SCROLL_ALIGNMENT_START.
     *
     */
    KEELS_NODE_LIST_SCROLL_TO_INDEX,

    /**
     * @brief 设置List交叉轴方向宽度大于ListItem交叉轴宽度 * lanes时，
     * ListItem在List交叉轴方向的布局方式，支持属性设置，属性重置和属性获取接口。
     *
     * 属性设置方法参数{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0].i32：交叉轴方向的布局方式。参数类型{@link Keels_ArkUI_ListItemAlignment}
     *
     * 属性获取方法返回值{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0].i32：交叉轴方向的布局方式。参数类型{@link Keels_ArkUI_ListItemAlignment}
     */
    KEELS_NODE_LIST_ALIGN_LIST_ITEM,

    /**
     * @brief Set the default spindle size for the List subcomponent.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .object: The parameter format is {@ ArkUI-ListChildrenMainSize}
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .object: The parameter format is {@ ArkUI-ListChildrenMainSize}
     */
    KEELS_NODE_LIST_CHILDREN_MAIN_SIZE = 1003007,
    /**
     * @brief 设置当前List初次加载时视口起始位置显示的item的索引值，支持属性设置，属性重置和属性获取接口。
     *
     * 属性设置方法参数{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0].i32: 当前List初次加载时视口起始位置显示的item的索引值。
     *
     * 属性获取方法返回值{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0].i32: 当前List初次加载时视口起始位置显示的item的索引值，默认值：0。
     */
    KEELS_NODE_LIST_INITIAL_INDEX = 1003008,
    /**
     * @brief sets the ListItem splitter style. By default, there is no splitter.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Attribute setting method parameter {@link Keels_ArkUI_AttributeItem} Format:
     *.value[0].u32: divider color, type 0xargb;
     *.value[1].f32: dividing line width;
     *.value[2].f32: the distance between the divider and the beginning of the side of the list, unit vp;
     *.value[3].f32: the distance between the divider and the end of the side of the list (unit: vp).
     *
     * Attribute fetch method return value {@link Keels_ArkUI_AttributeItem} format:
     *.value[0].u32: divider color, type 0xargb;
     *.value[1].f32: dividing line width;
     *.value[2].f32: the distance between the divider and the beginning of the side of the list, unit vp;
     *.value[3].f32: the distance between the divider and the end of the side of the list (unit: vp).
     *
     */
    KEELS_NODE_LIST_DIVIDER = 1003009,

    /**
     * @brief Defines whether to enable loop playback for the swiper. This attribute can be set, reset, and obtained
     * as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: whether to enable loop playback. The value <b>1</b> means to enable loop playback, and <b>0</b>
     * means the opposite. The default value is <b>1/b>.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: whether to enable loop playback. The value <b>1</b> means to enable loop playback, and <b>0</b>
     * means the opposite. The default value is <b>1</b>.
     *
     */
    KEELS_NODE_SWIPER_LOOP = KEELS_MAX_NODE_SCOPE_NUM * KEELS_ARKUI_NODE_SWIPER,
    /**
     * @brief Defines whether to enable automatic playback for child component switching in the swiper.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: whether to enable automatic playback for child component switching. The value <b>1</b>
     * means to enable automatic playback, and <b>0</b> means the opposite. The default value is <b>0</b>.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: whether to enable automatic playback for child component switching. The value <b>1</b> means
     * to enable automatic playback, and <b>0</b> means the opposite. The default value is <b>0</b>.
     *
     */
    KEELS_NODE_SWIPER_AUTO_PLAY,
    /**
     * @brief Defines whether to enable the navigation point indicator for the swiper. This attribute can be set,
     * reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: whether to enable the navigation point indicator. The value <b>1</b> means to enable the
     * navigation point indicator, and <b>0</b> means the opposite. The default value is <b>1</b>.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: whether to enable the navigation point indicator. The value <b>1</b> means to enable the
     * navigation point indicator, and <b>0</b> means the opposite. The default value is <b>1</b>.
     *
     */
    KEELS_NODE_SWIPER_SHOW_INDICATOR,
    /**
     * @brief Defines the interval for automatic playback. This attribute can be set, reset, and obtained as required
     * through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: interval for automatic playback, in milliseconds.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: interval for automatic playback, in milliseconds.
     *
     */
    KEELS_NODE_SWIPER_INTERVAL,
    /**
     * @brief Defines whether vertical swiping is used for the swiper. This attribute can be set, reset, and obtained
     * as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: whether vertical swiping is used. The value <b>1</b> means that vertical swiping is used, and
     * <b>0</b> means the opposite. The default value is <b>0</b>.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: whether vertical swiping is used. The value <b>1</b> means that vertical swiping is used, and
     * <b>0</b> means the opposite. The default value is <b>0</b>.
     *
     */
    KEELS_NODE_SWIPER_VERTICAL,

    /**
     * @brief Defines the duration of the animation for switching child components. This attribute can be set, reset,
     * and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: duration of the animation for switching child components, in milliseconds. The default value is
     * <b>400</b>.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: duration of the animation for switching child components, in milliseconds. The default value is
     * <b>400</b>.
     *
     */
    KEELS_NODE_SWIPER_DURATION,

    /**
     * @brief Defines the animation curve for the swiper. This attribute can be set, reset, and obtained as required
     * through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: animation curve. The parameter type is {@link Keels_ArkUI_AnimationCurve}.
     * The default value is <b>KEELS_ARKUI_CURVE_LINEAR</b>.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: animation curve. The parameter type is {@link Keels_ArkUI_AnimationCurve}.
     * The default value is <b>KEELS_ARKUI_CURVE_LINEAR</b>.
     *
     */
    KEELS_NODE_SWIPER_CURVE,

    /**
     * @brief Defines the spacing between child components in the swiper.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: spacing between child components.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: spacing between child components.
     *
     */
    KEELS_NODE_SWIPER_ITEM_SPACE,

    /**
     * @brief Defines the index of the child component currently displayed in the swiper.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: index value of the child component.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: index value of the child component.
     *
     */
    KEELS_NODE_SWIPER_INDEX,

    /**
     * @brief Defines the number of elements to display per page.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: index value of the child component.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: index value of the child component.
     *
     */
    KEELS_NODE_SWIPER_DISPLAY_COUNT,

    /**
     * @brief Defines whether to disable the swipe feature.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: whether to disable the swipe feature. The value <b>1</b> means to disable
     * the swipe feature, and <b>0</b> means the opposite. The default value is <b>0</b>.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: whether to disable the swipe feature. The value <b>1</b> means to disable the swipe
     * feature, and <b>0</b> means the opposite. The default value is <b>0</b>.
     *
     */
    KEELS_NODE_SWIPER_DISABLE_SWIPE,

    /**
     * @brief Defines whether to show the arrow when the mouse pointer hovers over the navigation point indicator.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: whether to show the arrow when the mouse pointer hovers over the navigation point indicator.
     * The parameter type is {@link Keels_ArkUI_SwiperArrow}.
     * The default value is <b>KEELS_ARKUI_SWIPER_ARROW_HIDE</b>.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: whether to show the arrow when the mouse pointer hovers over the navigation point indicator.
     * The parameter type is {@link Keels_ArkUI_SwiperArrow}.
     * The default value is <b>KEELS_ARKUI_SWIPER_ARROW_HIDE</b>.
     *
     */
    KEELS_NODE_SWIPER_SHOW_DISPLAY_ARROW,

    /**
     * @brief Defines the effect used at the edges of the swiper when the boundary of the scrollable content is reached.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: effect used at the edges of the swiper when the boundary of the scrollable content is reached.
     * The parameter type is {@link Keels_ArkUI_EdgeEffect}.
     * The default value is <b>KEELS_ARKUI_EDGE_EFFECT_SPRING</b>.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: effect used at the edges of the swiper when the boundary of the scrollable content is reached.
     * The parameter type is {@link Keels_ArkUI_EdgeEffect}.
     *
     */
    KEELS_NODE_SWIPER_EDGE_EFFECT_MODE,

    /**
     * @brief Defines the swiper adapter. The attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .object: {@link Keels_ArkUI_NodeAdapter} object as the adapter.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .object: {@link Keels_ArkUI_NodeAdapter} object.
     */
    KEELS_NODE_SWIPER_NODE_ADAPTER,

    /**
     * @brief Sets the number of cached items in the swiper adapter.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: number of cached items in the swiper adapter.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: number of cached items in the swiper adapter.
     */
    KEELS_NODE_SWIPER_CACHED_COUNT,

    /**
     * @brief Defines the front margin of the wiper.
     * The attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: the front margin. The unit is vp. The default value is <b>0.0</b>
     * .value[1]?.i32: whether to ignore blanks, the default value is 0.
     * The value <b>1</b> means to ignore blank areas, and <b>0</b> means the opposite.
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: the front margin, the unit is vp.
     * .value[1].i32: whether to ignore blank areas. The value <b>1</b> means to ignore blank areas, and <b>0</b> means
     * the opposite.
     */
    KEELS_NODE_SWIPER_PREV_MARGIN,

    /**
     * @brief Defines the back margin of the wiper.
     * The attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: the back margin. The unit is vp. The default value is <b>0.0</b>
     * .value[1]?.i32: whether to ignore blanks, the default value is 0.
     * The value <b>1</b> means to ignore blank areas, and <b>0</b> means the opposite.
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: the back margin, the unit is vp.
     * .value[1].i32: whether to ignore blank areas. The value <b>1</b> means to ignore blank areas, and <b>0</b> means
     * the opposite.
     */
    KEELS_NODE_SWIPER_NEXT_MARGIN,

    /**
     * @brief Sets the navigation point indicator of the dot style for the swiper.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: navigation point indicator type. The parameter type is {@link Keels_ArkUI_SwiperIndicatorType}.
     * .object: navigation point indicator. The parameter type is {@link Keels_ArkUI_SwiperIndicator}.
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: navigation point indicator type. The parameter type is {@link Keels_ArkUI_SwiperIndicatorType}.
     * .object: navigation point indicator. The parameter type is {@link Keels_ArkUI_SwiperIndicator}.
     *
     */
    KEELS_NODE_SWIPER_INDICATOR,

    /**
     * @brief Set the nested scrolling mode for the Swiper component and parent component.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32：Nested scrolling patterns for Swiper components and parent components. The parameter type is
     * {@link Keels_ArkUI_SwiperNestedScrollMode}
     * The default value is <b>KEELS_ARKUI_SWIPER_NESTED_SRCOLL_SELF_ONLY<b>
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32：Nested scrolling patterns for Swiper components and parent components. The parameter type is
     * {@link Keels_ArkUI_SwiperNestedScrollMode}
     */
    KEELS_NODE_SWIPER_NESTED_SCROLL,

    /**
     * @brief Set the switcher component to flip to the specified page.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32：Specify the index value of the page in Swiper.
     * .value[1]?.i32：Set whether there is an animation effect when flipping to the specified page. 1 indicates active
     * effect, 0 indicates no active effect, default value is 0。
     */
    KEELS_NODE_SWIPER_SWIPE_TO_INDEX,

    /**
     * @brief Set to disable component navigation point interactions.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: Set to disable component navigation point interaction, set to true to indicate the navigation
     * point is interactive, default value is true.  The return value of the attribute acquisition method {@link
     * Keels_ArkUI_AttributeItem} format:  .value[0].i32: Set to disable component navigation point interactions.
     */
    KEELS_NODE_SWIPER_INDICATOR_INTERACTIVE,

    /**
     * @brief: Set the delineation component of the ListItem, supporting property settings, property resets, and
     * property acquisition interfaces.
     *
     * Attribute setting method parameter {@link Keels_ArkUI_AttributeItem} format:
     * .object: Construct using the {@link ArkUI_ListitemSwipeActionOption} object.
     *
     * The return value of the attribute acquisition method {@link Keels_ArkUI_AttributeItem} format:
     * .object: Construct using the {@link ArkUI_ListitemSwipeActionOption} object.
     *
     */
    KEELS_NODE_LIST_ITEM_SWIPE_ACTION = KEELS_MAX_NODE_SCOPE_NUM * KEELS_ARKUI_NODE_LIST_ITEM,

    /**
     * @brief Defines the header of the list item group.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .object: {@link Keels_ArkUI_NodeHandle} object to be used as the header of the list item group.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .object: {@link Keels_ArkUI_NodeHandle} object to be used as the header of the list item group.
     *
     */
    KEELS_NODE_LIST_ITEM_GROUP_SET_HEADER = KEELS_MAX_NODE_SCOPE_NUM * KEELS_ARKUI_NODE_LIST_ITEM_GROUP,
    /**
     * @brief Defines the footer of the list item group. This attribute can be set, reset, and obtained as
     * required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .object: {@link Keels_ArkUI_NodeHandle} object to be used as the footer of the list item group.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .object: {@link Keels_ArkUI_NodeHandle} object to be used as the footer of the list item group.
     *
     */
    KEELS_NODE_LIST_ITEM_GROUP_SET_FOOTER,
    /**
     * @brief Defines the style of the divider for the list items. This attribute can be set, reset, and obtained
     * as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].u32: color of the divider, in 0xARGB format.
     * .value[1].f32: stroke width of the divider, in vp.
     * .value[2].f32: distance between the divider and the start of the list, in vp.
     * .value[3].f32: distance between the divider and the end of the list, in vp.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].u32: color of the divider, in 0xARGB format.
     * .value[1].f32: stroke width of the divider, in vp.
     * .value[2].f32: distance between the divider and the start of the list, in vp.
     * .value[3].f32: distance between the divider and the end of the list, in vp.
     *
     */
    KEELS_NODE_LIST_ITEM_GROUP_SET_DIVIDER,

    /**
     * @brief Set the default spindle size for the ListItem Group subcomponent.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .object: The parameter format is {@ ArkUI-ListChildrenMainSize}
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .object: The parameter format is {@ ArkUI-ListChildrenMainSize}
     */
    KEELS_NODE_LIST_ITEM_GROUP_CHILDREN_MAIN_SIZE = 1005003,

    /**
     * @brief Defines the horizontal alignment mode of child components in the column.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: horizontal alignment mode of child components.
     * The parameter type is {@link Keels_ArkUI_HorizontalAlignment}.
     * Default value: <b>ARKUI_HORIZONTAL_ALIGNMENT_CENTER</b>.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: horizontal alignment mode of child components.
     * The parameter type is {@link Keels_ArkUI_HorizontalAlignment}.
     *
     */
    KEELS_NODE_COLUMN_ALIGN_ITEMS = KEELS_MAX_NODE_SCOPE_NUM * KEELS_ARKUI_NODE_COLUMN,
    /**
     * @brief Defines the vertical alignment mode of child components in the column.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: vertical alignment mode of child components. The parameter type is {@link
     * Keels_ArkUI_FlexAlignment}. Default value: <b>ARKUI_FLEX_ALIGNMENT_START</b>.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: vertical alignment mode of child components. The parameter type is {@link
     * Keels_ArkUI_FlexAlignment}.
     *
     */
    KEELS_NODE_COLUMN_JUSTIFY_CONTENT,

    /**
     * @brief Defines the vertical alignment mode of child components in the row.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: vertical alignment mode of child components.
     * The parameter type is {@link Keels_ArkUI_VerticalAlignment}.
     * Default value: <b>ARKUI_VERTICAL_ALIGNMENT_CENTER</b>.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: vertical alignment mode of child components.
     * The parameter type is {@link Keels_ArkUI_VerticalAlignment}.
     *
     */
    KEELS_NODE_ROW_ALIGN_ITEMS = KEELS_MAX_NODE_SCOPE_NUM * KEELS_ARKUI_NODE_ROW,
    /**
     * @brief Defines the horizontal alignment mode of child components in the row.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: horizontal alignment mode of child components.
     * The parameter type is {@link Keels_ArkUI_FlexAlignment}.
     * Default value: <b>ARKUI_FLEX_ALIGNMENT_START</b>.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: horizontal alignment mode of child components.
     * The parameter type is {@link Keels_ArkUI_FlexAlignment}.
     *
     */
    KEELS_NODE_ROW_JUSTIFY_CONTENT,

    /**
     * @brief Defines the flex attribute. This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0]?.i32: direction in which flex items are arranged. The parameter type is {@link
     * Keels_ArkUI_FlexDirection}. The default value is <b>ARKUI_FLEX_DIRECTION_ROW</b>. .value[1]?.i32: how the flex
     * items are wrapped. The parameter type is {@link Keels_ArkUI_FlexWrap}. The default value is
     * <b>ARKUI_FLEX_WRAP_NO_WRAP</b>. .value[2]?.i32: alignment mode along the main axis. The parameter type is {@link
     * Keels_ArkUI_FlexAlignment}. The default value is <b>ARKUI_FLEX_ALIGNMENT_START</b>. .value[3]?.i32: alignment
     * mode along the cross axis. The parameter type is {@link Keels_ArkUI_ItemAlignment}. The default value is
     * <b>ARKUI_ITEM_ALIGNMENT_START</b>. .value[4]?.i32: alignment mode along the cross axis for multi-line content.
     * The parameter type is
     * {@link Keels_ArkUI_FlexAlignment}. The default value is <b>ARKUI_FLEX_ALIGNMENT_START</b>.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: direction in which flex items are arranged.
     * .value[1].i32: how the flex items are wrapped.
     * .value[2].i32: alignment mode along the main axis.
     * .value[3].i32: alignment mode along the cross axis.
     * .value[4]?.i32: alignment mode along the cross axis for multi-line content.
     *
     */
    KEELS_NODE_FLEX_OPTION = KEELS_MAX_NODE_SCOPE_NUM * KEELS_ARKUI_NODE_FLEX,

    /**
     * @brief Sets whether the component is being refreshed.
     * This attribute can be set and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: The parameter type is 1 or 0.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: The parameter type is 1 or 0.
     *
     */
    KEELS_NODE_REFRESH_REFRESHING = KEELS_MAX_NODE_SCOPE_NUM * KEELS_ARKUI_NODE_REFRESH,
    /**
     * @brief Sets the custom content in the pull-down area.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .object: The parameter type is {@link Keels_ArkUI_NodeHandle}.
     *
     */
    KEELS_NODE_REFRESH_CONTENT,
    /**
     * @brief Sets the pull-down ratio. This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: pull-down ratio. The value is in the range from 0 to 1.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: pull-down ratio. The value is in the range from 0 to 1.
     *
     */
    KEELS_NODE_REFRESH_PULL_DOWN_RATIO = 1009002,
    /**
     * @brief Sets the pull-down offset that initiates a refresh.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     *.value[0].f32: pull-down offset, in vp. The default value is <b>64vp</b>.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     *.value[0].f32: pull-down offset, in vp. The default value is <b>64vp</b>.
     *
     */
    KEELS_NODE_REFRESH_OFFSET = 1009003,
    /**
     * @brief Sets whether to initiate a refresh when the pull-down distance exceeds the value of <b>refreshOffset</b>.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: whether to initiate a refresh. The value <b>true</b> means to initiate a refresh, and
     * <b>false</b> means the opposite.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: whether to initiate a refresh. The value <b>1</b> means to initiate a refresh, and
     * <b>0</b> means the opposite.
     *
     */
    KEELS_NODE_REFRESH_PULL_TO_REFRESH = 1009004,

    /**
     * @brief Defines the main axis direction of the <b><WaterFlow></b> component layout.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: main axis direction. The parameter type is {@link Keels_ArkUI_FlexDirection}.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].i32: main axis direction. The parameter type is {@link Keels_ArkUI_FlexDirection}.
     *
     */
    KEELS_NODE_WATER_FLOW_LAYOUT_DIRECTION = KEELS_MAX_NODE_SCOPE_NUM * KEELS_ARKUI_NODE_WATER_FLOW,
    /**
     * @brief Sets the number of columns in the water flow layout. If this parameter is not set, one column is used
     * by default. This attribute can be set, reset, and obtained as required through APIs.
     * For example, <b>'1fr 1fr 2fr'</b> indicates three columns, with the first column taking up 1/4 of the parent
     * component's full width, the second column 1/4, and the third column 2/4.
     * You can use <b>columnsTemplate('repeat(auto-fill,track-size)')</b> to automatically calculate the number of
     * columns based on the specified column width <b>track-size</b>.
     * <b>repeat</b> and <b>auto-fill</b> are keywords. The units for <b>track-size</b> can be px, vp (default), %,
     * or a valid number.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .string: number of columns in the layout.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .string: number of columns in the layout.
     *
     */
    KEELS_NODE_WATER_FLOW_COLUMN_TEMPLATE,

    /**
     * @brief Sets the number of rows in the water flow layout. If this parameter is not set, one row is used
     * by default. This attribute can be set, reset, and obtained as required through APIs.
     * For example, <b>'1fr 1fr 2fr'</b> indicates three rows, with the first row taking up 1/4 of the parent
     * component's full height, the second row 1/4, and the third row 2/4.
     * You can use <b>rowsTemplate('repeat(auto-fill,track-size)')</b> to automatically calculate the number of rows
     * based on the specified row height <b>track-size</b>.
     * <b>repeat</b> and <b>auto-fill</b> are keywords. The units for <b>track-size</b> can be px, vp (default), %,
     * or a valid number.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .string: number of rows in the layout.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .string: number of rows in the layout.
     *
     */
    KEELS_NODE_WATER_FLOW_ROW_TEMPLATE,

    /**
     * @brief Sets the gap between columns. This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: gap between columns, in vp.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: gap between columns, in vp.
     *
     */
    KEELS_NODE_WATER_FLOW_COLUMN_GAP,

    /**
     * @brief Sets the gap between rows. This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: gap between lines, in vp.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: gap between lines, in vp.
     *
     */
    KEELS_NODE_WATER_FLOW_ROW_GAP,

    /**
     * @brief Defines the water flow section configuration.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: zero-based index of the water flow item section to update.
     * The value is converted to an integer.
     * .object: {@Keels_ArkUI_WaterFlowSectionOption} object.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .object: {@Keels_ArkUI_WaterFlowSectionOption} object.
     *
     */
    KEELS_NODE_WATER_FLOW_SECTION_OPTION,

    /**
     * @brief Defines the water flow adapter. The attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .object: {@link Keels_ArkUI_NodeAdapter} object as the adapter.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .object: {@link Keels_ArkUI_NodeAdapter} object.
     */
    KEELS_NODE_WATER_FLOW_NODE_ADAPTER,

    /**
     * @brief Sets the number of cached items in the water flow adapter.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: number of cached items in the water flow adapter.
     */
    KEELS_NODE_WATER_FLOW_CACHED_COUNT,
    /**
     * @brief 设置瀑布流组件末尾的自定义显示组件。
     *
     * 属性设置方法{@link Keels_ArkUI_AttributeItem}参数格式：
     * .object：参数类型{@Link Keels_ArkUI_NodeHandle}。
     *
     */
    KEELS_NODE_WATER_FLOW_FOOTER,
    /**
     * @brief Scroll to the specified index.
     *
     * When activating the smooth animation, all items passed through will be loaded and layout calculated, which can
     * lead to performance issues when loading a large number of items.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32：The index value of the target element to be slid to in the current container.
     * .value[1]?.i32：Set whether there is an action when sliding to the index value of a list item in the list, where
     * 1 indicates an action and 0 indicates no action. Default value is 0。
     * .value[2]?.i32：Specify the alignment of the sliding element with the current container，The parameter type is
     * {@link Keels_ArkUI_ScrollAlignment}. Default value is </b>KEELS_ARKUI_SCROLL_ALIGNMENT_START</b>。
     *
     */
    KEELS_NODE_WATER_FLOW_SCROLL_TO_INDEX,

    /**
     * @brief Defines the size constraints to apply to water flow items.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: minimum width. The value <b>-1</b> indicates that the minimum width is not set.
     * .value[1].f32: maximum width. The value <b>-1</b> indicates that the maximum width is not set.
     * .value[2].f32: minimum height. The value <b>-1</b> indicates that the minimum height is not set.
     * .value[3].f32: maximum height. The value <b>-1</b> indicates that the maximum height is not set.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: minimum width. The value <b>-1</b> indicates that the minimum width is not set.
     * .value[1].f32: maximum width. The value <b>-1</b> indicates that the maximum width is not set.
     * .value[2].f32: minimum height. The value <b>-1</b> indicates that the minimum height is not set.
     * .value[3].f32: maximum height. The value <b>-1</b> indicates that the maximum height is not set.
     *
     */
    KEELS_NODE_WATER_FLOW_ITEM_CONSTRAINT_SIZE,

    /**
     * @brief Sets the number of columns in the water flow layout. If this parameter is not set, one column is used by
     * default. This attribute can be set, reset, and obtained as required through APIs.
     * For example, <b>'1fr 1fr 2fr'</b> indicates three columns, with the first column taking up 1/4 of the parent
     * component's full width, the second column 1/4, and the third column 2/4.
     * You can use <b>columnsTemplate('repeat(auto-fill,track-size)')</b> to automatically calculate the number of
     * columns based on the specified column width <b>track-size</b>.
     * <b>repeat</b> and <b>auto-fill</b> are keywords. The units for <b>track-size</b> can be px, vp (default), %, or
     * a valid number.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .string: number of columns in the layout.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .string: number of columns in the layout.
     *
     */
    KEELS_NODE_GRID_COLUMN_TEMPLATE = KEELS_MAX_NODE_SCOPE_NUM * KEELS_ARKUI_NODE_GRID,

    /**
     * @brief Sets the number of rows or the minimum row height in the grid layout. If this parameter is not set, one
     * row is used by default. This attribute can be set, reset, and obtained as required through APIs.
     * For example, <b>'1fr 1fr 2fr'</b> indicates three rows, with the first row taking up 1/4 of the parent
     * component's full height, the second row 1/4, and the third row 2/4.
     * You can use <b>rowsTemplate('repeat(auto-fill,track-size)')</b> to automatically calculate the number of rows
     * based on the specified row height <b>track-size</b>.
     * <b>repeat</b> and <b>auto-fill</b> are keywords. The units for <b>track-size</b> can be px, vp (default), %, or
     * a valid number.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .string: number of rows in the layout.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .string: number of rows in the layout.
     *
     */
    KEELS_NODE_GRID_ROW_TEMPLATE,

    /**
     * @brief Sets the gap between columns. This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: gap between columns, in vp.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: gap between columns, in vp.
     *
     */
    KEELS_NODE_GRID_COLUMN_GAP,

    /**
     * @brief Sets the gap between rows. This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].f32: gap between lines, in vp.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .value[0].f32: gap between lines, in vp.
     *
     */
    KEELS_NODE_GRID_ROW_GAP,

    /**
     * @brief Defines the grid adapter. The attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .object: {@link Keels_ArkUI_NodeAdapter} object as the adapter.
     *
     * Format of the return value {@link Keels_ArkUI_AttributeItem}:
     * .object: {@link Keels_ArkUI_NodeAdapter} object.
     */
    KEELS_NODE_GRID_NODE_ADAPTER,

    /**
     * @brief Sets the number of cached items in the grid adapter.
     * This attribute can be set, reset, and obtained as required through APIs.
     *
     * Format of the {@link Keels_ArkUI_AttributeItem} parameter for setting the attribute:
     * .value[0].i32: number of cached items in the water flow adapter.
     */
    KEELS_NODE_GRID_CACHED_COUNT,

    /**
     * @brief 设置RelativeContaine容器内的辅助线，支持属性设置，属性重置和属性获取接口。
     *
     * 属性设置方法参数{@link Keels_ArkUI_AttributeItem}格式：
     * .object: RelativeContaine容器内的辅助线：
     *
     * 属性获取方法返回值{@link Keels_ArkUI_AttributeItem}格式：
     * .object: RelativeContaine容器内的辅助线：
     *
     */
    KEELS_NODE_RELATIVE_CONTAINER_GUIDE_LINE = KEELS_MAX_NODE_SCOPE_NUM * KEELS_ARKUI_NODE_RELATIVE_CONTAINER,

    /**
     * @brief 设置RelativeContaine容器内的屏障，支持属性设置，属性重置和属性获取接口。
     *
     * 属性设置方法参数{@link Keels_ArkUI_AttributeItem}格式：
     * .object: RelativeContaine容器内的辅助线：
     *
     * 属性获取方法返回值{@link Keels_ArkUI_AttributeItem}格式：
     * .object: RelativeContaine容器内的屏障：
     *
     */
    KEELS_NODE_RELATIVE_CONTAINER_BARRIER,

    /**
     * @brief 设置帧动画组件的图片帧信息集合。不支持动态更新。支持属性设置，属性重置和属性获取接口。
     *
     * 属性设置方法参数{@link Keels_ArkUI_AttributeItem}格式：
     * .size：图片帧的数量；
     * .object：图片帧数组，参数类型为{@ArkUI_ImageFrameInfo}数组；
     *
     * 属性获取方法返回值{@link Keels_ArkUI_AttributeItem}格式：
     * .size：图片帧的数量；
     * .object：图片帧数组，参数类型为{@ArkUI_ImageFrameInfo}数组；
     *
     */
    KEELS_NODE_IMAGE_ANIMATOR_IMAGES = KEELS_ARKUI_NODE_IMAGE_ANIMATOR * KEELS_MAX_NODE_SCOPE_NUM,
    /**
     * @brief 控制帧动画组件的播放状态。支持属性设置，属性重置和属性获取接口。
     *
     * 属性设置方法参数{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0].i32：控制动画的播放状态，参数类型为{@link Keels_ArkUI_AnimationStatus}，默认值为初始状态。
     *
     * 属性获取方法返回值{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0].i32：控制动画的播放状态，参数类型为{@link Keels_ArkUI_AnimationStatus}。
     *
     */
    KEELS_NODE_IMAGE_ANIMATOR_STATE = 19001,
    /**
     * @brief 设置帧动画的播放时长，当数组中任意一帧图片单独设置了duration属性后，该属性设置无效。
     * 支持属性设置，属性重置和属性获取接口。
     *
     * 属性设置方法参数{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0].i32：播放时长，单位为毫秒，默认值1000。
     *
     * 属性获取方法返回值{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0].i32：播放时长，单位为毫秒，默认值1000。
     *
     */
    KEELS_NODE_IMAGE_ANIMATOR_DURATION = 19002,
    /**
     * @brief 设置帧动画的播放方向。支持属性设置，属性重置和属性获取接口。
     *
     * 属性设置方法参数{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0].i32：播放方向，0表示从第一张图片播放到最后一张，1表示从最后一张图片播放到第一张，默认值为0。
     *
     * 属性获取方法返回值{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0].i32：播放方向，0表示从第一张图片播放到最后一张，1表示从最后一张图片播放到第一张。
     *
     */
    KEELS_NODE_IMAGE_ANIMATOR_REVERSE = 19003,
    /**
     * @brief 设置图片大小是否固定为组件大小。支持属性设置，属性重置和属性获取接口。
     *
     * 属性设置方法参数{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0].i32：设置图片大小是否固定为组件大小，1表示图片大小与组件大小一致。0表示每一张图片的width、height、top和left都要单独设置，默认值为1。
     *
     * 属性获取方法返回值{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0].i32：设置图片大小是否固定为组件大小，1表示图片大小与组件大小一致。0表示每一张图片的width、height、top和left都要单独设置。
     *
     *
     */
    KEELS_NODE_IMAGE_ANIMATOR_FIXED_SIZE = 19004,
    /**
     * @brief 设置帧动画在当前播放方向下，动画开始前和结束后的状态。支持属性设置，属性重置和属性获取接口。
     *
     * 属性设置方法参数{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0].i32：当前播放方向下，动画开始前和结束后的状态，参数类型为{Keels_ArkUI_AnimationFillMode}，默认值为FORWARDS。
     *
     *
     * 属性获取方法返回值{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0].i32：当前播放方向下，动画开始前和结束后的状态，参数类型为{Keels_ArkUI_AnimationFillMode}。
     *
     */
    KEELS_NODE_IMAGE_ANIMATOR_FILL_MODE = 19005,
    /**
     * @brief 设置帧动画的播放次数。支持属性设置，属性重置和属性获取接口。
     *
     * 属性设置方法参数{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0].i32：播放次数。
     *
     * 属性获取方法返回值{@link Keels_ArkUI_AttributeItem}格式：
     * .value[0].i32：播放次数。
     *
     */
    KEELS_NODE_IMAGE_ANIMATOR_ITERATION = 19006,
} Keels_ArkUI_NodeAttributeType;

#define KEELS_MAX_COMPONENT_EVENT_ARG_NUM 12
/**
 * @brief Defines the parameter type of the component callback event.
 *
 * @since 12
 */
typedef struct {
    /** Data array object. */
    Keels_ArkUI_NumberValue data[KEELS_MAX_COMPONENT_EVENT_ARG_NUM];
} Keels_ArkUI_NodeComponentEvent;

/**
 * @brief Defines the string type parameter used by the component callback event.
 *
 * @since 12
 */
typedef struct {
    /** String. */
    const char* pStr;
} Keels_ArkUI_StringAsyncEvent;

/**
 * @brief Enumerates the event types supported by the NativeNode component.
 *
 * @since 12
 */
typedef enum {
    /**
     * @brief Defines the gesture event type.
     *
     * When the event callback occurs, the union type in the {@link Keels_ArkUI_NodeEvent} object is
     * {@link Keels_ArkUI_UIInputEvent}.
     */
    KEELS_NODE_TOUCH_EVENT = 0,

    /**
     * @brief Defines the mount event.
     *
     * This event is triggered when the component is mounted and displayed.
     * When the event callback occurs, the union type in the {@link Keels_ArkUI_NodeEvent} object is
     * {@link Keels_ArkUI_NodeComponentEvent}.
     * {@link Keels_ArkUI_NodeComponentEvent} does not contain parameters.
     */
    KEELS_NODE_EVENT_ON_APPEAR,
    /**
     * @brief Defines the unmount event.
     *
     * This event is triggered when the component is unmounted and hidden.
     * When the event callback occurs, the union type in the {@link Keels_ArkUI_NodeEvent} object is
     * {@link Keels_ArkUI_NodeComponentEvent}.
     * {@link Keels_ArkUI_NodeComponentEvent} does not contain parameters.
     */
    KEELS_NODE_EVENT_ON_DISAPPEAR,

    /**
     * @brief Defines the area change event.
     *
     * This event is triggered when the component's size, position, or any other attribute that may
     * affect its display area changes.
     * When the event callback occurs, the union type in the {@link Keels_ArkUI_NodeEvent} object is
     *  {@link Keels_ArkUI_NodeComponentEvent}.
     * {@link Keels_ArkUI_NodeComponentEvent} contains 12 parameters:
     * <b>Keels_ArkUI_NodeComponentEvent.data[0].f32</b>: original width of the target element, in vp.
     * The value is a number.
     * <b>Keels_ArkUI_NodeComponentEvent.data[1].f32</b>: original height of the target element, in vp.
     * The value is a number.
     * <b>Keels_ArkUI_NodeComponentEvent.data[2].f32</b>: original X coordinate of the target element's upper left
     * corner relative to the parent element's, in vp. The value is a number.
     * <b>Keels_ArkUI_NodeComponentEvent.data[3].f32</b>: original Y coordinate of the target element's upper left
     * corner relative to the parent element's, in vp. The value is a number.
     * <b>Keels_ArkUI_NodeComponentEvent.data[4].f32</b>: original X coordinate of the target element's upper left
     * corner relative to the page's, in vp. The value is a number. <b>Keels_ArkUI_NodeComponentEvent.data[5].f32</b>:
     * original Y coordinate of the target element's upper left corner relative to the page's, in vp. The value is a
     * number. <b>Keels_ArkUI_NodeComponentEvent.data[6].f32</b>: new width of the target element, in vp. The value is a
     * number. <b>Keels_ArkUI_NodeComponentEvent.data[7].f32</b>: new height of the target element, in vp. The value is
     * a number. <b>Keels_ArkUI_NodeComponentEvent.data[8].f32</b>: new X coordinate of the target element's upper left
     * corner relative to the parent element's, in vp. The value is a number.
     * <b>Keels_ArkUI_NodeComponentEvent.data[9].f32</b>: new Y coordinate of the target element's upper left corner
     * relative to the parent element's, in vp. The value is a number.
     * <b>Keels_ArkUI_NodeComponentEvent.data[10].f32</b>: new X coordinate of the target element's upper left corner
     * relative to the page's, in vp. The value is a number. <b>Keels_ArkUI_NodeComponentEvent.data[11].f32</b>: new Y
     * coordinate of the target element's upper left corner relative to the page's, in vp. The value is a number.
     */
    KEELS_NODE_EVENT_ON_AREA_CHANGE,
    /**
     * @brief Defines the focus event.
     *
     * This event is triggered when the component obtains the focus.
     * When the event callback occurs, the union type in the {@link Keels_ArkUI_NodeEvent} object is
     * {@link Keels_ArkUI_NodeComponentEvent}.
     * {@link Keels_ArkUI_NodeComponentEvent} does not contain parameters.
     */
    KEELS_NODE_ON_FOCUS,
    /**
     * @brief Defines the blur event.
     *
     * This event is triggered when the component loses the focus.
     * When the event callback occurs, the union type in the {@link Keels_ArkUI_NodeEvent} object is
     * {@link Keels_ArkUI_NodeComponentEvent}.
     * {@link Keels_ArkUI_NodeComponentEvent} does not contain parameters.
     */
    KEELS_NODE_ON_BLUR,
    /**
     * @brief Defines the click event.
     *
     * This event is triggered when the component is clicked.
     * When the event callback occurs, the union type in the {@link Keels_ArkUI_NodeEvent} object is
     * {@link Keels_ArkUI_NodeComponentEvent}.
     * {@link Keels_ArkUI_NodeComponentEvent} contains 12 parameters:
     * <b>Keels_ArkUI_NodeComponentEvent.data[0].f32</b>: X coordinate of the click relative to the upper left corner of
     * the clicked component's original area, in vp. <b>Keels_ArkUI_NodeComponentEvent.data[1].f32</b>: Y coordinate of
     * the click relative to the upper left corner of the clicked component's original area, in vp.
     * <b>Keels_ArkUI_NodeComponentEvent.data[2].f32</b>: event timestamp. It is the interval between the time when the
     * event is triggered and the time when the system starts, in microseconds.
     * <b>Keels_ArkUI_NodeComponentEvent.data[3].i32</b>: event input device. The value <b>1</b> indicates the mouse,
     * <b>2</b> indicates the touchscreen, and <b>4</b> indicates the key.
     * <b>Keels_ArkUI_NodeComponentEvent.data[4].f32</b>: X coordinate of the click relative to the upper left corner of
     * the application window, in vp. <b>Keels_ArkUI_NodeComponentEvent.data[5].f32</b>: Y coordinate of the click
     * relative to the upper left corner of the application window, in vp.
     * <b>Keels_ArkUI_NodeComponentEvent.data[6].f32</b>: X coordinate of the click relative to the upper left corner of
     * the application screen, in vp. <b>Keels_ArkUI_NodeComponentEvent.data[7].f32</b>: Y coordinate of the click
     * relative to the upper left corner of the application screen, in vp.
     */
    KEELS_NODE_ON_CLICK,
    /**
     * @brief Defines event interception.
     *
     * This event is triggered when the component is touched.
     * When the event callback occurs, the union type in the {@link Keels_ArkUI_NodeEvent} object is
     * {@link Keels_ArkUI_UIInputEvent}.
     */
    KEELS_NODE_ON_TOUCH_INTERCEPT,
    /**
     * @brief Defines the visible area change event.
     *
     * This event is triggered when the ratio of the component's visible area to its total area is greater than or less
     * than the threshold.
     * Before registering this event, you must set <b>KEELS_NODE_VISIBLE_AREA_CHANGE_RATIO</b>.
     * When the event callback occurs, the union type in the {@link Keels_ArkUI_NodeEvent} object is
     * {@link Keels_ArkUI_NodeComponentEvent}.
     * {@link Keels_ArkUI_NodeComponentEvent} contains two parameters:
     * <b>Keels_ArkUI_NodeComponentEvent.data[0].i32</b>: how the ratio of the component's visible area to its total
     * area changes compared to the previous one. The value <b>1</b> indicates an increase, and <b>0</b> indicates a
     * decrease.
     * <b>Keels_ArkUI_NodeComponentEvent.data[1].f32</b>: ratio of the component's visible area to its total area when
     * this callback is invoked.
     */
    KEELS_NODE_EVENT_ON_VISIBLE_AREA_CHANGE,
    /**
     * @brief Defines the event triggered when the mouse pointer is moved over or away from the component.
     *

     * When the event callback occurs, the union type in the {@link Keels_ArkUI_NodeEvent} object is
     * {@link Keels_ArkUI_NodeComponentEvent}.
     * {@link Keels_ArkUI_NodeComponentEvent} contains one parameter:
     * <b>Keels_ArkUI_NodeComponentEvent.data[0].i32</b>: whether the mouse pointer is hovered over the component.
     * The value <b>1</b> indicates that the mouse pointer is hovered over the component, and <b>0</b> indicates that
     * the mouse pointer is moved away from the component.
     */
    KEELS_NODE_ON_HOVER,
    /**
     * @brief Defines the click event.
     *
     * This event is triggered when the component is clicked by a mouse device button or when the mouse pointer moves
     * within the component.
     * When the event callback occurs, the union type in the {@link Keels_ArkUI_NodeEvent} object is
     * {@link Keels_ArkUI_UIInputEvent}.
     */
    KEELS_NODE_ON_MOUSE,
    /**
     * @brief Defines the mount event.
     *
     * This event is triggered when the component is mounted.
     * When the event callback occurs, the union type in the {@link Keels_ArkUI_NodeEvent} object is
     * {@link Keels_ArkUI_NodeComponentEvent}.
     * {@link Keels_ArkUI_NodeComponentEvent} does not contain parameters.
     */
    KEELS_NODE_EVENT_ON_ATTACH,
    /**
     * @brief Defines the unmount event.
     *
     * This event is triggered when the component is unmount.
     * When the event callback occurs, the union type in the {@link Keels_ArkUI_NodeEvent} object is
     * {@link Keels_ArkUI_NodeComponentEvent}.
     * {@link Keels_ArkUI_NodeComponentEvent} does not contain parameters.
     */
    KEELS_NODE_EVENT_ON_DETACH,
    /**
     * @brief 无障碍支持操作事件触发。
     *
     * 触发该事件的条件：已设置无障碍操作类型，并进行相应操作。
     * 事件回调发生时，事件参数{@link Keels_ArkUI_NodeEvent}对象中的联合体类型为{@link Keels_ArkUI_NodeComponentEvent}。
     * {@link Keels_ArkUI_NodeComponentEvent}中包含1个参数:
     * <b>Keels_ArkUI_NodeComponentEvent.data[0].u32</b>: 触发回调的操作类型，参数类型{@link
     * Keels_ArkUI_AccessibilityActionType}
     *
     */
    KEELS_NODE_ON_ACCESSIBILITY_ACTIONS,

    /**
     * @brief Notifies the listener of the interaction state prior to a drop and drop operation.
     *
     * This event is triggered when a drag operation is about to start on a draggable item.
     * When the event callback occurs, the union type in the {@link Keels_ArkUI_NodeEvent} object is
     * {@link Keels_ArkUI_NodeComponentEvent}.
     * {@link Keels_ArkUI_NodeComponentEvent} contains one parameter:
     * <b>Keels_ArkUI_NodeComponentEvent.data[0].i32</b>: corresponds to {@link Keels_ArkUI_PreDragStatus}.
     */
    KEELS_NODE_ON_PRE_DRAG = 14,
    /**
     * @brief Called when the user starts to drag an ite
     *
     * A drag operation is recognized only when the dragged item is moved far enough.
     * When the event callback occurs, the {@link Keels_ArkUI_DragEvent} object can be obtained from the
     * {@link Keels_ArkUI_NodeEvent} object.
     */
    KEELS_NODE_ON_DRAG_START = 15,
    /**
     * @brief Called when a dragged item enters the boundaries of the current component.
     *
     * The current component refers to the component that listens for this event.
     * When the event callback occurs, the {@link Keels_ArkUI_DragEvent} object can be obtained from the
     * {@link Keels_ArkUI_NodeEvent} object.
     */
    KEELS_NODE_ON_DRAG_ENTER = 16,
    /**
     * @brief Called  when a dragged item moves in the current component.
     *
     * The current component refers to the component that listens for this event.
     * When the event callback occurs, the {@link Keels_ArkUI_DragEvent} object can be obtained from the
     * {@link Keels_ArkUI_NodeEvent} object.
     */
    KEELS_NODE_ON_DRAG_MOVE = 17,
    /**
     * @brief Called when a dragged item leaves the boundaries of the current component.
     *
     * The current component refers to the component that listens for this event.
     * When the event callback occurs, the {@link Keels_ArkUI_DragEvent} object can be obtained from the
     * {@link Keels_ArkUI_NodeEvent} object.
     */
    KEELS_NODE_ON_DRAG_LEAVE = 18,
    /**
     * @brief Called when a dragged item is dropped on the current component.
     * The component can obtain the drag data for processing through the callback.
     *
     * The current component refers to the component that listens for this event.
     * When the event callback occurs, the {@link Keels_ArkUI_DragEvent} object can be obtained from the
     * {@link Keels_ArkUI_NodeEvent} object.
     */
    KEELS_NODE_ON_DROP = 19,
    /**
     * @brief Called when a drag operation ends.
     * The drag source can obtain the drag result by registering this callback.
     *
     * A drag operation ends when the dragged item is released.
     * When the event callback occurs, the {@link Keels_ArkUI_DragEvent} object can be obtained from the
     * {@link Keels_ArkUI_NodeEvent} object.
     */
    KEELS_NODE_ON_DRAG_END = 20,
    /**
     * @brief 文本设置TextDataDetectorConfig且识别成功时，触发onDetectResultUpdate回调。
     *
     * 触发该事件的条件：文本设置TextDataDetectorConfig且识别成功后。
     * 事件回调发生时，事件参数{@link Keels_ArkUI_NodeEvent}对象中的联合体类型为{@link Keels_ArkUI_StringAsyncEvent}。
     * {@link Keels_ArkUI_StringAsyncEvent}中包含1个参数：
     * <b>Keels_ArkUI_StringAsyncEvent.pStr</b>：表示文本识别的结果，Json格式。
     *
     */
    KEELS_NODE_TEXT_ON_DETECT_RESULT_UPDATE = KEELS_MAX_NODE_SCOPE_NUM * KEELS_ARKUI_NODE_TEXT,
    /**
     * @brief Defines the image loading success event.
     *
     * This event is triggered when an image is successfully loaded or decoded.
     * When the event callback occurs, the union type in the {@link Keels_ArkUI_NodeEvent} object is
     * {@link Keels_ArkUI_NodeComponentEvent}.
     * {@link Keels_ArkUI_NodeComponentEvent} contains nine parameters:
     * <b>Keels_ArkUI_NodeComponentEvent.data[0].i32</b>: loading status. The value <b>0</b> indicates that the image is
     * loaded successfully, and the value <b>1</b> indicates that the image is decoded successfully.
     * <b>Keels_ArkUI_NodeComponentEvent.data[1].f32</b>: width of the image, in px.
     * <b>Keels_ArkUI_NodeComponentEvent.data[2].f32</b>: height of the image, in px.
     * <b>Keels_ArkUI_NodeComponentEvent.data[3].f32</b>: width of the component, in px.
     * <b>Keels_ArkUI_NodeComponentEvent.data[4].f32</b>: height of the component, in px.
     * <b>Keels_ArkUI_NodeComponentEvent.data[5].f32</b>: offset of the rendered content relative to the component on
     * the x-axis, in px. <b>Keels_ArkUI_NodeComponentEvent.data[6].f32</b>: offset of the rendered content relative to
     * the component on the y-axis, in px. <b>Keels_ArkUI_NodeComponentEvent.data[7].f32</b>: actual rendered width of
     * the image, in px. <b>Keels_ArkUI_NodeComponentEvent.data[8].f32</b>: actual rendered height of the image, in px.
     */
    KEELS_NODE_IMAGE_ON_COMPLETE = KEELS_MAX_NODE_SCOPE_NUM * KEELS_ARKUI_NODE_IMAGE,
    /**
     * @brief Defines the image loading failure event.
     *
     * This event is triggered when an error occurs during image loading.
     * When the event callback occurs, the union type in the {@link Keels_ArkUI_NodeEvent} object is
     * {@link Keels_ArkUI_NodeComponentEvent}.
     * {@link Keels_ArkUI_NodeComponentEvent} contains one parameter:
     * <b>Keels_ArkUI_NodeComponentEvent.data[0].i32</b>error code:
     * 401: The image could not be obtained because the image path is invalid.
     * 103101: The image format is not supported.
     */
    KEELS_NODE_IMAGE_ON_ERROR,
    /**
     * @brief Defines the SVG animation playback completion event.
     *
     * This event is triggered when the animation playback in the loaded SVG image is complete.
     * When the event callback occurs, the union type in the {@link Keels_ArkUI_NodeEvent} object is
     * {@link Keels_ArkUI_NodeComponentEvent}.
     * {@link Keels_ArkUI_NodeComponentEvent} does not contain parameters.
     */
    KEELS_NODE_IMAGE_ON_SVG_PLAY_FINISH,
    /**
     * @brief Defines image download process event.
     *
     * This event is triggered when downloading webpage images from page components.
     * When the event callback occurs, the union type in the {@link Keels_ArkUI_NodeEvent} object is
     * {@link Keels_ArkUI_NodeComponentEvent}.
     * {@link Keels_ArkUI_NodeComponentEvent} contains two parameter:
     * <b>Keels_ArkUI_NodeComponentEvent.data[0].u32</b>: the num of bytes downloaded.
     * <b>Keels_ArkUI_NodeComponentEvent.data[1].u32</b>: the total number of bytes to download.
     */
    KEELS_NODE_IMAGE_ON_DOWNLOAD_PROGRESS,
    /**
     * @brief Defines the event triggered when the toggle status changes.
     *

     * When the event callback occurs, the union type in the {@link Keels_ArkUI_NodeEvent} object is
     * {@link Keels_ArkUI_NodeComponentEvent}.
     * {@link Keels_ArkUI_NodeComponentEvent} contains one parameter:
     * <b>Keels_ArkUI_NodeComponentEvent.data[0].i32</b>: toggle status. <b>1</b>: on; <b>0</b>: off.
     *
     */
    KEELS_NODE_TOGGLE_ON_CHANGE = KEELS_MAX_NODE_SCOPE_NUM * KEELS_ARKUI_NODE_TOGGLE,
    /**
     * @brief Defines the event triggered when the text input content changes.
     *

     * When the event callback occurs, the union type in the {@link Keels_ArkUI_NodeEvent} object is
     * {@link Keels_ArkUI_StringAsyncEvent}.
     * {@link Keels_ArkUI_StringAsyncEvent} contains one parameter:
     * <b>Keels_ArkUI_StringAsyncEvent.pStr</b>: text input.
     *
     */
    KEELS_NODE_TEXT_INPUT_ON_CHANGE = KEELS_MAX_NODE_SCOPE_NUM * KEELS_ARKUI_NODE_TEXT_INPUT,
    /**
     * @brief Defines the event triggered when the Enter key of the text input method is pressed.
     *

     * When the event callback occurs, the union type in the {@link Keels_ArkUI_NodeEvent} object is
     * {@link Keels_ArkUI_NodeComponentEvent}.
     * {@link Keels_ArkUI_NodeComponentEvent} contains one parameter:
     * <b>Keels_ArkUI_NodeComponentEvent.data[0].i32</b>: Enter key type of the input method.
     *
     */
    KEELS_NODE_TEXT_INPUT_ON_SUBMIT,
    /**
     * @brief Defines the event triggered when the cut button on the pasteboard, which displays when the text box
     * is long pressed, is clicked.
     *

     * When the event callback occurs, the union type in the {@link Keels_ArkUI_NodeEvent} object is
     * {@link Keels_ArkUI_StringAsyncEvent}.
     * {@link Keels_ArkUI_StringAsyncEvent} contains one parameter:
     * <b>Keels_ArkUI_StringAsyncEvent.pStr</b>: text that is cut.
     *
     */
    KEELS_NODE_TEXT_INPUT_ON_CUT,
    /**
     * @brief Defines the event triggered when the paste button on the pasteboard, which displays when the text box
     * is long pressed, is clicked.
     *

     * When the event callback occurs, the union type in the {@link Keels_ArkUI_NodeEvent} object is
     * {@link Keels_ArkUI_StringAsyncEvent}.
     * {@link Keels_ArkUI_StringAsyncEvent} contains one parameter:
     * <b>Keels_ArkUI_StringAsyncEvent.pStr</b>: text that is pasted
     *
     */
    KEELS_NODE_TEXT_INPUT_ON_PASTE,
    /**
     * @brief Defines the event triggered when the text selection position changes.
     *

     * When the event callback occurs, the union type in the {@link Keels_ArkUI_NodeEvent} object is
     * {@link Keels_ArkUI_NodeComponentEvent}.
     * {@link Keels_ArkUI_NodeComponentEvent} contains two parameters:
     * <b>Keels_ArkUI_NodeComponentEvent.data[0].i32</b>: start position of the text selection area.
     * <b>Keels_ArkUI_NodeComponentEvent.data[1].i32</b>: end position of the text selection area.
     *
     */
    KEELS_NODE_TEXT_INPUT_ON_TEXT_SELECTION_CHANGE,

    /**
     * @brief 输入状态变化时，触发该回调。
     *
     * 触发该事件的条件：输入状态变化时。
     * 事件回调发生时，事件参数{@link Keels_ArkUI_NodeEvent}对象中的联合体类型为{@link Keels_ArkUI_NodeComponentEvent}。
     * {@link Keels_ArkUI_NodeComponentEvent}中包含1个参数：
     * <b>Keels_ArkUI_NodeComponentEvent.data[0].i32</b>：表示true表示正在输入。
     *
     */
    KEELS_NODE_TEXT_INPUT_ON_EDIT_CHANGE,

    /**
     * @brief textInput输入内容发生变化时触发该事件。
     *
     * 触发该事件的条件：输入内容发生变化时。
     * 事件回调发生时，事件参数{@link Keels_ArkUI_NodeEvent}对象中的联合体类型为{@link Keels_ArkUI_NodeComponentEvent}。
     * {@link Keels_ArkUI_NodeComponentEvent}中包含2个参数：
     * <b>Keels_ArkUI_NodeComponentEvent.data[0].f32</b>：表示文本的宽度。
     * <b>Keels_ArkUI_NodeComponentEvent.data[1].f32</b>：表示文本的高度。
     *
     */
    KEELS_NODE_TEXT_INPUT_ON_CONTENT_SIZE_CHANGE,

    /**
     * @brief Defines the event triggered when matching with the regular expression specified by
     * <b>KEELS_NODE_TEXT_INPUT_INPUT_FILTER</b> fails.
     *

     * When the event callback occurs, the union type in the {@link Keels_ArkUI_NodeEvent} object is
     * {@link Keels_ArkUI_StringAsyncEvent}.
     * {@link Keels_ArkUI_StringAsyncEvent} contains one parameter:
     * <b>Keels_ArkUI_StringAsyncEvent.pStr</b>: content that is filtered out when regular expression matching fails.
     *
     */
    KEELS_NODE_TEXT_INPUT_ON_INPUT_FILTER_ERROR,
    /**
     * @brief 文本内容滚动时，触发该回调。
     *
     * 触发该事件的条件：文本内容滚动时。
     * 事件回调发生时，事件参数{@link Keels_ArkUI_NodeEvent}对象中的联合体类型为{@link Keels_ArkUI_NodeComponentEvent}。
     * {@link Keels_ArkUI_NodeComponentEvent}中包含2个参数：
     * <b>Keels_ArkUI_NodeComponentEvent.data[0].i32</b>：表示文本在内容区的横坐标偏移。
     * <b>Keels_ArkUI_NodeComponentEvent.data[1].i32</b>：表示文本在内容区的纵坐标偏移。
     *
     */
    KEELS_NODE_TEXT_INPUT_ON_CONTENT_SCROLL,
    /**
     * @brief 定义在将要输入时，触发回调的枚举值。
     *
     * 事件回调发生时，事件参数{@link Keels_ArkUI_NodeEvent}。
     * 通过Keels_ArkUI_NodeEvent_GetNumberValue获取到index为0的value.f32：插入的值的位置信息。
     * 通过Keels_ArkUI_NodeEvent_GetStringValue获取到index为0的buffer字符串：插入的值。
     * @return 在返回true时，表示正常插入，返回false时，表示不插入。
     * 可通过OH_ArKUI_NodeEvent_SetReturnValue设置返回值。
     */
    KEELS_NODE_TEXT_INPUT_ON_WILL_INSERT = 7009,
    /**
     * @brief 定义在输入完成时，触发回调的枚举值。
     *
     * 事件回调发生时，事件参数{@link Keels_ArkUI_NodeEvent}。
     * 通过Keels_ArkUI_NodeEvent_GetNumberValue获取到index为0的value.f32：插入的值的位置信息。
     * 通过Keels_ArkUI_NodeEvent_GetStringValue获取到index为0的buffer字符串：插入的值。
     */
    KEELS_NODE_TEXT_INPUT_ON_DID_INSERT = 7010,
    /**
     * @brief 定义在将要删除时，触发回调的枚举值。
     *
     * 事件回调发生时，事件参数{@link Keels_ArkUI_NodeEvent}。
     * 通过Keels_ArkUI_NodeEvent_GetNumberValue获取到index为0的value.f32：删除的值的位置信息。
     * 通过Keels_ArkUI_NodeEvent_GetNumberValue获取到index为1的value.i32：删除值的方向。
     * 通过Keels_ArkUI_NodeEvent_GetStringValue获取到index为0的buffer字符串：删除的值。
     * @return 在返回true时，表示正常插入，返回false时，表示不插入。
     * 可通过OH_ArKUI_NodeEvent_SetReturnValue设置返回值。
     */
    KEELS_NODE_TEXT_INPUT_ON_WILL_DELETE = 7011,
    /**
     * @brief 定义在删除完成时，触发回调的枚举值。
     *
     * 事件回调发生时，事件参数{@link Keels_ArkUI_NodeEvent}。
     * 通过Keels_ArkUI_NodeEvent_GetNumberValue获取到index为0的value.f32：删除的值的位置信息。
     * 通过Keels_ArkUI_NodeEvent_GetNumberValue获取到index为1的value.i32：删除值的方向。
     * 通过Keels_ArkUI_NodeEvent_GetStringValue获取到index为0的buffer字符串：删除的值。
     */
    KEELS_NODE_TEXT_INPUT_ON_DID_DELETE = 7012,
    /**
     * @brief Defines the event triggered when the input in the text box changes.
     *

     * When the event callback occurs, the union type in the {@link Keels_ArkUI_NodeEvent} object is
     * {@link Keels_ArkUI_StringAsyncEvent}.
     * {@link Keels_ArkUI_StringAsyncEvent} contains one parameter:
     * <b>Keels_ArkUI_StringAsyncEvent.pStr</b>: text entered.
     *
     */
    KEELS_NODE_TEXT_AREA_ON_CHANGE = KEELS_MAX_NODE_SCOPE_NUM * KEELS_ARKUI_NODE_TEXT_AREA,
    /**
     * @brief Defines the event triggered when the paste button on the pasteboard, which displays when the text box is
     * long pressed, is clicked.
     *

     * When the event callback occurs, the union type in the {@link Keels_ArkUI_NodeEvent} object is
     * {@link Keels_ArkUI_StringAsyncEvent}.
     * {@link Keels_ArkUI_StringAsyncEvent} contains one parameter:
     * <b>Keels_ArkUI_StringAsyncEvent.pStr</b>: text that is pasted
     *
     */
    KEELS_NODE_TEXT_AREA_ON_PASTE,
    /**
     * @brief Defines the event triggered when the text selection position changes.
     *

     * When the event callback occurs, the union type in the {@link Keels_ArkUI_NodeEvent} object is
     * {@link Keels_ArkUI_NodeComponentEvent}.
     * {@link Keels_ArkUI_NodeComponentEvent} contains two parameters:
     * <b>Keels_ArkUI_NodeComponentEvent.data[0].i32</b>: start position of the text selection area.
     * <b>Keels_ArkUI_NodeComponentEvent.data[1].i32</b>: end position of the text selection area.
     *
     */
    KEELS_NODE_TEXT_AREA_ON_TEXT_SELECTION_CHANGE,
    /**
     * @brief 设置NODE_TEXT_AREA_INPUT_FILTER，正则匹配失败时触发。
     *
     * 触发该事件的条件：正则匹配失败时。
     * 事件回调发生时，事件参数{@link Keels_ArkUI_NodeEvent}对象中的联合体类型为{@link Keels_ArkUI_StringAsyncEvent}。
     * {@link Keels_ArkUI_StringAsyncEvent}中包含1个参数：
     * <b>Keels_ArkUI_StringAsyncEvent.pStr</b>：表示正则匹配失败时，被过滤的内容。
     *
     */
    KEELS_NODE_TEXT_AREA_ON_INPUT_FILTER_ERROR,
    /**
     * @brief 文本内容滚动时，触发该回调。
     *
     * 触发该事件的条件：文本内容滚动时。
     * 事件回调发生时，事件参数{@link Keels_ArkUI_NodeEvent}对象中的联合体类型为{@link Keels_ArkUI_NodeComponentEvent}。
     * {@link Keels_ArkUI_NodeComponentEvent}中包含2个参数：
     * <b>Keels_ArkUI_NodeComponentEvent.data[0].i32</b>：表示文本在内容区的横坐标偏移。
     * <b>Keels_ArkUI_NodeComponentEvent.data[1].i32</b>：表示文本在内容区的纵坐标偏移。
     *
     */
    KEELS_NODE_TEXT_AREA_ON_CONTENT_SCROLL,

    /**
     * @brief 输入状态变化时，触发该回调。
     *
     * 触发该事件的条件：输入状态变化时。
     * 事件回调发生时，事件参数{@link Keels_ArkUI_NodeEvent}对象中的联合体类型为{@link Keels_ArkUI_NodeComponentEvent}。
     * {@link Keels_ArkUI_NodeComponentEvent}中包含1个参数：
     * <b>Keels_ArkUI_NodeComponentEvent.data[0].i32</b>：表示true表示正在输入。
     *
     */
    KEELS_NODE_TEXT_AREA_ON_EDIT_CHANGE,

    /**
     * @brief textArea按下输入法回车键触发该事件。
     *
     * 触发该事件的条件：按下输入法回车键。keyType为ARKUI_ENTER_KEY_TYPE_NEW_LINE时不触发
     * 事件回调发生时，事件参数{@link Keels_ArkUI_NodeEvent}对象中的联合体类型为{@link Keels_ArkUI_NodeComponentEvent}。
     * {@link Keels_ArkUI_NodeComponentEvent}中包含1个参数：
     * <b>Keels_ArkUI_NodeComponentEvent.data[0].i32</b>：输入法回车键类型。
     *
     */
    KEELS_NODE_TEXT_AREA_ON_SUBMIT,

    /**
     * @brief textArea输入内容发生变化时触发该事件。
     *
     * 触发该事件的条件：输入内容发生变化时。
     * 事件回调发生时，事件参数{@link Keels_ArkUI_NodeEvent}对象中的联合体类型为{@link Keels_ArkUI_NodeComponentEvent}。
     * {@link Keels_ArkUI_NodeComponentEvent}中包含2个参数：
     * <b>Keels_ArkUI_NodeComponentEvent.data[0].f32</b>：表示文本的宽度。
     * <b>Keels_ArkUI_NodeComponentEvent.data[1].f32</b>：表示文本的高度。
     *
     */
    KEELS_NODE_TEXT_AREA_ON_CONTENT_SIZE_CHANGE,
    /**
     * @brief 定义在将要输入时，触发回调的枚举值。
     *
     * 事件回调发生时，事件参数{@link Keels_ArkUI_NodeEvent}。
     * 通过Keels_ArkUI_NodeEvent_GetNumberValue获取到index为0的value.f32：插入的值的位置信息。
     * 通过Keels_ArkUI_NodeEvent_GetStringValue获取到index为0的buffer字符串：插入的值。
     * @return 在返回true时，表示正常插入，返回false时，表示不插入。
     * 可通过OH_ArKUI_NodeEvent_SetReturnValue设置返回值。
     */
    KEELS_NODE_TEXT_AREA_ON_WILL_INSERT = 8008,
    /**
     * @brief 定义在输入完成时，触发回调的枚举值。
     *
     * 事件回调发生时，事件参数{@link Keels_ArkUI_NodeEvent}。
     * 通过Keels_ArkUI_NodeEvent_GetNumberValue获取到index为0的value.f32：插入的值的位置信息。
     * 通过Keels_ArkUI_NodeEvent_GetStringValue获取到index为0的buffer字符串：插入的值。
     */
    KEELS_NODE_TEXT_AREA_ON_DID_INSERT = 8009,
    /**
     * @brief 定义在将要删除时，触发回调的枚举值。
     *
     * 事件回调发生时，事件参数{@link Keels_ArkUI_NodeEvent}。
     * 通过Keels_ArkUI_NodeEvent_GetNumberValue获取到index为0的value.f32：删除的值的位置信息。
     * 通过Keels_ArkUI_NodeEvent_GetNumberValue获取到index为1的value.i32：删除值的方向。
     * 通过Keels_ArkUI_NodeEvent_GetStringValue获取到index为0的buffer字符串：删除的值。
     * @return 在返回true时，表示正常插入，返回false时，表示不插入。
     * 可通过OH_ArKUI_NodeEvent_SetReturnValue设置返回值。
     */
    KEELS_NODE_TEXT_AREA_ON_WILL_DELETE = 8010,
    /**
     * @brief 定义在删除完成时，触发回调的枚举值。
     *
     * 事件回调发生时，事件参数{@link Keels_ArkUI_NodeEvent}。
     * 通过Keels_ArkUI_NodeEvent_GetNumberValue获取到index为0的value.f32：删除的值的位置信息。
     * 通过Keels_ArkUI_NodeEvent_GetNumberValue获取到index为1的value.i32：删除值的方向。
     * 通过Keels_ArkUI_NodeEvent_GetStringValue获取到index为0的buffer字符串：删除的值。
     */
    KEELS_NODE_TEXT_AREA_ON_DID_DELETE = 8011,
    /**
     * @brief Defines the event triggered when the selected status of the <b>KEELS_ARKUI_NODE_CHECKBOX</b> component
     * changes.
     *
     * When the event callback occurs, the union type in the {@link Keels_ArkUI_NodeEvent} object is
     * {@link Keels_ArkUI_NodeComponentEvent}.
     * <b>Keels_ArkUI_NodeComponentEvent.data[0].i32</b><b>1</b>: selected; <b>0</b>: not selected.
     */
    KEELS_NODE_CHECKBOX_EVENT_ON_CHANGE = KEELS_MAX_NODE_SCOPE_NUM * KEELS_ARKUI_NODE_CHECKBOX,

    /**
     * @brief Defines the event triggered when a date is selected in the <b>KEELS_ARKUI_NODE_DATE_PICKER</b> component.
     *

     * When the event callback occurs, the union type in the {@link Keels_ArkUI_NodeEvent} object is
     * {@link Keels_ArkUI_NodeComponentEvent}.
     * {@link Keels_ArkUI_NodeComponentEvent} contains three parameters:
     * <b>Keels_ArkUI_NodeComponentEvent.data[0].i32</b>: year of the selected date.
     * <b>Keels_ArkUI_NodeComponentEvent.data[1].i32</b>: month of the selected date. Value range: [0-11].
     * <b>Keels_ArkUI_NodeComponentEvent.data[2].i32</b>: day of the selected date.
     */
    KEELS_NODE_DATE_PICKER_EVENT_ON_DATE_CHANGE = KEELS_MAX_NODE_SCOPE_NUM * KEELS_ARKUI_NODE_DATE_PICKER,

    /**
     * @brief Defines the event triggered when a time is selected in the <b>KEELS_ARKUI_NODE_TIME_PICKER</b> component.
     *

     * When the event callback occurs, the union type in the {@link Keels_ArkUI_NodeEvent} object is
     * {@link Keels_ArkUI_NodeComponentEvent}.
     * {@link Keels_ArkUI_NodeComponentEvent} contains two parameters:
     * <b>Keels_ArkUI_NodeComponentEvent.data[0].i32</b>: hour of the selected time. Value range: [0-23].
     * <b>Keels_ArkUI_NodeComponentEvent.data[1].i32</b>: minute of the selected time. Value range: [0-59].
     */
    KEELS_NODE_TIME_PICKER_EVENT_ON_CHANGE = KEELS_MAX_NODE_SCOPE_NUM * KEELS_ARKUI_NODE_TIME_PICKER,

    /**
     * @brief Defines the event triggered when an item is selected in the <b>KEELS_ARKUI_NODE_TEXT_PICKER</b> component.
     *

     * When the event callback occurs, the union type in the {@link Keels_ArkUI_NodeEvent} object is
     * {@link Keels_ArkUI_NodeComponentEvent}.
     * {@link Keels_ArkUI_NodeComponentEvent} contains one parameter:
     * <b>Keels_ArkUI_NodeComponentEvent.data[0...11].i32</b>: value of the selected item.
     */
    KEELS_NODE_TEXT_PICKER_EVENT_ON_CHANGE = KEELS_MAX_NODE_SCOPE_NUM * KEELS_ARKUI_NODE_TEXT_PICKER,

    /**
     * @brief Defines the event triggered when a date is selected in the <b>NODE_CALENDAR_PICKER</b>.
     *
     * When the event callback occurs, the union type in the {@link Keels_ArkUI_NodeEvent} object is
     * {@link Keels_ArkUI_NodeComponentEvent}.
     * <b>ArkUI_NodeComponent.data[0].u32</b>: year of the selected date.
     * <b>ArkUI_NodeComponent.data[1].u32</b>: month of the selected date.
     * <b>ArkUI_NodeComponent.data[2].u32</b>: day of the selected date.
     */
    KEELS_NODE_CALENDAR_PICKER_EVENT_ON_CHANGE = KEELS_MAX_NODE_SCOPE_NUM * KEELS_ARKUI_NODE_CALENDAR_PICKER,

    /**
     * @brief Defines the event triggered when the <b>KEELS_ARKUI_NODE_SLIDER</b> component is dragged or clicked.
     *
     * When the event callback occurs, the union type in the {@link Keels_ArkUI_NodeEvent} object is
     * {@link Keels_ArkUI_NodeComponentEvent}.
     * {@link Keels_ArkUI_NodeComponentEvent} contains two parameters:
     * <b>Keels_ArkUI_NodeComponentEvent.data[0].f32</b>: current slider value.
     * <b>Keels_ArkUI_NodeComponentEvent.data[1].i32</b>: state triggered by the event.
     */
    KEELS_NODE_SLIDER_EVENT_ON_CHANGE = KEELS_MAX_NODE_SCOPE_NUM * KEELS_ARKUI_NODE_SLIDER,

    /**
     * @brief Defines the event triggered when the <b>KEELS_ARKUI_NODE_RADIO</b> component is dragged or clicked.
     *
     * When the event callback occurs, the union type in the {@link Keels_ArkUI_NodeEvent} object is
     * {@link Keels_ArkUI_NodeComponentEvent}.
     * {@link Keels_ArkUI_NodeComponentEvent} contains one parameter:
     * <b>Keels_ArkUI_NodeComponentEvent.data[0].i32</b>: status of the radio button.
     */
    KEELS_NODE_RADIO_EVENT_ON_CHANGE = KEELS_MAX_NODE_SCOPE_NUM * KEELS_ARKUI_NODE_RADIO,

    /**
     * @brief Defines the event triggered when the index of the currently displayed element of this
     * <b>KEELS_ARKUI_NODE_SWIPER</b> instance changes.
     *
     * When the event callback occurs, the union type in the {@link Keels_ArkUI_NodeEvent} object is
     * {@link Keels_ArkUI_NodeComponentEvent}.
     * {@link Keels_ArkUI_NodeComponentEvent} contains one parameter:
     * <b>Keels_ArkUI_NodeComponentEvent.data[0].i32</b>: index of the currently displayed element.
     */
    KEELS_NODE_SWIPER_EVENT_ON_CHANGE = KEELS_MAX_NODE_SCOPE_NUM * KEELS_ARKUI_NODE_SWIPER,

    /**
     * @brief Defines the event triggered when the switching animation of this <b>KEELS_ARKUI_NODE_SWIPER</b> instance
     * starts.
     *
     * When the event callback occurs, the union type in the {@link Keels_ArkUI_NodeEvent} object is
     * {@link Keels_ArkUI_NodeComponentEvent}.
     * {@link Keels_ArkUI_NodeComponentEvent} contains five parameters:
     * <b>Keels_ArkUI_NodeComponentEvent.data[0].i32</b>: index of the currently displayed element.
     * <b>Keels_ArkUI_NodeComponentEvent.data[1].i32</b>: index of the target element to switch to.
     * <b>Keels_ArkUI_NodeComponentEvent.data[2].f32</b>: offset of the currently displayed element relative to the
     * start position of the swiper along the main axis.
     * <b>Keels_ArkUI_NodeComponentEvent.data[3].f32</b>: offset of the target element relative to the start position
     * of the swiper along the main axis.
     * <b>Keels_ArkUI_NodeComponentEvent.data[4].f32</b>: hands-off velocity.
     */
    KEELS_NODE_SWIPER_EVENT_ON_ANIMATION_START,

    /**
     * @brief Defines the event triggered when the switching animation of this <b>KEELS_ARKUI_NODE_SWIPER</b> instance
     * ends.
     *
     * When the event callback occurs, the union type in the {@link Keels_ArkUI_NodeEvent} object is
     * {@link Keels_ArkUI_NodeComponentEvent}.
     * {@link Keels_ArkUI_NodeComponentEvent} contains two parameters:
     * <b>Keels_ArkUI_NodeComponentEvent.data[0].i32</b>: index of the currently displayed element.
     * <b>Keels_ArkUI_NodeComponentEvent.data[1].f32</b>: offset of the currently displayed element relative to the
     * start position of the swiper along the main axis.
     */
    KEELS_NODE_SWIPER_EVENT_ON_ANIMATION_END,

    /**
     * @brief Defines the event triggered on a frame-by-frame basis when the page is turned by a swipe in this
     * <b>KEELS_ARKUI_NODE_SWIPER</b> instance.
     *
     * When the event callback occurs, the union type in the {@link Keels_ArkUI_NodeEvent} object is
     * {@link Keels_ArkUI_NodeComponentEvent}.
     * {@link Keels_ArkUI_NodeComponentEvent} contains two parameters:
     * <b>Keels_ArkUI_NodeComponentEvent.data[0].i32</b>: index of the currently displayed element.
     * <b>Keels_ArkUI_NodeComponentEvent.data[1].f32</b>: offset of the currently displayed element relative to the
     * start position of the swiper along the main axis.
     */
    KEELS_NODE_SWIPER_EVENT_ON_GESTURE_SWIPE,

    /**
     * @brief Defines the event triggered when content in the swiper component scrolls.
     * Instructions:
     * 1. This API does not work when {@link ArkUI_SwiperDisplayModeType} is set to
     * <b>ARKUI_SWIPER_DISPLAY_MODE_AUTO_LINEAR</b>.
     * 2. This API does not work when <b>prevMargin</b> and <b>nextMargin</b> are set in such a way that the
     * swiper frontend and backend display the same page during loop playback.
     * 3. During page scrolling, the </b>ContentDidScrollCallback</b> callback is invoked for all pages in the viewport
     * on a frame-by-frame basis.
     * For example, when there are two pages whose subscripts are 0 and 1 in the viewport, two callbacks whose indexes
     * are 0 and 1 are invoked in each frame.
     * 4. When the </b>swipeByGroup</b> parameter of the </b>displayCount</b> attribute is set to </b>true</b>,
     * the callback is invoked for all pages in a group if any page in the group is within the viewport.
     * When the event callback occurs, the union type in the {@link Keels_ArkUI_NodeEvent} object is
     * {@link Keels_ArkUI_NodeComponentEvent}.
     * {@link Keels_ArkUI_NodeComponentEvent} contains four parameters:
     * <b>Keels_ArkUI_NodeComponentEvent.data[0].i32</b>: index of the swiper component, which is the same as the index
     * in the <b>onChange</b> event. <b>Keels_ArkUI_NodeComponentEvent.data[1].i32</b>: index of a page in the viewport.
     * <b>Keels_ArkUI_NodeComponentEvent.data[2].f32</b>: position of the page relative to the start position of the
     * swiper main axis (start position of the page corresponding to <b>selectedIndex</b>).
     * <b>Keels_ArkUI_NodeComponentEvent.data[3].f32</b>: length of the page in the main axis direction.
     */
    KEELS_NODE_SWIPER_EVENT_ON_CONTENT_DID_SCROLL,

    /**
     * @brief Defines the event triggered when the <b>KEELS_ARKUI_NODE_SCROLL</b> component scrolls.
     *
     * Notes for triggering the event:
     * 1. This event is triggered when scrolling is started by the <b>KEELS_ARKUI_NODE_SCROLL</b> component or other
     * input settings, such as keyboard and mouse operations.
     * 2. Scrolling can be initiated by calling the controller API.
     * 3. The out-of-bounds bounce effect is supported.
     * When the event callback occurs, the union type in the {@link Keels_ArkUI_NodeEvent} object is
     * {@link Keels_ArkUI_NodeComponentEvent}.
     * {@link Keels_ArkUI_NodeComponentEvent} contains two parameters:
     * <b>Keels_ArkUI_NodeComponentEvent.data[0].f32</b>: horizontal scrolling offset.
     * <b>Keels_ArkUI_NodeComponentEvent.data[1].f32</b>: vertical scrolling offset.
     */
    KEELS_NODE_SCROLL_EVENT_ON_SCROLL = KEELS_MAX_NODE_SCOPE_NUM * KEELS_ARKUI_NODE_SCROLL,
    /**
     * @brief Defines the event triggered when each frame scrolling starts in the <b>KEELS_ARKUI_NODE_SCROLL</b>
     * component.
     *
     * Notes for triggering the event:
     * 1. This event is triggered when scrolling is started by the <b>KEELS_ARKUI_NODE_SCROLL</b> component or other
     * input settings, such as keyboard and mouse operations.
     * 2. This event is not triggered when the controller API is called.
     * 3. This event does not support the out-of-bounds bounce effect.
     * When the event callback occurs, the union type in the {@link Keels_ArkUI_NodeEvent} object is
     * {@link Keels_ArkUI_NodeComponentEvent}.
     * {@link Keels_ArkUI_NodeComponentEvent} contains two parameters:
     * <b>Keels_ArkUI_NodeComponentEvent.data[0].f32</b>: amount to scroll by.
     * <b>Keels_ArkUI_NodeComponentEvent.data[1].i32</b>: current scrolling state.
     * <b>::Keels_ArkUI_NodeComponentEvent</b> contains one return value:
     * <b>Keels_ArkUI_NodeComponentEvent.data[0].f32</b>: The event handler can work out the amount by which the
     * component needs to scroll based on the real-world situation and return the result in this parameter.
     */
    KEELS_NODE_SCROLL_EVENT_ON_SCROLL_FRAME_BEGIN,
    /**
     * @brief Defines the event triggered when the container is about to scroll.
     *
     * Notes for triggering the event:
     * 1. This event is triggered when scrolling is started by the <b>KEELS_ARKUI_NODE_SCROLL</b> component or other
     * input settings, such as keyboard and mouse operations.
     * 2. Scrolling can be initiated by calling the controller API.
     * 3. The out-of-bounds bounce effect is supported.
     * When the event callback occurs, the union type in the {@link Keels_ArkUI_NodeEvent} object is
     * {@link Keels_ArkUI_NodeComponentEvent}.
     * {@link Keels_ArkUI_NodeComponentEvent} contains three parameters:
     * <b>Keels_ArkUI_NodeComponentEvent.data[0].f32</b>: scroll offset of each frame, in vp. The offset is positive
     * when the content is scrolled left and negative when the content is scrolled right.
     * <b>Keels_ArkUI_NodeComponentEvent.data[1].f32</b>: scroll offset of each frame, in vp. The offset is positive
     * when the content is scrolled up and negative when the content is scrolled down.
     * <b>Keels_ArkUI_NodeComponentEvent.data[2].i32</b>: current scroll state.
     * The parameter type is {@link Keels_ArkUI_ScrollState}.
     */
    KEELS_NODE_SCROLL_EVENT_ON_WILL_SCROLL,
    /**
     * @brief Defines the event triggered when the container scrolls.
     *
     * Notes for triggering the event:
     * 1. This event is triggered when scrolling is started by the <b>KEELS_ARKUI_NODE_SCROLL</b> component or other
     * input settings, such as keyboard and mouse operations.
     * 2. Scrolling can be initiated by calling the controller API.
     * 3. The out-of-bounds bounce effect is supported.
     * When the event callback occurs, the union type in the {@link Keels_ArkUI_NodeEvent} object is
     * {@link Keels_ArkUI_NodeComponentEvent}.
     * {@link Keels_ArkUI_NodeComponentEvent} contains three parameters:
     * <b>Keels_ArkUI_NodeComponentEvent.data[0].f32</b>: scroll offset of each frame, in vp. The offset is positive
     * when the content is scrolled left and negative when the content is scrolled right.
     * <b>Keels_ArkUI_NodeComponentEvent.data[1].f32</b>: scroll offset of each frame, in vp. The offset is positive
     * when the content is scrolled up and negative when the content is scrolled down.
     * <b>Keels_ArkUI_NodeComponentEvent.data[2].i32</b>: current scroll state. The parameter type is
     * {@link Keels_ArkUI_ScrollState}.
     */
    KEELS_NODE_SCROLL_EVENT_ON_DID_SCROLL,
    /**
     * @brief Defines the event triggered when the container starts scrolling.
     *
     * Notes for triggering the event:
     * 1. This event is triggered when scrolling is started, with support for other input settings, such as keyboard
     * and mouse operations.
     * 2. This event is triggered when the controller API is called, accompanied by a transition animation.
     * When the event callback occurs, the union type in the {@link Keels_ArkUI_NodeEvent} object is
     * {@link Keels_ArkUI_NodeComponentEvent}.
     * {@link Keels_ArkUI_NodeComponentEvent} does not contain parameters.
     */
    KEELS_NODE_SCROLL_EVENT_ON_SCROLL_START,
    /**
     * @brief Defines the event triggered when scrolling of the <b>KEELS_ARKUI_NODE_SCROLL</b> component stops.
     *
     * Notes for triggering the event:
     * 1. This event is triggered when scrolling is stopped by the <b>KEELS_ARKUI_NODE_SCROLL</b> component or other
     * input settings, such as keyboard and mouse operations.
     * 2. This event is triggered when the controller API is called, accompanied by a transition animation.
     * When the event callback occurs, the union type in the {@link Keels_ArkUI_NodeEvent} object is
     * {@link Keels_ArkUI_NodeComponentEvent}.
     * {@link Keels_ArkUI_NodeComponentEvent} does not contain parameters.
     */
    KEELS_NODE_SCROLL_EVENT_ON_SCROLL_STOP,
    /**
     * @brief Defines the event triggered when scrolling of the <b>KEELS_ARKUI_NODE_SCROLL</b> component reaches
     * one of the edges.
     *
     * Notes for triggering the event:
     * 1. This event is triggered when scrolling reaches the edge after being started by the
     * <b>KEELS_ARKUI_NODE_SCROLL</b> component or other input settings, such as keyboard and mouse operations.
     * 2. Scrolling can be initiated by calling the controller API.
     * 3. The out-of-bounds bounce effect is supported.
     * When the event callback occurs, the union type in the {@link Keels_ArkUI_NodeEvent} object is
     * {@link Keels_ArkUI_NodeComponentEvent}.
     * {@link Keels_ArkUI_NodeComponentEvent} contains one parameter.
     * <b>Keels_ArkUI_NodeComponentEvent.data[0].i32</b>: edge (top, bottom, left, or right) that the scrolling reaches.
     */
    KEELS_NODE_SCROLL_EVENT_ON_SCROLL_EDGE,
    /**
     * @brief Define that a callback is triggered
     * when the scrolling container component reaches the start position.
     * Condition for triggering the event:
     * Triggered when the component reaches the start position.
     * When the event callback occurs, the union type in the {@Link Keels_ArkUI_NodeEvent} object is
     * {@Link Keels_ArkUI_NodeComponentEvent}.
     * {@Link Keels_ArkUI_NodeComponentEvent} contains no parameters.
     */
    KEELS_NODE_SCROLL_EVENT_ON_REACH_START,
    /**
     * @brief Define that a callback is triggered when the scrolling container component ends.
     * Condition for triggering the event:
     * Triggered when the component reaches the end.
     * When the event callback occurs, the union type in the {@Link Keels_ArkUI_NodeEvent} object is
     * {@Link Keels_ArkUI_NodeComponentEvent}.
     * {@Link Keels_ArkUI_NodeComponentEvent} contains no parameters.
     */
    KEELS_NODE_SCROLL_EVENT_ON_REACH_END,

    /**
     * @brief Defines the event triggered when a child component enters or leaves the list display area.
     *
     * Notes for triggering the event:
     * This event is triggered once when the list is initialized and when the index of the first child component or the
     * next child component in the list display area changes.
     * When the event callback occurs, the union type in the {@link Keels_ArkUI_NodeEvent} object is
     * {@link Keels_ArkUI_NodeComponentEvent}.
     * {@link Keels_ArkUI_NodeComponentEvent} contains three parameters:
     * <b>Keels_ArkUI_NodeComponentEvent.data[0].i32</b>: index of the first child component in the list display area.
     * <b>Keels_ArkUI_NodeComponentEvent.data[1].i32</b>: index of the last child component in the list display area.
     * <b>Keels_ArkUI_NodeComponentEvent.data[2].i32</b>: index of the center child component in the list display area.
     */
    KEELS_NODE_LIST_ON_SCROLL_INDEX = KEELS_MAX_NODE_SCOPE_NUM * KEELS_ARKUI_NODE_LIST,
    /**
     * @brief Defines the event triggered when the list is about to scroll.
     *
     * Notes for triggering the event:
     * 1. This event is triggered when scrolling is started by the <b>KEELS_ARKUI_NODE_SCROLL</b> component or other
     * input settings, such as keyboard and mouse operations.
     * 2. Scrolling can be initiated by calling the controller API.
     * 3. The out-of-bounds bounce effect is supported.
     * When the event callback occurs, the union type in the {@link Keels_ArkUI_NodeEvent} object is
     * {@link Keels_ArkUI_NodeComponentEvent}.
     * {@link Keels_ArkUI_NodeComponentEvent} contains two parameters:
     * <b>Keels_ArkUI_NodeComponentEvent.data[0].f32</b>: scroll offset of each frame. The offset is positive when the
     * list is scrolled up and negative when the list is scrolled down.
     * <b>Keels_ArkUI_NodeComponentEvent.data[1].i32</b>: current scroll state.
     */
    KEELS_NODE_LIST_ON_WILL_SCROLL,
    /**
     * @brief Defines the event triggered when the list scrolls.
     *
     * Notes for triggering the event:
     * 1. This event is triggered when scrolling is started by the <b>KEELS_ARKUI_NODE_SCROLL</b> component or other
     * input settings, such as keyboard and mouse operations.
     * 2. Scrolling can be initiated by calling the controller API.
     * 3. The out-of-bounds bounce effect is supported.
     * When the event callback occurs, the union type in the {@link Keels_ArkUI_NodeEvent} object is {@link
     * Keels_ArkUI_NodeComponentEvent}.
     * {@link Keels_ArkUI_NodeComponentEvent} contains two parameters:
     * <b>Keels_ArkUI_NodeComponentEvent.data[0].f32</b>: scroll offset of each frame. The offset is positive when the
     * list is scrolled up and negative when the list is scrolled down.
     * <b>Keels_ArkUI_NodeComponentEvent.data[1].i32</b>: current scroll state.
     */
    KEELS_NODE_LIST_ON_DID_SCROLL,
    /**
     * @brief Defines the event triggered when the refresh state of the <b>KEELS_ARKUI_NODE_REFRESH</b> object changes.
     *
     * When the event callback occurs, the union type in the {@link Keels_ArkUI_NodeEvent} object is
     * {@link Keels_ArkUI_NodeComponentEvent}.
     * {@link Keels_ArkUI_NodeComponentEvent} contains one parameter:
     * <b>Keels_ArkUI_NodeComponentEvent.data[0].i32</b>: refresh state.
     */
    KEELS_NODE_REFRESH_STATE_CHANGE = KEELS_MAX_NODE_SCOPE_NUM * KEELS_ARKUI_NODE_REFRESH,
    /**
     * @brief Defines the event triggered when the <b>KEELS_ARKUI_NODE_REFRESH</b> object enters the refresh state.
     *
     * When the event callback occurs, the union type in the {@link Keels_ArkUI_NodeEvent} object is
     * {@link Keels_ArkUI_NodeComponentEvent}.
     * {@link Keels_ArkUI_NodeComponentEvent} does not contain parameters:
     */
    KEELS_NODE_REFRESH_ON_REFRESH,
    /**
     * @brief Defines the event triggered when the pull-down distance of <b>KEELS_ARKUI_NODE_REFRESH</b> changes.
     *
     * When the event callback occurs, the union type in the {@link Keels_ArkUI_NodeEvent} object is
     * {@link Keels_ArkUI_NodeComponentEvent}.
     * {@link Keels_ArkUI_NodeComponentEvent} contains one parameter:
     * <b>Keels_ArkUI_NodeComponentEvent.data[0].f32</b>: pull-down distance.
     */
    KEELS_NODE_REFRESH_ON_OFFSET_CHANGE = 1009002,

    /**
     * @brief Defines the event triggered when the <b>KEELS_ARKUI_NODE_SCROLL</b> component is about to scroll.
     *
     * Notes for triggering the event:
     * 1. This event is triggered when scrolling is started by the <b>KEELS_ARKUI_NODE_SCROLL</b> component or other
     * input settings, such as keyboard and mouse operations.
     * 2. Scrolling can be initiated by calling the controller API.
     * 3. The out-of-bounds bounce effect is supported.
     * When the event callback occurs, the union type in the {@link Keels_ArkUI_NodeEvent} object is
     * {@link Keels_ArkUI_NodeComponentEvent}.
     * {@link Keels_ArkUI_NodeComponentEvent} contains two parameters:
     * <b>Keels_ArkUI_NodeComponentEvent.data[0].f32</b>: scroll offset of each frame. The offset is positive when the
     * component is scrolled up and negative when the component is scrolled down.
     * <b>Keels_ArkUI_NodeComponentEvent.data[1].i32</b>: current scroll state.
     */
    KEELS_NODE_ON_WILL_SCROLL = KEELS_MAX_NODE_SCOPE_NUM * KEELS_ARKUI_NODE_WATER_FLOW,
    /**
     * @brief Defines the event triggered when the water flow container scrolls.
     *
     * Notes for triggering the event:
     * 1. This event is triggered when scrolling is started by the <b>KEELS_ARKUI_NODE_SCROLL</b> component or other
     * input settings, such as keyboard and mouse operations.
     * 2. Scrolling can be initiated by calling the controller API.
     * 3. The out-of-bounds bounce effect is supported.
     * When the event callback occurs, the union type in the {@link Keels_ArkUI_NodeEvent} object is
     * {@link Keels_ArkUI_NodeComponentEvent}.
     * {@link Keels_ArkUI_NodeComponentEvent} contains two parameters:
     * <b>Keels_ArkUI_NodeComponentEvent.data[0].f32</b>: scroll offset of each frame. The offset is positive when the
     * content is scrolled up and negative when the content is scrolled down.
     * <b>Keels_ArkUI_NodeComponentEvent.data[1].i32</b>: current scroll state.
     */
    KEELS_NODE_WATER_FLOW_ON_DID_SCROLL,
    /**
     * @brief Defines the enumerated values of the event triggered,
     * when the subcomponent of the start position or end position displayed in the current waterfall changes.
     * Condition for triggering the event:
     * This event is triggered when the index value of the first or last subcomponent
     * in the waterfall display area changes.
     * When the event callback occurs, the union type in the {@Link Keels_ArkUI_NodeEvent} object is
     * {@Link Keels_ArkUI_NodeComponentEvent}.
     * {@Link Keels_ArkUI_NodeComponentEvent} contains three parameters:
     * Keels_ArkUI_NodeComponentEvent.data[0].i32: The index value of
     * the start position of the currently displayed WaterFlow.
     * Keels_ArkUI_NodeComponentEvent.data[1].i32: The index value of
     * the end position of the currently displayed waterfall.
     */
    KEELS_NODE_WATER_FLOW_ON_SCROLL_INDEX,

    /**
     * @brief 定义帧动画开始的状态回调。
     *
     * 触发该事件的条件：
     * 1、帧动画开始播放时。
     * 事件回调发生时，事件参数{@link Keels_ArkUI_NodeEvent}对象中的联合体类型为{@link Keels_ArkUI_NodeComponentEvent}。
     * {@link Keels_ArkUI_NodeComponentEvent}中不包含参数。
     *
     */
    KEELS_NODE_IMAGE_ANIMATOR_EVENT_ON_START = KEELS_MAX_NODE_SCOPE_NUM * KEELS_ARKUI_NODE_IMAGE_ANIMATOR,
    /**
     * @brief 定义帧动画播放暂停时的状态回调。
     *
     * 触发该事件的条件：
     * 1、帧动画暂停播放时。
     * 事件回调发生时，事件参数{@link Keels_ArkUI_NodeEvent}对象中的联合体类型为{@link Keels_ArkUI_NodeComponentEvent}。
     * {@link Keels_ArkUI_NodeComponentEvent}中不包含参数。
     *
     */
    KEELS_NODE_IMAGE_ANIMATOR_EVENT_ON_PAUSE = 19001,
    /**
     * @brief 定义帧动画c重复播放时的状态回调。
     *
     * 触发该事件的条件：
     * 1、帧动画重复播放时。
     * 事件回调发生时，事件参数{@link Keels_ArkUI_NodeEvent}对象中的联合体类型为{@link Keels_ArkUI_NodeComponentEvent}。
     * {@link Keels_ArkUI_NodeComponentEvent}中不包含参数。
     *
     */
    KEELS_NODE_IMAGE_ANIMATOR_EVENT_ON_REPEAT = 19002,
    /**
     * @brief 定义帧动画返回最初状态时的状态回调。
     *
     * 触发该事件的条件：
     * 1、帧动画返回最初状态时。
     * 事件回调发生时，事件参数{@link Keels_ArkUI_NodeEvent}对象中的联合体类型为{@link Keels_ArkUI_NodeComponentEvent}。
     * {@link Keels_ArkUI_NodeComponentEvent}中不包含参数。
     *
     */
    KEELS_NODE_IMAGE_ANIMATOR_EVENT_ON_CANCEL = 19003,
    /**
     * @brief 定义帧动画播放完成时或者停止播放时的状态回调。
     *
     * 触发该事件的条件：
     * 1、帧动画播放完成时或停止播放时。
     * 事件回调发生时，事件参数{@link Keels_ArkUI_NodeEvent}对象中的联合体类型为{@link Keels_ArkUI_NodeComponentEvent}。
     * {@link Keels_ArkUI_NodeComponentEvent}中不包含参数。
     *
     */
    KEELS_NODE_IMAGE_ANIMATOR_EVENT_ON_FINISH = 19004,
} Keels_ArkUI_NodeEventType;

/**
 * @brief Defines the common structure type of a component event.
 *
 * @since 12
 */
typedef struct Keels_ArkUI_NodeEvent Keels_ArkUI_NodeEvent;

/**
 * @brief Obtains the type of a component event.
 *
 * @param event Indicates the pointer to the component event.
 * @return Returns the type of the component event.
 * @since 12
 */
KEELS_EXPORT Keels_ArkUI_NodeEventType Keels_ArkUI_NodeEvent_GetEventType(Keels_ArkUI_NodeEvent* event);

/**
 * @brief Obtains the custom ID of a component event.
 *
 * The event ID is passed in as a parameter when the {@link registerNodeEvent} function is called and can be applied
 * to the dispatch logic of the same event entry function {@link registerNodeEventReceiver}.
 *
 * @param event Indicates the pointer to the component event.
 * @return Returns the custom ID of the component event.
 * @since 12
 */
KEELS_EXPORT int32_t Keels_ArkUI_NodeEvent_GetTargetId(Keels_ArkUI_NodeEvent* event);

/**
 * @brief Obtains the component object that triggers a component event.
 *
 * @param event Indicates the pointer to the component event.
 * @return Returns the component object that triggers the component event.
 * @since 12
 */
KEELS_EXPORT Keels_ArkUI_NodeHandle Keels_ArkUI_NodeEvent_GetNodeHandle(Keels_ArkUI_NodeEvent* event);

/**
 * @brief Obtains input event (for example, touch event) data for a component event.
 *
 * @param event Indicates the pointer to the component event.
 * @return Returns the pointer to the input event data.
 * @since 12
 */
Keels_ArkUI_UIInputEvent* Keels_ArkUI_NodeEvent_GetInputEvent(Keels_ArkUI_NodeEvent* event);

/**
 * @brief Obtains the numerical data in a component event.
 *
 * @param event Indicates the pointer to the component event.
 * @return Returns the pointer to the numerical data.
 * @since 12
 */
KEELS_EXPORT Keels_ArkUI_NodeComponentEvent* Keels_ArkUI_NodeEvent_GetNodeComponentEvent(Keels_ArkUI_NodeEvent* event);

/**
 * @brief Obtains the string data in a component event.
 *
 * @param event Indicates the pointer to the component event.
 * @return Returns the pointer to the string data.
 * @since 12
 */
Keels_ArkUI_StringAsyncEvent* Keels_ArkUI_NodeEvent_GetStringAsyncEvent(Keels_ArkUI_NodeEvent* event);

/**
 * @brief Obtains the custom data in a component event.
 *
 * This parameter is passed in {@link registerNodeEvent} and can be applied to the service logic when the event
 * is triggered.
 *
 * @param event Indicates the pointer to the component event.
 * @return Returns the pointer to the custom data.
 * @since 12
 */
void* Keels_ArkUI_NodeEvent_GetUserData(Keels_ArkUI_NodeEvent* event);

/**
 * @brief 获取组件回调事件的数字类型参数。
 *
 * @param event 组件事件指针。
 * @param index 返回值索引。
 * @param value 具体返回值。
 * @return 错误码。
 *         {@link KEELS_ARKUI_ERROR_CODE_NO_ERROR} 成功。
 *         {@link KEELS_ARKUI_ERROR_CODE_NODE_EVENT_PARAM_INVALID} 组件事件中参数长度超限。
 *         {@link KEELS_ARKUI_ERROR_CODE_NODE_EVENT_NO_RETURN} 组件事件不支持返回值。
 * @since 12
 */
int32_t Keels_ArkUI_NodeEvent_GetNumberValue(
    Keels_ArkUI_NodeEvent* event, int32_t index, Keels_ArkUI_NumberValue* value);

/**
 * @brief 获取组件回调事件的字符串类型参数，字符串数据仅在事件回调过程中有效，需要在事件回调外使用建议进行额外拷贝处理。
 *
 * @param event 组件事件指针。
 * @param index 返回值索引。
 * @param string 字符串数组的指针。
 * @param stringSize 字符串数组的长度。
 * @return 错误码。
 *         {@link KEELS_ARKUI_ERROR_CODE_NO_ERROR} 成功。
 *         {@link KEELS_ARKUI_ERROR_CODE_NODE_EVENT_PARAM_INDEX_OUT_OF_RANGE} 组件事件中参数长度超限。
 *         {@link KEELS_ARKUI_ERROR_CODE_NODE_EVENT_PARAM_INVALID} 组件事件中不存在该数据。
 * @since 12
 */
int32_t Keels_ArkUI_NodeEvent_GetStringValue(
    Keels_ArkUI_NodeEvent* event, int32_t index, char** string, int32_t* stringSize);

/**
 * @brief 设置组件回调事件的返回值。
 *
 * @param event 组件事件指针。
 * @param value 事件数字类型数组。
 * @param size 数组长度。
 * @return 错误码。
 *         {@link KEELS_ARKUI_ERROR_CODE_NO_ERROR} 成功。
 *         {@link KEELS_ARKUI_ERROR_CODE_NODE_EVENT_NO_RETURN} 组件事件不支持返回值。
 * @since 12
 */
int32_t Keels_ArkUI_NodeEvent_SetReturnNumberValue(
    Keels_ArkUI_NodeEvent* event, Keels_ArkUI_NumberValue* value, int32_t size);

/**
 * @brief Defines the dirty area flag passed in the <b>::markDirty</b> API.
 *
 * @since 12
 */
typedef enum {
    /**
     * @brief Remeasure.
     *
     * When this type of flag is specified, re-layout is triggered by default.
     */
    KEELS_NODE_NEED_MEASURE = 1,

    /** Re-layout. */
    KEELS_NODE_NEED_LAYOUT,
    /** Re-rendering. */
    KEELS_NODE_NEED_RENDER,
} Keels_ArkUI_NodeDirtyFlag;

/**
 * @brief Defines the custom component event type.
 *
 * @since 12
 */
typedef enum {
    /** Measure type. */
    KEELS_ARKUI_NODE_CUSTOM_EVENT_ON_MEASURE = 1 << 0,
    /** Layout type. */
    KEELS_ARKUI_NODE_CUSTOM_EVENT_ON_LAYOUT = 1 << 1,
    /** Draw type. */
    KEELS_ARKUI_NODE_CUSTOM_EVENT_ON_DRAW = 1 << 2,
    /** Foreground type. */
    KEELS_ARKUI_NODE_CUSTOM_EVENT_ON_FOREGROUND_DRAW = 1 << 3,
    /** Overlay type. */
    KEELS_ARKUI_NODE_CUSTOM_EVENT_ON_OVERLAY_DRAW = 1 << 4,
} Keels_ArkUI_NodeCustomEventType;

/**
 * @brief Defines the general structure of a custom component event.
 *
 * @since 12
 */
typedef struct Keels_ArkUI_NodeCustomEvent Keels_ArkUI_NodeCustomEvent;

/**
 * @brief Defines the component adapter, which is used for lazy loading of elements of scrollable components.
 *
 * @since 12
 */
typedef struct Keels_ArkUI_NodeAdapter* Keels_ArkUI_NodeAdapterHandle;

/**
 * @brief Defines the component adapter event.
 *
 * @since 12
 */
typedef struct Keels_ArkUI_NodeAdapterEvent Keels_ArkUI_NodeAdapterEvent;

/**
 * @brief Enumerates component adapter events.
 *
 * @since 12
 */
typedef enum {
    /** This event occurs when the component is attached to the adapter. */
    KEELS_NODE_ADAPTER_EVENT_WILL_ATTACH_TO_NODE = 1,
    /** This event occurs when the component is detached from the adapter. */
    KEELS_NODE_ADAPTER_EVENT_WILL_DETACH_FROM_NODE = 2,
    /** This event occurs when the adapter obtains the unique ID of the new element to add. */
    KEELS_NODE_ADAPTER_EVENT_ON_GET_NODE_ID = 3,
    /** This event occurs when the adapter obtains the content of the new element to add. */
    KEELS_NODE_ADAPTER_EVENT_ON_ADD_NODE_TO_ADAPTER = 4,
    /** This event occurs when the adapter removes an element. */
    KEELS_NODE_ADAPTER_EVENT_ON_REMOVE_NODE_FROM_ADAPTER = 5,
} Keels_ArkUI_NodeAdapterEventType;

/**
 * @brief Creates a component adapter.
 *
 * @since 12
 */
KEELS_EXPORT Keels_ArkUI_NodeAdapterHandle Keels_ArkUI_NodeAdapter_Create(void);

/**
 * @brief Destroys a component adapter.
 *
 * @param handle Indicates the target component adapter.
 * @since 12
 */
KEELS_EXPORT void Keels_ArkUI_NodeAdapter_Dispose(Keels_ArkUI_NodeAdapterHandle handle);

/**
 * @brief Sets the total number of elements in the specified adapter.
 *
 * @param handle Indicates the target component adapter.
 * @param size Indicates the number of elements.
 * @return Returns the error code.
 *         Returns {@link KEELS_ARKUI_ERROR_CODE_NO_ERROR} if the operation is successful.
 *         Returns {@link KEELS_ARKUI_ERROR_CODE_PARAM_INVALID} if a parameter error occurs.
 * @since 12
 */
KEELS_EXPORT int32_t Keels_ArkUI_NodeAdapter_SetTotalNodeCount(Keels_ArkUI_NodeAdapterHandle handle, uint32_t size);

/**
 * @brief Obtains the total number of elements in the specified adapter.
 *
 * @param handle Indicates the target component adapter.
 * @return Returns the total number of elements in the adapter.
 * @since 12
 */
uint32_t Keels_ArkUI_NodeAdapter_GetTotalNodeCount(Keels_ArkUI_NodeAdapterHandle handle);

/**
 * @brief Registers an event callback for the adapter.
 *
 * @param handle Indicates the target component adapter.
 * @param userData Indicates custom data.
 * @param receiver Indicates the event receiver callback.
 * @return Returns the error code.
 *         Returns {@link KEELS_ARKUI_ERROR_CODE_NO_ERROR} if the operation is successful.
 *         Returns {@link KEELS_ARKUI_ERROR_CODE_PARAM_INVALID} if a parameter error occurs.
 * @since 12
 */
KEELS_EXPORT int32_t Keels_ArkUI_NodeAdapter_RegisterEventReceiver(
    Keels_ArkUI_NodeAdapterHandle handle, void* userData, void (*receiver)(Keels_ArkUI_NodeAdapterEvent* event));

/**
 * @brief Deregisters an event callback for the adapter.
 *
 * @param handle Indicates the target component adapter.
 * @since 12
 */
KEELS_EXPORT void Keels_ArkUI_NodeAdapter_UnregisterEventReceiver(Keels_ArkUI_NodeAdapterHandle handle);

/**
 * @brief Instructs the specified adapter to reload all elements.
 *
 * @param handle Indicates the target component adapter.
 * @return Returns the error code.
 *         Returns {@link KEELS_ARKUI_ERROR_CODE_NO_ERROR} if the operation is successful.
 *         Returns {@link KEELS_ARKUI_ERROR_CODE_PARAM_INVALID} if a parameter error occurs.
 * @since 12
 */
int32_t Keels_ArkUI_NodeAdapter_ReloadAllItems(Keels_ArkUI_NodeAdapterHandle handle);

/**
 * @brief Instructs the specified adapter to reload certain elements.
 *
 * @param handle Indicates the target component adapter.
 * @param startPosition Indicates the start position of the elements to reload.
 * @param itemCount Indicates the number of the elements to reload.
 * @return Returns the error code.
 *         Returns {@link KEELS_ARKUI_ERROR_CODE_NO_ERROR} if the operation is successful.
 *         Returns {@link KEELS_ARKUI_ERROR_CODE_PARAM_INVALID} if a parameter error occurs.
 * @since 12
 */
int32_t Keels_ArkUI_NodeAdapter_ReloadItem(
    Keels_ArkUI_NodeAdapterHandle handle, uint32_t startPosition, uint32_t itemCount);

/**
 * @brief Instructs the specified adapter to remove certain elements.
 *
 * @param handle Indicates the target component adapter.
 * @param startPosition Indicates the start position of the elements to remove.
 * @param itemCount Indicates the number of the elements to remove.
 * @return Returns the error code.
 *         Returns {@link KEELS_ARKUI_ERROR_CODE_NO_ERROR} if the operation is successful.
 *         Returns {@link KEELS_ARKUI_ERROR_CODE_PARAM_INVALID} if a parameter error occurs.
 * @since 12
 */
int32_t Keels_ArkUI_NodeAdapter_RemoveItem(
    Keels_ArkUI_NodeAdapterHandle handle, uint32_t startPosition, uint32_t itemCount);

/**
 * @brief Instructs the specified adapter to insert certain elements.
 *
 * @param handle Indicates the target component adapter.
 * @param startPosition Indicates the start position of the elements to insert.
 * @param itemCount Indicates the number of the elements to insert.
 * @return Returns the error code.
 *         Returns {@link KEELS_ARKUI_ERROR_CODE_NO_ERROR} if the operation is successful.
 *         Returns {@link KEELS_ARKUI_ERROR_CODE_PARAM_INVALID} if a parameter error occurs.
 * @since 12
 */
int32_t Keels_ArkUI_NodeAdapter_InsertItem(
    Keels_ArkUI_NodeAdapterHandle handle, uint32_t startPosition, uint32_t itemCount);

/**
 * @brief Instructs the specified adapter to move certain elements.
 *
 * @param handle Indicates the target component adapter.
 * @param from Indicates the start position of the elements to move.
 * @param to Indicates the end position of the elements to move.
 * @return Returns the error code.
 *         Returns {@link KEELS_ARKUI_ERROR_CODE_NO_ERROR} if the operation is successful.
 *         Returns {@link KEELS_ARKUI_ERROR_CODE_PARAM_INVALID} if a parameter error occurs.
 * @since 12
 */
int32_t Keels_ArkUI_NodeAdapter_MoveItem(Keels_ArkUI_NodeAdapterHandle handle, uint32_t from, uint32_t to);

/**
 * @brief Obtains all elements stored in the specified adapter.
 *
 * This API returns the pointer to the array of the elements. You need to manually release the memory data
 * to which the pointer points.
 *
 * @param handle Indicates the target component adapter.
 * @param items Indicates the pointer to the array of the elements in the adapter.
 * @param size Indicates the number of elements.
 * @return Returns the error code.
 *         Returns {@link KEELS_ARKUI_ERROR_CODE_NO_ERROR} if the operation is successful.
 *         Returns {@link KEELS_ARKUI_ERROR_CODE_PARAM_INVALID} if a parameter error occurs.
 * @since 12
 */
int32_t Keels_ArkUI_NodeAdapter_GetAllItems(
    Keels_ArkUI_NodeAdapterHandle handle, Keels_ArkUI_NodeHandle** items, uint32_t* size);

/**
 * @brief Obtains the custom data passed in during registration of the specified event.
 *
 * @param event Indicates the target adapter event.
 * @since 12
 */
KEELS_EXPORT void* Keels_ArkUI_NodeAdapterEvent_GetUserData(Keels_ArkUI_NodeAdapterEvent* event);

/**
 * @brief Obtains the event type.
 *
 * @param event Indicates the target adapter event.
 * @return Returns the event type.
 * @since 12
 */
KEELS_EXPORT Keels_ArkUI_NodeAdapterEventType Keels_ArkUI_NodeAdapterEvent_GetType(Keels_ArkUI_NodeAdapterEvent* event);

/**
 * @brief Obtains the element to be removed for the event to be destroyed.
 *
 * @param event Indicates the target adapter event.
 * @return Returns the element to be removed.
 * @since 12
 */
Keels_ArkUI_NodeHandle Keels_ArkUI_NodeAdapterEvent_GetRemovedNode(Keels_ArkUI_NodeAdapterEvent* event);

/**
 * @brief Obtains the index of the element to be operated for the specified adapter event.
 *
 * @param event Indicates the target adapter event.
 * @return Returns the index of the element.
 * @since 12
 */
KEELS_EXPORT uint32_t Keels_ArkUI_NodeAdapterEvent_GetItemIndex(Keels_ArkUI_NodeAdapterEvent* event);

/**
 * @brief Obtains the scrollable container node that uses the specified adapter.
 *
 * @param event Indicates the target adapter event.
 * @return Returns the error code.
 *         Returns {@link KEELS_ARKUI_ERROR_CODE_NO_ERROR} if the operation is successful.
 *         Returns {@link KEELS_ARKUI_ERROR_CODE_PARAM_INVALID} if a parameter error occurs.
 * @since 12
 */
Keels_ArkUI_NodeHandle Keels_ArkUI_NodeAdapterEvent_GetHostNode(Keels_ArkUI_NodeAdapterEvent* event);

/**
 * @brief Sets the component to be added to the specified adapter.
 *
 * @param event Indicates the target adapter event.
 * @param node Indicates the component to be added.
 * @return Returns the error code.
 *         Returns {@link KEELS_ARKUI_ERROR_CODE_NO_ERROR} if the operation is successful.
 *         Returns {@link KEELS_ARKUI_ERROR_CODE_PARAM_INVALID} if a parameter error occurs.
 * @since 12
 */
KEELS_EXPORT int32_t Keels_ArkUI_NodeAdapterEvent_SetItem(
    Keels_ArkUI_NodeAdapterEvent* event, Keels_ArkUI_NodeHandle node);

/**
 * @brief Sets the component ID to be generated.
 *
 * @param event Indicates the target adapter event.
 * @param id Indicates the component ID to set.
 * @return Returns the error code.
 *         Returns {@link KEELS_ARKUI_ERROR_CODE_NO_ERROR} if the operation is successful.
 *         Returns {@link KEELS_ARKUI_ERROR_CODE_PARAM_INVALID} if a parameter error occurs.
 * @since 12
 */
KEELS_EXPORT int32_t Keels_ArkUI_NodeAdapterEvent_SetNodeId(Keels_ArkUI_NodeAdapterEvent* event, int32_t id);

/**
 * @brief Declares a collection of native node APIs provided by ArkUI.
 *
 * The APIs related to the native node must be called in the main thread.
 *
 * @version 1
 * @since 12
 */
typedef struct {
    /** Struct version. */
    int32_t version;

    /**
     * @brief Creates a component based on {@link Keels_ArkUI_NodeType} and returns the pointer to the created
     * component.
     *
     * @param type Indicates the type of component to create.
     * @return Returns the pointer to the created component. If the component fails to be created, NULL is returned.
     */
    Keels_ArkUI_NodeHandle (*createNode)(Keels_ArkUI_NodeType type);

    /**
     * @brief Destroys the component to which the specified pointer points.
     *
     * @param node Indicates the pointer.
     */
    void (*disposeNode)(Keels_ArkUI_NodeHandle node);

    /**
     * @brief Adds a component to a parent node.
     *
     * @param parent Indicates the pointer to the parent node.
     * @param child Indicates the pointer to the child node.
     * @return Returns the error code.
     *         Returns {@link KEELS_ARKUI_ERROR_CODE_NO_ERROR} if the operation is successful.
     *         Returns {@link KEELS_ARKUI_ERROR_CODE_PARAM_INVALID} if a parameter error occurs.
     *         Returns {@link KEELS_ARKUI_ERROR_CODE_NOT_SUPPROTED_FOR_ARKTS_NODE} if the following operations are not
     * allowed on BuilderNode generated nodes: setting or resetting attributes, setting events, or adding or editing
     * subnodes.
     */
    int32_t (*addChild)(Keels_ArkUI_NodeHandle parent, Keels_ArkUI_NodeHandle child);

    /**
     * @brief Removes a component from its parent node.
     *
     * @param parent Indicates the pointer to the parent node.
     * @param child Indicates the pointer to the child node.
     * @return Returns the error code.
     *         Returns {@link KEELS_ARKUI_ERROR_CODE_NO_ERROR} if the operation is successful.
     *         Returns {@link KEELS_ARKUI_ERROR_CODE_PARAM_INVALID} if a parameter error occurs.
     *         Returns {@link KEELS_ARKUI_ERROR_CODE_NOT_SUPPROTED_FOR_ARKTS_NODE} if the following operations are not
     * allowed on BuilderNode generated nodes: setting or resetting attributes, setting events, or adding or editing
     * subnodes.
     */
    int32_t (*removeChild)(Keels_ArkUI_NodeHandle parent, Keels_ArkUI_NodeHandle child);

    /**
     * @brief Inserts a component to a parent node after the specified <b>sibling</b> node.
     *
     * @param parent Indicates the pointer to the parent node.
     * @param child Indicates the pointer to the child node.
     * @param sibling Indicates the pointer to the sibling node after which the target node is to be inserted.
     * If the value is null, the node is inserted at the start of the parent node.
     * @return Returns the error code.
     *         Returns {@link KEELS_ARKUI_ERROR_CODE_NO_ERROR} if the operation is successful.
     *         Returns {@link KEELS_ARKUI_ERROR_CODE_PARAM_INVALID} if a parameter error occurs.
     *         Returns {@link KEELS_ARKUI_ERROR_CODE_NOT_SUPPROTED_FOR_ARKTS_NODE} if the following operations are not
     * allowed on BuilderNode generated nodes: setting or resetting attributes, setting events, or adding or editing
     * subnodes.
     */
    int32_t (*insertChildAfter)(
        Keels_ArkUI_NodeHandle parent, Keels_ArkUI_NodeHandle child, Keels_ArkUI_NodeHandle sibling);

    /**
     * @brief Inserts a component to a parent node before the specified <b>sibling</b> node.
     *
     * @param parent Indicates the pointer to the parent node.
     * @param child Indicates the pointer to the child node.
     * @param sibling Indicates the pointer to the sibling node before which the target node is to be inserted.
     * If the value is null, the node is inserted at the end of the parent node.
     * @return Returns the error code.
     *         Returns {@link KEELS_ARKUI_ERROR_CODE_NO_ERROR} if the operation is successful.
     *         Returns {@link KEELS_ARKUI_ERROR_CODE_PARAM_INVALID} if a parameter error occurs.
     *         Returns {@link KEELS_ARKUI_ERROR_CODE_NOT_SUPPROTED_FOR_ARKTS_NODE} if the following operations are not
     * allowed on BuilderNode generated nodes: setting or resetting attributes, setting events, or adding or editing
     * subnodes.
     */
    int32_t (*insertChildBefore)(
        Keels_ArkUI_NodeHandle parent, Keels_ArkUI_NodeHandle child, Keels_ArkUI_NodeHandle sibling);

    /**
     * @brief Inserts a component to the specified position in a parent node.
     *
     * @param parent Indicates the pointer to the parent node.
     * @param child Indicates the pointer to the child node.
     * @param position Indicates the position to which the target child node is to be inserted. If the value is a
     * negative number or invalid, the node is inserted at the end of the parent node.
     * @return Returns the error code.
     *         Returns {@link KEELS_ARKUI_ERROR_CODE_NO_ERROR} if the operation is successful.
     *         Returns {@link KEELS_ARKUI_ERROR_CODE_PARAM_INVALID} if a parameter error occurs.
     *         Returns {@link KEELS_ARKUI_ERROR_CODE_NOT_SUPPROTED_FOR_ARKTS_NODE} if the following operations are not
     * allowed on BuilderNode generated nodes: setting or resetting attributes, setting events, or adding or editing
     * subnodes.
     */
    int32_t (*insertChildAt)(Keels_ArkUI_NodeHandle parent, Keels_ArkUI_NodeHandle child, int32_t position);

    /**
     * @brief Sets the attribute of a node.
     *
     * @param node Indicates the node whose attribute needs to be set.
     * @param attribute Indicates the type of attribute to set.
     * @param item Indicates the attribute value.
     * @return Returns the error code.
     *         Returns {@link KEELS_ARKUI_ERROR_CODE_NO_ERROR} if the operation is successful.
     *         Returns {@link KEELS_ARKUI_ERROR_CODE_PARAM_INVALID} if a parameter error occurs.
     *         Returns {@link KEELS_ARKUI_ERROR_CODE_ATTRIBUTE_OR_EVENT_NOT_SUPPORTED} if the dynamic implementation
     * library of the native API was not found. Returns {@link KEELS_ARKUI_ERROR_CODE_NOT_SUPPROTED_FOR_ARKTS_NODE} if
     * the following operations are not allowed on BuilderNode generated nodes: setting or resetting attributes, setting
     * events, or adding or editing subnodes.
     */
    int32_t (*setAttribute)(
        Keels_ArkUI_NodeHandle node, Keels_ArkUI_NodeAttributeType attribute, const Keels_ArkUI_AttributeItem* item);

    /**
     * @brief Obtains an attribute.
     *
     * The pointer returned by this API is an internal buffer pointer of the ArkUI framework. As such, you do not need
     * to call <b>delete</b> to release the memory. However, the pointer must be used before this API is called next
     * time. Otherwise, the pointer may be overwritten by other values.
     *
     * @param node Indicates the node whose attribute needs to be obtained.
     * @param attribute Indicates the type of attribute to obtain.
     * @return Returns the attribute value. If the operation fails, a null pointer is returned.
     */
    const Keels_ArkUI_AttributeItem* (*getAttribute)(
        Keels_ArkUI_NodeHandle node, Keels_ArkUI_NodeAttributeType attribute);

    /**
     * @brief Resets an attribute.
     *
     * @param node Indicates the node whose attribute needs to be reset.
     * @param attribute Indicates the type of attribute to reset.
     * @return Returns the error code.
     *         Returns {@link KEELS_ARKUI_ERROR_CODE_NO_ERROR} if the operation is successful.
     *         Returns {@link KEELS_ARKUI_ERROR_CODE_PARAM_INVALID} if a parameter error occurs.
     *         Returns {@link KEELS_ARKUI_ERROR_CODE_ATTRIBUTE_OR_EVENT_NOT_SUPPORTED} if the dynamic implementation
     * library of the native API was not found. Returns {@link KEELS_ARKUI_ERROR_CODE_NOT_SUPPROTED_FOR_ARKTS_NODE} if
     * the following operations are not allowed on BuilderNode generated nodes: setting or resetting attributes, setting
     * events, or adding or editing subnodes.
     */
    int32_t (*resetAttribute)(Keels_ArkUI_NodeHandle node, Keels_ArkUI_NodeAttributeType attribute);

    /**
     * @brief Registers an event for the specified node.
     *
     * @param node Indicates the target node.
     * @param eventType Indicates the type of event to register.
     * @param targetId Indicates the custom event ID, which is passed in the callback of {@link Keels_ArkUI_NodeEvent}
     * when the event is triggered.
     * @param userData Indicates the custom event parameter, which is passed in the callback of {@link
     * Keels_ArkUI_NodeEvent} when the event is triggered.
     * @return Returns the error code.
     *         Returns {@link KEELS_ARKUI_ERROR_CODE_NO_ERROR} if the operation is successful.
     *         Returns {@link KEELS_ARKUI_ERROR_CODE_PARAM_INVALID} if a parameter error occurs.
     *         Returns {@link KEELS_ARKUI_ERROR_CODE_ATTRIBUTE_OR_EVENT_NOT_SUPPORTED} if the dynamic implementation
     * library of the native API was not found. Returns {@link KEELS_ARKUI_ERROR_CODE_NOT_SUPPROTED_FOR_ARKTS_NODE} if
     * the following operations are not allowed on BuilderNode generated nodes: setting or resetting attributes, setting
     * events, or adding or editing subnodes.
     */
    int32_t (*registerNodeEvent)(
        Keels_ArkUI_NodeHandle node, Keels_ArkUI_NodeEventType eventType, int32_t targetId, void* userData);

    /**
     * @brief Unregisters an event for the specified node.
     *
     * @param node Indicates the target node.
     * @param eventType Indicates the type of event to unregister.
     */
    void (*unregisterNodeEvent)(Keels_ArkUI_NodeHandle node, Keels_ArkUI_NodeEventType eventType);

    /**
     * @brief Registers an event receiver.
     *
     * The ArkUI framework collects component events generated during the process and calls back the events through
     * the registered event receiver.
     * A new call to this API will overwrite the previously registered event receiver.
     * Do not directly save the <b>Keels_ArkUI_NodeEvent</b> object pointer. The data will be destroyed after the
     * callback is complete. To bind with a component instance, you can use the <b>addNodeEventReceiver</b> function.
     *
     * @param eventReceiver Indicates the event receiver to register.
     */
    void (*registerNodeEventReceiver)(void (*eventReceiver)(Keels_ArkUI_NodeEvent* event));

    /**
     * @brief Unregisters the event receiver.
     *
     */
    void (*unregisterNodeEventReceiver)();

    /**
     * @brief Forcibly marks the current node that needs to be measured, laid out, or rendered again.
     *
     * Regarding updates to system attributes, the ArkUI framework automatically marks the dirty area and performs
     * measuring, layout, or rendering again. In this case, you do not need to call this API.
     *
     * @param node Indicates the node for which you want to mark as dirty area.
     * @param dirtyFlag Indicates type of dirty area.
     */
    void (*markDirty)(Keels_ArkUI_NodeHandle node, Keels_ArkUI_NodeDirtyFlag dirtyFlag);

    /**
     * @brief Obtains the number of subnodes.
     *
     * @param node Indicates the target node.
     * @return Returns the error code.
     *         Returns {@link KEELS_ARKUI_ERROR_CODE_NO_ERROR} if the operation is successful.
     *         Returns {@link KEELS_ARKUI_ERROR_CODE_PARAM_INVALID} if a parameter error occurs.
     */
    uint32_t (*getTotalChildCount)(Keels_ArkUI_NodeHandle node);

    /**
     * @brief Obtains a subnode.
     *
     * @param node Indicates the target node.
     * @param position Indicates the position of the subnode.
     * @return Returns the pointer to the subnode if the subnode exists; returns <b>NULL</b> otherwise.
     */
    Keels_ArkUI_NodeHandle (*getChildAt)(Keels_ArkUI_NodeHandle node, int32_t position);

    /**
     * @brief Obtains the first subnode.
     *
     * @param node Indicates the target node.
     * @return Returns the pointer to the subnode if the subnode exists; returns <b>NULL</b> otherwise.
     */
    Keels_ArkUI_NodeHandle (*getFirstChild)(Keels_ArkUI_NodeHandle node);

    /**
     * @brief Obtains the last subnode.
     *
     * When the component is being displayed, this API must be called in the main thread.
     *
     * @param node Indicates the target node.
     * @return Returns the pointer to the subnode if the subnode exists; returns <b>NULL</b> otherwise.
     */
    Keels_ArkUI_NodeHandle (*getLastChild)(Keels_ArkUI_NodeHandle node);

    /**
     * @brief Obtains the previous sibling node.
     *
     * @param node Indicates the target node.
     * @return Returns the pointer to the subnode if the subnode exists; returns <b>NULL</b> otherwise.
     */
    Keels_ArkUI_NodeHandle (*getPreviousSibling)(Keels_ArkUI_NodeHandle node);

    /**
     * @brief Obtains the next sibling node.
     *
     * @param node Indicates the target node.
     * @return Returns the pointer to the subnode if the subnode exists; returns <b>NULL</b> otherwise.
     */
    Keels_ArkUI_NodeHandle (*getNextSibling)(Keels_ArkUI_NodeHandle node);

    /**
     * @brief Registers a custom event for a node. When the event is triggered, the value is returned through the entry
     * point function registered by <b>registerNodeCustomEventReceiver</b>.
     *
     * @param node Indicates the target node.
     * @param eventType Indicates the type of event to register.
     * @param targetId Indicates the custom event ID, which is passed in the callback of {@link
     * Keels_ArkUI_NodeCustomEvent} when the event is triggered.
     * @param userData Indicates the custom event parameter, which is passed in the callback of
     * {@link Keels_ArkUI_NodeCustomEvent} when the event is triggered.
     * @return Returns the error code.
     *         Returns {@link KEELS_ARKUI_ERROR_CODE_NO_ERROR} if the operation is successful.
     *         Returns {@link KEELS_ARKUI_ERROR_CODE_PARAM_INVALID} if a parameter error occurs.
     *         Returns {@link KEELS_ARKUI_ERROR_CODE_ATTRIBUTE_OR_EVENT_NOT_SUPPORTED} if the dynamic implementation
     * library of the native API was not found.
     */
    int32_t (*registerNodeCustomEvent)(
        Keels_ArkUI_NodeHandle node, Keels_ArkUI_NodeCustomEventType eventType, int32_t targetId, void* userData);

    /**
     * @brief Unregisters a custom event for a node.
     *
     * @param node Indicates the target node.
     * @param eventType Indicates the type of event to unregister.
     */
    void (*unregisterNodeCustomEvent)(Keels_ArkUI_NodeHandle node, Keels_ArkUI_NodeCustomEventType eventType);

    /**
     * @brief Registers a unified entry point function for custom node event callbacks.
     *
     * The ArkUI framework collects custom component events generated during the process and calls back the events
     * through the registered <b>registerNodeCustomEventReceiver</b>.
     * A new call to this API will overwrite the previously registered event receiver.
     * Do not directly save the <b>Keels_ArkUI_NodeCustomEvent</b> object pointer.
     * The data will be destroyed after the callback is complete.
     * To bind with a component instance, you can use the <b>addNodeCustomEventReceiver</b> function.
     *
     * @param eventReceiver Indicates the event receiver to register.
     */
    void (*registerNodeCustomEventReceiver)(void (*eventReceiver)(Keels_ArkUI_NodeCustomEvent* event));

    /**
     * @brief Unregisters the unified entry point function for custom node event callbacks.
     *
     */
    void (*unregisterNodeCustomEventReceiver)();

    /**
     * @brief Sets the width and height for a component after the measurement.
     *
     * @param node Indicates the target node.
     * @param width Indicates the width.
     * @param height Indicates the height.
     * @return Returns the error code.
     *         Returns {@link KEELS_ARKUI_ERROR_CODE_NO_ERROR} if the operation is successful.
     *         Returns {@link KEELS_ARKUI_ERROR_CODE_PARAM_INVALID} if a parameter error occurs.
     */
    int32_t (*setMeasuredSize)(Keels_ArkUI_NodeHandle node, int32_t width, int32_t height);

    /**
     * @brief Sets the position for a component.
     *
     * @param node Indicates the target node.
     * @param positionX Indicates the X coordinate.
     * @param positionY Indicates the Y coordinate.
     * @return Returns the error code.
     *         Returns {@link KEELS_ARKUI_ERROR_CODE_NO_ERROR} if the operation is successful.
     *         Returns {@link KEELS_ARKUI_ERROR_CODE_PARAM_INVALID} if a parameter error occurs.
     */
    int32_t (*setLayoutPosition)(Keels_ArkUI_NodeHandle node, int32_t positionX, int32_t positionY);

    /**
     * @brief Obtains the width and height of a component after measurement.
     *
     * @param node Indicates the target node.
     * @return Returns the width and height of the component.
     */
    Keels_ArkUI_IntSize (*getMeasuredSize)(Keels_ArkUI_NodeHandle node);

    /**
     * @brief Obtains the position of a component after the layout is complete.
     *
     * @param node Indicates the target node.
     * @return Returns the position of the component.
     */
    Keels_ArkUI_IntOffset (*getLayoutPosition)(Keels_ArkUI_NodeHandle node);

    /**
     * @brief Measures a node. You can use the <b>getMeasuredSize</b> API to obtain the size after the measurement.
     *
     * @param node Indicates the target node.
     * @param Constraint Indicates the size constraint.
     * @return Returns the error code.
     *         Returns {@link KEELS_ARKUI_ERROR_CODE_NO_ERROR} if the operation is successful.
     *         Returns {@link KEELS_ARKUI_ERROR_CODE_PARAM_INVALID} if a parameter error occurs.
     */
    int32_t (*measureNode)(Keels_ArkUI_NodeHandle node, Keels_ArkUI_LayoutConstraint* Constraint);

    /**
     * @brief Lays outs a component and passes the expected position of the component relative to its parent component.
     *
     * @param node Indicates the target node.
     * @param positionX Indicates the X coordinate.
     * @param positionY Indicates the Y coordinate.
     * @return Returns the error code.
     *         Returns {@link KEELS_ARKUI_ERROR_CODE_NO_ERROR} if the operation is successful.
     *         Returns {@link KEELS_ARKUI_ERROR_CODE_PARAM_INVALID} if a parameter error occurs.
     */
    int32_t (*layoutNode)(Keels_ArkUI_NodeHandle node, int32_t positionX, int32_t positionY);

    /**
     * @brief Adds a component event callback function to a component to receive component events generated
     * by the component.
     *
     * Unlike the global registration function <b>registerNodeEventReceiver</b>, this API allows multiple event
     * receivers to be added to the same component.
     * The callback added by this API is triggered before the global callback registered by
     * <b>registerNodeEventReceiver</b>.
     * Do not directly save the <b>Keels_ArkUI_NodeEvent</b> object pointer.
     * The data will be destroyed after the callback is complete.
     *
     * @param node Indicates the component for which you want to add the event callback function.
     * @param eventReceiver Indicates the component event callback function to add.
     * @return Returns the error code.
     *         Returns {@link KEELS_ARKUI_ERROR_CODE_NO_ERROR} if the operation is successful.
     *         Returns {@link KEELS_ARKUI_ERROR_CODE_PARAM_INVALID} if a parameter error occurs.
     */
    int32_t (*addNodeEventReceiver)(Keels_ArkUI_NodeHandle node, void (*eventReceiver)(Keels_ArkUI_NodeEvent* event));

    /**
     * @brief Removes the registered component event callback function from a component.
     *
     * @param node Indicates the component from which you want to remove the event callback function.
     * @param eventReceiver Indicates the component event callback function to remove.
     * @return Returns the error code.
     *         Returns {@link KEELS_ARKUI_ERROR_CODE_NO_ERROR} if the operation is successful.
     *         Returns {@link KEELS_ARKUI_ERROR_CODE_PARAM_INVALID} if a parameter error occurs.
     */
    int32_t (*removeNodeEventReceiver)(
        Keels_ArkUI_NodeHandle node, void (*eventReceiver)(Keels_ArkUI_NodeEvent* event));

    /**
     * @brief Adds a custom event callback function to a component to receive custom events
     * (such as layout and drawing events) generated by the component.
     *
     * Unlike the global registration function <b>registerNodeCustomEventReceiver</b>, this API allows
     * multiple event receivers to be added to the same component.
     * The callback added by this API is triggered before the global callback registered by
     * <b>registerNodeCustomEventReceiver</b>.
     * Do not directly save the <b>Keels_ArkUI_NodeCustomEvent</b> object pointer.
     * The data will be destroyed after the callback is complete.
     *
     * @param node Indicates the component for which you want to add the custom event callback function.
     * @param eventReceiver Indicates the custom event callback function to add.
     * @return Returns the error code.
     *         Returns {@link KEELS_ARKUI_ERROR_CODE_NO_ERROR} if the operation is successful.
     *         Returns {@link KEELS_ARKUI_ERROR_CODE_PARAM_INVALID} if a parameter error occurs.
     */
    int32_t (*addNodeCustomEventReceiver)(
        Keels_ArkUI_NodeHandle node, void (*eventReceiver)(Keels_ArkUI_NodeCustomEvent* event));

    /**
     * @brief Removes a registered custom event callback function from a component.
     *
     * @param node Indicates the component from which you want to remove the custom event callback function.
     * @param eventReceiver Indicates the custom event callback function to remove.
     * @return Returns the error code.
     *         Returns {@link KEELS_ARKUI_ERROR_CODE_NO_ERROR} if the operation is successful.
     *         Returns {@link KEELS_ARKUI_ERROR_CODE_PARAM_INVALID} if a parameter error occurs.
     */
    int32_t (*removeNodeCustomEventReceiver)(
        Keels_ArkUI_NodeHandle node, void (*eventReceiver)(Keels_ArkUI_NodeCustomEvent* event));

    /**
     * @brief Saves custom data on the specified component.
     *
     * @param node Indicates the component on which the custom data will be saved.
     * @param userData Indicates the custom data to be saved.
     * @return Returns the error code.
     *         Returns {@link KEELS_ARKUI_ERROR_CODE_NO_ERROR} if the operation is successful.
     *         Returns {@link KEELS_ARKUI_ERROR_CODE_PARAM_INVALID} if a parameter error occurs.
     */
    int32_t (*setUserData)(Keels_ArkUI_NodeHandle node, void* userData);

    /**
     * @brief Obtains the custom data saved on the specified component.
     *
     * @param node Indicates the target component.
     * @return Returns the custom data.
     */
    void* (*getUserData)(Keels_ArkUI_NodeHandle node);

    /**
     * @brief Sets the unit for a component.
     *
     * @param node Indicates the component for which you want to set the unit.
     * @param unit Indicates the unit, which is an enumerated value of {@link Keels_ArkUI_LengthMetricUnit}.
     * @return Returns the error code.
     *         Returns {@link KEELS_ARKUI_ERROR_CODE_NO_ERROR} if the operation is successful.
     *         Returns {@link KEELS_ARKUI_ERROR_CODE_PARAM_INVALID} if a parameter error occurs.
     */
    int32_t (*setLengthMetricUnit)(Keels_ArkUI_NodeHandle node, Keels_ArkUI_LengthMetricUnit unit);

    /**
     * @brief Obtains the parent node.
     *
     * @param node Indicates the target node.
     * @return Returns the pointer to the subnode if the subnode exists; returns <b>NULL</b> otherwise.
     */
    Keels_ArkUI_NodeHandle (*getParent)(Keels_ArkUI_NodeHandle node);

    /**
     * @brief 从父组件上卸载所有子节点。
     *
     * @param parent 目标节点对象。
     * @return 0 - 成功。
     *         401 - 函数参数异常。
     */
    int32_t (*removeAllChildren)(Keels_ArkUI_NodeHandle parent);
} Keels_ArkUI_NativeNodeAPI_1;

/**
 * @brief Obtains the size constraint for measurement through a custom component event.
 *
 * @param event Indicates the pointer to the custom component event.
 * @return Returns the pointer to the size constraint.
 * @since 12
 */
Keels_ArkUI_LayoutConstraint* Keels_ArkUI_NodeCustomEvent_GetLayoutConstraintInMeasure(
    Keels_ArkUI_NodeCustomEvent* event);

/**
 * @brief Obtains the expected position of a component relative to its parent component in the layout phase through a
 * custom component event.
 *
 * @param event Indicates the pointer to the custom component event.
 * @return Returns the expected position relative to the parent component.
 * @since 12
 */
Keels_ArkUI_IntOffset Keels_ArkUI_NodeCustomEvent_GetPositionInLayout(Keels_ArkUI_NodeCustomEvent* event);

/**
 * @brief Obtains the drawing context through a custom component event.
 *
 * @param event Indicates the pointer to the custom component event.
 * @return Returns the drawing context.
 * @since 12
 */
Keels_ArkUI_DrawContext* Keels_ArkUI_NodeCustomEvent_GetDrawContextInDraw(Keels_ArkUI_NodeCustomEvent* event);

/**
 * @brief Obtains the ID of a custom component event.
 *
 * @param event Indicates the pointer to the custom component event.
 * @return Returns the ID of the custom component event.
 * @since 12
 */
int32_t Keels_ArkUI_NodeCustomEvent_GetEventTargetId(Keels_ArkUI_NodeCustomEvent* event);

/**
 * @brief Obtains custom event parameters through a custom component event.
 *
 * @param event Indicates the pointer to the custom component event.
 * @return Returns the custom event parameters.
 * @since 12
 */
void* Keels_ArkUI_NodeCustomEvent_GetUserData(Keels_ArkUI_NodeCustomEvent* event);

/**
 * @brief Obtains a component object through a custom component event.
 *
 * @param event Indicates the pointer to the custom component event.
 * @return Returns the component object.
 * @since 12
 */
Keels_ArkUI_NodeHandle Keels_ArkUI_NodeCustomEvent_GetNodeHandle(Keels_ArkUI_NodeCustomEvent* event);

/**
 * @brief Obtains the event type through a custom component event.
 *
 * @param event Indicates the pointer to the custom component event.
 * @return Returns the type of the custom component event.
 * @since 12
 */
Keels_ArkUI_NodeCustomEventType Keels_ArkUI_NodeCustomEvent_GetEventType(Keels_ArkUI_NodeCustomEvent* event);

/**
 * @brief 通过自定义组件事件获取自定义段落组件的测量信息。
 *
 * @param event 自定义组件事件。
 * @param info 需要获取的测量信息。
 * @return 错误码。
 *         {@link KEELS_ARKUI_ERROR_CODE_NO_ERROR} 成功。
 *         {@link KEELS_ARKUI_ERROR_CODE_PARAM_INVALID} 函数参数异常。
 * @since 12
 */
int32_t Keels_ArkUI_NodeCustomEvent_GetCustomSpanMeasureInfo(
    Keels_ArkUI_NodeCustomEvent* event, Keels_ArkUI_CustomSpanMeasureInfo* info);

/**
 * @brief 通过自定义组件事件设置自定义段落的度量指标。
 *
 * @param event 自定义组件事件。
 * @param metrics 需要获取的度量指标信息。
 * @return 错误码。
 *         {@link KEELS_ARKUI_ERROR_CODE_NO_ERROR} 成功。
 *         {@link KEELS_ARKUI_ERROR_CODE_PARAM_INVALID} 函数参数异常。
 * @since 12
 */
int32_t Keels_ArkUI_NodeCustomEvent_SetCustomSpanMetrics(
    Keels_ArkUI_NodeCustomEvent* event, Keels_ArkUI_CustomSpanMetrics* metrics);

/**
 * @brief 通过自定义组件事件获取自定义段落组件的绘制信息。
 *
 * @param event 自定义组件事件。
 * @param event 需要获取的绘制信息。
 * @return 错误码。
 *         {@link KEELS_ARKUI_ERROR_CODE_NO_ERROR} 成功。
 *         {@link KEELS_ARKUI_ERROR_CODE_PARAM_INVALID} 函数参数异常。
 * @since 12
 */
int32_t Keels_ArkUI_NodeCustomEvent_GetCustomSpanDrawInfo(
    Keels_ArkUI_NodeCustomEvent* event, Keels_ArkUI_CustomSpanDrawInfo* info);

/**
 * @brief Adds a component to a node content.
 *
 * @param content Indicates the pointer to the node content instance.
 * @param node Indicates the pointer to the node.
 * @return Returns 0 if success.
 *         Returns 401 if a parameter exception occurs.
 * @since 12
 */
int32_t Keels_ArkUI_NodeContent_AddNode(Keels_ArkUI_NodeContentHandle content, Keels_ArkUI_NodeHandle node);

/**
 * @brief Adds a component to a node content.
 *
 * @param content Indicates the pointer to the node content instance.
 * @param node Indicates the pointer to the node.
 * @return Returns 0 if success.
 *         Returns 401 if a parameter exception occurs.
 * @since 12
 */
int32_t Keels_ArkUI_NodeContent_InsertNode(
    Keels_ArkUI_NodeContentHandle content, Keels_ArkUI_NodeHandle node, int32_t position);

/**
 * @brief Removes a component from a node content.
 *
 * @param content Indicates the pointer to the node content.
 * @param node Indicates the pointer to the node.
 * @return Returns 0 if success.
 *         Returns 401 if a parameter exception occurs.
 * @since 12
 */
int32_t Keels_ArkUI_NodeContent_RemoveNode(Keels_ArkUI_NodeContentHandle content, Keels_ArkUI_NodeHandle node);

/**
 * @brief Defines the node content event type.
 *
 * @since 12
 */
typedef enum {
    /** Defines the mount event. */
    KEELS_NODE_CONTENT_EVENT_ON_ATTACH_TO_WINDOW = 0,
    /** Defines the unmount event. */
    KEELS_NODE_CONTENT_EVENT_ON_DETACH_FROM_WINDOW = 1,
} Keels_ArkUI_NodeContentEventType;

/**
 * @brief Defines the general structure of a node content event.
 *
 * @since 12
 */
typedef struct Keels_ArkUI_NodeContentEvent Keels_ArkUI_NodeContentEvent;

/**
 * @brief Defines the node content event callback function.
 *
 * @since 12
 */
typedef void (*Keels_ArkUI_NodeContentCallback)(Keels_ArkUI_NodeContentEvent* event);

/**
 * @brief Register a callback for this <b>Keels_ArkUI_NodeContentHandle</b> instance.
 *
 * @param content Indicates the <b>Keels_ArkUI_NodeContentHandle</b> instance.
 * @param callback Indicates the callback of <b>Keels_ArkUI_NodeContentHandle</b>
 * @return Returns the status code
 * @since 12
 */
int32_t Keels_ArkUI_NodeContent_RegisterCallback(
    Keels_ArkUI_NodeContentHandle content, Keels_ArkUI_NodeContentCallback callback);

/**
 * @brief Obtains the type of a node content.
 *
 * @param event Indicates the pointer to the node content.
 * @return Returns the type of the node content.
 * @since 12
 */
Keels_ArkUI_NodeContentEventType Keels_ArkUI_NodeContentEvent_GetEventType(Keels_ArkUI_NodeContentEvent* event);

/**
 * @brief Obtains the node content object that triggers a node content event.
 *
 * @param event Indicates the pointer to the node content event.
 * @return Returns the node content object that triggers the node content event.
 * @since 12
 */
Keels_ArkUI_NodeContentHandle Keels_ArkUI_NodeContentEvent_GetNodeContentHandle(Keels_ArkUI_NodeContentEvent* event);

/**
 * @brief Saves custom data on the specified node content.
 *
 * @param content Indicates the node content on which the custom data will be saved.
 * @param userData Indicates the custom data to be saved.
 * @return Returns the error code.
 *         Returns {@link KEELS_ARKUI_ERROR_CODE_NO_ERROR} if the operation is successful.
 *         Returns {@link KEELS_ARKUI_ERROR_CODE_PARAM_INVALID} if a parameter error occurs.
 * @since 12
 */
int32_t Keels_ArkUI_NodeContent_SetUserData(Keels_ArkUI_NodeContentHandle content, void* userData);

/**
 * @brief Obtains the custom data saved on the specified node content.
 *
 * @param content Indicates the target node content.
 * @return Returns the custom data.
 * @since 12
 */
void* Keels_ArkUI_NodeContent_GetUserData(Keels_ArkUI_NodeContentHandle content);

/**
 * @brief Get the size of the component layout area.
 * The layout area size does not include graphic variation attributes such as scaling.
 *
 * @param node Keels_ArkUI_NodeHandle pointer.
 * @param size The drawing area size of the component handle, in px.
 * @return Error code.
 *         {@link KEELS_ARKUI_ERROR_CODE_NO_ERROR} Success.
 *         {@link KEELS_ARKUI_ERROR_CODE_PARAM_INVALID} Function parameter exception.
 * @since 12
 */
int32_t Keels_ArkUI_NodeUtils_GetLayoutSize(Keels_ArkUI_NodeHandle node, Keels_ArkUI_IntSize* size);

/**
 * @brief Obtain the position of the component layout area relative to the parent component.
 * The relative position of the layout area does not include graphic variation attributes, such as translation.
 *
 * @param node Keels_ArkUI_NodeHandle pointer.
 * @param localOffset The offset value of the component handle relative to the parent component, in px.
 * @return Error code.
 *         {@link KEELS_ARKUI_ERROR_CODE_NO_ERROR} Success.
 *         {@link KEELS_ARKUI_ERROR_CODE_PARAM_INVALID} Function parameter exception.
 * @since 12
 */
int32_t Keels_ArkUI_NodeUtils_GetLayoutPosition(Keels_ArkUI_NodeHandle node, Keels_ArkUI_IntOffset* localOffset);

/**
 * @brief Obtain the position of the component layout area relative to the window.
 * The relative position of the layout area does not include graphic variation attributes, such as translation.
 *
 * @param node Keels_ArkUI_NodeHandle pointer.
 * @param globalOffset The offset value of the component handle relative to the window, in px.
 * @return Error code.
 *         {@link KEELS_ARKUI_ERROR_CODE_NO_ERROR} Success.
 *         {@link KEELS_ARKUI_ERROR_CODE_PARAM_INVALID} Function parameter exception.
 * @since 12
 */
int32_t Keels_ArkUI_NodeUtils_GetLayoutPositionInWindow(
    Keels_ArkUI_NodeHandle node, Keels_ArkUI_IntOffset* globalOffset);

/**
 * @brief Obtain the position of the component layout area relative to the screen.
 * The relative position of the layout area does not include graphic variation attributes, such as translation.
 *
 * @param node Keels_ArkUI_NodeHandle pointer.
 * @param screenOffset The offset value of the component handle relative to the screen, in px.
 * @return Error code.
 *         {@link KEELS_ARKUI_ERROR_CODE_NO_ERROR} Success.
 *         {@link KEELS_ARKUI_ERROR_CODE_PARAM_INVALID} Function parameter exception.
 * @since 12
 */
int32_t Keels_ArkUI_NodeUtils_GetLayoutPositionInScreen(
    Keels_ArkUI_NodeHandle node, Keels_ArkUI_IntOffset* screenOffset);

/**
 * @brief Obtain the position of the component in the window, including the properties of graphic translation changes.
 *
 * @param node Keels_ArkUI_NodeHandle pointer.
 * @param translateOffset The cumulative offset value of the component handle itself,
 * parent components, and ancestor nodes, in px.
 * @return Error code.
 *         {@link KEELS_ARKUI_ERROR_CODE_NO_ERROR} Success.
 *         {@link KEELS_ARKUI_ERROR_CODE_PARAM_INVALID} Function parameter exception.
 * @since 12
 */
int32_t Keels_ArkUI_NodeUtils_GetPositionWithTranslateInWindow(
    Keels_ArkUI_NodeHandle node, Keels_ArkUI_IntOffset* translateOffset);

/**
 * @brief Obtain the position of the component on the screen, including the attributes of graphic translation changes.
 *
 * @param node Keels_ArkUI_NodeHandle pointer.
 * @param translateOffset The cumulative offset value of the component handle itself,
 * parent components, and ancestor nodes, in px.
 * @return Error code.
 *         {@link KEELS_ARKUI_ERROR_CODE_NO_ERROR} Success.
 *         {@link KEELS_ARKUI_ERROR_CODE_PARAM_INVALID} Function parameter exception.
 * @since 12
 */
int32_t Keels_ArkUI_NodeUtils_GetPositionWithTranslateInScreen(
    Keels_ArkUI_NodeHandle node, Keels_ArkUI_IntOffset* translateOffset);

/**
 * @brief The event called when the sliding operation offset changes.
 *
 * @param node Indicates the target node.
 * @param userData Indicates the custom data to be saved.
 * @param onFinish Callback Events.
 *        offset Slide offset.
 * @return Error code.
 *         {@link KEELS_ARKUI_ERROR_CODE_NO_ERROR} Success.
 *         {@link KEELS_ARKUI_ERROR_CODE_PARAM_INVALID} Function parameter exception.
 *         {@link KEELS_ARKUI_ERROR_CODE_ATTRIBUTE_OR_EVENT_NOT_SUPPORTED} The component does not support this event.
 * @since 12
 */
int32_t Keels_ArkUI_List_CloseAllSwipeActions(
    Keels_ArkUI_NodeHandle node, void* userData, void (*onFinish)(void* userData));

/**
 * @brief Obtain the UIContext pointer to the page where the node is located.
 *
 * @param node The node.
 * @return The UIContext pointer.
 *         If a null pointer is returned, it may be because the node is empty.
 * @since 12
 */
Keels_ArkUI_ContextHandle Keels_ArkUI_GetContextByNode(Keels_ArkUI_NodeHandle node);

/**
 * @brief The event called when the system color mode changes.
 *        Only one system color change callback can be registered for the same component.
 *
 * @param node Indicates the target node.
 * @param userData Indicates the custom data to be saved.
 * @param onColorModeChange Callback Events.
 * @return Error code.
 *         {@link KEELS_ARKUI_ERROR_CODE_NO_ERROR} Success.
 *         {@link KEELS_ARKUI_ERROR_CODE_PARAM_INVALID} Function parameter exception.
 *         {@link KEELS_ARKUI_ERROR_CODE_ATTRIBUTE_OR_EVENT_NOT_SUPPORTED} The component does not support this event.
 * @since 12
 */
int32_t Keels_ArkUI_RegisterSystemColorModeChangeEvent(Keels_ArkUI_NodeHandle node, void* userData,
    void (*onColorModeChange)(Keels_ArkUI_SystemColorMode colorMode, void* userData));

/**
 * @brief Unregister the event callback when the system color mode changes.
 *
 * @param node Indicates the target node.
 * @since 12
 */
void Keels_ArkUI_UnregisterSystemColorModeChangeEvent(Keels_ArkUI_NodeHandle node);

/**
 * @brief The event called when the system font style changes.
 *        Only one system font change callback can be registered for the same component.
 *
 * @param node Indicates the target node.
 * @param userData Indicates the custom data to be saved.
 * @param onFontStyleChange Callback Events.
 * @return Error code.
 *         {@link KEELS_ARKUI_ERROR_CODE_NO_ERROR} Success.
 *         {@link KEELS_ARKUI_ERROR_CODE_PARAM_INVALID} Function parameter exception.
 *         {@link KEELS_ARKUI_ERROR_CODE_ATTRIBUTE_OR_EVENT_NOT_SUPPORTED} The component does not support this event.
 * @since 12
 */
int32_t Keels_ArkUI_RegisterSystemFontStyleChangeEvent(Keels_ArkUI_NodeHandle node, void* userData,
    void (*onFontStyleChange)(Keels_ArkUI_SystemFontStyleEvent* event, void* userData));

/**
 * @brief Unregister the event callback when the system font style changes.
 *
 * @param node Indicates the target node.
 * @since 12
 */
void Keels_ArkUI_UnregisterSystemFontStyleChangeEvent(Keels_ArkUI_NodeHandle node);

/**
 * @brief Retrieve the font size value for system font change events.
 *
 * @param event Indicates a pointer to the current system font change event.
 * @return Updated system font size scaling factor. Default value: 1.0.
 * @since 12
 */
float Keels_ArkUI_SystemFontStyleEvent_GetFontSizeScale(const Keels_ArkUI_SystemFontStyleEvent* event);

/**
 * @brief Retrieve the font thickness values for system font change events.
 *
 * @param event Indicates a pointer to the current system font change event.
 * @return The updated system font thickness scaling factor. Default value: 1.0.
 * @since 12
 */
float Keels_ArkUI_SystemFontStyleEvent_GetFontWeightScale(const Keels_ArkUI_SystemFontStyleEvent* event);

#ifdef __cplusplus
};
#endif

#endif // KEELS_NATIVE_NODE_H
/** @}*/

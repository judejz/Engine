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

#include "drawing_text_typography.h"
#include "native_styled_string.h"
#include "node_extened.h"
#include "styled_string.h"

#include "base/utils/utils.h"

#ifdef __cplusplus
extern "C" {
#endif

constexpr int NUM_0 = 0;
constexpr int NUM_1 = 1;
constexpr int NUM_2 = 2;
constexpr int NUM_3 = 3;
constexpr int NUM_4 = 4;
constexpr int NUM_5 = 5;
constexpr int32_t MAX_DISPLAY_COUNT_MIN = 6;
constexpr int32_t MAX_DISPLAY_COUNT_MAX = 9;

CJMP_ArkUI_LayoutConstraint* CJMP_ArkUI_LayoutConstraint_Create()
{
    CJMP_ArkUI_LayoutConstraint* layoutConstraint = new CJMP_ArkUI_LayoutConstraint { 0, 0, 0, 0, 0, 0 };
    return layoutConstraint;
}

CJMP_ArkUI_LayoutConstraint* CJMP_ArkUI_LayoutConstraint_Copy(const CJMP_ArkUI_LayoutConstraint* constraint)
{
    CHECK_NULL_RETURN(constraint, nullptr);
    CJMP_ArkUI_LayoutConstraint* layoutConstraint = new CJMP_ArkUI_LayoutConstraint { 0, 0, 0, 0, 0, 0 };
    layoutConstraint->minWidth = constraint->minWidth;
    layoutConstraint->maxWidth = constraint->maxWidth;
    layoutConstraint->minHeight = constraint->minHeight;
    layoutConstraint->maxHeight = constraint->maxHeight;
    layoutConstraint->percentReferWidth = constraint->percentReferWidth;
    layoutConstraint->percentReferHeight = constraint->percentReferHeight;
    return layoutConstraint;
}

void* CJMP_ArkUI_LayoutConstraint_Dispose(CJMP_ArkUI_LayoutConstraint* constraint)
{
    delete constraint;
    return nullptr;
}

CJMP_ArkUI_LayoutConstraint* CJMP_ArkUI_NodeCustomEvent_GetLayoutConstraintInMeasure(CJMP_ArkUI_NodeCustomEvent* event)
{
    CHECK_NULL_RETURN(event, nullptr);
    CJMP_ArkUI_LayoutConstraint* layoutConstraint = new CJMP_ArkUI_LayoutConstraint;
    layoutConstraint->minWidth = event->event->data[NUM_0];
    layoutConstraint->minHeight = event->event->data[NUM_1];
    layoutConstraint->maxWidth = event->event->data[NUM_2];
    layoutConstraint->maxHeight = event->event->data[NUM_3];
    layoutConstraint->percentReferWidth = event->event->data[NUM_4];
    layoutConstraint->percentReferHeight = event->event->data[NUM_5];
    return layoutConstraint;
}

CJMP_ArkUI_IntOffset CJMP_ArkUI_NodeCustomEvent_GetPositionInLayout(CJMP_ArkUI_NodeCustomEvent* event)
{
    CJMP_ArkUI_IntOffset intOffset;
    CHECK_NULL_RETURN(event, intOffset);
    intOffset.x = event->event->data[NUM_0];
    intOffset.y = event->event->data[NUM_1];
    return intOffset;
}

CJMP_ArkUI_DrawContext* CJMP_ArkUI_NodeCustomEvent_GetDrawContextInDraw(CJMP_ArkUI_NodeCustomEvent* event)
{
    CHECK_NULL_RETURN(event, nullptr);
    CJMP_ArkUI_DrawContext* drawContext = new CJMP_ArkUI_DrawContext();
    drawContext->width = event->event->data[NUM_2];
    drawContext->height = event->event->data[NUM_3];
    drawContext->canvas = reinterpret_cast<void*>(event->event->canvas);
    return drawContext;
}

int32_t CJMP_ArkUI_NodeCustomEvent_GetEventTargetId(CJMP_ArkUI_NodeCustomEvent* event)
{
    CHECK_NULL_RETURN(event, -1);
    return event->targetId;
}

void* CJMP_ArkUI_NodeCustomEvent_GetUserData(CJMP_ArkUI_NodeCustomEvent* event)
{
    CHECK_NULL_RETURN(event, nullptr);
    return event->userData;
}

CJMP_ArkUI_NodeHandle CJMP_ArkUI_NodeCustomEvent_GetNodeHandle(CJMP_ArkUI_NodeCustomEvent* event)
{
    CHECK_NULL_RETURN(event, nullptr);
    return event->node;
}

CJMP_ArkUI_NodeCustomEventType CJMP_ArkUI_NodeCustomEvent_GetEventType(CJMP_ArkUI_NodeCustomEvent* event)
{
    CHECK_NULL_RETURN(event, static_cast<CJMP_ArkUI_NodeCustomEventType>(-1));
    return static_cast<CJMP_ArkUI_NodeCustomEventType>(event->event->kind);
}

int32_t CJMP_ArkUI_NodeCustomEvent_GetCustomSpanMeasureInfo(
    CJMP_ArkUI_NodeCustomEvent* event, CJMP_ArkUI_CustomSpanMeasureInfo* info)
{
    if (!event || !info || !event->event) {
        return CJMP_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    info->fontSize = event->event->numberData[0].f32;
    return CJMP_ARKUI_ERROR_CODE_NO_ERROR;
}

int32_t CJMP_ArkUI_NodeCustomEvent_SetCustomSpanMetrics(CJMP_ArkUI_NodeCustomEvent* event, CJMP_ArkUI_CustomSpanMetrics* metrics)
{
    if (!event || !metrics || !event->event) {
        return CJMP_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    event->event->numberReturnData[0].f32 = metrics->width;
    event->event->numberReturnData[1].f32 = metrics->height;
    return CJMP_ARKUI_ERROR_CODE_NO_ERROR;
}

int32_t CJMP_ArkUI_NodeCustomEvent_GetCustomSpanDrawInfo(CJMP_ArkUI_NodeCustomEvent* event, CJMP_ArkUI_CustomSpanDrawInfo* info)
{
    if (!event || !info || !event->event) {
        return CJMP_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    info->optionsX = event->event->numberData[0].f32;          // 0: x offset
    info->optionsLineTop = event->event->numberData[1].f32;    // 1: LineTop value
    info->optionsLineBottom = event->event->numberData[2].f32; // 2: LineBottom value
    info->optionsBaseLine = event->event->numberData[3].f32;   // 3: BaseLine value
    return CJMP_ARKUI_ERROR_CODE_NO_ERROR;
}

CJMP_ArkUI_CustomSpanMeasureInfo* CJMP_ArkUI_CustomSpanMeasureInfo_Create(void)
{
    CJMP_ArkUI_CustomSpanMeasureInfo* info = new CJMP_ArkUI_CustomSpanMeasureInfo { 0 };
    return info;
}

void CJMP_ArkUI_CustomSpanMeasureInfo_Dispose(CJMP_ArkUI_CustomSpanMeasureInfo* info)
{
    if (!info) {
        return;
    }
    delete info;
    info = nullptr;
}

float CJMP_ArkUI_CustomSpanMeasureInfo_GetFontSize(CJMP_ArkUI_CustomSpanMeasureInfo* info)
{
    if (!info) {
        return 0.0f;
    }
    return info->fontSize;
}

CJMP_ArkUI_CustomSpanMetrics* CJMP_ArkUI_CustomSpanMetrics_Create(void)
{
    CJMP_ArkUI_CustomSpanMetrics* metrics = new CJMP_ArkUI_CustomSpanMetrics { 0, 0 };
    return metrics;
}

void CJMP_ArkUI_CustomSpanMetrics_Dispose(CJMP_ArkUI_CustomSpanMetrics* metrics)
{
    if (!metrics) {
        return;
    }
    delete metrics;
    metrics = nullptr;
}

int32_t CJMP_ArkUI_CustomSpanMetrics_SetWidth(CJMP_ArkUI_CustomSpanMetrics* metrics, float width)
{
    if (!metrics) {
        return CJMP_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    metrics->width = width;
    return CJMP_ARKUI_ERROR_CODE_NO_ERROR;
}

int32_t CJMP_ArkUI_CustomSpanMetrics_SetHeight(CJMP_ArkUI_CustomSpanMetrics* metrics, float height)
{
    if (!metrics) {
        return CJMP_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    metrics->height = height;
    return CJMP_ARKUI_ERROR_CODE_NO_ERROR;
}

CJMP_ArkUI_CustomSpanDrawInfo* CJMP_ArkUI_CustomSpanDrawInfo_Create(void)
{
    CJMP_ArkUI_CustomSpanDrawInfo* info = new CJMP_ArkUI_CustomSpanDrawInfo { 0, 0, 0, 0 };
    return info;
}

void CJMP_ArkUI_CustomSpanDrawInfo_Dispose(CJMP_ArkUI_CustomSpanDrawInfo* info)
{
    if (!info) {
        return;
    }
    delete info;
    info = nullptr;
}

float CJMP_ArkUI_CustomSpanDrawInfo_GetXOffset(CJMP_ArkUI_CustomSpanDrawInfo* info)
{
    if (!info) {
        return 0.0f;
    }
    return info->optionsX;
}

float CJMP_ArkUI_CustomSpanDrawInfo_GetLineTop(CJMP_ArkUI_CustomSpanDrawInfo* info)
{
    if (!info) {
        return 0.0f;
    }
    return info->optionsLineTop;
}

float CJMP_ArkUI_CustomSpanDrawInfo_GetLineBottom(CJMP_ArkUI_CustomSpanDrawInfo* info)
{
    if (!info) {
        return 0.0f;
    }
    return info->optionsLineBottom;
}

float CJMP_ArkUI_CustomSpanDrawInfo_GetBaseline(CJMP_ArkUI_CustomSpanDrawInfo* info)
{
    if (!info) {
        return 0.0f;
    }
    return info->optionsBaseLine;
}

int32_t CJMP_ArkUI_LayoutConstraint_GetMaxWidth(const CJMP_ArkUI_LayoutConstraint* constraint)
{
    CHECK_NULL_RETURN(constraint, -1);
    return constraint->maxWidth;
}
int32_t CJMP_ArkUI_LayoutConstraint_GetMinWidth(const CJMP_ArkUI_LayoutConstraint* constraint)
{
    CHECK_NULL_RETURN(constraint, -1);
    return constraint->minWidth;
}
int32_t CJMP_ArkUI_LayoutConstraint_GetMaxHeight(const CJMP_ArkUI_LayoutConstraint* constraint)
{
    CHECK_NULL_RETURN(constraint, -1);
    return constraint->maxHeight;
}
int32_t CJMP_ArkUI_LayoutConstraint_GetMinHeight(const CJMP_ArkUI_LayoutConstraint* constraint)
{
    CHECK_NULL_RETURN(constraint, -1);
    return constraint->minHeight;
}
int32_t CJMP_ArkUI_LayoutConstraint_GetPercentReferenceWidth(const CJMP_ArkUI_LayoutConstraint* constraint)
{
    CHECK_NULL_RETURN(constraint, -1);
    return constraint->percentReferWidth;
}
int32_t CJMP_ArkUI_LayoutConstraint_GetPercentReferenceHeight(const CJMP_ArkUI_LayoutConstraint* constraint)
{
    CHECK_NULL_RETURN(constraint, -1);
    return constraint->percentReferHeight;
}

void CJMP_ArkUI_LayoutConstraint_SetMinWidth(CJMP_ArkUI_LayoutConstraint* constraint, int32_t value)
{
    CHECK_NULL_VOID(constraint);
    constraint->minWidth = value;
}
void CJMP_ArkUI_LayoutConstraint_SetMaxWidth(CJMP_ArkUI_LayoutConstraint* constraint, int32_t value)
{
    CHECK_NULL_VOID(constraint);
    constraint->maxWidth = value;
}

void CJMP_ArkUI_LayoutConstraint_SetMaxHeight(CJMP_ArkUI_LayoutConstraint* constraint, int32_t value)
{
    CHECK_NULL_VOID(constraint);
    constraint->maxHeight = value;
}
void CJMP_ArkUI_LayoutConstraint_SetMinHeight(CJMP_ArkUI_LayoutConstraint* constraint, int32_t value)
{
    CHECK_NULL_VOID(constraint);
    constraint->minHeight = value;
}
void CJMP_ArkUI_LayoutConstraint_SetPercentReferenceWidth(CJMP_ArkUI_LayoutConstraint* constraint, int32_t value)
{
    CHECK_NULL_VOID(constraint);
    constraint->percentReferWidth = value;
}
void CJMP_ArkUI_LayoutConstraint_SetPercentReferenceHeight(CJMP_ArkUI_LayoutConstraint* constraint, int32_t value)
{
    CHECK_NULL_VOID(constraint);
    constraint->percentReferHeight = value;
}

void* CJMP_ArkUI_DrawContext_GetCanvas(CJMP_ArkUI_DrawContext* context)
{
    return context ? context->canvas : nullptr;
}
CJMP_ArkUI_IntSize CJMP_ArkUI_DrawContext_GetSize(CJMP_ArkUI_DrawContext* context)
{
    CJMP_ArkUI_IntSize intSize;
    if (context == nullptr) {
        return intSize;
    }
    intSize.width = context->width;
    intSize.height = context->height;
    return intSize;
}

CJMP_ArkUI_SwiperIndicator* CJMP_ArkUI_SwiperIndicator_Create(CJMP_ArkUI_SwiperIndicatorType indicatorType)
{
    if (indicatorType != CJMP_ARKUI_SWIPER_INDICATOR_TYPE_DOT) {
        return nullptr;
    }
    CJMP_ArkUI_SwiperIndicator* indicator = new CJMP_ArkUI_SwiperIndicator;
    indicator->type = indicatorType;
    indicator->dimLeft = CJMP_ArkUI_OptionalFloat { 0, 0.0f };
    indicator->dimRight = CJMP_ArkUI_OptionalFloat { 0, 0.0f };
    indicator->dimTop = CJMP_ArkUI_OptionalFloat { 0, 0.0f };
    indicator->dimBottom = CJMP_ArkUI_OptionalFloat { 0, 0.0f };
    if (indicatorType == CJMP_ARKUI_SWIPER_INDICATOR_TYPE_DOT) {
        indicator->itemWidth = CJMP_ArkUI_OptionalFloat { 0, 0.0f };
        indicator->itemHeight = CJMP_ArkUI_OptionalFloat { 0, 0.0f };
        indicator->selectedItemWidth = CJMP_ArkUI_OptionalFloat { 0, 0.0f };
        indicator->selectedItemHeight = CJMP_ArkUI_OptionalFloat { 0, 0.0f };
        indicator->maskValue = CJMP_ArkUI_OptionalInt { 0, 0 };
        indicator->colorValue = CJMP_ArkUI_OptionalUint { 0, 0xFF000000 };
        indicator->selectedColorValue = CJMP_ArkUI_OptionalUint { 0, 0xFF000000 };
        indicator->maxDisplayCount = CJMP_ArkUI_OptionalInt { 0, 0 };
    } else {
        return nullptr;
    }
    return indicator;
}

void CJMP_ArkUI_SwiperIndicator_Dispose(CJMP_ArkUI_SwiperIndicator* indicator)
{
    delete indicator;
}

void CJMP_ArkUI_SwiperIndicator_SetStartPosition(CJMP_ArkUI_SwiperIndicator* indicator, float value)
{
    CHECK_NULL_VOID(indicator);
    indicator->dimLeft.isSet = 1;
    indicator->dimLeft.value = value;
}

float CJMP_ArkUI_SwiperIndicator_GetStartPosition(CJMP_ArkUI_SwiperIndicator* indicator)
{
    CHECK_NULL_RETURN(indicator, 0.0f);
    return indicator->dimLeft.value;
}

void CJMP_ArkUI_SwiperIndicator_SetTopPosition(CJMP_ArkUI_SwiperIndicator* indicator, float value)
{
    CHECK_NULL_VOID(indicator);
    indicator->dimTop.isSet = 1;
    indicator->dimTop.value = value;
}

float CJMP_ArkUI_SwiperIndicator_GetTopPosition(CJMP_ArkUI_SwiperIndicator* indicator)
{
    CHECK_NULL_RETURN(indicator, 0.0f);
    return indicator->dimTop.value;
}

void CJMP_ArkUI_SwiperIndicator_SetEndPosition(CJMP_ArkUI_SwiperIndicator* indicator, float value)
{
    CHECK_NULL_VOID(indicator);
    indicator->dimRight.isSet = 1;
    indicator->dimRight.value = value;
}

float CJMP_ArkUI_SwiperIndicator_GetEndPosition(CJMP_ArkUI_SwiperIndicator* indicator)
{
    CHECK_NULL_RETURN(indicator, 0.0f);
    return indicator->dimRight.value;
}

void CJMP_ArkUI_SwiperIndicator_SetBottomPosition(CJMP_ArkUI_SwiperIndicator* indicator, float value)
{
    CHECK_NULL_VOID(indicator);
    indicator->dimBottom.isSet = 1;
    indicator->dimBottom.value = value;
}

float CJMP_ArkUI_SwiperIndicator_GetBottomPosition(CJMP_ArkUI_SwiperIndicator* indicator)
{
    CHECK_NULL_RETURN(indicator, 0.0f);
    return indicator->dimBottom.value;
}

void CJMP_ArkUI_SwiperIndicator_SetItemWidth(CJMP_ArkUI_SwiperIndicator* indicator, float value)
{
    CHECK_NULL_VOID(indicator);
    indicator->itemWidth.isSet = 1;
    indicator->itemWidth.value = value;
}

float CJMP_ArkUI_SwiperIndicator_GetItemWidth(CJMP_ArkUI_SwiperIndicator* indicator)
{
    CHECK_NULL_RETURN(indicator, 0.0f);
    return indicator->itemWidth.value;
}

void CJMP_ArkUI_SwiperIndicator_SetItemHeight(CJMP_ArkUI_SwiperIndicator* indicator, float value)
{
    CHECK_NULL_VOID(indicator);
    indicator->itemHeight.isSet = 1;
    indicator->itemHeight.value = value;
}

float CJMP_ArkUI_SwiperIndicator_GetItemHeight(CJMP_ArkUI_SwiperIndicator* indicator)
{
    CHECK_NULL_RETURN(indicator, 0.0f);
    return indicator->itemHeight.value;
}

void CJMP_ArkUI_SwiperIndicator_SetSelectedItemWidth(CJMP_ArkUI_SwiperIndicator* indicator, float value)
{
    CHECK_NULL_VOID(indicator);
    indicator->selectedItemWidth.isSet = 1;
    indicator->selectedItemWidth.value = value;
}

float CJMP_ArkUI_SwiperIndicator_GetSelectedItemWidth(CJMP_ArkUI_SwiperIndicator* indicator)
{
    CHECK_NULL_RETURN(indicator, 0.0f);
    return indicator->selectedItemWidth.value;
}

void CJMP_ArkUI_SwiperIndicator_SetSelectedItemHeight(CJMP_ArkUI_SwiperIndicator* indicator, float value)
{
    CHECK_NULL_VOID(indicator);
    indicator->selectedItemHeight.isSet = 1;
    indicator->selectedItemHeight.value = value;
}

float CJMP_ArkUI_SwiperIndicator_GetSelectedItemHeight(CJMP_ArkUI_SwiperIndicator* indicator)
{
    CHECK_NULL_RETURN(indicator, 0.0f);
    return indicator->selectedItemHeight.value;
}

void CJMP_ArkUI_SwiperIndicator_SetMask(CJMP_ArkUI_SwiperIndicator* indicator, int32_t mask)
{
    CHECK_NULL_VOID(indicator);
    indicator->maskValue.isSet = 1;
    indicator->maskValue.value = mask;
}

int32_t CJMP_ArkUI_SwiperIndicator_GetMask(CJMP_ArkUI_SwiperIndicator* indicator)
{
    CHECK_NULL_RETURN(indicator, 0);
    return indicator->maskValue.value;
}

void CJMP_ArkUI_SwiperIndicator_SetColor(CJMP_ArkUI_SwiperIndicator* indicator, uint32_t color)
{
    CHECK_NULL_VOID(indicator);
    indicator->colorValue.isSet = 1;
    indicator->colorValue.value = color;
}

uint32_t CJMP_ArkUI_SwiperIndicator_GetColor(CJMP_ArkUI_SwiperIndicator* indicator)
{
    CHECK_NULL_RETURN(indicator, 0);
    return indicator->colorValue.value;
}

void CJMP_ArkUI_SwiperIndicator_SetSelectedColor(CJMP_ArkUI_SwiperIndicator* indicator, uint32_t selectedColor)
{
    CHECK_NULL_VOID(indicator);
    indicator->selectedColorValue.isSet = 1;
    indicator->selectedColorValue.value = selectedColor;
}

uint32_t CJMP_ArkUI_SwiperIndicator_GetSelectedColor(CJMP_ArkUI_SwiperIndicator* indicator)
{
    CHECK_NULL_RETURN(indicator, 0);
    return indicator->selectedColorValue.value;
}

int32_t CJMP_ArkUI_SwiperIndicator_SetMaxDisplayCount(CJMP_ArkUI_SwiperIndicator* indicator, int32_t maxDisplayCount)
{
    CHECK_NULL_RETURN(indicator, CJMP_ARKUI_ERROR_CODE_PARAM_INVALID);
    if (maxDisplayCount < MAX_DISPLAY_COUNT_MIN || maxDisplayCount > MAX_DISPLAY_COUNT_MAX) {
        return CJMP_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    indicator->maxDisplayCount.isSet = 1;
    indicator->maxDisplayCount.value = maxDisplayCount;
    return CJMP_ARKUI_ERROR_CODE_NO_ERROR;
}

int32_t CJMP_ArkUI_SwiperIndicator_GetMaxDisplayCount(CJMP_ArkUI_SwiperIndicator* indicator)
{
    CHECK_NULL_RETURN(indicator, 0);
    return indicator->maxDisplayCount.value;
}

CJMP_ArkUI_StyledString* CJMP_ArkUI_StyledString_Create(
    CJMP_Drawing_TypographyStyle* typoStyle, CJMP_Drawing_FontCollection* collection)
{
    CJMP_ArkUI_StyledString* storage = new CJMP_ArkUI_StyledString;
    storage->builder = CJMP_Drawing_CreateTypographyHandler(typoStyle, collection);
    CJMP_Drawing_TypographyStyle* typographyStyle = CJMP_Drawing_CreateTypographyStyle();
    storage->paragraphStyle = typographyStyle;
    return storage;
}

void CJMP_ArkUI_StyledString_Destroy(CJMP_ArkUI_StyledString* storage)
{
    CJMP_Drawing_DestroyTypographyHandler(reinterpret_cast<CJMP_Drawing_TypographyCreate*>(storage->builder));
    for (auto item : storage->items) {
        if (item->placeholder) {
            delete reinterpret_cast<CJMP_Drawing_PlaceholderSpan*>(item->placeholder);
            item->placeholder = nullptr;
        }
        delete item;
    }
    while (!storage->styles.empty()) {
        auto style = reinterpret_cast<CJMP_Drawing_TextStyle*>(storage->styles.top());
        CJMP_Drawing_DestroyTextStyle(style);
        storage->styles.pop();
    }
    storage->styles = std::stack<void*>();
    storage->items.clear();
    CJMP_Drawing_TypographyStyle* paragraphStyle = reinterpret_cast<CJMP_Drawing_TypographyStyle*>(storage->paragraphStyle);
    CJMP_Drawing_DestroyTypographyStyle(paragraphStyle);
    delete storage;
}

void CJMP_ArkUI_StyledString_PushTextStyle(CJMP_ArkUI_StyledString* storage, CJMP_Drawing_TextStyle* style)
{
    CJMP_Drawing_TypographyHandlerPushTextStyle(reinterpret_cast<CJMP_Drawing_TypographyCreate*>(storage->builder), style);
    CJMP_Drawing_TextStyle* textStyle = CJMP_Drawing_CreateTextStyle();
    // copy text style
    if (style) {
        CJMP_Drawing_SetTextStyleColor(textStyle, CJMP_Drawing_TextStyleGetColor(style));
        CJMP_Drawing_SetTextStyleFontSize(textStyle, CJMP_Drawing_TextStyleGetFontSize(style));
        CJMP_Drawing_SetTextStyleFontWeight(textStyle, CJMP_Drawing_TextStyleGetFontWeight(style));
        CJMP_Drawing_SetTextStyleBaseLine(textStyle, CJMP_Drawing_TextStyleGetBaseline(style));
        CJMP_Drawing_SetTextStyleFontHeight(textStyle, CJMP_Drawing_TextStyleGetFontHeight(style));
        CJMP_Drawing_SetTextStyleFontStyle(textStyle, CJMP_Drawing_TextStyleGetFontStyle(style));
    }
    storage->styles.push(textStyle);
}

void CJMP_ArkUI_StyledString_AddText(CJMP_ArkUI_StyledString* storage, const char* content)
{
    CJMP_Drawing_TypographyHandlerAddText(reinterpret_cast<CJMP_Drawing_TypographyCreate*>(storage->builder), content);

    CJMP_ArkUI_SpanItem* spanItem = new CJMP_ArkUI_SpanItem;
    spanItem->content = content;
    if (storage->styles.empty()) {
        spanItem->textStyle = nullptr;
    } else {
        spanItem->textStyle = storage->styles.top();
    }
    storage->items.emplace_back(spanItem);
}

void CJMP_ArkUI_StyledString_PopTextStyle(CJMP_ArkUI_StyledString* storage)
{
    CJMP_Drawing_TypographyHandlerPopTextStyle(reinterpret_cast<CJMP_Drawing_TypographyCreate*>(storage->builder));
    if (storage->styles.empty()) {
        return;
    }
    storage->styles.pop();
}

CJMP_Drawing_Typography* CJMP_ArkUI_StyledString_CreateTypography(CJMP_ArkUI_StyledString* storage)
{
    CJMP_Drawing_Typography* paragraph =
        CJMP_Drawing_CreateTypography(reinterpret_cast<CJMP_Drawing_TypographyCreate*>(storage->builder));
    storage->paragraph = paragraph;
    return reinterpret_cast<CJMP_Drawing_Typography*>(paragraph);
}

void CJMP_ArkUI_StyledString_AddPlaceholder(CJMP_ArkUI_StyledString* storage, CJMP_Drawing_PlaceholderSpan* placeholder)
{
    CJMP_Drawing_TypographyHandlerAddPlaceholder(
        reinterpret_cast<CJMP_Drawing_TypographyCreate*>(storage->builder), placeholder);
    CJMP_ArkUI_SpanItem* spanItem = new CJMP_ArkUI_SpanItem;
    if (placeholder) {
        spanItem->placeholder = new CJMP_Drawing_PlaceholderSpan { placeholder->width, placeholder->height,
            placeholder->alignment, placeholder->baseline, placeholder->baselineOffset };
    } else {
        spanItem->placeholder = new CJMP_Drawing_PlaceholderSpan();
    }
    storage->items.emplace_back(spanItem);
}

CJMP_ArkUI_AccessibilityState* CJMP_ArkUI_AccessibilityState_Create()
{
    CJMP_ArkUI_AccessibilityState* state = new CJMP_ArkUI_AccessibilityState;
    state->isDisabled = CJMP_ArkUI_OptionalInt { 0, 0 };
    state->isSelected = CJMP_ArkUI_OptionalInt { 0, 0 };
    state->checkedType = CJMP_ArkUI_OptionalInt { 0, 0 };
    return state;
}

void CJMP_ArkUI_AccessibilityState_Dispose(CJMP_ArkUI_AccessibilityState* state)
{
    delete state;
}

void CJMP_ArkUI_AccessibilityState_SetDisabled(CJMP_ArkUI_AccessibilityState* state, int32_t isDisabled)
{
    CHECK_NULL_VOID(state);
    state->isDisabled.isSet = 1;
    state->isDisabled.value = isDisabled;
}

int32_t CJMP_ArkUI_AccessibilityState_IsDisabled(CJMP_ArkUI_AccessibilityState* state)
{
    CHECK_NULL_RETURN(state, 0);
    return state->isDisabled.value;
}

void CJMP_ArkUI_AccessibilityState_SetSelected(CJMP_ArkUI_AccessibilityState* state, int32_t isSelected)
{
    CHECK_NULL_VOID(state);
    state->isSelected.isSet = 1;
    state->isSelected.value = isSelected;
}

int32_t CJMP_ArkUI_AccessibilityState_IsSelected(CJMP_ArkUI_AccessibilityState* state)
{
    CHECK_NULL_RETURN(state, 0);
    return state->isSelected.value;
}

void CJMP_ArkUI_AccessibilityState_SetCheckedState(CJMP_ArkUI_AccessibilityState* state, int32_t checkedState)
{
    CHECK_NULL_VOID(state);
    state->checkedType.isSet = 1;
    state->checkedType.value = checkedState;
}

int32_t CJMP_ArkUI_AccessibilityState_GetCheckedState(CJMP_ArkUI_AccessibilityState* state)
{
    CHECK_NULL_RETURN(state, 0);
    return state->checkedType.value;
}

CJMP_ArkUI_AccessibilityValue* CJMP_ArkUI_AccessibilityValue_Create()
{
    CJMP_ArkUI_AccessibilityValue* value = new CJMP_ArkUI_AccessibilityValue;
    value->min = CJMP_ArkUI_OptionalInt { 0, -1 };
    value->max = CJMP_ArkUI_OptionalInt { 0, -1 };
    value->current = CJMP_ArkUI_OptionalInt { 0, -1 };
    value->text = CJMP_ArkUI_OptionalCharPtr { 0, "" };
    return value;
}

void CJMP_ArkUI_AccessibilityValue_Dispose(CJMP_ArkUI_AccessibilityValue* value)
{
    delete value;
}

void CJMP_ArkUI_AccessibilityValue_SetMin(CJMP_ArkUI_AccessibilityValue* value, int32_t min)
{
    CHECK_NULL_VOID(value);
    value->min.isSet = 1;
    value->min.value = min;
}

int32_t CJMP_ArkUI_AccessibilityValue_GetMin(CJMP_ArkUI_AccessibilityValue* value)
{
    CHECK_NULL_RETURN(value, -1);
    return value->min.value;
}

void CJMP_ArkUI_AccessibilityValue_SetMax(CJMP_ArkUI_AccessibilityValue* value, int32_t max)
{
    CHECK_NULL_VOID(value);
    value->max.isSet = 1;
    value->max.value = max;
}

int32_t CJMP_ArkUI_AccessibilityValue_GetMax(CJMP_ArkUI_AccessibilityValue* value)
{
    CHECK_NULL_RETURN(value, -1);
    return value->max.value;
}

void CJMP_ArkUI_AccessibilityValue_SetCurrent(CJMP_ArkUI_AccessibilityValue* value, int32_t current)
{
    CHECK_NULL_VOID(value);
    value->current.isSet = 1;
    value->current.value = current;
}

int32_t CJMP_ArkUI_AccessibilityValue_GetCurrent(CJMP_ArkUI_AccessibilityValue* value)
{
    CHECK_NULL_RETURN(value, -1);
    return value->current.value;
}

void CJMP_ArkUI_AccessibilityValue_SetText(CJMP_ArkUI_AccessibilityValue* value, const char* text)
{
    CHECK_NULL_VOID(value);
    value->text.isSet = 1;
    value->text.value = text;
}

const char* CJMP_ArkUI_AccessibilityValue_GetText(CJMP_ArkUI_AccessibilityValue* value)
{
    CHECK_NULL_RETURN(value, "");
    return value->text.value;
}
#ifdef __cplusplus
};
#endif

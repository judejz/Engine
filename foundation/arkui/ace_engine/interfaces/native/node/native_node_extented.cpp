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

Keels_ArkUI_LayoutConstraint* Keels_ArkUI_LayoutConstraint_Create()
{
    Keels_ArkUI_LayoutConstraint* layoutConstraint = new Keels_ArkUI_LayoutConstraint { 0, 0, 0, 0, 0, 0 };
    return layoutConstraint;
}

Keels_ArkUI_LayoutConstraint* Keels_ArkUI_LayoutConstraint_Copy(const Keels_ArkUI_LayoutConstraint* constraint)
{
    CHECK_NULL_RETURN(constraint, nullptr);
    Keels_ArkUI_LayoutConstraint* layoutConstraint = new Keels_ArkUI_LayoutConstraint { 0, 0, 0, 0, 0, 0 };
    layoutConstraint->minWidth = constraint->minWidth;
    layoutConstraint->maxWidth = constraint->maxWidth;
    layoutConstraint->minHeight = constraint->minHeight;
    layoutConstraint->maxHeight = constraint->maxHeight;
    layoutConstraint->percentReferWidth = constraint->percentReferWidth;
    layoutConstraint->percentReferHeight = constraint->percentReferHeight;
    return layoutConstraint;
}

void* Keels_ArkUI_LayoutConstraint_Dispose(Keels_ArkUI_LayoutConstraint* constraint)
{
    delete constraint;
    return nullptr;
}

Keels_ArkUI_LayoutConstraint* Keels_ArkUI_NodeCustomEvent_GetLayoutConstraintInMeasure(Keels_ArkUI_NodeCustomEvent* event)
{
    CHECK_NULL_RETURN(event, nullptr);
    Keels_ArkUI_LayoutConstraint* layoutConstraint = new Keels_ArkUI_LayoutConstraint;
    layoutConstraint->minWidth = event->event->data[NUM_0];
    layoutConstraint->minHeight = event->event->data[NUM_1];
    layoutConstraint->maxWidth = event->event->data[NUM_2];
    layoutConstraint->maxHeight = event->event->data[NUM_3];
    layoutConstraint->percentReferWidth = event->event->data[NUM_4];
    layoutConstraint->percentReferHeight = event->event->data[NUM_5];
    return layoutConstraint;
}

Keels_ArkUI_IntOffset Keels_ArkUI_NodeCustomEvent_GetPositionInLayout(Keels_ArkUI_NodeCustomEvent* event)
{
    Keels_ArkUI_IntOffset intOffset;
    CHECK_NULL_RETURN(event, intOffset);
    intOffset.x = event->event->data[NUM_0];
    intOffset.y = event->event->data[NUM_1];
    return intOffset;
}

Keels_ArkUI_DrawContext* Keels_ArkUI_NodeCustomEvent_GetDrawContextInDraw(Keels_ArkUI_NodeCustomEvent* event)
{
    CHECK_NULL_RETURN(event, nullptr);
    Keels_ArkUI_DrawContext* drawContext = new Keels_ArkUI_DrawContext();
    drawContext->width = event->event->data[NUM_2];
    drawContext->height = event->event->data[NUM_3];
    drawContext->canvas = reinterpret_cast<void*>(event->event->canvas);
    return drawContext;
}

int32_t Keels_ArkUI_NodeCustomEvent_GetEventTargetId(Keels_ArkUI_NodeCustomEvent* event)
{
    CHECK_NULL_RETURN(event, -1);
    return event->targetId;
}

void* Keels_ArkUI_NodeCustomEvent_GetUserData(Keels_ArkUI_NodeCustomEvent* event)
{
    CHECK_NULL_RETURN(event, nullptr);
    return event->userData;
}

Keels_ArkUI_NodeHandle Keels_ArkUI_NodeCustomEvent_GetNodeHandle(Keels_ArkUI_NodeCustomEvent* event)
{
    CHECK_NULL_RETURN(event, nullptr);
    return event->node;
}

Keels_ArkUI_NodeCustomEventType Keels_ArkUI_NodeCustomEvent_GetEventType(Keels_ArkUI_NodeCustomEvent* event)
{
    CHECK_NULL_RETURN(event, static_cast<Keels_ArkUI_NodeCustomEventType>(-1));
    return static_cast<Keels_ArkUI_NodeCustomEventType>(event->event->kind);
}

int32_t Keels_ArkUI_NodeCustomEvent_GetCustomSpanMeasureInfo(
    Keels_ArkUI_NodeCustomEvent* event, Keels_ArkUI_CustomSpanMeasureInfo* info)
{
    if (!event || !info || !event->event) {
        return KEELS_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    info->fontSize = event->event->numberData[0].f32;
    return KEELS_ARKUI_ERROR_CODE_NO_ERROR;
}

int32_t Keels_ArkUI_NodeCustomEvent_SetCustomSpanMetrics(Keels_ArkUI_NodeCustomEvent* event, Keels_ArkUI_CustomSpanMetrics* metrics)
{
    if (!event || !metrics || !event->event) {
        return KEELS_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    event->event->numberReturnData[0].f32 = metrics->width;
    event->event->numberReturnData[1].f32 = metrics->height;
    return KEELS_ARKUI_ERROR_CODE_NO_ERROR;
}

int32_t Keels_ArkUI_NodeCustomEvent_GetCustomSpanDrawInfo(Keels_ArkUI_NodeCustomEvent* event, Keels_ArkUI_CustomSpanDrawInfo* info)
{
    if (!event || !info || !event->event) {
        return KEELS_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    info->optionsX = event->event->numberData[0].f32;          // 0: x offset
    info->optionsLineTop = event->event->numberData[1].f32;    // 1: LineTop value
    info->optionsLineBottom = event->event->numberData[2].f32; // 2: LineBottom value
    info->optionsBaseLine = event->event->numberData[3].f32;   // 3: BaseLine value
    return KEELS_ARKUI_ERROR_CODE_NO_ERROR;
}

Keels_ArkUI_CustomSpanMeasureInfo* Keels_ArkUI_CustomSpanMeasureInfo_Create(void)
{
    Keels_ArkUI_CustomSpanMeasureInfo* info = new Keels_ArkUI_CustomSpanMeasureInfo { 0 };
    return info;
}

void Keels_ArkUI_CustomSpanMeasureInfo_Dispose(Keels_ArkUI_CustomSpanMeasureInfo* info)
{
    if (!info) {
        return;
    }
    delete info;
    info = nullptr;
}

float Keels_ArkUI_CustomSpanMeasureInfo_GetFontSize(Keels_ArkUI_CustomSpanMeasureInfo* info)
{
    if (!info) {
        return 0.0f;
    }
    return info->fontSize;
}

Keels_ArkUI_CustomSpanMetrics* Keels_ArkUI_CustomSpanMetrics_Create(void)
{
    Keels_ArkUI_CustomSpanMetrics* metrics = new Keels_ArkUI_CustomSpanMetrics { 0, 0 };
    return metrics;
}

void Keels_ArkUI_CustomSpanMetrics_Dispose(Keels_ArkUI_CustomSpanMetrics* metrics)
{
    if (!metrics) {
        return;
    }
    delete metrics;
    metrics = nullptr;
}

int32_t Keels_ArkUI_CustomSpanMetrics_SetWidth(Keels_ArkUI_CustomSpanMetrics* metrics, float width)
{
    if (!metrics) {
        return KEELS_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    metrics->width = width;
    return KEELS_ARKUI_ERROR_CODE_NO_ERROR;
}

int32_t Keels_ArkUI_CustomSpanMetrics_SetHeight(Keels_ArkUI_CustomSpanMetrics* metrics, float height)
{
    if (!metrics) {
        return KEELS_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    metrics->height = height;
    return KEELS_ARKUI_ERROR_CODE_NO_ERROR;
}

Keels_ArkUI_CustomSpanDrawInfo* Keels_ArkUI_CustomSpanDrawInfo_Create(void)
{
    Keels_ArkUI_CustomSpanDrawInfo* info = new Keels_ArkUI_CustomSpanDrawInfo { 0, 0, 0, 0 };
    return info;
}

void Keels_ArkUI_CustomSpanDrawInfo_Dispose(Keels_ArkUI_CustomSpanDrawInfo* info)
{
    if (!info) {
        return;
    }
    delete info;
    info = nullptr;
}

float Keels_ArkUI_CustomSpanDrawInfo_GetXOffset(Keels_ArkUI_CustomSpanDrawInfo* info)
{
    if (!info) {
        return 0.0f;
    }
    return info->optionsX;
}

float Keels_ArkUI_CustomSpanDrawInfo_GetLineTop(Keels_ArkUI_CustomSpanDrawInfo* info)
{
    if (!info) {
        return 0.0f;
    }
    return info->optionsLineTop;
}

float Keels_ArkUI_CustomSpanDrawInfo_GetLineBottom(Keels_ArkUI_CustomSpanDrawInfo* info)
{
    if (!info) {
        return 0.0f;
    }
    return info->optionsLineBottom;
}

float Keels_ArkUI_CustomSpanDrawInfo_GetBaseline(Keels_ArkUI_CustomSpanDrawInfo* info)
{
    if (!info) {
        return 0.0f;
    }
    return info->optionsBaseLine;
}

int32_t Keels_ArkUI_LayoutConstraint_GetMaxWidth(const Keels_ArkUI_LayoutConstraint* constraint)
{
    CHECK_NULL_RETURN(constraint, -1);
    return constraint->maxWidth;
}
int32_t Keels_ArkUI_LayoutConstraint_GetMinWidth(const Keels_ArkUI_LayoutConstraint* constraint)
{
    CHECK_NULL_RETURN(constraint, -1);
    return constraint->minWidth;
}
int32_t Keels_ArkUI_LayoutConstraint_GetMaxHeight(const Keels_ArkUI_LayoutConstraint* constraint)
{
    CHECK_NULL_RETURN(constraint, -1);
    return constraint->maxHeight;
}
int32_t Keels_ArkUI_LayoutConstraint_GetMinHeight(const Keels_ArkUI_LayoutConstraint* constraint)
{
    CHECK_NULL_RETURN(constraint, -1);
    return constraint->minHeight;
}
int32_t Keels_ArkUI_LayoutConstraint_GetPercentReferenceWidth(const Keels_ArkUI_LayoutConstraint* constraint)
{
    CHECK_NULL_RETURN(constraint, -1);
    return constraint->percentReferWidth;
}
int32_t Keels_ArkUI_LayoutConstraint_GetPercentReferenceHeight(const Keels_ArkUI_LayoutConstraint* constraint)
{
    CHECK_NULL_RETURN(constraint, -1);
    return constraint->percentReferHeight;
}

void Keels_ArkUI_LayoutConstraint_SetMinWidth(Keels_ArkUI_LayoutConstraint* constraint, int32_t value)
{
    CHECK_NULL_VOID(constraint);
    constraint->minWidth = value;
}
void Keels_ArkUI_LayoutConstraint_SetMaxWidth(Keels_ArkUI_LayoutConstraint* constraint, int32_t value)
{
    CHECK_NULL_VOID(constraint);
    constraint->maxWidth = value;
}

void Keels_ArkUI_LayoutConstraint_SetMaxHeight(Keels_ArkUI_LayoutConstraint* constraint, int32_t value)
{
    CHECK_NULL_VOID(constraint);
    constraint->maxHeight = value;
}
void Keels_ArkUI_LayoutConstraint_SetMinHeight(Keels_ArkUI_LayoutConstraint* constraint, int32_t value)
{
    CHECK_NULL_VOID(constraint);
    constraint->minHeight = value;
}
void Keels_ArkUI_LayoutConstraint_SetPercentReferenceWidth(Keels_ArkUI_LayoutConstraint* constraint, int32_t value)
{
    CHECK_NULL_VOID(constraint);
    constraint->percentReferWidth = value;
}
void Keels_ArkUI_LayoutConstraint_SetPercentReferenceHeight(Keels_ArkUI_LayoutConstraint* constraint, int32_t value)
{
    CHECK_NULL_VOID(constraint);
    constraint->percentReferHeight = value;
}

void* Keels_ArkUI_DrawContext_GetCanvas(Keels_ArkUI_DrawContext* context)
{
    return context ? context->canvas : nullptr;
}
Keels_ArkUI_IntSize Keels_ArkUI_DrawContext_GetSize(Keels_ArkUI_DrawContext* context)
{
    Keels_ArkUI_IntSize intSize;
    if (context == nullptr) {
        return intSize;
    }
    intSize.width = context->width;
    intSize.height = context->height;
    return intSize;
}

Keels_ArkUI_SwiperIndicator* Keels_ArkUI_SwiperIndicator_Create(Keels_ArkUI_SwiperIndicatorType indicatorType)
{
    if (indicatorType != KEELS_ARKUI_SWIPER_INDICATOR_TYPE_DOT) {
        return nullptr;
    }
    Keels_ArkUI_SwiperIndicator* indicator = new Keels_ArkUI_SwiperIndicator;
    indicator->type = indicatorType;
    indicator->dimLeft = ArkUI_OptionalFloat { 0, 0.0f };
    indicator->dimRight = ArkUI_OptionalFloat { 0, 0.0f };
    indicator->dimTop = ArkUI_OptionalFloat { 0, 0.0f };
    indicator->dimBottom = ArkUI_OptionalFloat { 0, 0.0f };
    if (indicatorType == KEELS_ARKUI_SWIPER_INDICATOR_TYPE_DOT) {
        indicator->itemWidth = ArkUI_OptionalFloat { 0, 0.0f };
        indicator->itemHeight = ArkUI_OptionalFloat { 0, 0.0f };
        indicator->selectedItemWidth = ArkUI_OptionalFloat { 0, 0.0f };
        indicator->selectedItemHeight = ArkUI_OptionalFloat { 0, 0.0f };
        indicator->maskValue = ArkUI_OptionalInt { 0, 0 };
        indicator->colorValue = ArkUI_OptionalUint { 0, 0xFF000000 };
        indicator->selectedColorValue = ArkUI_OptionalUint { 0, 0xFF000000 };
        indicator->maxDisplayCount = ArkUI_OptionalInt { 0, 0 };
    } else {
        return nullptr;
    }
    return indicator;
}

void Keels_ArkUI_SwiperIndicator_Dispose(Keels_ArkUI_SwiperIndicator* indicator)
{
    delete indicator;
}

void Keels_ArkUI_SwiperIndicator_SetStartPosition(Keels_ArkUI_SwiperIndicator* indicator, float value)
{
    CHECK_NULL_VOID(indicator);
    indicator->dimLeft.isSet = 1;
    indicator->dimLeft.value = value;
}

float Keels_ArkUI_SwiperIndicator_GetStartPosition(Keels_ArkUI_SwiperIndicator* indicator)
{
    CHECK_NULL_RETURN(indicator, 0.0f);
    return indicator->dimLeft.value;
}

void Keels_ArkUI_SwiperIndicator_SetTopPosition(Keels_ArkUI_SwiperIndicator* indicator, float value)
{
    CHECK_NULL_VOID(indicator);
    indicator->dimTop.isSet = 1;
    indicator->dimTop.value = value;
}

float Keels_ArkUI_SwiperIndicator_GetTopPosition(Keels_ArkUI_SwiperIndicator* indicator)
{
    CHECK_NULL_RETURN(indicator, 0.0f);
    return indicator->dimTop.value;
}

void Keels_ArkUI_SwiperIndicator_SetEndPosition(Keels_ArkUI_SwiperIndicator* indicator, float value)
{
    CHECK_NULL_VOID(indicator);
    indicator->dimRight.isSet = 1;
    indicator->dimRight.value = value;
}

float Keels_ArkUI_SwiperIndicator_GetEndPosition(Keels_ArkUI_SwiperIndicator* indicator)
{
    CHECK_NULL_RETURN(indicator, 0.0f);
    return indicator->dimRight.value;
}

void Keels_ArkUI_SwiperIndicator_SetBottomPosition(Keels_ArkUI_SwiperIndicator* indicator, float value)
{
    CHECK_NULL_VOID(indicator);
    indicator->dimBottom.isSet = 1;
    indicator->dimBottom.value = value;
}

float Keels_ArkUI_SwiperIndicator_GetBottomPosition(Keels_ArkUI_SwiperIndicator* indicator)
{
    CHECK_NULL_RETURN(indicator, 0.0f);
    return indicator->dimBottom.value;
}

void Keels_ArkUI_SwiperIndicator_SetItemWidth(Keels_ArkUI_SwiperIndicator* indicator, float value)
{
    CHECK_NULL_VOID(indicator);
    indicator->itemWidth.isSet = 1;
    indicator->itemWidth.value = value;
}

float Keels_ArkUI_SwiperIndicator_GetItemWidth(Keels_ArkUI_SwiperIndicator* indicator)
{
    CHECK_NULL_RETURN(indicator, 0.0f);
    return indicator->itemWidth.value;
}

void Keels_ArkUI_SwiperIndicator_SetItemHeight(Keels_ArkUI_SwiperIndicator* indicator, float value)
{
    CHECK_NULL_VOID(indicator);
    indicator->itemHeight.isSet = 1;
    indicator->itemHeight.value = value;
}

float Keels_ArkUI_SwiperIndicator_GetItemHeight(Keels_ArkUI_SwiperIndicator* indicator)
{
    CHECK_NULL_RETURN(indicator, 0.0f);
    return indicator->itemHeight.value;
}

void Keels_ArkUI_SwiperIndicator_SetSelectedItemWidth(Keels_ArkUI_SwiperIndicator* indicator, float value)
{
    CHECK_NULL_VOID(indicator);
    indicator->selectedItemWidth.isSet = 1;
    indicator->selectedItemWidth.value = value;
}

float Keels_ArkUI_SwiperIndicator_GetSelectedItemWidth(Keels_ArkUI_SwiperIndicator* indicator)
{
    CHECK_NULL_RETURN(indicator, 0.0f);
    return indicator->selectedItemWidth.value;
}

void Keels_ArkUI_SwiperIndicator_SetSelectedItemHeight(Keels_ArkUI_SwiperIndicator* indicator, float value)
{
    CHECK_NULL_VOID(indicator);
    indicator->selectedItemHeight.isSet = 1;
    indicator->selectedItemHeight.value = value;
}

float Keels_ArkUI_SwiperIndicator_GetSelectedItemHeight(Keels_ArkUI_SwiperIndicator* indicator)
{
    CHECK_NULL_RETURN(indicator, 0.0f);
    return indicator->selectedItemHeight.value;
}

void Keels_ArkUI_SwiperIndicator_SetMask(Keels_ArkUI_SwiperIndicator* indicator, int32_t mask)
{
    CHECK_NULL_VOID(indicator);
    indicator->maskValue.isSet = 1;
    indicator->maskValue.value = mask;
}

int32_t Keels_ArkUI_SwiperIndicator_GetMask(Keels_ArkUI_SwiperIndicator* indicator)
{
    CHECK_NULL_RETURN(indicator, 0);
    return indicator->maskValue.value;
}

void Keels_ArkUI_SwiperIndicator_SetColor(Keels_ArkUI_SwiperIndicator* indicator, uint32_t color)
{
    CHECK_NULL_VOID(indicator);
    indicator->colorValue.isSet = 1;
    indicator->colorValue.value = color;
}

uint32_t Keels_ArkUI_SwiperIndicator_GetColor(Keels_ArkUI_SwiperIndicator* indicator)
{
    CHECK_NULL_RETURN(indicator, 0);
    return indicator->colorValue.value;
}

void Keels_ArkUI_SwiperIndicator_SetSelectedColor(Keels_ArkUI_SwiperIndicator* indicator, uint32_t selectedColor)
{
    CHECK_NULL_VOID(indicator);
    indicator->selectedColorValue.isSet = 1;
    indicator->selectedColorValue.value = selectedColor;
}

uint32_t Keels_ArkUI_SwiperIndicator_GetSelectedColor(Keels_ArkUI_SwiperIndicator* indicator)
{
    CHECK_NULL_RETURN(indicator, 0);
    return indicator->selectedColorValue.value;
}

int32_t Keels_ArkUI_SwiperIndicator_SetMaxDisplayCount(Keels_ArkUI_SwiperIndicator* indicator, int32_t maxDisplayCount)
{
    CHECK_NULL_RETURN(indicator, KEELS_ARKUI_ERROR_CODE_PARAM_INVALID);
    if (maxDisplayCount < MAX_DISPLAY_COUNT_MIN || maxDisplayCount > MAX_DISPLAY_COUNT_MAX) {
        return KEELS_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    indicator->maxDisplayCount.isSet = 1;
    indicator->maxDisplayCount.value = maxDisplayCount;
    return KEELS_ARKUI_ERROR_CODE_NO_ERROR;
}

int32_t Keels_ArkUI_SwiperIndicator_GetMaxDisplayCount(Keels_ArkUI_SwiperIndicator* indicator)
{
    CHECK_NULL_RETURN(indicator, 0);
    return indicator->maxDisplayCount.value;
}

Keels_ArkUI_StyledString* Keels_ArkUI_StyledString_Create(
    Keels_Drawing_TypographyStyle* typoStyle, Keels_Drawing_FontCollection* collection)
{
    Keels_ArkUI_StyledString* storage = new Keels_ArkUI_StyledString;
    storage->builder = Keels_Drawing_CreateTypographyHandler(typoStyle, collection);
    Keels_Drawing_TypographyStyle* typographyStyle = Keels_Drawing_CreateTypographyStyle();
    storage->paragraphStyle = typographyStyle;
    return storage;
}

void Keels_ArkUI_StyledString_Destroy(Keels_ArkUI_StyledString* storage)
{
    Keels_Drawing_DestroyTypographyHandler(reinterpret_cast<Keels_Drawing_TypographyCreate*>(storage->builder));
    for (auto item : storage->items) {
        if (item->placeholder) {
            delete reinterpret_cast<Keels_Drawing_PlaceholderSpan*>(item->placeholder);
            item->placeholder = nullptr;
        }
        delete item;
    }
    while (!storage->styles.empty()) {
        auto style = reinterpret_cast<Keels_Drawing_TextStyle*>(storage->styles.top());
        Keels_Drawing_DestroyTextStyle(style);
        storage->styles.pop();
    }
    storage->styles = std::stack<void*>();
    storage->items.clear();
    Keels_Drawing_TypographyStyle* paragraphStyle = reinterpret_cast<Keels_Drawing_TypographyStyle*>(storage->paragraphStyle);
    Keels_Drawing_DestroyTypographyStyle(paragraphStyle);
    delete storage;
}

void Keels_ArkUI_StyledString_PushTextStyle(Keels_ArkUI_StyledString* storage, Keels_Drawing_TextStyle* style)
{
    Keels_Drawing_TypographyHandlerPushTextStyle(reinterpret_cast<Keels_Drawing_TypographyCreate*>(storage->builder), style);
    Keels_Drawing_TextStyle* textStyle = Keels_Drawing_CreateTextStyle();
    // copy text style
    if (style) {
        Keels_Drawing_SetTextStyleColor(textStyle, Keels_Drawing_TextStyleGetColor(style));
        Keels_Drawing_SetTextStyleFontSize(textStyle, Keels_Drawing_TextStyleGetFontSize(style));
        Keels_Drawing_SetTextStyleFontWeight(textStyle, Keels_Drawing_TextStyleGetFontWeight(style));
        Keels_Drawing_SetTextStyleBaseLine(textStyle, Keels_Drawing_TextStyleGetBaseline(style));
        Keels_Drawing_SetTextStyleFontHeight(textStyle, Keels_Drawing_TextStyleGetFontHeight(style));
        Keels_Drawing_SetTextStyleFontStyle(textStyle, Keels_Drawing_TextStyleGetFontStyle(style));
    }
    storage->styles.push(textStyle);
}

void Keels_ArkUI_StyledString_AddText(Keels_ArkUI_StyledString* storage, const char* content)
{
    Keels_Drawing_TypographyHandlerAddText(reinterpret_cast<Keels_Drawing_TypographyCreate*>(storage->builder), content);

    Keels_ArkUI_SpanItem* spanItem = new Keels_ArkUI_SpanItem;
    spanItem->content = content;
    if (storage->styles.empty()) {
        spanItem->textStyle = nullptr;
    } else {
        spanItem->textStyle = storage->styles.top();
    }
    storage->items.emplace_back(spanItem);
}

void Keels_ArkUI_StyledString_PopTextStyle(Keels_ArkUI_StyledString* storage)
{
    Keels_Drawing_TypographyHandlerPopTextStyle(reinterpret_cast<Keels_Drawing_TypographyCreate*>(storage->builder));
    if (storage->styles.empty()) {
        return;
    }
    storage->styles.pop();
}

Keels_Drawing_Typography* Keels_ArkUI_StyledString_CreateTypography(Keels_ArkUI_StyledString* storage)
{
    Keels_Drawing_Typography* paragraph =
        Keels_Drawing_CreateTypography(reinterpret_cast<Keels_Drawing_TypographyCreate*>(storage->builder));
    storage->paragraph = paragraph;
    return reinterpret_cast<Keels_Drawing_Typography*>(paragraph);
}

void Keels_ArkUI_StyledString_AddPlaceholder(Keels_ArkUI_StyledString* storage, Keels_Drawing_PlaceholderSpan* placeholder)
{
    Keels_Drawing_TypographyHandlerAddPlaceholder(
        reinterpret_cast<Keels_Drawing_TypographyCreate*>(storage->builder), placeholder);
    Keels_ArkUI_SpanItem* spanItem = new Keels_ArkUI_SpanItem;
    if (placeholder) {
        spanItem->placeholder = new Keels_Drawing_PlaceholderSpan { placeholder->width, placeholder->height,
            placeholder->alignment, placeholder->baseline, placeholder->baselineOffset };
    } else {
        spanItem->placeholder = new Keels_Drawing_PlaceholderSpan();
    }
    storage->items.emplace_back(spanItem);
}

Keels_ArkUI_AccessibilityState* Keels_ArkUI_AccessibilityState_Create()
{
    Keels_ArkUI_AccessibilityState* state = new Keels_ArkUI_AccessibilityState;
    state->isDisabled = ArkUI_OptionalInt { 0, 0 };
    state->isSelected = ArkUI_OptionalInt { 0, 0 };
    state->checkedType = ArkUI_OptionalInt { 0, 0 };
    return state;
}

void Keels_ArkUI_AccessibilityState_Dispose(Keels_ArkUI_AccessibilityState* state)
{
    delete state;
}

void Keels_ArkUI_AccessibilityState_SetDisabled(Keels_ArkUI_AccessibilityState* state, int32_t isDisabled)
{
    CHECK_NULL_VOID(state);
    state->isDisabled.isSet = 1;
    state->isDisabled.value = isDisabled;
}

int32_t Keels_ArkUI_AccessibilityState_IsDisabled(Keels_ArkUI_AccessibilityState* state)
{
    CHECK_NULL_RETURN(state, 0);
    return state->isDisabled.value;
}

void Keels_ArkUI_AccessibilityState_SetSelected(Keels_ArkUI_AccessibilityState* state, int32_t isSelected)
{
    CHECK_NULL_VOID(state);
    state->isSelected.isSet = 1;
    state->isSelected.value = isSelected;
}

int32_t Keels_ArkUI_AccessibilityState_IsSelected(Keels_ArkUI_AccessibilityState* state)
{
    CHECK_NULL_RETURN(state, 0);
    return state->isSelected.value;
}

void Keels_ArkUI_AccessibilityState_SetCheckedState(Keels_ArkUI_AccessibilityState* state, int32_t checkedState)
{
    CHECK_NULL_VOID(state);
    state->checkedType.isSet = 1;
    state->checkedType.value = checkedState;
}

int32_t Keels_ArkUI_AccessibilityState_GetCheckedState(Keels_ArkUI_AccessibilityState* state)
{
    CHECK_NULL_RETURN(state, 0);
    return state->checkedType.value;
}

Keels_ArkUI_AccessibilityValue* Keels_ArkUI_AccessibilityValue_Create()
{
    Keels_ArkUI_AccessibilityValue* value = new Keels_ArkUI_AccessibilityValue;
    value->min = ArkUI_OptionalInt { 0, -1 };
    value->max = ArkUI_OptionalInt { 0, -1 };
    value->current = ArkUI_OptionalInt { 0, -1 };
    value->text = ArkUI_OptionalCharPtr { 0, "" };
    return value;
}

void Keels_ArkUI_AccessibilityValue_Dispose(Keels_ArkUI_AccessibilityValue* value)
{
    delete value;
}

void Keels_ArkUI_AccessibilityValue_SetMin(Keels_ArkUI_AccessibilityValue* value, int32_t min)
{
    CHECK_NULL_VOID(value);
    value->min.isSet = 1;
    value->min.value = min;
}

int32_t Keels_ArkUI_AccessibilityValue_GetMin(Keels_ArkUI_AccessibilityValue* value)
{
    CHECK_NULL_RETURN(value, -1);
    return value->min.value;
}

void Keels_ArkUI_AccessibilityValue_SetMax(Keels_ArkUI_AccessibilityValue* value, int32_t max)
{
    CHECK_NULL_VOID(value);
    value->max.isSet = 1;
    value->max.value = max;
}

int32_t Keels_ArkUI_AccessibilityValue_GetMax(Keels_ArkUI_AccessibilityValue* value)
{
    CHECK_NULL_RETURN(value, -1);
    return value->max.value;
}

void Keels_ArkUI_AccessibilityValue_SetCurrent(Keels_ArkUI_AccessibilityValue* value, int32_t current)
{
    CHECK_NULL_VOID(value);
    value->current.isSet = 1;
    value->current.value = current;
}

int32_t Keels_ArkUI_AccessibilityValue_GetCurrent(Keels_ArkUI_AccessibilityValue* value)
{
    CHECK_NULL_RETURN(value, -1);
    return value->current.value;
}

void Keels_ArkUI_AccessibilityValue_SetText(Keels_ArkUI_AccessibilityValue* value, const char* text)
{
    CHECK_NULL_VOID(value);
    value->text.isSet = 1;
    value->text.value = text;
}

const char* Keels_ArkUI_AccessibilityValue_GetText(Keels_ArkUI_AccessibilityValue* value)
{
    CHECK_NULL_RETURN(value, "");
    return value->text.value;
}
#ifdef __cplusplus
};
#endif

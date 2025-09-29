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

#include "native_type.h"
#include "node/node_model.h"

#include "base/utils/utils.h"

#ifdef __cplusplus
extern "C" {
#endif

Keels_ArkUI_GuidelineOption* Keels_ArkUI_GuidelineOption_Create(int32_t size)
{
    Keels_ArkUI_GuidelineOption* guidelinePtr = new Keels_ArkUI_GuidelineOption;
    guidelinePtr->styles.resize(size);
    return guidelinePtr;
}

void Keels_ArkUI_GuidelineOption_Dispose(Keels_ArkUI_GuidelineOption* guideline)
{
    if (guideline == nullptr) {
        return;
    }
    delete guideline;
}

void Keels_ArkUI_GuidelineOption_SetId(Keels_ArkUI_GuidelineOption* guideline, const char* value, int32_t index)
{
    if (guideline == nullptr || index < 0 || index >= static_cast<int32_t>(guideline->styles.size())) {
        return;
    }
    guideline->styles[index].id = value;
}

void Keels_ArkUI_GuidelineOption_SetDirection(Keels_ArkUI_GuidelineOption* guideline, Keels_ArkUI_Axis value, int32_t index)
{
    if (guideline == nullptr || index < 0 || index >= static_cast<int32_t>(guideline->styles.size())) {
        return;
    }
    guideline->styles[index].direction = value;
}

void Keels_ArkUI_GuidelineOption_SetPositionStart(Keels_ArkUI_GuidelineOption* guideline, float value, int32_t index)
{
    if (guideline == nullptr || index < 0 || index >= static_cast<int32_t>(guideline->styles.size())) {
        return;
    }
    guideline->styles[index].hasStart = true;
    guideline->styles[index].start = value;
}

void Keels_ArkUI_GuidelineOption_SetPositionEnd(Keels_ArkUI_GuidelineOption* guideline, float value, int32_t index)
{
    if (guideline == nullptr || index < 0 || index >= static_cast<int32_t>(guideline->styles.size())) {
        return;
    }
    guideline->styles[index].hasEnd = true;
    guideline->styles[index].end = value;
}

const char* Keels_ArkUI_GuidelineOption_GetId(Keels_ArkUI_GuidelineOption* guideline, int32_t index)
{
    if (guideline == nullptr || index < 0 || index >= static_cast<int32_t>(guideline->styles.size())) {
        return nullptr;
    }
    return guideline->styles[index].id.c_str();
}

Keels_ArkUI_Axis Keels_ArkUI_GuidelineOption_GetDirection(Keels_ArkUI_GuidelineOption* guideline, int32_t index)
{
    if (guideline == nullptr || index < 0 || index >= static_cast<int32_t>(guideline->styles.size())) {
        return static_cast<Keels_ArkUI_Axis>(-1);
    }
    return guideline->styles[index].direction;
}

float Keels_ArkUI_GuidelineOption_GetPositionStart(Keels_ArkUI_GuidelineOption* guideline, int32_t index)
{
    if (guideline == nullptr || index < 0 || index >= static_cast<int32_t>(guideline->styles.size())) {
        return 0.0f;
    }
    return guideline->styles[index].start;
}

float Keels_ArkUI_GuidelineOption_GetPositionEnd(Keels_ArkUI_GuidelineOption* guideline, int32_t index)
{
    if (guideline == nullptr || index < 0 || index >= static_cast<int32_t>(guideline->styles.size())) {
        return 0.0f;
    }
    return guideline->styles[index].end;
}

Keels_ArkUI_BarrierOption* Keels_ArkUI_BarrierOption_Create(int32_t size)
{
    Keels_ArkUI_BarrierOption* barrierStylePtr = new Keels_ArkUI_BarrierOption;
    if (size < 0) {
        return barrierStylePtr;
    }
    barrierStylePtr->styles.resize(static_cast<uint32_t>(size));
    return barrierStylePtr;
}

void Keels_ArkUI_BarrierOption_Dispose(Keels_ArkUI_BarrierOption* barrierStyle)
{
    if (barrierStyle == nullptr) {
        return;
    }
    delete barrierStyle;
}

void Keels_ArkUI_BarrierOption_SetId(Keels_ArkUI_BarrierOption* barrierStyle, const char* value, int32_t index)
{
    if (barrierStyle == nullptr || index < 0 || index >= static_cast<int32_t>(barrierStyle->styles.size())) {
        return;
    }
    barrierStyle->styles[index].id = value;
}

void Keels_ArkUI_BarrierOption_SetDirection(Keels_ArkUI_BarrierOption* barrierStyle, Keels_ArkUI_BarrierDirection value, int32_t index)
{
    if (barrierStyle == nullptr || index < 0 || index >= static_cast<int32_t>(barrierStyle->styles.size())) {
        return;
    }
    barrierStyle->styles[index].direction = value;
}

void Keels_ArkUI_BarrierOption_SetReferencedId(Keels_ArkUI_BarrierOption* barrierStyle, const char* value, int32_t index)
{
    if (barrierStyle == nullptr || index < 0 || index >= static_cast<int32_t>(barrierStyle->styles.size())) {
        return;
    }
    barrierStyle->styles[index].referencedId.push_back(value);
}

const char* Keels_ArkUI_BarrierOption_GetId(Keels_ArkUI_BarrierOption* barrierStyle, int32_t index)
{
    if (barrierStyle == nullptr || index < 0 || index >= static_cast<int32_t>(barrierStyle->styles.size())) {
        return nullptr;
    }
    return barrierStyle->styles[index].id.c_str();
}

Keels_ArkUI_BarrierDirection Keels_ArkUI_BarrierOption_GetDirection(Keels_ArkUI_BarrierOption* barrierStyle, int32_t index)
{
    if (barrierStyle == nullptr || index < 0 || index >= static_cast<int32_t>(barrierStyle->styles.size())) {
        return KEELS_ARKUI_BARRIER_DIRECTION_TOP; // or any default value
    }
    return barrierStyle->styles[index].direction;
}

const char* Keels_ArkUI_BarrierOption_GetReferencedId(
    Keels_ArkUI_BarrierOption* barrierStyle, int32_t index, int32_t referencedIndex)
{
    if (barrierStyle == nullptr || index < 0 || index >= static_cast<int32_t>(barrierStyle->styles.size()) ||
        referencedIndex < 0 ||
        referencedIndex >= static_cast<int32_t>(barrierStyle->styles[index].referencedId.size())) {
        return nullptr;
    }
    return barrierStyle->styles[index].referencedId[referencedIndex].c_str();
}

int32_t Keels_ArkUI_BarrierOption_GetReferencedIdSize(Keels_ArkUI_BarrierOption* barrierStyle, int32_t index)
{
    if (barrierStyle == nullptr || index < 0 || index >= static_cast<int32_t>(barrierStyle->styles.size())) {
        return 0;
    }
    return static_cast<int32_t>(barrierStyle->styles[index].referencedId.size());
}

Keels_ArkUI_AlignmentRuleOption* Keels_ArkUI_AlignmentRuleOption_Create()
{
    Keels_ArkUI_AlignmentRuleOption* option = new Keels_ArkUI_AlignmentRuleOption { .biasHorizontal = 0.5, .biasVertical = 0.5 };
    return option;
}

void Keels_ArkUI_AlignmentRuleOption_Dispose(Keels_ArkUI_AlignmentRuleOption* option)
{
    if (option == nullptr) {
        return;
    }
    delete option;
}
void Keels_ArkUI_AlignmentRuleOption_SetStart(
    Keels_ArkUI_AlignmentRuleOption* option, const char* id, Keels_ArkUI_HorizontalAlignment alignment)
{
    if (option == nullptr) {
        return;
    }
    if (!id) {
        option->left.hasValue = false;
        return;
    }
    option->left.hasValue = true;
    option->left.anchor = id;
    option->left.align = alignment;
}

void Keels_ArkUI_AlignmentRuleOption_SetEnd(
    Keels_ArkUI_AlignmentRuleOption* option, const char* id, Keels_ArkUI_HorizontalAlignment alignment)
{
    if (option == nullptr) {
        return;
    }
    if (!id) {
        option->right.hasValue = false;
        return;
    }
    option->right.hasValue = true;
    option->right.anchor = id;
    option->right.align = alignment;
}

void Keels_ArkUI_AlignmentRuleOption_SetCenterHorizontal(
    Keels_ArkUI_AlignmentRuleOption* option, const char* id, Keels_ArkUI_HorizontalAlignment alignment)
{
    if (option == nullptr) {
        return;
    }
    if (!id) {
        option->middle.hasValue = false;
        return;
    }
    option->middle.hasValue = true;
    option->middle.anchor = id;
    option->middle.align = alignment;
}

void Keels_ArkUI_AlignmentRuleOption_SetTop(
    Keels_ArkUI_AlignmentRuleOption* option, const char* id, Keels_ArkUI_VerticalAlignment alignment)
{
    if (option == nullptr) {
        return;
    }
    if (!id) {
        option->top.hasValue = false;
        return;
    }
    option->top.hasValue = true;
    option->top.anchor = id;
    option->top.align = alignment;
}

void Keels_ArkUI_AlignmentRuleOption_SetBottom(
    Keels_ArkUI_AlignmentRuleOption* option, const char* id, Keels_ArkUI_VerticalAlignment alignment)
{
    if (option == nullptr) {
        return;
    }
    if (!id) {
        option->bottom.hasValue = false;
        return;
    }
    option->bottom.hasValue = true;
    option->bottom.anchor = id;
    option->bottom.align = alignment;
}

void Keels_ArkUI_AlignmentRuleOption_SetCenterVertical(
    Keels_ArkUI_AlignmentRuleOption* option, const char* id, Keels_ArkUI_VerticalAlignment alignment)
{
    if (option == nullptr) {
        return;
    }
    if (!id) {
        option->center.hasValue = false;
        return;
    }
    option->center.hasValue = true;
    option->center.anchor = id;
    option->center.align = alignment;
}

void Keels_ArkUI_AlignmentRuleOption_SetBiasHorizontal(Keels_ArkUI_AlignmentRuleOption* option, float horizontal)
{
    if (option == nullptr) {
        return;
    }
    option->biasHorizontal = horizontal;
}

void Keels_ArkUI_AlignmentRuleOption_SetBiasVertical(Keels_ArkUI_AlignmentRuleOption* option, float vertical)
{
    if (option == nullptr) {
        return;
    }
    option->biasVertical = vertical;
}

const char* Keels_ArkUI_AlignmentRuleOption_GetStartId(Keels_ArkUI_AlignmentRuleOption* option)
{
    if (option == nullptr || !option->left.hasValue) {
        return nullptr;
    }
    return option->left.anchor.c_str();
}

Keels_ArkUI_HorizontalAlignment Keels_ArkUI_AlignmentRuleOption_GetStartAlignment(Keels_ArkUI_AlignmentRuleOption* option)
{
    if (option == nullptr || !option->left.hasValue) {
        return static_cast<Keels_ArkUI_HorizontalAlignment>(-1);
    }
    return option->left.align;
}

const char* Keels_ArkUI_AlignmentRuleOption_GetEndId(Keels_ArkUI_AlignmentRuleOption* option)
{
    if (option == nullptr || !option->right.hasValue) {
        return nullptr;
    }
    return option->right.anchor.c_str();
}

Keels_ArkUI_HorizontalAlignment Keels_ArkUI_AlignmentRuleOption_GetEndAlignment(Keels_ArkUI_AlignmentRuleOption* option)
{
    if (option == nullptr || !option->right.hasValue) {
        return static_cast<Keels_ArkUI_HorizontalAlignment>(-1);
    }
    return option->right.align;
}

const char* Keels_ArkUI_AlignmentRuleOption_GetCenterIdHorizontal(Keels_ArkUI_AlignmentRuleOption* option)
{
    if (option == nullptr || !option->middle.hasValue) {
        return nullptr;
    }
    return option->middle.anchor.c_str();
}

Keels_ArkUI_HorizontalAlignment Keels_ArkUI_AlignmentRuleOption_GetCenterAlignmentHorizontal(Keels_ArkUI_AlignmentRuleOption* option)
{
    if (option == nullptr || !option->middle.hasValue) {
        return static_cast<Keels_ArkUI_HorizontalAlignment>(-1);
    }
    return option->middle.align;
}

const char* Keels_ArkUI_AlignmentRuleOption_GetTopId(Keels_ArkUI_AlignmentRuleOption* option)
{
    if (option == nullptr || !option->top.hasValue) {
        return nullptr;
    }
    return option->top.anchor.c_str();
}

Keels_ArkUI_VerticalAlignment Keels_ArkUI_AlignmentRuleOption_GetTopAlignment(Keels_ArkUI_AlignmentRuleOption* option)
{
    if (option == nullptr || !option->top.hasValue) {
        return static_cast<Keels_ArkUI_VerticalAlignment>(-1);
    }
    return option->top.align;
}
const char* Keels_ArkUI_AlignmentRuleOption_GetBottomId(Keels_ArkUI_AlignmentRuleOption* option)
{
    if (option == nullptr || !option->bottom.hasValue) {
        return nullptr;
    }
    return option->bottom.anchor.c_str();
}

Keels_ArkUI_VerticalAlignment Keels_ArkUI_AlignmentRuleOption_GetBottomAlignment(Keels_ArkUI_AlignmentRuleOption* option)
{
    if (option == nullptr || !option->bottom.hasValue) {
        return static_cast<Keels_ArkUI_VerticalAlignment>(-1);
    }
    return option->bottom.align;
}

const char* Keels_ArkUI_AlignmentRuleOption_GetCenterIdVertical(Keels_ArkUI_AlignmentRuleOption* option)
{
    if (option == nullptr || !option->center.hasValue) {
        return nullptr;
    }
    return option->center.anchor.c_str();
}

Keels_ArkUI_VerticalAlignment Keels_ArkUI_AlignmentRuleOption_GetCenterAlignmentVertical(Keels_ArkUI_AlignmentRuleOption* option)
{
    if (option == nullptr || !option->center.hasValue) {
        return static_cast<Keels_ArkUI_VerticalAlignment>(-1);
    }
    return option->center.align;
}

float Keels_ArkUI_AlignmentRuleOption_GetBiasHorizontal(Keels_ArkUI_AlignmentRuleOption* option)
{
    if (option == nullptr) {
        return -1.0f;
    }
    return option->biasHorizontal;
}

float Keels_ArkUI_AlignmentRuleOption_GetBiasVertical(Keels_ArkUI_AlignmentRuleOption* option)
{
    if (option == nullptr) {
        return -1.0f;
    }
    return option->biasVertical;
}
#ifdef __cplusplus
};
#endif
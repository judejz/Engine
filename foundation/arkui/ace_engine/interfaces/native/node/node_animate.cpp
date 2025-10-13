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

#include <cstddef>
#include <cstdint>

#include "animate_impl.h"
#include "native_type.h"
#include "node/node_model.h"

#include "base/error/error_code.h"
#include "base/utils/utils.h"
#ifdef __cplusplus
extern "C" {
#endif

CJMP_ArkUI_AnimateOption* CJMP_ArkUI_AnimateOption_Create()
{
    CJMP_ArkUI_AnimateOption* option = new CJMP_ArkUI_AnimateOption;
    // duration default 1000
    option->duration = 1000;
    // tempo default 1.0
    option->tempo = 1.0f;
    option->curve = CJMP_ArkUI_AnimationCurve::CJMP_ARKUI_CURVE_EASE_IN_OUT;
    // delay default 0
    option->delay = 0;
    // iterations default 1
    option->iterations = 1;
    option->playMode = CJMP_ArkUI_AnimationPlayMode::CJMP_ARKUI_ANIMATION_PLAY_MODE_NORMAL;
    option->expectedFrameRateRange = nullptr;
    option->iCurve = nullptr;
    return option;
}

void CJMP_ArkUI_AnimateOption_Dispose(CJMP_ArkUI_AnimateOption* option)
{
    if (option == nullptr) {
        return;
    }
    if (option->expectedFrameRateRange != nullptr) {
        delete option->expectedFrameRateRange;
        option->expectedFrameRateRange = nullptr;
    }
    delete option;
}

uint32_t CJMP_ArkUI_AnimateOption_GetDuration(CJMP_ArkUI_AnimateOption* option)
{
    CHECK_NULL_RETURN(option, 0);
    return option->duration;
}

float CJMP_ArkUI_AnimateOption_GetTempo(CJMP_ArkUI_AnimateOption* option)
{
    CHECK_NULL_RETURN(option, 0.0f);
    return option->tempo;
}

CJMP_ArkUI_AnimationCurve CJMP_ArkUI_AnimateOption_GetCurve(CJMP_ArkUI_AnimateOption* option)
{
    CHECK_NULL_RETURN(option, static_cast<CJMP_ArkUI_AnimationCurve>(-1));
    return option->curve;
}

int32_t CJMP_ArkUI_AnimateOption_GetDelay(CJMP_ArkUI_AnimateOption* option)
{
    CHECK_NULL_RETURN(option, 0);
    return option->delay;
}

int32_t CJMP_ArkUI_AnimateOption_GetIterations(CJMP_ArkUI_AnimateOption* option)
{
    CHECK_NULL_RETURN(option, 0);
    return option->iterations;
}

CJMP_ArkUI_AnimationPlayMode CJMP_ArkUI_AnimateOption_GetPlayMode(CJMP_ArkUI_AnimateOption* option)
{
    CHECK_NULL_RETURN(option, static_cast<CJMP_ArkUI_AnimationPlayMode>(-1));
    return option->playMode;
}

CJMP_ArkUI_ExpectedFrameRateRange* CJMP_ArkUI_AnimateOption_GetExpectedFrameRateRange(CJMP_ArkUI_AnimateOption* option)
{
    CHECK_NULL_RETURN(option, nullptr);
    return option->expectedFrameRateRange;
}

void CJMP_ArkUI_AnimateOption_SetDuration(CJMP_ArkUI_AnimateOption* option, int32_t value)
{
    CHECK_NULL_VOID(option);
    // 设置小于0的值时按0处理
    if (value < 0) {
        value = 0;
    }
    option->duration = static_cast<uint32_t>(value);
}

void CJMP_ArkUI_AnimateOption_SetTempo(CJMP_ArkUI_AnimateOption* option, float value)
{
    CHECK_NULL_VOID(option);
    // 小于0的值时按值为1处理
    if (value < 0) {
        value = 1;
    }
    option->tempo = value;
}

void CJMP_ArkUI_AnimateOption_SetCurve(CJMP_ArkUI_AnimateOption* option, CJMP_ArkUI_AnimationCurve value)
{
    CHECK_NULL_VOID(option);
    if (value >= CJMP_ARKUI_CURVE_LINEAR && value <= CJMP_ARKUI_CURVE_FRICTION) {
        option->curve = value;
    }
}

void CJMP_ArkUI_AnimateOption_SetDelay(CJMP_ArkUI_AnimateOption* option, int32_t value)
{
    CHECK_NULL_VOID(option);
    option->delay = value;
}

void CJMP_ArkUI_AnimateOption_SetIterations(CJMP_ArkUI_AnimateOption* option, int32_t value)
{
    CHECK_NULL_VOID(option);
    //取值范围：[-1, +∞)
    if (value < -1) {
        return;
    }
    option->iterations = value;
}

void CJMP_ArkUI_AnimateOption_SetPlayMode(CJMP_ArkUI_AnimateOption* option, CJMP_ArkUI_AnimationPlayMode value)
{
    CHECK_NULL_VOID(option);
    if (value >= CJMP_ARKUI_ANIMATION_PLAY_MODE_NORMAL && value <= CJMP_ARKUI_ANIMATION_PLAY_MODE_ALTERNATE_REVERSE) {
        option->playMode = value;
    }
}

void CJMP_ArkUI_AnimateOption_SetExpectedFrameRateRange(CJMP_ArkUI_AnimateOption* option, CJMP_ArkUI_ExpectedFrameRateRange* value)
{
    CHECK_NULL_VOID(option);
    CHECK_NULL_VOID(value);
    option->expectedFrameRateRange = new CJMP_ArkUI_ExpectedFrameRateRange { value->min, value->max, value->expected };
}

void CJMP_ArkUI_AnimateOption_SetICurve(CJMP_ArkUI_AnimateOption* option, CJMP_ArkUI_CurveHandle value)
{
    CHECK_NULL_VOID(option);
    CHECK_NULL_VOID(value);
    option->iCurve = value;
}

CJMP_ArkUI_CurveHandle CJMP_ArkUI_AnimateOption_GetICurve(CJMP_ArkUI_AnimateOption* option)
{
    CHECK_NULL_RETURN(option, nullptr);
    return option->iCurve;
}

CJMP_ArkUI_KeyframeAnimateOption* CJMP_ArkUI_KeyframeAnimateOption_Create(int32_t size)
{
    if (size < 0) {
        return nullptr;
    }

    CJMP_ArkUI_KeyframeAnimateOption* animateOption = new CJMP_ArkUI_KeyframeAnimateOption;
    animateOption->keyframes.resize(size);
    animateOption->delay = 0;
    animateOption->iterations = 1;
    animateOption->onFinish = nullptr;
    animateOption->userData = nullptr;

    for (int32_t i = 0; i < size; ++i) {
        // duration default 1000
        animateOption->keyframes[i].duration = 1000;
        animateOption->keyframes[i].curve = nullptr;
        animateOption->keyframes[i].event = nullptr;
        animateOption->keyframes[i].userData = nullptr;
    }
    return animateOption;
}

void CJMP_ArkUI_KeyframeAnimateOption_Dispose(CJMP_ArkUI_KeyframeAnimateOption* option)
{
    CHECK_NULL_VOID(option);
    delete option;
}

int32_t CJMP_ArkUI_KeyframeAnimateOption_SetDelay(CJMP_ArkUI_KeyframeAnimateOption* option, int32_t value)
{
    CHECK_NULL_RETURN(option, OHOS::Ace::ERROR_CODE_PARAM_INVALID);
    option->delay = value;
    return OHOS::Ace::ERROR_CODE_NO_ERROR;
}

int32_t CJMP_ArkUI_KeyframeAnimateOption_SetIterations(CJMP_ArkUI_KeyframeAnimateOption* option, int32_t value)
{
    CHECK_NULL_RETURN(option, OHOS::Ace::ERROR_CODE_PARAM_INVALID);
    //取值范围：[-1, +∞)
    if (value < -1) {
        return OHOS::Ace::ERROR_CODE_PARAM_INVALID;
    }
    option->iterations = value;
    return OHOS::Ace::ERROR_CODE_NO_ERROR;
}

int32_t CJMP_ArkUI_KeyframeAnimateOption_RegisterOnFinishCallback(
    CJMP_ArkUI_KeyframeAnimateOption* option, void* userData, void (*onFinish)(void* userData))
{
    CHECK_NULL_RETURN(option, OHOS::Ace::ERROR_CODE_PARAM_INVALID);
    option->onFinish = onFinish;
    option->userData = userData;
    return OHOS::Ace::ERROR_CODE_NO_ERROR;
}

int32_t CJMP_ArkUI_KeyframeAnimateOption_SetDuration(CJMP_ArkUI_KeyframeAnimateOption* option, int32_t value, int32_t index)
{
    if (option == nullptr || index < 0 || index >= static_cast<int32_t>(option->keyframes.size())) {
        return OHOS::Ace::ERROR_CODE_PARAM_INVALID;
    }
    if (value < 0) {
        value = 0;
    }
    option->keyframes[index].duration = value;
    return OHOS::Ace::ERROR_CODE_NO_ERROR;
}

int32_t CJMP_ArkUI_KeyframeAnimateOption_SetCurve(
    CJMP_ArkUI_KeyframeAnimateOption* option, CJMP_ArkUI_CurveHandle value, int32_t index)
{
    if (option == nullptr || index < 0 || index >= static_cast<int32_t>(option->keyframes.size())) {
        return OHOS::Ace::ERROR_CODE_PARAM_INVALID;
    }
    if (!value || !value->curve) {
        option->keyframes[index].curve = nullptr;
        return OHOS::Ace::ERROR_CODE_PARAM_INVALID;
    }
    if (value->type == CJMP_ARKUI_CURVE_TYPE_SPRING_MOTION || value->type == CJMP_ARKUI_CURVE_TYPE_RESPONSIVE_SPRING_MOTION ||
        value->type == CJMP_ARKUI_CURVE_TYPE_INTERPOLATING_SPRING) {
        return OHOS::Ace::ERROR_CODE_PARAM_INVALID;
    }
    option->keyframes[index].curve = value;
    return OHOS::Ace::ERROR_CODE_NO_ERROR;
}

int32_t CJMP_ArkUI_KeyframeAnimateOption_RegisterOnEventCallback(
    CJMP_ArkUI_KeyframeAnimateOption* option, void* userData, void (*event)(void* userData), int32_t index)
{
    if (option == nullptr || index < 0 || index >= static_cast<int32_t>(option->keyframes.size())) {
        return OHOS::Ace::ERROR_CODE_PARAM_INVALID;
    }
    option->keyframes[index].event = event;
    option->keyframes[index].userData = userData;
    return OHOS::Ace::ERROR_CODE_NO_ERROR;
}

int32_t CJMP_ArkUI_KeyframeAnimateOption_GetDelay(CJMP_ArkUI_KeyframeAnimateOption* option)
{
    CHECK_NULL_RETURN(option, 0);
    return option->delay;
}

int32_t CJMP_ArkUI_KeyframeAnimateOption_GetIterations(CJMP_ArkUI_KeyframeAnimateOption* option)
{
    CHECK_NULL_RETURN(option, 1);
    return option->iterations;
}

int32_t CJMP_ArkUI_KeyframeAnimateOption_GetDuration(CJMP_ArkUI_KeyframeAnimateOption* option, int32_t index)
{
    if (option == nullptr || index < 0 || index >= static_cast<int32_t>(option->keyframes.size())) {
        return 0;
    }
    return option->keyframes[index].duration;
}

CJMP_ArkUI_CurveHandle CJMP_ArkUI_KeyframeAnimateOption_GetCurve(CJMP_ArkUI_KeyframeAnimateOption* option, int32_t index)
{
    if (option == nullptr || index < 0 || index >= static_cast<int32_t>(option->keyframes.size())) {
        return nullptr;
    }
    return option->keyframes[index].curve;
}

CJMP_ArkUI_AnimatorOption* CJMP_ArkUI_AnimatorOption_Create(int32_t keyframeSize)
{
    if (keyframeSize < 0) {
        return nullptr;
    }

    CJMP_ArkUI_AnimatorOption* option = new CJMP_ArkUI_AnimatorOption;
    option->keyframes.resize(keyframeSize);
    for (int32_t i = 0; i < keyframeSize; i++) {
        option->keyframes[i].curve = nullptr;
    }
    option->duration = 0;
    option->delay = 0;
    option->iterations = 1;
    option->fill = CJMP_ARKUI_ANIMATION_FILL_MODE_FORWARDS;
    option->direction = CJMP_ARKUI_ANIMATION_DIRECTION_NORMAL;
    option->begin = 0.0f;
    option->end = 1.0f;
    option->easing = nullptr;
    option->onFrame = nullptr;
    option->frameUserData = nullptr;
    option->onFinish = nullptr;
    option->finishUserData = nullptr;
    option->onCancel = nullptr;
    option->cancelUserData = nullptr;
    option->onRepeat = nullptr;
    option->repeatUserData = nullptr;
    option->expectedFrameRateRange = nullptr;
    return option;
}

void CJMP_ArkUI_AnimatorOption_Dispose(CJMP_ArkUI_AnimatorOption* option)
{
    CHECK_NULL_VOID(option);
    if (option->expectedFrameRateRange) {
        delete option->expectedFrameRateRange;
        option->expectedFrameRateRange = nullptr;
    }
    delete option;
}

int32_t CJMP_ArkUI_AnimatorOption_SetDuration(CJMP_ArkUI_AnimatorOption* option, int32_t value)
{
    CHECK_NULL_RETURN(option, OHOS::Ace::ERROR_CODE_PARAM_INVALID);
    if (value < 0) {
        return OHOS::Ace::ERROR_CODE_PARAM_INVALID;
    }
    option->duration = value;
    return OHOS::Ace::ERROR_CODE_NO_ERROR;
}

int32_t CJMP_ArkUI_AnimatorOption_SetDelay(CJMP_ArkUI_AnimatorOption* option, int32_t value)
{
    CHECK_NULL_RETURN(option, OHOS::Ace::ERROR_CODE_PARAM_INVALID);
    option->delay = value;
    return OHOS::Ace::ERROR_CODE_NO_ERROR;
}

int32_t CJMP_ArkUI_AnimatorOption_SetIterations(CJMP_ArkUI_AnimatorOption* option, int32_t value)
{
    CHECK_NULL_RETURN(option, OHOS::Ace::ERROR_CODE_PARAM_INVALID);
    if (value < -1) {
        value = 1;
    }
    option->iterations = value;
    return OHOS::Ace::ERROR_CODE_NO_ERROR;
}

int32_t CJMP_ArkUI_AnimatorOption_SetFill(CJMP_ArkUI_AnimatorOption* option, CJMP_ArkUI_AnimationFillMode value)
{
    CHECK_NULL_RETURN(option, OHOS::Ace::ERROR_CODE_PARAM_INVALID);
    if (value > CJMP_ARKUI_ANIMATION_FILL_MODE_BOTH || value < CJMP_ARKUI_ANIMATION_FILL_MODE_NONE) {
        return OHOS::Ace::ERROR_CODE_PARAM_INVALID;
    }
    option->fill = value;
    return OHOS::Ace::ERROR_CODE_NO_ERROR;
}

int32_t CJMP_ArkUI_AnimatorOption_SetDirection(CJMP_ArkUI_AnimatorOption* option, CJMP_ArkUI_AnimationDirection value)
{
    CHECK_NULL_RETURN(option, OHOS::Ace::ERROR_CODE_PARAM_INVALID);
    if (value > CJMP_ARKUI_ANIMATION_DIRECTION_ALTERNATE_REVERSE || value < CJMP_ARKUI_ANIMATION_DIRECTION_NORMAL) {
        return OHOS::Ace::ERROR_CODE_PARAM_INVALID;
    }
    option->direction = value;
    return OHOS::Ace::ERROR_CODE_NO_ERROR;
}

int32_t CJMP_ArkUI_AnimatorOption_SetCurve(CJMP_ArkUI_AnimatorOption* option, CJMP_ArkUI_CurveHandle value)
{
    CHECK_NULL_RETURN(option, OHOS::Ace::ERROR_CODE_PARAM_INVALID);
    if (value) {
        if (value->type == CJMP_ARKUI_CURVE_TYPE_SPRING || value->type == CJMP_ARKUI_CURVE_TYPE_SPRING_MOTION ||
            value->type == CJMP_ARKUI_CURVE_TYPE_RESPONSIVE_SPRING_MOTION ||
            value->type == CJMP_ARKUI_CURVE_TYPE_INTERPOLATING_SPRING || value->type == CJMP_ARKUI_CURVE_TYPE_CUSTOM) {
            option->easing = nullptr;
            return OHOS::Ace::ERROR_CODE_PARAM_INVALID;
        }
    }

    option->easing = value;
    return OHOS::Ace::ERROR_CODE_NO_ERROR;
}

int32_t CJMP_ArkUI_AnimatorOption_SetBegin(CJMP_ArkUI_AnimatorOption* option, float value)
{
    CHECK_NULL_RETURN(option, OHOS::Ace::ERROR_CODE_PARAM_INVALID);
    if (option->keyframes.size() > 0) {
        return OHOS::Ace::ERROR_CODE_PARAM_INVALID;
    }
    option->begin = value;
    return OHOS::Ace::ERROR_CODE_NO_ERROR;
}

int32_t CJMP_ArkUI_AnimatorOption_SetEnd(CJMP_ArkUI_AnimatorOption* option, float value)
{
    CHECK_NULL_RETURN(option, OHOS::Ace::ERROR_CODE_PARAM_INVALID);
    if (option->keyframes.size() > 0) {
        return OHOS::Ace::ERROR_CODE_PARAM_INVALID;
    }
    option->end = value;
    return OHOS::Ace::ERROR_CODE_NO_ERROR;
}

int32_t CJMP_ArkUI_AnimatorOption_SetExpectedFrameRateRange(
    CJMP_ArkUI_AnimatorOption* option, CJMP_ArkUI_ExpectedFrameRateRange* value)
{
    CHECK_NULL_RETURN(option, OHOS::Ace::ERROR_CODE_PARAM_INVALID);
    CHECK_NULL_RETURN(value, OHOS::Ace::ERROR_CODE_PARAM_INVALID);
    option->expectedFrameRateRange = new CJMP_ArkUI_ExpectedFrameRateRange { value->min, value->max, value->expected };
    return OHOS::Ace::ERROR_CODE_NO_ERROR;
}

int32_t CJMP_ArkUI_AnimatorOption_SetKeyframe(CJMP_ArkUI_AnimatorOption* option, float time, float value, int32_t index)
{
    CHECK_NULL_RETURN(option, OHOS::Ace::ERROR_CODE_PARAM_INVALID);
    if (time < 0 || time > 1) {
        return OHOS::Ace::ERROR_CODE_PARAM_INVALID;
    }
    if (index >= 0 && static_cast<size_t>(index) < option->keyframes.size()) {
        option->keyframes[index].keyTime = time;
        option->keyframes[index].keyValue = value;
        return OHOS::Ace::ERROR_CODE_NO_ERROR;
    }
    return OHOS::Ace::ERROR_CODE_PARAM_INVALID;
}

int32_t CJMP_ArkUI_AnimatorOption_SetKeyframeCurve(CJMP_ArkUI_AnimatorOption* option, CJMP_ArkUI_CurveHandle value, int32_t index)
{
    CHECK_NULL_RETURN(option, OHOS::Ace::ERROR_CODE_PARAM_INVALID);
    if (value) {
        if (value->type == CJMP_ARKUI_CURVE_TYPE_SPRING || value->type == CJMP_ARKUI_CURVE_TYPE_SPRING_MOTION ||
            value->type == CJMP_ARKUI_CURVE_TYPE_RESPONSIVE_SPRING_MOTION ||
            value->type == CJMP_ARKUI_CURVE_TYPE_INTERPOLATING_SPRING || value->type == CJMP_ARKUI_CURVE_TYPE_CUSTOM) {
            option->keyframes[index].curve = nullptr;
            return OHOS::Ace::ERROR_CODE_PARAM_INVALID;
        }
    }

    if (index >= 0 && static_cast<size_t>(index) < option->keyframes.size()) {
        option->keyframes[index].curve = value;
        return OHOS::Ace::ERROR_CODE_NO_ERROR;
    }
    return OHOS::Ace::ERROR_CODE_PARAM_INVALID;
}

int32_t CJMP_ArkUI_AnimatorOption_GetDuration(CJMP_ArkUI_AnimatorOption* option)
{
    if (option != nullptr) {
        return option->duration;
    }
    return -1;
}

int32_t CJMP_ArkUI_AnimatorOption_GetDelay(CJMP_ArkUI_AnimatorOption* option)
{
    if (option != nullptr) {
        return option->delay;
    }
    return -1;
}

int32_t CJMP_ArkUI_AnimatorOption_GetIterations(CJMP_ArkUI_AnimatorOption* option)
{
    if (option != nullptr) {
        return option->iterations;
    }
    return -1;
}

CJMP_ArkUI_AnimationFillMode CJMP_ArkUI_AnimatorOption_GetFill(CJMP_ArkUI_AnimatorOption* option)
{
    if (option != nullptr) {
        return option->fill;
    }
    return static_cast<CJMP_ArkUI_AnimationFillMode>(-1);
}

CJMP_ArkUI_AnimationDirection CJMP_ArkUI_AnimatorOption_GetDirection(CJMP_ArkUI_AnimatorOption* option)
{
    if (option != nullptr) {
        return option->direction;
    }
    return static_cast<CJMP_ArkUI_AnimationDirection>(-1);
}

CJMP_ArkUI_CurveHandle CJMP_ArkUI_AnimatorOption_GetCurve(CJMP_ArkUI_AnimatorOption* option)
{
    if (option != nullptr) {
        return option->easing;
    }
    return nullptr;
}

float CJMP_ArkUI_AnimatorOption_GetBegin(CJMP_ArkUI_AnimatorOption* option)
{
    if (option != nullptr) {
        return option->begin;
    }
    return 0.0f;
}

float CJMP_ArkUI_AnimatorOption_GetEnd(CJMP_ArkUI_AnimatorOption* option)
{
    if (option != nullptr) {
        return option->end;
    }
    return 1.0f;
}

CJMP_ArkUI_ExpectedFrameRateRange* CJMP_ArkUI_AnimatorOption_GetExpectedFrameRateRange(CJMP_ArkUI_AnimatorOption* option)
{
    if (option != nullptr) {
        return option->expectedFrameRateRange;
    }
    return nullptr;
}

float CJMP_ArkUI_AnimatorOption_GetKeyframeTime(CJMP_ArkUI_AnimatorOption* option, int32_t index)
{
    if (option != nullptr && index >= 0 && static_cast<size_t>(index) < option->keyframes.size()) {
        return option->keyframes[index].keyTime;
    }
    return -1.0f;
}

float CJMP_ArkUI_AnimatorOption_GetKeyframeValue(CJMP_ArkUI_AnimatorOption* option, int32_t index)
{
    if (option != nullptr && index >= 0 && static_cast<size_t>(index) < option->keyframes.size()) {
        return option->keyframes[index].keyValue;
    }
    return -1.0f;
}

CJMP_ArkUI_CurveHandle CJMP_ArkUI_AnimatorOption_GetKeyframeCurve(CJMP_ArkUI_AnimatorOption* option, int32_t index)
{
    if (option != nullptr && index >= 0 && static_cast<size_t>(index) < option->keyframes.size()) {
        return option->keyframes[index].curve;
    }
    return nullptr;
}

void* CJMP_ArkUI_AnimatorEvent_GetUserData(CJMP_ArkUI_AnimatorEvent* event)
{
    CHECK_NULL_RETURN(event, nullptr);
    return event->userData;
}

void* CJMP_ArkUI_AnimatorOnFrameEvent_GetUserData(CJMP_ArkUI_AnimatorOnFrameEvent* event)
{
    CHECK_NULL_RETURN(event, nullptr);
    return event->userData;
}

float CJMP_ArkUI_AnimatorOnFrameEvent_GetValue(CJMP_ArkUI_AnimatorOnFrameEvent* event)
{
    CHECK_NULL_RETURN(event, 0.0f);
    return event->progress;
}

int32_t CJMP_ArkUI_AnimatorOption_RegisterOnFrameCallback(
    CJMP_ArkUI_AnimatorOption* option, void* userData, void (*callback)(CJMP_ArkUI_AnimatorOnFrameEvent* event))
{
    auto* impl = OHOS::Ace::NodeModel::GetFullImpl();
    if (!impl || !option || !callback) {
        return OHOS::Ace::ERROR_CODE_PARAM_INVALID;
    }
    option->onFrame = callback;
    option->frameUserData = userData;
    return OHOS::Ace::ERROR_CODE_NO_ERROR;
}

int32_t CJMP_ArkUI_AnimatorOption_RegisterOnFinishCallback(
    CJMP_ArkUI_AnimatorOption* option, void* userData, void (*callback)(CJMP_ArkUI_AnimatorEvent* event))
{
    auto* impl = OHOS::Ace::NodeModel::GetFullImpl();
    if (!impl || !option || !callback) {
        return OHOS::Ace::ERROR_CODE_PARAM_INVALID;
    }

    option->onFinish = callback;
    option->finishUserData = userData;
    return OHOS::Ace::ERROR_CODE_NO_ERROR;
}

int32_t CJMP_ArkUI_AnimatorOption_RegisterOnCancelCallback(
    CJMP_ArkUI_AnimatorOption* option, void* userData, void (*callback)(CJMP_ArkUI_AnimatorEvent* event))
{
    auto* impl = OHOS::Ace::NodeModel::GetFullImpl();
    if (!impl || !option || !callback) {
        return OHOS::Ace::ERROR_CODE_PARAM_INVALID;
    }

    option->onCancel = callback;
    option->cancelUserData = userData;
    return OHOS::Ace::ERROR_CODE_NO_ERROR;
}

int32_t CJMP_ArkUI_AnimatorOption_RegisterOnRepeatCallback(
    CJMP_ArkUI_AnimatorOption* option, void* userData, void (*callback)(CJMP_ArkUI_AnimatorEvent* event))
{
    auto* impl = OHOS::Ace::NodeModel::GetFullImpl();
    if (!impl || !option || !callback) {
        return OHOS::Ace::ERROR_CODE_PARAM_INVALID;
    }

    option->onRepeat = callback;
    option->repeatUserData = userData;
    return OHOS::Ace::ERROR_CODE_NO_ERROR;
}

int32_t CJMP_ArkUI_Animator_ResetAnimatorOption(CJMP_ArkUI_AnimatorHandle animator, CJMP_ArkUI_AnimatorOption* option)
{
    return OHOS::Ace::AnimateModel::AnimatorReset(animator, option);
}

int32_t CJMP_ArkUI_Animator_Play(CJMP_ArkUI_AnimatorHandle animator)
{
    return OHOS::Ace::AnimateModel::AnimatorPlay(animator);
}

int32_t CJMP_ArkUI_Animator_Finish(CJMP_ArkUI_AnimatorHandle animator)
{
    return OHOS::Ace::AnimateModel::AnimatorFinish(animator);
}

int32_t CJMP_ArkUI_Animator_Pause(CJMP_ArkUI_AnimatorHandle animator)
{
    return OHOS::Ace::AnimateModel::AnimatorPause(animator);
}

int32_t CJMP_ArkUI_Animator_Cancel(CJMP_ArkUI_AnimatorHandle animator)
{
    return OHOS::Ace::AnimateModel::AnimatorCancel(animator);
}

int32_t CJMP_ArkUI_Animator_Reverse(CJMP_ArkUI_AnimatorHandle animator)
{
    return OHOS::Ace::AnimateModel::AnimatorReverse(animator);
}

CJMP_ArkUI_CurveHandle CJMP_ArkUI_Curve_CreateCurveByType(CJMP_ArkUI_AnimationCurve curve)
{
    return OHOS::Ace::AnimateModel::InitCurve(curve);
}

CJMP_ArkUI_CurveHandle CJMP_ArkUI_Curve_CreateStepsCurve(int32_t count, bool end)
{
    return OHOS::Ace::AnimateModel::StepsCurve(count, end);
}

CJMP_ArkUI_CurveHandle CJMP_ArkUI_Curve_CreateCubicBezierCurve(float x1, float y1, float x2, float y2)
{
    return OHOS::Ace::AnimateModel::CubicBezierCurve(x1, y1, x2, y2);
}

CJMP_ArkUI_CurveHandle CJMP_ArkUI_Curve_CreateSpringCurve(float velocity, float mass, float stiffness, float damping)
{
    return OHOS::Ace::AnimateModel::SpringCurve(velocity, mass, stiffness, damping);
}

CJMP_ArkUI_CurveHandle CJMP_ArkUI_Curve_CreateSpringMotion(float response, float dampingFraction, float overlapDuration)
{
    return OHOS::Ace::AnimateModel::SpringMotion(response, dampingFraction, overlapDuration);
}

CJMP_ArkUI_CurveHandle CJMP_ArkUI_Curve_CreateResponsiveSpringMotion(
    float response, float dampingFraction, float overlapDuration)
{
    return OHOS::Ace::AnimateModel::ResponsiveSpringMotion(response, dampingFraction, overlapDuration);
}

CJMP_ArkUI_CurveHandle CJMP_ArkUI_Curve_CreateInterpolatingSpring(float velocity, float mass, float stiffness, float damping)
{
    return OHOS::Ace::AnimateModel::InterpolatingSpring(velocity, mass, stiffness, damping);
}

CJMP_ArkUI_CurveHandle CJMP_ArkUI_Curve_CreateCustomCurve(void* userData, float (*interpolate)(float fraction, void* userdata))
{
    return OHOS::Ace::AnimateModel::CustomCurve(userData, interpolate);
}

void CJMP_ArkUI_Curve_DisposeCurve(CJMP_ArkUI_CurveHandle curveHandle)
{
    return OHOS::Ace::AnimateModel::DisposeCurve(curveHandle);
}

#ifdef __cplusplus
};
#endif
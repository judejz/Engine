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
#ifndef CJMP_ARKUI_NATIVE_ANIMATE_IMPL_H
#define CJMP_ARKUI_NATIVE_ANIMATE_IMPL_H

#include <cstdint>
#include <vector>

#include "native_animate.h"
#include "native_type.h"

#include "frameworks/core/interfaces/arkoala/arkoala_api.h"

#ifdef __cplusplus
extern "C" {
#endif

struct CJMP_ArkUI_AnimateOption {
    uint32_t duration;
    float tempo;
    CJMP_ArkUI_AnimationCurve curve;
    int32_t delay;
    int32_t iterations;
    CJMP_ArkUI_AnimationPlayMode playMode;
    CJMP_ArkUI_ExpectedFrameRateRange* expectedFrameRateRange;
    CJMP_ArkUI_CurveHandle iCurve;
};

typedef enum {
    CJMP_ARKUI_CURVE_TYPE_BASE = 0,
    CJMP_ARKUI_CURVE_TYPE_STEPS,
    CJMP_ARKUI_CURVE_TYPE_CUBIC_BEZIER,
    CJMP_ARKUI_CURVE_TYPE_SPRING,
    CJMP_ARKUI_CURVE_TYPE_SPRING_MOTION,
    CJMP_ARKUI_CURVE_TYPE_RESPONSIVE_SPRING_MOTION,
    CJMP_ARKUI_CURVE_TYPE_INTERPOLATING_SPRING,
    CJMP_ARKUI_CURVE_TYPE_CUSTOM,
} CJMP_ArkUI_CurveType;

struct CJMP_ArkUI_Curve {
    CJMP_ArkUI_CurveType type;
    CJMP_ArkUICurveHandle curve;
    CJMP_ArkUI_AnimationCurve baseCurveType;
};

struct CJMP_ArkUI_KeyframeState {
    int32_t duration;
    CJMP_ArkUI_CurveHandle curve;
    void (*event)(void* userData);
    void* userData;
};

struct CJMP_ArkUI_KeyframeAnimateOption {
    int32_t delay;
    int32_t iterations;
    void (*onFinish)(void* userData);
    void* userData;
    std::vector<CJMP_ArkUI_KeyframeState> keyframes;
};

struct CJMP_ArkUI_Keyframe {
    float keyTime;
    float keyValue;
    CJMP_ArkUI_CurveHandle curve;
};
struct CJMP_ArkUI_AnimatorOption {
    int32_t duration;
    int32_t delay;
    int32_t iterations;
    CJMP_ArkUI_AnimationFillMode fill;
    CJMP_ArkUI_AnimationDirection direction;
    float begin;
    float end;
    CJMP_ArkUI_CurveHandle easing;
    CJMP_ArkUI_ExpectedFrameRateRange* expectedFrameRateRange;
    std::vector<CJMP_ArkUI_Keyframe> keyframes;
    void (*onFrame)(CJMP_ArkUI_AnimatorOnFrameEvent* event);
    void* frameUserData;
    void (*onFinish)(CJMP_ArkUI_AnimatorEvent* event);
    void* finishUserData;
    void (*onCancel)(CJMP_ArkUI_AnimatorEvent* event);
    void* cancelUserData;
    void (*onRepeat)(CJMP_ArkUI_AnimatorEvent* event);
    void* repeatUserData;
};

struct CJMP_ArkUI_Animator {
    CJMP_ArkUIAnimatorHandle animator;
    CJMP_ArkUI_AnimatorOption* option;
    CJMP_ArkUIAnimatorOption* animatorOption;
};
#ifdef __cplusplus
};
#endif

namespace OHOS::Ace::AnimateModel {

CJMP_ArkUI_CurveHandle InitCurve(CJMP_ArkUI_AnimationCurve animationCurve);
CJMP_ArkUI_CurveHandle StepsCurve(int32_t count, bool end);
CJMP_ArkUI_CurveHandle CubicBezierCurve(float x1, float y1, float x2, float y2);
CJMP_ArkUI_CurveHandle SpringCurve(float velocity, float mass, float stiffness, float damping);
CJMP_ArkUI_CurveHandle SpringMotion(float response, float dampingFraction, float overlapDuration);
CJMP_ArkUI_CurveHandle ResponsiveSpringMotion(float response, float dampingFraction, float overlapDuration);
CJMP_ArkUI_CurveHandle InterpolatingSpring(float velocity, float mass, float stiffness, float damping);
CJMP_ArkUI_CurveHandle CustomCurve(void* userData, float (*interpolate)(float fraction, void* userdata));
void DisposeCurve(CJMP_ArkUI_CurveHandle curveHandle);

int32_t AnimateTo(CJMP_ArkUI_ContextHandle context, CJMP_ArkUI_AnimateOption* option, CJMP_ArkUI_ContextCallback* update,
    CJMP_ArkUI_AnimateCompleteCallback* complete);

int32_t KeyframeAnimateTo(CJMP_ArkUI_ContextHandle context, CJMP_ArkUI_KeyframeAnimateOption* option);

CJMP_ArkUI_AnimatorHandle CreateAnimator(CJMP_ArkUI_ContextHandle context, CJMP_ArkUI_AnimatorOption* option);
void DisposeAnimator(CJMP_ArkUI_AnimatorHandle animatorHandle);

int32_t AnimatorReset(CJMP_ArkUI_AnimatorHandle animatorHandle, CJMP_ArkUI_AnimatorOption* option);
int32_t AnimatorPlay(CJMP_ArkUI_AnimatorHandle animatorHandle);
int32_t AnimatorFinish(CJMP_ArkUI_AnimatorHandle animatorHandle);
int32_t AnimatorPause(CJMP_ArkUI_AnimatorHandle animatorHandle);
int32_t AnimatorCancel(CJMP_ArkUI_AnimatorHandle animatorHandle);
int32_t AnimatorReverse(CJMP_ArkUI_AnimatorHandle animatorHandle);
}; // namespace OHOS::Ace::AnimateModel
#endif
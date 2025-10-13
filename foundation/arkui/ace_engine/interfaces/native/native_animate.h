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

#ifndef CJMP_ARKUI_NATIVE_ANIMATE_H
#define CJMP_ARKUI_NATIVE_ANIMATE_H

#include <cstdint>

#include "native_type.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Defines the expected frame rate range of the animation.
 *
 * @since 12
 */
typedef struct {
    /** Expected minimum frame rate. */
    uint32_t min;
    /** Expected maximum frame rate. */
    uint32_t max;
    /** Expected optimal frame rate. */
    uint32_t expected;
} CJMP_ArkUI_ExpectedFrameRateRange;

/**
 * @brief Defines the callback type for when the animation playback is complete.
 *
 * @since 12
 */
typedef struct {
    /** Type of the <b>onFinish</b> callback. */
    CJMP_ArkUI_FinishCallbackType type;
    /** Callback invoked when the animation playback is complete. */
    void (*callback)(void* userData);
    /** Custom type. */
    void* userData;
} CJMP_ArkUI_AnimateCompleteCallback;

/**
 * @brief Defines the animation configuration.
 *
 * @since 12
 */
typedef struct CJMP_ArkUI_AnimateOption CJMP_ArkUI_AnimateOption;

typedef struct CJMP_ArkUI_Curve CJMP_ArkUI_Curve;
typedef struct CJMP_ArkUI_Curve* CJMP_ArkUI_CurveHandle;

typedef struct CJMP_ArkUI_KeyframeAnimateOption CJMP_ArkUI_KeyframeAnimateOption;
typedef struct CJMP_ArkUI_AnimatorOption CJMP_ArkUI_AnimatorOption;
typedef struct CJMP_ArkUI_Animator* CJMP_ArkUI_AnimatorHandle;

typedef struct CJMP_ArkUI_AnimatorEvent CJMP_ArkUI_AnimatorEvent;
typedef struct CJMP_ArkUI_AnimatorOnFrameEvent CJMP_ArkUI_AnimatorOnFrameEvent;

typedef struct CJMP_ArkUI_TransitionEffect CJMP_ArkUI_TransitionEffect;

/**
 * @brief Implements the native animation APIs provided by ArkUI.
 *
 * @version 1
 * @since 12
 */
typedef struct {
    /**
     * @brief Defines an explicit animation.
     *
     * @note Make sure the component attributes to be set in the event closure have been set before.
     *
     * @param context UIContext。
     * @param option Indicates the pointer to an animation configuration.
     * @param update Indicates the animation closure. The system automatically inserts a transition animation
     * for the state change caused by the closure.
     * @param complete Indicates the callback to be invoked when the animation playback is complete.
     * @return Returns <b>0</b> if the operation is successful; returns <b>401</b> if a parameter error occurs.
     */
    int32_t (*animateTo)(CJMP_ArkUI_ContextHandle context, CJMP_ArkUI_AnimateOption* option, CJMP_ArkUI_ContextCallback* update,
        CJMP_ArkUI_AnimateCompleteCallback* complete);

    int32_t (*keyframeAnimateTo)(CJMP_ArkUI_ContextHandle context, CJMP_ArkUI_KeyframeAnimateOption* option);
    CJMP_ArkUI_AnimatorHandle (*createAnimator)(CJMP_ArkUI_ContextHandle context, CJMP_ArkUI_AnimatorOption* option);
    void (*disposeAnimator)(CJMP_ArkUI_AnimatorHandle animator);
} CJMP_ArkUI_NativeAnimateAPI_1;

/**
 * @brief Creates an animation configuration.
 *
 * @return Returns the pointer to the created animation configuration.
 * @since 12
 */
CJMP_ArkUI_AnimateOption* CJMP_ArkUI_AnimateOption_Create(void);

/**
 * @brief Destroys an animation configuration.
 *
 * @since 12
 */
void CJMP_ArkUI_AnimateOption_Dispose(CJMP_ArkUI_AnimateOption* option);

/**
 * @brief Obtains the animation duration, in milliseconds.
 *
 * @param option Indicates the pointer to an animation configuration.
 * @return Returns the duration.
 * @since 12
 */
uint32_t CJMP_ArkUI_AnimateOption_GetDuration(CJMP_ArkUI_AnimateOption* option);

/**
 * @brief Obtains the animation playback speed.
 *
 * @param option Indicates the pointer to an animation configuration.
 * @return Returns the animation playback speed.
 * @since 12
 */
float CJMP_ArkUI_AnimateOption_GetTempo(CJMP_ArkUI_AnimateOption* option);

/**
 * @brief Obtains the animation curve.
 *
 * @param option Indicates the pointer to an animation configuration.
 * @return Returns the animated curve.
 * @since 12
 */
CJMP_ArkUI_AnimationCurve CJMP_ArkUI_AnimateOption_GetCurve(CJMP_ArkUI_AnimateOption* option);

/**
 * @brief Obtains the animation delay, in milliseconds.
 *
 * @param option Indicates the pointer to an animation configuration.
 * @return Returns the animation delay.
 * @since 12
 */
int32_t CJMP_ArkUI_AnimateOption_GetDelay(CJMP_ArkUI_AnimateOption* option);

/**
 * @brief Obtains the number of times that an animation is played.
 *
 * @param option Indicates the pointer to an animation configuration.
 * @return Returns the number of times that the animation is played.
 * @since 12
 */
int32_t CJMP_ArkUI_AnimateOption_GetIterations(CJMP_ArkUI_AnimateOption* option);

/**
 * @brief Obtains the animation playback mode.
 *
 * @param option Indicates the pointer to an animation configuration.
 * @return Returns the animation playback mode.
 * @since 12
 */
CJMP_ArkUI_AnimationPlayMode CJMP_ArkUI_AnimateOption_GetPlayMode(CJMP_ArkUI_AnimateOption* option);

/**
 * @brief Obtains the expected frame rate range of an animation.
 *
 * @param option Indicates the pointer to an animation configuration.
 * @return Returns the expected frame rate range.
 * @since 12
 */
CJMP_ArkUI_ExpectedFrameRateRange* CJMP_ArkUI_AnimateOption_GetExpectedFrameRateRange(CJMP_ArkUI_AnimateOption* option);

/**
 * @brief Sets the animation duration.
 *
 * @param option Indicates the pointer to an animation configuration.
 * @param value Indicates the duration, in milliseconds.
 * @since 12
 */
void CJMP_ArkUI_AnimateOption_SetDuration(CJMP_ArkUI_AnimateOption* option, int32_t value);

/**
 * @brief Sets the animation playback speed.
 *
 * @param option Indicates the pointer to an animation configuration.
 * @param value Indicates the animation playback speed.
 * @since 12
 */
void CJMP_ArkUI_AnimateOption_SetTempo(CJMP_ArkUI_AnimateOption* option, float value);

/**
 * @brief Sets the animation curve.
 *
 * @param option Indicates the pointer to an animation configuration.
 * @param value Indicates the animated curve.
 * @since 12
 */
void CJMP_ArkUI_AnimateOption_SetCurve(CJMP_ArkUI_AnimateOption* option, CJMP_ArkUI_AnimationCurve value);

/**
 * @brief Sets the animation delay.
 *
 * @param option Indicates the pointer to an animation configuration.
 * @param value Indicates the animation delay.
 * @since 12
 */
void CJMP_ArkUI_AnimateOption_SetDelay(CJMP_ArkUI_AnimateOption* option, int32_t value);

/**
 * @brief Sets the number of times that an animation is played.
 *
 * @param option Indicates the pointer to an animation configuration.
 * @param value Indicates the number of times that the animation is played.
 * @since 12
 */
void CJMP_ArkUI_AnimateOption_SetIterations(CJMP_ArkUI_AnimateOption* option, int32_t value);

/**
 * @brief Sets the animation playback mode.
 *
 * @param option Indicates the pointer to an animation configuration.
 * @param value Indicates the animation playback mode.
 * @since 12
 */
void CJMP_ArkUI_AnimateOption_SetPlayMode(CJMP_ArkUI_AnimateOption* option, CJMP_ArkUI_AnimationPlayMode value);

/**
 * @brief Sets the expected frame rate range of an animation.
 *
 * @param option Indicates the pointer to an animation configuration.
 * @param value Indicates the expected frame rate range.
 * @since 12
 */
void CJMP_ArkUI_AnimateOption_SetExpectedFrameRateRange(CJMP_ArkUI_AnimateOption* option, CJMP_ArkUI_ExpectedFrameRateRange* value);

void CJMP_ArkUI_AnimateOption_SetICurve(CJMP_ArkUI_AnimateOption* option, CJMP_ArkUI_CurveHandle value);
CJMP_ArkUI_CurveHandle CJMP_ArkUI_AnimateOption_GetICurve(CJMP_ArkUI_AnimateOption* option);

CJMP_ArkUI_KeyframeAnimateOption* CJMP_ArkUI_KeyframeAnimateOption_Create(int32_t size);
void CJMP_ArkUI_KeyframeAnimateOption_Dispose(CJMP_ArkUI_KeyframeAnimateOption* option);
int32_t CJMP_ArkUI_KeyframeAnimateOption_SetDelay(CJMP_ArkUI_KeyframeAnimateOption* option, int32_t value);
int32_t CJMP_ArkUI_KeyframeAnimateOption_SetIterations(CJMP_ArkUI_KeyframeAnimateOption* option, int32_t value);
int32_t CJMP_ArkUI_KeyframeAnimateOption_RegisterOnFinishCallback(
    CJMP_ArkUI_KeyframeAnimateOption* option, void* userData, void (*onFinish)(void* userData));
int32_t CJMP_ArkUI_KeyframeAnimateOption_SetDuration(CJMP_ArkUI_KeyframeAnimateOption* option, int32_t value, int32_t index);
int32_t CJMP_ArkUI_KeyframeAnimateOption_SetCurve(
    CJMP_ArkUI_KeyframeAnimateOption* option, CJMP_ArkUI_CurveHandle value, int32_t index);
int32_t CJMP_ArkUI_KeyframeAnimateOption_RegisterOnEventCallback(
    CJMP_ArkUI_KeyframeAnimateOption* option, void* userData, void (*event)(void* userData), int32_t index);
int32_t CJMP_ArkUI_KeyframeAnimateOption_GetDelay(CJMP_ArkUI_KeyframeAnimateOption* option);
int32_t CJMP_ArkUI_KeyframeAnimateOption_GetIterations(CJMP_ArkUI_KeyframeAnimateOption* option);
int32_t CJMP_ArkUI_KeyframeAnimateOption_GetDuration(CJMP_ArkUI_KeyframeAnimateOption* option, int32_t index);
CJMP_ArkUI_CurveHandle CJMP_ArkUI_KeyframeAnimateOption_GetCurve(CJMP_ArkUI_KeyframeAnimateOption* option, int32_t index);
CJMP_ArkUI_AnimatorOption* CJMP_ArkUI_AnimatorOption_Create(int32_t keyframeSize);
void CJMP_ArkUI_AnimatorOption_Dispose(CJMP_ArkUI_AnimatorOption* option);
int32_t CJMP_ArkUI_AnimatorOption_SetDuration(CJMP_ArkUI_AnimatorOption* option, int32_t value);
int32_t CJMP_ArkUI_AnimatorOption_SetDelay(CJMP_ArkUI_AnimatorOption* option, int32_t value);
int32_t CJMP_ArkUI_AnimatorOption_SetIterations(CJMP_ArkUI_AnimatorOption* option, int32_t value);
int32_t CJMP_ArkUI_AnimatorOption_SetFill(CJMP_ArkUI_AnimatorOption* option, CJMP_ArkUI_AnimationFillMode value);
int32_t CJMP_ArkUI_AnimatorOption_SetDirection(CJMP_ArkUI_AnimatorOption* option, CJMP_ArkUI_AnimationDirection value);
int32_t CJMP_ArkUI_AnimatorOption_SetCurve(CJMP_ArkUI_AnimatorOption* option, CJMP_ArkUI_CurveHandle value);
int32_t CJMP_ArkUI_AnimatorOption_SetBegin(CJMP_ArkUI_AnimatorOption* option, float value);
int32_t CJMP_ArkUI_AnimatorOption_SetEnd(CJMP_ArkUI_AnimatorOption* option, float value);
int32_t CJMP_ArkUI_AnimatorOption_SetExpectedFrameRateRange(
    CJMP_ArkUI_AnimatorOption* option, CJMP_ArkUI_ExpectedFrameRateRange* value);
int32_t CJMP_ArkUI_AnimatorOption_SetKeyframe(CJMP_ArkUI_AnimatorOption* option, float time, float value, int32_t index);
int32_t CJMP_ArkUI_AnimatorOption_SetKeyframeCurve(CJMP_ArkUI_AnimatorOption* option, CJMP_ArkUI_CurveHandle value, int32_t index);
int32_t CJMP_ArkUI_AnimatorOption_GetDuration(CJMP_ArkUI_AnimatorOption* option);
int32_t CJMP_ArkUI_AnimatorOption_GetDelay(CJMP_ArkUI_AnimatorOption* option);
int32_t CJMP_ArkUI_AnimatorOption_GetIterations(CJMP_ArkUI_AnimatorOption* option);
CJMP_ArkUI_AnimationFillMode CJMP_ArkUI_AnimatorOption_GetFill(CJMP_ArkUI_AnimatorOption* option);
CJMP_ArkUI_AnimationDirection CJMP_ArkUI_AnimatorOption_GetDirection(CJMP_ArkUI_AnimatorOption* option);
CJMP_ArkUI_CurveHandle CJMP_ArkUI_AnimatorOption_GetCurve(CJMP_ArkUI_AnimatorOption* option);
float CJMP_ArkUI_AnimatorOption_GetBegin(CJMP_ArkUI_AnimatorOption* option);
float CJMP_ArkUI_AnimatorOption_GetEnd(CJMP_ArkUI_AnimatorOption* option);
CJMP_ArkUI_ExpectedFrameRateRange* CJMP_ArkUI_AnimatorOption_GetExpectedFrameRateRange(CJMP_ArkUI_AnimatorOption* option);
float CJMP_ArkUI_AnimatorOption_GetKeyframeTime(CJMP_ArkUI_AnimatorOption* option, int32_t index);
float CJMP_ArkUI_AnimatorOption_GetKeyframeValue(CJMP_ArkUI_AnimatorOption* option, int32_t index);
CJMP_ArkUI_CurveHandle CJMP_ArkUI_AnimatorOption_GetKeyframeCurve(CJMP_ArkUI_AnimatorOption* option, int32_t index);
void* CJMP_ArkUI_AnimatorEvent_GetUserData(CJMP_ArkUI_AnimatorEvent* event);
void* CJMP_ArkUI_AnimatorOnFrameEvent_GetUserData(CJMP_ArkUI_AnimatorOnFrameEvent* event);
float CJMP_ArkUI_AnimatorOnFrameEvent_GetValue(CJMP_ArkUI_AnimatorOnFrameEvent* event);
int32_t CJMP_ArkUI_AnimatorOption_RegisterOnFrameCallback(
    CJMP_ArkUI_AnimatorOption* option, void* userData, void (*callback)(CJMP_ArkUI_AnimatorOnFrameEvent* event));
int32_t CJMP_ArkUI_AnimatorOption_RegisterOnFinishCallback(
    CJMP_ArkUI_AnimatorOption* option, void* userData, void (*callback)(CJMP_ArkUI_AnimatorEvent* event));
int32_t CJMP_ArkUI_AnimatorOption_RegisterOnCancelCallback(
    CJMP_ArkUI_AnimatorOption* option, void* userData, void (*callback)(CJMP_ArkUI_AnimatorEvent* event));
int32_t CJMP_ArkUI_AnimatorOption_RegisterOnRepeatCallback(
    CJMP_ArkUI_AnimatorOption* option, void* userData, void (*callback)(CJMP_ArkUI_AnimatorEvent* event));
int32_t CJMP_ArkUI_Animator_ResetAnimatorOption(CJMP_ArkUI_AnimatorHandle animator, CJMP_ArkUI_AnimatorOption* option);
int32_t CJMP_ArkUI_Animator_Play(CJMP_ArkUI_AnimatorHandle animator);
int32_t CJMP_ArkUI_Animator_Finish(CJMP_ArkUI_AnimatorHandle animator);
int32_t CJMP_ArkUI_Animator_Pause(CJMP_ArkUI_AnimatorHandle animator);
int32_t CJMP_ArkUI_Animator_Cancel(CJMP_ArkUI_AnimatorHandle animator);
int32_t CJMP_ArkUI_Animator_Reverse(CJMP_ArkUI_AnimatorHandle animator);
CJMP_ArkUI_CurveHandle CJMP_ArkUI_Curve_CreateCurveByType(CJMP_ArkUI_AnimationCurve curve);
CJMP_ArkUI_CurveHandle CJMP_ArkUI_Curve_CreateStepsCurve(int32_t count, bool end);
CJMP_ArkUI_CurveHandle CJMP_ArkUI_Curve_CreateCubicBezierCurve(float x1, float y1, float x2, float y2);
CJMP_ArkUI_CurveHandle CJMP_ArkUI_Curve_CreateSpringCurve(float velocity, float mass, float stiffness, float damping);
CJMP_ArkUI_CurveHandle CJMP_ArkUI_Curve_CreateSpringMotion(float response, float dampingFraction, float overlapDuration);
CJMP_ArkUI_CurveHandle CJMP_ArkUI_Curve_CreateResponsiveSpringMotion(
    float response, float dampingFraction, float overlapDuration);
CJMP_ArkUI_CurveHandle CJMP_ArkUI_Curve_CreateInterpolatingSpring(float velocity, float mass, float stiffness, float damping);
CJMP_ArkUI_CurveHandle CJMP_ArkUI_Curve_CreateCustomCurve(
    void* userData, float (*interpolate)(float fraction, void* userdata));
void CJMP_ArkUI_Curve_DisposeCurve(CJMP_ArkUI_CurveHandle curveHandle);

CJMP_ArkUI_TransitionEffect* CJMP_ArkUI_CreateOpacityTransitionEffect(float opacity);
CJMP_ArkUI_TransitionEffect* CJMP_ArkUI_CreateTranslationTransitionEffect(CJMP_ArkUI_TranslationOptions* translate);
CJMP_ArkUI_TransitionEffect* CJMP_ArkUI_CreateScaleTransitionEffect(CJMP_ArkUI_ScaleOptions* scale);
CJMP_ArkUI_TransitionEffect* CJMP_ArkUI_CreateRotationTransitionEffect(CJMP_ArkUI_RotationOptions* rotate);
CJMP_ArkUI_TransitionEffect* CJMP_ArkUI_CreateMovementTransitionEffect(CJMP_ArkUI_TransitionEdge move);
CJMP_ArkUI_TransitionEffect* CJMP_ArkUI_CreateAsymmetricTransitionEffect(
    CJMP_ArkUI_TransitionEffect* appear, CJMP_ArkUI_TransitionEffect* disappear);
void CJMP_ArkUI_TransitionEffect_Dispose(CJMP_ArkUI_TransitionEffect* effect);
int32_t CJMP_ArkUI_TransitionEffect_Combine(CJMP_ArkUI_TransitionEffect* effect, CJMP_ArkUI_TransitionEffect* combine);
int32_t CJMP_ArkUI_TransitionEffect_SetAnimation(CJMP_ArkUI_TransitionEffect* effect, CJMP_ArkUI_AnimateOption* animation);
#ifdef __cplusplus
};
#endif

#endif // CJMP_ARKUI_NATIVE_ANIMATE_H
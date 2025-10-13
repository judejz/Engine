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

#ifndef FOUNDATION_ACE_FRAMEWORKS_CORE_INTERFACES_NODE_ANIMATE_H
#define FOUNDATION_ACE_FRAMEWORKS_CORE_INTERFACES_NODE_ANIMATE_H

#include "core/interfaces/arkoala/arkoala_api.h"
#include "core/interfaces/native/node/node_utils.h"

namespace OHOS::Ace::NG::ViewAnimate {

void AnimateToInner(AnimationOption& option, const std::function<void()>& animateToFunc,
    const std::function<void()>& onFinishFunc, bool immediately);

void AnimateTo(ArkUIContext* context, ArkUIAnimateOption option, void (*event)(void* userData), void* user);

void KeyframeAnimateTo(ArkUIContext* context, ArkUIKeyframeAnimateOption* animateOption);
CJMP_ArkUIAnimatorHandle CreateAnimator(ArkUIContext* context, CJMP_ArkUIAnimatorOption* option);
void DisposeAnimator(CJMP_ArkUIAnimatorHandle animatorHandle);

int32_t AnimatorReset(CJMP_ArkUIAnimatorHandle animatorHandle, CJMP_ArkUIAnimatorOption* option);
int32_t AnimatorPlay(CJMP_ArkUIAnimatorHandle animatorHandle);
int32_t AnimatorFinish(CJMP_ArkUIAnimatorHandle animatorHandle);
int32_t AnimatorPause(CJMP_ArkUIAnimatorHandle animatorHandle);
int32_t AnimatorCancel(CJMP_ArkUIAnimatorHandle animatorHandle);
int32_t AnimatorReverse(CJMP_ArkUIAnimatorHandle animatorHandle);

CJMP_ArkUICurveHandle CreateCurve(CJMP_ArkUI_Int32 curve);
CJMP_ArkUICurveHandle CreateStepsCurve(CJMP_ArkUI_Int32 count, ArkUI_Bool end);
CJMP_ArkUICurveHandle CreateCubicBezierCurve(ArkUI_Float32 x1, ArkUI_Float32 y1, ArkUI_Float32 x2, ArkUI_Float32 y2);
CJMP_ArkUICurveHandle CreateSpringCurve(
    ArkUI_Float32 velocity, ArkUI_Float32 mass, ArkUI_Float32 stiffness, ArkUI_Float32 damping);
CJMP_ArkUICurveHandle CreateSpringMotion(
    ArkUI_Float32 response, ArkUI_Float32 dampingFraction, ArkUI_Float32 overlapDuration);
CJMP_ArkUICurveHandle CreateResponsiveSpringMotion(
    ArkUI_Float32 response, ArkUI_Float32 dampingFraction, ArkUI_Float32 overlapDuration);
CJMP_ArkUICurveHandle CreateInterpolatingSpring(
    ArkUI_Float32 velocity, ArkUI_Float32 mass, ArkUI_Float32 stiffness, ArkUI_Float32 damping);
CJMP_ArkUICurveHandle CreateCustomCurve(
    ArkUI_Float32 (*interpolate)(ArkUI_Float32 fraction, void* userData), void* userData);
void DisposeCurve(CJMP_ArkUICurveHandle curve);
} // namespace OHOS::Ace::NG::ViewAnimate

#endif // FOUNDATION_ACE_FRAMEWORKS_CORE_INTERFACES_NODE_ANIMATE_H

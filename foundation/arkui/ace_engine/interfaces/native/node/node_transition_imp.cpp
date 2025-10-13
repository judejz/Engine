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

#include <algorithm>
#include <cstddef>

#include "native_type.h"
#include "node/node_transition.h"

#include "base/utils/utils.h"

#ifdef __cplusplus
extern "C" {
#endif

CJMP_ArkUI_TransitionEffect* CJMP_ArkUI_CreateOpacityTransitionEffect(float opacity)
{
    CJMP_ArkUI_TransitionEffect* option = new CJMP_ArkUI_TransitionEffect { ARKUI_TRANSITION_EFFECT_OPACITY };
    option->translate = nullptr;
    option->scale = nullptr;
    option->rotate = nullptr;
    option->appear = nullptr;
    option->disappear = nullptr;
    option->combine = nullptr;
    option->animation = nullptr;
    option->opacity = std::clamp(opacity, 0.0f, 1.0f);
    return option;
}

CJMP_ArkUI_TransitionEffect* CJMP_ArkUI_CreateTranslationTransitionEffect(CJMP_ArkUI_TranslationOptions* translate)
{
    CHECK_NULL_RETURN(translate, nullptr);
    CJMP_ArkUI_TransitionEffect* option = new CJMP_ArkUI_TransitionEffect { ARKUI_TRANSITION_EFFECT_TRANSLATE };
    option->scale = nullptr;
    option->rotate = nullptr;
    option->appear = nullptr;
    option->disappear = nullptr;
    option->combine = nullptr;
    option->animation = nullptr;
    option->translate = translate;
    return option;
}

CJMP_ArkUI_TransitionEffect* CJMP_ArkUI_CreateScaleTransitionEffect(CJMP_ArkUI_ScaleOptions* scale)
{
    CHECK_NULL_RETURN(scale, nullptr);
    CJMP_ArkUI_TransitionEffect* option = new CJMP_ArkUI_TransitionEffect { ARKUI_TRANSITION_EFFECT_SCALE };
    option->translate = nullptr;
    option->rotate = nullptr;
    option->appear = nullptr;
    option->disappear = nullptr;
    option->combine = nullptr;
    option->animation = nullptr;
    option->scale = scale;
    return option;
}

CJMP_ArkUI_TransitionEffect* CJMP_ArkUI_CreateRotationTransitionEffect(CJMP_ArkUI_RotationOptions* rotate)
{
    CHECK_NULL_RETURN(rotate, nullptr);
    CJMP_ArkUI_TransitionEffect* option = new CJMP_ArkUI_TransitionEffect { ARKUI_TRANSITION_EFFECT_ROTATE };
    option->translate = nullptr;
    option->scale = nullptr;
    option->appear = nullptr;
    option->disappear = nullptr;
    option->combine = nullptr;
    option->animation = nullptr;
    option->rotate = rotate;
    return option;
}

CJMP_ArkUI_TransitionEffect* CJMP_ArkUI_CreateMovementTransitionEffect(CJMP_ArkUI_TransitionEdge move)
{
    if (move < CJMP_ARKUI_TRANSITION_EDGE_TOP || move > CJMP_ARKUI_TRANSITION_EDGE_END) {
        move = CJMP_ARKUI_TRANSITION_EDGE_START;
    }
    CJMP_ArkUI_TransitionEffect* option = new CJMP_ArkUI_TransitionEffect { ARKUI_TRANSITION_EFFECT_MOVE };
    option->translate = nullptr;
    option->scale = nullptr;
    option->rotate = nullptr;
    option->appear = nullptr;
    option->disappear = nullptr;
    option->combine = nullptr;
    option->animation = nullptr;
    option->move = move;
    return option;
}

CJMP_ArkUI_TransitionEffect* CJMP_ArkUI_CreateAsymmetricTransitionEffect(
    CJMP_ArkUI_TransitionEffect* appear, CJMP_ArkUI_TransitionEffect* disappear)
{
    if (!appear && !disappear) {
        return nullptr;
    }
    CJMP_ArkUI_TransitionEffect* option = new CJMP_ArkUI_TransitionEffect { ARKUI_TRANSITION_EFFECT_ASYMMETRIC };
    option->translate = nullptr;
    option->scale = nullptr;
    option->rotate = nullptr;
    option->combine = nullptr;
    option->animation = nullptr;
    option->appear = appear;
    option->disappear = disappear;
    return option;
}

void CJMP_ArkUI_TransitionEffect_Dispose(CJMP_ArkUI_TransitionEffect* option)
{
    CHECK_NULL_VOID(option);
    if (option->toEffectOption) {
        delete option->toEffectOption;
        option->toEffectOption = nullptr;
    }
    delete option;
}

int32_t CJMP_ArkUI_TransitionEffect_Combine(CJMP_ArkUI_TransitionEffect* option, CJMP_ArkUI_TransitionEffect* combine)
{
    CHECK_NULL_RETURN(option, CJMP_ARKUI_ERROR_CODE_PARAM_INVALID);
    auto* currentOption = option;
    while (currentOption->combine) {
        currentOption = currentOption->combine;
    }
    currentOption->combine = combine;
    return CJMP_ARKUI_ERROR_CODE_NO_ERROR;
}

int32_t CJMP_ArkUI_TransitionEffect_SetAnimation(CJMP_ArkUI_TransitionEffect* option, CJMP_ArkUI_AnimateOption* animation)
{
    CHECK_NULL_RETURN(option, CJMP_ARKUI_ERROR_CODE_PARAM_INVALID);
    option->animation = animation;
    return CJMP_ARKUI_ERROR_CODE_NO_ERROR;
}
#ifdef __cplusplus
};
#endif
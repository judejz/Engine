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
#ifndef CJMP_NODE_TRANSITION_H
#define CJMP_NODE_TRANSITION_H

#include "animate_impl.h"
#include "native_node.h"
#include "native_type.h"

#include "frameworks/core/interfaces/arkoala/arkoala_api.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    ARKUI_TRANSITION_EFFECT_OPACITY = 0,
    ARKUI_TRANSITION_EFFECT_TRANSLATE,
    ARKUI_TRANSITION_EFFECT_SCALE,
    ARKUI_TRANSITION_EFFECT_ROTATE,
    ARKUI_TRANSITION_EFFECT_MOVE,
    ARKUI_TRANSITION_EFFECT_ASYMMETRIC,
} CJMP_ArkUI_TransitionEffectType;

struct CJMP_ArkUI_TransitionEffect {
    CJMP_ArkUI_TransitionEffectType type;
    float opacity;
    CJMP_ArkUI_TranslationOptions* translate;
    CJMP_ArkUI_ScaleOptions* scale;
    CJMP_ArkUI_RotationOptions* rotate;
    CJMP_ArkUI_TransitionEdge move;
    CJMP_ArkUI_TransitionEffect* appear;
    CJMP_ArkUI_TransitionEffect* disappear;
    CJMP_ArkUI_TransitionEffect* combine;
    CJMP_ArkUI_AnimateOption* animation;
    CJMP_ArkUITransitionEffectOption* toEffectOption;
};

#ifdef __cplusplus
};
#endif

namespace OHOS::Ace::TransitionModel {
CJMP_ArkUITransitionEffectOption* ConvertToEffectOption(CJMP_ArkUI_TransitionEffect* effectOption);
}; // namespace OHOS::Ace::TransitionModel

#endif
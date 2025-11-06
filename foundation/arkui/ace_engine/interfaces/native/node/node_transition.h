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
#ifndef NODE_TRANSITION_H
#define NODE_TRANSITION_H

#include "animate_impl.h"
#include "native_node.h"
#include "native_type.h"

#include "frameworks/core/interfaces/arkoala/arkoala_api.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    KEELS_ARKUI_TRANSITION_EFFECT_OPACITY = 0,
    KEELS_ARKUI_TRANSITION_EFFECT_TRANSLATE,
    KEELS_ARKUI_TRANSITION_EFFECT_SCALE,
    KEELS_ARKUI_TRANSITION_EFFECT_ROTATE,
    KEELS_ARKUI_TRANSITION_EFFECT_MOVE,
    KEELS_ARKUI_TRANSITION_EFFECT_ASYMMETRIC,
} Keels_ArkUI_TransitionEffectType;

struct Keels_ArkUI_TransitionEffect {
    Keels_ArkUI_TransitionEffectType type;
    float opacity;
    Keels_ArkUI_TranslationOptions* translate;
    Keels_ArkUI_ScaleOptions* scale;
    Keels_ArkUI_RotationOptions* rotate;
    Keels_ArkUI_TransitionEdge move;
    Keels_ArkUI_TransitionEffect* appear;
    Keels_ArkUI_TransitionEffect* disappear;
    Keels_ArkUI_TransitionEffect* combine;
    Keels_ArkUI_AnimateOption* animation;
    ArkUITransitionEffectOption* toEffectOption;
};

#ifdef __cplusplus
};
#endif

namespace Keels::Ace::TransitionModel {
ArkUITransitionEffectOption* ConvertToEffectOption(Keels_ArkUI_TransitionEffect* effectOption);
}; // namespace Keels::Ace::TransitionModel

#endif
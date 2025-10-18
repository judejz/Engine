/*
 * Copyright (c) 2023 Huawei Device Co., Ltd.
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

#include "drawing_path_effect.h"

#include <mutex>
#include <unordered_map>

#include "drawing_canvas_utils.h"
#include "drawing_helper.h"

#include "effect/path_effect.h"

using namespace Keels;
using namespace Rosen;
using namespace Drawing;

Keels_Drawing_PathEffect* Keels_Drawing_CreateDashPathEffect(float* intervals, int count, float phase)
{
    if (intervals == nullptr || count <= 0) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_INVALID_PARAMETER;
        return nullptr;
    }
    NativeHandle<PathEffect>* pathEffectHandle = new NativeHandle<PathEffect>;
    pathEffectHandle->value = PathEffect::CreateDashPathEffect(intervals, count, phase);
    if (pathEffectHandle->value == nullptr) {
        delete pathEffectHandle;
        return nullptr;
    }
    return Helper::CastTo<NativeHandle<PathEffect>*, Keels_Drawing_PathEffect*>(pathEffectHandle);
}

void Keels_Drawing_PathEffectDestroy(Keels_Drawing_PathEffect* cPathEffect)
{
    if (!cPathEffect) {
        return;
    }
    delete Helper::CastTo<Keels_Drawing_PathEffect*, NativeHandle<PathEffect>*>(cPathEffect);
}

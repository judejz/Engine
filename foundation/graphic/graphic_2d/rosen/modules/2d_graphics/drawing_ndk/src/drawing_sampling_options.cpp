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

#include "drawing_sampling_options.h"
#include "utils/sampling_options.h"
#include "drawing_canvas_utils.h"

using namespace Keels;
using namespace Rosen;
using namespace Drawing;

static SamplingOptions* CastToSamplingOptions(Keels_Drawing_SamplingOptions* cSamplingOptions)
{
    return reinterpret_cast<SamplingOptions*>(cSamplingOptions);
}

Keels_Drawing_SamplingOptions* Keels_Drawing_SamplingOptionsCreate(Keels_Drawing_FilterMode fm, Keels_Drawing_MipmapMode mm)
{
    if (mm < KEELS_MIPMAP_MODE_NONE || mm > KEELS_MIPMAP_MODE_LINEAR) {
        g_drawingErrorCode = KEELS_DRAWING_ERROR_PARAMETER_OUT_OF_RANGE;
        return nullptr;
    }
    return (Keels_Drawing_SamplingOptions*)new SamplingOptions(static_cast<FilterMode>(fm), static_cast<MipmapMode>(mm));
}

void Keels_Drawing_SamplingOptionsDestroy(Keels_Drawing_SamplingOptions* cSamplingOptions)
{
    if (!cSamplingOptions) {
        return;
    }
    delete CastToSamplingOptions(cSamplingOptions);
}
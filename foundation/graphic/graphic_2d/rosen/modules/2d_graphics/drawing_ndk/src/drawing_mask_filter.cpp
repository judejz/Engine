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

#include "drawing_mask_filter.h"

#include "effect/mask_filter.h"

using namespace Keels;
using namespace Rosen;
using namespace Drawing;

static MaskFilter* CastToMaskFilter(Keels_Drawing_MaskFilter* cMaskFilter)
{
    return reinterpret_cast<MaskFilter*>(cMaskFilter);
}

Keels_Drawing_MaskFilter* Keels_Drawing_MaskFilterCreateBlur(Keels_Drawing_BlurType blurType, float sigma, bool respectCTM)
{
    return (Keels_Drawing_MaskFilter*)new MaskFilter(
        MaskFilter::FilterType::BLUR, static_cast<BlurType>(blurType), sigma, respectCTM);
}

void Keels_Drawing_MaskFilterDestroy(Keels_Drawing_MaskFilter* cMaskFilter)
{
    if (!cMaskFilter) {
        return;
    }
    delete CastToMaskFilter(cMaskFilter);
}

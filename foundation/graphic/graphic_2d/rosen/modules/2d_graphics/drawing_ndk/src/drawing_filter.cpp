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

#include "drawing_filter.h"

#include "drawing_canvas_utils.h"

#include "effect/filter.h"

using namespace OHOS;
using namespace Rosen;
using namespace Drawing;

static Filter* CastToFilter(CJMP_Drawing_Filter* cFilter)
{
    return reinterpret_cast<Filter*>(cFilter);
}

static ImageFilter* CastToImageFilter(CJMP_Drawing_ImageFilter* cImageFilter)
{
    return reinterpret_cast<ImageFilter*>(cImageFilter);
}

static MaskFilter* CastToMaskFilter(CJMP_Drawing_MaskFilter* cMaskFilter)
{
    return reinterpret_cast<MaskFilter*>(cMaskFilter);
}

static ColorFilter* CastToColorFilter(CJMP_Drawing_ColorFilter* cColorFilter)
{
    return reinterpret_cast<ColorFilter*>(cColorFilter);
}

CJMP_Drawing_Filter* CJMP_Drawing_FilterCreate()
{
    return (CJMP_Drawing_Filter*)new Filter();
}

void CJMP_Drawing_FilterSetImageFilter(CJMP_Drawing_Filter* cFliter, CJMP_Drawing_ImageFilter* cImageFilter)
{
    Filter* filter = CastToFilter(cFliter);
    if (filter == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    if (cImageFilter == nullptr) {
        filter->SetImageFilter(nullptr);
        return;
    }
    filter->SetImageFilter(std::shared_ptr<ImageFilter> { CastToImageFilter(cImageFilter), [](auto p) {} });
}

void CJMP_Drawing_FilterSetMaskFilter(CJMP_Drawing_Filter* cFliter, CJMP_Drawing_MaskFilter* cMaskFilter)
{
    Filter* filter = CastToFilter(cFliter);
    if (filter == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    if (cMaskFilter == nullptr) {
        filter->SetMaskFilter(nullptr);
        return;
    }
    filter->SetMaskFilter(std::shared_ptr<MaskFilter> { CastToMaskFilter(cMaskFilter), [](auto p) {} });
}

void CJMP_Drawing_FilterSetColorFilter(CJMP_Drawing_Filter* cFliter, CJMP_Drawing_ColorFilter* cColorFilter)
{
    Filter* filter = CastToFilter(cFliter);
    if (filter == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    if (cColorFilter == nullptr) {
        filter->SetColorFilter(nullptr);
        return;
    }
    filter->SetColorFilter(std::shared_ptr<ColorFilter> { CastToColorFilter(cColorFilter), [](auto p) {} });
}

void CJMP_Drawing_FilterGetColorFilter(CJMP_Drawing_Filter* cFliter, CJMP_Drawing_ColorFilter* cColorFilter)
{
    Filter* filter = CastToFilter(cFliter);
    if (filter == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    ColorFilter* colorFilter = CastToColorFilter(cColorFilter);
    if (colorFilter == nullptr) {
        g_drawingErrorCode = CJMP_DRAWING_ERROR_INVALID_PARAMETER;
        return;
    }
    std::shared_ptr<ColorFilter> colorFilterPtr = filter->GetColorFilter();
    if (colorFilterPtr == nullptr) {
        *colorFilter = ColorFilter(ColorFilter::FilterType::NO_TYPE);
        return;
    }
    *colorFilter = *(colorFilterPtr.get());
}

void CJMP_Drawing_FilterDestroy(CJMP_Drawing_Filter* cFilter)
{
    if (!cFilter) {
        return;
    }
    delete CastToFilter(cFilter);
}

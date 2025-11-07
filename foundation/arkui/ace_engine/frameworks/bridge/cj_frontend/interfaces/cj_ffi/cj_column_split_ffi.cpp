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

#include "bridge/cj_frontend/interfaces/cj_ffi/cj_column_split_ffi.h"

#include "bridge/cj_frontend/interfaces/cj_ffi/utils.h"
#include "bridge/common/utils/utils.h"
#include "core/components_ng/base/view_abstract_model.h"
#include "core/common/container.h"
#ifdef LINEAR_SPLIT_SUPPORTED
#include "core/components_ng/pattern/linear_split/linear_split_model.h"
#endif
#include "bridge/cj_frontend/cppview/shape_abstract.h"

using namespace Keels::Ace;
using namespace Keels::FFI;
using namespace Keels::Ace::Framework;

extern "C" {
void FfiOHOSAceFrameworkColumnSplitCreate()
{
    // clang-format off
    IF_LINEAR_SPLIT_SUPPORTED(
        LinearSplitModel::GetInstance()->Create(NG::SplitType::COLUMN_SPLIT);
    )
    // clang-format on
}

void FfiOHOSAceFrameworkColumnSplitResizeable(bool resizeable)
{
    // clang-format off
    IF_LINEAR_SPLIT_SUPPORTED(
        LinearSplitModel::GetInstance()->SetResizable(NG::SplitType::COLUMN_SPLIT, resizeable);
    )
    // clang-format on
}

void FfiOHOSAceFrameworkColumnSplitDivider(DividerParam params)
{
    // clang-format off
    IF_LINEAR_SPLIT_SUPPORTED(
        Dimension startMarginDime(params.startMargin, static_cast<DimensionUnit>(params.startMarginUnit));
        Dimension endMarginDime(params.endMargin, static_cast<DimensionUnit>(params.endMarginUnit));

        NG::ItemDivider divider;
        divider.startMargin = startMarginDime;
        divider.endMargin = endMarginDime;

        LinearSplitModel::GetInstance()->SetDivider(NG::SplitType::COLUMN_SPLIT, divider);
    )
    // clang-format on
}

void FfiOHOSAceFrameworkColumnSplitClip(bool isClip)
{
    // clang-format off
    IF_LINEAR_SPLIT_SUPPORTED(
        ViewAbstractModel::GetInstance()->SetClipEdge(isClip);
    )
    // clang-format on
}

void FfiOHOSAceFrameworkColumnSplitClipByShape(int64_t shapeId)
{
    // clang-format off
    IF_LINEAR_SPLIT_SUPPORTED(
        auto context = FFIData::GetData<NativeShapeAbstract>(shapeId);
        if (context != nullptr) {
            ViewAbstractModel::GetInstance()->SetClipShape(context->GetBasicShape());
        } else {
            LOGE("set clip error, Cannot get NativeShape by id: %{public}" PRId64, shapeId);
        }
    )
    // clang-format on
}
}

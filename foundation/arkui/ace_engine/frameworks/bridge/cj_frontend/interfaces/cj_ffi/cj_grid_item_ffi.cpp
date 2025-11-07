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

#include "bridge/cj_frontend/interfaces/cj_ffi/cj_grid_item_ffi.h"

#include "cj_lambda.h"

#include "base/utils/utils.h"
#include "bridge/cj_frontend/cppview/view_abstract.h"
#include "bridge/common/utils/utils.h"
#ifdef GRID_SUPPORTED
#include "core/components_ng/pattern/grid/grid_item_model.h"
#endif
#include "core/components_ng/pattern/scrollable/scrollable_properties.h"
#include "frameworks/core/components_ng/base/view_stack_processor.h"

using namespace Keels::Ace;
using namespace Keels::FFI;
using namespace Keels::Ace::Framework;

extern "C" {
void FfiOHOSAceFrameworkGridItemCreate()
{
    // clang-format off
    IF_GRID_SUPPORTED(
        NG::GridItemStyle style {};
        if (GridItemModel::GetInstance() == nullptr) {
            LOGE("GridItem Instance is null");
            return;
        }
        GridItemModel::GetInstance()->Create(style);
    )
    // clang-format on
}

void FfiOHOSAceFrameworkGridItemCreateWithOptions(int32_t value)
{
    // clang-format off
    IF_GRID_SUPPORTED(
        auto style = static_cast<NG::GridItemStyle>(value);
        if (GridItemModel::GetInstance() == nullptr) {
            LOGE("GridItem Instance is null");
            return;
        }
        GridItemModel::GetInstance()->Create(style);
    )
    // clang-format on
}

void FfiOHOSAceFrameworkGridItemSetColumnStart(int32_t columnStart)
{
    // clang-format off
    IF_GRID_SUPPORTED(
        if (GridItemModel::GetInstance() == nullptr) {
            LOGE("GridItem Instance is null");
            return;
        }
        GridItemModel::GetInstance()->SetColumnStart(columnStart);
    )
    // clang-format on
}

void FfiOHOSAceFrameworkGridItemSetColumnEnd(int32_t columnEnd)
{
    // clang-format off
    IF_GRID_SUPPORTED(
        if (GridItemModel::GetInstance() == nullptr) {
            LOGE("GridItem Instance is null");
            return;
        }
        GridItemModel::GetInstance()->SetColumnEnd(columnEnd);
    )
    // clang-format on
}

void FfiOHOSAceFrameworkGridItemSetRowStart(int32_t rowStart)
{
    // clang-format off
    IF_GRID_SUPPORTED(
        if (GridItemModel::GetInstance() == nullptr) {
            LOGE("GridItem Instance is null");
            return;
        }
        GridItemModel::GetInstance()->SetRowStart(rowStart);
    )
    // clang-format on
}

void FfiOHOSAceFrameworkGridItemSetRowEnd(int32_t rowEnd)
{
    // clang-format off
    IF_GRID_SUPPORTED(
        if (GridItemModel::GetInstance() == nullptr) {
            LOGE("GridItem Instance is null");
            return;
        }
        GridItemModel::GetInstance()->SetRowEnd(rowEnd);
    )
    // clang-format on
}

void FfiOHOSAceFrameworkGridItemForceRebuild(bool forceRebuild)
{
    // clang-format off
    IF_GRID_SUPPORTED(
        if (GridItemModel::GetInstance() == nullptr) {
            LOGE("GridItem Instance is null");
            return;
        }
        GridItemModel::GetInstance()->SetForceRebuild(forceRebuild);
    )
    // clang-format on
}

void FfiOHOSAceFrameworkGridItemSelectable(bool value)
{
    // clang-format off
    IF_GRID_SUPPORTED(
        if (GridItemModel::GetInstance() == nullptr) {
            LOGE("GridItem Instance is null");
            return;
        }
        GridItemModel::GetInstance()->SetSelectable(value);
    )
    // clang-format on
}

void FfiOHOSAceFrameworkGridItemSelected(bool value)
{
    // clang-format off
    IF_GRID_SUPPORTED(
        if (GridItemModel::GetInstance() == nullptr) {
            LOGE("GridItem Instance is null");
            return;
        }
        GridItemModel::GetInstance()->SetSelected(value);
    )
    // clang-format on
}

void FfiOHOSAceFrameworkGridItemOnSelect(void (*callback)(bool isSelected))
{
    // clang-format off
    IF_GRID_SUPPORTED(
        auto lambda = CJLambda::Create(callback);
        auto targetNode = AceType::WeakClaim(NG::ViewStackProcessor::GetInstance()->GetMainFrameNode());
        auto onSelectId = [node = targetNode, lambda](bool isSelected) {
            NG::PipelineContext::SetCallBackNode(node);
            lambda(isSelected);
        };
        if (GridItemModel::GetInstance() == nullptr) {
            LOGE("GridItem Instance is null");
            return;
        }
        GridItemModel::GetInstance()->SetOnSelect(std::move(onSelectId));
    )
    // clang-format on
}
}

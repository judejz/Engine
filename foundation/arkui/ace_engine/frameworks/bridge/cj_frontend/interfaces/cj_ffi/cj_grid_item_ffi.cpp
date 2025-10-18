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
#ifdef GRID_SUPPORTED
    NG::GridItemStyle style {};
    if (GridItemModel::GetInstance() == nullptr) {
        LOGE("GridItem Instance is null");
        return;
    }
    GridItemModel::GetInstance()->Create(style);
#endif
}

void FfiOHOSAceFrameworkGridItemCreateWithOptions(int32_t value)
{
#ifdef GRID_SUPPORTED
    auto style = static_cast<NG::GridItemStyle>(value);
    if (GridItemModel::GetInstance() == nullptr) {
        LOGE("GridItem Instance is null");
        return;
    }
    GridItemModel::GetInstance()->Create(style);
#endif
}

void FfiOHOSAceFrameworkGridItemSetColumnStart(int32_t columnStart)
{
#ifdef GRID_SUPPORTED
    if (GridItemModel::GetInstance() == nullptr) {
        LOGE("GridItem Instance is null");
        return;
    }
    GridItemModel::GetInstance()->SetColumnStart(columnStart);
#endif
}

void FfiOHOSAceFrameworkGridItemSetColumnEnd(int32_t columnEnd)
{
#ifdef GRID_SUPPORTED
    if (GridItemModel::GetInstance() == nullptr) {
        LOGE("GridItem Instance is null");
        return;
    }
    GridItemModel::GetInstance()->SetColumnEnd(columnEnd);
#endif
}

void FfiOHOSAceFrameworkGridItemSetRowStart(int32_t rowStart)
{
#ifdef GRID_SUPPORTED
    if (GridItemModel::GetInstance() == nullptr) {
        LOGE("GridItem Instance is null");
        return;
    }
    GridItemModel::GetInstance()->SetRowStart(rowStart);
#endif
}

void FfiOHOSAceFrameworkGridItemSetRowEnd(int32_t rowEnd)
{
#ifdef GRID_SUPPORTED
    if (GridItemModel::GetInstance() == nullptr) {
        LOGE("GridItem Instance is null");
        return;
    }
    GridItemModel::GetInstance()->SetRowEnd(rowEnd);
#endif
}

void FfiOHOSAceFrameworkGridItemForceRebuild(bool forceRebuild)
{
#ifdef GRID_SUPPORTED
    if (GridItemModel::GetInstance() == nullptr) {
        LOGE("GridItem Instance is null");
        return;
    }
    GridItemModel::GetInstance()->SetForceRebuild(forceRebuild);
#endif
}

void FfiOHOSAceFrameworkGridItemSelectable(bool value)
{
#ifdef GRID_SUPPORTED
    if (GridItemModel::GetInstance() == nullptr) {
        LOGE("GridItem Instance is null");
        return;
    }
    GridItemModel::GetInstance()->SetSelectable(value);
#endif
}

void FfiOHOSAceFrameworkGridItemSelected(bool value)
{
#ifdef GRID_SUPPORTED
    if (GridItemModel::GetInstance() == nullptr) {
        LOGE("GridItem Instance is null");
        return;
    }
    GridItemModel::GetInstance()->SetSelected(value);
#endif
}

void FfiOHOSAceFrameworkGridItemOnSelect(void (*callback)(bool isSelected))
{
#ifdef GRID_SUPPORTED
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
#endif
}
}

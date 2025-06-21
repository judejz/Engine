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

#ifdef GRID_SUPPORTED
#include "core/components_ng/pattern/grid/grid_item_model.h"
#endif

using namespace OHOS::Ace;

extern "C" {
void FfiOHOSAceFrameworkGridItemCreate()
{
#ifdef GRID_SUPPORTED
    NG::GridItemStyle style {};
    GridItemModel::GetInstance()->Create(style);
#endif
}

void FfiOHOSAceFrameworkGridItemSetColumnStart(int32_t columnStart)
{
#ifdef GRID_SUPPORTED
    GridItemModel::GetInstance()->SetColumnStart(columnStart);
#endif
}

void FfiOHOSAceFrameworkGridItemSetColumnEnd(int32_t columnEnd)
{
#ifdef GRID_SUPPORTED
    GridItemModel::GetInstance()->SetColumnEnd(columnEnd);
#endif
}

void FfiOHOSAceFrameworkGridItemSetRowStart(int32_t rowStart)
{
#ifdef GRID_SUPPORTED
    GridItemModel::GetInstance()->SetRowStart(rowStart);
#endif
}

void FfiOHOSAceFrameworkGridItemSetRowEnd(int32_t rowEnd)
{
#ifdef GRID_SUPPORTED
    GridItemModel::GetInstance()->SetRowEnd(rowEnd);
#endif
}

void FfiOHOSAceFrameworkGridItemForceRebuild(bool forceRebuild)
{
#ifdef GRID_SUPPORTED
    GridItemModel::GetInstance()->SetForceRebuild(forceRebuild);
#endif
}
}

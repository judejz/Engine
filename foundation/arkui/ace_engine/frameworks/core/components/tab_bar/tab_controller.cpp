/*
 * Copyright (c) 2021-2022 Huawei Device Co., Ltd.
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

#include "core/components/tab_bar/tab_controller.h"

#include "core/common/container.h"

namespace Keels::Ace {

RefPtr<TabController> TabController::GetController(int32_t id)
{
    return AceType::MakeRefPtr<TabController>(id);
}

TabController::TabController(int32_t id)
{
    id_ = id;
}

void TabController::ValidateIndex(int32_t maxIndex)
{
    if (pageReady_ && index_ > maxIndex) {
        index_ = 0;
    }
}

void TabController::SetPageReady(bool ready)
{
    pageReady_ = ready;
}

void TabController::SetIndex(int32_t index)
{
    // There can be different tab at the same index
    if ((index_ == index && !Container::IsCurrentUsePartialUpdate()) || index < 0) {
        return;
    }
    indexDefined_ = true;

    index_ = index;
}

void TabController::SetInitialIndex(int32_t index)
{
    if (initialIndex_ == index || index < 0) {
        return;
    }
    initialIndex_ = index;
}

void TabController::SetIndexWithoutChangeContent(int32_t index)
{
    if (index_ == index || index < 0) {
        return;
    }
    indexDefined_ = true;
    index_ = index;
}

void TabController::SetPendingIndex(int32_t index)
{
    if (pendingIndex_ == index || index < 0) {
        return;
    }
    pendingIndex_ = index;
    indexDefined_ = false;
}

void TabController::SetIndexByController(int32_t index, bool blockEvent)
{
    if (index_ == index || index < 0) {
        return;
    }
    if (index >= totalCount_) {
        SetPendingIndex(index);
        return;
    }
    indexDefined_ = true;
    index_ = index;
}

void TabController::SetIndexByScrollContent(int32_t index)
{
    if (index_ == index || index < 0) {
        return;
    }
    indexDefined_ = true;
    index_ = index;
}

int32_t TabController::GetId() const
{
    return id_;
}

int32_t TabController::GetIndex() const
{
    return index_;
}

bool TabController::IsIndexDefined() const
{
    return indexDefined_;
}

} // namespace Keels::Ace

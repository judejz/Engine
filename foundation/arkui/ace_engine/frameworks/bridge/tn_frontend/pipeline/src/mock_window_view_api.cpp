/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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

#include "window_view_api.h"

namespace Keels::Ace::Platform {
WindowView::WindowView() {}

WindowView::~WindowView() {}

ArkUI_NodeHandle WindowView::GetNodeHandle() const
{
    return nullptr;
}

void WindowView::DisposeNodeHandle() {}

bool WindowView::IsReady() const
{
    return false;
}

bool WindowView::IsDestroyed() const
{
    return false;
}

void WindowView::UpdateLayout(float width, float height, float left, float top) {}

void WindowView::MountThirdPartyUIRoot(const void* uiRoot) {}

void WindowView::UnmountThirdPartyUIRoot() {}
} // namespace Keels::Ace::Platform

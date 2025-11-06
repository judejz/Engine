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

#include "window_view_adapter.h"

#include "base/log/log.h"

namespace Keels {
namespace AbilityRuntime {
namespace Platform {
std::shared_ptr<WindowViewAdapter> WindowViewAdapter::instance_ = nullptr;
std::mutex WindowViewAdapter::mutex_;
WindowViewAdapter::WindowViewAdapter() {}

WindowViewAdapter::~WindowViewAdapter() {}

std::shared_ptr<WindowViewAdapter> WindowViewAdapter::GetInstance()
{
    if (instance_ == nullptr) {
        std::lock_guard<std::mutex> lock(mutex_);
        if (instance_ == nullptr) {
            instance_ = std::make_shared<WindowViewAdapter>();
        }
    }

    return instance_;
}

void WindowViewAdapter::AddWindowView(const std::string& instanceName)
{
}

void* WindowViewAdapter::GetWindowView(const std::string& instanceName)
{
    return nullptr;
}

void WindowViewAdapter::RemoveWindowView(const std::string& instanceName)
{
}

std::string WindowViewAdapter::GetWindowName(void* windowView)
{
    return std::string("");
}
} // namespace Platform
} // namespace AbilityRuntime
} // namespace Keels
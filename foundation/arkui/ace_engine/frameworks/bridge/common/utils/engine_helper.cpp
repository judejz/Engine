/*
 * Copyright (c) 2022-2023 Huawei Device Co., Ltd.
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

#include "bridge/common/utils/engine_helper.h"

#include <regex>

#include "base/log/ace_checker.h"
#include "base/log/log_wrapper.h"
#include "base/subwindow/subwindow_manager.h"
#include "base/utils/string_utils.h"
#include "base/utils/utils.h"
#include "core/common/container.h"
#include "core/common/container_scope.h"
#include "core/common/frontend.h"

namespace OHOS::Ace {

std::function<void(int32_t)> EngineHelper::removeUIContextFunc_;

ScopedDelegate::ScopedDelegate(const RefPtr<Framework::FrontendDelegate>& delegate, int32_t id)
    : delegate_(delegate), scope_(new ContainerScope(id))
{}

ScopedDelegate::~ScopedDelegate()
{
    delete scope_;
    scope_ = nullptr;
}

ScopedDelegate EngineHelper::GetCurrentDelegate()
{
    auto container = Container::GetActive();
    return GetDelegateByContainer(container);
}

ScopedDelegate EngineHelper::GetCurrentDelegateSafely()
{
    auto container = Container::CurrentSafely();
    return GetDelegateByContainer(container);
}

ScopedDelegate EngineHelper::GetDefaultDelegate()
{
    auto container = Container::GetDefault();
    return GetDelegateByContainer(container);
}

ScopedDelegate EngineHelper::GetDelegateByContainer(RefPtr<Container> container)
{
    if (!container) {
        return { nullptr, -1 };
    }
    return { nullptr, container->GetInstanceId() };
}

std::pair<int32_t, int32_t> EngineHelper::StringToPair(const std::string& match)
{
    std::vector<std::string> arr;
    std::pair<int32_t, int32_t> res;
    StringUtils::SplitStr(match, ":", arr);
    res.first = StringUtils::StringToInt(arr[0]);
    res.second = StringUtils::StringToInt(arr[1]);
    return res;
}

std::pair<int32_t, int32_t> EngineHelper::GetPositionOnJsCode()
{
    if (!AceChecker::IsPerformanceCheckEnabled()) {
        return { 0, 0 };
    }
    return { 0, 0 };
}

void EngineHelper::RegisterRemoveUIContextFunc(const std::function<void(int32_t)>& removeUIContextFunc)
{
    if (!removeUIContextFunc_) {
        removeUIContextFunc_ = removeUIContextFunc;
    }
}
} // namespace OHOS::Ace

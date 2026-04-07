/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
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

#include "app_debugger.h"

#ifdef __OHOS__
#include <dlfcn.h>
#endif
#include "dynamic_loader.h"
#include "hilog.h"

namespace Keels {
namespace AbilityRuntime {
namespace Platform {
AppDebugger::AppDebugger()
{
#ifdef __OHOS__
    Dl_namespace ns;
    dlns_get(DEBUGGER_NS_NAME, &ns);
    debuggerLibHandle_ = DynamicLoadLibrary(&ns, DEBUGGER_LIB, 1);
#else
    debuggerLibHandle_ = DynamicLoadLibrary(DEBUGGER_LIB, 1);
#endif
    if (!debuggerLibHandle_) {
        HILOG_ERROR("load library failed: %{public}s", DEBUGGER_LIB);
    } else {
        HILOG_INFO("load library success: %{public}s", DEBUGGER_LIB);
    }
}

AppDebugger::~AppDebugger()
{
    if (!debuggerLibHandle_) {
        return;
    }
    DestroyAppDebugger();
    DynamicFreeLibrary(debuggerLibHandle_);
    debuggerLibHandle_ = nullptr;
}

void AppDebugger::InitAppDebugger()
{
    if (!debuggerLibHandle_) {
        return;
    }
    auto *symbol = DynamicFindSymbol(debuggerLibHandle_, DEBUGGER_INIT_FUNC);
    if (!symbol) {
        HILOG_ERROR("load symbol failed: %{public}s", DEBUGGER_INIT_FUNC);
        return;
    }
    if (!reinterpret_cast<DebuggerInitFunc>(symbol)()) {
        HILOG_ERROR("init debugger server failed");
        return;
    }
    HILOG_INFO("init debugger server success");
}

void AppDebugger::DestroyAppDebugger()
{
    if (!debuggerLibHandle_) {
        return;
    }
    auto *symbol = DynamicFindSymbol(debuggerLibHandle_, DEBUGGER_DESTROY_FUNC);
    if (!symbol) {
        HILOG_ERROR("load symbol failed: %{public}s", DEBUGGER_DESTROY_FUNC);
        return;
    }
    reinterpret_cast<DebuggerDestroyFunc>(symbol)();
    HILOG_INFO("destroy debugger server success");
}
} // namespace Platform
} // namespace AbilityRuntime
} // namespace Keels

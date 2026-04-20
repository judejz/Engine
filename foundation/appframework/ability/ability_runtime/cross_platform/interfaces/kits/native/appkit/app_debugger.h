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

#ifndef FOUNDATION_ABILITY_RUNTIME_CROSS_PLATFORM_INTERFACES_KITS_NATIVE_APPKIT_APP_DEBUGGER_H
#define FOUNDATION_ABILITY_RUNTIME_CROSS_PLATFORM_INTERFACES_KITS_NATIVE_APPKIT_APP_DEBUGGER_H

namespace Keels {
namespace AbilityRuntime {
namespace Platform {
class AppDebugger {
public:
    static AppDebugger &GetInstance()
    {
        static AppDebugger instance;
        return instance;
    }

    void InitAppDebugger();
private:
    constexpr static const char *DEBUGGER_NS_NAME = "debugger";
#if defined(__WINDOWS__)
    constexpr static const char *DEBUGGER_LIB = "libdevtools_debugger.dll";
#elif defined(__IOS__)
    constexpr static const char *DEBUGGER_LIB = "@rpath/libdevtools_debugger.dylib";
#else
    constexpr static const char *DEBUGGER_LIB = "libdevtools_debugger.so";
#endif
    constexpr static const char *DEBUGGER_INIT_FUNC = "InitDebuggerServer";
    constexpr static const char *DEBUGGER_DESTROY_FUNC = "DestroyDebuggerServer";

    using DebuggerInitFunc = bool(*)();
    using DebuggerDestroyFunc = void(*)();

    void *debuggerLibHandle_ = nullptr;

    AppDebugger();
    ~AppDebugger();

    AppDebugger(const AppDebugger&) = delete;
    AppDebugger operator=(const AppDebugger&) = delete;

    void DestroyAppDebugger();
};
} // namespace Platform
} // namespace AbilityRuntime
} // namespace Keels
#endif // FOUNDATION_ABILITY_RUNTIME_CROSS_PLATFORM_INTERFACES_KITS_NATIVE_APPKIT_APP_DEBUGGER_H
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

#ifndef FOUNDATION_ABILITY_RUNTIME_CROSS_PLATFORM_INTERFACES_KITS_NATIVE_APPKIT_CJ_ABILITY_STAGE_OBJECT_H
#define FOUNDATION_ABILITY_RUNTIME_CROSS_PLATFORM_INTERFACES_KITS_NATIVE_APPKIT_CJ_ABILITY_STAGE_OBJECT_H

#include <memory>

#include "cj_utils_ffi.h"
#include "configuration.h"
#include "want.h"

#ifdef WINDOWS_PLATFORM
#define CJ_EXPORT __declspec(dllexport)
#else
#define CJ_EXPORT __attribute__((visibility("default")))
#endif

using AbilityStageHandle = void*;

extern "C" {
struct CJConfiguration {
    int32_t colorMode;
    int32_t direction;
    int32_t displayId;
    int32_t screenDensity;
    bool isValid;
    const char* language;
};

struct CJAbilityStageFuncs {
    int64_t (*LoadAbilityStage)(const char* moduleName);
    void (*ReleaseAbilityStage)(int64_t handle);
    void (*AbilityStageOnCreate)(int64_t handle);
    char* (*AbilityStageOnAcceptWant)(int64_t handle, Keels::AAFwk::Want* want);
    void (*AbilityStageOnConfigurationUpdated)(int64_t id, CJConfiguration configuration);
    void (*AbilityStageOnMemoryLevel)(int64_t id, int32_t level);
    void (*AbilityStageInit)(int64_t id, void* abilityStage);
    void (*AbilityStageOnConfigurationUpdated2)(
        int64_t id, Keels::AbilityRuntime::Platform::CConfiguration configuration);
    void (*AbilityStageOnDestroy)(int64_t id);
    char* (*AbilityStageOnNewProcessRequest)(int64_t id, Keels::AAFwk::Want* want);
};

CJ_EXPORT void RegisterCJAbilityStageFuncs(void (*registerFunc)(CJAbilityStageFuncs* result));
}

namespace Keels {
namespace AbilityRuntime {
namespace Platform {
class CJAbilityStageObject {
public:
    static std::shared_ptr<CJAbilityStageObject> LoadModule(const std::string& moduleName);

    explicit CJAbilityStageObject(int64_t id) : id_(id) {}
    ~CJAbilityStageObject();

    void Init(AbilityStageHandle abilityStage) const;
    void OnCreate() const;
    void OnDestroy() const;
    std::string OnAcceptWant(const AAFwk::Want& want) const;
    std::string OnNewProcessRequest(const AAFwk::Want& want) const;
    void OnConfigurationUpdated(const std::shared_ptr<AbilityRuntime::Platform::Configuration>& configuration) const;
    void OnMemoryLevel(int32_t level) const;
    int64_t GetId() const
    {
        return id_;
    }

private:
    int64_t id_;
};
} // namespace Platform
} // namespace AbilityRuntime
} // namespace Keels

#endif // FOUNDATION_ABILITY_RUNTIME_CROSS_PLATFORM_INTERFACES_KITS_NATIVE_APPKIT_CJ_ABILITY_STAGE_OBJECT_H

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

#ifndef FOUNDATION_ABILITY_RUNTIME_CROSS_PLATFORM_INTERFACES_KITS_NATIVE_APPKIT_CJ_ABILITY_STAGE_CONTEXT_H
#define FOUNDATION_ABILITY_RUNTIME_CROSS_PLATFORM_INTERFACES_KITS_NATIVE_APPKIT_CJ_ABILITY_STAGE_CONTEXT_H

#include <cstdint>

#include "bundle_manager_convert.h"
#include "cj_bundle_info.h"
#include "cj_common_ffi.h"
#include "cj_utils_ffi.h"
#include "ffi_remote_data.h"
#include "hap_module_info.h"

namespace Keels {
namespace AbilityRuntime {
namespace Platform {

class Context;

class CJAbilityStageContext : public FFI::FFIData {
public:
    explicit CJAbilityStageContext(std::weak_ptr<Context>&& abilityStageContext)
        : abilityStageContext_(std::move(abilityStageContext)) {};

    std::shared_ptr<AppExecFwk::HapModuleInfo> GetHapModuleInfo();
    RetHapModuleInfoV2 GetRetHapModuleInfo();
    CConfiguration GetConfiguration();
    std::shared_ptr<Context> GetContext()
    {
        return abilityStageContext_.lock();
    }

private:
    std::weak_ptr<Context> abilityStageContext_;
};

CConfiguration CallConvertConfig(std::shared_ptr<Configuration> configuration);
} // namespace Platform
} // namespace AbilityRuntime
} // namespace Keels
#endif // FOUNDATION_ABILITY_RUNTIME_CROSS_PLATFORM_INTERFACES_KITS_NATIVE_APPKIT_CJ_ABILITY_STAGE_CONTEXT_H
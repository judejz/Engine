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

#ifndef OHOS_ABILITY_RUNTIME_ABILITY_DELEGATOR_INFOS_H
#define OHOS_ABILITY_RUNTIME_ABILITY_DELEGATOR_INFOS_H

#include <string>
#include "ability_lifecycle_executor.h"
#include "cj_ability_object.h"

class NativeReference;

namespace Keels {
namespace AbilityRuntime {
namespace Platform {
class Context;
} // namespace Platform
} // namespace AbilityRuntime
namespace AppExecFwk {
struct ADelegatorAbilityProperty {
    // name of ability
    std::string name_;
    // name of bundle + ability
    std::string fullName_;
    // lifecycle state of ability
    AbilityLifecycleExecutor::LifecycleState lifecycleState_ {
        AbilityLifecycleExecutor::LifecycleState::UNINITIALIZED
    };
    // ability object in jsruntime
    std::weak_ptr<AbilityRuntime::Platform::CJAbilityObject> object_;
    // context of current ability
    std::weak_ptr<AbilityRuntime::Platform::Context> context_;
    // id of ability
    int32_t instanceId_;
};

struct DelegatorAbilityStageProperty {
    std::string moduleName_;
    std::string srcEntrance_;
    std::weak_ptr<AbilityRuntime::Platform::CJAbilityObject> object_;
};
} // namespace AppExecFwk
} // namespace Keels

#endif // OHOS_ABILITY_RUNTIME_ABILITY_DELEGATOR_INFOS_H

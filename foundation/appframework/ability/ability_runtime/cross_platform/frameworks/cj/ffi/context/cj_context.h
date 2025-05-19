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

#ifndef FOUNDATION_ABILITY_RUNTIME_CROSS_PLATFORM_FRAMEWORKS_CJ_CONTEXT_H
#define FOUNDATION_ABILITY_RUNTIME_CROSS_PLATFORM_FRAMEWORKS_CJ_CONTEXT_H

#include <memory>

#include "foundation/arkui/napi/interfaces/inner_api/cjffi/native/ffi_remote_data.h"

namespace OHOS {
namespace AbilityRuntime {
namespace Platform {
class Context;
}
namespace FfiContext {
using namespace OHOS::AbilityRuntime;

class CJContext : public FFI::FFIData {
public:
    explicit CJContext(std::shared_ptr<AbilityRuntime::Context> context)
        : context_(context) {};
    std::shared_ptr<AbilityRuntime::Context> GetContext()
    {
        return context_;
    }
private:
    std::shared_ptr<AbilityRuntime::Context> context_;
};
} // namespace Platform
} // namespace AbilityRuntime
} // namespace OHOS
#endif // FOUNDATION_ABILITY_RUNTIME_CROSS_PLATFORM_FRAMEWORKS_CJ_CONTEXT_H
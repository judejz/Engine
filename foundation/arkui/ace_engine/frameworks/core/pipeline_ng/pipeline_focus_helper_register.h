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

#ifndef FOUNDATION_ACE_FRAMEWORKS_CORE_PIPELINE_NG_PIPELINE_FOCUS_HELPER_REGISTER_H
#define FOUNDATION_ACE_FRAMEWORKS_CORE_PIPELINE_NG_PIPELINE_FOCUS_HELPER_REGISTER_H

#include <functional>

#include "base/memory/referenced.h"
#include "core/pipeline_ng/pipeline_focus_helper.h"

namespace Keels::Ace::NG {

class PipelineContext;

using PipelineFocusHelperCreator = std::function<RefPtr<PipelineFocusHelper>(const WeakPtr<PipelineContext>&)>;

class ACE_FORCE_EXPORT PipelineFocusHelperRegister : public AceType {
    DECLARE_ACE_TYPE(PipelineFocusHelperRegister, AceType);

public:
    static PipelineFocusHelperRegister* GetInstance();

    void RegisterCreator(PipelineFocusHelperCreator&& creator);

    RefPtr<PipelineFocusHelper> CreatePipelineFocusHelper(const WeakPtr<PipelineContext>& pipeline) const;

private:
    static thread_local PipelineFocusHelperRegister* instance_;

    PipelineFocusHelperCreator creator_;

    PipelineFocusHelperRegister() = default;

    ACE_DISALLOW_COPY_AND_MOVE(PipelineFocusHelperRegister);
};

} // namespace Keels::Ace::NG

#endif // FOUNDATION_ACE_FRAMEWORKS_CORE_PIPELINE_NG_PIPELINE_FOCUS_HELPER_REGISTER_H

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

#include "core/pipeline_ng/pipeline_focus_helper_register.h"

namespace Keels::Ace::NG {

thread_local PipelineFocusHelperRegister* PipelineFocusHelperRegister::instance_ = nullptr;

PipelineFocusHelperRegister* PipelineFocusHelperRegister::GetInstance()
{
    if (instance_ == nullptr) {
        instance_ = new PipelineFocusHelperRegister();
    }
    return instance_;
}

void PipelineFocusHelperRegister::RegisterCreator(PipelineFocusHelperCreator&& creator)
{
    creator_ = std::move(creator);
}

RefPtr<PipelineFocusHelper> PipelineFocusHelperRegister::CreatePipelineFocusHelper(
    const WeakPtr<PipelineContext>& pipeline) const
{
    if (!creator_) {
        return nullptr;
    }
    return creator_(pipeline);
}

} // namespace Keels::Ace::NG

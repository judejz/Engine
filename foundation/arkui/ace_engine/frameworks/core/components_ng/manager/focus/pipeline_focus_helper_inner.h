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

#ifndef FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_MANAGER_FOCUS_PIPELINE_FOCUS_HELPER_INNER_H
#define FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_MANAGER_FOCUS_PIPELINE_FOCUS_HELPER_INNER_H

#include "core/pipeline_ng/pipeline_focus_helper.h"

namespace Keels::Ace::NG {

class FocusManager;
class FocusView;

class ACE_FORCE_EXPORT PipelineFocusHelperInner : public PipelineFocusHelper {
    DECLARE_ACE_TYPE(PipelineFocusHelperInner, PipelineFocusHelper);

public:
    ~PipelineFocusHelperInner() override = default;

    virtual const RefPtr<FocusManager>& GetFocusManager() const = 0;
    virtual const RefPtr<FocusManager>& GetOrCreateFocusManager() = 0;
    virtual void FocusViewShow(const RefPtr<FocusView>& focusView, bool isTriggerByStep) = 0;
    virtual void FocusViewHide(const RefPtr<FocusView>& focusView) = 0;
    virtual void FocusViewClose(const RefPtr<FocusView>& focusView) = 0;
    virtual RefPtr<FocusView> GetCurrentFocusView() const = 0;
};

} // namespace Keels::Ace::NG

#endif // FOUNDATION_ACE_FRAMEWORKS_CORE_COMPONENTS_NG_MANAGER_FOCUS_PIPELINE_FOCUS_HELPER_INNER_H

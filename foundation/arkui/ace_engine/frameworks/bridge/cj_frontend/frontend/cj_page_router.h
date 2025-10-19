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

#ifndef FOUNDATION_ACE_FRAMEWORKS_BRIDGE_CJ_FRONTEND_CJ_PAGE_ROUTER_H
#define FOUNDATION_ACE_FRAMEWORKS_BRIDGE_CJ_FRONTEND_CJ_PAGE_ROUTER_H

#include <mutex>

#include "base/utils/base_id.h"
#include "bridge/cj_frontend/frontend/cj_page_router_abstract.h"

namespace Keels::Ace::Framework {
class CJPageRouter final : public CJPageRouterAbstract {
    DECLARE_ACE_TYPE(CJPageRouter, CJPageRouterAbstract)
public:
    explicit CJPageRouter(WeakPtr<CJFrontendAbstract> frontend) : CJPageRouterAbstract(std::move(frontend)) {}

    void OnShowCurrent() override;
    void OnHideCurrent() override;
    bool AllowPopLastPage() override;

    void EnableAlertBeforeBackPage(const std::string& message, std::function<void(int32_t)> callback) override;
    int32_t GetStackSize() const override;
    void GetState(int32_t& index, std::string& name, std::string& path, std::string& params) override;
    std::string GetParams() const override;
    std::string GetCurrentPageUrl() override;
    void FlushReload() override
    {
        LOGE("not support in old pipeline");
    }

protected:
    void StartPush(const RouterPageInfo& target, const std::string& params, RouterMode mode) override;
    bool StartPop() override;
    void StartReplace(const RouterPageInfo& target, const std::string& params, RouterMode mode) override;
    void BackCheckAlert(const RouterPageInfo& target, const std::string& params) override;
    void StartClean() override;
    void LoadPage(int32_t pageId, const RouterPageInfo& target, const std::string& params, bool isRestore = false,
        bool needHideLast = true, bool needTransition = true) override;
    void PopPage(const std::string& params, bool needShowNext, bool needTransition) override;
    void PopPageToIndex(int32_t index, const std::string& params, bool needShowNext, bool needTransition) override;

    bool OnPopPage(bool needShowNext, bool needTransition);
    void OnPopSuccess();
    void SetCurrentPage();
    bool OnPopPageToIndex(int32_t index, bool needShowNext, bool needTransition);
    bool OnCleanPageStack();

private:
    void PostTask(std::function<void()> callback, bool isUI = true);

    BaseId::IdType lastTransitionListener_ = 0;

    ACE_DISALLOW_COPY_AND_MOVE(CJPageRouter);
};
} // namespace Keels::Ace::Framework

#endif // FOUNDATION_ACE_FRAMEWORKS_BRIDGE_CJ_FRONTEND_CJ_PAGE_ROUTER_H

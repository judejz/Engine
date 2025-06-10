/*
 * Copyright (c) 2021-2023 Huawei Device Co., Ltd.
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

#ifndef FOUNDATION_ACE_FRAMEWORKS_BRIDGE_JS_FRONTEND_FRONTEND_DELEGATE_IMPL_H
#define FOUNDATION_ACE_FRAMEWORKS_BRIDGE_JS_FRONTEND_FRONTEND_DELEGATE_IMPL_H

#include <future>
#include <mutex>
#include <unordered_map>

#include "base/memory/ace_type.h"
#include "base/thread/cancelable_callback.h"
#include "base/utils/measure_util.h"
#include "core/common/frontend.h"
#include "core/common/js_message_dispatcher.h"
#include "core/components/dialog/dialog_component.h"
#include "core/pipeline/pipeline_base.h"
#include "frameworks/bridge/common/accessibility/accessibility_node_manager.h"
#include "frameworks/bridge/common/manifest/manifest_parser.h"
#include "frameworks/bridge/common/utils/pipeline_context_holder.h"

namespace OHOS::Ace::Framework {

enum class AlertState { USER_CANCEL = 0, USER_CONFIRM, RECOVERY };

using EventCallback = std::function<void(const std::string&, const std::string&)>;
using ExternalEventCallback = std::function<void(const std::string&, const uint32_t&, const bool&)>;
using ResetStagingPageCallback = std::function<void()>;
using MediaQueryCallback = std::function<void(const std::string& callbackId, const std::string& args)>;
using LayoutInspectorCallback = std::function<void(const std::string& componedId)>;
using DrawInspectorCallback = std::function<void(const std::string& componedId)>;
using DestroyPageCallback = std::function<void(int32_t pageId)>;
using DestroyApplicationCallback = std::function<void(const std::string& packageName)>;
using UpdateApplicationStateCallback = std::function<void(const std::string& packageName, Frontend::State state)>;
using TimerCallback = std::function<void(const std::string& callbackId, const std::string& delay, bool isInterval)>;
using RequestAnimationCallback = std::function<void(const std::string& callbackId, uint64_t timeStamp)>;
using JsCallback = std::function<void(const std::string& callbackId, const std::string& args)>;
using OnWindowDisplayModeChangedCallBack = std::function<void(bool isShownInMultiWindow, const std::string& data)>;
using OnConfigurationUpdatedCallBack = std::function<void(const std::string& data)>;
using OnNewWantCallBack = std::function<void(const std::string& data)>;
using OnSaveAbilityStateCallBack = std::function<void(std::string& data)>;
using OnRestoreAbilityStateCallBack = std::function<void(const std::string& data)>;
using OnActiveCallBack = std::function<void()>;
using OnInactiveCallBack = std::function<void()>;
using OnMemoryLevelCallBack = std::function<void(const int32_t level)>;
using OnStartContinuationCallBack = std::function<bool(void)>;
using OnCompleteContinuationCallBack = std::function<void(int32_t code)>;
using OnRemoteTerminatedCallBack = std::function<void(void)>;
using OnSaveDataCallBack = std::function<void(std::string& data)>;
using OnRestoreDataCallBack = std::function<bool(const std::string& data)>;
using CallNativeHandlerCallback = std::function<void(const std::string& event, const std::string& params)>;

struct PageInfo {
    int32_t pageId = -1;
    std::string url;
    bool isRestore = false;
    std::function<void(int32_t)> alertCallback;
    DialogProperties dialogProperties;
};

struct FrontendDelegateImplBuilder {
    RefPtr<TaskExecutor> taskExecutor;
    EventCallback asyncEventCallback;
    EventCallback syncEventCallback;
    ExternalEventCallback externalEventCallback;
    ResetStagingPageCallback resetStagingPageCallback;
    DestroyPageCallback destroyPageCallback;
    DestroyApplicationCallback destroyApplicationCallback;
    UpdateApplicationStateCallback updateApplicationStateCallback;
    OnStartContinuationCallBack onStartContinuationCallBack;
    OnCompleteContinuationCallBack onCompleteContinuationCallBack;
    OnRemoteTerminatedCallBack onRemoteTerminatedCallBack;
    OnSaveDataCallBack onSaveDataCallBack;
    OnRestoreDataCallBack onRestoreDataCallBack;
    TimerCallback timerCallback;
    MediaQueryCallback mediaQueryCallback;
    RequestAnimationCallback requestAnimationCallback;
    JsCallback jsCallback;
    OnWindowDisplayModeChangedCallBack onWindowDisplayModeChangedCallBack;
    OnNewWantCallBack onNewWantCallBack;
    OnSaveAbilityStateCallBack onSaveAbilityStateCallBack;
    OnRestoreAbilityStateCallBack onRestoreAbilityStateCallBack;
    OnActiveCallBack onActiveCallBack;
    OnInactiveCallBack onInactiveCallBack;
    OnMemoryLevelCallBack onMemoryLevelCallBack;
    CallNativeHandlerCallback callNativeHandler;
    void* ability;
};

class DelegateClient {
public:
    using RouterPushCallback = std::function<void(const std::string& url)>;
    using GetWebPageUrlCallback = std::function<void(std::string& url, int32_t& id)>;
    using IsPagePathInvalidCallback = std::function<void(bool& isPageInvalid)>;
    DelegateClient &operator = (const DelegateClient &) = delete;
    DelegateClient(const DelegateClient &) = delete;
    ~DelegateClient() = default;

    static DelegateClient& GetInstance()
    {
        static DelegateClient instance;
        return instance;
    }

    void RegisterRouterPushCallback(RouterPushCallback &&callback)
    {
        routerPushCallback_ = callback;
    }

    void RouterPush(const std::string& url)
    {
        if (routerPushCallback_) {
            return routerPushCallback_(url);
        }
    }

    void RegisterGetWebPageUrlCallback(GetWebPageUrlCallback &&callback)
    {
        getWebPageUrlCallback_ = callback;
    }

    void GetWebPageUrl(std::string& pageUrl, int32_t& pageId)
    {
        if (getWebPageUrlCallback_) {
            return getWebPageUrlCallback_(pageUrl, pageId);
        }
    }

    void RegisterIsPagePathInvalidCallback(IsPagePathInvalidCallback &&callback)
    {
        isPagePathInvalidCallback_ = callback;
    }

    void GetIsPagePathInvalid(bool& isPageInvalid)
    {
        if (isPagePathInvalidCallback_) {
            return isPagePathInvalidCallback_(isPageInvalid);
        }
    }

private:
    DelegateClient() = default;
    RouterPushCallback routerPushCallback_;
    GetWebPageUrlCallback getWebPageUrlCallback_;
    IsPagePathInvalidCallback isPagePathInvalidCallback_;
};


} // namespace OHOS::Ace::Framework

#endif // FOUNDATION_ACE_FRAMEWORKS_BRIDGE_JS_FRONTEND_FRONTEND_DELEGATE_IMPL_H

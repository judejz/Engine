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

#ifndef FOUNDATION_ACE_NAPI_NATIVE_ENGINE_NATIVE_ASYNC_HOOK_CONTEXT_H
#define FOUNDATION_ACE_NAPI_NATIVE_ENGINE_NATIVE_ASYNC_HOOK_CONTEXT_H

#include "callback_scope_manager/native_callback_scope_manager.h"
#include "native_value.h"
#include "native_engine.h"
#include "utils/log.h"

class NativeAsyncHookContext;

enum CallbackScopeCode {
    CALLBACK_SCOPE_OK = 0,
    CALLBACK_SCOPE_INVALID_ARG,
    CALLBACK_SCOPE_MISMATCH,
};

class NativeAsyncHookContext {
public:
    NativeAsyncHookContext(NativeEngine* env,
                           bool isExternalResource) : env_(env)
    {
        asyncId_ = env->NewAsyncId();
        triggerAsyncId_ = env->GetDefaultTriggerAsyncId();
        lostReference_ = false;
        if (isExternalResource) {
            resource_.SetWeak();
            resource_.SetWeakCallback(reinterpret_cast<void*>(this), FreeGlobalCallBack, NativeFinalizeCallBack);
        }
    }

    ~NativeAsyncHookContext()
    {
        resource_.FreeGlobalHandleAddr();
        lostReference_ = true;
        NativeAsyncWrap::EmitDestroy(env_, asyncId_);
    }

    static void FreeGlobalCallBack(void* ref)
    {
        auto that = reinterpret_cast<NativeAsyncHookContext*>(ref);
        that->resource_.FreeGlobalHandleAddr();
        that->lostReference_ = true;
    }

    static void NativeFinalizeCallBack(void* ref) {}

    inline AsyncIdInfo GetAsyncIdInfo()
    {
        return {asyncId_, triggerAsyncId_};
    }

    inline NativeCallbackScope* OpenCallbackScope()
    {
        EnsureReference();
        auto callbackScopeManager = env_->GetCallbackScopeManager();
        if (callbackScopeManager == nullptr) {
            return nullptr;
        }

        auto callbackScope = callbackScopeManager->Open(env_, resource_.ToLocal(), GetAsyncIdInfo());
        callbackScopeManager->IncrementOpenCallbackScopes();

        return callbackScope;
    }

    inline void EnsureReference()
    {
        if (lostReference_) {
            auto ecmaVm = env_->GetEcmaVm();
            lostReference_ = false;
        }
    }

    static CallbackScopeCode CloseCallbackScope(NativeEngine* env, NativeCallbackScope* scope)
    {
        auto callbackScopeManager = env->GetCallbackScopeManager();
        if (callbackScopeManager == nullptr) {
            return CALLBACK_SCOPE_INVALID_ARG;
        }
        if (callbackScopeManager->GetOpenCallbackScopes() > 0) {
            callbackScopeManager->DecrementOpenCallbackScopes();
            callbackScopeManager->Close(scope);
            return CALLBACK_SCOPE_OK;
        } else {
            return CALLBACK_SCOPE_MISMATCH;
        }
    }
private:
    NativeEngine* env_ {nullptr};
    double asyncId_ = 0;
    double triggerAsyncId_ = 0;
    bool lostReference_ = false;
};

static void CloseScope(NativeAsyncHookContext* nativeAsyncContext,
                       NativeCallbackScopeManager* callbackScopeMgr,
                       NativeCallbackScope* callbackScope,
                       NativeEngine* engine)
{
    if (nativeAsyncContext != nullptr) {
        nativeAsyncContext->CloseCallbackScope(engine, callbackScope);
    } else {
        if (callbackScopeMgr != nullptr) {
            callbackScopeMgr->Close(callbackScope);
        }
    }
}

#endif /* FOUNDATION_ACE_NAPI_NATIVE_ENGINE_NATIVE_ASYNC_HOOK_CONTEXT_H */

#ifndef TNFRONTEND_TASKEXECUTOR_SCOPE_H
#define TNFRONTEND_TASKEXECUTOR_SCOPE_H

#include <hilog/log.h>
#include <js_native_api.h>
#include <stdexcept>

#include "general/constants.h"

namespace OHOS::Ace::Framework::TNFrontend {
class NapiHandleScopeWrapper {
public:
    NapiHandleScopeWrapper(napi_env env) : env_(env)
    {
        if (napi_open_handle_scope(env, &handleScope_) != napi_ok) {
            OH_LOG_Print(LOG_APP, LOG_ERROR, DEFAULT_LOG_DOMAIN, DEFAULT_LOG_TAG,
                "[NapiHandleScopeWrapper]: %{public}s", std::runtime_error("Failed to open handle scope").what());
        }
    }

    ~NapiHandleScopeWrapper()
    {
        if (napi_close_handle_scope(env_, handleScope_) != napi_ok) {
            OH_LOG_Print(LOG_APP, LOG_ERROR, DEFAULT_LOG_DOMAIN, DEFAULT_LOG_TAG,
                "[NapiHandleScopeWrapper]: %{public}s", std::runtime_error("Failed to close handle scope").what());
        }
    }

    NapiHandleScopeWrapper(const NapiHandleScopeWrapper&) = delete;
    NapiHandleScopeWrapper& operator=(const NapiHandleScopeWrapper&) = delete;
    NapiHandleScopeWrapper(NapiHandleScopeWrapper&&) = delete;
    void* operator new(size_t) = delete;
    void* operator new[](size_t) = delete;

protected:
    napi_env env_;
    napi_handle_scope handleScope_;
};
} // namespace OHOS::Ace::Framework::TNFrontend
#endif // TNFRONTEND_TASKEXECUTOR_SCOPE_H
/*
 * Copyright (c) 2022-2023 Huawei Device Co., Ltd.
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

#ifndef FI_LOG_H
#define FI_LOG_H

#include <cinttypes>
#include <functional>
#include <future>
#include <string>
#include <sstream>

#if defined(ANDROID_PLATFORM) || defined(IOS_PLATFORM) || defined(OHOS_KEELS_PLATFORM)
// Cross-platform (ArkUI-X/Keels) builds do not ship hilog. Route FI_* logs to ACE LOGx.
#include "base/log/log.h"

#define FI_HILOGD(fmt, ...) LOGD(fmt, ##__VA_ARGS__)
#define FI_HILOGI(fmt, ...) LOGI(fmt, ##__VA_ARGS__)
#define FI_HILOGW(fmt, ...) LOGW(fmt, ##__VA_ARGS__)
#define FI_HILOGE(fmt, ...) LOGE(fmt, ##__VA_ARGS__)
#define FI_HILOGF(fmt, ...) LOGF(fmt, ##__VA_ARGS__)

#define CALL_DEBUG_ENTER ((void)0)
#define CALL_INFO_TRACE ((void)0)
#define CALL_TEST_DEBUG ((void)0)

#else
#include "hilog/log.h"

#ifdef LOG_DOMAIN
#undef LOG_DOMAIN
#endif
#define LOG_DOMAIN 0XD002220

#ifndef FI_FUNC_FMT
#define FI_FUNC_FMT "in %{public}s, "
#endif

#ifndef FI_FUNC_INFO
#define FI_FUNC_INFO __FUNCTION__
#endif

#ifndef FI_FILE_NAME
#define FI_FILE_NAME (strrchr((__FILE__), '/') ? strrchr((__FILE__), '/') + 1 : (__FILE__))
#endif

#ifndef FI_LINE_INFO
#define FI_LINE_INFO FI_FILE_NAME, __LINE__
#endif

#define FI_HILOGD(fmt, ...) do { \
    if (HiLogIsLoggable(LOG_DOMAIN, LOG_TAG, LOG_DEBUG)) { \
        HILOG_DEBUG(LOG_CORE, FI_FUNC_FMT fmt, FI_FUNC_INFO, ##__VA_ARGS__); \
    } \
} while (0)
#define FI_HILOGI(fmt, ...) do { \
    HILOG_INFO(LOG_CORE, FI_FUNC_FMT fmt, FI_FUNC_INFO, ##__VA_ARGS__); \
} while (0)
#define FI_HILOGW(fmt, ...) do { \
    HILOG_WARN(LOG_CORE, FI_FUNC_FMT fmt, FI_FUNC_INFO, ##__VA_ARGS__); \
} while (0)
#define FI_HILOGE(fmt, ...) do { \
    HILOG_ERROR(LOG_CORE, FI_FUNC_FMT fmt, FI_FUNC_INFO, ##__VA_ARGS__); \
} while (0)
#define FI_HILOGF(fmt, ...) do { \
    HILOG_FATAL(LOG_CORE, FI_FUNC_FMT fmt, FI_FUNC_INFO, ##__VA_ARGS__); \
} while (0)

namespace Keels {
namespace Msdp {
class InnerFunctionTracer {
public:
    InnerFunctionTracer(LogLevel level, const char* tag, const char* func)
        : level_ { level }, tag_ { tag }, func_ { func }
    {
        if (HiLogIsLoggable(LOG_DOMAIN, tag_, level_)) {
            if (func_ != nullptr) {
                HILOG_IMPL(LOG_CORE, level_, LOG_DOMAIN, tag_, "in %{public}s, enter", func_);
            }
        }
    }
    ~InnerFunctionTracer()
    {
        if (HiLogIsLoggable(LOG_DOMAIN, tag_, level_)) {
            if (func_ != nullptr) {
                HILOG_IMPL(LOG_CORE, level_, LOG_DOMAIN, tag_, "in %{public}s, leave", func_);
            }
        }
    }
private:
    LogLevel level_ { LOG_LEVEL_MIN };
    const char* tag_ { nullptr };
    const char* func_ { nullptr };
};
} // namespace Msdp
} // namespace Keels

#define CALL_DEBUG_ENTER InnerFunctionTracer __innerFuncTracer_Debug___ { LOG_DEBUG, LOG_TAG, __FUNCTION__ }
#define CALL_INFO_TRACE InnerFunctionTracer ___innerFuncTracer_Info___ { LOG_INFO, LOG_TAG, __FUNCTION__ }
#define CALL_TEST_DEBUG InnerFunctionTracer ___innerFuncTracer_Info___ { LOG_DEBUG, LOG_TAG, \
    test_info_ == nullptr ? "TestBody" : test_info_->name() }
#endif // ANDROID_PLATFORM || IOS_PLATFORM || OHOS_KEELS_PLATFORM
#endif // FI_LOG_H

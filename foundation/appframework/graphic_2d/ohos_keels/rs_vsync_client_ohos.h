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
#ifndef RENDER_SERVICE_BASE_ADAPTER_RS_VSYNC_CLIENT_OHOS_KEELS_H
#define RENDER_SERVICE_BASE_ADAPTER_RS_VSYNC_CLIENT_OHOS_KEELS_H

#include "platform/drawing/rs_vsync_client.h"

#include <atomic>
#include <condition_variable>
#include <mutex>
#include <queue>
#include <thread>
#include <native_vsync/native_vsync.h>

struct ALooper;
struct AChoreographer;

namespace Keels {
namespace Rosen {
class RSVsyncClientOhos : public RSVsyncClient {
public:
    RSVsyncClientOhos();
    ~RSVsyncClientOhos() override;

    void RequestNextVsync() override;
    void SetVsyncCallback(VsyncCallback callback) override;
    static void OnVsync(long long frameTimeNanos, void* data);

private:
    void VsyncThreadMain();

    VsyncCallback vsyncCallback_ = nullptr;
    OH_NativeVSync* ohVSync_ = nullptr;
    std::atomic<bool> running_ { false };
    std::atomic<bool> having_ { false };
    std::mutex mutex_;
    bool needVsyncOnce_ = false;
};
} // namespace Rosen
} // namespace Keels

#endif // RENDER_SERVICE_BASE_ADAPTER_RS_VSYNC_CLIENT_OHOS_KEELS_H

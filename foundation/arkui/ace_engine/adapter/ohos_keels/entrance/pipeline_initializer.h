/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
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

#ifndef FOUNDATION_ACE_ADAPTER_OHOS_KEELS_ENTRANCE_PIPELINE_INITIALIZER_H
#define FOUNDATION_ACE_ADAPTER_OHOS_KEELS_ENTRANCE_PIPELINE_INITIALIZER_H

#include <string>
#include <uv.h>

namespace Keels::Ace::Platform {
class PipelineInitializer {
public:
    /**
    * @brief 设置Module级缓存路径
    */
    static void SetCacheDir(const std::string& cacheDir);
    /**
     * @brief 设置屏幕密度
     */
    static void SetDisplayDensity(double displayDensity);
    /**
     * @brief 启动和停止RS render thread
     */
    static void StartRSRenderThread();
    static void StopRSRenderThread();
    /**
     * @brief 向自渲染管线设置来自鸿蒙系统的事件循环，uv_loop
     */
    static void SetUVLoop(uv_loop_t* loop);
};
} // Keels::Ace::Platform
#endif // FOUNDATION_ACE_ADAPTER_OHOS_KEELS_ENTRANCE_PIPELINE_INITIALIZER_H
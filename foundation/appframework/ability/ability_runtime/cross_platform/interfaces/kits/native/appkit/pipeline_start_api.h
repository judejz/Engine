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

#ifndef PIPELINE_START_API_H
#define PIPELINE_START_API_H

#include <string>
#include <uv.h>

#ifdef __cplusplus
extern "C" {
#endif
/**
 * @brief 请求一次帧渲染
 * @param None
 */
void KeelsRequestFrame();

/**
 * @brief 挂载TN TML组件树
 * @param tnRootFrameNode TML组件树根节点
 */
void KeelsMountTNRoot(void* tnRootFrameNode);

/**
 * @brief 向Native侧设置uv_loop，作为事件循环
 * @param loop 从壳工程获取的uv_loop
 */
void KeelsSetUVLoop(uv_loop_t* loop);
#ifdef __cplusplus
}
#endif

namespace Keels::Ace::Platform {
class KeelsPipelineInitializer {
public:
    /**
    * @brief 设置Module级缓存路径
    */
    static void SetCacheDir(const std::string& cacheDir);
    /**
     * @brief 设置屏幕密度
     */
    static void SetDisplayDensity(double displayDensity);
};
} // Keels::Ace::Platform
#endif // PIPELINE_START_API_H
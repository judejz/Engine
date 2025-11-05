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

#ifndef PIPELINE_START_H
#define PIPELINE_START_H

#include <ace/xcomponent/native_interface_xcomponent.h>
#include <functional>
#include <list>
#include <uv.h>

#include "base/utils/macros.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 启动 Keels 自渲染管线
 * @param component 从 ArkTS 层获取的 OH_NativeXComponent 实例
 */
void KeelsStartRenderPipeline(OH_NativeXComponent* component);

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
 * @brief 自渲染管线是否准备完毕
 */
bool KeelsIsPipelineReady();

/**
 * @brief 设置设备的密度
 * @param displayDensity 从ArkTS侧传入的参数
 */
void KeelsSetDisplayDensity(double displayDensity);

void KeelsSetUVLoop(uv_loop_t* loop);
#ifdef __cplusplus
}
#endif

class XComponentContainer {
public:
    XComponentContainer(OH_NativeXComponent* n, void* w=nullptr) : nativeXComponent_(n), window_(w), width_(0), height_(0), created_(false), createNodes_(nullptr) {}

    OH_NativeXComponent* GetNativeXComponent() { return nativeXComponent_; }
    void* GetWindow() { return window_; }
    uint64_t GetWidth() { return width_; }
    uint64_t GetHeight() { return height_; }
    bool GetCreated() { return created_; }
    const std::function<void()>& GetCreateNodes() { return createNodes_; }

private:
    OH_NativeXComponent* nativeXComponent_;
    void* window_;
    uint64_t width_;
    uint64_t height_;
    bool created_;
    std::function<void()> createNodes_;
    static std::list<XComponentContainer> xComponentList_;

public:
    static std::list<XComponentContainer>& XComponentList() { return xComponentList_;}
    static OH_NativeXComponent* GetLatestNativeXComponent();
    static void OnInit(OH_NativeXComponent* x) ;
    static bool OnPrePipelineStarted(OH_NativeXComponent* x, void* w, uint64_t width, uint64_t height, const std::function<void()> &fun);
    static void OnSurfaceDestroyed(OH_NativeXComponent* x, void* w);
};

namespace Keels::Ace::Platform {
class ACE_EXPORT KeelsPipelineInitialize {
public:
    /**
    * @brief 设置Module级缓存路径
    */
    static void SetCacheDir(const std::string& cacheDir);
};
} // Keels::Ace::Platform
#endif // PIPELINE_START_H
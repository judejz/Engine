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
void KeelsIsSelfRenderingReady();

/**
 * @brief 设置设备的密度
 * @param displayDensity 从ArkTS侧传入的参数
 */
void KeelsSetDisplayDensity(double displayDensity);
#ifdef __cplusplus
}
#endif

#endif // PIPELINE_START_H
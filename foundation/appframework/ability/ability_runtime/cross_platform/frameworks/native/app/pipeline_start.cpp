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
#ifdef OHOS_KEELS_PLATFORM
#include "pipeline_start_api.h"

#include <hilog/log.h>
#include <uv.h>

#include "foundation/arkui/ace_engine/adapter/ohos_keels/stage/ability/stage_asset_provider.h"
#include "foundation/arkui/ace_engine/frameworks/base/utils/system_properties.h"
#include "foundation/graphic/graphic_2d/rosen/modules/render_service_client/core/pipeline/rs_render_thread.h"

extern uv_loop_s* g_loop;

namespace Keels::Ace::Platform {
void KeelsPipelineInitializer::SetCacheDir(const std::string& cacheDir)
{
    AbilityRuntime::Platform::StageAssetProvider::GetInstance()->SetCacheDir(cacheDir);
}

void KeelsPipelineInitializer::SetDisplayDensity(double displayDensity)
{
    Keels::Ace::SystemProperties::SetResolution(displayDensity);
}

void KeelsPipelineInitializer::StartRSRenderThread()
{
    Rosen::RSRenderThread::Instance().ResetWaiting();
    Rosen::RSRenderThread::Instance().Start();
}

void KeelsPipelineInitializer::StopRSRenderThread()
{
    Rosen::RSRenderThread::Instance().Stop();
}

void KeelsPipelineInitializer::SetUVLoop(uv_loop_t* loop)
{
    LOGD("[KeelsPipelineInitializer::SetUVLoop][uv_loop:%{public}p]", loop);
    g_loop = loop;
}
} // namespace Keels::Ace::Platform

#endif

/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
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
#ifndef FOUNDATION_ACE_ADAPTER_OHOS_KEELS_ENTRANCE_OHRENDER_CAPI_OHRENDER_H
#define FOUNDATION_ACE_ADAPTER_OHOS_KEELS_ENTRANCE_OHRENDER_CAPI_OHRENDER_H

#include <memory>

#include <arkui/native_interface.h>
#include <arkui/native_node.h>
#include <arkui/native_node_napi.h>
#include <arkui/native_render.h>
#include <js_native_api.h>
#include <js_native_api_types.h>
#include <napi/native_api.h>

#include "foundation/arkui/ace_engine/frameworks/base/utils/macros.h"

namespace Keels::Rosen {
class RSRenderModifier;
} // namespace Keels::Rosen

namespace Keels::Ace::Platform {

struct CApiOhRender {
    ArkUI_RenderNodeHandle renderNode = nullptr;
    ArkUI_RenderContentModifierHandle modifier = nullptr;
    ArkUI_ColorPropertyHandle invalidateProperty = nullptr;
    uint32_t invalidatePropertyValue = 0;
};

class ACE_EXPORT KeelsCapiOhRender {
public:
    static KeelsCapiOhRender& GetInstance();

    static napi_value Init(napi_env env, napi_callback_info info);
    static napi_value Dispose(napi_env env, napi_callback_info info);

    static bool IsEnabled()
    {
        return enableCAPI_;
    }

    static void SetEnabled(bool enabled)
    {
        enableCAPI_ = enabled;
    }

    CApiOhRender* CreateCanvasRenderNode(void* rsnode);
    CApiOhRender* GetRootRenderNode();
    void AddRenderNodeChild(CApiOhRender* parent, CApiOhRender* child);
    void RemoveRenderNodeChild(CApiOhRender* parent, CApiOhRender* child);
    void ReleaseRenderNode(CApiOhRender* node);

    void SyncNodeBounds(CApiOhRender* node, float x, float y, float w, float h);
    void SyncNodeAlpha(CApiOhRender* node, float alpha);
    void SyncNodeClipToFrame(CApiOhRender* node, bool clipToFrame);
    void SyncNodeClipToBounds(CApiOhRender* node, bool clipToBounds);
    void SyncNodeBackgroundColor(CApiOhRender* node, uint32_t color);
    void SyncNodePivot(CApiOhRender* node, float pivotX, float pivotY);
    void SyncNodeRotation(CApiOhRender* node, float rotationX, float rotationY, float rotationZ);
    void SyncNodeScale(CApiOhRender* node, float scaleX, float scaleY);
    void SyncNodeTranslation(CApiOhRender* node, float translateX, float translateY);
    void InvalidateRenderNode(CApiOhRender* node);
    void SyncModifierToOHNode(CApiOhRender* node, const std::shared_ptr<Rosen::RSRenderModifier>& modifier);

private:
    static ArkUI_NativeNodeAPI_1* GetNDKNodeApi();
    static bool CheckRenderNode(const CApiOhRender* node, const char* funcName);
    static bool CheckInvalidateProperty(const CApiOhRender* node, const char* funcName);
    static void LogRenderNodeError(const char* funcName, int32_t errorCode);
    static bool enableCAPI_;

    KeelsCapiOhRender() = default;
    ~KeelsCapiOhRender() = default;

    ArkUI_NodeContentHandle rootContentHandle_ = nullptr;
    ArkUI_NodeHandle rootCustomNode_ = nullptr;
    CApiOhRender* rootRenderNode_ = nullptr;
};

} // namespace Keels::Ace::Platform

#endif // FOUNDATION_ACE_ADAPTER_OHOS_KEELS_ENTRANCE_OHRENDER_CAPI_OHRENDER_H

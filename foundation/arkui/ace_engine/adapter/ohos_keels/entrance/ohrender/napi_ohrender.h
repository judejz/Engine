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
#ifndef FOUNDATION_ACE_ADAPTER_OHOS_KEELS_ENTRANCE_OHRENDER_NAPI_OHRENDER_H
#define FOUNDATION_ACE_ADAPTER_OHOS_KEELS_ENTRANCE_OHRENDER_NAPI_OHRENDER_H

#include <memory>
#include <js_native_api.h>
#include <js_native_api_types.h>
#include <napi/native_api.h>
#include <arkui/native_node.h>
#include <arkui/native_node_napi.h>
#include <arkui/native_interface.h>
#include "foundation/arkui/ace_engine/frameworks/base/utils/macros.h"
#include "capi_ohrender.h"

namespace Keels::Rosen {
class RSRenderModifier;
class RSRenderNode;
} // namespace Keels::Rosen

namespace Keels::Ace::Platform {
class ACE_EXPORT KeelsNapiOhRender {
public:
    static KeelsNapiOhRender& GetInstance();

    static napi_value Init(napi_env env, napi_callback_info info);

    static napi_value InitC(napi_env env, napi_callback_info info);

    static napi_value DisposeC(napi_env env, napi_callback_info info);

    static void MountingNode(void* node, uint64_t width, uint64_t height, float density);

    static napi_value NativeCanvasRenderNodeDraw(napi_env env, napi_callback_info info);

    static bool GetEnableCAPI()
    {
        return enableCAPI_;
    }

    napi_ref CreateCanvasRenderNode(void* rsnode);

    CApiOhRender* CreateCanvasRenderNodeC(void* rsnode);

    napi_value GetRenderNodeValue(napi_ref ref);

    napi_ref GetRootRenderNodeRef();

    CApiOhRender* GetRootRenderNodeC();

    void ReleaseRenderNodeRef(napi_ref ref);

    napi_value GetRenderNodeProperty(napi_ref ref, const char* propName);

    napi_value GetRenderNodePropertyValue(napi_ref ref, const char* propName);

    void AddRenderNodeChild(napi_ref parentRef, napi_ref childRef);

    void AddRenderNodeChildC(CApiOhRender* parent, CApiOhRender* child);

    void RemoveRenderNodeChild(napi_ref parentRef, napi_ref childRef);

    void RemoveRenderNodeChildC(CApiOhRender* parent, CApiOhRender* child);

    void SetRenderNodePropertyValue(napi_ref ref, const char* propName, napi_value value);

    void SyncNodeBounds(napi_ref nodeRef, float x, float y, float w, float h);

    void SyncNodeBoundsC(CApiOhRender* node, float x, float y, float w, float h);

    void SyncNodeAlpha(napi_ref nodeRef, float alpha);

    void SyncNodeAlphaC(CApiOhRender* node, float alpha);

    void SyncNodeClipToFrame(napi_ref nodeRef, bool clipToFrame);

    void SyncNodeClipToFrameC(CApiOhRender* node, bool clipToFrame);

    void SyncNodeClipToBounds(napi_ref nodeRef, bool clipToBounds);

    void SyncNodeClipToBoundsC(CApiOhRender* node, bool clipToBounds);

    void SyncNodeBackgroundColor(napi_ref nodeRef, uint32_t color);

    void SyncNodeBackgroundColorC(CApiOhRender* node, uint32_t color);

    void SyncNodePivot(napi_ref nodeRef, float pivotX, float pivotY);

    void SyncNodePivotC(CApiOhRender* node, float pivotX, float pivotY);

    void SyncNodeRotation(napi_ref nodeRef, float rotationX, float rotationY, float rotationZ);

    void SyncNodeRotationC(CApiOhRender* node, float rotationX, float rotationY, float rotationZ);

    void SyncNodeScale(napi_ref nodeRef, float scaleX, float scaleY);

    void SyncNodeScaleC(CApiOhRender* node, float scaleX, float scaleY);

    void SyncNodeTranslation(napi_ref nodeRef, float translateX, float translateY);

    void SyncNodeTranslationC(CApiOhRender* node, float translateX, float translateY);

    void InvalidateRenderNode(napi_ref nodeRef);

    void InvalidateRenderNodeC(CApiOhRender* node);

    void SyncModifierToOHNode(napi_ref nodeRef, const std::shared_ptr<Rosen::RSRenderModifier>& modifier);

    void SyncModifierToOHNodeC(CApiOhRender* node, const std::shared_ptr<Rosen::RSRenderModifier>& modifier);

    void ReleaseRenderNodeC(CApiOhRender* node);

    void PlaybackDrawCmdListOnCanvas(Rosen::RSRenderNode* node, void* ohCanvasPtr);

private:
    static ArkUI_NativeNodeAPI_1* GetNDKNodeApi();
    static bool CheckRenderNode(const CApiOhRender* node, const char* funcName);
    static bool CheckInvalidateProperty(const CApiOhRender* node, const char* funcName);
    static void LogRenderNodeError(const char* funcName, int32_t errorCode);
    static bool enableCAPI_;

    KeelsNapiOhRender() = default;
    ~KeelsNapiOhRender() = default;

    napi_env nodeEnv = nullptr;
    napi_ref rootRenderNodeRef = nullptr;
    napi_ref nodeConstructorRef = nullptr;
    napi_ref nodeModifyInstRef = nullptr;

    ArkUI_NodeContentHandle rootContentHandle = nullptr;
    ArkUI_NodeHandle rootCustomNode = nullptr;
    CApiOhRender* rootRenderC = nullptr;
};
} // namespace Keels::Ace::Platform
#endif // FOUNDATION_ACE_ADAPTER_OHOS_KEELS_ENTRANCE_OHRENDER_NAPI_OHRENDER_H

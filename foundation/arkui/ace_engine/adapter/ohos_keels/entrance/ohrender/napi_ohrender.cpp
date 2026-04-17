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
#include "napi_ohrender.h"

#include <cstddef>
#include <native_drawing/drawing_record_cmd.h>
#include <native_drawing/drawing_canvas.h>
#include <unistd.h>
#include "base/log/log.h"
#include "capi_ohrender.h"
#include "virtual_rs_window.h"
#include "foundation/appframework/arkui/uicontent/ui_content.h"

extern std::thread::id g_mainThreadId;

namespace Keels::Ace {
void OhosSetLocal();
}

namespace Keels::Ace::Platform {

bool KeelsNapiOhRender::enableCAPI_ = false;

KeelsNapiOhRender& KeelsNapiOhRender::GetInstance()
{
    static KeelsNapiOhRender instance;
    return instance;
}

ArkUI_NativeNodeAPI_1* KeelsNapiOhRender::GetNDKNodeApi()
{
    static ArkUI_NativeNodeAPI_1* api = nullptr;
    if (api == nullptr) {
        OH_ArkUI_GetModuleInterface(ARKUI_NATIVE_NODE, ArkUI_NativeNodeAPI_1, api);
    }
    return api;
}

bool KeelsNapiOhRender::CheckRenderNode(const CApiOhRender* node, const char* funcName)
{
    if (node != nullptr && node->renderNode != nullptr) {
        return true;
    }
    LOGE("%{public}s failed, render node is null", funcName);
    return false;
}

bool KeelsNapiOhRender::CheckInvalidateProperty(const CApiOhRender* node, const char* funcName)
{
    if (CheckRenderNode(node, funcName) && node->invalidateProperty != nullptr) {
        return true;
    }
    LOGE("%{public}s failed, invalidateProperty is null", funcName);
    return false;
}

void KeelsNapiOhRender::LogRenderNodeError(const char* funcName, int32_t errorCode)
{
    if (errorCode != ARKUI_ERROR_CODE_NO_ERROR) {
        LOGE("%{public}s failed, errorcode = %{public}d", funcName, errorCode);
    }
}

napi_value KeelsNapiOhRender::Init(napi_env env, napi_callback_info info)
{
    constexpr int ARGS = 3;
    size_t argc = ARGS;
    napi_value argv[ARGS];
    napi_status status;

    auto& instance = GetInstance();
    instance.enableCAPI_ = false;
    if (instance.nodeEnv && instance.rootRenderNodeRef) {
        napi_delete_reference(instance.nodeEnv, instance.rootRenderNodeRef);
        instance.rootRenderNodeRef = nullptr;
    }
    if (instance.nodeEnv && instance.nodeConstructorRef) {
        napi_delete_reference(instance.nodeEnv, instance.nodeConstructorRef);
        instance.nodeConstructorRef = nullptr;
    }
    if (instance.nodeEnv && instance.nodeModifyInstRef) {
        napi_delete_reference(instance.nodeEnv, instance.nodeModifyInstRef);
        instance.nodeModifyInstRef = nullptr;
    }
    instance.nodeEnv = env;

    status = napi_get_cb_info(env, info, &argc, argv, nullptr, nullptr);
    if (status != napi_ok || argc < ARGS) {
        napi_throw_type_error(env, nullptr, "Expected 2 argument");
        return nullptr;
    }

    status = napi_create_reference(env, argv[0], 1, &instance.rootRenderNodeRef);
    if (status != napi_ok) {
        LOGE("createRef for rootRenderNode failed, status = %{public}d", status);
        return nullptr;
    }

    status = napi_create_reference(env, argv[1], 1, &instance.nodeConstructorRef);
    if (status != napi_ok) {
        LOGE("createRef for nodeConstructorRef failed, status = %{public}d", status);
        return nullptr;
    }

    napi_value modifyInst;
    status = napi_new_instance(env, argv[2], 0, nullptr, &modifyInst);
    if (status != napi_ok) {
        LOGE("create NodeStatusModify instance failed, status=%{public}d", status);
        return nullptr;
    }

    status = napi_create_reference(env, modifyInst, 1, &instance.nodeModifyInstRef);
    if (status != napi_ok || instance.nodeModifyInstRef == nullptr) {
        LOGE("createRef for nodeModifyInstRef failed, status = %{public}d", status);
        return nullptr;
    }

    LOGI("KeelsNapiOhRenderInit successfully.");
    return nullptr;
}

napi_value KeelsNapiOhRender::InitC(napi_env env, napi_callback_info info)
{
    constexpr int ARGS = 5;
    size_t argc = ARGS;
    napi_value argv[ARGS];

    napi_get_cb_info(env, info, &argc, argv, nullptr, nullptr);

    auto& instance = GetInstance();
    instance.enableCAPI_ = true;

    auto errCode = OH_ArkUI_GetNodeContentFromNapiValue(env, argv[0], &(instance.rootContentHandle));
    if (errCode != ARKUI_ERROR_CODE_NO_ERROR) {
        LOGE("OH_ArkUI_GetNodeContentFromNapiValue, error code = %{public}d", errCode);
        return nullptr;
    }

    instance.rootRenderC = new CApiOhRender;
    instance.rootCustomNode = GetNDKNodeApi()->createNode(ARKUI_NODE_CUSTOM);
    instance.rootRenderC->renderNode = OH_ArkUI_RenderNodeUtils_CreateNode();
    instance.rootRenderC->modifier = OH_ArkUI_RenderNodeUtils_CreateContentModifier();
    instance.rootRenderC->invalidateProperty = OH_ArkUI_RenderNodeUtils_CreateColorProperty(0);

    if (instance.rootContentHandle == nullptr || instance.rootCustomNode == nullptr ||
        instance.rootRenderC->renderNode == nullptr || instance.rootRenderC->modifier == nullptr ||
        instance.rootRenderC->invalidateProperty == nullptr) {
        LOGE("Create CAPI Root Node Failed");
        return nullptr;
    }

    double widthVp = 0.0, heightVp = 0.0, widthPx = 0.0, heightPx = 0.0;
    napi_get_value_double(env, argv[1], &widthVp);
    napi_get_value_double(env, argv[2], &heightVp);
    napi_get_value_double(env, argv[3], &widthPx);
    napi_get_value_double(env, argv[4], &heightPx);

    LOGI("InitC widthVp=%{public}lf, heightVp=%{public}lf, widthPx=%{public}lf, height=%{public}lf", widthVp, heightVp,
        widthPx, heightPx);

    ArkUI_NumberValue widthValue;
    widthValue.f32 = widthVp;
    ArkUI_AttributeItem widthItem = { &widthValue, 1 };
    GetNDKNodeApi()->setAttribute(instance.rootCustomNode, NODE_WIDTH, &widthItem);

    ArkUI_NumberValue heightValue;
    heightValue.f32 = heightVp;
    ArkUI_AttributeItem heightItem = { &heightValue, 1 };
    GetNDKNodeApi()->setAttribute(instance.rootCustomNode, NODE_HEIGHT, &heightItem);

    OH_ArkUI_RenderNodeUtils_SetSize(instance.rootRenderC->renderNode, (int32_t)widthPx, (int32_t)heightPx);
    OH_ArkUI_RenderNodeUtils_SetPosition(instance.rootRenderC->renderNode, 0, 0);
    OH_ArkUI_RenderNodeUtils_SetDrawRegion(instance.rootRenderC->renderNode, 0, 0, widthPx, heightPx);
    OH_ArkUI_RenderNodeUtils_SetClipToFrame(instance.rootRenderC->renderNode, 0);

    auto onDrawCallBack = [](ArkUI_DrawContext* context, void* userData) {
        auto* canvas1 = OH_ArkUI_DrawContext_GetCanvas(context);
        OH_Drawing_Canvas* canvas = reinterpret_cast<OH_Drawing_Canvas*>(canvas1);
        (void)canvas;
    };

    OH_ArkUI_RenderNodeUtils_AttachContentModifier(instance.rootRenderC->renderNode, instance.rootRenderC->modifier);
    OH_ArkUI_RenderNodeUtils_AttachColorProperty(
        instance.rootRenderC->modifier, instance.rootRenderC->invalidateProperty);
    OH_ArkUI_RenderNodeUtils_SetContentModifierOnDraw(
        instance.rootRenderC->modifier, &(instance.rootRenderC), onDrawCallBack);

    errCode = static_cast<ArkUI_ErrorCode>(
        OH_ArkUI_RenderNodeUtils_AddRenderNode(instance.rootCustomNode, instance.rootRenderC->renderNode));

    if (errCode != ARKUI_ERROR_CODE_NO_ERROR) {
        LOGE("OH_ArkUI_RenderNodeUtils_AddRenderNode, error code = %{public}d", errCode);
        return nullptr;
    }

    errCode =
        static_cast<ArkUI_ErrorCode>(OH_ArkUI_NodeContent_AddNode(instance.rootContentHandle, instance.rootCustomNode));
    if (errCode != ARKUI_ERROR_CODE_NO_ERROR) {
        LOGE("OH_ArkUI_NodeContent_AddNode, error code = %{public}d", errCode);
        return nullptr;
    }

    return nullptr;
}

napi_value KeelsNapiOhRender::DisposeC(napi_env env, napi_callback_info info)
{
    auto& instance = GetInstance();
    instance.enableCAPI_ = false;
    if (instance.rootContentHandle != nullptr && instance.rootCustomNode != nullptr)
        OH_ArkUI_NodeContent_RemoveNode(instance.rootContentHandle, instance.rootCustomNode);

    if (instance.rootCustomNode != nullptr && instance.rootRenderC != nullptr &&
        instance.rootRenderC->renderNode != nullptr) {
        OH_ArkUI_RenderNodeUtils_RemoveRenderNode(instance.rootCustomNode, instance.rootRenderC->renderNode);
    }

    if (instance.rootRenderC != nullptr && instance.rootRenderC->modifier != nullptr) {
        OH_ArkUI_RenderNodeUtils_DisposeContentModifier(instance.rootRenderC->modifier);
    }

    if (instance.rootRenderC != nullptr && instance.rootRenderC->invalidateProperty != nullptr) {
        OH_ArkUI_RenderNodeUtils_DisposeColorProperty(instance.rootRenderC->invalidateProperty);
    }

    if (instance.rootRenderC != nullptr && instance.rootRenderC->renderNode != nullptr) {
        OH_ArkUI_RenderNodeUtils_DisposeNode(instance.rootRenderC->renderNode);
    }

    instance.rootContentHandle = nullptr;
    instance.rootCustomNode = nullptr;
    if (instance.rootRenderC) {
        instance.rootRenderC->renderNode = nullptr;
        instance.rootRenderC->modifier = nullptr;
        instance.rootRenderC->invalidateProperty = nullptr;
        delete instance.rootRenderC;
        instance.rootRenderC = nullptr;
    }
    return nullptr;
}

void KeelsNapiOhRender::MountingNode(void* node, uint64_t width, uint64_t height, float density)
{
    g_mainThreadId = std::this_thread::get_id();
    auto oldWindow = Rosen::Window::FindWindow("keels.ohos.render");
    if (oldWindow) {
        LOGI("Destroy stale ohrender window before recreate.");
        oldWindow->Destroy();
    }
    OhosSetLocal();
    std::shared_ptr<Keels::Rosen::Window> ohosWindow = nullptr;
    ohosWindow = Rosen::Window::Create("keels.ohos.render", 0);
    ohosWindow->SetUIContent("EntryView", false, nullptr, false);
    ohosWindow->CreateSurfaceNode(nullptr);
    ohosWindow->NotifySurfaceChanged(width, height, density);

    ohosWindow->GetUIContent()->MountThirdPartyUIRoot(node);
}

napi_value KeelsNapiOhRender::NativeCanvasRenderNodeDraw(napi_env env, napi_callback_info info)
{
    size_t argc = 2;
    napi_value argv[2];
    napi_status status;

    status = napi_get_cb_info(env, info, &argc, argv, nullptr, nullptr);
    if (status != napi_ok || argc < 2) {
        napi_throw_type_error(env, nullptr, "Expected 2 arguments: canvas, nodeId");
        return nullptr;
    }

    void* canvasPtr = nullptr;
    napi_unwrap(env, argv[0], &canvasPtr);

    void* rsNodePtr = nullptr;
    napi_value napi_ptr = nullptr;
    status = napi_get_named_property(env, argv[1], "RsRenderNodePtr", &napi_ptr);
    if (status != napi_ok || napi_ptr == nullptr) {
        LOGE("get RsRenderNodePtr failed, status = %{public}d", status);
        return nullptr;
    }

    status = napi_get_value_external(env, napi_ptr, &rsNodePtr);
    if (status != napi_ok || rsNodePtr == nullptr) {
        LOGE("get napi_get_value_external failed, status = %{public}d", status);
        return nullptr;
    }

    GetInstance().PlaybackDrawCmdListOnCanvas(reinterpret_cast<Keels::Rosen::RSRenderNode*>(rsNodePtr), canvasPtr);
    return nullptr;
}

napi_value KeelsNapiOhRender::GetRenderNodeValue(napi_ref ref)
{
    if (!ref || !nodeEnv)
        return nullptr;
    napi_value val = nullptr;
    napi_get_reference_value(nodeEnv, ref, &val);
    return val;
}

napi_ref KeelsNapiOhRender::GetRootRenderNodeRef()
{
    // rootRenderNodeRef is already a napi_ref, increase refcount and return a new ref
    napi_value root = nullptr;
    napi_status status = napi_get_reference_value(nodeEnv, rootRenderNodeRef, &root);
    if (status != napi_ok || root == nullptr) {
        LOGE("get rootRenderNode failed, status=%{public}d", status);
        return nullptr;
    }
    napi_ref ref = nullptr;
    napi_create_reference(nodeEnv, root, 1, &ref);
    return ref;
}

CApiOhRender* KeelsNapiOhRender::GetRootRenderNodeC()
{
    return rootRenderC;
}

napi_ref KeelsNapiOhRender::CreateCanvasRenderNode(void* rsnode)
{
    napi_value constructor;
    napi_status status = napi_get_reference_value(nodeEnv, nodeConstructorRef, &constructor);
    if (status != napi_ok) {
        LOGE("get nodeConstructorRef failed, status=%{public}d", status);
        return nullptr;
    }
    napi_value jsNode = nullptr;
    status = napi_new_instance(nodeEnv, constructor, 0, nullptr, &jsNode);
    if (status != napi_ok || jsNode == nullptr) {
        LOGE("create CanvasRenderNode failed, status=%{public}d", status);
        return nullptr;
    }
    napi_value napi_ptr = nullptr;
    status = napi_create_external(nodeEnv, rsnode, nullptr, nullptr, &napi_ptr);
    if (status != napi_ok || napi_ptr == nullptr) {
        LOGE("napi_create_external failed, status=%{public}d", status);
        return nullptr;
    }
    status = napi_set_named_property(nodeEnv, jsNode, "RsRenderNodePtr", napi_ptr);
    if (status != napi_ok) {
        LOGE("Set RsRenderNodePtr Property failed, status=%{public}d", status);
        return nullptr;
    }
    // Set pivot to {x:0, y:0}
    napi_value napi_zero, pivot;
    napi_get_named_property(nodeEnv, jsNode, "pivot", &pivot);
    napi_create_double(nodeEnv, 0.0, &napi_zero);
    napi_set_named_property(nodeEnv, pivot, "x", napi_zero);
    napi_set_named_property(nodeEnv, pivot, "y", napi_zero);
    napi_set_named_property(nodeEnv, jsNode, "pivot", pivot);
    // Create persistent reference
    napi_ref ref = nullptr;
    napi_create_reference(nodeEnv, jsNode, 1, &ref);
    LOGI("create CanvasRenderNode success (napi_ref)");
    return ref;
}

CApiOhRender* KeelsNapiOhRender::CreateCanvasRenderNodeC(void* rsnode)
{
    auto render = new CApiOhRender;
    render->renderNode = OH_ArkUI_RenderNodeUtils_CreateNode();
    render->modifier = OH_ArkUI_RenderNodeUtils_CreateContentModifier();
    render->invalidateProperty = OH_ArkUI_RenderNodeUtils_CreateColorProperty(0);
    OH_ArkUI_RenderNodeUtils_AttachContentModifier(render->renderNode, render->modifier);
    OH_ArkUI_RenderNodeUtils_AttachColorProperty(render->modifier, render->invalidateProperty);

    auto onDrawCallBack = [](ArkUI_DrawContext* context, void* userData) {
        auto* canvas1 = OH_ArkUI_DrawContext_GetCanvas(context);
        OH_Drawing_Canvas* canvas = reinterpret_cast<OH_Drawing_Canvas*>(canvas1);
        if (userData != nullptr) {
            GetInstance().PlaybackDrawCmdListOnCanvas(reinterpret_cast<Keels::Rosen::RSRenderNode*>(userData), canvas);
        }
    };

    OH_ArkUI_RenderNodeUtils_SetContentModifierOnDraw(render->modifier, rsnode, onDrawCallBack);

    OH_ArkUI_RenderNodeUtils_SetClipToFrame(render->renderNode, 0);
    OH_ArkUI_RenderNodeUtils_SetSize(render->renderNode, 1, 1);

    return render;
}

void KeelsNapiOhRender::AddRenderNodeChild(napi_ref parentRef, napi_ref childRef)
{
    if (!childRef || !nodeEnv) {
        LOGE("AddRenderNodeChild failed, childRef or nodeEnv is null");
        return;
    }

    napi_value child = GetRenderNodeValue(childRef);
    napi_value parent = nullptr;
    if (parentRef) {
        parent = GetRenderNodeValue(parentRef);
    }
    if (parent == nullptr) {
        napi_get_reference_value(nodeEnv, rootRenderNodeRef, &parent);
    }
    if (!child || !parent) {
        LOGE("AddRenderNodeChild failed, child or parent is null");
        return;
    }

    napi_value modifyInst = nullptr;
    napi_get_reference_value(nodeEnv, nodeModifyInstRef, &modifyInst);
    if (!modifyInst) {
        LOGE("AddRenderNodeChild failed, modifyInst is null");
        return;
    }

    napi_value addChildFunc;
    napi_get_named_property(nodeEnv, modifyInst, "addChild", &addChildFunc);
    const napi_value args[2] = { parent, child };
    napi_status status = napi_call_function(nodeEnv, modifyInst, addChildFunc, 2, args, nullptr);
    if (status != napi_ok) {
        LOGE("call addChild failed, status=%{public}d", status);
    }
}

void KeelsNapiOhRender::AddRenderNodeChildC(CApiOhRender* parent, CApiOhRender* child)
{
    if (parent == nullptr) {
        parent = GetRootRenderNodeC();
    }
    if (!CheckRenderNode(child, "AddRenderNodeChildC")) {
        return;
    }
    auto errorCode = OH_ArkUI_RenderNodeUtils_AddChild(parent->renderNode, child->renderNode);
    LogRenderNodeError("OH_ArkUI_RenderNodeUtils_AddChild", errorCode);
}

void KeelsNapiOhRender::RemoveRenderNodeChild(napi_ref parentRef, napi_ref childRef)
{
    if (!childRef || !parentRef || !nodeEnv) {
        LOGE("RemoveRenderNodeChild failed, childRef or parentRef or nodeEnv is null");
        return;
    }

    napi_value child = GetRenderNodeValue(childRef);
    napi_value parent = GetRenderNodeValue(parentRef);
    if (!child || !parent) {
        LOGE("RemoveRenderNodeChild failed, child or parent is null");
        return;
    }

    napi_value modifyInst = nullptr;
    napi_get_reference_value(nodeEnv, nodeModifyInstRef, &modifyInst);
    if (!modifyInst) {
        LOGE("RemoveRenderNodeChild failed, modifyInst is null");
        return;
    }

    napi_value removeChildFunc;
    napi_status status = napi_get_named_property(nodeEnv, modifyInst, "removeChild", &removeChildFunc);
    if (status != napi_ok) {
        LOGE("RemoveRenderNodeChild failed, get removeChild failed, status=%{public}d", status);
        return;
    }

    const napi_value args[2] = { parent, child };
    status = napi_call_function(nodeEnv, modifyInst, removeChildFunc, 2, args, nullptr);
    if (status != napi_ok) {
        LOGE("RemoveRenderNodeChild failed, call removeChild failed, status=%{public}d", status);
        return;
    }
}

void KeelsNapiOhRender::RemoveRenderNodeChildC(CApiOhRender* parent, CApiOhRender* child)
{
    if (!CheckRenderNode(parent, "RemoveRenderNodeChildC") || !CheckRenderNode(child, "RemoveRenderNodeChildC")) {
        return;
    }
    auto errorCode = OH_ArkUI_RenderNodeUtils_RemoveChild(parent->renderNode, child->renderNode);
    LogRenderNodeError("OH_ArkUI_RenderNodeUtils_RemoveChild", errorCode);
}

void KeelsNapiOhRender::ReleaseRenderNodeRef(napi_ref ref)
{
    if (ref && nodeEnv) {
        napi_delete_reference(nodeEnv, ref);
    }
}

void KeelsNapiOhRender::ReleaseRenderNodeC(CApiOhRender* node)
{
    if (node == nullptr) {
        return;
    }

    if (node == rootRenderC) {
        if (rootCustomNode != nullptr && node->renderNode != nullptr) {
            auto errorCode = OH_ArkUI_RenderNodeUtils_RemoveRenderNode(rootCustomNode, node->renderNode);
            LogRenderNodeError("OH_ArkUI_RenderNodeUtils_RemoveRenderNode", errorCode);
        }
        rootRenderC = nullptr;
    }

    if (node->invalidateProperty != nullptr) {
        OH_ArkUI_RenderNodeUtils_DisposeColorProperty(node->invalidateProperty);
        node->invalidateProperty = nullptr;
    }
    if (node->modifier != nullptr) {
        OH_ArkUI_RenderNodeUtils_DisposeContentModifier(node->modifier);
        node->modifier = nullptr;
    }
    if (node->renderNode != nullptr) {
        auto errorCode = OH_ArkUI_RenderNodeUtils_DisposeNode(node->renderNode);
        LogRenderNodeError("OH_ArkUI_RenderNodeUtils_DisposeNode", errorCode);
        node->renderNode = nullptr;
    }
    delete node;
}

void KeelsNapiOhRender::SyncNodeBounds(napi_ref nodeRef, float x, float y, float w, float h)
{
    if (!nodeRef || !nodeEnv) {
        LOGE("SyncNodeBounds failed, nodeRef or nodeEnv is null");
        return;
    }

    napi_value node = GetRenderNodeValue(nodeRef);
    if (!node) {
        LOGE("SyncNodeBounds failed, node is null");
        return;
    }

    napi_value modifyInst = nullptr;
    napi_get_reference_value(nodeEnv, nodeModifyInstRef, &modifyInst);
    if (!modifyInst) {
        LOGE("SyncNodeBounds failed, modifyInst is null");
        return;
    }

    // Set position via NodeStatusModify.setPosition(node, x, y)
    napi_value setPosFunc;
    if (napi_get_named_property(nodeEnv, modifyInst, "setPosition", &setPosFunc) == napi_ok) {
        napi_value napi_x, napi_y;
        napi_create_double(nodeEnv, (double)x, &napi_x);
        napi_create_double(nodeEnv, (double)y, &napi_y);
        const napi_value posArgs[3] = { node, napi_x, napi_y };
        napi_call_function(nodeEnv, modifyInst, setPosFunc, 3, posArgs, nullptr);
    }
    // Set size via NodeStatusModify.setSize(node, w, h)
    napi_value setSizeFunc;
    if (napi_get_named_property(nodeEnv, modifyInst, "setSize", &setSizeFunc) == napi_ok) {
        napi_value napi_w, napi_h;
        napi_create_double(nodeEnv, (double)w, &napi_w);
        napi_create_double(nodeEnv, (double)h, &napi_h);
        const napi_value sizeArgs[3] = { node, napi_w, napi_h };
        napi_call_function(nodeEnv, modifyInst, setSizeFunc, 3, sizeArgs, nullptr);
    }
}

void KeelsNapiOhRender::SyncNodeBoundsC(CApiOhRender* node, float x, float y, float w, float h)
{
    if (!CheckRenderNode(node, "SyncNodeBoundsC")) {
        return;
    }
    LogRenderNodeError("OH_ArkUI_RenderNodeUtils_SetPosition",
        OH_ArkUI_RenderNodeUtils_SetPosition(node->renderNode, static_cast<int32_t>(x), static_cast<int32_t>(y)));
    LogRenderNodeError("OH_ArkUI_RenderNodeUtils_SetSize",
        OH_ArkUI_RenderNodeUtils_SetSize(node->renderNode, static_cast<int32_t>(w), static_cast<int32_t>(h)));
    LogRenderNodeError(
        "OH_ArkUI_RenderNodeUtils_SetDrawRegion", OH_ArkUI_RenderNodeUtils_SetDrawRegion(node->renderNode, x, y, w, h));
}

void KeelsNapiOhRender::SyncNodeAlpha(napi_ref nodeRef, float alpha)
{
    if (!nodeRef || !nodeEnv) {
        LOGE("SyncNodeAlpha failed, nodeRef or nodeEnv is null");
        return;
    }
    napi_value node = GetRenderNodeValue(nodeRef);
    if (!node) {
        LOGE("SyncNodeAlpha failed, node is null");
        return;
    }
    // Set opacity property directly on ArkTS RenderNode
    napi_value napi_alpha;
    napi_create_double(nodeEnv, (double)alpha, &napi_alpha);
    napi_set_named_property(nodeEnv, node, "opacity", napi_alpha);
}

void KeelsNapiOhRender::SyncNodeAlphaC(CApiOhRender* node, float alpha)
{
    if (!CheckRenderNode(node, "SyncNodeAlphaC")) {
        return;
    }
    LogRenderNodeError(
        "OH_ArkUI_RenderNodeUtils_SetOpacity", OH_ArkUI_RenderNodeUtils_SetOpacity(node->renderNode, alpha));
}

void KeelsNapiOhRender::SyncNodeScale(napi_ref nodeRef, float scaleX, float scaleY)
{
    if (!nodeRef || !nodeEnv) {
        LOGE("SyncNodeAlpha failed, nodeRef or nodeEnv is null");
        return;
    }
    napi_value node = GetRenderNodeValue(nodeRef);
    if (!node) {
        LOGE("SyncNodeScale failed, node is null");
        return;
    }

    napi_value scale;
    napi_create_object(nodeEnv, &scale);
    napi_value napi_x, napi_y;
    napi_create_double(nodeEnv, (double)scaleX, &napi_x);
    napi_create_double(nodeEnv, (double)scaleY, &napi_y);
    napi_set_named_property(nodeEnv, scale, "x", napi_x);
    napi_set_named_property(nodeEnv, scale, "y", napi_y);
    napi_set_named_property(nodeEnv, node, "scale", scale);
}

void KeelsNapiOhRender::SyncNodeScaleC(CApiOhRender* node, float scaleX, float scaleY)
{
    if (!CheckRenderNode(node, "SyncNodeScaleC")) {
        return;
    }
    LogRenderNodeError(
        "OH_ArkUI_RenderNodeUtils_SetScale", OH_ArkUI_RenderNodeUtils_SetScale(node->renderNode, scaleX, scaleY));
}

void KeelsNapiOhRender::SyncNodeRotation(napi_ref nodeRef, float rotationX, float rotationY, float rotationZ)
{
    if (!nodeRef || !nodeEnv) {
        LOGE("SyncNodeRotation failed, nodeRef or nodeEnv is null");
        return;
    }
    napi_value node = GetRenderNodeValue(nodeRef);
    if (!node) {
        LOGE("SyncNodeRotation failed, node is null");
        return;
    }

    napi_value rotation;
    napi_create_object(nodeEnv, &rotation);
    napi_value rx, ry, rz;
    napi_create_double(nodeEnv, (double)rotationX, &rx);
    napi_create_double(nodeEnv, (double)rotationY, &ry);
    napi_create_double(nodeEnv, (double)rotationZ, &rz);
    napi_set_named_property(nodeEnv, rotation, "x", rx);
    napi_set_named_property(nodeEnv, rotation, "y", ry);
    napi_set_named_property(nodeEnv, rotation, "z", rz);
    napi_set_named_property(nodeEnv, node, "rotation", rotation);
}

void KeelsNapiOhRender::SyncNodeRotationC(CApiOhRender* node, float rotationX, float rotationY, float rotationZ)
{
    if (!CheckRenderNode(node, "SyncNodeRotationC")) {
        return;
    }
    LogRenderNodeError("OH_ArkUI_RenderNodeUtils_SetRotation",
        OH_ArkUI_RenderNodeUtils_SetRotation(node->renderNode, rotationX, rotationY, rotationZ));
}

void KeelsNapiOhRender::SyncNodeTranslation(napi_ref nodeRef, float translateX, float translateY)
{
    if (!nodeRef || !nodeEnv) {
        LOGE("SyncNodeTranslation failed, nodeRef or nodeEnv is null");
        return;
    }
    napi_value node = GetRenderNodeValue(nodeRef);
    if (!node) {
        LOGE("SyncNodeTranslation failed, node is null");
        return;
    }

    napi_value translation;
    napi_create_object(nodeEnv, &translation);
    napi_value tx, ty;
    napi_create_double(nodeEnv, (double)translateX, &tx);
    napi_create_double(nodeEnv, (double)translateY, &ty);
    napi_set_named_property(nodeEnv, translation, "x", tx);
    napi_set_named_property(nodeEnv, translation, "y", ty);
    napi_set_named_property(nodeEnv, node, "translation", translation);
}

void KeelsNapiOhRender::SyncNodeTranslationC(CApiOhRender* node, float translateX, float translateY)
{
    if (!CheckRenderNode(node, "SyncNodeTranslationC")) {
        return;
    }
    LogRenderNodeError("OH_ArkUI_RenderNodeUtils_SetTranslation",
        OH_ArkUI_RenderNodeUtils_SetTranslation(node->renderNode, translateX, translateY));
}

void KeelsNapiOhRender::SyncNodePivot(napi_ref nodeRef, float pivotX, float pivotY)
{
    if (!nodeRef || !nodeEnv) {
        LOGE("SyncNodePivot failed, nodeRef or nodeEnv is null");
        return;
    }
    napi_value node = GetRenderNodeValue(nodeRef);
    if (!node) {
        LOGE("SyncNodePivot failed, node is null");
        return;
    }

    napi_value pivot;
    napi_create_object(nodeEnv, &pivot);
    napi_value px, py;
    napi_create_double(nodeEnv, (double)pivotX, &px);
    napi_create_double(nodeEnv, (double)pivotY, &py);
    napi_set_named_property(nodeEnv, pivot, "x", px);
    napi_set_named_property(nodeEnv, pivot, "y", py);
    napi_set_named_property(nodeEnv, node, "pivot", pivot);
}

void KeelsNapiOhRender::SyncNodePivotC(CApiOhRender* node, float pivotX, float pivotY)
{
    if (!CheckRenderNode(node, "SyncNodePivotC")) {
        return;
    }
    LogRenderNodeError(
        "OH_ArkUI_RenderNodeUtils_SetPivot", OH_ArkUI_RenderNodeUtils_SetPivot(node->renderNode, pivotX, pivotY));
}

void KeelsNapiOhRender::SyncNodeClipToFrame(napi_ref nodeRef, bool clipToFrame)
{
    if (!nodeRef || !nodeEnv) {
        LOGE("SyncNodeClipToFrame failed, nodeRef or nodeEnv is null");
        return;
    }
    napi_value node = GetRenderNodeValue(nodeRef);
    if (!node) {
        LOGE("SyncNodeClipToFrame failed, node is null");
        return;
    }

    napi_value val;
    napi_get_boolean(nodeEnv, clipToFrame, &val);
    napi_set_named_property(nodeEnv, node, "clipToFrame", val);
}

void KeelsNapiOhRender::SyncNodeClipToFrameC(CApiOhRender* node, bool clipToFrame)
{
    if (!CheckRenderNode(node, "SyncNodeClipToFrameC")) {
        return;
    }
    LogRenderNodeError("OH_ArkUI_RenderNodeUtils_SetClipToFrame",
        OH_ArkUI_RenderNodeUtils_SetClipToFrame(node->renderNode, clipToFrame ? 1 : 0));
}

void KeelsNapiOhRender::SyncNodeClipToBounds(napi_ref nodeRef, bool clipToBounds)
{
    // ArkTS RenderNode: clipToFrame covers this case
    SyncNodeClipToFrame(nodeRef, clipToBounds);
}

void KeelsNapiOhRender::SyncNodeClipToBoundsC(CApiOhRender* node, bool clipToBounds)
{
    if (!CheckRenderNode(node, "SyncNodeClipToBoundsC")) {
        return;
    }
    LogRenderNodeError("OH_ArkUI_RenderNodeUtils_SetClipToBounds",
        OH_ArkUI_RenderNodeUtils_SetClipToBounds(node->renderNode, clipToBounds ? 1 : 0));
}

void KeelsNapiOhRender::SyncNodeBackgroundColor(napi_ref nodeRef, uint32_t color)
{
    if (!nodeRef || !nodeEnv) {
        LOGE("SyncNodeBackgroundColor failed, nodeRef or nodeEnv is null");
        return;
    }
    napi_value node = GetRenderNodeValue(nodeRef);
    if (!node) {
        LOGE("SyncNodeBackgroundColor failed, node is null");
        return;
    }

    napi_value napi_color;
    napi_create_uint32(nodeEnv, color, &napi_color);
    napi_set_named_property(nodeEnv, node, "backgroundColor", napi_color);
}

void KeelsNapiOhRender::SyncNodeBackgroundColorC(CApiOhRender* node, uint32_t color)
{
    if (!CheckRenderNode(node, "SyncNodeBackgroundColorC")) {
        return;
    }
    LogRenderNodeError("OH_ArkUI_RenderNodeUtils_SetBackgroundColor",
        OH_ArkUI_RenderNodeUtils_SetBackgroundColor(node->renderNode, color));
}

void KeelsNapiOhRender::InvalidateRenderNode(napi_ref nodeRef)
{
    if (!nodeRef || !nodeEnv)
        return;
    napi_value node = GetRenderNodeValue(nodeRef);
    if (!node)
        return;

    napi_value invalidateFunc;
    napi_status status = napi_get_named_property(nodeEnv, node, "invalidate", &invalidateFunc);
    if (status == napi_ok) {
        napi_call_function(nodeEnv, node, invalidateFunc, 0, nullptr, nullptr);
    }
}

void KeelsNapiOhRender::InvalidateRenderNodeC(CApiOhRender* node)
{
    if (!CheckInvalidateProperty(node, "InvalidateRenderNodeC")) {
        return;
    }
    node->invalidatePropertyValue ^= 1U;
    LogRenderNodeError("OH_ArkUI_RenderNodeUtils_SetColorPropertyValue",
        OH_ArkUI_RenderNodeUtils_SetColorPropertyValue(node->invalidateProperty, node->invalidatePropertyValue));
}

// ========================================================================
// SyncModifierToOHNode — Central dispatcher for modifier → OH node sync
// ========================================================================
//
// Called from RSNodeCommandHelper::AddModifier and UpdateModifier.
// Extracts the property value from the modifier and calls the corresponding
// Keels sync function to update the ArkTS RenderNode.
//
// For property-type modifiers (type < CUSTOM), we extract the typed value.
// For draw-cmd-list modifiers (CONTENT_STYLE, etc.), we call invalidate.
// ========================================================================
void KeelsNapiOhRender::SyncModifierToOHNode(napi_ref nodeRef, const std::shared_ptr<Rosen::RSRenderModifier>& modifier)
{
    if (!nodeRef || !modifier) {
        return;
    }

    Rosen::RSModifierType type = modifier->GetType();

    switch (type) {
        case Rosen::RSModifierType::BOUNDS: {
            // Bounds property is Vector4f {x, y, w, h}
            auto prop = modifier->GetProperty();
            if (!prop)
                break;
            auto typedProp = std::static_pointer_cast<Rosen::RSRenderAnimatableProperty<Rosen::Vector4f>>(prop);
            if (!typedProp)
                break;
            const auto& bounds = typedProp->Get();
            SyncNodeBounds(nodeRef, bounds.x_, bounds.y_, bounds.z_, bounds.w_);
            break;
        }
        case Rosen::RSModifierType::FRAME: {
            // Frame is also Vector4f {x, y, w, h}
            auto prop = modifier->GetProperty();
            if (!prop)
                break;
            auto typedProp = std::static_pointer_cast<Rosen::RSRenderAnimatableProperty<Rosen::Vector4f>>(prop);
            if (!typedProp)
                break;
            const auto& frame = typedProp->Get();
            SyncNodeBounds(nodeRef, frame.x_, frame.y_, frame.z_, frame.w_);
            break;
        }
        case Rosen::RSModifierType::ALPHA: {
            auto prop = modifier->GetProperty();
            if (!prop)
                break;
            auto typedProp = std::static_pointer_cast<Rosen::RSRenderAnimatableProperty<float>>(prop);
            if (!typedProp)
                break;
            SyncNodeAlpha(nodeRef, typedProp->Get());
            break;
        }
        case Rosen::RSModifierType::SCALE: {
            // Scale is Vector2f {scaleX, scaleY}
            auto prop = modifier->GetProperty();
            if (!prop)
                break;
            auto typedProp = std::static_pointer_cast<Rosen::RSRenderAnimatableProperty<Rosen::Vector2f>>(prop);
            if (!typedProp)
                break;
            const auto& scale = typedProp->Get();
            SyncNodeScale(nodeRef, scale.x_, scale.y_);
            break;
        }
        case Rosen::RSModifierType::ROTATION: {
            // Rotation Z-axis, float
            auto prop = modifier->GetProperty();
            if (!prop)
                break;
            auto typedProp = std::static_pointer_cast<Rosen::RSRenderAnimatableProperty<float>>(prop);
            if (!typedProp)
                break;
            SyncNodeRotation(nodeRef, 0.0f, 0.0f, typedProp->Get());
            break;
        }
        case Rosen::RSModifierType::ROTATION_X: {
            auto prop = modifier->GetProperty();
            if (!prop)
                break;
            auto typedProp = std::static_pointer_cast<Rosen::RSRenderAnimatableProperty<float>>(prop);
            if (!typedProp)
                break;
            SyncNodeRotation(nodeRef, typedProp->Get(), 0.0f, 0.0f);
            break;
        }
        case Rosen::RSModifierType::ROTATION_Y: {
            auto prop = modifier->GetProperty();
            if (!prop)
                break;
            auto typedProp = std::static_pointer_cast<Rosen::RSRenderAnimatableProperty<float>>(prop);
            if (!typedProp)
                break;
            SyncNodeRotation(nodeRef, 0.0f, typedProp->Get(), 0.0f);
            break;
        }
        case Rosen::RSModifierType::TRANSLATE: {
            // Translate is Vector2f {tx, ty}
            auto prop = modifier->GetProperty();
            if (!prop)
                break;
            auto typedProp = std::static_pointer_cast<Rosen::RSRenderAnimatableProperty<Rosen::Vector2f>>(prop);
            if (!typedProp)
                break;
            const auto& translate = typedProp->Get();
            SyncNodeTranslation(nodeRef, translate.x_, translate.y_);
            break;
        }
        case Rosen::RSModifierType::PIVOT: {
            // Pivot is Vector2f {px, py}
            auto prop = modifier->GetProperty();
            if (!prop)
                break;
            auto typedProp = std::static_pointer_cast<Rosen::RSRenderAnimatableProperty<Rosen::Vector2f>>(prop);
            if (!typedProp)
                break;
            const auto& pivot = typedProp->Get();
            SyncNodePivot(nodeRef, pivot.x_, pivot.y_);
            break;
        }
        case Rosen::RSModifierType::CLIP_TO_FRAME: {
            auto prop = modifier->GetProperty();
            if (!prop)
                break;
            auto typedProp = std::static_pointer_cast<Rosen::RSRenderProperty<bool>>(prop);
            if (!typedProp)
                break;
            SyncNodeClipToFrame(nodeRef, typedProp->Get());
            break;
        }
        case Rosen::RSModifierType::CLIP_TO_BOUNDS: {
            auto prop = modifier->GetProperty();
            if (!prop)
                break;
            auto typedProp = std::static_pointer_cast<Rosen::RSRenderProperty<bool>>(prop);
            if (!typedProp)
                break;
            SyncNodeClipToBounds(nodeRef, typedProp->Get());
            break;
        }
        case Rosen::RSModifierType::BACKGROUND_COLOR: {
            auto prop = modifier->GetProperty();
            if (!prop)
                break;
            auto typedProp = std::static_pointer_cast<Rosen::RSRenderAnimatableProperty<Color>>(prop);
            if (!typedProp)
                break;
            const auto& color = typedProp->Get();
            // Convert Color to ARGB uint32
            uint32_t argb = color.AsArgbInt();
            SyncNodeBackgroundColor(nodeRef, argb);
            break;
        }

        // ===== DrawCmdList types: trigger invalidate on the ArkTS node =====
        case Rosen::RSModifierType::CONTENT_STYLE:
        case Rosen::RSModifierType::FOREGROUND_STYLE:
        case Rosen::RSModifierType::BACKGROUND_STYLE:
        case Rosen::RSModifierType::OVERLAY_STYLE:
        case Rosen::RSModifierType::CUSTOM:
        case Rosen::RSModifierType::EXTENDED:
        case Rosen::RSModifierType::TRANSITION: {
            InvalidateRenderNode(nodeRef);
            break;
        }

        default:
            // Other modifier types not yet synced — can be added incrementally
            break;
    }
}

void KeelsNapiOhRender::SyncModifierToOHNodeC(
    CApiOhRender* node, const std::shared_ptr<Rosen::RSRenderModifier>& modifier)
{
    if (!node || !modifier) {
        return;
    }

    Rosen::RSModifierType type = modifier->GetType();

    switch (type) {
        case Rosen::RSModifierType::BOUNDS: {
            auto prop = modifier->GetProperty();
            if (!prop)
                break;
            auto typedProp = std::static_pointer_cast<Rosen::RSRenderAnimatableProperty<Rosen::Vector4f>>(prop);
            if (!typedProp)
                break;
            const auto& bounds = typedProp->Get();
            SyncNodeBoundsC(node, bounds.x_, bounds.y_, bounds.z_, bounds.w_);
            break;
        }
        case Rosen::RSModifierType::FRAME: {
            auto prop = modifier->GetProperty();
            if (!prop)
                break;
            auto typedProp = std::static_pointer_cast<Rosen::RSRenderAnimatableProperty<Rosen::Vector4f>>(prop);
            if (!typedProp)
                break;
            const auto& frame = typedProp->Get();
            SyncNodeBoundsC(node, frame.x_, frame.y_, frame.z_, frame.w_);
            break;
        }
        case Rosen::RSModifierType::ALPHA: {
            auto prop = modifier->GetProperty();
            if (!prop)
                break;
            auto typedProp = std::static_pointer_cast<Rosen::RSRenderAnimatableProperty<float>>(prop);
            if (!typedProp)
                break;
            SyncNodeAlphaC(node, typedProp->Get());
            break;
        }
        case Rosen::RSModifierType::SCALE: {
            auto prop = modifier->GetProperty();
            if (!prop)
                break;
            auto typedProp = std::static_pointer_cast<Rosen::RSRenderAnimatableProperty<Rosen::Vector2f>>(prop);
            if (!typedProp)
                break;
            const auto& scale = typedProp->Get();
            SyncNodeScaleC(node, scale.x_, scale.y_);
            break;
        }
        case Rosen::RSModifierType::ROTATION: {
            auto prop = modifier->GetProperty();
            if (!prop)
                break;
            auto typedProp = std::static_pointer_cast<Rosen::RSRenderAnimatableProperty<float>>(prop);
            if (!typedProp)
                break;
            SyncNodeRotationC(node, 0.0f, 0.0f, typedProp->Get());
            break;
        }
        case Rosen::RSModifierType::ROTATION_X: {
            auto prop = modifier->GetProperty();
            if (!prop)
                break;
            auto typedProp = std::static_pointer_cast<Rosen::RSRenderAnimatableProperty<float>>(prop);
            if (!typedProp)
                break;
            SyncNodeRotationC(node, typedProp->Get(), 0.0f, 0.0f);
            break;
        }
        case Rosen::RSModifierType::ROTATION_Y: {
            auto prop = modifier->GetProperty();
            if (!prop)
                break;
            auto typedProp = std::static_pointer_cast<Rosen::RSRenderAnimatableProperty<float>>(prop);
            if (!typedProp)
                break;
            SyncNodeRotationC(node, 0.0f, typedProp->Get(), 0.0f);
            break;
        }
        case Rosen::RSModifierType::TRANSLATE: {
            auto prop = modifier->GetProperty();
            if (!prop)
                break;
            auto typedProp = std::static_pointer_cast<Rosen::RSRenderAnimatableProperty<Rosen::Vector2f>>(prop);
            if (!typedProp)
                break;
            const auto& translate = typedProp->Get();
            SyncNodeTranslationC(node, translate.x_, translate.y_);
            break;
        }
        case Rosen::RSModifierType::PIVOT: {
            auto prop = modifier->GetProperty();
            if (!prop)
                break;
            auto typedProp = std::static_pointer_cast<Rosen::RSRenderAnimatableProperty<Rosen::Vector2f>>(prop);
            if (!typedProp)
                break;
            const auto& pivot = typedProp->Get();
            SyncNodePivotC(node, pivot.x_, pivot.y_);
            break;
        }
        case Rosen::RSModifierType::CLIP_TO_FRAME: {
            auto prop = modifier->GetProperty();
            if (!prop)
                break;
            auto typedProp = std::static_pointer_cast<Rosen::RSRenderProperty<bool>>(prop);
            if (!typedProp)
                break;
            SyncNodeClipToFrameC(node, typedProp->Get());
            break;
        }
        case Rosen::RSModifierType::CLIP_TO_BOUNDS: {
            auto prop = modifier->GetProperty();
            if (!prop)
                break;
            auto typedProp = std::static_pointer_cast<Rosen::RSRenderProperty<bool>>(prop);
            if (!typedProp)
                break;
            SyncNodeClipToBoundsC(node, typedProp->Get());
            break;
        }
        case Rosen::RSModifierType::BACKGROUND_COLOR: {
            auto prop = modifier->GetProperty();
            if (!prop)
                break;
            auto typedProp = std::static_pointer_cast<Rosen::RSRenderAnimatableProperty<Color>>(prop);
            if (!typedProp)
                break;
            SyncNodeBackgroundColorC(node, typedProp->Get().AsArgbInt());
            break;
        }
        case Rosen::RSModifierType::CONTENT_STYLE:
        case Rosen::RSModifierType::FOREGROUND_STYLE:
        case Rosen::RSModifierType::BACKGROUND_STYLE:
        case Rosen::RSModifierType::OVERLAY_STYLE:
        case Rosen::RSModifierType::CUSTOM:
        case Rosen::RSModifierType::EXTENDED:
        case Rosen::RSModifierType::TRANSITION: {
            InvalidateRenderNodeC(node);
            break;
        }
        default:
            break;
    }
}

// ========================================================================
// PlaybackDrawCmdListOnCanvas
//
// Given an RSRenderNode and an OH_Drawing_Canvas pointer (from ArkTS
// RenderNode's draw callback), replay all DrawCmdList modifiers on it.
//
// OH_Drawing_Canvas is essentially Drawing::Canvas under the hood in
// the OpenHarmony graphics stack (same native object with C wrapper).
// We reinterpret_cast to Drawing::Canvas for Playback.
// ========================================================================
void KeelsNapiOhRender::PlaybackDrawCmdListOnCanvas(Rosen::RSRenderNode* node, void* ohCanvasPtr)
{
    if (!node || !ohCanvasPtr) {
        return;
    }
    auto canvas = reinterpret_cast<OH_Drawing_Canvas*>(ohCanvasPtr);

    auto renderContent = node->GetRenderContent();
    if (!renderContent) {
        return;
    }
    auto& drawCmdModifiers = node->GetDrawCmdModifiers();
    if (drawCmdModifiers.empty()) {
        return;
    }

    // Playback in the standard order:
    // BACKGROUND_STYLE → CONTENT_STYLE → FOREGROUND_STYLE → OVERLAY_STYLE
    // Also handle CUSTOM, EXTENDED, TRANSITION
    static const Rosen::RSModifierType drawOrder[] = {
        Rosen::RSModifierType::BACKGROUND_STYLE,
        Rosen::RSModifierType::CONTENT_STYLE,
        Rosen::RSModifierType::FOREGROUND_STYLE,
        Rosen::RSModifierType::OVERLAY_STYLE,
        Rosen::RSModifierType::CUSTOM,
        Rosen::RSModifierType::EXTENDED,
        Rosen::RSModifierType::TRANSITION,
    };
    for (auto type : drawOrder) {
        auto it = drawCmdModifiers.find(type);
        if (it == drawCmdModifiers.end()) {
            continue;
        }
        for (const auto& modifier : it->second) {
            if (!modifier) {
                continue;
            }
            // Each DrawCmdList modifier wraps a DrawCmdListPtr property
            auto prop = modifier->GetProperty();
            if (!prop) {
                continue;
            }
            auto typedProp = std::static_pointer_cast<Rosen::RSRenderProperty<Rosen::Drawing::DrawCmdListPtr>>(prop);
            if (!typedProp) {
                continue;
            }
            auto& cmdList = typedProp->GetRef();
            if (cmdList) {
                OH_Drawing_CanvasDrawRecordCmdNesting(canvas, cmdList->ohCmds);
            }
        }
    }
}
} // namespace Keels::Ace::Platform

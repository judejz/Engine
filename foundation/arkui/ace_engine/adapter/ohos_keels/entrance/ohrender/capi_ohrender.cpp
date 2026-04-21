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
#include "capi_ohrender.h"

#include "base/log/log.h"
#include "foundation/arkui/ace_engine/adapter/ohos_keels/entrance/ohrender/napi_ohrender.h"
#include "modifier/rs_render_modifier.h"

namespace Keels::Ace::Platform {

bool KeelsCapiOhRender::enableCAPI_ = false;

KeelsCapiOhRender& KeelsCapiOhRender::GetInstance()
{
    static KeelsCapiOhRender instance;
    return instance;
}

ArkUI_NativeNodeAPI_1* KeelsCapiOhRender::GetNDKNodeApi()
{
    static ArkUI_NativeNodeAPI_1* api = nullptr;
    if (api == nullptr) {
        OH_ArkUI_GetModuleInterface(ARKUI_NATIVE_NODE, ArkUI_NativeNodeAPI_1, api);
    }
    return api;
}

bool KeelsCapiOhRender::CheckRenderNode(const CApiOhRender* node, const char* funcName)
{
    if (node != nullptr && node->renderNode != nullptr) {
        return true;
    }
    LOGE("%{public}s failed, render node is null", funcName);
    return false;
}

bool KeelsCapiOhRender::CheckInvalidateProperty(const CApiOhRender* node, const char* funcName)
{
    if (CheckRenderNode(node, funcName) && node->invalidateProperty != nullptr) {
        return true;
    }
    LOGE("%{public}s failed, invalidateProperty is null", funcName);
    return false;
}

void KeelsCapiOhRender::LogRenderNodeError(const char* funcName, int32_t errorCode)
{
    if (errorCode != ARKUI_ERROR_CODE_NO_ERROR) {
        LOGE("%{public}s failed, errorcode = %{public}d", funcName, errorCode);
    }
}

napi_value KeelsCapiOhRender::Init(napi_env env, napi_callback_info info)
{
    constexpr int ARGS = 5;
    size_t argc = ARGS;
    napi_value argv[ARGS];

    napi_get_cb_info(env, info, &argc, argv, nullptr, nullptr);

    auto& instance = GetInstance();
    SetEnabled(true);

    auto errCode = OH_ArkUI_GetNodeContentFromNapiValue(env, argv[0], &(instance.rootContentHandle_));
    if (errCode != ARKUI_ERROR_CODE_NO_ERROR) {
        LOGE("OH_ArkUI_GetNodeContentFromNapiValue, error code = %{public}d", errCode);
        return nullptr;
    }

    instance.rootRenderNode_ = new CApiOhRender;
    instance.rootCustomNode_ = GetNDKNodeApi()->createNode(ARKUI_NODE_CUSTOM);
    instance.rootRenderNode_->renderNode = OH_ArkUI_RenderNodeUtils_CreateNode();
    instance.rootRenderNode_->modifier = OH_ArkUI_RenderNodeUtils_CreateContentModifier();
    instance.rootRenderNode_->invalidateProperty = OH_ArkUI_RenderNodeUtils_CreateColorProperty(0);

    if (instance.rootContentHandle_ == nullptr || instance.rootCustomNode_ == nullptr ||
        instance.rootRenderNode_->renderNode == nullptr || instance.rootRenderNode_->modifier == nullptr ||
        instance.rootRenderNode_->invalidateProperty == nullptr) {
        LOGE("Create CAPI Root Node Failed");
        return nullptr;
    }

    double widthVp = 0.0;
    double heightVp = 0.0;
    double widthPx = 0.0;
    double heightPx = 0.0;
    napi_get_value_double(env, argv[1], &widthVp);
    napi_get_value_double(env, argv[2], &heightVp);
    napi_get_value_double(env, argv[3], &widthPx);
    napi_get_value_double(env, argv[4], &heightPx);

    LOGI("InitC widthVp=%{public}lf, heightVp=%{public}lf, widthPx=%{public}lf, height=%{public}lf", widthVp, heightVp,
        widthPx, heightPx);

    ArkUI_NumberValue widthValue;
    widthValue.f32 = widthVp;
    ArkUI_AttributeItem widthItem = { &widthValue, 1 };
    GetNDKNodeApi()->setAttribute(instance.rootCustomNode_, NODE_WIDTH, &widthItem);

    ArkUI_NumberValue heightValue;
    heightValue.f32 = heightVp;
    ArkUI_AttributeItem heightItem = { &heightValue, 1 };
    GetNDKNodeApi()->setAttribute(instance.rootCustomNode_, NODE_HEIGHT, &heightItem);

    OH_ArkUI_RenderNodeUtils_SetSize(
        instance.rootRenderNode_->renderNode, static_cast<int32_t>(widthPx), static_cast<int32_t>(heightPx));
    OH_ArkUI_RenderNodeUtils_SetPosition(instance.rootRenderNode_->renderNode, 0, 0);
    OH_ArkUI_RenderNodeUtils_SetDrawRegion(instance.rootRenderNode_->renderNode, 0, 0, widthPx, heightPx);
    OH_ArkUI_RenderNodeUtils_SetClipToFrame(instance.rootRenderNode_->renderNode, 0);

    auto onDrawCallBack = [](ArkUI_DrawContext* context, void* userData) {
        (void)context;
        (void)userData;
    };

    OH_ArkUI_RenderNodeUtils_AttachContentModifier(
        instance.rootRenderNode_->renderNode, instance.rootRenderNode_->modifier);
    OH_ArkUI_RenderNodeUtils_AttachColorProperty(
        instance.rootRenderNode_->modifier, instance.rootRenderNode_->invalidateProperty);
    OH_ArkUI_RenderNodeUtils_SetContentModifierOnDraw(
        instance.rootRenderNode_->modifier, &(instance.rootRenderNode_), onDrawCallBack);

    errCode = static_cast<ArkUI_ErrorCode>(
        OH_ArkUI_RenderNodeUtils_AddRenderNode(instance.rootCustomNode_, instance.rootRenderNode_->renderNode));
    if (errCode != ARKUI_ERROR_CODE_NO_ERROR) {
        LOGE("OH_ArkUI_RenderNodeUtils_AddRenderNode, error code = %{public}d", errCode);
        return nullptr;
    }

    errCode = static_cast<ArkUI_ErrorCode>(
        OH_ArkUI_NodeContent_AddNode(instance.rootContentHandle_, instance.rootCustomNode_));
    if (errCode != ARKUI_ERROR_CODE_NO_ERROR) {
        LOGE("OH_ArkUI_NodeContent_AddNode, error code = %{public}d", errCode);
        return nullptr;
    }

    return nullptr;
}

napi_value KeelsCapiOhRender::Dispose(napi_env env, napi_callback_info info)
{
    (void)env;
    (void)info;

    auto& instance = GetInstance();
    SetEnabled(false);
    if (instance.rootContentHandle_ != nullptr && instance.rootCustomNode_ != nullptr) {
        OH_ArkUI_NodeContent_RemoveNode(instance.rootContentHandle_, instance.rootCustomNode_);
    }

    if (instance.rootCustomNode_ != nullptr && instance.rootRenderNode_ != nullptr &&
        instance.rootRenderNode_->renderNode != nullptr) {
        OH_ArkUI_RenderNodeUtils_RemoveRenderNode(instance.rootCustomNode_, instance.rootRenderNode_->renderNode);
    }

    if (instance.rootRenderNode_ != nullptr && instance.rootRenderNode_->modifier != nullptr) {
        OH_ArkUI_RenderNodeUtils_DisposeContentModifier(instance.rootRenderNode_->modifier);
    }

    if (instance.rootRenderNode_ != nullptr && instance.rootRenderNode_->invalidateProperty != nullptr) {
        OH_ArkUI_RenderNodeUtils_DisposeColorProperty(instance.rootRenderNode_->invalidateProperty);
    }

    if (instance.rootRenderNode_ != nullptr && instance.rootRenderNode_->renderNode != nullptr) {
        OH_ArkUI_RenderNodeUtils_DisposeNode(instance.rootRenderNode_->renderNode);
    }

    instance.rootContentHandle_ = nullptr;
    instance.rootCustomNode_ = nullptr;
    if (instance.rootRenderNode_ != nullptr) {
        instance.rootRenderNode_->renderNode = nullptr;
        instance.rootRenderNode_->modifier = nullptr;
        instance.rootRenderNode_->invalidateProperty = nullptr;
        delete instance.rootRenderNode_;
        instance.rootRenderNode_ = nullptr;
    }
    return nullptr;
}

CApiOhRender* KeelsCapiOhRender::GetRootRenderNode()
{
    return rootRenderNode_;
}

CApiOhRender* KeelsCapiOhRender::CreateCanvasRenderNode(void* rsnode)
{
    auto render = new CApiOhRender;
    render->renderNode = OH_ArkUI_RenderNodeUtils_CreateNode();
    render->modifier = OH_ArkUI_RenderNodeUtils_CreateContentModifier();
    render->invalidateProperty = OH_ArkUI_RenderNodeUtils_CreateColorProperty(0);
    OH_ArkUI_RenderNodeUtils_AttachContentModifier(render->renderNode, render->modifier);
    OH_ArkUI_RenderNodeUtils_AttachColorProperty(render->modifier, render->invalidateProperty);

    auto onDrawCallBack = [](ArkUI_DrawContext* context, void* userData) {
        void* canvas = OH_ArkUI_DrawContext_GetCanvas(context);
        if (userData != nullptr) {
            KeelsNapiOhRender::GetInstance().PlaybackDrawCmdListOnCanvas(
                reinterpret_cast<Keels::Rosen::RSRenderNode*>(userData), canvas);
        }
    };

    OH_ArkUI_RenderNodeUtils_SetContentModifierOnDraw(render->modifier, rsnode, onDrawCallBack);
    OH_ArkUI_RenderNodeUtils_SetClipToFrame(render->renderNode, 0);
    OH_ArkUI_RenderNodeUtils_SetSize(render->renderNode, 1, 1);
    return render;
}

void KeelsCapiOhRender::AddRenderNodeChild(CApiOhRender* parent, CApiOhRender* child)
{
    if (parent == nullptr) {
        parent = GetRootRenderNode();
    }
    if (!CheckRenderNode(child, "AddRenderNodeChild")) {
        return;
    }
    auto errorCode = OH_ArkUI_RenderNodeUtils_AddChild(parent->renderNode, child->renderNode);
    LogRenderNodeError("OH_ArkUI_RenderNodeUtils_AddChild", errorCode);
}

void KeelsCapiOhRender::RemoveRenderNodeChild(CApiOhRender* parent, CApiOhRender* child)
{
    if (!CheckRenderNode(parent, "RemoveRenderNodeChild") || !CheckRenderNode(child, "RemoveRenderNodeChild")) {
        return;
    }
    auto errorCode = OH_ArkUI_RenderNodeUtils_RemoveChild(parent->renderNode, child->renderNode);
    LogRenderNodeError("OH_ArkUI_RenderNodeUtils_RemoveChild", errorCode);
}

void KeelsCapiOhRender::ReleaseRenderNode(CApiOhRender* node)
{
    if (node == nullptr) {
        return;
    }

    if (node == rootRenderNode_) {
        if (rootCustomNode_ != nullptr && node->renderNode != nullptr) {
            auto errorCode = OH_ArkUI_RenderNodeUtils_RemoveRenderNode(rootCustomNode_, node->renderNode);
            LogRenderNodeError("OH_ArkUI_RenderNodeUtils_RemoveRenderNode", errorCode);
        }
        rootRenderNode_ = nullptr;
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

void KeelsCapiOhRender::SyncNodeBounds(CApiOhRender* node, float x, float y, float w, float h)
{
    if (!CheckRenderNode(node, "SyncNodeBounds")) {
        return;
    }
    LogRenderNodeError("OH_ArkUI_RenderNodeUtils_SetPosition",
        OH_ArkUI_RenderNodeUtils_SetPosition(node->renderNode, static_cast<int32_t>(x), static_cast<int32_t>(y)));
    LogRenderNodeError("OH_ArkUI_RenderNodeUtils_SetSize",
        OH_ArkUI_RenderNodeUtils_SetSize(node->renderNode, static_cast<int32_t>(w), static_cast<int32_t>(h)));
    LogRenderNodeError(
        "OH_ArkUI_RenderNodeUtils_SetDrawRegion", OH_ArkUI_RenderNodeUtils_SetDrawRegion(node->renderNode, x, y, w, h));
}

void KeelsCapiOhRender::SyncNodeAlpha(CApiOhRender* node, float alpha)
{
    if (!CheckRenderNode(node, "SyncNodeAlpha")) {
        return;
    }
    LogRenderNodeError(
        "OH_ArkUI_RenderNodeUtils_SetOpacity", OH_ArkUI_RenderNodeUtils_SetOpacity(node->renderNode, alpha));
}

void KeelsCapiOhRender::SyncNodeScale(CApiOhRender* node, float scaleX, float scaleY)
{
    if (!CheckRenderNode(node, "SyncNodeScale")) {
        return;
    }
    LogRenderNodeError(
        "OH_ArkUI_RenderNodeUtils_SetScale", OH_ArkUI_RenderNodeUtils_SetScale(node->renderNode, scaleX, scaleY));
}

void KeelsCapiOhRender::SyncNodeRotation(CApiOhRender* node, float rotationX, float rotationY, float rotationZ)
{
    if (!CheckRenderNode(node, "SyncNodeRotation")) {
        return;
    }
    LogRenderNodeError("OH_ArkUI_RenderNodeUtils_SetRotation",
        OH_ArkUI_RenderNodeUtils_SetRotation(node->renderNode, rotationX, rotationY, rotationZ));
}

void KeelsCapiOhRender::SyncNodeTranslation(CApiOhRender* node, float translateX, float translateY)
{
    if (!CheckRenderNode(node, "SyncNodeTranslation")) {
        return;
    }
    LogRenderNodeError("OH_ArkUI_RenderNodeUtils_SetTranslation",
        OH_ArkUI_RenderNodeUtils_SetTranslation(node->renderNode, translateX, translateY));
}

void KeelsCapiOhRender::SyncNodePivot(CApiOhRender* node, float pivotX, float pivotY)
{
    if (!CheckRenderNode(node, "SyncNodePivot")) {
        return;
    }
    LogRenderNodeError(
        "OH_ArkUI_RenderNodeUtils_SetPivot", OH_ArkUI_RenderNodeUtils_SetPivot(node->renderNode, pivotX, pivotY));
}

void KeelsCapiOhRender::SyncNodeClipToFrame(CApiOhRender* node, bool clipToFrame)
{
    if (!CheckRenderNode(node, "SyncNodeClipToFrame")) {
        return;
    }
    LogRenderNodeError("OH_ArkUI_RenderNodeUtils_SetClipToFrame",
        OH_ArkUI_RenderNodeUtils_SetClipToFrame(node->renderNode, clipToFrame ? 1 : 0));
}

void KeelsCapiOhRender::SyncNodeClipToBounds(CApiOhRender* node, bool clipToBounds)
{
    if (!CheckRenderNode(node, "SyncNodeClipToBounds")) {
        return;
    }
    LogRenderNodeError("OH_ArkUI_RenderNodeUtils_SetClipToBounds",
        OH_ArkUI_RenderNodeUtils_SetClipToBounds(node->renderNode, clipToBounds ? 1 : 0));
}

void KeelsCapiOhRender::SyncNodeBackgroundColor(CApiOhRender* node, uint32_t color)
{
    if (!CheckRenderNode(node, "SyncNodeBackgroundColor")) {
        return;
    }
    LogRenderNodeError("OH_ArkUI_RenderNodeUtils_SetBackgroundColor",
        OH_ArkUI_RenderNodeUtils_SetBackgroundColor(node->renderNode, color));
}

void KeelsCapiOhRender::InvalidateRenderNode(CApiOhRender* node)
{
    if (!CheckInvalidateProperty(node, "InvalidateRenderNode")) {
        return;
    }
    node->invalidatePropertyValue ^= 1U;
    LogRenderNodeError("OH_ArkUI_RenderNodeUtils_SetColorPropertyValue",
        OH_ArkUI_RenderNodeUtils_SetColorPropertyValue(node->invalidateProperty, node->invalidatePropertyValue));
}

void KeelsCapiOhRender::SyncModifierToOHNode(
    CApiOhRender* node, const std::shared_ptr<Rosen::RSRenderModifier>& modifier)
{
    if (!node || !modifier) {
        return;
    }

    Rosen::RSModifierType type = modifier->GetType();
    switch (type) {
        case Rosen::RSModifierType::BOUNDS: {
            auto prop = modifier->GetProperty();
            if (!prop) {
                break;
            }
            auto typedProp = std::static_pointer_cast<Rosen::RSRenderAnimatableProperty<Rosen::Vector4f>>(prop);
            if (!typedProp) {
                break;
            }
            const auto& bounds = typedProp->Get();
            SyncNodeBounds(node, bounds.x_, bounds.y_, bounds.z_, bounds.w_);
            break;
        }
        case Rosen::RSModifierType::FRAME: {
            auto prop = modifier->GetProperty();
            if (!prop) {
                break;
            }
            auto typedProp = std::static_pointer_cast<Rosen::RSRenderAnimatableProperty<Rosen::Vector4f>>(prop);
            if (!typedProp) {
                break;
            }
            const auto& frame = typedProp->Get();
            SyncNodeBounds(node, frame.x_, frame.y_, frame.z_, frame.w_);
            break;
        }
        case Rosen::RSModifierType::ALPHA: {
            auto prop = modifier->GetProperty();
            if (!prop) {
                break;
            }
            auto typedProp = std::static_pointer_cast<Rosen::RSRenderAnimatableProperty<float>>(prop);
            if (!typedProp) {
                break;
            }
            SyncNodeAlpha(node, typedProp->Get());
            break;
        }
        case Rosen::RSModifierType::SCALE: {
            auto prop = modifier->GetProperty();
            if (!prop) {
                break;
            }
            auto typedProp = std::static_pointer_cast<Rosen::RSRenderAnimatableProperty<Rosen::Vector2f>>(prop);
            if (!typedProp) {
                break;
            }
            const auto& scale = typedProp->Get();
            SyncNodeScale(node, scale.x_, scale.y_);
            break;
        }
        case Rosen::RSModifierType::ROTATION: {
            auto prop = modifier->GetProperty();
            if (!prop) {
                break;
            }
            auto typedProp = std::static_pointer_cast<Rosen::RSRenderAnimatableProperty<float>>(prop);
            if (!typedProp) {
                break;
            }
            SyncNodeRotation(node, 0.0f, 0.0f, typedProp->Get());
            break;
        }
        case Rosen::RSModifierType::ROTATION_X: {
            auto prop = modifier->GetProperty();
            if (!prop) {
                break;
            }
            auto typedProp = std::static_pointer_cast<Rosen::RSRenderAnimatableProperty<float>>(prop);
            if (!typedProp) {
                break;
            }
            SyncNodeRotation(node, typedProp->Get(), 0.0f, 0.0f);
            break;
        }
        case Rosen::RSModifierType::ROTATION_Y: {
            auto prop = modifier->GetProperty();
            if (!prop) {
                break;
            }
            auto typedProp = std::static_pointer_cast<Rosen::RSRenderAnimatableProperty<float>>(prop);
            if (!typedProp) {
                break;
            }
            SyncNodeRotation(node, 0.0f, typedProp->Get(), 0.0f);
            break;
        }
        case Rosen::RSModifierType::TRANSLATE: {
            auto prop = modifier->GetProperty();
            if (!prop) {
                break;
            }
            auto typedProp = std::static_pointer_cast<Rosen::RSRenderAnimatableProperty<Rosen::Vector2f>>(prop);
            if (!typedProp) {
                break;
            }
            const auto& translate = typedProp->Get();
            SyncNodeTranslation(node, translate.x_, translate.y_);
            break;
        }
        case Rosen::RSModifierType::PIVOT: {
            auto prop = modifier->GetProperty();
            if (!prop) {
                break;
            }
            auto typedProp = std::static_pointer_cast<Rosen::RSRenderAnimatableProperty<Rosen::Vector2f>>(prop);
            if (!typedProp) {
                break;
            }
            const auto& pivot = typedProp->Get();
            SyncNodePivot(node, pivot.x_, pivot.y_);
            break;
        }
        case Rosen::RSModifierType::CLIP_TO_FRAME: {
            auto prop = modifier->GetProperty();
            if (!prop) {
                break;
            }
            auto typedProp = std::static_pointer_cast<Rosen::RSRenderProperty<bool>>(prop);
            if (!typedProp) {
                break;
            }
            SyncNodeClipToFrame(node, typedProp->Get());
            break;
        }
        case Rosen::RSModifierType::CLIP_TO_BOUNDS: {
            auto prop = modifier->GetProperty();
            if (!prop) {
                break;
            }
            auto typedProp = std::static_pointer_cast<Rosen::RSRenderProperty<bool>>(prop);
            if (!typedProp) {
                break;
            }
            SyncNodeClipToBounds(node, typedProp->Get());
            break;
        }
        case Rosen::RSModifierType::BACKGROUND_COLOR: {
            auto prop = modifier->GetProperty();
            if (!prop) {
                break;
            }
            auto typedProp = std::static_pointer_cast<Rosen::RSRenderAnimatableProperty<Color>>(prop);
            if (!typedProp) {
                break;
            }
            SyncNodeBackgroundColor(node, typedProp->Get().AsArgbInt());
            break;
        }
        case Rosen::RSModifierType::CONTENT_STYLE:
        case Rosen::RSModifierType::FOREGROUND_STYLE:
        case Rosen::RSModifierType::BACKGROUND_STYLE:
        case Rosen::RSModifierType::OVERLAY_STYLE:
        case Rosen::RSModifierType::CUSTOM:
        case Rosen::RSModifierType::EXTENDED:
        case Rosen::RSModifierType::TRANSITION: {
            InvalidateRenderNode(node);
            break;
        }
        default:
            break;
    }
}

} // namespace Keels::Ace::Platform

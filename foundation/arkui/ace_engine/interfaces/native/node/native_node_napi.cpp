/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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

#include "native_node_napi.h"

#include <cstdint>

#include "js_native_api.h"
#include "js_native_api_types.h"
#include "native_type.h"
#include "node/node_extened.h"
#include "node/node_model.h"

#include "base/error/error_code.h"
#include "base/image/pixel_map.h"
#include "base/log/log_wrapper.h"
#include "base/utils/utils.h"
#include "core/components_ng/base/frame_node.h"
#include "core/components_ng/base/ui_node.h"

extern "C" {

int32_t OH_ArkUI_GetNodeHandleFromNapiValue(napi_env env, napi_value value, Keels_ArkUI_NodeHandle* handle)
{
    bool hasProperty = false;
    auto result = napi_has_named_property(env, value, "nodePtr_", &hasProperty);
    if (result == napi_ok && hasProperty) {
        napi_value frameNodePtr = nullptr;
        auto result = napi_get_named_property(env, value, "nodePtr_", &frameNodePtr);
        if (result != napi_ok) {
            LOGE("fail to get nodePtr");
            return Keels::Ace::ERROR_CODE_PARAM_INVALID;
        }
        // BuilderNode case.
        void* nativePtr = nullptr;
        result = napi_get_value_external(env, frameNodePtr, &nativePtr);
        if (result != napi_ok || nativePtr == nullptr) {
            LOGE("fail to get nodePtr external value");
            return Keels::Ace::ERROR_CODE_PARAM_INVALID;
        }
        auto* uiNodePtr = reinterpret_cast<Keels::Ace::NG::UINode*>(nativePtr);
        uiNodePtr->IncRefCount();
        *handle = new Keels_ArkUI_Node({ .type = -1, .uiNodeHandle = reinterpret_cast<ArkUINodeHandle>(nativePtr) });
        return Keels::Ace::ERROR_CODE_NO_ERROR;
    }
    result = napi_has_named_property(env, value, "builderNode_", &hasProperty);
    if (result == napi_ok && hasProperty) {
        // Component Content case.
        napi_value builderNode = nullptr;
        auto result = napi_get_named_property(env, value, "builderNode_", &builderNode);
        if (result != napi_ok) {
            LOGE("fail to get builderNode");
            return Keels::Ace::ERROR_CODE_PARAM_INVALID;
        }
        napi_value nodePtr = nullptr;
        result = napi_get_named_property(env, builderNode, "nodePtr_", &nodePtr);
        if (result != napi_ok) {
            LOGE("fail to get nodePtr in builderNode");
            return Keels::Ace::ERROR_CODE_PARAM_INVALID;
        }
        void* nativePtr = nullptr;
        result = napi_get_value_external(env, nodePtr, &nativePtr);
        if (result != napi_ok) {
            LOGE("fail to get nodePtr external value in builderNode");
            return Keels::Ace::ERROR_CODE_PARAM_INVALID;
        }
        auto* uiNode = reinterpret_cast<Keels::Ace::NG::UINode*>(nativePtr);
        Keels::Ace::NG::FrameNode* frameNode = Keels::Ace::AceType::DynamicCast<Keels::Ace::NG::FrameNode>(uiNode);
        if (frameNode == nullptr) {
            LOGE("fail to get frameNode value in builderNode");
            return Keels::Ace::ERROR_CODE_PARAM_INVALID;
        }
        if (frameNode->GetTag() == "BuilderProxyNode") {
            // need to get the really frameNode.
            auto* impl = Keels::Ace::NodeModel::GetFullImpl();
            if (!impl) {
                return Keels::Ace::ERROR_CODE_NATIVE_IMPL_LIBRARY_NOT_FOUND;
            }
            auto* child = impl->getNodeModifiers()->getFrameNodeModifier()->getChild(
                reinterpret_cast<ArkUINodeHandle>(frameNode), 0, true);
            if (!child) {
                LOGE("fail to get child in BuilderProxyNode");
                return Keels::Ace::ERROR_CODE_PARAM_INVALID;
            }
            frameNode = reinterpret_cast<Keels::Ace::NG::FrameNode*>(child);
        }
        frameNode->IncRefCount();
        *handle = new Keels_ArkUI_Node({ .type = -1, .uiNodeHandle = reinterpret_cast<ArkUINodeHandle>(frameNode) });
        return Keels::Ace::ERROR_CODE_NO_ERROR;
    }
    return Keels::Ace::ERROR_CODE_PARAM_INVALID;
}

int32_t OH_ArkUI_GetContextFromNapiValue(napi_env env, napi_value value, Keels_ArkUI_ContextHandle* context)
{
    bool hasProperty = false;
    auto result = napi_has_named_property(env, value, "instanceId_", &hasProperty);
    if (result != napi_ok || !hasProperty) {
        LOGE("fail to get Context value");
        return Keels::Ace::ERROR_CODE_PARAM_INVALID;
    }

    napi_value contextPtr = nullptr;
    result = napi_get_named_property(env, value, "instanceId_", &contextPtr);
    if (result != napi_ok) {
        return Keels::Ace::ERROR_CODE_PARAM_INVALID;
    }

    napi_valuetype valuetype;
    if (napi_typeof(env, contextPtr, &valuetype) != napi_ok) {
        return Keels::Ace::ERROR_CODE_PARAM_INVALID;
    }
    if (valuetype != napi_number) {
        return Keels::Ace::ERROR_CODE_PARAM_INVALID;
    }
    int32_t instanceId = -1;
    result = napi_get_value_int32(env, contextPtr, &instanceId);
    if (result != napi_ok) {
        return Keels::Ace::ERROR_CODE_PARAM_INVALID;
    }
    *context = new Keels_ArkUI_Context({ .id = instanceId });
    return Keels::Ace::ERROR_CODE_NO_ERROR;
}

int32_t OH_ArkUI_GetNodeContentFromNapiValue(napi_env env, napi_value value, Keels_ArkUI_NodeContentHandle* content)
{
    bool hasProperty = false;
    auto result = napi_has_named_property(env, value, "nativePtr_", &hasProperty);
    if (result != napi_ok || !hasProperty) {
        LOGE("fail to get native content value");
        return Keels::Ace::ERROR_CODE_PARAM_INVALID;
    }
    napi_value nativeContent = nullptr;
    result = napi_get_named_property(env, value, "nativePtr_", &nativeContent);
    if (result != napi_ok) {
        LOGE("fail to get native content");
        return Keels::Ace::ERROR_CODE_PARAM_INVALID;
    }
    void* nativePtr = nullptr;
    result = napi_get_value_external(env, nativeContent, &nativePtr);
    if (result != napi_ok) {
        LOGE("fail to get native content ptr");
        return Keels::Ace::ERROR_CODE_PARAM_INVALID;
    }
    *content = reinterpret_cast<Keels_ArkUI_NodeContentHandle>(nativePtr);
    return Keels::Ace::ERROR_CODE_NO_ERROR;
}

int32_t OH_ArkUI_GetDrawableDescriptorFromNapiValue(
    napi_env env, napi_value value, Keels_ArkUI_DrawableDescriptor** drawableDescriptor)
{
    void* objectNapi = nullptr;
    napi_unwrap(env, value, &objectNapi);
    if (!objectNapi) {
        return Keels::Ace::ERROR_CODE_PARAM_INVALID;
    }
    auto* descriptor = reinterpret_cast<Keels::Ace::Napi::DrawableDescriptor*>(objectNapi);
    if (!descriptor) {
        return Keels::Ace::ERROR_CODE_PARAM_INVALID;
    }
    auto drawableType = descriptor->GetDrawableType();
    if (drawableType == Keels::Ace::Napi::DrawableDescriptor::DrawableType::ANIMATED) {
        auto* animatedDrawable = static_cast<Keels::Ace::Napi::AnimatedDrawableDescriptor*>(descriptor);
        if (!animatedDrawable) {
            return Keels::Ace::ERROR_CODE_PARAM_INVALID;
        }
        int32_t duration = animatedDrawable->GetDuration();
        int32_t iteration = animatedDrawable->GetIterations();
        
        Keels_ArkUI_DrawableDescriptor* drawable =
            new Keels_ArkUI_DrawableDescriptor { nullptr, nullptr, 0, nullptr, nullptr, nullptr, nullptr };
        drawable->animatedDrawableDescriptor = std::make_shared<Keels::Ace::Napi::AnimatedDrawableDescriptor>(
            animatedDrawable->GetPixelMapList(), duration, iteration);
        *drawableDescriptor = drawable;
        return Keels::Ace::ERROR_CODE_NO_ERROR;
    }
    
    Keels_ArkUI_DrawableDescriptor* drawable =
        new Keels_ArkUI_DrawableDescriptor { nullptr, nullptr, 0, nullptr, nullptr, nullptr, nullptr };
    drawable->drawableDescriptor = std::make_shared<Keels::Ace::Napi::DrawableDescriptor>(descriptor->GetPixelMap());
    *drawableDescriptor = drawable;
    return Keels::Ace::ERROR_CODE_NO_ERROR;
}

int32_t OH_ArkUI_GetDrawableDescriptorFromResourceNapiValue(
    napi_env env, napi_value value, Keels_ArkUI_DrawableDescriptor** drawableDescriptor)
{
    auto parseApi = reinterpret_cast<void (*)(void*, void*)>(Keels::Ace::NodeModel::GetParseJsMedia());
    if (!parseApi) {
        return Keels::Ace::ERROR_CODE_PARAM_INVALID;
    }

    Keels_ArkUI_DrawableDescriptor* drawable =
        new Keels_ArkUI_DrawableDescriptor { nullptr, nullptr, 0, nullptr, nullptr, nullptr, nullptr };
    drawable->resource = std::make_shared<ArkUI_Resource>();
    parseApi(value, drawable->resource.get());
    *drawableDescriptor = drawable;
    return Keels::Ace::ERROR_CODE_NO_ERROR;
}

Keels_ArkUI_ErrorCode OH_ArkUI_GetNavigationId(Keels_ArkUI_NodeHandle node, char* buffer, int32_t bufferSize, int32_t* writeLength)
{
    CHECK_NULL_RETURN(node, KEELS_ARKUI_ERROR_CODE_PARAM_INVALID);
    CHECK_NULL_RETURN(buffer, KEELS_ARKUI_ERROR_CODE_PARAM_INVALID);
    CHECK_NULL_RETURN(writeLength, KEELS_ARKUI_ERROR_CODE_PARAM_INVALID);
    auto* fullImpl = Keels::Ace::NodeModel::GetFullImpl();
    CHECK_NULL_RETURN(fullImpl, KEELS_ARKUI_ERROR_CODE_GET_INFO_FAILED);
    auto navigationAPI = fullImpl->getNavigation();
    CHECK_NULL_RETURN(navigationAPI, KEELS_ARKUI_ERROR_CODE_GET_INFO_FAILED);
    auto ret = navigationAPI->getNavigationId(node->uiNodeHandle, buffer, bufferSize, writeLength);
    return static_cast<Keels_ArkUI_ErrorCode>(ret);
}

Keels_ArkUI_ErrorCode OH_ArkUI_GetNavDestinationName(
    Keels_ArkUI_NodeHandle node, char* buffer, int32_t bufferSize, int32_t* writeLength)
{
    CHECK_NULL_RETURN(node, KEELS_ARKUI_ERROR_CODE_PARAM_INVALID);
    CHECK_NULL_RETURN(buffer, KEELS_ARKUI_ERROR_CODE_PARAM_INVALID);
    CHECK_NULL_RETURN(writeLength, KEELS_ARKUI_ERROR_CODE_PARAM_INVALID);
    auto* fullImpl = Keels::Ace::NodeModel::GetFullImpl();
    CHECK_NULL_RETURN(fullImpl, KEELS_ARKUI_ERROR_CODE_GET_INFO_FAILED);
    auto navigationAPI = fullImpl->getNavigation();
    CHECK_NULL_RETURN(navigationAPI, KEELS_ARKUI_ERROR_CODE_GET_INFO_FAILED);
    auto ret = navigationAPI->getNavDestinationName(node->uiNodeHandle, buffer, bufferSize, writeLength);
    return static_cast<Keels_ArkUI_ErrorCode>(ret);
}

Keels_ArkUI_ErrorCode OH_ArkUI_GetNavStackLength(Keels_ArkUI_NodeHandle node, int32_t* length)
{
    CHECK_NULL_RETURN(node, KEELS_ARKUI_ERROR_CODE_PARAM_INVALID);
    CHECK_NULL_RETURN(length, KEELS_ARKUI_ERROR_CODE_PARAM_INVALID);
    auto* fullImpl = Keels::Ace::NodeModel::GetFullImpl();
    auto stacklength = fullImpl->getNavigation()->getStackLength(node->uiNodeHandle);
    if (stacklength < 0) {
        return KEELS_ARKUI_ERROR_CODE_GET_INFO_FAILED;
    }
    *length = stacklength;
    return KEELS_ARKUI_ERROR_CODE_NO_ERROR;
}

Keels_ArkUI_ErrorCode OH_ArkUI_GetNavDestinationNameByIndex(
    Keels_ArkUI_NodeHandle node, int32_t index, char* buffer, int32_t bufferSize, int32_t* writeLength)
{
    CHECK_NULL_RETURN(node, KEELS_ARKUI_ERROR_CODE_PARAM_INVALID);
    CHECK_NULL_RETURN(buffer, KEELS_ARKUI_ERROR_CODE_PARAM_INVALID);
    CHECK_NULL_RETURN(writeLength, KEELS_ARKUI_ERROR_CODE_PARAM_INVALID);
    auto* fullImpl = Keels::Ace::NodeModel::GetFullImpl();
    CHECK_NULL_RETURN(fullImpl, KEELS_ARKUI_ERROR_CODE_GET_INFO_FAILED);
    auto navigationAPI = fullImpl->getNavigation();
    CHECK_NULL_RETURN(navigationAPI, KEELS_ARKUI_ERROR_CODE_GET_INFO_FAILED);
    auto ret = navigationAPI->getNavDesNameByIndex(node->uiNodeHandle, index, buffer, bufferSize, writeLength);
    return static_cast<Keels_ArkUI_ErrorCode>(ret);
}

Keels_ArkUI_ErrorCode OH_ArkUI_GetNavDestinationId(
    Keels_ArkUI_NodeHandle node, char* buffer, int32_t bufferSize, int32_t* writeLength)
{
    CHECK_NULL_RETURN(node, KEELS_ARKUI_ERROR_CODE_PARAM_INVALID);
    CHECK_NULL_RETURN(buffer, KEELS_ARKUI_ERROR_CODE_PARAM_INVALID);
    CHECK_NULL_RETURN(writeLength, KEELS_ARKUI_ERROR_CODE_PARAM_INVALID);
    auto* fullImpl = Keels::Ace::NodeModel::GetFullImpl();
    CHECK_NULL_RETURN(fullImpl, KEELS_ARKUI_ERROR_CODE_GET_INFO_FAILED);
    auto navigationAPI = fullImpl->getNavigation();
    CHECK_NULL_RETURN(navigationAPI, KEELS_ARKUI_ERROR_CODE_GET_INFO_FAILED);
    auto ret = navigationAPI->getNavDestinationId(node->uiNodeHandle, buffer, bufferSize, writeLength);
    return static_cast<Keels_ArkUI_ErrorCode>(ret);
}

Keels_ArkUI_ErrorCode OH_ArkUI_GetNavDestinationState(Keels_ArkUI_NodeHandle node, Keels_ArkUI_NavDestinationState* state)
{
    CHECK_NULL_RETURN(node, KEELS_ARKUI_ERROR_CODE_PARAM_INVALID);
    CHECK_NULL_RETURN(state, KEELS_ARKUI_ERROR_CODE_PARAM_INVALID);
    auto* fullImpl = Keels::Ace::NodeModel::GetFullImpl();
    CHECK_NULL_RETURN(fullImpl, KEELS_ARKUI_ERROR_CODE_GET_INFO_FAILED);
    auto navigationAPI = fullImpl->getNavigation();
    CHECK_NULL_RETURN(navigationAPI, KEELS_ARKUI_ERROR_CODE_GET_INFO_FAILED);

    auto navDestinationState = navigationAPI->getNavDestinationState(node->uiNodeHandle);
    if (navDestinationState < 0) {
        return KEELS_ARKUI_ERROR_CODE_GET_INFO_FAILED;
    }
    *state = static_cast<Keels_ArkUI_NavDestinationState>(navDestinationState);
    return KEELS_ARKUI_ERROR_CODE_NO_ERROR;
}

Keels_ArkUI_ErrorCode OH_ArkUI_GetNavDestinationIndex(Keels_ArkUI_NodeHandle node, int32_t* index)
{
    CHECK_NULL_RETURN(node, KEELS_ARKUI_ERROR_CODE_PARAM_INVALID);
    CHECK_NULL_RETURN(index, KEELS_ARKUI_ERROR_CODE_PARAM_INVALID);
    auto* fullImpl = Keels::Ace::NodeModel::GetFullImpl();
    CHECK_NULL_RETURN(fullImpl, KEELS_ARKUI_ERROR_CODE_GET_INFO_FAILED);
    auto navigationAPI = fullImpl->getNavigation();
    CHECK_NULL_RETURN(navigationAPI, KEELS_ARKUI_ERROR_CODE_GET_INFO_FAILED);

    auto retIndex = navigationAPI->getNavDestinationIndex(node->uiNodeHandle);
    if (retIndex < 0) {
        return KEELS_ARKUI_ERROR_CODE_GET_INFO_FAILED;
    }
    *index = retIndex;
    return KEELS_ARKUI_ERROR_CODE_NO_ERROR;
}

napi_value OH_ArkUI_GetNavDestinationParam(Keels_ArkUI_NodeHandle node)
{
    CHECK_NULL_RETURN(node, nullptr);
    auto* fullImpl = Keels::Ace::NodeModel::GetFullImpl();
    CHECK_NULL_RETURN(fullImpl, nullptr);
    auto navigationAPI = fullImpl->getNavigation();
    CHECK_NULL_RETURN(navigationAPI, nullptr);
    return reinterpret_cast<napi_value>(navigationAPI->getNavDestinationParam(node->uiNodeHandle));
}

Keels_ArkUI_ErrorCode OH_ArkUI_GetRouterPageIndex(Keels_ArkUI_NodeHandle node, int32_t* index)
{
    CHECK_NULL_RETURN(node, KEELS_ARKUI_ERROR_CODE_PARAM_INVALID);
    CHECK_NULL_RETURN(index, KEELS_ARKUI_ERROR_CODE_PARAM_INVALID);
    auto* fullImpl = Keels::Ace::NodeModel::GetFullImpl();
    CHECK_NULL_RETURN(fullImpl, KEELS_ARKUI_ERROR_CODE_GET_INFO_FAILED);
    auto navigationAPI = fullImpl->getNavigation();
    CHECK_NULL_RETURN(navigationAPI, KEELS_ARKUI_ERROR_CODE_GET_INFO_FAILED);

    auto retIndex = navigationAPI->getRouterPageIndex(node->uiNodeHandle);
    if (retIndex < 0) {
        return KEELS_ARKUI_ERROR_CODE_GET_INFO_FAILED;
    }
    *index = retIndex;
    return KEELS_ARKUI_ERROR_CODE_NO_ERROR;
}

Keels_ArkUI_ErrorCode OH_ArkUI_GetRouterPageName(
    Keels_ArkUI_NodeHandle node, char* buffer, int32_t bufferSize, int32_t* writeLength)
{
    CHECK_NULL_RETURN(node, KEELS_ARKUI_ERROR_CODE_PARAM_INVALID);
    CHECK_NULL_RETURN(buffer, KEELS_ARKUI_ERROR_CODE_PARAM_INVALID);
    CHECK_NULL_RETURN(writeLength, KEELS_ARKUI_ERROR_CODE_PARAM_INVALID);
    auto* fullImpl = Keels::Ace::NodeModel::GetFullImpl();
    CHECK_NULL_RETURN(fullImpl, KEELS_ARKUI_ERROR_CODE_GET_INFO_FAILED);
    auto navigationAPI = fullImpl->getNavigation();
    CHECK_NULL_RETURN(navigationAPI, KEELS_ARKUI_ERROR_CODE_GET_INFO_FAILED);
    auto ret = navigationAPI->getRouterPageName(node->uiNodeHandle, buffer, bufferSize, writeLength);
    return static_cast<Keels_ArkUI_ErrorCode>(ret);
}

Keels_ArkUI_ErrorCode OH_ArkUI_GetRouterPagePath(
    Keels_ArkUI_NodeHandle node, char* buffer, int32_t bufferSize, int32_t* writeLength)
{
    CHECK_NULL_RETURN(node, KEELS_ARKUI_ERROR_CODE_PARAM_INVALID);
    CHECK_NULL_RETURN(buffer, KEELS_ARKUI_ERROR_CODE_PARAM_INVALID);
    CHECK_NULL_RETURN(writeLength, KEELS_ARKUI_ERROR_CODE_PARAM_INVALID);
    auto* fullImpl = Keels::Ace::NodeModel::GetFullImpl();
    CHECK_NULL_RETURN(fullImpl, KEELS_ARKUI_ERROR_CODE_GET_INFO_FAILED);
    auto navigationAPI = fullImpl->getNavigation();
    CHECK_NULL_RETURN(navigationAPI, KEELS_ARKUI_ERROR_CODE_GET_INFO_FAILED);
    auto ret = navigationAPI->getRouterPagePath(node->uiNodeHandle, buffer, bufferSize, writeLength);
    return static_cast<Keels_ArkUI_ErrorCode>(ret);
}

Keels_ArkUI_ErrorCode OH_ArkUI_GetRouterPageState(Keels_ArkUI_NodeHandle node, Keels_ArkUI_RouterPageState* state)
{
    CHECK_NULL_RETURN(node, KEELS_ARKUI_ERROR_CODE_PARAM_INVALID);
    CHECK_NULL_RETURN(state, KEELS_ARKUI_ERROR_CODE_PARAM_INVALID);
    auto* fullImpl = Keels::Ace::NodeModel::GetFullImpl();
    CHECK_NULL_RETURN(fullImpl, KEELS_ARKUI_ERROR_CODE_GET_INFO_FAILED);
    auto navigationAPI = fullImpl->getNavigation();
    CHECK_NULL_RETURN(navigationAPI, KEELS_ARKUI_ERROR_CODE_GET_INFO_FAILED);

    auto routerPageState = navigationAPI->getRouterPageState(node->uiNodeHandle);
    if (routerPageState < 0) {
        return KEELS_ARKUI_ERROR_CODE_GET_INFO_FAILED;
    }
    *state = static_cast<Keels_ArkUI_RouterPageState>(routerPageState);
    return KEELS_ARKUI_ERROR_CODE_NO_ERROR;
}

Keels_ArkUI_ErrorCode OH_ArkUI_GetRouterPageId(Keels_ArkUI_NodeHandle node, char* buffer, int32_t bufferSize, int32_t* writeLength)
{
    CHECK_NULL_RETURN(node, KEELS_ARKUI_ERROR_CODE_PARAM_INVALID);
    CHECK_NULL_RETURN(buffer, KEELS_ARKUI_ERROR_CODE_PARAM_INVALID);
    CHECK_NULL_RETURN(writeLength, KEELS_ARKUI_ERROR_CODE_PARAM_INVALID);
    auto* fullImpl = Keels::Ace::NodeModel::GetFullImpl();
    CHECK_NULL_RETURN(fullImpl, KEELS_ARKUI_ERROR_CODE_GET_INFO_FAILED);
    auto navigationAPI = fullImpl->getNavigation();
    CHECK_NULL_RETURN(navigationAPI, KEELS_ARKUI_ERROR_CODE_GET_INFO_FAILED);
    auto ret = navigationAPI->getRouterPageId(node->uiNodeHandle, buffer, bufferSize, writeLength);
    return static_cast<Keels_ArkUI_ErrorCode>(ret);
}
}


#include "native_node_api.h"

#include <hilog/log.h>

#include "arkui_wrapper/native_interface_wrapper.h"

namespace OHOS::Ace::Framework::TNFrontend {
NativeNodeApi::NativeNodeApi() noexcept
{
    KEELS_GET_NATIVE_NODE_API(api_);
}

NativeNodeApi& NativeNodeApi::GetInstance()
{
    static NativeNodeApi instance {};
    return instance;
}

Keels_ArkUI_NodeHandle NativeNodeApi::CreateNode(Keels_ArkUI_NodeType type)
{
    auto node = GetInstance().api_->createNode(type);
    if (node == nullptr) {
        // [TODO] error
    }
    return node;
}

void NativeNodeApi::DisposeNode(Keels_ArkUI_NodeHandle node)
{
    if (node == nullptr) {
        return;
    }
    GetInstance().api_->disposeNode(node);
}

void NativeNodeApi::SetAttribute(
    Keels_ArkUI_NodeHandle node, Keels_ArkUI_NodeAttributeType attribute, const Keels_ArkUI_AttributeItem* item)
{
    auto errCode = GetInstance().api_->setAttribute(node, attribute, item);
    // [TODO] warn or error
}

const Keels_ArkUI_AttributeItem* NativeNodeApi::GetAttribute(
    Keels_ArkUI_NodeHandle node, Keels_ArkUI_NodeAttributeType attribute)
{
    return GetInstance().api_->getAttribute(node, attribute);
}

void NativeNodeApi::ResetAttribute(Keels_ArkUI_NodeHandle node, Keels_ArkUI_NodeAttributeType attribute)
{
    auto errCode = GetInstance().api_->resetAttribute(node, attribute);
    // [TODO] warn or error
}

void NativeNodeApi::AddChild(Keels_ArkUI_NodeHandle parent, Keels_ArkUI_NodeHandle child)
{
    auto errCode = GetInstance().api_->addChild(parent, child);
    if (errCode) {
        // [TODO] error log
    }
}

void NativeNodeApi::AddChildAtIndex(Keels_ArkUI_NodeHandle parent, Keels_ArkUI_NodeHandle child, int32_t index)
{
    auto errCode = GetInstance().api_->insertChildAt(parent, child, index);
    if (errCode) {
        // [TODO] error log
    }
}

void NativeNodeApi::RemoveChild(Keels_ArkUI_NodeHandle parent, Keels_ArkUI_NodeHandle child)
{
    auto errCode = GetInstance().api_->removeChild(parent, child);
    if (errCode) {
        // [TODO] error log
    }
}

void NativeNodeApi::RegisterNodeEvent(
    Keels_ArkUI_NodeHandle node, Keels_ArkUI_NodeEventType eventType, int32_t targetId, void* userData)
{
    auto errCode = GetInstance().api_->registerNodeEvent(node, eventType, targetId, userData);
    if (errCode) {
        // [TODO] error log
    }
}

void NativeNodeApi::UnregisterNodeEvent(Keels_ArkUI_NodeHandle node, Keels_ArkUI_NodeEventType eventType)
{
    GetInstance().api_->unregisterNodeEvent(node, eventType);
}

void NativeNodeApi::AddNodeEventReceiver(
    Keels_ArkUI_NodeHandle node, void (*eventReceiver)(Keels_ArkUI_NodeEvent* event))
{
    auto errCode = GetInstance().api_->addNodeEventReceiver(node, eventReceiver);
    if (errCode) {
        // [TODO] error log
    }
}

void NativeNodeApi::RemoveNodeEventReceiver(
    Keels_ArkUI_NodeHandle node, void (*eventReceiver)(Keels_ArkUI_NodeEvent* event))
{
    auto errCode = GetInstance().api_->removeNodeEventReceiver(node, eventReceiver);
    if (errCode) {
        // [TODO] error log
    }
}

Keels_ArkUI_NativeNodeAPI_1& NativeNodeApi::GetApi()
{
    return *GetInstance().api_;
}

uint32_t NativeNodeApi::GetTotalChildCount(Keels_ArkUI_NodeHandle nodeHandle)
{
    return GetInstance().api_->getTotalChildCount(nodeHandle);
}

void NativeNodeApi::SetEnvLanguage(const std::string& language)
{
    GetInstance().language_ = language;
}

const std::string& NativeNodeApi::GetEnvLanguage()
{
    return GetInstance().language_;
}

NapiEnvironment& NapiEnvironment::GetInstance()
{
    static NapiEnvironment instance {};
    return instance;
}

napi_env NapiEnvironment::GetEnv()
{
    return GetInstance().env_;
}

void NapiEnvironment::SetEnv(napi_env env)
{
    GetInstance().env_ = env;
}

napi_value NapiEnvironment::GetGlobal()
{
    return GetInstance().global_;
}

void NapiEnvironment::SetGlobal(napi_value global)
{
    GetInstance().global_ = global;
}
} // namespace OHOS::Ace::Framework::TNFrontend
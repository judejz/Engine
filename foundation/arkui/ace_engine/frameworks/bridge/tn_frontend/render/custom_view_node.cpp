#include "custom_view_node.h"

#include <hilog/log.h>

#include "pipeline/include/arkui_wrapper/native_node_napi_wrapper.h"
#include "render_node_register.h"

namespace OHOS::Ace::Framework::TNFrontend {

CustomViewNode::CustomViewNode(NodeID id) : RenderNode(id, NativeNodeApi::CreateNode(KEELS_ARKUI_NODE_CUSTOM)) {}

CustomViewNode::~CustomViewNode() noexcept
{
    DisposeJSComponent();
    DisposeContentNode();
}

void CustomViewNode::DisposeJSComponent()
{
    if (componentRef_ == nullptr) {
        return;
    }

    napi_env env = OHOS::Ace::Framework::TNFrontend::NapiEnvironment::GetEnv();
    napi_handle_scope handleScope;
    if (napi_open_handle_scope(env, &handleScope) != napi_ok) {
        OH_LOG_Print(LOG_APP, LOG_ERROR, DEFAULT_LOG_DOMAIN, DEFAULT_LOG_TAG, "Failed to call napi_open_handle_scope");
        return;
    }
    // call napi_close_handle_scope before exit
    auto _1 =
        std::shared_ptr<void>(nullptr, [&env, &handleScope](void*) { napi_close_handle_scope(env, handleScope); });

    napi_value componentContent;
    if (napi_get_reference_value(env, componentRef_, &componentContent) != napi_ok) {
        OH_LOG_Print(
            LOG_APP, LOG_ERROR, DEFAULT_LOG_DOMAIN, DEFAULT_LOG_TAG, "Failed to call napi_get_reference_value");
        return;
    }

    // call napi_reference_unref before exit
    auto _2 = std::shared_ptr<void>(nullptr, [&env, this](void*) {
        uint32_t result = 0;
        if (napi_reference_unref(env, this->componentRef_, &result) != napi_ok) {
            return;
        }
        if (result == 0) {
            napi_delete_reference(env, this->componentRef_);
        }
    });

    napi_value disposeFunc;
    if (napi_get_named_property(env, componentContent, "dispose", &disposeFunc) != napi_ok) {
        OH_LOG_Print(
            LOG_APP, LOG_ERROR, DEFAULT_LOG_DOMAIN, DEFAULT_LOG_TAG, "Failed get property \"dispose\" from component");
        return;
    }
    napi_valuetype disposeFuncType;
    if (napi_typeof(env, disposeFunc, &disposeFuncType) != napi_ok) {
        OH_LOG_Print(
            LOG_APP, LOG_ERROR, DEFAULT_LOG_DOMAIN, DEFAULT_LOG_TAG, "Failed get property disposeFuncType's type");
        return;
    }
    if (disposeFuncType != napi_function) {
        OH_LOG_Print(LOG_APP, LOG_ERROR, DEFAULT_LOG_DOMAIN, DEFAULT_LOG_TAG,
            "Property disposeFuncType's type expect to be function");
        return;
    }
    napi_value result;
    if (napi_call_function(env, componentContent, disposeFunc, 0, {}, &result) != napi_ok) {
        OH_LOG_Print(LOG_APP, LOG_ERROR, DEFAULT_LOG_DOMAIN, DEFAULT_LOG_TAG,
            "Failed to call component's member function dispose");
    }
}

void CustomViewNode::DisposeContentNode()
{
    if (GetNodeHandle() != nullptr && content_ != nullptr) {
        NativeNodeApi::RemoveChild(GetNodeHandle(), content_);
        NativeNodeApi::DisposeNode(content_);
        content_ = nullptr;
    }
}

NodeKind CustomViewNode::GetKind() const
{
    return NodeKind::CUSTOM_VIEW;
}

void CustomViewNode::SetStyle(const Style& style, bool isFirstSet)
{
    if (GetNodeHandle() == nullptr) {
        return;
    }
    if (isFirstSet || GetStyle().justifyContent != style.justifyContent) {
        Keels_ArkUI_Alignment alignment {};
        switch (style.justifyContent) {
            case Justify::FLEX_START:
                alignment = KEELS_ARKUI_ALIGNMENT_TOP_START;
                break;
            case Justify::CENTER:
                alignment = KEELS_ARKUI_ALIGNMENT_TOP;
                break;
            case Justify::FLEX_END:
                alignment = KEELS_ARKUI_ALIGNMENT_TOP_END;
                break;
            default:
                alignment = KEELS_ARKUI_ALIGNMENT_TOP;
        }
        auto alignItem = Utils::GetAttributeItemByNumberValue(alignment);
        NativeNodeApi::SetAttribute(GetNodeHandle(), KEELS_NODE_ALIGNMENT, &alignItem);
    }
    RenderNode::SetStyle(style, isFirstSet);
}

void CustomViewNode::SetCustomViewAttributes(const CustomViewAttributes& attrs, bool isFirstSet)
{
    if (isFirstSet || attrs_ != attrs) {
        attrs_ = attrs;
        dirty_ = true;
        RenderNodeRegister::AddDirtyNodeId(GetID());
    }
}

void CustomViewNode::SetCustomViewAttributes(CustomViewAttributes&& attrs, bool isFirstSet)
{
    if (isFirstSet || attrs_ != attrs) {
        attrs_ = attrs;
        dirty_ = true;
        RenderNodeRegister::AddDirtyNodeId(GetID());
    }
}

void CustomViewNode::SetCustomStyles(const std::string& customStyles)
{
    if (customStyles_ != customStyles) {
        customStyles_ = customStyles;
        dirty_ = true;
        RenderNodeRegister::AddDirtyNodeId(GetID());
    }
}

void CustomViewNode::Build()
{
    if (content_ != nullptr) {
        return;
    }

    napi_env env = TNFrontend::NapiEnvironment::GetEnv();
    napi_value builderCallback;
    napi_get_reference_value(env, attrs_.builderCallbackRef, &builderCallback);
    if (builderCallback == nullptr) {
        OH_LOG_Print(LOG_APP, LOG_ERROR, DEFAULT_LOG_DOMAIN, DEFAULT_LOG_TAG,
            "Failed to get BuilderCallback for custom view %{public}s", attrs_.viewID.c_str());
        return;
    }
    napi_status status;
    napi_value vNid = nullptr;
    status = napi_create_int32(env, GetID(), &vNid);
    if (status != napi_ok || vNid == nullptr) {
        OH_LOG_Print(LOG_APP, LOG_ERROR, DEFAULT_LOG_DOMAIN, DEFAULT_LOG_TAG,
            "Failed to call napi_create_int32 for createId, status = %{public}d", status);
        return;
    }
    napi_value tnViewId = nullptr;
    status = napi_create_string_utf8(env, attrs_.viewID.c_str(), attrs_.viewID.size(), &tnViewId);
    if (status != napi_ok || tnViewId == nullptr) {
        OH_LOG_Print(LOG_APP, LOG_ERROR, DEFAULT_LOG_DOMAIN, DEFAULT_LOG_TAG,
            "Failed to call napi_create_string_utf8 for id=%{public}s, status=%{public}d", attrs_.viewID.c_str(),
            status);
        return;
    }
    if (attrs_.customAttrs.empty()) {
        OH_LOG_Print(LOG_APP, LOG_DEBUG, DEFAULT_LOG_DOMAIN, DEFAULT_LOG_TAG, "Custom Attribute is empty");
        return;
    }
    napi_value attr;
    status = napi_create_string_utf8(env, attrs_.customAttrs.c_str(), attrs_.customAttrs.size(), &attr);
    if (status != napi_ok || attr == nullptr) {
        OH_LOG_Print(LOG_APP, LOG_ERROR, DEFAULT_LOG_DOMAIN, DEFAULT_LOG_TAG,
            "Failed to call napi_create_string_utf8 for attr %{public}s, status=%{public}d", attrs_.customAttrs.c_str(),
            status);
        return;
    }
    if (customStyles_.empty()) {
        OH_LOG_Print(LOG_APP, LOG_DEBUG, DEFAULT_LOG_DOMAIN, DEFAULT_LOG_TAG, "Custom Style is empty");
        return;
    }
    napi_value styles = nullptr;
    status = napi_create_string_utf8(env, customStyles_.c_str(), customStyles_.size(), &styles);
    if (status != napi_ok || styles == nullptr) {
        OH_LOG_Print(LOG_APP, LOG_ERROR, DEFAULT_LOG_DOMAIN, DEFAULT_LOG_TAG,
            "Failed to call napi_create_string_utf8 for style %{public}s, status=%{public}d", customStyles_.c_str(),
            status);
        return;
    }
    if (attrs_.customEvents.empty()) {
        OH_LOG_Print(LOG_APP, LOG_DEBUG, DEFAULT_LOG_DOMAIN, DEFAULT_LOG_TAG, "Custom Events is empty");
        return;
    }
    napi_value events = nullptr;
    status = napi_create_string_utf8(env, attrs_.customEvents.c_str(), attrs_.customEvents.size(), &events);
    if (status != napi_ok || events == nullptr) {
        OH_LOG_Print(LOG_APP, LOG_ERROR, DEFAULT_LOG_DOMAIN, DEFAULT_LOG_TAG,
            "Failed to call napi_create_string_utf8 events %{public}s, status=%{public}d", attrs_.customEvents.c_str(),
            status);
        return;
    }
    napi_value name = nullptr;
    status = napi_create_string_utf8(env, attrs_.realName.c_str(), attrs_.realName.size(), &name);
    if (status != napi_ok || name == nullptr) {
        OH_LOG_Print(LOG_APP, LOG_ERROR, DEFAULT_LOG_DOMAIN, DEFAULT_LOG_TAG,
            "Failed to call napi_create_string_utf8 for name lottie, status=%{public}d", status);
        return;
    }
    napi_value argv[6] = { name, attr, events, styles, vNid, tnViewId };
    napi_value componentContent = nullptr;
    status =
        napi_call_function(env, TNFrontend::NapiEnvironment::GetGlobal(), builderCallback, 6, argv, &componentContent);
    if (status != napi_ok || componentContent == nullptr) {
        OH_LOG_Print(LOG_APP, LOG_ERROR, DEFAULT_LOG_DOMAIN, DEFAULT_LOG_TAG,
            "Failed to call SilkBuildCallback function, status=%{public}d", status);
        return;
    }
    auto code = Keels_ArkUI_GetNodeHandleFromNapiValue(env, componentContent, &content_);
    if (code != ARKUI_ERROR_CODE_NO_ERROR || content_ == nullptr) {
        OH_LOG_Print(LOG_APP, LOG_ERROR, DEFAULT_LOG_DOMAIN, DEFAULT_LOG_TAG,
            "OH_ArkUI_GetNodeHandleFromNapiValue failed, error code=%{public}d", code);
    }
    status = napi_create_reference(env, componentContent, 1, &componentRef_);
    if (status != napi_ok || componentRef_ == nullptr) {
        OH_LOG_Print(LOG_APP, LOG_ERROR, DEFAULT_LOG_DOMAIN, DEFAULT_LOG_TAG,
            "Failed to call napi_create_reference, status=%{public}d", status);
        return;
    }
    if (GetNodeHandle() != nullptr && content_ != nullptr) {
        NativeNodeApi::AddChild(GetNodeHandle(), content_);
    }
}

void CustomViewNode::FlushDirty()
{
    if (!dirty_) {
        return;
    }
    DisposeJSComponent();
    DisposeContentNode();
    dirty_ = false;
    Build();
}

LottieNode::LottieNode(NodeID id) : CustomViewNode(id) {}

NodeKind LottieNode::GetKind() const
{
    return NodeKind::LOTTIE;
}
} // namespace OHOS::Ace::Framework::TNFrontend

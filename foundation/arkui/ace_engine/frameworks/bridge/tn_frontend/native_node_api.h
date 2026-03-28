#ifndef TNFRONTEND_RENDER_NATIVENODEAPI_H
#define TNFRONTEND_RENDER_NATIVENODEAPI_H

#include "arkui_wrapper/native_node_wrapper.h"
#include <unordered_map>
#include <string>
#include <js_native_api.h>
#include <napi/native_api.h>

namespace OHOS::Ace::Framework::TNFrontend {
class NativeNodeApi {
public:
    static Keels_ArkUI_NodeHandle CreateNode(Keels_ArkUI_NodeType type);
    static void DisposeNode(Keels_ArkUI_NodeHandle node);
    static void SetAttribute(
        Keels_ArkUI_NodeHandle node, Keels_ArkUI_NodeAttributeType attribute, const Keels_ArkUI_AttributeItem* item);
    static const Keels_ArkUI_AttributeItem* GetAttribute(
        Keels_ArkUI_NodeHandle node, Keels_ArkUI_NodeAttributeType attribute);
    static void ResetAttribute(Keels_ArkUI_NodeHandle node, Keels_ArkUI_NodeAttributeType attribute);
    static void AddChild(Keels_ArkUI_NodeHandle parent, Keels_ArkUI_NodeHandle child);
    static void AddChildAtIndex(Keels_ArkUI_NodeHandle parent, Keels_ArkUI_NodeHandle child, int32_t index);
    static void RemoveChild(Keels_ArkUI_NodeHandle parent, Keels_ArkUI_NodeHandle child);
    static void RegisterNodeEvent(
        Keels_ArkUI_NodeHandle node, Keels_ArkUI_NodeEventType eventType, int32_t targetId, void* userData);
    static void UnregisterNodeEvent(Keels_ArkUI_NodeHandle node, Keels_ArkUI_NodeEventType eventType);
    static void AddNodeEventReceiver(Keels_ArkUI_NodeHandle node, void (*eventReceiver)(Keels_ArkUI_NodeEvent* event));
    static void RemoveNodeEventReceiver(
        Keels_ArkUI_NodeHandle node, void (*eventReceiver)(Keels_ArkUI_NodeEvent* event));
    static uint32_t GetTotalChildCount(Keels_ArkUI_NodeHandle nodeHandle);
    static void SetEnvLanguage(const std::string& language);
    static const std::string& GetEnvLanguage();

    static Keels_ArkUI_NativeNodeAPI_1& GetApi();

private:
    NativeNodeApi() noexcept;
    ~NativeNodeApi() = default;
    static NativeNodeApi& GetInstance();

    Keels_ArkUI_NativeNodeAPI_1* api_ = nullptr;
    std::string language_ = "";
};

class NapiEnvironment {
public:
    static napi_env GetEnv();
    static void SetEnv(napi_env env);
    static napi_value GetGlobal();
    static void SetGlobal(napi_value global);

private:
    NapiEnvironment() noexcept {}
    ~NapiEnvironment() = default;
    static NapiEnvironment& GetInstance();

    napi_env env_ = nullptr;
    napi_value global_ = nullptr;
};

} // namespace OHOS::Ace::Framework::TNFrontend

#endif // TNFRONTEND_RENDER_NATIVENODEAPI_H

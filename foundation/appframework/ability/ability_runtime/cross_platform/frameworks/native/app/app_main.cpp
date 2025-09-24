/*
 * Copyright (c) 2023 Huawei Device Co., Ltd.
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

#include "app_main.h"

#include <string>

#ifdef ANDROID_PLATFORM
#include <EGL/egl.h>
#endif

#include "ability.h"
#include "ability_delegator.h"
#include "ability_delegator_registry.h"
#include "ability_delegator_args.h"
#include "application_context.h"
#include "ability_context_adapter.h"
#include "cj_runtime.h"
#include "hilog.h"
#include "runtime.h"
#include "stage_asset_provider.h"

#include "base/log/ace_trace.h"
#include "base/utils/string_utils.h"
#include "base/thread/background_task_executor.h"

// ohos platform
#include <napi/native_api.h>
#include <hilog/log.h>
#include <ace/xcomponent/native_interface_xcomponent.h>

namespace OHOS {

namespace Rosen {
void ClearRSImageCache();
void CreateOhosWindow(void*);
}

namespace Ace {
void RosenSvgPainterInitFontType();

#ifdef ANDROID_PLATFORM
void PreloadPatterMap(const std::string& prefix);
#endif

#ifdef IOS_PLATFORM
void PreloadPatterMap(const std::string& appRes, const std::string& sysRes);
#endif

namespace NG {
void TxtFontCollectionWarmup();
void OhosCreateFrameNodeTree();
}

} // namespace Ace

namespace Media {
void InitImageSourceformatAgentMap();
void InitExifMetadatFormatterValueFormatConvertConfig();
} // namespace Media
namespace Rosen {
void StartRSRenderThread();
};

namespace AbilityRuntime {
namespace Platform {
std::shared_ptr<AppMain> AppMain::instance_ = nullptr;
std::mutex AppMain::mutex_;
AppMain::AppMain()
{
    runner_ = AppExecFwk::EventRunner::Current();
    eventHandler_ = std::make_shared<AppExecFwk::EventHandler>(runner_);
}

AppMain::~AppMain() {}

std::shared_ptr<AppMain> AppMain::GetInstance()
{
    if (instance_ == nullptr) {
        std::lock_guard<std::mutex> lock(mutex_);
        if (instance_ == nullptr) {
            instance_ = std::make_shared<AppMain>();
        }
    }

    return instance_;
}

void AppMain::LaunchApplication(bool isCopyNativeLibs)
{
    if (!eventHandler_) {
        HILOG_ERROR("eventHandler_ is nullptr");
        return;
    }

    // OHOS::Ace::BackgroundTaskExecutor::GetInstance().PostTask([]() { OHOS::Ace::RosenSvgPainterInitFontType(); })

    OHOS::Ace::BackgroundTaskExecutor::GetInstance().PostTask([]() {
        OHOS::Media::InitImageSourceformatAgentMap();
        OHOS::Media::InitExifMetadatFormatterValueFormatConvertConfig();
    });

#ifdef ANDROID_PLATFORM
    OHOS::Ace::BackgroundTaskExecutor::GetInstance().PostTask([]() {
        OHOS::Ace::PreloadPatterMap(
            AbilityRuntime::Platform::StageAssetProvider::GetInstance()->GetResourcesFilePrefixPath());
    });
#endif

#ifdef IOS_PLATFORM
    std::string appRes;
    std::string sysRes;
    AbilityRuntime::Platform::StageAssetProvider::GetInstance()->GetResIndexPath("entry", appRes, sysRes);
    OHOS::Ace::BackgroundTaskExecutor::GetInstance().PostTask(
        [appRes, sysRes]() { OHOS::Ace::PreloadPatterMap(appRes, sysRes); });
#endif

#ifdef ANDROID_PLATFORM
    OHOS::Ace::BackgroundTaskExecutor::GetInstance().PostTask([]() { eglGetDisplay((void*)0); });
#endif

    OHOS::Ace::BackgroundTaskExecutor::GetInstance().PostTask([]() { OHOS::Ace::NG::TxtFontCollectionWarmup(); });

    auto task = [isCopyNativeLibs]() { AppMain::GetInstance()->ScheduleLaunchApplication(isCopyNativeLibs); };
    eventHandler_->PostTask(task);
}

void AppMain::ScheduleLaunchApplication(bool isCopyNativeLibs)
{
    HILOG_INFO("AppMain schedule launch application.");
    Ace::AceScopedTrace trace("ScheduleLaunchApplication");

    bundleContainer_ = std::make_shared<AppExecFwk::BundleContainer>();
    if (bundleContainer_ == nullptr) {
        HILOG_ERROR("bundleContainer_ is nullptr");
        return;
    }

    auto moduleList = StageAssetManager::GetInstance()->GetModuleJsonBufferList();
    HILOG_INFO("module list size: %{public}d", static_cast<int32_t>(moduleList.size()));
    if (!moduleList.empty()) {
        bundleContainer_->LoadBundleInfos(moduleList);
    }
    bundleContainer_->SetAppCodePath(StageAssetManager::GetInstance()->GetBundleCodeDir());
    bundleContainer_->SetPidAndUid(pid_, uid_);
#ifdef ANDROID_PLATFORM
    auto bundleName = bundleContainer_->GetBundleName();
    if (isCopyNativeLibs && !bundleName.empty()) {
        StageAssetManager::GetInstance()->CopyNativeLibToAppDataModuleDir(bundleName);
    }
#endif
    application_ = std::make_shared<Application>();
    if (application_ == nullptr) {
        HILOG_ERROR("application_ is nullptr");
        return;
    }
    application_->SetBundleContainer(bundleContainer_);

    auto applicationContext = ApplicationContext::GetInstance();
    if (applicationContext == nullptr) {
        HILOG_ERROR("applicationContext is nullptr");
        return;
    }
    applicationContext->SetBundleContainer(bundleContainer_);
    ParseBundleComplete();

    HILOG_INFO("Launch application success.");
}

void AppMain::PrepareAbilityDelegator(const std::string& bundleName, const std::string& moduleName,
    const std::string& testRunerName, const std::string& timeout)
{
    auto task = [bundleName, moduleName, testRunerName, timeout]() {
        AppMain::GetInstance()->CreateAbilityDelegator(bundleName, moduleName, testRunerName, timeout);
    };
    eventHandler_->PostTask(task);
}

void AppMain::CreateAbilityDelegator(const std::string& bundleName, const std::string& moduleName,
    const std::string& testRunerName, const std::string& timeout)
{
    HILOG_INFO("PrepareAbilityDelegator for Stage model.");
    Want want;
    want.SetBundleName(bundleName);
    want.SetModuleName(moduleName);
    want.SetAbilityName(testRunerName);
    want.SetParam("timeout", timeout);
    auto args = std::make_shared<AppExecFwk::AbilityDelegatorArgs>(want);
    auto applicationContext = ApplicationContext::GetInstance();
    std::unique_ptr<AppExecFwk::TestRunner> testRunner =
        AppExecFwk::TestRunner::Create(application_->GetRuntime(), args, false, bundleContainer_->GetBundleInfo());
    HILOG_INFO("PrepareAbilityDelegator create TestRunner.");
    if (testRunner == nullptr) {
        HILOG_WARN("AbilityDelegator: testRunner is null.");
        return;
    }
    auto delegator = std::make_shared<AppExecFwk::AbilityDelegator>(applicationContext, std::move(testRunner));
    if (delegator == nullptr) {
        HILOG_WARN("AbilityDelegator: delegator is null.");
        return;
    }
    AppExecFwk::AbilityDelegatorRegistry::RegisterInstance(delegator, args);
    delegator->Prepare();
}

bool AppMain::CreateRuntime(const std::string& bundleName, bool isBundle, bool isCJApp)
{
    HILOG_INFO("AppMain::CreateRuntime,bundleName:%{public}s,isBundle:%{public}d,isCJApp:%{public}d",
        bundleName.c_str(), isBundle, isCJApp);
    OHOS::AbilityRuntime::Runtime::Options options;
    options.lang = isCJApp ? AbilityRuntime::Runtime::Language::CJ : AbilityRuntime::Runtime::Language::JS;
    options.loadAce = true;
    options.eventRunner = runner_;
    options.codePath = StageAssetManager::GetInstance()->GetBundleCodeDir();
    options.bundleName = bundleName;
    options.isBundle = isBundle;
    options.appLibPath = StageAssetManager::GetInstance()->GetAppLibDir();
#ifdef ANDROID_PLATFORM
    options.appDataLibPath = StageAssetManager::GetInstance()->GetAppDataLibDir();
#endif
    HILOG_INFO("AppMain::CreateRuntime options.lang: %{public}d", options.lang);
    auto runtime = AbilityRuntime::Runtime::Create(options);
    if (runtime == nullptr) {
        return false;
    }

    application_->SetRuntime(std::move(runtime));
    return true;
}

void AppMain::ParseBundleComplete()
{
    if (bundleContainer_ == nullptr) {
        HILOG_ERROR("bundleContainer_ is nullptr");
        return;
    }

    auto applicationContext = ApplicationContext::GetInstance();
    if (applicationContext == nullptr) {
        HILOG_ERROR("applicationContext is nullptr");
        return;
    }

    auto applicationInfo = bundleContainer_->GetApplicationInfo();
    if (applicationInfo != nullptr) {
        applicationContext->SetApplicationInfo(applicationInfo);
    }
    application_->SetApplicationContext(applicationContext);

    auto bundleInfo = bundleContainer_->GetBundleInfo();
    if (applicationInfo == nullptr || bundleInfo == nullptr) {
        HILOG_ERROR("applicationInfo or bundleInfo is nullptr.");
        return;
    }

    if (!CreateRuntime(applicationInfo->bundleName,
            bundleInfo->hapModuleInfos.back().compileMode != AppExecFwk::CompileMode::ES_MODULE,
            AbilityRuntime::CJRuntime::IsCJAbility(bundleInfo->hapModuleInfos.back().srcEntrance))) {
        HILOG_ERROR("runtime create failed.");
        return;
    }
}

void AppMain::DispatchOnCreate(const std::string& instanceName, const std::string& params)
{
    HILOG_INFO("DispatchOnCreate called");
    if (!eventHandler_) {
        HILOG_ERROR("eventHandler_ is nullptr");
        return;
    }
    eventHandler_->PostTask([]() { OHOS::Rosen::StartRSRenderThread(); });
    auto task = [instanceName, params]() { AppMain::GetInstance()->HandleDispatchOnCreate(instanceName, params); };
    eventHandler_->PostTask(task);
}

void AppMain::DispatchOnNewWant(const std::string& instanceName)
{
    HILOG_INFO("DispatchOnNewWant called.");
    if (!eventHandler_) {
        HILOG_ERROR("eventHandler_ is nullptr");
        return;
    }
    auto task = [instanceName]() { AppMain::GetInstance()->HandleDispatchOnNewWant(instanceName); };
    eventHandler_->PostTask(task);
}

void AppMain::DispatchOnForeground(const std::string& instanceName)
{
    HILOG_INFO("DispatchOnForeground called.");
    if (!eventHandler_) {
        HILOG_ERROR("eventHandler_ is nullptr");
        return;
    }
    auto task = [instanceName]() { AppMain::GetInstance()->HandleDispatchOnForeground(instanceName); };
    eventHandler_->PostTask(task);
}

void AppMain::DispatchOnBackground(const std::string& instanceName)
{
    HILOG_INFO("DispatchOnBackground called.");
    if (!eventHandler_) {
        HILOG_ERROR("eventHandler_ is nullptr");
        return;
    }
    auto task = [instanceName]() { AppMain::GetInstance()->HandleDispatchOnBackground(instanceName); };
    eventHandler_->PostSyncTask(task);
    eventHandler_->PostSyncTask([]() { OHOS::Rosen::ClearRSImageCache(); });
}

void AppMain::DispatchOnDestroy(const std::string& instanceName)
{
    HILOG_INFO("DispatchOnDestroy called.");
    if (!eventHandler_) {
        HILOG_ERROR("eventHandler_ is nullptr");
        return;
    }
    auto task = [instanceName]() { AppMain::GetInstance()->HandleDispatchOnDestroy(instanceName); };
    eventHandler_->PostSyncTask(task);
    eventHandler_->PostSyncTask([]() { OHOS::Rosen::ClearRSImageCache(); });
}

void AppMain::OnConfigurationUpdate(const std::string& jsonConfiguration)
{
    HILOG_INFO("OnConfigurationUpdate called.");
    if (!eventHandler_) {
        HILOG_ERROR("eventHandler_ is nullptr");
        return;
    }
    auto task = [jsonConfiguration]() { AppMain::GetInstance()->HandleOnConfigurationUpdate(jsonConfiguration); };
    eventHandler_->PostTask(task);
}

void AppMain::InitConfiguration(const std::string& jsonConfiguration)
{
    HILOG_INFO("InitConfiguration called.");
    if (!eventHandler_) {
        HILOG_ERROR("eventHandler_ is nullptr");
        return;
    }
    auto task = [jsonConfiguration]() { AppMain::GetInstance()->HandleInitConfiguration(jsonConfiguration); };
    eventHandler_->PostTask(task);
}

void AppMain::HandleDispatchOnCreate(const std::string& instanceName, const std::string& params)
{
    HILOG_INFO("HandleDispatchOnCreate called, instanceName: %{public}s", instanceName.c_str());
    if (application_ == nullptr) {
        HILOG_ERROR("application_ is nullptr");
        return;
    }
    auto want = TransformToWant(instanceName);
    std::string moduleName = want.GetModuleName();
    auto hapModuleInfo = bundleContainer_->GetHapModuleInfo(moduleName);
    if (hapModuleInfo == nullptr) {
        auto moduleList = StageAssetManager::GetInstance()->GetModuleJsonBufferList();
        auto jsonFile = StageAssetManager::GetInstance()->GetAppDataModuleDir() + '/' + moduleName + "/module.json";
        auto dynamicModuleJson = StageAssetManager::GetInstance()->GetBufferByAppDataPath(jsonFile);
        if (dynamicModuleJson.size() > 0) {
            moduleList.emplace_back(dynamicModuleJson);
            HILOG_INFO("stage dynamic module list size: %{public}d", static_cast<int32_t>(moduleList.size()));
            bundleContainer_->LoadBundleInfos(moduleList);
            if (application_->GetRuntime() == nullptr) {
                ParseBundleComplete();
                hapModuleInfo = bundleContainer_->GetHapModuleInfo(moduleName);
            }
        }
    }

#ifdef ANDROID_PLATFORM
    std::vector<std::string> moduleNames { moduleName };
    if (hapModuleInfo != nullptr) {
        auto dependencies = hapModuleInfo->dependencies;
        if (!dependencies.empty()) {
            for (const auto& dependency : dependencies) {
                StageAssetManager::GetInstance()->CopyHspResourcePath(dependency);
                moduleNames.emplace_back(dependency);
            }
        }
    }
    StageAssetManager::GetInstance()->SetNativeLibPaths(hapModuleInfo->bundleName, moduleNames);
#endif
    application_->HandleAbilityStage(TransformToWant(instanceName, params));
}

void AppMain::HandleDispatchOnNewWant(const std::string& instanceName)
{
    HILOG_INFO("HandleDispatchOnNewWant called.");
    if (application_ == nullptr) {
        HILOG_ERROR("application_ is nullptr");
        return;
    }

    application_->DispatchOnNewWant(TransformToWant(instanceName));
}

void AppMain::HandleDispatchOnForeground(const std::string& instanceName)
{
    HILOG_INFO("DispatchOnForeground called.");
    if (application_ == nullptr) {
        HILOG_ERROR("application_ is nullptr");
        return;
    }

    application_->DispatchOnForeground(TransformToWant(instanceName));
}

void AppMain::HandleDispatchOnBackground(const std::string& instanceName)
{
    HILOG_INFO("DispatchOnBackground called.");
    if (application_ == nullptr) {
        HILOG_ERROR("application_ is nullptr");
        return;
    }

    application_->DispatchOnBackground(TransformToWant(instanceName));
}

void AppMain::HandleDispatchOnDestroy(const std::string& instanceName)
{
    HILOG_INFO("DispatchOnDestroy called.");
    if (application_ == nullptr) {
        HILOG_ERROR("application_ is nullptr");
        return;
    }

    application_->DispatchOnDestroy(TransformToWant(instanceName));
}

void AppMain::HandleOnConfigurationUpdate(const std::string& jsonConfiguration)
{
    HILOG_INFO("OnConfigurationUpdate called.");
    if (application_ == nullptr) {
        HILOG_ERROR("application_ is nullptr");
        return;
    }
    Configuration configuration;
    configuration.ReadFromJsonConfiguration(jsonConfiguration);
    application_->OnConfigurationUpdate(configuration);
}

void AppMain::HandleInitConfiguration(const std::string& jsonConfiguration)
{
    HILOG_INFO("InitConfiguration called.");
    if (application_ == nullptr) {
        HILOG_ERROR("application_ is nullptr");
        return;
    }
    Configuration configuration;
    configuration.ReadFromJsonConfiguration(jsonConfiguration);
    application_->InitConfiguration(configuration);
}

Want AppMain::TransformToWant(const std::string& instanceName, const std::string& params)
{
    std::vector<std::string> nameStrs;
    Ace::StringUtils::StringSplitter(instanceName, ':', nameStrs);
    for (auto str : nameStrs) {
        HILOG_INFO("TransformToWant::str : %{public}s", str.c_str());
    }

    Want want;
    if (nameStrs.size() == 4) {
        want.SetBundleName(nameStrs[0]);
        want.SetModuleName(nameStrs[1]);
        want.SetAbilityName(nameStrs[2]);
        want.SetParam(Want::ABILITY_ID, nameStrs[3]);
        want.SetParam(Want::INSTANCE_NAME, instanceName);
    }
    want.ParseJson(params);
    return want;
}

void AppMain::SetPidAndUid(int32_t pid, int32_t uid)
{
    HILOG_INFO("set pid: %{public}d, uid: %{public}d", pid, uid);
    pid_ = pid;
    uid_ = uid;
}

bool AppMain::IsSingleton(const std::string& moduleName, const std::string& abilityName)
{
    if (bundleContainer_ == nullptr) {
        HILOG_ERROR("bundleContainer_ is nullptr");
        return false;
    }
    auto abilityInfo = bundleContainer_->GetAbilityInfo(moduleName, abilityName);
    if (abilityInfo == nullptr) {
        HILOG_ERROR("abilityInfo is nullptr");
        return false;
    }
    return (abilityInfo->launchMode == AppExecFwk::LaunchMode::SINGLETON);
}

void AppMain::DispatchOnAbilityResult(
    const std::string& instanceName, int32_t requestCode, int32_t resultCode, const std::string& resultWant)
{
    HILOG_INFO("called");
    if (!eventHandler_) {
        HILOG_ERROR("eventHandler_ is nullptr");
        return;
    }
    auto task = [instanceName, requestCode, resultCode, resultWant]() {
        AppMain::GetInstance()->HandleDispatchOnAbilityResult(instanceName, requestCode, resultCode, resultWant);
    };
    eventHandler_->PostTask(task);
}

void AppMain::HandleDispatchOnAbilityResult(
    const std::string& instanceName, int32_t requestCode, int32_t resultCode, const std::string& resultWant)
{
    HILOG_INFO("called, instanceName: %{public}s, resultWant: %{public}s", instanceName.c_str(), resultWant.c_str());
    if (application_ == nullptr) {
        HILOG_ERROR("application_ is nullptr");
        return;
    }
    Want abilityResultWant;
    abilityResultWant.ParseJson(resultWant);
    application_->DispatchOnAbilityResult(TransformToWant(instanceName), requestCode, resultCode, abilityResultWant);
}

void AppMain::ParseHspModuleJson(const std::string& moduleName)
{
    if (bundleContainer_ == nullptr) {
        HILOG_ERROR("bundleContainer_ is nullptr");
        return;
    }
    auto hapModuleInfo = bundleContainer_->GetHapModuleInfo(moduleName);
    if (hapModuleInfo != nullptr) {
        HILOG_WARN("Module has been parsed");
        return;
    }
    auto jsonFile = StageAssetManager::GetInstance()->GetAppDataModuleDir() + '/' + moduleName + "/module.json";
    auto dynamicModuleJson = StageAssetManager::GetInstance()->GetBufferByAppDataPath(jsonFile);
    if (dynamicModuleJson.empty()) {
        HILOG_ERROR("Get buffer by module path failed.");
        return;
    }
    std::list<std::vector<uint8_t>> moduleList { dynamicModuleJson };
    bundleContainer_->LoadBundleInfos(moduleList);
}

} // namespace Platform
} // namespace AbilityRuntime
} // namespace OHOS

// ohos platform
void OhosPrintLog(const char *msg) {
    OH_LOG_Print(LOG_APP, LOG_ERROR, LOG_DOMAIN, "[cjmp]", msg);
}

#include "foundation/arkui/ace_engine/interfaces/native/native_node.h"
#include "foundation/arkui/ace_engine/interfaces/native/native_interface.h"
#include "foundation/arkui/ace_engine/interfaces/native/native_node_napi.h"

class NativeModuleInstance {
public:
    static NativeModuleInstance *GetInstance() {
        static NativeModuleInstance instance;
        return &instance;
    }

    NativeModuleInstance() {
        // 获取NDK接口的函数指针结构体对象，用于后续操作。
        OH_ArkUI_GetModuleInterface(ARKUI_NATIVE_NODE, ArkUI_NativeNodeAPI_1, arkUINativeNodeApi_);
        assert(arkUINativeNodeApi_);
    }
    // 暴露给其他模块使用。
    ArkUI_NativeNodeAPI_1 *GetNativeNodeAPI() { return arkUINativeNodeApi_; }

private:
    ArkUI_NativeNodeAPI_1 *arkUINativeNodeApi_ = nullptr;
};

class ArkUIBaseNode {
public:
    explicit ArkUIBaseNode(ArkUI_NodeHandle handle)
        : handle_(handle), nativeModule_(NativeModuleInstance::GetInstance()->GetNativeNodeAPI()) {}

    virtual ~ArkUIBaseNode() {
        // 封装析构函数，实现子节点移除功能。
        if (!children_.empty()) {
            for (const auto& child : children_) {
                nativeModule_->removeChild(handle_, child->GetHandle());
            }
            children_.clear();
        }
        // 封装析构函数，统一回收节点资源。 
        nativeModule_->disposeNode(handle_);
    }

    void AddChild(const std::shared_ptr<ArkUIBaseNode> &child) {
        children_.emplace_back(child);
        OnAddChild(child);
    }

    void RemoveChild(const std::shared_ptr<ArkUIBaseNode> &child) {
        children_.remove(child);
        OnRemoveChild(child);
    }

    void InsertChild(const std::shared_ptr<ArkUIBaseNode> &child, int32_t index) {
        if (index >= children_.size()) {
            AddChild(child);
        } else {
            auto iter = children_.begin();
            std::advance(iter, index);
            children_.insert(iter, child);
            OnInsertChild(child, index);
        }
    }

    ArkUI_NodeHandle GetHandle() const { return handle_; }

protected:
    // 针对父容器子类需要重载下面的函数，实现组件挂载和卸载。
    virtual void OnAddChild(const std::shared_ptr<ArkUIBaseNode> &child) {}
    virtual void OnRemoveChild(const std::shared_ptr<ArkUIBaseNode> &child) {}
    virtual void OnInsertChild(const std::shared_ptr<ArkUIBaseNode> &child, int32_t index) {}

    ArkUI_NodeHandle handle_;
    ArkUI_NativeNodeAPI_1 *nativeModule_ = nullptr;

private:
    std::list<std::shared_ptr<ArkUIBaseNode>> children_;
};

class ArkUINode : public ArkUIBaseNode {
public:
    explicit ArkUINode(ArkUI_NodeHandle handle) : ArkUIBaseNode(handle) {}

    ~ArkUINode() override {}

    // NDK相关通用属性调用封装
    void SetWidth(float width) {
        assert(handle_);
        ArkUI_NumberValue value[] = {{.f32 = width}};
        ArkUI_AttributeItem item = {value, 1};
        nativeModule_->setAttribute(handle_, NODE_WIDTH, &item);
    }
    void SetPercentWidth(float percent) {
        assert(handle_);
        ArkUI_NumberValue value[] = {{.f32 = percent}};
        ArkUI_AttributeItem item = {value, 1};
        nativeModule_->setAttribute(handle_, NODE_WIDTH_PERCENT, &item);
    }
    void SetHeight(float height) {
        assert(handle_);
        ArkUI_NumberValue value[] = {{.f32 = height}};
        ArkUI_AttributeItem item = {value, 1};
        nativeModule_->setAttribute(handle_, NODE_HEIGHT, &item);
    }
    void SetPercentHeight(float percent) {
        assert(handle_);
        ArkUI_NumberValue value[] = {{.f32 = percent}};
        ArkUI_AttributeItem item = {value, 1};
        nativeModule_->setAttribute(handle_, NODE_HEIGHT_PERCENT, &item);
    }
    void SetBackgroundColor(uint32_t color) {
        assert(handle_);
        ArkUI_NumberValue value[] = {{.u32 = color}};
        ArkUI_AttributeItem item = {value, 1};
        nativeModule_->setAttribute(handle_, NODE_BACKGROUND_COLOR, &item);
    }

protected:
    // 组件树操作的实现类对接。
    void OnAddChild(const std::shared_ptr<ArkUIBaseNode> &child) override {
        nativeModule_->addChild(handle_, child->GetHandle());
    }
    void OnRemoveChild(const std::shared_ptr<ArkUIBaseNode> &child) override {
        nativeModule_->removeChild(handle_, child->GetHandle());
    }
    void OnInsertChild(const std::shared_ptr<ArkUIBaseNode> &child, int32_t index) override {
        nativeModule_->insertChildAt(handle_, child->GetHandle(), index);
    }
};

class ArkUICustomNode : public ArkUINode {
public:
    ArkUICustomNode()
        : ArkUINode((NativeModuleInstance::GetInstance()->GetNativeNodeAPI())->createNode(ARKUI_NODE_CUSTOM)) {}
};

class ArkUITextNode : public ArkUINode {
public:
    ArkUITextNode()
        : ArkUINode((NativeModuleInstance::GetInstance()->GetNativeNodeAPI())->createNode(ARKUI_NODE_TEXT)) {}
    // 文本属性NDK接口封装。
    void SetFontSize(float fontSize) {
        assert(handle_);
        ArkUI_NumberValue value[] = {{.f32 = fontSize}};
        ArkUI_AttributeItem item = {value, 1};
        nativeModule_->setAttribute(handle_, NODE_FONT_SIZE, &item);
    }
    void SetFontColor(uint32_t color) {
        assert(handle_);
        ArkUI_NumberValue value[] = {{.u32 = color}};
        ArkUI_AttributeItem item = {value, 1};
        nativeModule_->setAttribute(handle_, NODE_FONT_COLOR, &item);
    }
    void SetTextContent(const std::string &content) {
        assert(handle_);
        ArkUI_AttributeItem item = {nullptr, 0, content.c_str()};
        nativeModule_->setAttribute(handle_, NODE_TEXT_CONTENT, &item);
    }
    void SetTextAlign(ArkUI_TextAlignment align) {
        assert(handle_);
        ArkUI_NumberValue value[] = {{.i32 = align}};
        ArkUI_AttributeItem item = {value, 1};
        nativeModule_->setAttribute(handle_, NODE_TEXT_ALIGN, &item);
    }
};

class ArkUIListItemNode : public ArkUINode {
public:
    ArkUIListItemNode()
        : ArkUINode((NativeModuleInstance::GetInstance()->GetNativeNodeAPI())->createNode(ARKUI_NODE_LIST_ITEM)) {}
};

class ArkUIListNode : public ArkUINode {
public:
    ArkUIListNode()
        : ArkUINode((NativeModuleInstance::GetInstance()->GetNativeNodeAPI())->createNode(ARKUI_NODE_LIST)) {} // 创建ArkUI的列表组件。

    ~ArkUIListNode() override {} 
    // List组件的属性NDK接口封装。
    void SetScrollBarState(bool isShow) {
        assert(handle_);
        ArkUI_ScrollBarDisplayMode displayMode =
            isShow ? ARKUI_SCROLL_BAR_DISPLAY_MODE_ON : ARKUI_SCROLL_BAR_DISPLAY_MODE_OFF;
        ArkUI_NumberValue value[] = {{.i32 = displayMode}};
        ArkUI_AttributeItem item = {value, 1};
        nativeModule_->setAttribute(handle_, NODE_SCROLL_BAR_DISPLAY_MODE, &item);
    }
};


std::shared_ptr<ArkUIBaseNode> CreateTextListExample() {
    //// 创建组件并挂载
    //// 1：使用智能指针创建List组件。
    //auto list = std::make_shared<ArkUIListNode>();
    //list->SetPercentWidth(1);
    //list->SetPercentHeight(1);
    //list->SetScrollBarState(true);
    //// 2：创建ListItem子组件并挂载到List上。
    //for (int32_t i = 0; i < 30; ++i) {
    //    auto listItem = std::make_shared<ArkUIListItemNode>();
    //    auto textNode = std::make_shared<ArkUITextNode>();
    //    textNode->SetTextContent(std::to_string(i));
    //    textNode->SetFontSize(16);
    //    textNode->SetFontColor(0xFFff00ff);
    //    textNode->SetPercentWidth(1);
    //    textNode->SetWidth(300);
    //    textNode->SetHeight(100);
    //    textNode->SetBackgroundColor(0xFFfffacd);
    //    textNode->SetTextAlign(ARKUI_TEXT_ALIGNMENT_CENTER);
    //    listItem->InsertChild(textNode, i);
    //    list->AddChild(listItem);
    //}
    //return list;
    auto textNode = std::make_shared<ArkUITextNode>();
    textNode->SetTextContent("Hello self rendering");
    //textNode->SetFontSize(16);
    //textNode->SetFontColor(0xFFff00ff);
    //textNode->SetPercentWidth(1);
    //textNode->SetWidth(300);
    //textNode->SetHeight(100);
    //textNode->SetBackgroundColor(0xFFfffacd);
    //textNode->SetTextAlign(ARKUI_TEXT_ALIGNMENT_CENTER);
    return textNode;
}

// 管理Native组件的生命周期和内存。
class NativeEntry {
public:
    static NativeEntry *GetInstance() {
        static NativeEntry nativeEntry;
        return &nativeEntry;
    }

    void SetContentHandle(ArkUI_NodeContentHandle handle) {
        handle_ = handle;
    }

    void SetRootNode(const std::shared_ptr<ArkUIBaseNode> &baseNode) {
        root_ = baseNode;
        // 添加Native组件到NodeContent上用于挂载显示。
        OH_ArkUI_NodeContent_AddNode(handle_, root_->GetHandle());
    }
    void DisposeRootNode() {
        // 从NodeContent上卸载组件并销毁Native组件。
        OH_ArkUI_NodeContent_RemoveNode(handle_, root_->GetHandle());
        root_.reset();
    }

private:
    std::shared_ptr<ArkUIBaseNode> root_;
    ArkUI_NodeContentHandle handle_;
};

napi_value CreateNativeRoot(napi_env env, napi_callback_info info) {
    OhosPrintLog("keels CreateNativeRoot start.");
    size_t argc = 1;
    napi_value args[1] = {nullptr};

    napi_get_cb_info(env, info, &argc, args, nullptr, nullptr);

    // 获取NodeContent
    ArkUI_NodeContentHandle contentHandle;
    OH_ArkUI_GetNodeContentFromNapiValue(env, args[0], &contentHandle);
    NativeEntry::GetInstance()->SetContentHandle(contentHandle);

    // 创建文本列表
    auto list = CreateTextListExample();

    // 保持Native侧对象到管理类中，维护生命周期。
    NativeEntry::GetInstance()->SetRootNode(list);
    OhosPrintLog("keels CreateNativeRoot successful.");
    return nullptr;
}

napi_value DestroyNativeRoot(napi_env env, napi_callback_info info) {
    // 从管理类中释放Native侧对象。
    NativeEntry::GetInstance()->DisposeRootNode();
    return nullptr;
}
/*
extern "C" {
static napi_value Init(napi_env env, napi_value exports) {
    // 绑定Native侧的创建组件和销毁组件。
    napi_property_descriptor desc[] = {
        {"createNativeRoot", nullptr, CreateNativeRoot, nullptr, nullptr, nullptr, napi_default, nullptr},
        {"destroyNativeRoot", nullptr, DestroyNativeRoot, nullptr, nullptr, nullptr, napi_default, nullptr}};
    napi_define_properties(env, exports, sizeof(desc) / sizeof(desc[0]), desc);
    return exports;
}
}

static napi_module demoModule = {
    .nm_version = 1,
    .nm_flags = 0,
    .nm_filename = nullptr,
    .nm_register_func = Init,
    .nm_modname = "entry",
    .nm_priv = ((void *)0),
    .reserved = {0},
};

extern "C" __attribute__((constructor)) void RegisterEntryModule(void) { napi_module_register(&demoModule); }
*/


static OH_NativeXComponent* nativeXComponent = nullptr;

static OH_NativeXComponent* GetNativeXComponent() {
    return nativeXComponent;
}

static napi_value ohosOnCreate(napi_env env, napi_callback_info info) {
    OH_LOG_Print(LOG_APP, LOG_ERROR, LOG_DOMAIN, "[cjmp]", "ohosOnCreate");
    return 0;
}

static void ohosOnSurfaceCreated(OH_NativeXComponent *component, void *window) {
    uint64_t width, height;
    OH_NativeXComponent_GetXComponentSize(component, window, &width, &height);
    OH_LOG_Print(LOG_APP, LOG_ERROR, LOG_DOMAIN, "[cjmp]", "ohosOnSurfaceCreated, width=%{public}ld, height=%{public}ld, windows=%{public}ld",
                 width, height, reinterpret_cast<int64_t>(window));
    OHOS::Rosen::CreateOhosWindow(window);
    OHOS::Rosen::StartRSRenderThread();

    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    OHOS::Ace::NG::OhosCreateFrameNodeTree();
    // 创建节点
    // auto root = NativeModuleInstance::GetInstance()->GetNativeNodeAPI()->createNode(ARKUI_NODE_CUSTOM);
    // auto text = NativeModuleInstance::GetInstance()->GetNativeNodeAPI()->createNode(ARKUI_NODE_TEXT);
    // NativeModuleInstance::GetInstance()->GetNativeNodeAPI()->addChild(root, text);

}

static void ohosOnSurfaceChanged(OH_NativeXComponent *component, void *window) {
    OH_LOG_Print(LOG_APP, LOG_ERROR, LOG_DOMAIN, "[cjmp]", "ohosOnSurfaceChanged");
}

static void ohosOnSurfaceDestroyed(OH_NativeXComponent *component, void *window) {
    OH_LOG_Print(LOG_APP, LOG_ERROR, LOG_DOMAIN, "[cjmp]", "ohosOnSurfaceDestroyed");
}

static void ohosDispatchTouchEvent(OH_NativeXComponent *component, void *window) {
    OH_LOG_Print(LOG_APP, LOG_ERROR, LOG_DOMAIN, "[cjmp]", "ohosDispatchTouchEvent");
}

OH_NativeXComponent_Callback ohos_cb;

extern "C" {
static napi_value Init(napi_env env, napi_value exports) {
    napi_property_descriptor desc[] = {
        {"onCreate", nullptr, ohosOnCreate, nullptr, nullptr, nullptr, napi_default, nullptr},
    };
    napi_define_properties(env, exports, sizeof(desc) / sizeof(desc[0]), desc);

    napi_value exportInstance = nullptr;
    OH_NativeXComponent *xComponent = nullptr;

    auto status = napi_get_named_property(env, exports, OH_NATIVE_XCOMPONENT_OBJ, &exportInstance);
    if (status != napi_ok) {
        return exports;
    }
    status = napi_unwrap(env, exportInstance, reinterpret_cast<void **>(&xComponent));
    if (status != napi_ok || xComponent == nullptr) {
        return exports;
    }
    nativeXComponent = xComponent;
    ohos_cb.OnSurfaceCreated = ohosOnSurfaceCreated;
    ohos_cb.OnSurfaceChanged = ohosOnSurfaceChanged;
    ohos_cb.OnSurfaceDestroyed = ohosOnSurfaceDestroyed;
    ohos_cb.DispatchTouchEvent = ohosDispatchTouchEvent;

    auto ret = OH_NativeXComponent_RegisterCallback(xComponent, &ohos_cb);
    OH_LOG_Print(LOG_APP, LOG_ERROR, LOG_DOMAIN, "[cjmp]", "OH_NativeXComponent_RegisterCallback error code = %{public}d", ret);

    return exports;
}
}

static napi_module ohosModule = {
    .nm_version = 1,
    .nm_flags = 0,
    .nm_filename = nullptr,
    .nm_register_func = Init,
    .nm_modname = "frame",
    .nm_priv = ((void *)0),
    .reserved = { 0 },
};

extern "C" __attribute__((constructor)) void RegisterEntryModule(void) { napi_module_register(&ohosModule); }


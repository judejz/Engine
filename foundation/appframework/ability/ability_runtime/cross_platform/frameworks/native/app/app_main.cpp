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

#include <cstddef>
#include <memory>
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

namespace Keels {

namespace Rosen {
void ClearRSImageCache();
bool ProcessOhosPointerEvent(OH_NativeXComponent* component, const OH_NativeXComponent_TouchEvent& touchEvent);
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

    // Keels::Ace::BackgroundTaskExecutor::GetInstance().PostTask([]() { Keels::Ace::RosenSvgPainterInitFontType(); })

    Keels::Ace::BackgroundTaskExecutor::GetInstance().PostTask([]() {
        Keels::Media::InitImageSourceformatAgentMap();
        Keels::Media::InitExifMetadatFormatterValueFormatConvertConfig();
    });

#ifdef ANDROID_PLATFORM
    Keels::Ace::BackgroundTaskExecutor::GetInstance().PostTask([]() {
        Keels::Ace::PreloadPatterMap(
            AbilityRuntime::Platform::StageAssetProvider::GetInstance()->GetResourcesFilePrefixPath());
    });
#endif

#ifdef IOS_PLATFORM
    std::string appRes;
    std::string sysRes;
    AbilityRuntime::Platform::StageAssetProvider::GetInstance()->GetResIndexPath("entry", appRes, sysRes);
    Keels::Ace::BackgroundTaskExecutor::GetInstance().PostTask(
        [appRes, sysRes]() { Keels::Ace::PreloadPatterMap(appRes, sysRes); });
#endif

#ifdef ANDROID_PLATFORM
    Keels::Ace::BackgroundTaskExecutor::GetInstance().PostTask([]() { eglGetDisplay((void*)0); });
#endif

    Keels::Ace::BackgroundTaskExecutor::GetInstance().PostTask([]() { Keels::Ace::NG::TxtFontCollectionWarmup(); });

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
    Keels::AbilityRuntime::Runtime::Options options;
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
    eventHandler_->PostTask([]() { Keels::Rosen::StartRSRenderThread(); });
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
    eventHandler_->PostSyncTask([]() { Keels::Rosen::ClearRSImageCache(); });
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
    eventHandler_->PostSyncTask([]() { Keels::Rosen::ClearRSImageCache(); });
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
} // namespace Keels

// TODO: ohos specific code should not be in COMMON code
// Create a ohos WindowView Class to hold the ohos code
// Wrapper WindowView object pointer into XComponent by napi_wrap and napi_define_properties
// In event callback WindowView object can be retrieved
static OH_NativeXComponent* g_nativeXComponent = nullptr;
static bool g_isSelfRenderingReady = false;

void OhosLogPrintE(const char *tag, const std::string& msg) {
    OH_LOG_Print(LOG_APP, LOG_ERROR, LOG_DOMAIN, tag, msg.c_str());
}
void OhosLogPrintW(const char *tag, const std::string& msg) {
    OH_LOG_Print(LOG_APP, LOG_WARN, LOG_DOMAIN, tag, msg.c_str());
}
void OhosLogPrintD(const char *tag, const std::string& msg) {
    OH_LOG_Print(LOG_APP, LOG_DEBUG, LOG_DOMAIN, tag, msg.c_str());
}

static OH_NativeXComponent* GetNativeXComponent() {
    return g_nativeXComponent;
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
    OHOS::Ace::NG::OhosInitializeRenderPipeline();
    OH_LOG_Print(LOG_APP, LOG_ERROR, LOG_DEBUG, "[cjmp]", "g_isSelfRenderingReady:%{public}d",
                 g_isSelfRenderingReady);
    g_isSelfRenderingReady = true;
}
static void ohosOnSurfaceCreated_cyf(OH_NativeXComponent *component, void *window) {
    uint64_t width, height;
    OH_NativeXComponent_GetXComponentSize(component, window, &width, &height);
    OH_LOG_Print(LOG_APP, LOG_ERROR, LOG_DOMAIN, "[cjmp]", "ohosOnSurfaceCreated, width=%{public}ld, height=%{public}ld, windows=%{public}ld",
                 width, height, reinterpret_cast<int64_t>(window));
    OHOS::Rosen::CreateOhosWindow(window);
    OHOS::Rosen::StartRSRenderThread();
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    OHOS::Ace::NG::OhosCreateFrameNodeTree();
}

static void ohosOnSurfaceChanged(OH_NativeXComponent *component, void *window) {
    OH_LOG_Print(LOG_APP, LOG_ERROR, LOG_DOMAIN, "[cjmp]", "ohosOnSurfaceChanged");
}

static void ohosOnSurfaceDestroyed(OH_NativeXComponent *component, void *window) {
    OH_LOG_Print(LOG_APP, LOG_ERROR, LOG_DOMAIN, "[cjmp]", "ohosOnSurfaceDestroyed");
}

// TODO: ohos specific code should not be in COMMON code
// Create a ohos WindowView Class to hold the ohos code
// Wrapper WindowView object pointer into XComponent by napi_wrap and napi_define_properties
// In event callback WindowView object can be retrieved
static void ohosDispatchTouchEvent(OH_NativeXComponent *component, void *window) {
    OH_LOG_Print(LOG_APP, LOG_ERROR, LOG_DOMAIN, "[cjmp]", "ohosDispatchTouchEvent");

    OH_NativeXComponent_TouchEvent touchEvent{};
    int32_t ret = OH_NativeXComponent_GetTouchEvent(component, window, &touchEvent);
    if (ret != 0) {
        OH_LOG_Print(LOG_APP, LOG_ERROR, LOG_DOMAIN, "[cjmp]",
            "OH_NativeXComponent_GetTouchEvent failed ret=%{public}d", ret);
        return;
    }

    if (!Keels::Rosen::ProcessOhosPointerEvent(component, touchEvent)) {
        OH_LOG_Print(LOG_APP, LOG_ERROR, LOG_DOMAIN, "[cjmp]", "ProcessPointerEvent failed");
    }
}

OH_NativeXComponent_Callback ohos_cb;
OH_NativeXComponent_Callback ohos_cbcyf;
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
    g_nativeXComponent = xComponent;
    ohos_cbcyf.OnSurfaceCreated = ohosOnSurfaceCreated_cyf;
    ohos_cbcyf.OnSurfaceChanged = ohosOnSurfaceChanged;
    ohos_cbcyf.OnSurfaceDestroyed = ohosOnSurfaceDestroyed;
    ohos_cbcyf.DispatchTouchEvent = ohosDispatchTouchEvent;
    auto ret = OH_NativeXComponent_RegisterCallback(xComponent, &ohos_cbcyf);
    OH_LOG_Print(LOG_APP, LOG_ERROR, LOG_DOMAIN, "[cjmp]", "CJMP_NativeXComponent_RegisterCallback error code = %{public}d", ret);

    return exports;
}

void CJMP_StartRenderPipeline(OH_NativeXComponent* component)
{
    OH_LOG_Print(LOG_APP, LOG_ERROR, LOG_DOMAIN, "[cjmp]", "CJMP_StartRenderPipeline");
    if (component == nullptr) {
        OH_LOG_Print(LOG_APP, LOG_ERROR, LOG_DOMAIN, "[cjmp]", "CJMP_StartRenderPipeline failed: component is null");
        return;
    }
    g_nativeXComponent = component;
    ohos_cb.OnSurfaceCreated = ohosOnSurfaceCreated;
    ohos_cb.OnSurfaceChanged = ohosOnSurfaceChanged;
    ohos_cb.OnSurfaceDestroyed = ohosOnSurfaceDestroyed;
    ohos_cb.DispatchTouchEvent = ohosDispatchTouchEvent;
    auto ret = OH_NativeXComponent_RegisterCallback(component, &ohos_cb);
    OH_LOG_Print(LOG_APP, LOG_ERROR, LOG_DOMAIN, "[cjmp]", "CJMP_NativeXComponent_RegisterCallback result code = %{public}d", ret);
}

void CJMP_RequestFrame()
{
    OHOS::Ace::NG::OhosRequestFrame();
}

void CJMP_MountTNRoot(void* tnRootFrameNode)
{
    OHOS::Ace::NG::OhosMountTNRoot(tnRootFrameNode);
}

bool CJMP_IsSelfRenderingReady()
{
    return g_isSelfRenderingReady;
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
>>>>>>> c936015c83 (support ohos touch event)

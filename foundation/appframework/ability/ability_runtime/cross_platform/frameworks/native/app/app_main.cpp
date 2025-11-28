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
#include "app_debugger.h"

#include "base/log/ace_trace.h"
#include "base/utils/string_utils.h"
#include "base/thread/background_task_executor.h"

namespace Keels {

namespace Rosen {
void ClearRSImageCache();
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
    AppDebugger::GetInstance().InitAppDebugger();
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

void AppMain::LaunchApplication(bool isCopyNativeLibs, bool usingThirdPartyFrontend)
{
    HILOG_INFO("AppMain::LaunchApplication");
    if (!eventHandler_) {
        HILOG_ERROR("eventHandler_ is nullptr");
        return;
    }

    usingThirdPartyFrontend_ = usingThirdPartyFrontend;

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

    HILOG_DEBUG("PostTask: ScheduleLaunchApplication");
    auto task = [isCopyNativeLibs]() {
        HILOG_DEBUG("PostTask execute: ScheduleLaunchApplication");
        AppMain::GetInstance()->ScheduleLaunchApplication(isCopyNativeLibs);
    };
    eventHandler_->PostTask(task);
}

void AppMain::ScheduleLaunchApplication(bool isCopyNativeLibs)
{
    HILOG_DEBUG("AppMain::ScheduleLaunchApplication");
    Ace::AceScopedTrace trace("ScheduleLaunchApplication");

    bundleContainer_ = std::make_shared<AppExecFwk::BundleContainer>();
    if (bundleContainer_ == nullptr) {
        HILOG_ERROR("bundleContainer_ is nullptr");
        return;
    }

    auto moduleList = StageAssetManager::GetInstance()->GetModuleJsonBufferList();
    bundleContainer_->LoadBundleInfos(moduleList);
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
    applicationContext->SetUsingThirdPartyFrontend(usingThirdPartyFrontend_);
    ParseBundleComplete();

    HILOG_DEBUG("Launch application success.");
}

void AppMain::PrepareAbilityDelegator(const std::string& bundleName, const std::string& moduleName,
    const std::string& testRunerName, const std::string& timeout)
{
    HILOG_DEBUG("PostTask: CreateAbilityDelegator");
    auto task = [bundleName, moduleName, testRunerName, timeout]() {
        HILOG_DEBUG("PostTask execute: CreateAbilityDelegator");
        AppMain::GetInstance()->CreateAbilityDelegator(bundleName, moduleName, testRunerName, timeout);
    };
    eventHandler_->PostTask(task);
}

void AppMain::CreateAbilityDelegator(const std::string& bundleName, const std::string& moduleName,
    const std::string& testRunerName, const std::string& timeout)
{
    HILOG_DEBUG("AppMain::CreateAbilityDelegator for Stage model.");
    Want want;
    want.SetBundleName(bundleName);
    want.SetModuleName(moduleName);
    want.SetAbilityName(testRunerName);
    want.SetParam("timeout", timeout);
    auto args = std::make_shared<AppExecFwk::AbilityDelegatorArgs>(want);
    auto applicationContext = ApplicationContext::GetInstance();
    std::unique_ptr<AppExecFwk::TestRunner> testRunner =
        AppExecFwk::TestRunner::Create(application_->GetRuntime(), args, false, bundleContainer_->GetBundleInfo());
    HILOG_DEBUG("AppMain::CreateAbilityDelegator create TestRunner.");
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
    HILOG_DEBUG("AppMain::CreateRuntime options.lang: %{public}d", options.lang);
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

    if (usingThirdPartyFrontend_) {
        HILOG_INFO("using third party frontend, no language runtime is needed.");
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
    HILOG_INFO("AppMain::DispatchOnCreate called");
    if (!eventHandler_) {
        HILOG_ERROR("eventHandler_ is nullptr");
        return;
    }

    HILOG_DEBUG("PostTask: StartRSRenderThread");
    eventHandler_->PostTask([]() {
        HILOG_DEBUG("PostTask execute: StartRSRenderThread");
        Keels::Rosen::StartRSRenderThread();
    });
    HILOG_DEBUG("PostTask: HandleDispatchOnCreate");
    auto task = [instanceName, params]() {
        HILOG_DEBUG("PostTask execute: HandleDispatchOnCreate");
        AppMain::GetInstance()->HandleDispatchOnCreate(instanceName, params);
    };
    eventHandler_->PostTask(task);
}

void AppMain::DispatchOnNewWant(const std::string& instanceName)
{
    HILOG_INFO("AppMain::DispatchOnNewWant called.");
    if (!eventHandler_) {
        HILOG_ERROR("eventHandler_ is nullptr");
        return;
    }
    auto task = [instanceName]() { AppMain::GetInstance()->HandleDispatchOnNewWant(instanceName); };
    eventHandler_->PostTask(task);
}

void AppMain::DispatchOnForeground(const std::string& instanceName)
{
    HILOG_INFO("AppMain::DispatchOnForeground called.");
    if (!eventHandler_) {
        HILOG_ERROR("eventHandler_ is nullptr");
        return;
    }
    HILOG_DEBUG("PostTask: HandleDispatchOnForeground");
    auto task = [instanceName]() {
        HILOG_DEBUG("PostTask execute: HandleDispatchOnForeground");
        AppMain::GetInstance()->HandleDispatchOnForeground(instanceName);
    };
    eventHandler_->PostTask(task);
}

void AppMain::DispatchOnBackground(const std::string& instanceName)
{
    HILOG_INFO("AppMain::DispatchOnBackground called.");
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
    HILOG_INFO("AppMain::DispatchOnDestroy called.");
    if (!eventHandler_) {
        HILOG_ERROR("eventHandler_ is nullptr");
        return;
    }
    HILOG_DEBUG("PostTask: HandleDispatchOnDestroy");
    auto task = [instanceName]() {
        HILOG_DEBUG("PostTask execute: HandleDispatchOnDestroy");
        AppMain::GetInstance()->HandleDispatchOnDestroy(instanceName);
    };
    eventHandler_->PostSyncTask(task);
    HILOG_DEBUG("PostTask: ClearRSImageCache");
    eventHandler_->PostSyncTask([]() {
        HILOG_DEBUG("PostTask execute: ClearRSImageCache");
        Keels::Rosen::ClearRSImageCache();
    });
}

void AppMain::OnConfigurationUpdate(const std::string& jsonConfiguration)
{
    HILOG_INFO("AppMain::OnConfigurationUpdate called.");
    if (!eventHandler_) {
        HILOG_ERROR("eventHandler_ is nullptr");
        return;
    }
    HILOG_DEBUG("PostTask: HandleOnConfigurationUpdate");
    auto task = [jsonConfiguration]() {
        HILOG_DEBUG("PostTask execute: HandleOnConfigurationUpdate");
        AppMain::GetInstance()->HandleOnConfigurationUpdate(jsonConfiguration);
    };
    eventHandler_->PostTask(task);
}

void AppMain::InitConfiguration(const std::string& jsonConfiguration)
{
    HILOG_INFO("AppMain::InitConfiguration called.");
    if (!eventHandler_) {
        HILOG_ERROR("eventHandler_ is nullptr");
        return;
    }
    HILOG_DEBUG("PostTask: HandleInitConfiguration");
    auto task = [jsonConfiguration]() {
        HILOG_DEBUG("PostTask execute: HandleInitConfiguration");
        AppMain::GetInstance()->HandleInitConfiguration(jsonConfiguration);
    };
    eventHandler_->PostTask(task);
}

void AppMain::HandleDispatchOnCreate(const std::string& instanceName, const std::string& params)
{
    HILOG_INFO("AppMain::HandleDispatchOnCreate called, instanceName: %{public}s", instanceName.c_str());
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
            HILOG_DEBUG("stage dynamic module list size: %{public}d", static_cast<int32_t>(moduleList.size()));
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
    HILOG_INFO("AppMain::HandleDispatchOnNewWant called.");
    if (application_ == nullptr) {
        HILOG_ERROR("application_ is nullptr");
        return;
    }

    application_->DispatchOnNewWant(TransformToWant(instanceName));
}

void AppMain::HandleDispatchOnForeground(const std::string& instanceName)
{
    HILOG_INFO("AppMain::HandleDispatchOnForeground called.");
    if (application_ == nullptr) {
        HILOG_ERROR("application_ is nullptr");
        return;
    }

    application_->DispatchOnForeground(TransformToWant(instanceName));
}

void AppMain::HandleDispatchOnBackground(const std::string& instanceName)
{
    HILOG_INFO("AppMain::DispatchOnBackground called.");
    if (application_ == nullptr) {
        HILOG_ERROR("application_ is nullptr");
        return;
    }

    application_->DispatchOnBackground(TransformToWant(instanceName));
}

void AppMain::HandleDispatchOnDestroy(const std::string& instanceName)
{
    HILOG_INFO("AppMain::DispatchOnDestroy called.");
    if (application_ == nullptr) {
        HILOG_ERROR("application_ is nullptr");
        return;
    }

    application_->DispatchOnDestroy(TransformToWant(instanceName));
}

void AppMain::HandleOnConfigurationUpdate(const std::string& jsonConfiguration)
{
    HILOG_INFO("AppMain::HandleOnConfigurationUpdate called.");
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
    HILOG_INFO("AppMain::HandleInitConfiguration called.");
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
        HILOG_DEBUG("TransformToWant instanceName: %{public}s", str.c_str());
    }
    HILOG_DEBUG("TransformToWant params: %{public}s", params.c_str());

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
    HILOG_INFO("AppMain::DispatchOnAbilityResult called");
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
    HILOG_INFO("AppMain::HandleDispatchOnAbilityResult called, instanceName: %{public}s, resultWant: %{public}s", instanceName.c_str(), resultWant.c_str());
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

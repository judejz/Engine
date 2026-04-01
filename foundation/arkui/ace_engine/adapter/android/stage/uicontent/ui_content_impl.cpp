/*
 * Copyright (c) 2023-2024 Huawei Device Co., Ltd.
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

#include "adapter/android/stage/uicontent/ui_content_impl.h"

#include <algorithm>

#include "ability.h"
#include "ability_context.h"
#include "ability_info.h"
#include "ability_context_adapter.h"
#include "res_config.h"
#include "resource_manager.h"
#include "stage_asset_provider.h"

#include "adapter/android/entrance/java/jni/ace_application_info_impl.h"
#include "adapter/android/entrance/java/jni/apk_asset_provider.h"
#include "adapter/android/entrance/java/jni/pack_asset_provider.h"
#include "adapter/android/entrance/java/jni/display_info_jni.h"
#include "adapter/android/osal/accessibility_manager_impl.h"
#include "adapter/android/osal/file_asset_provider.h"
#include "adapter/android/osal/page_url_checker_android.h"
#include "adapter/android/stage/uicontent/ace_container_sg.h"
#include "adapter/android/stage/uicontent/ace_view_sg.h"
#include "adapter/android/stage/uicontent/platform_event_callback.h"
#include "base/log/ace_trace.h"
#include "base/log/event_report.h"
#include "base/log/log.h"
#include "base/log/dump_log.h"
#include "base/log/log_wrapper.h"
#include "base/perfmonitor/perf_monitor.h"
#include "base/subwindow/subwindow_manager.h"
#include "cj_utils/cj_utils.h"
#include "core/common/ace_engine.h"
#include "core/common/ace_view.h"
#include "core/common/asset_manager_impl.h"
#include "core/common/container.h"
#include "core/common/container_scope.h"
#include "core/event/touch_event.h"
#include "core/image/image_file_cache.h"
#include "core/pipeline_ng/pipeline_context.h"

namespace {
uintptr_t (*thirdPartyUIContentHook_)();
}
#ifdef __cplusplus
extern "C" {
#endif
// TODO: make this hook a formal API to third party frontend
ACE_FORCE_EXPORT void RegisterThirdPartyUIContentHook(uintptr_t (*thirdPartyUIContentHook)())
{
    thirdPartyUIContentHook_ = thirdPartyUIContentHook;
}
#ifdef __cplusplus
}
#endif

namespace Keels::Ace::Platform {
namespace {
const std::string START_PARAMS_KEY = "__startParams";
const std::string SUBWINDOW_PREFIX = "ARK_APP_SUBWINDOW_";
// Device type, same as w/ java in AceView
constexpr int32_t ORIENTATION_PORTRAIT = 1;
constexpr int32_t ORIENTATION_LANDSCAPE = 2;
constexpr double DPI_BASE { 160.0f };
} // namespace

using ContentFinishCallback = std::function<void()>;
using ContentStartAbilityCallback = std::function<void(const std::string& address)>;
class ContentEventCallback final : public Platform::PlatformEventCallback {
public:
    explicit ContentEventCallback(ContentFinishCallback onFinish) : onFinish_(onFinish) {}
    ContentEventCallback(ContentFinishCallback onFinish, ContentStartAbilityCallback onStartAbility)
        : onFinish_(onFinish), onStartAbility_(onStartAbility)
    {}
    ~ContentEventCallback() override = default;

    void OnFinish() const override
    {
        LOGD("UIContent OnFinish");
        CHECK_NULL_VOID(onFinish_);
        onFinish_();
    }

    void OnStartAbility(const std::string& address) override
    {
        LOGD("UIContent OnStartAbility");
        CHECK_NULL_VOID(onStartAbility_);
        onStartAbility_(address);
    }

    void OnStatusBarBgColorChanged(uint32_t color) override
    {
        LOGD("UIContent OnStatusBarBgColorChanged");
    }

private:
    ContentFinishCallback onFinish_;
    ContentStartAbilityCallback onStartAbility_;
};

class OccupiedAreaChangeListener : public Keels::Rosen::IOccupiedAreaChangeListener {
public:
    explicit OccupiedAreaChangeListener(int32_t instanceId) : instanceId_(instanceId) {}
    ~OccupiedAreaChangeListener() = default;

    void OnSizeChange(const Keels::Rosen::Rect& rect, const Keels::Rosen::OccupiedAreaType type)
    {
        Rect keyboardRect = Rect(rect.posX_, rect.posY_, rect.width_, rect.height_);
        if (type == Keels::Rosen::OccupiedAreaType::TYPE_INPUT) {
            auto container = Platform::AceContainerSG::GetContainer(instanceId_);
            CHECK_NULL_VOID(container);
            auto taskExecutor = container->GetTaskExecutor();
            CHECK_NULL_VOID(taskExecutor);
            ContainerScope scope(instanceId_);
            taskExecutor->PostTask(
                [container, keyboardRect] {
                    auto context = container->GetPipelineContext();
                    CHECK_NULL_VOID(context);
                    context->OnVirtualKeyboardAreaChange(keyboardRect);
                },
                TaskExecutor::TaskType::UI, "KeelsUicontentOnSizeChange");
        }
    }

private:
    int32_t instanceId_ = -1;
};

class TouchOutsideListener : public Keels::Rosen::ITouchOutsideListener {
public:
    explicit TouchOutsideListener(int32_t instanceId) : instanceId_(instanceId) {}
    ~TouchOutsideListener() = default;

    void OnTouchOutside() override
    {
        LOGD("window is touching outside. instance id is %{public}d", instanceId_);
        auto container = Platform::AceContainerSG::GetContainer(instanceId_);
        CHECK_NULL_VOID(container);
        auto taskExecutor = container->GetTaskExecutor();
        CHECK_NULL_VOID(taskExecutor);
        ContainerScope scope(instanceId_);
        taskExecutor->PostTask(
            [instanceId = instanceId_, targetId = targetId_] {
                SubwindowManager::GetInstance()->ClearMenuNG(instanceId, targetId, true, true);
            },
            TaskExecutor::TaskType::UI, "KeelsUicontentOnTouchOutside");
    }

private:
    int32_t instanceId_ = -1;
    int32_t targetId_ = -1;
};

class WindowLifeCycleListener : public Keels::Rosen::IWindowLifeCycle {
public:
    explicit WindowLifeCycleListener(int32_t instanceId) : instanceId_(instanceId) {}
    ~WindowLifeCycleListener() = default;

    void AfterBackground() override
    {
        LOGD("window is AfterBackground. The instance id is %{public}d", instanceId_);
        auto container = Platform::AceContainerSG::GetContainer(instanceId_);
        CHECK_NULL_VOID(container);
        auto taskExecutor = container->GetTaskExecutor();
        CHECK_NULL_VOID(taskExecutor);
        ContainerScope scope(instanceId_);
        taskExecutor->PostTask(
            [instanceId = instanceId_, targetId = targetId_] {
                SubwindowManager::GetInstance()->HidePopupNG(targetId, -1);
            },
            TaskExecutor::TaskType::UI, "KeelsUicontentAfterBackground");
    }

private:
    int32_t instanceId_ = -1;
    int32_t targetId_ = -1;
};

UIContentImpl::UIContentImpl(Keels::AbilityRuntime::Platform::Context* context)
{
    LOGD("UIContentImpl construct, context: %{public}p", context);
    CHECK_NULL_VOID(context);
    context_ = context->weak_from_this();
}

void UIContentImpl::DestroyCallback() const
{
    LOGD("UIContentImpl::DestroyCallback called.");
    auto container = Platform::AceContainerSG::GetContainer(instanceId_);
    CHECK_NULL_VOID(container);
    auto pipelineContext = container->GetPipelineContext();
    CHECK_NULL_VOID(pipelineContext);
    pipelineContext->SetNextFrameLayoutCallback(nullptr);
}

void UIContentImpl::InitializeByName(Keels::Rosen::Window* window, const std::string& name)
{
    InitializeInner(window, name, true);
}

void UIContentImpl::InitializeInner(Keels::Rosen::Window* window, const std::string& url, bool isNamedRouter)
{
    LOGD("UIContentImpl::InitializeInner url = %{public}s, instanceId = %{public}d", startUrl_.c_str(), instanceId_);
    if (window) {
        CommonInitialize(window, url);
    } else {
        LOGE("UIContentImpl::InitializeInner, window = nullptr");
        return;
    }

    auto container = Platform::AceContainerSG::GetContainer(instanceId_);
    if (!container) {
        LOGE("UIContentImpl::InitializeInner, container = nullptr");
        return;
    }

    if (!startUrl_.empty()) {
        Platform::AceContainerSG::RunPage(instanceId_, container->GeneratePageId(), startUrl_, "", isNamedRouter);
    } else { // third party frontend will have startUrl_ empty
        auto pipelineBase = container->GetPipelineContext();
        if (!pipelineBase) {
            LOGE("UIContentImpl::InitializeInner, pipelineBase = nullptr");
            return;
        }

        ContainerScope scope(instanceId_);
        // Use async mount task to ensure SetupRootElement task finished.
        auto mountTask = [pipelineBase]() {
            LOGD("execute mountTask");
            // only one Child class of PipelineBase for now, so static_cast is safe
            auto pipelineContext = static_cast<NG::PipelineContext*>(pipelineBase.GetRawPtr());
            auto stageManager = pipelineContext->GetStageManager();
            if (!stageManager) {
                LOGE("UIContentImpl::InitializeInner, stageManager = nullptr");
                return;
            }
            auto stageNode = stageManager->GetStageNode();
            if (!stageNode) {
                LOGE("UIContentImpl::InitializeInner, stageNode = nullptr");
                return;
            }

            if (!thirdPartyUIContentHook_) {
                LOGE("UIContentImpl::InitializeInner, thirdPartyUIContentHook not registered");
                return;
            }
            LOGD("UIContentImpl::InitializeInner invoke UI content hook");
            auto thirdPartyUIContentRoot = thirdPartyUIContentHook_();
            if (!thirdPartyUIContentRoot) {
                LOGE("UIContentImpl::InitializeInner, thirdPartyUIContentRoot not created");
                return;
            }
            RefPtr<NG::UINode> node = nullptr;
            node = reinterpret_cast<NG::UINode*>(thirdPartyUIContentRoot);
            // TODO: validate the thirdPartyUIContentRoot
            stageNode->AddChild(node);

            stageNode->LogTree();
            LOGD("execute mountTask end.");
        };

        pipelineBase->GetTaskExecutor()->PostTask(mountTask, TaskExecutor::TaskType::UI, "MountThirdPartyUIContent");
    }
    LOGD("UIContentImpl::InitializeInner done.");
}

void UIContentImpl::Initialize(Keels::Rosen::Window* window, const std::string& url)
{
    InitializeInner(window, url, false);
}

void UIContentImpl::CommonInitialize(Keels::Rosen::Window* window, const std::string& url)
{
    ACE_FUNCTION_TRACE();
    window_ = window;
    startUrl_ = url;
    CHECK_NULL_VOID(window_);

    if (StringUtils::StartWith(window->GetWindowName(), SUBWINDOW_PREFIX)) {
        InitializeSubWindow();
        return;
    }

    InitOnceAceInfo();
    InitAceInfoFromResConfig();

    auto context = context_.lock();
    CHECK_NULL_VOID(context);

    auto abilityContext =
        Keels::AbilityRuntime::Platform::Context::ConvertTo<Keels::AbilityRuntime::Platform::AbilityContext>(context);
    std::shared_ptr<Keels::AppExecFwk::AbilityInfo> info;
    CHECK_NULL_VOID(abilityContext);
    info = abilityContext->GetAbilityInfo();
    if (info) {
        AceApplicationInfo::GetInstance().SetAbilityName(info->name);
    }

    RefPtr<AssetManagerImpl> assetManagerImpl = Referenced::MakeRefPtr<AssetManagerImpl>();
    bool isModelJson = info != nullptr ? info->isModuleJson : false;
    std::string moduleName = info != nullptr ? info->moduleName : "";
    auto appInfo = context->GetApplicationInfo();
    auto bundleName = info != nullptr ? info->bundleName : "";
    std::string moduleHapPath = info != nullptr ? info->hapPath : "";
    std::string pageProfile;
    LOGD("Initialize UIContent isModelJson:%{public}s", isModelJson ? "true" : "false");
    if (isModelJson) {
        auto hapPath = info != nullptr ? info->hapPath : "";
        hapPath = hapPath.empty() ? "keels/" + moduleName : hapPath;
        if (hapPath.at(hapPath.size() - 1) == '/') {
            hapPath = hapPath.substr(0, hapPath.size() - 1);
        }
        LOGD("hapPath:%{public}s", hapPath.c_str());
        // first use hap provider
        if (assetManagerImpl && !hapPath.empty()) {
            auto assetProvider = AbilityRuntime::Platform::StageAssetProvider::GetInstance();
            CHECK_NULL_VOID(assetProvider);
            auto dynamicLoadFlag = true;
            std::string moduleNameMark = "/" + moduleName + "/";
            auto allFilePath = assetProvider->GetAllFilePath();
            for (auto& path : allFilePath) {
                if (path.find(moduleNameMark) != std::string::npos) {
                    dynamicLoadFlag = false;
                    break;
                }
            }

            auto env = JniEnvironment::GetInstance().GetJniEnv();
            std::vector<std::string> hapAssetPaths { "", "/ets", "/ets/share", "/resources/base/profile" };
            if (dynamicLoadFlag) {
                auto fileAssetProvider = AceType::MakeRefPtr<FileAssetProvider>();
                if (fileAssetProvider->Initialize(
                        assetProvider->GetAppDataModuleDir() + "/" + moduleName, hapAssetPaths)) {
                    LOGD("Push AssetProvider to queue.");
                    assetManagerImpl->PushBack(std::move(fileAssetProvider));
                }
            } else {
                for (const auto& path : hapAssetPaths) {
                    auto apkAssetProvider =
                        AceType::MakeRefPtr<ApkAssetProvider>(std::make_unique<PackAssetProvider>(env.get(),
                                                                  assetProvider->GetAssetManager(), hapPath + path),
                            hapPath + path);
                    apkAssetProvider->SetAssetManager(
                        AAssetManager_fromJava(env.get(), assetProvider->GetAssetManager()));
                    assetManagerImpl->PushBack(std::move(apkAssetProvider));
                }
            }
        }
        auto hapInfo = context->GetHapModuleInfo();
        if (hapInfo) {
            pageProfile = hapInfo->pages;
            const std::string profilePrefix = "$profile:";
            if (pageProfile.compare(0, profilePrefix.size(), profilePrefix) == 0) {
                pageProfile = pageProfile.substr(profilePrefix.length()).append(".json");
            }
            LOGD("In stage mode, pageProfile:%{public}s", pageProfile.c_str());
        } else {
            LOGE("In stage mode, can't get hap info.");
        }
    }

    // create container
    if (info) {
        instanceId_ = window->IsSubWindow() ? window->GetWindowId() : info->instanceId;
        LOGD("acecontainer init instanceId_:%{public}d", instanceId_);
        Ace::Platform::UIContent::AddUIContent(instanceId_, this);
    } else {
        // third party frontend has no info
        instanceId_ = window->GetWindowId();
        LOGD("acecontainer init instanceId_:%{public}d", instanceId_);
    }

    AceTraceBegin("CreateAndInitConatienr");
#ifndef THIRD_PARTY_BUILD
    bool isCJFrontend = CJUtils::IsCJFrontendContext(context.get());
#else
    bool isCJFrontend = false;
#endif
    auto frontendType = isCJFrontend ? FrontendType::DECLARATIVE_CJ : FrontendType::DECLARATIVE_JS;
    auto container = AceType::MakeRefPtr<Platform::AceContainerSG>(instanceId_, frontendType, context_, info,
        std::make_unique<ContentEventCallback>(
            [context = context_] {
                auto sharedContext = context.lock();
                if (!sharedContext) {
                    return;
                }
                auto abilityContext = Keels::AbilityRuntime::Platform::Context::ConvertTo<
                    Keels::AbilityRuntime::Platform::AbilityContext>(sharedContext);
                if (abilityContext) {
                    LOGD("callback abilitycontext to terminate self.");
                    abilityContext->TerminateSelf();
                }
            },
            [instanceName = info ? info->name : ""](const std::string& address) {
                LOGD("start ability with url = %{private}s", address.c_str());
                auto ret = Keels::AbilityRuntime::Platform::AbilityContextAdapter::GetInstance()->StartAbilityByUri(
                    instanceName, address);
                if (ret != ERR_OK) {
                    LOGE("start ability by uri failed, ret = %{public}d", ret);
                }
            }),
        true);

    CHECK_NULL_VOID(container);
    AceEngine::Get().AddContainer(instanceId_, container);
    ContainerScope::Add(instanceId_);
    container->SetWindowName(window_->GetWindowName());
    container->SetWindowId(window_->GetWindowId());
    container->SetInstanceName(info ? info->name : "");
    container->SetHostClassName(info ? info->name : "");
 #ifndef THIRD_PARTY_BUILD
    if (isCJFrontend) {
        LOGD("settings:cj frontend set UsingSharedRuntime.");
        container->GetSettings().SetUsingSharedRuntime(true);
    } else {
        LOGD("settings:set not UsingSharedRuntime.");
        container->GetSettings().SetUsingSharedRuntime(false);
    }
 #else
    LOGD("settings:set not UsingSharedRuntime.");
    container->GetSettings().SetUsingSharedRuntime(false);
 #endif
    container->SetPageProfile(pageProfile);
    container->Initialize();
    ContainerScope Initializescope(instanceId_);
    auto front = container->GetFrontend();
    if (front) {
        front->UpdateState(Frontend::State::ON_CREATE);
        front->SetJsMessageDispatcher(container);
    }

    double density = SystemProperties::GetResolution();
    auto aceResCfg = container->GetResourceConfiguration();
    aceResCfg.SetOrientation(SystemProperties::GetDeviceOrientation());
    aceResCfg.SetDensity(density);
    aceResCfg.SetDeviceType(SystemProperties::GetDeviceType());
    aceResCfg.SetColorMode(SystemProperties::GetColorMode());
    aceResCfg.SetDeviceAccess(SystemProperties::GetDeviceAccess());
    container->SetResourceConfiguration(aceResCfg);
    container->SetAssetManagerIfNull(assetManagerImpl);
    container->SetBundlePath(context->GetBundleCodeDir());
    container->SetFilesDataPath(context->GetFilesDir());
    container->SetModuleName(moduleName);
    container->SetIsModule(info ? info->compileMode == AppExecFwk::CompileMode::ES_MODULE : false);
 #ifndef THIRD_PARTY_BUILD
    if (!isCJFrontend) {
        container->SetPageUrlChecker(AceType::MakeRefPtr<PageUrlCheckerAndroid>());
    }
 #else
    container->SetPageUrlChecker(AceType::MakeRefPtr<PageUrlCheckerAndroid>());
 #endif

    std::vector<std::string> resourcePaths;
    std::string sysResPath { "" };
    abilityContext->GetResourcePaths(resourcePaths, sysResPath);
    container->SetResPaths(resourcePaths, sysResPath, SystemProperties::GetColorMode());
    AceTraceEnd();

    AceTraceBegin("CreateAndSetView");
    auto aceView = Platform::AceViewSG::CreateView(instanceId_);
    if (!window_) {
        Platform::AceViewSG::SurfaceCreated(aceView, window_);
    }
    // set view
    int32_t deviceWidth = DisplayInfoJni::getDisplayWidth();
    int32_t deviceHeight = DisplayInfoJni::getDisplayHeight();
    Platform::AceContainerSG::SetView(aceView, density, deviceWidth, deviceHeight, window_);
    AceTraceEnd();
    if (window_) {
        occupiedAreaChangeListener_ = new OccupiedAreaChangeListener(instanceId_);
        window_->RegisterOccupiedAreaChangeListener(occupiedAreaChangeListener_);
    }

    if (appInfo) {
        AceApplicationInfo::GetInstance().SetApiTargetVersion(static_cast<int32_t>(appInfo->apiTargetVersion));
        container->SetApiTargetVersion(appInfo->apiTargetVersion);
    }

    // Set sdk version in module json mode
    if (isModelJson) {
        auto pipeline = container->GetPipelineContext();
        if (pipeline && appInfo) {
            LOGD("SetMinPlatformVersion code is %{public}d", appInfo->apiCompatibleVersion);
            pipeline->SetMinPlatformVersion(appInfo->apiCompatibleVersion);
        }
    }
}

void UIContentImpl::InitOnceAceInfo()
{
    LOGD("Initialize UIContentImpl start.");
    auto context = context_.lock();
    CHECK_NULL_VOID(context);
    static std::once_flag onceFlag;
    std::call_once(onceFlag, [&context]() {
        LOGD("Initialize for current process.");
        Container::UpdateCurrent(INSTANCE_ID_PLATFORM);
        AceApplicationInfo::GetInstance().SetProcessName(context->GetBundleName());
        AceApplicationInfo::GetInstance().SetPackageName(context->GetBundleName());
        AceApplicationInfo::GetInstance().SetDataFileDirPath(context->GetFilesDir());
        AceApplicationInfo::GetInstance().SetUid(context->GetApplicationInfo()->uid);
        AceApplicationInfo::GetInstance().SetPid(context->GetApplicationInfo()->pid);
        ImageFileCache::GetInstance().SetImageCacheFilePath(context->GetCacheDir());
        ImageFileCache::GetInstance().SetCacheFileInfo();
    });
}

void UIContentImpl::InitAceInfoFromResConfig()
{
    ACE_FUNCTION_TRACE();
    auto context = context_.lock();
    CHECK_NULL_VOID(context);
    std::unique_ptr<Global::Resource::ResConfig> resConfig(Global::Resource::CreateResConfig());
    auto resourceManager = context->GetResourceManager();
    if (resourceManager != nullptr) {
        resourceManager->GetResConfig(*resConfig);
        auto localeInfo = resConfig->GetLocaleInfo();
        if (localeInfo != nullptr) {
            auto language = localeInfo->getLanguage();
            auto region = localeInfo->getCountry();
            auto script = localeInfo->getScript();
            AceApplicationInfo::GetInstance().SetLocale((language == nullptr) ? "" : language,
                (region == nullptr) ? "" : region, (script == nullptr) ? "" : script, "");
        } else {
            LOGD("localeInfo is nullptr, set localeInfo to default");
            AceApplicationInfo::GetInstance().SetLocale("", "", "", "");
        }
        if (resConfig->GetColorMode() == Keels::Global::Resource::ColorMode::DARK) {
            SystemProperties::SetColorMode(ColorMode::DARK);
            LOGD("UIContent set dark mode");
        } else {
            SystemProperties::SetColorMode(ColorMode::LIGHT);
            LOGD("UIContent set light mode");
        }
        if (resConfig->GetDirection() == Keels::Global::Resource::Direction::DIRECTION_VERTICAL) {
            SystemProperties::SetDeviceOrientation(ORIENTATION_PORTRAIT);
        } else if (resConfig->GetDirection() == Keels::Global::Resource::Direction::DIRECTION_HORIZONTAL) {
            SystemProperties::SetDeviceOrientation(ORIENTATION_LANDSCAPE);
        }
        SystemProperties::SetDeviceAccess(
            resConfig->GetInputDevice() == Global::Resource::InputDevice::INPUTDEVICE_POINTINGDEVICE);
        double density = resConfig->GetScreenDensity();
        auto config = context->GetConfiguration();
        if (!Positive(density) && config) {
            auto densityDpi =
                config->GetItem(Keels::AbilityRuntime::Platform::ConfigurationInner::APPLICATION_DENSITYDPI);
            if (!densityDpi.empty()) {
                density = std::stoi(densityDpi) / DPI_BASE;
                LOGD("UIContent configDensity %{public}f", density);
            }
        }
        SystemProperties::SetResolution(density);
    }
}

void UIContentImpl::Foreground()
{
    LOGI("UIContentImpl: window foreground");
    PerfMonitor::GetPerfMonitor()->SetAppStartStatus();
    ContainerScope::UpdateRecentForeground(instanceId_);
    Platform::AceContainerSG::OnShow(instanceId_);
    // set the flag isForegroundCalled to be true
    auto container = Platform::AceContainerSG::GetContainer(instanceId_);
    CHECK_NULL_VOID(container);
    auto pipelineContext = container->GetPipelineContext();
    CHECK_NULL_VOID(pipelineContext);
    pipelineContext->SetForegroundCalled(true);
}

void UIContentImpl::Background()
{
    LOGI("UIContentImpl: window background");
    Platform::AceContainerSG::OnHide(instanceId_);
}

void UIContentImpl::Focus()
{
    LOGI("UIContentImpl: window focus");
    ContainerScope::UpdateRecentActive(instanceId_);
    Platform::AceContainerSG::OnActive(instanceId_);
}

void UIContentImpl::UnFocus()
{
    LOGI("UIContentImpl: window unFocus");
    Platform::AceContainerSG::OnInactive(instanceId_);
}

void UIContentImpl::Destroy()
{
    LOGI("UIContentImpl: window destroy");
    auto container = AceEngine::Get().GetContainer(instanceId_);
    CHECK_NULL_VOID(container);
    Platform::AceContainerSG::DestroyContainer(instanceId_);
    ContainerScope::RemoveAndCheck(instanceId_);
}

void UIContentImpl::OnNewWant(const Keels::AAFwk::Want& want)
{
    LOGI("UIContent OnNewWant");
    Platform::AceContainerSG::OnShow(instanceId_);
    std::string params = want.GetStringParam(START_PARAMS_KEY);
    Platform::AceContainerSG::OnNewRequest(instanceId_, params);
}

void UIContentImpl::Finish()
{
    LOGI("UIContent Finish");
    auto container = Platform::AceContainerSG::GetContainer(instanceId_);
    CHECK_NULL_VOID(container);
    container->OnFinish();
}

uint32_t UIContentImpl::GetBackgroundColor()
{
    auto container = Platform::AceContainerSG::GetContainer(instanceId_);
    CHECK_NULL_RETURN(container, 0x000000);
    auto taskExecutor = container->GetTaskExecutor();
    CHECK_NULL_RETURN(taskExecutor, 0x000000);

    ContainerScope scope(instanceId_);
    uint32_t bgColor = 0x000000;
    taskExecutor->PostSyncTask(
        [&bgColor, container]() {
            CHECK_NULL_VOID(container);
            auto pipelineContext = container->GetPipelineContext();
            CHECK_NULL_VOID(pipelineContext);
            bgColor = pipelineContext->GetAppBgColor().GetValue();
        },
        TaskExecutor::TaskType::UI, "KeelsUIContentImplGetBackgroundColor");

    LOGD("UIContentImpl::GetBackgroundColor, value is %{public}u", bgColor);
    return bgColor;
}

void UIContentImpl::SetBackgroundColor(uint32_t color)
{
    LOGD("UIContentImpl: SetBackgroundColor color is %{public}u", color);
    auto container = AceEngine::Get().GetContainer(instanceId_);
    CHECK_NULL_VOID(container);

    ContainerScope scope(instanceId_);
    auto taskExecutor = container->GetTaskExecutor();
    CHECK_NULL_VOID(taskExecutor);
    taskExecutor->PostSyncTask(
        [container, bgColor = color]() {
            auto pipelineContext = container->GetPipelineContext();
            CHECK_NULL_VOID(pipelineContext);
            pipelineContext->SetAppBgColor(Color(bgColor));
        },
        TaskExecutor::TaskType::UI, "KeelsUIContentImplSetBackgroundColor");
}

bool UIContentImpl::ProcessBackPressed()
{
    LOGI("UIContentImpl: ProcessBackPressed: Platform::AceContainerSG::OnBackPressed called");
    auto container = AceEngine::Get().GetContainer(instanceId_);
    CHECK_NULL_RETURN(container, false);

    PerfMonitor::GetPerfMonitor()->RecordInputEvent(LAST_UP, UNKNOWN_SOURCE, 0);
    LOGD("UIContentImpl::ProcessBackPressed AceContainerSG");
    if (Platform::AceContainerSG::OnBackPressed(instanceId_)) {
        LOGD("UIContentImpl::ProcessBackPressed AceContainerSG return true");
        return true;
    }
    LOGD("ProcessBackPressed: Platform::AceContainerSG::OnBackPressed return false");
    return false;
}

bool UIContentImpl::ProcessBasicEvent(const std::vector<TouchEvent>& touchEvents)
{
    auto container = AceEngine::Get().GetContainer(instanceId_);
    CHECK_NULL_RETURN(container, false);

    auto aceView = static_cast<Platform::AceViewSG*>(container->GetView());
    CHECK_NULL_RETURN(aceView, false);

    return aceView->DispatchBasicEvent(touchEvents);
}

bool UIContentImpl::ProcessPointerEvent(const std::shared_ptr<Keels::MMI::PointerEvent>& pointerEvent)
{
    LOGD("UIContentImpl::ProcessPointerEvent called");
    auto container = AceEngine::Get().GetContainer(instanceId_);
    CHECK_NULL_RETURN(container, false);

    auto aceView = static_cast<Platform::AceViewSG*>(container->GetView());
    CHECK_NULL_RETURN(aceView, false);

    return aceView->DispatchTouchEvent(pointerEvent);
}

bool UIContentImpl::ProcessMouseEvent(const std::vector<uint8_t>& data)
{
    LOGD("UIContentImpl::ProcessMouseEvent called");
    auto container = AceEngine::Get().GetContainer(instanceId_);
    CHECK_NULL_RETURN(container, false);

    auto aceView = static_cast<Platform::AceViewSG*>(container->GetView());
    CHECK_NULL_RETURN(aceView, false);
    return aceView->DispatchMouseEvent(data);
}

bool UIContentImpl::ProcessKeyEvent(int32_t keyCode, int32_t keyAction, int32_t repeatTime, int64_t timeStamp,
    int64_t timeStampStart, int32_t metaKey, int32_t sourceDevice, int32_t deviceId, std::string msg)
{
    LOGD("UIContentImpl: OnKeyUp called");
    auto container = AceEngine::Get().GetContainer(instanceId_);
    CHECK_NULL_RETURN(container, false);

    auto aceView = static_cast<Platform::AceViewSG*>(container->GetView());
    CHECK_NULL_RETURN(aceView, false);

    return aceView->DispatchKeyEvent(
        { keyCode, keyAction, repeatTime, timeStamp, timeStampStart, metaKey, sourceDevice, deviceId, msg });
}

void UIContentImpl::UpdateConfiguration(const std::shared_ptr<Keels::AbilityRuntime::Platform::Configuration>& config)
{
    LOGD("UIContentImpl: UpdateConfiguration called");
    CHECK_NULL_VOID(config);
    auto container = Platform::AceContainerSG::GetContainer(instanceId_);
    CHECK_NULL_VOID(container);
    auto taskExecutor = container->GetTaskExecutor();
    CHECK_NULL_VOID(taskExecutor);
    taskExecutor->PostTask(
        [weakContainer = WeakPtr<Platform::AceContainerSG>(container), config]() {
            auto container = weakContainer.Upgrade();
            CHECK_NULL_VOID(container);
            auto colorMode = config->GetItem(Keels::AbilityRuntime::Platform::ConfigurationInner::SYSTEM_COLORMODE);
            auto direction =
                config->GetItem(Keels::AbilityRuntime::Platform::ConfigurationInner::APPLICATION_DIRECTION);
            auto densityDpi =
                config->GetItem(Keels::AbilityRuntime::Platform::ConfigurationInner::APPLICATION_DENSITYDPI);
            auto language = config->GetItem(Keels::AbilityRuntime::Platform::ConfigurationInner::APPLICATION_LANGUAGE);
            container->UpdateConfiguration(colorMode, direction, densityDpi, language);
        },
        TaskExecutor::TaskType::UI, "KeelsUicontentUpdateConfiguration");
    LOGD("UIContentImpl: UpdateConfiguration called End");
}

void UIContentImpl::UpdateViewportConfig(const ViewportConfig& config, Keels::Rosen::WindowSizeChangeReason reason)
{
    LOGD("UIContentImpl: UpdateViewportConfig %{public}s", config.ToString().c_str());
    ACE_SCOPED_TRACE("UpdateViewportConfig %s", config.ToString().c_str());

    auto orientation = config.Height() >= config.Width() ? ORIENTATION_PORTRAIT : ORIENTATION_LANDSCAPE;
    SystemProperties::InitDeviceInfo(config.Width(), config.Height(), orientation, config.Density(), false);
    SystemProperties::SetResolution(config.Density());
    SystemProperties::SetDeviceOrientation(
        config.Height() >= config.Width() ? ORIENTATION_PORTRAIT : ORIENTATION_LANDSCAPE);
    auto container = Platform::AceContainerSG::GetContainer(instanceId_);
    CHECK_NULL_VOID(container);
    auto taskExecutor = container->GetTaskExecutor();
    CHECK_NULL_VOID(taskExecutor);
    container->SetWindowPos(config.Left(), config.Top());
    auto pipelineContext = container->GetPipelineContext();
    if (pipelineContext) {
        pipelineContext->SetDisplayWindowRectInfo(
            Rect(Offset(config.Left(), config.Top()), Size(config.Width(), config.Height())));
    }
    auto aceView = static_cast<Platform::AceViewSG*>(container->GetAceViewEx());
    CHECK_NULL_VOID(aceView);
    Platform::AceViewSG::SetViewportMetrics(aceView, config);
    Platform::AceViewSG::SurfaceChanged(
        aceView, config.Width(), config.Height(), config.Orientation(), static_cast<WindowSizeChangeReason>(reason));
    Platform::AceViewSG::SurfacePositionChanged(aceView, config.Left(), config.Top());
    SubwindowManager::GetInstance()->ClearToastInSubwindow();
}

// Control filtering
bool UIContentImpl::GetAllComponents(NodeId nodeID, Keels::Ace::Platform::ComponentInfo& components)
{
    LOGD("UIContentImpl::GetAllComponents enter.");
    auto container = Platform::AceContainerSG::GetContainer(instanceId_);
    CHECK_NULL_RETURN(container, false);
    if (container->GetPipelineContext()) {
        auto accessibilityManager = container->GetPipelineContext()->GetAccessibilityManager();
        if (accessibilityManager) {
            auto accessibilityNodeManager =
                AceType::DynamicCast<Keels::Ace::Framework::AccessibilityNodeManager>(accessibilityManager);
            auto accessibilityManagerImpl =
                AceType::DynamicCast<Keels::Ace::Framework::AccessibilityManagerImpl>(accessibilityNodeManager);
            auto ret = accessibilityManagerImpl->GetAllComponents(nodeID, components);
            LOGD("UIContentImpl::GetAllComponents ret = %d", ret);
            return ret;
        }
    }
    LOGD("UIContentImpl::GetAllComponents exit.");
    return false;
}

RefPtr<Ace::PixelMap> UIContentImpl::GetPixelMapByComponentInfo(
    const Keels::Ace::Platform::ComponentInfo& componentInfo)
{
    LOGD("UIContentImpl::GetPixelMapByComponentId enter.");
    auto container = Platform::AceContainerSG::GetContainer(instanceId_);
    CHECK_NULL_RETURN(container, nullptr);
    if (container->GetPipelineContext()) {
        auto accessibilityManager = container->GetPipelineContext()->GetAccessibilityManager();
        if (accessibilityManager) {
            auto accessibilityNodeManager =
                AceType::DynamicCast<Keels::Ace::Framework::AccessibilityNodeManager>(accessibilityManager);
            auto accessibilityManagerImpl =
                AceType::DynamicCast<Keels::Ace::Framework::AccessibilityManagerImpl>(accessibilityNodeManager);
            return accessibilityManagerImpl->GetPixelMapByComponentInfo(componentInfo);
        }
    }
    LOGD("UIContentImpl::GetPixelMapByComponentId exit.");
    return nullptr;
}

RefPtr<Ace::PixelMap> UIContentImpl::GetRootPixelMap()
{
    LOGD("UIContentImpl::GetRootPixelMap enter.");
    auto container = Platform::AceContainerSG::GetContainer(instanceId_);
    CHECK_NULL_RETURN(container, nullptr);
    auto pipeline = AceType::DynamicCast<NG::PipelineContext>(container->GetPipelineContext());
    CHECK_NULL_RETURN(pipeline, nullptr);
    auto rootNode = pipeline->GetRootElement();
    CHECK_NULL_RETURN(rootNode, nullptr);
    return rootNode->GetPixelMap();
}

void UIContentImpl::DumpInfo(const std::vector<std::string>& params, std::vector<std::string>& info)
{
    auto container = Platform::AceContainerSG::GetContainer(instanceId_);
    CHECK_NULL_VOID(container);
    container->Dump(params, info);
}

void UIContentImpl::SetNextFrameLayoutCallback(std::function<void()>&& callback)
{
    CHECK_NULL_VOID(callback);
    auto container = Platform::AceContainerSG::GetContainer(instanceId_);
    CHECK_NULL_VOID(container);
    auto pipelineContext = container->GetPipelineContext();
    CHECK_NULL_VOID(pipelineContext);
    pipelineContext->SetNextFrameLayoutCallback(std::move(callback));
}

bool UIContentImpl::WaitForIdle(int32_t idleTimeMs, int32_t timeoutMs)
{
    auto container = Platform::AceContainerSG::GetContainer(instanceId_);
    CHECK_NULL_RETURN(container, false);
    auto pipeline = AceType::DynamicCast<NG::PipelineContext>(container->GetPipelineContext());
    CHECK_NULL_RETURN(pipeline, false);
    return pipeline->WaitForIdle(idleTimeMs, timeoutMs);
}

void UIContentImpl::NotifyMemoryLevel(int32_t level)
{
    LOGD("Receive Memory level notification, level: %{public}d", level);
    auto container = Platform::AceContainerSG::GetContainer(instanceId_);
    CHECK_NULL_VOID(container);
    auto pipelineContext = container->GetPipelineContext();
    CHECK_NULL_VOID(pipelineContext);
    ContainerScope scope(instanceId_);
    pipelineContext->NotifyMemoryLevel(level);
}

void UIContentImpl::NotifySurfaceCreated()
{
    LOGD("UIContentImpl: NotifySurfaceCreated called.");
    auto container = AceEngine::Get().GetContainer(instanceId_);
    CHECK_NULL_VOID(container);
    auto pipeline = container->GetPipelineContext();
    CHECK_NULL_VOID(pipeline);
    ContainerScope scope(instanceId_);
    auto* window = pipeline->GetWindow();
    CHECK_NULL_VOID(window);
    window->Init();
    window->RequestFrame();
}

void UIContentImpl::NotifySurfaceDestroyed()
{
    LOGD("UIContentImpl: NotifySurfaceDestroyed called.");
    auto container = AceEngine::Get().GetContainer(instanceId_);
    CHECK_NULL_VOID(container);
    auto aceView = static_cast<Platform::AceViewSG*>(container->GetView());
    CHECK_NULL_VOID(aceView);
    aceView->NotifySurfaceDestroyed();
}

std::unique_ptr<UIContent> UIContent::Create(Keels::AbilityRuntime::Platform::Context* context)
{
    std::unique_ptr<UIContent> content;
    content.reset(new UIContentImpl(context));
    return content;
}

void UIContentImpl::InitializeSubWindow()
{
    CHECK_NULL_VOID(window_);
    LOGD("The window name is %{public}s", window_->GetWindowName().c_str());

    instanceId_ = window_->GetWindowId();
    std::weak_ptr<Keels::AppExecFwk::AbilityInfo> abilityInfo;
    std::weak_ptr<Keels::AbilityRuntime::Platform::Context> runtimeContext;

#ifndef THIRD_PARTY_BUILD
    auto frontendType = CJUtils::IsCJFrontendContext(context_.lock().get()) ? FrontendType::DECLARATIVE_CJ
                                                                            : FrontendType::DECLARATIVE_JS;
#else
    auto frontendType = FrontendType::DECLARATIVE_JS;
#endif
    auto container = AceType::MakeRefPtr<Platform::AceContainerSG>(instanceId_, frontendType, runtimeContext,
        abilityInfo, std::make_unique<ContentEventCallback>([] {
            // Sub-window ,just return.
            LOGD("Content event callback");
        }),
        false, true);

    AceEngine::Get().AddContainer(instanceId_, container);
    touchOutsideListener_ = new TouchOutsideListener(instanceId_);
    window_->RegisterTouchOutsideListener(touchOutsideListener_);
    windowLifeCycleListener_ = new WindowLifeCycleListener(instanceId_);
    window_->RegisterLifeCycleListener(windowLifeCycleListener_);
    occupiedAreaChangeListener_ = new OccupiedAreaChangeListener(instanceId_);
    window_->RegisterOccupiedAreaChangeListener(occupiedAreaChangeListener_);
}
} // namespace Keels::Ace::Platform

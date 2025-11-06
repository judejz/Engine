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

#include "ability.h"

#include "cj_ability.h"
#include "hilog.h"
#include "runtime.h"
#include "window_view_adapter.h"
#include "stage_application_info_adapter.h"

using namespace Keels::AppExecFwk;
namespace Keels {
namespace Rosen {
    void MountThirdPartyUIContent(const std::shared_ptr<Window>& window);
}
namespace AbilityRuntime {
namespace Platform {
std::shared_ptr<Ability> Ability::Create(const std::unique_ptr<AbilityRuntime::Runtime>& runtime)
{
    if (!runtime) {
        HILOG_INFO("Ability created, runtime null");
        return std::make_shared<Ability>();
    }

#ifndef THIRD_PARTY_BUILD
    switch (runtime->GetLanguage()) {
        case AbilityRuntime::Runtime::Language::CJ:
            HILOG_INFO("CJAbility created");
            return AbilityRuntime::Platform::CJAbility::Create(runtime);

        default:
            HILOG_INFO("Ability created");
            return std::make_shared<Ability>();
    }
#else
    return std::make_shared<Ability>();
#endif
}

void Ability::Init(const std::shared_ptr<AppExecFwk::AbilityInfo>& abilityInfo)
{
    abilityInfo_ = abilityInfo;

    abilityLifecycleExecutor_ = std::make_shared<AbilityLifecycleExecutor>();
    if (abilityLifecycleExecutor_ != nullptr) {
        abilityLifecycleExecutor_->DispatchLifecycleState(AbilityLifecycleExecutor::LifecycleState::INITIAL);
    } else {
        HILOG_ERROR("abilityLifecycleExecutor_ make failed.");
    }
}

void Ability::OnCreate(const Want& want)
{
    HILOG_DEBUG("Ability::OnCreate, ability name:%{public}s", GetAbilityName().c_str());
    SetWant(want);

    if (abilityLifecycleExecutor_ == nullptr) {
        HILOG_ERROR("Ability::OnCreate error. abilityLifecycleExecutor_ == nullptr.");
        return;
    }
    if (abilityInfo_ != nullptr && abilityInfo_->isStageBasedModel) {
        abilityLifecycleExecutor_->DispatchLifecycleState(AbilityLifecycleExecutor::LifecycleState::STARTED_NEW);
    } else {
        abilityLifecycleExecutor_->DispatchLifecycleState(AbilityLifecycleExecutor::LifecycleState::INACTIVE);
    }

    if (windowStage_ == nullptr) {
        windowStage_ = std::make_shared<Rosen::WindowStage>();
        if (windowStage_ == nullptr) {
            HILOG_ERROR("windowStage_ is nullptr");
            return;
        }
#ifdef ANDROID_PLATFORM
        windowStage_->Init(GetAbilityContext(), WindowViewAdapter::GetInstance()->GetWindowView(GetInstanceName()),
            WindowViewAdapter::GetInstance()->GetJniEnv().get());
#else
        windowStage_->Init(GetAbilityContext(), WindowViewAdapter::GetInstance()->GetWindowView(GetInstanceName()));
#endif
        isDispatchOnWindowStageCreated_ = true;
    }
}

void Ability::OnNewWant(const Want& want)
{
    HILOG_DEBUG("Ability::OnNewWant, ability name:%{public}s", GetAbilityName().c_str());
}

void Ability::OnForeground(const Want& want)
{
    HILOG_DEBUG("Ability::OnForeground, ability name:%{public}s", GetAbilityName().c_str());

    if (!abilityContext_) {
        HILOG_ERROR("Ability::OnForeground, abilityContext_ is nullptr");
        return;
    }
    if (!abilityContext_->GetApplicationContext()) {
        HILOG_ERROR("Ability::OnForeground, abilityContext_->GetApplicationContext() is nullptr");
        return;
    }
    if (isDispatchOnWindowStageCreated_) {
        if (abilityContext_->GetApplicationContext()->GetUsingThirdPartyFrontend())
        {
            if (windowStage_ == nullptr) {
                HILOG_ERROR("windowStage_ is nullptr");
                return;
            }
            auto window = windowStage_->GetMainWindow();
            if (window == nullptr) {
                HILOG_ERROR("window is nullptr");
                return;
            }
            MountThirdPartyUIContent(window);
        } else {
            OnWindowStageCreated();
        }
        isDispatchOnWindowStageCreated_ = false;
    }

    DispatchLifecycleOnForeground(want);
}

void Ability::DispatchLifecycleOnForeground(const Want& want)
{
    if (abilityLifecycleExecutor_ == nullptr) {
        HILOG_ERROR("Ability::DispatchLifecycleOnForeground error. abilityLifecycleExecutor_ == nullptr.");
        return;
    }
    if (abilityInfo_ != nullptr && abilityInfo_->isStageBasedModel) {
        abilityLifecycleExecutor_->DispatchLifecycleState(AbilityLifecycleExecutor::LifecycleState::FOREGROUND_NEW);
    } else {
        abilityLifecycleExecutor_->DispatchLifecycleState(AbilityLifecycleExecutor::LifecycleState::INACTIVE);
    }
}

void Ability::OnBackground()
{
    HILOG_DEBUG("Ability::OnBackground, ability name:%{public}s", GetAbilityName().c_str());

    if (abilityLifecycleExecutor_ == nullptr) {
        HILOG_ERROR("Ability::OnBackground error. abilityLifecycleExecutor_ == nullptr.");
        return;
    }

    if (abilityInfo_ != nullptr && abilityInfo_->isStageBasedModel) {
        abilityLifecycleExecutor_->DispatchLifecycleState(AbilityLifecycleExecutor::LifecycleState::BACKGROUND_NEW);
    } else {
        abilityLifecycleExecutor_->DispatchLifecycleState(AbilityLifecycleExecutor::LifecycleState::BACKGROUND);
    }
}

void Ability::OnDestroy()
{
    HILOG_DEBUG("Ability::OnDestroy, ability name:%{public}s", GetAbilityName().c_str());

    OnWindowStageDestroy();

    if (abilityLifecycleExecutor_ == nullptr) {
        HILOG_ERROR("Ability::OnStop error. abilityLifecycleExecutor_ == nullptr.");
        return;
    }
    abilityLifecycleExecutor_->DispatchLifecycleState(AbilityLifecycleExecutor::LifecycleState::STOPED_NEW);
}

void Ability::OnWindowStageCreated()
{
    HILOG_DEBUG("Ability::OnWindowStageCreated, ability name:%{public}s", GetAbilityName().c_str());
}

void Ability::OnWindowStageDestroy()
{
    HILOG_DEBUG("Ability::OnWindowStageDestroy, ability name:%{public}s", GetAbilityName().c_str());
    WindowViewAdapter::GetInstance()->RemoveWindowView(instanceName_);
}

void Ability::SetWant(const AAFwk::Want& want)
{
    want_ = std::make_shared<AAFwk::Want>(want);
}

std::shared_ptr<AAFwk::Want> Ability::GetWant()
{
    return want_;
}

std::string Ability::GetAbilityName()
{
    if (abilityInfo_ != nullptr) {
        return abilityInfo_->name;
    }

    // thirdy party frontend could have no abilityInfo_
    HILOG_DEBUG("Ability::GetAbilityName abilityInfo_ is nullptr");

    if (want_ != nullptr) {
        return want_->GetAbilityName();
    }
    return "";
}

AbilityLifecycleExecutor::LifecycleState Ability::GetState()
{
    if (abilityLifecycleExecutor_ == nullptr) {
        HILOG_ERROR("Ability::GetState error. abilityLifecycleExecutor_ == nullptr.");
        return AbilityLifecycleExecutor::LifecycleState::UNINITIALIZED;
    }

    return (AbilityLifecycleExecutor::LifecycleState)abilityLifecycleExecutor_->GetState();
}

void Ability::OnConfigurationUpdate(const Configuration& configuration)
{
    HILOG_DEBUG("Ability::OnConfigurationUpdate, ability name:%{public}s", GetAbilityName().c_str());
    if (abilityContext_ == nullptr) {
        HILOG_ERROR("abilityContext_ is nullptr");
        return;
    }
    auto resourceManager = abilityContext_->GetResourceManager();
    if (resourceManager == nullptr) {
        HILOG_ERROR("resourceManager is nullptr");
        return;
    }
    std::unique_ptr<Global::Resource::ResConfig> resConfig(Global::Resource::CreateResConfig());
    if (resConfig == nullptr) {
        HILOG_ERROR("resConfig is nullptr");
        return;
    }
    std::string language { "" };
    std::string country { "" };
    std::string script { "" };
    StageApplicationInfoAdapter::GetInstance()->GetLocale(language, country, script);
    resConfig->SetLocaleInfo(language.c_str(), script.c_str(), country.c_str());
    auto colorMode = configuration.GetItem(ConfigurationInner::SYSTEM_COLORMODE);
    if (colorMode != "") {
        Global::Resource::ColorMode mode;
        if (colorMode == ConfigurationInner::COLOR_MODE_LIGHT) {
            mode = Global::Resource::ColorMode::LIGHT;
        } else if (colorMode == ConfigurationInner::COLOR_MODE_DARK) {
            mode = Global::Resource::ColorMode::DARK;
        } else {
            mode = Global::Resource::ColorMode::COLOR_MODE_NOT_SET;
        }
        resConfig->SetColorMode(mode);
    }
    resourceManager->UpdateResConfig(*resConfig);
}

const LaunchParam& Ability::GetLaunchParam() const
{
    return launchParam_;
}

void Ability::OnAbilityResult(int32_t requestCode, int32_t resultCode, const AAFwk::Want& resultWant)
{
    HILOG_DEBUG("Ability::OnAbilityResult, ability name:%{public}s", GetAbilityName().c_str());
}
} // namespace Platform
} // namespace AbilityRuntime
} // namespace Keels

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

#include "ability_context_adapter.h"

#include <cctype>
#include <list>

#include "ability_manager_errors.h"
#include "application_context_adapter.h"
#include "base/log/log.h"
#include "base/utils/string_utils.h"

namespace OHOS {
namespace AbilityRuntime {
namespace Platform {
namespace {
const std::string ABILITY_NAME = "Ability";
const std::string ACTIVITY_NAME = "Activity";
} // namespace

std::shared_ptr<AbilityContextAdapter> AbilityContextAdapter::instance_ = nullptr;
std::mutex AbilityContextAdapter::mutex_;
std::list<std::string> objectsList;

AbilityContextAdapter::AbilityContextAdapter() {}

AbilityContextAdapter::~AbilityContextAdapter() {}

std::shared_ptr<AbilityContextAdapter> AbilityContextAdapter::GetInstance()
{
    if (instance_ == nullptr) {
        std::lock_guard<std::mutex> lock(mutex_);
        if (instance_ == nullptr) {
            instance_ = std::make_shared<AbilityContextAdapter>();
        }
    }

    return instance_;
}

void AbilityContextAdapter::AddStageActivity(const std::string& instanceName, jobject stageActivity)
{

}

int32_t AbilityContextAdapter::StartAbility(const std::string& instanceName, const AAFwk::Want& want)
{
    return ERR_OK;
}

int32_t AbilityContextAdapter::DoAbilityForeground(const std::string& fullName)
{
    return ERR_OK;
}

int32_t AbilityContextAdapter::DoAbilityBackground(const std::string& fullName)
{
    return ERR_OK;
}

void AbilityContextAdapter::TerminateSelf(const std::string& instanceName)
{

}

void AbilityContextAdapter::RemoveStageActivity(const std::string& instanceName)
{

}

int32_t AbilityContextAdapter::StartAbilityForResult(
    const std::string& instanceName, const AAFwk::Want& want, int32_t requestCode)
{
    return ERR_OK;
}

int32_t AbilityContextAdapter::TerminateAbilityWithResult(
    const std::string& instanceName, const AAFwk::Want& resultWant, int32_t resultCode)
{
    return ERR_OK;
}

void AbilityContextAdapter::ParseWant(
    const AAFwk::Want& want, std::string& bundleName, std::string& activityName, std::string& wantParams)
{

}

void AbilityContextAdapter::SetPlatformBundleName(const std::string& platformBundleName)
{
    platformBundleName_ = platformBundleName;
}

std::string AbilityContextAdapter::GetPlatformBundleName()
{
    return platformBundleName_;
}

int32_t AbilityContextAdapter::ReportDrawnCompleted(const std::string& instanceName)
{
    return ERR_OK;
}
} // namespace Platform
} // namespace AbilityRuntime
} // namespace OHOS

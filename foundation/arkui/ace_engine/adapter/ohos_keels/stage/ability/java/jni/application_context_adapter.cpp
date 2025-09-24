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

#include "application_context_adapter.h"

#include <cctype>
#include "ability_manager_errors.h"
#include "base/log/log.h"

namespace OHOS {
namespace AbilityRuntime {
namespace Platform {
namespace {
const std::string ABILITY_NAME = "Ability";
const std::string ACTIVITY_NAME = "Activity";
} // namespace
std::shared_ptr<ApplicationContextAdapter> ApplicationContextAdapter::instance_ = nullptr;
std::mutex ApplicationContextAdapter::mutex_;
ApplicationContextAdapter::ApplicationContextAdapter() : object_(nullptr, nullptr) {}

ApplicationContextAdapter::~ApplicationContextAdapter() {}

std::shared_ptr<ApplicationContextAdapter> ApplicationContextAdapter::GetInstance()
{
    if (instance_ == nullptr) {
        std::lock_guard<std::mutex> lock(mutex_);
        if (instance_ == nullptr) {
            instance_ = std::make_shared<ApplicationContextAdapter>();
        }
    }

    return instance_;
}

int32_t ApplicationContextAdapter::StartAbility(const AAFwk::Want& want)
{
    return ERR_OK;
}

void ApplicationContextAdapter::SetStageApplicationDelegate(jobject stageApplicationDelegate)
{

}

std::string ApplicationContextAdapter::ConvertJstringToString(std::shared_ptr<JNIEnv> env, jclass cls, jstring jstr)
{
   return "";
}

int32_t ApplicationContextAdapter::FinishUserTest()
{
    return ERR_OK;
}

std::string ApplicationContextAdapter::GetTopAbility()
{
    return "";
}

void ApplicationContextAdapter::Print(std::string msg)
{

}

std::vector<RunningProcessInfo> ApplicationContextAdapter::GetRunningProcessInformation()
{
    return {};
}
} // namespace Platform
} // namespace AbilityRuntime
} // namespace OHOS

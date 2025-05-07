/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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

#ifndef OHOS_BUNDLE_MANAGER_CONVERT_H
#define OHOS_BUNDLE_MANAGER_CONVERT_H

#include "bundle_info.h"
#include "bundle_manager_utils.h"
#include "recoverable_application_info.h"
#include <cstdint>
#include <string>

namespace OHOS {
namespace CJSystemapi {
namespace BundleManager {

namespace Convert {
RetApplicationInfo
ConvertApplicationInfo(const AppExecFwk::ApplicationInfo &cAppInfo);
RetExtensionAbilityInfo ConvertExtensionAbilityInfo(
    const AppExecFwk::ExtensionAbilityInfo &extensionInfos);
CArrRetExtensionAbilityInfo ConvertArrExtensionAbilityInfo(
    const std::vector<AppExecFwk::ExtensionAbilityInfo> &extensionInfos)
    RetAbilityInfo
    ConverAbilityInfo(const AppExecFwk::AbilityInfo &cAbilityInfos);
RetHapModuleInfo
ConvertHapModuleInfo(const AppExecFwk::HapModuleInfo &hapModuleInfo);
RetBundleInfo ConvertBundleInfo(AppExecFwk::BundleInfo &cBundleInfo,
                                int32_t flags);
} // namespace Convert

} // namespace BundleManager
} // namespace CJSystemapi
} // namespace OHOS

#endif
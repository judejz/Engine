/*
 * Copyright (c) 2022 Huawei Device Co., Ltd.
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

#ifndef FOUNDATION_ACE_ADAPTER_ANDROID_ENTRANCE_JAVA_JNI_APK_ASSET_PROVIDER_H
#define FOUNDATION_ACE_ADAPTER_ANDROID_ENTRANCE_JAVA_JNI_APK_ASSET_PROVIDER_H

#include <memory>
#include <string>

#include "adapter/android/entrance/java/jni/pack_asset_provider.h"
#include "base/resource/asset_manager.h"
#include "base/utils/macros.h"
#include "core/common/asset_manager_impl.h"

namespace OHOS::Ace {
class ACE_EXPORT ApkAssetProvider : public AssetProviderImpl {
    DECLARE_ACE_TYPE(ApkAssetProvider, AssetProviderImpl);

public:
    explicit ApkAssetProvider(std::unique_ptr<PackAssetProvider> provider, const std::string basePath = "")
        : basePath_(basePath), assetProvider_(std::move(provider))
    {
        LOGD("Create apkassetprovider base path: %{public}s", basePath.c_str());
    }
    ~ApkAssetProvider() override = default;

    void SetAssetManager(AAssetManager* assetManager)
    {
    }

    std::unique_ptr<AssetMapping> GetAsMapping(const std::string& assetName) const override
    {
        if (!assetProvider_) {
            return nullptr;
        }

        std::string name;
        if (assetName.find("./") == 0) {
            name = assetName.substr(2); // 2 for jumping ahead of ./
        } else {
            name = assetName;
        }

        return assetProvider_->GetAsMapping(name);
    }

    std::vector<std::unique_ptr<AssetMapping>> GetAsMappingFromI18n(const std::string& assetName) const override
    {
        return {};
    }

    bool IsValid() const override
    {
        if (!assetProvider_) {
            return false;
        }
        return assetProvider_->IsValid();
    }

    void SetAppPath(const std::string& appPath)
    {
        appPath_ = appPath;
    }

    std::string GetAssetPath(const std::string& assetName, bool isAddHapPath) override
    {
        return "";
    }

    void GetAssetList(const std::string& path, std::vector<std::string>& assetList) override
    {
    }

private:
    std::string basePath_;
    std::unique_ptr<PackAssetProvider> assetProvider_;
    std::string appPath_;
};

} // namespace OHOS::Ace

#endif // FOUNDATION_ACE_ADAPTER_ANDROID_ENTRANCE_JAVA_JNI_APK_ASSET_PROVIDER_H

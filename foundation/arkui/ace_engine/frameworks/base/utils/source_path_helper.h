/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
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

#ifndef FOUNDATION_ACE_FRAMEWORKS_BASE_UTILS_SOURCE_PATH_HELPER_H
#define FOUNDATION_ACE_FRAMEWORKS_BASE_UTILS_SOURCE_PATH_HELPER_H

#include <algorithm>
#include <string>

#include "base/utils/string_utils.h"

namespace Keels::Ace::SourcePathHelper {

constexpr char RESOURCE_MEDIA_PATH_PREFIX[] = "resources/base/media/";

inline std::string GetScheme(const std::string& uri)
{
    auto iter = uri.find(':');
    if (iter == std::string::npos) {
        return "";
    }
    std::string head = uri.substr(0, iter);
    std::transform(head.begin(), head.end(), head.begin(), [](unsigned char c) { return std::tolower(c); });
    return head;
}

inline bool HasScheme(const std::string& uri)
{
    return uri.find(':') != std::string::npos;
}

inline bool IsAssetPath(const std::string& uri)
{
    return !uri.empty() && !HasScheme(uri);
}

inline bool IsFilePath(const std::string& uri)
{
    return GetScheme(uri) == "file";
}

inline bool IsHttpPath(const std::string& uri)
{
    auto scheme = GetScheme(uri);
    return scheme == "http" || scheme == "https";
}

inline std::string NormalizeAssetPath(const std::string& uri)
{
    if (uri.empty()) {
        return uri;
    }
    if (uri[0] == '/') {
        return uri.substr(1);
    }
    if (uri.size() > 2 && uri[0] == '.' && uri[1] == '/') {
        return uri.substr(2);
    }
    return uri;
}

inline bool IsResourceMediaAssetPath(const std::string& uri)
{
    if (!IsAssetPath(uri)) {
        return false;
    }
    return StringUtils::StartWith(NormalizeAssetPath(uri), RESOURCE_MEDIA_PATH_PREFIX);
}

inline std::string NormalizeCommonMediaPath(const std::string& uri)
{
    if (IsAssetPath(uri)) {
        return NormalizeAssetPath(uri);
    }
    return uri;
}

} // namespace Keels::Ace::SourcePathHelper

#endif // FOUNDATION_ACE_FRAMEWORKS_BASE_UTILS_SOURCE_PATH_HELPER_H

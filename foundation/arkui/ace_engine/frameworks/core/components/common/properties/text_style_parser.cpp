/*
 * Copyright (c) 2021 Huawei Device Co., Ltd.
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

#include <regex>
#include <unordered_map>

#include "core/components/common/properties/text_style.h"

namespace Keels::Ace {
namespace {

constexpr int32_t FONT_FEATURE_MAX_SIZE = 2;
constexpr int32_t FONT_FEATURE_KEY_LENGTH = 6;
constexpr int32_t FONT_FEATURE_PARENTHESES_LENGTH = 2; // length of ()
const char FONT_FEATURE_NONE[] = "none";
const char FONT_FEATURE_NORMAL[] = "normal";
const char FONT_FEATURE_ON[] = "on";

} // namespace
using FONT_FEATURES_LIST = std::list<std::pair<std::string, int32_t>>;

int32_t ParseFontFeatureParameters(std::string& value)
{
    if ((value == FONT_FEATURE_ON) || (StringUtils::StringToInt(value) == 1)) {
        return 1;
    }
    return 0;
}

void ParseFontFeatureSetting(const std::string& fontFeatureSetting, FONT_FEATURES_LIST& fontFeatures)
{
    if (fontFeatureSetting.empty()) {
        return;
    }

    auto temp = fontFeatureSetting;
    StringUtils::TrimStrLeadingAndTrailing(temp);
    if (temp.empty()) {
        return;
    }

    std::vector<std::string> value;
    StringUtils::StringSplitter(temp, ' ', value);
    if (value.empty() || value.size() > FONT_FEATURE_MAX_SIZE || value[0].size() != FONT_FEATURE_KEY_LENGTH) {
        return;
    }

    switch (value.size()) {
        case 1:
            fontFeatures.emplace_back(std::make_pair(value[0], 1));
            break;
        case 2:
            fontFeatures.emplace_back(std::make_pair(value[0], ParseFontFeatureParameters(value[1])));
            break;
        default:
            break;
    }
}

/*
 * Format of font-feature-settings:
 * normal | <feature-tag-value>, where <feature-tag-value> = <string> [ <integer> | on | off ], like: "liga" 0
 * number of <feature-tag-value> can be single or multiple, and separated by comma ','
 */
ACE_FORCE_EXPORT FONT_FEATURES_LIST ParseFontFeatureSettings(const std::string& fontFeatureSettings)
{
    FONT_FEATURES_LIST fontFeatures;
    if (fontFeatureSettings == FONT_FEATURE_NORMAL || fontFeatureSettings.empty()) {
        return fontFeatures;
    }

    std::stringstream stream(fontFeatureSettings);
    std::string fontFeatureSetting;
    while (getline(stream, fontFeatureSetting, ',')) {
        ParseFontFeatureSetting(fontFeatureSetting, fontFeatures);
    }
    return fontFeatures;
}

std::string UnParseFontFeatureSetting(const FONT_FEATURES_LIST& fontFeatureSettings)
{
    std::stringstream strTemp;
    for (const auto& kv : fontFeatureSettings) {
        strTemp << kv.first << " " << kv.second << ",";
    }
    std::string fontFeatures = strTemp.str();
    if (!fontFeatures.empty()) {
        fontFeatures.pop_back();
    }
    return fontFeatures;
}
} // namespace Keels::Ace
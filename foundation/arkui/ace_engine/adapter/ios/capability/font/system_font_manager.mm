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
#include "adapter/ios/capability/font/system_font_manager.h"

#include <algorithm>
#include <cstdint>
#include <cmath>

#import <Foundation/foundation.h>
#import <UIKit/UIKit.h>

namespace Keels::Ace::Platform {
namespace {
constexpr uint32_t DEFAULT_FONT_WEIGHT = 400;
constexpr uint32_t MIN_FONT_WEIGHT = 1;
constexpr uint32_t MAX_FONT_WEIGHT = 1000;
constexpr CGFloat MIN_UI_FONT_WEIGHT = -1.0;
constexpr CGFloat MAX_UI_FONT_WEIGHT = 1.0;

uint32_t ConvertUIFontWeightToFontWeight(CGFloat uiWeight)
{
    auto clampedWeight = std::clamp(uiWeight, MIN_UI_FONT_WEIGHT, MAX_UI_FONT_WEIGHT);
    double platformWeight = DEFAULT_FONT_WEIGHT;
    if (clampedWeight <= 0.0) {
        platformWeight = DEFAULT_FONT_WEIGHT + clampedWeight * (DEFAULT_FONT_WEIGHT - MIN_FONT_WEIGHT);
    } else {
        platformWeight = DEFAULT_FONT_WEIGHT + clampedWeight * (MAX_FONT_WEIGHT - DEFAULT_FONT_WEIGHT);
    }
    auto roundedWeight = static_cast<int32_t>(std::lround(platformWeight));
    roundedWeight = std::clamp(
        roundedWeight, static_cast<int32_t>(MIN_FONT_WEIGHT), static_cast<int32_t>(MAX_FONT_WEIGHT));
    return static_cast<uint32_t>(roundedWeight);
}

void UpdateFontWeight(const UIFont* font, FontInfo& fontInfo)
{
    if (!font) {
        fontInfo.weight = DEFAULT_FONT_WEIGHT;
        return;
    }
    NSDictionary* traits = [font.fontDescriptor objectForKey:UIFontDescriptorTraitsAttribute];
    if ([traits isKindOfClass:[NSDictionary class]]) {
        id weightValue = [traits objectForKey:UIFontWeightTrait];
        if ([weightValue isKindOfClass:[NSNumber class]]) {
            fontInfo.weight = ConvertUIFontWeightToFontWeight([(NSNumber*)weightValue doubleValue]);
            return;
        }
    }
    fontInfo.weight = DEFAULT_FONT_WEIGHT;
}
} // namespace

std::unique_ptr<FontNameFamilyMap> SystemFontManager::fontNameFamilyMap_ = nullptr;

void SystemFontManager::GetSystemFontList(std::vector<std::string>& fontList)
{
    GetSystemFontNameFamilyMap();
    if (!fontNameFamilyMap_) {
        return;
    }
    for (auto iter = fontNameFamilyMap_->begin(); iter != fontNameFamilyMap_->end(); iter++) {
        fontList.push_back(iter->first);
    }
}

bool SystemFontManager::GetSystemFont(const std::string& fontName, FontInfo& fontInfo)
{
    static std::map<std::string, FontInfo> fontInfoCache;
    auto findIter = fontInfoCache.find(fontName);
    if (fontInfoCache.end() != findIter) {
        fontInfo.fullName = findIter->first;
        fontInfo.family = findIter->second.family;
        fontInfo.postScriptName = findIter->second.postScriptName;
        fontInfo.weight = findIter->second.weight;
        fontInfo.italic = findIter->second.italic;
        fontInfo.monoSpace = findIter->second.monoSpace;
        fontInfo.symbolic = findIter->second.symbolic;
        return true;
    }
    if (!GetSystemFontDetailByName(fontName, fontInfo)) {
        return false;
    }
    fontInfoCache[fontName] = fontInfo;
    return true;
}

bool SystemFontManager::GetSystemFontDetailByName(const std::string& fontName, FontInfo& fontInfo)
{
    GetSystemFontNameFamilyMap();
    if (!fontNameFamilyMap_) {
        return false;
    }
    auto findIter = fontNameFamilyMap_->find(fontName);
    if (fontNameFamilyMap_->end() == findIter) {
        return false;
    }
    fontInfo.fullName = findIter->first;
    fontInfo.family = findIter->second;
    NSString* name = [NSString stringWithFormat:@"%s", fontName.c_str()];
    CGFloat fontSize = [UIFont systemFontSize];
    UIFont* font = [UIFont fontWithName:name size:fontSize];
    if (!font) {
        return false;
    }
    fontInfo.postScriptName = std::string([font.fontDescriptor.postscriptName UTF8String]);
    UpdateFontWeight(font, fontInfo);
    if (font.fontDescriptor.symbolicTraits & UIFontDescriptorTraitItalic) {
        fontInfo.italic = true;
    }
    if (font.fontDescriptor.symbolicTraits & UIFontDescriptorTraitMonoSpace) {
        fontInfo.monoSpace = true;
    }
    uint32_t mask = font.fontDescriptor.symbolicTraits & UIFontDescriptorClassMask;
    if (UIFontDescriptorClassSymbolic == mask) {
        fontInfo.symbolic = true;
    }
    return true;
}

void SystemFontManager::GetSystemFontNameFamilyMap()
{
    if (!fontNameFamilyMap_) {
        fontNameFamilyMap_ = std::make_unique<FontNameFamilyMap>();
    }
    if (!fontNameFamilyMap_->empty()) {
        return;
    }
    NSArray* familyNames = [UIFont familyNames];
    for (id familyName in familyNames) {
        std::string family = std::string([familyName UTF8String]);
        NSArray* fontNames = [UIFont fontNamesForFamilyName:familyName];
        for (id fontName in fontNames) {
            std::string name = std::string([fontName UTF8String]);
            fontNameFamilyMap_->emplace(name, family);
        }
    }
}
} // namespace Keels::Ace::Platform

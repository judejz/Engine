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

#include "drawing_typeface.h"
#include "drawing_font_mgr.h"
#include <mutex>
#include <unordered_map>
#include <securec.h>

#include "text/font_mgr.h"
#include "text/typeface.h"
#include "utils/object_mgr.h"

using namespace OHOS;
using namespace Rosen;
using namespace Drawing;

static std::mutex g_fontMgrLockMutex;
static std::mutex g_fontStyleSetLockMutex;
static std::unordered_map<void*, std::shared_ptr<FontMgr>> g_fontMgrMap;
static std::unordered_map<void*, std::shared_ptr<FontStyleSet>> g_fontStyleSetMap;

static FontMgr* CastToFontMgr(CJMP_Drawing_FontMgr* drawingFontMgr)
{
    FontMgr* fontMgr = reinterpret_cast<FontMgr*>(drawingFontMgr);
    auto it = g_fontMgrMap.find(fontMgr);
    if (it != g_fontMgrMap.end()) {
        return it->second.get();
    }
    return fontMgr;
}

CJMP_Drawing_FontMgr* CJMP_Drawing_FontMgrCreate()
{
    std::shared_ptr<FontMgr> fontMgr = FontMgr::CreateDefaultFontMgr();
    std::lock_guard<std::mutex> lock(g_fontMgrLockMutex);
    g_fontMgrMap.insert({ fontMgr.get(), fontMgr });
    return (CJMP_Drawing_FontMgr*)fontMgr.get();
}

void CJMP_Drawing_FontMgrDestroy(CJMP_Drawing_FontMgr* drawingFontMgr)
{
    std::lock_guard<std::mutex> lock(g_fontMgrLockMutex);
    auto it = g_fontMgrMap.find(drawingFontMgr);
    if (it == g_fontMgrMap.end()) {
        return;
    }
    g_fontMgrMap.erase(it);
}

int CJMP_Drawing_FontMgrGetFamilyCount(CJMP_Drawing_FontMgr* drawingFontMgr)
{
    FontMgr* fontMgr = CastToFontMgr(drawingFontMgr);
    if (fontMgr == nullptr) {
        return 0;
    }
    return fontMgr->CountFamilies();
}

static bool CopyStrData(char** destination, const std::string& source)
{
    if (source.empty()) {
        return false;
    }
    size_t destinationSize = source.size() + 1;
    *destination = new char[destinationSize];
    if (*destination == nullptr) {
        return false;
    }
    auto retCopy = strcpy_s(*destination, destinationSize, source.c_str());
    if (retCopy != 0) {
        delete[] * destination;
        return false;
    }
    return true;
}

char* CJMP_Drawing_FontMgrGetFamilyName(CJMP_Drawing_FontMgr* drawingFontMgr, int index)
{
    FontMgr* fontMgr = CastToFontMgr(drawingFontMgr);
    if (fontMgr == nullptr) {
        return nullptr;
    }
    std::string strFamilyName = "";
    fontMgr->GetFamilyName(index, strFamilyName);
    char* familyName = nullptr;
    auto ret = CopyStrData(&familyName, strFamilyName);
    if (!ret) {
        return nullptr;
    }
    return familyName;
}

void CJMP_Drawing_FontMgrDestroyFamilyName(char* familyName)
{
    if (familyName == nullptr) {
        return;
    }
    delete[] familyName;
}

CJMP_Drawing_FontStyleSet* CJMP_Drawing_FontMgrCreateFontStyleSet(CJMP_Drawing_FontMgr* drawingFontMgr, int index)
{
    FontMgr* fontMgr = CastToFontMgr(drawingFontMgr);
    if (fontMgr == nullptr) {
        return nullptr;
    }
    FontStyleSet* fontStyleSet = fontMgr->CreateStyleSet(index);
    std::shared_ptr<FontStyleSet> sharedFontStyleSet(fontStyleSet);
    std::lock_guard<std::mutex> lock(g_fontStyleSetLockMutex);
    g_fontStyleSetMap.insert({ sharedFontStyleSet.get(), sharedFontStyleSet });
    return (CJMP_Drawing_FontStyleSet*)sharedFontStyleSet.get();
}

void CJMP_Drawing_FontMgrDestroyFontStyleSet(CJMP_Drawing_FontStyleSet* drawingFontStyleSet)
{
    std::lock_guard<std::mutex> lock(g_fontStyleSetLockMutex);
    auto it = g_fontStyleSetMap.find(drawingFontStyleSet);
    if (it == g_fontStyleSetMap.end()) {
        return;
    }
    g_fontStyleSetMap.erase(it);
}

CJMP_Drawing_FontStyleSet* CJMP_Drawing_FontMgrMatchFamily(CJMP_Drawing_FontMgr* drawingFontMgr, const char* familyName)
{
    FontMgr* fontMgr = CastToFontMgr(drawingFontMgr);
    if (fontMgr == nullptr) {
        return nullptr;
    }
    FontStyleSet* fontStyleSet = fontMgr->MatchFamily(familyName);
    if (fontStyleSet == nullptr) {
        return nullptr;
    }
    std::shared_ptr<FontStyleSet> sharedFontStyleSet(fontStyleSet);
    std::lock_guard<std::mutex> lock(g_fontStyleSetLockMutex);
    g_fontStyleSetMap.insert({ sharedFontStyleSet.get(), sharedFontStyleSet });
    return (CJMP_Drawing_FontStyleSet*)sharedFontStyleSet.get();
}

CJMP_Drawing_Typeface* CJMP_Drawing_FontMgrMatchFamilyStyle(
    CJMP_Drawing_FontMgr* drawingFontMgr, const char* familyName, CJMP_Drawing_FontStyleStruct fontStyle)
{
    FontMgr* fontMgr = CastToFontMgr(drawingFontMgr);
    if (fontMgr == nullptr) {
        return nullptr;
    }
    Typeface* typeface = fontMgr->MatchFamilyStyle(
        familyName, FontStyle(fontStyle.weight, fontStyle.width, static_cast<FontStyle::Slant>(fontStyle.slant)));
    if (typeface == nullptr) {
        return nullptr;
    }
    std::shared_ptr<Typeface> sharedTypeface(typeface);
    CJMP_Drawing_Typeface* drawingTypeface = reinterpret_cast<CJMP_Drawing_Typeface*>(sharedTypeface.get());
    TypefaceMgr::GetInstance().Insert(drawingTypeface, sharedTypeface);
    return drawingTypeface;
}

CJMP_Drawing_Typeface* CJMP_Drawing_FontMgrMatchFamilyStyleCharacter(CJMP_Drawing_FontMgr* drawingFontMgr,
    const char* familyName, CJMP_Drawing_FontStyleStruct fontStyle, const char* bcp47[], int bcp47Count,
    int32_t character)
{
    FontMgr* fontMgr = CastToFontMgr(drawingFontMgr);
    if (fontMgr == nullptr) {
        return nullptr;
    }
    Typeface* typeface = fontMgr->MatchFamilyStyleCharacter(familyName,
        FontStyle(fontStyle.weight, fontStyle.width, static_cast<FontStyle::Slant>(fontStyle.slant)), bcp47, bcp47Count,
        character);
    if (typeface == nullptr) {
        return nullptr;
    }
    std::shared_ptr<Typeface> sharedTypeface(typeface);
    CJMP_Drawing_Typeface* drawingTypeface = reinterpret_cast<CJMP_Drawing_Typeface*>(sharedTypeface.get());
    TypefaceMgr::GetInstance().Insert(drawingTypeface, sharedTypeface);
    return drawingTypeface;
}

CJMP_Drawing_Typeface* CJMP_Drawing_FontStyleSetCreateTypeface(CJMP_Drawing_FontStyleSet* fontStyleSet, int index)
{
    FontStyleSet* converFontStyleSet = reinterpret_cast<FontStyleSet*>(fontStyleSet);
    if (converFontStyleSet == nullptr) {
        return nullptr;
    }
    auto drawingTypeface = converFontStyleSet->CreateTypeface(index);
    if (!drawingTypeface) {
        return nullptr;
    }
    std::shared_ptr<Typeface> typeface(drawingTypeface);
    TypefaceMgr::GetInstance().Insert(drawingTypeface, typeface);
    return reinterpret_cast<CJMP_Drawing_Typeface*>(drawingTypeface);
}

CJMP_Drawing_FontStyleStruct CJMP_Drawing_FontStyleSetGetStyle(
    CJMP_Drawing_FontStyleSet* fontStyleSet, int32_t index, char** styleName)
{
    CJMP_Drawing_FontStyleStruct fontStyleStruct;
    fontStyleStruct.weight = CJMP_FONT_WEIGHT_400;
    fontStyleStruct.width = CJMP_FONT_WIDTH_NORMAL;
    fontStyleStruct.slant = CJMP_FONT_STYLE_NORMAL;
    if (styleName == nullptr) {
        return fontStyleStruct;
    }
    FontStyleSet* converFontStyleSet = reinterpret_cast<FontStyleSet*>(fontStyleSet);
    if (converFontStyleSet == nullptr) {
        *styleName = nullptr;
        return fontStyleStruct;
    }
    FontStyle tempFontStyle;
    std::string tempStringPtr;
    converFontStyleSet->GetStyle(index, &tempFontStyle, &tempStringPtr);
    size_t len = tempStringPtr.length() + 1;
    char* allocatedMemoryForStyleName = (char*)(malloc(len * sizeof(char)));
    if (allocatedMemoryForStyleName != nullptr) {
        auto retCopy = strcpy_s(allocatedMemoryForStyleName, len, tempStringPtr.c_str());
        if (retCopy != 0) {
            free(allocatedMemoryForStyleName);
            allocatedMemoryForStyleName = nullptr;
            *styleName = nullptr;
            return fontStyleStruct;
        }
    } else {
        *styleName = nullptr;
        return fontStyleStruct;
    }
    *styleName = allocatedMemoryForStyleName;
    fontStyleStruct.weight = static_cast<CJMP_Drawing_FontWeight>(tempFontStyle.GetWeight());
    fontStyleStruct.width = static_cast<CJMP_Drawing_FontWidth>(tempFontStyle.GetWidth());
    fontStyleStruct.slant = static_cast<CJMP_Drawing_FontStyle>(tempFontStyle.GetSlant());
    return fontStyleStruct;
}

void CJMP_Drawing_FontStyleSetFreeStyleName(char** styleName)
{
    if (styleName == nullptr) {
        return;
    }
    if (*styleName != nullptr) {
        free(*styleName);
        *styleName = nullptr;
    }
    return;
}

CJMP_Drawing_Typeface* CJMP_Drawing_FontStyleSetMatchStyle(
    CJMP_Drawing_FontStyleSet* fontStyleSet, CJMP_Drawing_FontStyleStruct fontStyleStruct)
{
    FontStyleSet* converFontStyleSet = reinterpret_cast<FontStyleSet*>(fontStyleSet);
    if (converFontStyleSet == nullptr) {
        return nullptr;
    }
    auto drawingTypeface = converFontStyleSet->MatchStyle(
        FontStyle(fontStyleStruct.weight, fontStyleStruct.width, static_cast<FontStyle::Slant>(fontStyleStruct.slant)));
    if (!drawingTypeface) {
        return nullptr;
    }
    std::shared_ptr<Typeface> typeface(drawingTypeface);
    TypefaceMgr::GetInstance().Insert(drawingTypeface, typeface);
    return reinterpret_cast<CJMP_Drawing_Typeface*>(drawingTypeface);
}

int CJMP_Drawing_FontStyleSetCount(CJMP_Drawing_FontStyleSet* fontStyleSet)
{
    FontStyleSet* converFontStyleSet = reinterpret_cast<FontStyleSet*>(fontStyleSet);
    if (converFontStyleSet == nullptr) {
        return 0;
    }
    return converFontStyleSet->Count();
}
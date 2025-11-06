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

#include "drawing_font_collection.h"
#ifndef USE_GRAPHIC_TEXT_GINE
#include "rosen_text/ui/font_collection.h"
#else
#include "rosen_text/font_collection.h"

#ifndef USE_TEXGINE
#ifdef USE_SKIA_TXT
#include "adapter/skia_txt/font_collection.h"
#else
#include "adapter/txt/font_collection.h"
#endif
#else
#include "texgine/font_collection.h"
#endif

#endif
#include "utils/object_mgr.h"

using namespace Keels::Rosen::Drawing;

static std::shared_ptr<ObjectMgr> objectMgr = ObjectMgr::GetInstance();

template<typename T1, typename T2>
inline T1* ConvertToFontCollection(T2* ptr)
{
    return reinterpret_cast<T1*>(ptr);
}

Keels_Drawing_FontCollection* Keels_Drawing_CreateFontCollection(void)
{
#ifndef USE_GRAPHIC_TEXT_GINE
    Keels_Drawing_FontCollection* fc = (Keels_Drawing_FontCollection*)new rosen::FontCollection;
#else
#ifndef USE_TEXGINE
    Keels_Drawing_FontCollection* fc = (Keels_Drawing_FontCollection*)new Keels::Rosen::AdapterTxt::FontCollection;
#else
    Keels_Drawing_FontCollection* fc = (Keels_Drawing_FontCollection*)new Keels::Rosen::AdapterTextEngine::FontCollection;
#endif
#endif
    objectMgr->AddObject(fc);
    return fc;
}

Keels_Drawing_FontCollection* Keels_Drawing_CreateSharedFontCollection(void)
{
#ifndef USE_GRAPHIC_TEXT_GINE
    auto fc = std::make_shared<rosen::FontCollection>();
#else
#ifndef USE_TEXGINE
    auto fc = std::make_shared<Keels::Rosen::AdapterTxt::FontCollection>();
#else
    auto fc = std::make_shared<Keels::Rosen::AdapterTextEngine::FontCollection>();
#endif
#endif
    Keels_Drawing_FontCollection* pointer = reinterpret_cast<Keels_Drawing_FontCollection*>(fc.get());
    FontCollectionMgr::GetInstance().Insert(pointer, fc);
    return pointer;
}

void Keels_Drawing_DestroyFontCollection(Keels_Drawing_FontCollection* fontCollection)
{
    if (!fontCollection) {
        return;
    }

    if (FontCollectionMgr::GetInstance().Remove(fontCollection)) {
        return;
    }
    if (!objectMgr->RemoveObject(fontCollection)) {
        return;
    }

#ifndef USE_GRAPHIC_TEXT_GINE
    delete ConvertToFontCollection<rosen::FontCollection>(fontCollection);
#else
#ifndef USE_TEXGINE
    delete ConvertToFontCollection<Keels::Rosen::AdapterTxt::FontCollection>(fontCollection);
#else
    delete ConvertToFontCollection<Keels::Rosen::AdapterTextEngine::FontCollection>(fontCollection);
#endif
#endif
}

void Keels_Drawing_DisableFontCollectionFallback(Keels_Drawing_FontCollection* fontCollection)
{
    if (!fontCollection) {
        return;
    }
    ConvertToFontCollection<Keels::Rosen::AdapterTxt::FontCollection>(fontCollection)->DisableFallback();
}

void Keels_Drawing_DisableFontCollectionSystemFont(Keels_Drawing_FontCollection* fontCollection)
{
#ifndef USE_GRAPHIC_TEXT_GINE
    ConvertToFontCollection<rosen::FontCollection>(fontCollection)->DisableSystemFont();
#else
#ifndef USE_TEXGINE
    ConvertToFontCollection<Keels::Rosen::AdapterTxt::FontCollection>(fontCollection)->DisableSystemFont();
#else
    ConvertToFontCollection<Keels::Rosen::AdapterTextEngine::FontCollection>(fontCollection)->DisableSystemFont();
#endif
#endif
}

void Keels_Drawing_ClearFontCaches(Keels_Drawing_FontCollection* fontCollection)
{
    if (!fontCollection) {
        return;
    }

    if (FontCollectionMgr::GetInstance().Find(fontCollection)) {
        ConvertToFontCollection<Keels::Rosen::AdapterTxt::FontCollection>(fontCollection)->ClearCaches();
        return;
    }

    if (objectMgr->HasObject(fontCollection)) {
        ConvertToFontCollection<Keels::Rosen::AdapterTxt::FontCollection>(fontCollection)->ClearCaches();
        return;
    }
    return;
}

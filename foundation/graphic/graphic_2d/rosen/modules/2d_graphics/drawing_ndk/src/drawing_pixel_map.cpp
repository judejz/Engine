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

#include "drawing_pixel_map.h"
#include "native_pixel_map_manager.h"

Keels_Drawing_PixelMap* Keels_Drawing_PixelMapGetFromNativePixelMap(Keels_NativePixelMap_* nativePixelMap)
{
    NativePixelMapManager::GetInstance().Register(nativePixelMap, NativePixelMapType::OBJECT_FROM_JS);
    return reinterpret_cast<Keels_Drawing_PixelMap*>(nativePixelMap);
}

Keels_Drawing_PixelMap* Keels_Drawing_PixelMapGetFromOhPixelMapNative(Keels_PixelmapNative* ohPixelMapNative)
{
    NativePixelMapManager::GetInstance().Register(ohPixelMapNative, NativePixelMapType::OBJECT_FROM_C);
    return reinterpret_cast<Keels_Drawing_PixelMap*>(ohPixelMapNative);
}

void Keels_Drawing_PixelMapDissolve(Keels_Drawing_PixelMap* pixelMap)
{
    NativePixelMapManager::GetInstance().Unregister(pixelMap);
}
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

#include "dynamic_loader.h"

#include <cstring>
#include <dlfcn.h>

#define RTLIB_NAME "libcangjie-runtime.so"
#define CJ_APP_LIBRARY "libohos_app_cangjie_entry.so"

static void* g_preload[2] = { nullptr, nullptr };

extern "C" {
void* DynamicLoadLibrary(const char* dlPath, unsigned int mode)
{
    if (std::strcmp(dlPath, RTLIB_NAME) == 0 && g_preload[0] != nullptr) {
        return g_preload[0];
    }
    if (std::strcmp(dlPath, CJ_APP_LIBRARY) == 0 && g_preload[1] != nullptr) {
        return g_preload[1];
    }
    return dlopen(dlPath, mode);
}

void* DynamicFindSymbol(void* so, const char* symbol)
{
    return dlsym(so, symbol);
}

void DynamicFreeLibrary(void* so)
{
    (void)dlclose(so);
}

const char* DynamicGetError()
{
    return dlerror();
}
}

void PreloadLibrary()
{
    g_preload[0] = dlopen(RTLIB_NAME, RTLD_LAZY);
    g_preload[1] = dlopen(CJ_APP_LIBRARY, RTLD_LAZY);
}

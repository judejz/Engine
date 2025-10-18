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

#include "rsscreenhdrcapability_fuzzer.h"

#include <cstddef>
#include <cstdint>
#include <securec.h>

#include "screen_manager/rs_screen_hdr_capability.h"

namespace Keels {
namespace Rosen {
namespace {
const uint8_t* g_data = nullptr;
size_t g_size = 0;
size_t g_pos;
} // namespace

/*
 * describe: get data from outside untrusted data(g_data) which size is according to sizeof(T)
 * tips: only support basic type
 */
template<class T>
T GetData()
{
    T object {};
    size_t objectSize = sizeof(object);
    if (g_data == nullptr || objectSize > g_size - g_pos) {
        return object;
    }
    errno_t ret = memcpy_s(&object, objectSize, g_data + g_pos, objectSize);
    if (ret != EOK) {
        return {};
    }
    g_pos += objectSize;
    return object;
}

bool DoMarshalling(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    // test
    RSScreenHDRCapability capability;
    Parcel parcel;
    capability.Marshalling(parcel);
    return true;
}

bool DoUnmarshalling(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    // test
    RSScreenHDRCapability capability;
    Parcel parcel;
    capability.Unmarshalling(parcel);
    return true;
}

bool DoGetMaxLum(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    // test
    RSScreenHDRCapability capability;
    capability.GetMaxLum();
    return true;
}

bool DoGetMinLum(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    // test
    RSScreenHDRCapability capability;
    capability.GetMinLum();
    return true;
}

bool DoGetMaxAverageLum(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    // test
    RSScreenHDRCapability capability;
    capability.GetMaxAverageLum();
    return true;
}

bool DoGetHdrFormats(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    // test
    RSScreenHDRCapability capability;
    capability.GetHdrFormats();
    return true;
}

bool DoSetMaxLum(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    // test
    RSScreenHDRCapability capability;
    float maxLum = GetData<float>();
    capability.SetMaxLum(maxLum);
    return true;
}

bool DoSetMinLum(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    // test
    RSScreenHDRCapability capability;
    float minLum = GetData<float>();
    capability.SetMinLum(minLum);
    return true;
}

bool DoSetMaxAverageLum(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    // test
    RSScreenHDRCapability capability;
    float maxAverageLum = GetData<float>();
    capability.SetMaxAverageLum(maxAverageLum);
    return true;
}

bool DoSetHdrFormats(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    // test
    RSScreenHDRCapability capability;
    std::vector<ScreenHDRFormat> hdrFormats = { GetData<ScreenHDRFormat>() };
    capability.SetHdrFormats(hdrFormats);
    return true;
}

bool DoWriteVector(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    // test
    RSScreenHDRCapability capability;
    std::vector<ScreenHDRFormat> hdrFormats = { GetData<ScreenHDRFormat>() };
    Parcel parcel;
    capability.WriteVector(hdrFormats, parcel);
    return true;
}

bool DoReadVector(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    // test
    std::vector<ScreenHDRFormat> unmarFormats = { GetData<ScreenHDRFormat>() };
    Parcel parcel;
    RSScreenHDRCapability::ReadVector(unmarFormats, parcel);
    return true;
}
} // namespace Rosen
} // namespace Keels

/* Fuzzer entry point */
extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    /* Run your code on data */
    Keels::Rosen::DoMarshalling(data, size);
    Keels::Rosen::DoUnmarshalling(data, size);
    Keels::Rosen::DoGetMaxLum(data, size);
    Keels::Rosen::DoGetMinLum(data, size);
    Keels::Rosen::DoGetMaxAverageLum(data, size);
    Keels::Rosen::DoGetHdrFormats(data, size);
    Keels::Rosen::DoSetMaxLum(data, size);
    Keels::Rosen::DoSetMinLum(data, size);
    Keels::Rosen::DoSetMaxAverageLum(data, size);
    Keels::Rosen::DoSetHdrFormats(data, size);
    Keels::Rosen::DoWriteVector(data, size);
    Keels::Rosen::DoReadVector(data, size);
    return 0;
}

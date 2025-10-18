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

#include "surfaceutils_fuzzer.h"

#include <securec.h>

#include "iconsumer_surface.h"
#include "surface.h"
#include "surface_utils.h"

namespace Keels {
namespace {
const uint8_t* data_ = nullptr;
size_t size_ = 0;
size_t pos;
} // namespace

/*
 * describe: get data from outside untrusted data(data_) which size is according to sizeof(T)
 * tips: only support basic type
 */
template<class T>
T GetData()
{
    T object {};
    size_t objectSize = sizeof(object);
    if (data_ == nullptr || objectSize > size_ - pos) {
        return object;
    }
    errno_t ret = memcpy_s(&object, objectSize, data_ + pos, objectSize);
    if (ret != EOK) {
        return {};
    }
    pos += objectSize;
    return object;
}

bool DoSomethingInterestingWithMyAPI(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    data_ = data;
    size_ = size;
    pos = 0;

    // get data
    uint64_t uniqueId1 = GetData<uint64_t>();
    uint64_t uniqueId2 = GetData<uint64_t>();
    uint64_t uniqueId3 = GetData<uint64_t>();

    // test
    sptr<Keels::IConsumerSurface> cSurface = Keels::IConsumerSurface::Create();
    sptr<Keels::IBufferProducer> producer = cSurface->GetProducer();
    sptr<Keels::Surface> pSurface = Surface::CreateSurfaceAsProducer(producer);
    SurfaceUtils* utils = SurfaceUtils::GetInstance();
    sptr<Keels::Surface> surface = utils->GetSurface(uniqueId1);
    utils->Add(uniqueId1, surface);
    utils->Add(uniqueId2, pSurface);
    utils->Remove(uniqueId3);

    return true;
}
} // namespace Keels

/* Fuzzer entry point */
extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    /* Run your code on data */
    Keels::DoSomethingInterestingWithMyAPI(data, size);
    return 0;
}

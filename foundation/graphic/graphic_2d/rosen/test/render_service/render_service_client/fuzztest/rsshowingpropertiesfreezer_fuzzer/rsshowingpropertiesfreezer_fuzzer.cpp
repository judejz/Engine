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

#include "rsshowingpropertiesfreezer_fuzzer.h"

#include <cstddef>
#include <cstdint>
#include <securec.h>

#include "modifier/rs_showing_properties_freezer.h"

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

bool DoGetBounds(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    // test
    NodeId id = GetData<NodeId>();
    RSShowingPropertiesFreezer showingPropertiesFreezer(id);
    showingPropertiesFreezer.GetBounds();

    return true;
}

bool DoGetFrame(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    // test
    NodeId id = GetData<NodeId>();
    RSShowingPropertiesFreezer showingPropertiesFreezer(id);
    showingPropertiesFreezer.GetFrame();

    return true;
}

bool DoGetPositionZ(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    // test
    NodeId id = GetData<NodeId>();
    RSShowingPropertiesFreezer showingPropertiesFreezer(id);
    showingPropertiesFreezer.GetPositionZ();

    return true;
}

bool DoGetPivot(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    // test
    NodeId id = GetData<NodeId>();
    RSShowingPropertiesFreezer showingPropertiesFreezer(id);
    showingPropertiesFreezer.GetPivot();

    return true;
}

bool DoGetPivotZ(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    // test
    NodeId id = GetData<NodeId>();
    RSShowingPropertiesFreezer showingPropertiesFreezer(id);
    showingPropertiesFreezer.GetPivotZ();

    return true;
}

bool DoGetQuaternion(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    // test
    NodeId id = GetData<NodeId>();
    RSShowingPropertiesFreezer showingPropertiesFreezer(id);
    showingPropertiesFreezer.GetQuaternion();

    return true;
}

bool DoGetRotation(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    // test
    NodeId id = GetData<NodeId>();
    RSShowingPropertiesFreezer showingPropertiesFreezer(id);
    showingPropertiesFreezer.GetRotation();

    return true;
}

bool DoGetRotationX(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    // test
    NodeId id = GetData<NodeId>();
    RSShowingPropertiesFreezer showingPropertiesFreezer(id);
    showingPropertiesFreezer.GetRotationX();

    return true;
}

bool DoGetRotationY(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    // test
    NodeId id = GetData<NodeId>();
    RSShowingPropertiesFreezer showingPropertiesFreezer(id);
    showingPropertiesFreezer.GetRotationY();

    return true;
}

bool DoGetCameraDistance(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    // test
    NodeId id = GetData<NodeId>();
    RSShowingPropertiesFreezer showingPropertiesFreezer(id);
    showingPropertiesFreezer.GetCameraDistance();

    return true;
}

bool DoGetTranslate(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    // test
    NodeId id = GetData<NodeId>();
    RSShowingPropertiesFreezer showingPropertiesFreezer(id);
    showingPropertiesFreezer.GetTranslate();

    return true;
}

bool DoGetTranslateZ(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    // test
    NodeId id = GetData<NodeId>();
    RSShowingPropertiesFreezer showingPropertiesFreezer(id);
    showingPropertiesFreezer.GetTranslateZ();

    return true;
}

bool DoGetScale(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    // test
    NodeId id = GetData<NodeId>();
    RSShowingPropertiesFreezer showingPropertiesFreezer(id);
    showingPropertiesFreezer.GetScale();

    return true;
}

bool DoGetSkew(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    // test
    NodeId id = GetData<NodeId>();
    RSShowingPropertiesFreezer showingPropertiesFreezer(id);
    showingPropertiesFreezer.GetSkew();

    return true;
}

bool DoGetPersp(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    // test
    NodeId id = GetData<NodeId>();
    RSShowingPropertiesFreezer showingPropertiesFreezer(id);
    showingPropertiesFreezer.GetPersp();

    return true;
}

bool DoGetAlpha(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    // test
    NodeId id = GetData<NodeId>();
    RSShowingPropertiesFreezer showingPropertiesFreezer(id);
    showingPropertiesFreezer.GetAlpha();

    return true;
}

bool DoGetCornerRadius(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    // test
    NodeId id = GetData<NodeId>();
    RSShowingPropertiesFreezer showingPropertiesFreezer(id);
    showingPropertiesFreezer.GetCornerRadius();

    return true;
}

bool DoGetForegroundColor(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    // test
    NodeId id = GetData<NodeId>();
    RSShowingPropertiesFreezer showingPropertiesFreezer(id);
    showingPropertiesFreezer.GetForegroundColor();

    return true;
}

bool DoGetBackgroundColor(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    // test
    NodeId id = GetData<NodeId>();
    RSShowingPropertiesFreezer showingPropertiesFreezer(id);
    showingPropertiesFreezer.GetBackgroundColor();

    return true;
}

bool DoGetSurfaceBgColor(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    // test
    NodeId id = GetData<NodeId>();
    RSShowingPropertiesFreezer showingPropertiesFreezer(id);
    showingPropertiesFreezer.GetSurfaceBgColor();

    return true;
}

bool DoGetBgImageWidth(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    // test
    NodeId id = GetData<NodeId>();
    RSShowingPropertiesFreezer showingPropertiesFreezer(id);
    showingPropertiesFreezer.GetBgImageWidth();

    return true;
}

bool DoGetBgImageHeight(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    // test
    NodeId id = GetData<NodeId>();
    RSShowingPropertiesFreezer showingPropertiesFreezer(id);
    showingPropertiesFreezer.GetBgImageHeight();

    return true;
}

bool DoGetBgImagePositionX(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    // test
    NodeId id = GetData<NodeId>();
    RSShowingPropertiesFreezer showingPropertiesFreezer(id);
    showingPropertiesFreezer.GetBgImagePositionX();

    return true;
}

bool DoGetBgImagePositionY(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    // test
    NodeId id = GetData<NodeId>();
    RSShowingPropertiesFreezer showingPropertiesFreezer(id);
    showingPropertiesFreezer.GetBgImagePositionY();

    return true;
}

bool DoGetBorderColor(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    // test
    NodeId id = GetData<NodeId>();
    RSShowingPropertiesFreezer showingPropertiesFreezer(id);
    showingPropertiesFreezer.GetBorderColor();

    return true;
}

bool DoGetBorderWidth(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    // test
    NodeId id = GetData<NodeId>();
    RSShowingPropertiesFreezer showingPropertiesFreezer(id);
    showingPropertiesFreezer.GetBorderWidth();

    return true;
}

bool DoGetBackgroundFilter(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    // test
    NodeId id = GetData<NodeId>();
    RSShowingPropertiesFreezer showingPropertiesFreezer(id);
    showingPropertiesFreezer.GetBackgroundFilter();

    return true;
}

bool DoGetFilter(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    // test
    NodeId id = GetData<NodeId>();
    RSShowingPropertiesFreezer showingPropertiesFreezer(id);
    showingPropertiesFreezer.GetFilter();

    return true;
}

bool DoGetShadowColor(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    // test
    NodeId id = GetData<NodeId>();
    RSShowingPropertiesFreezer showingPropertiesFreezer(id);
    showingPropertiesFreezer.GetShadowColor();

    return true;
}

bool DoGetShadowOffsetX(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    // test
    NodeId id = GetData<NodeId>();
    RSShowingPropertiesFreezer showingPropertiesFreezer(id);
    showingPropertiesFreezer.GetShadowOffsetX();

    return true;
}

bool DoGetShadowOffsetY(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    // test
    NodeId id = GetData<NodeId>();
    RSShowingPropertiesFreezer showingPropertiesFreezer(id);
    showingPropertiesFreezer.GetShadowOffsetY();

    return true;
}

bool DoGetShadowAlpha(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    // test
    NodeId id = GetData<NodeId>();
    RSShowingPropertiesFreezer showingPropertiesFreezer(id);
    showingPropertiesFreezer.GetShadowAlpha();

    return true;
}

bool DoGetShadowElevation(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    // test
    NodeId id = GetData<NodeId>();
    RSShowingPropertiesFreezer showingPropertiesFreezer(id);
    showingPropertiesFreezer.GetShadowElevation();

    return true;
}

bool DoGetShadowRadius(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    // test
    NodeId id = GetData<NodeId>();
    RSShowingPropertiesFreezer showingPropertiesFreezer(id);
    showingPropertiesFreezer.GetShadowRadius();

    return true;
}

bool DoGetSpherizeDegree(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    // test
    NodeId id = GetData<NodeId>();
    RSShowingPropertiesFreezer showingPropertiesFreezer(id);
    showingPropertiesFreezer.GetSpherizeDegree();

    return true;
}

bool DoGetLightUpEffectDegree(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    // test
    NodeId id = GetData<NodeId>();
    RSShowingPropertiesFreezer showingPropertiesFreezer(id);
    showingPropertiesFreezer.GetLightUpEffectDegree();

    return true;
}

bool DoGetDynamicDimDegree(const uint8_t* data, size_t size)
{
    if (data == nullptr) {
        return false;
    }

    // initialize
    g_data = data;
    g_size = size;
    g_pos = 0;

    // test
    NodeId id = GetData<NodeId>();
    RSShowingPropertiesFreezer showingPropertiesFreezer(id);
    showingPropertiesFreezer.GetDynamicDimDegree();

    return true;
}
} // namespace Rosen
} // namespace Keels

/* Fuzzer entry point */
extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    /* Run your code on data */
    Keels::Rosen::DoGetBounds(data, size);
    Keels::Rosen::DoGetFrame(data, size);
    Keels::Rosen::DoGetPositionZ(data, size);
    Keels::Rosen::DoGetPivot(data, size);
    Keels::Rosen::DoGetPivotZ(data, size);
    Keels::Rosen::DoGetQuaternion(data, size);
    Keels::Rosen::DoGetRotation(data, size);
    Keels::Rosen::DoGetRotationX(data, size);
    Keels::Rosen::DoGetRotationY(data, size);
    Keels::Rosen::DoGetCameraDistance(data, size);
    Keels::Rosen::DoGetTranslate(data, size);
    Keels::Rosen::DoGetTranslateZ(data, size);
    Keels::Rosen::DoGetScale(data, size);
    Keels::Rosen::DoGetSkew(data, size);
    Keels::Rosen::DoGetPersp(data, size);
    Keels::Rosen::DoGetAlpha(data, size);
    Keels::Rosen::DoGetCornerRadius(data, size);
    Keels::Rosen::DoGetForegroundColor(data, size);
    Keels::Rosen::DoGetBackgroundColor(data, size);
    Keels::Rosen::DoGetSurfaceBgColor(data, size);
    Keels::Rosen::DoGetBgImageWidth(data, size);
    Keels::Rosen::DoGetBgImageHeight(data, size);
    Keels::Rosen::DoGetBgImagePositionX(data, size);
    Keels::Rosen::DoGetBgImagePositionY(data, size);
    Keels::Rosen::DoGetBorderColor(data, size);
    Keels::Rosen::DoGetBorderWidth(data, size);
    Keels::Rosen::DoGetBackgroundFilter(data, size);
    Keels::Rosen::DoGetFilter(data, size);
    Keels::Rosen::DoGetShadowColor(data, size);
    Keels::Rosen::DoGetShadowOffsetX(data, size);
    Keels::Rosen::DoGetShadowOffsetY(data, size);
    Keels::Rosen::DoGetShadowAlpha(data, size);
    Keels::Rosen::DoGetShadowElevation(data, size);
    Keels::Rosen::DoGetShadowRadius(data, size);
    Keels::Rosen::DoGetSpherizeDegree(data, size);
    Keels::Rosen::DoGetLightUpEffectDegree(data, size);
    Keels::Rosen::DoGetDynamicDimDegree(data, size);
    return 0;
}

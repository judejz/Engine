/*
 * Copyright (c) 2023 Huawei Device Co., Ltd.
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

#include "display_info.h"
#include "display_info_jni.h"

#include <atomic>
#include <new>
#include <parcel.h>
#include "ability_delegator/ability_delegator_context_utils.h"
#include "base/log/log.h"
#include "base/utils/utils.h"
#include "virtual_rs_window.h"

using namespace Keels::Ace;
using namespace Keels::Ace::Platform;

namespace Keels::Rosen {

DisplayInfo::DisplayInfo()
{
    int displayId = DisplayInfoJni::getDisplayId();
    int orentation = DisplayInfoJni::getOrentation();
    int32_t width = DisplayInfoJni::getDisplayWidth();
    int32_t height = DisplayInfoJni::getDisplayHeight();
    float refreshRate = DisplayInfoJni::getRefreshRate();
    float densityPixels = DisplayInfoJni::getDensityPixels();
    float scaledDensity = DisplayInfoJni::getScaledDensity();
    int dpi = DisplayInfoJni::getDensityDpi();

    LOGI("DisplayInfo:: displayId=%d orentation=%d with=%d height=%d refreshRate=%.3f", displayId, orentation, width,
        height, refreshRate);

    SetDisplayId(displayId);
    SetWidth(width);
    SetHeight(height);
    SetRefreshRate(refreshRate);
    SetDensityPixels(densityPixels);
    SetScaledDensity(scaledDensity);
    SetDensityDpi(dpi);

    DisplayOrientation arkOrientation = DisplayOrientation::PORTRAIT;
    switch (orentation) {
        case ROTATION_0: {
            arkOrientation = DisplayOrientation::PORTRAIT;
            break;
        }
        case ROTATION_90: {
            arkOrientation = DisplayOrientation::LANDSCAPE;
            break;
        }
        case ROTATION_180: {
            arkOrientation = DisplayOrientation::PORTRAIT_INVERTED;
            break;
        }
        case ROTATION_270: {
            arkOrientation = DisplayOrientation::LANDSCAPE_INVERTED;
            break;
        }
        default:
            break;
    }
    SetDisplayOrientation(arkOrientation);
}

DisplayInfo::~DisplayInfo() {}

DisplayId DisplayInfo::GetDisplayId() const
{
    return id_;
}
int32_t DisplayInfo::GetWidth() const
{
    return width_;
}
int32_t DisplayInfo::GetHeight() const
{
    return height_;
}
Orientation DisplayInfo::GetOrientation() const
{
    return orientation_;
}
DisplayOrientation DisplayInfo::GetDisplayOrientation() const
{
    return displayOrientation_;
}

float DisplayInfo::GetDensityPixels() const
{
    return displayDensity_;
}

int DisplayInfo::GetDensityDpi() const
{
    return densityDpi_;
}

float DisplayInfo::GetScaledDensity() const
{
    return scaledDensity_;
}

float DisplayInfo::GetRefreshRate() const
{
    return refreshRate_;
}

void DisplayInfo::SetDisplayId(DisplayId displayId)
{
    id_ = displayId;
}
void DisplayInfo::SetWidth(int32_t width)
{
    width_ = width;
}
void DisplayInfo::SetHeight(int32_t height)
{
    height_ = height;
}
void DisplayInfo::SetOrientation(Orientation orientation)
{
    orientation_ = orientation;
}
void DisplayInfo::SetDisplayOrientation(DisplayOrientation displayOrientation)
{
    displayOrientation_ = displayOrientation;
}

void DisplayInfo::SetRefreshRate(float refreshRate)
{
    refreshRate_ = refreshRate;
}

void DisplayInfo::SetDensityPixels(float displayDensity)
{
    displayDensity_ = displayDensity;
}

void DisplayInfo::SetScaledDensity(float scaledDensity)
{
    scaledDensity_ = scaledDensity;
}

void DisplayInfo::SetDensityDpi(int dpi)
{
    densityDpi_ = dpi;
}

} // namespace Keels::Rosen

namespace {
using Orient = Keels::Rosen::Orientation;

// UITest rotation (ROTATION_0…ROTATION_270) <-> wm Orientation (VERTICAL=1 … REVERSE_HORIZONTAL=4) used by
// SubWindowManager.requestOrientation / getDisplayRotation. Not identity: e.g. ROTATION_90 -> REVERSE_HORIZONTAL(4).
Orient RotationToRequestedOrientation(int32_t rotation)
{
    switch (rotation) {
        case Keels::Rosen::ROTATION_0:
            return Orient::VERTICAL;
        case Keels::Rosen::ROTATION_90:
            return Orient::REVERSE_HORIZONTAL;
        case Keels::Rosen::ROTATION_180:
            return Orient::REVERSE_VERTICAL;
        case Keels::Rosen::ROTATION_270:
            return Orient::HORIZONTAL;
        default:
            return Orient::VERTICAL;
    }
}

// Inverse of RotationToRequestedOrientation; value is Window::GetRequestedOrientation() for fixed modes (1–4).
int32_t RequestedOrientationToRotation(int32_t wmOrientation)
{
    switch (wmOrientation) {
        case static_cast<int32_t>(Orient::VERTICAL):
            return Keels::Rosen::ROTATION_0;
        case static_cast<int32_t>(Orient::HORIZONTAL):
            return Keels::Rosen::ROTATION_270;
        case static_cast<int32_t>(Orient::REVERSE_VERTICAL):
            return Keels::Rosen::ROTATION_180;
        case static_cast<int32_t>(Orient::REVERSE_HORIZONTAL):
            return Keels::Rosen::ROTATION_90;
        default:
            return -1;
    }
}
} // namespace

static std::atomic<int32_t> g_rotationLocked(0);

extern "C" ACE_EXPORT int32_t KeelsIsRotationLocked(void)
{
    return g_rotationLocked.load(std::memory_order_relaxed) != 0 ? 1 : 0;
}

extern "C" ACE_EXPORT float KeelsGetDensityPixels()
{
    return Keels::Ace::Platform::DisplayInfoJni::getDensityPixels();
}

extern "C" ACE_EXPORT int32_t KeelsGetDisplayRotation()
{
    auto context = Keels::AppExecFwk::GetTopAbilityContext();
    if (context == nullptr) {
        LOGW("KeelsGetDisplayRotation: no context; return 0");
        return 0;
    }
    auto topWindow = Keels::Rosen::Window::GetTopWindow(context);
    if (topWindow == nullptr) {
        LOGW("KeelsGetDisplayRotation: top window is null; return 0");
        return 0;
    }
    const auto orientation = topWindow->GetRequestedOrientation();
    const int32_t rotation = RequestedOrientationToRotation(static_cast<int32_t>(orientation));
    if (rotation >= 0) {
        return rotation;
    }
    LOGW("KeelsGetDisplayRotation: orientation %{public}d (not a fixed mode); return 0",
        static_cast<int32_t>(orientation));
    return 0;
}

extern "C" ACE_EXPORT int32_t KeelsGetDisplayWidth()
{
    return Keels::Ace::Platform::DisplayInfoJni::getDisplayWidth();
}

extern "C" ACE_EXPORT int32_t KeelsGetDisplayHeight()
{
    return Keels::Ace::Platform::DisplayInfoJni::getDisplayHeight();
}

extern "C" ACE_EXPORT void KeelsSetDisplayOrientation(int32_t rotation)
{
    LOGI("UiTestSetDisplayOrientation start, rotation=%d", rotation);
    auto context = Keels::AppExecFwk::GetTopAbilityContext();
    if (context == nullptr) {
        LOGE("UiTestSetDisplayOrientation failed: all contexts are null");
        return;
    }
    auto topWindow = Keels::Rosen::Window::GetTopWindow(context);
    if (topWindow == nullptr) {
        LOGE("UiTestSetDisplayOrientation failed: top window is null");
        return;
    }

    if (rotation < Keels::Rosen::ROTATION_0 || rotation > Keels::Rosen::ROTATION_270) {
        LOGE("UiTestSetDisplayOrientation invalid rotation=%d, fallback to VERTICAL", rotation);
    }
    const auto orientation = RotationToRequestedOrientation(rotation);
    topWindow->SetRequestedOrientation(orientation);
}

extern "C" ACE_EXPORT void KeelsSetDisplayRotationEnabled(bool enabled)
{
    LOGI("UiTestSetDisplayRotationEnabled start, enabled=%d", static_cast<int32_t>(enabled));
    g_rotationLocked.store(enabled ? 0 : 1, std::memory_order_relaxed);
    auto context = Keels::AppExecFwk::GetTopAbilityContext();
    if (context == nullptr) {
        LOGE("UiTestSetDisplayRotationEnabled failed: all contexts are null");
        return;
    }
    auto topWindow = Keels::Rosen::Window::GetTopWindow(context);
    if (topWindow == nullptr) {
        LOGE("UiTestSetDisplayRotationEnabled failed: top window is null");
        return;
    }

    if (enabled) {
        LOGD("UiTestSetDisplayRotationEnabled apply UNSPECIFIED");
        topWindow->SetRequestedOrientation(Keels::Rosen::Orientation::UNSPECIFIED);
        return;
    }

    const int32_t rotation = KeelsGetDisplayRotation();
    LOGD("UiTestSetDisplayRotationEnabled current rotation=%d", rotation);
    const auto orientation = RotationToRequestedOrientation(rotation);
    topWindow->SetRequestedOrientation(orientation);
}
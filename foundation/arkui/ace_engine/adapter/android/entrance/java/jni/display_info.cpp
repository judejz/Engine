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

#include <new>
#include <parcel.h>
#include "ability_delegator/ability_delegator_registry.h"
#include "base/log/log.h"
#include "base/utils/system_properties.h"
#include "base/utils/utils.h"
#include "virtual_rs_window.h"

using namespace Keels::Ace;
using namespace Keels::Ace::Platform;

namespace {
std::shared_ptr<Keels::AbilityRuntime::Platform::Context> GetTopAbilityContext(
    const std::shared_ptr<Keels::AppExecFwk::AbilityDelegator>& delegator)
{
    if (delegator == nullptr) {
        LOGE("GetTopAbilityContext failed: delegator is null");
        return nullptr;
    }
    auto topAbility = delegator->GetCurrentTopAbility();
    if (topAbility == nullptr) {
        LOGE("GetTopAbilityContext failed: top ability is null");
        return nullptr;
    }
    auto context = topAbility->context_.lock();
    LOGI("GetTopAbilityContext topAbility name=%s fullName=%s instanceId=%d context=%p",
        topAbility->name_.c_str(), topAbility->fullName_.c_str(), topAbility->instanceId_, context.get());
    return context;
}
} // namespace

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

extern "C" ACE_EXPORT float KeelsUiTestGetDisplayDensity()
{
    return Keels::Ace::Platform::DisplayInfoJni::getDensityPixels();
}

extern "C" ACE_EXPORT int32_t KeelsUiTestGetDisplayRotation()
{
    auto orientation = Keels::Ace::Platform::DisplayInfoJni::getOrentation();
    switch (orientation) {
        case Keels::Rosen::ROTATION_0:
            return 0;
        case Keels::Rosen::ROTATION_90:
            return 1;
        case Keels::Rosen::ROTATION_180:
            return 2;
        case Keels::Rosen::ROTATION_270:
            return 3;
        default:
            return 0;
    }
}

extern "C" ACE_EXPORT int32_t KeelsUiTestGetDisplayWidth()
{
    return Keels::Ace::Platform::DisplayInfoJni::getDisplayWidth();
}

extern "C" ACE_EXPORT int32_t KeelsUiTestGetDisplayHeight()
{
    return Keels::Ace::Platform::DisplayInfoJni::getDisplayHeight();
}

extern "C" ACE_EXPORT void KeelsUiTestSetDisplayOrientation(int32_t rotation)
{
    LOGI("UiTestSetDisplayOrientation start, rotation=%d", rotation);
    auto delegator = Keels::AppExecFwk::AbilityDelegatorRegistry::GetAbilityDelegator();
    if (delegator == nullptr) {
        LOGE("UiTestSetDisplayOrientation failed: delegator is null");
        return;
    }
    auto context = GetTopAbilityContext(delegator);
    if (context == nullptr) {
        LOGE("UiTestSetDisplayOrientation top ability context is null, fallback to app context");
        context = delegator->GetAppContext();
    }
    if (context == nullptr) {
        LOGE("UiTestSetDisplayOrientation failed: all contexts are null");
        return;
    }
    auto topWindow = Keels::Rosen::Window::GetTopWindow(context);
    if (topWindow == nullptr) {
        LOGE("UiTestSetDisplayOrientation failed: top window is null");
        return;
    }

    Keels::Rosen::Orientation orientation = Keels::Rosen::Orientation::VERTICAL;
    switch (rotation) {
        case Keels::Rosen::ROTATION_0:
            orientation = Keels::Rosen::Orientation::VERTICAL;
            break;
        case Keels::Rosen::ROTATION_90:
            orientation = Keels::Rosen::Orientation::HORIZONTAL;
            break;
        case Keels::Rosen::ROTATION_180:
            orientation = Keels::Rosen::Orientation::REVERSE_VERTICAL;
            break;
        case Keels::Rosen::ROTATION_270:
            orientation = Keels::Rosen::Orientation::REVERSE_HORIZONTAL;
            break;
        default:
            LOGE("UiTestSetDisplayOrientation invalid rotation=%d, fallback to VERTICAL", rotation);
            orientation = Keels::Rosen::Orientation::VERTICAL;
            break;
    }
    LOGI("UiTestSetDisplayOrientation apply orientation=%d", static_cast<int32_t>(orientation));
    topWindow->SetRequestedOrientation(orientation);
    LOGI("UiTestSetDisplayOrientation success");
}

extern "C" ACE_EXPORT void KeelsUiTestSetDisplayRotationEnabled(bool enabled)
{
    LOGI("UiTestSetDisplayRotationEnabled start, enabled=%d", static_cast<int32_t>(enabled));
    auto delegator = Keels::AppExecFwk::AbilityDelegatorRegistry::GetAbilityDelegator();
    if (delegator == nullptr) {
        LOGE("UiTestSetDisplayRotationEnabled failed: delegator is null");
        return;
    }
    auto context = GetTopAbilityContext(delegator);
    if (context == nullptr) {
        LOGE("UiTestSetDisplayRotationEnabled top ability context is null, fallback to app context");
        context = delegator->GetAppContext();
    }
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
        LOGI("UiTestSetDisplayRotationEnabled apply UNSPECIFIED");
        topWindow->SetRequestedOrientation(Keels::Rosen::Orientation::UNSPECIFIED);
        LOGI("UiTestSetDisplayRotationEnabled success");
        return;
    }

    Keels::Rosen::Orientation orientation = Keels::Rosen::Orientation::VERTICAL;
    int32_t rotation = KeelsUiTestGetDisplayRotation();
    LOGI("UiTestSetDisplayRotationEnabled current rotation=%d", rotation);
    switch (rotation) {
        case Keels::Rosen::ROTATION_0:
            orientation = Keels::Rosen::Orientation::VERTICAL;
            break;
        case Keels::Rosen::ROTATION_90:
            orientation = Keels::Rosen::Orientation::HORIZONTAL;
            break;
        case Keels::Rosen::ROTATION_180:
            orientation = Keels::Rosen::Orientation::REVERSE_VERTICAL;
            break;
        case Keels::Rosen::ROTATION_270:
            orientation = Keels::Rosen::Orientation::REVERSE_HORIZONTAL;
            break;
        default:
            orientation = Keels::Rosen::Orientation::VERTICAL;
            break;
    }
    LOGI("UiTestSetDisplayRotationEnabled lock orientation=%d", static_cast<int32_t>(orientation));
    topWindow->SetRequestedOrientation(orientation);
    LOGI("UiTestSetDisplayRotationEnabled success");
}
/*
 * Copyright (c) 2021-2022 Huawei Device Co., Ltd.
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

#include <atomic>
#include <new>
#include <parcel.h>
#include "ability_delegator/ability_delegator_context_utils.h"
#include "base/log/log.h"
#include "virtual_rs_window.h"
#include "window_view_adapter.h"
#import "StageApplication.h"
#import "WindowView.h"
#import <UIKit/UIKit.h>
#import <sys/utsname.h>
#import <dispatch/dispatch.h>


namespace Keels::Rosen {
std::map<UIDeviceOrientation, DisplayOrientation> gUIDeviceOrientationToOrientationMap = {
    {UIDeviceOrientationUnknown, DisplayOrientation::PORTRAIT},
    {UIDeviceOrientationPortrait, DisplayOrientation::PORTRAIT},
    {UIDeviceOrientationPortraitUpsideDown, DisplayOrientation::PORTRAIT_INVERTED},
    {UIDeviceOrientationLandscapeLeft, DisplayOrientation::LANDSCAPE},
    {UIDeviceOrientationLandscapeRight, DisplayOrientation::LANDSCAPE_INVERTED},
    {UIDeviceOrientationFaceUp, DisplayOrientation::PORTRAIT},
    {UIDeviceOrientationFaceDown, DisplayOrientation::PORTRAIT}
};

DisplayInfo::DisplayInfo()
{
    id_ = 0;
    displayOrientation_ = gUIDeviceOrientationToOrientationMap[[UIDevice currentDevice].orientation];

    UIScreen *screen = [UIScreen mainScreen];
    CGFloat scale = screen.scale;
    width_ = static_cast<int32_t>([UIScreen mainScreen].bounds.size.width * scale);
    height_ = static_cast<int32_t>([UIScreen mainScreen].bounds.size.height * scale);
    densityPixels_ = scale;
    scaledDensity_ = scale;
    densityDpi_ = GetDevicePpi();
}

DisplayInfo::~DisplayInfo()
{
}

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
    return densityPixels_;
}

float DisplayInfo::GetScaledDensity() const
{
    return scaledDensity_;
}

int32_t DisplayInfo::GetDensityDpi() const
{
    return densityDpi_;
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

void DisplayInfo::SetDensityPixels(float densityPixels)
{
    densityPixels_ = densityPixels;
}

void DisplayInfo::SetScaledDensity(float scaledDensity)
{
    scaledDensity_ = scaledDensity;
}

void DisplayInfo::SetDensityDpi(int32_t dpi)
{
    densityDpi_ = dpi;
}

int32_t DisplayInfo::GetDevicePpi() const
{
    struct utsname systemInfo;
    uname(&systemInfo);
    std::string deviceString = systemInfo.machine;
    int devicePpi = 0;
    std::map<std::string,int32_t> g_dpi = {
        //iPhone
        {"iPhone16,2",460},//460 iPhone 15 Pro Max ppi
        {"iPhone16,1",460},//460 iPhone 15 Pro ppi
        {"iPhone15,5",460},//460 iPhone 15 Plus ppi
        {"iPhone15,4",460},//460 iPhone 15 ppi
        {"iPhone15,3",460},//460 iPhone 14 Pro Max ppi
        {"iPhone15,2",460},//460 iPhone 14 Pro ppi
        {"iPhone14,8",458},//458 iPhone 14 Plus ppi
        {"iPhone14,7",460},//460 iPhone 14 ppi
        {"iPhone14,6",326},//326 iPhone SE 3rd Gen ppi
        {"iPhone14,3",458},//458 iPhone 13 Pro Max ppi
        {"iPhone14,2",460},//460 iPhone 13 Pro ppi
        {"iPhone14,5",460},//460 iPhone 13 ppi
        {"iPhone14,4",476},//476 iPhone 13 mini ppi
        {"iPhone13,4",458},//458 iPhone 12 Pro Max ppi
        {"iPhone13,3",460},//460 iPhone 12 Pro ppi
        {"iPhone13,2",460},//460 iPhone 12 ppi
        {"iPhone13,1",476},//476 iPhone 12 mini ppi
        {"iPhone12,8",326},//326 iPhone SE 2nd Gen ppi
        {"iPhone12,5",458},//458 iPhone 11 Pro Max ppi
        {"iPhone12,3",458},//458 iPhone 11 Pro ppi
        {"iPhone12,1",326},//326 iPhone 11 ppi
        {"iPhone11,4",458},//458 iPhone XS Max ppi
        {"iPhone11,6",458},//458 iPhone XS Max ppi
        {"iPhone11,2",458},//458 iPhone XS ppi
        {"iPhone11,8",326},//326 iPhone XR ppi
        {"iPhone10.3",458},//458 iPhone X ppi
        {"iPhone10,6",458},//458 iPhone X ppi
        {"iPhone10,2",401},//401 iPhone 8 Plus ppi
        {"iPhone10,5",401},//401 iPhone 8 Plus ppi
        {"iPhone10,1",326},//326 iPhone 8 ppi
        {"iPhone10,4",326},//326 iPhone 8 ppi
        {"iPhone9,2",401},//401 iPhone 7 Plus ppi
        {"iPhone9,4",401},//401 iPhone 7 Plus ppi
        {"iPhone9,1",326},//326 iPhone 7 ppi
        {"iPhone9,3",326},//326 iPhone 7 ppi
        {"iPhone8,4",326},//326 iPhone SE ppi
        {"iPhone8,2",401},//401 iPhone 6s Plus ppi
        {"iPhone8,1",326},//326 iPhone 6s ppi
        {"iPhone7,1",401},//401 iPhone 6 Plus ppi
        {"iPhone7,2",326},//326 iPhone 6 ppi
        {"iPhone6,1",326},//326 iPhone 5s ppi
        {"iPhone6,2",326},//326 iPhone 5s ppi
        {"iPhone5,3",326},//326 iPhone 5c ppi
        {"iPhone5,4",326},//326 iPhone 5c ppi
        {"iPhone5,1",326},//326 iPhone 5 ppi
        {"iPhone5,2",326},//326 iPhone 5 ppi
        {"iPhone4,1",326},//326 iPhone 4s ppi
        {"iPhone3,1",326},//326 iPhone 4 ppi
        {"iPhone3,3",326},//326 iPhone 4 ppi
        {"iPhone2,1",163},//163 iPhone 3GS ppi
        {"iPad1,1",132},//132 iPad ppi
        {"iPad2,1",132},//132 iPad 2 ppi
        {"iPad2,2",132},//132 iPad 2 ppi
        {"iPad2,3",132},//132 iPad 2 ppi
        {"iPad2,4",132},//132 iPad 2 ppi
        {"iPad3,1",264},//264 iPad 3 ppi
        {"iPad3,2",264},//264 iPad 3 ppi
        {"iPad3,3",264},//264 iPad 3 ppi
        {"iPad3,4",264},//264 iPad 4 ppi
        {"iPad3,5",264},//264 iPad 4 ppi
        {"iPad3,6",264},//264 iPad 4 ppi
        {"iPad6,11",264},//264 iPad 5 ppi
        {"iPad6,12",264},//264 iPad 5 ppi
        {"iPad7,5",264},//264 iPad 6 ppi
        {"iPad7,6",264},//264 iPad 6 ppi
        {"iPad7,11",264},//264 iPad 7 ppi
        {"iPad7,12",264},//264 iPad 7 ppi
        {"iPad11,6",264},//264 iPad 8 ppi
        {"iPad11,7",264},//264 iPad 8 ppi
        {"iPad12,1",264},//264 iPad 9 ppi
        {"iPad12,2",264},//264 iPad 9 ppi
        {"iPad13,18",264},//264 iPad 10 ppi
        {"iPad13,19",264},//264 iPad 10 ppi
        {"iPad2,5",163},//163 iPad Mini ppi
        {"iPad2,6",326},//264 iPad Mini ppi
        {"iPad2,7",326},//264 iPad Mini ppi
        {"iPad4,4",326},//264 iPad Mini 2 ppi
        {"iPad4,5",326},//264 iPad Mini 2 ppi
        {"iPad4,6",326},//264 iPad Mini 2 ppi
        {"iPad4,7",326},//264 iPad Mini 3 ppi
        {"iPad4,8",326},//264 iPad Mini 3 ppi
        {"iPad4,9",326},//264 iPad Mini 3 ppi
        {"iPad5,1",326},//264 iPad Mini 4 ppi
        {"iPad5,2",326},//264 iPad Mini 4 ppi
        {"iPad11,1",326},//264 iPad Mini 5 ppi
        {"iPad11,2",326},//264 iPad Mini 5 ppi
        {"iPad14,1",326},//264 iPad Mini 6 ppi
        {"iPad14,2",326},//264 iPad Mini 6 ppi
        {"iPad4,1",264},//264 iPad Air ppi
        {"iPad4,2",264},//264 iPad Air ppi
        {"iPad4,3",264},//264 iPad Air ppi
        {"iPad5,3",264},//264 iPad Air 2 ppi
        {"iPad5,4",264},//264 iPad Air 2 ppi
        {"iPad11,3",264},//264 iPad Air 3 ppi
        {"iPad11,4",264},//264 iPad Air 3 ppi
        {"iPad13,1",264},//264 iPad Air 4 ppi
        {"iPad13,2",264},//264 iPad Air 4 ppi
        {"iPad13,16",264},//264 iPad Air 5 ppi
        {"iPad13,17",264},//264 iPad Air 5 ppi
        {"iPad6,3",264},//264 iPad Pro 9.7 ppi
        {"iPad6,4",264},//264 iPad Pro 9.7 ppi
        {"iPad6,7",264},//264 iPad Pro 12.9 ppi
        {"iPad6,8",264},//264 iPad Pro 12.9 ppi
        {"iPad7,1",264},//264 iPad Pro 12.9 inch 2nd gen ppi
        {"iPad7,2",264},//264 iPad Pro 12.9 inch 2nd gen ppi
        {"iPad7,3",264},//264 iPad Pro 10.5 inch ppi
        {"iPad7,4",264},//264 iPad Pro 10.5 inch ppi
        {"iPad8,1",264},//264 iPad Pro 11-inch ppi
        {"iPad8,2",264},//264 iPad Pro 11-inch ppi
        {"iPad8,3",264},//264 iPad Pro 11-inch ppi
        {"iPad8,4",264},//264 iPad Pro 11-inch ppi
        {"iPad8,5",264},//264 iPad Pro 12.9-inch 3rd gen ppi
        {"iPad8,6",264},//264 iPad Pro 12.9-inch 3rd gen ppi
        {"iPad8,7",264},//264 iPad Pro 12.9-inch 3rd gen ppi
        {"iPad8,8",264},//264 iPad Pro 12.9-inch 3rd gen ppi
        {"iPad8,9",264},//264 iPad Pro 11-inch 2nd gen ppi
        {"iPad8,10",264},//264 iPad Pro 11-inch 2nd gen ppi
        {"iPad8,11",264},//264 iPad Pro 12.9-inch 4th gen ppi
        {"iPad8,12",264},//264 iPad Pro 12.9-inch 4th gen ppi
        {"iPad13,4",264},//264 iPad Pro 11-inch 3nd gen ppi
        {"iPad13,5",264},//264 iPad Pro 11-inch 3nd gen ppi
        {"iPad13,6",264},//264 iPad Pro 11-inch 3nd gen ppi
        {"iPad13,7",264},//264 iPad Pro 11-inch 3nd gen ppi
        {"iPad13,8",264},//264 iPad Pro 12.9-inch 5th gen ppi
        {"iPad14,3",264},//264 iPad Pro 11-inch 4th gen ppi
        {"iPad14,4",264},//264 iPad Pro 11-inch 4th gen ppi
        {"iPad14,5",264},//264 iPad Pro 12.9-inch 6th gen ppi
        {"iPad14,6",264}//264 iPad Pro 12.9-inch 6th gen ppi
    };
    auto iter = g_dpi.find(deviceString);
    if (iter != g_dpi.end()) {
        devicePpi = iter->second;
    }
    return devicePpi;
}

} // namespace Keels::Rosen

// UITest: false after KeelsSetDisplayRotationEnabled(true); true after KeelsSetDisplayRotationEnabled(false).
static std::atomic<int32_t> g_rotationLocked(0);
static int32_t g_lastRequestedRotation = 0;

namespace {
using Orient = Keels::Rosen::Orientation;

inline bool IsOnMainQueue()
{
    return dispatch_queue_get_label(DISPATCH_CURRENT_QUEUE_LABEL) ==
        dispatch_queue_get_label(dispatch_get_main_queue());
}

int32_t GetCurrentInterfaceRotationOnMain();
Orient RotationToRequestedOrientation(int32_t rotation);
int32_t RequestedOrientationToRotation(int32_t wmOrientation);

int32_t KeelsGetDisplayRotationOnMain()
{
    const int32_t r = GetCurrentInterfaceRotationOnMain();
    return (r >= Keels::Rosen::ROTATION_0 && r <= Keels::Rosen::ROTATION_270) ? r : -1;
}

int32_t GetCurrentInterfaceRotationOnMain()
{
    UIInterfaceOrientation uiOrientation = UIInterfaceOrientationUnknown;
    UIApplication* app = [UIApplication sharedApplication];
    if (@available(iOS 13.0, *)) {
        // Strict mode: accept only active scene that owns keyWindow.
        for (UIScene* scene in app.connectedScenes) {
            if (![scene isKindOfClass:[UIWindowScene class]]) {
                continue;
            }
            UIWindowScene* windowScene = (UIWindowScene*)scene;
            if (windowScene.activationState != UISceneActivationStateForegroundActive) {
                continue;
            }
            bool hasKeyWindow = false;
            for (UIWindow* window in windowScene.windows) {
                if (window.isKeyWindow) {
                    hasKeyWindow = true;
                    break;
                }
            }
            if (hasKeyWindow) {
                uiOrientation = windowScene.interfaceOrientation;
                break;
            }
        }
    }
    switch (uiOrientation) {
        case UIInterfaceOrientationPortrait:
            LOGI("GetCurrentInterfaceRotationOnMain: uiOrientation=Portrait rotation=%d", Keels::Rosen::ROTATION_0);
            return Keels::Rosen::ROTATION_0;
        case UIInterfaceOrientationLandscapeRight:
            LOGI("GetCurrentInterfaceRotationOnMain: uiOrientation=LandscapeRight rotation=%d",
                Keels::Rosen::ROTATION_90);
            return Keels::Rosen::ROTATION_90;
        case UIInterfaceOrientationPortraitUpsideDown:
            LOGI("GetCurrentInterfaceRotationOnMain: uiOrientation=PortraitUpsideDown rotation=%d",
                Keels::Rosen::ROTATION_180);
            return Keels::Rosen::ROTATION_180;
        case UIInterfaceOrientationLandscapeLeft:
            LOGI("GetCurrentInterfaceRotationOnMain: uiOrientation=LandscapeLeft rotation=%d",
                Keels::Rosen::ROTATION_270);
            return Keels::Rosen::ROTATION_270;
        default:
            LOGW("GetCurrentInterfaceRotationOnMain: uiOrientation=Unknown/unsupported");
            return -1;
    }
}

Orient RotationToRequestedOrientation(int32_t rotation)
{
    switch (rotation) {
        case Keels::Rosen::ROTATION_0:
            return Orient::VERTICAL;
        case Keels::Rosen::ROTATION_90:
            return Orient::HORIZONTAL;
        case Keels::Rosen::ROTATION_180:
            return Orient::REVERSE_VERTICAL;
        case Keels::Rosen::ROTATION_270:
            return Orient::REVERSE_HORIZONTAL;
        default:
            return Orient::VERTICAL;
    }
}

int32_t RequestedOrientationToRotation(int32_t wmOrientation)
{
    switch (wmOrientation) {
        case static_cast<int32_t>(Orient::VERTICAL):
            return Keels::Rosen::ROTATION_0;
        case static_cast<int32_t>(Orient::HORIZONTAL):
            return Keels::Rosen::ROTATION_90;
        case static_cast<int32_t>(Orient::REVERSE_VERTICAL):
            return Keels::Rosen::ROTATION_180;
        case static_cast<int32_t>(Orient::REVERSE_HORIZONTAL):
            return Keels::Rosen::ROTATION_270;
        default:
            return Keels::Rosen::ROTATION_0;
    }
}

void KeelsSetDisplayOrientationOnMain(int32_t rotation)
{
    auto context = Keels::AppExecFwk::GetTopAbilityContext();
    if (context == nullptr) {
        LOGE("KeelsSetDisplayOrientation failed: all contexts are null");
        return;
    }
    auto topWindow = Keels::Rosen::Window::GetTopWindow(context);
    if (topWindow == nullptr) {
        LOGE("KeelsSetDisplayOrientation failed: top window is null");
        return;
    }

    if (rotation < Keels::Rosen::ROTATION_0 || rotation > Keels::Rosen::ROTATION_270) {
        LOGE("KeelsSetDisplayOrientation invalid rotation=%d, fallback to VERTICAL", rotation);
        rotation = Keels::Rosen::ROTATION_0;
    }
    const auto orientation = RotationToRequestedOrientation(rotation);
    // One-shot rotate: apply target orientation, then restore auto-rotate.
    topWindow->SetRequestedOrientation(orientation);
    [UIViewController attemptRotationToDeviceOrientation];
    topWindow->SetRequestedOrientation(Keels::Rosen::Orientation::UNSPECIFIED);
    g_lastRequestedRotation = RequestedOrientationToRotation(static_cast<int32_t>(orientation));
}

float KeelsGetStatusBarHeightOnMain()
{
    LOGI("KeelsGetStatusBarHeightOnMain start");
    UIView* contentView = nil;
    StageViewController* controller = [StageApplication getApplicationTopViewController];
    if ([controller isKindOfClass:[StageViewController class]]) {
        NSString* instanceName = controller.instanceName;
        auto* windowView = static_cast<WindowView*>(Keels::AbilityRuntime::Platform::WindowViewAdapter::GetInstance()
            ->GetWindowView([instanceName UTF8String]));
        if (windowView != nil) {
            contentView = windowView;
            LOGI("KeelsGetStatusBarHeightOnMain: use WindowView as content container");
        } else {
            contentView = controller.view;
            LOGW("KeelsGetStatusBarHeightOnMain: WindowView missing, fallback to StageViewController.view");
        }
    }
    if (contentView != nil) {
        CGRect contentRectInScreen = [contentView convertRect:contentView.bounds toView:nil];
        CGFloat offsetPoints = CGRectGetMinY(contentRectInScreen);
        UIWindow* containerWindow = contentView.window;
        CGFloat scale = containerWindow.screen != nil ? containerWindow.screen.scale : UIScreen.mainScreen.scale;
        const float offsetPixels = static_cast<float>(offsetPoints * scale);
        LOGI("KeelsGetStatusBarHeightOnMain contentOffset result: points=%.2f scale=%.2f pixels=%.2f",
            offsetPoints, scale, offsetPixels);
        return offsetPixels < 0.0f ? 0.0f : offsetPixels;
    }

    // Backward-compatible fallback when content container is unavailable.
    UIApplication* app = [UIApplication sharedApplication];
    UIWindow* keyWindow = nil;
    if (@available(iOS 13.0, *)) {
        for (UIScene* scene in app.connectedScenes) {
            if (![scene isKindOfClass:[UIWindowScene class]]) {
                continue;
            }
            UIWindowScene* windowScene = (UIWindowScene*)scene;
            if (windowScene.activationState != UISceneActivationStateForegroundActive) {
                continue;
            }
            for (UIWindow* window in windowScene.windows) {
                if (window.isKeyWindow) {
                    keyWindow = window;
                    break;
                }
            }
            if (keyWindow != nil) {
                break;
            }
        }
    } else {
        keyWindow = app.keyWindow;
    }
    if (keyWindow == nil) {
        LOGW("KeelsGetStatusBarHeightOnMain: keyWindow is nil");
        return 0.0f;
    }
    CGFloat heightPoints = 0.0;
    if (@available(iOS 13.0, *)) {
        UIWindowScene* scene = keyWindow.windowScene;
        if (scene != nil && scene.statusBarManager != nil) {
            heightPoints = CGRectGetHeight(scene.statusBarManager.statusBarFrame);
            LOGW("KeelsGetStatusBarHeightOnMain fallback to statusBarFrame(points)=%.2f", heightPoints);
        }
    } else {
        heightPoints = CGRectGetHeight(app.statusBarFrame);
        LOGW("KeelsGetStatusBarHeightOnMain fallback pre-iOS13 statusBarFrame(points)=%.2f", heightPoints);
    }
    CGFloat scale = keyWindow.screen != nil ? keyWindow.screen.scale : UIScreen.mainScreen.scale;
    const float heightPixels = static_cast<float>(heightPoints * scale);
    LOGI("KeelsGetStatusBarHeightOnMain fallback result: points=%.2f scale=%.2f pixels=%.2f",
        heightPoints, scale, heightPixels);
    return heightPixels;
}

void KeelsSetDisplayRotationEnabledOnMain(bool enabled)
{
    LOGI("KeelsSetDisplayRotationEnabledOnMain start enabled=%d", static_cast<int32_t>(enabled));
    auto context = Keels::AppExecFwk::GetTopAbilityContext();
    if (context == nullptr) {
        LOGE("KeelsSetDisplayRotationEnabled failed: all contexts are null");
        return;
    }
    auto topWindow = Keels::Rosen::Window::GetTopWindow(context);
    if (topWindow == nullptr) {
        LOGE("KeelsSetDisplayRotation failed: top window is null");
        return;
    }

    if (enabled) {
        g_rotationLocked.store(0, std::memory_order_relaxed);
        topWindow->SetRequestedOrientation(Keels::Rosen::Orientation::UNSPECIFIED);
        LOGI("KeelsSetDisplayRotationEnabledOnMain unlock: set requested orientation UNSPECIFIED");
        [UIViewController attemptRotationToDeviceOrientation];
        LOGI("KeelsSetDisplayRotationEnabledOnMain unlock: trigger attemptRotationToDeviceOrientation");
        return;
    }

    int32_t rotation = GetCurrentInterfaceRotationOnMain();
    const auto orientation = RotationToRequestedOrientation(rotation);
    g_lastRequestedRotation = RequestedOrientationToRotation(static_cast<int32_t>(orientation));
    g_rotationLocked.store(1, std::memory_order_relaxed);
    topWindow->SetRequestedOrientation(orientation);
    LOGI("KeelsSetDisplayRotationEnabledOnMain lock: currentRotation=%d orientation=%d lockRotation=%d",
        rotation, static_cast<int32_t>(orientation), g_lastRequestedRotation);
}
} // namespace

extern "C" ACE_EXPORT float KeelsGetDensityPixels()
{
    Keels::Rosen::DisplayInfo displayInfo;
    return displayInfo.GetDensityPixels();
}

extern "C" ACE_EXPORT int32_t KeelsGetDisplayRotation()
{
    if (IsOnMainQueue()) {
        return KeelsGetDisplayRotationOnMain();
    }
    __block int32_t ret = 0;
    dispatch_sync(dispatch_get_main_queue(), ^{
        ret = KeelsGetDisplayRotationOnMain();
    });
    return ret;
}

extern "C" ACE_EXPORT int32_t KeelsGetDisplayWidth()
{
    Keels::Rosen::DisplayInfo displayInfo;
    return displayInfo.GetWidth();
}

extern "C" ACE_EXPORT int32_t KeelsGetDisplayHeight()
{
    Keels::Rosen::DisplayInfo displayInfo;
    return displayInfo.GetHeight();
}

extern "C" ACE_EXPORT float KeelsGetDisplayContentOffsetY()
{
    if (IsOnMainQueue()) {
        return KeelsGetStatusBarHeightOnMain();
    }
    __block float ret = 0.0f;
    dispatch_sync(dispatch_get_main_queue(), ^{
        ret = KeelsGetStatusBarHeightOnMain();
    });
    return ret;
}

extern "C" ACE_EXPORT uint32_t KeelsGetRotationLockMask(void)
{
    LOGI("KeelsGetRotationLockMask input: g_lastRequestedRotation=%d", g_lastRequestedRotation);
    switch (RotationToRequestedOrientation(g_lastRequestedRotation)) {
        case Orient::VERTICAL:
            LOGI("KeelsGetRotationLockMask output: Portrait");
            return static_cast<uint32_t>(UIInterfaceOrientationMaskPortrait);
        case Orient::HORIZONTAL:
            LOGI("KeelsGetRotationLockMask output: LandscapeRight");
            return static_cast<uint32_t>(UIInterfaceOrientationMaskLandscapeRight);
        case Orient::REVERSE_VERTICAL:
            LOGI("KeelsGetRotationLockMask output: PortraitUpsideDown");
            return static_cast<uint32_t>(UIInterfaceOrientationMaskPortraitUpsideDown);
        case Orient::REVERSE_HORIZONTAL:
            LOGI("KeelsGetRotationLockMask output: LandscapeLeft");
            return static_cast<uint32_t>(UIInterfaceOrientationMaskLandscapeLeft);
        default:
            LOGI("KeelsGetRotationLockMask output: fallback Portrait");
            return static_cast<uint32_t>(UIInterfaceOrientationMaskPortrait);
    }
}

extern "C" ACE_EXPORT void KeelsPressHome(void)
{
    // No public Home API; UITest aligns with Android Finish() by sending the app to background.
    UIApplication *app = [UIApplication sharedApplication];
    SEL suspendSel = NSSelectorFromString(@"suspend");
    if (![app respondsToSelector:suspendSel]) {
        LOGW("KeelsPressHome: UIApplication does not respond to suspend");
        return;
    }
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Warc-performSelector-leaks"
    [app performSelector:suspendSel];
#pragma clang diagnostic pop
}

extern "C" ACE_EXPORT int32_t KeelsIsRotationLocked(void)
{
    const int32_t locked = g_rotationLocked.load(std::memory_order_relaxed) != 0 ? 1 : 0;
    LOGI("KeelsIsRotationLocked=%d", locked);
    return locked;
}

extern "C" ACE_EXPORT void KeelsSetDisplayOrientation(int32_t rotation)
{
    if (IsOnMainQueue()) {
        KeelsSetDisplayOrientationOnMain(rotation);
        return;
    }
    dispatch_sync(dispatch_get_main_queue(), ^{
        KeelsSetDisplayOrientationOnMain(rotation);
    });
}

extern "C" ACE_EXPORT void KeelsSetDisplayRotationEnabled(bool enabled)
{
    if (IsOnMainQueue()) {
        KeelsSetDisplayRotationEnabledOnMain(enabled);
        return;
    }
    dispatch_sync(dispatch_get_main_queue(), ^{
        KeelsSetDisplayRotationEnabledOnMain(enabled);
    });
}
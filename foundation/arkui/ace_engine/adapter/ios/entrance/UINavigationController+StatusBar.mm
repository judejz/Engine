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

#include "UINavigationController+StatusBar.h"

#include <objc/runtime.h>

extern "C" int32_t KeelsIsRotationLocked(void);
extern "C" uint32_t KeelsGetRotationLockMask(void);

@implementation UINavigationController (StatusBar)

- (BOOL)keels_shouldAutorotate
{
    const bool locked = KeelsIsRotationLocked() != 0;
    if (locked) {
        return NO;
    }
    // Swizzled call: this invokes original shouldAutorotate implementation.
    return [self keels_shouldAutorotate];
}

- (UIInterfaceOrientationMask)keels_supportedInterfaceOrientations
{
    const bool locked = KeelsIsRotationLocked() != 0;
    if (locked) {
        return static_cast<UIInterfaceOrientationMask>(KeelsGetRotationLockMask());
    }
    // Swizzled call: this invokes original supportedInterfaceOrientations implementation.
    return [self keels_supportedInterfaceOrientations];
}

+ (void)load
{
    static dispatch_once_t onceToken;
    dispatch_once(&onceToken, ^{
        Class cls = [self class];
        Method originalShouldAutorotate = class_getInstanceMethod(cls, @selector(shouldAutorotate));
        Method swizzledShouldAutorotate = class_getInstanceMethod(cls, @selector(keels_shouldAutorotate));
        method_exchangeImplementations(originalShouldAutorotate, swizzledShouldAutorotate);

        Method originalSupportedOrientations = class_getInstanceMethod(cls, @selector(supportedInterfaceOrientations));
        Method swizzledSupportedOrientations =
            class_getInstanceMethod(cls, @selector(keels_supportedInterfaceOrientations));
        method_exchangeImplementations(originalSupportedOrientations, swizzledSupportedOrientations);
    });
}

- (BOOL)prefersStatusBarHidden {
    return self.visibleViewController.prefersStatusBarHidden;
}

@end

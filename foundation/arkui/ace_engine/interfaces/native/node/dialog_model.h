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

#ifndef CJMP_ARKUI_NATIVE_NODE_DIALOG_MODEL_H
#define CJMP_ARKUI_NATIVE_NODE_DIALOG_MODEL_H

#include "native_dialog.h"
#include "native_type.h"
#include "frameworks/core/interfaces/arkoala/arkoala_api.h"

#ifdef __cplusplus
extern "C" {
#endif

struct CJMP_ArkUI_NativeDialog {
    CJMP_ArkUIDialogHandle controller = nullptr;
};

struct CJMP_ArkUI_DialogDismissEvent {
    void* userData;
    int32_t reason = -1;
    bool BlockDismiss = false;
};

#ifdef __cplusplus
};
#endif

namespace OHOS::Ace::DialogModel {
CJMP_ArkUI_NativeDialogHandle Create();
void Dispose(CJMP_ArkUI_NativeDialogHandle handle);
int32_t SetContent(CJMP_ArkUI_NativeDialogHandle handle, CJMP_ArkUI_NodeHandle content);
int32_t RemoveContent(CJMP_ArkUI_NativeDialogHandle handle);
int32_t SetContentAlignment(CJMP_ArkUI_NativeDialogHandle handle, int32_t alignment, float offsetX, float offsetY);
int32_t ResetContentAlignment(CJMP_ArkUI_NativeDialogHandle handle);
int32_t SetModalMode(CJMP_ArkUI_NativeDialogHandle handle, bool isModal);
int32_t SetAutoCancel(CJMP_ArkUI_NativeDialogHandle handle, bool autoCancel);
int32_t SetMask(CJMP_ArkUI_NativeDialogHandle handle, uint32_t maskColor, const CJMP_ArkUI_Rect* rect);
int32_t SetBackgroundColor(CJMP_ArkUI_NativeDialogHandle handle, uint32_t backgroundColor);
int32_t SetCornerRadius(
    CJMP_ArkUI_NativeDialogHandle handle, float topLeft, float topRight, float bottomLeft, float bottomRight);
int32_t SetGridColumnCount(CJMP_ArkUI_NativeDialogHandle handle, int32_t gridCount);
int32_t EnableCustomStyle(CJMP_ArkUI_NativeDialogHandle handle, bool enableCustomStyle);
int32_t EnableCustomAnimation(CJMP_ArkUI_NativeDialogHandle handle, bool enableCustomAnimation);
int32_t RegisterOnWillDismiss(CJMP_ArkUI_NativeDialogHandle handle, CJMP_ArkUI_OnWillDismissEvent eventHandler);
int32_t Show(CJMP_ArkUI_NativeDialogHandle handle, bool showInSubWindow);
int32_t Close(CJMP_ArkUI_NativeDialogHandle handle);
int32_t RegisterOnWillDismissWithUserData(
    CJMP_ArkUI_NativeDialogHandle handle, void* userData, void (*callback)(CJMP_ArkUI_DialogDismissEvent* event));
} // namespace OHOS::Ace::DialogModel

#endif // CJMP_ARKUI_NATIVE_NODE_DIALOG_MODEL_H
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

#ifndef FRAMEWORKS_INTERFACE_INNER_API_NATIVE_NODE_CUSTOM_DIALOG_MODEL_H
#define FRAMEWORKS_INTERFACE_INNER_API_NATIVE_NODE_CUSTOM_DIALOG_MODEL_H

#include "core/interfaces/arkoala/arkoala_api.h"

struct _ArkUIDialog {
    void* dialogHandle;
    void* contentHandle;
    CJMP_ArkUI_Int32 alignment;
    ArkUI_Float32 offsetX;
    ArkUI_Float32 offsetY;
    CJMP_ArkUI_Int32 isModal;
    CJMP_ArkUI_Int32 autoCancel;
    ArkUI_Uint32 maskColor;
    ArkUIRect* maskRect;
    ArkUI_Uint32 backgroundColor;
    ArkUICornerRadius* cornerRadiusRect;
    CJMP_ArkUI_Int32 gridCount;
    CJMP_ArkUI_Int32 enableCustomStyle;
    CJMP_ArkUI_Int32 showInSubWindow;
    ArkUI_Bool enableCustomAnimation;
    bool (*onWillDismissCall)(CJMP_ArkUI_Int32);
    void (*onWillDismissCallByNDK)(CJMP_ArkUI_DialogDismissEvent*);
    void* userData;
};

namespace OHOS::Ace::NG::CustomDialog {
CJMP_ArkUIDialogHandle CreateDialog();
void DisposeDialog(CJMP_ArkUIDialogHandle handle);
CJMP_ArkUI_Int32 SetDialogContent(CJMP_ArkUIDialogHandle handle, CJMP_ArkUINodeHandle contentNode);
CJMP_ArkUI_Int32 RemoveDialogContent(CJMP_ArkUIDialogHandle handle);
CJMP_ArkUI_Int32 SetDialogContentAlignment(
    CJMP_ArkUIDialogHandle handle, CJMP_ArkUI_Int32 alignment, ArkUI_Float32 offsetX, ArkUI_Float32 offsetY);
CJMP_ArkUI_Int32 ResetDialogContentAlignment(CJMP_ArkUIDialogHandle handle);
CJMP_ArkUI_Int32 SetDialogModalMode(CJMP_ArkUIDialogHandle handle, bool isModal);
CJMP_ArkUI_Int32 SetDialogAutoCancel(CJMP_ArkUIDialogHandle handle, bool autoCancel);
CJMP_ArkUI_Int32 SetDialogMask(CJMP_ArkUIDialogHandle handle, ArkUI_Uint32 maskColor, ArkUIRect* rect);
CJMP_ArkUI_Int32 SetDialogBackgroundColor(CJMP_ArkUIDialogHandle handle, ArkUI_Uint32 backgroundColor);
CJMP_ArkUI_Int32 SetDialogCornerRadius(CJMP_ArkUIDialogHandle handle, ArkUI_Float32 topLeft, ArkUI_Float32 topRight,
    ArkUI_Float32 bottomLeft, ArkUI_Float32 bottomRight);
CJMP_ArkUI_Int32 SetDialogGridColumnCount(CJMP_ArkUIDialogHandle handle, CJMP_ArkUI_Int32 gridCount);
CJMP_ArkUI_Int32 EnableDialogCustomStyle(CJMP_ArkUIDialogHandle handle, bool enableCustomStyle);
CJMP_ArkUI_Int32 EnableDialogCustomAnimation(CJMP_ArkUIDialogHandle handle, bool enableCustomAnimation);
CJMP_ArkUI_Int32 ShowDialog(CJMP_ArkUIDialogHandle handle, bool showInSubWindow);
CJMP_ArkUI_Int32 CloseDialog(CJMP_ArkUIDialogHandle handle);
CJMP_ArkUI_Int32 RegisterOnWillDialogDismiss(CJMP_ArkUIDialogHandle handler, bool (*eventHandler)(CJMP_ArkUI_Int32));
CJMP_ArkUI_Int32 RegisterOnWillDialogDismissWithUserData(
    CJMP_ArkUIDialogHandle handler, void* userData, void (*callback)(CJMP_ArkUI_DialogDismissEvent* event));
} // namespace OHOS::Ace::NG::CustomDialog

#endif
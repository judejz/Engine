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

#ifndef FRAMEWORKS_CORE_INTERFACES_NATIVE_NODE_NODE_TEXT_INPUT_MODIFIER_H
#define FRAMEWORKS_CORE_INTERFACES_NATIVE_NODE_NODE_TEXT_INPUT_MODIFIER_H

#include "core/interfaces/native/node/node_api.h"

namespace OHOS::Ace::NG::NodeModifier {
const ArkUITextInputModifier* GetTextInputModifier();
const CJUITextInputModifier* GetCJUITextInputModifier();
void SetOnTextInputChange(CJMP_ArkUINodeHandle node, void* extraParam);
void SetTextInputOnSubmit(CJMP_ArkUINodeHandle node, void* extraParam);
void SetOnTextInputCut(CJMP_ArkUINodeHandle node, void* extraParam);
void SetOnTextInputPaste(CJMP_ArkUINodeHandle node, void* extraParam);
void SetOnTextInputSelectionChange(CJMP_ArkUINodeHandle node, void* extraParam);
void SetOnTextInputEditChange(CJMP_ArkUINodeHandle node, void* extraParam);
void SetOnTextInputContentSizeChange(CJMP_ArkUINodeHandle node, void* extraParam);
void SetOnTextInputInputFilterError(CJMP_ArkUINodeHandle node, void* extraParam);
void SetTextInputOnTextContentScroll(CJMP_ArkUINodeHandle node, void* extraParam);

void ResetOnTextInputChange(CJMP_ArkUINodeHandle node);
void ResetTextInputOnSubmit(CJMP_ArkUINodeHandle node);
void ResetOnTextInputCut(CJMP_ArkUINodeHandle node);
void ResetOnTextInputPaste(CJMP_ArkUINodeHandle node);
void ResetOnTextInputSelectionChange(CJMP_ArkUINodeHandle node);
void ResetOnTextInputEditChange(CJMP_ArkUINodeHandle node);
void ResetOnTextInputContentSizeChange(CJMP_ArkUINodeHandle node);
void ResetOnTextInputInputFilterError(CJMP_ArkUINodeHandle node);
void ResetTextInputOnTextContentScroll(CJMP_ArkUINodeHandle node);

void SetTextInputOnWillInsert(CJMP_ArkUINodeHandle node, void* extraParam);
void SetTextInputOnDidInsert(CJMP_ArkUINodeHandle node, void* extraParam);
void SetTextInputOnWillDelete(CJMP_ArkUINodeHandle node, void* extraParam);
void SetTextInputOnDidDelete(CJMP_ArkUINodeHandle node, void* extraParam);
} // namespace OHOS::Ace::NG::NodeModifier
#endif // FRAMEWORKS_CORE_INTERFACES_NATIVE_NODE_NODE_TEXT_INPUT_MODIFIER_H

/*
 * Copyright (c) 2023 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 * http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */
#ifndef FRAMEWORKS_CORE_INTERFACES_NATIVE_NODE_NODE_TEXT_AREA_MODIFIER_H
#define FRAMEWORKS_CORE_INTERFACES_NATIVE_NODE_NODE_TEXT_AREA_MODIFIER_H

#pragma once

#include "core/interfaces/native/node/node_api.h"

namespace OHOS::Ace::NG::NodeModifier {
const ArkUITextAreaModifier* GetTextAreaModifier();
const CJUITextAreaModifier* GetCJUITextAreaModifier();
void SetOnTextAreaChange(CJMP_ArkUINodeHandle node, void* extraParam);
void SetOnTextAreaPaste(CJMP_ArkUINodeHandle node, void* extraParam);
void SetOnTextAreaSelectionChange(CJMP_ArkUINodeHandle node, void* extraParam);
void SetOnTextAreaEditChange(CJMP_ArkUINodeHandle node, void* extraParam);
void SetOnTextAreaContentSizeChange(CJMP_ArkUINodeHandle node, void* extraParam);
void SetOnTextAreaInputFilterError(CJMP_ArkUINodeHandle node, void* extraParam);
void SetTextAreaOnTextContentScroll(CJMP_ArkUINodeHandle node, void* extraParam);
void SetTextAreaOnSubmit(CJMP_ArkUINodeHandle node, void* extraParam);

void ResetOnTextAreaChange(CJMP_ArkUINodeHandle node);
void ResetOnTextAreaPaste(CJMP_ArkUINodeHandle node);
void ResetOnTextAreaSelectionChange(CJMP_ArkUINodeHandle node);
void ResetOnTextAreaEditChange(CJMP_ArkUINodeHandle node);
void ResetOnTextAreaContentSizeChange(CJMP_ArkUINodeHandle node);
void ResetOnTextAreaInputFilterError(CJMP_ArkUINodeHandle node);
void ResetTextAreaOnTextContentScroll(CJMP_ArkUINodeHandle node);
void ResetTextAreaOnSubmit(CJMP_ArkUINodeHandle node);
void SetTextAreaOnWillInsertValue(CJMP_ArkUINodeHandle node, void* extraParam);
void SetTextAreaOnDidInsertValue(CJMP_ArkUINodeHandle node, void* extraParam);
void SetTextAreaOnWillDeleteValue(CJMP_ArkUINodeHandle node, void* extraParam);
void SetTextAreaOnDidDeleteValue(CJMP_ArkUINodeHandle node, void* extraParam);
} // namespace OHOS::Ace::NG::NodeModifier
#endif
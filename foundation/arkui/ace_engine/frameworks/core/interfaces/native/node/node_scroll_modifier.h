/*
 * Copyright (c) 2023-2024 Huawei Device Co., Ltd.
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

#ifndef FRAMEWORKS_CORE_INTERFACES_NATIVE_NODE_NODE_SCROLL_MODIFIER_H
#define FRAMEWORKS_CORE_INTERFACES_NATIVE_NODE_NODE_SCROLL_MODIFIER_H

#include "core/interfaces/native/node/node_api.h"

namespace OHOS::Ace::NG::NodeModifier {
const ArkUIScrollModifier* GetScrollModifier();
const CJUIScrollModifier* GetCJUIScrollModifier();

void SetOnScroll(CJMP_ArkUINodeHandle node, void* extraParam);
void SetOnScrollFrameBegin(CJMP_ArkUINodeHandle node, void* extraParam);
void SetScrollOnWillScroll(CJMP_ArkUINodeHandle node, void* extraParam);
void SetScrollOnDidScroll(CJMP_ArkUINodeHandle node, void* extraParam);
void SetOnScrollStart(CJMP_ArkUINodeHandle node, void* extraParam);
void SetOnScrollStop(CJMP_ArkUINodeHandle node, void* extraParam);
void SetOnScrollEdge(CJMP_ArkUINodeHandle node, void* extraParam);
void SetOnScrollReachStart(CJMP_ArkUINodeHandle node, void* extraParam);
void SetOnScrollReachEnd(CJMP_ArkUINodeHandle node, void* extraParam);

void ResetOnScroll(CJMP_ArkUINodeHandle node);
void ResetOnScrollFrameBegin(CJMP_ArkUINodeHandle node);
void ResetScrollOnWillScroll(CJMP_ArkUINodeHandle node);
void ResetScrollOnDidScroll(CJMP_ArkUINodeHandle node);
void ResetOnScrollStart(CJMP_ArkUINodeHandle node);
void ResetOnScrollStop(CJMP_ArkUINodeHandle node);
void ResetOnScrollEdge(CJMP_ArkUINodeHandle node);
void ResetOnScrollReachStart(CJMP_ArkUINodeHandle node);
void ResetOnScrollReachEnd(CJMP_ArkUINodeHandle node);
void SetScrollOnScrollStart(CJMP_ArkUINodeHandle node, void* callback);
void ResetScrollOnScrollStart(CJMP_ArkUINodeHandle node);
void SetScrollOnScrollEnd(CJMP_ArkUINodeHandle node, void* callback);
void ResetScrollOnScrollEnd(CJMP_ArkUINodeHandle node);
void SetScrollOnScrollStop(CJMP_ArkUINodeHandle node, void* callback);
void ResetScrollOnScrollStop(CJMP_ArkUINodeHandle node);
void SetScrollOnScroll(CJMP_ArkUINodeHandle node, void* callback);
void ResetScrollOnScroll(CJMP_ArkUINodeHandle node);
void SetScrollOnScrollEdge(CJMP_ArkUINodeHandle node, void* callback);
void ResetScrollOnScrollEdge(CJMP_ArkUINodeHandle node);
void SetScrollOnDidScrollCallBack(CJMP_ArkUINodeHandle node, void* callback);
void SetOnScrollFrameBeginCallBack(CJMP_ArkUINodeHandle node, void* extraParam);
void ResetOnScrollFrameBeginCallBack(CJMP_ArkUINodeHandle node);
void SetScrollOnWillScrollCallBack(CJMP_ArkUINodeHandle node, void* extraParam);
void ResetScrollOnWillScrollCallBack(CJMP_ArkUINodeHandle node);
} // namespace OHOS::Ace::NG::NodeModifier
#endif // FRAMEWORKS_CORE_INTERFACES_NATIVE_NODE_NODE_SCROLL_MODIFIER_H

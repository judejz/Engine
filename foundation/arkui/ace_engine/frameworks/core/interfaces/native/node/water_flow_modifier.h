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

#ifndef FRAMEWORKS_INTERFACE_INNER_API_NATIVE_NODE_WATER_FLOW_MODIFIER_H
#define FRAMEWORKS_INTERFACE_INNER_API_NATIVE_NODE_WATER_FLOW_MODIFIER_H

#include "core/interfaces/native/node/node_api.h"

namespace OHOS::Ace::NG::NodeModifier {
const ArkUIWaterFlowModifier* GetWaterFlowModifier();
const CJUIWaterFlowModifier* GetCJUIWaterFlowModifier();

void SetOnWillScroll(CJMP_ArkUINodeHandle node, void* extraParam);
void SetOnWaterFlowReachEnd(CJMP_ArkUINodeHandle node, void* extraParam);
void SetOnDidScroll(CJMP_ArkUINodeHandle node, void* extraParam);
void SetOnWaterFlowScrollStart(CJMP_ArkUINodeHandle node, void* extraParam);
void SetOnWaterFlowScrollStop(CJMP_ArkUINodeHandle node, void* extraParam);
void SetOnWaterFlowScrollFrameBegin(CJMP_ArkUINodeHandle node, void* extraParam);
void SetOnWaterFlowScrollIndex(CJMP_ArkUINodeHandle node, void* extraParam);
void SetOnWaterFlowReachStart(CJMP_ArkUINodeHandle node, void* extraParam);

void ResetOnWillScroll(CJMP_ArkUINodeHandle node);
void ResetOnWaterFlowReachEnd(CJMP_ArkUINodeHandle node);
void ResetOnDidScroll(CJMP_ArkUINodeHandle node);
void ResetOnWaterFlowScrollStart(CJMP_ArkUINodeHandle node);
void ResetOnWaterFlowScrollStop(CJMP_ArkUINodeHandle node);
void ResetOnWaterFlowScrollFrameBegin(CJMP_ArkUINodeHandle node);
void ResetOnWaterFlowScrollIndex(CJMP_ArkUINodeHandle node);
void ResetOnWaterFlowReachStart(CJMP_ArkUINodeHandle node);
} // namespace OHOS::Ace::NG::NodeModifier
#endif // FRAMEWORKS_INTERFACE_INNER_API_NATIVE_NODE_WATER_FLOW_MODIFIER_H

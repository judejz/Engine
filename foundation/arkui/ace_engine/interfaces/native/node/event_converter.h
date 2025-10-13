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

#ifndef CJMP_ARKUI_NATIVE_NODE_EVENT_CONVERTER_H
#define CJMP_ARKUI_NATIVE_NODE_EVENT_CONVERTER_H

#include "native_compatible.h"
#include "native_node.h"
#include "native_type.h"

#include "core/interfaces/arkoala/arkoala_api.h"

struct CJMP_ArkUI_NodeEvent {
    int32_t category;
    int32_t kind;
    int32_t targetId;
    CJMP_ArkUI_NodeHandle node;
    void* userData;
    void* origin;
    int32_t eventId;
};

enum CJMP_NodeEventCategory {
    NODE_EVENT_CATEGORY_UNKOWN = -1,
    NODE_EVENT_CATEGORY_INPUT_EVENT,
    NODE_EVENT_CATEGORY_COMPONENT_EVENT,
    NODE_EVENT_CATEGORY_STRING_ASYNC_EVENT,
    NODE_EVENT_CATEGORY_MIXED_EVENT,
};

namespace OHOS::Ace::NodeModel {
// for error info, use int instead of ArkUINodeEventType
CJMP_ArkUI_Int32 ConvertOriginEventType(CJMP_ArkUI_NodeEventType type, int32_t nodeType);
CJMP_ArkUI_Int32 ConvertToNodeEventType(CJMP_ArkUIEventSubKind type);
bool IsStringEvent(CJMP_ArkUI_Int32 type);
bool IsTouchEvent(CJMP_ArkUI_Int32 type);

bool ConvertEvent(CJMP_ArkUINodeEvent* origin, CJMP_ArkUI_NodeEvent* event);

void HandleInnerEvent(CJMP_ArkUINodeEvent* innerEvent);
int32_t ConvertToCTouchActionType(int32_t originActionType);
int32_t ConvertToCInputEventToolType(int32_t originSourceType);

bool ConvertEvent(CJMP_ArkUINodeEvent* origin, CJMP_ArkUI_CompatibleNodeEvent* event);
bool ConvertEventResult(CJMP_ArkUI_CompatibleNodeEvent* event, CJMP_ArkUINodeEvent* origin);

int32_t ConvertToCMouseActionType(int32_t originActionType);
int32_t ConvertToCMouseEventButtonType(int32_t originButtonType);

};     // namespace OHOS::Ace::NodeModel
#endif // CJMP_ARKUI_NATIVE_NODE_EVENT_CONVERTER_H

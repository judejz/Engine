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
#ifndef CJMP_ARKUI_NATIVE_GESTTURE_IMPL_H
#define CJMP_ARKUI_NATIVE_GESTTURE_IMPL_H

#include <cstdint>

#include "native_gesture.h"
#include "native_node.h"
#include "native_type.h"

namespace OHOS::Ace::GestureModel {

CJMP_ArkUI_GestureRecognizer* CreateTapGesture(int32_t count, int32_t fingers);

CJMP_ArkUI_GestureRecognizer* CreateTapGestureWithDistanceThreshold(
    int32_t count, int32_t fingers, double distanceThreshold);

CJMP_ArkUI_GestureRecognizer* CreateLongPressGesture(int32_t fingers, bool repeatResult, int32_t duration);

CJMP_ArkUI_GestureRecognizer* CreatePanGesture(int32_t fingersNum, CJMP_ArkUI_GestureDirectionMask mask, double distanceNum);

CJMP_ArkUI_GestureRecognizer* CreatePinchGesture(int32_t fingersNum, double distanceNum);

CJMP_ArkUI_GestureRecognizer* CreateRotationGesture(int32_t fingersNum, double angleNum);

CJMP_ArkUI_GestureRecognizer* CreateSwipeGesture(int32_t fingersNum, CJMP_ArkUI_GestureDirectionMask directions, double speedNum);

void DisposeGesture(CJMP_ArkUI_GestureRecognizer* recognizer);

int32_t SetGestureEventTarget(CJMP_ArkUI_GestureRecognizer* recognizer, CJMP_ArkUI_GestureEventActionTypeMask mask,
    void* extraParam, void (*targetReceiver)(CJMP_ArkUI_GestureEvent* event, void* extraParam));

int32_t AddGestureToNode(CJMP_ArkUI_NodeHandle node, CJMP_ArkUI_GestureRecognizer* recognizer, CJMP_ArkUI_GesturePriority priorityNum,
    CJMP_ArkUI_GestureMask mask);

int32_t RemoveGestureFromNode(CJMP_ArkUI_NodeHandle node, CJMP_ArkUI_GestureRecognizer* recognizer);

CJMP_ArkUI_GestureRecognizerType GetGestureType(CJMP_ArkUI_GestureRecognizer* recognizer);

CJMP_ArkUI_GestureRecognizer* CreateGroupGesture(CJMP_ArkUI_GroupGestureMode gestureMode);

int32_t AddChildGesture(CJMP_ArkUI_GestureRecognizer* group, CJMP_ArkUI_GestureRecognizer* child);

int32_t RemoveChildGesture(CJMP_ArkUI_GestureRecognizer* group, CJMP_ArkUI_GestureRecognizer* child);

void HandleGestureEvent(CJMP_ArkUINodeEvent* event);

int32_t SetGestureInterrupterToNode(
    CJMP_ArkUI_NodeHandle node, CJMP_ArkUI_GestureInterruptResult (*interrupter)(CJMP_ArkUI_GestureInterruptInfo* info));

int32_t SetInnerGestureParallelTo(CJMP_ArkUI_NodeHandle node, void* userData,
    CJMP_ArkUI_GestureRecognizer* (*parallelInnerGesture)(CJMP_ArkUI_ParallelInnerGestureEvent* event));

}; // namespace OHOS::Ace::GestureModel
#endif
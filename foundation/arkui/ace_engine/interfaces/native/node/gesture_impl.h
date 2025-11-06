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
#ifndef ARKUI_NATIVE_GESTTURE_IMPL_H
#define ARKUI_NATIVE_GESTTURE_IMPL_H

#include <cstdint>

#include "native_gesture.h"
#include "native_node.h"
#include "native_type.h"

namespace Keels::Ace::GestureModel {

Keels_ArkUI_GestureRecognizer* CreateTapGesture(int32_t count, int32_t fingers);

Keels_ArkUI_GestureRecognizer* CreateTapGestureWithDistanceThreshold(
    int32_t count, int32_t fingers, double distanceThreshold);

Keels_ArkUI_GestureRecognizer* CreateLongPressGesture(int32_t fingers, bool repeatResult, int32_t duration);

Keels_ArkUI_GestureRecognizer* CreatePanGesture(int32_t fingersNum, Keels_ArkUI_GestureDirectionMask mask, double distanceNum);

Keels_ArkUI_GestureRecognizer* CreatePinchGesture(int32_t fingersNum, double distanceNum);

Keels_ArkUI_GestureRecognizer* CreateRotationGesture(int32_t fingersNum, double angleNum);

Keels_ArkUI_GestureRecognizer* CreateSwipeGesture(int32_t fingersNum, Keels_ArkUI_GestureDirectionMask directions, double speedNum);

void DisposeGesture(Keels_ArkUI_GestureRecognizer* recognizer);

int32_t SetGestureEventTarget(Keels_ArkUI_GestureRecognizer* recognizer, Keels_ArkUI_GestureEventActionTypeMask mask,
    void* extraParam, void (*targetReceiver)(Keels_ArkUI_GestureEvent* event, void* extraParam));

int32_t AddGestureToNode(Keels_ArkUI_NodeHandle node, Keels_ArkUI_GestureRecognizer* recognizer, Keels_ArkUI_GesturePriority priorityNum,
    Keels_ArkUI_GestureMask mask);

int32_t RemoveGestureFromNode(Keels_ArkUI_NodeHandle node, Keels_ArkUI_GestureRecognizer* recognizer);

Keels_ArkUI_GestureRecognizerType GetGestureType(Keels_ArkUI_GestureRecognizer* recognizer);

Keels_ArkUI_GestureRecognizer* CreateGroupGesture(Keels_ArkUI_GroupGestureMode gestureMode);

int32_t AddChildGesture(Keels_ArkUI_GestureRecognizer* group, Keels_ArkUI_GestureRecognizer* child);

int32_t RemoveChildGesture(Keels_ArkUI_GestureRecognizer* group, Keels_ArkUI_GestureRecognizer* child);

void HandleGestureEvent(ArkUINodeEvent* event);

int32_t SetGestureInterrupterToNode(
    Keels_ArkUI_NodeHandle node, Keels_ArkUI_GestureInterruptResult (*interrupter)(Keels_ArkUI_GestureInterruptInfo* info));

int32_t SetInnerGestureParallelTo(Keels_ArkUI_NodeHandle node, void* userData,
    Keels_ArkUI_GestureRecognizer* (*parallelInnerGesture)(Keels_ArkUI_ParallelInnerGestureEvent* event));

}; // namespace Keels::Ace::GestureModel
#endif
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

#include <cstdint>

#include "native_gesture.h"
#include "native_node.h"
#include "native_type.h"
#include "node_model.h"
#include "gesture_impl.h"

#include "base/utils/utils.h"
#include "core/gestures/gesture_event.h"
#include "frameworks/core/interfaces/arkoala/arkoala_api.h"
#include "interfaces/native/event/ui_input_event_impl.h"

#ifdef __cplusplus
extern "C" {
#endif

struct Keels_ArkUI_GestureRecognizer {
    int32_t type = -1;
    ArkUIGesture* gesture = nullptr;
    void* extraData = nullptr;
    void* attachNode = nullptr;
    bool capi = true;
    void* recognizer = nullptr;
    ArkUIGestureEventTargetInfo targetInfo = {};
};

struct Keels_ArkUI_GestureEventTargetInfo {
    void* uiNode = nullptr;
};

#ifdef __cplusplus
};

// the Keels_ArkUI_GestureEvent struct actually same as ArkUIAPIEventGestureAsyncEvent;
struct Keels_ArkUI_GestureEvent {
    ArkUIAPIEventGestureAsyncEvent eventData;
    void* attachNode;
};

struct Keels_ArkUI_GestureInterruptInfo {
    ArkUIGestureInterruptInfo interruptData;
};

struct Keels_ArkUI_ParallelInnerGestureEvent {
    ArkUIGestureRecognizer* current = nullptr;
    ArkUIGestureRecognizer** responseLinkRecognizer = nullptr;
    void* userData = nullptr;
    int32_t count;
};

#endif

Keels_ArkUI_GestureEventActionType Keels_ArkUI_GestureEvent_GetActionType(const Keels_ArkUI_GestureEvent* event)
{
    Keels_ArkUI_GestureEventActionType ret;
    switch (event->eventData.subKind) {
        case ON_ACTION:
        case ON_ACTION_START:
            ret = KEELS_GESTURE_EVENT_ACTION_ACCEPT;
            break;
        case ON_ACTION_UPDATE:
            ret = KEELS_GESTURE_EVENT_ACTION_UPDATE;
            break;
        case ON_ACTION_END:
            ret = KEELS_GESTURE_EVENT_ACTION_END;
            break;
        case ON_ACTION_CANCEL:
            ret = KEELS_GESTURE_EVENT_ACTION_CANCEL;
            break;
        default:
            ret = KEELS_GESTURE_EVENT_ACTION_ACCEPT;
            break;
    }
    return ret;
}

const Keels_ArkUI_UIInputEvent* Keels_ArkUI_GestureEvent_GetRawInputEvent(const Keels_ArkUI_GestureEvent* event)
{
    if (!event) {
        return nullptr;
    }
    return reinterpret_cast<Keels_ArkUI_UIInputEvent*>(event->eventData.rawPointerEvent);
}

int32_t Keels_ArkUI_LongPress_GetRepeatCount(const Keels_ArkUI_GestureEvent* event)
{
    return event->eventData.repeat;
}

float Keels_ArkUI_PanGesture_GetVelocity(const Keels_ArkUI_GestureEvent* event)
{
    return event->eventData.velocity;
}

float Keels_ArkUI_PanGesture_GetVelocityX(const Keels_ArkUI_GestureEvent* event)
{
    return event->eventData.velocityX;
}

float Keels_ArkUI_PanGesture_GetVelocityY(const Keels_ArkUI_GestureEvent* event)
{
    return event->eventData.velocityY;
}

float Keels_ArkUI_PanGesture_GetOffsetX(const Keels_ArkUI_GestureEvent* event)
{
    return event->eventData.x;
}

float Keels_ArkUI_PanGesture_GetOffsetY(const Keels_ArkUI_GestureEvent* event)
{
    return event->eventData.y;
}

float Keels_ArkUI_SwipeGesture_GetAngle(const Keels_ArkUI_GestureEvent* event)
{
    return event->eventData.angle;
}

float Keels_ArkUI_SwipeGesture_GetVelocity(const Keels_ArkUI_GestureEvent* event)
{
    return event->eventData.speed;
}

float Keels_ArkUI_RotationGesture_GetAngle(const Keels_ArkUI_GestureEvent* event)
{
    return event->eventData.angle;
}

float Keels_ArkUI_PinchGesture_GetScale(const Keels_ArkUI_GestureEvent* event)
{
    return event->eventData.scale;
}

float Keels_ArkUI_PinchGesture_GetCenterX(const Keels_ArkUI_GestureEvent* event)
{
    return event->eventData.pinchCenterX;
}

float Keels_ArkUI_PinchGesture_GetCenterY(const Keels_ArkUI_GestureEvent* event)
{
    return event->eventData.pinchCenterY;
}

Keels_ArkUI_NodeHandle Keels_ArkUI_GestureEvent_GetNode(const Keels_ArkUI_GestureEvent* event)
{
    if (!event) {
        return nullptr;
    }
    return reinterpret_cast<Keels_ArkUI_NodeHandle>(event->attachNode);
}

bool Keels_ArkUI_GestureInterruptInfo_GetSystemFlag(const Keels_ArkUI_GestureInterruptInfo* event)
{
    return event->interruptData.isSystemGesture;
}

Keels_ArkUI_GestureRecognizer* Keels_ArkUI_GestureInterruptInfo_GetRecognizer(const Keels_ArkUI_GestureInterruptInfo* event)
{
    return reinterpret_cast<Keels_ArkUI_GestureRecognizer*>(event->interruptData.userData);
}

Keels_ArkUI_GestureEvent* Keels_ArkUI_GestureInterruptInfo_GetGestureEvent(const Keels_ArkUI_GestureInterruptInfo* event)
{
    CHECK_NULL_RETURN(event, nullptr);
    Keels_ArkUI_GestureEvent* gestureEvent = reinterpret_cast<Keels_ArkUI_GestureEvent*>(event->interruptData.gestureEvent);
    CHECK_NULL_RETURN(gestureEvent, nullptr);

    Keels_ArkUI_UIInputEvent* uiEvent = reinterpret_cast<Keels_ArkUI_UIInputEvent*>(event->interruptData.inputEvent);
    gestureEvent->eventData.rawPointerEvent = uiEvent;

    auto* gestureRecognizer = reinterpret_cast<Keels_ArkUI_GestureRecognizer*>(event->interruptData.userData);
    CHECK_NULL_RETURN(gestureRecognizer, nullptr);
    gestureEvent->attachNode = gestureRecognizer->attachNode;
    return gestureEvent;
}

int32_t Keels_ArkUI_GestureInterruptInfo_GetSystemRecognizerType(const Keels_ArkUI_GestureInterruptInfo* event)
{
    if (event->interruptData.isSystemGesture) {
        return event->interruptData.systemRecognizerType;
    }
    return -1;
}

int32_t Keels_ArkUI_GetResponseRecognizersFromInterruptInfo(
    const Keels_ArkUI_GestureInterruptInfo* event, Keels_ArkUI_GestureRecognizerHandleArray* responseChain, int32_t* count)
{
    CHECK_NULL_RETURN(responseChain, KEELS_ARKUI_ERROR_CODE_PARAM_INVALID);
    CHECK_NULL_RETURN(count, KEELS_ARKUI_ERROR_CODE_PARAM_INVALID);
    *responseChain = reinterpret_cast<Keels_ArkUI_GestureRecognizer**>(event->interruptData.responseLinkRecognizer);
    *count = event->interruptData.count;
    return 0;
}

int32_t Keels_ArkUI_SetGestureRecognizerEnabled(Keels_ArkUI_GestureRecognizer* recognizer, bool enabled)
{
    auto* gestureRecognizer = reinterpret_cast<ArkUIGestureRecognizer*>(recognizer);
    if (!gestureRecognizer) {
        return KEELS_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    return Keels::Ace::NodeModel::GetFullImpl()->getNodeModifiers()->getGestureModifier()->setGestureRecognizerEnabled(
        gestureRecognizer, enabled);
}

bool Keels_ArkUI_GetGestureRecognizerEnabled(Keels_ArkUI_GestureRecognizer* recognizer)
{
    auto* gestureRecognizer = reinterpret_cast<ArkUIGestureRecognizer*>(recognizer);
    if (!gestureRecognizer) {
        return false;
    }
    return Keels::Ace::NodeModel::GetFullImpl()->getNodeModifiers()->getGestureModifier()->getGestureRecognizerEnabled(
        gestureRecognizer);
}

int32_t Keels_ArkUI_GetGestureRecognizerState(Keels_ArkUI_GestureRecognizer* recognizer, Keels_ArkUI_GestureRecognizerState* state)
{
    auto* gestureRecognizer = reinterpret_cast<ArkUIGestureRecognizer*>(recognizer);
    if (!gestureRecognizer) {
        return KEELS_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    ArkUIGestureRecognizerState recognizerState;
    auto result =
        Keels::Ace::NodeModel::GetFullImpl()->getNodeModifiers()->getGestureModifier()->getGestureRecognizerState(
            gestureRecognizer, &recognizerState);
    *state = static_cast<Keels_ArkUI_GestureRecognizerState>(recognizerState);
    return result;
}

int32_t Keels_ArkUI_GetGestureEventTargetInfo(Keels_ArkUI_GestureRecognizer* recognizer, Keels_ArkUI_GestureEventTargetInfo** info)
{
    auto* gestureRecognizer = reinterpret_cast<ArkUIGestureRecognizer*>(recognizer);
    if (!gestureRecognizer) {
        return KEELS_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    *info = reinterpret_cast<Keels_ArkUI_GestureEventTargetInfo*>(&gestureRecognizer->targetInfo);
    return 0;
}

int32_t Keels_ArkUI_GestureEventTargetInfo_IsScrollBegin(Keels_ArkUI_GestureEventTargetInfo* info, bool* ret)
{
    auto* targetInfo = reinterpret_cast<ArkUIGestureEventTargetInfo*>(info);
    if (!targetInfo) {
        return KEELS_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    return Keels::Ace::NodeModel::GetFullImpl()
        ->getNodeModifiers()
        ->getGestureModifier()
        ->gestureEventTargetInfoIsScrollBegin(targetInfo, ret);
}

int32_t Keels_ArkUI_GestureEventTargetInfo_IsScrollEnd(Keels_ArkUI_GestureEventTargetInfo* info, bool* ret)
{
    auto* targetInfo = reinterpret_cast<ArkUIGestureEventTargetInfo*>(info);
    if (!targetInfo) {
        return KEELS_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    return Keels::Ace::NodeModel::GetFullImpl()
        ->getNodeModifiers()
        ->getGestureModifier()
        ->gestureEventTargetInfoIsScrollEnd(targetInfo, ret);
}

int32_t Keels_ArkUI_GetPanGestureDirectionMask(
    Keels_ArkUI_GestureRecognizer* recognizer, Keels_ArkUI_GestureDirectionMask* directionMask)
{
    auto* gestureRecognizer = reinterpret_cast<ArkUIGestureRecognizer*>(recognizer);
    if (!gestureRecognizer) {
        return KEELS_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    ArkUIGestureDirection direction = ArkUIGestureDirection::ArkUI_GESTURE_DIRECTION_ALL;
    auto result =
        Keels::Ace::NodeModel::GetFullImpl()->getNodeModifiers()->getGestureModifier()->getPanGestureDirectionMask(
            gestureRecognizer, &direction);
    *directionMask = static_cast<Keels_ArkUI_GestureDirectionMask>(direction);
    return result;
}

bool Keels_ArkUI_IsBuiltInGesture(Keels_ArkUI_GestureRecognizer* recognizer)
{
    auto* gestureRecognizer = reinterpret_cast<ArkUIGestureRecognizer*>(recognizer);
    if (!gestureRecognizer) {
        return false;
    }
    return Keels::Ace::NodeModel::GetFullImpl()->getNodeModifiers()->getGestureModifier()->isBuiltInGesture(
        gestureRecognizer);
}

int32_t Keels_ArkUI_GetGestureTag(Keels_ArkUI_GestureRecognizer* recognizer, char* buffer, int32_t bufferSize, int32_t* result)
{
    auto* gestureRecognizer = reinterpret_cast<ArkUIGestureRecognizer*>(recognizer);
    if (!gestureRecognizer) {
        return KEELS_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    return Keels::Ace::NodeModel::GetFullImpl()->getNodeModifiers()->getGestureModifier()->getGestureTag(
        gestureRecognizer, buffer, bufferSize, result);
}

int32_t Keels_ArkUI_GetGestureBindNodeId(Keels_ArkUI_GestureRecognizer* recognizer, char* nodeId, int32_t size, int32_t* result)
{
    auto* gestureRecognizer = reinterpret_cast<ArkUIGestureRecognizer*>(recognizer);
    if (!gestureRecognizer) {
        return KEELS_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    return Keels::Ace::NodeModel::GetFullImpl()->getNodeModifiers()->getGestureModifier()->getGestureBindNodeId(
        gestureRecognizer, nodeId, size, result);
}

bool Keels_ArkUI_IsGestureRecognizerValid(Keels_ArkUI_GestureRecognizer* recognizer)
{
    auto* gestureRecognizer = reinterpret_cast<ArkUIGestureRecognizer*>(recognizer);
    if (!gestureRecognizer) {
        return false;
    }
    return Keels::Ace::NodeModel::GetFullImpl()->getNodeModifiers()->getGestureModifier()->isGestureRecognizerValid(
        gestureRecognizer);
}

void* Keels_ArkUI_ParallelInnerGestureEvent_GetUserData(Keels_ArkUI_ParallelInnerGestureEvent* event)
{
    return event->userData;
}

Keels_ArkUI_GestureRecognizer* Keels_ArkUI_ParallelInnerGestureEvent_GetCurrentRecognizer(Keels_ArkUI_ParallelInnerGestureEvent* event)
{
    return reinterpret_cast<Keels_ArkUI_GestureRecognizer*>(event->current);
}

int32_t Keels_ArkUI_ParallelInnerGestureEvent_GetConflictRecognizers(
    Keels_ArkUI_ParallelInnerGestureEvent* event, Keels_ArkUI_GestureRecognizerHandleArray* array, int32_t* size)
{
    CHECK_NULL_RETURN(array, KEELS_ARKUI_ERROR_CODE_PARAM_INVALID);
    CHECK_NULL_RETURN(size, KEELS_ARKUI_ERROR_CODE_PARAM_INVALID);
    *array = reinterpret_cast<Keels_ArkUI_GestureRecognizer**>(event->responseLinkRecognizer);
    *size = event->count;
    return 0;
}

int32_t Keels_ArkUI_SetArkUIGestureRecognizerDisposeNotify(
    Keels_ArkUI_GestureRecognizer* recognizer, Keels_ArkUI_GestureRecognizerDisposeNotifyCallback callback, void* userData)
{
    auto* gestureRecognizer = reinterpret_cast<ArkUIGestureRecognizer*>(recognizer);
    if (!gestureRecognizer || gestureRecognizer->capi) {
        return KEELS_ARKUI_ERROR_CODE_PARAM_INVALID;
    }
    auto disposeCallback = reinterpret_cast<void (*)(ArkUIGestureRecognizer * recognizer, void* userData)>(callback);
    Keels::Ace::NodeModel::GetFullImpl()
        ->getNodeModifiers()
        ->getGestureModifier()
        ->setArkUIGestureRecognizerDisposeNotify(gestureRecognizer, userData, disposeCallback);
    return 0;
}

namespace Keels::Ace::GestureModel {

constexpr int32_t DEFAULT_PAN_FINGERS = 1;
constexpr int32_t MAX_PAN_FINGERS = 10;
constexpr double DEFAULT_PINCH_DISTANCE = 5.0f;
constexpr double DEFAULT_SWIPE_SPEED = 100.0f;

struct GestureInnerData {
    void (*targetReceiver)(Keels_ArkUI_GestureEvent* event, void* extraParam);
    void* extraParam;
    void* gesture;
};

Keels_ArkUI_GestureRecognizer* CreatePanGesture(int32_t fingersNum, Keels_ArkUI_GestureDirectionMask mask, double distanceNum)
{
    int32_t fingers = DEFAULT_PAN_FINGERS;
    if (fingersNum < DEFAULT_PAN_FINGERS || fingersNum > MAX_PAN_FINGERS) {
        fingers = DEFAULT_PAN_FINGERS;
    } else {
        fingers = fingersNum;
    }

    auto* ndkGesture = new Keels_ArkUI_GestureRecognizer { KEELS_PAN_GESTURE, nullptr, nullptr };
    auto* gesture = Keels::Ace::NodeModel::GetFullImpl()->getNodeModifiers()->getGestureModifier()->createPanGesture(
        fingers, mask, distanceNum, ndkGesture);
    ndkGesture->gesture = gesture;
    return ndkGesture;
}

Keels_ArkUI_GestureRecognizer* CreateTapGesture(int32_t count, int32_t fingers)
{

    auto* ndkGesture = new Keels_ArkUI_GestureRecognizer { KEELS_TAP_GESTURE, nullptr, nullptr, nullptr };
    auto* gesture = Keels::Ace::NodeModel::GetFullImpl()->getNodeModifiers()->getGestureModifier()->createTapGesture(
        count, fingers, ndkGesture);
    ndkGesture->gesture = gesture;
    return ndkGesture;
}

Keels_ArkUI_GestureRecognizer* CreateTapGestureWithDistanceThreshold(int32_t count, int32_t fingers, double distanceThreshold)
{

    auto* ndkGesture = new Keels_ArkUI_GestureRecognizer { KEELS_TAP_GESTURE, nullptr, nullptr, nullptr };
    auto* gesture = Keels::Ace::NodeModel::GetFullImpl()
                        ->getNodeModifiers()
                        ->getGestureModifier()
                        ->createTapGestureWithDistanceThreshold(count, fingers, distanceThreshold, ndkGesture);
    ndkGesture->gesture = gesture;
    return ndkGesture;
}

Keels_ArkUI_GestureRecognizer* CreateLongPressGesture(int32_t fingers, bool repeatResult, int32_t duration)
{
    auto* ndkGesture = new Keels_ArkUI_GestureRecognizer { KEELS_LONG_PRESS_GESTURE, nullptr, nullptr, nullptr };
    auto* gesture =
        Keels::Ace::NodeModel::GetFullImpl()->getNodeModifiers()->getGestureModifier()->createLongPressGesture(
            fingers, repeatResult, duration, ndkGesture);
    ndkGesture->gesture = gesture;
    return ndkGesture;
}

Keels_ArkUI_GestureRecognizer* CreatePinchGesture(int32_t fingers, double distance)
{
    if (LessOrEqual(distance, 0.0f)) {
        distance = DEFAULT_PINCH_DISTANCE;
    }

    double distanceNum = Keels::Ace::NodeModel::GetFullImpl()->getBasicAPI()->convertLengthMetricsUnit(
        distance, static_cast<int32_t>(KEELS_ARKUI_LENGTH_METRIC_UNIT_PX), static_cast<int32_t>(KEELS_ARKUI_LENGTH_METRIC_UNIT_VP));
    auto* ndkGesture = new Keels_ArkUI_GestureRecognizer { KEELS_PINCH_GESTURE, nullptr, nullptr, nullptr };
    auto* gesture = Keels::Ace::NodeModel::GetFullImpl()->getNodeModifiers()->getGestureModifier()->createPinchGesture(
        fingers, distanceNum, ndkGesture);
    ndkGesture->gesture = gesture;
    return ndkGesture;
}

Keels_ArkUI_GestureRecognizer* CreateRotationGesture(int32_t fingers, double angle)
{
    auto* ndkGesture = new Keels_ArkUI_GestureRecognizer { KEELS_ROTATION_GESTURE, nullptr, nullptr, nullptr };
    auto* gesture =
        Keels::Ace::NodeModel::GetFullImpl()->getNodeModifiers()->getGestureModifier()->createRotationGesture(
            fingers, angle, ndkGesture);
    ndkGesture->gesture = gesture;
    return ndkGesture;
}

Keels_ArkUI_GestureRecognizer* CreateSwipeGesture(int32_t fingers, Keels_ArkUI_GestureDirectionMask directions, double speed)
{
    if (LessOrEqual(speed, 0.0f)) {
        speed = DEFAULT_SWIPE_SPEED;
    }
    double speedNum = Keels::Ace::NodeModel::GetFullImpl()->getBasicAPI()->convertLengthMetricsUnit(
        speed, static_cast<int32_t>(KEELS_ARKUI_LENGTH_METRIC_UNIT_PX), static_cast<int32_t>(KEELS_ARKUI_LENGTH_METRIC_UNIT_VP));
    auto* ndkGesture = new Keels_ArkUI_GestureRecognizer { KEELS_SWIPE_GESTURE, nullptr, nullptr, nullptr };
    auto* gesture = Keels::Ace::NodeModel::GetFullImpl()->getNodeModifiers()->getGestureModifier()->createSwipeGesture(
        fingers, directions, speedNum, ndkGesture);
    ndkGesture->gesture = gesture;
    return ndkGesture;
}

void DisposeGesture(Keels_ArkUI_GestureRecognizer* recognizer)
{
    Keels::Ace::NodeModel::GetFullImpl()->getNodeModifiers()->getGestureModifier()->dispose(recognizer->gesture);
    delete reinterpret_cast<GestureInnerData*>(recognizer->extraData);
    recognizer->extraData = nullptr;
    delete recognizer;
    recognizer = nullptr;
}

int32_t SetGestureEventTarget(Keels_ArkUI_GestureRecognizer* recognizer, Keels_ArkUI_GestureEventActionTypeMask mask,
    void* extraParam, void (*targetReceiver)(Keels_ArkUI_GestureEvent* event, void* extraParam))
{
    // 手势事件通过通用的异步事件接口进行处理。(HandleGestureEvent)
    // 把回调函数和上下文都封装到内部结构体中。
    if (recognizer->extraData) {
        delete reinterpret_cast<GestureInnerData*>(recognizer->extraData);
        recognizer->extraData = nullptr;
    }
    recognizer->extraData = new GestureInnerData { targetReceiver, extraParam, recognizer };
    Keels::Ace::NodeModel::GetFullImpl()->getNodeModifiers()->getGestureModifier()->registerGestureEvent(
        recognizer->gesture, mask, recognizer->extraData);
    return 0;
}

int32_t AddGestureToNode(Keels_ArkUI_NodeHandle node, Keels_ArkUI_GestureRecognizer* recognizer, Keels_ArkUI_GesturePriority priorityNum,
    Keels_ArkUI_GestureMask mask)
{
    recognizer->attachNode = node;
    Keels::Ace::NodeModel::GetFullImpl()->getNodeModifiers()->getGestureModifier()->addGestureToNode(
        node->uiNodeHandle, recognizer->gesture, priorityNum, mask);
    recognizer->targetInfo.uiNode = reinterpret_cast<void*>(node->uiNodeHandle);
    return 0;
}

int32_t RemoveGestureFromNode(Keels_ArkUI_NodeHandle node, Keels_ArkUI_GestureRecognizer* recognizer)
{
    Keels::Ace::NodeModel::GetFullImpl()->getNodeModifiers()->getGestureModifier()->removeGestureFromNode(
        node->uiNodeHandle, recognizer->gesture);
    recognizer->targetInfo.uiNode = nullptr;
    return 0;
}

Keels_ArkUI_GestureRecognizerType GetGestureType(Keels_ArkUI_GestureRecognizer* recognizer)
{
    return static_cast<Keels_ArkUI_GestureRecognizerType>(recognizer->type);
}

Keels_ArkUI_GestureRecognizer* CreateGroupGesture(Keels_ArkUI_GroupGestureMode gestureMode)
{
    auto* gesture =
        Keels::Ace::NodeModel::GetFullImpl()->getNodeModifiers()->getGestureModifier()->createGestureGroup(gestureMode);
    return new Keels_ArkUI_GestureRecognizer { KEELS_GROUP_GESTURE, gesture, nullptr };
}

int32_t AddChildGesture(Keels_ArkUI_GestureRecognizer* group, Keels_ArkUI_GestureRecognizer* child)
{
    Keels::Ace::NodeModel::GetFullImpl()->getNodeModifiers()->getGestureModifier()->addGestureToGestureGroup(
        group->gesture, child->gesture);
    return 0;
}

int32_t RemoveChildGesture(Keels_ArkUI_GestureRecognizer* group, Keels_ArkUI_GestureRecognizer* child)
{
    Keels::Ace::NodeModel::GetFullImpl()->getNodeModifiers()->getGestureModifier()->removeGestureFromGestureGroup(
        group->gesture, child->gesture);
    return 0;
}

void HandleGestureEvent(ArkUINodeEvent* event)
{
    if (event == nullptr) {
        return;
    }
    auto* extraData = reinterpret_cast<GestureInnerData*>(event->extraParam);
    if (extraData == nullptr) {
        return;
    }
    Keels_ArkUI_GestureEvent* gestureEvent = reinterpret_cast<Keels_ArkUI_GestureEvent*>(&event->gestureAsyncEvent);
    if (gestureEvent == nullptr || extraData->targetReceiver == nullptr) {
        return;
    }
    Keels_ArkUI_UIInputEvent uiEvent;
    if (gestureEvent->eventData.source == static_cast<int32_t>(KEELS_UI_INPUT_EVENTT_SOURCE_TYPE_MOUSE)) {
        uiEvent.eventTypeId = C_MOUSE_EVENT_ID;
        uiEvent.inputType = KEELS_ARKUI_UIINPUTEVENT_TYPE_MOUSE;
    } else {
        uiEvent.eventTypeId = C_TOUCH_EVENT_ID;
        uiEvent.inputType = KEELS_ARKUI_UIINPUTEVENT_TYPE_TOUCH;
    }
    uiEvent.inputEvent = gestureEvent->eventData.rawPointerEvent;
    gestureEvent->eventData.rawPointerEvent = &uiEvent;
    if (extraData->gesture) {
        Keels_ArkUI_GestureRecognizer* recognizer = reinterpret_cast<Keels_ArkUI_GestureRecognizer*>(extraData->gesture);
        gestureEvent->attachNode = recognizer->attachNode;
    }
    extraData->targetReceiver(gestureEvent, extraData->extraParam);
}

int32_t SetGestureInterrupterToNode(
    Keels_ArkUI_NodeHandle node, Keels_ArkUI_GestureInterruptResult (*interrupter)(Keels_ArkUI_GestureInterruptInfo* info))
{
    auto callback = reinterpret_cast<int32_t (*)(ArkUIGestureInterruptInfo*)>(interrupter);
    Keels::Ace::NodeModel::GetFullImpl()->getNodeModifiers()->getGestureModifier()->setGestureInterrupterToNode(
        node->uiNodeHandle, callback);
    return 0;
}

int32_t SetInnerGestureParallelTo(Keels_ArkUI_NodeHandle node, void* userData,
    Keels_ArkUI_GestureRecognizer* (*parallelInnerGesture)(Keels_ArkUI_ParallelInnerGestureEvent* event))
{
    auto callback =
        reinterpret_cast<ArkUIGestureRecognizer* (*)(ArkUIParallelInnerGestureEvent * current)>(parallelInnerGesture);
    Keels::Ace::NodeModel::GetFullImpl()->getNodeModifiers()->getGestureModifier()->setInnerGestureParallelTo(
        node->uiNodeHandle, userData, callback);
    return 0;
}

}; // namespace Keels::Ace::GestureModel
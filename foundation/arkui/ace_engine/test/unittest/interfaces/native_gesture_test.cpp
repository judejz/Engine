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

#include "gtest/gtest.h"
#include "native_interface.h"
#include "native_gesture.h"
#include "event_converter.h"
#include "native_node.h"
#include "native_type.h"

using namespace testing;
using namespace testing::ext;

class NativeGestureTest : public testing::Test {
public:
    static void SetUpTestCase() {};
    static void TearDownTestCase() {};
};

/**
 * @tc.name: NativeGestureTest001
 * @tc.desc: Test createTapGesture function.
 * @tc.type: FUNC
 */
HWTEST_F(NativeGestureTest, NativeGestureTest001, TestSize.Level1)
{
    auto gestureAPI = reinterpret_cast<Keels_ArkUI_NativeGestureAPI_1*>(
        Keels_ArkUI_QueryModuleInterfaceByName(KEELS_ARKUI_NATIVE_GESTURE, "Keels_ArkUI_NativeGestureAPI_1"));
    auto nodeAPI = reinterpret_cast<Keels_ArkUI_NativeNodeAPI_1*>(
        Keels_ArkUI_QueryModuleInterfaceByName(KEELS_ARKUI_NATIVE_NODE, "Keels_ArkUI_NativeNodeAPI_1"));
    auto gestureNode = nodeAPI->createNode(KEELS_ARKUI_NODE_STACK);
    auto group = gestureAPI->createGroupGesture(KEELS_EXCLUSIVE_GROUP);
    auto tapGesture = gestureAPI->createTapGesture(1, 1);
    auto tapGesture1 = gestureAPI->createTapGesture(0, 11);
    auto longPressGesture = gestureAPI->createLongPressGesture(1, true, 500);
    auto panGesture = gestureAPI->createPanGesture(1, KEELS_GESTURE_DIRECTION_DOWN, 5);
    auto swipeGesture = gestureAPI->createSwipeGesture(1, 1, 5);
    auto pinchGesture = gestureAPI->createPinchGesture(2, 20);
    auto rotateGesture = gestureAPI->createRotationGesture(2, 90);
    gestureAPI->addChildGesture(group, tapGesture);
    gestureAPI->addChildGesture(group, tapGesture1);
    gestureAPI->addChildGesture(group, longPressGesture);
    auto onActionCallBack = [](Keels_ArkUI_GestureEvent* event, void* extraParam) {};
    gestureAPI->setGestureEventTarget(longPressGesture, KEELS_GESTURE_EVENT_ACTION_ACCEPT, gestureNode, onActionCallBack);
    auto onInterruptCallback = [](Keels_ArkUI_GestureInterruptInfo* info) -> Keels_ArkUI_GestureInterruptResult {
        return KEELS_GESTURE_INTERRUPT_RESULT_REJECT;
    };
    gestureAPI->setGestureInterrupterToNode(gestureNode, onInterruptCallback);
    auto ret = gestureAPI->addGestureToNode(gestureNode, group, PRIORITY, KEELS_NORMAL_GESTURE_MASK);
    EXPECT_EQ(ret, 0);
    gestureAPI->removeGestureFromNode(gestureNode, group);
    gestureAPI->removeChildGesture(group, tapGesture);
    gestureAPI->removeChildGesture(group, tapGesture1);
    gestureAPI->removeChildGesture(group, longPressGesture);
    gestureAPI->dispose(tapGesture);
    gestureAPI->dispose(longPressGesture);
    gestureAPI->dispose(panGesture);
    gestureAPI->dispose(swipeGesture);
    gestureAPI->dispose(pinchGesture);
    gestureAPI->dispose(rotateGesture);
}

/**
 * @tc.name: NativeGestureTest002
 * @tc.desc: Test createTapGesture function.
 * @tc.type: FUNC
 */
HWTEST_F(NativeGestureTest, NativeGestureTest002, TestSize.Level1)
{
    auto gestureAPI = reinterpret_cast<Keels_ArkUI_NativeGestureAPI_1*>(
        Keels_ArkUI_QueryModuleInterfaceByName(KEELS_ARKUI_NATIVE_GESTURE, "Keels_ArkUI_NativeGestureAPI_1"));
    auto pinchGesture = gestureAPI->createPinchGesture(2, 0.0f);
    auto swipeGesture = gestureAPI->createSwipeGesture(1, 1, 0.0f);
    auto panGesture = gestureAPI->createPanGesture(0, KEELS_GESTURE_DIRECTION_DOWN, 5);
    gestureAPI->dispose(pinchGesture);
    gestureAPI->dispose(swipeGesture);
    gestureAPI->dispose(panGesture);
}

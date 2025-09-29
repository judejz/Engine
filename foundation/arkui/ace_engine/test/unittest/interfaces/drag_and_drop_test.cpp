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
#include <iostream>

#include "gtest/gtest.h"
#define private public
#define protected public
#include "drag_and_drop.h"
#include "event_converter.h"
#include "native_interface.h"
#include "native_node.h"
#include "native_type.h"
#include "node_model.h"
#include "test/mock/base/mock_task_executor.h"
#include "test/mock/core/common/mock_container.h"
#include "test/mock/core/common/mock_theme_manager.h"
#include "test/mock/core/pipeline/mock_pipeline_context.h"

using namespace testing;
using namespace testing::ext;
namespace Keels::Ace {
namespace {
const float WINDOW_X = 1.0f;
const float WINDOW_Y = 1.0f;
const float TOUCH_POINT_X = 1.0f;
const float TOUCH_POINT_Y = 1.0f;
const float PREVIEW_RECT_WIDTH = 1.0f;
const float PREVIEW_RECT_HEIGHT = 1.0f;
const float DISPLAY_X = 1.0f;
const float DISPLAY_Y = 1.0f;
const float VELOCITY_X = 1.0f;
const float VELOCITY_Y = 1.0f;
const float VELOCITY = 1.0f;
} // namespace
class DragAndDropTest : public testing::Test {
public:
    static void SetUpTestSuite()
    {
        NG::MockPipelineContext::SetUp();
        MockContainer::SetUp();
        MockContainer::Current()->pipelineContext_ = NG::MockPipelineContext::GetCurrent();
        MockContainer::Current()->taskExecutor_ = AceType::MakeRefPtr<MockTaskExecutor>();
        MockContainer::Current()->pipelineContext_->taskExecutor_ = MockContainer::Current()->taskExecutor_;
        auto themeManager = AceType::MakeRefPtr<MockThemeManager>();
        PipelineBase::GetCurrentContext()->SetThemeManager(themeManager);
    }
    static void TearDownTestSuite()
    {
        NG::MockPipelineContext::TearDown();
        MockContainer::TearDown();
    }
};

/**
 * @tc.name: DragAndDropTest001
 * @tc.desc: Test the DragAction for C-API.
 * @tc.type: FUNC
 */
HWTEST_F(DragAndDropTest, DragAndDropTest001, TestSize.Level1)
{
    /**
     * @tc.steps: step1.create dragAction.
     */
    auto nodeAPI = reinterpret_cast<Keels_ArkUI_NativeNodeAPI_1*>(
        Keels_ArkUI_QueryModuleInterfaceByName(KEELS_ARKUI_NATIVE_NODE, "Keels_ArkUI_NativeNodeAPI_1"));
    auto rootNode = nodeAPI->createNode(KEELS_ARKUI_NODE_STACK);
    auto rootFrameNode = reinterpret_cast<Keels_ArkUI_Node*>(rootNode);
    auto frameNode = reinterpret_cast<NG::FrameNode*>(rootFrameNode->uiNodeHandle);
    frameNode->context_ = NG::MockPipelineContext::GetCurrent().GetRawPtr();
    auto* dragAction = Keels_ArkUI_CreateDragActionWithNode(rootNode);
    EXPECT_NE(dragAction, nullptr);
    EXPECT_EQ(Keels_ArkUI_DragAction_SetPointerId(dragAction, 0), KEELS_ARKUI_ERROR_CODE_NO_ERROR);
    EXPECT_EQ(Keels_ArkUI_DragAction_SetTouchPointX(dragAction, 1.0), KEELS_ARKUI_ERROR_CODE_NO_ERROR);
    EXPECT_EQ(Keels_ArkUI_DragAction_SetTouchPointY(dragAction, 1.0), KEELS_ARKUI_ERROR_CODE_NO_ERROR);
    auto* interalDragAction = reinterpret_cast<ArkUIDragAction*>(dragAction);
    EXPECT_EQ(interalDragAction->pointerId, 0);
    EXPECT_EQ(interalDragAction->touchPointX, 1.0);
    EXPECT_EQ(interalDragAction->touchPointY, 1.0);
    Keels_ArkUI_DragAction_RegisterStatusListener(
        dragAction, nullptr, [](Keels_ArkUI_DragAndDropInfo* dragAndDropInfo, void* userData) -> void {
            EXPECT_NE(
                Keels_ArkUI_DragAndDropInfo_GetDragStatus(dragAndDropInfo), Keels_ArkUI_DragStatus::KEELS_ARKUI_DRAG_STATUS_UNKNOWN);
            EXPECT_NE(Keels_ArkUI_DragAndDropInfo_GetDragEvent(dragAndDropInfo), nullptr);
        });
    Keels_ArkUI_DragAction_UnregisterStatusListener(dragAction);
    EXPECT_EQ(Keels_ArkUI_StartDrag(dragAction), KEELS_ARKUI_ERROR_CODE_NO_ERROR);
    Keels_ArkUI_DragAction_Dispose(dragAction);
}

/**
 * @tc.name: DragAndDropTest002
 * @tc.desc: Test the DragAction for C-API.
 * @tc.type: FUNC
 */
HWTEST_F(DragAndDropTest, DragAndDropTest002, TestSize.Level1)
{
    /**
     * @tc.steps: step1.create dragAction.
     */
    auto uiContext = new Keels_ArkUI_Context({ .id = 1 });
    auto dragAction = Keels_ArkUI_CreateDragActionWithContext(uiContext);
    EXPECT_NE(dragAction, nullptr);
    EXPECT_EQ(Keels_ArkUI_DragAction_SetPointerId(dragAction, 0), KEELS_ARKUI_ERROR_CODE_NO_ERROR);
    EXPECT_EQ(Keels_ArkUI_DragAction_SetTouchPointX(dragAction, 1.0), KEELS_ARKUI_ERROR_CODE_NO_ERROR);
    EXPECT_EQ(Keels_ArkUI_DragAction_SetTouchPointY(dragAction, 1.0), KEELS_ARKUI_ERROR_CODE_NO_ERROR);
    auto* interalDragAction = reinterpret_cast<ArkUIDragAction*>(dragAction);
    EXPECT_EQ(interalDragAction->pointerId, 0);
    EXPECT_EQ(interalDragAction->touchPointX, 1.0);
    EXPECT_EQ(interalDragAction->touchPointY, 1.0);
    Keels_ArkUI_DragAction_RegisterStatusListener(
        dragAction, nullptr, [](Keels_ArkUI_DragAndDropInfo* dragAndDropInfo, void* userData) -> void {
            EXPECT_NE(
                Keels_ArkUI_DragAndDropInfo_GetDragStatus(dragAndDropInfo), Keels_ArkUI_DragStatus::KEELS_ARKUI_DRAG_STATUS_UNKNOWN);
            EXPECT_NE(Keels_ArkUI_DragAndDropInfo_GetDragEvent(dragAndDropInfo), nullptr);
        });
    Keels_ArkUI_DragAction_UnregisterStatusListener(dragAction);
    EXPECT_EQ(Keels_ArkUI_StartDrag(dragAction), KEELS_ARKUI_ERROR_CODE_NO_ERROR);
    Keels_ArkUI_DragAction_Dispose(dragAction);
}

/**
 * @tc.name: DragAndDropTest003
 * @tc.desc: test Keels_ArkUI_NodeEvent_GetDragEvent function;
 * @tc.type: FUNC
 */
HWTEST_F(DragAndDropTest, DragAndDropTest003, TestSize.Level1)
{
    Keels_ArkUI_NodeEvent event = { 0, -1 };
    auto eventType = Keels_ArkUI_NodeEvent_GetDragEvent(&event);
    EXPECT_EQ(eventType, nullptr);
}

/**
 * @tc.name: DragAndDropTest004
 * @tc.desc: test NodeDrag function;
 * @tc.type: FUNC
 */
HWTEST_F(DragAndDropTest, DragAndDropTest004, TestSize.Level1)
{
    /**
     * @tc.steps: step1.create FrameNode is not null, related function is called.
     */
    auto nodeAPI = reinterpret_cast<Keels_ArkUI_NativeNodeAPI_1*>(
        Keels_ArkUI_QueryModuleInterfaceByName(KEELS_ARKUI_NATIVE_NODE, "Keels_ArkUI_NativeNodeAPI_1"));
    auto textNode = new Keels_ArkUI_Node({ KEELS_ARKUI_NODE_TEXT, nullptr });
    auto areaNode = new Keels_ArkUI_Node({ KEELS_ARKUI_NODE_TEXT_AREA, nullptr });

    /**
     * @tc.expected: Return expected results.
     */
    EXPECT_EQ(nodeAPI->registerNodeEvent(textNode, KEELS_NODE_ON_PRE_DRAG, 0, nullptr), KEELS_ARKUI_ERROR_CODE_NO_ERROR);
    EXPECT_EQ(nodeAPI->registerNodeEvent(textNode, KEELS_NODE_ON_DRAG_START, 1, nullptr), KEELS_ARKUI_ERROR_CODE_NO_ERROR);
    EXPECT_EQ(nodeAPI->registerNodeEvent(textNode, KEELS_NODE_ON_DRAG_ENTER, 2, nullptr), KEELS_ARKUI_ERROR_CODE_NO_ERROR);
    EXPECT_EQ(nodeAPI->registerNodeEvent(textNode, KEELS_NODE_ON_DRAG_MOVE, 3, nullptr), KEELS_ARKUI_ERROR_CODE_NO_ERROR);
    EXPECT_EQ(nodeAPI->registerNodeEvent(textNode, KEELS_NODE_ON_DRAG_LEAVE, 4, nullptr), KEELS_ARKUI_ERROR_CODE_NO_ERROR);
    EXPECT_EQ(nodeAPI->registerNodeEvent(areaNode, KEELS_NODE_ON_DROP, 5, nullptr), KEELS_ARKUI_ERROR_CODE_NO_ERROR);
    EXPECT_EQ(nodeAPI->registerNodeEvent(textNode, KEELS_NODE_ON_DRAG_END, 6, nullptr), KEELS_ARKUI_ERROR_CODE_NO_ERROR);
}

/**
 * @tc.name: DragAndDropTest005
 * @tc.desc: Test the Keels_ArkUI_NodeEvent_GetPreDragStatus.
 * @tc.type: FUNC
 */
HWTEST_F(DragAndDropTest, DragAndDropTest005, TestSize.Level1)
{
    /**
     * @tc.steps: step1.create Keels_ArkUI_NodeEvent, related function is called.
     */
    Keels_ArkUI_NodeEvent nodeEvent;
    ArkUINodeEvent event;
    event.kind = ArkUIEventCategory::COMPONENT_ASYNC_EVENT;
    event.componentAsyncEvent.subKind = ON_PRE_DRAG;
    event.componentAsyncEvent.data[0].i32 =
        static_cast<ArkUI_Int32>(Keels::Ace::PreDragStatus::READY_TO_TRIGGER_DRAG_ACTION);
    nodeEvent.origin = &event;
    nodeEvent.category = NodeEventCategory::NODE_EVENT_CATEGORY_COMPONENT_EVENT;
    auto ret1 = Keels_ArkUI_NodeEvent_GetPreDragStatus(&nodeEvent);

    /**
     * @tc.steps: step2.set DragEvent is nullptr, related function is called.
     */
    auto ret2 = Keels_ArkUI_NodeEvent_GetPreDragStatus(nullptr);

    /**
     * @tc.steps: step3.set category to other type, related function is called.
     */
    nodeEvent.category = NodeEventCategory::NODE_EVENT_CATEGORY_INPUT_EVENT;
    auto ret3 = Keels_ArkUI_NodeEvent_GetPreDragStatus(&nodeEvent);

    /**
     * @tc.steps: step4.set origin to nullptr, related function is called.
     */
    nodeEvent.category = NodeEventCategory::NODE_EVENT_CATEGORY_COMPONENT_EVENT;
    nodeEvent.origin = nullptr;
    auto ret4 = Keels_ArkUI_NodeEvent_GetPreDragStatus(&nodeEvent);

    /**
     * @tc.expected: Return expected results.
     */
    EXPECT_EQ(ret1, Keels_ArkUI_PreDragStatus::KEELS_ARKUI_PRE_DRAG_STATUS_READY_TO_TRIGGER_DRAG);
    EXPECT_EQ(ret2, Keels_ArkUI_PreDragStatus::KEELS_ARKUI_PRE_DRAG_STATUS_UNKNOWN);
    EXPECT_EQ(ret3, Keels_ArkUI_PreDragStatus::KEELS_ARKUI_PRE_DRAG_STATUS_UNKNOWN);
    EXPECT_EQ(ret4, Keels_ArkUI_PreDragStatus::KEELS_ARKUI_PRE_DRAG_STATUS_UNKNOWN);
}

/**
 * @tc.name: DragAndDropTest006
 * @tc.desc: Test the Keels_ArkUI_DragEvent_DisableDefaultDropAnimation.
 * @tc.type: FUNC
 */
HWTEST_F(DragAndDropTest, DragAndDropTest006, TestSize.Level1)
{
    /**
     * @tc.steps: step1.create DragEvent, related function is called.
     */
    ArkUIDragEvent dragEvent;
    auto* drag_Event = reinterpret_cast<Keels_ArkUI_DragEvent*>(&dragEvent);
    auto ret1 = Keels_ArkUI_DragEvent_DisableDefaultDropAnimation(drag_Event, true);

    /**
     * @tc.steps: step2.set DragEvent is nullptr, related function is called.
     */
    auto ret2 = Keels_ArkUI_DragEvent_DisableDefaultDropAnimation(nullptr, false);

    /**
     * @tc.expected: Return expected results.
     */
    EXPECT_EQ(ret1, KEELS_ARKUI_ERROR_CODE_NO_ERROR);
    EXPECT_EQ(ret2, KEELS_ARKUI_ERROR_CODE_PARAM_INVALID);
    EXPECT_EQ(dragEvent.useCustomDropAnimation, true);
}

/**
 * @tc.name: DragAndDropTest007
 * @tc.desc: Test the Keels_ArkUI_SetNodeDraggable.
 * @tc.type: FUNC
 */
HWTEST_F(DragAndDropTest, DragAndDropTest007, TestSize.Level1)
{
    /**
     * @tc.steps: step1.create DragEvent, related function is called.
     */
    auto textNode = new Keels_ArkUI_Node({ KEELS_ARKUI_NODE_TEXT, nullptr });
    auto ret1 = Keels_ArkUI_SetNodeDraggable(textNode, true);

    /**
     * @tc.steps: step2.set DragEvent is nullptr, related function is called.
     */
    auto ret2 = Keels_ArkUI_SetNodeDraggable(nullptr, false);

    /**
     * @tc.expected: Return expected results.
     */
    EXPECT_EQ(ret1, KEELS_ARKUI_ERROR_CODE_NO_ERROR);
    EXPECT_EQ(ret2, KEELS_ARKUI_ERROR_CODE_PARAM_INVALID);
}

/**
 * @tc.name: DragAndDropTest008
 * @tc.desc: Test the Keels_ArkUI_CreateDragPreviewOption.
 * @tc.type: FUNC
 */
HWTEST_F(DragAndDropTest, DragAndDropTest008, TestSize.Level1)
{
    /**
     * @tc.steps: step1.create Keels_ArkUI_DragPreviewOption.
     * @tc.expected: Return expected results.
     */
    auto* dragPreviewOption = Keels_ArkUI_CreateDragPreviewOption();
    EXPECT_NE(dragPreviewOption, nullptr);

    /**
     * @tc.steps: step2.create Keels_ArkUI_DragPreviewOption.
     * @tc.expected: Return expected results.
     */
    Keels_ArkUI_DragPreviewOption_Dispose(dragPreviewOption);
    dragPreviewOption = nullptr;
    EXPECT_EQ(dragPreviewOption, nullptr);
}

/**
 * @tc.name: DragAndDropTest009
 * @tc.desc: Test the Keels_ArkUI_DragPreviewOption_SetScaleMode.
 * @tc.type: FUNC
 */
HWTEST_F(DragAndDropTest, DragAndDropTest009, TestSize.Level1)
{
    /**
     * @tc.steps: step1.create dragPreviewOption and set scaleMode.
     * @tc.expected: Return expected results.
     */
    auto* dragPreviewOption = Keels_ArkUI_CreateDragPreviewOption();
    auto ret1 = Keels_ArkUI_DragPreviewOption_SetScaleMode(
        dragPreviewOption, Keels_ArkUI_DragPreviewScaleMode::KEELS_ARKUI_DRAG_PREVIEW_SCALE_AUTO);
    EXPECT_EQ(ret1, KEELS_ARKUI_ERROR_CODE_NO_ERROR);
    auto* option = reinterpret_cast<ArkUIDragPreViewAndInteractionOptions*>(dragPreviewOption);
    EXPECT_TRUE(option->isScaleEnabled);
    EXPECT_FALSE(option->isDefaultShadowEnabled);
    EXPECT_FALSE(option->isDefaultRadiusEnabled);

    /**
     * @tc.steps: step2.set preview option with nullptr.
     * @tc.expected: Return expected results.
     */
    auto ret2 =
        Keels_ArkUI_DragPreviewOption_SetScaleMode(nullptr, Keels_ArkUI_DragPreviewScaleMode::KEELS_ARKUI_DRAG_PREVIEW_SCALE_AUTO);
    EXPECT_EQ(ret2, KEELS_ARKUI_ERROR_CODE_PARAM_INVALID);
}

/**
 * @tc.name: DragAndDropTest010
 * @tc.desc: Test the Keels_ArkUI_DragPreviewOption_SetDefaultShadowEnabled.
 * @tc.type: FUNC
 */
HWTEST_F(DragAndDropTest, DragAndDropTest010, TestSize.Level1)
{
    /**
     * @tc.steps: step1.create dragPreviewOption and call related function.
     * @tc.expected: Return expected results.
     */
    auto* dragPreviewOption = Keels_ArkUI_CreateDragPreviewOption();
    auto ret1 = Keels_ArkUI_DragPreviewOption_SetDefaultShadowEnabled(dragPreviewOption, true);
    EXPECT_EQ(ret1, KEELS_ARKUI_ERROR_CODE_NO_ERROR);
    auto* option = reinterpret_cast<ArkUIDragPreViewAndInteractionOptions*>(dragPreviewOption);
    EXPECT_TRUE(option->isDefaultShadowEnabled);

    /**
     * @tc.steps: step2.set preview option with nullptr.
     * @tc.expected: Return expected results.
     */
    auto ret2 = Keels_ArkUI_DragPreviewOption_SetDefaultShadowEnabled(nullptr, true);
    EXPECT_EQ(ret2, KEELS_ARKUI_ERROR_CODE_PARAM_INVALID);
}

/**
 * @tc.name: DragAndDropTest011
 * @tc.desc: Test the Keels_ArkUI_DragPreviewOption_SetDefaultRadiusEnabled.
 * @tc.type: FUNC
 */
HWTEST_F(DragAndDropTest, DragAndDropTest011, TestSize.Level1)
{
    /**
     * @tc.steps: step1.create dragPreviewOption and call related function.
     * @tc.expected: Return expected results.
     */
    auto* dragPreviewOption = Keels_ArkUI_CreateDragPreviewOption();
    auto ret1 = Keels_ArkUI_DragPreviewOption_SetDefaultRadiusEnabled(dragPreviewOption, true);
    EXPECT_EQ(ret1, KEELS_ARKUI_ERROR_CODE_NO_ERROR);
    auto* option = reinterpret_cast<ArkUIDragPreViewAndInteractionOptions*>(dragPreviewOption);
    EXPECT_TRUE(option->isDefaultRadiusEnabled);

    /**
     * @tc.steps: step2.set preview option with nullptr.
     * @tc.expected: Return expected results.
     */
    auto ret2 = Keels_ArkUI_DragPreviewOption_SetDefaultRadiusEnabled(nullptr, true);
    EXPECT_EQ(ret2, KEELS_ARKUI_ERROR_CODE_PARAM_INVALID);
}

/**
 * @tc.name: DragAndDropTest012
 * @tc.desc: Test the Keels_ArkUI_DragPreviewOption_SetDefaultShadowEnabled.
 * @tc.type: FUNC
 */
HWTEST_F(DragAndDropTest, DragAndDropTest012, TestSize.Level1)
{
    /**
     * @tc.steps: step1.create dragPreviewOption and call related function.
     * @tc.expected: Return expected results.
     */
    auto* dragPreviewOption = Keels_ArkUI_CreateDragPreviewOption();
    auto ret1 = Keels_ArkUI_DragPreviewOption_SetNumberBadgeEnabled(dragPreviewOption, true);
    EXPECT_EQ(ret1, KEELS_ARKUI_ERROR_CODE_NO_ERROR);
    auto* option = reinterpret_cast<ArkUIDragPreViewAndInteractionOptions*>(dragPreviewOption);
    EXPECT_FALSE(option->isNumberBadgeEnabled);
    EXPECT_TRUE(option->isShowBadge);

    /**
     * @tc.steps: step2.set preview option with nullptr.
     * @tc.expected: Return expected results.
     */
    auto ret2 = Keels_ArkUI_DragPreviewOption_SetNumberBadgeEnabled(nullptr, true);
    EXPECT_EQ(ret2, KEELS_ARKUI_ERROR_CODE_PARAM_INVALID);
}

/**
 * @tc.name: DragAndDropTest013
 * @tc.desc: Test the Keels_ArkUI_DragPreviewOption_SetBadgeNumber.
 * @tc.type: FUNC
 */
HWTEST_F(DragAndDropTest, DragAndDropTest013, TestSize.Level1)
{
    /**
     * @tc.steps: step1.create dragPreviewOption and call related function.
     * @tc.expected: Return expected results.
     */
    auto* dragPreviewOption = Keels_ArkUI_CreateDragPreviewOption();
    auto ret1 = Keels_ArkUI_DragPreviewOption_SetBadgeNumber(dragPreviewOption, 2);
    EXPECT_EQ(ret1, KEELS_ARKUI_ERROR_CODE_NO_ERROR);
    auto* option = reinterpret_cast<ArkUIDragPreViewAndInteractionOptions*>(dragPreviewOption);
    EXPECT_TRUE(option->isNumberBadgeEnabled);
    EXPECT_EQ(option->badgeNumber, 2);

    /**
     * @tc.steps: step2.set preview option with nullptr.
     * @tc.expected: Return expected results.
     */
    auto ret2 = Keels_ArkUI_DragPreviewOption_SetBadgeNumber(nullptr, true);
    EXPECT_EQ(ret2, KEELS_ARKUI_ERROR_CODE_PARAM_INVALID);
}

/**
 * @tc.name: DragAndDropTest014
 * @tc.desc: Test the Keels_ArkUI_DragPreviewOption_SetDefaultAnimationBeforeLiftingEnabled.
 * @tc.type: FUNC
 */
HWTEST_F(DragAndDropTest, DragAndDropTest014, TestSize.Level1)
{
    /**
     * @tc.steps: step1.create dragPreviewOption and call related function.
     * @tc.expected: Return expected results.
     */
    auto* dragPreviewOption = Keels_ArkUI_CreateDragPreviewOption();
    auto ret1 = Keels_ArkUI_DragPreviewOption_SetDefaultAnimationBeforeLiftingEnabled(dragPreviewOption, true);
    EXPECT_EQ(ret1, KEELS_ARKUI_ERROR_CODE_NO_ERROR);
    auto* option = reinterpret_cast<ArkUIDragPreViewAndInteractionOptions*>(dragPreviewOption);
    EXPECT_TRUE(option->defaultAnimationBeforeLifting);

    /**
     * @tc.steps: step2.set preview option with nullptr.
     * @tc.expected: Return expected results.
     */
    auto ret2 = Keels_ArkUI_DragPreviewOption_SetDefaultAnimationBeforeLiftingEnabled(nullptr, true);
    EXPECT_EQ(ret2, KEELS_ARKUI_ERROR_CODE_PARAM_INVALID);
}

/**
 * @tc.name: DragAndDropTest015
 * @tc.desc: Test the preview option mix setting.
 * @tc.type: FUNC
 */
HWTEST_F(DragAndDropTest, DragAndDropTest015, TestSize.Level1)
{
    /**
     * @tc.steps: step1.create dragPreviewOption and call mix related function.
     * @tc.expected: Return expected results.
     */
    auto* dragPreviewOption = Keels_ArkUI_CreateDragPreviewOption();
    Keels_ArkUI_DragPreviewOption_SetDefaultRadiusEnabled(dragPreviewOption, true);
    Keels_ArkUI_DragPreviewOption_SetDefaultShadowEnabled(dragPreviewOption, true);
    Keels_ArkUI_DragPreviewOption_SetScaleMode(
        dragPreviewOption, Keels_ArkUI_DragPreviewScaleMode::KEELS_ARKUI_DRAG_PREVIEW_SCALE_AUTO);
    auto* option = reinterpret_cast<ArkUIDragPreViewAndInteractionOptions*>(dragPreviewOption);
    EXPECT_TRUE(option->isScaleEnabled);
    EXPECT_FALSE(option->isDefaultShadowEnabled);
    EXPECT_FALSE(option->isDefaultRadiusEnabled);
}

/**
 * @tc.name: DragAndDropTest016
 * @tc.desc: Test Keels_ArkUI_SetNodeDragPreviewOption.
 * @tc.type: FUNC
 */
HWTEST_F(DragAndDropTest, DragAndDropTest016, TestSize.Level1)
{
    /**
     * @tc.steps: step1.create dragPreviewOption and call mix related function.
     * @tc.expected: Return expected results.
     */
    auto* dragPreviewOption = Keels_ArkUI_CreateDragPreviewOption();
    Keels_ArkUI_DragPreviewOption_SetDefaultRadiusEnabled(dragPreviewOption, true);
    Keels_ArkUI_DragPreviewOption_SetDefaultShadowEnabled(dragPreviewOption, true);
    Keels_ArkUI_DragPreviewOption_SetScaleMode(
        dragPreviewOption, Keels_ArkUI_DragPreviewScaleMode::KEELS_ARKUI_DRAG_PREVIEW_SCALE_AUTO);
    auto textNode = new Keels_ArkUI_Node({ KEELS_ARKUI_NODE_TEXT, nullptr });
    auto ret1 = Keels_ArkUI_SetNodeDragPreviewOption(textNode, dragPreviewOption);
    EXPECT_EQ(ret1, KEELS_ARKUI_ERROR_CODE_NO_ERROR);

    /**
     * @tc.steps: step2.set preview option with nullptr.
     * @tc.expected: Return expected results.
     */
    auto ret2 = Keels_ArkUI_SetNodeDragPreviewOption(nullptr, dragPreviewOption);
    EXPECT_EQ(ret2, KEELS_ARKUI_ERROR_CODE_PARAM_INVALID);
}

/**
 * @tc.name: DragAndDropTest0017
 * @tc.desc: test set DragEvent property function;
 * @tc.type: FUNC
 */
HWTEST_F(DragAndDropTest, DragAndDropTest0017, TestSize.Level1)
{
    /**
     *@tc.steps : step1.create and set property.
     */
    ArkUIDragEvent dragEvent;
    dragEvent.windowX = WINDOW_X;
    dragEvent.windowY = WINDOW_Y;
    dragEvent.displayX = DISPLAY_X;
    dragEvent.displayY = DISPLAY_Y;
    dragEvent.touchPointX = TOUCH_POINT_X;
    dragEvent.touchPointY = TOUCH_POINT_Y;

    dragEvent.previewRectWidth = PREVIEW_RECT_WIDTH;
    dragEvent.previewRectHeight = PREVIEW_RECT_HEIGHT;
    dragEvent.velocityX = VELOCITY_X;
    dragEvent.velocityY = VELOCITY_Y;
    dragEvent.velocity = VELOCITY;
    auto* drag_Event = reinterpret_cast<Keels_ArkUI_DragEvent*>(&dragEvent);

    /**
     * @tc.expected: Return expected results.
     */
    EXPECT_EQ(Keels_ArkUI_DragEvent_GetTouchPointXToWindow(drag_Event), WINDOW_X);
    EXPECT_EQ(Keels_ArkUI_DragEvent_GetTouchPointYToWindow(drag_Event), WINDOW_Y);
    EXPECT_EQ(Keels_ArkUI_DragEvent_GetPreviewTouchPointX(drag_Event), TOUCH_POINT_X);
    EXPECT_EQ(Keels_ArkUI_DragEvent_GetPreviewTouchPointY(drag_Event), TOUCH_POINT_Y);
    EXPECT_EQ(Keels_ArkUI_DragEvent_GetTouchPointXToDisplay(drag_Event), DISPLAY_X);
    EXPECT_EQ(Keels_ArkUI_DragEvent_GetTouchPointYToDisplay(drag_Event), DISPLAY_Y);
    EXPECT_EQ(Keels_ArkUI_DragEvent_GetPreviewRectWidth(drag_Event), PREVIEW_RECT_WIDTH);
    EXPECT_EQ(Keels_ArkUI_DragEvent_GetPreviewRectHeight(drag_Event), PREVIEW_RECT_HEIGHT);
    EXPECT_EQ(Keels_ArkUI_DragEvent_GetVelocityX(drag_Event), VELOCITY_X);
    EXPECT_EQ(Keels_ArkUI_DragEvent_GetVelocityY(drag_Event), VELOCITY_Y);
    EXPECT_EQ(Keels_ArkUI_DragEvent_GetVelocity(drag_Event), VELOCITY);
}

/**
 * @tc.name: DragAndDropTest0018
 * @tc.desc: test set DragEvent property function;
 * @tc.type: FUNC
 */
HWTEST_F(DragAndDropTest, DragAndDropTest0018, TestSize.Level1)
{
    /**
     * @tc.expected: Return expected results.
     */
    EXPECT_EQ(Keels_ArkUI_DragEvent_GetTouchPointXToWindow(nullptr), 0.0f);
    EXPECT_EQ(Keels_ArkUI_DragEvent_GetTouchPointYToWindow(nullptr), 0.0f);
    EXPECT_EQ(Keels_ArkUI_DragEvent_GetPreviewTouchPointX(nullptr), 0.0f);
    EXPECT_EQ(Keels_ArkUI_DragEvent_GetPreviewTouchPointY(nullptr), 0.0f);
    EXPECT_EQ(Keels_ArkUI_DragEvent_GetTouchPointXToDisplay(nullptr), 0.0f);
    EXPECT_EQ(Keels_ArkUI_DragEvent_GetTouchPointYToDisplay(nullptr), 0.0f);
    EXPECT_EQ(Keels_ArkUI_DragEvent_GetPreviewRectWidth(nullptr), 0.0f);
    EXPECT_EQ(Keels_ArkUI_DragEvent_GetPreviewRectHeight(nullptr), 0.0f);
    EXPECT_EQ(Keels_ArkUI_DragEvent_GetVelocityX(nullptr), 0.0f);
    EXPECT_EQ(Keels_ArkUI_DragEvent_GetVelocityY(nullptr), 0.0f);
    EXPECT_EQ(Keels_ArkUI_DragEvent_GetVelocity(nullptr), 0.0f);
}

/**
 * @tc.name: DragAndDropTest0019
 * @tc.desc: test ConvertOriginEventType function for drag event.
 * @tc.type: FUNC
 */
HWTEST_F(DragAndDropTest, DragAndDropTest019, TestSize.Level1)
{
    int32_t ret;
    int32_t nodeType = static_cast<int32_t>(KEELS_NODE_ON_PRE_DRAG);
    ret = Keels::Ace::NodeModel::ConvertOriginEventType(KEELS_NODE_ON_PRE_DRAG, nodeType);
    EXPECT_EQ(ret, static_cast<int32_t>(ON_PRE_DRAG));

    nodeType = static_cast<int32_t>(KEELS_NODE_ON_DRAG_START);
    ret = Keels::Ace::NodeModel::ConvertOriginEventType(KEELS_NODE_ON_DRAG_START, nodeType);
    EXPECT_EQ(ret, static_cast<int32_t>(ON_DRAG_START));

    nodeType = static_cast<int32_t>(KEELS_NODE_ON_DRAG_ENTER);
    ret = Keels::Ace::NodeModel::ConvertOriginEventType(KEELS_NODE_ON_DRAG_ENTER, nodeType);
    EXPECT_EQ(ret, static_cast<int32_t>(ON_DRAG_ENTER));

    nodeType = static_cast<int32_t>(KEELS_NODE_ON_DRAG_MOVE);
    ret = Keels::Ace::NodeModel::ConvertOriginEventType(KEELS_NODE_ON_DRAG_MOVE, nodeType);
    EXPECT_EQ(ret, static_cast<int32_t>(ON_DRAG_MOVE));

    nodeType = static_cast<int32_t>(KEELS_NODE_ON_DRAG_LEAVE);
    ret = Keels::Ace::NodeModel::ConvertOriginEventType(KEELS_NODE_ON_DRAG_LEAVE, nodeType);
    EXPECT_EQ(ret, static_cast<int32_t>(ON_DRAG_LEAVE));

    nodeType = static_cast<int32_t>(KEELS_NODE_ON_DROP);
    ret = Keels::Ace::NodeModel::ConvertOriginEventType(KEELS_NODE_ON_DROP, nodeType);
    EXPECT_EQ(ret, static_cast<int32_t>(ON_DRAG_DROP));

    nodeType = static_cast<int32_t>(KEELS_NODE_ON_DRAG_END);
    ret = Keels::Ace::NodeModel::ConvertOriginEventType(KEELS_NODE_ON_DRAG_END, nodeType);
    EXPECT_EQ(ret, static_cast<int32_t>(ON_DRAG_END));
}

/**
 * @tc.name: DragAndDropTest0020
 * @tc.desc: test ConvertToNodeEventType function for drag event.
 * @tc.type: FUNC
 */
HWTEST_F(DragAndDropTest, DragAndDropTest020, TestSize.Level1)
{
    int32_t ret;
    ret = Keels::Ace::NodeModel::ConvertToNodeEventType(ON_PRE_DRAG);
    EXPECT_EQ(ret, static_cast<int32_t>(KEELS_NODE_ON_PRE_DRAG));

    ret = Keels::Ace::NodeModel::ConvertToNodeEventType(ON_DRAG_START);
    EXPECT_EQ(ret, static_cast<int32_t>(KEELS_NODE_ON_DRAG_START));

    ret = Keels::Ace::NodeModel::ConvertToNodeEventType(ON_DRAG_ENTER);
    EXPECT_EQ(ret, static_cast<int32_t>(KEELS_NODE_ON_DRAG_ENTER));

    ret = Keels::Ace::NodeModel::ConvertToNodeEventType(ON_DRAG_MOVE);
    EXPECT_EQ(ret, static_cast<int32_t>(KEELS_NODE_ON_DRAG_MOVE));

    ret = Keels::Ace::NodeModel::ConvertToNodeEventType(ON_DRAG_LEAVE);
    EXPECT_EQ(ret, static_cast<int32_t>(KEELS_NODE_ON_DRAG_LEAVE));

    ret = Keels::Ace::NodeModel::ConvertToNodeEventType(ON_DRAG_DROP);
    EXPECT_EQ(ret, static_cast<int32_t>(KEELS_NODE_ON_DROP));

    ret = Keels::Ace::NodeModel::ConvertToNodeEventType(ON_DRAG_END);
    EXPECT_EQ(ret, static_cast<int32_t>(KEELS_NODE_ON_DRAG_END));
}

/**
 * @tc.name: DragAndDropTest0021
 * @tc.desc: test Keels_ArkUI_DragEvent_GetDropOperation.
 * @tc.type: FUNC
 */
HWTEST_F(DragAndDropTest, DragAndDropTest021, TestSize.Level1)
{
    /**
     *@tc.steps : step1.create and set property.
     */
    ArkUIDragEvent dragEvent;
    dragEvent.dragBehavior = Keels_ArkUI_DropOperation::KEELS_ARKUI_DROP_OPERATION_MOVE;
    auto* drag_Event = reinterpret_cast<Keels_ArkUI_DragEvent*>(&dragEvent);
    Keels_ArkUI_DropOperation operation;
    auto ret = Keels_ArkUI_DragEvent_GetDropOperation(drag_Event, &operation);

    /**
     * @tc.expected: Return expected results.
     */
    EXPECT_EQ(ret, KEELS_ARKUI_ERROR_CODE_NO_ERROR);
    EXPECT_EQ(operation, Keels_ArkUI_DropOperation::KEELS_ARKUI_DROP_OPERATION_MOVE);
    EXPECT_EQ(Keels_ArkUI_DragEvent_GetDropOperation(nullptr, &operation), KEELS_ARKUI_ERROR_CODE_PARAM_INVALID);
    EXPECT_EQ(Keels_ArkUI_DragEvent_GetDropOperation(drag_Event, nullptr), KEELS_ARKUI_ERROR_CODE_PARAM_INVALID);
}
} // namespace Keels::Ace
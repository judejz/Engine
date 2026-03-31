
#include "native_gesture_api.h"

#include <hilog/log.h>

#include "arkui_wrapper/native_interface_wrapper.h"
#include "general/constants.h"

namespace OHOS::Ace::Framework::TNFrontend {
NativeGestureApi::NativeGestureApi() noexcept
{
    KEELS_GET_NATIVE_GESTURE_API(api_);
}

NativeGestureApi& NativeGestureApi::GetInstance()
{
    static NativeGestureApi instance {};
    return instance;
}

Keels_ArkUI_NativeGestureAPI_1& NativeGestureApi::GetApi()
{
    return *GetInstance().api_;
}

Keels_ArkUI_GestureRecognizer* NativeGestureApi::CreateLongPressGesture(
    int32_t fingersNum, bool repeatResult, int32_t durationNum)
{
    auto recognizer = GetInstance().api_->createLongPressGesture(fingersNum, repeatResult, durationNum);
    if (recognizer == nullptr) {
        OH_LOG_Print(LOG_APP, LOG_ERROR, DEFAULT_LOG_DOMAIN, DEFAULT_LOG_TAG,
            "[NativeGestureApi::CreateLongPressGesture] failed");
    }
    return recognizer;
}

Keels_ArkUI_GestureRecognizer* NativeGestureApi::CreatePanGesture(
    int32_t fingersNum, Keels_ArkUI_GestureDirectionMask directions, double distanceNum)
{
    auto recognizer = GetInstance().api_->createPanGesture(fingersNum, directions, distanceNum);
    if (recognizer == nullptr) {
        OH_LOG_Print(
            LOG_APP, LOG_ERROR, DEFAULT_LOG_DOMAIN, DEFAULT_LOG_TAG, "[NativeGestureApi::CreatePanGesture] failed");
    }
    return recognizer;
}

void NativeGestureApi::Dispose(Keels_ArkUI_GestureRecognizer* recognizer)
{
    if (recognizer == nullptr) {
        return;
    }
    GetInstance().api_->dispose(recognizer);
}

void NativeGestureApi::SetGestureEventTarget(Keels_ArkUI_GestureRecognizer* recognizer,
    Keels_ArkUI_GestureEventActionTypeMask actionTypeMask, void* extraParams, GestureReceiverFunc targetReceiver)
{
    auto errCode = GetInstance().api_->setGestureEventTarget(recognizer, actionTypeMask, extraParams, targetReceiver);
    if (errCode) {
        OH_LOG_Print(LOG_APP, LOG_ERROR, DEFAULT_LOG_DOMAIN, DEFAULT_LOG_TAG,
            "[NativeGestureApi::SetGestureEventTarget] failed, error:%{public}d", errCode);
    }
}

void NativeGestureApi::AddGestureToNode(Keels_ArkUI_NodeHandle node, Keels_ArkUI_GestureRecognizer* recognizer,
    Keels_ArkUI_GesturePriority mode, Keels_ArkUI_GestureMask mask)
{
    auto errCode = GetInstance().api_->addGestureToNode(node, recognizer, mode, mask);
    if (errCode) {
        OH_LOG_Print(LOG_APP, LOG_ERROR, DEFAULT_LOG_DOMAIN, DEFAULT_LOG_TAG,
            "[NativeGestureApi::AddGestureToNode] failed, error:%{public}d", errCode);
    }
}

void NativeGestureApi::RemoveGestureFromNode(Keels_ArkUI_NodeHandle node, Keels_ArkUI_GestureRecognizer* recognizer)
{
    auto errCode = GetInstance().api_->removeGestureFromNode(node, recognizer);
    if (errCode) {
        OH_LOG_Print(LOG_APP, LOG_ERROR, DEFAULT_LOG_DOMAIN, DEFAULT_LOG_TAG,
            "[NativeGestureApi::RemoveGestureFromNode] failed, error:%{public}d", errCode);
    }
}
} // namespace OHOS::Ace::Framework::TNFrontend
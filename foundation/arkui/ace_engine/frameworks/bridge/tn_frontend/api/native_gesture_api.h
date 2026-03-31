#ifndef TNFRONTEND_RENDER_NATIVEGESTUREAPI_H
#define TNFRONTEND_RENDER_NATIVEGESTUREAPI_H

#include "arkui_wrapper/native_gesture_wrapper.h"

namespace OHOS::Ace::Framework::TNFrontend {
class NativeGestureApi {
public:
    using GestureReceiverFunc = void (*)(Keels_ArkUI_GestureEvent*, void*);

    static Keels_ArkUI_GestureRecognizer* CreateLongPressGesture(
        int32_t fingersNum, bool repeatResult, int32_t durationNum);
    static Keels_ArkUI_GestureRecognizer* CreatePanGesture(
        int32_t fingersNum, Keels_ArkUI_GestureDirectionMask directions, double distanceNum);
    static void Dispose(Keels_ArkUI_GestureRecognizer* recognizer);
    static void SetGestureEventTarget(Keels_ArkUI_GestureRecognizer* recognizer,
        Keels_ArkUI_GestureEventActionTypeMask actionTypeMask, void* extraParams, GestureReceiverFunc targetReceiver);
    static void AddGestureToNode(Keels_ArkUI_NodeHandle node, Keels_ArkUI_GestureRecognizer* recognizer,
        Keels_ArkUI_GesturePriority mode, Keels_ArkUI_GestureMask mask);
    static void RemoveGestureFromNode(Keels_ArkUI_NodeHandle node, Keels_ArkUI_GestureRecognizer* recognizer);

    static Keels_ArkUI_NativeGestureAPI_1& GetApi();

private:
    NativeGestureApi() noexcept;
    ~NativeGestureApi() = default;
    static NativeGestureApi& GetInstance();

    Keels_ArkUI_NativeGestureAPI_1* api_ = nullptr;
};
} // namespace OHOS::Ace::Framework::TNFrontend

#endif // TNFRONTEND_RENDER_NATIVEGESTUREAPI_H

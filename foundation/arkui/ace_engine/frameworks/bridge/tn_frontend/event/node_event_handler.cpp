#include "node_event_handler.h"

#include <hilog/log.h>

#include "api/native_gesture_api.h"
#include "general/constants.h"
#include "utility/utils.h"

namespace OHOS::Ace::Framework::TNFrontend {
bool NodeEventHandler::IsRegistered(EventKind kind) const
{
    return registeredEvents_.find(kind) != registeredEvents_.end() ||
           registeredGestures_.find(kind) != registeredGestures_.end();
}

void NodeEventHandler::Register(Keels_ArkUI_NodeHandle handle, EventKind kind, EventCallbackID id,
    const EventCallback& cb, std::shared_ptr<EventParam> params)
{
    if (Utils::IsGesture(kind)) {
        return RegisterGesture(handle, kind, id, cb, params);
    } else {
        auto [arkEventTy, valid] = EventFactory::GetInstance().ToArkUIEventType(kind);
        if (!valid) {
            // [TODO] log error
            return;
        }
        if (registeredEvents_.empty()) {
            NativeNodeApi::AddNodeEventReceiver(handle, EventReceiver::ReceiveEvent);
        }
        auto it = registeredEvents_.find(kind);
        if (it != registeredEvents_.end()) {
            it->second.emplace(id, cb);
        } else {
            NativeNodeApi::RegisterNodeEvent(handle, arkEventTy, static_cast<int32_t>(arkEventTy), nullptr);
            registeredEvents_.emplace(kind, EventCallbacksMap { { id, cb } });
        }
    }
}

void NodeEventHandler::Unregister(Keels_ArkUI_NodeHandle handle, EventKind kind, EventCallbackID id)
{
    if (Utils::IsGesture(kind)) {
        return UnregisterGesture(handle, kind, id);
    }
    auto it = registeredEvents_.find(kind);
    if (it == registeredEvents_.end()) {
        OH_LOG_Print(LOG_APP, LOG_DEBUG, DEFAULT_LOG_DOMAIN, DEFAULT_LOG_TAG,
            "[NodeEventHandler::Unregister] event not registered, eventKind:%{public}d, callbackId:%{public}zu",
            static_cast<int32_t>(kind), id);
        return;
    }
    it->second.erase(id);
    if (it->second.empty()) {
        auto [arkEventTy, valid] = EventFactory::GetInstance().ToArkUIEventType(kind);
        if (!valid) {
            // [TODO] log error
            return;
        }
        NativeNodeApi::UnregisterNodeEvent(handle, arkEventTy);
        registeredEvents_.erase(it);
    }
    if (registeredEvents_.empty()) {
        NativeNodeApi::RemoveNodeEventReceiver(handle, EventReceiver::ReceiveEvent);
    }
}

void NodeEventHandler::TriggerEvent(EventKind kind, const std::string& params)
{
    auto it = registeredEvents_.find(kind);
    if (it == registeredEvents_.end()) {
        OH_LOG_Print(LOG_APP, LOG_DEBUG, DEFAULT_LOG_DOMAIN, DEFAULT_LOG_TAG,
            "[NodeEventHandler::TriggerEvent] callbacks of event kind not found:%{public}zu", kind);
        return;
    }
    for (auto& callbackPair : it->second) {
        callbackPair.second(params);
    }
}

void NodeEventHandler::TriggerGesture(EventKind kind, const std::string& params)
{
    auto it = registeredGestures_.find(kind);
    if (it == registeredGestures_.end()) {
        OH_LOG_Print(LOG_APP, LOG_DEBUG, DEFAULT_LOG_DOMAIN, DEFAULT_LOG_TAG,
            "[NodeEventHandler::TriggerGesture] callbacks of event kind not found:%{public}zu", kind);
        return;
    }
    for (auto& callbackPair : it->second.second) {
        callbackPair.second(params);
    }
}

bool NodeEventHandler::NeedTrigger(EventKind eventKind)
{
    return true;
}

void NodeEventHandler::RegisterGesture(Keels_ArkUI_NodeHandle handle, EventKind kind, EventCallbackID id,
    const EventCallback& cb, const std::shared_ptr<EventParam>& params)
{
    auto it = registeredGestures_.find(kind);
    if (it != registeredGestures_.end()) {
        it->second.second.emplace(id, cb);
        return;
    }
    Keels_ArkUI_GestureRecognizer* recognizer = nullptr;
    Keels_ArkUI_GestureEventActionTypeMask mask = KEELS_GESTURE_EVENT_ACTION_ACCEPT;
    switch (kind) {
        case EventKind::LONG_PRESS: {
            auto longPressParams = std::static_pointer_cast<GestureLongPressParam>(params);
            recognizer = NativeGestureApi::CreateLongPressGesture(
                longPressParams != nullptr ? longPressParams->fingersNum : DEFAULT_FINGERS_NUM,
                longPressParams != nullptr ? longPressParams->repeatResult : DEFAULT_LONG_PRESS_REPEAT_RESULT,
                longPressParams != nullptr ? longPressParams->durationNum : DEFAULT_LONG_PRESS_DURATION_NUM);
            break;
        }
        case EventKind::PAN: {
            auto panParams = std::static_pointer_cast<GesturePanParam>(params);
            recognizer =
                NativeGestureApi::CreatePanGesture(panParams != nullptr ? panParams->fingersNum : DEFAULT_FINGERS_NUM,
                    panParams != nullptr ? static_cast<Keels_ArkUI_GestureDirectionMask>(panParams->directions)
                                         : KEELS_GESTURE_DIRECTION_ALL,
                    panParams != nullptr ? panParams->distanceNum : DEFAULT_PAN_DISTANCE_NUM);
            mask = KEELS_GESTURE_EVENT_ACTION_ACCEPT | KEELS_GESTURE_EVENT_ACTION_UPDATE |
                   KEELS_GESTURE_EVENT_ACTION_END | KEELS_GESTURE_EVENT_ACTION_CANCEL;
            break;
        }
        default:
            OH_LOG_Print(LOG_APP, LOG_DEBUG, DEFAULT_LOG_DOMAIN, DEFAULT_LOG_TAG,
                "[NodeEventHandler::RegisterGesture] unsupported gesture, kind:%{public}d", static_cast<int32_t>(kind));
    }
    if (recognizer == nullptr) {
        return;
    }
    NativeGestureApi::SetGestureEventTarget(
        recognizer, mask, reinterpret_cast<void*>(kind), EventReceiver::ReceiveGesture);
    NativeGestureApi::AddGestureToNode(handle, recognizer, KEELS_NORMAL, KEELS_NORMAL_GESTURE_MASK);
    registeredGestures_.emplace(kind, std::make_pair(recognizer, EventCallbacksMap { { id, cb } }));
}

void NodeEventHandler::UnregisterGesture(Keels_ArkUI_NodeHandle handle, EventKind kind, EventCallbackID id)
{
    auto it = registeredGestures_.find(kind);
    if (it == registeredGestures_.end()) {
        OH_LOG_Print(LOG_APP, LOG_DEBUG, DEFAULT_LOG_DOMAIN, DEFAULT_LOG_TAG,
            "[NodeEventHandler::UnregisterGesture] gesture not registered, eventKind:%{public}d, "
            "callbackId:%{public}zu",
            static_cast<int32_t>(kind), id);
        return;
    }
    auto& cbMap = it->second.second;
    cbMap.erase(id);
    if (cbMap.empty()) {
        NativeGestureApi::RemoveGestureFromNode(handle, it->second.first);
        NativeGestureApi::Dispose(it->second.first); // release recognizer
        registeredGestures_.erase(it);
    }
}
} // namespace OHOS::Ace::Framework::TNFrontend

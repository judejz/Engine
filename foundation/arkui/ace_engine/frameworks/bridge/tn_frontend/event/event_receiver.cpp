#include "event_receiver.h"

#include <hilog/log.h>

#include "render/render_node_register.h"
#include "event_factory.h"
#include "gesture_obj.h"

namespace OHOS::Ace::Framework::TNFrontend {
void EventReceiver::ReceiveEvent(Keels_ArkUI_NodeEvent* event)
{
    auto nodeHandle = Keels_ArkUI_NodeEvent_GetNodeHandle(event);
    auto arkEventTy = Keels_ArkUI_NodeEvent_GetEventType(event);
    auto renderNode = RenderNodeRegister::GetRenderNodeByNodeHandle(nodeHandle);
    if (renderNode == nullptr) {
        return;
    }
    auto eventKind = EventFactory::GetInstance().ToEventKind(arkEventTy);
    if (eventKind == EventKind::UNKNOWN || !renderNode->IsRegistered(eventKind)) {
        OH_LOG_Print(LOG_APP, LOG_DEBUG, DEFAULT_LOG_DOMAIN, DEFAULT_LOG_TAG,
            "EventReceiver::ReceiveEvent, unsupported or unregistered ArkUI eventType:%{public}d, nodeId:%{public}zu",
            arkEventTy, renderNode->GetID());
        return;
    }
    auto eventObj = EventFactory::GetInstance().GenEventObj(eventKind);
    eventObj->ParseEventParams(event);
    if (renderNode->NeedTrigger(eventKind)) {
        renderNode->TriggerEvent(eventKind, eventObj->ParamsToJsonString());
        OH_LOG_Print(LOG_APP, LOG_DEBUG, DEFAULT_LOG_DOMAIN, DEFAULT_LOG_TAG,
            "NodeEventHandler::TriggerEvent, nodeId:%{public}zu, eventKind:%{public}d, pararms:%{public}s",
            renderNode->GetID(), eventKind, eventObj->ParamsToJsonString().c_str());
    }
}

void EventReceiver::ReceiveGesture(Keels_ArkUI_GestureEvent* event, void* extraParams)
{
    auto nodeHandle = Keels_ArkUI_GestureEvent_GetNode(event);
    auto renderNode = RenderNodeRegister::GetRenderNodeByNodeHandle(nodeHandle);
    if (renderNode == nullptr) {
        return;
    }
    auto eventKind = static_cast<EventKind>(reinterpret_cast<uint64_t>(extraParams));
    if (eventKind == EventKind::UNKNOWN || !renderNode->IsRegistered(eventKind)) {
        OH_LOG_Print(LOG_APP, LOG_DEBUG, DEFAULT_LOG_DOMAIN, DEFAULT_LOG_TAG,
            "EventReceiver::ReceiveGesture, unregistered gestureType:%{public}d, nodeId:%{public}zu", eventKind,
            renderNode->GetID());
        return;
    }
    GestureObj gestureObj {};
    gestureObj.ParseEventParams(event);
    renderNode->TriggerGesture(eventKind, gestureObj.ParamsToJsonString());
    OH_LOG_Print(LOG_APP, LOG_DEBUG, DEFAULT_LOG_DOMAIN, DEFAULT_LOG_TAG,
        "NodeEventHandler::TriggerGesture, nodeId:%{public}zu, evendKind:%{public}d, pararms:%{public}s",
        renderNode->GetID(), eventKind, gestureObj.ParamsToJsonString().c_str());
}
} // namespace OHOS::Ace::Framework::TNFrontend

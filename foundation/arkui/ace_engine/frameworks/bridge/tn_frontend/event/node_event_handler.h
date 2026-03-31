#ifndef TNFRONTEND_EVENT_NODEEVENTHANDLER_H
#define TNFRONTEND_EVENT_NODEEVENTHANDLER_H

#include <unordered_map>
#include <unordered_set>

#include "api/native_gesture_api.h"
#include "api/native_node_api.h"
#include "event_types.h"
#include "event_factory.h"
#include "event_receiver.h"
#include "general/types.h"

namespace OHOS::Ace::Framework::TNFrontend {
class NodeEventHandler {
public:
    NodeEventHandler() = default;
    ~NodeEventHandler() = default;

    bool IsRegistered(EventKind kind) const;
    virtual void Register(Keels_ArkUI_NodeHandle handle, EventKind kind, EventCallbackID id, const EventCallback& cb,
        std::shared_ptr<EventParam> params = nullptr);
    virtual void Unregister(Keels_ArkUI_NodeHandle handle, EventKind kind, EventCallbackID id);

    void TriggerEvent(EventKind kind, const std::string& params);
    virtual bool NeedTrigger(EventKind eventKind);
    void TriggerGesture(EventKind kind, const std::string& params);

protected:
    void RegisterGesture(Keels_ArkUI_NodeHandle handle, EventKind kind, EventCallbackID id, const EventCallback& cb,
        const std::shared_ptr<EventParam>& params);
    void UnregisterGesture(Keels_ArkUI_NodeHandle handle, EventKind kind, EventCallbackID id);

    // all event callbacks
    std::unordered_map<EventKind, EventCallbacksMap> registeredEvents_ {};
    // all gesture recognizers and callbacks
    std::unordered_map<EventKind, std::pair<Keels_ArkUI_GestureRecognizer*, EventCallbacksMap>> registeredGestures_ {};
};
} // namespace OHOS::Ace::Framework::TNFrontend

#endif // TNFRONTEND_EVENT_NODEEVENTHANDLER_H

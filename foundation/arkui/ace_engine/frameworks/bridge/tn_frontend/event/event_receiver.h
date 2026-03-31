#ifndef TNFRONTEND_EVENT_EVENTRECEIVER_H
#define TNFRONTEND_EVENT_EVENTRECEIVER_H

#include "api/native_gesture_api.h"
#include "api/native_node_api.h"

namespace OHOS::Ace::Framework::TNFrontend {
class EventReceiver final {
public:
    EventReceiver(const EventReceiver&) = delete;
    EventReceiver(EventReceiver&&) = delete;
    EventReceiver& operator=(const EventReceiver&) = delete;
    EventReceiver& operator=(EventReceiver&&) = delete;

    static EventReceiver& GetInstance();

    static void ReceiveEvent(Keels_ArkUI_NodeEvent* event);
    static void ReceiveGesture(Keels_ArkUI_GestureEvent* event, void* extraParams);

private:
    EventReceiver() = default;
    ~EventReceiver() = default;
};
} // namespace OHOS::Ace::Framework::TNFrontend

#endif // TNFRONTEND_EVENT_EVENTRECEIVER_H
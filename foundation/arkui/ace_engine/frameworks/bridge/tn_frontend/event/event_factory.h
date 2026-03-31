#ifndef TNFRONTEND_EVENT_EVENTFACTORY_H
#define TNFRONTEND_EVENT_EVENTFACTORY_H

#include "api/native_node_api.h"
#include "event_obj.h"
#include "event_types.h"
#include "general/types.h"

namespace OHOS::Ace::Framework::TNFrontend {
class FactoryRegister final {
public:
    FactoryRegister();
    ~FactoryRegister() = default;
};

class EventFactory final {
public:
    EventFactory(const EventFactory&) = delete;
    EventFactory(EventFactory&&) = delete;
    EventFactory& operator=(const EventFactory&) = delete;
    EventFactory& operator=(EventFactory&&) = delete;

    static EventFactory& GetInstance();

    EventKind ToEventKind(Keels_ArkUI_NodeEventType type) const;
    std::pair<Keels_ArkUI_NodeEventType, bool> ToArkUIEventType(EventKind kind) const;
    std::shared_ptr<EventObj> GenEventObj(EventKind kind);

private:
    friend class FactoryRegister;
    using EventObjGenerator = std::function<std::shared_ptr<EventObj>()>;
    struct EventInfo {
        Keels_ArkUI_NodeEventType type;
        EventObjGenerator generator;
    };
    EventFactory() = default;
    ~EventFactory() = default;
    void RegisterEventInfo(EventKind kind, Keels_ArkUI_NodeEventType type, const EventObjGenerator& generator);

    std::vector<EventInfo> factory_ { static_cast<std::underlying_type_t<EventKind>>(EventKind::EVENT_END) };
};
} // namespace OHOS::Ace::Framework::TNFrontend

#endif // TNFRONTEND_EVENT_EVENTFACTORY_H
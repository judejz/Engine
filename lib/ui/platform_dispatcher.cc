#ifdef ENABLE_RUN_CAPSULE

#include "flutter/lib/ui/platform_dispatcher.h"
#include "flutter/lib/ui/window.h"

namespace keels{

PlatformDispatcher::PlatformDispatcher() {
    //TODO missed
}

PlatformDispatcher& PlatformDispatcher::instance() {
    static std::unique_ptr<PlatformDispatcher> inst = std::unique_ptr<PlatformDispatcher>(new PlatformDispatcher);
    return *inst;
}

void PlatformDispatcher::AddView(const int64_t view_id, const flutter::ViewportMetrics& view_metrics) {
    if (views_.find(view_id) == views_.end()) {
        auto ptr = std::make_shared<FlutterView>(view_id, *this, view_metrics);
        views_[view_id] = std::move(ptr);
        //TODO, _invoke(onMetricsChanged, _onMetricsChangedZone);
    }
}

void PlatformDispatcher::UpdateViewMetrics(const int64_t view_id, const flutter::ViewportMetrics& view_metrics) {
    auto it = views_.find(view_id);
    if (it != views_.end()) {
        it->second->view_metrics()=view_metrics;
        //TODO, _invoke(onMetricsChanged, _onMetricsChangedZone);
    }
}

std::shared_ptr<FlutterView> PlatformDispatcher::implicitView() {
    auto it = views_.find(GetImplicitViewId());
    if(it!=views_.end()){
        return it->second;
    }
    return nullptr;
}


}

#endif
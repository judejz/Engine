#ifndef RENDERING_VIEW_H
#define RENDERING_VIEW_H

#include "box.h"
#include "mouse_tracker.h"
#include <string>
namespace keels {
class ViewConfiguration {
    ViewConfiguration() {}
    BoxConstraints logicalConstraints;
};
class RenderView {
public:
    std::string toStringDeep(const std::string& prefixLineOne = "", const std::string prefixOtherLines = "", DiagnosticLevel minLevel = DiagnosticLevel::debug) {
        std::string res = "RenderView";
        return res;
    }
    void prepareInitialFrame() {

    }
    void scheduleInitialSemantics() {

    }
    void clearSemantics() {

    }
    void setConfiguration(int64_t id) {
        viewId = id;
    }
    int64_t getViewId() {
        return viewId;
    }
    Size getSize() {
        return size;
    }
    void createViewConfigurationFor() {
        // TODO
    }
    bool childEmpty() {
        return false;
    }
    void compositeFrame() {
        // TODO
    }
    void reassemble() {
        // TODO
    }
    void hitTest(HitTestResult result, Offset position) {
        // TODO
    }
    Size size;
    int64_t viewId;
};
} // namespace keels
#endif // RENDERING_VIEW_H
#ifndef FLUTTER_GESTURES_EAGER_H
#define FLUTTER_GESTURES_EAGER_H

#include "recognizer.h"

namespace keels {

class EagerGestureRecognizer : public OneSequenceGestureRecognizer {
public:
    // 通过基类初始化列表传递参数
    explicit EagerGestureRecognizer(
        const std::set<PointerDeviceKind>& supported_devices = {},
        AllowedButtonsFilter allowed_buttons_filter = nullptr
    ) : OneSequenceGestureRecognizer(std::nullopt, supported_devices, allowed_buttons_filter) {}

    void addAllowedPointer(std::shared_ptr<PointerDownEvent> &event) override;
    std::string debugDescription() const override;
    
protected:
    void didStopTrackingLastPointer(int pointer) override {}
    // TODO: change parameter to const std::shared_ptr<PointerEvent>&, for now 
    // OneSequenceGestureRecognizer::handleEvent is not changed yet.
    void handleEvent(std::shared_ptr<PointerEvent> event) override {}
};

}   // namespace keels

#endif // EAGER_GESTURE_RECOGNIZER_H
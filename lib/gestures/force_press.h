#ifndef FLUTTER_LIB_GESTURES_FORCE_PRESS_H
#define FLUTTER_LIB_GESTURES_FORCE_PRESS_H

#include "recognizer.h"
#include "events.h"
#include <functional>
#include <memory>

namespace keels {

enum class ForceState {
    Ready,
    Possible,
    Accepted,
    Started,
    Peaked
};

class ForcePressDetails {
public:
    // main Constructor
    ForcePressDetails(const Offset& global_pos, const Offset& local_pos, double pressure)
        : global_(global_pos),
          local_(local_pos),
          pressure_(pressure) {}

    // delegating Constructor: use global as local when local is not provided.
    ForcePressDetails(const Offset& global_pos, double pressure)
        : ForcePressDetails(global_pos, global_pos, pressure) {}

    // Accesors (return const&)
    const Offset& globalPosition() const & noexcept { return global_; }
    const Offset& localPosition() const & noexcept  { return local_; }
    double pressure() const noexcept                { return pressure_; }

    // Overloading Accessors with Move Semantics Support
    Offset&& globalPosition() && noexcept          { return std::move(global_); }
    Offset&& localPosition() && noexcept           { return std::move(local_); }

private:
    Offset global_;
    Offset local_;
    double pressure_;
};


using GestureForcePressStartCallback = std::function<void(const ForcePressDetails&)>;
using GestureForcePressUpdateCallback = std::function<void(const ForcePressDetails&)>;
using GestureForcePressPeakCallback = std::function<void(const ForcePressDetails&)>;
using GestureForcePressEndCallback = std::function<void(const ForcePressDetails&)>;
using GestureForceInterpolation = std::function<double(double, double, double)>;

class ForcePressGestureRecognizer : public OneSequenceGestureRecognizer {
public:
    ForcePressGestureRecognizer(
        double startPressure = 0.4,
        double peakPressure = 0.85,
        const GestureForceInterpolation& interpolation = ForcePressGestureRecognizer::inverseLerp,
        const std::optional<std::string>& debugOwner = std::nullopt
    );

    // Overridden methods
    void addAllowedPointer(std::shared_ptr<PointerDownEvent> &event) override;
    void handleEvent(std::shared_ptr<PointerEvent> event) override;
    void acceptGesture(int pointer) override;
    void rejectGesture(int pointer) override;

    static double inverseLerp(double min, double max, double t);

private:
    void didStopTrackingLastPointer(int pointer) override;

    double startPressure;
    double peakPressure;
    GestureForceInterpolation interpolation;
    ForceState state = ForceState::Ready;
    Offset lastPosition;
    double lastPressure = 0.0;

    GestureForcePressStartCallback onStart;
    GestureForcePressUpdateCallback onUpdate;
    GestureForcePressPeakCallback onPeak;
    GestureForcePressEndCallback onEnd;
};

}   // namespace keels

#endif // FLUTTER_LIB_GESTURES_FORCE_PRESS_H
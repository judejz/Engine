#ifndef SCALE_H
#define SCALE_H

#include <memory>
#include <vector>
#include <map>
#include <cmath>
#include "pointer_event.h"
#include "velocity_tracker.h"
#include "matrix4.h"
#include "recognizer.h"
#include "flutter/lib/base/geometry.h"

// 前向声明
// class PointerEvent;
// class PointerDownEvent;
// class PointerMoveEvent;
// class PointerUpEvent;
// class PointerCancelEvent;
// class PointerPanZoomStartEvent;
// class PointerPanZoomUpdateEvent;
// class PointerPanZoomEndEvent;
// class Velocity;
// class VelocityTracker;
// class Offset;
// class Matrix4;
namespace keels {

const double kDefaultMouseScrollToScaleFactor = 200;
const Offset kDefaultTrackpadScrollToScaleFactor = Offset(0, -1/kDefaultMouseScrollToScaleFactor);

class ScaleGestureRecognizer;

enum class _ScaleState {
    ready,
    possible,
    accepted,
    started
};

class _PointerPanZoomData {
public:
    _PointerPanZoomData(const std::shared_ptr<ScaleGestureRecognizer>& parent, const PointerPanZoomStartEvent& event);
    // _PointerPanZoomData(const std::shared_ptr<ScaleGestureRecognizer>& parent, const PointerPanZoomUpdateEvent& event);

    Offset focalPoint() const;
    double scale() const;
    double rotation() const;

    std::string toString() const;

private:
    std::shared_ptr<ScaleGestureRecognizer> parent;
    Offset _position;
    Offset _pan;
    double _scale;
    double _rotation;
};

class ScaleStartDetails {
public:
    ScaleStartDetails(Offset focalPoint = Offset(), Offset localFocalPoint = Offset(), int64_t pointerCount = 0, std::shared_ptr<Duration> sourceTimeStamp = nullptr);

    Offset focalPoint;
    Offset localFocalPoint;
    int64_t pointerCount;
    std::shared_ptr<Duration> sourceTimeStamp;

    std::string toString() const;
};

class ScaleUpdateDetails {
public:
    ScaleUpdateDetails(Offset focalPoint = Offset(), Offset localFocalPoint = Offset(), double scale = 1.0, double horizontalScale = 1.0, double verticalScale = 1.0, double rotation = 0.0, Offset focalPointDelta = Offset(), int64_t pointerCount = 0, std::shared_ptr<Duration> sourceTimeStamp = nullptr);

    Offset focalPoint;
    Offset localFocalPoint;
    double scale;
    double horizontalScale;
    double verticalScale;
    double rotation;
    Offset focalPointDelta;
    int64_t pointerCount;
    std::shared_ptr<Duration> sourceTimeStamp;

    std::string toString() const;
};

class ScaleEndDetails {
public:
    ScaleEndDetails(Velocity velocity = Velocity::zero, double scaleVelocity = 0, int64_t pointerCount = 0);

    Velocity velocity;
    double scaleVelocity;
    int64_t pointerCount;

    std::string toString() const;
};

using GestureScaleStartCallback = std::function<void(const ScaleStartDetails& details)>;
using GestureScaleUpdateCallback = std::function<void(const ScaleUpdateDetails& details)>;
using GestureScaleEndCallback = std::function<void(const ScaleEndDetails& details)>;

bool _isFlingGesture(const Velocity& velocity);

class _LineBetweenPointers {
public:
    _LineBetweenPointers(Offset pointerStartLocation = Offset(), int64_t pointerStartId = 0, Offset pointerEndLocation = Offset(), int64_t pointerEndId = 1);

    Offset pointerStartLocation;
    int64_t pointerStartId;
    Offset pointerEndLocation;
    int64_t pointerEndId;
};

class ScaleGestureRecognizer : public OneSequenceGestureRecognizer {
public:
    ScaleGestureRecognizer(std::string debugOwner, std::set<PointerDeviceKind> supportedDevices, AllowedButtonsFilter allowedButtonsFilter, DragStartBehavior dragStartBehavior, bool trackpadScrollCausesScale, Offset trackpadScrollToScaleFactor);

    int64_t pointerCount() const;

    DragStartBehavior dragStartBehavior;
    GestureScaleStartCallback onStart;
    GestureScaleUpdateCallback onUpdate;
    GestureScaleEndCallback onEnd;
    bool trackpadScrollCausesScale;
    Offset trackpadScrollToScaleFactor;

    void addAllowedPointer(const PointerDownEvent& event) override;
    bool isPointerPanZoomAllowed(const PointerPanZoomStartEvent& event) override;
    void addAllowedPointerPanZoom(const PointerPanZoomStartEvent& event) override;
    void handleEvent(const PointerEvent& event) override;

private:
    _ScaleState _state;
    std::shared_ptr<Matrix4> _lastTransform;
    Offset _initialFocalPoint;
    std::shared_ptr<Offset> _currentFocalPoint;
    double _initialSpan;
    double _currentSpan;
    double _initialHorizontalSpan;
    double _currentHorizontalSpan;
    double _initialVerticalSpan;
    double _currentVerticalSpan;
    Offset _localFocalPoint;
    std::shared_ptr<_LineBetweenPointers> _initialLine;
    std::shared_ptr<_LineBetweenPointers> _currentLine;
    std::map<int64_t, Offset> _pointerLocations;
    std::vector<int64_t> _pointerQueue;
    std::map<int64_t, std::shared_ptr<VelocityTracker>> _velocityTrackers;
    std::shared_ptr<VelocityTracker> _scaleVelocityTracker;
    Offset _delta;
    std::map<int64_t, std::shared_ptr<_PointerPanZoomData>> _pointerPanZooms;
    double _initialPanZoomScaleFactor;
    double _initialPanZoomRotationFactor;
    std::shared_ptr<Duration> _initialEventTimestamp;

    double _pointerScaleFactor() const;
    double _pointerHorizontalScaleFactor() const;
    double _pointerVerticalScaleFactor() const;
    double _scaleFactor() const;
    double _horizontalScaleFactor() const;
    double _verticalScaleFactor() const;
    double _computeRotationFactor() const;

    void _update();
    void _updateLines();
    bool _reconfigure(int64_t pointer);
    void _advanceStateMachine(bool shouldStartIfAccepted, const PointerEvent& event);
    void stopTrackingIfPointerNoLongerDown(const PointerEvent& event);
};
} // namespace keels
#endif // SCALE_H

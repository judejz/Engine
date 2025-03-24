#include "scale.h"
#include "constants.h"

namespace keels {

_PointerPanZoomData::_PointerPanZoomData(
    const std::shared_ptr<ScaleGestureRecognizer> &parent,
    std::shared_ptr<PointerPanZoomStartEvent> event)
    : parent(parent), _position(event->getPosition()), _pan(Offset()),
      _scale(1), _rotation(0) {}

_PointerPanZoomData::_PointerPanZoomData(
    const std::shared_ptr<ScaleGestureRecognizer> &parent,
    std::shared_ptr<PointerPanZoomUpdateEvent> event)
    : parent(parent), _position(event->getPosition()), _pan(event->getPan()),
      _scale(event->getscale()), _rotation(event->getRotation()) {}

Offset _PointerPanZoomData::focalPoint() const {
    // If trackpad scrolling causes scaling, return the position directly.
    if (parent->trackpadScrollCausesScale) {
        return _position;
    }
    // Otherwise, return the position adjusted by the pan offset.
    return _position + _pan;
}

double _PointerPanZoomData::scale() const {
    // If trackpad scrolling causes scaling, adjust the scale factor based on the pan offset.
    if (parent->trackpadScrollCausesScale) {
        return _scale * std::exp(
            (_pan.dx() * parent->trackpadScrollToScaleFactor.dx()) +
            (_pan.dy() * parent->trackpadScrollToScaleFactor.dy())
        );
    }
    return _scale;
}

double _PointerPanZoomData::rotation() const {
    return _rotation;
}

std::string _PointerPanZoomData::toString() const {
  // parent is just a pointer, cannot call toString() on it.
    return "_PointerPanZoomData(_position: " + _position.toString() + ", _pan: " + _pan.toString() + ", _scale: " + std::to_string(_scale) + ", _rotation: " + std::to_string(_rotation) + ")";
}

ScaleStartDetails::ScaleStartDetails(Offset focalPoint, Offset localFocalPoint, int64_t pointerCount, std::shared_ptr<Duration> sourceTimeStamp)
    : focalPoint(focalPoint), localFocalPoint(localFocalPoint), pointerCount(pointerCount), sourceTimeStamp(sourceTimeStamp) {}

std::string ScaleStartDetails::toString() const {
    return "ScaleStartDetails(focalPoint: " + focalPoint.toString() + ", localFocalPoint: " + localFocalPoint.toString() + ", pointerCount: " + std::to_string(pointerCount) + ")";
}

ScaleUpdateDetails::ScaleUpdateDetails(Offset focalPoint, Offset localFocalPoint, double scale, double horizontalScale, double verticalScale, double rotation, Offset focalPointDelta, int64_t pointerCount, std::shared_ptr<Duration> sourceTimeStamp)
    : focalPoint(focalPoint), localFocalPoint(localFocalPoint), scale(scale), horizontalScale(horizontalScale), verticalScale(verticalScale), rotation(rotation), focalPointDelta(focalPointDelta), pointerCount(pointerCount), sourceTimeStamp(sourceTimeStamp) {}

std::string ScaleUpdateDetails::toString() const {
    return "ScaleUpdateDetails(focalPoint: " + focalPoint.toString() + ", localFocalPoint: " + localFocalPoint.toString() + ", scale: " + std::to_string(scale) + ", horizontalScale: " + std::to_string(horizontalScale) + ", verticalScale: " + std::to_string(verticalScale) + ", rotation: " + std::to_string(rotation) + ", pointerCount: " + std::to_string(pointerCount) + ", focalPointDelta: " + focalPointDelta.toString() + ", sourceTimeStamp: " + sourceTimeStamp->toString() + ")";
}

ScaleEndDetails::ScaleEndDetails(Velocity velocity, double scaleVelocity, int64_t pointerCount)
    : velocity(velocity), scaleVelocity(scaleVelocity), pointerCount(pointerCount) {}

std::string ScaleEndDetails::toString() const {
    return "ScaleEndDetails(velocity: " + velocity.toString() + ", scaleVelocity: " + std::to_string(scaleVelocity) + ", pointerCount: " + std::to_string(pointerCount) + ")";
}

bool _isFlingGesture(const Velocity& velocity) {
    double speedSquared = velocity.pixelsPerSecond.distanceSquared(); // Need to implement Velocity's member method
    return speedSquared > kMinFlingVelocity * kMinFlingVelocity;
}

_LineBetweenPointers::_LineBetweenPointers(Offset pointerStartLocation, int64_t pointerStartId, Offset pointerEndLocation, int64_t pointerEndId)
    : pointerStartLocation(pointerStartLocation), pointerStartId(pointerStartId), pointerEndLocation(pointerEndLocation), pointerEndId(pointerEndId) {}

ScaleGestureRecognizer::ScaleGestureRecognizer(
    std::optional<std::string> debugOwner,
    std::optional<std::set<PointerDeviceKind>> supportedDevices,
    std::optional<AllowedButtonsFilter> allowedButtonsFilter,
    DragStartBehavior dragStartBehavior,
    bool trackpadScrollCausesScale,
    Offset trackpadScrollToScaleFactor)
    : OneSequenceGestureRecognizer(debugOwner, supportedDevices, allowedButtonsFilter),
      dragStartBehavior(dragStartBehavior),
      trackpadScrollCausesScale(trackpadScrollCausesScale),
      trackpadScrollToScaleFactor(trackpadScrollToScaleFactor),
      _state(_ScaleState::ready),
      _initialSpan(0.0),
      _currentSpan(0.0),
      _initialHorizontalSpan(0.0),
      _currentHorizontalSpan(0.0),
      _initialVerticalSpan(0.0),
      _currentVerticalSpan(0.0),
      _initialPanZoomScaleFactor(1.0),
      _initialPanZoomRotationFactor(0.0) {}

int64_t ScaleGestureRecognizer::pointerCount() const {
    return (2 * _pointerPanZooms.size()) + _pointerQueue.size();
}

void ScaleGestureRecognizer::addAllowedPointer(
    std::shared_ptr<PointerDownEvent> &event) {
    OneSequenceGestureRecognizer::addAllowedPointer(event);
    _velocityTrackers[event->getPointer()] =
        std::make_shared<VelocityTracker>(event->getKind());
    _initialEventTimestamp = std::make_shared<Duration>(event->getTimeStamp());
    if (_state == _ScaleState::ready) {
        _state = _ScaleState::possible;
        _initialSpan = 0.0;
        _currentSpan = 0.0;
        _initialHorizontalSpan = 0.0;
        _currentHorizontalSpan = 0.0;
        _initialVerticalSpan = 0.0;
        _currentVerticalSpan = 0.0;
    }
}

bool ScaleGestureRecognizer::isPointerPanZoomAllowed(
    std::shared_ptr<PointerPanZoomStartEvent> &event) {
    return true;
}

void ScaleGestureRecognizer::addAllowedPointerPanZoom(
    std::shared_ptr<PointerPanZoomStartEvent> &event) {
    OneSequenceGestureRecognizer::addAllowedPointerPanZoom(event);
    startTrackingPointer(event->getPointer(), event->getTransform());
    _velocityTrackers[event->getPointer()] =
        std::make_shared<VelocityTracker>(event->getKind());
    _initialEventTimestamp = std::make_shared<Duration>(event->getTimeStamp());
    if (_state == _ScaleState::ready) {
        _state = _ScaleState::possible;
        _initialPanZoomScaleFactor = 1.0;
        _initialPanZoomRotationFactor = 0.0;
    }
}

void ScaleGestureRecognizer::handleEvent(std::shared_ptr<PointerEvent> event) {
    assert(_state != _ScaleState::ready);
    bool didChangeConfiguration = false;
    bool shouldStartIfAccepted = false;

    // Handle different logic based on the event type
    if (event->getType() == PointerEventType::kPointerMove || event->getType() == PointerEventType::kTransPointerMove) {
        std::shared_ptr<PointerMoveEvent> moveEvent = std::static_pointer_cast<PointerMoveEvent>(event);
        // Need to implement VelocityTracker's member method
        _velocityTrackers[moveEvent->getPointer()]->addPosition(moveEvent->getTimeStamp(), moveEvent->getPosition());
        _pointerLocations[moveEvent->getPointer()] = moveEvent->getPosition();
        shouldStartIfAccepted = true;
        _lastTransform = moveEvent->getTransform();
    } else if (event->getType() == PointerEventType::kPointerDown || event->getType() == PointerEventType::kTransPointerDown) {
        std::shared_ptr<PointerDownEvent> downEvent = std::static_pointer_cast<PointerDownEvent>(event);
        _pointerLocations[downEvent->getPointer()] = downEvent->getPosition();
        _pointerQueue.push_back(downEvent->getPointer());
        didChangeConfiguration = true;
        shouldStartIfAccepted = true;
        _lastTransform = downEvent->getTransform();
    } else if (event->getType() == PointerEventType::kPointerUp || event->getType() == PointerEventType::kPointerCancel 
        || event->getType() == PointerEventType::kTransPointerUp || event->getType() == PointerEventType::kTransPointerCancel) {
        // Need to implement PointerEvent's member method
        _pointerLocations.erase(event->getPointer());
        for (auto it = _pointerQueue.begin(); it != _pointerQueue.end();) {
            if (*it == event->getPointer()) {
                _pointerQueue.erase(it);
                break;
            }
        }
        didChangeConfiguration = true;
        _lastTransform = event->getTransform();
    } else if (event->getType() == PointerEventType::kPointerPanZoomStart || event->getType() == PointerEventType::kTransPointerPanZoomStart) {
        std::shared_ptr<PointerPanZoomStartEvent> panZoomStartEvent = std::static_pointer_cast<PointerPanZoomStartEvent>(event);
        assert(_pointerPanZooms.find(panZoomStartEvent->getPointer()) == _pointerPanZooms.end());
        _pointerPanZooms[panZoomStartEvent->getPointer()] =
            std::make_shared<_PointerPanZoomData>(
                std::static_pointer_cast<ScaleGestureRecognizer>(
                    shared_from_this()),
                panZoomStartEvent);
        didChangeConfiguration = true;
        shouldStartIfAccepted = true;
        _lastTransform = panZoomStartEvent->getTransform();
    } else if (event->getType() == PointerEventType::kPointerPanZoomUpdate || event->getType() == PointerEventType::kTransPointerPanZoomUpdate) {
        std::shared_ptr<PointerPanZoomUpdateEvent> panZoomUpdateEvent = std::static_pointer_cast<PointerPanZoomUpdateEvent>(event);
        assert(_pointerPanZooms.find(panZoomUpdateEvent->getPointer()) != _pointerPanZooms.end());
        if (!panZoomUpdateEvent->isSynthesized() && !trackpadScrollCausesScale) {
            _velocityTrackers[panZoomUpdateEvent->getPointer()]->addPosition(panZoomUpdateEvent->getTimeStamp(), panZoomUpdateEvent->getPan());
        }
        _pointerPanZooms[panZoomUpdateEvent->getPointer()] =
            std::make_shared<_PointerPanZoomData>(
                std::static_pointer_cast<ScaleGestureRecognizer>(
                    shared_from_this()),
                panZoomUpdateEvent);
        _lastTransform = panZoomUpdateEvent->getTransform();
        shouldStartIfAccepted = true;
    } else if (event->getType() == PointerEventType::kPointerPanZoomEnd || event->getType() == PointerEventType::kTransPointerPanZoomEnd) {
        std::shared_ptr<PointerPanZoomEndEvent> panZoomEndEvent = std::static_pointer_cast<PointerPanZoomEndEvent>(event);
        assert(_pointerPanZooms.find(panZoomEndEvent->getPointer()) != _pointerPanZooms.end());
        _pointerPanZooms.erase(panZoomEndEvent->getPointer());
        didChangeConfiguration = true;
    }

    _updateLines();
    _update();

    if (!didChangeConfiguration || _reconfigure(event->getPointer())) {
        _advanceStateMachine(shouldStartIfAccepted, event);
    }
    stopTrackingIfPointerNoLongerDown(event);
}

double ScaleGestureRecognizer::_pointerScaleFactor() const {
    // Calculate the scale factor based on the initial and current spans.
    return _initialSpan > 0.0 ? _currentSpan / _initialSpan : 1.0;
}

double ScaleGestureRecognizer::_pointerHorizontalScaleFactor() const {
    // Calculate the horizontal scale factor based on the initial and current horizontal spans.
    return _initialHorizontalSpan > 0.0 ? _currentHorizontalSpan / _initialHorizontalSpan : 1.0;
}

double ScaleGestureRecognizer::_pointerVerticalScaleFactor() const {
    // Calculate the vertical scale factor based on the initial and current vertical spans.
    return _initialVerticalSpan > 0.0 ? _currentVerticalSpan / _initialVerticalSpan : 1.0;
}

double ScaleGestureRecognizer::_scaleFactor() const {
    // Calculate the overall scale factor.
    double scale = _pointerScaleFactor();
    for (const auto& p : _pointerPanZooms) {
        scale *= p.second->scale() / _initialPanZoomScaleFactor;
    }
    return scale;
}

double ScaleGestureRecognizer::_horizontalScaleFactor() const {
    // Calculate the overall horizontal scale factor.
    double scale = _pointerHorizontalScaleFactor();
    for (const auto& p : _pointerPanZooms) {
        scale *= p.second->scale() / _initialPanZoomScaleFactor;
    }
    return scale;
}

double ScaleGestureRecognizer::_verticalScaleFactor() const {
    // Calculate the overall vertical scale factor.
    double scale = _pointerVerticalScaleFactor();
    for (const auto& p : _pointerPanZooms) {
        scale *= p.second->scale() / _initialPanZoomScaleFactor;
    }
    return scale;
}

double ScaleGestureRecognizer::_computeRotationFactor() const {
    double factor = 0.0;
    // If both initial and current lines exist, calculate the rotation factor.
    if (_initialLine && _currentLine) {
        double fx = _initialLine->pointerStartLocation.dx();
        double fy = _initialLine->pointerStartLocation.dy();
        double sx = _initialLine->pointerEndLocation.dx();
        double sy = _initialLine->pointerEndLocation.dy();

        double nfx = _currentLine->pointerStartLocation.dx();
        double nfy = _currentLine->pointerStartLocation.dy();
        double nsx = _currentLine->pointerEndLocation.dx();
        double nsy = _currentLine->pointerEndLocation.dy();

        double angle1 = std::atan2(fy - sy, fx - sx);
        double angle2 = std::atan2(nfy - nsy, nfx - nsx);

        factor = angle2 - angle1;
    }
    // Add the rotation from each PointerPanZoomData.
    for (const auto& p : _pointerPanZooms) {
        factor += p.second->rotation();
    }
    // Subtract the initial rotation factor.
    factor -= _initialPanZoomRotationFactor;
    return factor;
}

void ScaleGestureRecognizer::_update() {
    std::shared_ptr<Offset> previousFocalPoint = _currentFocalPoint;

    // Calculate the focal point.
    Offset focalPoint = Offset();
    for (const auto& pointer : _pointerLocations) {
        focalPoint = focalPoint + pointer.second;
    }
    for (const auto& p : _pointerPanZooms) {
        focalPoint = focalPoint + p.second->focalPoint();
    }
    _currentFocalPoint = std::make_shared<Offset>(focalPoint / std::max(1.0, static_cast<double>(_pointerLocations.size() + _pointerPanZooms.size())));

    if (!previousFocalPoint) {
        _localFocalPoint = PointerEvent::transformPosition(_lastTransform.get(), *_currentFocalPoint);
        _delta = Offset();
    } else {
        Offset localPreviousFocalPoint = _localFocalPoint;
        _localFocalPoint = PointerEvent::transformPosition(_lastTransform.get(), *_currentFocalPoint);
        _delta = _localFocalPoint - localPreviousFocalPoint;
    }

    int64_t count = _pointerLocations.size();

    Offset pointerFocalPoint = Offset();
    for (const auto& pointer : _pointerLocations) {
        pointerFocalPoint = pointerFocalPoint + pointer.second;
    }
    if (count > 0) {
        pointerFocalPoint = pointerFocalPoint / static_cast<double>(count);
    }

    // Span is the average deviation of the focal point. Horizontal and vertical spans are the average horizontal and vertical deviations of the focal point respectively.
    double totalDeviation = 0.0;
    double totalHorizontalDeviation = 0.0;
    double totalVerticalDeviation = 0.0;
    for (const auto& pointer : _pointerLocations) {
        totalDeviation += (pointerFocalPoint - pointer.second).distance(); // Need to implement Offset's member method
        totalHorizontalDeviation += std::abs(pointerFocalPoint.dx() - pointer.second.dx());
        totalVerticalDeviation += std::abs(pointerFocalPoint.dy() - pointer.second.dy());
    }
    _currentSpan = count > 0 ? totalDeviation / static_cast<double>(count) : 0.0;
    _currentHorizontalSpan = count > 0 ? totalHorizontalDeviation / static_cast<double>(count) : 0.0;
    _currentVerticalSpan = count > 0 ? totalVerticalDeviation / static_cast<double>(count) : 0.0;
}

void ScaleGestureRecognizer::_updateLines() {
    size_t count = _pointerLocations.size();
    assert(_pointerQueue.size() >= count);
    /// Reconfigure _initialLine when there is only one pointer registered.
    if (count < 2) {
        _initialLine = _currentLine;
    } else if (_initialLine &&
        _initialLine->pointerStartId == _pointerQueue[0] &&
        _initialLine->pointerEndId == _pointerQueue[1]) {
        /// Update rotation, set _currentLine.
        _currentLine = std::make_shared<_LineBetweenPointers>(
            _pointerLocations.find(_pointerQueue[0])->second,
            _pointerQueue[0],
            _pointerLocations.find(_pointerQueue[1])->second,
            _pointerQueue[1]
        );
    } else {
        /// A new rotation process is about to start, set _initialLine.
        _initialLine = std::make_shared<_LineBetweenPointers>(
            _pointerLocations.find(_pointerQueue[0])->second,
            _pointerQueue[0],
            _pointerLocations.find(_pointerQueue[1])->second,
            _pointerQueue[1]
        );
        _currentLine = _initialLine;
    }
}

bool ScaleGestureRecognizer::_reconfigure(int64_t pointer) {
    _initialFocalPoint = *_currentFocalPoint;
    _initialSpan = _currentSpan;
    _initialLine = _currentLine;
    _initialHorizontalSpan = _currentHorizontalSpan;
    _initialVerticalSpan = _currentVerticalSpan;
    if (_pointerPanZooms.empty()) {
        _initialPanZoomScaleFactor = 1.0;
        _initialPanZoomRotationFactor = 0.0;
    } else {
        _initialPanZoomScaleFactor = _scaleFactor() / _pointerScaleFactor();
        for (const auto& p : _pointerPanZooms) {
            _initialPanZoomRotationFactor += p.second->rotation();
        }
    }
    if (_state == _ScaleState::started) {
        if (onEnd) {
            std::shared_ptr<VelocityTracker> tracker = _velocityTrackers[pointer];
            Velocity velocity = tracker->getVelocity();
            if (_isFlingGesture(velocity)) {
                Offset pixelsPerSecond = velocity.pixelsPerSecond;
                if (pixelsPerSecond.distanceSquared() > kMaxFlingVelocity * kMaxFlingVelocity) {
                    velocity = Velocity((pixelsPerSecond / pixelsPerSecond.distance()) * kMaxFlingVelocity);
                }
                invokeCallback("onEnd", std::function<void()>([&](){
                    double scaleVelocity = _scaleVelocityTracker ? _scaleVelocityTracker->getVelocity().pixelsPerSecond.dx() : -1;
                    onEnd(ScaleEndDetails(velocity, scaleVelocity, pointerCount()));
                }));
            } else {
                invokeCallback("onEnd", std::function<void()>([&](){
                    double scaleVelocity = _scaleVelocityTracker ? _scaleVelocityTracker->getVelocity().pixelsPerSecond.dx() : -1;
                    onEnd(ScaleEndDetails(Velocity::zero, scaleVelocity, pointerCount()));
                }));
            }
        }
        _state = _ScaleState::accepted;
        _scaleVelocityTracker = std::make_shared<VelocityTracker>(PointerDeviceKind::TOUCH);
        return false;
    }
    _scaleVelocityTracker = std::make_shared<VelocityTracker>(PointerDeviceKind::TOUCH);
    return true;
}

void ScaleGestureRecognizer::_dispatchOnStartCallbackIfNeeded() {
    assert(_state == _ScaleState::started);
    if (onStart) {
        invokeCallback("onStart", std::function<void()>([&](){
            onStart(ScaleStartDetails(
                _currentFocalPoint ? *_currentFocalPoint : Offset::zero,
                _localFocalPoint,
                pointerCount(),
                _initialEventTimestamp
            ));
        }));
    }
    _initialEventTimestamp = nullptr;
}

void ScaleGestureRecognizer::_advanceStateMachine(bool shouldStartIfAccepted, std::shared_ptr<PointerEvent> event) {
    if (_state == _ScaleState::ready) {
        _state = _ScaleState::possible;
    }
    if (_state == _ScaleState::possible) {
        double spanDelta = std::abs(_currentSpan - _initialSpan);
        double focalPointDelta = (*_currentFocalPoint - _initialFocalPoint).distance();
        if (spanDelta > computeScaleSlop(event->getKind()) || focalPointDelta > computePanSlop(event->getKind(), gestureSettings) ||
            std::max(_scaleFactor() / _pointerScaleFactor(), _pointerScaleFactor() / _scaleFactor()) > 1.05) {
            resolve(GestureDisposition::accepted);
        }
    } else if (_state >= _ScaleState::accepted) {
        resolve(GestureDisposition::accepted);
    }
    if (_state == _ScaleState::accepted && shouldStartIfAccepted) {
        _initialEventTimestamp = std::make_shared<Duration>(event->getTimeStamp());
        _state = _ScaleState::started;
        _dispatchOnStartCallbackIfNeeded();
    }
    if (_state == _ScaleState::started) {
        if (_scaleVelocityTracker) {
            _scaleVelocityTracker->addPosition(event->getTimeStamp(), Offset(_scaleFactor(), 0.0));
        }
        if (onUpdate) {
            invokeCallback("onUpdate", std::function<void()>([&](){
                onUpdate(ScaleUpdateDetails(
                    *_currentFocalPoint,
                    _localFocalPoint,
                    _scaleFactor(),
                    _horizontalScaleFactor(),
                    _verticalScaleFactor(),
                    _computeRotationFactor(),
                    _delta,
                    pointerCount(),
                    std::make_shared<Duration>(event->getTimeStamp())
                ));
            }));
        }
    }
}

void ScaleGestureRecognizer::acceptGesture(int pointer) {
    if (_state != _ScaleState::possible) {
        return;
    }
    _state = _ScaleState::started;
    _dispatchOnStartCallbackIfNeeded();
    if (dragStartBehavior == DragStartBehavior::start) {
        _initialFocalPoint = *_currentFocalPoint;
        _initialSpan = _currentSpan;
        _initialLine = _currentLine;
        _initialHorizontalSpan = _currentHorizontalSpan;
        _initialVerticalSpan = _currentVerticalSpan;
        if (_pointerPanZooms.empty()) {
            _initialPanZoomScaleFactor = 1.0;
            _initialPanZoomRotationFactor = 0.0;
        } else {
            _initialPanZoomScaleFactor = _scaleFactor() / _pointerScaleFactor();
            for (const auto& p : _pointerPanZooms) {
                _initialPanZoomRotationFactor += p.second->rotation();
            }
        }
    }
}

void ScaleGestureRecognizer::rejectGesture(int pointer) {
    _pointerPanZooms.erase(pointer);
    _pointerLocations.erase(pointer);
    _pointerQueue.erase(std::remove(_pointerQueue.begin(), _pointerQueue.end(), pointer), _pointerQueue.end());
    stopTrackingPointer(pointer);
}

void ScaleGestureRecognizer::didStopTrackingLastPointer(int pointer) {
    switch (_state) {
        case _ScaleState::possible:
            resolve(GestureDisposition::rejected);
            break;
        case _ScaleState::ready:
            assert(false);  // We should have not seen a pointer yet
            break;
        case _ScaleState::accepted:
            break;
        case _ScaleState::started:
            assert(false);  // We should be in the accepted state when user is done
    }
    _state = _ScaleState::ready;
}

void ScaleGestureRecognizer::stopTrackingIfPointerNoLongerDown(std::shared_ptr<PointerEvent> event) {
    if (event->getType() == PointerEventType::kPointerUp || event->getType() == PointerEventType::kTransPointerUp ||
        event->getType() == PointerEventType::kPointerCancel || event->getType() == PointerEventType::kTransPointerCancel ||
        event->getType() == PointerEventType::kPointerPanZoomEnd || event->getType() == PointerEventType::kTransPointerPanZoomEnd) {
        stopTrackingPointer(event->getPointer());
    }
}
} // namespace keels

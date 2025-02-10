#include "scale.h"
#include "constants.h"

// 实现细节省略，仅保留结构
namespace keels {

_PointerPanZoomData::_PointerPanZoomData(const std::shared_ptr<ScaleGestureRecognizer>& parent, const PointerPanZoomStartEvent& event)
    : parent(parent), _position(event.position), _pan(Offset()), _scale(1), _rotation(0) {}

// _PointerPanZoomData::_PointerPanZoomData(const std::shared_ptr<ScaleGestureRecognizer>& parent, const PointerPanZoomUpdateEvent& event)
//     : parent(parent), _position(event.position), _pan(event.pan), _scale(event.scale), _rotation(event.rotation) {}

Offset _PointerPanZoomData::focalPoint() const {
    if (parent->trackpadScrollCausesScale) {
        return _position;
    }
    return _position + _pan;
}

double _PointerPanZoomData::scale() const {
    if (parent->trackpadScrollCausesScale) {
        // 需要实现math.exp等函数
        return _scale * /*math.exp*/(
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
  // parent just a pointer, can't call toString()
    return "_PointerPanZoomData(_position: " + _position.toString() + ", _pan: " + _pan.toString() + ", _scale: " + std::to_string(_scale) + ", _rotation: " + std::to_string(_rotation) + ")";
}

ScaleStartDetails::ScaleStartDetails(Offset focalPoint, Offset localFocalPoint, int64_t pointerCount, std::shared_ptr<Duration> sourceTimeStamp)
    : focalPoint(focalPoint), localFocalPoint(localFocalPoint), pointerCount(pointerCount), sourceTimeStamp(sourceTimeStamp) {}

std::string ScaleStartDetails::toString() const {
    return "ScaleStartDetails(focalPoint: " + focalPoint.toString() + ", localFocalPoint: " + localFocalPoint.toString() + ", pointersCount: " + std::to_string(pointerCount) + ")";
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
    double speedSquared = velocity.pixelsPerSecond.distanceSquared(); // 需要实现Velocity的成员方法
    return speedSquared > kMinFlingVelocity * kMinFlingVelocity;
}

_LineBetweenPointers::_LineBetweenPointers(Offset pointerStartLocation, int64_t pointerStartId, Offset pointerEndLocation, int64_t pointerEndId)
    : pointerStartLocation(pointerStartLocation), pointerStartId(pointerStartId), pointerEndLocation(pointerEndLocation), pointerEndId(pointerEndId) {}

ScaleGestureRecognizer::ScaleGestureRecognizer(std::string debugOwner, std::set<PointerDeviceKind> supportedDevices, AllowedButtonsFilter allowedButtonsFilter, DragStartBehavior dragStartBehavior, bool trackpadScrollCausesScale, Offset trackpadScrollToScaleFactor)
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

void ScaleGestureRecognizer::addAllowedPointer(const PointerDownEvent& event) {
    // OneSequenceGestureRecognizer::addAllowedPointer(event);
    // _velocityTrackers[event.pointer_] = std::make_shared<VelocityTracker>(event.kind);
    // _initialEventTimestamp = event.timeStamp_;
    // if (_state == _ScaleState::ready) {
    //     _state = _ScaleState::possible;
    //     _initialSpan = 0.0;
    //     _currentSpan = 0.0;
    //     _initialHorizontalSpan = 0.0;
    //     _currentHorizontalSpan = 0.0;
    //     _initialVerticalSpan = 0.0;
    //     _currentVerticalSpan = 0.0;
    // }
}

bool ScaleGestureRecognizer::isPointerPanZoomAllowed(const PointerPanZoomStartEvent& event) {
    return true;
}

void ScaleGestureRecognizer::addAllowedPointerPanZoom(const PointerPanZoomStartEvent& event) {
    // OneSequenceGestureRecognizer::addAllowedPointerPanZoom(event);
    // startTrackingPointer(event.pointer_, event.transform); // 需要实现OneSequenceGestureRecognizer的成员方法
    // _velocityTrackers[event.pointer_] = std::make_shared<VelocityTracker>(event.kind);
    // _initialEventTimestamp = event.timeStamp_;
    // if (_state == _ScaleState::ready) {
    //     _state = _ScaleState::possible;
    //     _initialPanZoomScaleFactor = 1.0;
    //     _initialPanZoomRotationFactor = 0.0;
    // }
}

void ScaleGestureRecognizer::handleEvent(const PointerEvent& event) {
    assert(_state != _ScaleState::ready);
    bool didChangeConfiguration = false;
    bool shouldStartIfAccepted = false;

    // 根据event类型不同，处理不同的逻辑
    if (event.type() == PointerEventType::kPointerMove) {
        const PointerMoveEvent& moveEvent = dynamic_cast<const PointerMoveEvent&>(event);
        // 需要实现VelocityTracker的成员方法
        _velocityTrackers[moveEvent.pointer_]->addPosition(moveEvent.timeStamp_, moveEvent.position);
        _pointerLocations[moveEvent.pointer_] = moveEvent.position;
        shouldStartIfAccepted = true;
        _lastTransform = moveEvent.transform;
    } else if (event.type() == PointerEventType::kPointerDown) {
        const PointerDownEvent& downEvent = dynamic_cast<const PointerDownEvent&>(event);
        _pointerLocations[downEvent.pointer_] = downEvent.position;
        _pointerQueue.push_back(downEvent.pointer_);
        didChangeConfiguration = true;
        shouldStartIfAccepted = true;
        _lastTransform = downEvent.transform;
    } else if (event.type() == PointerEventType::kPointerUp || event.type() == PointerEventType::kPointerCancel) {
        // 需要实现PointerEvent的成员方法
        _pointerLocations.erase(event.pointer_());
        _pointerQueue.erase(std::remove(_pointerQueue.begin(), _pointerQueue.end(), event.pointer_()), _pointerQueue.end());
        didChangeConfiguration = true;
        _lastTransform = event.transform();
    } else if (event.type() == PointerEventType::kPointerPanZoomStart) {
        const PointerPanZoomStartEvent& panZoomStartEvent = dynamic_cast<const PointerPanZoomStartEvent&>(event);
        assert(_pointerPanZooms.find(panZoomStartEvent.pointer_) == _pointerPanZooms.end());
        _pointerPanZooms[panZoomStartEvent.pointer_] = std::make_shared<_PointerPanZoomData>(this, panZoomStartEvent);
        didChangeConfiguration = true;
        shouldStartIfAccepted = true;
        _lastTransform = panZoomStartEvent.transform;
    } else if (event.type() == PointerEventType::kPointerPanZoomUpdate) {
        const PointerPanZoomUpdateEvent& panZoomUpdateEvent = dynamic_cast<const PointerPanZoomUpdateEvent&>(event);
        assert(_pointerPanZooms.find(panZoomUpdateEvent.pointer_) != _pointerPanZooms.end());
        if (!panZoomUpdateEvent.synthesized && !trackpadScrollCausesScale) {
            _velocityTrackers[panZoomUpdateEvent.pointer_]->addPosition(panZoomUpdateEvent.timeStamp_, panZoomUpdateEvent.pan);
        }
        _pointerPanZooms[panZoomUpdateEvent.pointer_] = std::make_shared<_PointerPanZoomData>(this, panZoomUpdateEvent);
        _lastTransform = panZoomUpdateEvent.transform;
        shouldStartIfAccepted = true;
    } else if (event.type() == PointerEventType::kPointerPanZoomEnd) {
        const PointerPanZoomEndEvent& panZoomEndEvent = dynamic_cast<const PointerPanZoomEndEvent&>(event);
        assert(_pointerPanZooms.find(panZoomEndEvent.pointer_) != _pointerPanZooms.end());
        _pointerPanZooms.erase(panZoomEndEvent.pointer_);
        didChangeConfiguration = true;
    }

    _updateLines();
    _update();

    if (!didChangeConfiguration || _reconfigure(event.pointer_())) {
        _advanceStateMachine(shouldStartIfAccepted, event);
    }
    stopTrackingIfPointerNoLongerDown(event);
}

double ScaleGestureRecognizer::_pointerScaleFactor() const {
    return _initialSpan > 0.0 ? _currentSpan / _initialSpan : 1.0;
}

double ScaleGestureRecognizer::_pointerHorizontalScaleFactor() const {
    return _initialHorizontalSpan > 0.0 ? _currentHorizontalSpan / _initialHorizontalSpan : 1.0;
}

double ScaleGestureRecognizer::_pointerVerticalScaleFactor() const {
    return _initialVerticalSpan > 0.0 ? _currentVerticalSpan / _initialVerticalSpan : 1.0;
}

double ScaleGestureRecognizer::_scaleFactor() const {
    double scale = _pointerScaleFactor();
    for (const auto& p : _pointerPanZooms) {
        scale *= p.second->scale() / _initialPanZoomScaleFactor;
    }
    return scale;
}

double ScaleGestureRecognizer::_horizontalScaleFactor() const {
    double scale = _pointerHorizontalScaleFactor();
    for (const auto& p : _pointerPanZooms) {
        scale *= p.second->scale() / _initialPanZoomScaleFactor;
    }
    return scale;
}

double ScaleGestureRecognizer::_verticalScaleFactor() const {
    double scale = _pointerVerticalScaleFactor();
    for (const auto& p : _pointerPanZooms) {
        scale *= p.second->scale() / _initialPanZoomScaleFactor;
    }
    return scale;
}

double ScaleGestureRecognizer::_computeRotationFactor() const {
    double factor = 0.0;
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
    for (const auto& p : _pointerPanZooms) {
        factor += p.second->rotation();
    }
    factor -= _initialPanZoomRotationFactor;
    return factor;
}

void ScaleGestureRecognizer::_update() {
    std::shared_ptr<Offset> previousFocalPoint = _currentFocalPoint;

    // 计算焦点
    Offset focalPoint = Offset();
    for (const auto& pointer : _pointerLocations) {
        focalPoint += pointer.second;
    }
    for (const auto& p : _pointerPanZooms) {
        focalPoint += p.second->focalPoint();
    }
    _currentFocalPoint = std::make_shared<Offset>(focalPoint / std::max(1.0, static_cast<double>(_pointerLocations.size() + _pointerPanZooms.size())));

    if (!previousFocalPoint) {
        _localFocalPoint = PointerEvent::transformPosition(_lastTransform, *_currentFocalPoint);
        _delta = Offset();
    } else {
        Offset localPreviousFocalPoint = _localFocalPoint;
        _localFocalPoint = PointerEvent::transformPosition(_lastTransform, *_currentFocalPoint);
        _delta = _localFocalPoint - localPreviousFocalPoint;
    }

    int64_t count = _pointerLocations.size();

    Offset pointerFocalPoint = Offset();
    for (const auto& pointer : _pointerLocations) {
        pointerFocalPoint += pointer.second;
    }
    if (count > 0) {
        pointerFocalPoint = pointerFocalPoint / static_cast<double>(count);
    }

    // Span是焦点的平均偏差。水平和垂直Span分别是焦点的水平坐标和垂直坐标的平均偏差。
    double totalDeviation = 0.0;
    double totalHorizontalDeviation = 0.0;
    double totalVerticalDeviation = 0.0;
    for (const auto& pointer : _pointerLocations) {
        totalDeviation += (pointerFocalPoint - pointer.second).distance(); // 需要实现Offset的成员方法
        totalHorizontalDeviation += std::abs(pointerFocalPoint.dx() - pointer.second.dx());
        totalVerticalDeviation += std::abs(pointerFocalPoint.dy() - pointer.second.dy());
    }
    _currentSpan = count > 0 ? totalDeviation / static_cast<double>(count) : 0.0;
    _currentHorizontalSpan = count > 0 ? totalHorizontalDeviation / static_cast<double>(count) : 0.0;
    _currentVerticalSpan = count > 0 ? totalVerticalDeviation / static_cast<double>(count) : 0.0;
}

void ScaleGestureRecognizer::_updateLines() {
    int64_t count = _pointerLocations.size();
    assert(_pointerQueue.size() >= count);
    /// 在只有一个指针注册的情况下，重新配置_initialLine
    if (count < 2) {
        _initialLine = _currentLine;
    } else if (_initialLine &&
        _initialLine->pointerStartId == _pointerQueue[0] &&
        _initialLine->pointerEndId == _pointerQueue[1]) {
        /// 旋转更新，设置_currentLine
        _currentLine = std::make_shared<_LineBetweenPointers>(
            _pointerQueue[0],
            _pointerLocations.find(_pointerQueue[0])->second,
            _pointerQueue[1],
            _pointerLocations.find(_pointerQueue[1])->second
        );
    } else {
        /// 一个新的旋转过程即将到来，设置_initialLine
        _initialLine = std::make_shared<_LineBetweenPointers>(
            _pointerQueue[0],
            _pointerLocations.find(_pointerQueue[0])->second,
            _pointerQueue[1],
            _pointerLocations.find(_pointerQueue[1])->second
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
        // 实现细节省略
    }
    // 实现细节省略
    return false; // 根据实际逻辑返回
}

void ScaleGestureRecognizer::_advanceStateMachine(bool shouldStartIfAccepted, const PointerEvent& event) {
    // 实现细节省略
}

void ScaleGestureRecognizer::stopTrackingIfPointerNoLongerDown(const PointerEvent& event) {
    // 实现细节省略
}
} // namespace keels

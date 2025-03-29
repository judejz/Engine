#include "velocity_tracker.h"
#include <stdexcept>
#include "lsq_solver.h"

namespace keels {

const Velocity Velocity::zero = Velocity(Offset::zero);
const int VelocityTracker::_assumePointerMoveStoppedMilliseconds = 40;
const int VelocityTracker::_historySize = 20;
const int VelocityTracker::_horizonMilliseconds = 100;
const int VelocityTracker::_minSampleSize = 3;
const int IOSScrollViewFlingVelocityTracker::_sampleSize = 20;

Velocity::Velocity(const Offset& pixelsPerSecond) : pixelsPerSecond(pixelsPerSecond) {}

Velocity Velocity::operator-() const {
    return Velocity(-pixelsPerSecond);
}

Velocity Velocity::operator-(const Velocity& other) const {
    return Velocity(pixelsPerSecond - other.pixelsPerSecond);
}

Velocity Velocity::operator+(const Velocity& other) const {
    return Velocity(pixelsPerSecond + other.pixelsPerSecond);
}

Velocity& Velocity::operator=(const Velocity& other) {
    this->pixelsPerSecond = other.pixelsPerSecond;
    return *this;
}

std::size_t Velocity::getHashCode() const {
    return pixelsPerSecond.hashCode();
}

Velocity Velocity::clampMagnitude(double minValue, double maxValue) const {
    assert(minValue >= 0.0);
    assert(maxValue >= 0.0 && maxValue >= minValue);
    double valueSquared = pixelsPerSecond.distanceSquared();
    if (valueSquared > maxValue * maxValue) {
        return Velocity((pixelsPerSecond / pixelsPerSecond.distance()) * maxValue);
    }
    if (valueSquared < minValue * minValue) {
        return Velocity((pixelsPerSecond / pixelsPerSecond.distance()) * minValue);
    }
    return *this;
}

bool Velocity::operator==(const Velocity& other) const {
    return pixelsPerSecond == other.pixelsPerSecond;
}

std::string Velocity::toString() const {
    return "Velocity(" + std::to_string(pixelsPerSecond.dx()) + ", " + std::to_string(pixelsPerSecond.dy()) + ")";
}

VelocityTracker::VelocityTracker(PointerDeviceKind kind) : kind(kind) {
    _samples.resize(VelocityTracker::_historySize, nullptr);
}

void VelocityTracker::addPosition(const Duration& time, const Offset& position) {
    auto stopwatch = getSinceLastSample();
    stopwatch->start();
    stopwatch->reset();
    // assert
    _index += 1;
    if (_index == VelocityTracker::_historySize) {
        _index = 0;
    }
    _samples[_index] = std::make_shared<_PointAtTime>(position, time);
}

std::shared_ptr<VelocityEstimate> VelocityTracker::getVelocityEstimate() {
    auto stopwatch = getSinceLastSample();
    if (stopwatch->elapsedMilliseconds() > _assumePointerMoveStoppedMilliseconds) {
        return std::make_shared<VelocityEstimate>(Offset::zero, 1.0, Duration::Zero(), Offset::zero);
    }

    std::vector<double> x, y, w, time;
    int sampleCount = 0;
    int currentIndex = _index;

    auto newestSample = _samples[currentIndex];
    if (!newestSample) {
        return nullptr;
    }

    _PointAtTime previousSample = *newestSample;
    _PointAtTime oldestSample = *newestSample;

    do {
        auto sample = _samples[currentIndex];
        if (!sample) {
            break;
        }

        double age = (newestSample->time - sample->time).inMicroseconds() / 1000.0;
        double delta = std::abs((sample->time - previousSample.time).inMicroseconds()) / 1000.0;
        previousSample = *sample;
        if (age > _horizonMilliseconds || delta > _assumePointerMoveStoppedMilliseconds) {
            break;
        }

        oldestSample = *sample;
        x.push_back(sample->point.dx());
        y.push_back(sample->point.dy());
        w.push_back(1.0);
        time.push_back(-age);
        currentIndex = (currentIndex == 0 ? _historySize : currentIndex) - 1;

        sampleCount++;
    } while (sampleCount < _historySize);

    if (sampleCount >= _minSampleSize) {
        LeastSquaresSolver xSolver(time, x, w);
        auto xFit = xSolver.solve(2);
        if (xFit.has_value()) {
            LeastSquaresSolver ySolver(time, y, w);
            auto yFit = ySolver.solve(2);
            if (yFit.has_value()) {
                return std::make_shared<VelocityEstimate>(
                    Offset(xFit->coefficients[1] * 1000, yFit->coefficients[1] * 1000),
                    xFit->confidence * yFit->confidence,
                    newestSample->time - oldestSample.time,
                    newestSample->point - oldestSample.point
                );
            }
        }
    }

    return std::make_shared<VelocityEstimate>(
        Offset::zero,
        1.0,
        newestSample->time - oldestSample.time,
        newestSample->point - oldestSample.point
    );
}

Velocity VelocityTracker::getVelocity() {
    auto estimate = getVelocityEstimate();
    if (!estimate || estimate->pixelsPerSecond == Offset::zero) {
        return Velocity::zero;
    }
    return Velocity(estimate->pixelsPerSecond);
}

std::shared_ptr<Stopwatch> VelocityTracker::getSinceLastSample() {
    if (!_stopwatch) {
        _stopwatch = GestureBinding::getInstance().getSamplingClock().stopwatch();
    }
    return _stopwatch;
}

IOSScrollViewFlingVelocityTracker::IOSScrollViewFlingVelocityTracker(PointerDeviceKind kind) : VelocityTracker(kind) {
    _touchSamples.resize(IOSScrollViewFlingVelocityTracker::_sampleSize, nullptr);
}

void IOSScrollViewFlingVelocityTracker::addPosition(const Duration& time, const Offset& position) {
    auto stopwatch = getSinceLastSample();
    stopwatch->start();
    stopwatch->reset();
    // assert
    auto previousPoint = _touchSamples[_index];
    if (previousPoint == nullptr || previousPoint->time < time) {
        _index = (_index + 1) % IOSScrollViewFlingVelocityTracker::_sampleSize;
        _touchSamples[_index] = std::make_shared<_PointAtTime>(position, time);
    } else {
        std::cerr << "The time of the new position must be greater than the time of the previous position." << std::endl;
    }
}

// Computes the velocity using 2 adjacent points in history. When _index = 0,
// it uses the latest point recorded and the point recorded immediately before
// it. The smaller _index is, the earlier in history the points used are.
Offset IOSScrollViewFlingVelocityTracker::_previousVelocityAt(int index) {
    int endIndex = (_index + index) % _sampleSize;
    int startIndex = (_index + index - 1) % _sampleSize;
    std::shared_ptr<_PointAtTime> end = _touchSamples[endIndex];
    std::shared_ptr<_PointAtTime> start = _touchSamples[startIndex];

    if (!end || !start) {
        return Offset::zero;
    }

    int64_t dt = (end->time - start->time).inMicroseconds();
    assert(dt >= 0);

    return dt > 0
        // Convert dt to milliseconds to preserve floating point precision.
        ? (end->point - start->point) * 1000 / (static_cast<double>(dt) / 1000)
        : Offset::zero;
}

Velocity IOSScrollViewFlingVelocityTracker::getVelocity() {
    auto estimate = getVelocityEstimate();
    if (!estimate || estimate->pixelsPerSecond == Offset::zero) {
        return Velocity::zero;
    }
    return Velocity(estimate->pixelsPerSecond);
}

std::shared_ptr<VelocityEstimate> IOSScrollViewFlingVelocityTracker::getVelocityEstimate() {
    // Has user recently moved since last sample?
    auto stopwatch = getSinceLastSample();
    if (stopwatch->elapsedMilliseconds() > VelocityTracker::_assumePointerMoveStoppedMilliseconds) {
        return std::make_shared<VelocityEstimate>(Offset::zero, 1.0, Duration::Zero(), Offset::zero);
    }

    // The velocity estimated using this expression is an approximation of the
    // scroll velocity of an iOS scroll view at the moment the user touch was
    // released, not the final velocity of the iOS pan gesture recognizer
    // installed on the scroll view would report. Typically in an iOS scroll
    // view the velocity values are different between the two, because the
    // scroll view usually slows down when the touch is released.
    Offset estimatedVelocity = _previousVelocityAt(-2) * 0.6
                                + _previousVelocityAt(-1) * 0.35
                                + _previousVelocityAt(0) * 0.05;

    std::shared_ptr<_PointAtTime> newestSample = _touchSamples[_index];
    std::shared_ptr<_PointAtTime> oldestNonNullSample;

    for (int i = 1; i <= _sampleSize; i += 1) {
        oldestNonNullSample = _touchSamples[(_index + i) % _sampleSize];
        if (oldestNonNullSample) {
            break;
        }
    }

    if (!oldestNonNullSample || !newestSample) {
        assert(false && "There must be at least 1 point in _touchSamples");
        return std::make_shared<VelocityEstimate>(Offset::zero, 0.0, Duration::Zero(), Offset::zero);
    } else {
        return std::make_shared<VelocityEstimate>(
            estimatedVelocity,
            1.0,
            newestSample->time - oldestNonNullSample->time,
            newestSample->point - oldestNonNullSample->point
        );
    }
}

std::shared_ptr<VelocityEstimate> MacOSScrollViewFlingVelocityTracker::getVelocityEstimate() {
    // Has user recently moved since last sample?
    auto stopwatch = getSinceLastSample();
    if (stopwatch->elapsedMilliseconds() > VelocityTracker::_assumePointerMoveStoppedMilliseconds) {
        return std::make_shared<VelocityEstimate>(Offset::zero, 1.0, Duration::Zero(), Offset::zero);
    }

    // The velocity estimated using this expression is an approximation of the
    // scroll velocity of a macOS scroll view at the moment the user touch was
    // released.
    Offset estimatedVelocity = _previousVelocityAt(-2) * 0.15
                                + _previousVelocityAt(-1) * 0.65
                                + _previousVelocityAt(0) * 0.2;

    std::shared_ptr<_PointAtTime> newestSample = _touchSamples[_index];
    std::shared_ptr<_PointAtTime> oldestNonNullSample = nullptr;

    for (int i = 1; i <= IOSScrollViewFlingVelocityTracker::_sampleSize; i += 1) {
        oldestNonNullSample = _touchSamples[(_index + i) % IOSScrollViewFlingVelocityTracker::_sampleSize];
        if (oldestNonNullSample) {
            break;
        }
    }

    if (!oldestNonNullSample || !newestSample) {
        assert(false && "There must be at least 1 point in _touchSamples");
        return std::make_shared<VelocityEstimate>(Offset::zero, 0.0, Duration::Zero(), Offset::zero);
    } else {
        return std::make_shared<VelocityEstimate>(estimatedVelocity,
                                                    1.0,
                                                    newestSample->time - oldestNonNullSample->time,
                                                    newestSample->point - oldestNonNullSample->point);
    }
}


} // namespace keels
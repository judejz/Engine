#include "velocity_tracker.h"
#include "lsq_solver.h"
namespace keels {
const Velocity Velocity::zero = Velocity(Offset::zero);

void VelocityTracker::addPosition(const Duration& time, const Offset& position) {
    lastSampleTime = std::chrono::steady_clock::now();
    index = (index + 1) % historySize;
    samples[index] = PointAtTime(position, time);
}

std::optional<VelocityEstimate> VelocityTracker::getVelocityEstimate() {
    auto now = std::chrono::steady_clock::now();
    auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - lastSampleTime).count();
    if (elapsed > assumePointerMoveStoppedMilliseconds) {
        return VelocityEstimate(Offset::zero, 1.0, Duration::Zero(), Offset::zero);
    }

    std::vector<double> x, y, w, time;
    int sampleCount = 0;
    int currentIndex = index;

    auto newestSample = samples[currentIndex];
    if (!newestSample.has_value()) {
        return std::nullopt;
    }

    PointAtTime previousSample = newestSample.value();
    PointAtTime oldestSample = newestSample.value();

    do {
        auto sample = samples[currentIndex];
        if (!sample.has_value()) {
            break;
        }

        double age = (newestSample->time - sample->time).inMicroseconds() / 1000.0;
        double delta = (sample->time - previousSample.time).inMicroseconds() / 1000.0;
        previousSample = sample.value();
        if (age > horizonMilliseconds || delta > assumePointerMoveStoppedMilliseconds) {
            break;
        }

        oldestSample = sample.value();
        x.push_back(sample->point.dx());
        y.push_back(sample->point.dy());
        w.push_back(1.0);
        time.push_back(-age);
        currentIndex = (currentIndex == 0 ? historySize : currentIndex) - 1;

        sampleCount++;
    } while (sampleCount < historySize);

    if (sampleCount >= minSampleSize) {
        LeastSquaresSolver xSolver(time, x, w);
        auto xFit = xSolver.solve(2);
        if (xFit.has_value()) {
            LeastSquaresSolver ySolver(time, y, w);
            auto yFit = ySolver.solve(2);
            if (yFit.has_value()) {
                return VelocityEstimate(
                    Offset(xFit->coefficients[1] * 1000, yFit->coefficients[1] * 1000),
                    xFit->confidence * yFit->confidence,
                    newestSample->time - oldestSample.time,
                    newestSample->point - oldestSample.point
                );
            }
        }
    }

    return VelocityEstimate(
        Offset::zero,
        1.0,
        newestSample->time - oldestSample.time,
        newestSample->point - oldestSample.point
    );
}

Velocity VelocityTracker::getVelocity() {
    auto estimate = getVelocityEstimate();
    if (!estimate.has_value() || estimate->pixelsPerSecond == Offset::zero) {
        return Velocity::zero;
    }
    return Velocity(estimate->pixelsPerSecond);
}

// IOSScrollViewFlingVelocityTracker::addPosition(Duration time, Offset position) {
//     _sinceLastSample = std::chrono::high_resolution_clock::now();
//     assert(_index >= 0 && _index < _sampleSize);
//     assert(_touchSamples[_index] == nullptr || _touchSamples[_index]->time <= time);

//     _index = (_index + 1) % _sampleSize;
//     _touchSamples[_index] = new _PointAtTime(position, time);
// }

// // Computes the velocity using 2 adjacent points in history. When index = 0,
// // it uses the latest point recorded and the point recorded immediately before
// // it. The smaller index is, the earlier in history the points used are.
// Offset IOSScrollViewFlingVelocityTracker::_previousVelocityAt(int index) {
//     int endIndex = (_index + index) % _sampleSize;
//     int startIndex = (_index + index - 1) % _sampleSize;
//     _PointAtTime* end = _touchSamples[endIndex];
//     _PointAtTime* start = _touchSamples[startIndex];

//     if (end == nullptr || start == nullptr) {
//         return Offset::zero();
//     }

//     int dt = std::chrono::duration_cast<std::chrono::microseconds>(end->time - start->time).count();
//     assert(dt >= 0);

//     return dt > 0
//         // Convert dt to milliseconds to preserve floating point precision.
//         ? (end->point - start->point) * 1000 / (static_cast<double>(dt) / 1000)
//         : Offset::zero();
// }

// VelocityEstimate IOSScrollViewFlingVelocityTracker::getVelocityEstimate() {
//     // Has user recently moved since last sample?
//     auto elapsedMilliseconds = std::chrono::duration_cast<std::chrono::milliseconds>(
//         std::chrono::high_resolution_clock::now() - _sinceLastSample).count();
//     if (elapsedMilliseconds > VelocityTracker::_assumePointerMoveStoppedMilliseconds) {
//         return VelocityEstimate(Offset::zero(), 1.0, Duration::zero(), Offset::zero());
//     }

//     // The velocity estimated using this expression is an approximation of the
//     // scroll velocity of an iOS scroll view at the moment the user touch was
//     // released, not the final velocity of the iOS pan gesture recognizer
//     // installed on the scroll view would report. Typically in an iOS scroll
//     // view the velocity values are different between the two, because the
//     // scroll view usually slows down when the touch is released.
//     Offset estimatedVelocity = _previousVelocityAt(-2) * 0.6
//                                 + _previousVelocityAt(-1) * 0.35
//                                 + _previousVelocityAt(0) * 0.05;

//     _PointAtTime* newestSample = _touchSamples[_index];
//     _PointAtTime* oldestNonNullSample = nullptr;

//     for (int i = 1; i <= _sampleSize; i += 1) {
//         oldestNonNullSample = _touchSamples[(_index + i) % _sampleSize];
//         if (oldestNonNullSample != nullptr) {
//             break;
//         }
//     }

//     if (oldestNonNullSample == nullptr || newestSample == nullptr) {
//         assert(false && "There must be at least 1 point in _touchSamples");
//         return VelocityEstimate(Offset::zero(), 0.0, Duration::zero(), Offset::zero());
//     } else {
//         return VelocityEstimate(
//             estimatedVelocity,
//             1.0,
//             newestSample->time - oldestNonNullSample->time,
//             newestSample->point - oldestNonNullSample->point
//         );
//     }
// }


} // namespace keels
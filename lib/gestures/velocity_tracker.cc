#include "velocity_tracker.h"
#include "lsq_solver.h"
namespace flutter {
const Velocity Velocity::zero = Velocity(Offset::Zero());

void VelocityTracker::addPosition(const Duration& time, const Offset& position) {
    lastSampleTime = std::chrono::steady_clock::now();
    index = (index + 1) % historySize;
    samples[index] = PointAtTime(position, time);
}

std::optional<VelocityEstimate> VelocityTracker::getVelocityEstimate() {
    auto now = std::chrono::steady_clock::now();
    auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - lastSampleTime).count();
    if (elapsed > assumePointerMoveStoppedMilliseconds) {
        return VelocityEstimate(Offset::Zero(), 1.0, Duration::Zero(), Offset::Zero());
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
        x.push_back(sample->point.GetX());
        y.push_back(sample->point.GetY());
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
        Offset::Zero(),
        1.0,
        newestSample->time - oldestSample.time,
        newestSample->point - oldestSample.point
    );
}

Velocity VelocityTracker::getVelocity() {
    auto estimate = getVelocityEstimate();
    if (!estimate.has_value() || estimate->pixelsPerSecond == Offset::Zero()) {
        return Velocity::zero;
    }
    return Velocity(estimate->pixelsPerSecond);
}
} // namespace flutter
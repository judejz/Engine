#ifndef FLUTTER_LIB_SCHEDULER_TICKER_H
#define FLUTTER_LIB_SCHEDULER_TICKER_H

#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <functional>
#include <chrono>
#include <future>
#include <atomic>
#include <optional>
#include <cassert>

#include "binding.h"
#include "flutter/lib/base/duration.h"

namespace keels {

using TickerCallback = std::function<void(const Duration&)>;

class Ticker;

class TickerProvider {
public:
    virtual ~TickerProvider() = default;
    virtual std::unique_ptr<class Ticker> createTicker(TickerCallback onTick) = 0;
};

class TickerCanceled : public std::exception {
public:
    explicit TickerCanceled(const Ticker* ticker = nullptr);

    const char* what() const noexcept override;

    const Ticker* ticker() const { return ticker_; }

    private:
    const Ticker* ticker_;
};

/// Represents the future of a Ticker's execution.
/// TODO: TickerFuture is not completely transformed.
class TickerFuture {
public:
    TickerFuture() {}

    TickerFuture(const TickerFuture &other) {
        tickerCompleted_ = other.tickerCompleted_;
        // canceled_ = other.canceled_;
        primaryPromise_ = std::make_shared<std::promise<void>>();
        secondaryPromise_ = nullptr;
    }

    /// Marks the future as completed.
    void Complete();
    /// Marks the future as canceled.
    void Cancel(const Ticker* ticker);

    /// Returns a future that resolves when the Ticker completes or is canceled.
    // std::future<void> GetFuture();

    /// Returns a future that resolves when the Ticker completes or throws if canceled.
    std::future<void> OrCancel();

    /// TODO: whenCompleteOrCancel
    // void whenCompleteOrCancel(VoidCallback callback);

private:
    std::optional<bool> tickerCompleted_ = std::nullopt;
    std::shared_ptr<std::promise<void>> primaryPromise_ = std::make_shared<std::promise<void>>();
    std::shared_ptr<std::promise<void>> secondaryPromise_ = nullptr;
    // bool canceled_;
};
/// Calls a callback once per animation frame.
class Ticker {
public:
    explicit Ticker(TickerCallback on_tick, const std::string& debug_label = "")
        : on_tick_(std::move(on_tick)), debug_label_(debug_label) {
            future_ = std::make_shared<TickerFuture>();
        }

    virtual ~Ticker() {
        dispose(); // Cancel the ticker on destruction
    }

    /// Starts the ticker.
    std::shared_ptr<TickerFuture> Start();

    /// Stops the ticker.
    void Stop(bool canceled = false);

    /// Sets whether the ticker is muted.
    void setMuted(bool muted);
    bool getMuted() const { return muted_; }

    /// Returns whether the ticker is active.
    bool isActive() const { return future_ != nullptr; }

    /// Returns whether the ticker is currently ticking.
    bool isTicking() const {
        if (future_ == nullptr) return false;
        if (muted_) return false;
        if (SchedulerBinding::getInstance().getFramesEnabled()) return true;
        if (SchedulerBinding::getInstance().getSchedulerPhase() != SchedulerPhase::IDLE) return true;
        return false;
    }
    /// Disposes of the ticker.
    virtual void dispose();

    std::shared_ptr<TickerFuture> future_;

 private:
    /// Handles a tick event.
    void Tick(const Duration& timeStamp);

    bool getScheduled() const { return animationID.has_value(); }

    /// Returns whether a tick should be scheduled.
    bool shouldScheduleTick() const { return !getMuted() && isActive() && !getScheduled(); }

    /// Schedules a tick for the next frame.
    void scheduleTick(bool rescheduling = false);

    /// Unschedules the tick.
    void unscheduleTick();

    void absorbTicker(Ticker originalTicker);

    std::atomic<bool> muted_{false};
    std::optional<int> animationID;

    TickerCallback on_tick_;
    std::string debug_label_;
    std::optional<Duration> start_time_ = std::nullopt;
};
}   // namespace keels

#endif  // FLUTTER_LIB_SCHEDULER_TICKER_H
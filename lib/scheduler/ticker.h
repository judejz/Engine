#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <functional>
#include <chrono>
#include <future>
#include <atomic>

class Ticker;

class TickerCanceled : public std::exception {
public:
    explicit TickerCanceled(const Ticker* ticker = nullptr) : ticker_(ticker) {}

    const char* what() const noexcept override {
        if (ticker_) {
            return "This ticker was canceled.";
        }
        return "The ticker was canceled before the \"orCancel\" property was first used.";
    }

    const Ticker* ticker() const { return ticker_; }

    private:
    const Ticker* ticker_;
};

/// Represents the future of a Ticker's execution.
class TickerFuture {
public:
    TickerFuture() : completed_(false), canceled_(false) {}
    /// Marks the future as completed.
    void Complete() {
        if (!completed_.exchange(true)) {
            promise_.set_value();
            if (or_cancel_promise_) {
                or_cancel_promise_->set_value();
            }
        }
    }
    /// Marks the future as canceled.
    void Cancel(const Ticker* ticker) {
        if (!completed_.exchange(true)) {
            canceled_ = true;
            if (or_cancel_promise_) {
                or_cancel_promise_->set_exception(std::make_exception_ptr(TickerCanceled(ticker)));
            }
        }
    }

    /// Returns a future that resolves when the Ticker completes or is canceled.
    std::future<void> GetFuture() {
        return promise_.get_future();
    }

    /// Returns a future that resolves when the Ticker completes or throws if canceled.
    std::future<void> OrCancel() {
        if (!or_cancel_promise_) {
            or_cancel_promise_ = std::make_unique<std::promise<void>>();
            if (completed_.load()) {
                if (canceled_) {
                    or_cancel_promise_->set_exception(std::make_exception_ptr(TickerCanceled()));
                } else {
                    or_cancel_promise_->set_value();
                }
            }
        }
        return or_cancel_promise_->get_future();
    }

private:
    std::promise<void> promise_;
    std::unique_ptr<std::promise<void>> or_cancel_promise_;
    std::atomic<bool> completed_;
    bool canceled_;
};
/// Calls a callback once per animation frame.
class Ticker {
public:
    using TickerCallback = std::function<void(std::chrono::milliseconds)>;

    explicit Ticker(TickerCallback on_tick, const std::string& debug_label = "")
        : on_tick_(std::move(on_tick)), debug_label_(debug_label) {}

    ~Ticker() {
        Stop(true); // Cancel the ticker on destruction
    }

    /// Starts the ticker.
    void Start() {
        if (is_active_.exchange(true)) {
            std::cout << "Ticker is already active." << std::endl;
        }
        future_ = std::make_unique<TickerFuture>();
        if (ShouldScheduleTick()) {
            ScheduleTick();
        }

        start_time_ = std::chrono::steady_clock::now();
    }
    /// Stops the ticker.
    void Stop(bool canceled = false) {
        if (!is_active_.exchange(false)) {
            return;
        }

        auto local_future = std::move(future_);
        start_time_.reset();
        UnscheduleTick();

        if (canceled) {
            local_future->Cancel(this);
        } else {
            local_future->Complete();
        }
    }
    /// Sets whether the ticker is muted.
    void SetMuted(bool muted) {
        if (muted_ == muted) {
        return;
        }
        muted_ = muted;
        if (muted) {
        UnscheduleTick();
        } else if (ShouldScheduleTick()) {
        ScheduleTick();
        }
    }

  /// Returns whether the ticker is active.
  bool IsActive() const {
    return is_active_.load();
  }

  /// Returns whether the ticker is currently ticking.
  bool IsTicking() const {
    return IsActive() && !muted_;
  }
  /// Disposes of the ticker.
  void Dispose() {
    Stop(true);
  }
    std::unique_ptr<TickerFuture> future_;
 private:
  /// Schedules a tick for the next frame.
  void ScheduleTick() {
    if (!scheduled_.exchange(true)) {
      // Simulate scheduling a frame callback
      std::thread([this]() {
        std::this_thread::sleep_for(std::chrono::milliseconds(16)); // Simulate 60 FPS
        Tick();
      }).detach();
    }
  }

  /// Unschedules the tick.
  void UnscheduleTick() {
    scheduled_.store(false);
  }
    /// Handles a tick event.
  void Tick() {
    if (!IsTicking()) {
      return;
    }

    auto now = std::chrono::steady_clock::now();
    auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(now - *start_time_);
    on_tick_(elapsed);

    if (ShouldScheduleTick()) {
      ScheduleTick();
    }
  }

  /// Returns whether a tick should be scheduled.
  bool ShouldScheduleTick() const {
    return IsTicking() && !scheduled_.load();
  }

  TickerCallback on_tick_;
  std::string debug_label_;
  std::atomic<bool> is_active_{false};
  std::atomic<bool> muted_{false};
  std::atomic<bool> scheduled_{false};
  std::optional<std::chrono::steady_clock::time_point> start_time_;
};
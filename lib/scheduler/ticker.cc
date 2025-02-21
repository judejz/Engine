#include "ticker.h"
#include <sstream>
#include <iomanip>
#include <thread>

namespace keels {

TickerFuture Ticker::Start() {
    if (is_active_.exchange(true)) {
        std::cout << "Ticker is already active." << std::endl;
    }
    future_ = std::make_unique<TickerFuture>();
    if (ShouldScheduleTick()) {
        ScheduleTick();
    }

    start_time_ = std::chrono::steady_clock::now();
    return *future_;
}

void Ticker::Stop(bool canceled) {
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

void Ticker::SetMuted(bool muted) {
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

void Ticker::ScheduleTick() {
    if (!scheduled_.exchange(true)) {
        // Simulate scheduling a frame callback
        std::thread([this]() {
            std::this_thread::sleep_for(std::chrono::milliseconds(16)); // Simulate 60 FPS
            Tick();
        }).detach();
    }
}

void TickerFuture::Complete() {
    if (!completed_.exchange(true)) {
        promise_.set_value();
        if (or_cancel_promise_) {
            or_cancel_promise_->set_value();
        }
    }
}

void TickerFuture::Cancel(const Ticker* ticker) {
    if (!completed_.exchange(true)) {
        canceled_ = true;
        if (or_cancel_promise_) {
            or_cancel_promise_->set_exception(std::make_exception_ptr(TickerCanceled(ticker)));
        }
    }
}

std::future<void> TickerFuture::GetFuture() {
    return promise_.get_future();
}

std::future<void> TickerFuture::OrCancel() {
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

TickerCanceled::TickerCanceled(const Ticker* ticker) : ticker_(ticker) {}

const char* TickerCanceled::what() const noexcept {
    if (ticker_) {
        return "This ticker was canceled";
    }
    return "The ticker was canceled before the \"orCancel\" property was first used.";
}

}   // namespace keels
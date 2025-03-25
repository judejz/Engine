#include "ticker.h"
#include <sstream>
#include <iomanip>
#include <thread>
#include <cassert>

namespace keels {

std::shared_ptr<TickerFuture> Ticker::Start() {
    assert(start_time_ == std::nullopt);
    if (isActive()) {
        std::cout << "Ticker is already active." << std::endl;
    }
    future_ = std::make_shared<TickerFuture>();
    if (shouldScheduleTick()) {
        scheduleTick();
    }

    auto curScheduler = SchedulerBinding::getInstance();
    auto curPhase = curScheduler.getSchedulerPhase();
    if (static_cast<int>(curPhase) > static_cast<int>(SchedulerPhase::IDLE) && 
        static_cast<int>(curPhase) < static_cast<int>(SchedulerPhase::POSTFRAMECALLBACKS)) {
        start_time_ = curScheduler.getCurrentFrameTimeStamp();
    }
    return future_;
}

void Ticker::Stop(bool canceled) {
    if (!isActive()) {
        return;
    }

    auto local_future = std::move(future_);
    start_time_.reset();
    assert(!isActive());
    unscheduleTick();
    if (canceled) {
        local_future->Cancel(this);
    } else {
        local_future->Complete();
    }
}

void Ticker::Tick(const Duration& timeStamp) {      // callback function stored by _transientCallbacks
    assert(isTicking());
    assert(getScheduled());
    animationID = std::nullopt;

    if(!start_time_.has_value()) {
        start_time_ = timeStamp;
    }

    auto elapsed = timeStamp - start_time_.value();
    on_tick_(elapsed);
    if (shouldScheduleTick()) {
        scheduleTick(true);
    }
}

void Ticker::dispose() {
    if (future_ != nullptr) {
        auto localFuture = std::move(future_);
        assert(!isActive());
        unscheduleTick();
        localFuture->Cancel(this);
    }
}

void Ticker::setMuted(bool value) {
    if (muted_ == value) {
        return;
    }
    muted_ = value;
    if (value) {
        unscheduleTick();
    } else if (shouldScheduleTick()) {
        scheduleTick();
    }
}

void Ticker::scheduleTick(bool rescheduling) {
    assert(!getScheduled());
    assert(shouldScheduleTick());
    animationID = SchedulerBinding::getInstance().scheduleFrameCallback(
        [this](const Duration& timeStamp_) { Tick(timeStamp_); }, 
        rescheduling);
}

void Ticker::unscheduleTick() {
    // assert(animationID.has_value());
    if(getScheduled() && animationID.has_value()) {
        SchedulerBinding::getInstance().cancelFrameCallbackWithId(animationID.value());
        animationID = std::nullopt;
    }
    assert(!shouldScheduleTick());
}

void Ticker::absorbTicker(Ticker originalTicker) {
    assert(!isActive());
    assert(!start_time_.has_value());
    assert(!animationID.has_value());
    assert((originalTicker.future_ == nullptr) == (originalTicker.start_time_ == std::nullopt));

    if (originalTicker.future_)
    {
        future_ = std::move(originalTicker.future_);
        start_time_ = originalTicker.start_time_;
        if (shouldScheduleTick()) {
            scheduleTick();
        }
        originalTicker.unscheduleTick();
    }
    originalTicker.dispose();
}

void TickerFuture::Complete() {
    assert(tickerCompleted_ == std::nullopt);
    tickerCompleted_ = true;
    primaryPromise_->set_value();
    if (secondaryPromise_) {
        secondaryPromise_->set_value();
    }
}

void TickerFuture::Cancel(const Ticker* ticker) {
    assert(tickerCompleted_ == std::nullopt);
    tickerCompleted_ = false;
    if (secondaryPromise_) {
        secondaryPromise_->set_exception(std::current_exception());
    }
}

std::future<void> TickerFuture::OrCancel() {
    if (secondaryPromise_ == nullptr) {
        secondaryPromise_ = std::make_shared<std::promise<void>>();
        if(tickerCompleted_.has_value()) {
            if(!tickerCompleted_.value()) {
                secondaryPromise_->set_value();
            }
            else {
                secondaryPromise_->set_exception(std::make_exception_ptr(TickerCanceled()));
            }
        }
    }
    return secondaryPromise_->get_future();
}

TickerCanceled::TickerCanceled(const Ticker* ticker) : ticker_(ticker) {}

const char* TickerCanceled::what() const noexcept {
    if (ticker_) {
        return "This ticker was canceled";
    }
    return "The ticker was canceled before the \"orCancel\" property was first used.";
}

}   // namespace keels
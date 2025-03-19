#include "animations.h"
namespace keels {
ProxyAnimation::ProxyAnimation(std::shared_ptr<Animation<double>> animation) {
    setParent(animation);
}

void ProxyAnimation::didStartListening() {
    if (parent) {
        auto listener = std::make_shared<VoidCallback>([this]() { notifyListeners();});
        parent->addListener(listener);
        parent->addStatusListener(std::make_shared<AnimationStatusListener>([this](AnimationStatus status) { notifyStatusListeners(status); }));
    }
}

void ProxyAnimation::didStopListening() {
    if (parent) {
        auto listener = std::make_shared<VoidCallback>([this]() { notifyListeners();});
        parent->removeListener(listener);
        parent->removeStatusListener(std::make_shared<AnimationStatusListener>([this](AnimationStatus status) { notifyStatusListeners(status); }));
    }
}

void ProxyAnimation::setParent(std::shared_ptr<Animation> parent_) {
    if (parent_ == parent) {
        return;
    }

    if (parent) {
        status = parent->getStatus();
        value = parent->getValue();
        if (isListening()) {
            didStopListening();
        }
    }

    parent = parent_;

    if (parent) {
        if (isListening()) {
            didStartListening();
        }

        if (value != parent->getValue()) {
            notifyListeners();
        }
        if (status != parent->getStatus()) {
            notifyStatusListeners(parent->getStatus());
        }

        status = AnimationStatus::unknown;
        value = 0.0;
    }
}

AnimationStatus ProxyAnimation::getStatus() const {
    return parent ? parent->getStatus() : status;
}

double ProxyAnimation::getValue() const {
    return parent ? parent->getValue() : value;
}

std::string ProxyAnimation::toString() const {
    return parent ? parent->toString() + "→ProxyAnimation" : "ProxyAnimation(null)";
}

ReverseAnimation::ReverseAnimation(std::shared_ptr<Animation<double>> parent) : parent(parent) {}
   
void ReverseAnimation::addListener(const std::shared_ptr<VoidCallback>& listener) {
    didRegisterListener();
    parent->addListener(listener);
}

void ReverseAnimation::removeListener(const std::shared_ptr<VoidCallback>& listener) {
    parent->removeListener(listener);
    didUnregisterListener();
}

void ReverseAnimation::didStartListening() {
    parent->addStatusListener(std::make_shared<AnimationStatusListener>([this](AnimationStatus status) { notifyStatusListeners(reverseStatus(status)); }));
}

void ReverseAnimation::didStopListening() {
    parent->removeStatusListener(std::make_shared<AnimationStatusListener>([this](AnimationStatus status) { notifyStatusListeners(reverseStatus(status)); }));
}


AnimationStatus ReverseAnimation::getStatus() const {
    return reverseStatus(parent->getStatus());
}

double ReverseAnimation::getValue() const {
    return 1.0 - parent->getValue();
}

std::string ReverseAnimation::toString() const {
    return parent->toString() + "→ReverseAnimation";
}

AnimationStatus ReverseAnimation::reverseStatus(AnimationStatus status) const {
    switch (status) {
        case AnimationStatus::forward: return AnimationStatus::reverse;
        case AnimationStatus::reverse: return AnimationStatus::forward;
        case AnimationStatus::completed: return AnimationStatus::dismissed;
        case AnimationStatus::dismissed: return AnimationStatus::completed;
        default: return AnimationStatus::unknown;
    }
}

CurvedAnimation::CurvedAnimation(
    std::shared_ptr<Animation<double>> parent_,
    std::shared_ptr<Curve> curve,
    std::shared_ptr<Curve> reverseCurve
) : parent(parent_), curve(curve), reverseCurve(reverseCurve) {
    // TODO: if (kFlutterMemoryAllocationsEnabled)
    updateCurveDirection(parent->getStatus());
    parent->addStatusListener(std::make_shared<AnimationStatusListener>([this](AnimationStatus status) {
        updateCurveDirection(status);
    }));
}

AnimationStatus CurvedAnimation::getStatus() const {
    return parent->getStatus();
}

double CurvedAnimation::getValue() const {
    return useForwardCurve() ? curve->transform(parent->getValue()) : reverseCurve->transform(parent->getValue());
}

std::shared_ptr<Animation<double>> CurvedAnimation::getParent() const {
    return parent;
}

std::string CurvedAnimation::toString() const {
    return parent->toString() + "→CurvedAnimation";
}

void CurvedAnimation::updateCurveDirection(AnimationStatus status) {
    switch (status) {
        case AnimationStatus::dismissed:
        case AnimationStatus::completed: 
            curveDirection = AnimationStatus::unknown;
            break;
        case AnimationStatus::forward:
        case AnimationStatus::reverse: 
            if(curveDirection == AnimationStatus::unknown)
                curveDirection = status;
            break;
        default: break;
    };
}

void CurvedAnimation::dispose() {
    // TODO: if (kFlutterMemoryAllocationsEnabled)
    isDisposed = true;
    parent->removeStatusListener(std::make_shared<AnimationStatusListener>([this](AnimationStatus status) {
        switch (status) {
            case AnimationStatus::dismissed:
            case AnimationStatus::completed: 
                curveDirection = AnimationStatus::unknown; break;
            case AnimationStatus::forward:
            case AnimationStatus::reverse: 
                curveDirection = status; break;
            default: return;
        };
    }));
}

void CurvedAnimation::addListener(const std::shared_ptr<VoidCallback>& listener) {
    parent->addListener(listener);
}
void CurvedAnimation::removeListener(const std::shared_ptr<VoidCallback>& listener) {
    parent->removeListener(listener);
}

void CurvedAnimation::addStatusListener(const std::shared_ptr<AnimationStatusListener>& listener) {
    parent->addStatusListener(listener);
}
void CurvedAnimation::removeStatusListener(const std::shared_ptr<AnimationStatusListener>& listener) {
    parent->removeStatusListener(listener);
}

bool CurvedAnimation::useForwardCurve() const {
    return !reverseCurve || curveDirection != AnimationStatus::reverse;
}


TrainHoppingAnimation::TrainHoppingAnimation(
    std::shared_ptr<Animation<double>> currentTrain_,
    std::shared_ptr<Animation<double>> nextTrain_,
    std::function<void()> onSwitchedTrain_
) : onSwitchedTrain(onSwitchedTrain_), currentTrain(currentTrain_), nextTrain(nextTrain_) {
    // TODO: if (kFlutterMemoryAllocationsEnabled) {
    if (nextTrain) {
        if (currentTrain->getValue() == nextTrain->getValue()) {
            currentTrain = nextTrain;
            nextTrain = nullptr;
        } else if (currentTrain->getValue() > nextTrain->getValue()) {
            mode = TrainHoppingMode::Maximize;
        } else {
            assert(currentTrain->getValue() < nextTrain->getValue());
            mode = TrainHoppingMode::Minimize;
        }
    }
    currentTrain->addStatusListener(std::make_shared<AnimationStatusListener>([this](AnimationStatus status) { statusChangeHandler(status); }));
    auto listener = std::make_shared<VoidCallback>([this](){valueChangeHandler();});
    currentTrain->addListener(listener);
    if (nextTrain) {
        nextTrain->addListener(listener);
    }
    assert(mode.has_value() || !nextTrain);
}

void TrainHoppingAnimation::statusChangeHandler(AnimationStatus status) {
    assert(currentTrain);
    if (status != lastStatus) {
        notifyListeners();
        lastStatus = status;
    }
    assert(lastStatus.has_value());
}

void TrainHoppingAnimation::valueChangeHandler() {
    assert(currentTrain);
    bool hop = false;
    if (nextTrain) {
        assert(mode.has_value());
        switch (mode.value()) {
            case TrainHoppingMode::Minimize:
                hop = nextTrain->getValue() <= currentTrain->getValue();
                break;
            case TrainHoppingMode::Maximize:
                hop = nextTrain->getValue() >= currentTrain->getValue();
                break;
        }
        if (hop) {
            currentTrain->removeStatusListener(std::make_shared<AnimationStatusListener>([this](AnimationStatus status) { statusChangeHandler(status); }));
            auto listener = std::make_shared<VoidCallback>([this](){valueChangeHandler();});
            currentTrain->removeListener(listener);
            currentTrain = nextTrain;
            nextTrain = nullptr;
            currentTrain->addStatusListener(std::make_shared<AnimationStatusListener>([this](AnimationStatus status) { statusChangeHandler(status); }));
            statusChangeHandler(currentTrain->getStatus());
        }
    }
    double newValue = getValue();
    if (newValue != lastValue) {
        notifyListeners();
        lastValue = newValue;
    }
    assert(lastValue.has_value());
    if (hop && onSwitchedTrain) {
        onSwitchedTrain();
    }
}

void TrainHoppingAnimation::dispose() {
    // TODO: if (kFlutterMemoryAllocationsEnabled) {
    assert(currentTrain);
    currentTrain->removeStatusListener(std::make_shared<AnimationStatusListener>([this](AnimationStatus status) { statusChangeHandler(status); }));
    auto listener = std::make_shared<VoidCallback>([this](){valueChangeHandler();});
    currentTrain->removeListener(listener);
    currentTrain = nullptr;
    if (nextTrain) {
        nextTrain->removeListener(listener);
        nextTrain = nullptr;
    }
    clearListeners();
    clearStatusListeners();
}

std::string TrainHoppingAnimation::toString() const {
    if (nextTrain) {
        return currentTrain->toString() + "→TrainHoppingAnimation(next: " + nextTrain->toString() + ")";
    }
    return currentTrain->toString() + "→TrainHoppingAnimation(no next)";
}


template <typename T>
CompoundAnimation<T>::CompoundAnimation(
    std::shared_ptr<Animation<T>> first,
    std::shared_ptr<Animation<T>> next
) : first(first), next(next) {}

template <typename T>
void CompoundAnimation<T>::didStartListening() {
    first->addListener(std::make_shared<VoidCallback>([this](){ this->maybeNotifyListeners(); }));
    first->addStatusListener(std::make_shared<AnimationStatusListener>([this](AnimationStatus _status){ this->maybeNotifyStatusListeners(_status); }));
    next->addListener(std::make_shared<VoidCallback>([this](){ this->maybeNotifyListeners(); }));
    next->addStatusListener(std::make_shared<AnimationStatusListener>([this](AnimationStatus _status){ this->maybeNotifyStatusListeners(_status); }));
}

template <typename T>
void CompoundAnimation<T>::didStopListening() {
    first->removeListener(std::make_shared<VoidCallback>([this](){ this->maybeNotifyListeners(); }));
    first->removeStatusListener(std::make_shared<AnimationStatusListener>([this](AnimationStatus _status){ this->maybeNotifyStatusListeners(_status); }));
    next->removeListener(std::make_shared<VoidCallback>([this](){ this->maybeNotifyListeners(); }));
    next->removeStatusListener(std::make_shared<AnimationStatusListener>([this](AnimationStatus _status){ this->maybeNotifyStatusListeners(_status); }));
}

template <typename T>
void CompoundAnimation<T>::maybeNotifyStatusListeners(AnimationStatus _status) {
    AnimationStatus status = getStatus();
    if (status != lastStatus) {
        lastStatus = status;
        notifyStatusListeners(status);
    }
}

template <typename T>
void CompoundAnimation<T>::maybeNotifyListeners() {
    if (this->getValue() != lastValue) {
        lastValue = this->getValue();
        notifyListeners();
    }
}

template <typename T>
AnimationStatus CompoundAnimation<T>::getStatus() const {
    return next->getStatus() == AnimationStatus::forward || next->getStatus() == AnimationStatus::reverse
        ? next->getStatus()
        : first->getStatus();
}

AnimationMean::AnimationMean(
    std::shared_ptr<Animation<double>> left,
    std::shared_ptr<Animation<double>> right
) : CompoundAnimation<double>(left, right) {}

double AnimationMean::getValue() const {
    return (first->getValue() + next->getValue()) / 2.0;
}

template <typename T>
AnimationMax<T>::AnimationMax(
    std::shared_ptr<Animation<T>> first,
    std::shared_ptr<Animation<T>> next
) : CompoundAnimation<T>(first, next) {}

template <typename T>
T AnimationMax<T>::getValue() const {
    return std::max(this->first->getValue(), this->next->getValue());
}

template <typename T>
AnimationMin<T>::AnimationMin(
    std::shared_ptr<Animation<T>> first,
    std::shared_ptr<Animation<T>> next
) : CompoundAnimation<T>(first, next) {}

template <typename T>
T AnimationMin<T>::getValue() const {
    return std::min(this->first->getValue(), this->next->getValue());
}
} // namespace keels
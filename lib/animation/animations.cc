#include "animations.h"
namespace flutter {
ProxyAnimation::ProxyAnimation(std::shared_ptr<Animation<double>> animation) {
    setParent(animation);
}

void ProxyAnimation::setParent(std::shared_ptr<Animation<double>> value) {
    // if (value == parent) return;

    // if (parent) {
    //     status = parent->getStatus();
    //     value = parent->getValue();
    // }

    // parent = value;

    // if (parent) {
    //     if (status != parent->getStatus()) {
    //         notifyStatusListeners(parent->getStatus());
    //     }
    //     if (value != parent->getValue()) {
    //         notifyListeners();
    //     }
    // }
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
    }
}

CurvedAnimation::CurvedAnimation(
    std::shared_ptr<Animation<double>> parent,
    std::shared_ptr<Curve> curve,
    std::shared_ptr<Curve> reverseCurve
) : parent(parent), curve(curve), reverseCurve(reverseCurve) {}

AnimationStatus CurvedAnimation::getStatus() const {
    return parent->getStatus();
}

double CurvedAnimation::getValue() const {
    return useForwardCurve() ? curve->transform(parent->getValue()) : reverseCurve->transform(parent->getValue());
}

std::string CurvedAnimation::toString() const {
    return parent->toString() + "→CurvedAnimation";
}

bool CurvedAnimation::useForwardCurve() const {
    return !reverseCurve || curveDirection != AnimationStatus::reverse;
}

template <typename T>
CompoundAnimation<T>::CompoundAnimation(
    std::shared_ptr<Animation<T>> first,
    std::shared_ptr<Animation<T>> next
) : first(first), next(next) {}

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
} // namespace flutter
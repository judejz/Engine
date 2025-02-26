#include "tween.h"
#include "animation.h"

namespace keels {

// Explicit instantiation of Animation<double>
template class Animation<double>;

// Implementation of Animatable class
template <typename T>
T Animatable<T>::evaluate(Animation<double>& animation) {
    return transform(animation.getValue());
}

template<typename T>
Animatable<T> Animatable<T>::fromCallback(std::function<T(double)> callback_) {
    return CallbackAnimatable<T>(std::move(callback_));
}

template <typename T>
std::shared_ptr<Animation<T>> Animatable<T>::animate(Animation<double>& parent) {
    return std::make_shared<AnimatedEvaluation<T>>(parent, *this);
}

template <typename T>
std::shared_ptr<Animatable<T>> Animatable<T>::chain(Animatable<double>& parent) {
    return std::make_shared<ChainedEvaluation<T>>(parent, *this);
}

// Implementation of AnimatedEvaluation class
template <typename T>
AnimatedEvaluation<T>::AnimatedEvaluation(Animation<double>& parent, Animatable<T>& evaluatable)
    : parent_(parent), evaluatable_(evaluatable) {}

template <typename T>
AnimationStatus AnimatedEvaluation<T>::getStatus() const {
    return parent_.getStatus();
}

template <typename T>
T AnimatedEvaluation<T>::getValue() const {
    return evaluatable_.evaluate(parent_);
}

template <typename T>
std::string AnimatedEvaluation<T>::toString() const {
    return parent_.toString() + "->" + evaluatable_.toString();
}

// Implementation of ChainedEvaluation class
template <typename T>
ChainedEvaluation<T>::ChainedEvaluation(Animatable<double>& parent, Animatable<T>& evaluatable)
    : parent_(parent), evaluatable_(evaluatable) {}

template <typename T>
T ChainedEvaluation<T>::transform(double t) {
    return evaluatable_.transform(parent_.transform(t));
}

template <typename T>
std::string ChainedEvaluation<T>::toString() const {
    return parent_.toString() + "->" + evaluatable_.toString();
}

// Implementation of Tween class
template <typename T>
Tween<T>::Tween(T begin, T end) : begin_(begin), end_(end) {}

template <typename T>
T Tween<T>::transform(double t) {
    if (t == 0.0) {
        return begin_;
    }
    if (t == 1.0) {
        return end_;
    }
    return lerp(t);
}

template <typename T>
T Tween<T>::lerp(double t) {
    assert(begin_ != nullptr && end_ != nullptr);
    return begin_ + (end_ - begin_) * t;
}

// Implementation of ReverseTween class
template <typename T>
ReverseTween<T>::ReverseTween(Tween<T>& parent) : Tween<T>(parent.end_, parent.begin_), parent_(parent) {}

template <typename T>
T ReverseTween<T>::lerp(double t) {
    return parent_.lerp(1.0 - t);
}

// Implementation of ColorTween class
ColorTween::ColorTween(Color begin, Color end) : Tween<Color>(begin, end) {}

Color ColorTween::lerp(double t) {
    // [FIXME] maybe nullopt?
    return Color::lerp(&begin_, &end_, t).value();
}

// Implementation of SizeTween class
SizeTween::SizeTween(Size begin, Size end) : Tween<Size>(begin, end) {}

Size SizeTween::lerp(double t) {
    return Size::lerp(&begin_, &end_, t);
}

// Implementation of RectTween class
RectTween::RectTween(Rect begin, Rect end) : Tween<Rect>(begin, end) {}

Rect RectTween::lerp(double t) {
    return Rect::lerp(&begin_, &end_, t);
}

// Implementation of IntTween class
IntTween::IntTween(int64_t begin, int64_t end) : Tween<int64_t>(begin, end) {}

int64_t IntTween::lerp(double t) {
    return static_cast<int64_t>(std::round(begin_ + (end_ - begin_) * t));
}

// Implementation of StepTween class
StepTween::StepTween(int64_t begin, int64_t end) : Tween<int64_t>(begin, end) {}

int64_t StepTween::lerp(double t) {
    return static_cast<int64_t>(std::floor(begin_ + (end_ - begin_) * t));
}

// Implementation of ConstantTween class
template <typename T>
ConstantTween<T>::ConstantTween(T value) : Tween<T>(value, value) {}

template <typename T>
T ConstantTween<T>::lerp(double t) {
    return this->begin_;
}

// Implementation of CurveTween class
CurveTween::CurveTween(std::function<double(double)> curve) : curve_(curve) {}

double CurveTween::transform(double t) {
    if (t == 0.0 || t == 1.0) {
        assert(std::round(curve_(t)) == t);
        return t;
    }
    return curve_(t);
}

} // namespace keels
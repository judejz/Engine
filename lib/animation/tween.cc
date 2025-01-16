#include "tween.h"
#include "animation.h"

namespace flutter {

// Explicit instantiation of Animation<double>
template class Animation<double>;

// Implementation of Animatable class
template <typename T>
T Animatable<T>::evaluate(Animation<double>& animation) {
    return transform(animation.getValue());
}

template <typename T>
std::shared_ptr<Animation<T>> Animatable<T>::animate(Animation<double>& parent) {
    return std::make_shared<_AnimatedEvaluation<T>>(parent, *this);
}

template <typename T>
std::shared_ptr<Animatable<T>> Animatable<T>::chain(Animatable<double>& parent) {
    return std::make_shared<_ChainedEvaluation<T>>(parent, *this);
}

// Implementation of _AnimatedEvaluation class
template <typename T>
_AnimatedEvaluation<T>::_AnimatedEvaluation(Animation<double>& parent, Animatable<T>& evaluatable)
    : parent_(parent), evaluatable_(evaluatable) {}

template <typename T>
AnimationStatus _AnimatedEvaluation<T>::getStatus() const {
    return parent_.getStatus();
}

template <typename T>
T _AnimatedEvaluation<T>::getValue() const {
    return evaluatable_.evaluate(parent_);
}

template <typename T>
std::string _AnimatedEvaluation<T>::toString() const {
    return parent_.toString() + "->" + evaluatable_.toString();
}

// Implementation of _ChainedEvaluation class
template <typename T>
_ChainedEvaluation<T>::_ChainedEvaluation(Animatable<double>& parent, Animatable<T>& evaluatable)
    : parent_(parent), evaluatable_(evaluatable) {}

template <typename T>
T _ChainedEvaluation<T>::transform(double t) {
    return evaluatable_.transform(parent_.transform(t));
}

template <typename T>
std::string _ChainedEvaluation<T>::toString() const {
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
    return Color::lerp(begin_, end_, t);
}

// Implementation of SizeTween class
SizeTween::SizeTween(Size begin, Size end) : Tween<Size>(begin, end) {}

Size SizeTween::lerp(double t) {
    return Size::lerp(begin_, end_, t);
}

// Implementation of RectTween class
RectTween::RectTween(Rect begin, Rect end) : Tween<Rect>(begin, end) {}

Rect RectTween::lerp(double t) {
    return Rect::lerp(begin_, end_, t);
}

// Implementation of IntTween class
IntTween::IntTween(int begin, int end) : Tween<int>(begin, end) {}

int IntTween::lerp(double t) {
    return static_cast<int>(std::round(begin_ + (end_ - begin_) * t));
}

// Implementation of StepTween class
StepTween::StepTween(int begin, int end) : Tween<int>(begin, end) {}

int StepTween::lerp(double t) {
    return static_cast<int>(std::floor(begin_ + (end_ - begin_) * t));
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

} // namespace flutter
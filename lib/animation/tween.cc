#include "tween.h"

namespace keels {

// Implementation of ColorTween class
ColorTween::ColorTween(Color begin, Color end) : Tween<Color>(begin, end) {}

Color ColorTween::lerp(double t) {
    // [FIXME] maybe nullopt?
    return Color::lerp(&begin_, &end_, t).value();
}

std::string ColorTween::toString() const {
    return "ColorTween";
}

// Implementation of SizeTween class
SizeTween::SizeTween(Size begin, Size end) : Tween<Size>(begin, end) {}

Size SizeTween::lerp(double t) {
    return Size::lerp(&begin_, &end_, t);
}

std::string SizeTween::toString() const {
    return "SizeTween";
}

// Implementation of RectTween class
RectTween::RectTween(Rect begin, Rect end) : Tween<Rect>(begin, end) {}

Rect RectTween::lerp(double t) {
    return Rect::lerp(&begin_, &end_, t);
}

std::string RectTween::toString() const {
    return "RectTween";
}

// Implementation of IntTween class
IntTween::IntTween(int64_t begin, int64_t end) : Tween<int64_t>(begin, end) {}

int64_t IntTween::lerp(double t) {
    return static_cast<int64_t>(std::round(begin_ + (end_ - begin_) * t));
}

std::string IntTween::toString() const {
    return "IntTween";
}

// Implementation of StepTween class
StepTween::StepTween(int64_t begin, int64_t end) : Tween<int64_t>(begin, end) {}

int64_t StepTween::lerp(double t) {
    return static_cast<int64_t>(std::floor(begin_ + (end_ - begin_) * t));
}

std::string StepTween::toString() const {
    return "StepTween";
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

std::string CurveTween::toString() const {
    return "CurveTween";
}

} // namespace keels
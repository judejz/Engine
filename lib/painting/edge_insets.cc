#include <iomanip>
#include <sstream>
#include "edge_insets.h"

namespace keels {

EdgeInsetsGeometry* EdgeInsetsGeometry::lerp(const EdgeInsetsGeometry* a, const EdgeInsetsGeometry* b, double t) {
    if (a == nullptr && b == nullptr) {
        return nullptr;
    }
    if (a == b) {
        return a->clone();
    }
    if (a == nullptr) {
        return b->operator*(t);
    }
    if (b == nullptr) {
        return a->operator*(1.0 - t);
    }

    if (a->getType() == EdgeType::Insets && b->getType() == EdgeType::Insets) {
        return new EdgeInsets(
            lerpDouble(a->left(), b->left(), t),
            lerpDouble(a->top(), b->top(), t),
            lerpDouble(a->right(), b->right(), t),
            lerpDouble(a->bottom(), b->bottom(), t)
        );
    } else if (a->getType() == EdgeType::InsetsDirectional && b->getType() == EdgeType::InsetsDirectional) {
        return new EdgeInsetsDirectional(
            lerpDouble(a->start(), b->start(), t),
            lerpDouble(a->top(), b->top(), t),
            lerpDouble(a->end(), b->end(), t),
            lerpDouble(a->bottom(), b->bottom(), t)
        );
    } else {
        return new _MixedEdgeInsets(
            lerpDouble(a->left(), b->left(), t),
            lerpDouble(a->right(), b->right(), t),
            lerpDouble(a->start(), b->start(), t),
            lerpDouble(a->end(), b->end(), t),
            lerpDouble(a->top(), b->top(), t),
            lerpDouble(a->bottom(), b->bottom(), t)
        );
    }
}

std::string EdgeInsetsGeometry::toString() const {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(1);

    if (start() == 0.0 && end() == 0.0) {
        if (left() == 0.0 && right() == 0.0 && top() == 0.0 && bottom() == 0.0) {
            return "EdgeInsets.zero";
        }
        if (left() == right() && right() == top() && top() == bottom()) {
            oss << "EdgeInsets.all(" << left() << ")";
            return oss.str();
        }
        oss << "EdgeInsets(" << left() << ", " << top() << ", " << right() << ", " << bottom() << ")";
        return oss.str();
    }
    if (left() == 0.0 && right() == 0.0) {
        oss << "EdgeInsetsDirectional(" << start() << ", " << top() << ", " << end() << ", " << bottom() << ")";
        return oss.str();
    }
    oss << "EdgeInsets(" << left() << ", " << top() << ", " << right() << ", " << bottom() << ") + "
        << "EdgeInsetsDirectional(" << start() << ", 0.0, " << end() << ", 0.0)";
    return oss.str();
}

EdgeInsets::EdgeInsets(double left, double top, double right, double bottom)
    : left_(left), top_(top), right_(right), bottom_(bottom) {}

EdgeInsets::EdgeInsets(double value)
    : left_(value), top_(value), right_(value), bottom_(value) {}

double EdgeInsets::left() const { return left_; }
double EdgeInsets::top() const { return top_; }
double EdgeInsets::right() const { return right_; }
double EdgeInsets::bottom() const { return bottom_; }
double EdgeInsets::start() const { return 0.0; }
double EdgeInsets::end() const { return 0.0; }
Offset EdgeInsets::topLeft() const {
    return Offset(left_, top_);
}
Offset EdgeInsets::topRight() const {
    return Offset(-right_, top_);
}
Offset EdgeInsets::bottomLeft() const {
    return Offset(left_, -bottom_);
}
Offset EdgeInsets::bottomRight() const {
    return Offset(-right_, -bottom_);
}

bool EdgeInsets::isNonNegative() const {
    return left_ >= 0.0 && right_ >= 0.0 && top_ >= 0.0 && bottom_ >= 0.0;
}

double EdgeInsets::horizontal() const { return left_ + right_; }
double EdgeInsets::vertical() const { return top_ + bottom_; }
double EdgeInsets::along(Axis axis) const {
    return axis == Axis::horizontal ? horizontal() : vertical();
}

SkSize EdgeInsets::collapsedSize() const {
    return SkSize::Make(horizontal(), vertical());
}

EdgeInsetsGeometry* EdgeInsets::flipped() const {
    return new EdgeInsets(right_, bottom_, left_, top_);
}

SkSize EdgeInsets::inflateSize(const SkSize& size) const {
    return SkSize::Make(size.width() + horizontal(), size.height() + vertical());
}

SkSize EdgeInsets::deflateSize(const SkSize& size) const {
    return SkSize::Make(size.width() - horizontal(), size.height() - vertical());
}

EdgeInsetsGeometry* EdgeInsets::subtract(const EdgeInsetsGeometry& other) const {
    if (other.getType() == EdgeType::Insets) {
        return new EdgeInsets(left_ - other.left(), top_ - other.top(), right_ - other.right(), bottom_ - other.bottom());
    }
    return new _MixedEdgeInsets(left() - other.left(), right() - other.right(), start() - other.start(),
                                end() - other.end(), top() - other.top(), bottom() - other.bottom());
}

EdgeInsetsGeometry* EdgeInsets::add(const EdgeInsetsGeometry& other) const {
    if (other.getType() == EdgeType::Insets) {
        return new EdgeInsets(left_ + other.left(), top_ + other.top(), right_ + other.right(), bottom_ + other.bottom());
    }
    return new _MixedEdgeInsets(left() + other.left(), right() + other.right(), start() + other.start(),
                                end() + other.end(), top() + other.top(), bottom() + other.bottom());
}

EdgeInsetsGeometry* EdgeInsets::clamp(const EdgeInsetsGeometry& min, const EdgeInsetsGeometry& max) const {
    return new EdgeInsets(
        std::clamp(left_, min.left(), max.left()),
        std::clamp(top_, min.top(), max.top()),
        std::clamp(right_, min.right(), max.right()),
        std::clamp(bottom_, min.bottom(), max.bottom())
    );
}

EdgeInsetsGeometry* EdgeInsets::operator+(const EdgeInsetsGeometry& other) const {
    return add(other);
}
EdgeInsetsGeometry* EdgeInsets::operator-(const EdgeInsetsGeometry& other) const {
    return subtract(other);
}

EdgeInsetsGeometry* EdgeInsets::operator-() const {
    return new EdgeInsets(-left_, -top_, -right_, -bottom_);
}

EdgeInsetsGeometry* EdgeInsets::operator*(double other) const {
    return new EdgeInsets(left_ * other, top_ * other, right_ * other, bottom_ * other);
}

EdgeInsetsGeometry* EdgeInsets::operator/(double other) const {
    return new EdgeInsets(left_ / other, top_ / other, right_ / other, bottom_ / other);
}

EdgeInsetsGeometry* EdgeInsets::operator/(int other) const {
    return new EdgeInsets(
        static_cast<int>(left_ / other),
        static_cast<int>(top_ / other),
        static_cast<int>(right_ / other),
        static_cast<int>(bottom_ / other)
    );
}

EdgeInsetsGeometry* EdgeInsets::operator%(double other) const {
    return new EdgeInsets(
        std::fmod(left_, other),
        std::fmod(top_, other),
        std::fmod(right_, other),
        std::fmod(bottom_, other)
    );
}

std::string EdgeInsets::toString() const {
    return EdgeInsetsGeometry::toString();
}

bool EdgeInsets::operator==(const EdgeInsetsGeometry& other) const {
    return left_ == other.left() && top_ == other.top() && right_ == other.right() && bottom_ == other.bottom();
}

bool EdgeInsets::operator!=(const EdgeInsetsGeometry& other) const {
    return !(operator==(other));
}

EdgeType EdgeInsets::getType() const {
    return EdgeType::Insets;
}
int EdgeInsets::hashCode() const {
    return std::hash<double>()(left_) ^ std::hash<double>()(top_) ^ std::hash<double>()(right_) ^ std::hash<double>()(bottom_);
}

EdgeInsets EdgeInsets::resolve(TextDirection direction) const {
    return *this;
}

EdgeInsetsGeometry* EdgeInsets::clone() const {
    return new EdgeInsets(left_, top_, right_, bottom_);
}

Rect EdgeInsets::inflateRect(const Rect& rect) const {
    return Rect::fromLTRB(rect.left - left(), rect.top - top(), rect.right + right(), rect.bottom + bottom());
}

Rect EdgeInsets::deflateRect(const Rect& rect) const {
    return Rect::fromLTRB(rect.left + left(), rect.top + top(), rect.right - right(), rect.bottom - bottom());
}

EdgeInsets EdgeInsets::copyWith(double left, double top, double right, double bottom) const {
    return EdgeInsets(left, top, right, bottom);
}

EdgeInsetsDirectional::EdgeInsetsDirectional(double start, double top, double end, double bottom)
    : start_(start), top_(top), end_(end), bottom_(bottom) {}

EdgeInsetsDirectional::EdgeInsetsDirectional(double val)
    : start_(val), top_(val), end_(val), bottom_(val) {}

double EdgeInsetsDirectional::left() const { return 0.0; }
double EdgeInsetsDirectional::top() const { return top_; }
double EdgeInsetsDirectional::right() const { return 0.0; }
double EdgeInsetsDirectional::bottom() const { return bottom_; }
double EdgeInsetsDirectional::start() const { return start_; }
double EdgeInsetsDirectional::end() const { return end_; }

bool EdgeInsetsDirectional::isNonNegative() const {
    return start_ >= 0.0 && top_ >= 0.0 && end_ >= 0.0 && bottom_ >= 0.0;
}

double EdgeInsetsDirectional::horizontal() const { return start_ + end_; }
double EdgeInsetsDirectional::vertical() const { return top_ + bottom_; }
double EdgeInsetsDirectional::along(Axis axis) const {
    return axis == Axis::horizontal ? horizontal() : vertical();
}

SkSize EdgeInsetsDirectional::collapsedSize() const {
    return SkSize::Make(horizontal(), vertical());
}

EdgeInsetsGeometry* EdgeInsetsDirectional::flipped() const {
    return new EdgeInsetsDirectional(end_, bottom_, start_, top_);
}

SkSize EdgeInsetsDirectional::inflateSize(const SkSize& size) const {
    return SkSize::Make(size.width() + horizontal(), size.height() + vertical());
}

SkSize EdgeInsetsDirectional::deflateSize(const SkSize& size) const {
    return SkSize::Make(size.width() - horizontal(), size.height() - vertical());
}

EdgeInsetsGeometry* EdgeInsetsDirectional::subtract(const EdgeInsetsGeometry& other) const {
    if (other.getType() == EdgeType::InsetsDirectional) {
        return new EdgeInsetsDirectional(start_ - other.start(), top_ - other.top(), end_ - other.end(), bottom_ - other.bottom());
    }
    return new _MixedEdgeInsets(left() - other.left(), right() - other.right(), start() - other.start(),
                                end() - other.end(), top() - other.top(), bottom() - other.bottom());
}

EdgeInsetsGeometry* EdgeInsetsDirectional::add(const EdgeInsetsGeometry& other) const {
    if (other.getType() == EdgeType::InsetsDirectional) {
        return new EdgeInsetsDirectional(start_ + other.start(), top_ + other.top(), end_ + other.end(), bottom_ + other.bottom());
    }
    return new _MixedEdgeInsets(left() + other.left(), right() + other.right(), start() + other.start(),
                                end() + other.end(), top() + other.top(), bottom() + other.bottom());
}

EdgeInsetsGeometry* EdgeInsetsDirectional::clamp(const EdgeInsetsGeometry& min, const EdgeInsetsGeometry& max) const {
    return new EdgeInsetsDirectional(
        std::clamp(start_, min.start(), max.start()),
        std::clamp(top_, min.top(), max.top()),
        std::clamp(end_, min.end(), max.end()),
        std::clamp(bottom_, min.bottom(), max.bottom())
    );
}

EdgeInsetsGeometry* EdgeInsetsDirectional::operator+(const EdgeInsetsGeometry& other) const {
    return add(other);
}
EdgeInsetsGeometry* EdgeInsetsDirectional::operator-(const EdgeInsetsGeometry& other) const {
    return subtract(other);
}

EdgeInsetsGeometry* EdgeInsetsDirectional::operator-() const {
    return new EdgeInsetsDirectional(-start_, -top_, -end_, -bottom_);
}

EdgeInsetsGeometry* EdgeInsetsDirectional::operator*(double other) const {
    return new EdgeInsetsDirectional(start_ * other, top_ * other, end_ * other, bottom_ * other);
}

EdgeInsetsGeometry* EdgeInsetsDirectional::operator/(double other) const {
    return new EdgeInsetsDirectional(start_ / other, top_ / other, end_ / other, bottom_ / other);
}

EdgeInsetsGeometry* EdgeInsetsDirectional::operator/(int other) const {
    return new EdgeInsetsDirectional(
        static_cast<int>(start_ / other),
        static_cast<int>(top_ / other),
        static_cast<int>(end_ / other),
        static_cast<int>(bottom_ / other)
    );
}

EdgeInsetsGeometry* EdgeInsetsDirectional::operator%(double other) const {
    return new EdgeInsetsDirectional(
        std::fmod(start_, other),
        std::fmod(top_, other),
        std::fmod(end_, other),
        std::fmod(bottom_, other)
    );
}

std::string EdgeInsetsDirectional::toString() const {
    return EdgeInsetsGeometry::toString();
}

bool EdgeInsetsDirectional::operator==(const EdgeInsetsGeometry& other) const {
    return start_ == other.start() && top_ == other.top() && end_ == other.end() && bottom_ == other.bottom();
}

bool EdgeInsetsDirectional::operator!=(const EdgeInsetsGeometry& other) const {
    return !(operator==(other));
}

EdgeType EdgeInsetsDirectional::getType() const {
    return EdgeType::InsetsDirectional;
}

int EdgeInsetsDirectional::hashCode() const {
    return std::hash<double>()(start_) ^ std::hash<double>()(top_) ^ std::hash<double>()(end_) ^ std::hash<double>()(bottom_);
}

EdgeInsets EdgeInsetsDirectional::resolve(TextDirection direction) const {
    if (direction == TextDirection::rtl) {
        return EdgeInsets(end_, top_, start_, bottom_);
    } else {
        return EdgeInsets(start_, top_, end_, bottom_);
    }
}

EdgeInsetsGeometry* EdgeInsetsDirectional::clone() const {
    return new EdgeInsetsDirectional(start_, top_, end_, bottom_);
}

EdgeInsetsDirectional EdgeInsetsDirectional::copyWith(double start, double top, double end, double bottom) const {
    return EdgeInsetsDirectional(start, top, end, bottom);
}

_MixedEdgeInsets::_MixedEdgeInsets(double left, double right, double start, double end, double top, double bottom)
    : left_(left), right_(right), start_(start), end_(end), top_(top), bottom_(bottom) {}

double _MixedEdgeInsets::left() const { return left_; }
double _MixedEdgeInsets::top() const { return top_; }
double _MixedEdgeInsets::right() const { return right_; }
double _MixedEdgeInsets::bottom() const { return bottom_; }
double _MixedEdgeInsets::start() const { return start_; }
double _MixedEdgeInsets::end() const { return end_; }

bool _MixedEdgeInsets::isNonNegative() const {
    return left_ >= 0.0 && right_ >= 0.0 && start_ >= 0.0 && end_ >= 0.0 && top_ >= 0.0 && bottom_ >= 0.0;
}

double _MixedEdgeInsets::horizontal() const { return left_ + right_ + start_ + end_; }
double _MixedEdgeInsets::vertical() const { return top_ + bottom_; }
double _MixedEdgeInsets::along(Axis axis) const {
    return axis == Axis::horizontal ? horizontal() : vertical();
}

SkSize _MixedEdgeInsets::collapsedSize() const {
    return SkSize::Make(horizontal(), vertical());
}

EdgeInsetsGeometry* _MixedEdgeInsets::flipped() const {
    return new _MixedEdgeInsets(right_, left_, end_, start_, bottom_, top_);
}

SkSize _MixedEdgeInsets::inflateSize(const SkSize& size) const {
    return SkSize::Make(size.width() + horizontal(), size.height() + vertical());
}

SkSize _MixedEdgeInsets::deflateSize(const SkSize& size) const {
    return SkSize::Make(size.width() - horizontal(), size.height() - vertical());
}

EdgeInsetsGeometry* _MixedEdgeInsets::subtract(const EdgeInsetsGeometry& other) const {
    return new _MixedEdgeInsets(
        left_ - other.left(),
        right_ - other.right(),
        start_ - other.start(),
        end_ - other.end(),
        top_ - other.top(),
        bottom_ - other.bottom()
    );
}

EdgeInsetsGeometry* _MixedEdgeInsets::add(const EdgeInsetsGeometry& other) const {
    return new _MixedEdgeInsets(
        left_ + other.left(),
        right_ + other.right(),
        start_ + other.start(),
        end_ + other.end(),
        top_ + other.top(),
        bottom_ + other.bottom()
    );
}

EdgeInsetsGeometry* _MixedEdgeInsets::clamp(const EdgeInsetsGeometry& min, const EdgeInsetsGeometry& max) const {
    return new _MixedEdgeInsets(
        std::clamp(left_, min.left(), max.left()),
        std::clamp(right_, min.right(), max.right()),
        std::clamp(start_, min.start(), max.start()),
        std::clamp(end_, min.end(), max.end()),
        std::clamp(top_, min.top(), max.top()),
        std::clamp(bottom_, min.bottom(), max.bottom())
    );
}

EdgeInsetsGeometry* _MixedEdgeInsets::operator+(const EdgeInsetsGeometry& other) const {
    return add(other);
}
EdgeInsetsGeometry* _MixedEdgeInsets::operator-(const EdgeInsetsGeometry& other) const {
    return subtract(other);
}

EdgeInsetsGeometry* _MixedEdgeInsets::operator-() const {
    return new _MixedEdgeInsets(-left_, -right_, -start_, -end_, -top_, -bottom_);
}

EdgeInsetsGeometry* _MixedEdgeInsets::operator*(double other) const {
    return new _MixedEdgeInsets(left_ * other, right_ * other, start_ * other, end_ * other, top_ * other, bottom_ * other);
}

EdgeInsetsGeometry* _MixedEdgeInsets::operator/(double other) const {
    return new _MixedEdgeInsets(left_ / other, right_ / other, start_ / other, end_ / other, top_ / other, bottom_ / other);
}

EdgeInsetsGeometry* _MixedEdgeInsets::operator/(int other) const {
    return new _MixedEdgeInsets(
        static_cast<int>(left_ / other),
        static_cast<int>(right_ / other),
        static_cast<int>(start_ / other),
        static_cast<int>(end_ / other),
        static_cast<int>(top_ / other),
        static_cast<int>(bottom_ / other)
    );
}

EdgeInsetsGeometry* _MixedEdgeInsets::operator%(double other) const {
    return new _MixedEdgeInsets(
        std::fmod(left_, other),
        std::fmod(right_, other),
        std::fmod(start_, other),
        std::fmod(end_, other),
        std::fmod(top_, other),
        std::fmod(bottom_, other)
    );
}

std::string _MixedEdgeInsets::toString() const {
    return EdgeInsetsGeometry::toString();
}

bool _MixedEdgeInsets::operator==(const EdgeInsetsGeometry& other) const {
    return left_ == other.left() && top_ == other.top() && right_ == other.right() && bottom_ == other.bottom() && start_ == other.start() && end_ == other.end();
}

bool _MixedEdgeInsets::operator!=(const EdgeInsetsGeometry& other) const {
    return !(operator==(other));
}

EdgeType _MixedEdgeInsets::getType() const {
    return EdgeType::_MixedInsets;
}

int _MixedEdgeInsets::hashCode() const {
    return std::hash<double>()(left_) ^ std::hash<double>()(top_) ^ std::hash<double>()(right_) ^ std::hash<double>()(bottom_) ^ std::hash<double>()(start_) ^ std::hash<double>()(end_);
}

EdgeInsets _MixedEdgeInsets::resolve(TextDirection direction) const {
    if (direction == TextDirection::rtl) {
        return EdgeInsets(end_ + left_, top_, start_ + right_, bottom_);
    } else {
        return EdgeInsets(start_ + left_, top_, end_ + right_, bottom_);
    }
}

EdgeInsetsGeometry* _MixedEdgeInsets::clone() const {
    return new _MixedEdgeInsets(left_, right_, start_, end_, top_, bottom_);
}

} // namespace keels
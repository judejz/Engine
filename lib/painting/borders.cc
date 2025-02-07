#include "borders.h"
#include <algorithm>
#include <cassert>
#include <cmath>
#include <iostream>
#include <string>
#include <vector>
#include "iostream"

namespace keels {

const BorderSide BorderSide::none = BorderSide(Color(0xFF000000), 0.0, BorderStyle::none);
double BorderSide::strokeAlignInside = -1.0;
double BorderSide::strokeAlignCenter = 0.0;
double BorderSide::strokeAlignOutside = 1.0;

BorderSide::BorderSide(const Color& color, double width, BorderStyle style, double strokeAlign)
    : color_(color), width_(width), style_(style), strokeAlign_(strokeAlign) {
    assert(width >= 0.0);
}

BorderSide BorderSide::merge(const BorderSide& a, const BorderSide& b) {
    assert(canMerge(a, b));
    const bool aIsNone = a.style_ == BorderStyle::none && a.width_ == 0.0;
    const bool bIsNone = b.style_ == BorderStyle::none && b.width_ == 0.0;
    if (aIsNone && bIsNone) {
        return BorderSide::none;
    }
    if (aIsNone) {
        return b;
    }
    if (bIsNone) {
        return a;
    }
    assert(a.color_ == b.color_);
    assert(a.style_ == b.style_);
    return BorderSide(a.color_, a.width_ + b.width_, a.style_, std::max(a.strokeAlign_, b.strokeAlign_));
}

BorderSide BorderSide::lerp(const BorderSide& a, const BorderSide& b, double t) {
    if (a == b) {
        return a;
    }
    if (t == 0.0) {
        return a;
    }
    if (t == 1.0) {
        return b;
    }
    const double width = lerpDouble(a.width_, b.width_, t);
    if (width < 0.0) {
        return BorderSide::none;
    }
    if (a.style_ == b.style_ && a.strokeAlign_ == b.strokeAlign_) {
        return BorderSide(lerpColor(a.color_, b.color_, t), width, a.style_, a.strokeAlign_);
    }
    const Color colorA = (a.style_ == BorderStyle::solid) ? a.color_ : a.color_.withAlpha(0x00);
    const Color colorB = (b.style_ == BorderStyle::solid) ? b.color_ : b.color_.withAlpha(0x00);
    if (a.strokeAlign_ != b.strokeAlign_) {
        return BorderSide(lerpColor(colorA, colorB, t), width, BorderStyle::solid, lerpDouble(a.strokeAlign_, b.strokeAlign_, t));
    }
    return BorderSide(lerpColor(colorA, colorB, t), width, BorderStyle::solid, a.strokeAlign_);
}

double BorderSide::getStrokeInset() const {
    return style_ == BorderStyle::none ? 0.0 : width_ * (1 - (1 + strokeAlign_) / 2);
}

double BorderSide::getStrokeOutset() const {
    return style_ == BorderStyle::none ? 0.0 : width_ * (1 + strokeAlign_) / 2;
}

double BorderSide::getStrokeOffset() const {
    return style_ == BorderStyle::none ? 0.0 : width_ * strokeAlign_;
}

bool BorderSide::operator==(const BorderSide& other) const {
    if (width_ == 0 && width_ == other.width_) {
        return true;
    }
    return color_ == other.color_ && width_ == other.width_ && style_ == other.style_ && strokeAlign_ == other.strokeAlign_;
}

bool BorderSide::operator!=(const BorderSide& other) const {
    return !(*this == other);
}

BorderSide BorderSide::operator+(const BorderSide& other) const {
    // Combine the colors, widths, and styles
    Color combinedColor = this->color_ == Color(0xFF000000) ? other.color_ : this->color_;
    double combinedWidth = width_ + other.width_;
    BorderStyle combinedStyle = (style_ == other.style_) ? style_ : BorderStyle::solid; // Simple combination logic

    return BorderSide(combinedColor, combinedWidth, combinedStyle);
}

std::ostream& operator<<(std::ostream& os, const BorderSide& side) {
    os << "BorderSide(color: " << side.color_.getValue() << ", width: " << side.width_ << ", style: " << (side.style_ == BorderStyle::solid ? "solid" : "none") << ", strokeAlign: " << side.strokeAlign_ << ")";
    return os;
}

Color BorderSide::lerpColor(const Color& a, const Color& b, double t) {
    return Color::lerp(&a, &b, t).value();
}

bool BorderSide::canMerge(const BorderSide& a, const BorderSide& b) {
    if ((a.style_ == BorderStyle::none && a.width_ == 0.0) ||
        (b.style_ == BorderStyle::none && b.width_ == 0.0)) {
        return true;
    }
    return a.style_ == b.style_ && a.color_ == b.color_;
}

std::string BorderSide::toString() const {
    std::ostringstream oss;
    oss << "BorderSide(color: Color(0x"
        << std::hex << std::setw(8) << std::setfill('0') << color_.getValue()
        << "), width: " << std::dec << std::setprecision(1) << std::fixed << width_ << ")";
    return oss.str();
}

BorderSide BorderSide::scale(double t) const {
    auto wide = width_ * t < 0 ? 0 : width_ * t;
    return BorderSide(color_, wide, style_, strokeAlign_);
}

BorderSide BorderSide::copyWith(const Color& color, double width, BorderStyle style, double strokeAlign) const {
    return BorderSide(color, width, style, strokeAlign);
}

std::shared_ptr<EdgeInsetsGeometry> ShapeBorder::getDimensions() const {
    return nullptr;
}

std::shared_ptr<ShapeBorder> ShapeBorder::add(std::shared_ptr<ShapeBorder> other, bool reversed) {
    return nullptr;
}

std::shared_ptr<ShapeBorder> ShapeBorder::operator+(std::shared_ptr<ShapeBorder> other) {
    return add(other) ? add(other) : (other->add(std::shared_ptr<ShapeBorder>(this), true) ? other->add(std::shared_ptr<ShapeBorder>(this), true) : std::make_shared<_CompoundBorder>(std::vector<std::shared_ptr<ShapeBorder>>{other, std::shared_ptr<ShapeBorder>(this)}));
}

std::shared_ptr<ShapeBorder> ShapeBorder::lerpFrom(std::shared_ptr<ShapeBorder> a, double t) {
    if (a == nullptr) {
        return scale(t);
    }
    return nullptr;
}

std::shared_ptr<ShapeBorder> ShapeBorder::lerpTo(std::shared_ptr<ShapeBorder> b, double t) {
    if (b == nullptr) {
        return scale(1.0 - t);
    }
    return nullptr;
}

std::shared_ptr<ShapeBorder> ShapeBorder::lerp(std::shared_ptr<ShapeBorder> a, std::shared_ptr<ShapeBorder> b, double t) {
    if (a == b) {
        return a;
    }
    std::shared_ptr<ShapeBorder> result = b ? b->lerpFrom(a, t) : (a ? a->lerpTo(b, t) : nullptr);
    return result ? result : (t < 0.5 ? a : b);
}

void ShapeBorder::paintInterior(const std::string& canvas, const std::string& rect, const std::string& paint, const std::string& textDirection) const {
    assert(!preferPaintInterior() && "preferPaintInterior returns true but paintInterior is not implemented.");
    assert(false && "preferPaintInterior returns false, so it is an error to call its paintInterior method.");
}

bool ShapeBorder::preferPaintInterior() const {
    return false;
}

std::string ShapeBorder::toString() const {
    return "ShapeBorder()";
}

bool ShapeBorder::operator==(const ShapeBorder& other) const {
    // Implement equality operator
    return false;
}

bool ShapeBorder::operator!=(const ShapeBorder& other) const {
    return !(*this == other);
}

OutlinedBorder::OutlinedBorder(const BorderSide& side) : side_(side) {}

std::shared_ptr<EdgeInsetsGeometry> OutlinedBorder::getDimensions() const {
    return std::make_shared<EdgeInsets>(std::max(side_.getStrokeInset(), 0.0));
}

std::shared_ptr<OutlinedBorder> OutlinedBorder::copyWith(const BorderSide& side) {
    return std::make_shared<OutlinedBorder>(side);
}

std::shared_ptr<ShapeBorder> OutlinedBorder::scale(double t) {
    return std::make_shared<OutlinedBorder>(side_.lerp(side_, BorderSide::none, t));
}

std::shared_ptr<ShapeBorder> OutlinedBorder::lerpFrom(std::shared_ptr<ShapeBorder> a, double t) {
    if (a == nullptr) {
        return scale(t);
    }
    return nullptr;
}

std::shared_ptr<ShapeBorder> OutlinedBorder::lerpTo(std::shared_ptr<ShapeBorder> b, double t) {
    if (b == nullptr) {
        return scale(1.0 - t);
    }
    return nullptr;
}

std::shared_ptr<OutlinedBorder> OutlinedBorder::lerp(std::shared_ptr<OutlinedBorder> a, std::shared_ptr<OutlinedBorder> b, double t) {
    if (a == b) {
        return a;
    }
    std::shared_ptr<ShapeBorder> result = b ? b->lerpFrom(a, t) : (a ? a->lerpTo(b, t) : nullptr);
    return std::static_pointer_cast<OutlinedBorder>(result ? result : (t < 0.5 ? a : b));
}

std::string OutlinedBorder::getOuterPath(const std::string& rect, const std::string& textDirection) const {
    return "OuterPath";
}

std::string OutlinedBorder::getInnerPath(const std::string& rect, const std::string& textDirection) const {
    return "InnerPath";
}

void OutlinedBorder::paint(const std::string& canvas, const std::string& rect, const std::string& textDirection) const {
}

std::string OutlinedBorder::toString() const {
    return "OutlinedBorder(side: " + side_.toString() + ")";
}

_CompoundBorder::_CompoundBorder(const std::vector<std::shared_ptr<ShapeBorder>>& borders) : borders_(borders) {
    assert(borders_.size() >= 2);
    // assert(std::none_of(borders_.begin(), borders_.end(), [](std::shared_ptr<ShapeBorder> border) { return std::dynamic_pointer_cast<_CompoundBorder>(border); }));
}

std::shared_ptr<EdgeInsetsGeometry> _CompoundBorder::getDimensions() const {
    std::shared_ptr<EdgeInsetsGeometry> totalDimensions = std::make_shared<EdgeInsets>(0.0, 0.0, 0.0, 0.0); // Initialize with zero insets.

    for (const auto& border : borders_) {
        if (border->getDimensions()) // Check for nullptr!
        {
            totalDimensions = totalDimensions->add(*border->getDimensions());  // Add the dimensions.
        }
    }
    return totalDimensions;
}

std::shared_ptr<ShapeBorder> _CompoundBorder::add(std::shared_ptr<ShapeBorder> other, bool reversed) {
    std::vector<std::shared_ptr<ShapeBorder>> mergedBorders = borders_;
    if (reversed) {
        mergedBorders.push_back(other);
    } else {
        mergedBorders.insert(mergedBorders.begin(), other);
    }
    return std::make_shared<_CompoundBorder>(mergedBorders);
}

std::shared_ptr<ShapeBorder> _CompoundBorder::scale(double t) {
    std::vector<std::shared_ptr<ShapeBorder>> scaledBorders;
    for (const auto& border : borders_) {
               scaledBorders.push_back(border->scale(t));
    }
    return std::make_shared<_CompoundBorder>(scaledBorders);
}

std::shared_ptr<ShapeBorder> _CompoundBorder::lerpFrom(std::shared_ptr<ShapeBorder> a, double t) {
    return _CompoundBorder::lerp(a, std::shared_ptr<ShapeBorder>(this), t);
}

std::shared_ptr<ShapeBorder> _CompoundBorder::lerpTo(std::shared_ptr<ShapeBorder> b, double t) {
    return _CompoundBorder::lerp(std::shared_ptr<ShapeBorder>(this), b, t);
}

std::shared_ptr<_CompoundBorder> _CompoundBorder::lerp(std::shared_ptr<ShapeBorder> a, std::shared_ptr<ShapeBorder> b, double t) {
    assert(a || b); // Not really necessary, but all call sites currently intend this.
    std::vector<std::shared_ptr<ShapeBorder>> aList = a ? std::vector<std::shared_ptr<ShapeBorder>>{a} : std::vector<std::shared_ptr<ShapeBorder>>{};
    std::vector<std::shared_ptr<ShapeBorder>> bList = b ? std::vector<std::shared_ptr<ShapeBorder>>{b} : std::vector<std::shared_ptr<ShapeBorder>>{};
    std::vector<std::shared_ptr<ShapeBorder>> results;
    int length = std::max(aList.size(), bList.size());
    for (int index = 0; index < length; index += 1) {
        std::shared_ptr<ShapeBorder> localA = (static_cast<size_t>(index) < aList.size()) ? aList[index] : nullptr;
        std::shared_ptr<ShapeBorder> localB = (static_cast<size_t>(index) < bList.size()) ? bList[index] : nullptr;
        if (localA && localB) {
            std::shared_ptr<ShapeBorder> localResult = localA->lerpTo(localB, t) ? localA->lerpTo(localB, t) : localB->lerpFrom(localA, t);
            if (localResult) {
                results.push_back(localResult);
                continue;
            }
        }
        if (localB) {
            results.push_back(localB->scale(t));
        }
        if (localA) {
            results.push_back(localA->scale(1.0 - t));
        }
    }
    return std::make_shared<_CompoundBorder>(results);
}

std::string _CompoundBorder::getInnerPath(const std::string& rect, const std::string& textDirection) const {
    std::string innerPath = rect;
    for (int index = 0; static_cast<size_t>(index) < borders_.size() - 1; index += 1) {
        innerPath = borders_[index]->getInnerPath(innerPath, textDirection);
    }
    return borders_.back()->getInnerPath(innerPath, textDirection);
}

std::string _CompoundBorder::getOuterPath(const std::string& rect, const std::string& textDirection) const {
    return borders_.front()->getOuterPath(rect, textDirection);
}

void _CompoundBorder::paintInterior(const std::string& canvas, const std::string& rect, const std::string& paint, const std::string& textDirection) const {
    borders_.front()->paintInterior(canvas, rect, paint, textDirection);
}

bool _CompoundBorder::preferPaintInterior() const {
    return std::all_of(borders_.begin(), borders_.end(), [](std::shared_ptr<ShapeBorder> border) { return border->preferPaintInterior(); });
}

void _CompoundBorder::paint(const std::string& canvas, const std::string& rect, const std::string& textDirection) const {
    for (const auto& border : borders_) {
        border->paint(canvas, rect, textDirection);
    }
}

bool _CompoundBorder::operator==(const _CompoundBorder& other) const {
    if (this == &other) {
        return true;
    }
    if (borders_.size() != other.borders_.size()) {
        return false;
    }
    for (size_t i = 0; i < borders_.size(); ++i) {
        if (*borders_[i] != *other.borders_[i]) {
            return false;
        }
    }
    return true;
}

bool _CompoundBorder::operator!=(const _CompoundBorder& other) const {
    return !(*this == other);
}

std::string _CompoundBorder::toString() const {
    std::string result;
    for (const auto& border : borders_) {
        result += border->toString() + " + ";
    }
    return result.substr(0, result.size() - 3);
}

} // namespace keels
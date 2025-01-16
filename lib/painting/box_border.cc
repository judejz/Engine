#include "box_border.h"

BoxBorder::BoxBorder(const BorderSide& side) : ShapeBorder() {}

void BoxBorder::_paintUniformBorderWithRadius(const std::string& canvas, const std::string& rect, const BorderSide& side, const std::string& borderRadius) {
    std::cout << "Drawing RRect(" << rect << ", " << borderRadius << ") with stroke " << side.width_ << " on canvas" << std::endl;
}

void BoxBorder::_paintUniformBorderWithCircle(const std::string& canvas, const std::string& rect, const BorderSide& side) {
    std::cout << "Drawing Circle(" << rect << ") with stroke " << side.width_ << " on canvas" << std::endl;
}

void BoxBorder::_paintUniformBorderWithRectangle(const std::string& canvas, const std::string& rect, const BorderSide& side) {
    std::cout << "Drawing Rect(" << rect << ") with stroke " << side.width_ << " on canvas" << std::endl;
}

Border::Border(const BorderSide& top, const BorderSide& right, const BorderSide& bottom, const BorderSide& left)
    : BoxBorder(top), top_(top), right_(right), bottom_(bottom), left_(left) {}

bool Border::isUniform() const {
    return _colorIsUniform() && _widthIsUniform() && _styleIsUniform() && _strokeAlignIsUniform();
}

bool Border::_colorIsUniform() const {
    return left_.color_ == top_.color_ && bottom_.color_ == top_.color_ && right_.color_ == top_.color_;
}

bool Border::_widthIsUniform() const {
    return left_.width_ == top_.width_ && bottom_.width_ == top_.width_ && right_.width_ == top_.width_;
}

bool Border::_styleIsUniform() const {
    return left_.style_ == top_.style_ && bottom_.style_ == top_.style_ && right_.style_ == top_.style_;
}

bool Border::_strokeAlignIsUniform() const {
    return left_.strokeAlign_ == top_.strokeAlign_ && bottom_.strokeAlign_ == top_.strokeAlign_ && right_.strokeAlign_ == top_.strokeAlign_;
}

ShapeBorder* Border::add(ShapeBorder* other, bool reversed) {
    if (other->getBorderType() == BorderType::Border) {
        Border* otherBorder = static_cast<Border*>(other);
        if (BorderSide::canMerge(top_, otherBorder->top_) &&
            BorderSide::canMerge(right_, otherBorder->right_) &&
            BorderSide::canMerge(bottom_, otherBorder->bottom_) &&
            BorderSide::canMerge(left_, otherBorder->left_)) {
            return new Border(
                BorderSide::merge(top_, otherBorder->top_),
                BorderSide::merge(right_, otherBorder->right_),
                BorderSide::merge(bottom_, otherBorder->bottom_),
                BorderSide::merge(left_, otherBorder->left_)
            );
        }
    }
    return nullptr;
}

ShapeBorder* Border::scale(double t) {
    return new Border(
        top_.lerp(top_, BorderSide::none, t),
        right_.lerp(right_, BorderSide::none, t),
        bottom_.lerp(bottom_, BorderSide::none, t),
        left_.lerp(left_, BorderSide::none, t)
    );
}

ShapeBorder* Border::lerpFrom(ShapeBorder* a, double t) {
    if (a->getBorderType() == BorderType::Border) {
        Border* aBorder = static_cast<Border*>(a);
        return new Border(
            BorderSide::lerp(aBorder->top_, top_, t),
            BorderSide::lerp(aBorder->right_, right_, t),
            BorderSide::lerp(aBorder->bottom_, bottom_, t),
            BorderSide::lerp(aBorder->left_, left_, t)
        );
    }
    return BoxBorder::lerpFrom(a, t);
}

ShapeBorder* Border::lerpTo(ShapeBorder* b, double t) {
    if (b->getBorderType() == BorderType::Border) {
        Border* bBorder = static_cast<Border*>(b);
        return new Border(
            BorderSide::lerp(top_, bBorder->top_, t),
            BorderSide::lerp(right_, bBorder->right_, t),
            BorderSide::lerp(bottom_, bBorder->bottom_, t),
            BorderSide::lerp(left_, bBorder->left_, t)
        );
    }
    return BoxBorder::lerpTo(b, t);
}

std::string Border::getInnerPath(const std::string& rect, const std::string& textDirection) const {
    std::string adjustedRect = std::to_string(std::stod(rect) - top_.getStrokeInset());
    return "Rect(" + adjustedRect + ")";
}

std::string Border::getOuterPath(const std::string& rect, const std::string& textDirection) const {
    return "Rect(" + rect + ")";
}

void Border::paintInterior(const std::string& canvas, const std::string& rect, const std::string& paint, const std::string& textDirection) const {
    std::cout << "Drawing Rect(" << rect << ") on canvas" << std::endl;
}

bool Border::preferPaintInterior() const {
    return true;
}

void Border::paint(const std::string& canvas, const std::string& rect, const std::string& textDirection, BoxShape shape, const std::string& borderRadius) const {
    if (isUniform()) {
        switch (top_.style_) {
            case BorderStyle::none:
                return;
            case BorderStyle::solid:
                switch (shape) {
                    case BoxShape::circle:
                        BoxBorder::_paintUniformBorderWithCircle(canvas, rect, top_);
                        break;
                    case BoxShape::rectangle:
                        if (!borderRadius.empty() && borderRadius != "0") {
                            BoxBorder::_paintUniformBorderWithRadius(canvas, rect, top_, borderRadius);
                            return;
                        }
                        BoxBorder::_paintUniformBorderWithRectangle(canvas, rect, top_);
                        break;
                }
                return;
        }
    }

    if (_styleIsUniform() && top_.style_ == BorderStyle::none) {
        return;
    }

    std::cout << "Drawing Border with non-uniform sides on canvas" << std::endl;
}

bool Border::operator==(const BoxBorder& other) const {
    if (other.getBorderType() == BorderType::Border) {
        const Border& otherBorder = static_cast<const Border&>(other);
        return top_ == otherBorder.top_ && right_ == otherBorder.right_ && bottom_ == otherBorder.bottom_ && left_ == otherBorder.left_;
    }
    return false;
}

bool Border::operator!=(const BoxBorder& other) const {
    return !(*this == other);
}

int Border::getHashCode() const {
    return std::hash<BorderSide>()(top_) ^ std::hash<BorderSide>()(right_) ^ std::hash<BorderSide>()(bottom_) ^ std::hash<BorderSide>()(left_);
}

std::string Border::toString() const {
    if (isUniform()) {
        return "Border.all(" + top_.toString() + ")";
    }
    std::string result = "Border(";
    if (top_ != BorderSide::none) result += "top: " + top_.toString() + ", ";
    if (right_ != BorderSide::none) result += "right: " + right_.toString() + ", ";
    if (bottom_ != BorderSide::none) result += "bottom: " + bottom_.toString() + ", ";
    if (left_ != BorderSide::none) result += "left: " + left_.toString() + ", ";
    if (!result.empty()) result.pop_back(); // Remove trailing comma
    result += ")";
    return result;
}

BorderDirectional::BorderDirectional(const BorderSide& top, const BorderSide& start, const BorderSide& end, const BorderSide& bottom)
    : BoxBorder(top), top_(top), start_(start), end_(end), bottom_(bottom) {}

bool BorderDirectional::isUniform() const {
    return _colorIsUniform() && _widthIsUniform() && _styleIsUniform() && _strokeAlignIsUniform();
}

bool BorderDirectional::_colorIsUniform() const {
    return start_.color_ == top_.color_ && bottom_.color_ == top_.color_ && end_.color_ == top_.color_;
}

bool BorderDirectional::_widthIsUniform() const {
    return start_.width_ == top_.width_ && bottom_.width_ == top_.width_ && end_.width_ == top_.width_;
}

bool BorderDirectional::_styleIsUniform() const {
    return start_.style_ == top_.style_ && bottom_.style_ == top_.style_ && end_.style_ == top_.style_;
}

bool BorderDirectional::_strokeAlignIsUniform() const {
    return start_.strokeAlign_ == top_.strokeAlign_ && bottom_.strokeAlign_ == top_.strokeAlign_ && end_.strokeAlign_ == top_.strokeAlign_;
}

ShapeBorder* BorderDirectional::add(ShapeBorder* other, bool reversed) {
    if (other->getBorderType() == BorderType::BorderDirectional) {
        BorderDirectional* otherBorder = static_cast<BorderDirectional*>(other);
        if (BorderSide::canMerge(top_, otherBorder->top_) &&
            BorderSide::canMerge(start_, otherBorder->start_) &&
            BorderSide::canMerge(end_, otherBorder->end_) &&
            BorderSide::canMerge(bottom_, otherBorder->bottom_)) {
            return new BorderDirectional(
                BorderSide::merge(top_, otherBorder->top_),
                BorderSide::merge(start_, otherBorder->start_),
                BorderSide::merge(end_, otherBorder->end_),
                BorderSide::merge(bottom_, otherBorder->bottom_)
            );
        }
    }
    return nullptr;
}

ShapeBorder* BorderDirectional::scale(double t) {
    return new BorderDirectional(
        top_.lerp(top_, BorderSide::none, t),
        start_.lerp(start_, BorderSide::none, t),
        end_.lerp(end_, BorderSide::none, t),
        bottom_.lerp(bottom_, BorderSide::none, t)
    );
}

ShapeBorder* BorderDirectional::lerpFrom(ShapeBorder* a, double t) {
    if (a->getBorderType() == BorderType::BorderDirectional) {
        BorderDirectional* aBorder = static_cast<BorderDirectional*>(a);
        return new BorderDirectional(
            BorderSide::lerp(aBorder->top_, top_, t),
            BorderSide::lerp(aBorder->start_, start_, t),
            BorderSide::lerp(aBorder->end_, end_, t),
            BorderSide::lerp(aBorder->bottom_, bottom_, t)
        );
    }
    return BoxBorder::lerpFrom(a, t);
}

ShapeBorder* BorderDirectional::lerpTo(ShapeBorder* b, double t) {
    if (b->getBorderType() == BorderType::BorderDirectional) {
        BorderDirectional* bBorder = static_cast<BorderDirectional*>(b);
        return new BorderDirectional(
            BorderSide::lerp(top_, bBorder->top_, t),
            BorderSide::lerp(start_, bBorder->start_, t),
            BorderSide::lerp(end_, bBorder->end_, t),
            BorderSide::lerp(bottom_, bBorder->bottom_, t)
        );
    }
    return BoxBorder::lerpTo(b, t);
}

std::string BorderDirectional::getInnerPath(const std::string& rect, const std::string& textDirection) const {
    std::string adjustedRect = std::to_string(std::stod(rect) - top_.getStrokeInset());
    return "Rect(" + adjustedRect + ")";
}

std::string BorderDirectional::getOuterPath(const std::string& rect, const std::string& textDirection) const {
    return "Rect(" + rect + ")";
}

void BorderDirectional::paintInterior(const std::string& canvas, const std::string& rect, const std::string& paint, const std::string& textDirection) const {
    std::cout << "Drawing Rect(" << rect << ") on canvas" << std::endl;
}

bool BorderDirectional::preferPaintInterior() const {
    return true;
}

void BorderDirectional::paint(const std::string& canvas, const std::string& rect, const std::string& textDirection, BoxShape shape, const std::string& borderRadius) const {
    if (isUniform()) {
        switch (top_.style_) {
            case BorderStyle::none:
                return;
            case BorderStyle::solid:
                switch (shape) {
                    case BoxShape::circle:
                        BoxBorder::_paintUniformBorderWithCircle(canvas, rect, top_);
                        break;
                    case BoxShape::rectangle:
                        if (!borderRadius.empty() && borderRadius != "0") {
                            BoxBorder::_paintUniformBorderWithRadius(canvas, rect, top_, borderRadius);
                            return;
                        }
                        BoxBorder::_paintUniformBorderWithRectangle(canvas, rect, top_);
                        break;
                }
                return;
        }
    }

    if (_styleIsUniform() && top_.style_ == BorderStyle::none) {
        return;
    }

    if (textDirection.empty()) {
        std::cerr << "Non-uniform BorderDirectional objects require a TextDirection when painting." << std::endl;
        return;
    }

    BorderSide left, right;
    if (textDirection == "rtl") {
        left = end_;
        right = start_;
    } else {
        left = start_;
        right = end_;
    }

    std::cout << "Drawing BorderDirectional with non-uniform sides on canvas" << std::endl;
}

bool BorderDirectional::operator==(const BoxBorder& other) const {
    if (other.getBorderType() == BorderType::BorderDirectional) {
        const BorderDirectional& otherBorder = static_cast<const BorderDirectional&>(other);
        return top_ == otherBorder.top_ && start_ == otherBorder.start_ && end_ == otherBorder.end_ && bottom_ == otherBorder.bottom_;
    }
    return false;
}

bool BorderDirectional::operator!=(const BoxBorder& other) const {
    return !(*this == other);
}

int BorderDirectional::getHashCode() const {
    return std::hash<BorderSide>()(top_) ^ std::hash<BorderSide>()(start_) ^ std::hash<BorderSide>()(end_) ^ std::hash<BorderSide>()(bottom_);
}

std::string BorderDirectional::toString() const {
    std::string result = "BorderDirectional(";
    if (top_ != BorderSide::none) result += "top: " + top_.toString() + ", ";
    if (start_ != BorderSide::none) result += "start: " + start_.toString() + ", ";
    if (end_ != BorderSide::none) result += "end: " + end_.toString() + ", ";
    if (bottom_ != BorderSide::none) result += "bottom: " + bottom_.toString() + ", ";
    if (!result.empty()) result.pop_back(); // Remove trailing comma
    result += ")";
    return result;
}
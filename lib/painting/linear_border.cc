#include "linear_border.h"
#include <memory>

namespace keels {

LinearBorderEdge::LinearBorderEdge(double size, double alignment)
    : size_(size), alignment_(alignment) {
    assert(size >= 0.0 && size <= 1.0);
}

std::shared_ptr<LinearBorderEdge> LinearBorderEdge::lerp(std::shared_ptr<LinearBorderEdge> a, std::shared_ptr<LinearBorderEdge> b, double t) {
    if (a == b) {
        return a;
    }

    if (a == nullptr) {
        return std::make_shared<LinearBorderEdge>(0, b->alignment_);
    }
    if (b == nullptr) {
        return std::make_shared<LinearBorderEdge>(a->size_, a->alignment_);
    }

    return std::make_shared<LinearBorderEdge>(
        lerpDouble(a->size_, b->size_, t),
        lerpDouble(a->alignment_, b->alignment_, t)
    );
}

bool LinearBorderEdge::operator==(const LinearBorderEdge& other) const {
    return size_ == other.size_ && alignment_ == other.alignment_;
}

bool LinearBorderEdge::operator!=(const LinearBorderEdge& other) const {
    return !(*this == other);
}

int LinearBorderEdge::getHashCode() const {
    return std::hash<double>()(size_) ^ std::hash<double>()(alignment_);
}

std::string LinearBorderEdge::toString() const {
    std::string result = "LinearBorderEdge(";
    if (size_ != 1.0) result += "size: " + std::to_string(size_) + ", ";
    if (alignment_ != 0.0) result += "alignment: " + std::to_string(alignment_) + ", ";
    if (!result.empty()) result.pop_back(); // Remove trailing comma
    result += ")";
    return result;
}

LinearBorder::LinearBorder(const BorderSide& side, std::shared_ptr<LinearBorderEdge> start, std::shared_ptr<LinearBorderEdge> end, std::shared_ptr<LinearBorderEdge> top, std::shared_ptr<LinearBorderEdge> bottom)
    : OutlinedBorder(side), start_(start), end_(end), top_(top), bottom_(bottom) {}

LinearBorder LinearBorder::start(const BorderSide& side, double alignment, double size) {
    return LinearBorder(side, std::make_shared<LinearBorderEdge>(size, alignment), nullptr, nullptr, nullptr);
}

LinearBorder LinearBorder::end(const BorderSide& side, double alignment, double size) {
    return LinearBorder(side, nullptr, std::make_shared<LinearBorderEdge>(size, alignment), nullptr, nullptr);
}

LinearBorder LinearBorder::top(const BorderSide& side, double alignment, double size) {
    return LinearBorder(side, nullptr, nullptr, std::make_shared<LinearBorderEdge>(size, alignment), nullptr);
}

LinearBorder LinearBorder::bottom(const BorderSide& side, double alignment, double size) {
    return LinearBorder(side, nullptr, nullptr, nullptr, std::make_shared<LinearBorderEdge>(size, alignment));
}

const LinearBorder LinearBorder::none = LinearBorder();

std::shared_ptr<ShapeBorder> LinearBorder::scale(double t) {
    return std::make_shared<LinearBorder>(side_.lerp(BorderSide::none, BorderSide::none, t), start_, end_, top_, bottom_);
}

std::string LinearBorder::getDimensions() const {
    double width = side_.width_;
    return std::to_string(start_ == nullptr ? 0.0 : width) + ", " +
           std::to_string(top_ == nullptr ? 0.0 : width) + ", " +
           std::to_string(end_ == nullptr ? 0.0 : width) + ", " +
           std::to_string(bottom_ == nullptr ? 0.0 : width);
}

std::shared_ptr<ShapeBorder> LinearBorder::lerpFrom(std::shared_ptr<ShapeBorder> a, double t) {
    if (a->getBorderType() == BorderType::LinearBorder) {
        auto aBorder = std::static_pointer_cast<LinearBorder>(a);
        return std::make_shared<LinearBorder>(
            BorderSide::lerp(aBorder->side_, side_, t),
            LinearBorderEdge::lerp(aBorder->start_, start_, t),
            LinearBorderEdge::lerp(aBorder->end_, end_, t),
            LinearBorderEdge::lerp(aBorder->top_, top_, t),
            LinearBorderEdge::lerp(aBorder->bottom_, bottom_, t)
        );
    }
    return OutlinedBorder::lerpFrom(a, t);
}

std::shared_ptr<ShapeBorder> LinearBorder::lerpTo(std::shared_ptr<ShapeBorder> b, double t) {
    if (b->getBorderType() == BorderType::LinearBorder) {
        auto bBorder = std::static_pointer_cast<LinearBorder>(b);
        return std::make_shared<LinearBorder>(
            BorderSide::lerp(side_, bBorder->side_, t),
            LinearBorderEdge::lerp(start_, bBorder->start_, t),
            LinearBorderEdge::lerp(end_, bBorder->end_, t),
            LinearBorderEdge::lerp(top_, bBorder->top_, t),
            LinearBorderEdge::lerp(bottom_, bBorder->bottom_, t)
        );
    }
    return OutlinedBorder::lerpTo(b, t);
}

LinearBorder LinearBorder::copyWith(const BorderSide& side, std::shared_ptr<LinearBorderEdge> start, std::shared_ptr<LinearBorderEdge> end, std::shared_ptr<LinearBorderEdge> top, std::shared_ptr<LinearBorderEdge> bottom) {
    return LinearBorder(side, start, end, top, bottom);
}

std::string LinearBorder::getInnerPath(const std::string& rect, const std::string& textDirection) const {
    std::string adjustedRect = std::to_string(std::stod(rect) - side_.getStrokeInset());
    return "Rect(" + adjustedRect + ")";
}

std::string LinearBorder::getOuterPath(const std::string& rect, const std::string& textDirection) const {
    return "Rect(" + rect + ")";
}

static void drawEdge(const std::string& rect, const Color& color) {
    // TODO: Implement drawEdge
}

void LinearBorder::paint(const std::string& canvas, const std::string& rect, const std::string& textDirection) const {
    std::string insets = getDimensions();
    bool rtl = textDirection == "rtl";

    if (start_ != nullptr && start_->getSize() != 0.0 && side_.style_ != BorderStyle::none) {
        double x = rtl ? std::stod(rect) - std::stod(insets) : std::stod(rect);
        double width = rtl ? std::stod(insets) : std::stod(insets);
        double height = (std::stod(rect) - std::stod(insets) - std::stod(insets)) * start_->getSize();
        double y = (std::stod(rect) - std::stod(insets) - std::stod(insets) - height) * ((start_->getAlignment() + 1.0) / 2.0);
        std::string r = std::to_string(x) + ", " + std::to_string(y) + ", " + std::to_string(width) + ", " + std::to_string(height);
        drawEdge(r, side_.color_);
    }

    if (end_ != nullptr && end_->getSize() != 0.0 && side_.style_ != BorderStyle::none) {
        double x = rtl ? std::stod(rect) : std::stod(rect) - std::stod(insets);
        double width = rtl ? std::stod(insets) : std::stod(insets);
        double height = (std::stod(rect) - std::stod(insets) - std::stod(insets)) * end_->getSize();
        double y = (std::stod(rect) - std::stod(insets) - std::stod(insets) - height) * ((end_->getAlignment() + 1.0) / 2.0);
        std::string r = std::to_string(x) + ", " + std::to_string(y) + ", " + std::to_string(width) + ", " + std::to_string(height);
        drawEdge(r, side_.color_);
    }

    if (top_ != nullptr && top_->getSize() != 0.0 && side_.style_ != BorderStyle::none) {
        double width = std::stod(rect) * top_->getSize();
        double startX = (std::stod(rect) - width) * ((top_->getAlignment() + 1.0) / 2.0);
        double x = rtl ? std::stod(rect) - startX - width : startX;
        std::string r = std::to_string(x) + ", " + std::to_string(std::stod(insets)) + ", " + std::to_string(width) + ", " + std::to_string(std::stod(insets));
        drawEdge(r, side_.color_);
    }

    if (bottom_ != nullptr && bottom_->getSize() != 0.0 && side_.style_ != BorderStyle::none) {
        double width = std::stod(rect) * bottom_->getSize();
        double startX = (std::stod(rect) - width) * ((bottom_->getAlignment() + 1.0) / 2.0);
        double x = rtl ? std::stod(rect) - startX - width : startX;
        std::string r = std::to_string(x) + ", " + std::to_string(std::stod(rect) - std::stod(insets)) + ", " + std::to_string(width) + ", " + std::to_string(side_.width_);
        drawEdge(r, side_.color_);
    }
}

bool LinearBorder::operator==(const LinearBorder& other) const {
    return side_ == other.side_ && start_ == other.start_ && end_ == other.end_ && top_ == other.top_ && bottom_ == other.bottom_;
}

bool LinearBorder::operator!=(const LinearBorder& other) const {
    return !(*this == other);
}

int LinearBorder::getHashCode() const {
    return std::hash<BorderSide>()(side_) ^ std::hash<std::shared_ptr<LinearBorderEdge>>()(start_) ^ std::hash<std::shared_ptr<LinearBorderEdge>>()(end_) ^ std::hash<std::shared_ptr<LinearBorderEdge>>()(top_) ^ std::hash<std::shared_ptr<LinearBorderEdge>>()(bottom_);
}

std::string LinearBorder::toString() const {
    if (this == &LinearBorder::none) {
        return "LinearBorder.none";
    }

    std::string result = "LinearBorder(side: " + side_.toString();
    if (start_ != nullptr) result += ", start: " + start_->toString();
    if (end_ != nullptr) result += ", end: " + end_->toString();
    if (top_ != nullptr) result += ", top: " + top_->toString();
    if (bottom_ != nullptr) result += ", bottom: " + bottom_->toString();
    result += ")";
    return result;
}

} // namespace keels
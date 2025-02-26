#include "linear_border.h"
#include "edge_insets.h"
#include <flutter/lib/base/lerp.h> // For lerpDouble
#include <sstream>
#include <cmath>

namespace keels {

// LinearBorderEdge Implementation
LinearBorderEdge::LinearBorderEdge(double size, double alignment)
    : size_(size), alignment_(alignment) {
    assert(size >= 0.0 && size <= 1.0 && "Size must be between 0.0 and 1.0.");
    assert(alignment >= -1.0 && alignment <= 1.0 && "Alignment must be between -1.0 and 1.0.");
}

bool LinearBorderEdge::operator==(const LinearBorderEdge& other) const {
    return size_ == other.size_ && alignment_ == other.alignment_;
}

int LinearBorderEdge::getHashCode() const {
    std::hash<double> doubleHasher;
    return doubleHasher(size_) ^ doubleHasher(alignment_);
}

std::string LinearBorderEdge::toString() const {
    std::ostringstream oss;
    oss << "LinearBorderEdge(";
    if (size_ != 1.0) {
        oss << "size: " << size_;
    }
    if (alignment_ != 0.0) {
        oss << (size_ != 1.0 ? ", " : "") << "alignment: " << alignment_;
    }
    oss << ")";
    return oss.str();
}

// LinearBorder Implementation
const LinearBorder LinearBorder::none = LinearBorder();

LinearBorder::LinearBorder(const BorderSide& side, std::unique_ptr<const LinearBorderEdge> start,
                           std::unique_ptr<const LinearBorderEdge> end, std::unique_ptr<const LinearBorderEdge> top,
                           std::unique_ptr<const LinearBorderEdge> bottom)
    : OutlinedBorder(side), start_(std::move(start)), end_(std::move(end)),
      top_(std::move(top)), bottom_(std::move(bottom)) {}

LinearBorder LinearBorder::createStart(const BorderSide& side, double alignment, double size) {
    return LinearBorder(side, std::make_unique<LinearBorderEdge>(size, alignment), nullptr, nullptr, nullptr);
}

LinearBorder LinearBorder::createEnd(const BorderSide& side, double alignment, double size) {
    return LinearBorder(side, nullptr, std::make_unique<LinearBorderEdge>(size, alignment), nullptr, nullptr);
}

LinearBorder LinearBorder::createTop(const BorderSide& side, double alignment, double size) {
    return LinearBorder(side, nullptr, nullptr, std::make_unique<LinearBorderEdge>(size, alignment), nullptr);
}

LinearBorder LinearBorder::createBottom(const BorderSide& side, double alignment, double size) {
    return LinearBorder(side, nullptr, nullptr, nullptr, std::make_unique<LinearBorderEdge>(size, alignment));
}

std::unique_ptr<LinearBorderEdge> LinearBorder::lerp(const LinearBorderEdge* a, const LinearBorderEdge* b, double t) {
    if (a == b) {
        return a ? std::make_unique<LinearBorderEdge>(a->size_, a->alignment_) : nullptr;
    }

    const LinearBorderEdge* defaultA = a ? a : (b ? new LinearBorderEdge(0.0, b->alignment_) : new LinearBorderEdge(0.0, 0.0));
    const LinearBorderEdge* defaultB = b ? b : (a ? new LinearBorderEdge(0.0, a->alignment_) : new LinearBorderEdge(0.0, 0.0));

    auto result = std::make_unique<LinearBorderEdge>(
        lerpDouble(defaultA->size_, defaultB->size_, t),
        lerpDouble(defaultA->alignment_, defaultB->alignment_, t)
    );

    if (!a) delete defaultA;
    if (!b) delete defaultB;

    return result;
}

std::shared_ptr<ShapeBorder> LinearBorder::scale(double t) {
    return std::make_shared<LinearBorder>(
        side_.scale(t),
        start_ ? std::make_unique<LinearBorderEdge>(start_->size(), start_->alignment()) : nullptr,
        end_ ? std::make_unique<LinearBorderEdge>(end_->size(), end_->alignment()) : nullptr,
        top_ ? std::make_unique<LinearBorderEdge>(top_->size(), top_->alignment()) : nullptr,
        bottom_ ? std::make_unique<LinearBorderEdge>(bottom_->size(), bottom_->alignment()) : nullptr
    );
}

std::shared_ptr<EdgeInsetsGeometry> LinearBorder::getDimensions() const {
    double width = side_.width_;
    return std::make_shared<EdgeInsetsDirectional>(
        start_ ? width : 0.0,
        top_ ? width : 0.0,
        end_ ? width : 0.0,
        bottom_ ? width : 0.0
    );
}

std::shared_ptr<ShapeBorder> LinearBorder::lerpFrom(std::shared_ptr<ShapeBorder> a, double t) {
    if (a && a->getBorderType() == BorderType::LinearBorder) {
        auto aLinear = std::static_pointer_cast<LinearBorder>(a);
        return std::make_shared<LinearBorder>(
            BorderSide::lerp(aLinear->side_, side_, t),
            lerp(aLinear->start(), start_.get(), t),
            lerp(aLinear->end(), end_.get(), t),
            lerp(aLinear->top(), top_.get(), t),
            lerp(aLinear->bottom(), bottom_.get(), t)
        );
    }
    return ShapeBorder::lerpFrom(a, t);
}

std::shared_ptr<ShapeBorder> LinearBorder::lerpTo(std::shared_ptr<ShapeBorder> b, double t) {
    if (b && b->getBorderType() == BorderType::LinearBorder) {
        auto bLinear = std::static_pointer_cast<LinearBorder>(b);
        return std::make_shared<LinearBorder>(
            BorderSide::lerp(side_, bLinear->side_, t),
            lerp(start_.get(), bLinear->start(), t),
            lerp(end_.get(), bLinear->end(), t),
            lerp(top_.get(), bLinear->top(), t),
            lerp(bottom_.get(), bLinear->bottom(), t)
        );
    }
    return ShapeBorder::lerpTo(b, t);
}

std::shared_ptr<LinearBorder> LinearBorder::copyWithLinear(const BorderSide& side,
                                                           std::unique_ptr<const LinearBorderEdge> start,
                                                           std::unique_ptr<const LinearBorderEdge> end,
                                                           std::unique_ptr<const LinearBorderEdge> top,
                                                           std::unique_ptr<const LinearBorderEdge> bottom) {
    return std::make_shared<LinearBorder>(
        side.width_ == 0.0 ? this->side_ : side,
        start ? std::move(start) : (start_ ? std::make_unique<LinearBorderEdge>(start_->size(), start_->alignment()) : nullptr),
        end ? std::move(end) : (end_ ? std::make_unique<LinearBorderEdge>(end_->size(), end_->alignment()) : nullptr),
        top ? std::move(top) : (top_ ? std::make_unique<LinearBorderEdge>(top_->size(), top_->alignment()) : nullptr),
        bottom ? std::move(bottom) : (bottom_ ? std::make_unique<LinearBorderEdge>(bottom_->size(), bottom_->alignment()) : nullptr)
    );
}

std::shared_ptr<OutlinedBorder> LinearBorder::copyWith(const BorderSide& side) {
    return std::make_shared<LinearBorder>(
        side,
        start_ ? std::make_unique<LinearBorderEdge>(start_->size(), start_->alignment()) : nullptr,
        end_ ? std::make_unique<LinearBorderEdge>(end_->size(), end_->alignment()) : nullptr,
        top_ ? std::make_unique<LinearBorderEdge>(top_->size(), top_->alignment()) : nullptr,
        bottom_ ? std::make_unique<LinearBorderEdge>(bottom_->size(), bottom_->alignment()) : nullptr
    );
}

fml::RefPtr<Path> LinearBorder::getInnerPath(const Rect& rect, const std::optional<TextDirection>& textDirection) const {
    auto adjustedRect = getDimensions()->resolve(textDirection.value_or(TextDirection::LTR)).deflateRect(rect);
    fml::RefPtr<Path> path = fml::MakeRefCounted<Path>();
    path->addRect(adjustedRect.left, adjustedRect.top, adjustedRect.right, adjustedRect.bottom);
    return path;
}

fml::RefPtr<Path> LinearBorder::getOuterPath(const Rect& rect, const std::optional<TextDirection>& textDirection) const {
    fml::RefPtr<Path> path = fml::MakeRefCounted<Path>();
    path->addRect(rect.left, rect.top, rect.right, rect.bottom);
    return path;
}

void LinearBorder::drawEdge(flutter::Canvas& canvas, const Rect& rect, const Color& color) const {
    fml::RefPtr<Path> path = fml::MakeRefCounted<Path>();
    path->moveTo(rect.left, rect.top);
    if (rect.width() == 0.0) {
        path->lineTo(rect.left, rect.bottom);
    } else if (rect.height() == 0.0) {
        path->lineTo(rect.right, rect.top);
    } else {
        path->lineTo(rect.right, rect.top);
        path->lineTo(rect.right, rect.bottom);
        path->lineTo(rect.left, rect.bottom);
    }
    Paint paint;
    paint.setColor(std::make_shared<Color>(color));
    paint.setStrokeWidth(0.0);
    if (rect.width() == 0.0 || rect.height() == 0.0) {
        paint.setStyle(PaintingStyle::stroke);
    } else {
        paint.setStyle(PaintingStyle::fill);
    }
    // dart handle call
    // canvas.drawPath(path.get(), paint);
}

void LinearBorder::paint(flutter::Canvas& canvas, const Rect& rect, const std::optional<TextDirection>& textDirection) const {
    auto insets = getDimensions()->resolve(textDirection.value_or(TextDirection::LTR));
    bool rtl = textDirection == TextDirection::RTL;

    if (start_ && start_->size() != 0.0 && side_.style_ != BorderStyle::none) {
        Rect insetRect = Rect::fromLTWH(rect.left, rect.top + insets.top(), rect.width(), rect.height() - insets.vertical());
        double x = rtl ? rect.right - insets.right() : rect.left;
        double width = rtl ? insets.right() : insets.left();
        double height = insetRect.height() * start_->size();
        double y = (insetRect.height() - height) * ((start_->alignment() + 1.0) / 2.0);
        Rect r = Rect::fromLTWH(x, y, width, height);
        drawEdge(canvas, r, side_.color_);
    }

    if (end_ && end_->size() != 0.0 && side_.style_ != BorderStyle::none) {
        Rect insetRect = Rect::fromLTWH(rect.left, rect.top + insets.top(), rect.width(), rect.height() - insets.vertical());
        double x = rtl ? rect.left : rect.right - insets.right();
        double width = rtl ? insets.left() : insets.right();
        double height = insetRect.height() * end_->size();
        double y = (insetRect.height() - height) * ((end_->alignment() + 1.0) / 2.0);
        Rect r = Rect::fromLTWH(x, y, width, height);
        drawEdge(canvas, r, side_.color_);
    }

    if (top_ && top_->size() != 0.0 && side_.style_ != BorderStyle::none) {
        double width = rect.width() * top_->size();
        double startX = (rect.width() - width) * ((top_->alignment() + 1.0) / 2.0);
        double x = rtl ? rect.width() - startX - width : startX;
        Rect r = Rect::fromLTWH(x, rect.top, width, insets.top());
        drawEdge(canvas, r, side_.color_);
    }

    if (bottom_ && bottom_->size() != 0.0 && side_.style_ != BorderStyle::none) {
        double width = rect.width() * bottom_->size();
        double startX = (rect.width() - width) * ((bottom_->alignment() + 1.0) / 2.0);
        double x = rtl ? rect.width() - startX - width : startX;
        Rect r = Rect::fromLTWH(x, rect.bottom - insets.bottom(), width, side_.width_);
        drawEdge(canvas, r, side_.color_);
    }
}

bool LinearBorder::operator==(const ShapeBorder& other) const {
    if (other.getBorderType() != BorderType::LinearBorder) {
        return false;
    }
    const LinearBorder& otherLinear = static_cast<const LinearBorder&>(other);
    return side_ == otherLinear.side_ &&
           ((!start_ && !otherLinear.start_) || (start_ && otherLinear.start_ && *start_ == *otherLinear.start_)) &&
           ((!end_ && !otherLinear.end_) || (end_ && otherLinear.end_ && *end_ == *otherLinear.end_)) &&
           ((!top_ && !otherLinear.top_) || (top_ && otherLinear.top_ && *top_ == *otherLinear.top_)) &&
           ((!bottom_ && !otherLinear.bottom_) || (bottom_ && otherLinear.bottom_ && *bottom_ == *otherLinear.bottom_));
}

int LinearBorder::getHashCode() const {
    // fie me, it will be modified
    std::hash<int> intHasher;
    return intHasher(static_cast<int>(side_.width_)) ^
           intHasher(static_cast<int>(side_.style_)) ^
           intHasher(side_.color_.getValue()) ^
           (start_ ? start_->getHashCode() : 0) ^
           (end_ ? end_->getHashCode() : 0) ^
           (top_ ? top_->getHashCode() : 0) ^
           (bottom_ ? bottom_->getHashCode() : 0);
}

std::string LinearBorder::toString() const {
    if (this == &LinearBorder::none) {
        return "LinearBorder.none";
    }

    std::ostringstream oss;
    oss << "LinearBorder(side: " << side_.toString();
    if (start_) oss << ", start: " << start_->toString();
    if (end_) oss << ", end: " << end_->toString();
    if (top_) oss << ", top: " << top_->toString();
    if (bottom_) oss << ", bottom: " << bottom_->toString();
    oss << ")";
    return oss.str();
}

} // namespace keels
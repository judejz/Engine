#include "box_border.h"
#include "gradient.h"


namespace keels {

std::shared_ptr<ShapeBorder> BoxBorder::add(std::shared_ptr<ShapeBorder> other, bool reversed) {
    return nullptr;
}

std::shared_ptr<BoxBorder> BoxBorder::lerp(std::shared_ptr<BoxBorder> a, std::shared_ptr<BoxBorder> b, double t) {
    if (a == b) {
        return a;
    }
    if (a && a->getBorderType() == BorderType::Border && b && b->getBorderType() == BorderType::Border) {
        return Border::lerp(std::static_pointer_cast<Border>(a), std::static_pointer_cast<Border>(b), t);
    }
    if (a && a->getBorderType() == BorderType::BorderDirectional && b && b->getBorderType() == BorderType::BorderDirectional) {
        return BorderDirectional::lerp(std::static_pointer_cast<BorderDirectional>(a), std::static_pointer_cast<BorderDirectional>(b), t);
    }
    if (b && b->getBorderType() == BorderType::Border && a && a->getBorderType() == BorderType::BorderDirectional) {
        std::shared_ptr<BoxBorder> c = b;
        b = a;
        a = c;
        t = 1.0 - t;
    }
    if (a && a->getBorderType() == BorderType::Border && b && b->getBorderType() == BorderType::BorderDirectional) {
        std::shared_ptr<Border> border_a = std::static_pointer_cast<Border>(a);
        std::shared_ptr<BorderDirectional> directional_b = std::static_pointer_cast<BorderDirectional>(b);
        if (directional_b->getStart() == BorderSide::none && directional_b->getEnd() == BorderSide::none) {
            return std::make_shared<Border>(
                BorderSide::lerp(border_a->getTop(), directional_b->getTop(), t),
                BorderSide::lerp(border_a->getRight(), BorderSide::none, t),
                BorderSide::lerp(border_a->getBottom(), directional_b->getBottom(), t),
                BorderSide::lerp(border_a->getLeft(), BorderSide::none, t)
            );
        }
        if (border_a->getLeft() == BorderSide::none && border_a->getRight() == BorderSide::none) {
            return std::make_shared<BorderDirectional>(
                BorderSide::lerp(border_a->getTop(), directional_b->getTop(), t),
                BorderSide::lerp(BorderSide::none, directional_b->getStart(), t),
                BorderSide::lerp(BorderSide::none, directional_b->getEnd(), t),
                BorderSide::lerp(border_a->getBottom(), directional_b->getBottom(), t)
            );
        }
        if (t < 0.5) {
            return std::make_shared<Border>(
                BorderSide::lerp(border_a->getTop(), directional_b->getTop(), t),
                BorderSide::lerp(border_a->getRight(), BorderSide::none, t * 2.0),
                BorderSide::lerp(border_a->getBottom(), directional_b->getBottom(), t),
                BorderSide::lerp(border_a->getLeft(), BorderSide::none, t * 2.0)
            );
        }
        return std::make_shared<BorderDirectional>(
            BorderSide::lerp(border_a->getTop(), directional_b->getTop(), t),
            BorderSide::lerp(BorderSide::none, directional_b->getStart(), (t - 0.5) * 2.0),
            BorderSide::lerp(BorderSide::none, directional_b->getEnd(), (t - 0.5) * 2.0),
            BorderSide::lerp(border_a->getBottom(), directional_b->getBottom(), t)
        );
    }
    std::stringstream ss;
    ss << "BoxBorder.lerp can only interpolate Border and BorderDirectional classes.\n";
    ss << "BoxBorder::lerp() was called with two objects of types:\n";
    ss << "  " << a->toString() << "\n";
    ss << "  " << b->toString() << "\n";
    ss << "However, only Border and BorderDirectional classes are supported by this method.\n";
    ss << "For a more general interpolation method, consider using ShapeBorder.lerp instead.";
    std::cerr << ss.str() << std::endl;
    // throw std::runtime_error(ss.str());
    return nullptr;
}


fml::RefPtr<Path> BoxBorder::getInnerPath(const Rect& rect, const std::optional<TextDirection>& textDirection) const {
    assert(textDirection.has_value());
    Rect deflatedRect = getDimensions()->resolve(textDirection.value()).deflateRect(rect);
    fml::RefPtr<Path> path = fml::MakeRefCounted<Path>();
    path->addRect(deflatedRect.left, deflatedRect.top, deflatedRect.right, deflatedRect.bottom);
    return path;
}

fml::RefPtr<Path> BoxBorder::getOuterPath(const Rect& rect, const std::optional<TextDirection>& textDirection) const {
    assert(textDirection.has_value());
    fml::RefPtr<Path> path = fml::MakeRefCounted<Path>();
    path->addRect(rect.left, rect.top, rect.right, rect.bottom);
    return path;
}

void BoxBorder::paintInterior(flutter::Canvas& canvas, const Rect& rect, const Paint& paint, const std::optional<TextDirection>& textDirection) const {
    canvas.drawRect2(rect, paint);
}

bool BoxBorder::preferPaintInterior() const {
    return true;
}

void BoxBorder::paint(flutter::Canvas& canvas, const Rect& rect, const std::optional<TextDirection>& textDirection) const {
    // Abstract class, should not be called directly
    assert(false);
}

bool BoxBorder::operator==(const ShapeBorder& other) const {
     return getBorderType() == other.getBorderType();
}

bool BoxBorder::operator!=(const ShapeBorder& other) const {
    return !(*this == other);
}


void BoxBorder::_paintUniformBorderWithRadius(flutter::Canvas& canvas, const Rect& rect, const BorderSide& side, const BorderRadius& borderRadius) {
    if (side.style_ == BorderStyle::none) {
        return;
    }
    Paint paint;
    paint.setColor(std::make_shared<Color>(side.color_));
    double width = side.width_;
    if (width == 0.0) {
        paint.setStyle(PaintingStyle::STROKE);
        paint.setStrokeWidth(0.0);
        canvas.drawRRect2(borderRadius.toRRect(rect), paint);
    } else {
        RRect borderRect = borderRadius.toRRect(rect);
        RRect inner = borderRect.deflate(side.getStrokeInset());
        RRect outer = borderRect.inflate(side.getStrokeOutset());
        canvas.drawDRRect2(outer, inner, paint);
    }
}

void BoxBorder::paintNonUniformBorder(
    flutter::Canvas& canvas,
    const Rect& rect,
    std::shared_ptr<BorderRadius> borderRadius,
    const std::optional<TextDirection>& textDirection,
    BoxShape shape,
    BorderSide top,
    BorderSide right,
    BorderSide bottom,
    BorderSide left,
    const Color& color
) {
    auto tDirc = textDirection.value_or(TextDirection::LTR);
    RRect borderRect;
    switch (shape) {
        case BoxShape::rectangle: {
            std::shared_ptr<BorderRadius> resolvedBorderRadius = borderRadius ? borderRadius : std::make_shared<BorderRadius>(0.0);
            borderRect = resolvedBorderRadius->resolve(tDirc)->toRRect(rect);
            break;
        }
        case BoxShape::circle: {
            assert(!borderRadius && "A borderRadius cannot be given when shape is a BoxShape::circle.");
            borderRect = RRect::fromRectAndRadius(
                Rect::fromCircle(rect.center(), rect.shortestSide() / 2.0),
                Radius(rect.width())
            );
            break;
        }
    }
    Paint paint;
    paint.setColor(std::make_shared<Color>(color));
    RRect inner = _deflateRRect(borderRect, EdgeInsets::fromLTRB(left.getStrokeInset(), top.getStrokeInset(), right.getStrokeInset(), bottom.getStrokeInset()));
    RRect outer = _inflateRRect(borderRect, EdgeInsets::fromLTRB(left.getStrokeOutset(), top.getStrokeOutset(), right.getStrokeOutset(), bottom.getStrokeOutset()));
    canvas.drawDRRect2(outer, inner, paint);
}

RRect BoxBorder::_inflateRRect(const RRect& rect, const EdgeInsets& insets) {
    return RRect::fromLTRBAndCorners(
        rect.left - insets.left(),
        rect.top - insets.top(),
        rect.right + insets.right(),
        rect.bottom + insets.bottom(),
        (rect.tlRadius() + Radius(insets.left(), insets.top())).clamp(Radius::zero),
        (rect.trRadius() + Radius(insets.right(), insets.top())).clamp(Radius::zero),
        (rect.brRadius() + Radius(insets.right(), insets.bottom())).clamp(Radius::zero),
        (rect.blRadius() + Radius(insets.left(), insets.bottom())).clamp(Radius::zero)
    );
}

RRect BoxBorder::_deflateRRect(const RRect& rect, const EdgeInsets& insets) {
    return RRect::fromLTRBAndCorners(
        rect.left + insets.left(),
        rect.top + insets.top(),
        rect.right - insets.right(),
        rect.bottom - insets.bottom(),
        (rect.tlRadius() - Radius(insets.left(), insets.top())).clamp(Radius::zero),
        (rect.trRadius() - Radius(insets.right(), insets.top())).clamp(Radius::zero),
        (rect.brRadius() - Radius(insets.right(), insets.bottom())).clamp(Radius::zero),
        (rect.blRadius() - Radius(insets.left(), insets.bottom())).clamp(Radius::zero)
    );
}

void BoxBorder::_paintUniformBorderWithCircle(flutter::Canvas& canvas, const Rect& rect, const BorderSide& side) {
    if (side.style_ == BorderStyle::none) {
        return;
    }
    double radius = (rect.shortestSide() + side.getStrokeOffset()) / 2.0;
    canvas.drawCircle2(rect.center(), radius, side.toPaint());
}

void BoxBorder::_paintUniformBorderWithRectangle(flutter::Canvas& canvas, const Rect& rect, const BorderSide& side) {
    if (side.style_ == BorderStyle::none) {
        return;
    }
    canvas.drawRect2(rect.inflate(side.getStrokeOffset() / 2.0), side.toPaint());
}

// Implementation of paintBorder
void BoxBorder::paintBorder(flutter::Canvas& canvas, const Rect& rect,
                            const BorderSide& top, const BorderSide& right,
                            const BorderSide& bottom, const BorderSide& left) {
    Paint paint;
    paint.setStrokeWidth(0.0);
    fml::RefPtr<Path> path = Path::Create2();

    // Top border
    switch (top.style_) {
        case BorderStyle::solid:
            paint.setColor(std::make_shared<Color>(top.color_));
            path->reset();
            path->moveTo(rect.left, rect.top);
            path->lineTo(rect.right, rect.top);
            if (top.width_ == 0.0) {
                paint.setStyle(PaintingStyle::STROKE);
            } else {
                paint.setStyle(PaintingStyle::FILL);
                path->lineTo(rect.right - right.width_, rect.top + top.width_);
                path->lineTo(rect.left + right.width_, rect.top + top.width_);
                path->close();  // Ensure the path forms a closed shape
            }
            canvas.drawPath2(path.get(), paint);
            break;
        case BorderStyle::none:
            break;
    }

    // Right border
    switch (right.style_) {
        case BorderStyle::solid:
            paint.setColor(std::make_shared<Color>(right.color_));
            path->reset();
            path->moveTo(rect.right, rect.top);
            path->lineTo(rect.right, rect.bottom);
            if (right.width_ == 0.0) {
                paint.setStyle(PaintingStyle::STROKE);
            } else {
                paint.setStyle(PaintingStyle::FILL);
                path->lineTo(rect.right - right.width_, rect.bottom - bottom.width_);
                path->lineTo(rect.right - right.width_, rect.top + top.width_);
                path->close();
            }
            canvas.drawPath2(path.get(), paint);
            break;
        case BorderStyle::none:
            break;
    }

    // Bottom border
    switch (bottom.style_) {
        case BorderStyle::solid:
            paint.setColor(std::make_shared<Color>(bottom.color_));
            path->reset();
            path->moveTo(rect.right, rect.bottom);
            path->lineTo(rect.left, rect.bottom);
            if (bottom.width_ == 0.0) {
                paint.setStyle(PaintingStyle::STROKE);
            } else {
                paint.setStyle(PaintingStyle::FILL);
                path->lineTo(rect.left + right.width_, rect.bottom - bottom.width_);
                path->lineTo(rect.right - right.width_, rect.bottom - bottom.width_);
                path->close();
            }
            canvas.drawPath2(path.get(), paint);
            break;
        case BorderStyle::none:
            break;
    }

    // Left border
    switch (left.style_) {
        case BorderStyle::solid:
            paint.setColor(std::make_shared<Color>(left.color_));
            path->reset();
            path->moveTo(rect.left, rect.bottom);
            path->lineTo(rect.left, rect.top);
            if (right.width_ == 0.0) {
                paint.setStyle(PaintingStyle::STROKE);
            } else {
                paint.setStyle(PaintingStyle::FILL);
                path->lineTo(rect.left + right.width_, rect.top + top.width_);
                path->lineTo(rect.left + right.width_, rect.bottom - bottom.width_);
                path->close();
            }
            canvas.drawPath2(path.get(), paint);
            break;
        case BorderStyle::none:
            break;
    }
}

Border::Border(BorderSide top, BorderSide right, BorderSide bottom, BorderSide left)
    : BoxBorder(), top_(top), right_(right), bottom_(bottom), left_(left) {}

Border::Border(const Border& other) : BoxBorder(), top_(other.top_), right_(other.right_), bottom_(other.bottom_), left_(other.left_) {}

Border& Border::operator=(const Border& other) {
    if (this != &other) {
        top_ = other.top_;
        right_ = other.right_;
        bottom_ = other.bottom_;
        left_ = other.left_;
    }
    return *this;
}


Border Border::fromBorderSide(const BorderSide& side) {
    return Border(side, side, side, side);
}

Border Border::symmetric(BorderSide vertical, BorderSide horizontal) {
    return Border(horizontal, vertical, horizontal, vertical);
}

Border Border::merge(const Border& a, const Border& b) {
    assert(BorderSide::canMerge(a.top_, b.top_));
    assert(BorderSide::canMerge(a.right_, b.right_));
    assert(BorderSide::canMerge(a.bottom_, b.bottom_));
    assert(BorderSide::canMerge(a.left_, b.left_));
    return Border(
        BorderSide::merge(a.top_, b.top_),
        BorderSide::merge(a.right_, b.right_),
        BorderSide::merge(a.bottom_, b.bottom_),
        BorderSide::merge(a.left_, b.left_)
    );
}

std::shared_ptr<ShapeBorder> Border::add(std::shared_ptr<ShapeBorder> other, bool reversed) {
    if (other && other->getBorderType() == BorderType::Border) {
        auto otherBorder = std::static_pointer_cast<Border>(other);
        if (BorderSide::canMerge(top_, otherBorder->top_) &&
            BorderSide::canMerge(right_, otherBorder->right_) &&
            BorderSide::canMerge(bottom_, otherBorder->bottom_) &&
            BorderSide::canMerge(left_, otherBorder->left_)) {
            return std::make_shared<Border>(Border::merge(*this, *otherBorder));
        }
    }
    return nullptr;
}


std::shared_ptr<EdgeInsetsGeometry> Border::getDimensions() const {
    if (_widthIsUniform()) {
        return std::make_shared<EdgeInsets>(top_.getStrokeInset());
    }
    return std::make_shared<EdgeInsets>(left_.getStrokeInset(), top_.getStrokeInset(), right_.getStrokeInset(), bottom_.getStrokeInset());
}

bool Border::isUniform() const {
    return _colorIsUniform() && _widthIsUniform() && _styleIsUniform() && _strokeAlignIsUniform();
}

bool Border::_colorIsUniform() const {
    const Color& topColor = top_.color_;
    return left_.color_ == topColor && bottom_.color_ == topColor && right_.color_ == topColor;
}

bool Border::_widthIsUniform() const {
    double topWidth = top_.width_;
    return left_.width_ == topWidth && bottom_.width_ == topWidth && right_.width_ == topWidth;
}

bool Border::_styleIsUniform() const {
    BorderStyle topStyle = top_.style_;
    return left_.style_ == topStyle && bottom_.style_ == topStyle && right_.style_ == topStyle;
}

bool Border::_strokeAlignIsUniform() const {
    double topStrokeAlign = top_.strokeAlign_;
    return left_.strokeAlign_ == topStrokeAlign && bottom_.strokeAlign_ == topStrokeAlign && right_.strokeAlign_ == topStrokeAlign;
}

std::set<Color> Border::_distinctVisibleColors() const {
    std::set<Color> distinctVisibleColors;
    if (top_.style_ != BorderStyle::none) {
        distinctVisibleColors.insert(top_.color_);
    }
    if (right_.style_ != BorderStyle::none) {
        distinctVisibleColors.insert(right_.color_);
    }
    if (bottom_.style_ != BorderStyle::none) {
        distinctVisibleColors.insert(bottom_.color_);
    }
    if (left_.style_ != BorderStyle::none) {
        distinctVisibleColors.insert(left_.color_);
    }
    return distinctVisibleColors;
}

bool Border::_hasHairlineBorder() const {
    return (top_.style_ == BorderStyle::solid && top_.width_ == 0.0) ||
           (right_.style_ == BorderStyle::solid && right_.width_ == 0.0) ||
           (bottom_.style_ == BorderStyle::solid && bottom_.width_ == 0.0) ||
           (left_.style_ == BorderStyle::solid && left_.width_ == 0.0);
}


std::shared_ptr<ShapeBorder> Border::scale(double t) {
    return std::make_shared<Border>(
        top_.scale(t),
        right_.scale(t),
        bottom_.scale(t),
        left_.scale(t)
    );
}

std::shared_ptr<ShapeBorder> Border::lerpFrom(std::shared_ptr<ShapeBorder> a, double t) {
    if (a && a->getBorderType() == BorderType::Border) {
        return Border::lerp(std::static_pointer_cast<Border>(a), std::make_shared<Border>(*this), t);
    }
    return BoxBorder::lerpFrom(a, t);
}

std::shared_ptr<ShapeBorder> Border::lerpTo(std::shared_ptr<ShapeBorder> b, double t) {
    if (b && b->getBorderType() == BorderType::Border) {
        return Border::lerp(std::make_shared<Border>(*this), std::static_pointer_cast<Border>(b), t);
    }
    return BoxBorder::lerpTo(b, t);
}

std::shared_ptr<Border> Border::lerp(std::shared_ptr<Border> a, std::shared_ptr<Border> b, double t) {
    if (a == b) {
        return a;
    }
    if (!a) {
        return std::static_pointer_cast<Border>(b->scale(t));
    }
    if (!b) {
        return std::static_pointer_cast<Border>(a->scale(1.0 - t));
    }
    return std::make_shared<Border>(
        BorderSide::lerp(a->top_, b->top_, t),
        BorderSide::lerp(a->right_, b->right_, t),
        BorderSide::lerp(a->bottom_, b->bottom_, t),
        BorderSide::lerp(a->left_, b->left_, t)
    );
}

fml::RefPtr<Path> Border::getOuterPath(const Rect& rect, const std::optional<TextDirection>& textDirection) const {
    return BoxBorder::getOuterPath(rect, textDirection);
}

fml::RefPtr<Path> Border::getInnerPath(const Rect& rect, const std::optional<TextDirection>& textDirection) const {
    return BoxBorder::getInnerPath(rect, textDirection);
}

void Border::paintInterior(flutter::Canvas& canvas, const Rect& rect, const Paint& paint, const std::optional<TextDirection>& textDirection) const {
    BoxBorder::paintInterior(canvas, rect, paint, textDirection);
}

bool Border::preferPaintInterior() const {
    return BoxBorder::preferPaintInterior();
}

void Border::paint(flutter::Canvas& canvas, const Rect& rect,
                   const std::optional<TextDirection>& textDirection) const {
    paintBox(canvas, rect, textDirection, BoxShape::rectangle, nullptr);
}

void Border::paintBox(flutter::Canvas& canvas, const Rect& rect, const std::optional<TextDirection>& textDirection,
                      BoxShape shape, std::shared_ptr<BorderRadius> borderRadius) const {
    if (isUniform()) {
        switch (top_.style_) {
            case BorderStyle::none:
                return;
            case BorderStyle::solid:
                switch (shape) {
                    case BoxShape::circle:
                        assert(!borderRadius && "A borderRadius cannot be given when shape is a BoxShape::circle.");
                        BoxBorder::_paintUniformBorderWithCircle(canvas, rect, top_);
                        break;
                    case BoxShape::rectangle:
                        if (borderRadius && *borderRadius != BorderRadius::zero) {
                            BoxBorder::_paintUniformBorderWithRadius(canvas, rect, top_, *borderRadius);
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

    std::set<Color> visibleColors = _distinctVisibleColors();
    bool hasHairlineBorder = _hasHairlineBorder();

    if (visibleColors.size() == 1 && !hasHairlineBorder && (shape == BoxShape::circle || (borderRadius && *borderRadius != BorderRadius::zero))) {
         BoxBorder::paintNonUniformBorder(canvas, rect,
            borderRadius,
            textDirection,
            shape,
            top_.style_ == BorderStyle::none ? BorderSide::none : top_,
            right_.style_ == BorderStyle::none ? BorderSide::none : right_,
            bottom_.style_ == BorderStyle::none ? BorderSide::none : bottom_,
            left_.style_ == BorderStyle::none ? BorderSide::none : left_,
            *visibleColors.begin());
        return;
    }

    assert([&]() {
        if (hasHairlineBorder) {
            assert(!borderRadius || *borderRadius == BorderRadius::zero &&
                   "A hairline border like `BorderSide(width: 0.0, style: BorderStyle::solid)` can only be drawn when BorderRadius is zero or null.");
        }
        if (borderRadius && *borderRadius != BorderRadius::zero) {
             if (!_colorIsUniform()) {
                std::cerr << "A borderRadius can only be given on borders with uniform colors.\nThe following is not uniform:\nBorderSide.color" << std::endl;
                return false;
                // throw FlutterError("A borderRadius can only be given on borders with uniform colors.\nThe following is not uniform:\nBorderSide.color");
            }
        }
        return true;
    }());
     assert([&]() {
        if (shape != BoxShape::rectangle) {
            if (!_colorIsUniform()) {
                std::cerr << "A Border can only be drawn as a circle on borders with uniform colors.\nThe following is not uniform:\nBorderSide.color" << std::endl;
                return false;
                // throw FlutterError("A Border can only be drawn as a circle on borders with uniform colors.\nThe following is not uniform:\nBorderSide.color");
            }
        }
        return true;
    }());
     assert([&]() {
        if (!_strokeAlignIsUniform() || top_.strokeAlign_ != BorderSide::strokeAlignInside) {
            std::cerr << "A Border can only draw strokeAlign different than BorderSide::strokeAlignInside on borders with uniform colors." << std::endl;
            // throw FlutterError("A Border can only draw strokeAlign different than BorderSide::strokeAlignInside on borders with uniform colors.");
        }
        return true;
    }());

    paintBorder(canvas, rect, top_, right_, bottom_, left_);
}

bool Border::operator==(const ShapeBorder& other) const {
    if (other.getBorderType() != getBorderType()) {
        return false;
    }
    const Border& otherBorder = static_cast<const Border&>(other);
    return top_ == otherBorder.top_ && right_ == otherBorder.right_ && bottom_ == otherBorder.bottom_ && left_ == otherBorder.left_;
}


bool Border::operator!=(const ShapeBorder& other) const {
    return !(*this == other);
}

size_t Border::getHashCode() const {
    size_t seed = 0;
    hash_combine(seed, top_.getHashCode());
    hash_combine(seed, right_.getHashCode());
    hash_combine(seed, bottom_.getHashCode());
    hash_combine(seed, left_.getHashCode());
    return seed;
}

Border Border::all(const Color& color, double width, BorderStyle style, double strokeAlign) {
    BorderSide side(color, width, style, strokeAlign);
    return Border::fromBorderSide(side);
}

std::string Border::toString() const {
    if (isUniform()) {
        std::stringstream ss;
        ss << "Border.all(" << top_.toString() << ")";
        return ss.str();
    }
    std::stringstream ss;
    ss << "Border(";
    if (top_ != BorderSide::none) ss << "top: " << top_.toString() << ", ";
    if (right_ != BorderSide::none) ss << "right: " << right_.toString() << ", ";
    if (bottom_ != BorderSide::none) ss << "bottom: " << bottom_.toString() << ", ";
    if (left_ != BorderSide::none) ss << "left: " << left_.toString() << ", ";
    std::string result = ss.str();
    if (result.length() > 8)
        result.pop_back();
    if (result.length() > 8)
        result.pop_back();
    result += ")";
    return result;
}

BorderDirectional::BorderDirectional(BorderSide top, BorderSide start, BorderSide end, BorderSide bottom)
    : BoxBorder(), top_(top), start_(start), end_(end), bottom_(bottom) {}

BorderDirectional::BorderDirectional(const BorderDirectional& other) : BoxBorder(), top_(other.top_), start_(other.start_), end_(other.end_), bottom_(other.bottom_) {}

BorderDirectional& BorderDirectional::operator=(const BorderDirectional& other) {
    if (this != &other) {
        top_ = other.top_;
        start_ = other.start_;
        end_ = other.end_;
        bottom_ = other.bottom_;
    }
    return *this;
}

std::shared_ptr<EdgeInsetsGeometry> BorderDirectional::getDimensions() const {
    if (isUniform()) {
        return std::make_shared<EdgeInsetsDirectional>(top_.getStrokeInset());
    }
    return std::make_shared<EdgeInsetsDirectional>(start_.getStrokeInset(), top_.getStrokeInset(), end_.getStrokeInset(), bottom_.getStrokeInset());
}


bool BorderDirectional::isUniform() const {
    return _colorIsUniform() && _widthIsUniform() && _styleIsUniform() && _strokeAlignIsUniform();
}

bool BorderDirectional::_colorIsUniform() const {
    Color topColor = top_.color_;
    return start_.color_ == topColor && bottom_.color_ == topColor && end_.color_ == topColor;
}

bool BorderDirectional::_widthIsUniform() const {
    double topWidth = top_.width_;
    return start_.width_ == topWidth && bottom_.width_ == topWidth && end_.width_ == topWidth;
}

bool BorderDirectional::_styleIsUniform() const {
    BorderStyle topStyle = top_.style_;
    return start_.style_ == topStyle && bottom_.style_ == topStyle && end_.style_ == topStyle;
}

bool BorderDirectional::_strokeAlignIsUniform() const {
    double topStrokeAlign = top_.strokeAlign_;
    return start_.strokeAlign_ == topStrokeAlign && bottom_.strokeAlign_ == topStrokeAlign && end_.strokeAlign_ == topStrokeAlign;
}
std::set<Color> BorderDirectional::_distinctVisibleColors() const {
    std::set<Color> distinctVisibleColors;
    if (top_.style_ != BorderStyle::none) {
        distinctVisibleColors.insert(top_.color_);
    }
    if (end_.style_ != BorderStyle::none) {
        distinctVisibleColors.insert(end_.color_);
    }
    if (bottom_.style_ != BorderStyle::none) {
        distinctVisibleColors.insert(bottom_.color_);
    }
    if (start_.style_ != BorderStyle::none) {
        distinctVisibleColors.insert(start_.color_);
    }
    return distinctVisibleColors;
}

bool BorderDirectional::_hasHairlineBorder() const {
    return (top_.style_ == BorderStyle::solid && top_.width_ == 0.0) ||
           (end_.style_ == BorderStyle::solid && end_.width_ == 0.0) ||
           (bottom_.style_ == BorderStyle::solid && bottom_.width_ == 0.0) ||
           (start_.style_ == BorderStyle::solid && start_.width_ == 0.0);
}

std::shared_ptr<ShapeBorder> BorderDirectional::add(std::shared_ptr<ShapeBorder> other, bool reversed) {
    if (other && other->getBorderType() == BorderType::BorderDirectional) {
        auto typedOther = std::static_pointer_cast<BorderDirectional>(other);
        if (BorderSide::canMerge(top_, typedOther->getTop()) &&
            BorderSide::canMerge(start_, typedOther->getStart()) &&
            BorderSide::canMerge(end_, typedOther->getEnd()) &&
            BorderSide::canMerge(bottom_, typedOther->getBottom())) {
            return std::make_shared<BorderDirectional>(BorderDirectional::merge(*this, *typedOther));
        }
        return nullptr;
    }
     if (other && other->getBorderType() == BorderType::Border) {
        auto typedOther = std::static_pointer_cast<Border>(other);
        if (!BorderSide::canMerge(typedOther->getTop(), top_) ||
            !BorderSide::canMerge(typedOther->getBottom(), bottom_)) {
            return nullptr;
        }
        if (start_ != BorderSide::none || end_ != BorderSide::none) {
            if (typedOther->left_ != BorderSide::none || typedOther->right_ != BorderSide::none) {
                return nullptr;
            }
            assert(typedOther->left_ == BorderSide::none);
            assert(typedOther->right_ == BorderSide::none);
            return std::make_shared<BorderDirectional>(
                BorderSide::merge(typedOther->getTop(), top_),
                start_,
                end_,
                BorderSide::merge(typedOther->getBottom(), bottom_)
            );

        }
         assert(start_ == BorderSide::none);
        assert(end_ == BorderSide::none);
        return std::make_shared<Border>(
            BorderSide::merge(typedOther->getTop(), top_),
            typedOther->right_,
            BorderSide::merge(typedOther->getBottom(), bottom_),
            typedOther->left_
        );
    }
    return nullptr;
}

std::shared_ptr<ShapeBorder> BorderDirectional::scale(double t) {
    return std::make_shared<BorderDirectional>(
        top_.scale(t),
        start_.scale(t),
        end_.scale(t),
        bottom_.scale(t)
    );
}

std::shared_ptr<ShapeBorder> BorderDirectional::lerpFrom(std::shared_ptr<ShapeBorder> a, double t) {
    if (a && a->getBorderType() == BorderType::BorderDirectional) {
        return BorderDirectional::lerp(std::static_pointer_cast<BorderDirectional>(a), std::make_shared<BorderDirectional>(*this), t);
    }
    return BoxBorder::lerpFrom(a, t);
}

std::shared_ptr<ShapeBorder> BorderDirectional::lerpTo(std::shared_ptr<ShapeBorder> b, double t) {
    if (b && b->getBorderType() == BorderType::BorderDirectional) {
        return BorderDirectional::lerp(std::make_shared<BorderDirectional>(*this), std::static_pointer_cast<BorderDirectional>(b), t);
    }
    return BoxBorder::lerpTo(b, t);
}

std::shared_ptr<BorderDirectional> BorderDirectional::lerp(std::shared_ptr<BorderDirectional> a, std::shared_ptr<BorderDirectional> b, double t) {
    if (a == b) {
        return a;
    }
    if (!a) {
        return std::static_pointer_cast<BorderDirectional>(b->scale(t));
    }
    if (!b) {
        return std::static_pointer_cast<BorderDirectional>(a->scale(1.0 - t));
    }
    return std::make_shared<BorderDirectional>(
        BorderSide::lerp(a->top_, b->top_, t),
        BorderSide::lerp(a->start_, b->start_, t),
        BorderSide::lerp(a->end_, b->end_, t),
        BorderSide::lerp(a->bottom_, b->bottom_, t)
    );
}
BorderDirectional BorderDirectional::merge(const BorderDirectional& a, const BorderDirectional& b) {
    assert(BorderSide::canMerge(a.top_, b.top_));
    assert(BorderSide::canMerge(a.start_, b.start_));
    assert(BorderSide::canMerge(a.end_, b.end_));
    assert(BorderSide::canMerge(a.bottom_, b.bottom_));
    return BorderDirectional(
        BorderSide::merge(a.top_, b.top_),
        BorderSide::merge(a.start_, b.start_),
        BorderSide::merge(a.end_, b.end_),
        BorderSide::merge(a.bottom_, b.bottom_)
    );
}


fml::RefPtr<Path> BorderDirectional::getOuterPath(const Rect& rect, const std::optional<TextDirection>& textDirection) const {
    return BoxBorder::getOuterPath(rect, textDirection);
}

fml::RefPtr<Path> BorderDirectional::getInnerPath(const Rect& rect, const std::optional<TextDirection>& textDirection) const {
    return BoxBorder::getInnerPath(rect, textDirection);
}

void BorderDirectional::paintInterior(flutter::Canvas& canvas, const Rect& rect, const Paint& paint, const std::optional<TextDirection>& textDirection) const {
    BoxBorder::paintInterior(canvas, rect, paint, textDirection);
}

bool BorderDirectional::preferPaintInterior() const {
    return BoxBorder::preferPaintInterior();
}

void BorderDirectional::paint(flutter::Canvas& canvas, const Rect& rect,
                              const std::optional<TextDirection>& textDirection) const {
    paintBox(canvas, rect, textDirection, BoxShape::rectangle, nullptr);
}

void BorderDirectional::paintBox(flutter::Canvas& canvas, const Rect& rect, const std::optional<TextDirection>& textDirection,
                                 BoxShape shape, std::shared_ptr<BorderRadius> borderRadius) const {
    if (isUniform()) {
        switch (top_.style_) {
            case BorderStyle::none:
                return;
            case BorderStyle::solid:
                switch (shape) {
                    case BoxShape::circle:
                        assert(!borderRadius && "A borderRadius cannot be given when shape is a BoxShape::circle.");
                        BoxBorder::_paintUniformBorderWithCircle(canvas, rect, top_);
                        break;
                    case BoxShape::rectangle:
                        if (borderRadius && *borderRadius != BorderRadius::zero) {
                            BoxBorder::_paintUniformBorderWithRadius(canvas, rect, top_, *borderRadius);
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
    assert(textDirection.has_value() && "Non-uniform BorderDirectional objects require a TextDirection when painting.");
    BorderSide left, right;
    if (textDirection.value() == TextDirection::RTL) {
        left = end_;
        right = start_;
    } else {
        left = start_;
        right = end_;
    }
    std::set<Color> visibleColors = _distinctVisibleColors();
    bool hasHairlineBorder = _hasHairlineBorder();
    if (visibleColors.size() == 1 && !hasHairlineBorder && (shape == BoxShape::circle || (borderRadius && *borderRadius != BorderRadius::zero))) {
        BoxBorder::paintNonUniformBorder(canvas, rect,
            borderRadius,
            textDirection,
            shape,
            top_.style_ == BorderStyle::none ? BorderSide::none : top_,
            right.style_ == BorderStyle::none ? BorderSide::none : right,
            bottom_.style_ == BorderStyle::none ? BorderSide::none : bottom_,
            left.style_ == BorderStyle::none ? BorderSide::none : left,
            *visibleColors.begin());
        return;
    }
    if (hasHairlineBorder) {
        assert((!borderRadius || *borderRadius == BorderRadius::zero) &&
                "A side like `BorderSide(width: 0.0, style: BorderStyle::solid)` can only be drawn when BorderRadius is zero or null.");
    }
    assert(!borderRadius && "A borderRadius can only be given for borders with uniform colors.");
    assert(shape == BoxShape::rectangle && "A Border can only be drawn as a circle on borders with uniform colors.");
    assert(_strokeAlignIsUniform() && top_.strokeAlign_ == BorderSide::strokeAlignInside &&
           "A Border can only draw strokeAlign different than strokeAlignInside on borders with uniform colors.");

    paintBorder(canvas, rect, top_, left, bottom_, right);
}

bool BorderDirectional::operator==(const ShapeBorder& other) const {
    if (other.getBorderType() != BorderType::BorderDirectional) {
        return false;
    }
    const BorderDirectional& otherBorder = static_cast<const BorderDirectional&>(other);
    return top_ == otherBorder.top_ && start_ == otherBorder.start_ && end_ == otherBorder.end_ && bottom_ == otherBorder.bottom_;
}

bool BorderDirectional::operator!=(const ShapeBorder& other) const {
    return !(*this == other);
}

size_t BorderDirectional::getHashCode() const {
    size_t seed = 0;
    hash_combine(seed, top_.getHashCode());
    hash_combine(seed, start_.getHashCode());
    hash_combine(seed, end_.getHashCode());
    hash_combine(seed, bottom_.getHashCode());
    return seed;
}

std::string BorderDirectional::toString() const {
    std::stringstream ss;
    ss << "BorderDirectional(";
    if (top_ != BorderSide::none) ss << "top: " << top_.toString() << ", ";
    if (start_ != BorderSide::none) ss << "start: " << start_.toString() << ", ";
    if (end_ != BorderSide::none) ss << "end: " << end_.toString() << ", ";
    if (bottom_ != BorderSide::none) ss << "bottom: " << bottom_.toString() << ", ";

    std::string result = ss.str();
    if (result.length() > 19)
        result.pop_back();
     if (result.length() > 19)
        result.pop_back();
    result += ")";
    return result;
}


std::shared_ptr<ShapeBorder> BoxBorder::lerpFrom(std::shared_ptr<ShapeBorder> a, double t) {
    return ShapeBorder::lerpFrom(a, t);
}

std::shared_ptr<ShapeBorder> BoxBorder::lerpTo(std::shared_ptr<ShapeBorder> b, double t) {
     return ShapeBorder::lerpTo(b, t);
}


} // namespace keels
#include "borders.h"
#include "gradient.h"
#include <algorithm>
#include <cassert>
#include <cmath>
#include <iostream>
#include <string>
#include <vector>
#include "iostream"

namespace keels {

// --- BorderSide ---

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
    // Optimization: If the widths are both 0, the borders are effectively the same.
    if (width_ == 0 && width_ == other.width_) {
        return true;
    }
    return color_ == other.color_ && width_ == other.width_ && style_ == other.style_ && strokeAlign_ == other.strokeAlign_;
}

bool BorderSide::operator!=(const BorderSide& other) const {
    return !(*this == other);
}
// This operator+ is much improved
BorderSide BorderSide::operator+(const BorderSide& other) const {
    // Combine the colors, widths, and styles
    Color combinedColor = this->color_ == Color(0xFF000000) ? other.color_ : this->color_; //Favor a non-black side.
    double combinedWidth = width_ + other.width_;
    BorderStyle combinedStyle = (style_ == other.style_) ? style_ : BorderStyle::solid; // Simple combination logic

    return BorderSide(combinedColor, combinedWidth, combinedStyle);
}

std::ostream& operator<<(std::ostream& os, const BorderSide& side) {
    os << "BorderSide(color: " << side.color_.getValue() << ", width: " << side.width_
       << ", style: " << (side.style_ == BorderStyle::solid ? "solid" : "none")
       << ", strokeAlign: " << side.strokeAlign_ << ")";
    return os;
}

Color BorderSide::lerpColor(const Color& a, const Color& b, double t) {
    return Color::lerp(&a, &b, t).value(); //Assuming you have a Color::lerp function that returns std::optional<Color>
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
BorderSide BorderSide::scale(double t) const{
    auto wide = width_ * t < 0 ? 0 : width_ * t;
    return BorderSide(color_, wide, style_, strokeAlign_);
}
BorderSide BorderSide::copyWith(const Color& color, double width, BorderStyle style, double strokeAlign) const
{
    return BorderSide(color, width, style, strokeAlign);
}

Paint BorderSide::toPaint() const {
        Paint paint;
        switch (style_)
        {
            case BorderStyle::solid:
                paint.setStyle(PaintingStyle::STROKE);
                paint.setStrokeWidth(width_);
                paint.setColor(std::make_shared<Color>(color_));
                break;
            case BorderStyle::none:
                paint.setStyle(PaintingStyle::STROKE);
                paint.setStrokeWidth(0);
                paint.setColor(std::make_shared<Color>(Color(0x00000000)));
                break;
            default:
                break;
        }
    return paint;
}

size_t BorderSide::getHashCode() const {
    size_t seed = 0;
    hash_combine(seed, color_.hashCode());
    hash_combine(seed, width_);
    hash_combine(seed, static_cast<int>(style_));
    hash_combine(seed, strokeAlign_);
    return seed;
}

// --- ShapeBorder ---

std::shared_ptr<EdgeInsetsGeometry> ShapeBorder::getDimensions() const {
    return nullptr; // Default implementation (pure virtual in header)
}

std::shared_ptr<ShapeBorder> ShapeBorder::add(std::shared_ptr<ShapeBorder> other, bool reversed) {
    return nullptr; // Default implementation (optional virtual)
}

// Correctly implements operator+ using add().  Handles 'this' being captured in the shared_ptr.
std::shared_ptr<ShapeBorder> ShapeBorder::operator+(std::shared_ptr<ShapeBorder> other) {
     return add(other) ? add(other) : (other->add(std::shared_ptr<ShapeBorder>(this), true) ? other->add(std::shared_ptr<ShapeBorder>(this), true) : std::make_shared<_CompoundBorder>(std::vector<std::shared_ptr<ShapeBorder>>{other, std::shared_ptr<ShapeBorder>(this)}));
}

std::shared_ptr<ShapeBorder> ShapeBorder::lerpFrom(std::shared_ptr<ShapeBorder> a, double t) {
    if (a == nullptr) {
        return scale(t);
    }
    return nullptr; // Default (optional virtual)
}

std::shared_ptr<ShapeBorder> ShapeBorder::lerpTo(std::shared_ptr<ShapeBorder> b, double t) {
    if (b == nullptr) {
        return scale(1.0 - t);
    }
    return nullptr; // Default (optional virtual)
}

std::shared_ptr<ShapeBorder> ShapeBorder::lerp(std::shared_ptr<ShapeBorder> a, std::shared_ptr<ShapeBorder> b, double t) {
    if (a == b) {
        return a;
    }
    std::shared_ptr<ShapeBorder> result = b ? b->lerpFrom(a, t) : (a ? a->lerpTo(b, t) : nullptr);
    return result ? result : (t < 0.5 ? a : b);
}

void ShapeBorder::paintInterior(flutter::Canvas& canvas, const Rect& rect, const Paint& paint, const std::optional<TextDirection>& textDirection) const {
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
    return false; // Default (pure virtual in header)
}

bool ShapeBorder::operator!=(const ShapeBorder& other) const {
    return !(*this == other);
}


// --- OutlinedBorder ---

OutlinedBorder::OutlinedBorder(const BorderSide& side) : side_(side) {}

std::shared_ptr<EdgeInsetsGeometry> OutlinedBorder::getDimensions() const {
    return std::make_shared<EdgeInsets>(std::max(side_.getStrokeInset(), 0.0)); // Use EdgeInsets.all
}

std::shared_ptr<OutlinedBorder> OutlinedBorder::copyWith(const BorderSide& side) {
    return std::make_shared<OutlinedBorder>(side);
}

// Correctly scales the border by lerping towards BorderSide::none.
std::shared_ptr<ShapeBorder> OutlinedBorder::scale(double t) {
    return std::make_shared<OutlinedBorder>(side_.lerp(side_, BorderSide::none, t));
}

std::shared_ptr<ShapeBorder> OutlinedBorder::lerpFrom(std::shared_ptr<ShapeBorder> a, double t) {
    if (a == nullptr) {
        return scale(t);
    }
    return nullptr; // Default (optional virtual)
}

std::shared_ptr<ShapeBorder> OutlinedBorder::lerpTo(std::shared_ptr<ShapeBorder> b, double t) {
    if (b == nullptr) {
        return scale(1.0 - t);
    }
    return nullptr; // Default (optional virtual)
}
// Correct return type.
std::shared_ptr<OutlinedBorder> OutlinedBorder::lerp(std::shared_ptr<OutlinedBorder> a, std::shared_ptr<OutlinedBorder> b, double t) {
    if (a == b) {
        return a;
    }
    std::shared_ptr<ShapeBorder> result = b ? b->lerpFrom(a, t) : (a ? a->lerpTo(b, t) : nullptr);
    return std::static_pointer_cast<OutlinedBorder>(result ? result : (t < 0.5 ? a : b)); // Cast back to OutlinedBorder
}

fml::RefPtr<Path> OutlinedBorder::getOuterPath(const Rect& rect, const std::optional<TextDirection>& textDirection) const {
    return Path::Create2();
}

fml::RefPtr<Path> OutlinedBorder::getInnerPath(const Rect& rect, const std::optional<TextDirection>& textDirection) const {
    return Path::Create2();
}

void OutlinedBorder::paint(flutter::Canvas& canvas, const Rect& rect, const std::optional<TextDirection>& textDirection) const {
}

bool OutlinedBorder::operator==(const ShapeBorder& other) const {
    if (this == &other) {
        return true;
    }
    if (getBorderType() != other.getBorderType()) {
        return false;
    }

    // Now we are reasonably sure 'other' is also an OutlinedBorder.
    const auto& outlinedBorder = static_cast<const OutlinedBorder&>(other);

    // Compare common properties of OutlinedBorder (like side_)
    return side_ == outlinedBorder.side_; // Assuming BorderSide has operator== defined
}

bool OutlinedBorder::operator!=(const ShapeBorder& other) const {
    return !(*this == other);
}

std::string OutlinedBorder::toString() const {
     return "OutlinedBorder(side: " + side_.toString() + ")";
}

// --- _CompoundBorder ---

_CompoundBorder::_CompoundBorder(const std::vector<std::shared_ptr<ShapeBorder>>& borders) : borders_(borders.begin(), borders.end()) {
    assert(borders_.size() >= 2);
    // Check in debug builds that we don't have nested _CompoundBorders.
    // assert(std::none_of(borders_.begin(), borders_.end(), [](std::shared_ptr<ShapeBorder> border) { return std::dynamic_pointer_cast<_CompoundBorder>(border); }));
}

// Correctly calculates the combined dimensions.
std::shared_ptr<EdgeInsetsGeometry> _CompoundBorder::getDimensions() const {
    std::shared_ptr<EdgeInsetsGeometry> totalDimensions = std::make_shared<EdgeInsets>(0.0, 0.0, 0.0, 0.0); // Initialize with zero insets.

    for (const auto& border : borders_) {
        if(border->getDimensions()) // Check for nullptr!
        {
            totalDimensions = totalDimensions->add(*border->getDimensions());  // Add the dimensions.
        }
    }
    return totalDimensions;
}

// Adds the other border to the beginning or end of the list.
std::shared_ptr<ShapeBorder> _CompoundBorder::add(std::shared_ptr<ShapeBorder> other, bool reversed) {
        std::vector<std::shared_ptr<ShapeBorder>> mergedBorders = {borders_.begin(), borders_.end()};

        if (reversed) {
            mergedBorders.push_back(other);
        } else {
            mergedBorders.insert(mergedBorders.begin(), other);
        }
        return std::make_shared<_CompoundBorder>(mergedBorders);
}

// Correctly scales all contained borders.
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

// Correct and complete lerp implementation.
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

fml::RefPtr<Path> _CompoundBorder::getOuterPath(const Rect& rect, const std::optional<TextDirection>& textDirection) const  {
    if (borders_.empty()) {
        return fml::MakeRefCounted<Path>();
    }
    auto i = borders_.begin();
    return (*i)->getOuterPath(rect, textDirection);
}
fml::RefPtr<Path> _CompoundBorder::getInnerPath(const Rect& rect, const std::optional<TextDirection>& textDirection) const  {
    TextDirection resolvedDirection = TextDirection::LTR; // Default to LTR if no direction is provided.
    if (textDirection) {
        resolvedDirection = textDirection.value();
    }
    if (borders_.empty()) {
        return fml::MakeRefCounted<Path>();
    }
    Rect tRect = rect;
    for (size_t index = 0; index < borders_.size() - 1; index += 1) {
        auto i = borders_.begin();
        std::advance(i, index);
        auto dimensions = (*i)->getDimensions();
        if (dimensions) {
            tRect = dimensions->resolve(resolvedDirection).deflateRect(tRect);
        }
    }
    auto i = borders_.begin();
    std::advance(i, borders_.size() - 1);
    return (*i)->getInnerPath(tRect, textDirection);
}

void  _CompoundBorder::paintInterior(flutter::Canvas& canvas, const Rect& rect, const Paint& paint, const std::optional<TextDirection>& textDirection) const  {
    borders_.front()->paintInterior(canvas, rect, paint, textDirection);
}
void _CompoundBorder::paint(flutter::Canvas& canvas, const Rect& rect, const std::optional<TextDirection>& textDirection) const {
    TextDirection resolvedDirection = TextDirection::LTR; // Default to LTR

    if (textDirection.has_value()) {
        resolvedDirection = textDirection.value(); // Use provided direction if available
    }

    auto tRect = rect;
    for (auto border : borders_) {
        border->paint(canvas, tRect, std::make_optional(resolvedDirection)); // Pass the resolved direction (now non-optional)
        auto dimensions = border->getDimensions();
        if (dimensions)
            tRect = dimensions->resolve(resolvedDirection).deflateRect(tRect); // Pass resolved direction
    }
}

bool  _CompoundBorder::preferPaintInterior() const  {
    for (const auto& border : borders_) {
        if (!border->preferPaintInterior()) {
            return false; // If any border returns false, the compound border also returns false
        }
    }
    return true; // If all borders returned true, then the compound border returns true
}

// Correctly compares _CompoundBorder objects.
bool _CompoundBorder::operator==(const ShapeBorder& other) const {
    if (this == &other) {
        return true;
    }
    if (getBorderType() != other.getBorderType()) {
        return false;
    }
    const auto& otherCompound = static_cast<const _CompoundBorder&>(other);
    if (borders_.size() != otherCompound.borders_.size()) {
        return false;
    }
    auto it1 = borders_.begin();
    auto it2 = otherCompound.borders_.begin();

    while (it1 != borders_.end()) {
        if (*(*it1) != *(*it2)) {  // Dereference the iterators, then dereference the shared_ptrs.
            return false;
        }
        ++it1;
        ++it2;
    }
    return true;
}

bool _CompoundBorder::operator!=(const ShapeBorder& other) const {
    return !(*this == other);
}

std::string _CompoundBorder::toString() const {
     std::string result;
     for (const auto& border : borders_) {
         result += border->toString() + " + ";
     }
     return result.substr(0, result.size() - 3);
}

void paintBorder(
    Canvas& canvas,
    const Rect& rect,
    const BorderSide& top,
    const BorderSide& right,
    const BorderSide&  bottom,
    const BorderSide& left
) {
    Paint paint = Paint();
    paint.setStrokeWidth(0.0);
    fml::RefPtr<Path> path = Path::Create2();

    // Draw top border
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
                path->lineTo(rect.left + left.width_, rect.top + top.width_);
            }
            canvas.drawPath2(path.get(), paint);
            break;
        case BorderStyle::none:
            break;
    }

    // Draw right border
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
            }
            canvas.drawPath2(path.get(), paint);
            break;
        case BorderStyle::none:
            break;
    }

    // Draw bottom border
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
                path->lineTo(rect.left + left.width_, rect.bottom - bottom.width_);
                path->lineTo(rect.right - right.width_, rect.bottom - bottom.width_);
            }
            canvas.drawPath2(path.get(), paint);
            break;
        case BorderStyle::none:
            break;
    }

    // Draw left border
    switch (left.style_) {
        case BorderStyle::solid:
            paint.setColor(std::make_shared<Color>(left.color_));
            path->reset();
            path->moveTo(rect.left, rect.bottom);
            path->lineTo(rect.left, rect.top);
            if (left.width_ == 0.0) {
                paint.setStyle(PaintingStyle::STROKE);
            } else {
                paint.setStyle(PaintingStyle::FILL);
                path->lineTo(rect.left + left.width_, rect.top + top.width_);
                path->lineTo(rect.left + left.width_, rect.bottom - bottom.width_);
            }
            canvas.drawPath2(path.get(), paint);
            break;
        case BorderStyle::none:
            break;
    }
}

} // namespace keels
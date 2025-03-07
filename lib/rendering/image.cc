#include "image.h"

namespace keels {
RenderImage::RenderImage(
    std::shared_ptr<Image> image,
    std::string debugImageLabel,
    double width,
    double height,
    double scale,
    std::optional<Color> color,
    std::shared_ptr<Animation<double>> opacity,
    std::optional<BlendMode> colorBlendMode,
    std::optional<BoxFit> fit,
    std::shared_ptr<AlignmentGeometry> alignment,
    ImageRepeat repeat,
    std::optional<Rect> centerSlice,
    bool matchTextDirection,
    TextDirection textDirection,
    bool invertColors,
    bool isAntiAlias,
    FilterQuality filterQuality
) : _image(std::move(image)),
    _debugImageLabel(std::move(debugImageLabel)),
    _width(width),
    _height(height),
    _scale(scale),
    _color(color),
    _opacity(std::move(opacity)),
    _colorBlendMode(colorBlendMode),
    _fit(fit),
    _alignment(alignment),
    _repeat(repeat),
    _centerSlice(centerSlice),
    _matchTextDirection(matchTextDirection),
    _textDirection(textDirection),
    _invertColors(invertColors),
    _isAntiAlias(isAntiAlias),
    _filterQuality(filterQuality) {
        _updateColorFilter();
}

void RenderImage::_resolve() {
    if (_resolvedAlignment.has_value()) {
        return;
    }
    // [FIXME] : AlignmentGeometry.resolve目前的参数并不是std::optional
    _resolvedAlignment = _alignment->resolve(getTextDirection());
    _flipHorizontally = getMatchTextDirection() && getTextDirection() == TextDirection::RTL;
}

void RenderImage::_markNeedResolution() {
    _resolvedAlignment.reset();
    _flipHorizontally.reset();
    markNeedsPaint();
}

// Implementations of getters and setters
const std::shared_ptr<Image>& RenderImage::getImage() const {
    return _image;
}

void RenderImage::setImage(std::shared_ptr<Image>& value) {
    if (value == _image) {
        return;
    }
    if (value && _image && value->isCloneOf(_image)) {
        value->dispose();
        return;
    }
    bool sizeChanged = (_image && value) ? (_image->getWidth() != value->getWidth() || _image->getHeight() != value->getHeight()) : false;
    if (_image) {
        _image->dispose();
    }
    _image = std::move(value);
    markNeedsPaint();
    if (sizeChanged && (_width == -1 || _height == -1)) {
        markNeedsLayout();
    }
}

double RenderImage::getWidth() const {
    return _width;
}

void RenderImage::setWidth(double value) {
    if (value == _width) {
        return;
    }
    _width = value;
    markNeedsLayout();
}

double RenderImage::getHeight() const {
    return _height;
}

void RenderImage::setHeight(double value) {
    if (value == _height) {
        return;
    }
    _height = value;
    markNeedsLayout();
}

double RenderImage::getScale() const {
    return _scale;
}

void RenderImage::setScale(double value) {
    if (value == _scale) {
        return;
    }
    _scale = value;
    markNeedsLayout();
}

std::optional<Color> RenderImage::getColor() const {
    return _color;
}

void RenderImage::setColor(std::optional<Color> value) {
    if (value == _color) {
        return;
    }
    _color = value;
    _updateColorFilter();
    markNeedsPaint();
}

const std::shared_ptr<Animation<double>>& RenderImage::getOpacity() const {
    return _opacity;
}

void RenderImage::setOpacity(std::shared_ptr<Animation<double>>& value) {
    if (value == _opacity) {
        return;
    }
    if (attached() && _opacity) {
        auto listener = std::make_shared<VoidCallback>([this](){
            markNeedsPaint();
        });
        _opacity->removeListener(listener);
    }
    _opacity = std::move(value);
    if (attached() && value) {
        auto listener = std::make_shared<VoidCallback>([this](){
            markNeedsPaint();
        });
        value->addListener(listener);
    }
}

FilterQuality RenderImage::getFilterQuality() const {
    return _filterQuality;
}

void RenderImage::setFilterQuality(FilterQuality value) {
    if (value == _filterQuality) {
        return;
    }
    _filterQuality = value;
    markNeedsPaint();
}

std::optional<BlendMode> RenderImage::getColorBlendMode() const {
    return _colorBlendMode;
}

void RenderImage::setColorBlendMode(std::optional<BlendMode> value) {
    if (value == _colorBlendMode) {
        return;
    }
    _colorBlendMode = value;
    _updateColorFilter();
    markNeedsPaint();
}

std::optional<BoxFit> RenderImage::getFit() const {
    return _fit;
}

void RenderImage::setFit(std::optional<BoxFit> value) {
    if (value == _fit) {
        return;
    }
    _fit = value;
    markNeedsPaint();
}

const std::shared_ptr<AlignmentGeometry>& RenderImage::getAlignment() const {
    return _alignment;
}

void RenderImage::setAlignment(std::shared_ptr<AlignmentGeometry>& value) {
    if (value == _alignment) {
        return;
    }
    _alignment = value;
    _markNeedResolution();
}

ImageRepeat RenderImage::getRepeat() const {
    return _repeat;
}

void RenderImage::setRepeat(ImageRepeat value) {
    if (value == _repeat) {
        return;
    }
    _repeat = value;
    markNeedsPaint();
}

std::optional<Rect> RenderImage::getCenterSlice() const {
    return _centerSlice;
}

void RenderImage::setCenterSlice(std::optional<Rect> value) {
    if (value == _centerSlice) {
        return;
    }
    _centerSlice = value;
    markNeedsPaint();
}

bool RenderImage::getInvertColors() const {
    return _invertColors;
}

void RenderImage::setInvertColors(bool value) {
    if (value == _invertColors) {
        return;
    }
    _invertColors = value;
    markNeedsPaint();
}

bool RenderImage::getMatchTextDirection() const {
    return _matchTextDirection;
}

void RenderImage::setMatchTextDirection(bool value) {
    if (value == _matchTextDirection) {
        return;
    }
    _matchTextDirection = value;
    _markNeedResolution();
}

TextDirection RenderImage::getTextDirection() const {
    return _textDirection;
}

void RenderImage::setTextDirection(TextDirection value) {
    if (value == _textDirection) {
        return;
    }
    _textDirection = value;
    _markNeedResolution();
}

bool RenderImage::getIsAntiAlias() const {
    return _isAntiAlias;
}

void RenderImage::setIsAntiAlias(bool value) {
    if (value == _isAntiAlias) {
        return;
    }
    _isAntiAlias = value;
    markNeedsPaint();
}

// Layout and Painting
Size RenderImage::_sizeForConstraints(BoxConstraints& constraints) const {
    constraints = BoxConstraints::tightFor(_width, _height).enforce(constraints);
    if (_image == nullptr) {
        return constraints.smallest();
    }
    return constraints.constrainSizeAndAttemptToPreserveAspectRatio(Size(
        _image->getWidth() / _scale,
        _image->getHeight() / _scale
    ));
}

double RenderImage::computeMinIntrinsicWidth(double height) {
    assert(height >= 0.0);
    if (_width == -1 && _height == -1) {
        return 0.0;
    }
    auto constraints = BoxConstraints::tightForFinite(std::numeric_limits<double>::infinity(), height);
    return _sizeForConstraints(constraints).width();
}

double RenderImage::computeMaxIntrinsicWidth(double height) {
    assert(height >= 0.0);
    auto constraints = BoxConstraints::tightForFinite(std::numeric_limits<double>::infinity(), height);
    return _sizeForConstraints(constraints).width();
}

double RenderImage::computeMinIntrinsicHeight(double width) {
    assert(width >= 0.0);
    if (_width == -1 && _height == -1) {
        return 0.0;
    }
    auto constraints = BoxConstraints::tightForFinite(width);
    return _sizeForConstraints(constraints).height();
}

double RenderImage::computeMaxIntrinsicHeight(double width) {
    assert(width >= 0.0);
    auto constraints = BoxConstraints::tightForFinite(width);
    return _sizeForConstraints(constraints).height();
}

bool RenderImage::hitTestSelf(const Offset& position) {
    return true;
}

Size RenderImage::computeDryLayout(const Constraints& constraints) {
    auto boxConstraint = static_cast<const BoxConstraints&>(constraints);
    return _sizeForConstraints(boxConstraint);
}

void RenderImage::performLayout() {
    auto curConstraint = constraints();
    auto boxConstraintConst = std::static_pointer_cast<const BoxConstraints>(curConstraint);
    auto boxConstraint = std::const_pointer_cast<BoxConstraints>(boxConstraintConst);
    setSize(_sizeForConstraints(*boxConstraint));
}

void RenderImage::attach(PipelineOwner* owner) {
    RenderBox::attach(owner);
    if (_opacity) {
        auto listener = std::make_shared<VoidCallback>([this](){
            markNeedsPaint();
        });
        _opacity->addListener(listener);
    }
}

void RenderImage::detach() {
    if (_opacity) {
        auto listener = std::make_shared<VoidCallback>([this](){
            markNeedsPaint();
        });
        _opacity->removeListener(listener);
    }
    RenderBox::detach();
}

void RenderImage::paint(PaintingContext& context, const Offset& offset) {
    if (_image == nullptr) {
        return;
    }
    _resolve();
    assert(_resolvedAlignment.has_value());
    assert(_flipHorizontally.has_value());
    paintImage(
        context.getCanvas(),
        offset & getSize(),
        *_image,
        debugImageLabel.has_value() ? debugImageLabel.value() : "",
        _scale,
        _opacity ? _opacity->getValue() : 1.0,
        _colorFilter,
        _fit,
        _resolvedAlignment.value(),
        _centerSlice,
        _repeat,
        _flipHorizontally.value(),
        _invertColors,
        _filterQuality,
        _isAntiAlias
    );
}

void RenderImage::dispose() {
    if (_image) {
        _image->dispose();
        _image = nullptr;
    }
    RenderBox::dispose();
}

void RenderImage::_updateColorFilter() {
    if (_color == std::nullopt) {
        _colorFilter = nullptr;
    } else {
        if (_colorBlendMode == std::nullopt) {
            _colorBlendMode = BlendMode::SRC_IN;
        }
        _colorFilter = std::make_shared<ColorFilter>(ColorFilter::mode(_color.value(), _colorBlendMode.value()));
    }
}

// [TODO] : depend on DiagnosticPropertiesBuilder
// void RenderImage::debugFillProperties(DiagnosticPropertiesBuilder& properties) {
// }

std::optional<double> RenderImage::computeDistanceToActualBaseline(TextBaseline baseline) {
    return std::nullopt;
}
} // namespace keels
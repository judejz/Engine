#include "gradient.h"
#include <cassert>
#include <set>
#include <sstream>
#include "lerp.h"


namespace keels {

    /// Calculate the color at position [t] of the gradient defined by [colors] and [stops].
    Color sample(
        const std::vector<Color>& colors,
        const std::vector<double>& stops,
        double t
    ) {
        assert(!colors.empty());
        assert(!stops.empty());
    
        if (t <= stops.front()) {
            return colors.front();
        }
        if (t >= stops.back()) {
            return colors.back();
        }
    
        int index = -1;
        for (int i = static_cast<int>(stops.size()) - 1; i >= 0; --i) {
            if (stops[i] <= t) {
                index = i;
                break;
            }
        }
        assert(index != -1 && "Invalid stops configuration");
        const double delta = stops[index + 1] - stops[index];
        assert(delta != 0 && "Duplicate stops detected");
        const double fraction = (t - stops[index]) / delta;
        std::optional<Color> result = Color::lerp(&colors[index], &colors[index + 1], fraction);
        if (result.has_value()) {
            return result.value();
        } else {
            return Color();
        }
    }


    ColorsAndStops interpolateColorsAndStops(
        const std::vector<Color>& aColors,
        const std::vector<double>& aStops,
        const std::vector<Color>& bColors,
        const std::vector<double>& bStops,
        double t
    ) {
        assert(aColors.size() >= 2);
        assert(bColors.size() >= 2);
        assert(aStops.size() == aColors.size());
        assert(bStops.size() == bColors.size());

        std::set<double> stopsSet;
        stopsSet.insert(aStops.begin(), aStops.end());
        stopsSet.insert(bStops.begin(), bStops.end());
        
        std::vector<double> interpolatedStops(stopsSet.begin(), stopsSet.end());
        std::vector<Color> interpolatedColors;
        interpolatedColors.reserve(interpolatedStops.size());
        
        for (double stop : interpolatedStops) {
            const Color aColor = sample(aColors, aStops, stop);
            const Color bColor = sample(bColors, bStops, stop);
            std::optional<Color> lerpResult = Color::lerp(&aColor, &bColor, t);
            if (lerpResult.has_value()) {
                interpolatedColors.emplace_back(lerpResult.value());
            } else {
                interpolatedColors.emplace_back(Color());
            }
        }

        return ColorsAndStops(
            std::move(interpolatedColors),
            std::move(interpolatedStops)
        );
    }


    GradientRotation::GradientRotation(double radians)
        : radians_(radians)
    {}

    std::optional<Matrix4> GradientRotation::transform(
        const Rect& bounds,
        TextDirection textDirection
    ) const {
        const double sinRadians = std::sin(radians_);
        const double oneMinusCosRadians = 1 - std::cos(radians_);
        const Offset center = bounds.center();
        const double originX = sinRadians * center.dy() + oneMinusCosRadians * center.dx();
        const double originY = -sinRadians * center.dx() + oneMinusCosRadians * center.dy();
        Matrix4 matrix;
        matrix.identity();
        matrix.translate(originX, originY);
        matrix.rotateZ(radians_);
        return matrix;
    }

    bool GradientRotation::operator==(const GradientRotation& other) const {
        if (this == &other) {
            return true;
        }
        return radians_ == other.radians_;
    }

    size_t GradientRotation::hashCode() const {
        return std::hash<double>{}(radians_);
    }

    std::string GradientRotation::toString() const {
        std::ostringstream oss;
        // TODO 待适配 
        // foundation/object.dart 中objectRuntimeType
        // foundation/debug.dart 中 debugFormatDouble
        // oss << objectRuntimeType(*this, "GradientRotation")
        //     << "(radians: " << debugFormatDouble(m_radians) << ")";
        return oss.str();
    }

    Gradient::Gradient(
        const std::vector<Color>& colors,
        const std::optional<std::vector<double>> stops,
        const std::shared_ptr<GradientTransform> transform
    ) : colors(colors), stops(stops), transform(transform) {}

    std::unique_ptr<Gradient> Gradient::lerpFrom(Gradient* a, double t) {
        if (a == nullptr) {
            return scale(t);
        }
        return nullptr;
    }

    std::unique_ptr<Gradient> Gradient::lerpTo(Gradient* b, double t) {
        if (b == nullptr) {
            return scale(1.0 - t);
        }
        return nullptr;
    }

    std::unique_ptr<Gradient> Gradient::lerp(Gradient* a, Gradient* b, double t) {
        if (a == b) {
            return std::unique_ptr<Gradient>(a);
        }
        std::unique_ptr<Gradient> result;
        if (b != nullptr) {
            result = b->lerpFrom(a, t);
        }
        if (!result && a != nullptr) {
            result = a->lerpTo(b, t);
        }
        if (result) {
            return result;
        }
        assert(a != nullptr && b != nullptr);
        return t < 0.5 ? a->scale(1.0 - (t * 2.0)) : b->scale((t - 0.5) * 2.0);
    }

    std::vector<double> Gradient::impliedStops() const {
        if (stops.has_value()) {
            return *stops;
        }
        assert(colors.size() >= 2);
        std::vector<double> result(colors.size());
        double separation = 1.0 / (colors.size() - 1);
        for (size_t i = 0; i < colors.size(); ++i) {
            result[i] = i * separation;
        }
        return result;
    }

    std::optional<std::array<std::array<double, 4>, 4>> Gradient::ResolveTransform(const Rect& bounds, TextDirection textDirection) const {
        if (transform) {
            std::optional<Matrix4> result = transform->transform(bounds, textDirection);
            if (result) {
                return result->getStorage();
            }
        }
        if (transform) {
            std::optional<Matrix4> result = transform->transform(bounds, textDirection);
            if (result) {
                return std::optional<std::array<std::array<double, 4>, 4>>(result->getStorage());
            }
        }
        return std::nullopt;
    }

    std::shared_ptr<Gradient> Gradient::linear(
        Offset from,
        Offset to,
        const std::vector<Color>& colors,
        const std::vector<double>& colorStops,
        TileMode tileMode,
        const std::array<double, 16>& matrix4) {
      // TODO FIXME 临时定义，待完善
      //   Gradient gradient(colors, colorStops);
      return std::make_shared<LinearGradient>();
    }

    LinearGradient::LinearGradient(
        std::shared_ptr<AlignmentGeometry> begin,
        std::shared_ptr<AlignmentGeometry> end,
        std::vector<Color> colors,
        std::optional<std::vector<double>> stops,
        TileMode tileMode,
        std::shared_ptr<GradientTransform> transform
    ) : Gradient(std::move(colors), std::move(stops), std::move(transform)),
    begin(begin), end(end), tileMode(tileMode) {}


    std::unique_ptr<flutter::Shader> LinearGradient::createShader(const Rect& rect,
        TextDirection textDirection) {
            if (textDirection!=TextDirection::UNSET) { 
            const auto startPoint = begin->resolve(textDirection).withinRect(rect);
            const auto endPoint = end->resolve(textDirection).withinRect(rect);
                // TOOD 待适配 lib/ui/painting/gradient类的linear方法的实现，dart源码如下
            // return ui.Gradient.linear(
            //     begin.resolve(textDirection).withinRect(rect),
            //     end.resolve(textDirection).withinRect(rect),
            //     colors, _impliedStops(), tileMode, _resolveTransform(rect, textDirection),
            // );
        }
        return nullptr;

    }

    std::unique_ptr<Gradient> LinearGradient::scale(double factor) {
        std::vector<Color> scaledColors;
        scaledColors.reserve(colors.size());
        std::transform(colors.begin(), colors.end(), std::back_inserter(scaledColors),
        [factor](const std::optional<Color>& colorOpt) -> Color {
            if (colorOpt.has_value()) {
                return *Color::lerp(nullptr, &colorOpt.value(), factor);
            } else {
                return Color();
            }
        });
        
        return std::make_unique<LinearGradient>(
            begin,
            end,
            std::move(scaledColors),
            stops,
            tileMode,
            transform
        );
    }

    GradientType LinearGradient::getType() const {
        return GradientType::LinearGradientType;
    }

    std::unique_ptr<Gradient> LinearGradient::lerpFrom(Gradient* a, double t) {
        if (!a || (a->getType() == GradientType::LinearGradientType)) {
            return lerp(a, this, t);
        }
        return Gradient::lerpFrom(a, t);
    }
    
    std::unique_ptr<Gradient> LinearGradient::lerpTo(Gradient* b, double t) {
        if (!b || (b->getType() == GradientType::LinearGradientType)) {
            return lerp(this, b, t);
        }
        return Gradient::lerpTo(b, t);
    }
    
    std::unique_ptr<LinearGradient> LinearGradient::lerp(
        Gradient* a,
        Gradient* b,
        double t
    ) {
        if (!a && !b) return nullptr;
        const auto otherLinearA  = static_cast<LinearGradient*>(a);
        const auto otherLinearB  = static_cast<LinearGradient*>(b);
        if (!otherLinearA && !otherLinearB) return nullptr;

        if (!otherLinearA) {
            auto scaledShader = otherLinearB->scale(t);
            return std::unique_ptr<LinearGradient>(static_cast<LinearGradient*>(scaledShader.release()));
        }
        if (!otherLinearB) {
            auto scaledShader = otherLinearA->scale(t);
            return std::unique_ptr<LinearGradient>(static_cast<LinearGradient*>(scaledShader.release()));
        }
    
        const auto interpolated = interpolateColorsAndStops(
            otherLinearA->colors, otherLinearA->impliedStops(),
            otherLinearB->colors, otherLinearB->impliedStops(),
            t
        );
    
        return std::make_unique<LinearGradient>(
            AlignmentGeometry::lerp(otherLinearA->begin, otherLinearB->begin, t),
            AlignmentGeometry::lerp(otherLinearA->end, otherLinearB->end, t),
            interpolated.colors,
            interpolated.stops,
            t < 0.5 ? otherLinearA->tileMode : otherLinearB->tileMode
        );
    }
    
    bool LinearGradient::operator==(const Gradient& other) const {
        if (this == &other) {
            return true;
        }
        if (other.getType() != GradientType::LinearGradientType) {
            return false;
        }
        const LinearGradient* otherLine = static_cast<const LinearGradient*>(&other);
        if (!otherLine) {
            return false;
        }
        return 
            begin == otherLine->begin &&
            end == otherLine->end &&
            tileMode == otherLine->tileMode &&
            (transform == otherLine->transform) && 
            (colors.size() == otherLine->colors.size()) &&
            std::equal(colors.begin(), colors.end(), otherLine->colors.begin(),
                [](const Color& a, const Color& b) { return a == b; }) &&
            (stops == otherLine->stops);
    }

    size_t LinearGradient::hashCode() const {
        size_t seed = 0;
        hash_combine(seed, begin);
        hash_combine(seed, end);
        hash_combine(seed, tileMode);
        hash_combine(seed, transform);
        for (const auto& color : colors) {
            hash_combine(seed, color);
        }
        if (stops) {
            for (auto stop : *stops) {
                hash_combine(seed, stop);
            }
        }
        return seed;
    }
    
    std::string LinearGradient::toString() const {
        std::ostringstream ss;
        ss << "LinearGradient(";
        ss << "begin: " << begin->toString();
        ss << ", end: " << end->toString();
        ss << ", colors: [";
        for (const auto& color : colors) {
            ss << color.toString() << ", ";
        }
        ss << "]";
        if (stops) {
            ss << ", stops: [";
            for (auto stop : *stops) {
                ss << stop << ", ";
            }
            ss << "]";
        }
        ss << ", tileMode: " << static_cast<int>(tileMode);
        if (transform) {
            ss << ", transform: " << transform->toString();
        }
        ss << ")";
        return ss.str();
    }

    RadialGradient::RadialGradient(
        std::shared_ptr<AlignmentGeometry> center,
        double radius,
        std::vector<Color> colors,
        std::optional<std::vector<double>> stops,
        TileMode tileMode,
        std::shared_ptr<AlignmentGeometry> focal,
        double focalRadius,
        std::shared_ptr<GradientTransform> transform
    ) : Gradient(std::move(colors), std::move(stops), std::move(transform)),
        center(std::move(center)),
        radius(radius),
        tileMode(tileMode),
        focal(std::move(focal)),
        focalRadius(focalRadius) {}

    std::unique_ptr<flutter::Shader> RadialGradient::createShader(const Rect& rect,
        TextDirection textDirection) {
        if (textDirection!=TextDirection::UNSET) { 
            const auto centerPoint = center->resolve(textDirection).withinRect(rect);
            // TOOD 待适配 lib/ui/painting/gradient类的radial方法的实现，dart源码如下
            // return ui.Gradient.radial(
            //     center.resolve(textDirection).withinRect(rect),
            //     radius * rect.shortestSide,
            //     colors, _impliedStops(), tileMode,
            //     _resolveTransform(rect, textDirection),
            //     focal?.resolve(textDirection).withinRect(rect),
            //     focalRadius * rect.shortestSide,
            // );
        }
        return nullptr;
    }

    std::unique_ptr<Gradient> RadialGradient::scale(double factor) {
        std::vector<Color> scaledColors;
        scaledColors.reserve(colors.size());
        std::transform(colors.begin(), colors.end(), std::back_inserter(scaledColors),
        [factor](const std::optional<Color>& colorOpt) -> Color {
            if (colorOpt.has_value()) {
                return *Color::lerp(nullptr, &colorOpt.value(), factor);
            } else {
                return Color();
            }
        });
        
        return std::make_unique<RadialGradient>(
            center,
            radius,
            std::move(scaledColors),
            stops,
            tileMode,
            focal,
            focalRadius,
            transform
        );
    }

    GradientType RadialGradient::getType() const {
        return GradientType::RadialGradientType;
    }

    std::unique_ptr<Gradient> RadialGradient::lerpFrom(Gradient* a, double t) {
        if (!a || (a->getType() == GradientType::RadialGradientType)) {
            return lerp(a, this, t);
        }
        return Gradient::lerpFrom(a, t);
    }
    
    std::unique_ptr<Gradient> RadialGradient::lerpTo(Gradient* b, double t) {
        if (!b || (b->getType() == GradientType::RadialGradientType)) {
            return lerp(this, b, t);
        }
        return Gradient::lerpTo(b, t);
    }
    
    std::unique_ptr<RadialGradient> RadialGradient::lerp(
        Gradient* a,
        Gradient* b,
        double t
    ) {
        if (!a && !b) return nullptr;
        const auto otherLinearA  = static_cast<RadialGradient*>(a);
        const auto otherLinearB  = static_cast<RadialGradient*>(b);
        if (!otherLinearA && !otherLinearB) return nullptr;

        if (!otherLinearA) {
            auto scaledShader = otherLinearB->scale(t);
            return std::unique_ptr<RadialGradient>(static_cast<RadialGradient*>(scaledShader.release()));
        }
        if (!otherLinearB) {
            auto scaledShader = otherLinearA->scale(t);
            return std::unique_ptr<RadialGradient>(static_cast<RadialGradient*>(scaledShader.release()));
        }
    
        const auto interpolated = interpolateColorsAndStops(
            otherLinearA->colors, otherLinearA->impliedStops(),
            otherLinearB->colors, otherLinearB->impliedStops(),
            t
        );
    
        return std::make_unique<RadialGradient>(
            AlignmentGeometry::lerp(otherLinearA->center, otherLinearB->center, t),
            std::max(0.0, lerpDouble(otherLinearA->radius, otherLinearB->radius, t)),
            interpolated.colors,
            interpolated.stops,
            t < 0.5 ? otherLinearA->tileMode : otherLinearB->tileMode,
            AlignmentGeometry::lerp(otherLinearA->focal, otherLinearB->focal, t),
            std::max(0.0, lerpDouble(otherLinearA->focalRadius, otherLinearB->focalRadius, t))
        );
    }

    bool RadialGradient::operator==(const Gradient& other) const {
        if (this == &other) {
            return true;
        }
        if (other.getType() != GradientType::RadialGradientType) {
            return false;
        }
        const RadialGradient* otherLine = static_cast<const RadialGradient*>(&other);
        if (!otherLine) {
            return false;
        }
        return 
            center ==otherLine->center &&
            radius ==otherLine->radius &&
            tileMode ==otherLine->tileMode &&
            (transform ==otherLine->transform) && 
            (colors.size() ==otherLine->colors.size()) &&
            std::equal(colors.begin(), colors.end(),otherLine->colors.begin(),
                [](const Color& a, const Color& b) { return a == b; }) &&
            (stops ==otherLine->stops) &&
            focal ==otherLine->focal &&
            focalRadius ==otherLine->focalRadius;
    }

    size_t RadialGradient::hashCode() const {
        size_t seed = 0;
        hash_combine(seed, center);
        hash_combine(seed, radius);
        hash_combine(seed, tileMode);
        hash_combine(seed, transform);
        for (const auto& color : colors) {
            hash_combine(seed, color);
        }
        if (stops) {
            for (auto stop : *stops) {
                hash_combine(seed, stop);
            }
        }
        hash_combine(seed, focal);
        hash_combine(seed, focalRadius);
        return seed;
    }

    std::string RadialGradient::toString() const {
        std::vector<std::string> description;
        std::ostringstream oss;
    
        oss << "center: " << center->toString();
        description.push_back(oss.str());
        oss.str("");
        oss.clear();
    
        // TODO 待替换为 foundation\debug.dart中的 debugFormatDouble
        oss << "radius: " << "debugFormatDouble(radius)";
        description.push_back(oss.str());
        oss.str("");
        oss.clear();
    
        oss << "colors: [";
        for (const auto& color : colors) {
            oss << color.toString() << ", ";
        }
        oss << "]";
        description.push_back(oss.str());
        oss.str("");
        oss.clear();
    
        if (stops) {
            oss << "stops: [";
            for (auto stop : *stops) {
                oss << stop << ", ";
            }
            oss << "]";
            description.push_back(oss.str());
            oss.str("");
            oss.clear();
        }
        
        oss << "tileMode: " << static_cast<int>(tileMode);
        description.push_back(oss.str());
        oss.str("");
        oss.clear();
    
        if (focal) {
            oss << "focal: " << focal->toString();
            description.push_back(oss.str());
            oss.str("");
            oss.clear();
        }
    
        // TODO 待替换为 foundation\debug.dart中的 debugFormatDouble
        oss << "focalRadius: " << "debugFormatDouble(radius)";
        description.push_back(oss.str());
        oss.str("");
        oss.clear();
    
        if (transform) {
            oss << "transform: " << transform->toString() ;
            description.push_back(oss.str());
            oss.str("");
            oss.clear();
        }
    
        std::string result = "RadialGradient(";
        for (size_t i = 0; i < description.size(); ++i) {
            if (i > 0) result += ", ";
            result += description[i];
        }
        result += ")";
        return result;
    }
    
    SweepGradient::SweepGradient(
        std::shared_ptr<AlignmentGeometry> center,
        double startAngle,
        double endAngle,
        std::vector<Color> colors,
        std::optional<std::vector<double>> stops,
        TileMode tileMode,
        std::shared_ptr<GradientTransform> transform
    ) : Gradient(std::move(colors), std::move(stops), std::move(transform)),
        center(std::move(center)),
        startAngle(startAngle),
        endAngle(endAngle),
        tileMode(tileMode){}

    std::unique_ptr<flutter::Shader> SweepGradient::createShader(const Rect& rect,
        TextDirection textDirection) {
            if (textDirection!=TextDirection::UNSET) { 
            const auto centerPoint = center->resolve(textDirection).withinRect(rect);
            // TOOD 待适配 lib/ui/painting/gradient类的sweep方法的实现，dart源码如下
            // return ui.Gradient.sweep(
            //     center.resolve(textDirection).withinRect(rect),
            //     colors, _impliedStops(), tileMode,
            //     startAngle,
            //     endAngle,
            //     _resolveTransform(rect, textDirection),
            // );
        }
        return nullptr;
    }

    std::unique_ptr<Gradient> SweepGradient::scale(double factor) {
        std::vector<Color> scaledColors;
        scaledColors.reserve(colors.size());
        std::transform(colors.begin(), colors.end(), std::back_inserter(scaledColors),
        [factor](const std::optional<Color>& colorOpt) -> Color {
            if (colorOpt.has_value()) {
                return *Color::lerp(nullptr, &colorOpt.value(), factor);
            } else {
                return Color();
            }
        });
        
        return std::make_unique<SweepGradient>(
            center,
            startAngle,
            endAngle,
            std::move(scaledColors),
            stops,
            tileMode
        );
    }

    GradientType SweepGradient::getType() const {
        return GradientType::SweepGradientType;
    }

    std::unique_ptr<Gradient> SweepGradient::lerpFrom(Gradient* a, double t) {
        if (!a || (a->getType() == GradientType::SweepGradientType)) {
            return lerp(a, this, t);
        }
        return Gradient::lerpFrom(a, t);
    }
    
    std::unique_ptr<Gradient> SweepGradient::lerpTo(Gradient* b, double t) {
        if (!b || (b->getType() == GradientType::SweepGradientType)) {
            return lerp(this, b, t);
        }
        return Gradient::lerpTo(b, t);
    }
    
    std::unique_ptr<SweepGradient> SweepGradient::lerp(
        Gradient* a,
        Gradient* b,
        double t
    ) {
        if (!a && !b) return nullptr;
        const auto otherLinearA  = static_cast<SweepGradient*>(a);
        const auto otherLinearB  = static_cast<SweepGradient*>(b);
        if (!otherLinearA && !otherLinearB) return nullptr;

        if (!otherLinearA) {
            auto scaledShader = otherLinearB->scale(t);
            return std::unique_ptr<SweepGradient>(static_cast<SweepGradient*>(scaledShader.release()));
        }
        if (!otherLinearB) {
            auto scaledShader = otherLinearA->scale(t);
            return std::unique_ptr<SweepGradient>(static_cast<SweepGradient*>(scaledShader.release()));
        }
    
        const auto interpolated = interpolateColorsAndStops(
            otherLinearA->colors, otherLinearA->impliedStops(),
            otherLinearB->colors, otherLinearB->impliedStops(),
            t
        );
    
        return std::make_unique<SweepGradient>(
            AlignmentGeometry::lerp(otherLinearA->center, otherLinearB->center, t),
            std::max(0.0, lerpDouble(otherLinearA->startAngle, otherLinearB->startAngle, t)),
            std::max(0.0, lerpDouble(otherLinearA->endAngle, otherLinearB->endAngle, t)),
            interpolated.colors,
            interpolated.stops,
            t < 0.5 ? otherLinearA->tileMode : otherLinearB->tileMode
        );
    }

    bool SweepGradient::operator==(const Gradient& other) const {
        if (this == &other) {
            return true;
        }
        if (other.getType() != GradientType::SweepGradientType) {
            return false;
        }
        const SweepGradient* otherLine = static_cast<const SweepGradient*>(&other);
        if (!otherLine) {
            return false;
        }
        return 
            center ==otherLine->center &&
            startAngle ==otherLine->startAngle &&
            endAngle ==otherLine->endAngle &&
            tileMode ==otherLine->tileMode &&
            (transform ==otherLine->transform) && 
            (colors.size() ==otherLine->colors.size()) &&
            std::equal(colors.begin(), colors.end(),otherLine->colors.begin(),
                [](const Color& a, const Color& b) { return a == b; }) &&
            (stops ==otherLine->stops);
    }

    size_t SweepGradient::hashCode() const {
        size_t seed = 0;
        hash_combine(seed, center);
        hash_combine(seed, startAngle);
        hash_combine(seed, endAngle);
        hash_combine(seed, tileMode);
        hash_combine(seed, transform);
        for (const auto& color : colors) {
            hash_combine(seed, color);
        }
        if (stops) {
            for (auto stop : *stops) {
                hash_combine(seed, stop);
            }
        }
        return seed;
    }

    std::string SweepGradient::toString() const {
        std::vector<std::string> description;
        std::ostringstream oss;
    
        oss << "center: " << center->toString();
        description.push_back(oss.str());
        oss.str("");
        oss.clear();
    
        // TODO 待替换为 foundation\debug.dart中的 debugFormatDouble
        oss << "startAngle: " << "debugFormatDouble(startAngle)";
        description.push_back(oss.str());
        oss.str("");
        oss.clear();

        oss << "endAngle: " << "debugFormatDouble(endAngle)";
        description.push_back(oss.str());
        oss.str("");
        oss.clear();
    
        oss << "colors: [";
        for (const auto& color : colors) {
            oss << color.toString() << ", ";
        }
        oss << "]";
        description.push_back(oss.str());
        oss.str("");
        oss.clear();
    
        if (stops) {
            oss << "stops: [";
            for (auto stop : *stops) {
                oss << stop << ", ";
            }
            oss << "]";
            description.push_back(oss.str());
            oss.str("");
            oss.clear();
        }
        
        oss << "tileMode: " << static_cast<int>(tileMode);
        description.push_back(oss.str());
        oss.str("");
        oss.clear();
    
        if (transform) {
            oss << "transform: " << transform->toString() ;
            description.push_back(oss.str());
            oss.str("");
            oss.clear();
        }
    
        std::string result = "SweepGradient(";
        for (size_t i = 0; i < description.size(); ++i) {
            if (i > 0) result += ", ";
            result += description[i];
        }
        result += ")";
        return result;
    }

}

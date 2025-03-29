#include "star_border.h"
#include "flutter/lib/base/lerp.h" // For lerpDouble
#include "flutter/lib/base/clamp.h" // For clampDouble
#include "flutter/lib/base/matrix4.h" // For Matrix4
#include "gradient.h"
#include <cmath>
#include <sstream>

namespace keels {

const double kRadToDeg = 180.0 / M_PI;
const double kDegToRad = M_PI / 180.0;

// StarBorder Implementation
StarBorder::StarBorder(const BorderSide& side, double points, double innerRadiusRatio,
                       double pointRounding, double valleyRounding, double rotation, double squash)
    : OutlinedBorder(side),
      points_(points),
      innerRadiusRatio_(innerRadiusRatio),
      pointRounding_(pointRounding),
      valleyRounding_(valleyRounding),
      rotationRadians_(rotation * kDegToRad),
      squash_(squash) {
    assert(squash >= 0 && squash <= 1);
    assert(pointRounding >= 0 && pointRounding <= 1);
    assert(valleyRounding >= 0 && valleyRounding <= 1);
    assert(pointRounding + valleyRounding <= 1);
    assert(innerRadiusRatio >= 0 && innerRadiusRatio <= 1);
    assert(points >= 2);
}

StarBorder StarBorder::polygon(const BorderSide& side, double sides, double pointRounding,
                               double rotation, double squash) {
    assert(squash >= 0 && squash <= 1);
    assert(pointRounding >= 0 && pointRounding <= 1);
    assert(sides >= 2);
    return StarBorder(side, sides, std::cos(M_PI / sides), pointRounding, 0.0, rotation, squash);
}

double StarBorder::innerRadiusRatio() const {
    if (innerRadiusRatio_ == 0.0) { // Polygon case
        return std::cos(M_PI / points_);
    }
    return innerRadiusRatio_;
}

std::shared_ptr<ShapeBorder> StarBorder::scale(double t) {
    return std::make_shared<StarBorder>(
        side_.scale(t),
        points_,
        innerRadiusRatio(),
        pointRounding_,
        valleyRounding_,
        rotation(),
        squash_
    );
}

std::shared_ptr<ShapeBorder> StarBorder::twoPhaseLerp(double t, double split,
                                                      std::function<std::shared_ptr<ShapeBorder>(double)> first,
                                                      std::function<std::shared_ptr<ShapeBorder>(double)> second) const {
    if (t < split) {
        return first(t * (1.0 / split));
    } else {
        double adjustedT = (1.0 / (1.0 - split)) * (t - split);
        return second(adjustedT);
    }
}

std::shared_ptr<ShapeBorder> StarBorder::lerpFrom(std::shared_ptr<ShapeBorder> a, double t) {
    if (t == 0.0) return a;
    if (t == 1.0) return std::make_shared<StarBorder>(*this);
    if (a && a->getBorderType() == BorderType::Star) {
        auto aStar = std::static_pointer_cast<StarBorder>(a);
        return std::make_shared<StarBorder>(
            BorderSide::lerp(aStar->side_, side_, t),
            lerpDouble(aStar->points_, points_, t),
            lerpDouble(aStar->innerRadiusRatio(), innerRadiusRatio(), t),
            lerpDouble(aStar->pointRounding_, pointRounding_, t),
            lerpDouble(aStar->valleyRounding_, valleyRounding_, t),
            lerpDouble(aStar->rotationRadians_, rotationRadians_, t) * kRadToDeg,
            lerpDouble(aStar->squash_, squash_, t)
        );
    }
    if (a && a->getBorderType() == BorderType::Circle) {
        auto aCircle = std::static_pointer_cast<CircleBorder>(a);
        if (points_ >= 2.5) {
            double lerpedPoints = lerpDouble(std::round(points_), points_, t);
            return std::make_shared<StarBorder>(
                BorderSide::lerp(aCircle->side_, side_, t),
                lerpedPoints,
                lerpDouble(std::cos(M_PI / lerpedPoints), innerRadiusRatio(), t),
                lerpDouble(1.0, pointRounding_, t),
                lerpDouble(0.0, valleyRounding_, t),
                rotation(),
                lerpDouble(aCircle->eccentricity(), squash_, t)
            );
        } else {
            double lerpedPoints = lerpDouble(points_, 2.0, t);
            return std::make_shared<StarBorder>(
                BorderSide::lerp(aCircle->side_, side_, t),
                lerpedPoints,
                lerpDouble(1.0, innerRadiusRatio(), t),
                lerpDouble(0.5, pointRounding_, t),
                lerpDouble(0.5, valleyRounding_, t),
                rotation(),
                lerpDouble(aCircle->eccentricity(), squash_, t)
            );
        }
    }
    if (a && a->getBorderType() == BorderType::Stadium) {
        auto aStadium = std::static_pointer_cast<StadiumBorder>(a);
        BorderSide lerpedSide = BorderSide::lerp(aStadium->side_, side_, t);
        return twoPhaseLerp(
            t, 0.5,
            [aStadium, lerpedSide](double t) { return aStadium->lerpTo(std::make_shared<CircleBorder>(lerpedSide), t); },
            [this, lerpedSide](double t) { return this->lerpFrom(std::make_shared<CircleBorder>(lerpedSide), t); }
        );
    }
    if (a && a->getBorderType() == BorderType::RoundedRectangle) {
        auto aRounded = std::static_pointer_cast<RoundedRectangleBorder>(a);
        BorderSide lerpedSide = BorderSide::lerp(aRounded->side_, side_, t);
        return twoPhaseLerp(
            t, 1.0 / 3.0,
            [aRounded, lerpedSide](double t) { return StadiumBorder(lerpedSide).lerpFrom(aRounded, t); },
            [this, lerpedSide](double t) {
                return twoPhaseLerp(
                    t, 0.5,
                    [lerpedSide](double t) { return StadiumBorder(lerpedSide).lerpTo(std::make_shared<CircleBorder>(lerpedSide), t); },
                    [this, lerpedSide](double t) { return this->lerpFrom(std::make_shared<CircleBorder>(lerpedSide), t); }
                );
            }
        );
    }
    return OutlinedBorder::lerpFrom(a, t);
}

std::shared_ptr<ShapeBorder> StarBorder::lerpTo(std::shared_ptr<ShapeBorder> b, double t) {
    if (t == 0.0) return std::make_shared<StarBorder>(*this);
    if (t == 1.0) return b;
    if (b && b->getBorderType() == BorderType::Star) {
        auto bStar = std::static_pointer_cast<StarBorder>(b);
        return std::make_shared<StarBorder>(
            BorderSide::lerp(side_, bStar->side_, t),
            lerpDouble(points_, bStar->points_, t),
            lerpDouble(innerRadiusRatio(), bStar->innerRadiusRatio(), t),
            lerpDouble(pointRounding_, bStar->pointRounding_, t),
            lerpDouble(valleyRounding_, bStar->valleyRounding_, t),
            lerpDouble(rotationRadians_, bStar->rotationRadians_, t) * kRadToDeg,
            lerpDouble(squash_, bStar->squash_, t)
        );
    }
    if (b && b->getBorderType() == BorderType::Circle) {
        auto bCircle = std::static_pointer_cast<CircleBorder>(b);
        if (points_ >= 2.5) {
            double lerpedPoints = lerpDouble(points_, std::round(points_), t);
            return std::make_shared<StarBorder>(
                BorderSide::lerp(side_, bCircle->side_, t),
                lerpedPoints,
                lerpDouble(innerRadiusRatio(), std::cos(M_PI / lerpedPoints), t),
                lerpDouble(pointRounding_, 1.0, t),
                lerpDouble(valleyRounding_, 0.0, t),
                rotation(),
                lerpDouble(squash_, bCircle->eccentricity(), t)
            );
        } else {
            double lerpedPoints = lerpDouble(points_, 2.0, t);
            return std::make_shared<StarBorder>(
                BorderSide::lerp(side_, bCircle->side_, t),
                lerpedPoints,
                lerpDouble(innerRadiusRatio(), 1.0, t),
                lerpDouble(pointRounding_, 0.5, t),
                lerpDouble(valleyRounding_, 0.5, t),
                rotation(),
                lerpDouble(squash_, bCircle->eccentricity(), t)
            );
        }
    }
    if (b && b->getBorderType() == BorderType::Stadium) {
        auto bStadium = std::static_pointer_cast<StadiumBorder>(b);
        BorderSide lerpedSide = BorderSide::lerp(side_, bStadium->side_, t);
        return twoPhaseLerp(
            t, 0.5,
            [this, lerpedSide](double t) { return this->lerpTo(std::make_shared<CircleBorder>(lerpedSide), t); },
            [bStadium, lerpedSide](double t) { return bStadium->lerpFrom(std::make_shared<CircleBorder>(lerpedSide), t); }
        );
    }
    if (b && b->getBorderType() == BorderType::RoundedRectangle) {
        auto bRounded = std::static_pointer_cast<RoundedRectangleBorder>(b);
        BorderSide lerpedSide = BorderSide::lerp(side_, bRounded->side_, t);
        return twoPhaseLerp(
            t, 2.0 / 3.0,
            [this, lerpedSide](double t) {
                return twoPhaseLerp(
                    t, 0.5,
                    [this, lerpedSide](double t) { return this->lerpTo(std::make_shared<CircleBorder>(lerpedSide), t); },
                    [lerpedSide](double t) { return StadiumBorder(lerpedSide).lerpFrom(std::make_shared<CircleBorder>(lerpedSide), t); }
                );
            },
            [bRounded, lerpedSide](double t) { return StadiumBorder(lerpedSide).lerpTo(bRounded, t); }
        );
    }
    return OutlinedBorder::lerpTo(b, t);
}

std::shared_ptr<OutlinedBorder> StarBorder::copyWith(const BorderSide& side) {
    return std::make_shared<StarBorder>(
        side,
        points_,
        innerRadiusRatio(),
        pointRounding_,
        valleyRounding_,
        rotation(),
        squash_
    );
}

std::shared_ptr<OutlinedBorder> StarBorder::copyWith(
    std::optional<BorderSide> side,
    std::optional<double> points,
    std::optional<double> innerRadiusRatio,
    std::optional<double> pointRounding,
    std::optional<double> valleyRounding,
    std::optional<double> rotation,
    std::optional<double> squash) {
    return std::make_shared<StarBorder>(side.value_or(side_), points.value_or(points_), innerRadiusRatio.value_or(innerRadiusRatio_),
                                                                                        pointRounding.value_or(pointRounding_), valleyRounding.value_or(valleyRounding_),
                                                                                        rotation.value_or(rotationRadians_), squash.value_or(squash_));
}

fml::RefPtr<Path> StarBorder::getInnerPath(const Rect& rect, const std::optional<TextDirection>& textDirection) const {
    Rect adjustedRect = rect.deflate(side_.getStrokeInset());
    return StarGenerator(points_, innerRadiusRatio(), pointRounding_, valleyRounding_, rotationRadians_, squash_)
        .generate(adjustedRect);
}

fml::RefPtr<Path> StarBorder::getOuterPath(const Rect& rect, const std::optional<TextDirection>& textDirection) const {
    return StarGenerator(points_, innerRadiusRatio(), pointRounding_, valleyRounding_, rotationRadians_, squash_)
        .generate(rect);
}

void StarBorder::paint(flutter::Canvas& canvas, const Rect& rect, const std::optional<TextDirection>& textDirection) const {
    switch (side_.style_) {
        case BorderStyle::none:
            break;
        case BorderStyle::solid:
            Rect adjustedRect = rect.inflate(side_.getStrokeOffset() / 2.0);
            fml::RefPtr<Path> path = StarGenerator(points_, innerRadiusRatio(), pointRounding_, valleyRounding_, rotationRadians_, squash_)
                .generate(adjustedRect);
            canvas.drawPath(path.get(), side_.toPaint());
            break;
    }
}

bool StarBorder::operator==(const ShapeBorder& other) const {
    if (other.getBorderType() != BorderType::Star) {
        return false;
    }
    const StarBorder& otherStar = static_cast<const StarBorder&>(other);
    return side_ == otherStar.side_ &&
           points_ == otherStar.points_ &&
           innerRadiusRatio() == otherStar.innerRadiusRatio() &&
           pointRounding_ == otherStar.pointRounding_ &&
           valleyRounding_ == otherStar.valleyRounding_ &&
           rotationRadians_ == otherStar.rotationRadians_ &&
           squash_ == otherStar.squash_;
}

size_t StarBorder::getHashCode() const {
    size_t seed = 0;
    hash_combine(seed, side_.getHashCode());
    return seed;
}

std::string StarBorder::toString() const {
    std::ostringstream oss;
    oss << "StarBorder(" << side_.toString() << ", points: " << points_ << ", innerRadiusRatio: " << innerRadiusRatio() << ")";
    return oss.str();
}

// PointInfo Implementation
PointInfo::PointInfo(const Offset& valley, const Offset& point,
                     const Offset& valleyArc1, const Offset& pointArc1,
                     const Offset& pointArc2, const Offset& valleyArc2)
    : valley_(valley), point_(point), valleyArc1_(valleyArc1),
      pointArc1_(pointArc1), pointArc2_(pointArc2), valleyArc2_(valleyArc2) {}

// StarGenerator Implementation
StarGenerator::StarGenerator(double points, double innerRadiusRatio,
                             double pointRounding, double valleyRounding,
                             double rotation, double squash)
    : points_(points), innerRadiusRatio_(innerRadiusRatio),
      pointRounding_(pointRounding), valleyRounding_(valleyRounding),
      rotation_(rotation), squash_(squash) {
    assert(points_ > 1);
    assert(innerRadiusRatio_ >= 0 && innerRadiusRatio_ <= 1);
    assert(squash_ >= 0 && squash_ <= 1);
    assert(pointRounding_ >= 0 && pointRounding_ <= 1);
    assert(valleyRounding_ >= 0 && valleyRounding_ <= 1);
    assert(pointRounding_ + valleyRounding_ <= 1);
}

fml::RefPtr<Path> StarGenerator::generate(const Rect& rect) const {
    double radius = rect.shortestSide() / 2.0;
    Offset center = rect.center();
    const double minInnerRadiusRatio = 0.002;
    double mappedInnerRadiusRatio = (innerRadiusRatio_ * (1.0 - minInnerRadiusRatio)) + minInnerRadiusRatio;

    std::vector<PointInfo> points;
    double maxDiameter = 2.0 * generatePoints(points, center, radius, radius * mappedInnerRadiusRatio);

    fml::RefPtr<Path> path = fml::MakeRefCounted<Path>();
    drawPoints(path, points);

    Offset scale = Offset(rect.width() / maxDiameter, rect.height() / maxDiameter);
    if (rect.shortestSide() == rect.width()) {
        scale = Offset(scale.dx(), squash_ * scale.dy() + (1 - squash_) * scale.dx());
    } else {
        scale = Offset(squash_ * scale.dx() + (1 - squash_) * scale.dy(), scale.dy());
    }

    Matrix4 squashMatrix = Matrix4::translationValues(rect.center().dx(), rect.center().dy(), 0);
    squashMatrix.multiply(Matrix4::diagonal3Values(scale.dx(), scale.dy(), 1));
    squashMatrix.multiply(Matrix4::rotationZ(rotation_));
    squashMatrix.multiply(Matrix4::translationValues(-rect.center().dx(), -rect.center().dy(), 0));
    // matrix storage is not found
    // return path->transform(squashMatrix.storage());
    return path;
}

double StarGenerator::generatePoints(std::vector<PointInfo>& pointList,
                                     const Offset& center, double radius,
                                     double innerRadius) const {
    double step = M_PI / points_;
    double angle = -M_PI / 2.0 - step;
    Offset valley(center.dx() + std::cos(angle) * innerRadius,
                  center.dy() + std::sin(angle) * innerRadius);

    auto getCurveMidpoint = [](const Offset& a, const Offset& b, const Offset& c,
                               const Offset& a1, const Offset& c1, double weight) {
        return (a1 / 4.0 + b * weight + c1 / 4.0) / (0.5 + weight);
    };

    auto addPoint = [&](double& pointAngle, double pointStep, double pointRadius, double pointInnerRadius) {
        pointAngle += pointStep;
        Offset point(center.dx() + std::cos(pointAngle) * pointRadius,
                     center.dy() + std::sin(pointAngle) * pointRadius);
        pointAngle += pointStep;
        Offset nextValley(center.dx() + std::cos(pointAngle) * pointInnerRadius,
                          center.dy() + std::sin(pointAngle) * pointInnerRadius);
        Offset valleyArc1 = valley + (point - valley) * valleyRounding_;
        Offset pointArc1 = point + (valley - point) * pointRounding_;
        Offset pointArc2 = point + (nextValley - point) * pointRounding_;
        Offset valleyArc2 = nextValley + (point - nextValley) * valleyRounding_;

        pointList.emplace_back(valley, point, valleyArc1, pointArc1, pointArc2, valleyArc2);
        valley = nextValley;
        return pointAngle;
    };

    double remainder = points_ - std::trunc(points_);
    bool hasIntegerSides = remainder < 1e-6;
    double wholeSides = points_ - (hasIntegerSides ? 0 : 1);
    for (int i = 0; i < wholeSides; ++i) {
        angle = addPoint(angle, step, radius, innerRadius);
    }

    double valleyRadius = 0.0;
    double pointRadius = 0.0;
    if (!pointList.empty()) {
        const PointInfo& thisPoint = pointList[0];
        const PointInfo& nextPoint = pointList[1 % pointList.size()];
        double pointAngle = getAngle(thisPoint.valley(), thisPoint.point(), nextPoint.valley());
        double pointWeight = getWeight(pointAngle);
        double valleyAngle = getAngle(nextPoint.point(), nextPoint.valley(), thisPoint.point());
        double valleyWeight = getWeight(valleyAngle);

        Offset pointMidpoint = getCurveMidpoint(thisPoint.valley(), thisPoint.point(), nextPoint.valley(),
                                                thisPoint.pointArc1(), thisPoint.pointArc2(), pointWeight);
        Offset valleyMidpoint = getCurveMidpoint(thisPoint.point(), nextPoint.valley(), nextPoint.point(),
                                                 thisPoint.valleyArc2(), nextPoint.valleyArc1(), valleyWeight);
        valleyRadius = (valleyMidpoint - center).distance();
        pointRadius = (pointMidpoint - center).distance();
    }

    if (!hasIntegerSides) {
        double effectiveInnerRadius = std::max(valleyRadius, innerRadius);
        double endingRadius = effectiveInnerRadius + remainder * (radius - effectiveInnerRadius);
        addPoint(angle, step * remainder, endingRadius, innerRadius);
    }

    return clampDouble(std::max(valleyRadius, pointRadius), std::numeric_limits<double>::min(), std::numeric_limits<double>::max());
}

void StarGenerator::drawPoints(fml::RefPtr<Path> path, const std::vector<PointInfo>& points) const {
    if (points.empty()) return;

    Offset startingPoint = points[0].pointArc1();
    path->moveTo(startingPoint.dx(), startingPoint.dy());
    double pointAngle = getAngle(points[0].valley(), points[0].point(), points[1].valley());
    double pointWeight = getWeight(pointAngle);
    double valleyAngle = getAngle(points[1].point(), points[1].valley(), points[0].point());
    double valleyWeight = getWeight(valleyAngle);

    for (size_t i = 0; i < points.size(); ++i) {
        const PointInfo& point = points[i];
        const PointInfo& nextPoint = points[(i + 1) % points.size()];
        path->lineTo(point.pointArc1().dx(), point.pointArc1().dy());
        if (pointAngle != M_PI && pointAngle != 0) {
            path->conicTo(point.point().dx(), point.point().dy(),
                          point.pointArc2().dx(), point.pointArc2().dy(), pointWeight);
        } else {
            path->lineTo(point.pointArc2().dx(), point.pointArc2().dy());
        }
        path->lineTo(point.valleyArc2().dx(), point.valleyArc2().dy());
        if (valleyAngle != M_PI && valleyAngle != 0) {
            path->conicTo(nextPoint.valley().dx(), nextPoint.valley().dy(),
                          nextPoint.valleyArc1().dx(), nextPoint.valleyArc1().dy(), valleyWeight);
        } else {
            path->lineTo(nextPoint.valleyArc1().dx(), nextPoint.valleyArc1().dy());
        }
    }
    path->close();
}

double StarGenerator::getWeight(double angle) const {
    return std::cos((angle / 2.0) - std::fmod(angle / 2.0, M_PI / 2.0));
}

double StarGenerator::getAngle(const Offset& a, const Offset& b, const Offset& c) const {
    if (a == c || b == c || b == a) return 0.0;
    Offset u = a - b;
    Offset v = c - b;
    double dot = u.dx() * v.dx() + u.dy() * v.dy();
    double m1 = (b.dx() == a.dx()) ? std::numeric_limits<double>::infinity() : -u.dy() / -u.dx();
    double m2 = (b.dx() == c.dx()) ? std::numeric_limits<double>::infinity() : -v.dy() / -v.dx();
    double angle = std::atan2(m1 - m2, 1 + m1 * m2);
    if (angle < 0) angle = -angle;
    if (dot < 0) angle += M_PI;
    return angle;
}

} // namespace keels

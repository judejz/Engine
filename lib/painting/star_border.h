#ifndef STAR_BORDER_H
#define STAR_BORDER_H

#include "borders.h"
#include "circle_border.h"
#include "rounded_rectangle_border.h"
#include "stadium_border.h"
#include <memory>
#include <string>
#include <vector>

namespace keels {

class StarBorder : public OutlinedBorder {
public:
    StarBorder(const BorderSide& side = BorderSide::none,
               double points = 5.0,
               double innerRadiusRatio = 0.4,
               double pointRounding = 0.0,
               double valleyRounding = 0.0,
               double rotation = 0.0,
               double squash = 0.0);

    static StarBorder polygon(const BorderSide& side = BorderSide::none,
                              double sides = 5.0,
                              double pointRounding = 0.0,
                              double rotation = 0.0,
                              double squash = 0.0);

    double points() const { return points_; }
    double innerRadiusRatio() const;
    double pointRounding() const { return pointRounding_; }
    double valleyRounding() const { return valleyRounding_; }
    double rotation() const { return rotationRadians_ * 180.0 / M_PI; }
    double squash() const { return squash_; }

    std::shared_ptr<ShapeBorder> scale(double t) override;
    std::shared_ptr<ShapeBorder> lerpFrom(std::shared_ptr<ShapeBorder> a, double t) override;
    std::shared_ptr<ShapeBorder> lerpTo(std::shared_ptr<ShapeBorder> b, double t) override;

    std::shared_ptr<OutlinedBorder> copyWith(const BorderSide& side) override;
    std::shared_ptr<OutlinedBorder> copyWith(
        std::optional<BorderSide> side,
        std::optional<double> points,
        std::optional<double> innerRadiusRatio,
        std::optional<double> pointRounding,
        std::optional<double> valleyRounding,
        std::optional<double> rotation,
        std::optional<double> squash);

    fml::RefPtr<Path> getInnerPath(const Rect& rect,
                                   const std::optional<TextDirection>& textDirection = std::nullopt) const override;
    fml::RefPtr<Path> getOuterPath(const Rect& rect,
                                   const std::optional<TextDirection>& textDirection = std::nullopt) const override;

    void paint(flutter::Canvas& canvas, const Rect& rect,
               const std::optional<TextDirection>& textDirection = std::nullopt) const override;

    BorderType getBorderType() const override { return BorderType::Star; }

    bool operator==(const ShapeBorder& other) const override;
    bool operator!=(const ShapeBorder& other) const override { return !(*this == other); }
    size_t getHashCode() const override;
    std::string toString() const override;

private:
    double points_;
    double innerRadiusRatio_;
    double pointRounding_;
    double valleyRounding_;
    double rotationRadians_; // Stored in radians
    double squash_;

    std::shared_ptr<ShapeBorder> twoPhaseLerp(double t, double split,
                                              std::function<std::shared_ptr<ShapeBorder>(double)> first,
                                              std::function<std::shared_ptr<ShapeBorder>(double)> second) const;
};

class PointInfo {
public:
    PointInfo(const Offset& valley, const Offset& point,
              const Offset& valleyArc1, const Offset& pointArc1,
              const Offset& pointArc2, const Offset& valleyArc2);

    Offset valley() const { return valley_; }
    Offset point() const { return point_; }
    Offset valleyArc1() const { return valleyArc1_; }
    Offset pointArc1() const { return pointArc1_; }
    Offset pointArc2() const { return pointArc2_; }
    Offset valleyArc2() const { return valleyArc2_; }

private:
    Offset valley_;
    Offset point_;
    Offset valleyArc1_;
    Offset pointArc1_;
    Offset pointArc2_;
    Offset valleyArc2_;
};

class StarGenerator {
public:
    StarGenerator(double points, double innerRadiusRatio,
                  double pointRounding, double valleyRounding,
                  double rotation, double squash);

    fml::RefPtr<Path> generate(const Rect& rect) const;

private:
    double points_;
    double innerRadiusRatio_;
    double pointRounding_;
    double valleyRounding_;
    double rotation_;
    double squash_;

    double generatePoints(std::vector<PointInfo>& pointList,
                          const Offset& center, double radius,
                          double innerRadius) const;
    void drawPoints(fml::RefPtr<Path> path, const std::vector<PointInfo>& points) const;
    double getWeight(double angle) const;
    double getAngle(const Offset& a, const Offset& b, const Offset& c) const;
};

} // namespace keels

#endif // STAR_BORDER_H

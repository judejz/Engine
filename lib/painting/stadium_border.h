#ifndef STADIUM_BORDER_H
#define STADIUM_BORDER_H

#include "borders.h"
#include "border_radius.h"
#include <memory>
#include <string>

namespace keels {

class StadiumBorder : public OutlinedBorder {
public:
    explicit StadiumBorder(const BorderSide& side = BorderSide::none);

    std::shared_ptr<ShapeBorder> scale(double t) override;
    std::shared_ptr<ShapeBorder> lerpFrom(std::shared_ptr<ShapeBorder> a, double t) override;
    std::shared_ptr<ShapeBorder> lerpTo(std::shared_ptr<ShapeBorder> b, double t) override;

    std::shared_ptr<OutlinedBorder> copyWith(const BorderSide& side) override;

    fml::RefPtr<Path> getInnerPath(const Rect& rect,
                                   const std::optional<TextDirection>& textDirection = std::nullopt) const override;
    fml::RefPtr<Path> getOuterPath(const Rect& rect,
                                   const std::optional<TextDirection>& textDirection = std::nullopt) const override;

    void paintInterior(flutter::Canvas& canvas, const Rect& rect, const Paint& paint,
                       const std::optional<TextDirection>& textDirection = std::nullopt) const override;
    bool preferPaintInterior() const override { return true; }

    void paint(flutter::Canvas& canvas, const Rect& rect,
               const std::optional<TextDirection>& textDirection = std::nullopt) const override;

    BorderType getBorderType() const override { return BorderType::Stadium; }

    bool operator==(const ShapeBorder& other) const override;
    bool operator!=(const ShapeBorder& other) const override { return !(*this == other); }
    size_t getHashCode() const override;
    std::string toString() const override;
};

class StadiumToCircleBorder : public OutlinedBorder {
public:
    StadiumToCircleBorder(const BorderSide& side = BorderSide::none,
                          double circularity = 0.0,
                          double eccentricity = 0.0);

    double circularity() const { return circularity_; }
    double eccentricity() const { return eccentricity_; }

    std::shared_ptr<ShapeBorder> scale(double t) override;
    std::shared_ptr<ShapeBorder> lerpFrom(std::shared_ptr<ShapeBorder> a, double t) override;
    std::shared_ptr<ShapeBorder> lerpTo(std::shared_ptr<ShapeBorder> b, double t) override;

    std::shared_ptr<OutlinedBorder> copyWith(const BorderSide& side) override;

    fml::RefPtr<Path> getInnerPath(const Rect& rect,
                                   const std::optional<TextDirection>& textDirection = std::nullopt) const override;
    fml::RefPtr<Path> getOuterPath(const Rect& rect,
                                   const std::optional<TextDirection>& textDirection = std::nullopt) const override;

    void paintInterior(flutter::Canvas& canvas, const Rect& rect, const Paint& paint,
                       const std::optional<TextDirection>& textDirection = std::nullopt) const override;
    bool preferPaintInterior() const override { return true; }

    void paint(flutter::Canvas& canvas, const Rect& rect,
               const std::optional<TextDirection>& textDirection = std::nullopt) const override;

    BorderType getBorderType() const override { return BorderType::StadiumToCircle; }

    bool operator==(const ShapeBorder& other) const override;
    bool operator!=(const ShapeBorder& other) const override { return !(*this == other); }
    size_t getHashCode() const override;
    std::string toString() const override;

private:
    double circularity_;
    double eccentricity_;

    Rect adjustRect(const Rect& rect) const;
    std::shared_ptr<BorderRadiusGeometry> adjustBorderRadius(const Rect& rect) const;
};

class StadiumToRoundedRectangleBorder : public OutlinedBorder {
public:
    StadiumToRoundedRectangleBorder(const BorderSide& side = BorderSide::none,
                                    const BorderRadius& borderRadius = BorderRadius::zero,
                                    double rectilinearity = 0.0);

    const BorderRadius& borderRadius() const { return borderRadius_; }
    double rectilinearity() const { return rectilinearity_; }

    std::shared_ptr<ShapeBorder> scale(double t) override;
    std::shared_ptr<ShapeBorder> lerpFrom(std::shared_ptr<ShapeBorder> a, double t) override;
    std::shared_ptr<ShapeBorder> lerpTo(std::shared_ptr<ShapeBorder> b, double t) override;

    std::shared_ptr<OutlinedBorder> copyWith(const BorderSide& side) override;

    fml::RefPtr<Path> getInnerPath(const Rect& rect,
                                   const std::optional<TextDirection>& textDirection = std::nullopt) const override;
    fml::RefPtr<Path> getOuterPath(const Rect& rect,
                                   const std::optional<TextDirection>& textDirection = std::nullopt) const override;

    void paintInterior(flutter::Canvas& canvas, const Rect& rect, const Paint& paint,
                       const std::optional<TextDirection>& textDirection = std::nullopt) const override;
    bool preferPaintInterior() const override { return true; }

    void paint(flutter::Canvas& canvas, const Rect& rect,
               const std::optional<TextDirection>& textDirection = std::nullopt) const override;

    BorderType getBorderType() const override { return BorderType::StadiumToRoundedRectangle; }

    bool operator==(const ShapeBorder& other) const override;
    bool operator!=(const ShapeBorder& other) const override { return !(*this == other); }
    size_t getHashCode() const override;
    std::string toString() const override;

private:
    BorderRadius borderRadius_;
    double rectilinearity_;

    std::shared_ptr<BorderRadiusGeometry> adjustBorderRadius(const Rect& rect) const;
};

} // namespace keels

#endif // STADIUM_BORDER_H

#ifndef LINEAR_BORDER_H
#define LINEAR_BORDER_H

#include "borders.h"
#include <memory>
#include <string>

namespace keels {

class LinearBorderEdge {
public:
    LinearBorderEdge(double size = 1.0, double alignment = 0.0);

    double size() const { return size_; }
    double alignment() const { return alignment_; }

    bool operator==(const LinearBorderEdge& other) const;
    bool operator!=(const LinearBorderEdge& other) const { return !(*this == other); }
    size_t getHashCode() const;
    std::string toString() const;

private:
    double size_;      // 0.0 to 1.0, default 1.0
    double alignment_; // -1.0 to 1.0, default 0.0

    friend class LinearBorder;
};

class LinearBorder : public OutlinedBorder {
public:
    LinearBorder(const BorderSide& side = BorderSide::none,
                 std::unique_ptr<const LinearBorderEdge> start = nullptr,
                 std::unique_ptr<const LinearBorderEdge> end = nullptr,
                 std::unique_ptr<const LinearBorderEdge> top = nullptr,
                 std::unique_ptr<const LinearBorderEdge> bottom = nullptr);

    static LinearBorder createStart(const BorderSide& side = BorderSide::none, double alignment = 0.0, double size = 1.0);
    static LinearBorder createEnd(const BorderSide& side = BorderSide::none, double alignment = 0.0, double size = 1.0);
    static LinearBorder createTop(const BorderSide& side = BorderSide::none, double alignment = 0.0, double size = 1.0);
    static LinearBorder createBottom(const BorderSide& side = BorderSide::none, double alignment = 0.0, double size = 1.0);

    static const LinearBorder none;

    const LinearBorderEdge* start() const { return start_.get(); }
    const LinearBorderEdge* end() const { return end_.get(); }
    const LinearBorderEdge* top() const { return top_.get(); }
    const LinearBorderEdge* bottom() const { return bottom_.get(); }

    std::shared_ptr<ShapeBorder> scale(double t) override;
    std::shared_ptr<EdgeInsetsGeometry> getDimensions() const override;
    std::shared_ptr<ShapeBorder> lerpFrom(std::shared_ptr<ShapeBorder> a, double t) override;
    std::shared_ptr<ShapeBorder> lerpTo(std::shared_ptr<ShapeBorder> b, double t) override;

    std::shared_ptr<LinearBorder> copyWithLinear(const BorderSide& side = BorderSide::none,
                                                 std::unique_ptr<const LinearBorderEdge> start = nullptr,
                                                 std::unique_ptr<const LinearBorderEdge> end = nullptr,
                                                 std::unique_ptr<const LinearBorderEdge> top = nullptr,
                                                 std::unique_ptr<const LinearBorderEdge> bottom = nullptr);

    std::shared_ptr<OutlinedBorder> copyWith(const BorderSide& side) override;

    fml::RefPtr<Path> getInnerPath(const Rect& rect,
                                   const std::optional<TextDirection>& textDirection = std::nullopt) const override;
    fml::RefPtr<Path> getOuterPath(const Rect& rect,
                                   const std::optional<TextDirection>& textDirection = std::nullopt) const override;

    void paint(flutter::Canvas& canvas, const Rect& rect,
               const std::optional<TextDirection>& textDirection = std::nullopt) const override;

    BorderType getBorderType() const override { return BorderType::LinearBorder; }

    bool operator==(const ShapeBorder& other) const override;
    bool operator!=(const ShapeBorder& other) const override { return !(*this == other); }
    size_t getHashCode() const override; // Remove override

    std::string toString() const override;

private:
    std::unique_ptr<const LinearBorderEdge> start_;
    std::unique_ptr<const LinearBorderEdge> end_;
    std::unique_ptr<const LinearBorderEdge> top_;
    std::unique_ptr<const LinearBorderEdge> bottom_;

    static std::unique_ptr<LinearBorderEdge> lerp(const LinearBorderEdge* a, const LinearBorderEdge* b, double t);
    void drawEdge(flutter::Canvas& canvas, const Rect& rect, const Color& color) const;
};

} // namespace keels

#endif // LINEAR_BORDER_H
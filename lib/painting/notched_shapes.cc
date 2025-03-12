#include "notched_shapes.h"
#include <cmath>

namespace keels {

fml::RefPtr<Path> CircularNotchedRectangle::getOuterPath(
    const Rect& host,
    const std::optional<Rect>& guest) const {
    if (!guest.has_value() || !host.overlaps(guest.value())) {
        fml::RefPtr<Path> path = Path::Create();
        path->addRect(host);
        return path;
    }

    const double notchRadius = guest->width() / 2.0;
    constexpr double s1 = 15.0;
    constexpr double s2 = 1.0;
    const double r = notchRadius;
    const double a = -1.0 * r - s2;
    const double b = host.top - guest->center().dy();

    const double n2 = std::sqrt(b * b * r * r * 
                              (a * a + b * b - r * r));
    const double p2xA = ((a * r * r) - n2) / (a * a + b * b);
    const double p2xB = ((a * r * r) + n2) / (a * a + b * b);
    const double p2yA = std::sqrt(r * r - p2xA * p2xA);
    const double p2yB = std::sqrt(r * r - p2xB * p2xB);

    std::vector<Offset> p(6);
    p[0] = Offset(a - s1, b);
    p[1] = Offset(a, b);
    
    const double cmp = b < 0 ? -1.0 : 1.0;
    p[2] = (cmp * p2yA > cmp * p2yB) 
        ? Offset(p2xA, p2yA) 
        : Offset(p2xB, p2yB);
    
    p[3] = Offset(-p[2].dx(), p[2].dy());
    p[4] = Offset(-p[1].dx(), p[1].dy());
    p[5] = Offset(-p[0].dx(), p[0].dy());

    const Offset center = guest->center();
    for (auto& point : p) {
        point = point + center;
    }

    fml::RefPtr<Path> path = Path::Create();
    path->moveTo(host.left, host.top);
    path->lineTo(p[0].dx(), p[0].dy());
    path->quadraticBezierTo(p[1].dx(), p[1].dy(), 
                           p[2].dx(), p[2].dy());
    path->arcTo(Rect::fromCircle(p[3], notchRadius), 
                0,  // start angle
                M_PI,  // sweep angle (180 degrees)
                false);
    path->quadraticBezierTo(p[4].dx(), p[4].dy(), 
                           p[5].dx(), p[5].dy());
    path->lineTo(host.right, host.top);
    path->lineTo(host.right, host.bottom);
    path->lineTo(host.left, host.bottom);
    path->close();

    return path;
}

AutomaticNotchedShape::AutomaticNotchedShape(
    std::shared_ptr<ShapeBorder> host_shape,
    std::shared_ptr<ShapeBorder> guest_shape)
    : host_(std::move(host_shape)),
      guest_(std::move(guest_shape)) {
}

fml::RefPtr<Path> AutomaticNotchedShape::getOuterPath(
    const Rect& host_rect,
    const std::optional<Rect>& guest_rect) const {
    auto host_path = host_->getOuterPath(host_rect);
    
    if (guest_ && guest_rect.has_value()) {
        auto guest_path = guest_->getOuterPath(guest_rect.value());
        auto result = Path::Create();
        result->op(host_path.get(), guest_path.get(), static_cast<int>(PathOperation::DIFFERENCE));
        return result;
    }
    
    return host_path;
}

} // namespace keels

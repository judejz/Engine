#include "notched_shapes.h"
#include <cmath>

SkPath CircularNotchedRectangle::getOuterPath(const SkRect& host, const SkRect& guest) const {
    if (guest.isEmpty() || !SkRect::Intersects(host, guest)) {
        SkPath path;
        path.addRect(host);
        return path;
    }

    const float notchRadius = guest.width() / 2.0f;

    const float s1 = 15.0f;
    const float s2 = 1.0f;

    const float r = notchRadius;
    const float a = -1.0f * r - s2;
    const float b = host.top() - guest.centerY();

    const float n2 = std::sqrt(b * b * r * r * (a * a + b * b - r * r));
    const float p2xA = ((a * r * r) - n2) / (a * a + b * b);
    const float p2xB = ((a * r * r) + n2) / (a * a + b * b);
    const float p2yA = std::sqrt(r * r - p2xA * p2xA);
    const float p2yB = std::sqrt(r * r - p2xB * p2xB);

    SkPoint p[6];

    p[0] = SkPoint::Make(a - s1, b);
    p[1] = SkPoint::Make(a, b);
    const float cmp = b < 0 ? -1.0f : 1.0f;
    p[2] = cmp * p2yA > cmp * p2yB ? SkPoint::Make(p2xA, p2yA) : SkPoint::Make(p2xB, p2yB);

    p[3] = SkPoint::Make(-1.0f * p[2].x(), p[2].y());
    p[4] = SkPoint::Make(-1.0f * p[1].x(), p[1].y());
    p[5] = SkPoint::Make(-1.0f * p[0].x(), p[0].y());

    for (int i = 0; i < 6; ++i) {
        p[i].offset(guest.centerX(), guest.centerY());
    }

    SkPath path;
    path.moveTo(host.left(), host.top());
    path.lineTo(p[0]);
    path.quadTo(p[1], p[2]);
    path.arcTo(SkRect::MakeLTRB(p[2].x(), p[2].y(), p[3].x(), p[3].y()), 0, 0, false);
    path.quadTo(p[4], p[5]);
    path.lineTo(host.right(), host.top());
    path.lineTo(host.right(), host.bottom());
    path.lineTo(host.left(), host.bottom());
    path.close();

    return path;
}

AutomaticNotchedShape::AutomaticNotchedShape(const SkPath& host, const SkPath& guest)
    : host_(host), guest_(guest) {}

SkPath AutomaticNotchedShape::getOuterPath(const SkRect& hostRect, const SkRect& guestRect) const {
    SkPath hostPath = host_;
    if (!guest_.isEmpty() && !guestRect.isEmpty()) {
        SkPath guestPath = guest_;
        guestPath.offset(guestRect.left() - hostRect.left(), guestRect.top() - hostRect.top());
        return subtractShapes(hostPath, guestPath);
    }
    return hostPath;
}

SkPath AutomaticNotchedShape::subtractShapes(const SkPath& host, const SkPath& guest) const {
    // 这里需要实现减法操作，Skia没有直接的减法操作，需要手动实现
    // 这个实现可能会比较复杂，这里只是一个简单的示例
    SkPath result = host;
    // 这里可以添加减法操作的逻辑
    return result;
}
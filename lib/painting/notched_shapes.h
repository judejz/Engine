#ifndef NOTCHED_SHAPES_H
#define NOTCHED_SHAPES_H

#include "include/core/SkPath.h"
#include "include/core/SkRect.h"
namespace keels {
class NotchedShape {
public:
    virtual ~NotchedShape() = default;
    virtual SkPath getOuterPath(const SkRect& host, const SkRect& guest) const = 0;
};

class CircularNotchedRectangle : public NotchedShape {
public:
    SkPath getOuterPath(const SkRect& host, const SkRect& guest) const override;
};

class AutomaticNotchedShape : public NotchedShape {
public:
    AutomaticNotchedShape(const SkPath& host, const SkPath& guest);
    SkPath getOuterPath(const SkRect& hostRect, const SkRect& guestRect) const override;

private:
    SkPath host_;
    SkPath guest_;

    SkPath subtractShapes(const SkPath& host, const SkPath& guest) const;
};
} // namespace keels
#endif // NOTCHED_SHAPES_H
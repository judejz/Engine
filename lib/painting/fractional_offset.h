#ifndef FRACTIONAL_OFFSET_H
#define FRACTIONAL_OFFSET_H

#include <string>
#include <cmath>
#include <iostream>
#include <sstream>
#include <iomanip>
#include <memory>
#include "alignment.h"

namespace keels {
class FractionalOffset : public Alignment {
public:
    FractionalOffset(double dx, double dy);

    static FractionalOffset fromOffsetAndSize(double offsetX, double offsetY, double sizeWidth, double sizeHeight);
    static FractionalOffset fromOffsetAndRect(double offsetX, double offsetY, double rectX, double rectY, double rectWidth, double rectHeight);

    double getDx() const;
    double getDy() const;

    static const FractionalOffset topLeft;
    static const FractionalOffset topCenter;
    static const FractionalOffset topRight;
    static const FractionalOffset centerLeft;
    static const FractionalOffset center;
    static const FractionalOffset centerRight;
    static const FractionalOffset bottomLeft;
    static const FractionalOffset bottomCenter;
    static const FractionalOffset bottomRight;

    std::shared_ptr<AlignmentGeometry> operator-(const AlignmentGeometry& other) const override;
    std::shared_ptr<AlignmentGeometry> operator+(const AlignmentGeometry& other) const override;
    std::shared_ptr<AlignmentGeometry> operator-() const override;
    std::shared_ptr<AlignmentGeometry> operator*(double other) const override;
    std::shared_ptr<AlignmentGeometry> operator/(double other) const override;
    std::shared_ptr<AlignmentGeometry> operator/(int other) const override;
    std::shared_ptr<AlignmentGeometry> operator%(double other) const override;

    static std::shared_ptr<FractionalOffset> lerp(
        const std::shared_ptr<const FractionalOffset>& a,
        const std::shared_ptr<const FractionalOffset>& b,
        double t
    );

    std::string toString() const override;

    AlignmentType getType() const override { return AlignmentType::Fractional; }
    bool operator==(const FractionalOffset& other) const;
};
} // namespace keels

#endif // FRACTIONAL_OFFSET_H
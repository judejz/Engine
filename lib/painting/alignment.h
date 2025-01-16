#ifndef ALIGNMENT_H
#define ALIGNMENT_H

#include <string>
#include <cassert>
#include <cmath>
namespace keels {
enum class TextDirection {
    ltr,
    rtl
};

enum class AlignmentType {
    Alignment,
    AlignmentDirectional
};

class Alignment;

class AlignmentGeometry {
public:
    virtual ~AlignmentGeometry() = default;

    virtual double getX() const = 0;
    virtual double getStart() const = 0;
    virtual double getY() const = 0;

    virtual AlignmentGeometry* add(const AlignmentGeometry& other) const = 0;
    virtual AlignmentGeometry* operator-() const = 0;
    virtual AlignmentGeometry* operator*(double other) const = 0;
    virtual AlignmentGeometry* operator/(double other) const = 0;
    virtual AlignmentGeometry* operator/(int other) const = 0;
    virtual AlignmentGeometry* operator%(double other) const = 0;

    virtual std::string toString() const = 0;
    virtual bool operator==(const AlignmentGeometry& other) const = 0;
    virtual int hashCode() const = 0;

    virtual Alignment resolve(TextDirection direction) const = 0;
    virtual AlignmentType getType() const = 0;
};

class Alignment : public AlignmentGeometry {
public:
    Alignment(double x, double y);

    double getX() const override;
    double getStart() const override;
    double getY() const override;

    AlignmentGeometry* add(const AlignmentGeometry& other) const override;
    AlignmentGeometry* operator-() const override;
    AlignmentGeometry* operator*(double other) const override;
    AlignmentGeometry* operator/(double other) const override;
    AlignmentGeometry* operator/(int other) const override;
    AlignmentGeometry* operator%(double other) const override;

    std::string toString() const override;
    bool operator==(const AlignmentGeometry& other) const override;
    int hashCode() const override;

    Alignment resolve(TextDirection direction) const override;
    AlignmentType getType() const override { return AlignmentType::Alignment; }

private:
    double x_;
    double y_;
};

class AlignmentDirectional : public AlignmentGeometry {
public:
    AlignmentDirectional(double start, double y);

    double getX() const override;
    double getStart() const override;
    double getY() const override;

    AlignmentGeometry* add(const AlignmentGeometry& other) const override;
    AlignmentGeometry* operator-() const override;
    AlignmentGeometry* operator*(double other) const override;
    AlignmentGeometry* operator/(double other) const override;
    AlignmentGeometry* operator/(int other) const override;
    AlignmentGeometry* operator%(double other) const override;

    std::string toString() const override;
    bool operator==(const AlignmentGeometry& other) const override;
    int hashCode() const override;

    Alignment resolve(TextDirection direction) const override;
    AlignmentType getType() const override { return AlignmentType::AlignmentDirectional; }

private:
    double start_;
    double y_;
};

class TextAlignVertical {
public:
    TextAlignVertical(double y);

    double getY() const;

    static const TextAlignVertical top;
    static const TextAlignVertical center;
    static const TextAlignVertical bottom;

    std::string toString() const;

private:
    double y_;
};
} // namespace keels
#endif // ALIGNMENT_H
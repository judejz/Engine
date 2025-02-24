#ifndef FLUTTER_LIB_PAINTING_MATRIX_UTILS_H
#define FLUTTER_LIB_PAINTING_MATRIX_UTILS_H

#include <iostream>
#include <iomanip>
#include <array>
#include <vector>
#include <string>
#include <sstream>
#include <any>
#include <optional>
#include <algorithm>
#include "edge_insets.h"
#include "matrix4.h"
#include "flutter/lib/base/geometry.h"

namespace keels {

    /// Utility functions for working with matrices.
    class MatrixUtils {
    public:
        static std::array<double, 4> minMax;
    
        /// Returns the given [transform] matrix as an [Offset], if the matrix is
        /// nothing but a 2D translation.
        ///
        /// Otherwise, returns null.
        static std::optional<Offset> getAsTranslation(const Matrix4& transform);
    
        /// Returns the given [transform] matrix as a [double] describing a uniform
        /// scale, if the matrix is nothing but a symmetric 2D scale transform.
        ///
        /// Otherwise, returns null.
        static std::optional<double> getAsScale(const Matrix4& transform);
    
        /// Returns true if the given matrices are exactly equal, and false
        /// otherwise. Null values are assumed to be the identity matrix.
        static bool matrixEquals(const Matrix4* a, const Matrix4* b);
    
        /// Whether the given matrix is the identity matrix.
        static bool isIdentity(const Matrix4& transform);
    
        /// Applies the given matrix as a perspective transform to the given point.
        ///
        /// This function assumes the given point has a z-coordinate of 0.0. The
        /// z-coordinate of the result is ignored.
        ///
        /// While not common, this method may return (NaN, NaN), iff the given `point`
        /// results in a "point at infinity" in homogeneous coordinates after applying
        /// the `transform`. For example, a [RenderObject] may set its transform to
        /// the zero matrix to indicate its content is currently not visible. Trying
        /// to convert an `Offset` to its coordinate space always results in
        /// (NaN, NaN).
        static Offset transformPoint(const Matrix4& transform, const Offset& point);
    
        static void accumulate(const std::array<std::array<double, 4>, 4>& m, double x, double y, bool first, bool isAffine);
    
        static Rect safeTransformRect(const Matrix4& transform, const Rect& rect);
    
        /// Returns a rect that bounds the result of applying the given matrix as a
        /// perspective transform to the given rect.
        ///
        /// This function assumes the given rect is in the plane with z equals 0.0.
        /// The transformed rect is then projected back into the plane with z equals
        /// 0.0 before computing its bounding rect.
        static Rect transformRect(const Matrix4& transform, const Rect& rect);
    
        /// Returns a rect that bounds the result of applying the inverse of the given
        /// matrix as a perspective transform to the given rect.
        ///
        /// This function assumes the given rect is in the plane with z equals 0.0.
        /// The transformed rect is then projected back into the plane with z equals
        /// 0.0 before computing its bounding rect.
        static Rect inverseTransformRect(const Matrix4& transform, const Rect& rect);
    
        /// Create a transformation matrix which mimics the effects of tangentially
        /// wrapping the plane on which this transform is applied around a cylinder
        /// and then looking at the cylinder from a point outside the cylinder.
        ///
        /// The `radius` simulates the radius of the cylinder the plane is being
        /// wrapped onto. If the transformation is applied to a 0-dimensional dot
        /// instead of a plane, the dot would translate by ± `radius` pixels
        /// along the `orientation` [Axis] when rotating from 0 to ±90 degrees.
        ///
        /// A positive radius means the object is closest at 0 `angle` and a negative
        /// radius means the object is closest at π `angle` or 180 degrees.
        ///
        /// The `angle` argument is the difference in angle in radians between the
        /// object and the viewing point. A positive `angle` on a positive `radius`
        /// moves the object up when `orientation` is vertical and right when
        /// horizontal.
        ///
        /// The transformation is always done such that a 0 `angle` keeps the
        /// transformed object at exactly the same size as before regardless of
        /// `radius` and `perspective` when `radius` is positive.
        ///
        /// The `perspective` argument is a number between 0 and 1 where 0 means
        /// looking at the object from infinitely far with an infinitely narrow field
        /// of view and 1 means looking at the object from infinitely close with an
        /// infinitely wide field of view. Defaults to a sane but arbitrary 0.001.
        ///
        /// The `orientation` is the direction of the rotation axis.
        ///
        /// Because the viewing position is a point, it's never possible to see the
        /// outer side of the cylinder at or past ±π/2 or 90 degrees and it's
        /// almost always possible to end up seeing the inner side of the cylinder
        /// or the back side of the transformed plane before π / 2 when perspective > 0.
        static Matrix4 createCylindricalProjectionTransform(
            double radius, double angle, double perspective = 0.001, Axis orientation = Axis::VERTICAL);
    
        /// Returns a matrix that transforms every point to [offset].
        static Matrix4 forceToPoint(const Offset& offset);
    
    protected:
        MatrixUtils() = delete;
        virtual ~MatrixUtils() = default;
    };
    
    // TODO 待替换 foundation\diagnostics.dart DiagnosticLevel
    enum DiagnosticLevel {debug, info};

    // TODO 待替换为 foundation\diagnostics.dart TextTreeConfiguration
    class TextTreeConfiguration {
    public:
        bool lineBreakProperties;
    };

    // TODO 待替换为 foundation\diagnostics.dart DiagnosticsProperty
    template <typename T>
    class DiagnosticsProperty {
    public:
        DiagnosticsProperty(const std::string &name, const T &value, bool b, std::any matrix4, DiagnosticLevel level)
            : name_(name), value_(value) {}
        virtual std::string valueToString(std::optional<TextTreeConfiguration> parentConfiguration = std::nullopt);
        T getValue(){
            return value_;
        };

    private:
        std::string name_;
        T value_;
    };

    /// Property which handles [Matrix4] that represent transforms.
    class TransformProperty : public DiagnosticsProperty<Matrix4> {
    public:
        TransformProperty(
                const std::string &name,
                const Matrix4 &value,
                bool showName = true,
                std::any defaultValue = std::any{}, // TODO foundation\diagnostics.dart 的 kNoDefaultValue
                DiagnosticLevel level = DiagnosticLevel::info)
                : DiagnosticsProperty(name, value, showName, defaultValue, level) {}

        std::string valueToString(std::optional<TextTreeConfiguration> parentConfiguration) override;
    };
}

#endif //FLUTTER_LIB_PAINTING_MATRIX_UTILS_H

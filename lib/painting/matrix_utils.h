#ifndef MATRIX_UTILS_H
#define MATRIX_UTILS_H

#include <iostream>
#include <iomanip>
#include <array>
#include <vector>
#include <string>
#include <sstream>
#include <any>
#include <optional>
#include <algorithm> // std::min  std::max

#include "edge_insets.h"
#include "../gestures/offset.h"
#include "../base/matrix4.h"


namespace keels {
    class MatrixUtils {
    public:
        static std::array<double, 4> minMax;

        static std::optional<Offset> getAsTranslation(const Matrix4& transform);
        static std::optional<double> getAsScale(const Matrix4& transform);
        static bool isIdentity(const Matrix4& transform);
        static bool matrixEquals(const Matrix4* a, const Matrix4* b);
        static Offset transformPoint(const Matrix4& transform, const Offset& point);
        static void accumulate(const std::array<std::array<double, 4>, 4>& m, double x, double y, bool first, bool isAffine);
        static Rect safeTransformRect(const Matrix4& transform, const Rect& rect);
        static Rect transformRect(const Matrix4& transform, const Rect& rect);
        static Rect inverseTransformRect(const Matrix4& transform, const Rect& rect);
        static Matrix4 createCylindricalProjectionTransform(
                double radius, double angle, double perspective = 0.001, Axis orientation = Axis::vertical);
        static Matrix4 forceToPoint(const Offset& offset);


    protected:
        MatrixUtils() = delete;
        virtual ~MatrixUtils() = default;
    };





    // TODO 待替换 foundation\diagnostics.dart DiagnosticLevel
    enum DiagnosticLevel {info};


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


#endif//MATRIX_UTILS_H

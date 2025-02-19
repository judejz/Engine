#include <cmath>
#include "matrix_utils.h"

namespace keels {

    std::optional<Offset> MatrixUtils::getAsTranslation(const Matrix4& transform) {
        const std::array<std::array<double, 4>, 4>& values = transform.getStorage();

        if (values[0][0] == 1.0 &&
            values[0][1] == 0.0 &&
            values[0][2] == 0.0 &&
            values[0][3] == 0.0 &&
            values[1][0] == 0.0 &&
            values[1][1] == 1.0 &&
            values[1][2] == 0.0 &&
            values[1][3] == 0.0 &&
            values[2][0] == 0.0 &&
            values[2][1] == 0.0 &&
            values[2][2] == 1.0 &&
            values[2][3] == 0.0 &&
            values[3][2] == 0.0 &&
            values[3][3] == 1.0) {
            return Offset(values[3][0], values[3][1]);
        }
        return std::nullopt;
    }

    std::optional<double> MatrixUtils::getAsScale(const Matrix4& transform) {
        const std::array<std::array<double, 4>, 4>& values = transform.getStorage();
        if (values[0][1] == 0.0 &&
            values[0][2] == 0.0 &&
            values[0][3] == 0.0 &&
            values[1][0] == 0.0 &&
            values[1][2] == 0.0 &&
            values[1][3] == 0.0 &&
            values[2][0] == 0.0 &&
            values[2][1] == 0.0 &&
            values[2][2] == 1.0 &&
            values[2][3] == 0.0 &&
            values[3][0] == 0.0 &&
            values[3][1] == 0.0 &&
            values[3][2] == 0.0 &&
            values[3][3] == 1.0 &&
            values[0][0] == values[1][1]) {
            return values[0][0];
        }
        return std::nullopt;
    }

    bool MatrixUtils::isIdentity(const Matrix4& transform) {
        const std::array<std::array<double, 4>, 4>& values = transform.getStorage();
        return values[0][0] == 1.0
            && values[0][1] == 0.0
            && values[0][2] == 0.0
            && values[0][3] == 0.0
            && values[1][0] == 0.0
            && values[1][1] == 1.0
            && values[1][2] == 0.0
            && values[1][3] == 0.0
            && values[2][0] == 0.0
            && values[2][1] == 0.0
            && values[2][2] == 1.0
            && values[2][3] == 0.0
            && values[3][0] == 0.0
            && values[3][1] == 0.0
            && values[3][2] == 0.0
            && values[3][3] == 1.0;
    }

    bool MatrixUtils::matrixEquals(const Matrix4* a, const Matrix4* b) {
        if (a == b) {
            return true;
        }
        assert(a != nullptr || b != nullptr);
        if (a == nullptr) {
            return MatrixUtils::isIdentity(*b);
        }
        if (b == nullptr) {
            return MatrixUtils::isIdentity(*a);
        }
        auto aStorage = a->getStorage();
        auto bStorage = b->getStorage();
        for (size_t i = 0; i < 16; ++i) {
            if (aStorage[i] != bStorage[i]) {
                return false;
            }
        }
        return true;
    }

    Offset MatrixUtils::transformPoint(const Matrix4& transform, const Offset& point) {
        const std::array<std::array<double, 4>, 4>& values = transform.getStorage();
        double x = point.dx();
        double y = point.dy();

        double rx = values[0][0] * x + values[1][0] * y + values[3][0];
        double ry = values[0][1] * x + values[1][1] * y + values[3][1];
        double rw = values[0][3] * x + values[1][3] * y + values[3][3];

        if (rw == 1.0) {
            return Offset(rx, ry);
        } else {
            return Offset(rx / rw, ry / rw);
        }
    }

    std::array<double, 4> MatrixUtils::minMax;

    void MatrixUtils::accumulate(const std::array<std::array<double, 4>, 4>& m, double x, double y, bool first, bool isAffine) {
        const double w = isAffine ? 1.0 : 1.0 / (m[0][3] * x + m[1][3] * y + m[3][3]);
        const double tx = (m[0][0] * x + m[1][0] * y + m[3][0]) * w;
        const double ty = (m[0][1] * x + m[1][1] * y + m[3][1]) * w;

        if (first) {
            minMax[0] = minMax[2] = tx;
            minMax[1] = minMax[3] = ty;
        } else {
            minMax[0] = std::min(minMax[0], tx);
            minMax[1] = std::min(minMax[1], ty);
            minMax[2] = std::max(minMax[2], tx);
            minMax[3] = std::max(minMax[3], ty);
        }
    }

    Rect MatrixUtils::safeTransformRect(const Matrix4& transform, const Rect& rect) {
        const std::array<std::array<double, 4>, 4>& storage = transform.getStorage();
        bool isAffine = storage[0][3] == 0.0 &&
                storage[1][3] == 0.0 &&
                storage[3][3] == 1.0;

        accumulate(storage, rect.left, rect.top, true, isAffine);
        accumulate(storage, rect.right, rect.top, false, isAffine);
        accumulate(storage, rect.left, rect.bottom, false, isAffine);
        accumulate(storage, rect.right, rect.bottom, false, isAffine);

        return Rect::fromLTRB(minMax[0], minMax[1], minMax[2], minMax[3]);
    }

    Rect MatrixUtils::transformRect(const Matrix4& transform, const Rect& rect) {
        const std::array<std::array<double, 4>, 4>& storage = transform.getStorage();
        const double x = rect.left;
        const double y = rect.top;
        const double w = rect.right - x;
        const double h = rect.bottom - y;

        if (!std::isfinite(w) || !std::isfinite(h)) {
            return safeTransformRect(transform, rect);
        }

        double wx = storage[0][0] * w;
        double hx = storage[1][0] * h;
        double rx = storage[0][0] * x + storage[1][0] * y + storage[3][0];

        double wy = storage[0][1] * w;
        double hy = storage[1][1] * h;
        double ry = storage[0][1] * x + storage[1][1] * y + storage[3][1];

        if (storage[0][3] == 0.0 && storage[1][3] == 0.0 && storage[3][3] == 1.0) {
            double left  = rx;
            double right = rx;
            if (wx < 0) {
                left  += wx;
            } else {
                right += wx;
            }
            if (hx < 0) {
                left  += hx;
            } else {
                right += hx;
            }

            double top    = ry;
            double bottom = ry;
            if (wy < 0) {
                top    += wy;
            } else {
                bottom += wy;
            }
            if (hy < 0) {
                top    += hy;
            } else {
                bottom += hy;
            }

            return Rect::fromLTRB(left, top, right, bottom);
        } else {
            double ww = storage[0][3] * w;
            double hw = storage[1][3] * h;
            double rw = storage[0][3] * x + storage[1][3] * y + storage[3][3];

            double ulx =  rx            /  rw;
            double uly =  ry            /  rw;
            double urx = (rx + wx)      / (rw + ww);
            double ury = (ry + wy)      / (rw + ww);
            double llx = (rx      + hx) / (rw      + hw);
            double lly = (ry      + hy) / (rw      + hw);
            double lrx = (rx + wx + hx) / (rw + ww + hw);
            double lry = (ry + wy + hy) / (rw + ww + hw);

            return Rect::fromLTRB(
                std::min({ulx, urx, llx, lrx}),
                std::min({uly, ury, lly, lry}),
                std::max({ulx, urx, llx, lrx}),
                std::max({uly, ury, lly, lry})
            );
        }
    }

    Rect inverseTransformRect(const Matrix4& transform, const Rect& rect) {
        if (MatrixUtils::isIdentity(transform)) {
            return rect;
        }

        Matrix4 invertedTransform = Matrix4::copy(transform);
        invertedTransform.invert();

        return MatrixUtils::transformRect(invertedTransform, rect);
    }

    Matrix4 createCylindricalProjectionTransform(
            double radius, double angle, double perspective = 0.001, Axis orientation = Axis::vertical) {
        assert(perspective >= 0 && perspective <= 1.0);

        Matrix4 result = Matrix4::identity();
        result.setEntry(3, 2, -perspective);
        result.setEntry(2, 3, -radius);
        result.setEntry(3, 3, perspective * radius + 1.0);

        Matrix4 rotation;
        if (orientation == Axis::horizontal) {
            rotation = Matrix4::rotationY(angle);
        } else {
            rotation = Matrix4::rotationX(angle);
        }

        Matrix4 translation = Matrix4::translationValues(0.0, 0.0, radius);

        result = result * (rotation * translation);

        return result;
    }

    Matrix4 forceToPoint(const Offset& offset) {
        Matrix4 m = Matrix4::identity();
        m.setRow(0, {0.0, 0.0, 0.0, offset.dx()});
        m.setRow(1, {0.0, 0.0, 0.0, offset.dy()});
        return m;
    }


    // TODO 待替换为 foundation\debug.dart中的 debugFormatDouble
    std::string debugFormatDouble(double value) {
        std::ostringstream oss;
        oss << std::fixed << std::setprecision(2) << value;
        return oss.str();
    }

    /// Returns a list of strings representing the given transform in a format
    /// useful for [TransformProperty].
    ///
    /// If the argument is null, returns a list with the single string "null".
    std::vector<std::string> debugDescribeTransform(const Matrix4 *transform) {
        std::vector<std::string> result;

        if (transform == nullptr) {
            result.push_back("null");
            return result;
        }

        for (int row = 0; row < 4; ++row) {
            std::ostringstream rowStream;
            rowStream << "[" << row << "] ";
            for (int col = 0; col < 4; ++col) {
                if (col > 0) {
                    rowStream << ",";
                }
                rowStream << debugFormatDouble(transform->entry(row, col));
            }
            result.push_back(rowStream.str());
        }

        return result;
    }

    std::string valueToStringWithLineBreak(const Matrix4 *transform) {
        std::vector<std::string> rows = debugDescribeTransform(transform);
        std::ostringstream resultStream;
        for (const auto& row : rows) {
            resultStream << row << "\n";
        }
        std::string result = resultStream.str();
        if (!result.empty() && result.back() == '\n') {
            result.pop_back();
        }
        return result;
    }

    std::string TransformProperty::valueToString(std::optional<TextTreeConfiguration> parentConfiguration) {
        Matrix4 value = getValue();
        if (parentConfiguration && !parentConfiguration->lineBreakProperties) {
            std::vector<std::string> values;
            for (int row = 0; row < 4; ++row) {
                std::ostringstream rowStream;
                for (int col = 0; col < 4; ++col) {
                    if (col > 0) {
                        rowStream << ",";
                    }
                    rowStream << debugFormatDouble(value.entry(row, col));
                }
                values.push_back(rowStream.str());
            }
            std::ostringstream result;
            result << "[";
            for (size_t i = 0; i < values.size(); ++i) {
                result << values[i];
                if (i < values.size() - 1) {
                    result << "; ";
                }
            }
            result << "]";
            return result.str();
        }
        return valueToStringWithLineBreak(&value);
    }
}

#ifndef FLUTTER_LIB_BASE_MATRIX4_H_
#define FLUTTER_LIB_BASE_MATRIX4_H_
#include <array>
#include <cmath>
#include <cassert>
#include <iostream>
#include <optional>

namespace keels {
class Vector3 {
public:
    // Constructors
    Vector3() : x(0.0), y(0.0), z(0.0) {}
    Vector3(double x, double y, double z) : x(x), y(y), z(z) {}

    // Copy constructor
    Vector3(const Vector3& other) : x(other.x), y(other.y), z(other.z) {}

    // Assignment operator
    Vector3& operator=(const Vector3& other) {
        if (this != &other) {
            x = other.x;
            y = other.y;
            z = other.z;
        }
        return *this;
    }

    // Addition
    Vector3 operator+(const Vector3& other) const {
        return Vector3(x + other.x, y + other.y, z + other.z);
    }

    // Subtraction
    Vector3 operator-(const Vector3& other) const {
        return Vector3(x - other.x, y - other.y, z - other.z);
    }

    // Scalar multiplication
    Vector3 operator*(double scalar) const {
        return Vector3(x * scalar, y * scalar, z * scalar);
    }

    // Dot product
    double dot(const Vector3& other) const {
        return x * other.x + y * other.y + z * other.z;
    }

    // Cross product
    Vector3 cross(const Vector3& other) const {
        return Vector3(
            y * other.z - z * other.y,
            z * other.x - x * other.z,
            x * other.y - y * other.x
        );
    }

    // Magnitude (length) of the vector
    double magnitude() const {
        return std::sqrt(x * x + y * y + z * z);
    }

    // Normalize the vector (make it unit length)
    Vector3 normalized() const {
        double mag = magnitude();
        if (mag == 0.0) {
            return Vector3(0.0, 0.0, 0.0);
        }
        return Vector3(x / mag, y / mag, z / mag);
    }

    // Print the vector (for debugging purposes)
    void print() const {
        std::cout << "Vector3(" << x << ", " << y << ", " << z << ")" << std::endl;
    }

    // Public members for direct access (can be made private with getters/setters if needed)
    double x, y, z;
};

class Matrix4 {
public:
    Matrix4() {
        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) {
                if (i == j) {
                    data[i][j] = 1.0;
                } else {
                    data[i][j] = 0.0;
                }
            }
        }
    }

    Matrix4(const std::array<std::array<double, 4>, 4>& values) {
        data = values;
    }

    Matrix4(const Matrix4& other) {
        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) {
                data[i][j] = other.data[i][j];
            }
        }
    }

    Matrix4& operator=(const Matrix4& other) {
        if (this != &other) {
            for (int i = 0; i < 4; ++i) {
                for (int j = 0; j < 4; ++j) {
                    data[i][j] = other.data[i][j];
                }
            }
        }
        return *this;
    }

    bool operator==(const Matrix4& other) const {
        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) {
                if (std::abs(data[i][j] - other.data[i][j]) > epsilon) {
                    return false;
                }
            }
        }
        return true;
    }

    bool operator!=(const Matrix4& other) const {
        return !(*this == other);
    }

    Matrix4 operator*(const Matrix4& other) const {
        std::array<std::array<double, 4>, 4> result;
        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) {
                result[i][j] = 0.0;
                for (int k = 0; k < 4; ++k) {
                    result[i][j] += data[i][k] * other.data[k][j];
                }
            }
        }
        return Matrix4(result);
    }

    static Matrix4 translationValues(double x, double y, double z) {
        Matrix4 m = identity();
        m.data[0][3] = x;
        m.data[1][3] = y;
        m.data[2][3] = z;
        return m;
    }

    static Matrix4 rotationZ(double radians) {
        Matrix4 m = zero();
        m.data[3][3] = 1.0;
        m.setRotationZ(radians);
        return m;
    }

    static Matrix4 diagonal3Values(double x, double y, double z) {
        Matrix4 m = zero();
        m.data[0][0] = x;
        m.data[1][1] = y;
        m.data[2][2] = z;
        m.data[3][3] = 1.0;
        return m;
    }

    void setRotationZ(double radians) {
        double c = std::cos(radians);
        double s = std::sin(radians);
        data[0][0] = c;
        data[0][1] = -s;
        data[0][2] = 0.0;
        data[0][3] = 0.0;
        data[1][0] = s;
        data[1][1] = c;
        data[1][2] = 0.0;
        data[1][3] = 0.0;
        data[2][0] = 0.0;
        data[2][1] = 0.0;
        data[2][2] = 1.0;
        data[2][3] = 0.0;
    }

    std::array<double, 4> transform(const std::array<double, 4>& vector) const {
        std::array<double, 4> result;
        for (int i = 0; i < 4; ++i) {
            result[i] = 0.0;
            for (int j = 0; j < 4; ++j) {
                result[i] += data[i][j] * vector[j];
            }
        }
        return result;
    }

    // TODO: Scale this matrix by a [Vector3], [Vector4], or x,y,z !!!
    void scale(double x, std::optional<double> y = std::nullopt, std::optional<double> z = std::nullopt) {
        Matrix4 scaleMatrix;
        scaleMatrix.data[0][0] = x;
        scaleMatrix.data[1][1] = y == std::nullopt ? x : y.value();
        scaleMatrix.data[2][2] = z == std::nullopt ? x : z.value();
        *this = multiply(scaleMatrix);
    }

    void translate(double x, double y = 0.0, double z = 0.0) {
        Matrix4 translateMatrix;
        translateMatrix.data[0][3] = x;
        translateMatrix.data[1][3] = y;
        translateMatrix.data[2][3] = z;
        *this = multiply(translateMatrix);
    }

    void leftTranslate(double x, double y, double z) {
        Matrix4 translateMatrix;
        translateMatrix.data[0][3] = x;
        translateMatrix.data[1][3] = y;
        translateMatrix.data[2][3] = z;
        *this = translateMatrix.multiply(*this);
    }

    Matrix4 multiply(const Matrix4& other) const {
        Matrix4 result;
        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) {
                result.data[i][j] = 0.0;
                for (int k = 0; k < 4; ++k) {
                    result.data[i][j] += data[i][k] * other.data[k][j];
                }
            }
        }
        return result;
    }

    void decompose(std::array<double, 3>& translation, std::array<double, 4>& rotation, std::array<double, 3>& scale) const {
        translation[0] = data[0][3];
        translation[1] = data[1][3];
        translation[2] = data[2][3];

        scale[0] = std::sqrt(data[0][0] * data[0][0] + data[1][0] * data[1][0] + data[2][0] * data[2][0]);
        scale[1] = std::sqrt(data[0][1] * data[0][1] + data[1][1] * data[1][1] + data[2][1] * data[2][1]);
        scale[2] = std::sqrt(data[0][2] * data[0][2] + data[1][2] * data[1][2] + data[2][2] * data[2][2]);

        double trace = data[0][0] + data[1][1] + data[2][2];
        if (trace > 0) {
            double s = 0.5 / std::sqrt(trace + 1.0);
            rotation[0] = 0.25 / s;
            rotation[1] = (data[2][1] - data[1][2]) * s;
            rotation[2] = (data[0][2] - data[2][0]) * s;
            rotation[3] = (data[1][0] - data[0][1]) * s;
        } else if ((data[0][0] > data[1][1]) && (data[0][0] > data[2][2])) {
            double s = 2.0 * std::sqrt(1.0 + data[0][0] - data[1][1] - data[2][2]);
            rotation[0] = (data[2][1] - data[1][2]) / s;
            rotation[1] = 0.25 * s;
            rotation[2] = (data[0][1] + data[1][0]) / s;
            rotation[3] = (data[0][2] + data[2][0]) / s;
        } else if (data[1][1] > data[2][2]) {
            double s = 2.0 * std::sqrt(1.0 + data[1][1] - data[0][0] - data[2][2]);
            rotation[0] = (data[0][2] - data[2][0]) / s;
            rotation[1] = (data[0][1] + data[1][0]) / s;
            rotation[2] = 0.25 * s;
            rotation[3] = (data[1][2] + data[2][1]) / s;
        } else {
            double s = 2.0 * std::sqrt(1.0 + data[2][2] - data[0][0] - data[1][1]);
            rotation[0] = (data[1][0] - data[0][1]) / s;
            rotation[1] = (data[0][2] + data[2][0]) / s;
            rotation[2] = (data[1][2] + data[2][1]) / s;
            rotation[3] = 0.25 * s;
        }
    }

    void setZero() {
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 4; j++) {
                data[i][j] = 0;
            }
        }
    }

    Matrix4 clone() const {
        return *this;
    }

    Matrix4& setColumn(int columnIndex, const std::array<double, 4>& columnValues) {
        if (columnIndex >= 0 && columnIndex < 4) {
            for (int i = 0; i < 4; ++i) {
                data[i][columnIndex] = columnValues[i];
            }
        }
        return *this;
    }

    Matrix4& setRow(int rowIndex, const std::array<double, 4>& rowValues) {
        if (rowIndex >= 0 && rowIndex < 4) {
            for (int j = 0; j < 4; ++j) {
                data[rowIndex][j] = rowValues[j];
            }
        }
        return *this;
    }

    // Perspective transformation (example implementation)
    Vector3 perspectiveTransform(const Vector3& v) const {
        auto w_ = 1.0 / (data[3][0] * v.x + data[3][1] * v.y + data[3][2] * v.z + data[3][3]);
        auto x_ = w_ * (data[0][0] * v.x + data[0][1] * v.y + data[0][2] * v.z + data[0][3]);
        auto y_ = w_ * (data[1][0] * v.x + data[1][1] * v.y + data[1][2] * v.z + data[1][3]);
        auto z_ = w_ * (data[2][0] * v.x + data[2][1] * v.y + data[2][2] * v.z + data[2][3]);
        return Vector3(x_, y_, z_);
    }

    bool isZero() {
        for (const auto& row: data) {
            for (const auto& element: row) {
                if (element != 0) {
                    return false;
                    break;
                }
            }
        }
        return true;
    }

    static Matrix4 zero() {
        std::array<std::array<double, 4>, 4> zeroMatrix = {{
            {0.0, 0.0, 0.0, 0.0},
            {0.0, 0.0, 0.0, 0.0},
            {0.0, 0.0, 0.0, 0.0},
            {0.0, 0.0, 0.0, 0.0}
        }};
        return Matrix4(zeroMatrix);
    }

    static Matrix4 identity() {
        std::array<std::array<double, 4>, 4> identityMatrix = {{
            {1.0, 0.0, 0.0, 0.0},
            {0.0, 1.0, 0.0, 0.0},
            {0.0, 0.0, 1.0, 0.0},
            {0.0, 0.0, 0.0, 1.0}
        }};
        return Matrix4(identityMatrix);
    }

    // dfx
    void print() const {
        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) {
                std::cout << data[i][j] << " ";
            }
            std::cout << std::endl;
        }
    }

    using iterator = std::array<double, 4>::iterator;
    using const_iterator = std::array<double, 4>::const_iterator;
    iterator begin() { return data[0].begin(); }
    iterator end() { return data[3].end(); }
    const_iterator begin() const { return data[0].begin(); }
    const_iterator end() const { return data[3].end(); }
    std::array<double, 4>& operator[](int64_t index) {
      if (index >= 4) {
        // throw std::out_of_range("Index out of range");
      }
      return data[index];
    }
    const std::array<double, 4>& operator[](int64_t index) const {
      if (index >= 4) {
        // throw std::out_of_range("Index out of range");
      }
      return data[index];
    }

    int getDimension() const {
        return 4;
    }

    double entry(int row, int col) const {
        assert(row >= 0 && row < getDimension());
        assert(col >= 0 && col < getDimension());
        return data[row][col];
    }

    void setEntry(int row, int col, double v) {
        assert(row >= 0 && row < getDimension());
        assert(col >= 0 && col < getDimension());
        data[row][col] = v;
    }

    const std::array<std::array<double, 4>, 4>& getStorage() const {
        return data;
    }

    // [TODO] useless after data's type changed to 1*16 array
    std::vector<double> getStorageToList() const {
        return std::vector<double>{
            data[0][0], data[0][1], data[0][2], data[0][3],
            data[1][0], data[1][1], data[1][2], data[1][3],
            data[2][0], data[2][1], data[2][2], data[2][3],
            data[3][0], data[3][1], data[3][2], data[3][3],
        };
    }

    void setFrom(const Matrix4& other) {
        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) {
                data[i][j] = other.data[i][j];
            }
        }
    }

    static Matrix4 copy(const Matrix4& other) {
        Matrix4 result;
        result.setFrom(other);
        return result;
    }

    double invert() {
        return copyInverse(*this);
    }

    double copyInverse(const Matrix4& arg) {
        const auto& argData = arg.data;
        const double a00 = argData[0][0], a01 = argData[0][1], a02 = argData[0][2], a03 = argData[0][3];
        const double a10 = argData[1][0], a11 = argData[1][1], a12 = argData[1][2], a13 = argData[1][3];
        const double a20 = argData[2][0], a21 = argData[2][1], a22 = argData[2][2], a23 = argData[2][3];
        const double a30 = argData[3][0], a31 = argData[3][1], a32 = argData[3][2], a33 = argData[3][3];

        const double b00 = a00 * a11 - a01 * a10;
        const double b01 = a00 * a12 - a02 * a10;
        const double b02 = a00 * a13 - a03 * a10;
        const double b03 = a01 * a12 - a02 * a11;
        const double b04 = a01 * a13 - a03 * a11;
        const double b05 = a02 * a13 - a03 * a12;
        const double b06 = a20 * a31 - a21 * a30;
        const double b07 = a20 * a32 - a22 * a30;
        const double b08 = a20 * a33 - a23 * a30;
        const double b09 = a21 * a32 - a22 * a31;
        const double b10 = a21 * a33 - a23 * a31;
        const double b11 = a22 * a33 - a23 * a32;

        const double det = b00 * b11 - b01 * b10 + b02 * b09 + b03 * b08 - b04 * b07 + b05 * b06;
        if (det == 0.0) {
            setFrom(arg);
            return 0.0;
        }

        const double invDet = 1.0 / det;
        data[0][0] = (a11 * b11 - a12 * b10 + a13 * b09) * invDet;
        data[0][1] = (-a01 * b11 + a02 * b10 - a03 * b09) * invDet;
        data[0][2] = (a31 * b05 - a32 * b04 + a33 * b03) * invDet;
        data[0][3] = (-a21 * b05 + a22 * b04 - a23 * b03) * invDet;
        data[1][0] = (-a10 * b11 + a12 * b08 - a13 * b07) * invDet;
        data[1][1] = (a00 * b11 - a02 * b08 + a03 * b07) * invDet;
        data[1][2] = (-a30 * b05 + a32 * b02 - a33 * b01) * invDet;
        data[1][3] = (a20 * b05 - a22 * b02 + a23 * b01) * invDet;
        data[2][0] = (a10 * b10 - a11 * b08 + a13 * b06) * invDet;
        data[2][1] = (-a00 * b10 + a01 * b08 - a03 * b06) * invDet;
        data[2][2] = (a30 * b04 - a31 * b02 + a33 * b00) * invDet;
        data[2][3] = (-a20 * b04 + a21 * b02 - a23 * b00) * invDet;
        data[3][0] = (-a10 * b09 + a11 * b07 - a12 * b06) * invDet;
        data[3][1] = (a00 * b09 - a01 * b07 + a02 * b06) * invDet;
        data[3][2] = (-a30 * b03 + a31 * b01 - a32 * b00) * invDet;
        data[3][3] = (a20 * b03 - a21 * b01 + a22 * b00) * invDet;

        return det;
    }

    void setRotationY(double radians) {
        double c = cos(radians);
        double s = sin(radians);

        data[0][0] = c;
        data[1][0] = 0.0;
        data[2][0] = -s;
        data[3][0] = 0.0;

        data[0][1] = 0.0;
        data[1][1] = 1.0;
        data[2][1] = 0.0;
        data[3][1] = 0.0;

        data[0][2] = s;
        data[1][2] = 0.0;
        data[2][2] = c;
        data[3][2] = 0.0;
    }

    void setRotationX(double radians) {
        double c = cos(radians);
        double s = sin(radians);

        data[0][0] = 1.0;
        data[1][0] = 0.0;
        data[2][0] = 0.0;
        data[3][0] = 0.0;

        data[0][1] = 0.0;
        data[1][1] = c;
        data[2][1] = s;
        data[3][1] = 0.0;

        data[0][2] = 0.0;
        data[1][2] = -s;
        data[2][2] = c;
        data[3][2] = 0.0;
    }

    static Matrix4 rotationY(double radians) {
        Matrix4 m = zero();
        m.data[3][3] = 1.0;
        m.setRotationY(radians);
        return m;
    }

    static Matrix4 rotationX(double radians) {
        Matrix4 m = zero();
        m.data[3][3] = 1.0;
        m.setRotationX(radians);
        return m;
    }

    void rotateZ(double angle) {
        const double cosAngle = std::cos(angle);
        const double sinAngle = std::sin(angle);
    
        const double t1 = data[0][0] * cosAngle + data[0][1] * sinAngle;
        const double t2 = data[1][0] * cosAngle + data[1][1] * sinAngle;
        const double t3 = data[2][0] * cosAngle + data[2][1] * sinAngle;
        const double t4 = data[3][0] * cosAngle + data[3][1] * sinAngle;
    
        const double t5 = data[0][0] * -sinAngle + data[0][1] * cosAngle;
        const double t6 = data[1][0] * -sinAngle + data[1][1] * cosAngle;
        const double t7 = data[2][0] * -sinAngle + data[2][1] * cosAngle;
        const double t8 = data[2][0] * -sinAngle + data[3][1] * cosAngle;
    
        data[0][0] = t1;
        data[1][0] = t2;
        data[2][0] = t3;
        data[3][0] = t4;
        data[0][1] = t5;
        data[1][1] = t6;
        data[2][1] = t7;
        data[3][1] = t8;
    }

    void rotateX(double angle) {
        const double cosAngle = std::cos(angle);
        const double sinAngle = std::sin(angle);
        double t1 = data[0][1] * cosAngle + data[0][2] * sinAngle;
        double t2 = data[1][1] * cosAngle + data[1][2] * sinAngle;
        double t3 = data[2][1] * cosAngle + data[2][2] * sinAngle;
        double t4 = data[3][1] * cosAngle + data[3][2] * sinAngle;
        double t5 = data[0][1] * -sinAngle + data[0][2] * cosAngle;
        double t6 = data[1][1] * -sinAngle + data[1][2] * cosAngle;
        double t7 = data[2][1] * -sinAngle + data[2][2] * cosAngle;
        double t8 = data[3][1] * -sinAngle + data[3][2] * cosAngle;

        data[0][1] = t1;
        data[1][1] = t2;
        data[2][1] = t3;
        data[3][1] = t4;
        data[0][2] = t5;
        data[1][2] = t6;
        data[2][2] = t7;
        data[3][2] = t8;
    }

    static std::optional<Matrix4> tryInvert(const Matrix4& other){
        Matrix4 m = zero();
        double determinant = m.copyInverse(other);
        if(determinant == 0.0){
            return std::nullopt;
        }
        return m;
    }
private:
    std::array<std::array<double, 4>, 4> data; // [TODO] optimize with an 1*16 array
    const double epsilon{1e-6};
};
} // namespace keels

#endif // FLUTTER_LIB_BASE_MATRIX4_H_
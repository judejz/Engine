#pragma once
#include <array>
#include <cmath>

#include <cmath>
#include <iostream>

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
    // 构造函数，初始化为单位矩阵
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

    // 构造函数，使用给定的值初始化矩阵
    Matrix4(const std::array<std::array<double, 4>, 4>& values) {
        data = values;
    }

   // 拷贝构造函数
    Matrix4(const Matrix4& other) {
        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) {
                data[i][j] = other.data[i][j];
            }
        }
    }

    // 赋值操作符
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

    // 矩阵乘法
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

    // 变换4D向量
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

    // 缩放矩阵
    void scale(double x, double y, double z) {
        Matrix4 scaleMatrix;
        scaleMatrix.data[0][0] = x;
        scaleMatrix.data[1][1] = y;
        scaleMatrix.data[2][2] = z;
        std::cout << "scaleMatrix: " << std::endl;
        // 将当前矩阵与缩放矩阵相乘
        *this = multiply(scaleMatrix);
        std::cout << "result: " << std::endl;
        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) {
                std::cout << data[i][j] << " ";
            }
            std::cout << std::endl;
        }
    }

    // 平移矩阵
    void translate(double x, double y, double z) {
        Matrix4 translateMatrix;
        translateMatrix.data[0][3] = x;
        translateMatrix.data[1][3] = y;
        translateMatrix.data[2][3] = z;

        // 将当前矩阵与平移矩阵相乘
        *this = multiply(translateMatrix);
    }

    // 左乘平移矩阵
    void leftTranslate(double x, double y, double z) {
        // 创建平移矩阵
        Matrix4 translateMatrix;
        translateMatrix.data[0][3] = x;
        translateMatrix.data[1][3] = y;
        translateMatrix.data[2][3] = z;

        // 将平移矩阵左乘到当前矩阵
        *this = translateMatrix.multiply(*this);
    }

    // 矩阵乘法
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
        std::cout << "result: " << std::endl;
        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) {
                std::cout << result.data[i][j] << " ";
            }
            std::cout << std::endl;
        }
        return result;
    }

    // 分解矩阵为平移、旋转和缩放分量
    void decompose(std::array<double, 3>& translation, std::array<double, 4>& rotation, std::array<double, 3>& scale) const {
        // 提取平移分量
        translation[0] = data[0][3];
        translation[1] = data[1][3];
        translation[2] = data[2][3];

        // 提取缩放分量
        scale[0] = std::sqrt(data[0][0] * data[0][0] + data[1][0] * data[1][0] + data[2][0] * data[2][0]);
        scale[1] = std::sqrt(data[0][1] * data[0][1] + data[1][1] * data[1][1] + data[2][1] * data[2][1]);
        scale[2] = std::sqrt(data[0][2] * data[0][2] + data[1][2] * data[1][2] + data[2][2] * data[2][2]);

        // 提取旋转分量（四元数）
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

    // 克隆方法
    Matrix4 clone() const {
        return *this;  // 返回当前对象的副本
    }

    // 设置矩阵的某一列
    Matrix4& setColumn(int columnIndex, const std::array<double, 4>& columnValues) {
        if (columnIndex >= 0 && columnIndex < 4) {
            for (int i = 0; i < 4; ++i) {
                data[i][columnIndex] = columnValues[i];
            }
        }
        return *this;
    }

    // 设置矩阵的某一行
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
        // Example transformation: scale by 2 in x, y, z
        return Vector3(v.x * 2, v.y * 2, v.z * 2);
    }

    // 打印矩阵
    // void print() const {
    //     for (int i = 0; i < 4; ++i) {
    //         for (int j = 0; j < 4; ++j) {
    //             std::cout << data[i][j] << " ";
    //         }
    //         std::cout << std::endl;
    //     }
    // }
    static Matrix4 identity() {
        std::array<std::array<double, 4>, 4> identityMatrix = {{
            {1.0, 0.0, 0.0, 0.0},
            {0.0, 1.0, 0.0, 0.0},
            {0.0, 0.0, 1.0, 0.0},
            {0.0, 0.0, 0.0, 1.0}
        }};
        return Matrix4(identityMatrix);
    }

private:
    std::array<std::array<double, 4>, 4> data;
};
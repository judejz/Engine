// offset.h
#pragma once

#include <cmath>      // 用于 sqrt
#include <iomanip>    // 用于 std::setprecision
#include <sstream>    // 用于 std::stringstream
#include <string>     // 用于 std::string

namespace flutter {

class Offset {
public:
    // 默认构造函数，初始化为 (0, 0)
    Offset() : x_(0.0), y_(0.0) {}

    // 带参数的构造函数，初始化 x 和 y
    Offset(double x, double y) : x_(x), y_(y) {}

    // 重置为 (0, 0)
    void Reset() {
        x_ = 0.0;
        y_ = 0.0;
    }

    // 获取 x 坐标
    double GetX() const { return x_; }

    // 获取 y 坐标
    double GetY() const { return y_; }

    // 设置 x 坐标
    void SetX(double x) { x_ = x; }

    // 设置 y 坐标
    void SetY(double y) { y_ = y; }

    // 增加 x 坐标
    void AddX(double x) { x_ += x; }

    // 增加 y 坐标
    void AddY(double y) { y_ += y; }

    // 计算到另一个点的距离
    double GetDistance(const Offset& other) const {
        double dx = x_ - other.x_;
        double dy = y_ - other.y_;
        return std::sqrt(dx * dx + dy * dy);
    }

    double GetDistance() const {
        return std::sqrt(x_ * x_ + y_ * y_);
    }

    // 重载加法运算符
    Offset operator+(const Offset& other) const {
        return Offset(x_ + other.x_, y_ + other.y_);
    }

    // 重载负号运算符
    Offset operator-() const {
        return Offset(-x_, -y_);
    }

    // 重载减法运算符
    Offset operator-(const Offset& other) const {
        return Offset(x_ - other.x_, y_ - other.y_);
    }

    // 重载乘法运算符（标量乘法）
    Offset operator*(double value) const {
        return Offset(x_ * value, y_ * value);
    }

    // 重载除法运算符（标量除法）
    Offset operator/(double value) const {
        if (NearZero(value)) {
            return Offset();
        }
        return Offset(x_ / value, y_ / value);
    }

    // 重载 += 运算符
    Offset& operator+=(const Offset& other) {
        x_ += other.x_;
        y_ += other.y_;
        return *this;
    }

    // 重载 -= 运算符
    Offset& operator-=(const Offset& other) {
        x_ -= other.x_;
        y_ -= other.y_;
        return *this;
    }

    // 重载相等运算符
    bool operator==(const Offset& other) const {
        return NearEqual(x_, other.x_) && NearEqual(y_, other.y_);
    }

    // 重载不等运算符
    bool operator!=(const Offset& other) const {
        return !(*this == other);
    }

    // 判断是否为非负坐标
    bool NonNegative() const {
        return x_ >= 0.0 && y_ >= 0.0;
    }

    // 判断是否为负坐标
    bool IsNegative() const {
        return x_ < 0.0 && y_ < 0.0;
    }

    // 判断是否为 (0, 0)
    bool NonOffset() const {
        return NearZero(x_) && NearZero(y_);
    }

    // 转换为字符串
    std::string toString() const {
        static const int32_t precision = 2;
        std::stringstream ss;
        ss << "Offset (" << std::fixed << std::setprecision(precision) << x_ << ", " << y_ << ")";
        return ss.str();
    }

    double DistanceSquared() const {
        return x_ * x_ + y_ * y_;
    }

    int hashCode() const {
        return std::hash<double>{}(x_) ^ std::hash<double>{}(y_);
    }

    static Offset Zero() {
        return Offset(0, 0);
    }

private:
    // 判断两个浮点数是否近似相等
    static bool NearEqual(double a, double b, double epsilon = 1e-6) {
        return std::fabs(a - b) < epsilon;
    }

    // 判断浮点数是否近似为零
    static bool NearZero(double value, double epsilon = 1e-6) {
        return std::fabs(value) < epsilon;
    }

    double x_;  // x 坐标
    double y_;  // y 坐标
};

} // namespace flutter
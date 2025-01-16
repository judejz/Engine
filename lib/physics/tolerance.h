#ifndef TOLERANCE_H
#define TOLERANCE_H

#include <string>

class Tolerance {
public:
    // 默认构造函数，使用默认的 epsilon 值
    Tolerance(double distance = kEpsilonDefault, double time = kEpsilonDefault, double velocity = kEpsilonDefault);

    // 默认的 Tolerance 对象
    static const Tolerance kDefaultTolerance;

    // 获取距离容差
    double getDistance() const;

    // 获取时间容差
    double getTime() const;

    // 获取速度容差
    double getVelocity() const;

    // 转换为字符串表示
    std::string toString() const;

private:
    static const double kEpsilonDefault;

    double distance_;
    double time_;
    double velocity_;
};

#endif // TOLERANCE_H
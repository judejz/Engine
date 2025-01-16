#include "tolerance.h"
#include <sstream>

// 默认的 epsilon 值
const double Tolerance::kEpsilonDefault = 1e-3;

// 默认的 Tolerance 对象
const Tolerance Tolerance::kDefaultTolerance = Tolerance();

// 构造函数
Tolerance::Tolerance(double distance, double time, double velocity)
    : distance_(distance), time_(time), velocity_(velocity) {}

// 获取距离容差
double Tolerance::getDistance() const {
    return distance_;
}

// 获取时间容差
double Tolerance::getTime() const {
    return time_;
}

// 获取速度容差
double Tolerance::getVelocity() const {
    return velocity_;
}

// 转换为字符串表示
std::string Tolerance::toString() const {
    std::ostringstream oss;
    oss << "Tolerance(distance: ±" << distance_ << ", time: ±" << time_ << ", velocity: ±" << velocity_ << ")";
    return oss.str();
}
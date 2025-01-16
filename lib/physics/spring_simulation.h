#ifndef SPRING_SIMULATION_H
#define SPRING_SIMULATION_H

#include <string>
#include <cmath>
#include "tolerance.h"

// 弹簧描述类
class SpringDescription {
public:
    // 构造函数，给定质量、刚度和阻尼系数
    SpringDescription(double mass, double stiffness, double damping);

    // 构造函数，给定质量、刚度和阻尼比
    static SpringDescription withDampingRatio(double mass, double stiffness, double ratio = 1.0);

    // 获取质量
    double getMass() const;

    // 获取刚度
    double getStiffness() const;

    // 获取阻尼系数
    double getDamping() const;

    // 转换为字符串表示
    std::string toString() const;

private:
    double mass_;
    double stiffness_;
    double damping_;
};

// 弹簧类型枚举
enum class SpringType {
    criticallyDamped,
    underDamped,
    overDamped
};
#endif // SPRING_SIMULATION_H
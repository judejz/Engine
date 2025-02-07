#ifndef WEAK_H
#define WEAK_H

#include <string>

namespace keels {
// TODO 临时模拟 Dart 的 Expando 类，后续替换为lib\core\weak.dart
template <typename T>
class Expando {
private:
    // 声明了 private 的成员函数和变量，在 .cc 文件中实现
    class Impl;
    Impl* impl; // 用于实际存储数据的指针

public:
    // 可选的名称，用于调试或区分多个 Expando
    std::string name;

    // 构造函数，接受一个可选的名称
    Expando(const std::string& name = "");

    // 析构函数
    ~Expando();

    // 获取附加的数据，如果没有则返回默认值
    T* operator[](void* object);

    // toString 方法：返回 Expando 的名称
    std::string toString() const;
};
}

#endif // WEAK_H
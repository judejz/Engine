#ifndef WEAK_H
#define WEAK_H

#include <string>

namespace keels {
// TODO 临时模拟 Dart 的 Expando 类，后续替换为lib\core\weak.dart
template <typename T>
class Expando {
private:
    class Impl;
    Impl* impl;

public:
    std::string name;

    Expando(const std::string& name = "");

    ~Expando();

    T* operator[](void* object);

    std::string toString() const;
};
}

#endif // WEAK_H
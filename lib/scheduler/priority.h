#include <iostream>
#include <algorithm> // std::abs

namespace keels {

class Priority {
public:
    // 构造函数是私有的，防止外部直接实例化
    explicit Priority(int value) : _value(value) {}

    // 返回当前 Priority 的值
    int value() const {
        return _value;
    }

    // 相关优先级相加的操作符重载
    Priority operator+(int offset) const {
        if (std::abs(offset) > kMaxOffset) {
            // 限制输入的偏移值
            offset = kMaxOffset * (offset > 0 ? 1 : -1);
        }
        return Priority(_value + offset);
    }
    Priority operator-(int offset) const {
        return *this + (-offset);
    }
    // 静态常量实例，表示不同的优先级
    static const Priority idle;
    static const Priority animation;
    static const Priority touch;
    static constexpr int kMaxOffset = 10000;

private:
    int _value;
};

// 定义静态常量
const Priority Priority::idle(0);
const Priority Priority::animation(100000);
const Priority Priority::touch(200000);
}   // namespace keels
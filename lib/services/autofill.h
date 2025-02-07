#ifndef AUTOFILL_H
#define AUTOFILL_H
#include <string>

namespace keels {
class AutofillConfiguration {
public:
    // 公有静态方法，创建 AutofillConfiguration 实例
    static AutofillConfiguration create(const std::string& uniqueIdentifier);

    // 禁止拷贝和赋值
    AutofillConfiguration(const AutofillConfiguration&) = delete;
    AutofillConfiguration& operator=(const AutofillConfiguration&) = delete;

    // 提供只读访问方法
    bool isEnabled() const;
    const std::string& getUniqueIdentifier() const;

private:
    // 私有构造函数，禁止外部实例化
    AutofillConfiguration(bool enabled, const std::string& uniqueIdentifier);

    const bool enabled_;
    const std::string uniqueIdentifier_;
};
}
#endif // AUTOFILL_H
#include "autofill.h"

namespace keels {
// 公有静态方法，创建 AutofillConfiguration 实例
AutofillConfiguration AutofillConfiguration::create(const std::string& uniqueIdentifier) {
    return AutofillConfiguration(true, uniqueIdentifier); // 默认启用
}

// 提供只读访问方法
bool AutofillConfiguration::isEnabled() const {
    return enabled_;
}

const std::string& AutofillConfiguration::getUniqueIdentifier() const {
    return uniqueIdentifier_;
}

// 私有构造函数
AutofillConfiguration::AutofillConfiguration(bool enabled, const std::string& uniqueIdentifier)
    : enabled_(enabled), uniqueIdentifier_(uniqueIdentifier) {}
}
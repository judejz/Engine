#include "message_codec.h"
#include <future>

namespace keels {
// 构造函数实现
MethodCall::MethodCall(const std::string& method, const std::any& arguments)
    : method(method), arguments(arguments) {}
}
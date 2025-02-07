#include "message_codec.h"
#include <future>

namespace keels {
MethodCall::MethodCall(const std::string& method, const std::any& arguments)
    : method(method), arguments(arguments) {}
}
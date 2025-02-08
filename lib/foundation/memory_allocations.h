#ifndef MEMORY_ALLOCATIONS_H
#define MEMORY_ALLOCATIONS_H

#include <optional>
#include <string>
#include <vector>
#include <functional>
#include <any>
#include "constants.h"

namespace keels {
// 模拟 Dart 中的 bool.fromEnvironment
const bool kMemoryAllocations = []() {
    const char* env = std::getenv("flutter.memory_allocations");
    return env && std::string(env) == "true";
}();

const bool kFlutterMemoryAllocationsEnabled = kMemoryAllocations || kDebugMode;

class ObjectEvent {
public:
    ObjectEvent(const std::any& object) : object_(object){};
    
    virtual ~ObjectEvent() = default;

    const std::any object_;
};

using ObjectEventListener = std::function<void(const ObjectEvent&)>;

class ObjectCreated : public ObjectEvent {
public:
    ObjectCreated(const std::string& library, const std::string& className, const std::any& object):
        ObjectEvent(object), library_(library), className_(className) {};
    
    const std::string library_;

    const std::string className_;
};

class FlutterMemoryAllocations {
public:
    static FlutterMemoryAllocations& Instance(){
        static FlutterMemoryAllocations instance;
        return instance;
    } ;

    bool HasListeners() const;

    void DispatchObjectEvent(const ObjectEvent& event);

    void DispatchObjectCreated(const std::string& library, const std::string& className, const std::any& object);

private:
    FlutterMemoryAllocations() = default;

    // 禁止拷贝构造函数和赋值运算符
    FlutterMemoryAllocations(const FlutterMemoryAllocations&) = delete;
    
    FlutterMemoryAllocations& operator=(const FlutterMemoryAllocations&) = delete;

    std::optional<std::vector<std::optional<ObjectEventListener>>> listeners_;

    bool listenersContainNulls_ = false;
};
} // namespace keels

#endif // MEMORY_ALLOCATIONS_H
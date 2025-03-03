#ifndef FLUTTER_LIB_FOUNDATION_OBJECT_H_
#define FLUTTER_LIB_FOUNDATION_OBJECT_H_

#include <string>
#include <memory>

namespace keels {
    // TODO not support RTTI, class should implement getType() func
    template <typename T>
    std::string objectRuntimeType(const std::shared_ptr<T>& object, const std::string& optimizedValue) {
        if (!object) {
            return optimizedValue;
        }
        std::string result = optimizedValue;
        assert([&](){
            result = object->getType();
            return true;
        }());
        return result;
    }
} // namespace keels
#endif // FLUTTER_LIB_FOUNDATION_OBJECT_H_
#include "stack_frame.h"
#include <iostream>
#include <functional>

namespace keels {
    StackFrame::StackFrame(
        int number,
        int column,
        int line,
        const std::string& packageScheme,
        const std::string& package,
        const std::string& packagePath,
        const std::string& className,
        const std::string& method,
        bool isConstructor,
        const std::string& source
    ) : number_(number),
        column_(column),
        line_(line),
        packageScheme_(std::move(packageScheme)),
        package_(std::move(package)),
        packagePath_(std::move(packagePath)),
        className_(std::move(className)),
        method_(std::move(method)),
        isConstructor_(isConstructor),
        source_(std::move(source)) {}

    // Hash function implementation
    size_t StackFrame::Hash() const {
        return std::hash<int>{}(number_) ^
               std::hash<std::string>{}(package_) ^
               std::hash<int>{}(line_) ^
               std::hash<int>{}(column_) ^
               std::hash<std::string>{}(className_) ^
               std::hash<std::string>{}(method_) ^
               std::hash<std::string>{}(source_);
    }

    std::string StackFrame::ToString() const {
        return "StackFrame(#" + std::to_string(number_) + ", " +
               packageScheme_ + ":" + package_ + "/" + packagePath_ + ":" +
               std::to_string(line_) + ":" + std::to_string(column_) + ", " +
               "className: " + className_ + ", method: " + method_ + ")";
    }
}
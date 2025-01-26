#ifndef STACKFRAME_H
#define STACKFRAME_H

#include <string>
#include <optional>
#include <utility>
namespace keels {
    class StackFrame {
    public:
        // Constructor
        StackFrame(
            int number,
            int column,
            int line,
            const std::string& packageScheme,
            const std::string& package,
            const std::string& packagePath,
            const std::string& className = "",
            const std::string& method = "",
            bool isConstructor = false,
            const std::string& source = ""
        );

        // Delete copy constructor and copy assignment operator
        StackFrame(const StackFrame&) = delete;
        StackFrame& operator=(const StackFrame&) = delete;

        const int number_;
        const int column_;
        const int line_;
        const std::string packageScheme_;
        const std::string package_;
        const std::string packagePath_;
        const std::string className_;
        const std::string method_;
        const bool isConstructor_;
        const std::string source_;

        // Hash function
        size_t Hash() const;

        // String representation
        std::string ToString() const;
    };
} // namespace keels
#endif // STACKFRAME_H
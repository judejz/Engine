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
    ) : number(number),
        column(column),
        line(line),
        packageScheme(std::move(packageScheme)),
        package(std::move(package)),
        packagePath(std::move(packagePath)),
        className(std::move(className)),
        method(std::move(method)),
        isConstructor(isConstructor),
        source(std::move(source)) {}

    // Hash function implementation
    size_t StackFrame::Hash() const {
        return std::hash<int>{}(number) ^
               std::hash<std::string>{}(package) ^
               std::hash<int>{}(line) ^
               std::hash<int>{}(column) ^
               std::hash<std::string>{}(className) ^
               std::hash<std::string>{}(method) ^
               std::hash<std::string>{}(source);
    }

    std::string StackFrame::ToString() const {
        return "StackFrame(#" + std::to_string(number) + ", " +
               packageScheme + ":" + package + "/" + packagePath + ":" +
               std::to_string(line) + ":" + std::to_string(column) + ", " +
               "className: " + className + ", method: " + method + ")";
    }

    const std::shared_ptr<StackFrame> StackFrame::asynchronousSuspension = std::make_shared<StackFrame>(
        -1, -1, -1, "", "", "", "", "asynchronous suspension", false, "<asynchronous suspension>");

    const std::shared_ptr<StackFrame> StackFrame::stackOverFlowElision = std::make_shared<StackFrame>(
        -1, -1, -1, "", "", "", "", "...", false, "...");

    
    std::vector<std::shared_ptr<StackFrame>> StackFrame::fromStackTrace(const std::shared_ptr<StackTrace>& stack) {
        return fromStackString(stack->toString());
    }

    std::vector<std::shared_ptr<StackFrame>> StackFrame::fromStackString(const std::string& stack) {
        std::vector<std::shared_ptr<StackFrame>> results;
        for(const auto& line : split(stack, '\n')) {
            if (!line.empty()) {
                auto frame = StackFrame::fromStackTraceLine(line);
                if (frame) {
                    results.push_back(frame);
                }
            }
        }
        return results;
    }

    std::shared_ptr<StackFrame> StackFrame::tryParseWebFrame(const std::string& line) {
        if (kDebugMode) {
            return tryParseWebDebugFrame(line);
        } else {
            return tryParseWebNonDebugFrame(line);
        }
    }

    std::shared_ptr<StackFrame> StackFrame::tryParseWebDebugFrame(const std::string& line) {
        bool hasPackage = line.find("package") == 0;
        std::regex parser(hasPackage ? R"(^(package.+?)\s+(\d+):(\d+)\s+(.+))" : R"(^(.+?)\s+(\d+):(\d+)\s+(.+)))");
        std::smatch match;
        if (std::regex_match(line, match, parser)) {
            std::string packageScheme = "<unknown>";
            std::string package = "<unknown>";
            std::string packagePath = "<unknown>";

            if (hasPackage) {
                packageScheme = "package";
                std::string uriPath = match[1].str().substr(8); // remove "package:" prefix
                auto [pkg, pkgPath] = parseUriPath(uriPath);
                package = pkg;
                packagePath = pkgPath;
            }

            int lineNum = std::stoi(match[2]);
            int column = std::stoi(match[3]);
            std::string method = match[4];

            return std::make_shared<StackFrame>(-1, column, lineNum, packageScheme, package, packagePath, "<unknown>", method, false, line);
        }

        return nullptr;
    }

    const std::regex StackFrame::webNonDebugFramePattern(R"(^\s*at ([^\s]+).*$)");

    std::shared_ptr<StackFrame> StackFrame::tryParseWebNonDebugFrame(const std::string& line) {
        std::smatch match;
        if (std::regex_match(line, match, webNonDebugFramePattern)) {
            if (match.size() > 1) {
                std::string methodFull = match[1].str();
                std::vector<std::string> classAndMethod = split(methodFull, '.');
                std::string className = (classAndMethod.size() > 1) ? classAndMethod[0] : "<unknown>";
                std::string method = (classAndMethod.size() > 1) ? match[1].str().substr(classAndMethod[0].length() + 1) : methodFull;
    
                return std::make_shared<StackFrame>(-1, -1, -1, "<unknown>", "<unknown>", "<unknown>", className, method, false, line);
            }
        }
        return nullptr;
    }

    std::shared_ptr<StackFrame> StackFrame::fromStackTraceLine(const std::string& line) {
        if (line == "<asynchronous suspension>") {
            return StackFrame::asynchronousSuspension;
        } else if (line == "...") {
            return StackFrame::stackOverFlowElision;
        }
        assert([&](){
            auto result = line != "===== asynchronous gap ===========================";
            if (!result) {
                std::cerr << "Got a stack frame from package:stack_trace, where a vm or web frame was expected. "
                    << "This can happen if FlutterError.demangleStackTrace was not set in an environment "
                    << "that requires stack trace demangling."
                    << std::endl;
            }
            return result;
        }());
        if (line[0]!='#') {
            return tryParseWebFrame(line);
        }

        std::regex parser(R"(^#(\d+) +(.+) \((.+?):?(\d+){0,1}:?(\d+){0,1}\)$)");
        std::smatch match;
        assert([&](){
            auto result = std::regex_match(line, match, parser);
            if (!result) {
                std::cerr << "Expected " << line << " to match the parser." << std::endl;
            }
            return result;
        }());
        bool isConstructor = false;
        std::string className = "";
        std::string method = match[2].str();
        method.erase(std::remove(method.begin(), method.end(), '.'), method.end()); // Remove remaining dots
        if (method.find(".<anonymous closure>") != std::string::npos) {
            method.erase(method.find(".<anonymous closure>"), std::string(".<anonymous closure>").length());
        }

        if (method.rfind("new", 0) == 0) {
            std::vector<std::string> methodParts = split(method, ' ');
            if (methodParts.size() > 1) {
                className = methodParts[1];
                method = "";
                if (className.find(".") != std::string::npos) {
                    std::vector<std::string> parts = split(className, '.');
                    className = parts[0];
                    method = parts[1];
                }
                isConstructor = true;
            }
        } else if (method.find(".") != std::string::npos) {
            std::vector<std::string> parts = split(method, '.');
            className = parts[0];
            method = parts[1];
        }

        std::string path = match[3].str();
        std::string packageScheme = "";
        size_t schemesEndPos = path.find(':');
        if (schemesEndPos != std::string::npos) {
            packageScheme = path.substr(0, schemesEndPos);
            path = path.substr(schemesEndPos + 1);
        }
        std::string package = "<unknown>";
        std::string packagePath = path;
        if (packageScheme == "dart" || packageScheme == "package") {
            std::tie(package, packagePath) = parseUriPath(path);
        }

        int lineNumber = -1;
        int columnNumber = -1;
        if (!match[4].str().empty()) {
            lineNumber = std::stoi(match[4].str());
        }
        if (!match[5].str().empty()) {
            columnNumber = std::stoi(match[5].str());
        }

        return std::make_shared<StackFrame>(
            std::stoi(match[1].str()),
            columnNumber,
            lineNumber,
            packageScheme,
            package,
            packagePath,
            className,
            method,
            isConstructor,
            line
        );
    }

    bool StackFrame::operator==(const StackFrame& other) {
        return other.number == number
        && other.package == package
        && other.line == line
        && other.column == column
        && other.className == className
        && other.method == method
        && other.source == source;
    }
}
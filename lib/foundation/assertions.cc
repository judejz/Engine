#include "flutter/lib/foundation/assertions.h"

namespace keels {
    // PartialStackFrame
    std::shared_ptr<PartialStackFrame> PartialStackFrame::asynchronousSuspension = std::make_shared<PartialStackFrame>(std::regex(""), "", "asynchronous suspension");

    bool PartialStackFrame::matches(const std::shared_ptr<StackFrame>& stackFrame) {
        std::string stackFramePackage = stackFrame->packageScheme + ":" + stackFrame->package + "/" + stackFrame->packagePath;
        if (kIsWeb) {
            return std::regex_search(stackFramePackage, package) && stackFrame->method == method && stackFrame->className == className;
        }
        return std::regex_search(stackFramePackage, package) &&
               (method[0] == '_' ?
                stackFrame->method == ("[" + method + "]") :
                stackFrame->method == method);
    }

    // RepetitiveStackFrameFilter
    size_t RepetitiveStackFrameFilter::getNumFrames() {
        return frames.size();
    }

    std::vector<std::string> RepetitiveStackFrameFilter::getReplacements() {
        return std::vector<std::string>{getNumFrames(), replacement};
    }

    void RepetitiveStackFrameFilter::filter(std::vector<std::shared_ptr<StackFrame>>& stackFrames, std::vector<std::optional<std::string>>& reasons) {
        auto numFrames = getNumFrames();
        for (size_t index = 0; index < stackFrames.size() - numFrames; ++index) {      
            if (matchesFrames(std::vector<std::shared_ptr<StackFrame>>{stackFrames.begin() + index, stackFrames.begin() + index + numFrames})) {
                auto replacements = getReplacements();
                // std::copy(replacements.begin(), replacements.end(), reasons.begin() + index);
                std::transform(replacements.begin(), replacements.end(), reasons.begin() + index,
                [](const std::string& str) {
                    return std::make_optional(str);
                });
                index += numFrames - 1;
            }
        }
    }

    bool RepetitiveStackFrameFilter::matchesFrames(const std::vector<std::shared_ptr<StackFrame>>& stackFrames) {
        auto numFrames = getNumFrames();
        if (stackFrames.size() < numFrames) {
            return false;
        }
        for (size_t i = 0; i < stackFrames.size(); ++i) {
            if (!frames[i].matches(stackFrames[i])) {
                return false;
            }
        }
        return true;
    }
}

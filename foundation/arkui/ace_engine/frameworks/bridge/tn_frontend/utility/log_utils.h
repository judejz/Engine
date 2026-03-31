#ifndef TNFRONTEND_LOGUTILS_H
#define TNFRONTEND_LOGUTILS_H

#include <fstream>

namespace OHOS::Ace::Framework::TNFrontend {
class FileLogger {
public:
    FileLogger();
    ~FileLogger();

    void Write(const char* fmt, ...);

private:
    std::ofstream file_ {};
    char lineBuffer_[1024];

    bool showTid_ = true;
    bool showTime_ = true;
    std::string userPrefix_ = "";
};
} // namespace OHOS::Ace::Framework::TNFrontend

#endif // TNFRONTEND_LOGUTILS_H
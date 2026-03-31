#include "log_utils.h"

#include <cstdarg>
#include <thread>

namespace OHOS::Ace::Framework::TNFrontend {
const constexpr char DEFAULT_LOG_FILE_PATH[] = "/data/storage/el2/base/log.txt";

FileLogger::FileLogger()
{
    file_ = std::ofstream(DEFAULT_LOG_FILE_PATH, std::ios::app);
}

FileLogger::~FileLogger()
{
    if (file_.is_open()) {
        file_.close();
    }
}

void FileLogger::Write(const char* fmt, ...)
{
    if (!file_.is_open()) {
        return;
    }
    va_list args;
    va_start(args, fmt);
    vsnprintf(lineBuffer_, sizeof(lineBuffer_), fmt, args);
    file_ << "[Tid:" << std::this_thread::get_id() << ']';
    file_ << lineBuffer_ << std::endl;
}
} // namespace OHOS::Ace::Framework::TNFrontend
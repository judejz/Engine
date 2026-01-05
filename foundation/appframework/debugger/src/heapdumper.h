/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#ifndef __DEBUGGER_HEAP_DUMPER_H__
#define __DEBUGGER_HEAP_DUMPER_H__

#include "cj_environment.h"
#include "hilog.h"
#include <unistd.h>
#include <thread>

namespace debugger {
class HeapDumper final {
public:
    HeapDumper() = default;
    ~HeapDumper()
    {
        if (dumpThread_.joinable()) {
            dumpThread_.join();
        }
        CloseWriter();
        CloseReader();
    }

    HeapDumper(const HeapDumper&) = delete;
    HeapDumper& operator=(const HeapDumper&) = delete;
    HeapDumper(HeapDumper&&) = delete;
    HeapDumper& operator=(HeapDumper&&) = delete;

    int GetReader() const
    {
        return reader_;
    }

    bool StartDumpThread()
    {
        int pipeFd[2] = { -1, -1 };
        if (pipe(pipeFd) == -1) {
            HILOG_ERROR("Failed to create pipe");
            return false;
        }
        reader_ = pipeFd[0];
        writer_ = pipeFd[1];
        dumpThread_ = std::thread([this]() {
            Keels::CJEnvironment::DumpCjHeap(writer_);
            CloseWriter();
            HILOG_INFO("Requset CJ MRT Dump HeapSnapshot finished");
        });
        return true;
    }
private:
    std::thread dumpThread_;
    int reader_ = -1;
    int writer_ = -1;

    void CloseReader()
    {
        if (reader_ != -1) {
            close(reader_);
            reader_ = -1;
        }
    }

    void CloseWriter()
    {
        if (writer_ != -1) {
            close(writer_);
            writer_ = -1;
        }
    }
};
}   // namespace debugger
#endif // __DEBUGGER_HEAP_DUMPER_H__

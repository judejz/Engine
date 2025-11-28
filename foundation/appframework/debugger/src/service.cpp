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

#include "service.h"
#include "debugger.pb.h"
#include "cj_environment.h"
#include <cerrno>
#include <cstdint>
#include <cstring>
#include <vector>

namespace debugger {
HeapDumpServiceImpl::HeapDumpWriteReactor::HeapDumpWriteReactor()
{
    int fds[2] = {0, 0};
    if (pipe(fds) != 0) {
        Finish(GRPCStatus(GRPCStatusCode::ABORTED, "Failed to create pipe"));
        return;
    }
    reader_ = fds[0];
    writer_ = fds[1];
    dumpThread_ = std::thread([this]() {
        Keels::CJEnvironment::GetInstance()->CJ_MRT_DumpHeapSnapshot(writer_);
        HILOG_INFO("Requset CJ MRT Dump HeapSnapshot finished");
        CloseWriter();
    });
    Next();
}

HeapDumpServiceImpl::HeapDumpWriteReactor::~HeapDumpWriteReactor()
{
    if (dumpThread_.joinable()) {
        dumpThread_.join();
    }
    CloseWriter();
    CloseReader();
}

void HeapDumpServiceImpl::HeapDumpWriteReactor::CloseReader()
{
    if (reader_ != -1) {
        close(reader_);
        reader_ = -1;
    }
}

void HeapDumpServiceImpl::HeapDumpWriteReactor::CloseWriter()
{
    if (writer_ != -1) {
        close(writer_);
        writer_ = -1;
    }
}

void HeapDumpServiceImpl::HeapDumpWriteReactor::Next()
{
    constexpr size_t BUFFER_SIZE = 256 * 1024;  // 256KB
    std::vector<char> buffer(BUFFER_SIZE);
    auto readBytes = read(reader_, buffer.data(), buffer.size());
    if (readBytes < 0) {
        Finish(GRPCStatus(GRPCStatusCode::INTERNAL, "Failed to read from pipe"));
        return;
    } else if (readBytes > 0) {
        message_.set_size(readBytes);
        message_.set_data(buffer.data(), readBytes);
        StartWrite(&message_);
    } else {
        Finish(GRPCStatus::OK);
    }
}
}   // namespace debugger

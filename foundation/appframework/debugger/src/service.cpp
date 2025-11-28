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

namespace debugger {
GRPCStatus HeapDumpSyncServiceImpl::DumpHeap(GRPCServerContext *context, const HeapDumpRequest *request,
                                             GRPCHeapDumpServerWriter *writer)
{
    PipeWrapper wrapper;
    if (!wrapper.CreatePipe()) {
        return GRPCStatus(GRPCStatusCode::ABORTED, "Failed to create pipe");
    }
    std::thread dumpThread([&wrapper]() {
        Keels::CJEnvironment::GetInstance()->CJ_MRT_DumpHeapSnapshot(wrapper.GetWriter());
        wrapper.CloseWriter();
        HILOG_INFO("Requset CJ MRT Dump HeapSnapshot finished");
    });

    constexpr size_t BUFFER_SIZE = 256 * 1024;  // 256KB
    std::vector<char> buffer(BUFFER_SIZE);
    while (true) {
        auto readBytes = read(wrapper.GetReader(), buffer.data(), buffer.size());
        if (readBytes == 0) {
            break;
        } else if (readBytes < 0) {
            if (errno == EINTR) {
                continue;
            }
            return GRPCStatus(GRPCStatusCode::INTERNAL, "Failed to read from pipe: " + std::to_string(errno));
        } else if (readBytes > 0) {
            HeapDumpMessage msg;
            msg.set_size(readBytes);
            msg.set_data(buffer.data(), readBytes);
            if (!writer->Write(msg)) {
                return GRPCStatus(GRPCStatusCode::INTERNAL, "Failed to write to stream");
            }
        }
    }
    dumpThread.join();
    return GRPCStatus::OK;
}

HeapDumpAsyncServiceImpl::HeapDumpWriteReactor::HeapDumpWriteReactor()
{
    if (!pipe_.CreatePipe()) {
        Finish(GRPCStatus(GRPCStatusCode::ABORTED, "Failed to create pipe"));
        return;
    }

    dumpThread_ = std::thread([this]() {
        Keels::CJEnvironment::GetInstance()->CJ_MRT_DumpHeapSnapshot(pipe_.GetWriter());
        pipe_.CloseWriter();
        HILOG_INFO("Requset CJ MRT Dump HeapSnapshot finished");
    });
    Next();
}

HeapDumpAsyncServiceImpl::HeapDumpWriteReactor::~HeapDumpWriteReactor()
{
    if (dumpThread_.joinable()) {
        dumpThread_.join();
    }
}

void HeapDumpAsyncServiceImpl::HeapDumpWriteReactor::Next()
{
    constexpr size_t BUFFER_SIZE = 256 * 1024;  // 256KB
    std::vector<char> buffer(BUFFER_SIZE);
    auto readBytes = read(pipe_.GetReader(), buffer.data(), buffer.size());
    if (readBytes < 0) {
        if (errno == EINTR) {
            Next();
            return;
        }
        Finish(GRPCStatus(GRPCStatusCode::INTERNAL, "Failed to read from pipe: " + std::to_string(errno)));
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

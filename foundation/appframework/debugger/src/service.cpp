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
#include "hilog.h"

namespace debugger {
GRPCStatus HeapDumpServiceImpl::DumpHeap(GRPCServerContext *context, const HeapDumpRequest *request,
                                         HeapDumpWriter *writer)
{
    HILOG_INFO("Request Dump HeapSnapshot");
    PipeWarpper pipe;
    if (!pipe.Open()) {
        HILOG_ERROR("Failed to open pipe, error: %{public}s", strerror(errno));
        return GRPCStatus::CANCELLED;
    }
    std::thread dumper([&pipe]() {
        Keels::CJEnvironment::GetInstance()->CJ_MRT_DumpHeapSnapshot(pipe.GetWriter());
        HILOG_INFO("Requset CJ MRT Dump HeapSnapshot finished");
        pipe.CloseWriter();
    });

    constexpr size_t BUFFER_SIZE = 4 * 1024;  // 256K
    std::vector<uint8_t> buffer(BUFFER_SIZE);
    while (true) {
        auto readBytes = read(pipe.GetReader(), buffer.data(), buffer.size());
        if (readBytes == 0) {
            break;
        } else if (readBytes < 0) {
            HILOG_ERROR("Failed to read pipe, error: %{public}s", strerror(errno));
            return GRPCStatus::CANCELLED;
        } else {
            HeapDumpMessage msg;
            msg.set_size(readBytes);
            msg.set_data(buffer.data(), readBytes);
            if (!writer->Write(msg)) {
                HILOG_ERROR("Failed to write heap dump chunk");
                return GRPCStatus::CANCELLED;
            }
        }
    }
    if (dumper.joinable()) {
        dumper.join();
    }
    HILOG_INFO("Finish Dump HeapSnapshot");
    return GRPCStatus::OK;
}
}   // namespace debugger

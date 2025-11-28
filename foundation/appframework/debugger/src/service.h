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

#ifndef __DEBUGGER_SERVICE_H__
#define __DEBUGGER_SERVICE_H__

#include "debugger.grpc.pb.h"
#include "server.h"

namespace debugger {
class ConnectionServiceImpl final : public GRPCServiceImpl<ConnectionService> {
public:
    GRPCStatus CheckConnection(GRPCServerContext*, const Empty*, Empty*) override
    {
        return GRPCStatus::OK;
    }
};
REGISTER_SERVICE(ConnectionServiceImpl);

class HeapDumpServiceImpl final : public GRPCServiceImpl<HeapDumpService> {
    class PipeWarpper {
    public:
        PipeWarpper() = default;
        ~PipeWarpper()
        {
            CloseWriter();
            CloseReader();
        }
        PipeWarpper(const PipeWarpper&) = delete;
        PipeWarpper& operator=(const PipeWarpper&) = delete;

        bool Open()
        {
            int fds[2] = {0, 0};
            if (pipe(fds) != 0) {
                return false;
            }
            reader_ = fds[0];
            writer_ = fds[1];
            return true;
        }

        void CloseReader()
        {
            if (reader_ > 0) {
                close(reader_);
                reader_ = -1;
            }
        }

        void CloseWriter()
        {
            if (writer_ > 0) {
                close(writer_);
                writer_ = -1;
            }
        }

        int GetReader()
        {
            return reader_;
        }

        int GetWriter()
        {
            return writer_;
        }
    private:
        int reader_ = -1;
        int writer_ = -1;
    };

public:
    using HeapDumpWriter = GRPCServerWriter<HeapDumpMessage>;
    GRPCStatus DumpHeap(GRPCServerContext *context, const HeapDumpRequest *request, HeapDumpWriter *writer) override;
private:
};
REGISTER_SERVICE(HeapDumpServiceImpl);
}   // namespace debugger
#endif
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
#include "heapdumper.h"
#include "server.h"

namespace debugger
{
    class ConnectionServiceImpl final : public GRPCServiceImpl<ConnectionService>
    {
    public:
        GRPCStatus CheckConnection(GRPCServerContext *, const Empty *, Empty *) override
        {
            HILOG_INFO("Check connection");
            return GRPCStatus::OK;
        }
    };
    REGISTER_SERVICE(ConnectionServiceImpl);

    class HeapDumpSyncServiceImpl final : public GRPCServiceImpl<HeapDumpService>
    {
        using GRPCHeapDumpServerWriter = grpc::ServerWriter<HeapDumpMessage>;

    public:
        GRPCStatus DumpHeap(GRPCServerContext *context, const HeapDumpRequest *request,
                            GRPCHeapDumpServerWriter *writer) override;
    };

    class HeapDumpAsyncServiceImpl final : public GRPCServiceImpl<HeapDumpService, GRPCServiceMode::CallbackAsync>
    {
        using GRPCHeapDumpWriteReactor = grpc::ServerWriteReactor<HeapDumpMessage>;
        using GRPCCallbackServerContext = grpc::CallbackServerContext;

        class HeapDumpWriteReactor final : public GRPCHeapDumpWriteReactor
        {
        public:
            HeapDumpWriteReactor();
            ~HeapDumpWriteReactor() override = default;

            void OnWriteDone(bool ok) override
            {
                if (!ok)
                {
                    Finish(GRPCStatus(GRPCStatusCode::UNKNOWN, "Unexpected Failure"));
                }
                Next();
            }

            void OnDone() override
            {
                HILOG_INFO("Heap dump done");
                delete this;
            }

        private:
            HeapDumpMessage message_;
            HeapDumper heapDumper_;

            void Next();
        };

    public:
        GRPCHeapDumpWriteReactor *DumpHeap(GRPCCallbackServerContext *, const HeapDumpRequest *) override
        {
            HILOG_INFO("Start dump heap snapshot");
            return new HeapDumpWriteReactor();
        }
    };

#ifdef __IOS__
    REGISTER_SERVICE(HeapDumpSyncServiceImpl); // iOS does not support async service
#else
    REGISTER_SERVICE(HeapDumpAsyncServiceImpl);
#endif
} // namespace debugger
#endif
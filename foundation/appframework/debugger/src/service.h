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
            if (pipe2(fds, O_CLOEXEC) != 0) {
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
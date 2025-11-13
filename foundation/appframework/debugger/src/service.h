#ifndef __DEBUGGER_SERVICE_H__
#define __DEBUGGER_SERVICE_H__

#include "debugger.grpc.pb.h"
#include "out/keels/aosp_clang_x86_64/gen/foundation/appframework/debugger/proto/gen/debugger.pb.h"
#include "server.h"

namespace debugger {
class ConnectionServiceImpl final : public GRPCServiceImpl<ConnectionService> {
public:
    ConnectionServiceImpl() : GRPCServiceImpl<ConnectionService>("ConnectionService")
    {}
    GRPCStatus CheckConnection(GRPCServerContext*, const Empty*, Empty*) override {
        return GRPCStatus::OK;
    }
};
REGISTER_SERVICE(ConnectionServiceImpl);

}   // namespace debugger
#endif
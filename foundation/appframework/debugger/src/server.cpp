#include "server.h"

namespace debugger {
bool Server::Start(const std::string &port)
{
    if (isRunning_) {
        HILOG_ERROR("Server is already running");
        return false;
    }

    std::string address = "0.0.0.0:" + port;
    serverThread_ = std::thread(&Server::RunServer, this, address);

    HILOG_INFO("Server started on %{public}s", address.c_str());
    return true;
}

void Server::Stop() {
    if (!isRunning_)
        return;

    if (server_) {
        server_->Shutdown();
        HILOG_INFO("Server shutdown completed");
    }
    if (serverThread_.joinable()) {
        serverThread_.join();
    }
    server_ = nullptr;
    HILOG_INFO("Server stopped completely");
}

void Server::RunServer(const std::string &address) {
    GRPCServerBuilder builder;
    builder.AddListeningPort(address, grpc::InsecureServerCredentials());
    ServiceRegistry::GetInstance().RegisterServices(builder);
    server_ = builder.BuildAndStart();
    if (!server_) {
        HILOG_ERROR("Failed to build server on %{public}s", address.c_str());
        return;
    }
    isRunning_ = true;
    server_->Wait();
    isRunning_ = false;
}
}
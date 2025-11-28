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

#include "server.h"
#include "debugger.grpc.pb.h"
#include "hilog.h"


namespace debugger {
class ConnectionClient {
public:
    ConnectionClient()
    {
        std::string target = "localhost:50051";
        stub_ = ConnectionService::NewStub(grpc::CreateChannel(target, grpc::InsecureChannelCredentials()));
    }

    grpc::Status CheckConnection()
    {
        Empty request;
        Empty response;
        grpc::ClientContext context;
        return stub_->CheckConnection(&context, request, &response);
    }
private:
    std::unique_ptr<ConnectionService::Stub> stub_;
};

void CheckConnectionThread()
{
    std::this_thread::sleep_for(std::chrono::seconds(5));
    ConnectionClient client;
    while (true) {
        auto status = client.CheckConnection();
        if (status.ok()) {
            HILOG_INFO("Connection established");
            return;
        }
        HILOG_ERROR("Connection failed, status code: %{public}s", status.error_message().c_str());
        std::this_thread::sleep_for(std::chrono::seconds(5));
    }
}

static std::thread checkConnectionThread;

bool Server::Start(const std::string &port)
{
    if (isRunning_) {
        HILOG_ERROR("Server is already running");
        return false;
    }

    std::string address = "0.0.0.0:" + port;
    serverThread_ = std::thread(&Server::RunServer, this, address);
    checkConnectionThread = std::thread(CheckConnectionThread);
    return true;
}

void Server::Stop()
{
    if (!isRunning_)
        return;

    if (server_) {
        server_->Shutdown();
        HILOG_INFO("Server shutdown completed");
    }
    if (serverThread_.joinable()) {
        serverThread_.join();
    }
    if (checkConnectionThread.joinable()) {
        checkConnectionThread.join();
    }
    server_ = nullptr;
    HILOG_INFO("Server stopped completely");
}

void Server::RunServer(const std::string &address)
{
    SetEnvironments();
    GRPCServerBuilder builder;
    builder.AddListeningPort(address, grpc::InsecureServerCredentials());
    ServiceRegistry::GetInstance().RegisterServices(builder);
    constexpr int MAX_GRPC_THREADS = 2;
    builder.SetResourceQuota(grpc::ResourceQuota().SetMaxThreads(MAX_GRPC_THREADS));
    server_ = builder.BuildAndStart();
    if (!server_) {
        HILOG_ERROR("Failed to build server on %{public}s", address.c_str());
        return;
    }
    isRunning_ = true;
    HILOG_INFO("Server started on %{public}s", address.c_str());
    server_->Wait();
    HILOG_INFO("Server stopped");
    isRunning_ = false;
}

void Server::SetEnvironments()
{
    // Set grpc_cfstream to 0 for iOS: CFStream is not supported for server-side use on iOS
    if (setenv("grpc_cfstream", "0", 1) != 0) {
        HILOG_ERROR("Failed to set grpc_cfstream");
    }
}
}
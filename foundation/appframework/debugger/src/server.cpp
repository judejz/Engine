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

namespace debugger {
bool Server::Start(const std::string &port)
{
    if (isRunning_) {
        HILOG_ERROR("Server is already running");
        return false;
    }
    serverThread_ = std::thread(&Server::RunServer, this, port);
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
    server_ = nullptr;
    HILOG_INFO("Server stopped completely");
}

void Server::RunServer(const std::string &port)
{
    GRPCServerBuilder builder;
    builder.AddListeningPort("127.0.0.1:" + port, grpc::InsecureServerCredentials());
    builder.AddListeningPort("[::]:" + port, grpc::InsecureServerCredentials());
    ServiceRegistry::GetInstance().RegisterServices(builder);
    grpc::EnableDefaultHealthCheckService(true);
    // constexpr int MAX_GRPC_THREADS = 2;
    // builder.SetResourceQuota(grpc::ResourceQuota().SetMaxThreads(MAX_GRPC_THREADS));
    server_ = builder.BuildAndStart();
    if (!server_) {
        HILOG_ERROR("Failed to build server with port %{public}s", port.c_str());
        return;
    }
    isRunning_ = true;
    HILOG_INFO("Server started with port %{public}s", port.c_str());
    server_->Wait();
    isRunning_ = false;
}
}
/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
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

#ifndef __DEBUGGER_SERVER_H__
#define __DEBUGGER_SERVER_H__

#include "hilog.h"
#include <grpcpp/grpcpp.h>
#include <thread>

namespace debugger {
using GRPCServer = ::grpc::Server;
using GRPCServerBuilder = ::grpc::ServerBuilder;
using GRPCServerContext = ::grpc::ServerContext;
using GRPCStatus = ::grpc::Status;
using GRPCStatusCode = ::grpc::StatusCode;
template<class T>
using GRPCServerWriter = ::grpc::ServerWriter<T>;

class IService {
public:
    IService() = default;
    virtual ~IService() = default;
    virtual void RegisterService(GRPCServerBuilder& builder) = 0;
    virtual const char *GetServiceName() const = 0;
};

class ServiceRegistry final {
public:
    ServiceRegistry(const ServiceRegistry&) = delete;
    ServiceRegistry& operator=(const ServiceRegistry&) = delete;

    static ServiceRegistry& GetInstance()
    {
        static ServiceRegistry instance;
        return instance;
    }

    void RegisterService(std::unique_ptr<IService> &&service)
    {
        services.insert_or_assign(service->GetServiceName(), std::move(service));
    }

    void RegisterServices(GRPCServerBuilder &builder)
    {
        for (auto &[_, service] : services) {
            service->RegisterService(builder);
        }
    }
private:
    std::map<std::string, std::unique_ptr<IService>> services;

    ServiceRegistry() = default;
    ~ServiceRegistry() = default;
};

enum class GRPCServiceMode {
    Sync,
    CallbackAsync
};

template <class GRPCService, GRPCServiceMode Mode = GRPCServiceMode::Sync>
struct GRPCServiceTypeTraits {
    using Type = typename GRPCService::Service;
};

template <class GRPCService>
struct GRPCServiceTypeTraits<GRPCService, GRPCServiceMode::CallbackAsync> {
    using Type = typename GRPCService::CallbackService;
};

template <class GRPCService, GRPCServiceMode Mode = GRPCServiceMode::Sync>
class GRPCServiceImpl : public IService, public GRPCServiceTypeTraits<GRPCService, Mode>::Type {
public:
    GRPCServiceImpl() = default;
    virtual ~GRPCServiceImpl() = default;

    void RegisterService(GRPCServerBuilder &builder) override
    {
#ifdef __IOS__
        if constexpr (Mode != GRPCServiceMode::Sync) {
            HILOG_FATAL("Registering the %{public}s service failed, only the sync service is supported on iOS.",
                GetServiceName());
            return;
        }
#endif
        builder.RegisterService(this);
        HILOG_INFO("Registered the %{public}s service successfully.", GetServiceName());
    }

    const char *GetServiceName() const override
    {
        return GRPCService::service_full_name();
    }
};

#define REGISTER_SERVICE(SERVICE)                                                                   \
    static bool __##SERVICE##_registered = []() {                                                   \
        ::debugger::ServiceRegistry::GetInstance().RegisterService(std::make_unique<SERVICE>());    \
        return true;                                                                                \
    }();

class Server final {
public:
    Server() {}
    ~Server()
    {
        Stop();
    }

    bool Start(const std::string &port = "50051");
    void Stop();
private:
    std::unique_ptr<GRPCServer> server_;
    std::thread serverThread_;
    std::atomic<bool> isRunning_ = false;

    void RunServer(const std::string &address);
};
} // namespace debugger

#endif
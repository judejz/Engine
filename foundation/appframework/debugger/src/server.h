#ifndef __DEBUGGER_SERVER_H__
#define __DEBUGGER_SERVER_H__

#include "hilog.h"
#include <grpcpp/grpcpp.h>
#include <thread>

namespace debugger {
using GRPCServer = grpc::Server;
using GRPCServerBuilder = grpc::ServerBuilder;
using GRPCServerContext = grpc::ServerContext;
using GRPCStatus = grpc::Status;

class IService {
public:
    IService(const std::string& name) : name_(name) {}
    virtual ~IService() = default;

    virtual void RegisterService(GRPCServerBuilder& builder) = 0;

    const std::string& GetName() const
    {
        return name_;
    }
private:
    std::string name_;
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

    void RegisterService(std::unique_ptr<IService> &&service) {
        services.erase(service->GetName());
        services.emplace(service->GetName(), std::move(service));
    }

    void RegisterServices(GRPCServerBuilder &builder) {
        for (auto &[_, service] : services) {
            service->RegisterService(builder);
        }
    }
private:
    std::map<std::string, std::unique_ptr<IService>> services;

    ServiceRegistry() = default;
    ~ServiceRegistry() = default;
};

template <class GRPCService>
class GRPCServiceImpl : public IService, public GRPCService::Service {
public:
    GRPCServiceImpl(const std::string &name) : IService(name) {}
    virtual ~GRPCServiceImpl() = default;

    void RegisterService(GRPCServerBuilder &builder) override
    {
        builder.RegisterService(this);
        HILOG_INFO("Registered %{public}s", GetName().c_str());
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
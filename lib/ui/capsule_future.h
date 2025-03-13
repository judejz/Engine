#ifndef FLUTTER_LIB_UI_CAPSULE_FUTURE_H_
#define FLUTTER_LIB_UI_CAPSULE_FUTURE_H_

#include <future>
#include <thread>
#include <functional>
#include <iostream>

#include "flutter/fml/closure.h"
#include "flutter/lib/ui/platform_dispatcher.h"

namespace keels{

// /// The unref queue used by the isolate to collect resources that may
// /// reference resources on the GPU.
// fml::RefPtr<SkiaUnrefQueue> unref_queue;
// /// The snapshot delegate used by the
// /// isolate to gather raster snapshots
// /// of Flutter view hierarchies.
// fml::TaskRunnerAffineWeakPtr<SnapshotDelegate> snapshot_delegate;

class CapsuleFuture{
public:
    enum class TaskType{
        CONCURRENT,
        IO,
        UI,
        PLATFORM,
        RASTER
    };

    template<typename T>
    static std::future<T> PostTask(std::function<T()> task, TaskType type=TaskType::CONCURRENT) {
        auto ctx = ::keels::PlatformDispatcher::instance().context();
        if(ctx==nullptr) {
            std::future<T> result = std::async(std::launch::async, task);
            return result;
        }
        std::promise<T> result;
        std::future<T> ret = result.get_future();
        switch(type) {
            case TaskType::CONCURRENT : {
                std::cout<<"TaskType::CONCURRENT"<<std::endl;
                ctx->concurrent_task_runner->PostTask([&task, &result]() {result.set_value(task());});
                break;
            };
            case TaskType::IO : {
                std::cout<<"TaskType::IO"<<std::endl;
                ctx->task_runners.GetIOTaskRunner()->PostTask([task = std::move(task), &result]() {result.set_value(task());});
                break;
            };
            case TaskType::UI : {
                std::cout<<"TaskType::UI"<<std::endl;
                ctx->task_runners.GetUITaskRunner()->PostTask([&task, &result]() {result.set_value(task());});
                break;
            };
            case TaskType::PLATFORM : {
                std::cout<<"TaskType::PLATFORM"<<std::endl;
                ctx->task_runners.GetPlatformTaskRunner()->PostTask([&task, &result]() {result.set_value(task());});
                break;
            };
            case TaskType::RASTER:{
                std::cout<<"TaskType::RASTER"<<std::endl;
                ctx->task_runners.GetRasterTaskRunner()->PostTask([&task, &result]() {result.set_value(task());});
                break;
            }
        };
        return ret;
    }

    static std::future<void> PostTask(std::function<void()> task, TaskType type=TaskType::CONCURRENT) {
        auto ctx = ::keels::PlatformDispatcher::instance().context();
        if(ctx==nullptr) {
            FML_DLOG(WARNING) << "1111";
            std::future<void> result = std::async(std::launch::async, task);
            return result;
        }
        FML_DLOG(WARNING) << "1111";
        std::promise<void> result;
        std::future<void> ret = result.get_future();
        switch(type) {
            case TaskType::CONCURRENT : {
                FML_DLOG(WARNING) << "1111";
                ctx->concurrent_task_runner->PostTask([&task, &result]() {task();result.set_value();});
                break;
            };
            case TaskType::IO : {
                ctx->task_runners.GetIOTaskRunner()->PostTask([&task, &result]() {task();result.set_value();});
                break;
            };
            case TaskType::UI : {
                ctx->task_runners.GetUITaskRunner()->PostTask([&task, &result]() {task();result.set_value();});
                break;
            };
            case TaskType::PLATFORM : {
                ctx->task_runners.GetPlatformTaskRunner()->PostTask([&task, &result]() {task();result.set_value();});
                break;
            };
            case TaskType::RASTER:{
                ctx->task_runners.GetRasterTaskRunner()->PostTask([&task, &result]() {task();result.set_value();});
                break;
            }
        };
        return ret;
    }

    static void RunTask(std::function<void()> task, TaskType type=TaskType::CONCURRENT) {
        auto ctx = ::keels::PlatformDispatcher::instance().context();
        if(ctx==nullptr) {
            std::thread(task).detach();
            return;
        }
        switch(type) {
            case TaskType::CONCURRENT : {
                ctx->concurrent_task_runner->PostTask(task);
                break;
            };
            case TaskType::IO : {
                ctx->task_runners.GetIOTaskRunner()->PostTask(task);
                break;
            };
            case TaskType::UI : {
                ctx->task_runners.GetUITaskRunner()->PostTask(task);
                break;
            };
            case TaskType::PLATFORM : {
                ctx->task_runners.GetPlatformTaskRunner()->PostTask(task);
                break;
            };
            case TaskType::RASTER:{
                ctx->task_runners.GetRasterTaskRunner()->PostTask(task);
                break;
            }
        };
    }

};

}


#endif
#ifndef FLUTTER_LIB_UI_CAPSULE_FUTURE_H_
#define FLUTTER_LIB_UI_CAPSULE_FUTURE_H_

#include <future>
#include <thread>
#include <functional>

#include "flutter/fml/closure.h"
#include "flutter/lib/ui/platform_dispatcher.h"

namespace keels{
class CapsuleFuture{
enum class TaskType{
    IO,
    UI,
    PLATFORM
};
public:
    template<typename T>
    static std::future<T> PostTask(const std::function<T()> &task, TaskType type=TaskType::IO) {
        std::promise<T> result;
        std::future<T> ret = result.get_future();
        auto ctx = ::keels::PlatformDispatcher::instance().context();
        switch(type) {
            case TaskType::IO : {
                ctx->task_runners.GetIOTaskRunner()->PostTask([&task, &result]() {result.set_value(task());});
                break;
            };
            case TaskType::UI : {
                ctx->task_runners.GetUITaskRunner()->PostTask([&task, &result]() {result.set_value(task());});
                break;
            };
            case TaskType::PLATFORM : {
                ctx->task_runners.GetPlatformTaskRunner()->PostTask([&task, &result]() {result.set_value(task());});
                break;
            };
        };
        return ret;
    }

    static std::future<void> PostTask(const std::function<void()> &task, TaskType type=TaskType::IO) {
        std::promise<void> result;
        std::future<void> ret = result.get_future();
        std::function<void()> t=[&task, &result]() {
            task();
            result.set_value();
        };
        auto ctx = ::keels::PlatformDispatcher::instance().context();
        switch(type) {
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
        };
        return ret;
    }

};

}


#endif
#include <cstdint>
#include <string>
#include <thread>
#include <uv.h>
#include "ui_timer.h"

namespace OHOS::Ace::Framework::TNFrontend {

struct UIData {
    void* userData = nullptr;
    int32_t count = 0;
    void (*func)(void* userData) = nullptr;
    std::shared_ptr<bool> shouldStop;
    std::shared_ptr<std::mutex> mtx;
};

napi_threadsafe_function threadSafeFunction = nullptr;

UITimer::UITimer()
{
    mtx_ = std::make_shared<std::mutex>();
    shouldStop_ = std::make_shared<bool>(false);
}

UITimer::~UITimer()
{
    TimerStop();
}

void UITimer::TimerStart(
    napi_env env, void* userData, int32_t intervalTime, int direction, void (*func)(void* userData))
{
    this->intervalTime_ = intervalTime;
    this->direction_ = direction;
    napi_value name;
    std::string str = "UICallback";
    napi_create_string_utf8(env, str.c_str(), str.size(), &name);

    napi_create_threadsafe_function(
        env, nullptr, nullptr, name, 0, 1, nullptr, nullptr, nullptr,
        [](napi_env env, napi_value value, void* context, void* data) {
            auto userdata = reinterpret_cast<UIData*>(data);
            userdata->func(userdata->userData);
            delete userdata;
        },
        &threadSafeFunction);
    bool loopStarted = false;

    timerThread_ = std::thread(
        [this, data = userData, func, &intervalTime, &loopStarted, shouldStop = this->shouldStop_, mtx = this->mtx_]() {
            uv_loop_t* loop = uv_loop_new();
            uv_timer_t* timer = new uv_timer_t();
            uv_timer_init(loop, timer);

            timer->data = new UIData { data, 0, func, shouldStop_, mtx };
            /*
            uv_timer_start is part of the libuv library, used to initiate a timer.
            handle: A pointer to the uv_timer_t type, representing the timer object.
            cb: The callback function invoked when the timer triggers.
            timeout: The delay time for the first trigger of the timer, in milliseconds.
            Repeat: The interval time for the timer to trigger repeatedly, measured in milliseconds.
            */
            uv_timer_start(
                timer,
                [](uv_timer_t* handle) {
                    // Retrieve user-defined data from the `data` field of the timer.
                    // `handle->data` is typically used to store user data associated with the timer.
                    auto* customData = reinterpret_cast<UIData*>(handle->data);
                    std::lock_guard<std::mutex> lock(*customData->mtx);
                    if (*customData->shouldStop) {
                        uv_timer_stop(handle);
                        delete handle;
                        delete customData;
                        return;
                    }
                    auto* callbackData = new UIData { customData->userData, customData->count, customData->func,
                        customData->shouldStop, std::ref(customData->mtx) };
                    napi_acquire_threadsafe_function(threadSafeFunction);
                    napi_call_threadsafe_function(threadSafeFunction, callbackData, napi_tsfn_blocking);
                },
                intervalTime, intervalTime);
            loopStarted = true;
            uv_run(loop, UV_RUN_DEFAULT);
            uv_loop_delete(loop);
        });
    while (!loopStarted) {
        std::this_thread::yield();
    }
    timerThread_.detach();
}

void UITimer::TimerStop()
{
    std::lock_guard<std::mutex> lock(*mtx_);
    *shouldStop_ = true;
}

uint32_t UITimer::GetTime()
{
    return intervalTime_;
}

uint32_t UITimer::GetDirection()
{
    return direction_;
}
} // namespace OHOS::Ace::Framework::TNFrontend
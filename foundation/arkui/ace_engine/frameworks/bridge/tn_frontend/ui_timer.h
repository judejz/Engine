#ifndef TNFRONTEND_RENDER_UITIMER_H
#define TNFRONTEND_RENDER_UITIMER_H

#include <js_native_api.h>
#include <js_native_api_types.h>
#include <mutex>
#include <node_api.h>
#include <node_api_types.h>
#include <thread>

namespace OHOS::Ace::Framework::TNFrontend {

class UITimer {
public:
    UITimer();
    ~UITimer();
    void TimerStart(napi_env env, void* userData, int32_t intervalTime, int direction, void (*func)(void* userData));
    void TimerStop();
    uint32_t GetTime();
    uint32_t GetDirection();

private:
    std::shared_ptr<bool> shouldStop_;
    std::thread timerThread_;
    uint32_t intervalTime_;
    int direction_ = 1;
    std::shared_ptr<std::mutex> mtx_;
};

} // namespace OHOS::Ace::Framework::TNFrontend

#endif // TNFRONTEND_RENDER_UITIMER_H
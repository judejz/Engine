#ifndef RESTORATION_H
#define RESTORATION_H

#include <memory>
#include <functional>
#include <future>
#include "message_codec.h"

namespace keels {

class RestorationManager {
public:
    RestorationManager();

    void InitChannels();

    std::future<void> methodHandler(MethodCall call);

private:
    void handleMethod(MethodCall call);
};
}

#endif  // RESTORATION_H

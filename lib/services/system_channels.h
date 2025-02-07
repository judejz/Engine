#ifndef SYSTEM_CHANNELS_H
#define SYSTEM_CHANNELS_H

#include <string>
#include <memory>
#include "message_codec.h"
#include "platform_channel.h"

namespace keels {
class SystemChannels {
public:
    static std::shared_ptr<MethodChannel> platform;
    static std::shared_ptr<MethodChannel> restoration;
    static std::shared_ptr<BasicMessageChannel<std::string>> lifecycle;
    static std::shared_ptr<BasicMessageChannel<std::any>> system;
    static std::shared_ptr<BasicMessageChannel<std::any>> accessibility;
    static std::shared_ptr<MethodChannel> textInput;

private:
    SystemChannels() = delete; // 禁止实例化
};
}

#endif // SYSTEM_CHANNELS_H

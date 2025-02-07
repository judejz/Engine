#include "system_channels.h"
#include "platform_channel.h"
#include <iostream>
#include <memory>
#include <any>


namespace keels {
// 静态成员初始化
std::shared_ptr<BasicMessageChannel<std::string>> SystemChannels::lifecycle =
    std::make_shared<BasicMessageChannel<std::string>>("flutter/lifecycle", std::make_shared<StringCodec>());

std::shared_ptr<BasicMessageChannel<std::any>> SystemChannels::system =
    std::make_shared<BasicMessageChannel<std::any>>(
    "flutter/system", std::make_shared<JSONMessageCodec>());

std::shared_ptr<BasicMessageChannel<std::any>> SystemChannels::accessibility =
    std::make_shared<BasicMessageChannel<std::any>>(
    "flutter/accessibility", std::make_shared<StandardMessageCodec>());

std::shared_ptr<MethodChannel> SystemChannels::platform = std::make_shared<OptionalMethodChannel>(
        "flutter/platform", std::make_shared<JSONMethodCodec>());

std::shared_ptr<MethodChannel> SystemChannels::restoration = std::make_shared<OptionalMethodChannel>(
        "flutter/restoration");

std::shared_ptr<MethodChannel> SystemChannels::textInput = std::make_shared<OptionalMethodChannel>(
        "flutter/textinput", std::make_shared<JSONMethodCodec>());
}
#define FLUTTER_LIB_UI_CHANNEL_BUFFERS_CC_

#include "flutter/lib/ui/channel_buffers.h"
#include "flutter/lib/ui/window/platform_configuration.h"
#include <cassert>
#include <string_view>
#include <string>
namespace keels{

uint32_t getUint32(const uint8_t* ptr, bool littleEndian=true);

_StoredMessage::_StoredMessage(const std::optional<ByteData> &d, const PlatformMessageResponseCallback &cb)
    :data(d),_callback(cb)
{}

void _ChannelCallbackRecord::invoke(const std::optional<ByteData>& dataArg, const PlatformMessageResponseCallback &callbackArg) const {
    if(_callback) _callback(dataArg,callbackArg);
}

_Channel::_Channel() {
    _capacity = ChannelBuffers::kDefaultBufferSize;
}

_Channel::_Channel(int64_t cap) {
    _capacity = cap;
}

void _StoredMessage::invoke(const std::optional<ByteData> &dataArg) const {
    if(_callback) _callback(dataArg);
}

bool _Channel::_dropOverflowMessages(int64_t lengthLimit) {
    bool result = false;
    while (static_cast<int64_t>(_queue.size()) > lengthLimit) {
      _StoredMessage message = _queue.front();
      _queue.pop_front();
      message.invoke(std::nullopt);
      result = true;
    }
    return result;
}

void _Channel::setCapacity(int64_t newSize) {
    _capacity = newSize;
    _dropOverflowMessages(newSize);
}

bool _Channel::push(const _StoredMessage& message) {

    if (!_draining && _channelCallbackRecord != std::nullopt) {
        assert(_queue.empty());
        PlatformMessageResponseCallback cb = [&message](const std::optional<ByteData>& data) {
            message.invoke(data);
        };
        _channelCallbackRecord.value().invoke(message.data, cb);
        return false;
      }
      if (_capacity <= 0) {
        return debugEnableDiscardWarnings;
      }
      bool result = _dropOverflowMessages(_capacity - 1);
      _queue.push_back(message);
      return result;

}

_StoredMessage _Channel::pop() {
    auto msg = _queue.front();
    _queue.pop_front();
    return msg;
}


void _Channel::setListener(const ChannelCallback &callback) {
    bool needDrain = _channelCallbackRecord == std::nullopt;
    _channelCallbackRecord = _ChannelCallbackRecord(callback);
    if (needDrain && !_draining) {
      _drain();
    }
}

void _Channel::clearListener() {
    _channelCallbackRecord = std::nullopt;
}

void _Channel::_drain() {
    assert(!_draining);
    _draining = true;
    scheduleMicrotask([this]{this->_drainStep();});
}

void _Channel::_drainStep() {
    assert(_draining);
    if (!_queue.empty() && _channelCallbackRecord != std::nullopt) {
        _StoredMessage message = pop();
        PlatformMessageResponseCallback cb = [&message](const std::optional<ByteData>& data) {
            message.invoke(data);
        };
        _channelCallbackRecord.value().invoke(message.data, cb);
        scheduleMicrotask([this]{this->_drainStep();});
    } else {
        _draining = false;
    }
}

void _Channel::scheduleMicrotask(const std::function<void()>&task) {
    std::thread(task).detach();
}

const std::string ChannelBuffers::kControlChannelName = "dev.flutter/channel-buffers";

void ChannelBuffers::push(const std::string &name,const std::optional<ByteData>& data,const PlatformMessageResponseCallback &callback) {
    //assert(!name.contains('\u0000'), 'Channel names must not contain U+0000 NULL characters.');
    if(_channels.find(name) == _channels.end()) {
        _channels.insert(std::make_pair(name, std::make_shared<_Channel>()));
    }
    auto it = _channels.find(name);
    it->second->push(_StoredMessage(data, callback));
    //TODO, print debug
}

void ChannelBuffers::setListener(const std::string &name,const ChannelCallback &callback) {
    //assert(!name.contains('\u0000'), 'Channel names must not contain U+0000 NULL characters.');
    if(_channels.find(name) == _channels.end()) {
        _channels.insert(std::make_pair(name, std::make_shared<_Channel>()));
    }
    auto it = _channels.find(name);
    it->second->setListener(callback);
    sendChannelUpdate(name, true);
  }


void ChannelBuffers::sendChannelUpdate(const std::string &name, bool listening) {
    //TODO, remove UIDartState;
    flutter::PlatformConfigurationNativeApi::SendChannelUpdate(name, listening);
}

void ChannelBuffers::clearListener(const std::string& name) {
    auto it = _channels.find(name);
    if(it!=_channels.end()) {
        it->second->clearListener();
        sendChannelUpdate(name, true);
    }
}

std::future<void> ChannelBuffers::drain(const std::string& name, const DrainChannelCallback &callback) {
    auto it = _channels.find(name);
    if (it == _channels.end()) {
        std::promise<void> promise;
        promise.set_value();
        return promise.get_future();
    }

    std::shared_ptr<_Channel> channel = it->second;
    std::promise<void> promise;

    std::thread([channel, callback, &promise]() mutable {
        while (!channel->_queue.empty()) {
            auto message = channel->pop();
            PlatformMessageResponseCallback cb = [&message](const std::optional<ByteData>& data) {
                message.invoke(data);
            };
            auto future = callback(message.data,cb);
            future.get();
        }
        promise.set_value();
    }).detach();

    return promise.get_future();
}

//TODO, no try cache
void ChannelBuffers::handleMessage(const ByteData &bytes) {
    if(bytes[0] == 0x07) {
        int64_t methodNameLength = bytes[1];
        if (methodNameLength >= 254) { // lengths greater than 253 have more elaborate encoding
            return;
            //throw Exception('Unrecognized message sent to $kControlChannelName (method name too long)');
        }
        int64_t index = 2;
        std::string_view name_view = std::string_view((char*)(bytes.data()+index), methodNameLength);
        std::string methodName = std::string(name_view);
        index += methodNameLength;
        if(methodName == "resize") {
            if (bytes[index] != 0x0C) { // 12 = value code for list
                return;
                //throw Exception("Invalid arguments for 'resize' method sent to $kControlChannelName (arguments must be a two-element list, channel name and new capacity)");
            }
            index += 1;
            if (bytes[index] < 0x02) { // We ignore extra arguments, in case we need to support them in the future, hence <2 rather than !=2.
                return;
                //throw Exception("Invalid arguments for 'resize' method sent to $kControlChannelName (arguments must be a two-element list, channel name and new capacity)");
            }
            index += 1;
            if (bytes[index] != 0x07) { // 7 = value code for string
                return;
                //throw Exception("Invalid arguments for 'resize' method sent to $kControlChannelName (first argument must be a string)");
            }
            index += 1;
            int64_t channelNameLength = bytes[index];
            if (channelNameLength >= 254) { // lengths greater than 253 have more elaborate encoding
                //throw Exception("Invalid arguments for 'resize' method sent to $kControlChannelName (channel name must be less than 254 characters long)");
                return;
            }
            index += 1;
            auto channel_view = std::string_view((char*)(bytes.data()+index),channelNameLength);
            auto channelName = std::string(channel_view);
            // if (channelName.contains('\u0000')) {
            //     throw Exception("Invalid arguments for 'resize' method sent to $kControlChannelName (channel name must not contain any null bytes)");
            // }
            index += channelNameLength;
            if (bytes[index] != 0x03) { // 3 = value code for uint32
                return;
                //throw Exception("Invalid arguments for 'resize' method sent to $kControlChannelName (second argument must be an integer in the range 0 to 2147483647)");
            }
            index += 1;
            resize(channelName, ::keels::getUint32(bytes.data()+index, true));
        } else if(methodName == "overflow") {
            if (bytes[index] != 0x0C) { // 12 = value code for list
                return;
                //throw Exception("Invalid arguments for 'overflow' method sent to $kControlChannelName (arguments must be a two-element list, channel name and flag state)");
            }
            index += 1;
            if (bytes[index] < 0x02) { // We ignore extra arguments, in case we need to support them in the future, hence <2 rather than !=2.
                return;
                //throw Exception("Invalid arguments for 'overflow' method sent to $kControlChannelName (arguments must be a two-element list, channel name and flag state)");
            }
            index += 1;
            if (bytes[index] != 0x07) { // 7 = value code for string
                return;
                //throw Exception("Invalid arguments for 'overflow' method sent to $kControlChannelName (first argument must be a string)");
            }
            index += 1;
            int64_t channelNameLength = bytes[index];
            if (channelNameLength >= 254) { // lengths greater than 253 have more elaborate encoding
                return;
                //throw Exception("Invalid arguments for 'overflow' method sent to $kControlChannelName (channel name must be less than 254 characters long)");
            }
            index += 1;
            auto channel_view = std::string_view((char*)(bytes.data()+index),channelNameLength);
            auto channelName = std::string(channel_view);
            index += channelNameLength;
            if (bytes[index] != 0x01 && bytes[index] != 0x02) { // 1 = value code for true, 2 = value code for false
                return;
                //throw Exception("Invalid arguments for 'overflow' method sent to $kControlChannelName (second argument must be a boolean)");
            }
            allowOverflow(channelName, bytes[index] == 0x01);
        } else {
            //throw Exception("Unrecognized method '$methodName' sent to $kControlChannelName");
        }

    } else {
        auto parts = splitStringView(std::string_view((char*)bytes.data(), bytes.lengthInBytes()), '\r');
        if (parts.size() == 1 + /*arity=*/2 && parts[0] == "resize") {
          resize(parts[1], std::stoi(parts[2]));
        } else {
          //throw Exception('Unrecognized message $parts sent to $kControlChannelName.');
        }
    }
}

std::vector<std::string> ChannelBuffers::splitStringView(std::string_view str, char delimiter) {
    std::vector<std::string> result;
    size_t start = 0;
    size_t end = str.find(delimiter);

    while (end != std::string_view::npos) {
        result.emplace_back(str.substr(start, end - start));
        start = end + 1;
        end = str.find(delimiter, start);
    }
    if (start < str.size()) {
        result.emplace_back(str.substr(start));
    }
    return result;
}

void ChannelBuffers::resize(const std::string &name, int64_t newSize) {
    auto it = _channels.find(name);
    if(it==_channels.end()) {
        _channels.insert(std::make_pair(name,std::make_shared<_Channel>(newSize)));   
    }
    else {
      it->second->setCapacity(newSize);
    }
}

void ChannelBuffers::allowOverflow(const std::string &name, bool allowed) {
    auto fn = [this,&name, &allowed](){
        auto it = this->_channels.find(name);
        if(it==this->_channels.end() && allowed) {
            this->_channels.insert(std::make_pair(name,std::make_shared<_Channel>())); 
        }
        it = _channels.find(name);
        it->second->debugEnableDiscardWarnings = !allowed;
        return true;
    };
    assert(fn());
}


ChannelBuffers channelBuffers();

}
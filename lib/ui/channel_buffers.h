#ifndef FLUTTER_LIB_UI_CHANNEL_BUFFERS_H_
#define FLUTTER_LIB_UI_CHANNEL_BUFFERS_H_

#include <functional>
#include <optional>
#include <future>
#include <thread>
#include <list>
#include <unordered_map>
#include <string_view>
#include <vector>
#include "flutter/lib/base/bytedata.h"

namespace keels{

using PlatformMessageResponseCallback =  std::function<void (const std::optional<ByteData>& data)>;
using DrainChannelCallback = std::function<std::future<void>(const std::optional<ByteData>& data, const PlatformMessageResponseCallback &callback)>;
using ChannelCallback = std::function<void(const std::optional<ByteData>& data, const PlatformMessageResponseCallback &callback)>;

class _ChannelCallbackRecord {
public:
    _ChannelCallbackRecord(const ChannelCallback &cb): _callback(cb){}
    ChannelCallback _callback;
    void invoke(const std::optional<ByteData>& dataArg, const PlatformMessageResponseCallback &callbackArg) const;
};


class _StoredMessage {
public:
    _StoredMessage(const std::optional<ByteData> &d, const PlatformMessageResponseCallback &cb);

    std::optional<ByteData> data;
    PlatformMessageResponseCallback _callback;
    void invoke(const std::optional<ByteData> &dataArg) const;
};

class _Channel {
public:
    _Channel();
    _Channel(int64_t cap);
    int64_t length() const {return static_cast<int64_t>(_queue.size());}
    int64_t capacity() const {return _capacity;}
    void setCapacity(int64_t newSize);

    bool _dropOverflowMessages(int64_t lengthLimit);
    bool push(const _StoredMessage& message);
    _StoredMessage pop();
    void setListener(const ChannelCallback &callback);
    void clearListener();
    void _drain();
    void _drainStep();

    std::list<_StoredMessage> _queue;
    bool debugEnableDiscardWarnings = true;
    int64_t _capacity;
    bool _draining = false;
    std::optional<_ChannelCallbackRecord> _channelCallbackRecord = std::nullopt;

private:
    void scheduleMicrotask(const std::function<void()>&);
};
class ChannelBuffers {
public:
    ChannelBuffers() = default;
    void push(const std::string &name,const std::optional<ByteData>& data,const PlatformMessageResponseCallback &callback);
    void setListener(const std::string& name,const  ChannelCallback &callback);
    void clearListener(const std::string &name);
    void sendChannelUpdate(const std::string &name, bool listening);
    std::future<void> drain(const std::string& name, const DrainChannelCallback &callback);
    void handleMessage(const ByteData &bytes);
    void resize(const std::string &name, int64_t newSize);
    void allowOverflow(const std::string &name, bool allowed);

    static constexpr int64_t kDefaultBufferSize = 1;
    static const std::string kControlChannelName;

private:
    std::unordered_map<std::string, std::shared_ptr<_Channel>> _channels;
    std::vector<std::string> splitStringView(std::string_view str, char delimiter);
};

#ifndef FLUTTER_LIB_UI_CHANNEL_BUFFERS_CC_
extern ChannelBuffers channelBuffers;
#endif


}

#endif
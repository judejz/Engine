#ifndef FLUTTER_LIB_UI_CAPSULE_STREAM_H_
#define FLUTTER_LIB_UI_CAPSULE_STREAM_H_

#include <thread>
#include <mutex>
#include <condition_variable>
#include <map>
#include <atomic>
#include <functional>
#include <list>
#include <memory>

namespace keels{

template<typename T>
class CapsuleStreamController;

template<typename T>
class CapsuleStream{
    friend class CapsuleStreamController<T>;
public:
    CapsuleStream(const CapsuleStream<T>&)=delete;
    CapsuleStream(CapsuleStream<T>&&)=delete;
    CapsuleStream<T>& operator==(const CapsuleStream<T>&)=delete;
    CapsuleStream<T>& operator==(const CapsuleStream<T>&&)=delete;
    CapsuleStream() = default;
    ~CapsuleStream() = default;
    void listen(const std::function<void(const T&)>&on_data,
                const std::function<void(const T&)>&on_error = nullptr,
                const std::function<void()>&on_done = nullptr) {
        std::unique_lock<std::mutex> lock(mtx_);
        on_data_ = on_data;
        on_error_ = on_error;
        on_done_ = on_done;
    }

private:
    std::function<void(const T&)> on_data_;
    std::function<void(const T&)> on_error_;
    std::function<void()> on_done_;
    std::list<T> data_;
    std::mutex mtx_;
    std::condition_variable cv_;
    bool is_closed_ {false};
    
};

template<typename T>
class CapsuleStreamController{
public:
    CapsuleStreamController(const CapsuleStreamController<T>&)=delete;
    CapsuleStreamController(CapsuleStreamController<T>&&)=delete;

    CapsuleStreamController<T>& operator==(const CapsuleStreamController<T>&)=delete;
    CapsuleStreamController<T>& operator==(const CapsuleStreamController<T>&&)=delete;
    CapsuleStreamController() {
        task_ = std::thread([&](){
            while(true) {
                std::unique_lock<std::mutex> lock(stream.mtx_);
                if(stream.is_closed_) break;
                stream.cv_.wait(lock, [&] {return !stream.data_.empty() || stream.is_closed_;});
                if(stream.is_closed_) break;
                if(stream.on_data_) {
                    while(!stream.data_.empty()){
                        stream.on_data_(stream.data_.front());
                        stream.data_.pop_front();
                    }
                } else {
                    stream.data_.clear();
                }
            }
        });
    }
    ~CapsuleStreamController() {
        close();
        task_.join();
    }

    void add(const T&d) {
        {
            std::unique_lock<std::mutex> lock(stream.mtx_);
            stream.data_.push_back(d);
        }
        stream.cv_.notify_one();
    }

    void add(T&&d) {
        {
            std::unique_lock<std::mutex> lock(stream.mtx_);
            stream.data_.emplace_back(std::move(d));
        }
        stream.cv_.notify_one();
    }

    void close() {
        std::unique_lock<std::mutex> lock(stream.mtx_);
        stream.is_closed_ = true;
        if(stream.on_done_) stream.on_done_();
        stream.cv_.notify_one();
    }

    CapsuleStream<T> stream;
private:
    std::thread task_;
};

}

#endif

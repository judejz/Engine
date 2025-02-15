#include "future.h"
#include <gtest/gtest.h>
#include <thread>
#include <chrono>
namespace keels {
// Test case for Future.value
TEST(FutureTest, Value) {
    auto future = Future<int>::value(42);
    auto result = future.get();
    ASSERT_TRUE(std::holds_alternative<int>(result));
    ASSERT_EQ(std::get<int>(result), 42);
}

// // Test case for Future.error
TEST(FutureTest, Error) {
    auto future = Future<int>::error({"Something went wrong"});
    auto result = future.get();
    ASSERT_TRUE(std::holds_alternative<FutureError>(result));
    ASSERT_EQ(std::get<FutureError>(result).message, "Something went wrong");
}

// // Test case for Future.delayed (with value)
TEST(FutureTest, DelayedValue) {
    Future<int>::get_executor(); // Ensure io_context is running
    auto future = Future<int>::delayed(std::chrono::milliseconds(100), []() { return 42; });
    auto result = future.get();
    ASSERT_TRUE(std::holds_alternative<int>(result));
    ASSERT_EQ(std::get<int>(result), 42);
}

// Test case for Future.delayed (void)
TEST(FutureTest, DelayedVoid) {
    // Corrected line: Added empty lambda '[]{}` as the second argument
    auto future = Future<void>::delayed(std::chrono::milliseconds(100), []{});
    future.get(); // Just wait for it to complete
    SUCCEED(); // If we get here without exceptions, the test passes
}
// // Test case for then
TEST(FutureTest, Then) {
    auto future = Future<int>::value(10).then<std::string>([](int value) {
        return "Value: " + std::to_string(value);
    });
    auto result = future.get();
    ASSERT_TRUE(std::holds_alternative<std::string>(result));
    ASSERT_EQ(std::get<std::string>(result), "Value: 10");
}

// // Test case for catchError
TEST(FutureTest, CatchError) {
    bool errorHandled = false;
    auto future = Future<int>::error({"Test error"}).catchError([&](const FutureError& error) {
        errorHandled = true;
        ASSERT_EQ(error.message, "Test error");
    });
    future.get(); // Wait for completion
    ASSERT_TRUE(errorHandled);
}

// // Test case for whenComplete
TEST(FutureTest, WhenComplete) {
    bool completed = false;
    auto future = Future<int>::value(42).whenComplete([&]() {
        completed = true;
    });
    future.get(); // Wait for completion
    ASSERT_TRUE(completed);
}

// Test case for timeout (success)
TEST(FutureTest, TimeoutSuccess) {
    auto future = Future<int>::delayed(std::chrono::milliseconds(100), []() { return 42; })
                    .timeout<std::function<int()>>(std::chrono::seconds(1), std::nullopt);
    auto result = future.get();
    ASSERT_TRUE(std::holds_alternative<int>(result));
    ASSERT_EQ(std::get<int>(result), 42);
}

// // Test case for timeout (failure)
TEST(FutureTest, TimeoutFailure) {
    auto future = Future<int>::delayed(std::chrono::seconds(2), []() { return 42; })
                    .timeout<std::function<int()>>(std::chrono::milliseconds(100), std::nullopt);
    auto result = future.get();
    ASSERT_TRUE(std::holds_alternative<FutureError>(result));
}

// // Test case for Future<void> with then
TEST(FutureTest, VoidThen) {
    auto future = Future<void>::value().then<int>([]() {
        return 123;
    });
    auto result = future.get();
     ASSERT_TRUE(std::holds_alternative<int>(result));
    ASSERT_EQ(std::get<int>(result), 123);
}

// // Test case for chained then calls
TEST(FutureTest, ChainedThen) {
    auto future = Future<int>::value(10)
        .then<int>([](int value) { return value * 2; })
        .then<std::string>([](int value) { return "Result: " + std::to_string(value); });

    auto result = future.get();
    ASSERT_TRUE(std::holds_alternative<std::string>(result));
    ASSERT_EQ(std::get<std::string>(result), "Result: 20");
}

// // Test case for error propagation through then
TEST(FutureTest, ErrorPropagation) {
    bool errorHandled = false;
    auto future = Future<int>::error({"Initial error"})
        .then<int>([](int value) { return value * 2; }) // This won't be executed
        .catchError([&](const FutureError& error) {
            errorHandled = true;
            ASSERT_EQ(error.message, "Initial error");
        });

    future.get();
    ASSERT_TRUE(errorHandled);
}
// // Test case for executor
TEST(FutureTest, Executor) {
    auto& executor = Future<int>::get_executor();
     bool taskExecuted = false;
    asio::post(executor, [&]() {
        taskExecuted = true;
    });
    // 需要在另一个线程运行 executor
     std::thread executor_thread([&executor](){
        executor.run();
     });
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    executor.stop(); // 停止 executor
    if(executor_thread.joinable()){
        executor_thread.join();
    }
    ASSERT_TRUE(taskExecuted);
}
} // namespace keels
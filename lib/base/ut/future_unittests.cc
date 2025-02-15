#include "future.h"
#include <gtest/gtest.h>
#include <thread>
#include <chrono>

TEST(FutureTest, BasicFuture) {
    auto future = async<int>([]() {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        return 42;
    });

    auto result = future.await();
    ASSERT_TRUE(result.has_value());
    ASSERT_EQ(result.value(), 42);
}

TEST(FutureTest, FutureVoid) {
    auto future = async<void>([]() {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    });

    future.await();
}

TEST(FutureTest, Then) {
    auto future = async<int>([]() {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        return 42;
    }).then<std::string>([](int value) {
        return "The answer is " + std::to_string(value);
    });

    auto result = future.await();
    ASSERT_TRUE(result.has_value());
    ASSERT_EQ(result.value(), "The answer is 42");
}
TEST(FutureTest, CatchError) {
    auto state = std::make_shared<FutureState<int>>();
    Future<int> future(state);

    std::promise<void> errorCallbackCalled;
    std::future<void> errorCallbackFuture = errorCallbackCalled.get_future();

    future.catchError([&errorCallbackCalled](const FutureError& error) {
        std::cerr << "Caught error: " << error.message << std::endl;
        errorCallbackCalled.set_value();
    });

    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    state->setError({FutureError::UnknownError, "Something went wrong"});

    auto result = future.await();
    ASSERT_FALSE(result.has_value());

    errorCallbackFuture.wait();
}

TEST(FutureTest, WhenComplete) {
    bool completed = false;
    auto future = async<int>([]() {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        return 42;
    }).whenComplete([&]() {
        completed = true;
    });

    auto result = future.await();
    ASSERT_TRUE(result.has_value());
    ASSERT_EQ(result.value(), 42);
    ASSERT_TRUE(completed);
}

TEST(FutureTest, ChainedThen) {
    auto future = async<int>([]() {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        return 10;
    })
    .then<int>([](int value) {
        return value * 2;
    })
    .then<std::string>([](int value) {
        return "Result: " + std::to_string(value);
    });

    auto result = future.await();
    ASSERT_TRUE(result.has_value());
    ASSERT_EQ(result.value(), "Result: 20");
}

TEST(FutureTest, FutureVoidThen) {
    auto future = async<void>([]() {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }).then<int>([]() {
        return 123;
    });

    auto result = future.await();
    ASSERT_TRUE(result.has_value());
    ASSERT_EQ(result.value(), 123);
}

TEST(FutureTest, CallbackOrder) {
    std::vector<int> order;
    auto future = async<int>([]() {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        return 1;
    })
    .then<int>([&](int value) {
        order.push_back(1);
        return value + 1;
    })
    .then<int>([&](int value) {
        order.push_back(2);
        return value + 1;
    })
    .whenComplete([&]() {
        order.push_back(3);
    });

    auto result = future.await();
    ASSERT_TRUE(result.has_value());
    ASSERT_EQ(result.value(), 3);
    ASSERT_EQ(order, std::vector<int>({1, 2, 3}));
}